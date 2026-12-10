/*
 * Ampero C11 port of the native Chlorine Multi Bass Hold audio effect.
 * Source and public-domain notice: see PROVENANCE.md and LICENSE-luchlorine.txt.
 * Keeps both independent detectors (YIN and the Hann/Goertzel analysis),
 * oscillator behavior, and original bounded incremental analysis.
 */
#include "ampero_effect.h"
#include "effect_math.h"
#include <stdbool.h>

enum Param { BASS, DRY, SPLIT, HOLD, TONE, OCTAVE, SENS, DETECT, FADE, CLEAR, MIX, LEVEL, COUNT };
static const int16_t minimum[COUNT]={0,0,40,0,0,-1,-60,20,10,0,0,-60};
static const int16_t maximum[COUNT]={100,100,64,1,100,0,-18,300,250,1,100,12};
enum {
  // Scale 48 kHz upstream windows and analysis hop by 147/160.
  kWindow=235, kMaxLag=118, kYinFrame=kWindow+kMaxLag,
  kFrame=353, kMaxScan=96, kBinsPerStep=3, kLagsPerStep=4,
  kHop=59, kBlockSamples=15, kRefineSteps=3, kMaxPeaks=3
};
#define RATE ((float)AMPERO_SAMPLE_RATE)
#define YIN_RATE (RATE/8.f)
#define SPEC_RATE (RATE/16.f)
#define kSilentGain 1e-4f
#define kScanStart 40.f
#define kLowest 50.f
#define kRelative .0025f
#define kTonal .12f
#define kNewTone 4.f
#define kBackgroundSeconds 3.f

enum Stage { Idle, Yin, Scan, Refine, Harmonics };
typedef struct { float b0,b1,b2,a1,a2,z1,z2; } LowPass;
typedef struct { float hz,phase,gain,target,nextHz,nextTarget; bool pending; } Voice;
static struct {
  LowPass low_[2];
  Voice voices_[2];
  float yinRing_[kYinFrame],yinFrame_[kYinFrame],cmnd_[kMaxLag+1],raw_[kMaxLag+1];
  float specRing_[kFrame],specFrame_[kFrame],scan_[kMaxScan],background_[kMaxScan],sine_[257];
  int16_t cached_[COUNT];
  float steal_,split_,threshold_,fade_,dc_;
  float bassTarget_,dryTarget_,mixTarget_,levelTarget_,toneTarget_,octaveTarget_;
  float bass_,dry_,mix_,level_,tone_,octave_,active_;
  float sum_,yinHz_,yinAperiodicity_,specHz_,specDelta_,windowEnergy_,harmonic_[3];
  float candidateHz_,anchor_,candidate_,heldHz_,heldPeak_,quietest_,settle_[3];
  uint32_t clock_,candidateSince_,detectSamples_,backgroundClock_;
  uint32_t levelSince_,attackSamples_,settleSince_,settleSamples_;
  unsigned yinWrite_,specWrite_,specFilled_,hop_,decimator_,credit_,voice_;
  unsigned lag_,index_,scanCount_,settleCount_,peakCount_,peakNext_;
  uint8_t peaks_[3];
  enum Stage stage_;
  bool held_,locked_,wasEnabled_,preciseNow_,ending_,fromYin_,clear_high;
} state;

