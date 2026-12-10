/* C port of Chlorine Multi FILTER EQ; stereo DF-II-T and parallel slope blend. */
#include "ampero_effect.h"
#include "effect_math.h"
typedef struct { float b0,b1,b2,a1,a2; } Coeff;
typedef struct { float z1,z2; } Delay;
typedef struct { Delay hp[3], lp[3], eq; } Channel;
static Channel ch[2];
static Coeff hp[2],lp[2],eq;
static float blend[2][4], peak, level, wet, sm[7], targets[7];
static uint16_t prev[11];
static int started;

static float run(Coeff c,Delay *d,float x)
{
    float y=c.b0*x+d->z1;
    d->z1=c.b1*x-c.a1*y+d->z2; d->z2=c.b2*x-c.a2*y;
    return y;
}
static Coeff norm(float b0,float b1,float b2,float a0,float a1,float a2)
{
    return (Coeff){b0/a0,b1/a0,b2/a0,a1/a0,a2/a0};
}
static void shelf(Coeff *c,float f,float q,int high)
{
    float w=AM_TWO_PI*f/AMPERO_SAMPLE_RATE, si=am_sinf(w);
    float sh=am_sinf(w*.5f), s2=sh*sh, co=1.f-2.f*s2;
    float t=am_sinf(w*.5f)/am_cosf(w*.5f), a=si/(2*q);
    c[0]=high?norm(1,-1,0,1+t,t-1,0):norm(t,t,0,1+t,t-1,0);
    float b=high?2.f*(1.f-s2):2.f*s2;
    c[1]=norm(b*.5f,high?-b:b,b*.5f,1+a,-2*co,1-a);
}
static void design(void)
{
    shelf(hp,sm[0],sm[1],1); shelf(lp,sm[2],sm[3],0);
    float w=AM_TWO_PI*sm[4]/AMPERO_SAMPLE_RATE, a=am_sinf(w)/(2*sm[5]);
    float sh=am_sinf(w*.5f);
    float c=-2.f+4.f*sh*sh, g=am_powf(10.f,sm[6]*.025f);
    eq=sm[6]==0?(Coeff){1,0,0,0,0}:norm(1+a*g,c,1-a*g,1+a/g,c,1-a/g);
}
static float freq(unsigned v){return 20*am_powf(1000.f,(v<=1000?v:1000)*.001f);}
static void update(volatile uint16_t *k)
{
    if(!started || prev[0]!=k[0])targets[0]=freq(k[0]);
    if(!started || prev[4]!=k[4])targets[2]=freq(k[4]);
    if(!started || prev[7]!=k[7])targets[4]=freq(k[7]);
    targets[1]=.01f*(50+(k[1]<=350?k[1]:350));
    targets[3]=.01f*(50+(k[5]<=350?k[5]:350));
    targets[5]=.01f*(10+(k[8]<=990?k[8]:990));
    targets[6]=.5f*((int)(k[9]<=72?k[9]:72)-36);
    for(unsigned j=0;j<11;j++)prev[j]=k[j];
}
static float stage(float x,Coeff *c,Delay *s,float *mix)
{
    float a=run(c[0],s,x), b=run(c[1],s+1,x), d=run(c[1],s+2,b);
    return x+mix[1]*(a-x)+mix[2]*(b-x)+mix[3]*(d-x);
}
static uint8_t first;
static void init(uint16_t *k,uint16_t *t)
{
    first=1;
    (void)t;memset(ch,0,sizeof ch);memset(blend,0,sizeof blend);
    memset(prev,255,sizeof prev); started=0;update(k); memcpy(sm,targets,sizeof sm); design();
    peak=k[10]!=0; level=am_db_to_gain(.5f*((int)(k[3]<=72?k[3]:72)-48));
    wet=.01f*(k[11]<=100?k[11]:100);
}
static void process(float *d,uint16_t n,volatile uint16_t *k,uint8_t *b,uint8_t *on,uint16_t *t,uint16_t *e)
{
    if(first){if(!*on)wet=0;first=0;}
    (void)b;(void)t;(void)e;
    update(k);
    unsigned hs=k[2]<=3?k[2]:3,ls=k[6]<=3?k[6]:3;
    if(!started){blend[0][hs]=1;blend[1][ls]=1;started=1;}
    const float a=am_smooth_coeff(20);
    const float block=1-am_expf(-((float)(n/2))/(.02f*AMPERO_SAMPLE_RATE));
    int changed=0;
    for(unsigned j=0;j<7;j++) {
        float old=sm[j]; sm[j]+=block*(targets[j]-sm[j]);
        if(am_fabsf(sm[j]-targets[j])<1e-5f)sm[j]=targets[j];
        changed|=old!=sm[j];
    }
    if(changed)design();
    float out=am_db_to_gain(.5f*((int)(k[3]<=72?k[3]:72)-48));
    float mix=*on?.01f*(k[11]<=100?k[11]:100):0;
    for(unsigned i=0;i+1<n;i+=2){
        peak+=a*((k[10]!=0)-peak); level+=a*(out-level); wet+=a*(mix-wet);
        for(unsigned j=1;j<4;j++){blend[0][j]+=a*((hs==j)-blend[0][j]);blend[1][j]+=a*((ls==j)-blend[1][j]);}
        for(unsigned c=0;c<2;c++){
            float dry=__builtin_isfinite(d[i+c])?d[i+c]:0.f;
            float x=stage(dry,hp,ch[c].hp,blend[0]);
            float y=run(eq,&ch[c].eq,x); x+=peak*(y-x);
            y=stage(x,lp,ch[c].lp,blend[1])*level;
            if (*on || wet>1e-5f) d[i+c]=dry+wet*(y-dry);
        }
    }
}
AMPERO_EFFECT(init,process);
