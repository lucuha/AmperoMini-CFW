// C11 port of Chlorine Multi's AETHER v2; see PROVENANCE.md.
#include "aether_math.h"

// Convert the 48 kHz source's odd delay lengths at the same rate ratio.
// Keep both binary storage rings at their original capacity.
#define TANKS(X) X(683,167) X(787,193) X(915,221) X(1057,261) X(1219,305) X(1407,351) X(1617,403) X(1865,463)
#define APS(X) X(65) X(103) X(149) X(73) X(117) X(159) X(93) X(139) X(193)
#define TANK_STORAGE(len,nested) +(len)+TANK_GUARD
#define AP_STORAGE(len) +(len)
enum {
    LINES=8,TANK_GUARD=30,DELAY_FRAMES=16384,PITCH_FRAMES=2048,
    SWEEP=1411,DISPERSION=412,WINDOW_TABLE=192,HALFBAND=10,
    FLOAT_FRAMES=PITCH_FRAMES TANKS(TANK_STORAGE) APS(AP_STORAGE),
    HISTORY_BYTES=DELAY_FRAMES*sizeof(int16_t)+FLOAT_FRAMES*sizeof(float)
};
_Static_assert(8+SWEEP+DISPERSION+3<PITCH_FRAMES,"grain reads fit pitch ring");
_Static_assert((DELAY_FRAMES&(DELAY_FRAMES-1))==0,"delay ring is binary");
_Static_assert((DELAY_FRAMES*sizeof(int16_t))%sizeof(float)==0,"float history is aligned");
_Static_assert(sizeof(float)==sizeof(uint32_t),"AETHER assumes IEEE binary32");

#define LEN(n,a) n,
#define NESTED(n,a) a,
#define DIFF(n) n,
static const unsigned tankLength[LINES]={TANKS(LEN)};
static const unsigned tankAllpass[LINES]={TANKS(NESTED)};
static const unsigned diffuserLength[9]={APS(DIFF)};
#undef LEN
#undef NESTED
#undef DIFF
#undef TANK_STORAGE
#undef AP_STORAGE
#undef TANKS
#undef APS

static const float apDepth=6.f;
static const float apRate[LINES]={.401f,.349f,.307f,.263f,.223f,.181f,.149f,.113f};
static const float tankOutput[LINES]={.83f,.61f,.74f,.89f,.67f,.79f,.71f,.87f};
static const float tankRate[LINES]={.43f,.59f,.73f,.89f,1.13f,1.37f,1.61f,1.87f};

enum Param { MIX,SPACE,DECAY,COLOR,DELAY,SPREAD,FEEDBACK,MOD,PITCH,PITCH_MIX,
             VOICES,DETUNE,DIFFUSE,SHIMMER,MOTION,COUNT,VOLUME=COUNT };
static const int16_t minimum[COUNT]={0,0,5,0,10,0,0,0,-12,0,1,0,0,0,0};
static const int16_t maximum[COUNT]={100,100,600,100,590,100,100,100,12,100,2,30,100,100,100};
static const int16_t defaults[COUNT]={40,75,180,55,320,75,55,25,12,15,2,8,75,35,30};

