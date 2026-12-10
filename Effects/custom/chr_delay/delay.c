/* Chlorine mono BPM delay, adapted to the Ampero SDRAM overlay. */
#include "ampero_effect.h"
#include "effect_math.h"
enum { RING=AMPERO_SAMPLE_RATE*3/2+1 };
_Static_assert(RING*sizeof(int16_t)==132302, "update the audited SDRAM extent");
static unsigned pos,tap,next,first;
static float fade,z1,z2,input_blend,output_blend;
static unsigned bound(unsigned x,unsigned n){return x<n?x:n;}
static int16_t *buffer(void){return (int16_t*)AMPERO_SDRAM;}
static unsigned delay_knob(unsigned bpm){return 60u*AMPERO_SAMPLE_RATE/(40+bound(bpm,560));}
static unsigned index_at(unsigned n){unsigned j=pos+RING-n;return j>=RING?j-RING:j;}
static float limited(float x)
{
    float a=am_fabsf(x);
    if(a<=.7f)return x;
    float y=.7f+.295f*am_tanhf((a-.7f)/.295f);
    return x<0?-y:y;
}
static void init(uint16_t *k,uint16_t *t)
{
    (void)t;
    memset(buffer(),0,RING*sizeof(int16_t));
    pos=0; tap=next=delay_knob(k[0]); fade=1;
    z1=z2=0; first=1; input_blend=output_blend=1;
}
static void process(float *d,uint16_t n,volatile uint16_t *k,uint8_t *b,uint8_t *on,uint16_t *tempo,uint16_t *e)
{
    (void)b;(void)tempo;(void)e;
    if(first){if(!*on)input_blend=output_blend=0;first=0;}
    unsigned trail=k[4]!=0;
    unsigned target=delay_knob(k[0]);
    if(fade>=1 && tap!=target){next=target;fade=0;}
    float w=AM_TWO_PI*800.f*am_db_to_gain(.2f*bound(k[3],100))/AMPERO_SAMPLE_RATE;
    float sh=am_sinf(w*.5f),s2=sh*sh,alpha=.707106781f*am_sinf(w), recip=1/(1+alpha);
    float b0=s2*recip,a1=(-2+4*s2)*recip,a2=(1-alpha)*recip;
    float fb=.01f*bound(k[2],99), elv=am_db_to_gain(-20.f+.4f*bound(k[1],100));
    float vol=am_db_to_gain((int)bound(k[6],72)-60), mix=.01f*bound(k[5],100), smooth=am_smooth_coeff(5);
    int16_t *r=buffer();
    for(unsigned i=0;i+1<n;i+=2){
        float dry=__builtin_isfinite(d[i])?d[i]:0, rear=__builtin_isfinite(d[i+1])?d[i+1]:0;
        int16_t exact=r[index_at(tap)];
        float wet=exact*(1.f/32768.f);
        if(fade<1){
            float incoming=r[index_at(next)]*(1.f/32768.f);
            float a=fade*fade*(3-2*fade);
            wet+=a*(incoming-wet);
            fade+=1/(.03f*AMPERO_SAMPLE_RATE);
            if(fade>=1){fade=1;tap=next;}
        }
        float y=b0*wet+z1; z1=2*b0*wet-a1*y+z2;z2=b0*wet-a2*y;
        input_blend+=smooth*((!!*on)-input_blend);
        output_blend+=smooth*((!!*on)-output_blend);
        r[pos]=(int16_t)(32768.f*limited(fb*y+input_blend*dry));
        if(++pos>=RING)pos=0;
        float gain=1+output_blend*(vol-1);
        float tail=(trail?1:output_blend)*mix*elv*y*vol;
        d[i]=gain*dry+tail; d[i+1]=gain*rear;
    }
}
AMPERO_EFFECT(init,process);
