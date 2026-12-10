/* Native fixed-SDRAM C port of owner-authored Chlorine Denoise DSP at 44.1 kHz.
 * Source: lucuha/luchlorine Firmware/Core/Inc/denoise_dsp.hpp.
 * Retains 1024 FFT, 256 hop, 1280-sample delay and 16 bounded jobs. */
#include "ampero_effect.h"
#include "effect_math.h"
enum { N=1024, H=256, BINS=513, QUANTUM=16, LATENCY=1280, RING=2048, BANDS=18, FIRST=8 };
enum { REDUCT,SENS,SMOOTH,ADAPT,TRANS,LEARN,LISTEN,MIX,LEVEL,COUNT };
typedef struct { float re,im; } Complex;
typedef struct {float power,cleanPower,local,history,mean,learnMean,target,gain;} Bin;
typedef struct {
    Complex work[N],twiddle[N/2];
    uint16_t reverse[N],bandStart[BANDS+1];
    float window[N],input[2][RING],ola[2][RING];
    Bin bin[BINS];
    float lsaTable[257],sppTable[257];
    float scale[BANDS],trackSum[BANDS],meanSum[BANDS],noiseScale,frameNoiseScale;
    float bias[BANDS],biasSum[BANDS],biasMean[BANDS],framePower,frameNoise;
    uint16_t params[COUNT];
    unsigned request,learned,learning,frameLearning,frameLearned,clock,job,outputStart,learnFrames,warmup;
    float floor,sensitivity,mix,active,listen,level,levelTarget,frameFloor,frameSensitivity,frameSmooth,frameAdapt,frameTrans;
} State;
#define S (*(State*)AMPERO_SDRAM)
_Static_assert(sizeof(State)<76u*1024u,"fixed denoise history");
_Static_assert(sizeof(State)==70268,"update audited denoise SDRAM extent");
static float interp(float x,float y,float f){return x+f*(y-x);}
static float presence(float ratio)
{
    float pos=am_minf(256,am_maxf(0,ratio*8));unsigned i=(unsigned)pos;
    return i<256?interp(S.sppTable[i],S.sppTable[i+1],pos-i):S.sppTable[i];
}
static float lsaCorrection(float v)
{
    v=am_maxf(v,1e-12f);if(v>=16)return 1;
    float pos=v*16;unsigned i=(unsigned)pos;
    return interp(S.lsaTable[i],S.lsaTable[i+1],pos-i)/am_sqrtf(v);
}
static float exp_integral(float x)
{
    if(x<=1){
        float sum=0,term=1;
        for(unsigned k=1;k<30;k++){term*=-x/k;sum+=term/k;}
        return -.5772156649f-am_logf(x)-sum;
    }
    float b=x+1,c=1e30f,d=1/b,h=d;
    for(unsigned i=1;i<60;i++){
        float t=(float)i,a=-t*t;b+=2;d=1/(a*d+b);c=b+a/c;
        float delta=c*d;h*=delta;if(am_fabsf(delta-1)<2e-7f)break;
    }
    return h*am_expf(-x);
}
static float fastLog2(float x){return am_log2f(x);}
static float fastExp2(float x){return am_exp2f(am_clampf(x,-126,126));}
static Complex rot(Complex z,Complex w){return (Complex){z.re*w.re-z.im*w.im,z.re*w.im+z.im*w.re};}
static Complex add(Complex a,Complex b){return (Complex){a.re+b.re,a.im+b.im};}
static Complex sub(Complex a,Complex b){return (Complex){a.re-b.re,a.im-b.im};}
static inline void pair(unsigned s,int inverse)
{
    const unsigned length=1u<<s,half=length/2,step=N/length,span=2*length;
    for(unsigned j=0;j<half;j++){
        Complex w=S.twiddle[j*step],wa=S.twiddle[j*step/2],wb=S.twiddle[(j+half)*step/2];
        if(inverse){w.im=-w.im;wa.im=-wa.im;wb.im=-wb.im;}
        for(unsigned base=j;base<N;base+=span){
            Complex *p=S.work+base;
            Complex a=p[0],b=rot(p[half],w),c=p[length],d=rot(p[length+half],w);
            Complex x=add(a,b),y=sub(a,b),z=rot(add(c,d),wa),u=rot(sub(c,d),wb);
            p[0]=add(x,z);p[half]=add(y,u);p[length]=sub(x,z);p[length+half]=sub(y,u);
        }
    }
}

