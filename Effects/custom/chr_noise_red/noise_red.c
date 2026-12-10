/* C11 translation of lucuha/nts1_noise-reduction's Chlorine Multi port.
 * Pinned lucuha/luchlorine 6025719a175131914e2b540b6be9b3261b01bc69.
 * Preserve the upstream notices under this directory. */
#include "ampero_effect.h"
#include "effect_math.h"
#include <stdbool.h>
#include <stddef.h>
typedef struct { float a1,a2,a3,k; } Svf;
typedef struct { float lp,bp; } Out;
typedef struct { float reduction,sensitivity,releaseMs,outputDb,mix,attackMs,holdMs,hysteresisDb,thresholdDb; bool adaptive; unsigned stereo; } Parameters;
enum { kBands=8,kChannels=2,kChunk=16,kLearnSubwindows=5,kRiseSubwindows=4,kRiseFirstBand=5 };
static const float kPeakStep = 2e-4f, kPeakReference = 1.5848932f /* +2dB */, kQuietMargin = 2.5f,
    kSilenceRatio = .01f /* -20dB */, kAdaptRange = 16.f /* +-12dB */,
    kRiseMargin = 1.2589254f /* +1dB */, kSlowRiseCeiling = 1.4125375f /* +1.5dB */, kRiseAgreement = 1.5848932f /* 2dB */, kShapeTolerance = 1.4125375f /* 1.5dB */, kDepthSpan = 1.4125375f /* +1.5dB */, kAttackBoostStart = 1.f, kReopenSkip = 1.4125375f /* +1.5dB */, kAttackBoostMax = 8.f;
static struct {
  Parameters params_;Svf xo_[7];float band_[2][8][kChunk],bandGain_[2][8][kChunk],detector_[2][8][kChunk];float xoState_[2][7][4],apState_[2][7][2];
  float sampleRate_,envelope_[2][8],learnEstimate_[8],learnPeak_[8],peakRatio_[8],noisePower_[8],learnedPower_[8],gain_[2][8],threshold_[8],closeThreshold_[8],closedGain_[8],boostScale_[8],noisePeak_[8],quietThreshold_[8];float windowMin_[8],windowSum_[8],minRef_[8],shapeRef_[8],learnMin_[8][kLearnSubwindows],learnShape_[8][kLearnSubwindows],riseFactor_,riseScale_;uint32_t riseCount_,windowCount_,subwindowSamples_,learnSubwindow_;
  uint32_t quiet_[2][8],hold_[2][8],reopen_[2][8];bool open_[2][8];
  float reductionTarget_,reduction_,sensitivityTarget_,sensitivity_,releaseTarget_,releaseRate_,outputTarget_,outputGain_,mixTarget_,mix_,attackTarget_,attackRate_,paramRate_,envAttack_,envRelease_,bypassStep_,bypassWet_,hystRatio_,thresholdRatio_,adaptRate_,adaptSlowRate_;
  uint32_t reopenSamples_,learnSamples_,learnCount_,holdSamples_,adaptHold_;bool learning_,learned_,hasProfile_,bypassTarget_;
  float left[kChunk],right[kChunk];
  bool learnOn;
  uint16_t knobs[12];
} st;

static float safe(float x) { return __builtin_isfinite(x) ? am_clampf(x,-16,16) : 0; }
static Svf svf_make(float hz,float sr)
{
    const float a=AM_PI*hz/sr,g=am_sinf(a)/am_cosf(a);
    const float k=1.41421356f,a1=1/(1+g*(g+k));
    return (Svf){a1,g*a1,g*g*a1,k};
}
static Out svf_tick(Svf f,float *z,float x)
{
    const float v3=x-z[1],bp=f.a1*z[0]+f.a2*v3,lp=z[1]+f.a2*z[0]+f.a3*v3;
    z[0]=2*bp-z[0]; z[1]=2*lp-z[1];
    return (Out){lp,bp};
}
static void svf_tick2(Svf f,float *zl,float l,Out *ol,float *zr,float r,Out *orr)
{
    *ol=svf_tick(f,zl,l); *orr=svf_tick(f,zr,r);
}
static float timeRate(float ms)
{
    /* The generic exp approximation followed by 1-exp(-x) is inaccurate
     * near unity. Direct -expm1(-x) series, x <= 0.023 at 44.1 kHz. */
    const float x=1000.f/(ms*st.sampleRate_);
    return x*(1.f+x*(-.5f+x*(1.f/6.f-x/24.f)));
}

