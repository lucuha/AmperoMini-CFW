/* C port of Chlorine's modulated four-line stereo FDN reverb.
 * All storage belongs to this slot. */
#include "ampero_effect.h"
#include "effect_math.h"
enum { LINES=10 };
static const float ms[LINES]={43.5337f,25.796f,19.392f,16.364f,7.645f,4.2546f,58.6435f,69.4325f,74.5234f,86.1244f};
static const float rate[4]={.31f,.43f,.57f,.71f};
enum { CAP=18100 };
_Static_assert(CAP*sizeof(float)==72400, "update the audited SDRAM extent");
_Static_assert(AMPERO_SAMPLE_RATE==44100,"revalidate FDN buffer bounds");
static unsigned positions[LINES],offset[LINES],length[LINES];
static float time[LINES],rotation[2][4],cosine[4],sine[4];
static float input,damp[4],hp[2],wet,drive;
static unsigned first;
static unsigned cap(unsigned x,unsigned n){return x<n?x:n;}
static float *memory(void){return (float*)AMPERO_SDRAM;}

static void init(uint16_t *k,uint16_t *t)
{
    (void)k;(void)t; unsigned end=0;
    memset(positions,0,sizeof positions);
    memset(memory(),0,CAP*sizeof(float));
    for(unsigned i=0;i<LINES;i++){
        time[i]=ms[i]*(.001f*AMPERO_SAMPLE_RATE);
        if(i>=6)time[i]=(unsigned)(time[i]+.5f);
        length[i]=(unsigned)time[i]+(i>=6?48:3);
        offset[i]=end;end+=length[i];
    }
    for(unsigned i=0;i<4;i++){
        float phase=1.57f*i;
        cosine[i]=am_cosf(phase);sine[i]=am_sinf(phase);
        float w=AM_TWO_PI*rate[i]/AMPERO_SAMPLE_RATE;
        rotation[0][i]=am_cosf(w);rotation[1][i]=am_sinf(w);
        /* Use the well-conditioned small-angle expression for tiny rotations. */
        float sh=am_sinf(w*.5f);rotation[0][i]=1-2*sh*sh;
    }
    memset(damp,0,sizeof damp);memset(hp,0,sizeof hp);
    input=0;drive=0;wet=0;first=1;
}
static float sample(unsigned line,float s)
{
    unsigned delay=(unsigned)s, n=length[line];
    unsigned i=positions[line]+n-delay;
    if(i>=n)i-=n;
    float *v=memory()+offset[line];
    return v[i]+(s-delay)*(v[i?i-1:n-1]-v[i]);
}
static void write_line(unsigned i,float x)
{
    memory()[offset[i]+positions[i]]=x;
    if(++positions[i]>=length[i])positions[i]=0;
}
static float low(float x,float *z,float coef){*z+=coef*(x-*z);return *z;}
static void process(float *d,uint16_t n,volatile uint16_t *k,uint8_t *b,uint8_t *on,uint16_t *t,uint16_t *e)
{
    (void)b;(void)t;(void)e;
    float gain=am_db_to_gain(-20.f+.4f*cap(k[0],100)),mix=.01f*cap(k[1],100);
    float fb=.005f*cap(k[2],99);
    if(first){wet=drive=!!*on;first=0;}
    float in_a=1-am_expf(-AM_TWO_PI*6000*am_db_to_gain(-.2f*cap(k[3],100))/AMPERO_SAMPLE_RATE);
    float hp_a=1-am_expf(-AM_TWO_PI*100*am_db_to_gain(.2f*cap(k[4],100))/AMPERO_SAMPLE_RATE);
    float damp_a=1-am_expf(-AM_TWO_PI*6000*am_db_to_gain(-.2f*cap(k[5],100))/AMPERO_SAMPLE_RATE);
    const float spread=.001f*AMPERO_SAMPLE_RATE,a=am_smooth_coeff(5);
    for(unsigned i=0;i+1<n;i+=2){
        float l=__builtin_isfinite(d[i])?d[i]:0,r=__builtin_isfinite(d[i+1])?d[i+1]:0;
        wet+=a*((!!*on)-wet); drive+=a*((!!*on)-drive);
        float plus=.25f*low(.5f*(l+r)*drive,&input,in_a), minus=plus;
        float early[6];
        for(unsigned j=0;j<6;j++){
            early[j]=sample(j,time[j]);
            write_line(j,minus);
            minus=plus-early[j];plus+=early[j];
        }
        float fdn[4];
        for(unsigned j=0;j<4;j++){
            const float c=cosine[j],s=sine[j];
            cosine[j]=c*rotation[0][j]-s*rotation[1][j];
            sine[j]=s*rotation[0][j]+c*rotation[1][j];
            float delayed=time[j+6]-spread*(.5f+.5f*am_clampf(s,-1,1));
            float u=sample(j+6,delayed),v=low(u,&damp[j],damp_a);
            fdn[j]=fb*v;
        }
        float wl=(plus-early[5])+fdn[0],wr=early[5]+fdn[1];
        float p=wl+wr,m=wl-wr,s=fdn[2]+fdn[3],f=fdn[2]-fdn[3];
        write_line(6,p+s);write_line(7,m+f);write_line(8,p-s);write_line(9,m-f);
        float y0=gain*((1-mix)*l+mix*(wl-low(wl,hp,hp_a)));
        float y1=gain*((1-mix)*r+mix*(wr-low(wr,hp+1,hp_a)));
        if(*on || wet>1e-5f){d[i]=l+wet*(y0-l);d[i+1]=r+wet*(y1-r);}
    }
    for(unsigned j=0;j<4;j++){
        float g=1.5f-.5f*(cosine[j]*cosine[j]+sine[j]*sine[j]);
        cosine[j]*=g;sine[j]*=g;
    }
}
AMPERO_EFFECT(init,process);
