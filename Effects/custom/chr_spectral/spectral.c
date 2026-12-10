/* Chlorine Multi SpectralDsp, C11 port. See PROVENANCE.md for upstream and changes. */
#include "ampero_effect.h"
#include "effect_math.h"
#include <stdbool.h>

#if !defined(CHR_SPECTRAL_HOST_TEST) && !defined(AMPERO_GROUP_DLY)
#error "SPECTRAL needs the audited DLY overlay and its SDRAM"
#endif

#pragma clang fp contract(off)

enum { N = 512, HOP = 256, BINS = 257, QUANTUM = 16, OLA = 1024,
       HISTORY = 64, TAP_BINS = 32, TAPS = 9 };
enum { MIX, TIME, SPREAD, FB, DECAY, SMEAR, SHIFT, RANDOM, LOW, HIGH, FREEZE, VOL, COUNT };

typedef struct { float re, im; } Complex;
typedef struct { int16_t re, im; } Packed;
typedef struct { Packed bin[2][BINS]; float scale[2]; } HistoryFrame;
typedef struct { unsigned first, second; float weight[2][2], current; } DelayTap;
typedef struct { Complex value, rotation; float magnitude; } Held;
typedef struct { float a1, a2, a3; } FilterCoefficients;
typedef struct { float ic1, ic2; } WetFilter;

typedef struct {
    Complex twiddle[N/2], right[BINS], source[2][BINS], previous[2][BINS],
        shifted_carrier[BINS];
    uint16_t reverse[N], input_peak[2][BINS], freeze_peak[2][BINS], synthesis_peak[BINS];
    Held held[2][BINS];
    float phase[2][BINS], frequency[2][BINS], magnitude[BINS];
    float input[2][N], ola[2][OLA], window[N], synthesis[N], scatter[BINS],
        map[TAPS], history_peak[2];
    DelayTap taps[TAPS];
    float target[COUNT], smooth[COUNT];
    unsigned samples, write, history_count, job, output_start;
    bool ready, running, frozen, capture, freeze_armed;
    float ratio, ratio_target, shift_blend, decay_gain, freeze_mix, mix, active;
    float low_g, high_g, low_goal, high_goal, low_blend, high_blend;
    float synthesis_smear, synthesis_phase, volume, volume_goal;
    WetFilter low_filter[2], high_filter[2];
    FilterCoefficients low_coef, high_coef;
    HistoryFrame history[HISTORY];
} SpectralState;

#ifdef CHR_SPECTRAL_HOST_TEST
static SpectralState host_sdram;
#define S host_sdram
#else
#define S (*(SpectralState *)AMPERO_SDRAM)
#endif

/* Use the entire 4 KiB DLY DTCM overlay for the hot packed FFT. Long rings
 * and per-channel state live in this DLY slot's SDRAM, never on the stack. */
static Complex fft[N];
_Static_assert(sizeof(fft) == 4096, "DLY work RAM");
_Static_assert(sizeof(SpectralState) == 183452, "audited DLY SDRAM footprint");
_Static_assert(HOP == 16 * QUANTUM && OLA == 2 * N && TAPS == (BINS-1)/TAP_BINS+1,
               "spectral scheduler geometry");

static const uint16_t wire_max[COUNT] = {100,330,200,95,596,100,24,100,10000,19501,1,72};
static const float shift_ratio[25] = {
    0.500000000f,0.529731547f,0.561231024f,0.594603558f,0.629960525f,
    0.667419927f,0.707106781f,0.749153538f,0.793700526f,0.840896415f,
    0.890898718f,0.943874313f,1.000000000f,1.059463094f,1.122462048f,
    1.189207115f,1.259921050f,1.334839854f,1.414213562f,1.498307077f,
    1.587401052f,1.681792831f,1.781797436f,1.887748625f,2.000000000f
};
static inline Complex c_add(Complex a, Complex b) { return (Complex){a.re+b.re,a.im+b.im}; }
static inline Complex c_sub(Complex a, Complex b) { return (Complex){a.re-b.re,a.im-b.im}; }
static inline Complex c_scale(Complex a, float g) { return (Complex){a.re*g,a.im*g}; }
static inline Complex c_mul(Complex a, Complex b) {
    return (Complex){a.re*b.re-a.im*b.im,a.re*b.im+a.im*b.re};
}
static inline Complex c_conj(Complex a) { return (Complex){a.re,-a.im}; }
static inline float power(Complex a) { return a.re*a.re+a.im*a.im; }
static inline float clean(float x)
{
    uint32_t bits = ((union { float f; uint32_t u; }){.f=x}).u & 0x7fffffffu;
    return bits - 0x1e3ce509u < 0x7f800000u - 0x1e3ce509u ? x : 0.f;
}
static inline float approach(float x, float target, float step)
{
    const float d=target-x,next=x+d*step;
    return am_fabsf(d)<1e-6f || next==x ? target : next;
}
static inline Complex unit(Complex a, Complex fallback)
{
    const float p=power(a);
    return p>1e-20f && __builtin_isfinite(p) ? c_scale(a,1.f/am_sqrtf(p)) : fallback;
}
static inline float wrap(float phase) { return phase-am_floorf(phase); }