static void updateTargets(const Parameters *p){st.reductionTarget_=p->reduction;st.sensitivityTarget_=p->sensitivity;st.releaseTarget_=timeRate(p->releaseMs);st.outputTarget_=am_db_to_gain(p->outputDb);st.mixTarget_=p->mix;st.attackTarget_=timeRate(p->attackMs);st.holdSamples_=(uint32_t)(.001f*p->holdMs*st.sampleRate_+.5f);st.hystRatio_=am_db_to_gain(2*p->hysteresisDb);st.thresholdRatio_=am_db_to_gain(2*p->thresholdDb);st.adaptHold_=(uint32_t)(.5f*st.sampleRate_+.5f);st.adaptRate_=timeRate(2000);st.adaptSlowRate_=timeRate(100000);const float f[7]={120,250,500,1000,2000,4000,8000};for(uint32_t b=0;b<7;++b)st.xo_[b]=svf_make(f[b],st.sampleRate_);}

static void smoothGains(void){st.outputGain_+=st.paramRate_*(st.outputTarget_-st.outputGain_);st.mix_+=st.paramRate_*(st.mixTarget_-st.mix_);}

static void smoothDecision(size_t frames){
    float keep=1;for(size_t i=0;i<frames;++i)keep*=1-st.paramRate_;const float r=1-keep;
    st.reduction_+=r*(st.reductionTarget_-st.reduction_);st.sensitivity_+=r*(st.sensitivityTarget_-st.sensitivity_);st.releaseRate_+=r*(st.releaseTarget_-st.releaseRate_);st.attackRate_+=r*(st.attackTarget_-st.attackRate_);
  }

static float bandThreshold(uint32_t b){const float guard=1+(st.peakRatio_[b]-1)*am_minf(1,4*st.sensitivity_);return st.noisePower_[b]*guard*(1+5*st.sensitivity_)*st.thresholdRatio_;}

static void prepareBands(void){
    for(uint32_t b=0;b<kBands;++b){
      const float threshold=bandThreshold(b),peak=st.noisePower_[b]*st.peakRatio_[b]*kPeakReference;
      st.threshold_[b]=threshold;st.closeThreshold_[b]=threshold/am_maxf(st.hystRatio_,st.peakRatio_[b]*kPeakReference);
      st.closedGain_[b]=1.f-.94f*st.reduction_*am_clampf((threshold/peak-1)/(kDepthSpan-1),0,1);
      st.boostScale_[b]=1/(threshold*kAttackBoostStart);st.noisePeak_[b]=peak;
      st.quietThreshold_[b]=am_maxf(st.noisePower_[b],st.learnedPower_[b])*st.peakRatio_[b]*(kPeakReference*kQuietMargin);
    }
  }

static float targetGain(uint32_t b,float detector,uint32_t c){
    if(!st.hasProfile_)return 1;
    const float threshold=st.threshold_[b];
    // A note decaying through the threshold used to flutter (6 flips per
    // 440Hz tail, 14 at REL 5ms): noise riding on the tail re-crossed it.
    // The hysteresis is at least the band's learned noise spread, and a
    // closed band reopens only after 5ms above the threshold since it last
    // fell below the close threshold, unless it is 1.5dB over (a new note).
    const float closeThreshold=st.closeThreshold_[b];
    if(detector>=threshold){
      if(st.open_[c][b]||detector>=threshold*kReopenSkip||++st.reopen_[c][b]>=st.reopenSamples_){st.open_[c][b]=true;st.reopen_[c][b]=0;}
      st.hold_[c][b]=0;
    }
    else if(detector<closeThreshold){
      st.reopen_[c][b]=0;
      if(st.hold_[c][b]<st.holdSamples_)++st.hold_[c][b];
      else st.open_[c][b]=false;
    }else st.hold_[c][b]=0;
    // Hold the open gain until the close threshold and HOLD both expire.
    // ATTACK/REL smooth the state transition; HYST cannot be bypassed by a
    // separate continuous-gain curve near the threshold.
    // A threshold inside the noise's own peaks (low SENS or THRESH) let noise
    // alone flip the gate dozens of times a second. The closed depth fades
    // out as the threshold approaches the learned noise peak (full depth
    // from +1.5dB over it, none at or below it), so such settings give a
    // steady, shallower reduction instead of chatter.
    return st.open_[c][b]?1.f:st.closedGain_[b];
  }