typedef struct { float x[HALFBAND],y[HALFBAND]; } HalfbandState;
typedef struct { float *data;unsigned size,pos; } Line;
typedef struct { int16_t *data;unsigned pos; } Delay;
typedef struct { float s,c,k; } Osc;
typedef struct { float phase,rate,from,to; } Wander;
typedef struct { float b0,b1,b2,a1,a2,z1,z2; } Biquad;
typedef struct {
    Line line;
    Biquad lowpass[2];
    float window[WINDOW_TABLE+1],phase[2],offset[2][2][3];
    uint32_t random;
    float ratio[2],gain[2];
} Pitch;
typedef struct {
    bool enabled,evenPhase;
    float fe,target[COUNT],smooth[COUNT];
    float active,dryGain,wetGain,dryTarget,wetTarget;
    float spread,shimmer,feedback,pitchMix,width,inputDiffusion,loopDiffusion;
    float tapLevel,tapModulation,motionDepth,delayTarget,scale,gainScale;
    float highCoefficient,inputCoefficient,tankLowCoefficient,loopLowCoefficient,lowCut60,dcCut;
    float activeStep,tapStep,tapFrom,tapTo,spreadFrom,spreadTo,tapFade;
    unsigned voices,control;
    uint32_t random;
    float evenInput[2],pendingWet[2];
    float interpolation[LINES],outputInterpolation[LINES],wanderValue[LINES],lineLength[LINES],lineGain[LINES];
    HalfbandState decimator[2],interpolator[2];
    Delay delay;
    Line tank[LINES];
    float apPhase[LINES],apState[LINES],apStep[LINES],apSway;
    Line nested[LINES],diffuser[9];
    Wander wander[LINES];
    Osc tapLfo[4];
    float inputLow[2],inputHigh[2],wetDc[2],tankLow[LINES],tankHigh[LINES],loopLow,loopHigh;
    Pitch pitch;
#ifdef AMPERO_FLEX_OVERLAY
    unsigned volumeRaw;
    float volume,volumeTarget;
#endif
} Aether;
static Aether state;

// Preserve normal finite samples, while eliminating non-finite inputs and
// subnormal delay/tank state.
static inline float clean(float x) {
    const uint32_t first=as_bits(1e-25f)+1u;
    return ((as_bits(x)&0x7fffffffu)-first<0x7f800000u-first)?x:0.f;
}
static inline float signed_mag(float mag,float sign) {
    return from_bits(as_bits(mag)|(as_bits(sign)&0x80000000u));
}
static inline float safety(float x) {
    x=clean(x);const float a=chr_fabs(x);
    return a<=2.f?x:signed_mag(2.f+2.f*(a-2.f)/a,x);
}
static inline float limit2(float x) {
    x=clean(x);const float a=chr_fabs(x);
    return a<=1.f?x:signed_mag(1.f+(a-1.f)/a,x);
}
static inline float cubic(float a,float b,float c,float d,float t) {
    const float ba=b-a,cb=c-b,dc=d-c;
    const float k=ba+dc-2.f*cb;
    return b+.5f*t*(ba+cb+t*(cb-ba-k+t*k));
}

static const float halfband[HALFBAND]={
    .04676136f,.1707625974f,.3341400288f,.4991085561f,.6419890244f,
    .7544768035f,.8382769087f,.8995101908f,.9453230538f,.9825617039f};
static inline float half_path(HalfbandState *f,float s,unsigned first) {
    for(unsigned i=first;i<HALFBAND;i+=2) {
        const float t=(s-f->y[i])*halfband[i]+f->x[i];
        f->x[i]=s;f->y[i]=clean(t);s=f->y[i];
    }
    return s;
}
static inline float decimate(HalfbandState *f,float even,float odd) {
    const float a=half_path(f,odd,0),b=half_path(f,even,1);
    return .5f*(a+b);
}
static inline void interpolate(HalfbandState *f,float x,float *even,float *odd) {
    *even=half_path(f,x,0);*odd=half_path(f,x,1);
}