static Complex rotation(unsigned i)
{
    const Complex w=c_conj(S.twiddle[i%(N/2)]);
    return i>=N/2 ? c_scale(w,-1.f) : w;
}
static Complex turn(float phase)
{
    const float position=phase*N;
    const unsigned i=(unsigned)position;
    const float f=position-i;
    return c_add(c_scale(rotation(i%N),1-f),c_scale(rotation((i+1)%N),f));
}
static float angle(Complex x)
{
    if(power(x)<1e-20f) return 0;
    const float ax=am_fabsf(x.re),ay=am_fabsf(x.im);
    const float z=am_minf(ax,ay)/am_maxf(ax,ay);
    float a=z*(.7853981634f+.273f*(1-z));
    if(ay>ax) a=1.5707963268f-a;
    if(x.re<0) a=3.1415926536f-a;
    if(x.im<0) a=-a;
    return a*.15915494309f;
}
static void reorder(void)
{
    for(unsigned i=0;i<N;++i) if(i<S.reverse[i]) {
        const Complex temp=fft[i]; fft[i]=fft[S.reverse[i]]; fft[S.reverse[i]]=temp;
    }
}
/* Same butterfly ordering as the upstream paired stages. Stage numbers are
 * runtime arguments to keep the DLY ITCM image below its 15 KiB budget. */
static __attribute__((noinline)) void fft_pair(unsigned stage, bool inverse)
{
    const unsigned length=1u<<stage,half=length/2,step=N/length;
    for(unsigned j=0;j<half;++j) {
        Complex w=S.twiddle[j*step],wa=S.twiddle[j*step/2],wb=S.twiddle[(j+half)*step/2];
        if(inverse) { w.im=-w.im;wa.im=-wa.im;wb.im=-wb.im; }
        for(unsigned base=j;base<N;base+=length*2) {
            Complex *p=fft+base;
            const Complex a0=p[0],b1=c_mul(p[half],w),a2=p[length],b3=c_mul(p[length+half],w);
            const Complex c0=c_add(a0,b1),c1=c_sub(a0,b1),c2=c_add(a2,b3),c3=c_sub(a2,b3);
            const Complex d2=c_mul(c2,wa),d3=c_mul(c3,wb);
            p[0]=c_add(c0,d2);p[half]=c_add(c1,d3);p[length]=c_sub(c0,d2);p[length+half]=c_sub(c1,d3);
        }
    }
}
static __attribute__((noinline)) void fft_stage(unsigned stage, bool inverse)
{
    const unsigned length=1u<<stage,half=length/2,step=N/length;
    for(unsigned j=0;j<half;++j) {
        Complex w=S.twiddle[j*step];
        if(inverse) w.im=-w.im;
        for(unsigned base=j;base<N;base+=length) {
            const Complex a=fft[base],b=c_mul(fft[base+half],w);
            fft[base]=c_add(a,b);fft[base+half]=c_sub(a,b);
        }
    }
}

