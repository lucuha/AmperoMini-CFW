/* Nimbus fixed-memory native C port at 44.1 kHz.
 * Source: lucuha/luchlorine Firmware/Core/Inc/nimbus_dsp.hpp, Unlicense.
 * The normalized timing is converted from 48 kHz. FREEZE intentionally absent. */
#include "ampero_effect.h"
#include "effect_math.h"

/* The FPv5 numeric min/max instructions avoid FP status transfers
 * in the inner loops. Keep the portable path for host builds. */
#if defined(__clang__) && defined(__ARM_ARCH_7EM__) && defined(__ARM_FP) && (__ARM_FP & 4)
#define nvMin __builtin_fminf
#define nvMax __builtin_fmaxf
#else
#define nvMin am_minf
#define nvMax am_maxf
#endif
static float nvClamp(float x, float lo, float hi){return nvMin(nvMax(x,lo),hi);}

/* Single list per delay bank ensures audited footprint and ring lengths
 * cannot diverge when future sample-rate retuning changes a length. */
#define TANK_LIST(X) X(783) X(947) X(1129) X(1295) X(1471) X(1633) X(1826) X(2002)
#define AP_LIST(X) X(117) X(150) X(183) X(220) X(258) X(291) X(330) X(365)
#define DIFF_LIST(X) X(65) X(104) X(159) X(221) X(73) X(117) X(166) X(236)
#define ADD(n) + (n)
#define ITEM(n) n,
enum { BANDS=24, S=44100, PRE_N=S/5+2, CHORUS=647,
  FLOATS=CHORUS+8*34 TANK_LIST(ADD) AP_LIST(ADD) DIFF_LIST(ADD),
  CHR_NIMBUS_HISTORY=4*FLOATS+4*PRE_N };
