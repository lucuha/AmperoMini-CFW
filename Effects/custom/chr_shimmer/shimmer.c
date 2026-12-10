// C11 port of Chlorine Multi's ShimmerDsp. See PROVENANCE.md.
#include "shimmer_math.h"

// The chronological model uses a half-rate stereo pitch path within the
// full-rate, allpass-nested FDN. All delay storage is per-overlay SDRAM.
// Integer-rate conversion of the source delays; nearest odd samples retain
// the diffuser/tank tuning. Use the same values to size the backing store.
#define TANK_DELAYS(X) X(837,117) X(975,159) X(1137,211) X(1307,269) \
                       X(1481,337) X(1709,407) X(1917,479) X(2187,557)
#define DIFFUSERS(X) X(81) X(149) X(283) X(479) X(103) X(175) X(325) X(563)
#define PITCH_DIFFUSERS(X) X(65) X(103) X(89) X(127)
#define SIZE_TANK(size,nested) +(size)+TANK_GUARD
#define SIZE_AP(size) +(size)
enum {
    PITCH_SIZE=2048,PITCH_WINDOW=1411,PITCH_TABLE=192,PITCH_DISP=412,
    SEARCH=51, HALF=44, PREROLL=44, POINTS=44,
    PITCH_SPAN=2*SEARCH+2*HALF+PREROLL+4,
    PRE_SIZE=4412, TANK_GUARD=52, TANK_MOD=44,
    HISTORY_FLOATS=2*(PRE_SIZE+PITCH_SIZE) TANK_DELAYS(SIZE_TANK)
                   DIFFUSERS(SIZE_AP) PITCH_DIFFUSERS(SIZE_AP)
};
_Static_assert(8+PITCH_WINDOW+PITCH_DISP+2<PITCH_SIZE,"pitch taps fit ring");
_Static_assert((PITCH_SIZE&(PITCH_SIZE-1))==0,"pitch ring is binary");
_Static_assert(TANK_MOD+2<TANK_GUARD,"cubic taps fit tank margin");
_Static_assert(2*POINTS==2*HALF,"pitch matching uses every other sample");

enum Param { MIX,DECAY,SHIMMER,VOICE,LOW,HIGH,PRE,MOD,WIDTH,TRAILS,VOLUME,COUNT };
static const uint16_t maxima[COUNT]={100,290,100,2,780,150,100,100,100,1,72};
#define LENGTH(size,nested) size,
#define NESTED(size,nested) nested,
#define DIFFUSE(size) size,
static const unsigned lengths[8]={TANK_DELAYS(LENGTH)};
static const unsigned nestedLengths[8]={TANK_DELAYS(NESTED)};
static const unsigned diffuserLengths[8]={DIFFUSERS(DIFFUSE)};
static const unsigned pitchApLengths[4]={PITCH_DIFFUSERS(DIFFUSE)};
#undef SIZE_TANK
#undef SIZE_AP
#undef LENGTH
#undef NESTED
#undef DIFFUSE
#undef TANK_DELAYS
#undef DIFFUSERS
#undef PITCH_DIFFUSERS
static const float rates[8]={.43f,.59f,.73f,.89f,1.13f,1.37f,1.61f,1.87f};
static const float apRates[8]={.401f,.349f,.307f,.263f,.223f,.181f,.149f,.113f};
static const float apDepth=15.f;