static void capture() {
    if(S.request) { S.request=0;
      S.learning=1;S.learnFrames=0;S.warmup=4;
      for(unsigned i=0;i<BINS;i++)S.bin[i].learnMean=0;
      for(unsigned b=0;b<BANDS;++b)S.biasSum[b]=S.biasMean[b]=0;
    }
    // Parameters and learn state belong to the entire frame, even if edited
    // between its bounded jobs. Skip windows containing pre-trigger audio.
    S.frameLearning=S.learning && S.warmup==0;
    if(S.warmup)--S.warmup;
    if(S.frameLearning)++S.learnFrames;
    // A relearn keeps reducing with the previous profile: it accumulates
    // separately and replaces the profile only when complete. Learning reads
    // the input powers, so the applied gains cannot bias it.
    S.frameLearned=S.learned;
    S.frameFloor=S.floor;S.frameSensitivity=S.sensitivity;
    S.frameNoiseScale=S.noiseScale;S.framePower=S.frameNoise=0;
    for(unsigned b=0;b<BANDS;++b)S.trackSum[b]=S.meanSum[b]=0;
    S.frameSmooth=S.params[SMOOTH]*.01f;S.frameAdapt=S.params[ADAPT]*.01f;S.frameTrans=S.params[TRANS]*.01f;
    S.outputStart=(S.clock+H)%RING;
    for(unsigned i=0;i<N;++i) {
      unsigned at=(S.clock+RING-N+i)%RING;
      const float w=S.window[i]/N;
      S.work[S.reverse[i]]=(Complex){S.input[0][at]*w,S.input[1][at]*w};
    }
  }
#ifdef AMPERO_FLEX_OVERLAY
static unsigned profileDirty;
#endif
static void powers(unsigned first,unsigned last) {
    unsigned band=0;while(S.bandStart[band+1]<=first)++band;
    // Half a second in, the running mean is a usable noise reference.
    const int calibrate=S.frameLearning && S.learnFrames*H>=AMPERO_SAMPLE_RATE*.5f;
    for(unsigned k=first;k<last;++k) {
      if(k==S.bandStart[band+1])++band;
      // Sum of independent L/R powers; opposite-phase stereo cannot cancel.
      const Complex a=S.work[k],z=S.work[(N-k)%N];
      Bin *b=&S.bin[k];
      b->power=.25f*(a.re*a.re+a.im*a.im+z.re*z.re+z.im*z.im);
      if(S.frameLearning) {
        b->learnMean+=(b->power-b->learnMean)/S.learnFrames;
        if(calibrate && band>=FIRST) {
          // The SPP-weighted estimate is biased low on noise alone (about
          // -0.6 dB for exponential power) and depends on L/R correlation.
          const float m=am_maxf(b->learnMean,1.e-30f),spp=presence(b->power/m);
          S.biasSum[band]+=spp*m+(1-spp)*b->power;S.biasMean[band]+=m;
        }
      }
    }
    if(last==BINS && S.frameLearning && S.learnFrames*H>=AMPERO_SAMPLE_RATE*3) {
      for(unsigned i=0;i<BINS;i++)S.bin[i].mean=am_maxf(S.bin[i].learnMean,1.e-16f);
      S.noiseScale=1;for(unsigned i=0;i<BANDS;i++)S.scale[i]=1;
      for(unsigned b=0;b<BANDS;++b)
        S.bias[b]=S.biasMean[b]>0?am_maxf(.5f,am_minf(1.5f,S.biasSum[b]/S.biasMean[b])):1.f;
      S.learned=1;S.learning=0;
#ifdef AMPERO_FLEX_OVERLAY
      profileDirty=1;
#endif
    }
  }
