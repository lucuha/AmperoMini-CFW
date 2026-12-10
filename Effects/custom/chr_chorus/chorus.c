/* Native opposite-phase stereo Chorus; independent F32 delay rings. */
#include "ampero_effect.h"
#include "effect_math.h"
enum { RING=768 };
typedef struct {float z1,z2;} Filter;
static float ring[2][RING], phase,wet,previous[2],highpassed[2];
static Filter low[2][2];
static unsigned pos;
static unsigned bound(unsigned x,unsigned n){return x<n?x:n;}

static uint8_t first;
static void init(uint16_t *k,uint16_t *t)
{
    first=1;
    (void)k;(void)t; pos=0; phase=0; wet=1;
    memset(ring,0,sizeof ring);memset(low,0,sizeof low);
    memset(previous,0,sizeof previous);memset(highpassed,0,sizeof highpassed);
}
static float lookup(unsigned c,float delay)
{
    unsigned n=(unsigned)delay, j=pos+RING-n;
    if(j>=RING)j-=RING;
    unsigned prev=j?j-1:RING-1;
    return ring[c][j]+(delay-n)*(ring[c][prev]-ring[c][j]);
}
static void process(float *d,uint16_t n,volatile uint16_t *k,uint8_t *b,uint8_t *on,uint16_t *t,uint16_t *e)
{
    if(first){if(!*on)wet=0;first=0;}
    (void)b;(void)e;
    static const float div[]={0,1,.5f,1.f/3.f,.75f};
    float ms=*t*div[bound(k[6],4)];
    if(ms<=100 || ms>=2100)ms=20.f*(105-bound(k[3],100));
    float inc=1000.f/(ms*AMPERO_SAMPLE_RATE);
    float depth=.05f*bound(k[4],100), fb=.01f*bound(k[2],99);
    float gain=1.4f*am_db_to_gain(-20.f+.4f*bound(k[0],100));
    unsigned m=bound(k[1],100);
    const float span=.02f*(20.f-6.0206f);
    float mix=m==0?0:m==100?1:m<50?am_db_to_gain(span*m-20.f):
        1-am_db_to_gain(span*(100u-m)-20.f);
    /* Butterworth 2-pole sections, twice per side as the original. */
    float w=AM_TWO_PI*800.f*am_db_to_gain(.2f*bound(k[5],100))/AMPERO_SAMPLE_RATE;
    float sh=am_sinf(w*.5f), s2=sh*sh, alpha=.707106781f*am_sinf(w);
    float recip=1/(1+alpha), b0=s2*recip,a1=(-2+4*s2)*recip,a2=(1-alpha)*recip;
    float hp=am_expf(-AM_TWO_PI*100/AMPERO_SAMPLE_RATE), smooth=am_smooth_coeff(5);
    for(unsigned i=0;i+1<n;i+=2){
        float lfo=am_sinf(AM_TWO_PI*phase);
        for(unsigned c=0;c<2;c++){
            float x=__builtin_isfinite(d[i+c])?d[i+c]:0;
            float y=lookup(c,(5+depth*(1+(c?-lfo:lfo)))*(.001f*AMPERO_SAMPLE_RATE));
            for(unsigned j=0;j<2;j++){
                Filter *s=&low[c][j]; float out=b0*y+s->z1;
                s->z1=2*b0*y-a1*out+s->z2; s->z2=b0*y-a2*out;y=out;
            }
            highpassed[c]=hp*(highpassed[c]+x-previous[c]); previous[c]=x;
            ring[c][pos]=highpassed[c]+fb*y;
            if(*on || wet>1e-5f)d[i+c]=x+wet*(gain*(x+mix*(y-x))-x);
        }
        wet+=smooth*((!!*on)-wet);
        phase+=inc;if(phase>=1.f)phase-=1.f;
        if(++pos==RING)pos=0;
    }
}
AMPERO_EFFECT(init,process);
