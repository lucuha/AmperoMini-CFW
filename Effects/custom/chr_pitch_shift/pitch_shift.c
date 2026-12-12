// Two-voice pitch shifter / harmonizer for Chlorine Multi (no third-party
// source). Design notes and references: docs/pitch-shift.md.
//
// Time-domain shifter: each voice reads a delay line at the pitch ratio r and
// splices back (r > 1) or forward (r < 1) by a whole number of waveform
// periods before the read tap reaches either end of its range.
//
//  - Splice point: normalised cross-correlation (Eventide US 4,464,784 "glitch
//    minimizer"; WSOLA, Verhelst & Roelands 1993) of the 8x-decimated mono
//    signal over a 20 ms search window, so a multiple of any period down to
//    50 Hz is a candidate; among near-equal matches the jump that leaves the
//    lowest latency wins (the shortest backward or the longest forward one). The best coarse lag is refined at the full rate (+-8, every
//    second lag, then its neighbours) to a fraction of a sample.
//    The search is spread over the eight 16-sample chunks before the splice,
//    so no audio block carries the whole search, and the two voices never
//    refine in the same block.
//  - Crossfade: Hann-shaped, power-complementary for the measured correlation
//    rho (Fink, Holters & Zoelzer, DAFx 2016): equal gain for rho = 1, equal
//    power for rho = 0, no level dip or bump in between.
//  - Attacks: an onset detector (1.5 kHz high-pass envelope, located back to
//    the start of the rise) moves the tap so that each new note's attack is
//    played once: a down-shifting voice jumps forward to just before it
//    (attack latency ~5-10 ms instead of the tap's 20-40 ms, never skipped
//    by a forward splice); an up-shifting voice is placed so that the
//    following backward splices land at least 5 ms after the attack
//    instead of repeating it.
//  - Read tap: 8-tap Kaiser-windowed sinc, 64 phases with linear phase
//    interpolation. Up-shifting voices first pass a 6th-order Butterworth
//    low-pass at 0.40 fs / r, so the shifted output does not alias; other
//    voices keep the full band.
//  - The wet path is the mono sum (L+R)/2; SPREAD places voice A left and
//    voice B right. The dry path keeps its stereo image and is not delayed.
// Bounded sample work and no heap allocation. A voice at LEVEL OFF is skipped.
// Ported to C11 for the Ampero Mini overlay SDK. See PROVENANCE.md.
#include "pitch_math.h"

enum Param { PITCH_A, FINE_A, LEVEL_A, MIX, PITCH_B, FINE_B, LEVEL_B, SPREAD, BEND, GLIDE, HICUT, LEVEL, BEND_ON, COUNT };
// PITCH/BEND semitones, FINE cents, LEVEL A/B dB (-60 = OFF), MIX %,
// SPREAD %, GLIDE ms, HICUT Hz (20000 = OFF), LEVEL dB, BEND_ON 0/1.
static const int16_t minimum[COUNT]={-24,-50,-60,  0,-24,-50,-60,  0,-24,   0, 1000,-40,0};
static const int16_t maximum[COUNT]={ 24, 50,  6,100, 24, 50,  6,100, 24,2000,20000, 12,1};
static const int16_t defaults[COUNT]={12,  0,  0, 50,-12,  0,-60,  0, 12, 100,20000,  0,0};
enum { kLevelOff=-60, kHicutOff=20000 };
static const float kMaxShift=24.f;   // semitones, PITCH + FINE + BEND

// Convert the 48 kHz source windows to 44.1 kHz while retaining binary rings.
static inline int to441(int n) { return (n*147+80)/160; }
enum { kChunk=16 };          // control rate: one decision per 16 samples
enum { kSize=4096 };         // delay line capacity (93 ms); taps use a smaller region
enum { kMask=kSize-1 };
enum { kTaps=8, kPhases=64 };
enum { kDec=8 };            // analysis decimation
enum { kAna=kSize/kDec };    // decimated analysis ring
enum { kWin=60 }; // 10.9 ms; divisible by four for the dot-product loop
enum { kRefine=kDec, kRefineHalf=(64*147+80)/160 };
// A search spans 8 chunks; a voice whose refine (the heaviest step) would
// share a block with the other voice's waits one chunk, so the margins
// allow for 9.
enum { kSearchChunks=8 };
enum { kLead=(kSearchChunks+1)*kChunk };
enum { kSearchWidth=(960*147+80)/160 };        // 20 ms: one period of 50 Hz
enum { kMinJump=(240*147+80)/160 };
static const float kJumpBias=.02f;
enum { kEdge=64 };          // search margin beyond the nominal jump range
enum { kDownMin=kWin*kDec/2+kLead+32 };   // lookahead for the correlation window
enum { kMaxDistance=((kSize-600)*147+80)/160 };
// Farthest tap distance: the whole chunk is written before it is read,
// so the oldest of the 8 taps must stay behind this chunk's new samples.
enum { kFar=(int)(kSize-kChunk-kTaps) };
enum { kOnsetFade=88, kEmergencyFade=88, kAttackGuard=221, kOnsetDelay=15 };
enum { kRampIn=221 };       // 5 ms fade-in after the delay line is cleared
enum { kRise=128, kRiseHistory=118 }; // ring capacity and ~10.7 ms lookback

enum { kHistorySamples=2*(kSize+kTaps) };

_Static_assert(kWin%4==0,"correlation runs in groups of four samples");
_Static_assert(2*kRefine<2*kRefineHalf,"refinement prefix slices must not overlap");
enum { kFadeTable=256 };
enum { Idle, Searching, Fading };
typedef struct { float b0,b1,b2,a1,a2,z1,z2; } Biquad;
typedef struct { float a1,a2,a3,k,ic1,ic2; } Svf;
typedef struct {
    float *buf;  // SDRAM, first kTaps mirrored past the end
    uint32_t firstWrite;
    unsigned valid;
    _Alignas(8) float ref[kWin];
    Svf aa[3];
    float aaRatio,aaBlend,aaCut,aaTarget;
    unsigned written;
    bool aaOn;
    float semis,target,step,rampTarget,ratio,d,level,levelTarget;
    bool active,fresh;
    uint8_t state;
    // Splice in progress.
    float dNew,fadePos,fadeInc,rho;
    bool pair;
    float dPair,wMain,wPair;
    // Correlation search in progress.
    bool up;
    int chunk,sLo,count,next,prefer,bestS;
    uint32_t kr0;
    float refEnergy,energy,bestScore;
    // Onset handling.
    bool onsetPending,onsetKnown;
    uint32_t onsetPos,lastOnset;
    unsigned splices,onsetSplices;
} Voice;
typedef struct {
    Voice voice_[2];
    // Shared by both voices: at most one refines per chunk. Keep the
    // 1 KiB window copies off the DSP's 2 KiB stack.
    _Alignas(8) float refineX[2*kRefineHalf],refineY[2*(kRefineHalf+kRefine)];
    _Alignas(8) float ana_[2*kAna];
    float rise_[kRise],kernel_[kPhases+1][kTaps],fade_[kFadeTable+1];
    Biquad anaLp_;
    Svf hicut_[2];
    float hicutCut_,hicutTarget_;
    float rate_,chunkSmooth_,activeSmooth_;
    float onsetHp_,hpState_,fast_,slow_,fastRelease_,slowCoef_;
    int hold_,refractory_,glideChunks_;
    uint32_t write_;
    unsigned onsets_;
    float dry_,dryTarget_,wet_,wetTarget_,spread_,spreadTarget_,out_,outTarget_,active_;
    bool started_,needReset_,hicutOn_,refined_;
    float hicutBlend_;
    int16_t cached_[COUNT];
} PitchState;
static PitchState dsp;