static void gains(unsigned first,unsigned last) {
    unsigned band=0;while(S.bandStart[band+1]<=first)++band;
    // Per-frame factors keep the per-bin work to four divisions and a sqrt.
    const int adapt=S.frameAdapt>0;
    const float factor=(adapt?S.frameNoiseScale:1.f)*S.frameSensitivity,invFloor=1/S.frameFloor;
    for(unsigned k=first;k<last;++k) {
      Bin *b=&S.bin[k];
      if(k==S.bandStart[band+1])++band;
      if(!S.frameLearned) { b->target=1;b->cleanPower=0;b->local=b->power;continue; }
      const float scaledNoise=b->mean*factor,inverse=1/scaledNoise;
      const float ratio=b->power*inverse;
      if(adapt){S.framePower+=b->power;S.frameNoise+=b->mean;}
      if(adapt && band>=FIRST) {
        // Gerkmann/Hendriks SPP-weighted noise estimate against the unscaled
        // noise, summed per band for the profile scale in track().
        const float noise=b->mean*S.frameNoiseScale,spp=presence(ratio*S.frameSensitivity);
        S.trackSum[band]+=spp*noise+(1-spp)*b->power;S.meanSum[band]+=b->mean;
      }
      const float gamma=am_maxf(1.e-6f,am_minf(1.e6f,ratio));
      const float instant=am_maxf(0.f,gamma-1);
      // Presence and onset use the 3-bin local SNR (as in OM-LSA/IMCRA): an
      // isolated noise spike is diluted by its neighbours, while a partial's
      // Hann main lobe spans them. This curbs musical noise at deep REDUCT.
      const unsigned lo=k?k-1:k,hi=(k+1<BINS?k+1:BINS-1);
      const float localPower=.25f*S.bin[lo].power+.5f*b->power+.25f*S.bin[hi].power;
      const float localNoise=(.25f*S.bin[lo].mean+.5f*b->mean+.25f*S.bin[hi].mean)*factor;
      const float probability=presence(localPower/localNoise);
      const float onset=am_maxf(0.f,am_minf(1.f,(localPower-b->local)/(localPower+localNoise)));
      const float alpha=.98f-S.frameTrans*.78f*onset*probability;
      const float xi=am_maxf(.001f,alpha*b->cleanPower*inverse+(1-alpha)*instant);
      const float w=xi/(1+xi);
      const float lsa=am_maxf(S.frameFloor,am_minf(1.f,w*lsaCorrection(w*gamma)));
      // OM-LSA's geometric presence mixture, floor^(1-P) * lsa^P. The former
      // arithmetic mixture doubled the gain of a P=0.05 noise bin at a 36 dB
      // REDUCT, which left warbling residue instead of a lower floor.
      b->target=S.frameFloor*fastExp2(probability*fastLog2(lsa*invFloor));
      // Presence history: builds over ~0.1 s of steady presence, fades in
      // ~50 ms once presence is gone. It slows the release in apply().
      b->local=localPower;b->history+=(probability>b->history?.05f:.1f)*(probability-b->history);
    }
  }
static void track() {
    if(!S.frameLearned || S.frameAdapt<=0)return;
    // Each wide band follows its noise estimate in about 0.25 s at ADAPT 100 %.
    const float rate=S.frameAdapt*.02f;
    for(unsigned b=FIRST;b<BANDS;++b) {
      const float estimate=S.trackSum[b]/am_maxf(1.e-30f,S.meanSum[b]*S.bias[b]);
      S.scale[b]=am_maxf(.25f,am_minf(8.f,S.scale[b]+rate*(estimate-S.scale[b])));
    }
    // One profile scale from the third-lowest band above 2 kHz: a rig's noise
    // moves as a whole, while music rarely fills every band at once. Drops are
    // followed at once.
    float low[3]={8,8,8};
    for(unsigned b=FIRST;b<BANDS;++b) {
      float v=S.scale[b];
      for(unsigned j=0;j<3;j++)if(v<low[j]){float t=low[j];low[j]=v;v=t;}
    }
    // Rises (about 0.5 s at ADAPT 100 %) are taken only while the whole frame
    // is within +12 dB of the current noise estimate: a loud held chord is
    // far above it, while a noise step up to the +9 dB limit is not.
    const int quiet=S.framePower<16*S.noiseScale*S.frameNoise;
    S.noiseScale=low[2]<S.noiseScale?low[2]:(quiet?S.noiseScale+S.frameAdapt*.01f*(low[2]-S.noiseScale):S.noiseScale);
  }