typedef struct { float b,a1,a2,z1,z2; } Biquad;
typedef struct { Biquad filter[3]; } Lowpass;
typedef struct {
    float *buffer[2];
    const float *window;
    Lowpass filter[2];
    unsigned pos,mode,oldMode;
    float phases[3],fade,fadeStep,offsets[3][3];
    uint32_t random;
    // One grain search at a time: no temporary search arrays on the
    // audio callback stack. Kept in fast state, not the history SDRAM.
    float reference[POINTS],span[PITCH_SPAN];
} Pitch;
typedef struct { unsigned offset,size,pos; } Line;
typedef struct {
    float mix,decay,shimmer,low,high,preMs,mod,width,volume;
    unsigned voice;
    bool trails;
} Parameters;
typedef struct {
    float *memory;
    float window[PITCH_TABLE+1];
    Pitch pitch;
    Lowpass pitchDown[2],pitchUp[2];
    Line tank[8],nested[8],diffuser[8],pre[2],pitchDiffuser[4];
    Parameters current,target;
    float fs,smoothStep,preStep,active,wetGate;
    unsigned preA,preB;
    float preFade;
    float phase[8],phaseStep[8],damp[8],dc[8],gains[8],targetGains[8],cachedDecay[8];
    float wanderFrom[8],wanderTo[8],apPhase[8],apStep[8];
    uint32_t wanderRandom;
    float inHP[2],outLP[2],outHP[2],pitchHP[2],pitchReturn[2];
    float lowCoeff,highCoeff,targetLow,targetHigh,cachedLow,cachedHigh;
    float dcCoeff,pitchHPCoeff,pitchFeedback;
    unsigned coeffTick,coeffSlot,pitchTick;
    unsigned volumeRaw;
} Shimmer;

static Shimmer state;
static const Parameters defaults={.mix=.4f,.decay=8,.shimmer=.55f,.low=120,.high=8000,
                                  .preMs=20,.mod=.25f,.width=1,.volume=1,.voice=0,.trails=true};

static inline float bound(float x,float lo,float hi) { return clampFinite(x,lo,hi,lo); }
static inline float clean(float x) { return chr_finite(x)?x:0.f; }
static inline void smooth(float *x,float target,float step) {
    const float prev=*x,next=prev+(target-prev)*step;
    // At some gains the increment rounds to zero before the absolute
    // epsilon, e.g. MIX=100. Snap there so dry-only/full-wet reaches its edge.
    *x=(as_bits(next)==as_bits(prev) || below(target-next,1e-6f))?target:next;
}
static inline uint32_t rng(uint32_t *s) {
    uint32_t v=*s;
    v^=v<<13;v^=v>>17;v^=v<<5;
    return *s=v;
}
static inline float random_offset(Pitch *p) { return (rng(&p->random)>>8)*(PITCH_DISP/16777216.f); }
static inline float random_wander(Shimmer *d) { return (rng(&d->wanderRandom)>>8)*(2.f/16777216.f)-1.f; }

static void lp_init(Lowpass *lp,float rate,float cutoff) {
    static const float q[3]={.51763809f,.70710678f,1.93185165f};
    const float w=2.f*pi*cutoff/rate,c=chr_cos(w),s=chr_sin(w);
    for(unsigned i=0;i<3;++i) {
        const float a=s/(2*q[i]),n=1/(1+a);
        lp->filter[i]=(Biquad){.b=(1-c)*.5f*n,.a1=-2*c*n,.a2=(1-a)*n};
    }
}
static inline float lp_process(Lowpass *lp,float x) {
    for(unsigned i=0;i<3;++i) {
        Biquad *f=&lp->filter[i];
        const float y=f->b*x+f->z1;
        f->z1=2*f->b*x-f->a1*y+f->z2;f->z2=f->b*x-f->a2*y;
        x=y;
    }
    return x;
}
static void pitch_init(Pitch *p,float *left,float *right,const float *window,float rate) {
    p->buffer[0]=left;p->buffer[1]=right;p->window=window;p->pos=0;
    p->mode=p->oldMode=0;p->fade=1;p->fadeStep=1/(rate*.05f);
    for(unsigned ch=0;ch<2;++ch)lp_init(&p->filter[ch],rate,rate*(5000.f/48000.f));
    p->random=0x6d2b79f5u;
    for(unsigned i=0;i<3;++i) {
        p->phases[i]=0;
        for(unsigned j=0;j<3;++j)p->offsets[i][j]=random_offset(p);
    }
}

