/* Native port of the Chlorine triangular LFO / all-pass bank. */
#include "ampero_effect.h"
#include "effect_math.h"
static float phase, x1[2][12], y1[2][12], wet;
static unsigned bound(unsigned x,unsigned hi){return x<hi?x:hi;}
static uint8_t first;
static void init(uint16_t *k,uint16_t *t)
{
    first=1;
    (void)t;phase=0;memset(x1,0,sizeof x1);memset(y1,0,sizeof y1);wet=.01f*bound(k[4],100);
}
static void process(float *d,uint16_t n,volatile uint16_t *k,uint8_t *b,uint8_t *on,uint16_t *t,uint16_t *e)
{
    if(first){if(!*on)wet=0;first=0;}
    (void)b;(void)e;
    static const float div[]={0,1,.5f,1.f/3.f,.75f};
    unsigned stages=2+2*bound(k[2],5);
    float ms=*t*div[bound(k[3],4)];
    if(ms<=100 || ms>=2100)ms=20.f*(105-bound(k[1],100));
    float inc=1000.f/(ms*AMPERO_SAMPLE_RATE), level=am_db_to_gain(-20.f+.4f*bound(k[0],100));
    float a=am_smooth_coeff(5),target=*on?.01f*bound(k[4],100):0;
    for(unsigned i=0;i+1<n;i+=2){
        float tri=1.f-2.f*am_fabsf(phase-.5f);
        float f=200.f*am_db_to_gain(20.f*tri);
        float w=.25f*AM_PI*f/AMPERO_SAMPLE_RATE, w2=w*w, w3=w2*w, w4=w2*w2;
        float common=w4-6.f*w2+1.f, diff=4.f*(w3-w);
        float g=(common+diff)/(common-diff);
        wet+=a*(target-wet);
        for(unsigned c=0;c<2;c++){
            float dry=d[i+c], y=__builtin_isfinite(dry)?dry:0;
            const float x=y;
            for(unsigned j=0;j<stages;j++){
                float output=-g*y+x1[c][j]+g*y1[c][j];
                x1[c][j]=y; y1[c][j]=output;
                y=output;
            }
            if(*on || wet>1e-5f)d[i+c]=x+wet*(.7f*level*(x+y)-x);
        }
        phase+=inc;if(phase>=1.f)phase-=1.f;
    }
}
AMPERO_EFFECT(init,process);