static inline void bind(Line *l,float *mem,unsigned size) {
    *l=(Line){.data=mem,.size=size};
}
static inline void line_push(Line *l,float x) {
    l->data[l->pos]=clean(x);
    if(++l->pos==l->size)l->pos=0;
}
static inline float line_read(const Line *l,float delay) {
    float pos=(float)l->pos-delay;
    if(pos<0)pos+=l->size;
    unsigned i=(unsigned)pos;
    const float t=pos-i;
    if(i>=l->size)i-=l->size;
    const unsigned a=i?i-1:l->size-1,c=i+1<l->size?i+1:0,d=c+1<l->size?c+1:0;
    return cubic(l->data[a],l->data[i],l->data[c],l->data[d],t);
}
// Allpass interpolation is flat in magnitude; an integer delay is exact.
static inline float line_read_ap(const Line *l,float delay,float *last) {
    const unsigned lower=(unsigned)(delay-.5f);
    const float fraction=delay-lower,eta=(1-fraction)/(1+fraction);
    const unsigned now=(l->pos>=lower?l->pos:l->pos+l->size)-lower;
    const unsigned older=now?now-1:l->size-1;
    return *last=clean(eta*(l->data[now]-*last)+l->data[older]);
}
static inline float allpass(Line *l,float x,float gain) {
    const float y=l->data[l->pos]-gain*x;
    line_push(l,x+gain*y);
    return y;
}
static inline float allpass_at(Line *l,float x,float gain,float delay,float *last) {
    const float y=line_read_ap(l,delay,last)-gain*x;
    line_push(l,x+gain*y);
    return y;
}
static inline void delay_push(Delay *l,float x) {
    const float scaled=max(-32767.f,min(32767.f,clean(x)*16384.f));
    l->data[l->pos]=(int16_t)scaled;
    l->pos=(l->pos+1)&(DELAY_FRAMES-1);
}
static inline float delay_read(const Delay *l,float delay) {
    const float pos=(float)(l->pos+DELAY_FRAMES)-delay;
    const unsigned i=(unsigned)pos,mask=DELAY_FRAMES-1;
    const float t=pos-i;
    return (1.f/16384.f)*cubic(l->data[(i-1)&mask],l->data[i&mask],
                                l->data[(i+1)&mask],l->data[(i+2)&mask],t);
}
static inline float tap_osc(Osc *o) {o->s+=o->k*o->c;o->c-=o->k*o->s;return o->s;}
static inline float next_rand(uint32_t *s) {
    uint32_t v=*s;v^=v<<13;v^=v>>17;v^=v<<5;*s=v;
    return (v>>8)*(2.f/16777216.f)-1.f;
}
static inline float wander_tick(Wander *w,uint32_t *r) {
    w->phase+=w->rate;
    if(w->phase>=1) {w->phase-=1;w->from=w->to;w->to=next_rand(r);}
    const float t=w->phase*w->phase*(3-2*w->phase);
    return w->from+(w->to-w->from)*t;
}
static inline float onepole(float *z,float x,float a) {return *z=clean(*z+a*(x-*z));}
static inline float highpass(float *z,float x,float a) {return x-onepole(z,x,a);}
static inline void biquad_lp(Biquad *f,float c,float s,float q) {
    const float a=s/(2*q),inv=1/(1+a);
    f->b0=(1-c)*.5f*inv;f->b1=2*f->b0;f->b2=f->b0;f->a1=-2*c*inv;f->a2=(1-a)*inv;
}
static inline float biquad_process(Biquad *f,float x) {
    const float y=f->b0*x+f->z1;
    f->z1=clean(f->b1*x-f->a1*y+f->z2);f->z2=clean(f->b2*x-f->a2*y);
    return y;
}
static void hadamard(float v[LINES]) {
    for(unsigned stride=1;stride<LINES;stride*=2)
        for(unsigned base=0;base<LINES;base+=2*stride)
            for(unsigned j=0;j<stride;++j) {
                const float a=v[base+j],b=v[base+j+stride];
                v[base+j]=a+b;v[base+j+stride]=a-b;
            }
    for(unsigned i=0;i<LINES;++i)v[i]*=.35355339059f;
}