// The source weights the correlation toward the fundamental. A pair of
// one-poles filters the stereo sum, run from older to newer samples.
static void compare_lowpass(const Pitch *p,int back,int count,float *out) {
    const float a=.0755f;
    float y1=0,y2=0;
    for(int i=0;i<count;++i) {
        const unsigned at=(p->pos-(unsigned)(back-i))&(PITCH_SIZE-1);
        y1+=a*(p->buffer[0][at]+p->buffer[1][at]-y1);
        y2+=a*(y1-y2);out[i]=y2;
    }
}
static inline float score(const Pitch *p,int hi,int offset) {
    const float *x=p->span+(hi+1-offset)+PREROLL;
    float dot=0,energy=1e-20f;
    for(int k=0;k<POINTS;++k) {
        dot+=p->reference[k]*x[2*k];energy+=x[2*k]*x[2*k];
    }
    return dot/chr_sqrt(energy);
}
static inline void score_pair(const Pitch *p,int hi,int offset,float *first,float *second) {
    const float *x=p->span+(hi+1-offset)+PREROLL,*y=x-2;
    float dot=0,energy=1e-20f,dot2=0,energy2=1e-20f;
    for(int k=0;k<POINTS;++k) {
        const float a=x[2*k],b=y[2*k];
        dot+=p->reference[k]*a;dot2+=p->reference[k]*b;
        energy+=a*a;energy2+=b*b;
    }
    *first=dot/chr_sqrt(energy);*second=dot2/chr_sqrt(energy2);
}
// Randomly dispersed, correlation-aligned grain origins. Origins only change
// where the window is zero; the slope (and thus pitch) stays exact.
static __attribute__((noinline)) float aligned_offset(Pitch *p,unsigned mode,unsigned head,float phase,float ratio) {
    const float origin=SEARCH+random_offset(p)*((PITCH_DISP-2.f*SEARCH)/PITCH_DISP);
    const float start=7+phase*PITCH_WINDOW;
    const int lo=(int)-chr_floor(-max(origin-SEARCH,HALF+1-start));
    const int hi=(int)min(origin+SEARCH,PITCH_SIZE-2-HALF-PREROLL-start);
    if(lo>hi)return origin;
    for(int k=0;k<POINTS;++k)p->reference[k]=0;
    for(unsigned other=0;other<3;++other) {
        if(other==head)continue;
        float ph=p->phases[mode]+other*(1.f/3.f);
        if(ph>=1)ph-=1;
        float mid=ph+(ratio>1?-1.f:1.f)/6;
        mid-=chr_floor(mid);
        const float weight=p->window[min((unsigned)PITCH_TABLE,(unsigned)(mid*PITCH_TABLE))];
        const int centre=(int)(7+ph*PITCH_WINDOW+p->offsets[mode][other]+.5f);
        if(centre<HALF || centre+HALF+PREROLL>=PITCH_SIZE)continue;
        compare_lowpass(p,centre+HALF+PREROLL,2*HALF+PREROLL,p->span);
        for(int k=0;k<POINTS;++k)p->reference[k]+=weight*p->span[PREROLL+2*k];
    }
    const int base=(int)(start+.5f);
    compare_lowpass(p,base+hi+1+HALF+PREROLL,hi-lo+2+2*HALF+PREROLL,p->span);
    int best=-1,offset=lo;
    float bestScore=0;
    for(;offset+2<=hi;offset+=4) {
        float value,next;
        score_pair(p,hi,offset,&value,&next);
        if(value>bestScore) {bestScore=value;best=offset;}
        if(next>bestScore) {bestScore=next;best=offset+2;}
    }
    for(;offset<=hi;offset+=2) {
        const float value=score(p,hi,offset);
        if(value>bestScore) {bestScore=value;best=offset;}
    }
    if(best<0)return origin;
    if(best==lo || best>=hi)return (float)best;
    const float left=score(p,hi,best-1),right=score(p,hi,best+1);
    const float curve=left-2*bestScore+right;
    const float shift=curve<0?max(-1.f,min(1.f,.5f*(left-right)/curve)):0.f;
    return max(0.f,min((float)PITCH_DISP,best+shift));
}

