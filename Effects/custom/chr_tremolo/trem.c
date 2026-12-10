/* Native 44.1 kHz port of Chlorine's dB-domain, rounded triangle tremolo. */
#include "ampero_effect.h"
#include "effect_math.h"

static float phase, pole1, pole2, wet;
static unsigned bound(unsigned x,unsigned hi){return x<hi?x:hi;}

static uint8_t first;
static void init(uint16_t *k,uint16_t *tap)
{
    first=1;
    (void)tap;
    phase=0; pole1=pole2=0;
    wet=.01f*bound(k[5],100);
}

static void process(float *data,uint16_t n,volatile uint16_t *k,uint8_t *b,uint8_t *on,uint16_t *tap,uint16_t *e)
{
    if(first){if(!*on)wet=0;first=0;}
    (void)b;(void)e;
    static const float divisions[]={0,1,.5f,1.f/3.f,.75f};
    float ms=*tap*divisions[bound(k[4],4)];
    if(ms<=100 || ms>=2100)ms=20.f*(105-bound(k[1],100));
    const float inc=1000.f/(ms*AMPERO_SAMPLE_RATE);
    const float shape=am_db_to_gain(.5f*bound(k[3],100));
    const float level=am_db_to_gain(-20.f+.4f*bound(k[0],100));
    const float depth=.1f*bound(k[2],100), a=am_smooth_coeff(1), mix=am_smooth_coeff(5);
    const float target=*on ? .01f*bound(k[5],100):0;
    for(unsigned i=0;i+1<n;i+=2){
        float wave=1.f-4.f*am_fabsf(phase-.5f);
        float db=depth*am_clampf(shape*wave,-1.f,1.f);
        pole1+=a*(db-pole1); pole2+=a*(pole1-pole2);
        wet+=mix*(target-wet);
        float g=1.f+wet*(level*am_db_to_gain(pole2)-1.f);
        if(*on || wet>1e-5f){data[i]*=g;data[i+1]*=g;}
        else wet=0;
        phase+=inc; if(phase>=1.f)phase-=1.f;
    }
}
AMPERO_EFFECT(init,process);