static float filter_g(float hz)
{
    const float x=AM_PI*hz/AMPERO_SAMPLE_RATE,xx=x*x;
    return x/(1-xx/(3-xx/(5-xx/(7-xx/(9-xx/11)))));
}
static inline FilterCoefficients coefficients(float g)
{
    const float a1=1.f/(1+g*(g+1.41421356237f));
    return (FilterCoefficients){a1,g*a1,g*g*a1};
}
static void update_filters(void)
{
    const float step=QUANTUM/(AMPERO_SAMPLE_RATE*.08f);
    S.low_g=approach(S.low_g,S.low_goal,step);S.high_g=approach(S.high_g,S.high_goal,step);
    S.low_coef=coefficients(S.low_g);S.high_coef=coefficients(S.high_g);
}
static float wet_filter(WetFilter *f, FilterCoefficients a, float x, bool highpass)
{
    const float v3=x-f->ic2;
    const float v1=a.a1*f->ic1+a.a2*v3;
    const float v2=f->ic2+a.a2*f->ic1+a.a3*v3;
    f->ic1=clean(2*v1-f->ic1);f->ic2=clean(2*v2-f->ic2);
    return highpass ? x-1.41421356237f*v1-v2 : v2;
}
/* Bounded -60..+12 dB. Build the integral exponent explicitly without signed
 * shifts; this runs only on an edit, never in a frame job. */