static inline unsigned min_u(unsigned a,unsigned b) { return a<b?a:b; }
static inline float sanitize(float x) {
  union {float f; uint32_t u;} v={x};
  return (v.u&0x7fffffffu)<0x7f800000u?am_clampf(x,-4.f,4.f):0.f;
}
static inline void approach(float *x,float target,float a) {
  *x+=a*(target-*x);
  if(am_fabsf(target-*x)<1e-7f)*x=target;
}
static inline float low_process(LowPass *f,float x) {
  const float y=f->b0*x+f->z1;
  f->z1=f->b1*x-f->a1*y+f->z2;f->z2=f->b2*x-f->a2*y;
  return y;
}
// The Goertzel recurrence is sensitive to coefficient error. Its arguments
// are 0..2.27 radians, so no angle reduction is needed in the detector.
static inline float cos_(float a) {
  const float x=a*a;
  return 1.f+x*(-.5f+x*(.0416666666667f+x*(-.00138888888889f+
      x*(.0000248015873016f+x*(-.00000027557319224f+x*(.00000000208767570f+
      x*(-.0000000000114707456f+x*.0000000000000477947733f)))))));
}
static inline float sin_(float a) {
  a-=AM_TWO_PI*am_floorf((a+AM_PI)/AM_TWO_PI);
  if(a>.5f*AM_PI)a=AM_PI-a;
  if(a<-.5f*AM_PI)a=-AM_PI-a;
  const float x=a*a;
  return a*(1.f+x*(-.166666666667f+x*(.008333333333f+x*(-.0001984126984f
           +x*(.00000275573192f+x*(-.0000000250521084f+x*.0000000001605904f))))));
}
// Only small exponents from pitch, attenuation and rates reach this helper.
static inline float exp2_(float a) {
  const float i=am_floorf(a), f=a-i;
  const float p=1.f+f*(.69314718056f+f*(.24022650696f+f*(.05550410866f+
        f*(.0096181291076f+f*(.0013333558146f+f*(.0001540353039f+f*.0000152527338f))))));
  union {uint32_t u;float f;} scale={(uint32_t)((int)i+127)<<23};
  return p*scale.f;
}
static inline float exp_(float a) { return exp2_(a*1.44269504088896f); }

static void setParameters(volatile uint16_t *knob);
static float scanStep(void);
static bool inRange(float hz);
static void clear(void);
static float sinCycle(float phase);
static void invalidateDetector(void);
static void beginAnalysis(void);
static void step(void);
static void differences(unsigned lag,unsigned lags,float *out);
static void yinLag(float difference);
static void evaluate(const float *hz,float *power,unsigned bins);
static void selectLowest(void);
static void refineNextPeak(void);
static void retry(void);
static void decide(void);
static void fallBack(void);
static void finishAnalysis(void);
static void accept(float hz,float peak,bool precise);
static void retune(float hz);
static void setLevel(float peak);