static inline float offset_random(Pitch *p) {return (next_rand(&p->random)*.5f+.5f)*DISPERSION;}
static void pitch_init(Pitch *p,float *mem) {
    bind(&p->line,mem,PITCH_FRAMES);
    for(unsigned i=0;i<=WINDOW_TABLE;++i)p->window[i]=(1-chr_cos(2*pi*i/WINDOW_TABLE))/3;
    p->random=0x92d68ca1u;
    for(unsigned v=0;v<2;++v) {
        p->phase[v]=v*.29f;p->gain[v]=v?0.f:1.f;p->ratio[v]=2;
        for(unsigned ch=0;ch<2;++ch)
            for(unsigned h=0;h<3;++h)p->offset[v][ch][h]=offset_random(p);
    }
    for(unsigned i=0;i<2;++i)p->lowpass[i]=(Biquad){.b0=1};
}
static void pitch_prepare(Pitch *p,float rate,float maxRatio) {
    const float frequency=min(.45f*rate,.43f*rate/max(1.f,maxRatio));
    const float w=2*pi*frequency/rate,c=chr_cos(w),s=chr_sin(w);
    biquad_lp(&p->lowpass[0],c,s,.541196f);biquad_lp(&p->lowpass[1],c,s,1.306563f);
}
static void pitch_process(Pitch *p,float x,unsigned voices,float out[2]) {
    line_push(&p->line,biquad_process(&p->lowpass[1],biquad_process(&p->lowpass[0],x)));
    out[0]=out[1]=0;
    float power=0;
    for(unsigned v=0;v<2;++v) {
        p->gain[v]+=(.0015f*24000.f/22050.f)*((voices>v?1.f:0.f)-p->gain[v]);
        power+=p->gain[v]*p->gain[v];
        const float step=(1-p->ratio[v])/SWEEP,previous=p->phase[v];
        p->phase[v]+=step;
        if(p->phase[v]<0)p->phase[v]+=1;
        if(p->phase[v]>=1)p->phase[v]-=1;
        if(p->gain[v]<1e-5f)continue;
        const float unity=max(0.f,1.f-chr_fabs(p->ratio[v]-1.f)*600.f);
        for(unsigned c=0;c<2;++c) {
            float y=0;
            for(unsigned h=0;h<3;++h) {
                const float shift=h*(1.f/3)+c*(1.f/6);
                float phase=p->phase[v]+shift,before=previous+shift;
                if(phase>=1)phase-=1;
                if(before>=1)before-=1;
                if(chr_fabs(phase-before)>.5f)p->offset[v][c][h]=offset_random(p);
                const float t=phase*WINDOW_TABLE;
                const unsigned i=min((unsigned)(WINDOW_TABLE-1),(unsigned)t);
                const float weight=p->window[i]+(p->window[i+1]-p->window[i])*(t-i);
                y+=weight*line_read(&p->line,8+phase*SWEEP+p->offset[v][c][h]);
            }
            if(unity>0)y+=unity*(line_read(&p->line,8+SWEEP*.5f+v*37+c*23)-y);
            out[c]+=p->gain[v]*y;
        }
    }
    const float norm=1.41f/chr_sqrt(max(1.f,power));
    out[0]*=norm;out[1]*=norm;
}
static inline float clamp_delay(float x) {return max(3.f,min((float)(DELAY_FRAMES-3),x));}
static inline float mix_step(float x,float target,float step,float snap) {
    const float next=x+(target-x)*step;
    return (as_bits(x)==as_bits(next)||below(target-next,snap))?target:next;
}
static void update_control(Aether *s,bool force) {
    const float k=16.f/(.04f*s->fe);
    const float beforeColor=s->smooth[COLOR],beforeDecay=s->smooth[DECAY];
    const float beforePitch=s->smooth[PITCH],beforeDetune=s->smooth[DETUNE];
    for(unsigned i=0;i<COUNT;++i)s->smooth[i]=mix_step(s->smooth[i],s->target[i],force?1.f:k,.001f);
    const float mix=s->smooth[MIX]*.01f;
    s->dryTarget=1-s->active*(1-min(1.f,2*(1-mix)));
    s->wetTarget=min(1.f,2*mix);
    s->spread=s->smooth[SPREAD]*.01f;
    const float space=s->smooth[SPACE]*.01f,diffuse=s->smooth[DIFFUSE]*.01f;
    s->shimmer=s->smooth[SHIMMER]*.01f;s->feedback=.9f*s->smooth[FEEDBACK]*.01f;
    s->pitchMix=s->smooth[PITCH_MIX]*.01f;
    s->width=.55f+.45f*s->spread+.15f*space;
    s->inputDiffusion=.6f*diffuse;s->loopDiffusion=.5f*diffuse;s->tapLevel=.5f-.3f*diffuse;
    s->tapModulation=s->smooth[MOD]*.33075f;
    s->motionDepth=s->smooth[MOTION]*.2205f;
    s->apSway=apDepth*min(1.f,s->smooth[MOTION]*(1/30.f));
    s->delayTarget=s->smooth[DELAY]*.001f*s->fe;
    s->voices=(unsigned)s->target[VOICES];
    const float scaleTarget=.45f+.55f*space;
    s->scale=mix_step(s->scale,scaleTarget,force?1.f:.03f,1e-6f);
    if(force || beforeColor!=s->smooth[COLOR]) {
        const float color=s->smooth[COLOR]*.01f;
        const float high=color<.5f?1200*chr_pow(8000.f/1200,color*2):8000*chr_pow(1.5f,(color-.5f)*2);
        s->highCoefficient=color>=1.f?1.f:min(1.f,1-chr_exp(-2*pi*high/s->fe));
        s->inputCoefficient=color>=1.f?1.f:min(1.f,1-chr_exp(-2*pi*1.5f*high/s->fe));
        const float low=color<=.5f?20.f:20*chr_pow(12.5f,(color-.5f)*2);
        s->tankLowCoefficient=1-chr_exp(-2*pi*low/s->fe);
        s->loopLowCoefficient=1-chr_exp(-2*pi*max(60.f,low)/s->fe);
    }
    if(force || beforeDecay!=s->smooth[DECAY] || chr_fabs(s->scale-s->gainScale)>.001f) {
        s->gainScale=s->scale;
        for(unsigned i=0;i<LINES;++i)
            s->lineGain[i]=chr_exp(-6.90775528f*(s->scale*tankLength[i]-(apDepth+2))/(s->fe*s->smooth[DECAY]*.1f));
    }
    const float drift=s->wanderValue[0]*s->smooth[MOTION]*.0008f,detune=s->smooth[DETUNE]/200.f;
    for(unsigned v=0;v<2;++v)
        s->pitch.ratio[v]=chr_exp2((s->smooth[PITCH]+(v?detune:-detune)+(v?-drift:drift))/12.f);
    if(force || beforePitch!=s->smooth[PITCH] || beforeDetune!=s->smooth[DETUNE])
        pitch_prepare(&s->pitch,s->fe,max(s->pitch.ratio[0],s->pitch.ratio[1])*1.01f);
    if(force) {
        s->activeStep=1.f/(.02f*s->fe);s->tapStep=1.f/(.06f*s->fe);
        s->lowCut60=1-chr_exp(-2*pi*60/s->fe);s->dcCut=1-chr_exp(-2*pi*20/s->fe);
    }
}