static void updateGain(float target,float detector,uint32_t c,uint32_t b){
    float rate=st.releaseRate_;
    if(target>st.gain_[c][b]){const float boost=am_clampf(detector*st.boostScale_[b],1,kAttackBoostMax);rate=am_minf(1,st.attackRate_*boost);}
    st.gain_[c][b]+=rate*(target-st.gain_[c][b]);
  }

static void adapt(uint32_t b,float detector){
    const float learned=st.learnedPower_[b];
    if(detector<learned*kSilenceRatio)return;
    if(detector<=st.quietThreshold_[b]){
      if(st.quiet_[0][b]<st.adaptHold_)++st.quiet_[0][b];
      if(st.quiet_[0][b]>=st.adaptHold_){
        // Small drift is followed here, slowly and at most 1.5dB over the
        // learned noise; larger rises only through the guarded top-band
        // detector (endSubwindow). An unlimited slow rise let notes leaking
        // into a neighbour band lift its floor (+3.7dB in 30s of a held note).
        const float rate=detector<st.noisePower_[b]||st.noisePower_[b]<learned?st.adaptRate_:st.adaptSlowRate_;
        const float ceiling=am_maxf(st.noisePower_[b],learned*st.riseScale_*kSlowRiseCeiling);
        st.noisePower_[b]=am_clampf(st.noisePower_[b]+rate*(detector-st.noisePower_[b]),learned*(1/kAdaptRange),ceiling);
      }
    }else st.quiet_[0][b]=0;
  }

static void resetWindows(void){st.windowCount_=0;st.riseCount_=0;st.riseFactor_=3.4e38f;st.riseScale_=1;for(uint32_t b=0;b<kBands;++b){st.windowMin_[b]=3.4e38f;st.windowSum_[b]=0;}}

static float median(const float*v,uint32_t n){float t[kLearnSubwindows];for(uint32_t i=0;i<n;++i)t[i]=v[i];for(uint32_t i=1;i<n;++i)for(uint32_t j=i;j>0&&t[j]<t[j-1];--j){const float x=t[j];t[j]=t[j-1];t[j-1]=x;}return n&1?t[n/2]:.5f*(t[n/2-1]+t[n/2]);}

static void endSubwindow(void){
    const bool learnWindow=st.learning_&&st.learnCount_>=(uint32_t)(.05f*st.sampleRate_)&&st.learnSubwindow_<kLearnSubwindows;
    float lo[kBands],shape[kBands];
    for(uint32_t b=0;b<kBands;++b){lo[b]=am_maxf(st.windowMin_[b],1e-20f);shape[b]=st.windowSum_[b]/((float)(st.windowCount_)*lo[b]);st.windowMin_[b]=3.4e38f;st.windowSum_[b]=0;}
    st.windowCount_=0;
    if(learnWindow){for(uint32_t b=0;b<kBands;++b){st.learnMin_[b][st.learnSubwindow_]=lo[b];st.learnShape_[b][st.learnSubwindow_]=shape[b];}++st.learnSubwindow_;return;}
    if(!st.learned_||st.learning_||!st.params_.adaptive||!(st.minRef_[kBands-1]>0))return;
    // The accumulated rise (the slow-rise ceiling's reference) falls back
    // with the top bands when the noise goes down again.
    float topRatio=1;for(uint32_t b=kRiseFirstBand;b<kBands;++b)topRatio=am_maxf(topRatio,st.noisePower_[b]/st.learnedPower_[b]);
    st.riseScale_=am_minf(st.riseScale_,topRatio);
    float riseLo=3.4e38f,riseHi=0;bool noiseLike=true;
    for(uint32_t b=kRiseFirstBand;b<kBands;++b){
      const float rise=lo[b]/(st.minRef_[b]*st.noisePower_[b]/st.learnedPower_[b]),ratio=shape[b]/st.shapeRef_[b];
      noiseLike=noiseLike&&ratio>1/kShapeTolerance&&ratio<kShapeTolerance;riseLo=am_minf(riseLo,rise);riseHi=am_maxf(riseHi,rise);
    }
    if(noiseLike&&riseLo>kRiseMargin&&riseHi<riseLo*kRiseAgreement){
      st.riseFactor_=am_minf(st.riseFactor_,riseLo);
      if(++st.riseCount_>=kRiseSubwindows){
        for(uint32_t b=0;b<kBands;++b)st.noisePower_[b]=am_clampf(st.noisePower_[b]*st.riseFactor_,st.learnedPower_[b]*(1/kAdaptRange),st.learnedPower_[b]*kAdaptRange);
        st.riseScale_=am_clampf(st.riseScale_*st.riseFactor_,1,kAdaptRange);st.riseCount_=0;st.riseFactor_=3.4e38f;prepareBands();
      }
    }else{st.riseCount_=0;st.riseFactor_=3.4e38f;}
  }