static float volume_gain(float db)
{
    const float x=db*.1660964047f;
    const int exponent=(int)am_floorf(x);
    const float f=x-exponent;
    const float scale=((union { uint32_t u; float f; }){.u=(uint32_t)(exponent+127)<<23}).f;
    return scale*(1.f+f*(.69314718f+f*(.2402265f+f*(.055504109f+f*(.0096181291f+f*.0013333558f)))));
}
static void controls(const volatile uint16_t *knob)
{
    float p[COUNT];
    for(unsigned i=0;i<COUNT;++i) {
        unsigned value=knob[i];
        p[i]=value>wire_max[i] ? wire_max[i] : value;
    }
    p[SPREAD]-=100; p[SHIFT]-=12; p[DECAY]+=5; p[HIGH]+=500; p[VOL]-=60;
    p[LOW]=am_minf(p[LOW],p[HIGH]-20.f);
    /* Freeze is an effect-local capture. An ON restored from a preset cannot
     * capture reset silence; see an OFF before arming the next capture. */
    if(p[FREEZE]==0) S.freeze_armed=true;
    if(!S.freeze_armed) p[FREEZE]=0;
    if(p[SHIFT]!=S.target[SHIFT]) S.ratio_target=shift_ratio[(unsigned)(p[SHIFT]+12)];
    if(p[DECAY]!=S.target[DECAY]) {
        const float x=-6.907755279f*HOP/(AMPERO_SAMPLE_RATE*p[DECAY]*.1f);
        S.decay_gain=p[DECAY]==601 ? 1.f : 1+x*(1+x*(.5f+x*(1.f/6+x/24)));
    }
    if(p[LOW]!=S.target[LOW]) S.low_goal=filter_g(p[LOW]==0 ? 20.f : p[LOW]);
    if(p[HIGH]!=S.target[HIGH]) S.high_goal=filter_g(p[HIGH]==20001 ? 20000.f : p[HIGH]);
    if(p[VOL]!=S.target[VOL]) S.volume_goal=volume_gain(p[VOL]);
    memcpy(S.target,p,sizeof p);
}
static Complex read_bin(unsigned c, unsigned bin, const DelayTap *tap)
{
    const Packed a=S.history[tap->first].bin[c][bin],b=S.history[tap->second].bin[c][bin];
    return (Complex){a.re*tap->weight[c][0]+b.re*tap->weight[c][1],
                     a.im*tap->weight[c][0]+b.im*tap->weight[c][1]};
}
static void prepare(void)
{
    const float step=HOP/(AMPERO_SAMPLE_RATE*.08f);
    for(unsigned i=0;i<COUNT;++i) S.smooth[i]=approach(S.smooth[i],S.target[i],step);
    S.ratio=approach(S.ratio,S.ratio_target,step);
    S.shift_blend=approach(S.shift_blend,S.target[SHIFT]==0?0.f:1.f,step);
    S.capture=S.target[FREEZE]!=0 && !S.frozen; S.frozen=S.target[FREEZE]!=0;
    const float fade_step=HOP/(AMPERO_SAMPLE_RATE*.16f);
    S.freeze_mix+=am_clampf((S.frozen?1.f:0.f)-S.freeze_mix,-fade_step,fade_step);
    S.output_start=(S.samples+HOP)%OLA;
    const float base=am_minf(HISTORY-1,S.smooth[TIME]*.001f*AMPERO_SAMPLE_RATE/HOP);
    const float spread=S.smooth[SPREAD]*.01f,random=S.smooth[RANDOM]*.01f;
    for(unsigned tap=0;tap<TAPS;++tap) {
        const float band=S.map[tap],skew=spread>=0 ? band : 1-band;
        const float delay=am_clampf(base*(1-am_fabsf(spread)+am_fabsf(spread)*skew+
                                         .15f*random*S.scatter[tap*TAP_BINS]),0,HISTORY-1);
        const float causal=am_maxf(1.f,delay);
        const unsigned first=(unsigned)causal, second=first<HISTORY-1 ? first+1 : HISTORY-1;
        const float fraction=causal-first;
        DelayTap *t=&S.taps[tap];
        t->first=(S.write+HISTORY-first)%HISTORY;t->second=(S.write+HISTORY-second)%HISTORY;
        t->current=am_maxf(0.f,1-delay);
        for(unsigned c=0;c<2;++c) {
            /* Stale SDRAM from a previous preset never contributes. */
            t->weight[c][0]=first<=S.history_count ? S.history[t->first].scale[c]*(1-fraction) : 0.f;
            t->weight[c][1]=second<=S.history_count ? S.history[t->second].scale[c]*fraction : 0.f;
        }
    }
    for(unsigned i=0;i<N;++i) {
        const float gain=S.window[i]*(1.f/N);
        const unsigned at=(S.samples+i)%N;
        fft[S.reverse[i]]=(Complex){S.input[0][at]*gain,S.input[1][at]*gain};
    }
}
static inline Complex *channel(unsigned c) { return c ? S.right : fft; }
static bool is_peak(unsigned i, float threshold)
{
    return S.magnitude[i]>threshold && (!i || S.magnitude[i]>=S.magnitude[i-1]) &&
        (i+1==BINS || S.magnitude[i]>S.magnitude[i+1]);
}
static void map_peaks(uint16_t *peaks, float threshold)
{
    int last=-4;
    for(int i=0;i<BINS;++i) {
        if(is_peak((unsigned)i,threshold)) last=i;
        peaks[i]=i-last<=3 ? last : i;
    }
    int next=BINS+3;
    for(int i=BINS-1;i>=0;--i) {
        if(is_peak((unsigned)i,threshold)) next=i;
        const int left=peaks[i];
        if(next-i<=3 && (left==i || next-i<i-left ||
            (next-i==i-left && S.magnitude[next]>S.magnitude[left]))) peaks[i]=next;
    }
}
static void find_peaks(const Complex *bins, uint16_t *peaks)
{
    float maximum=0;
    for(unsigned i=0;i<BINS;++i) {
        S.magnitude[i]=power(bins[i]);maximum=am_maxf(maximum,S.magnitude[i]);
    }
    if(maximum>1e-16f) map_peaks(peaks,1e-16f);
}
static void unpack(void)
{
    for(unsigned i=0;i<BINS;++i) {
        const Complex a=fft[i],b=c_conj(fft[(N-i)%N]),difference=c_sub(a,b);
        fft[i]=c_scale(c_add(a,b),.5f);
        S.right[i]=(Complex){difference.im*.5f,-difference.re*.5f};
    }
    if((S.ratio!=1 && S.freeze_mix==0) || S.capture) {
        find_peaks(fft,S.input_peak[0]);find_peaks(S.right,S.input_peak[1]);
    }
}
static __attribute__((noinline)) void analyse(unsigned c, unsigned begin, unsigned end)
{
    Complex *bins=channel(c);
    const float random=S.smooth[RANDOM]*.01f,fb=S.smooth[FB]*.01f;
    const bool update_rotation=(S.ratio!=1 && S.freeze_mix==0) || S.capture;
    if(update_rotation && begin==0) {
        memset(S.shifted_carrier,0,sizeof S.shifted_carrier);
        for(unsigned i=0;i<BINS;++i) {
            const unsigned peak=S.input_peak[c][i];
            Complex *rot=&S.shifted_carrier[peak];
            if(rot->re==0 && rot->im==0) {
                const float sign=(peak&1)?-1.f:1.f;
                *rot=unit(c_mul(bins[peak],c_conj(S.previous[c][peak])),(Complex){sign,0});
                S.magnitude[peak]=peak+2*angle(c_scale(*rot,sign));
            }
            S.frequency[c][i]=S.magnitude[peak];
        }
    }
    float history_peak=begin==0 ? 1e-12f : S.history_peak[c];
    for(unsigned i=begin;i<end;++i) {
        const Complex live=bins[i];
        const unsigned peak=S.input_peak[c][i];
        Held *h=&S.held[c][i];
        if(update_rotation) h->rotation=S.shifted_carrier[peak];
        if(S.capture) {
            h->magnitude=am_sqrtf(power(live));
            h->value=h->magnitude>1e-10f ? c_scale(live,1.f/h->magnitude) : (Complex){1,0};
            S.freeze_peak[c][i]=peak;
        } else if(S.frozen || S.freeze_mix>0) {
            h->magnitude=clean(h->magnitude*S.decay_gain);
            const float drift=S.scatter[S.freeze_peak[c][i]]*random*.012f;
            const Complex wander={1-.5f*drift*drift,drift};
            const Complex phasor=c_mul(c_mul(h->value,h->rotation),wander);
            const float p=power(phasor);
            h->value=p>.5f && p<1.5f ? c_scale(phasor,1.5f-.5f*p) : unit(phasor,(Complex){1,0});
        }
        S.previous[c][i]=live;
        const unsigned tap=i/TAP_BINS,next=tap+1<TAPS ? tap+1 : tap;
        const float t=(float)(i%TAP_BINS)/TAP_BINS,blend=t*t*(3-2*t);
        const DelayTap *a=&S.taps[tap],*b=&S.taps[next];
        const Complex da=read_bin(c,i,a),db=blend==0 ? da : read_bin(c,i,b);
        const Complex delayed=c_add(c_scale(da,1-blend),c_scale(db,blend));
        const Complex wa=c_add(c_scale(live,a->current),c_scale(da,1-a->current));
        const Complex wb=c_add(c_scale(live,b->current),c_scale(db,1-b->current));
        const Complex wet=c_add(c_scale(wa,1-blend),c_scale(wb,blend));
        S.source[c][i]=c_add(c_scale(wet,1-S.freeze_mix),c_scale(h->value,h->magnitude*S.freeze_mix));
        Complex stored=c_add(live,c_scale(delayed,fb));
        const float p=power(stored);
        if(!__builtin_isfinite(p)) stored=(Complex){0,0};
        else if(p>16) stored=c_scale(stored,4.f/am_sqrtf(p));
        bins[i]=(Complex){clean(stored.re),clean(stored.im)};
        history_peak=am_maxf(history_peak,am_maxf(am_fabsf(bins[i].re),am_fabsf(bins[i].im)));
    }
    S.history_peak[c]=history_peak;
}
static int16_t round_bin(float x) { return (int16_t)(x+(x>=0?.5f:-.5f)); }
static __attribute__((noinline)) void pack(unsigned c)
{
    HistoryFrame *h=&S.history[S.write];
    const Complex *bins=channel(c);
    const float peak=S.history_peak[c],gain=32767.f/peak;
    h->scale[c]=peak/32767.f;
    for(unsigned i=0;i<BINS;++i)
        h->bin[c][i]=(Packed){round_bin(bins[i].re*gain),round_bin(bins[i].im*gain)};
    if(c==1) {
        S.write=(S.write+1)%HISTORY;
        if(S.history_count<HISTORY-1) ++S.history_count;
    }
}
static __attribute__((noinline)) void prepare_synthesis(unsigned c)
{
    Complex *bins=channel(c),*source=S.source[c];
    const float amount=S.smooth[SMEAR]*.005f;
    for(unsigned i=0;i<BINS;++i) {
        const Complex left=i ? source[i-1] : c_conj(source[1]);
        const Complex right=i+1<BINS ? source[i+1] : c_conj(source[BINS-2]);
        bins[i]=c_sub(c_scale(source[i],1-.5f*amount),c_scale(c_add(left,right),.25f*amount));
    }
    for(unsigned i=0;i<BINS;++i) {
        source[i]=bins[i];
        if(S.ratio!=1) S.magnitude[i]=am_sqrtf(power(source[i]));
    }
    if(S.ratio!=1) map_peaks(S.synthesis_peak,1e-10f);
}
static void advance_shift(unsigned c)
{
    for(unsigned i=0;i<BINS;++i) {
        if(S.ratio==1) S.phase[c][i]=0;
        else {
            const float next=wrap(S.phase[c][i]+(S.ratio-1)*S.frequency[c][i]*.5f);
            S.phase[c][i]=next;
            S.shifted_carrier[i]=S.magnitude[i]>1e-10f ?
                c_mul(c_scale(S.source[c][i],1.f/S.magnitude[i]),turn(next)) : (Complex){0,0};
        }
    }
}
static __attribute__((noinline)) void synthesize(unsigned c, unsigned begin, unsigned end)
{
    const float inverse=1.f/S.ratio;
    Complex *bins=channel(c);
    for(unsigned i=begin;i<end;++i) {
        const Complex direct=S.source[c][i];
        Complex value=direct;
        if(S.ratio!=1) {
            Complex shifted={0,0};
            const float position=i*inverse;
            if(position<BINS-1) {
                const unsigned a=(unsigned)position,b=a+1;
                const float f=position-a,left=S.magnitude[a]*(1-f),right=S.magnitude[b]*f;
                const unsigned anchor=S.synthesis_peak[left>right ? a : b];
                const float mag=left+right;
                shifted=c_scale(S.shifted_carrier[anchor],((i+anchor)&1)?-mag:mag);
            }
            value=c_add(c_scale(direct,1-S.shift_blend),c_scale(shifted,S.shift_blend));
        }
        bins[i]=value;
    }
}
static void prepare_inverse(void)
{
    for(unsigned c=0;c<2;++c) {
        Complex *bins=channel(c);
        float bound=0;
        for(unsigned i=0;i<BINS;++i) bound+=2*(am_fabsf(bins[i].re)+am_fabsf(bins[i].im));
        if(bound>8) {
            const float scale=8/bound;
            for(unsigned i=0;i<BINS;++i) bins[i]=c_scale(bins[i],scale);
        }
        bins[0].im=bins[BINS-1].im=0;
    }
    for(unsigned i=0;i<BINS;++i) {
        const Complex l=fft[i],r=S.right[i];
        fft[i]=(Complex){l.re-r.im,l.im+r.re};
        if(i && i<BINS-1) fft[N-i]=(Complex){l.re+r.im,-l.im+r.re};
    }
    reorder();
}
static void overlap_add(void)
{
    const float smear=S.smooth[SMEAR]*.005f,phase=am_maxf(S.freeze_mix,S.shift_blend);
    if(smear!=S.synthesis_smear || phase!=S.synthesis_phase) {
        S.synthesis_smear=smear;S.synthesis_phase=phase;
        for(unsigned i=0;i<N;++i) {
            const float w=S.window[i],v=1-w;
            const float a=w*(1-smear+smear*w),b=v*(1-smear+smear*v);
            const float da=1-smear+2*smear*w,db=1-smear+2*smear*v;
            const float linear=db/(a*db+b*da);
            S.synthesis[i]=phase==0 ? linear : linear*(1-phase)+a/(a*a+b*b)*phase;
        }
    }
    for(unsigned i=0;i<N;++i) {
        const unsigned at=(S.output_start+i)%OLA;
        S.ola[0][at]+=clean(fft[i].re*S.synthesis[i]);
        S.ola[1][at]+=clean(fft[i].im*S.synthesis[i]);
    }
}
static void run_job(void)
{
    switch(S.job++) {
        case 0:prepare();break;
        case 1:fft_pair(1,false);fft_pair(3,false);fft_stage(5,false);break;
        case 2:fft_pair(6,false);fft_pair(8,false);break;
        case 3:unpack();break;
        case 4:analyse(0,0,BINS*2/3);break;
        case 5:analyse(0,BINS*2/3,BINS);pack(0);analyse(1,0,BINS/3);break;
        case 6:analyse(1,BINS/3,BINS);pack(1);break;
        case 7:prepare_synthesis(0);break;
        case 8:advance_shift(0);synthesize(0,0,128);break;
        case 9:synthesize(0,128,BINS);break;
        case 10:prepare_synthesis(1);break;
        case 11:advance_shift(1);synthesize(1,0,128);break;
        case 12:synthesize(1,128,BINS);break;
        case 13:prepare_inverse();fft_pair(1,true);fft_pair(3,true);break;
        case 14:fft_pair(5,true);fft_pair(7,true);fft_stage(9,true);break;
        case 15:overlap_add();S.running=false;break;
        default:S.running=false;break;
    }
}
static float fft_sine(float a)
{
    if(a>AM_PI*.5f) a=AM_PI-a;
    else if(a< -AM_PI*.5f) a=-AM_PI-a;
    const float x=a*a;
    return a*(1+x*(-1.f/6+x*(1.f/120+x*(-1.f/5040+x*(1.f/362880-x/39916800)))));
}
static float scatter_hash(unsigned key)
{
    uint32_t h=(key+1)*0x9e3779b9u;h^=h>>16;h*=0x85ebca6bu;h^=h>>13;
    return (float)(h&65535u)/32767.5f-1;
}
static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    memset(&S,0,offsetof(SpectralState,history));
    S.synthesis_smear=S.synthesis_phase=-1;
    S.ratio=S.ratio_target=S.decay_gain=S.active=S.volume_goal=1;
    for(unsigned i=0;i<N;++i) {
        const float s=fft_sine(AM_PI*i/N);
        S.window[i]=s*s;
        unsigned v=i,r=0;
        for(unsigned j=0;j<9;++j) { r=(r<<1)|(v&1);v>>=1; }
        S.reverse[i]=r;
        if(i<N/2) {
            const float a=-AM_TWO_PI*i/N,h=fft_sine(a*.5f);
            S.twiddle[i]=(Complex){1-2*h*h,fft_sine(a)};
        }
    }
    for(unsigned i=0;i<BINS;++i) {
        const float t=(float)(i%8)/8,fade=t*t*(3-2*t);
        S.scatter[i]=scatter_hash(i/8)*(1-fade)+scatter_hash(i/8+1)*fade;
        for(unsigned c=0;c<2;++c) {
            S.input_peak[c][i]=S.freeze_peak[c][i]=i;S.frequency[c][i]=i;
        }
    }
    for(unsigned i=0;i<TAPS;++i) S.map[i]=am_log2f(1.f+i*TAP_BINS)/am_log2f(BINS);
    S.target[LOW]=S.target[HIGH]=-1;
    controls(knob);
    memcpy(S.smooth,S.target,sizeof S.target);
    S.mix=S.target[MIX]*.01f;S.low_g=S.low_goal;S.high_g=S.high_goal;
    S.low_blend=S.target[LOW]==0?0.f:1.f;S.high_blend=S.target[HIGH]==20001?0.f:1.f;
    S.volume=S.volume_goal;
    update_filters();
    S.ready=true;
}
static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;(void)tap;(void)extra;
    if(!S.ready || count<2) return;
    controls(knob);
    const float step=1.f/(AMPERO_SAMPLE_RATE*.02f);
    const float enabled=*on?1.f:0.f;
    for(unsigned n=0;n+1<count;n+=2) {
        if(S.samples%QUANTUM==0) update_filters();
        S.low_blend=approach(S.low_blend,S.target[LOW]==0?0.f:1.f,step);
        S.high_blend=approach(S.high_blend,S.target[HIGH]==20001?0.f:1.f,step);
        S.mix=approach(S.mix,S.target[MIX]*.01f,step);
        S.active=approach(S.active,enabled,step);
        S.volume=approach(S.volume,S.volume_goal,step);
        const unsigned at=S.samples%OLA;
        const float mix=S.mix*S.active;
        const float gain=1+S.active*(S.volume-1);
        for(unsigned c=0;c<2;++c) {
            float *x=&data[n+c];
            const float dry=clean(*x);
            S.input[c][S.samples%N]=am_clampf(dry,-8,8);
            float wet=S.ola[c][at];S.ola[c][at]=0;
            wet+=S.low_blend*(wet_filter(&S.low_filter[c],S.low_coef,wet,true)-wet);
            wet+=S.high_blend*(wet_filter(&S.high_filter[c],S.high_coef,wet,false)-wet);
            if(mix!=0 || gain!=1) *x=(dry+(wet-dry)*mix)*gain;
        }
        ++S.samples;
        if(S.samples%HOP==0) { S.job=0;S.running=true; }
        if(S.running && S.samples%QUANTUM==0) run_job();
    }
}
AMPERO_EFFECT(init,process);