static void run_engine(Aether *s,const float input[2],float out[2]) {
    if((s->control++&15u)==0)update_control(s,false);
    s->active+=max(-s->activeStep,min(s->activeStep,(s->enabled?1.f:0.f)-s->active));
    float x[2];
    for(unsigned c=0;c<2;++c) {
        float v=highpass(&s->inputLow[c],input[c]*s->active,s->lowCut60);
        for(unsigned j=0;j<3;++j)v=allpass(&s->diffuser[c*3+j],v,s->inputDiffusion);
        x[c]=onepole(&s->inputHigh[c],v,s->inputCoefficient);
    }
    const float mono=.5f*(x[0]+x[1]);
    if(s->tapFade>=1&&(chr_fabs(s->delayTarget-s->tapTo)>.5f || chr_fabs(s->spread-s->spreadTo)>.002f)) {
        s->tapFrom=s->tapTo;s->spreadFrom=s->spreadTo;s->tapTo=s->delayTarget;s->spreadTo=s->spread;s->tapFade=0;
    }
    float taps0[4];
    const float w=s->tapFade*s->tapFade*(3-2*s->tapFade);
    for(unsigned k=0;k<4;++k) {
        const float wobble=tap_osc(&s->tapLfo[k])*s->tapModulation,factor=.19f*k;
        const float to=delay_read(&s->delay,clamp_delay(chr_floor(.5f+s->tapTo*(1-s->spreadTo*factor))+wobble));
        if(s->tapFade>=1)taps0[k]=to;
        else {
            const float from=delay_read(&s->delay,clamp_delay(chr_floor(.5f+s->tapFrom*(1-s->spreadFrom*factor))+wobble));
            taps0[k]=from+(to-from)*w;
        }
    }
    s->tapFade=min(1.f,s->tapFade+s->tapStep);
    const float taps[2]={.5f*(taps0[0]+taps0[3]),.5f*(taps0[1]+taps0[2])};
    float pitched[2];pitch_process(&s->pitch,.5f*mono+taps0[0],s->voices,pitched);
    const float pitchMono=.5f*(pitched[0]+pitched[1]);
    // Pitch return lives in the main delay loop, not in the FDN feedback.
    float loop=(1-s->shimmer)*taps0[0]+s->shimmer*pitchMono;
    for(unsigned j=0;j<3;++j)loop=allpass(&s->diffuser[6+j],loop,s->loopDiffusion);
    loop=onepole(&s->loopHigh,loop,s->highCoefficient);
    loop=highpass(&s->loopLow,loop,s->loopLowCoefficient);
    delay_push(&s->delay,limit2(mono+s->feedback*loop));
    float v[LINES],late[2]={0};
    for(unsigned i=0;i<LINES;++i)s->wanderValue[i]=wander_tick(&s->wander[i],&s->random);
    for(unsigned i=0;i<LINES;++i) {
        const float length=s->scale*tankLength[i]-tankAllpass[i];
        s->lineLength[i]=length;
        const float moving=length+s->wanderValue[i]*s->motionDepth;
        s->apPhase[i]+=s->apStep[i];if(s->apPhase[i]>=1.f)s->apPhase[i]-=2.f;
        const float q=s->apPhase[i],sway=s->apSway*4.f*q*(1.f-chr_fabs(q));
        const float a=line_read_ap(&s->tank[i],moving,&s->interpolation[i]);
        const float y=allpass_at(&s->nested[i],a,.45f,(float)tankAllpass[i]-(apDepth+2)+sway,&s->apState[i]);
        float shaped=onepole(&s->tankHigh[i],y,s->highCoefficient);
        shaped=highpass(&s->tankLow[i],shaped,s->tankLowCoefficient)*s->lineGain[i];
        v[i]=shaped;
        const float outDelay=tankOutput[i]*length+s->wanderValue[(i+3)&7]*s->motionDepth;
        const float o=line_read_ap(&s->tank[i],outDelay,&s->outputInterpolation[i])*((i&2)?-.5f:.5f);
        late[i&1]+=o;
    }
    hadamard(v);
    const float inject[2]={.45f*(x[0]+.6f*taps[0]+.5f*s->shimmer*pitched[0]),
                           .45f*(x[1]+.6f*taps[1]+.5f*s->shimmer*pitched[1])};
    for(unsigned i=0;i<LINES;++i)line_push(&s->tank[i],safety(v[i]+inject[i&1]));
    float wet[2];
    for(unsigned c=0;c<2;++c)wet[c]=.9f*late[c]+s->tapLevel*taps[c]+s->pitchMix*pitched[c];
    const float mid=.5f*(wet[0]+wet[1]),side=.5f*(wet[0]-wet[1])*s->width;
    out[0]=.5f*safety(highpass(&s->wetDc[0],mid+side,s->dcCut));
    out[1]=.5f*safety(highpass(&s->wetDc[1],mid-side,s->dcCut));
    const float gainStep=.004f*24000.f/22050.f;
    s->dryGain=mix_step(s->dryGain,s->dryTarget,gainStep,1e-5f);
    s->wetGain=mix_step(s->wetGain,s->wetTarget,gainStep,1e-5f);
#ifdef AMPERO_FLEX_OVERLAY
    s->volume=mix_step(s->volume,s->volumeTarget,gainStep,1e-5f);
#endif
}