static void updateLearn(uint32_t b,float d,uint32_t count){
    const uint32_t bootstrap=(uint32_t)(.05f*st.sampleRate_);
    if(count<bootstrap){st.learnEstimate_[b]+=.002f*(d-st.learnEstimate_[b]);st.learnPeak_[b]=st.learnEstimate_[b];}
    else{
      if(d<st.learnEstimate_[b])st.learnEstimate_[b]+=.001f*(d-st.learnEstimate_[b]);else if(d<st.learnEstimate_[b]*4+1e-12f)st.learnEstimate_[b]+=.00002f*(d-st.learnEstimate_[b]);
      // Multiplicative quantile tracker of the noise peak (99th percentile).
      // Its step is independent of the outlier's size, so a short transient
      // while learning moves it by a fraction of a dB.
      st.learnPeak_[b]*=d>st.learnPeak_[b]?1.f+kPeakStep*.99f:1.f-kPeakStep*.01f;
    }
    st.learnEstimate_[b]=am_maxf(st.learnEstimate_[b],1e-12f);st.learnPeak_[b]=am_maxf(st.learnPeak_[b],1e-12f);
  }

#ifdef AMPERO_FLEX_OVERLAY
static unsigned profileDirty;
#endif
static void finishLearning(void){for(uint32_t b=0;b<kBands;++b){st.noisePower_[b]=st.learnedPower_[b]=st.learnEstimate_[b]+1e-12f;st.peakRatio_[b]=am_clampf(st.learnPeak_[b]/(st.noisePower_[b]*kPeakReference),1,8);
    if(st.learnSubwindow_>0){st.minRef_[b]=median(st.learnMin_[b],st.learnSubwindow_);st.shapeRef_[b]=median(st.learnShape_[b],st.learnSubwindow_);}else st.minRef_[b]=st.shapeRef_[b]=0;}
    resetWindows();st.learning_=false;st.learned_=st.hasProfile_=true;prepareBands();
#ifdef AMPERO_FLEX_OVERLAY
    profileDirty=1;
#endif
}

static void reset(void) {
    st.reduction_=st.reductionTarget_; st.sensitivity_=st.sensitivityTarget_; st.releaseRate_=st.releaseTarget_;
    st.outputGain_=st.outputTarget_; st.mix_=st.mixTarget_; st.attackRate_=st.attackTarget_; st.learnCount_=0;
    st.learning_=st.learned_=st.hasProfile_=false; st.bypassWet_=st.bypassTarget_?1.f:0.f;
    for(uint32_t b=0;b<kBands;++b){st.learnEstimate_[b]=st.learnPeak_[b]=st.noisePower_[b]=st.learnedPower_[b]=1e-10f;st.peakRatio_[b]=1; for(uint32_t c=0;c<2;++c){st.gain_[c][b]=1;st.quiet_[c][b]=st.hold_[c][b]=st.reopen_[c][b]=0;st.open_[c][b]=true;st.envelope_[c][b]=0;}}
    memset(st.xoState_,0,sizeof(st.xoState_));memset(st.apState_,0,sizeof(st.apState_));
    resetWindows();
    
  }

