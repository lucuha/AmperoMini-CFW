/* C port of Chlorine Multi's stereo-linked, window-peak GATE/DUCK. */
#include "ampero_effect.h"
#include "effect_math.h"
typedef struct {float b0,b1,b2,a1,a2,z1,z2;} Filter;
static Filter hp[2],lp[2];
static float history[5],envelope,sub,gain,level,level_target,wet,up,down;
static float open_at,close_at,floor_gain,fade_floor;
static unsigned position,win,below,hold,opened,hpon,lpon,duck,started;
static uint16_t last[11];
static unsigned bound(unsigned x,unsigned hi){return x<hi?x:hi;}
static float maximum(float a,float b){return a>b?a:b;}
static float minimum(float a,float b){return a<b?a:b;}
static void set_filter(Filter f[2],unsigned hz,int high)
{
    float w=AM_TWO_PI*minimum((float)hz/AMPERO_SAMPLE_RATE,.45f);
    float sh=am_sinf(w*.5f), s2=sh*sh;
    float co=1.f-2.f*s2,a=am_sinf(w)*.70710678f,n=1/(1+a);
    for(unsigned c=0;c<2;++c){
        f[c].b0=(high?1.f-s2:s2)*n;
        f[c].b1=(high?-2:2)*f[c].b0;f[c].b2=f[c].b0;
        f[c].a1=-2*co*n;f[c].a2=(1-a)*n;
    }
}
static float tick(Filter *f,float x)
{
    float y=x*f->b0+f->z1;
    f->z1=x*f->b1-y*f->a1+f->z2;f->z2=x*f->b2-y*f->a2;
    if(am_fabsf(f->z1)<1e-30f)f->z1=0;
    if(am_fabsf(f->z2)<1e-30f)f->z2=0;
    return y;
}
static void configure(volatile uint16_t *k)
{
    uint16_t p[11];for(unsigned i=0;i<11;i++)p[i]=k[i];
    unsigned changed=0;for(unsigned i=0;i<11;i++)changed|=last[i]!=p[i];if(!changed && started)return;
    unsigned range=bound(p[1],100),hpf=20+bound(p[6],3980),lpf=200+bound(p[7],19800);
    float th=(int)bound(p[0],100)-100;
    duck=p[8]!=0;
    open_at=am_db_to_gain(th);close_at=am_db_to_gain(th-bound(p[5],30));
    floor_gain=range==100?0:am_db_to_gain(-(float)range);fade_floor=maximum(floor_gain,1e-5f);
    float attack=maximum(.0001f,bound(p[2],2000)*.001f), release=(1+bound(p[3],4999))*.001f;
    up=(1-floor_gain)/((duck?release:attack)*AMPERO_SAMPLE_RATE);
    down=am_powf(fade_floor,1/((duck?attack:release)*AMPERO_SAMPLE_RATE));
    hold=(unsigned)(bound(p[4],3000)*.001f*AMPERO_SAMPLE_RATE);
    if((!started || p[6]!=last[6]) && hpf>20){
        if(!hpon)memset(hp,0,sizeof hp);
        set_filter(hp,hpf,1);
    }
    if((!started || p[7]!=last[7]) && lpf<20000){
        if(!lpon)memset(lp,0,sizeof lp);
        set_filter(lp,lpf,0);
    }
    hpon=hpf>20;lpon=lpf<20000;
    level_target=am_db_to_gain((int)bound(p[9],84)-60);
    if(!started){gain=duck?1:floor_gain;level=level_target;}
    memcpy(last,p,sizeof last);
}
static uint8_t first;
static void init(uint16_t *k,uint16_t *t)
{
    first=1;
    (void)t;
    memset(history,0,sizeof history);memset(hp,0,sizeof hp);memset(lp,0,sizeof lp);memset(last,255,sizeof last);
    envelope=sub=0; position=win=below=opened=hpon=lpon=started=0;
    configure(k);
    wet=.01f*bound(k[10],100);
}
static void process(float *d,uint16_t n,volatile uint16_t *k,uint8_t *b,uint8_t *on,uint16_t *t,uint16_t *e)
{
    if(first){if(!*on)wet=0;first=0;}
    (void)b;(void)t;(void)e;configure(k);started=1;
    const float target=*on ? .01f*bound(k[10],100):0;
    for(unsigned i=0;i+1<n;i+=2){
        float l=__builtin_isfinite(d[i])?d[i]:0.f;
        float r=__builtin_isfinite(d[i+1])?d[i+1]:0.f;
        float a=l,z=r;
        if(hpon){a=tick(hp,a);z=tick(hp+1,z);}
        if(lpon){a=tick(lp,a);z=tick(lp+1,z);}
        sub=maximum(sub,maximum(am_fabsf(a),am_fabsf(z)));
        if(++position>=(unsigned)(.004f*AMPERO_SAMPLE_RATE)){
            history[win]=sub;win=(win+1)%5;sub=0;position=0;
            envelope=0;for(unsigned j=0;j<5;j++)envelope=maximum(envelope,history[j]);
        }
        envelope=maximum(envelope,sub);
        if(envelope>=open_at){opened=1;below=0;}
        else if(opened&&envelope<close_at&&++below>hold)opened=0;
        else if(envelope>=close_at)below=0;
        if(opened!=duck)gain=minimum(1,gain+up);
        else if(gain>floor_gain){gain*=down;if(gain<=fade_floor)gain=floor_gain;}
        gain=maximum(gain,floor_gain);
        level+=(level_target-level)/(AMPERO_SAMPLE_RATE*.005f);
        wet+=(target-wet)/(AMPERO_SAMPLE_RATE*.005f);
        float g=1+wet*(gain*level-1);
        if(*on || wet>1e-5f){d[i]=g*l;d[i+1]=g*r;}
        else wet=0;
    }
}
AMPERO_EFFECT(init,process);