static void init(uint16_t *knob,uint16_t *tapTempo) {
  // Reset in place: a whole-object temporary would consume ~8 KiB of the
  // board's 8 KiB stack, before caller frames and audio interrupts.
  memset(&state,0,sizeof state);
  state.yinAperiodicity_=1.f;
  state.bass_=.7f;
  state.dry_=state.mix_=state.level_=state.octave_=state.active_=1.f;
  state.tone_=.3f;
  state.attackSamples_=(uint32_t)(RATE*.05f);
  state.settleSamples_=(uint32_t)(RATE*.4f);
  state.wasEnabled_=true;
  state.steal_=1.f-exp_(-1.f/(RATE*.002f));
  for(unsigned i=0;i<=256;++i)state.sine_[i]=sin_(AM_TWO_PI*i/256.f);
  for(unsigned i=0;i<COUNT;++i)state.cached_[i]=INT16_MAX;
  setParameters(knob);
  state.clear_high=knob[CLEAR]!=0;
  (void)tapTempo;
}
static void setParameters(volatile uint16_t *knob) {
  int16_t p[COUNT];
  for(unsigned i=0;i<COUNT;++i) {
    const unsigned span=(unsigned)(maximum[i]-minimum[i]);
    const unsigned value=min_u(span,knob[i]);
    p[i]=(int16_t)((int)value+minimum[i]);
  }
  if(p[SPLIT]!=state.cached_[SPLIT]) {
    state.split_=440.f*exp2_((p[SPLIT]-69)/12.f);
    const float cutoff=state.split_*1.5f;
    const float w=6.28318530718f*cutoff/RATE,c=cos_(w),a=sin_(w)/1.41421356237f;
    for(unsigned i=0;i<2;++i) {
      LowPass *f=&state.low_[i];
      f->b0=(1-c)*.5f/(1+a);f->b1=(1-c)/(1+a);f->b2=f->b0;f->a1=-2*c/(1+a);f->a2=(1-a)/(1+a);
    }
    // Scan past SPLIT so a partial at the boundary is still a local maximum.
    state.scanCount_=min_u(kMaxScan,(unsigned)((state.split_*1.06f-kScanStart)/scanStep())+3);
    // Discard mixed filter settings in an in-flight estimate.
    invalidateDetector();
  }
  if(p[SENS]!=state.cached_[SENS])state.threshold_=exp2_(p[SENS]*.16609640474436812f);
  if(p[FADE]!=state.cached_[FADE])state.fade_=1.f-exp_(-1.f/(RATE*p[FADE]*.001f));
  // Unlocking resumes from fresh audio, not the window frozen before LOCK.
  if(state.cached_[HOLD]==1 && p[HOLD]==0)invalidateDetector();
  if(p[LEVEL]!=state.cached_[LEVEL])state.levelTarget_=exp2_(p[LEVEL]*.16609640474436812f);
  state.bassTarget_=p[BASS]*.01f; state.dryTarget_=p[DRY]*.01f; state.mixTarget_=p[MIX]*.01f;
  state.toneTarget_=p[TONE]*.01f; state.octaveTarget_=p[OCTAVE]? .5f:1.f;
  state.locked_=p[HOLD]!=0; state.detectSamples_=(uint32_t)(RATE*p[DETECT]*.001f);
  for(unsigned i=0;i<COUNT;++i)state.cached_[i]=p[i];
}
static void clear(void) {
  state.held_=false; state.heldHz_=state.heldPeak_=0;
  for(unsigned i=0;i<2;++i) { state.voices_[i].target=0; state.voices_[i].pending=false; }
  // Require fresh post-clear audio; do not recapture the previous snapshot.
  invalidateDetector();
}
static void render(float *data,unsigned count,bool enabled) {
  if(!enabled && state.wasEnabled_)clear();
  state.wasEnabled_=enabled;
  const bool listening=enabled && !(state.locked_ && state.held_);
  for(unsigned n=0;n<count;++n) {
    const float l=sanitize(data[2*n]),r=sanitize(data[2*n+1]);
    ++state.clock_;
    // Sidechain sees only external audio, never the generated held voice.
    float x=(l+r)*.5f;
    state.dc_+=.002f*(x-state.dc_);x-=state.dc_;
    for(unsigned i=0;i<2;++i)x=low_process(&state.low_[i],x);
    if(++state.decimator_%8==0 && listening) {
      state.yinRing_[state.yinWrite_]=x;state.yinWrite_=(state.yinWrite_+1)%kYinFrame;
      if(state.decimator_==16) { state.specRing_[state.specWrite_]=x;state.specWrite_=(state.specWrite_+1)%kFrame;if(state.specFilled_<kFrame)++state.specFilled_; }
      if(++state.hop_>=kHop && state.stage_==Idle)beginAnalysis();
    }
    if(state.decimator_==16)state.decimator_=0;
    const float smoothSeconds=.020f;
    const float smooth=1.f/(smoothSeconds*RATE);
    approach(&state.bass_,state.bassTarget_,smooth);approach(&state.dry_,state.dryTarget_,smooth);
    approach(&state.mix_,state.mixTarget_,smooth);approach(&state.level_,state.levelTarget_,smooth);
    approach(&state.tone_,state.toneTarget_,smooth);approach(&state.octave_,state.octaveTarget_,smooth);
    float bass=0;
    for(unsigned i=0;i<2;++i) {
      Voice *v=&state.voices_[i];
      if(v->pending) {
        approach(&v->gain,0,state.steal_);
        if(v->gain<=kSilentGain) { v->gain=0;v->hz=v->nextHz;v->target=v->nextTarget;v->pending=false; }
      }
      else approach(&v->gain,enabled?v->target:0.f,state.fade_);
      v->phase+=v->hz*state.octave_/RATE;if(v->phase>=1.f)v->phase-=1.f;
      const float wave=(sinCycle(v->phase)+state.tone_*(.35f*sinCycle(v->phase*2)+.20f*sinCycle(v->phase*3)))/(1+.55f*state.tone_);
      bass+=v->gain*wave;
    }
    approach(&state.active_,enabled?1.f:0.f,smooth);
    const float wetL=state.dry_*l+state.bass_*bass,wetR=state.dry_*r+state.bass_*bass;
    const float amount=state.active_*state.mix_;
    data[2*n]=l+amount*(state.level_*wetL-l);data[2*n+1]=r+amount*(state.level_*wetR-r);
  }
  // Detector steps run as tight loops after the audio loop, one per 15
  // samples: four YIN lags or three spectral bins.
  if(listening) {
    state.credit_+=count;
    while(state.stage_!=Idle && state.credit_>=kBlockSamples) { state.credit_-=kBlockSamples;step(); }
  }
  else state.stage_=Idle;
  if(state.stage_==Idle)state.credit_=0;
}
static float sinCycle(float phase) {
  phase-=(unsigned)(phase);const float position=phase*256;
  const unsigned i=(unsigned)(position);
  return state.sine_[i]+(position-i)*(state.sine_[i+1]-state.sine_[i]);
}
static float scanStep(void) { return SPEC_RATE/kFrame*.5f; }
static void invalidateDetector(void) {
  // Zero the rings: the next frames contain only post-reset audio.
  memset(state.yinRing_,0,sizeof state.yinRing_);memset(state.specRing_,0,sizeof state.specRing_);
  state.stage_=Idle;state.hop_=0;state.candidate_=0;state.specFilled_=0;
}
static void reject(void) { state.candidate_=0;state.stage_=Idle; }
static void beginAnalysis(void) {
  // Fixed snapshots; no allocation and no main-loop handshake.
  state.hop_=0;
  float recent=0,newest=0;
  for(unsigned i=0;i<kYinFrame;++i) {
    const float x=state.yinRing_[(state.yinWrite_+i)%kYinFrame];state.yinFrame_[i]=x;
    if(i>=kYinFrame-kWindow)recent+=x*x;
    if(i>=kYinFrame-kWindow/4)newest+=x*x;
  }
  recent/=kWindow;
  // The newest 11 ms well below the 43 ms mean: the note is being muted.
  // Natural decay costs only ~0.5 dB here.
  state.ending_=newest/(kWindow/4)<.6f*recent;
  // Too quiet in the newest 43 ms: no work at all. A held note is now below
  // SENS, so picking it again at any detectable level counts as a re-pick.
  if(recent<state.threshold_*state.threshold_) { state.quietest_=am_minf(state.quietest_,state.threshold_*1.41421356f);reject();return; }
  state.windowEnergy_=0;
  for(unsigned i=0;i<kFrame;++i) {
    const float w=sinCycle((i+.5f)/(2*kFrame)),hann=w*w;
    state.specFrame_[i]=state.specRing_[(state.specWrite_+i)%kFrame]*hann;
    state.windowEnergy_+=state.specFrame_[i]*state.specFrame_[i];
  }
  if(state.windowEnergy_<1e-20f) { reject();return; }
  state.lag_=1;state.sum_=0;state.cmnd_[0]=1;state.yinHz_=0;state.stage_=Yin;
}
static void step(void) {
  if(state.stage_==Yin) {
    // The difference sums of the step's lags are independent chains of
    // multiply-adds: computed together, the in-order M7 overlaps them (one
    // lag alone waits on each step). Each sum keeps its order; a lag past
    // the dip is computed but never used, as if the loop had stopped.
    float difference[kLagsPerStep];
    const unsigned lags=min_u(kLagsPerStep,kMaxLag+1-state.lag_);
    differences(state.lag_,lags,difference);
    unsigned used=0;
    for(;used<lags && state.stage_==Yin;++used)yinLag(difference[used]);

  } else if(state.stage_==Scan) {
    float hz[kBinsPerStep];const unsigned bins=min_u(kBinsPerStep,state.scanCount_-state.index_);
    for(unsigned k=0;k<bins;++k)hz[k]=kScanStart+(state.index_+k)*scanStep();
    evaluate(hz,state.scan_+state.index_,bins);state.index_+=bins;
    if(state.index_>=state.scanCount_)selectLowest();
  } else if(state.stage_==Refine) {
    // Parabola on log power, three times with a halving spacing.
    const float hz[3]={state.specHz_-state.specDelta_,state.specHz_,state.specHz_+state.specDelta_};float pw[3];
    evaluate(hz,pw,3);
    const float a=am_logf(pw[0]+1e-30f),b=am_logf(pw[1]+1e-30f),c=am_logf(pw[2]+1e-30f),den=a-2*b+c;
    const float offset=den<0?am_maxf(-1.f,am_minf(1.f,.5f*(a-c)/den)):0.f;
    state.specHz_+=offset*state.specDelta_;state.specDelta_*=.5f;
    if(++state.index_==kRefineSteps)decide();
  } else if(state.stage_==Harmonics) {
    const float hz[3]={state.candidateHz_,2*state.candidateHz_,3*state.candidateHz_};
    evaluate(hz,state.harmonic_,3);
    finishAnalysis();
  }
}
static void differences(unsigned lag,unsigned lags,float *out) {
  const float *a=state.yinFrame_,*b=state.yinFrame_+lag;
  if(lags==kLagsPerStep) {
    float d0=0,d1=0,d2=0,d3=0;
    for(unsigned i=0;i<kWindow;++i) {
      const float x=a[i],e0=x-b[i],e1=x-b[i+1],e2=x-b[i+2],e3=x-b[i+3];
      d0+=e0*e0;d1+=e1*e1;d2+=e2*e2;d3+=e3*e3;
    }
    out[0]=d0;out[1]=d1;out[2]=d2;out[3]=d3;
    return;
  }
  for(unsigned k=0;k<lags;++k) {
    float difference=0;
    for(unsigned i=0;i<kWindow;++i) { const float d=a[i]-b[i+k];difference+=d*d; }
    out[k]=difference;
  }
}
static void yinLag(float difference) {
  state.sum_+=difference;
  state.raw_[state.lag_]=difference;state.cmnd_[state.lag_]=state.sum_>1e-20f?difference*state.lag_/state.sum_:1.f;
  // First dip below the threshold, searching short periods first.
  if(state.lag_>2 && state.cmnd_[state.lag_-1]<.15f && state.cmnd_[state.lag_]>=state.cmnd_[state.lag_-1]) {
    const unsigned t=state.lag_-1;
    // CMND selects the dip; the raw difference locates it. Interpolating
    // CMND adds its running-mean slope (+2.5 cents at E4).
    const float a0=state.raw_[t-1],b0=state.raw_[t],c0=state.raw_[t+1],den=a0-2*b0+c0;
    const float offset=am_fabsf(den)>1e-12f?am_maxf(-.5f,am_minf(.5f,.5f*(a0-c0)/den)):0.f;
    state.yinHz_=YIN_RATE/(t+offset);state.yinAperiodicity_=state.cmnd_[t];
    state.index_=0;state.stage_=Scan;return;
  }
  if(++state.lag_>kMaxLag) { state.index_=0;state.stage_=Scan; }
}
// Up to three Goertzel bins share one pass over the windowed frame.
static void evaluate(const float *hz,float *power,unsigned bins) {
  float c[kBinsPerStep],s1[kBinsPerStep]={0},s2[kBinsPerStep]={0};
  for(unsigned k=0;k<bins;++k)c[k]=2*cos_(6.28318530718f*hz[k]/SPEC_RATE);
  if(bins==3) {
    // Three bins in registers, their recurrences interleaved (the M7 then
    // overlaps them); the same operations as the loop below.
    float a1=0,a2=0,b1=0,b2=0,d1=0,d2=0;
    const float ca=c[0],cb=c[1],cd=c[2];
    for(unsigned i=0;i<kFrame;++i) {
      const float x=state.specFrame_[i];
      const float ta=x+ca*a1-a2,tb=x+cb*b1-b2,td=x+cd*d1-d2;
      a2=a1;a1=ta;b2=b1;b1=tb;d2=d1;d1=td;
    }
    s1[0]=a1;s2[0]=a2;s1[1]=b1;s2[1]=b2;s1[2]=d1;s2[2]=d2;
  } else {
    for(unsigned i=0;i<kFrame;++i) {
      const float x=state.specFrame_[i];
      for(unsigned k=0;k<bins;++k) { const float t=x+c[k]*s1[k]-s2[k];s2[k]=s1[k];s1[k]=t; }
    }
  }
  for(unsigned k=0;k<bins;++k)power[k]=am_maxf(0.f,s1[k]*s1[k]+s2[k]*s2[k]-c[k]*s1[k]*s2[k]);
}
static void selectLowest(void) {
  float strongest=0;
  for(unsigned i=1;i+1<state.scanCount_;++i)
    if(state.scan_[i]>=state.scan_[i-1] && state.scan_[i]>state.scan_[i+1])strongest=am_maxf(strongest,state.scan_[i]);
  // The lowest clear peak, not the loudest: a chord's root, or the
  // fundamental of a note whose second harmonic is louder.
  // Stationary tones (mains hum and its harmonics, a drone) are learned as
  // a per-bin background: it falls at once and approaches the spectrum with
  // a 3 s time constant from zero, so a steady hum is learned within about
  // a second whatever its level. A played note jumps far above it; a peak
  // must be 6 dB above it to count.
  const float elapsed=(state.clock_-state.backgroundClock_)/RATE;state.backgroundClock_=state.clock_;
  const float approachRate=1-exp_(-am_minf(elapsed,1.f)/kBackgroundSeconds);
  float *background=state.background_;
  // Keep the three lowest qualifying peaks: if the lowest fails its
  // harmonic checks (often leakage while a strum is still arriving), the
  // next one is tried instead of discarding the whole frame.
  const float floor=strongest*kRelative,top=state.split_*1.03f;
  state.peakCount_=state.peakNext_=0;
  for(unsigned i=1;i+1<state.scanCount_ && state.peakCount_<kMaxPeaks;++i) {
    const float hz=kScanStart+i*scanStep();
    if(hz>top)break;
    if(state.scan_[i]>=state.scan_[i-1] && state.scan_[i]>state.scan_[i+1] && state.scan_[i]>=floor && hz>=kLowest-scanStep() &&
       state.scan_[i]>=kNewTone*background[i])state.peaks_[state.peakCount_++]=(uint8_t)(i);
  }
  // While a cleared ring refills, a steady hum ramps up like an onset;
  // keep the learned background frozen until the frame is full again.
  if(state.specFilled_>=kFrame)
    for(unsigned i=0;i<state.scanCount_;++i)
      background[i]=am_minf(state.scan_[i],background[i]+approachRate*(state.scan_[i]-background[i]));
  if(!state.peakCount_) { reject();return; }
  refineNextPeak();
}
static void refineNextPeak(void) {
  state.specHz_=kScanStart+state.peaks_[state.peakNext_++]*scanStep();state.specDelta_=scanStep()*.5f;state.index_=0;
  state.fromYin_=false;state.stage_=Refine;
}
// A spectral candidate failed: try the next peak, then a valid YIN pitch.
static void retry(void) {
  if(!state.fromYin_ && state.peakNext_<state.peakCount_)refineNextPeak();
  else fallBack();
}
static void decide(void) {
  // Single note: YIN's sub-cent pitch when it matches the lowest partial.
  // While the frame fills, the spectral peak reads up to ~10% low; a
  // strongly periodic YIN result (aperiodicity < 0.02, about 0.001 for a
  // note) still wins then. Two unrelated notes give a false YIN dip near
  // 0.1 (A2+B3 reads 120 Hz), so there the spectral A2 wins.
  // In a chord YIN often reports the common period below the root (a power
  // chord's root an octave down); equal temperament makes that period
  // inexact (Am: -17 cents at twice it), so the higher spectral peak wins.
  // A YIN dip shallower than 0.02 that still matches means something else
  // (hum, another string) perturbs the period: it then scatters by +-0.5%
  // while the spectral peak stays put, so the spectral value is used.
  const bool precise=state.yinHz_>0 && (
    (am_fabsf(state.yinHz_-state.specHz_)<state.specHz_*.03f && state.yinAperiodicity_<.02f) ||
    (state.yinAperiodicity_<.02f && state.yinHz_>state.specHz_ && state.yinHz_<state.specHz_*1.15f));
  const float hz=precise?state.yinHz_:state.specHz_;
  state.candidateHz_=hz;state.preciseNow_=precise;
  state.stage_=Harmonics;
  if(!inRange(hz))retry();
}
static bool inRange(float hz) { return hz>=kLowest && hz<=state.split_*1.005f; }
// A spectral-only candidate that fails its checks (often onset leakage)
// gives way to a valid YIN pitch, which is then checked the same way.
static void fallBack(void) {
  if(state.fromYin_ || state.preciseNow_ || !(state.yinHz_>0) || !inRange(state.yinHz_)) { reject();return; }
  state.candidateHz_=state.yinHz_;state.preciseNow_=state.fromYin_=true;state.stage_=Harmonics;
}
static void finishAnalysis(void) {
  state.stage_=Idle;
  const float power=state.harmonic_[0]+state.harmonic_[1]+state.harmonic_[2];
  // A sidelobe or leakage below a louder note is not a partial of its own.
  // Without YIN's support the note and its harmonics must also hold a real
  // share of the frame (a sinusoid's Hann-frame energy is 3|X|^2/N).
  if(state.harmonic_[0]<kRelative*am_maxf(state.harmonic_[1],state.harmonic_[2]) ||
     (!state.preciseNow_ && 3*power<kTonal*kFrame*state.windowEnergy_)) { retry();return; }
  // Hann: sinusoid amplitude = 4|X|/N. Level from the root's first three
  // harmonics only, so other chord tones and the melody do not inflate it.
  // It is the Hann-weighted level of the last 128 ms: at a latch the note
  // fills most of the frame, and other sounds cannot rescale it.
  const float amplitude=4*am_sqrtf(power)/kFrame;
  if(amplitude<state.threshold_*1.41421356f) { reject();return; }
  accept(state.candidateHz_,am_minf(.5f,amplitude),state.preciseNow_);
}
static void accept(float hz,float peak,bool precise) {
  // Every estimate must stay within 1.5% of the first one for DETECT, so a
  // moving estimate cannot pass. Spectral-only estimates converge while the
  // frame fills (up to ~2% per frame), so they must also be within 0.5% of
  // the previous one; a strum's later strings move it only ~0.3%.
  if(!state.candidate_ || am_fabsf(hz-state.anchor_)>state.anchor_*.015f ||
     (!precise && am_fabsf(hz-state.candidate_)>state.candidate_*.003f)) {
    state.anchor_=state.candidate_=hz;state.candidateSince_=state.clock_;return;
  }
  // Latch the newest estimate: it has the most of the note in its frame.
  state.candidate_=hz;
  if(state.clock_-state.candidateSince_<state.detectSamples_)return;
  if(state.held_ && am_fabsf(state.candidate_-state.heldHz_)<state.heldHz_*.02f) {
    // Same note. A decaying string or silence never lowers the held level,
    // but picking it again does set a new one: the note's own harmonics
    // (not the melody's) must rise 6 dB above their lowest level since the
    // last latch. The level then follows that attack up for 50 ms.
    // A plucked string starts sharp and settles over ~100 ms; follow it for
    // 400 ms after a latch or re-pick with the median of the last three
    // clean YIN estimates (aperiodicity < 0.01; a note reads ~0.001, hum
    // or another sound under it more) in phase-continuous steps. Spectral
    // estimates, frames of a muted note's end and single outliers where the
    // next sound starts are skipped.
    if(precise && !state.ending_ && state.yinAperiodicity_<.01f && state.clock_-state.settleSince_<state.settleSamples_) {
      state.settle_[state.settleCount_++%3]=state.candidate_;
      if(state.settleCount_>=3)retune(am_maxf(am_minf(state.settle_[0],state.settle_[1]),
                                         am_minf(am_maxf(state.settle_[0],state.settle_[1]),state.settle_[2])));
    }
    if(peak>2*state.quietest_) { setLevel(peak);state.quietest_=peak;state.settleSince_=state.clock_;state.settleCount_=0; }
    else if(state.clock_-state.levelSince_<state.attackSamples_ && peak>state.heldPeak_)setLevel(peak);
    state.quietest_=am_minf(state.quietest_,peak);
    return;
  }
  state.voices_[state.voice_].target=0;state.voice_^=1;
  state.heldHz_=state.candidate_;state.heldPeak_=state.quietest_=peak;state.levelSince_=state.settleSince_=state.clock_;state.settleCount_=0;
  // A long FADE can leave the other voice audible when notes change quickly.
  // Retuning it in place would bend a sounding note, so silence it in ~2 ms
  // first and start the new note from zero gain.
  Voice *v=&state.voices_[state.voice_];
  if(v->gain<=kSilentGain && !v->pending) {
    v->hz=state.heldHz_;v->target=state.heldPeak_;
  } else { v->pending=true;v->nextHz=state.heldHz_;v->nextTarget=state.heldPeak_;v->target=0; }
  state.held_=true;
}
static void retune(float hz) {
  state.heldHz_=hz;Voice *v=&state.voices_[state.voice_];
  if(v->pending)v->nextHz=hz;else v->hz=hz;
}
static void setLevel(float peak) {
  if(peak>state.heldPeak_ || state.clock_-state.levelSince_>=state.attackSamples_)state.levelSince_=state.clock_;
  state.heldPeak_=peak;Voice *v=&state.voices_[state.voice_];
  if(v->pending)v->nextTarget=peak;else v->target=peak;
}

static void process(float *data,uint16_t frameSize,volatile uint16_t *knob,
                    uint8_t *bypassType,uint8_t *moduleSwitch,
                    uint16_t *tapTempo,uint16_t *extParam) {
    (void)bypassType;(void)tapTempo;(void)extParam;
    setParameters(knob);
    const bool request_clear=state.cached_[CLEAR]!=0;
    if(request_clear&&!state.clear_high)clear();
    state.clear_high=request_clear;
    render(data,frameSize/2,*moduleSwitch!=0);
}

AMPERO_EFFECT(init,process);