static void resetState(void);
static void resetVoice(Voice *v);
static void setParameters(const int16_t *values);
static void processChunk(float *left,float *right,unsigned n,bool enabled);
static float besselI0(float x);
static float levelGain(int16_t db);

static void biquad_tune(Biquad *f,float normalized,float q) {
    const float w=6.28318530718f*min(normalized,.49f),c=chr_cos(w),a=chr_sin(w)/(2.f*q);
    const float n=1.f/(1.f+a);
    f->b0=(1.f-c)*.5f*n;f->b1=(1.f-c)*n;f->b2=f->b0;f->a1=-2.f*c*n;f->a2=(1.f-a)*n;
}
static float biquad_process(Biquad *f,float x) {
    const float y=f->b0*x+f->z1;f->z1=f->b1*x-f->a1*y+f->z2;f->z2=f->b2*x-f->a2*y;return y;
}
static void biquad_flush(Biquad *f) { if(below(f->z1,1e-20f))f->z1=0; if(below(f->z2,1e-20f))f->z2=0; }
static void biquad_clear(Biquad *f) { f->z1=f->z2=0; }
// Trapezoidal state-variable low-pass per Zavalishin and Simper, as upstream.
static void svf_tune(Svf *f,float normalized,float q) {
    const float g=chr_tan(3.14159265359f*min(normalized,.49f));
    f->k=1.f/q;f->a1=1.f/(1.f+g*(g+f->k));f->a2=g*f->a1;f->a3=g*f->a2;
}
static float svf_process(Svf *f,float x) {
    const float v3=x-f->ic2,v1=f->a1*f->ic1+f->a2*v3,v2=f->ic2+f->a2*f->ic1+f->a3*v3;
    f->ic1=2.f*v1-f->ic1;f->ic2=2.f*v2-f->ic2;return v2;
}
static void svf_flush(Svf *f) { if(below(f->ic1,1e-20f))f->ic1=0; if(below(f->ic2,1e-20f))f->ic2=0; }
static void svf_clear(Svf *f) { f->ic1=f->ic2=0; }

enum { kCorrLen=2*kRefineHalf };

// Preserve the source's prefix sum, retaining only indices a lag can query.
#if defined(__clang__)
__attribute__((minsize))
#endif
__attribute__((noinline))
static void buildRefinePrefix(const float *y,float *head,float *tail) {
    enum { len=kCorrLen,span=len+2*kRefine };
    head[0]=0.f;
    for(int j=0;j<2*kRefine;++j)head[j+1]=head[j]+y[j]*y[j];
    float prefix=head[2*kRefine];
    for(int j=2*kRefine;j<len;++j)prefix+=y[j]*y[j];
    tail[0]=prefix;
    for(int j=len;j<span;++j)tail[j-len+1]=tail[j-len]+y[j]*y[j];
}

static void refineCorr(const Voice *v,const float *x,const float *y,
                       const float *head,const float *tail,float refE,float *rho,bool *done,int i) {
    if(done[i])return;
    const int o=v->up?2*kRefine-i:i;
    float c0=0,c1=0;
    for(int j=0;j<kCorrLen;j+=2) { c0+=x[j]*y[o+j];c1+=x[j+1]*y[o+j+1]; }
    const float e=max(0.f,tail[o]-head[o]);
    rho[i]=e>1e-12f?(c0+c1)/chr_sqrt(refE*e):0.f;done[i]=true;
}

// Samples until a tap at distance x runs out of room, or until that
// incoming tap would require an immediate emergency splice after a fade.
static inline float tap_room(float r,float x) {
    return r>1.f?(x-12.f)/(r-1.f):(kFar-8.f-x)/(1.f-r);
}
static inline float tap_useful(float r,float x) {
    return r>1.f?(x-(r-1.f)*(kEmergencyFade+kChunk)-12.f)/(r-1.f):(kMaxDistance-x)/(1.f-r);
}

static void pitch_init(float rate, float *history) {
  memset(&dsp,0,sizeof dsp);
  dsp.needReset_=true;
  dsp.dry_=dsp.dryTarget_=dsp.wet_=dsp.wetTarget_=dsp.out_=dsp.outTarget_=dsp.active_=1.f;
  dsp.hicutCut_=dsp.hicutTarget_=.4f;
  dsp.anaLp_.b0=1.f;
  for(unsigned f=0;f<2;++f) {
    dsp.hicut_[f].a1=1.f;
    for(unsigned j=0;j<3;++j)dsp.voice_[f].aa[j].a1=1.f;
    dsp.voice_[f].aaCut=dsp.voice_[f].aaTarget=.4f;
    dsp.voice_[f].rampTarget=1e9f;dsp.voice_[f].ratio=1.f;dsp.voice_[f].d=kDownMin;
    dsp.voice_[f].wMain=1.f;dsp.voice_[f].bestScore=-1e9f;
  }
  dsp.voice_[0].buf=history;dsp.voice_[1].buf=history+kSize+kTaps;
  dsp.rate_=rate;
  for(unsigned p=0;p<=kPhases;++p) {
    const float mu=((float)(p))/kPhases;
    float sum=0;
    for(unsigned k=0;k<kTaps;++k) {
      const float t=((float)(k))-3.f-mu;
      const float x=.9f*t;   // 2 fc t with fc = 0.45
      const float sinc=chr_fabs(x)<1e-6f?1.f:chr_sin(3.14159265359f*x)/(3.14159265359f*x);
      const float u=t/4.f, arg=1.f-u*u;
      const float w=arg<=0?0.f:besselI0(5.f*chr_sqrt(arg))/besselI0(5.f);
      dsp.kernel_[p][k]=sinc*w;sum+=dsp.kernel_[p][k];
    }
    for(unsigned k=0;k<kTaps;++k)dsp.kernel_[p][k]/=sum;
  }
  for(unsigned i=0;i<=kFadeTable;++i) {
    const float s=chr_sin(1.57079632679f*i/kFadeTable);
    dsp.fade_[i]=s*s;
  }
  dsp.chunkSmooth_=1.f-chr_exp(-((float)(kChunk))/(.01f*rate));
  dsp.activeSmooth_=1.f-chr_exp(-((float)(kChunk))/(.004f*rate));
  biquad_tune(&dsp.anaLp_,2000.f/rate,.7071f);
  dsp.onsetHp_=1.f-chr_exp(-6.28318530718f*1500.f/rate);
  dsp.fastRelease_=chr_exp(-1.f/(.010f*rate));
  dsp.slowCoef_=1.f-chr_exp(-1.f/(.050f*rate));
  dsp.refractory_=((int)(.060f*rate));
  for(unsigned i=0;i<COUNT;++i)dsp.cached_[i]=32767;
  dsp.started_=false;dsp.needReset_=true;
  for(unsigned vi=0;vi<2;++vi) { dsp.voice_[vi].active=false;dsp.voice_[vi].fresh=true; }
  setParameters(defaults);
  resetState();dsp.needReset_=false;
}