static void beginLearning(void){st.learning_=true;st.learned_=false;st.learnCount_=0;for(uint32_t b=0;b<kBands;++b){st.learnEstimate_[b]=st.learnPeak_[b]=1e-10f;st.quiet_[0][b]=st.quiet_[1][b]=0;}resetWindows();st.learnSubwindow_=0;}

static void segment(float*l,float*r,uint32_t frames){
    float wet[kChunk],output[kChunk],rest[2][kChunk];
    for(uint32_t i=0;i<frames;++i){
      smoothGains();rest[0][i]=safe(l[i]);rest[1][i]=safe(r[i]);
      // MIX, OUTPUT and the bypass ramp are folded into the band gains: dry
      // and wet then share the crossover allpass. Crossfading the allpassed
      // output against the raw input cancelled near the crossovers (-9dB for
      // 5ms at the bypass switch), and MIX would comb-filter the same way.
      const float target=st.bypassTarget_?1.f:0.f;
      if(st.bypassWet_<target)st.bypassWet_=am_minf(target,st.bypassWet_+st.bypassStep_);else if(st.bypassWet_>target)st.bypassWet_=am_maxf(target,st.bypassWet_-st.bypassStep_);
      wet[i]=st.mix_*st.bypassWet_;output[i]=st.outputGain_;
    }
    // Linkwitz-Riley 4 crossover tree, split from the top band down. Bands
    // are 24dB/oct apart, so one note no longer opens its neighbours.
    for(uint32_t b=kBands-1;b>0;--b){
      // LR4 with two SVFs: the first gives HP and the crossover allpass
      // (x-2k*BP) together, a second HP stage gives the upper band, and
      // the lower part is allpass minus upper band (LP^2 = AP - HP^2).
      // Both channels per crossover, their operations alternated (tick2):
      // the in-order M7 overlaps the two channels' filter recurrences.
      const Svf f=st.xo_[b-1];
      float zl[4],zr[4];memcpy(zl,st.xoState_[0][b-1],sizeof zl);memcpy(zr,st.xoState_[1][b-1],sizeof zr);
      float*xl=rest[0],*xr=rest[1],*bl=st.band_[0][b],*br=st.band_[1][b];
      for(uint32_t i=0;i<frames;++i){
        Out l1,r1,l2,r2;svf_tick2(f,zl,xl[i],&l1,zr,xr[i],&r1);
        const float hl=xl[i]-f.k*l1.bp-l1.lp,hr=xr[i]-f.k*r1.bp-r1.lp;
        const float al=xl[i]-2*f.k*l1.bp,ar=xr[i]-2*f.k*r1.bp;
        svf_tick2(f,zl+2,hl,&l2,zr+2,hr,&r2);
        bl[i]=hl-f.k*l2.bp-l2.lp;br[i]=hr-f.k*r2.bp-r2.lp;
        xl[i]=al-bl[i];xr[i]=ar-br[i];
      }
      memcpy(st.xoState_[0][b-1],zl,sizeof zl);memcpy(st.xoState_[1][b-1],zr,sizeof zr);
    }
    for(uint32_t c=0;c<2;++c)memcpy(st.band_[c][0],rest[c],frames*sizeof(float));
    const bool linkedStereo=st.params_.stereo==0,adaptive=st.learned_&&!st.learning_&&st.params_.adaptive;
    for(uint32_t b=0;b<kBands;++b){
      float e0=st.envelope_[0][b],e1=st.envelope_[1][b],wMin=st.windowMin_[b],wSum=st.windowSum_[b];
      const float*x0=st.band_[0][b],*x1=st.band_[1][b];
      for(uint32_t i=0;i<frames;++i){
        const float p0=x0[i]*x0[i],p1=x1[i]*x1[i];
        e0+=(p0>e0?st.envAttack_:st.envRelease_)*(p0-e0);e1+=(p1>e1?st.envAttack_:st.envRelease_)*(p1-e1);
        const float linked=am_maxf(e0,e1);if(st.learning_)updateLearn(b,linked,st.learnCount_+i);
        if(linkedStereo){updateGain(targetGain(b,linked,0),linked,0,b);st.gain_[1][b]=st.gain_[0][b];st.detector_[0][b][i]=linked;}
        else{updateGain(targetGain(b,e0,0),e0,0,b);updateGain(targetGain(b,e1,1),e1,1,b);st.detector_[0][b][i]=e0;st.detector_[1][b][i]=e1;}
        // A shared noise profile must follow both channels, independent of
        // channel order. Update only after both gates used the same profile.
        if(adaptive)adapt(b,linked);
        wMin=am_minf(wMin,linked);wSum+=linked;
        
        st.bandGain_[0][b][i]=st.gain_[0][b];st.bandGain_[1][b][i]=st.gain_[1][b];
      }
      st.envelope_[0][b]=e0;st.envelope_[1][b]=e1;st.windowMin_[b]=wMin;st.windowSum_[b]=wSum;
    }
    // A note at a crossover splits between two bands. A band holding more
    // than its noise peaks follows an open neighbour, so the second half is
    // not gated away. The gate states themselves are untouched, so opening
    // cannot cascade across the spectrum.
    // Sum from the top band down, applying each crossover's allpass once to
    // everything split above it: the unity-gain sum is a flat allpass, with
    // no delay line or lookahead.
    // Band gains with MIX, OUTPUT and bypass folded in; one set for both
    // channels when linked. Each replaces its own band's detector value,
    // which nothing reads afterwards.
    const uint32_t gainSets=linkedStereo?1u:2u;
    for(uint32_t c=0;c<gainSets;++c)for(uint32_t b=0;b<kBands;++b){
      const float peak=st.noisePeak_[b],*g=st.bandGain_[c][b],*d=st.detector_[c][b],*below=b>0?st.bandGain_[c][b-1]:NULL,*above=b+1<kBands?st.bandGain_[c][b+1]:NULL;
      float*out=st.detector_[c][b];
      for(uint32_t i=0;i<frames;++i){
        float v=g[i];
        if(d[i]>peak){if(below)v=am_maxf(v,below[i]);if(above)v=am_maxf(v,above[i]);}
        out[i]=1+wet[i]*(v*output[i]-1);
      }
    }
    float accL[kChunk],accR[kChunk];
    {
      const float(*gl)[kChunk]=st.detector_[0],(*gr)[kChunk]=st.detector_[linkedStereo?0:1];
      for(uint32_t i=0;i<frames;++i){accL[i]=st.band_[0][kBands-1][i]*gl[kBands-1][i];accR[i]=st.band_[1][kBands-1][i]*gr[kBands-1][i];}
      for(uint32_t b=kBands-2;b>0;--b){
        const Svf f=st.xo_[b-1];float zl[2]={st.apState_[0][b-1][0],st.apState_[0][b-1][1]},zr[2]={st.apState_[1][b-1][0],st.apState_[1][b-1][1]};
        const float*xl=st.band_[0][b],*xr=st.band_[1][b],*wl=gl[b],*wr=gr[b];
        for(uint32_t i=0;i<frames;++i){
          Out l,r;svf_tick2(f,zl,accL[i],&l,zr,accR[i],&r);
          accL[i]=accL[i]-2*f.k*l.bp+xl[i]*wl[i];accR[i]=accR[i]-2*f.k*r.bp+xr[i]*wr[i];
        }
        st.apState_[0][b-1][0]=zl[0];st.apState_[0][b-1][1]=zl[1];st.apState_[1][b-1][0]=zr[0];st.apState_[1][b-1][1]=zr[1];
      }
      for(uint32_t i=0;i<frames;++i){accL[i]=accL[i]+st.band_[0][0][i]*gl[0][i];accR[i]=accR[i]+st.band_[1][0][i]*gr[0][i];}
    }
    // The crossover sum has unity magnitude, so no makeup is needed.
    // Energy-based makeup only re-amplified the residual noise of closed
    // bands and overshot the next attack.
    for(uint32_t i=0;i<frames;++i){l[i]=accL[i];r[i]=accR[i];}
  }
