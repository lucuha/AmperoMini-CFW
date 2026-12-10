/* Native envelope-following Chlorine AUTO WAH. BOOST uses a saved toggle
 * because this overlay ABI does not provide a dedicated EX-switch event. */
#include "ampero_effect.h"
#include "effect_math.h"
static float env, envelope_db, z1[2],z2[2],wet,boost_gain;
static unsigned bound(unsigned x,unsigned hi){return x<hi?x:hi;}
static uint8_t first;
static void init(uint16_t *k,uint16_t *t)
{
    first=1;
    (void)t;env=0;envelope_db=-20;
    memset(z1,0,sizeof z1);memset(z2,0,sizeof z2);
    wet=.01f*bound(k[7],100);
    boost_gain=k[6]?am_db_to_gain(.12f*bound(k[5],100)):1;
}
static void process(float *d,uint16_t n,volatile uint16_t *k,uint8_t *b,uint8_t *on,uint16_t *t,uint16_t *e)
{
    if(first){if(!*on)wet=0;first=0;}
    (void)b;(void)t;(void)e;
    float hi=100.f*(10+bound(k[3],80)),lo=10.f*(10+bound(k[4],80));
    float log_ratio=am_logf(hi/lo)/2.30258509299f;
    float q=.1f*(10+bound(k[2],80)),sensitivity=.5f*bound(k[1],100);
    float level=am_db_to_gain(.3f*bound(k[0],100)),bg=k[6]?am_db_to_gain(.12f*bound(k[5],100)):1;
    float target=*on?.01f*bound(k[7],100):0;
    float env_a=1.f-am_expf(-AM_TWO_PI*20.f/AMPERO_SAMPLE_RATE);
    float db_a=1.f-am_expf(-AM_TWO_PI*50.f/AMPERO_SAMPLE_RATE);
    float smooth=am_smooth_coeff(5);
    for(unsigned i=0;i+1<n;i+=2){
        float x[]={ __builtin_isfinite(d[i])?d[i]:0, __builtin_isfinite(d[i+1])?d[i+1]:0 };
        float key=am_maxf(am_fabsf(x[0]),am_fabsf(x[1]));
        env+=env_a*(key-env);
        float db=am_gain_to_db(am_maxf(env,1e-20f))+sensitivity;
        envelope_db+=db_a*(am_clampf(db,-20,0)-envelope_db);
        float f=hi*am_db_to_gain(log_ratio*envelope_db);
        float w=AM_TWO_PI*f/AMPERO_SAMPLE_RATE,alpha=am_sinf(w)/(2*q), inv=1/(1+alpha);
        float b0=alpha*inv,a1=-2*am_cosf(w)*inv,a2=(1-alpha)*inv;
        wet+=smooth*(target-wet); boost_gain+=smooth*(bg-boost_gain);
        for(unsigned c=0;c<2;c++){
            float y=b0*x[c]+z1[c];
            z1[c]=-a1*y+z2[c]; z2[c]=-b0*x[c]-a2*y;
            if(*on || wet>1e-5f)d[i+c]=x[c]+wet*(y*level*boost_gain-x[c]);
        }
    }
}
AMPERO_EFFECT(init,process);