static void setParameters(const int16_t *values) {
  int16_t p[COUNT];
  for(unsigned i=0;i<COUNT;++i)p[i]=max(minimum[i],min(maximum[i],values[i]));
  // PITCH + BEND is limited to the +-2 octaves the splice ranges are
  // sized for (the delay line holds the jumps up to +24).
  const float bend=p[BEND_ON]?p[BEND]:0.f;
  dsp.voice_[0].target=max(-kMaxShift,min(kMaxShift,p[PITCH_A]+.01f*p[FINE_A]+bend));
  dsp.voice_[1].target=max(-kMaxShift,min(kMaxShift,p[PITCH_B]+.01f*p[FINE_B]+bend));
  if(p[GLIDE]!=dsp.cached_[GLIDE]) {
    dsp.glideChunks_=max(1,((int)(p[GLIDE]*.001f*dsp.rate_/kChunk+.5f)));
    for(unsigned vi=0;vi<2;++vi)dsp.voice_[vi].rampTarget=1e9f;   // a glide under way takes the new time
  }
  if(p[LEVEL_A]!=dsp.cached_[LEVEL_A])dsp.voice_[0].levelTarget=levelGain(p[LEVEL_A]);
  if(p[LEVEL_B]!=dsp.cached_[LEVEL_B])dsp.voice_[1].levelTarget=levelGain(p[LEVEL_B]);
  if(p[MIX]!=dsp.cached_[MIX]) {
    const float m=p[MIX]*.01f;
    dsp.dryTarget_=min(1.f,2.f*(1.f-m));dsp.wetTarget_=min(1.f,2.f*m);
  }
  if(p[SPREAD]!=dsp.cached_[SPREAD])dsp.spreadTarget_=p[SPREAD]*.01f;
  if(p[HICUT]!=dsp.cached_[HICUT]) {
    // OFF bypasses the filter, crossfaded over ~1.3 ms (a CC or a reset
    // can jump straight from a low cutoff to OFF); other changes glide.
    const bool on=p[HICUT]<kHicutOff;
    if(on)dsp.hicutTarget_=min(((float)(p[HICUT])),.45f*dsp.rate_)/dsp.rate_;
    if(on && !dsp.hicutOn_ && dsp.hicutBlend_<=0.f) {   // from OFF: start at the new cutoff, from rest
      for(unsigned fi=0;fi<2;++fi)svf_clear(&dsp.hicut_[fi]);
      dsp.hicutCut_=dsp.hicutTarget_;for(unsigned fi=0;fi<2;++fi)svf_tune(&dsp.hicut_[fi],dsp.hicutCut_,.7071f);
    }
    dsp.hicutOn_=on;
  }
  if(p[LEVEL]!=dsp.cached_[LEVEL])dsp.outTarget_=chr_pow(10.f,p[LEVEL]*.05f);
  // Until audio runs, start at the restored settings (no glide at boot).
  if(!dsp.started_) {
    for(unsigned vi=0;vi<2;++vi) { dsp.voice_[vi].semis=dsp.voice_[vi].target;dsp.voice_[vi].level=dsp.voice_[vi].levelTarget; }
    dsp.dry_=dsp.dryTarget_;dsp.wet_=dsp.wetTarget_;dsp.spread_=dsp.spreadTarget_;dsp.out_=dsp.outTarget_;dsp.hicutBlend_=dsp.hicutOn_?1.f:0.f;
    if(dsp.hicutOn_) { dsp.hicutCut_=dsp.hicutTarget_;for(unsigned fi=0;fi<2;++fi)svf_tune(&dsp.hicut_[fi],dsp.hicutCut_,.7071f); }
  }
  for(unsigned i=0;i<COUNT;++i)dsp.cached_[i]=p[i];
}

static void pitch_process(float *left,float *right,unsigned count,bool enabled) {
  if(!dsp.started_) { dsp.active_=enabled?1.f:0.f;dsp.started_=true; }
  for(unsigned offset=0;offset<count;offset+=kChunk)
    processChunk(left+offset,right+offset,min((unsigned)kChunk,count-offset),enabled);
}

static bool glideCutoff(float *cut,float target) {
  if(*cut==target)return false;
  const float ratio=target/ *cut;
  *cut=(ratio>.999f&&ratio<1.001f)?target:*cut*chr_pow(ratio,.4f);
  return true;
}
static float besselI0(float x) {
  float sum=1,term=1;
  for(int k=1;k<20;++k) { const float h=x/(2.f*k);term*=h*h;sum+=term; }
  return sum;
}
static float levelGain(int16_t db) { return db<=kLevelOff?0.f:chr_pow(10.f,db*.05f); }
static float sanitize(float x) { return clampFinite(x,-8.f,8.f,0.f); }
static float fadeLength(float r) {
  const float k=chr_fabs(r-1.f);
  return max((float)to441(160),min((float)to441(960),(float)to441(480)/max(k,1e-3f)));
}
static int minJump(float r,float fade) {
  return max(kMinJump,((int)(chr_fabs(r-1.f)*(fade+kLead)))+32);
}
// Lowest distance at which an up-shifting voice starts a splice: the old
// tap must not reach the write head before its fade-out ends.
static float upFloor(float r,float fade) { return max(((float)(kDownMin)),(r-1.f)*(fade+kChunk)+24.f); }
static int preroll(float r) { return to441(96)+((int)(r*kOnsetFade*.5f)); }
// Distance at which an up-shifting voice should play a detected attack:
// the following splices can then jump back by at least minJump and still
// land kAttackGuard after it.
static float attackDistance(float r) {
  const float fade=fadeLength(r);
  return upFloor(r,fade)+(r-1.f)/r*(kAttackGuard+minJump(r,fade)+preroll(r)+4)+32.f;
}