static void apply(unsigned first,unsigned last) {
    for(unsigned k=first;k<last;++k) {
      Bin *b=&S.bin[k];
      float neighbor=.25f*S.bin[k?k-1:k].target+.5f*b->target+.25f*S.bin[(k+1<BINS?k+1:BINS-1)].target;
      // Smooth valleys but don't reduce narrow musical peaks below their own
      // estimate. The DD estimator handles isolated random noise peaks.
      float target=b->target+S.frameSmooth*am_maxf(0.f,neighbor-b->target);
      // A partial that has been present for a while releases slowly, so a
      // decaying note keeps its tail; a brief noise blip still closes fast.
      const float hold=am_minf(.95f,1.6f*S.frameSmooth)*b->history;
      float speed=target>b->gain?.65f:(.5f-.45f*S.frameSmooth)*(1-hold);
      b->gain+=speed*(target-b->gain);
      if(!S.frameLearned || S.frameFloor==1)b->gain=1;
      b->cleanPower=b->gain*b->gain*b->power;
      S.work[k].re*=b->gain;S.work[k].im*=b->gain;
      if(k && k<N/2){S.work[N-k].re*=b->gain;S.work[N-k].im*=b->gain;}
    }
  }
static void overlap(unsigned first,unsigned last) {
    for(unsigned i=first;i<last;++i) {
      // Forward includes 1/N; inverse is unscaled. Four Hann^2 windows sum 1.5.
      float w=S.window[i]*(2.f/3.f);unsigned at=(S.outputStart+i)%RING;
      S.ola[0][at]+=S.work[i].re*w;S.ola[1][at]+=S.work[i].im*w;
    }
  }
static void runJob() {
    switch(S.job++) {
      case 0:capture();break;
      // The CPU meter shows the heaviest block, so the jobs are balanced:
      // the fused FFT stages leave room for the power spectrum in job 3 and
      // for the bit reversal in job 12, and one job adds the whole frame to
      // the output (it is still done before the first of its samples is
      // read, 16 samples later), so the per-bin gains, the heaviest work, get
      // six jobs.
      case 1:pair(1,0);pair(3,0);break;
      case 2:pair(5,0);pair(7,0);break;
      case 3:pair(9,0);powers(0,BINS);break;
      case 4:gains(0,86);break;
      case 5:gains(86,172);break;
      case 6:gains(172,258);break;
      case 7:gains(258,344);break;
      case 8:gains(344,430);break;
      case 9:gains(430,BINS);track();break;
      case 10:apply(0,256);break;
      case 11:apply(256,BINS);break;
      case 12:for(unsigned i=0;i<N;++i)if(i<S.reverse[i]){Complex z=S.work[i];S.work[i]=S.work[S.reverse[i]];S.work[S.reverse[i]]=z;};
        pair(1,1);break;
      case 13:pair(3,1);pair(5,1);break;
      case 14:pair(7,1);pair(9,1);break;
      case 15:overlap(0,N);break;
    }
  }

static const uint16_t maxv[COUNT]={36,24,100,100,100,1,1,100,36};
static void configure(volatile uint16_t*k)
{
    unsigned old=S.params[LEARN];
    for(unsigned j=0;j<COUNT;j++){
        unsigned v=k[j]>maxv[j]?maxv[j]:k[j];
        if(v==S.params[j])continue;
        S.params[j]=v;
        if(j==REDUCT)S.floor=am_db_to_gain(-(float)v);
        if(j==SENS)S.sensitivity=am_db_to_gain(2.f*((int)v-12));
        if(j==LEVEL)S.levelTarget=am_db_to_gain((int)v-24);
    }
    if(!old&&S.params[LEARN])S.request=1;
}
/* Initialization-only sine on [-pi,pi]; use the 11th-order Taylor
 * polynomial instead of the generic SDK approximation for FFT unity. */
