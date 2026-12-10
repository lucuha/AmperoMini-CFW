/* Native behavioral port of Chlorine OVERDRIVE and DISTORTION.
 * Fixed left-input mono wet core, with original right-channel dry path. */
#include "ampero_effect.h"
#include "halfband.h"
#include "adaa.h"
#include "drive_eq.h"

#ifndef CHR_DIST
#define CHR_DIST 0
#endif
enum { LEVEL,GAIN };
#if CHR_DIST
enum { TONE=2,BOOST,MIX,OS,TYPE,BASS,MID,TREBLE,TIGHT,GATE,BOOST_ON };
#else
enum { TREBLE=2,BASS,BOOST,MIX,OS,TYPE,MID,MID_F,PRES,GATE,BOOST_ON };
#endif
typedef struct {float cut,preHz,preDb,gain,bias,postHz,postDb,trim;unsigned shape;} Voice;
#if CHR_DIST
static const Voice voices[]={{0,0,0,0,0,0,0,1,CHR_TANH},{0,0,0,0,0,0,0,1,CHR_HARD},
    {110,1400,6,10,0,600,-7,1.15f,CHR_TANH},{0,0,0,-10,.2f,0,0,1.15f,CHR_CUBIC}};
#else
static const Voice voices[]={{4000,0,0,0,.5f,0,0,1,CHR_ATAN},{5000,650,-12,6,0,0,0,1.38f,CHR_TANH},
    {7000,0,0,-10,.15f,0,0,1.6f,CHR_CUBIC},{5500,180,-4,-3,.1f,0,0,1.5f,CHR_ASYM}};