// Use whole sample stores instead of the overlay runtime's byte memset.
__attribute__((noinline)) static void clearFloats(float *dst,unsigned n) {
  for(unsigned i=0;i<n;++i)dst[i]=0.f;
}

static void resetState(void) {
  // Inactive voices are cleared when they start; this keeps the clearing
  // on re-enable (in the audio callback) to the voices in use.
  dsp.write_=0;   // positions are compared as modular differences
  for(unsigned vi=0;vi<2;++vi)if(dsp.voice_[vi].active)resetVoice(&dsp.voice_[vi]);
  clearFloats(dsp.ana_,2*kAna);
  biquad_clear(&dsp.anaLp_);
  for(unsigned fi=0;fi<2;++fi)svf_clear(&dsp.hicut_[fi]);
  dsp.hpState_=dsp.fast_=dsp.slow_=0;dsp.hold_=0;
  clearFloats(dsp.rise_,kRise);
}
static void resetVoice(Voice *v) {
  // Invalidate instead of clearing 16 KiB in a real-time callback.
  v->firstWrite=dsp.write_;v->valid=0;
  for(unsigned fi=0;fi<3;++fi)svf_clear(&v->aa[fi]);
  v->aaRatio=0;v->aaOn=false;v->aaBlend=0;v->written=0;v->state=Idle;v->onsetPending=v->onsetKnown=false;
  v->semis=v->target;v->step=0;v->rampTarget=1e9f;
  // The cleared line fades in (kRampIn): start at the current LEVEL, not a
  // gain left from before a bypass (a voice coming back from OFF is set to
  // 0 by the caller and fades in).
  v->level=v->levelTarget;
  v->ratio=chr_exp2(v->semis*(1.f/12.f));
  v->d=v->ratio>1.f?upFloor(v->ratio,fadeLength(v->ratio))+minJump(v->ratio,fadeLength(v->ratio))*.5f:((float)(kDownMin));
  v->d=min(v->d,((float)(kMaxDistance)));
}

static float read(const Voice *v,uint32_t base,float dist) {
  // Distances are clamped to [5,kFar]. Round once towards +infinity;
  // the residue is the forward phase from the older integer tap.
  const float whole=__builtin_ceilf(dist);
  const uint32_t i0=base-(uint32_t)whole;
  const float mu=whole-dist;
  const float ph=mu*kPhases;
  const int pi=(int)ph;  // mu < 1 and kPhases is a power of two
  const float pf=ph-pi;
  const float *c0=dsp.kernel_[pi],*c1=dsp.kernel_[pi+1];
  const uint32_t start=i0-3u;
  const float *s=v->buf+(start&kMask);
  float initial[kTaps];
  if(v->valid<kSize && (v->valid<kTaps || start-v->firstWrite>v->valid-kTaps)) {
    // Entire window precedes the first valid sample (modulo 2^32).
    const uint32_t offset=start-v->firstWrite;
    if(offset>=v->valid && offset<=UINT32_MAX-(kTaps-1u))return 0.f;
    for(unsigned k=0;k<kTaps;++k)initial[k]=(start+k-v->firstWrite<v->valid)?s[k]:0.f;
    s=initial;
  }
  float a0=0,a1=0;
  // Octave shifts often land exactly on polyphase table entries.
  if(pf==0.f) {
    for(unsigned k=0;k<kTaps;k+=2) {
      a0+=s[k]*c0[k];a1+=s[k+1]*c0[k+1];
    }
    return a0+a1;
  }
  for(unsigned k=0;k<kTaps;k+=2) {
    a0+=s[k]*(c0[k]+pf*(c1[k]-c0[k]));
    a1+=s[k+1]*(c0[k+1]+pf*(c1[k+1]-c0[k+1]));
  }
  return a0+a1;
}

static void tuneAntiAlias(Voice *v) {
  static const float q[3]={.51763809f,.70710678f,1.93185165f};
  for(unsigned i=0;i<3;++i)svf_tune(&v->aa[i],v->aaCut,q[i]);
}
static void designAntiAlias(Voice *v,float r) {
  // 6th-order Butterworth at 0.40 fs / r. Voices at or below unison are
  // not filtered; switching crossfades over one chunk (see the writer).
  // While on, the cutoff glides to a new ratio (see glideCutoff).
  v->aaRatio=r;
  const bool on=r>1.f+1e-4f;
  v->aaTarget=.40f/max(r,1.f);
  if(on && !v->aaOn) { for(unsigned fi=0;fi<3;++fi)svf_clear(&v->aa[fi]);v->aaBlend=0;v->aaCut=v->aaTarget;tuneAntiAlias(v); }
  v->aaOn=on;
}

static void updateRatio(Voice *v) {
  if(v->target!=v->rampTarget) { v->rampTarget=v->target;v->step=(v->target-v->semis)/dsp.glideChunks_; }
  if(v->semis!=v->target) {
    v->semis+=v->step;
    if((v->step>0&&v->semis>=v->target)||(v->step<=0&&v->semis<=v->target))v->semis=v->target;
    v->ratio=chr_exp2(v->semis*(1.f/12.f));
  }
  // resetVoice already seeded ratio. Reuse it once the glide settles.
  const float aaRatio=v->semis==v->target?v->ratio:max(v->ratio,chr_exp2(v->target*(1.f/12.f)));
  if(chr_fabs(aaRatio-v->aaRatio)>1e-4f*aaRatio)designAntiAlias(v,aaRatio);
  if(v->aaOn && glideCutoff(&v->aaCut,v->aaTarget))tuneAntiAlias(v);
}

