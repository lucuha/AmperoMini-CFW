/* Chlorine Multi CLOUD and CLOUD LITE; see PROVENANCE.md. */
#include "ampero_effect.h"
#include "effect_math.h"

enum { MIX,DECAY,TONE,CLOUD,PRE,MOD,WIDTH,VOLUME,NP };
#define SCALE(x) (((((CLOUD_LITE ? ((x)/2u | 1u) : (x))*AMPERO_SAMPLE_RATE)+24000u)/48000u)|1u)
#define TANKS(X) X(1493) X(2111) X(2633) X(3089) X(3557) X(4001) X(4447) X(4933)
#define DIFFUSERS(X) X(149) X(373) X(797) X(1237) X(173) X(419) X(887) X(1301)
#define ADD(x) +SCALE(x)
#define VAL(x) SCALE(x),
enum { PRE_SIZE=AMPERO_SAMPLE_RATE/10u+2u, AP_DEPTH=(16*AMPERO_SAMPLE_RATE+24000u)/48000u,
       TANK_DEPTH=(12*AMPERO_SAMPLE_RATE+24000u)/48000u,
       HISTORY=(0 TANKS(ADD))+(0 DIFFUSERS(ADD))+8*(2*TANK_DEPTH+4)+2*PRE_SIZE };
static const unsigned length[8]={TANKS(VAL)}, dif_len[8]={DIFFUSERS(VAL)};
static const unsigned ap_len[8]={SCALE(127),SCALE(163),SCALE(199),SCALE(239),
                                 SCALE(281),SCALE(317),SCALE(359),SCALE(397)};
_Static_assert(HISTORY * sizeof(float)==(CLOUD_LITE?94240:152288),"update audited history size");
_Static_assert(SCALE(127)>2u*AP_DEPTH+4u,"allpass interpolation bound");

typedef struct { unsigned off,len,pos; } Ring;
static struct {
    Ring tank[8], ap[8], diffuser[8], pre[2];
    float now[NP], target[NP], phase[8], ap_phase[8], damp[8], gain[8];
    float in_hp[2],in_lp[2],low,damping,hp,active,pa,pb,pre_blend;
    unsigned tick, first;
} s;