static float fft_sine(float a)
{
    if(a>AM_PI*.5f)a=AM_PI-a;
    else if(a< -AM_PI*.5f)a=-AM_PI-a;
    float x=a*a;
    return a*(1+x*(-1.f/6+x*(1.f/120+x*(-1.f/5040+x*(1.f/362880-x/39916800)))));
}
static void init(uint16_t*k,uint16_t*t)
{
    (void)t;memset(&S,0,sizeof S);S.job=16;
    for(unsigned i=0;i<N;i++){
        float s=fft_sine(AM_PI*i/N);S.window[i]=s*s;
        unsigned v=i,r=0;
        for(unsigned j=0;j<10;j++){r=(r<<1)|(v&1);v>>=1;}
        S.reverse[i]=r;
    }
    for(unsigned i=0;i<N/2;i++){
        float a=-AM_TWO_PI*i/N;
        /* Cosine computed from half-angle to retain more accuracy near DC. */
        float h=fft_sine(a*.5f);S.twiddle[i]=(Complex){1-2*h*h,fft_sine(a)};
    }
    for(unsigned i=1;i<=256;i++){float x=i/16.f;S.lsaTable[i]=am_sqrtf(x)*am_expf(.5f*exp_integral(x));}
    S.lsaTable[0]=.749306001f;
    for(unsigned i=0;i<=256;i++)S.sppTable[i]=1/(1+32.6227766f*am_expf(-.96934657f*i*.125f));
    for(unsigned i=1;i<BANDS;i++){
        unsigned a=S.bandStart[i-1]+4,b=(unsigned)(S.bandStart[i-1]*1.3f+.5f);
        S.bandStart[i]=a>b?a:b;
    }
    S.bandStart[BANDS]=BINS;
    for(unsigned i=0;i<BANDS;i++)S.bias[i]=S.scale[i]=1;
    for(unsigned i=0;i<BINS;i++)S.bin[i].target=S.bin[i].gain=1;
    S.noiseScale=1;
    memset(S.params,255,sizeof S.params);
    /* Recalled LEARN=1 is not an action: arm only on a live rising edge. */
    S.params[LEARN]=k[LEARN]!=0;
    configure(k);
    S.mix=.01f*S.params[MIX];S.active=1;S.listen=S.params[LISTEN]!=0;S.level=S.levelTarget;
}
static float approach(float x,float target)
{
    const float step=100.f/AMPERO_SAMPLE_RATE;
    return x+am_clampf(target-x,-step,step);
}
static void process(float*d,uint16_t n,volatile uint16_t*k,uint8_t*bp,uint8_t*on,uint16_t*t,uint16_t*e)
{
    (void)bp;(void)t;(void)e;configure(k);
    for(unsigned j=0;j+1<n;j+=2){
        S.mix=approach(S.mix,S.params[MIX]*.01f);S.active=approach(S.active,*on?1:0);
        S.listen=approach(S.listen,S.params[LISTEN]?1:0);S.level=approach(S.level,*on?S.levelTarget:1);
        for(unsigned ch=0;ch<2;ch++){
            float dry=S.input[ch][(S.clock+RING-LATENCY)%RING],x=d[j+ch];
            S.input[ch][S.clock]=__builtin_isfinite(x)?am_clampf(x,-8,8):0;
            float wet=S.ola[ch][S.clock];S.ola[ch][S.clock]=0;
            float monitored=wet+S.listen*(dry-2*wet);
            d[j+ch]=(dry+S.active*S.mix*(monitored-dry))*S.level;
        }
        S.clock=(S.clock+1)%RING;
        if(S.clock%H==0)S.job=0;
        if(S.clock%QUANTUM==0 && S.job<16)runJob();
    }
}
#ifdef AMPERO_FLEX_OVERLAY
static unsigned profile(float *data, unsigned restore)
{
    if (!data) { profileDirty=0; return NR_PROFILE_DENOISE; }
    if (restore) {
        if (!NrProfileValid(NR_PROFILE_DENOISE,data)) return 0;
        for (unsigned i=0;i<BINS;++i) S.bin[i].mean=data[i];
        memcpy(S.bias,data+BINS,sizeof S.bias);
        S.learned=1;
    } else {
        if (!profileDirty) return 0;
        for (unsigned i=0;i<BINS;++i) data[i]=S.bin[i].mean;
        memcpy(data+BINS,S.bias,sizeof S.bias);
        profileDirty=0;
    }
    return NR_PROFILE_DENOISE;
}
_Static_assert((int)BINS==NR_DENOISE_BINS && (int)BANDS==NR_DENOISE_BANDS,"profile schema");
#endif
AMPERO_PROFILE_EFFECT(init,process,profile);