static void startFade(Voice *v,float dNew,float rho,float length) {
  v->dNew=max(5.f,min(((float)(kFar)),dNew));
  v->rho=max(0.f,min(1.f,rho));
  v->fadePos=0;v->fadeInc=1.f/length;v->state=Fading;v->pair=false;++v->splices;
}
// Gains of a fade at position x for correlation rho: Hann-shaped and
// power-complementary (a^2 + b^2 + 2 rho a b = 1).
static void fadeGains(float x,float rho,float *out,float *in) {
  const float t=x*kFadeTable;
  const int ti=min(((int)(t)),((int)(kFadeTable))-1);
  const float fin=dsp.fade_[ti]+(t-ti)*(dsp.fade_[ti+1]-dsp.fade_[ti]);
  const float fout=1.f-fin;   // sin^2 + cos^2 = 1
  const float k=1.f/chr_sqrt(fin*fin+fout*fout+2.f*rho*fin*fout);
  *out=k*fout;*in=k*fin;
}

// Coarse search set-up. All positions are absolute sample counts.
static bool startSearch(Voice *v,bool up) {
  const float r=v->ratio,fade=fadeLength(r);
  const int jump=minJump(r,fade);
  // Below zero only after a sudden upward jump (the emergency check then
  // takes over before the splice).
  const float dSplice=max(0.f,v->d+(1.f-r)*kSearchChunks*kChunk);
  uint32_t p1=dsp.write_+kSearchChunks*kChunk-((uint32_t)(dSplice+.5f));
  // The coarse reference reaches kWin*kDec/2 past p1 and must already be
  // written. After a sudden upward jump (BEND with GLIDE 0, an attack
  // move) the predicted splice point is closer than that: use the latest
  // complete window instead (the refine aligns to the actual position).
  const int ahead=((int)(p1+kWin*kDec/2+8u-dsp.write_));
  if(ahead>0)p1-=((uint32_t)(ahead));
  // The nominal range [jump, jump+kSearchWidth] is searched with kEdge to
  // spare on both sides: a period multiple just outside it would otherwise
  // lose to the edge candidate (which then cannot be refined onto it).
  // A slightly shorter jump is fine: the fade shortens to fit.
  const int nominal=(jump+kDec-1)&~(kDec-1);
  int lo=max(kMinJump&~((int)(kDec-1)),nominal-kEdge),hi;
  if(up) {
    hi=min(nominal+kSearchWidth+kEdge,((int)(kMaxDistance-dSplice)));
    // Do not splice back into the first kAttackGuard samples of an attack
    // already played; take a shorter jump (and fade) if that is what fits.
    // An attack can lie ahead of the tap (negative) but never further than
    // the delay line either way: beyond, it is long past (or the counter
    // came round) and is forgotten.
    if(v->onsetKnown && p1-v->lastOnset+kSize>2*kSize)
      v->onsetKnown=false;
    if(v->onsetKnown) {
      const int sinceOnset=((int)(p1-v->lastOnset));
      const int limit=(sinceOnset-kAttackGuard)&~(kDec-1);
      if(sinceOnset>0 && limit<hi) {
        // If not even kMinJump fits (the tap reached the attack too close
        // to the write head to be moved first), the splice stays
        // unconstrained and the attack may repeat once: tiny jumps buy no
        // time and end in an uncorrelated emergency splice instead.
        if(limit>=lo)hi=limit;
        else if(limit>=kMinJump) { lo=kMinJump&~(kDec-1);hi=limit; }
      }
    }
    v->prefer=max(lo,nominal);
  } else {
    hi=min(nominal+kSearchWidth+kEdge,((int)(dSplice))-kDownMin);
  }
  hi&=~(kDec-1);
  if(hi<lo)return false;
  if(!up)v->prefer=min(hi,nominal+kSearchWidth);
  v->up=up;v->sLo=lo;v->count=(hi-lo)/kDec+1;v->next=0;v->chunk=0;
  v->bestScore=-1e9f;v->bestS=v->prefer;
  v->kr0=((p1-(kDec-1))/kDec)-kWin/2;
  float e=0;
  // Both halves of the analysis ring are updated together.
  const float *ref=dsp.ana_+(v->kr0&(kAna-1));
  for(unsigned j=0;j<kWin;++j) { const float x=ref[j];v->ref[j]=x;e+=x*x; }
  v->refEnergy=e;
  v->state=Searching;
  return true;
}

static void searchStep(Voice *v) {
  const int perChunk=(v->count+kSearchChunks-2)/(kSearchChunks-1);
  const int end=min(v->count,v->next+perChunk);
  const float silence=1e-9f*kWin;
  for(int i=v->next;i<end;++i) {
    const int s=v->sLo+((int)(kDec))*i;
    const uint32_t step=((uint32_t)(s))/kDec;
    const uint32_t k0=v->up?v->kr0-step:v->kr0+step;
    const float *a=dsp.ana_+(k0&(kAna-1));   // mirrored: kWin contiguous values
    if(i==0) { float e=0;for(unsigned j=0;j<kWin;++j)e+=a[j]*a[j];v->energy=e; }
    else if(v->up) v->energy=max(0.f,v->energy+a[0]*a[0]-a[kWin]*a[kWin]);
    else { const float *o=dsp.ana_+((k0-1u)&(kAna-1));v->energy=max(0.f,v->energy+a[kWin-1]*a[kWin-1]-o[0]*o[0]); }
    float c0=0,c1=0,c2=0,c3=0;
    for(unsigned j=0;j<kWin;j+=4) {
      c0+=v->ref[j]*a[j];c1+=v->ref[j+1]*a[j+1];c2+=v->ref[j+2]*a[j+2];c3+=v->ref[j+3]*a[j+3];
    }
    const float c=(c0+c1)+(c2+c3);
    const float norm=v->refEnergy*v->energy;
    const float rho=norm>silence*silence?c/chr_sqrt(norm):0.f;
    // The preference for short jumps only breaks near-ties: a stronger one
    // made an edge candidate (rho ~0.95) beat the true period multiple
    // one period away at some pitches, misaligning every splice.
    const float score=rho-kJumpBias*chr_fabs(((float)(s-v->prefer)))*(1.f/kSearchWidth);
    if(score>v->bestScore) { v->bestScore=score;v->bestS=s; }
  }
  v->next=end;
}

// The overlay's generic memcpy is a byte loop. Copy whole float samples,
// splitting only once on wrap. Keep invalid startup taps zero-filled.
__attribute__((noinline)) static void copyRing(const Voice *v,float *restrict to,uint32_t from,unsigned n) {
  if(v->valid<kSize && (v->valid<n || from-v->firstWrite>v->valid-n)) {
    for(unsigned i=0;i<n;++i)to[i]=(from+i-v->firstWrite<v->valid)?v->buf[(from+i)&kMask]:0.f;
    return;
  }
  const unsigned at=from&kMask,first=min(n,kSize-at);
  const float *src=v->buf+at;
  for(unsigned i=0;i<first;++i)to[i]=src[i];
  if(first<n)for(unsigned i=0;i<n-first;++i)to[first+i]=v->buf[i];
}