static inline void read_pitch_pair(const Pitch *p,unsigned mode,float sum[2]) {
    sum[0]=sum[1]=0;
    for(unsigned head=0;head<3;++head) {
        float phase=p->phases[mode]+head*(1.f/3.f);
        if(phase>=1)phase-=1;
        const float t=phase*PITCH_TABLE;
        const unsigned i=min((unsigned)(PITCH_TABLE-1),(unsigned)t);
        const float weight=p->window[i]+(p->window[i+1]-p->window[i])*(t-i);
        const float delay=8+phase*PITCH_WINDOW+p->offsets[mode][head];
        const unsigned whole=(unsigned)delay,a=(p->pos-whole)&(PITCH_SIZE-1),b=(a-1)&(PITCH_SIZE-1);
        const float frac=delay-whole;
        for(unsigned ch=0;ch<2;++ch) {
            const float y=p->buffer[ch][a],next=p->buffer[ch][b];
            sum[ch]+=weight*(y+(next-y)*frac);
        }
    }
}
static void pitch_process(Pitch *p,float x[2],unsigned mode) {
    for(unsigned ch=0;ch<2;++ch)p->buffer[ch][p->pos]=lp_process(&p->filter[ch],x[ch]);
    if(p->fade==1 && mode!=p->mode) {p->oldMode=p->mode;p->mode=mode;p->fade=0;}
    float y[2];
    read_pitch_pair(p,p->mode,y);
    if(p->fade<1) {
        float old[2];
        read_pitch_pair(p,p->oldMode,old);
        for(unsigned ch=0;ch<2;++ch)y[ch]=old[ch]+(y[ch]-old[ch])*p->fade;
    }
    x[0]=y[0];x[1]=y[1];
    if(p->fade<1)p->fade=min(1.f,p->fade+p->fadeStep);
    static const float ratios[3]={2.f,2.9966141538f,.5f};
    for(unsigned i=0;i<3;++i) {
        const float previous=p->phases[i];
        p->phases[i]+=(1-ratios[i])/PITCH_WINDOW;
        if(p->phases[i]<0)p->phases[i]+=1;
        if(p->phases[i]>=1)p->phases[i]-=1;
        if(i!=p->mode && (p->fade==1 || i!=p->oldMode))continue;
        for(unsigned head=0;head<3;++head) {
            float before=previous+head*(1.f/3.f),after=p->phases[i]+head*(1.f/3.f);
            if(before>=1)before-=1;
            if(after>=1)after-=1;
            if(chr_fabs(after-before)>.5f)p->offsets[i][head]=aligned_offset(p,i,head,after,ratios[i]);
        }
    }
    p->pos=(p->pos+1)&(PITCH_SIZE-1);
}

static inline void put(Shimmer *d,const Line *l,float x) { d->memory[l->offset+l->pos]=x; }
static inline void advance(Line *l) { if(++l->pos==l->size)l->pos=0; }
// Contiguous SDRAM permits the straight path without the original chunk-boundary check.
// DSP callers stay at least two samples away from the write head.
static inline float cubic(const Shimmer *d,const Line *l,float delay) {
    const unsigned whole=(unsigned)delay;
    const float f=delay-whole;
    const unsigned p0=(l->pos>=whole?l->pos:l->pos+l->size)-whole;
    const float *buf=d->memory+l->offset;
    float xn,x0,x1,x2;
    if(p0>=2 && p0+1<l->size) {
        const float *c=buf+p0;xn=c[1];x0=c[0];x1=c[-1];x2=c[-2];
    } else {
        const unsigned pn=p0+1==l->size?0:p0+1;
        const unsigned p1=p0?p0-1:l->size-1,p2=p1?p1-1:l->size-1;
        xn=buf[pn];x0=buf[p0];x1=buf[p1];x2=buf[p2];
    }
    const float c1=x1-(1.f/3)*xn-.5f*x0-(1.f/6)*x2;
    const float c2=.5f*(xn+x1)-x0;
    const float c3=(1.f/6)*(x2-xn)+.5f*(x0-x1);
    return ((c3*f+c2)*f+c1)*f+x0;
}
static inline float tap(const Shimmer *d,const Line *l,unsigned delay) {
    return d->memory[l->offset+(l->pos>=delay?l->pos:l->pos+l->size-delay)];
}
static inline float allpass(Shimmer *d,Line *l,float x,float gain) {
    const float y=d->memory[l->offset+l->pos]-gain*x;
    put(d,l,x+gain*y);advance(l);return y;
}
static inline float allpass_at(Shimmer *d,Line *l,float x,float gain,float delay) {
    const float y=cubic(d,l,delay)-gain*x;
    put(d,l,x+gain*y);advance(l);return y;
}