_Static_assert(S==AMPERO_SAMPLE_RATE,"recalculate Nimbus sample counts");
_Static_assert(sizeof(float)==4 && sizeof(int16_t)==2,"Nimbus format");
_Static_assert(CHR_NIMBUS_HISTORY==95528,"sync audited SDRAM extent");
static const uint16_t lengths[]={TANK_LIST(ITEM)};
static const uint16_t apLengths[]={AP_LIST(ITEM)};
static const uint16_t diffuserLengths[]={DIFF_LIST(ITEM)};
#undef ADD
#undef ITEM
static const float rates[]={.113f,.149f,.181f,.223f,.263f,.307f,.349f,.401f};
static const float apRates[]={.802f,.698f,.614f,.526f,.446f,.362f,.298f,.226f};
typedef struct {uint16_t offset,len,pos;} Line;
typedef struct {float b,a1,a2,s1,s2;} Resonator;
typedef struct {Resonator in,oct,third;float harmonics,power,gate,last,env,swell,c,isin,release,body;} Band;
static struct {
    Line tank[8],ap[8],diff[8],chorus;
    Band band[BANDS];
    float phase[8],aphase[8],damp[8],gain[8],dampcoef[8];
    float inhi[2],inlo[2],polehi,polelo,decay,tone,room,targetRoom,diffg,apg;
    float mix,mod,shimmer,volume,activity,ensLevel,coreLow;
    float preA,preB,preFade;
    float last,held,ensHi[2],cphase[2],bFast,bSlow,bGain,bLow[2][2];
    float midPower,sidePower,sideBlend,midSide,sideSign,sidePolarity,anti[2];
    float powerCoeff,gateCoeff,swellAttack,bAttack,bRelease,bFastAttack,bSmooth,bSplit,ensHp;
    float antiCoeff;
    unsigned prepos,control,odd,gateCycle,ensDirty;
} st;
static float *history(void){return (float*)AMPERO_SDRAM;}
static int16_t *predelay(void){return (int16_t*)(history()+FLOATS);}
static float knob(unsigned a,unsigned m){return a>m?(float)m:(float)a;}
static float pole(float ms,float r){return am_one_minus_exp_neg(1000.f/(ms*r));}
static float hz(float f){return am_one_minus_exp_neg(AM_TWO_PI*f/S);}
static void smooth(float*x,float t,float step){*x+=(t-*x)*step;if(am_fabsf(t-*x)<.0001f)*x=t;}
static unsigned lineinit(Line *l,unsigned off,unsigned len){*l=(Line){off,len,0};return off+len;}
static void wr(Line*l,float x){history()[l->offset+l->pos]=x;}
static void advance(Line*l){if(++l->pos==l->len)l->pos=0;}
static unsigned older(unsigned p,unsigned n){return p?p-1:n-1;}
static unsigned at(const Line*l,unsigned delay){return l->pos>=delay?l->pos-delay:l->pos+l->len-delay;}
static float lerp(const Line*l,float d)
{
    d=nvClamp(d,0,l->len-1);unsigned n=(unsigned)d,p=at(l,n);
    const float *h=history()+l->offset;
    return h[p]+(d-n)*(h[older(p,l->len)]-h[p]);
}
static float cubic(const Line*l,float d)
{
    d=nvClamp(d,2,l->len-2);
    unsigned n=(unsigned)d,p=at(l,n);
    const float *h=history()+l->offset;
    float f=d-n,xn,x0=h[p],x1,x2;
    /* The four taps are contiguous unless p is 0, 1 or len-1.
     * Every tank and allpass here has at least four samples. */
    if(__builtin_expect(p-2u<(unsigned)l->len-3u,1)){
        xn=h[p+1];x1=h[p-1];x2=h[p-2];
    }else{
        unsigned p1=older(p,l->len);
        xn=h[p+1==l->len?0:p+1];x1=h[p1];x2=h[older(p1,l->len)];
    }
    /* Constant reciprocals trade single-precision rounding for three
     * fewer hardware divides per interpolated tap. */
    float c1=x1-xn*(1.f/3.f)-.5f*x0-x2*(1.f/6.f);
    float c2=.5f*(xn+x1)-x0,c3=(x2-xn)*(1.f/6.f)+.5f*(x0-x1);
    return ((c3*f+c2)*f+c1)*f+x0;
}
static float ap(Line*l,float x,float g){float y=history()[l->offset+l->pos]-g*x;wr(l,x+g*y);advance(l);return y;}
static float rsqrt(float x){union{float f;uint32_t u;} y={x};y.u=0x5f3759dfu-(y.u>>1);float r=y.f;r*=1.5f-.5f*x*r*r;return r*(1.5f-.5f*x*r*r);}
static void design(Resonator*b,float f,float q)
{
    float w=AM_TWO_PI*f/(S*.5f),t=am_sinf(w*.5f),a=am_sinf(w)/(2*q);
    b->b=a/(1+a);b->a1=(-2+4*t*t)/(1+a);b->a2=(1-a)/(1+a);
}
static float res(Resonator*b,float x){float y=b->b*x+b->s1;b->s1=-b->a1*y+b->s2;b->s2=-b->b*x-b->a2*y;return y;}
static void resetensemble(void)
{
    for(unsigned j=0;j<BANDS;j++){
        Band *b=&st.band[j];
        b->in.s1=b->in.s2=b->oct.s1=b->oct.s2=b->third.s1=b->third.s2=0;
        b->last=b->env=b->swell=b->power=b->gate=0;
    }
    st.last=st.held=0;st.odd=st.gateCycle=0;
    st.midPower=st.sidePower=st.sideBlend=st.midSide=st.anti[0]=st.anti[1]=0;
    st.sideSign=st.sidePolarity=1.f;st.bFast=st.bSlow=0;st.bGain=1;
    memset(st.bLow,0,sizeof st.bLow);memset(st.ensHi,0,sizeof st.ensHi);
    memset(history()+st.chorus.offset,0,CHORUS*sizeof(float));st.ensDirty=0;
}
static float bands(float x,float forte)
{
    float k=st.shimmer*(1.f/.7f);
    const float ku=.8f+.1f*nvMax(0,1-k)-.11f*forte;
    /* Bring up the third harmonic in the low/middle desks, without
     * brightening the whole bank or boosting high-frequency aliases. */
    const float k2=(.80f-.22f*forte)*k,k3=.35f*k,thirdBody=.32f*forte*k;
    const float swellAttack=st.swellAttack*(1-.28f*forte);
    float sum=0;
    if(!(st.gateCycle++&3))for(unsigned j=0;j<BANDS;j++){
        Band *b=&st.band[j];
        const float n=nvMax(j?st.band[j-1].power:0,j+1<BANDS?st.band[j+1].power:0);
        /* A softer spectral dominance curve avoids a hard jump where
         * two partials share adjacent subbands, without pitch tracking. */
        const float relative=b->power/(b->power+n+1e-20f);
        const float t=nvClamp((relative-.22f)*(1.f/.49f),0,1);
        b->gate+=st.gateCoeff*(t*t*(3-2*t)-b->gate);
    }
    for(unsigned j=0;j<BANDS;j++){
        Band *b=&st.band[j];
        float y=res(&b->in,x),e=(y*y-2*b->c*y*b->last+b->last*b->last)*b->isin;b->last=y;
        b->env=nvMax(nvMax(e,0),b->env*b->release);b->power+=st.powerCoeff*(b->env-b->power);
        float r=rsqrt(b->env+1e-18f),amp=b->env*r,u=nvClamp(y*r,-1,1);
        b->swell=nvMin(amp,b->swell+swellAttack*(amp-b->swell));
        float h=b->swell*b->gate*b->harmonics,v=u*u;
        sum+=b->swell*ku*u+res(&b->oct,h*k2*(2*v-1))+res(&b->third,h*(k3+thirdBody*b->body)*u*(4*v-3));
    }
    return sum;
}
static float wave(float v){return 4*v*(1-am_fabsf(v));}
static void ensemble(float x,float forte,float out[3])
{
    st.ensDirty=1;float sum=st.last;
    /* Two modest anti-alias poles before the half-rate resonator bank.
     * The pair also reduces brittle pick-edge energy driving the bloom. */
    st.anti[0]+=st.antiCoeff*(x-st.anti[0]);
    st.anti[1]+=st.antiCoeff*(st.anti[0]-st.anti[1]);
    if(st.odd){st.last=bands(.5f*(st.held+st.anti[1]),forte);sum=.5f*(sum+st.last);}
    else st.held=st.anti[1];
    st.odd^=1;
    for(unsigned i=0;i<2;i++){
        st.ensHi[i]+=st.ensHp*(sum-st.ensHi[i]);sum-=st.ensHi[i];
    }
    wr(&st.chorus,.6f*sum);
    st.cphase[0]+=1.8f/S;st.cphase[1]+=12.2f/S;
    for(unsigned i=0;i<2;i++)if(st.cphase[i]>=1)st.cphase[i]-=2;
    float taps[3];
    for(unsigned j=0;j<3;j++){
        float p=st.cphase[0]+j*(2.f/3),q=st.cphase[1]+j*(2.f/3);
        if(p>=1)p-=2;
        if(q>=1)q-=2;
        /* The three section taps use staggered modulation phases.
         * With Forte, favor slow pitch drift over synchronized fast flutter. */
        taps[j]=lerp(&st.chorus,(7.5f+(2.4f+.38f*forte)*j)*(.001f*S)
            +((50.f+7.f*forte)*wave(p)+(4.f-2.8f*forte)*wave(q))*(S/48000.f));
    }
    const float center=.55f-.23f*forte;
    out[0]=(.62f+.12f*forte)*(taps[0]+center*taps[1]);
    out[1]=(.62f+.12f*forte)*(taps[2]+center*taps[1]);
    out[2]=(.55f-.29f*forte)*lerp(&st.chorus,9.9f*.001f*S);advance(&st.chorus);
}
static void controls(float decay,float tone)
{
    float d=st.decay,t=st.tone;
    smooth(&st.decay,decay,32.f/(.05f*S));smooth(&st.tone,tone,32.f/(.05f*S));
    if(d==st.decay&&t==st.tone&&st.polelo>0)return;
    d=st.decay;t=st.tone;
    float v=nvMin(1,d/.46f);
    st.targetRoom=.3f+.7f*v*v*(3-2*v);
    st.polelo=t>=.995f?1:hz(1200*am_powf(12,t));
    st.polehi=hz(60);st.diffg=.5f+.22f*d;st.apg=.3f+.35f*d;
    float rt=.3f*am_powf(200,d), ratio=.125f*am_powf(8,t);
    /* Control rate only: avoid eight copies of the exp approximation. */
#ifdef __clang__
    #pragma clang loop unroll(disable)
#endif
    for(unsigned i=0;i<8;i++){
        float loop=lengths[i]*st.targetRoom+17+apLengths[i]-11;
        float ln=-6.907755279f*loop/(S*rt);
        st.gain[i]=am_expf(ln);
        st.dampcoef[i]=1-nvMin(.97f,t>=.995f?0:.25f*ln*(1-1/(ratio*ratio)));
    }
}
static void init(uint16_t*k,uint16_t*t)
{
    (void)t;memset(&st,0,sizeof st);memset(history(),0,CHR_NIMBUS_HISTORY);
    unsigned o=0;
    for(unsigned i=0;i<8;i++)o=lineinit(&st.tank[i],o,lengths[i]+34);
    for(unsigned i=0;i<8;i++)o=lineinit(&st.ap[i],o,apLengths[i]);
    for(unsigned i=0;i<8;i++)o=lineinit(&st.diff[i],o,diffuserLengths[i]);
    lineinit(&st.chorus,o,CHORUS);
    for(unsigned i=0;i<8;i++){
        float p=.29f*i+.11f,q=.53f*i+.7f;
        st.phase[i]=(p>=2?p-2:p)-1;st.aphase[i]=(q>=4?q-4:q>=2?q-2:q)-1;
    }
    for(unsigned j=0;j<BANDS;j++){
        Band*b=&st.band[j];float f=100*am_powf(2,j/4.8f),w=AM_TWO_PI*f/(S*.5f),ss=am_sinf(w),sh=am_sinf(w*.5f);
        design(&b->in,f,6.5f);design(&b->oct,2*f,4);design(&b->third,3*f,4);
        b->body=nvClamp((1010-f)*(1.f/460.f),0,1);
        b->harmonics=nvClamp((3200-f)/2300,0,1);b->c=1-2*sh*sh;b->isin=1/(ss*ss);
        b->release=am_expf(-2/(S*.5f*nvMax(.004f,10/f)));
    }
    st.powerCoeff=pole(4,S*.5f);st.gateCoeff=pole(10,S*.5f);st.swellAttack=pole(300,S*.5f);
    st.bAttack=pole(350,S);st.bRelease=pole(80,S);st.bFastAttack=pole(3,S);st.bSmooth=pole(5,S);
    st.bSplit=hz(120);st.ensHp=hz(110);st.antiCoeff=hz(6400);resetensemble();
    st.decay=.01f*knob(k[1],100);st.tone=.01f*knob(k[2],100);
    st.mix=.01f*knob(k[0],100);st.mod=.01f*knob(k[5],100);st.shimmer=.01f*knob(k[7],100);
    st.preA=st.preB=.001f*S*knob(k[4],200);st.preFade=1;
    st.volume=am_db_to_gain(knob(k[6],72)-60);
    st.activity=1;controls(st.decay,st.tone);st.room=st.targetRoom;
}
static float pre(unsigned ch,float delay)
{
    unsigned n=(unsigned)(delay+.5f),p=st.prepos>=n?st.prepos-n:st.prepos+PRE_N-n;
    return predelay()[2*p+ch]*(1.f/8192);
}
static void process(float*d,uint16_t n,volatile uint16_t*k,uint8_t*b,uint8_t*on,uint16_t*t,uint16_t*e)
{
    (void)b;(void)t;(void)e;
    const float norm=.3535533905932738f,mix=.01f*knob(k[0],100),decay=.01f*knob(k[1],100),tone=.01f*knob(k[2],100);
    const float level=k[3]==0?0:k[3]==1?.9f:2.5f,preTarget=.001f*S*knob(k[4],200);
    const float mod=.01f*knob(k[5],100),vol=am_db_to_gain(knob(k[6],72)-60),shimmer=.01f*knob(k[7],100);
    const float smoothStep=1.f/(S*.02f),preStep=1.f/(S*.04f),ensStep=1.f/(S*.08f);
    float depth=0,phaseStep[8],apStep[8];
    for(unsigned i=0;i+1<n;i+=2){
        if (!(st.control++%32)) controls(decay,tone);
        if (i==0 || ((st.control-1u)&31u)==0u) {
            float rate=1+22*nvMax(0,st.mod-.5f);
            /* rate is held for this entire control interval. Preserve
             * the old multiply/divide order, including partial blocks. */
            for(unsigned j=0;j<8;j++){
                phaseStep[j]=2.f*rates[j]*rate/S;
                apStep[j]=2.f*apRates[j]*rate/S;
            }
            depth=16*(S/48000.f)*nvMin(1,2*st.mod)*(1.f/am_sqrtf(am_sqrtf(rate)));
        }
        smooth(&st.mix,mix,smoothStep);smooth(&st.mod,mod,smoothStep);
        smooth(&st.shimmer,shimmer,smoothStep);smooth(&st.volume,vol,smoothStep);
        smooth(&st.activity,*on?1:0,smoothStep);smooth(&st.ensLevel,level,ensStep);
        st.room+=nvClamp(st.targetRoom-st.room,-2.17687e-6f,2.17687e-6f);
        float l=__builtin_isfinite(d[i])?d[i]:0,r=__builtin_isfinite(d[i+1])?d[i+1]:0;
        float in[]={l*st.activity,r*st.activity},core=0;
        if(st.ensLevel>0){
            const float mid=.5f*(in[0]+in[1]),side=.5f*(in[0]-in[1]);
            /* Keep the mono bank cheap, but use side energy when a stereo
             * source would otherwise cancel before the ensemble. */
            st.midPower+=st.bSmooth*(mid*mid-st.midPower);
            st.sidePower+=st.bSmooth*(side*side-st.sidePower);
            st.midSide+=st.bSmooth*(mid*side-st.midSide);
            if((st.control&15u)==1u){
                const float total=st.sidePower+st.midPower+1e-16f;
                const float target=nvClamp(2.5f*(st.sidePower/total-.56f),0,1);
                st.sideBlend+=.12f*(target-st.sideBlend);
                /* Align the alternative to the mid sign when one input
                 * dominates. Near equal levels retain the previous sign. */
                if(st.midSide>.04f*total)st.sideSign=1.f;
                else if(st.midSide<-.04f*total)st.sideSign=-1.f;
                st.sidePolarity+=.18f*(st.sideSign-st.sidePolarity);
            }
            const float forte=nvClamp((st.ensLevel-.9f)*(1.f/1.6f),0,1);
            float es[3];ensemble(mid+st.sideBlend*(st.sidePolarity*side-mid),forte,es);
            float det=am_fabsf(in[0])+am_fabsf(in[1]);
            st.bFast+=(det-st.bFast)*(det>st.bFast?st.bFastAttack:st.bRelease);
            st.bSlow=nvMin(st.bFast,st.bSlow+st.bAttack*(st.bFast-st.bSlow));
            const float amount=.4f*st.ensLevel;
            const float target=1-amount*(1-st.bSlow/(st.bFast+1e-9f));
            st.bGain+=st.bSmooth*(target-st.bGain);
            for(unsigned c=0;c<2;c++){
                float *lo=st.bLow[c];
                lo[0]+=st.bSplit*(in[c]-lo[0]);lo[1]+=st.bSplit*(lo[0]-lo[1]);
                in[c]=lo[1]*(1+(2-.58f*forte)*amount)+(in[c]-lo[1])*st.bGain+es[c]*st.ensLevel*(1+.22f*forte);
            }
            st.coreLow+=st.polelo*(1.5f*st.ensLevel*es[2]-st.coreLow);core=st.coreLow;
        }else{st.coreLow=0;if(st.ensDirty)resetensemble();}
        if(st.preFade>=1&&am_fabsf(st.preB-preTarget)>.5f){st.preA=st.preB;st.preB=preTarget;st.preFade=0;}
        st.preFade=nvMin(1,st.preFade+preStep);
        for(unsigned c=0;c<2;c++){
            float x=in[c]+.5f*core;st.inhi[c]+=st.polehi*(x-st.inhi[c]);x-=st.inhi[c];
            st.inlo[c]+=st.polelo*(x-st.inlo[c]);
            float v=nvClamp(st.inlo[c],-3.9995f,3.9995f)*8192;
            predelay()[2*st.prepos+c]=(int16_t)(v+(v<0?-.5f:.5f));
            /* The signed 16-bit taps and their difference are exact in
             * binary32, so a completed fade reduces to its new tap. */
            x=pre(c,st.preB);
            if(st.preFade<1.f){
                float a=pre(c,st.preA);x=a+st.preFade*(x-a);
            }
            for(unsigned j=0;j<4;j++)x=ap(&st.diff[c*4+j],x,st.diffg);
            in[c]=x;
        }
        if(++st.prepos==PRE_N)st.prepos=0;
        float taps[8],ataps[8],v[8],wl=0,wr0=0;
        float amp=depth*(.55f+.45f*st.room),apd=9.1875f*nvMin(1,st.mod/.3f);
        if(st.mod<.0001f){
            /* The allpass distances are integral. Keep cubic for the
             * fractional tank taps of small rooms and moving Decay. */
            for(unsigned j=0;j<8;j++){
                const float d=lengths[j]*st.room+17;
                taps[j]=st.room==1.f
                    ? history()[st.tank[j].offset+at(&st.tank[j],lengths[j]+17)]
                    : cubic(&st.tank[j],d);
                ataps[j]=history()[st.ap[j].offset+at(&st.ap[j],apLengths[j]-11)];
            }
        }else for(unsigned j=0;j<8;j++){
            st.phase[j]+=phaseStep[j]; if(st.phase[j]>=1)st.phase[j]-=2;
            st.aphase[j]+=apStep[j]; if(st.aphase[j]>=1)st.aphase[j]-=2;
            taps[j]=cubic(&st.tank[j],lengths[j]*st.room+17+amp*wave(st.phase[j]));
            ataps[j]=cubic(&st.ap[j],apLengths[j]-11+apd*wave(st.aphase[j]));
        }
        for(unsigned j=0;j<8;j++){
            float x=taps[j],y=ataps[j]-st.apg*x;
            wr(&st.ap[j],x+st.apg*y);advance(&st.ap[j]);
            st.damp[j]+=st.dampcoef[j]*(y-st.damp[j]);
            v[j]=st.damp[j]*st.gain[j];
            wl+=v[j]*(j&2?-norm:norm);wr0+=v[j]*(j&4?-norm:norm);
        }
        for(unsigned stride=1;stride<8;stride*=2)for(unsigned base=0;base<8;base+=stride*2)
            for(unsigned j=0;j<stride;j++){
                float a=v[base+j],c=v[base+j+stride];v[base+j]=a+c;v[base+j+stride]=a-c;
            }
        for(unsigned j=0;j<8;j++){
            float x=norm*(v[j]+.5f*(in[0]+(j&1?-in[1]:in[1])));
            wr(&st.tank[j],__builtin_isfinite(x)?nvClamp(x,-32,32):0);advance(&st.tank[j]);
        }
        float wet=st.mix*st.mix*am_sqrtf(st.mix)*.5f;
        float dry=1+(nvMin(1,2*(1-st.mix))-1)*st.activity;
        float output=1+(st.volume-1)*st.activity;
        d[i]=l*dry*output+wl*wet*st.volume;d[i+1]=r*dry*output+wr0*wet*st.volume;
    }
}
AMPERO_EFFECT(init,process);