static void finishSearch(Voice *v) {
  const float r=v->ratio;
  const uint32_t p=dsp.write_-((uint32_t)(((int)(v->d))));
  float best=((float)(v->bestS)),bestRho=0;
  // Contiguous copies: the reference window and the span the refine lags
  // cover, so the inner loops need no index masking.
  enum { len=2*kRefineHalf, span=len+2*kRefine };
  float *const x=dsp.refineX,*const y=dsp.refineY;
  const uint32_t q0=(v->up?p-((uint32_t)(v->bestS+kRefine)):p+((uint32_t)(v->bestS-kRefine)))-kRefineHalf;
  copyRing(v,x,p-kRefineHalf,len);copyRing(v,y,q0,span);
  float refE=0;
  for(int j=0;j<len;++j)refE+=x[j]*x[j];
  // The reference window must lie behind the write head (it may not right
  // after a sudden upward jump): then the coarse lag is used as it is.
  if(refE>1e-9f*kRefineHalf && v->d>=kRefineHalf+8) {
    // Offset o reads y[o..o+len): lag bestS+kRefine-o (up) or
    // bestS-kRefine+o (down). Energies from a running sum of squares.
    // Only the start and end of each candidate's window are queried.
    // Keep their two short slices, with the original accumulation order.
    float head[2*kRefine+1],tail[2*kRefine+1];
    buildRefinePrefix(y,head,tail);
    float rho[2*kRefine+1];
    bool done[2*kRefine+1]={0};
    // Every second lag first, then the neighbours of the best one.
    int top=0;
    for(int i=0;i<=2*kRefine;i+=2) { refineCorr(v,x,y,head,tail,refE,rho,done,i);if(rho[i]>rho[top])top=i; }
    const int nearby[2]={top-1,top+1};
    for(unsigned n=0;n<2;++n) {
      const int i=nearby[n];
      if(i>=0&&i<=2*kRefine) { refineCorr(v,x,y,head,tail,refE,rho,done,i);if(rho[i]>rho[top])top=i; }
    }
    if(top>0)refineCorr(v,x,y,head,tail,refE,rho,done,top-1);
    if(top<2*kRefine)refineCorr(v,x,y,head,tail,refE,rho,done,top+1);
    // Parabolic peak: the lag lands within a fraction of a sample of a
    // whole number of periods, so repeated splices do not wander in phase.
    float frac=0;
    if(top>0&&top<2*kRefine) {
      const float a=rho[top-1],b=rho[top],c=rho[top+1],den=a-2.f*b+c;
      if(den<-1e-6f)frac=max(-.5f,min(.5f,.5f*(a-c)/den));
    }
    best=v->bestS+top-kRefine+frac;bestRho=rho[top];
  }
  const float dNew=v->up?v->d+best:v->d-best;
  if(dNew<16.f||dNew>kSize-64.f) { v->state=Idle;return; }
  // A ratio raised during the search: shorten the fade so the old tap
  // still ends it behind the write head.
  float length=fadeLength(r);
  // A short jump (past an attack, or into the search margin) leaves less
  // time before the next splice.
  length=min(length,best/chr_fabs(r-1.f)-kLead-kChunk);
  if(r>1.f)length=min(length,(v->d-12.f)/(r-1.f));
  length=max(((float)(kChunk)),length);
  startFade(v,dNew,bestRho,length);
}

// A detected attack (see the header).
static void handleOnset(Voice *v) {
  const float r=v->ratio;
  if(chr_fabs(r-1.f)<.05f) { v->onsetPending=false;return; }
  if(v->state==Fading && v->pair)return;   // a short attack fade is running: wait
  const int pre=preroll(r);
  // Distance of the point just before the attack, now.
  const float onset=((float)(((int)(dsp.write_-(v->onsetPos-((uint32_t)(pre)))))));
  if(onset<24.f)return;
  v->onsetPending=false;v->onsetKnown=true;v->lastOnset=v->onsetPos;
  // Mid-fade, the incoming tap is the one that will play the attack.
  const float playing=v->state==Fading?v->dNew:v->d;
  if(onset>kMaxDistance || playing<=onset+8.f)return;   // already past it (or too late)
  float target=onset,length=kOnsetFade;
  if(r>1.f) {
    // The tap approaches the write head: choose a distance from which it
    // reaches the attack with room for the splices after it to land
    // past the attack (attackDistance), then jump there before the old
    // tap gets to the attack.
    const float reach=attackDistance(r);
    // Never land past the start of the attack (a late detection of a
    // small shift would otherwise cut its leading edge).
    target=min(((float)(kMaxDistance)),max(onset,r*reach-(r-1.f)*onset));
    if(chr_fabs(playing-target)<64.f)return;   // close enough already
    if(playing<target) {
      // Backward jump in the old note: finish it before the attack.
      length=min(2.f*kOnsetFade,.9f*(playing-onset)/r);
      if(length<kChunk)return;
    }
  }
  if(v->state==Fading) {
    float a,b;fadeGains(v->fadePos,v->rho,&a,&b);
    const float dPair=v->dNew;
    startFade(v,target+(v->d-chr_floor(v->d)),0.f,length);
    v->pair=true;v->dPair=dPair;v->wMain=a;v->wPair=b;
  } else {
    if(v->state==Searching)v->state=Idle;
    startFade(v,target+(v->d-chr_floor(v->d)),0.f,length);
  }
  ++v->onsetSplices;
}

// The ratio can jump during a fade (BEND with GLIDE 0, a CC). If only the
// incoming tap would run into the write head (or the far end), the fade
// turns back to the outgoing one; otherwise it ends before a tap gets
// there. A voice still out of range afterwards takes the emergency splice.
static void keepFadeInRange(Voice *v) {
  const float r=v->ratio;
  if(r==1.f)return;
  // Samples until a tap at distance x reaches the head (r>1) or the end.
  // ... or, for the incoming tap, the point where it would need an
  // emergency splice right after the fade.
  const float remaining=(1.f-v->fadePos)/v->fadeInc;
  const bool inDanger=tap_useful(r,v->dNew)<remaining;
  const bool outDanger=tap_room(r,v->d)<remaining||(v->pair&&tap_room(r,v->dPair)<remaining);
  if(inDanger && !outDanger && !v->pair) {
    const float old=v->d;v->d=v->dNew;v->dNew=old;v->fadePos=1.f-v->fadePos;   // same gains, mirrored
  }
  float shortest=min(tap_room(r,v->d),tap_room(r,v->dNew));
  if(v->pair)shortest=min(shortest,tap_room(r,v->dPair));
  const float left=(1.f-v->fadePos)/v->fadeInc;
  if(shortest<left)v->fadeInc=(1.f-v->fadePos)/max(((float)(kChunk)),shortest)+1e-6f;
}