static unsigned limit(unsigned x,unsigned hi) { return x<=hi?x:hi; }
static float sample(float x) { return __builtin_isfinite(x)?am_clampf(x,-8.f,8.f):0.f; }
static float smooth(float x,float y,float a,float eps)
{
    x+=a*(y-x);
    return am_fabsf(y-x)<eps?y:x;
}
static void targets(const volatile uint16_t *k)
{
    for(unsigned j=0;j<NP;++j) {
        const unsigned x=k[j];
        switch(j) {
        case DECAY: s.target[j]=.1f*(20u+limit(x,580)); break;
        case PRE: s.target[j]=(.001f*AMPERO_SAMPLE_RATE)*limit(x,100); break;
        case VOLUME: s.target[j]=am_db_to_gain((int)limit(x,72)-60); break;
        default: s.target[j]=.01f*limit(x,100); break;
        }
    }
}
static void coefficients(void)
{
    if(s.low && s.now[TONE]==s.target[TONE] && s.now[DECAY]==s.target[DECAY]) return;
    const float a=32.f/(.05f*AMPERO_SAMPLE_RATE), w=AM_TWO_PI/AMPERO_SAMPLE_RATE;
    s.now[TONE]=smooth(s.now[TONE],s.target[TONE],a,.0001f);
    s.now[DECAY]=smooth(s.now[DECAY],s.target[DECAY],a,.001f);
    s.low=1.f-am_expf(-w*(1200.f*am_powf(12.f,s.now[TONE])));
    s.damping=1.f-am_expf(-w*(900.f*am_powf(16.f,s.now[TONE])));
    for(unsigned i=0;i<8;++i)
        s.gain[i]=am_expf(-6.907755279f*(length[i]-(AP_DEPTH+2)) /
                           (AMPERO_SAMPLE_RATE*s.now[DECAY]));
}
static unsigned layout(Ring *r,unsigned off,unsigned len)
{
    *r=(Ring){off,len,0};
    return off+len;
}
static void init(uint16_t *k,uint16_t *tempo)
{
    (void)tempo;
    memset(&s,0,sizeof s);
    memset(AMPERO_SDRAM,0,HISTORY*sizeof(float));
    unsigned off=0;
    for(unsigned i=0;i<8;++i) {
        off=layout(s.tank+i,off,length[i]-ap_len[i]+2*TANK_DEPTH+4);
        off=layout(s.ap+i,off,ap_len[i]);
        const float p=.37f*i, q=.53f*i+.7f;
        s.phase[i]=p-(unsigned)p;
        s.ap_phase[i]=q-2.f*(unsigned)(q*.5f)-1.f;
    }
    for(unsigned i=0;i<8;++i) off=layout(s.diffuser+i,off,dif_len[i]);
    for(unsigned c=0;c<2;++c) off=layout(s.pre+c,off,PRE_SIZE);
    targets(k);
    memcpy(s.now,s.target,sizeof s.now);
    s.pa=s.pb=s.target[PRE]; s.pre_blend=1.f; s.first=1;
    s.hp=1.f-am_expf(-AM_TWO_PI*85.f/AMPERO_SAMPLE_RATE);
    coefficients();
}
static void advance(Ring *r) { if(++r->pos==r->len) r->pos=0; }
static unsigned back(const Ring *r,unsigned delay)
{
    return r->pos>=delay?r->pos-delay:r->pos+r->len-delay;
}
static float linear(const float *mem,const Ring *r,float delay)
{
    unsigned whole=(unsigned)delay, p=back(r,whole), q=p?p-1:r->len-1;
    float t=delay-whole;
    return mem[r->off+p]*(1.f-t)+mem[r->off+q]*t;
}
static float ap_tick(float *mem,Ring *r,float x,float delay)
{
    float *data=mem+r->off;
    unsigned whole=(unsigned)delay, p=back(r,whole);
    unsigned newer=(p+1==r->len)?0:p+1, older=p?p-1:r->len-1, oldest=older?older-1:r->len-1;
    float t=delay-whole,xn=data[newer],x0=data[p],x1=data[older],x2=data[oldest];
    float c1=x1-(1.f/3)*xn-.5f*x0-(1.f/6)*x2, c2=.5f*(xn+x1)-x0,
          c3=(1.f/6)*(x2-xn)+.5f*(x0-x1);
    float y=((c3*t+c2)*t+c1)*t+x0-.5f*x;
    data[r->pos]=x+.5f*y;
    advance(r);
    return y;
}
static void process(float *d,uint16_t n,volatile uint16_t *k,uint8_t *type,
                    uint8_t *on,uint16_t *tempo,uint16_t *ext)
{
    (void)type; (void)tempo; (void)ext;
    targets(k);
    const float enabled=!!*on, step=1.f/(.02f*AMPERO_SAMPLE_RATE), norm=.3535533905932738f;
    float *mem=(float*)AMPERO_SDRAM;
    if(s.first) { s.active=enabled; s.first=0; }
    static const float rates[8]={.071f,.097f,.131f,.163f,.193f,.233f,.271f,.313f},
                       ap_rates[8]={.401f,.349f,.307f,.263f,.223f,.181f,.149f,.113f};
    for(unsigned i=0;i+1<n;i+=2) {
        if((s.tick++&31u)==0u) coefficients();
        for(unsigned j=0;j<NP;++j)
            if(j!=PRE && j!=TONE && j!=DECAY) s.now[j]=smooth(s.now[j],s.target[j],step,.0001f);
        s.active=smooth(s.active,enabled,step,.0001f);
        if(s.pre_blend>=1.f && am_fabsf(s.pb-s.target[PRE])>.01f) {
            s.pa=s.pb; s.pb=s.target[PRE]; s.pre_blend=0.f;
        }
        s.pre_blend=am_minf(1.f,s.pre_blend+1.f/(.04f*AMPERO_SAMPLE_RATE));
        float dry[2]={sample(d[i]),sample(d[i+1])}, input[2];
        const float g=.35f+.4f*s.now[CLOUD];
        for(unsigned c=0;c<2;++c) {
            float x=dry[c]*s.active;
            s.in_hp[c]+=s.hp*(x-s.in_hp[c]); x-=s.in_hp[c];
            s.in_lp[c]+=s.low*(x-s.in_lp[c]);
            Ring *r=s.pre+c;
            mem[r->off+r->pos]=s.in_lp[c];
            x=linear(mem,r,s.pa)*(1-s.pre_blend)+linear(mem,r,s.pb)*s.pre_blend;
            advance(r);
            for(unsigned j=0;j<4;++j) {
                r=s.diffuser+4*c+j;
                float *p=mem+r->off+r->pos, out=*p-g*x;
                *p=x+g*out;
                advance(r);
                x=out;
            }
            input[c]=x;
        }
        const float sway=AP_DEPTH*am_minf(1.f,s.now[MOD]*(1.f/.3f));
        float v[8], wl=0.f, wr=0.f;
        for(unsigned j=0;j<8;++j) {
            s.phase[j]+=rates[j]/AMPERO_SAMPLE_RATE;
            if(s.phase[j]>=1.f) s.phase[j]-=1.f;
            const float tri=1.f-4.f*am_fabsf(s.phase[j]-.5f);
            const float delay=(length[j]-ap_len[j])+TANK_DEPTH*s.now[MOD]*tri;
            const float x=linear(mem,s.tank+j,delay);
            s.ap_phase[j]+=2.f*ap_rates[j]/AMPERO_SAMPLE_RATE;
            if(s.ap_phase[j]>=1.f) s.ap_phase[j]-=2.f;
            const float q=s.ap_phase[j], lfo=4.f*q*(1.f-am_fabsf(q));
            const float y=ap_tick(mem,s.ap+j,x,(ap_len[j]-AP_DEPTH-2u)+sway*lfo);
            s.damp[j]+=s.damping*(y-s.damp[j]);
            if(am_fabsf(s.damp[j])<1e-30f) s.damp[j]=0.f;
            v[j]=s.damp[j]*s.gain[j];
            wl+=v[j]*((j&2u)?-norm:norm);
            wr+=v[j]*((j&4u)?-norm:norm);
        }
        for(unsigned stride=1;stride<8;stride*=2)
            for(unsigned base=0;base<8;base+=2*stride)
                for(unsigned j=0;j<stride;++j) {
                    float x=v[base+j], y=v[base+j+stride];
                    v[base+j]=x+y; v[base+j+stride]=x-y;
                }
        for(unsigned j=0;j<8;++j) {
            Ring *r=s.tank+j;
            float x=v[j]*norm+.5f*norm*(input[0]+((j&1u)?-input[1]:input[1]));
            mem[r->off+r->pos]=am_clampf(x,-32.f,32.f);
            advance(r);
        }
        const float mid=.5f*(wl+wr), side=.5f*(wl-wr)*s.now[WIDTH], wet=s.now[MIX]*s.now[VOLUME];
        const float dryg=(1.f-s.now[MIX]*s.active)*(1.f+s.active*(s.now[VOLUME]-1.f));
        d[i]=dry[0]*dryg+(mid+side)*wet;
        d[i+1]=dry[1]*dryg+(mid-side)*wet;
    }
}
AMPERO_EFFECT(init,process);