static void update_target(Shimmer *d,unsigned slot) {
    if(slot<8) {
        if(d->cachedDecay[slot]!=d->target.decay) {
            d->cachedDecay[slot]=d->target.decay;
            d->targetGains[slot]=chr_exp(-6.907755279f*lengths[slot]/(d->fs*d->target.decay));
        }
    } else if(slot==8 && d->cachedLow!=d->target.low) {
        d->cachedLow=d->target.low;d->targetLow=1-chr_exp(-2.f*pi*d->target.low/d->fs);
    } else if(slot==9 && d->cachedHigh!=d->target.high) {
        d->cachedHigh=d->target.high;d->targetHigh=1-chr_exp(-2.f*pi*d->target.high/d->fs);
    }
}
static void reserve_line(Line *l,unsigned *offset,unsigned size) {
    l->offset=*offset;l->size=size;l->pos=0;*offset+=size;
}
static void init(uint16_t *knob,uint16_t *tempo) {
    (void)knob;(void)tempo;
    Shimmer *d=&state;
    memset(d,0,sizeof *d);
    d->fs=AMPERO_SAMPLE_RATE;
    d->memory=AMPERO_SDRAM;
    memset(d->memory,0,HISTORY_FLOATS*sizeof(float));
    unsigned offset=0;
    for(unsigned i=0;i<8;++i) {
        reserve_line(&d->tank[i],&offset,lengths[i]-nestedLengths[i]+TANK_GUARD);
        reserve_line(&d->nested[i],&offset,nestedLengths[i]);
    }
    for(unsigned i=0;i<8;++i)reserve_line(&d->diffuser[i],&offset,diffuserLengths[i]);
    for(unsigned i=0;i<2;++i)reserve_line(&d->pre[i],&offset,PRE_SIZE);
    for(unsigned i=0;i<4;++i)reserve_line(&d->pitchDiffuser[i],&offset,pitchApLengths[i]);
    for(unsigned i=0;i<=PITCH_TABLE;++i)d->window[i]=(1-chr_cos(2.f*pi*i/PITCH_TABLE))/3;
    pitch_init(&d->pitch,d->memory+offset,d->memory+offset+PITCH_SIZE,d->window,.5f*d->fs);
    for(unsigned ch=0;ch<2;++ch) {
        lp_init(&d->pitchDown[ch],d->fs,d->fs*(8000.f/48000.f));
        lp_init(&d->pitchUp[ch],d->fs,d->fs*(8000.f/48000.f));
    }
    d->wanderRandom=0x43a9b27du;
    for(unsigned i=0;i<8;++i) {
        const float phase=i*.137f, ap=.53f*i+.7f;
        d->phase[i]=phase-chr_floor(phase);d->phaseStep[i]=rates[i]/d->fs;
        d->apPhase[i]=ap-2.f*chr_floor(.5f*ap)-1.f;d->apStep[i]=2.f*apRates[i]/d->fs;
        d->wanderFrom[i]=random_wander(d);d->wanderTo[i]=random_wander(d);
    }
    d->current=d->target=defaults;d->active=d->wetGate=1;d->volumeRaw=60;
    d->pitchFeedback=d->current.shimmer*(1.6f-.72f*d->current.shimmer);
    d->preA=d->preB=(unsigned)(d->current.preMs*d->fs*.001f+.5f);
    d->preFade=1;d->smoothStep=1/(d->fs*.02f);d->preStep=1/(d->fs*.04f);
    d->dcCoeff=1-chr_exp(-2.f*pi*15/d->fs);
    d->pitchHPCoeff=1-chr_exp(-2.f*pi*60/(d->fs*.5f));
    for(unsigned i=0;i<10;++i)update_target(d,i);
    for(unsigned i=0;i<8;++i)d->gains[i]=d->targetGains[i];
    d->lowCoeff=d->targetLow;d->highCoeff=d->targetHigh;
}