static void control(Voice *v) {
  const float r=v->ratio;
  if(v->onsetPending)handleOnset(v);
  if(v->state==Fading) { keepFadeInRange(v);return; }
  const float fade=fadeLength(r);
  // Emergency: the tap would overrun the write head or fall off the end
  // (only after a sudden large ratio change).
  if(r>1.f && v->d<(r-1.f)*(kEmergencyFade+kChunk)+12.f) {
    startFade(v,upFloor(r,fade)+minJump(r,fade),0.f,kEmergencyFade);return;
  }
  if(r<1.f && v->d>kMaxDistance) { startFade(v,kDownMin,0.f,kEmergencyFade);return; }
  if(v->state==Searching) {
    if((v->up&&r<=1.f)||(!v->up&&r>=1.f)) { v->state=Idle;return; }
    if(v->chunk+1<kSearchChunks) { ++v->chunk;searchStep(v); }
    else if(dsp.refined_ && v->chunk<kSearchChunks) ++v->chunk;   // the other voice refined here: next chunk
    else { dsp.refined_=true;finishSearch(v); }
    return;
  }
  if(r>1.0001f) {
    if(v->d<=upFloor(r,fade)+(r-1.f)*kSearchChunks*kChunk)startSearch(v,true);
  } else if(r<.9999f) {
    if(v->d>=kDownMin+minJump(r,fade)+kSearchWidth+kEdge+(1.f-r)*kSearchChunks*kChunk)startSearch(v,false);
  }
}

static void renderVoice(Voice *v,float *out,unsigned n,uint32_t base) {
  const float step=1.f-v->ratio;
  for(unsigned i=0;i<n;++i) {
    const uint32_t b=base+i;
    if(v->state==Fading) {
      float a,g;fadeGains(v->fadePos,v->rho,&a,&g);
      float old=read(v,b,v->d);
      if(v->pair) {
        old=v->wMain*old+v->wPair*read(v,b,v->dPair);
        v->dPair=max(5.f,min(((float)(kFar)),v->dPair+step));
      }
      out[i]=a*old+g*read(v,b,v->dNew);
      v->dNew=max(5.f,min(((float)(kFar)),v->dNew+step));
      v->fadePos+=v->fadeInc;
      if(v->fadePos>=1.f-1e-6f) { v->d=v->dNew;v->state=Idle;v->pair=false; }
      else v->d+=step;
    } else {
      out[i]=read(v,b,v->d);
      v->d+=step;
    }
    v->d=max(5.f,min(((float)(kFar)),v->d));
  }
}