static void init(uint16_t *knob,uint16_t *tempo) {
    (void)knob;(void)tempo;
    Aether *s=&state;
    memset(s,0,sizeof *s);
    void *memory=AMPERO_SDRAM;
    memset(memory,0,HISTORY_BYTES);
    s->delay.data=memory;
    float *d=(float *)(s->delay.data+DELAY_FRAMES);
    const float fe=AMPERO_SAMPLE_RATE*.5f;
    s->fe=fe;s->enabled=s->evenPhase=true;s->active=1;
#ifdef AMPERO_FLEX_OVERLAY
    s->volume=s->volumeTarget=1;s->volumeRaw=60;
#endif
    for(unsigned i=0;i<LINES;++i) {
        const unsigned size=tankLength[i]-tankAllpass[i]+TANK_GUARD;
        bind(&s->tank[i],d,size);d+=size;
        bind(&s->nested[i],d,tankAllpass[i]);d+=tankAllpass[i];
        const float w=i*.371f,p=.53f*i+.7f;
        s->wander[i]=(Wander){.phase=w-chr_floor(w),.rate=tankRate[i]/fe};
        s->apPhase[i]=p-2.f*chr_floor(.5f*p)-1.f;s->apStep[i]=2*apRate[i]/fe;
    }
    for(unsigned i=0;i<9;++i) {bind(&s->diffuser[i],d,diffuserLength[i]);d+=diffuserLength[i];}
    pitch_init(&s->pitch,d);
    for(unsigned k=0;k<4;++k) {
        s->tapLfo[k].k=2*pi*(.31f+.07f*k)/fe;
        s->tapLfo[k].s=chr_sin(k*1.9f);s->tapLfo[k].c=chr_cos(k*1.9f);
    }
    s->random=0x43a9b27du;
    for(unsigned i=0;i<LINES;++i) {
        s->wander[i].from=next_rand(&s->random);s->wander[i].to=next_rand(&s->random);
    }
    for(unsigned i=0;i<COUNT;++i)s->target[i]=s->smooth[i]=defaults[i];
    update_control(s,true);
    s->tapFrom=s->tapTo=s->delayTarget;s->spreadFrom=s->spreadTo=s->spread;s->tapFade=1;
    s->dryGain=s->dryTarget;s->wetGain=s->wetTarget;
}