enum { REDUCT,SENS,REL,OUT,MIX,ATTACK,HOLD,HYST,THRESH,ADAPT,STEREO,LEARN };
static const uint16_t maxima[]={100,100,995,24,100,49,250,12,480,1,1,1};
static void configure(const volatile uint16_t *raw, bool first)
{
    bool different=first;
    const bool learnWas=st.learnOn;
    for (unsigned i=0;i<12;++i) {
        const uint16_t val=raw[i]>maxima[i]?maxima[i]:raw[i];
        different|=st.knobs[i]!=val;
        st.knobs[i]=val;
    }
    if (!different) return;
    const uint16_t *k=st.knobs;
    st.learnOn=k[LEARN]!=0;
    st.params_=(Parameters){.01f*k[REDUCT],.01f*k[SENS],k[REL]+5.f,
        k[OUT]-12.f,.01f*k[MIX],k[ATTACK]+1.f,k[HOLD],k[HYST],
        .1f*(k[THRESH]-240.f),k[ADAPT]!=0,k[STEREO]};
    updateTargets(&st.params_);
    /* A saved Learn=1 arms only after the user first turns it Off. */
    if (!first && st.learnOn && !learnWas) beginLearning();
}
static void init(uint16_t *k, uint16_t *tempo)
{
    (void)tempo;
    memset(&st,0,sizeof st);
    st.sampleRate_=AMPERO_SAMPLE_RATE;
    st.learnSamples_=3u*AMPERO_SAMPLE_RATE;
    st.subwindowSamples_=AMPERO_SAMPLE_RATE/2u;
    st.reopenSamples_=(AMPERO_SAMPLE_RATE+100u)/200u;
    st.paramRate_=timeRate(20); st.envAttack_=timeRate(1); st.envRelease_=timeRate(10);
    st.bypassStep_=200.f/AMPERO_SAMPLE_RATE;
    configure(k,true);
    reset();
}
static void process(float *d,uint16_t n,volatile uint16_t *k,uint8_t *mode,uint8_t *on,uint16_t *tempo,uint16_t *ext)
{
    (void)mode; (void)tempo; (void)ext;
    configure(k,false);
    st.bypassTarget_=*on!=0;
    n/=2;
    smoothDecision(n);
    prepareBands();
    for(unsigned i=0;i<n;){
        unsigned count=n-i<kChunk?n-i:kChunk;
        unsigned window=st.subwindowSamples_-st.windowCount_;
        if(count>window)count=window;
        if(st.learning_ && count>st.learnSamples_-st.learnCount_)
            count=st.learnSamples_-st.learnCount_;
        for(unsigned j=0;j<count;++j){st.left[j]=d[2*(i+j)];st.right[j]=d[2*(i+j)+1];}
        segment(st.left,st.right,count);
        for(unsigned j=0;j<count;++j){d[2*(i+j)]=st.left[j];d[2*(i+j)+1]=st.right[j];}
        i+=count;
        st.windowCount_+=count;
        if(st.learning_)st.learnCount_+=count-1;
        if(st.windowCount_>=st.subwindowSamples_)endSubwindow();
        if(st.learning_&&++st.learnCount_>=st.learnSamples_)finishLearning();
    }
}
#ifdef AMPERO_FLEX_OVERLAY
static unsigned profile(float *data, unsigned restore)
{
    if (!data) { profileDirty=0; return NR_PROFILE_NOISE_RED; }
    if (restore) {
        if (!NrProfileValid(NR_PROFILE_NOISE_RED,data)) return 0;
        memcpy(st.learnedPower_,data,sizeof st.learnedPower_);
        memcpy(st.noisePower_,data,sizeof st.noisePower_);
        memcpy(st.peakRatio_,data+8,sizeof st.peakRatio_);
        memcpy(st.minRef_,data+16,sizeof st.minRef_);
        memcpy(st.shapeRef_,data+24,sizeof st.shapeRef_);
        st.learned_=st.hasProfile_=true;
        prepareBands();
    } else {
        if (!profileDirty) return 0;
        memcpy(data,st.learnedPower_,sizeof st.learnedPower_);
        memcpy(data+8,st.peakRatio_,sizeof st.peakRatio_);
        memcpy(data+16,st.minRef_,sizeof st.minRef_);
        memcpy(data+24,st.shapeRef_,sizeof st.shapeRef_);
        profileDirty=0;
    }
    return NR_PROFILE_NOISE_RED;
}
_Static_assert((int)kBands==NR_NOISE_RED_BANDS,"profile schema");
#endif
AMPERO_PROFILE_EFFECT(init,process,profile);