#endif
static ChrHalfband up,down;
static ChrAdaa adaa;
static ChrEq eq[6];
static ChrSwitch sw;
static float z[9], wet, level, gate_env, gate_gain;
static unsigned gate_hold, started;
static uint16_t prev[13];
static void reset_os(void)
{
    memset(&up,0,sizeof up);memset(&down,0,sizeof down);memset(&adaa,0,sizeof adaa);
    z[4]=z[5]=0;
}
static void init(uint16_t *k,uint16_t *t)
{
    (void)t;
    reset_os();memset(z,0,sizeof z);memset(eq,0,sizeof eq);memset(prev,255,sizeof prev);
    sw=(ChrSwitch){(k[OS]!=0)*4+chr_cap(k[TYPE],3),0,118};
    wet=.01f*chr_cap(k[MIX],100);gate_env=0;gate_gain=1;gate_hold=0;started=0;
}
static void process(float *d,uint16_t n,volatile uint16_t *k,uint8_t *b,uint8_t *on,uint16_t *t,uint16_t *e)
{
    (void)b;(void)t;(void)e;
    unsigned wanted=(k[OS]!=0)*4+chr_cap(k[TYPE],3);
    if(!*on){sw.fade=0;return;}
    if(!sw.fade && wanted!=sw.cfg){sw.cfg=wanted;reset_os();sw.hold=926;prev[TYPE]=65535;}
    const unsigned voice=sw.cfg&3,r=sw.cfg>=4?4:8;
    const Voice v=voices[voice];
    if(prev[TYPE]!=voice || prev[MID]!=k[MID]
#if CHR_DIST
        || prev[TIGHT]!=k[TIGHT] || prev[BASS]!=k[BASS] || prev[TREBLE]!=k[TREBLE]
#else
        || prev[MID_F]!=k[MID_F] || prev[PRES]!=k[PRES]
#endif
    ){
#if CHR_DIST
        chr_eq(eq,EQ_HP,k[TIGHT]?40*am_powf(10,.01f*chr_cap(k[TIGHT],100)):0,.707f,0);
        chr_eq(eq+1,EQ_HP,v.cut,.707f,0);chr_eq(eq+2,EQ_PEAK,v.preHz,1,v.preDb);
        chr_eq(eq+3,EQ_PEAK,v.postHz,1,v.postDb);
        chr_eq(eq+4,EQ_LO,180,.707f,(int)chr_cap(k[BASS],24)-12);
        chr_eq(eq+5,EQ_PEAK,800,1,(int)chr_cap(k[MID],24)-12);
#else
        chr_eq(eq,EQ_LO,v.preHz,.707f,v.preDb);
        chr_eq(eq+3,EQ_PEAK,800*am_powf(4,.02f*((int)chr_cap(k[MID_F],100)-50)),1,(int)chr_cap(k[MID],24)-12);
        chr_eq(eq+4,EQ_HI,3200,.707f,(int)chr_cap(k[PRES],24)-12);
#endif
    }
    for(unsigned j=0;j<13;j++)prev[j]=k[j];
    prev[TYPE]=voice;
    float sr=AMPERO_SAMPLE_RATE;
    float g=am_db_to_gain((CHR_DIST?5.f:20.f)+.4f*chr_cap(k[GAIN],100)+v.gain);
    float hpa=chr_pole(CHR_DIST?40:2000*am_db_to_gain(-.2f*chr_cap(k[BASS],100)),sr);
    float lpa=chr_pole(CHR_DIST?5000:v.cut,sr);
    float dc=chr_pole(CHR_DIST?20:30,sr);
    float toneA=chr_pole(CHR_DIST?240:10000*am_db_to_gain(-30+.3f*chr_cap(k[TREBLE],100)),sr);
    float toneB=chr_pole(1000,sr), fa=chr_pole(40,sr*r),fb=chr_pole(4800,sr*r);
    float tone=.01f*chr_cap(k[CHR_DIST?2:TREBLE],100);
#if CHR_DIST
    float trebleA=chr_pole(3000,sr), treble=am_db_to_gain((int)chr_cap(k[TREBLE],24)-12);
#endif
    float mix=.01f*chr_cap(k[MIX],100), smooth=am_smooth_coeff(5);
    float lev=v.trim*am_db_to_gain(-50+.5f*chr_cap(k[LEVEL],100)+(k[BOOST_ON]?.12f*chr_cap(k[BOOST],100):0));
    float threshold=am_db_to_gain(-100+.6f*chr_cap(k[GATE],100));
    float gea=am_smooth_coeff(2),ger=am_smooth_coeff(30);
    if(!started){level=lev;started=1;}
    for(unsigned i=0;i+1<n;i+=2){
        float dry=__builtin_isfinite(d[i])?d[i]:0, right=__builtin_isfinite(d[i+1])?d[i+1]:0,f[8];
        float x=chr_lpf(dry-chr_lpf(dry,z,hpa),z+1,lpa);
        float a=am_fabsf(CHR_DIST?x:dry), gg=1;
        if(k[GATE]||gate_gain<1.f){
            gate_env+=(a-gate_env)*(a>gate_env?gea:ger);
            if(gate_env>threshold)gate_hold=1764;
            else if(gate_hold)--gate_hold;
            int open=!k[GATE]||gate_hold||gate_env>.5f*threshold;
            gate_gain=am_clampf(gate_gain+(open?1.f/(.001f*sr):-1.f/(.060f*sr)),0,1);gg=gate_gain;
        }
        x=chr_eq_tick(eq,x);
        if(CHR_DIST){x=chr_eq_tick(eq+1,x);x=chr_eq_tick(eq+2,x);}
        chr_up(&up,r,.8370588f*x*(CHR_DIST?10.f:g),f);
        for(unsigned j=0;j<r;j++){
            float v0=f[j];
            if(CHR_DIST){
                if(!voice){v0=v0<-.5f?-.25f:v0*v0+v0;v0-=chr_lpf(v0,z+4,fa);}
                v0=g*chr_lpf(v0,z+5,fb);
            }
            f[j]=chr_adaa(&adaa,v.shape,v0+v.bias);
        }
        x=.7062898f*chr_down(&down,r,f);
        if(!CHR_DIST||voice)x-=chr_lpf(x,z+2,dc);
        x=chr_eq_tick(eq+3,x);
        float low=chr_lpf(x,z+3,toneA);
#if CHR_DIST
        x=(1-tone)*low+tone*(x-chr_lpf(x,z+6,toneB));
        x=chr_eq_tick(eq+4,x);x=chr_eq_tick(eq+5,x);
        float split=chr_lpf(x,z+7,trebleA);x=split+treble*(x-split);
#else
        x=chr_eq_tick(eq+4,low);
        (void)tone;(void)toneB;
#endif
        wet+=smooth*(mix-wet);level+=smooth*(lev-level);
        x*=level*gg*chr_transition(&sw,wanted,*on);
        d[i]=dry+wet*(x-dry);d[i+1]=right+wet*(x-right);
    }
}
AMPERO_EFFECT(init,process);