static void controls(Shimmer *d,volatile uint16_t *knob) {
    unsigned k[COUNT];
    for(unsigned i=0;i<COUNT;++i)k[i]=min((unsigned)maxima[i],knob[i]);
    d->target.mix=k[MIX]*.01f;d->target.decay=(k[DECAY]+10)*.1f;
    d->target.shimmer=k[SHIMMER]*.01f;d->target.voice=k[VOICE];
    d->target.low=k[LOW]+20;d->target.high=(k[HIGH]+10)*100.f;
    d->target.preMs=k[PRE];d->target.mod=k[MOD]*.01f;
    d->target.width=k[WIDTH]*.01f;d->target.trails=k[TRAILS]!=0;
    if(d->volumeRaw!=k[VOLUME]) {
        d->volumeRaw=k[VOLUME];
        d->target.volume=chr_exp2(((float)k[VOLUME]-60.f)*.16609640474437f);
    }
}

static void process(float *data,uint16_t n,volatile uint16_t *knob,
                    uint8_t *bypassType,uint8_t *on,uint16_t *tempo,uint16_t *ext) {
    (void)bypassType;(void)tempo;(void)ext;
    Shimmer *d=&state;
    controls(d,knob);
    const bool enabled=*on!=0;
    const float norm=.3535533905932738f;
    const unsigned preTarget=(unsigned)(d->target.preMs*d->fs*.001f+.5f);
    const float sstep=d->smoothStep;
    for(unsigned frame=0;frame+1<n;frame+=2) {
        if(++d->coeffTick==32) {
            d->coeffTick=0;update_target(d,d->coeffSlot);
            d->coeffSlot=(d->coeffSlot+1)%10;
            for(unsigned i=0;i<8;++i)smooth(&d->gains[i],d->targetGains[i],32*sstep);
            smooth(&d->lowCoeff,d->targetLow,32*sstep);smooth(&d->highCoeff,d->targetHigh,32*sstep);
        }
        smooth(&d->current.mix,d->target.mix,sstep);smooth(&d->current.shimmer,d->target.shimmer,sstep);
        smooth(&d->current.mod,d->target.mod,sstep);smooth(&d->current.width,d->target.width,sstep);
        smooth(&d->current.volume,d->target.volume,sstep);
        smooth(&d->active,enabled?1.f:0.f,sstep);
        smooth(&d->wetGate,enabled || d->target.trails?1.f:0.f,sstep);
        const float dry[2]={clean(data[frame]),clean(data[frame+1])};
        if(d->preFade==1 && d->preB!=preTarget) {d->preA=d->preB;d->preB=preTarget;d->preFade=0;}
        d->preFade=min(1.f,d->preFade+d->preStep);
        float input[2];
        for(unsigned ch=0;ch<2;++ch) {
            float x=bound(dry[ch],-4,4)*d->active;
            d->inHP[ch]+=d->lowCoeff*(x-d->inHP[ch]);x-=d->inHP[ch];
            put(d,&d->pre[ch],x);
            x=tap(d,&d->pre[ch],d->preA)*(1-d->preFade)+tap(d,&d->pre[ch],d->preB)*d->preFade;
            advance(&d->pre[ch]);
            for(unsigned j=0;j<4;++j)x=allpass(d,&d->diffuser[ch*4+j],x,.45f);
            input[ch]=x;
        }
        // Independent pitch return: increasing DECAY cannot add gain to
        // successive octave (or fifth) generations.
        const float s=d->current.shimmer;
        smooth(&d->pitchFeedback,s*(1.6f-.72f*s)*(d->target.voice==2?.7f:1.f),sstep);
        float shifted[2]={0};
        if(d->pitchTick==0) {
            for(unsigned ch=0;ch<2;++ch) {
                const float x=.65f*lp_process(&d->pitchDown[ch],input[ch])+d->pitchFeedback*d->pitchReturn[ch];
                d->pitchHP[ch]+=d->pitchHPCoeff*(x-d->pitchHP[ch]);shifted[ch]=x-d->pitchHP[ch];
            }
            pitch_process(&d->pitch,shifted,d->target.voice);
            for(unsigned ch=0;ch<2;++ch) {
                float x=shifted[ch];
                for(unsigned j=0;j<2;++j)x=allpass(d,&d->pitchDiffuser[ch*2+j],x,.35f);
                d->pitchReturn[ch]=bound(.88f*x,-8,8);shifted[ch]=2*d->pitchReturn[ch];
            }
        } else {
            for(unsigned ch=0;ch<2;++ch)lp_process(&d->pitchDown[ch],input[ch]);
        }
        for(unsigned ch=0;ch<2;++ch)
            input[ch]=(1-.25f*s)*(input[ch]+1.6f*s*lp_process(&d->pitchUp[ch],shifted[ch]));
        d->pitchTick^=1;
        float v[8],wet[2]={0};
        for(unsigned i=0;i<8;++i) {
            d->phase[i]+=d->phaseStep[i];
            if(d->phase[i]>=1) {
                d->phase[i]-=1;d->wanderFrom[i]=d->wanderTo[i];d->wanderTo[i]=random_wander(d);
            }
            const float t=d->phase[i],curve=t*t*(3-2*t);
            const float wander=d->wanderFrom[i]+(d->wanderTo[i]-d->wanderFrom[i])*curve;
            float x=cubic(d,&d->tank[i],lengths[i]-nestedLengths[i]+TANK_MOD*d->current.mod*wander);
            d->apPhase[i]+=d->apStep[i];
            if(d->apPhase[i]>=1.f)d->apPhase[i]-=2.f;
            const float q=d->apPhase[i],apLfo=4.f*q*(1.f-chr_fabs(q));
            x=allpass_at(d,&d->nested[i],x,.45f,
                          nestedLengths[i]-(apDepth+2)+apDepth*min(1.f,4*d->current.mod)*apLfo);
            d->dc[i]+=d->dcCoeff*(x-d->dc[i]);x-=d->dc[i];
            d->damp[i]+=d->highCoeff*(x-d->damp[i]);
            v[i]=d->damp[i]*d->gains[i];
            wet[0]+=v[i]*((i&2)?-norm:norm);wet[1]+=v[i]*((i&4)?-norm:norm);
        }
        for(unsigned stride=1;stride<8;stride*=2)
            for(unsigned base=0;base<8;base+=2*stride)
                for(unsigned j=0;j<stride;++j) {
                    const float a=v[base+j],b=v[base+j+stride];
                    v[base+j]=a+b;v[base+j+stride]=a-b;
                }
        for(unsigned i=0;i<8;++i) {
            const float x=v[i]*norm+.6f*norm*(input[0]+((i&1)?-input[1]:input[1]));
            put(d,&d->tank[i],bound(x,-16,16));advance(&d->tank[i]);
        }
        for(unsigned ch=0;ch<2;++ch) {
            float x=wet[ch];
            d->outHP[ch]+=d->lowCoeff*(x-d->outHP[ch]);x-=d->outHP[ch];
            d->outLP[ch]+=d->highCoeff*(x-d->outLP[ch]);wet[ch]=d->outLP[ch];
        }
        const float mid=.5f*(wet[0]+wet[1]),side=.5f*(wet[0]-wet[1])*d->current.width;
        const float dryGain=(1-d->active*(1-min(1.f,2*(1-d->current.mix))))*
                             (1+d->active*(d->current.volume-1));
        const float wetGain=min(1.f,2*d->current.mix)*d->wetGate*d->current.volume;
        data[frame]=dry[0]*dryGain+(mid+side)*wetGain;
        data[frame+1]=dry[1]*dryGain+(mid-side)*wetGain;
    }
}

AMPERO_EFFECT(init,process);