static void process(float *data,uint16_t count,volatile uint16_t *knob,
                    uint8_t *bypassType,uint8_t *on,uint16_t *tempo,uint16_t *ext) {
    (void)bypassType;(void)tempo;(void)ext;
    Aether *s=&state;
    for(unsigned i=0;i<COUNT;++i) {
        const unsigned span=(unsigned)(maximum[i]-minimum[i]);
        s->target[i]=(int)min(span,knob[i])+minimum[i];
    }
#ifdef AMPERO_FLEX_OVERLAY
    const unsigned volume=min(72u,knob[VOLUME]);
    if(volume!=s->volumeRaw) {
        s->volumeRaw=volume;
        s->volumeTarget=chr_exp2(((float)volume-60.f)*.16609640474437f);
    }
#endif
    s->enabled=*on!=0;
    for(unsigned n=0;n+1<count;n+=2) {
        const float dry[2]={clean(data[n]),clean(data[n+1])};
        float wet[2];
        if(s->evenPhase) {
            for(unsigned c=0;c<2;++c) {s->evenInput[c]=safety(dry[c]);wet[c]=s->pendingWet[c];}
        } else {
            float input[2],engine[2];
            for(unsigned c=0;c<2;++c)input[c]=decimate(&s->decimator[c],s->evenInput[c],safety(dry[c]));
            run_engine(s,input,engine);
            for(unsigned c=0;c<2;++c)interpolate(&s->interpolator[c],engine[c],&wet[c],&s->pendingWet[c]);
        }
        s->evenPhase=!s->evenPhase;
#ifdef AMPERO_FLEX_OVERLAY
        const float dg=s->dryGain*(1+s->active*(s->volume-1.f)),wg=s->wetGain*s->volume;
#else
        const float dg=s->dryGain,wg=s->wetGain;
#endif
        data[n]=clean(dry[0]*dg+wet[0]*wg);
        data[n+1]=clean(dry[1]*dg+wet[1]*wg);
    }
}
AMPERO_EFFECT(init,process);