static void processChunk(float *left,float *right,unsigned n,bool enabled) {
  const float activeTarget=enabled?1.f:0.f;
  if(!enabled && dsp.active_<1e-3f) {
    // Faded to -60 dB (~28 ms): dry, no work. Bad samples are still
    // zeroed, as while running (the chain leaves that to this DSP).
    dsp.active_=0;dsp.needReset_=true;
    for(unsigned i=0;i<n;++i) {
      if(!chr_finite(left[i]))left[i]=0;
      if(!chr_finite(right[i]))right[i]=0;
    }
    return;
  }
  if(dsp.needReset_) { resetState();dsp.needReset_=false; }
  float mono[kChunk],in[2][kChunk];
  for(unsigned i=0;i<n;++i) {
    in[0][i]=sanitize(left[i]);in[1][i]=sanitize(right[i]);
    mono[i]=.5f*(in[0][i]+in[1][i]);
  }
  // Analysis: 2 kHz low-pass, 8x decimation into a mirrored ring; onsets.
  for(unsigned i=0;i<n;++i) {
    const float m=mono[i];
    const float lp=biquad_process(&dsp.anaLp_,m);
    const uint32_t t=dsp.write_+i;
    if((t&(kDec-1))==kDec-1) { const uint32_t k=(t/kDec)&(kAna-1);dsp.ana_[k]=dsp.ana_[k+kAna]=lp; }
    dsp.hpState_+=dsp.onsetHp_*(m-dsp.hpState_);
    const float e=chr_fabs(m-dsp.hpState_);
    const float prevSlow=dsp.slow_;
    dsp.fast_=max(e,dsp.fast_*dsp.fastRelease_);
    dsp.slow_+=dsp.slowCoef_*(dsp.fast_-dsp.slow_);
    if((t&3u)==3u)dsp.rise_[(t>>2)&(kRise-1)]=dsp.fast_;
    if(dsp.hold_>0)--dsp.hold_;
    else if(dsp.fast_>2.2f*prevSlow+.003f) {
      // Over a ringing note the detector fires late: walk back over the
      // contiguous rise, where the envelope stays above a level 40% of the
      // way from the trough of the last 10 ms to now.
      const uint32_t now=t>>2;
      float low=dsp.fast_;
      for(uint32_t k=now-kRiseHistory+2;k!=now;++k)low=min(low,dsp.rise_[k&(kRise-1)]);
      const float mark=low+.4f*(dsp.fast_-low);
      uint32_t k=now;
      for(unsigned back=0;back<kRiseHistory-2 && dsp.rise_[(k-1u)&(kRise-1)]>=mark;++back)--k;
      const uint32_t start=t-4u*(now-k)-kOnsetDelay;   // modular: safe across the wrap
      dsp.hold_=dsp.refractory_;++dsp.onsets_;
      for(unsigned vi=0;vi<2;++vi)if(dsp.voice_[vi].active) { dsp.voice_[vi].onsetPending=true;dsp.voice_[vi].onsetPos=start; }
    }
  }
  biquad_flush(&dsp.anaLp_);
  float voiceOut[2][kChunk];
  bool any=false;
  dsp.refined_=false;
  for(unsigned vi=0;vi<2;++vi) {
    Voice *v=&dsp.voice_[vi];
    if(!v->active) {
      if(v->levelTarget<=0.f) continue;
      resetVoice(v);v->active=true;
      if(dsp.started_ && !v->fresh)v->level=0;   // back from OFF: fade in (restored voices start at their level)
      v->fresh=false;
    }
    // The filter for this chunk follows the ratio (and glide target) set
    // by the last control step.
    updateRatio(v);
    float rampIn[kChunk];
    const float *src=mono;
    if(v->written<kRampIn) {
      for(unsigned i=0;i<n;++i)rampIn[i]=mono[i]*min(1.f,((float)(v->written+i))*(1.f/kRampIn));
      v->written+=n;src=rampIn;
    }
    // Write the mono input, anti-aliased for an up-shifting voice.
    // Crossfaded over one chunk. The filter's group delay (~3 samples at
    // 0.2 fs) enters the buffer as a small time shift: inaudible next to
    // the pitch change that switched it, and longer crossfades only spread
    // the shift into the correlation windows of the next splices.
    const float blendTarget=v->aaOn?1.f:0.f;
    if(v->aaOn || v->aaBlend>0.f) {
      const float b0=v->aaBlend,db=(blendTarget-b0)/n;
      for(unsigned i=0;i<n;++i) {
        float x=src[i];
        for(unsigned fi=0;fi<3;++fi)x=svf_process(&v->aa[fi],x);
        const float b=b0+db*(i+1);
        x=src[i]+b*(x-src[i]);
        const uint32_t k=(dsp.write_+i)&kMask;
        v->buf[k]=x;
        if(k<kTaps)v->buf[kSize+k]=x;
      }
      for(unsigned fi=0;fi<3;++fi)svf_flush(&v->aa[fi]);
      v->aaBlend=blendTarget;
    } else {
      for(unsigned i=0;i<n;++i) {
        const uint32_t k=(dsp.write_+i)&kMask;
        v->buf[k]=src[i];
        if(k<kTaps)v->buf[kSize+k]=src[i];
      }
    }
    v->valid=min((unsigned)kSize,v->valid+n);
    control(v);
    renderVoice(v,voiceOut[vi],n,dsp.write_);
    const float start=v->level;
    v->level+=(v->levelTarget-v->level)*dsp.chunkSmooth_;
    if(v->levelTarget<=0.f && v->level<1e-4f) { v->level=0;v->active=false; }
    if(v->level==start) {
      if(start!=1.f)for(unsigned i=0;i<n;++i)voiceOut[vi][i]*=start;
    } else {
      const float inc=(v->level-start)/n;
      for(unsigned i=0;i<n;++i)voiceOut[vi][i]*=start+inc*(i+1);
    }
    any=true;
  }
  if(!any)for(unsigned i=0;i<n;++i)voiceOut[0][i]=voiceOut[1][i]=0;
  else {
    if(!dsp.voice_[0].active)for(unsigned i=0;i<n;++i)voiceOut[0][i]=0;
    if(!dsp.voice_[1].active)for(unsigned i=0;i<n;++i)voiceOut[1][i]=0;
  }
  dsp.write_+=n;
  // Pan, HICUT, MIX, LEVEL, bypass ramp; gains move linearly per chunk.
  const float s0=dsp.spread_,d0=dsp.dry_,w0=dsp.wet_,o0=dsp.out_,a0=dsp.active_,h0=dsp.hicutBlend_;
  dsp.hicutBlend_=dsp.hicutOn_?min(1.f,dsp.hicutBlend_+.25f):max(0.f,dsp.hicutBlend_-.25f);
  if(dsp.hicutOn_ && glideCutoff(&dsp.hicutCut_,dsp.hicutTarget_))for(unsigned fi=0;fi<2;++fi)svf_tune(&dsp.hicut_[fi],dsp.hicutCut_,.7071f);
  const bool hicut=h0>0.f||dsp.hicutBlend_>0.f;
  dsp.spread_+=(dsp.spreadTarget_-dsp.spread_)*dsp.chunkSmooth_;
  dsp.dry_+=(dsp.dryTarget_-dsp.dry_)*dsp.chunkSmooth_;
  dsp.wet_+=(dsp.wetTarget_-dsp.wet_)*dsp.chunkSmooth_;
  dsp.out_+=(dsp.outTarget_-dsp.out_)*dsp.chunkSmooth_;
  dsp.active_+=(activeTarget-dsp.active_)*dsp.activeSmooth_;
  if(below(dsp.active_-activeTarget,1e-4f))dsp.active_=activeTarget;
  const float inv=1.f/n;
  for(unsigned i=0;i<n;++i) {
    const float t=(i+1)*inv;
    const float sp=s0+t*(dsp.spread_-s0),dg=d0+t*(dsp.dry_-d0),wg=w0+t*(dsp.wet_-w0),og=o0+t*(dsp.out_-o0),ag=a0+t*(dsp.active_-a0);
    const float a=voiceOut[0][i],b=voiceOut[1][i];
    float wl=a+(1.f-sp)*b,wr=(1.f-sp)*a+b;
    if(hicut) {
      const float hb=h0+t*(dsp.hicutBlend_-h0);
      wl+=hb*(svf_process(&dsp.hicut_[0],wl)-wl);wr+=hb*(svf_process(&dsp.hicut_[1],wr)-wr);
    }
    const float yl=og*(dg*in[0][i]+wg*wl),yr=og*(dg*in[1][i]+wg*wr);
    left[i]=in[0][i]+ag*(yl-in[0][i]);
    right[i]=in[1][i]+ag*(yr-in[1][i]);
  }
  for(unsigned fi=0;fi<2;++fi)svf_flush(&dsp.hicut_[fi]);
}

static void init(uint16_t *knob,uint16_t *tapTempo) {
    (void)knob;(void)tapTempo;
    pitch_init(AMPERO_SAMPLE_RATE,(float *)AMPERO_SDRAM);
}

static void process(float *data,uint16_t n,volatile uint16_t *knob,
                    uint8_t *bypassType,uint8_t *on,uint16_t *tapTempo,uint16_t *ext) {
    (void)bypassType;(void)tapTempo;(void)ext;
    int16_t p[COUNT];
    for(unsigned i=0;i<COUNT;++i) {
      const unsigned span=(unsigned)(maximum[i]-minimum[i]);
      p[i]=(int16_t)((int)min(span,knob[i])+minimum[i]);
    }
    setParameters(p);
    const bool enabled=*on!=0;
    while(n>=2) {
      const unsigned frames=min((unsigned)kChunk,(unsigned)n/2);
      float left[kChunk],right[kChunk];
      for(unsigned i=0;i<frames;++i) {left[i]=data[2*i];right[i]=data[2*i+1];}
      pitch_process(left,right,frames,enabled);
      for(unsigned i=0;i<frames;++i) {data[2*i]=left[i];data[2*i+1]=right[i];}
      data+=2*frames;n-=2*frames;
    }
}

AMPERO_EFFECT(init,process);
