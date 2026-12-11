/* Native fixed-SDRAM C port of owner-authored Chlorine Denoise DSP at 44.1 kHz.
 * Source: lucuha/luchlorine Firmware/Core/Inc/denoise_dsp.hpp.
 * Retains 1024 FFT, 256 hop, 1280-sample delay and 16 bounded jobs. */
#include "ampero_effect.h"
#include "effect_math.h"
enum { N=1024, H=256, BINS=513, QUANTUM=16, LATENCY=1280, RING=2048, BANDS=18, FIRST=8 };
enum { REDUCT,SENS,SMOOTH,ADAPT,TRANS,LEARN,LISTEN,MIX,LEVEL,COUNT };
typedef struct { float re,im; } Complex;
typedef struct {float power,cleanPower,local,history,mean,learnMean,target,gain;} Bin;
typedef struct {
    Complex work[N],twiddle[N/2];
    uint16_t reverse[N],bandStart[BANDS+1];
    float window[N];
    Complex input[RING],ola[RING];
    Bin bin[BINS];
    float lsaTable[257],sppTable[257];
    float scale[BANDS],trackSum[BANDS],meanSum[BANDS],noiseScale,frameNoiseScale;
    float bias[BANDS],biasSum[BANDS],biasMean[BANDS],framePower,frameNoise;
    uint16_t params[COUNT];
    uint8_t frameUnity; /* fits the alignment padding before the unsigned fields */
    unsigned request,learned,learning,frameLearning,frameLearned,clock,job,outputStart,learnFrames,warmup;
    float floor,sensitivity,mix,active,listen,level,levelTarget,frameFloor,frameSensitivity,frameSmooth,frameAdapt,frameTrans;
#if defined(AMPERO_FLEX_OVERLAY) && defined(AMPERO_NR_BACKGROUND)
    float relearnPower[BINS];
#endif
} State;
#define S (*(State*)AMPERO_SDRAM)
#if defined(AMPERO_FLEX_OVERLAY) && defined(AMPERO_NR_BACKGROUND)
#define BACKGROUND 1
enum { BG_RESET=1, BG_CAPTURE, BG_FFT, BG_POWER, BG_HANDOFF, BG_PREROLL, BG_RE_WAIT, BG_RE_SNAPSHOT, BG_RE_POWER, BG_RE_COMMIT };
/* Relocated per instance; no history layout or saved profile changes. */
static struct {
    uint32_t head, next, origin;
    uint16_t index;
    uint8_t enabled, stage, fft;
    uint32_t preroll; /* 0 until the first rebuilt OLA window starts */
    uint16_t age;
    uint8_t direct,relearn,hops;
    uint32_t spectrum, consumed;
} Bg;
#else
#define BACKGROUND 0
#endif
_Static_assert(sizeof(State)<76u*1024u,"fixed denoise history");
_Static_assert(sizeof(State)==(BACKGROUND?72320:70268),"update audited denoise SDRAM extent");
/* All inputs to these clamps are finite after audio sanitization and
 * profile validation. Lower to FPv5 max/min without flag transfers. */
#if defined(__clang__) && defined(__ARM_ARCH_7EM__) && defined(__ARM_FP) && (__ARM_FP & 4)
#define denMin __builtin_fminf
#define denMax __builtin_fmaxf
#else
#define denMin am_minf
#define denMax am_maxf
#endif
static float interp(float x,float y,float f){return x+f*(y-x);}
static float presence(float ratio)
{
    /* Nonnegative spectral powers / positive noise estimates. Preserve
     * bounds even for corrupt input before converting to a table index. */
    union {float f; uint32_t u;} bits={ratio};
    if(bits.u>=0x42000000u)return S.sppTable[ratio<=0.f?0:256];
    const float pos=ratio*8.f;unsigned i=(unsigned)pos;
    return interp(S.sppTable[i],S.sppTable[i+1],pos-i);
}
static float lsaCorrection(float v)
{
    v=am_maxf(v,1e-12f);if(v>=16)return 1;
    float pos=v*16;unsigned i=(unsigned)pos;
    return interp(S.lsaTable[i],S.lsaTable[i+1],pos-i)/am_sqrtf(v);
}
static float exp_integral(float x)
{
    if(x<=1){
        float sum=0,term=1;
        for(unsigned k=1;k<30;k++){term*=-x/k;sum+=term/k;}
        return -.5772156649f-am_logf(x)-sum;
    }
    float b=x+1,c=1e30f,d=1/b,h=d;
    for(unsigned i=1;i<60;i++){
        float t=(float)i,a=-t*t;b+=2;d=1/(a*d+b);c=b+a/c;
        float delta=c*d;h*=delta;if(am_fabsf(delta-1)<2e-7f)break;
    }
    return h*am_expf(-x);
}
static const float log2_mantissa[65] = {
    0.0000000000e+00f, 2.2367813028e-02f, 4.4394119358e-02f, 6.6089190458e-02f, 8.7462841250e-02f,
    1.0852445678e-01f, 1.2928301694e-01f, 1.4974711950e-01f, 1.6992500144e-01f, 1.8982455888e-01f,
    2.0945336563e-01f, 2.2881869050e-01f, 2.4792751344e-01f, 2.6678654069e-01f, 2.8540221886e-01f,
    3.0378074818e-01f, 3.2192809489e-01f, 3.3985000288e-01f, 3.5755200462e-01f, 3.7503943135e-01f,
    3.9231742278e-01f, 4.0939093614e-01f, 4.2626475470e-01f, 4.4294349585e-01f, 4.5943161864e-01f,
    4.7573343097e-01f, 4.9185309633e-01f, 5.0779464020e-01f, 5.2356195606e-01f, 5.3915881111e-01f,
    5.5458885168e-01f, 5.6985560833e-01f, 5.8496250072e-01f, 5.9991284219e-01f, 6.1470984412e-01f,
    6.2935662008e-01f, 6.4385618977e-01f, 6.5821148275e-01f, 6.7242534197e-01f, 6.8650052718e-01f,
    7.0043971814e-01f, 7.1424551767e-01f, 7.2792045456e-01f, 7.4146698640e-01f, 7.5488750216e-01f,
    7.6818432478e-01f, 7.8135971352e-01f, 7.9441586635e-01f, 8.0735492206e-01f, 8.2017896242e-01f,
    8.3289001416e-01f, 8.4549005094e-01f, 8.5798099513e-01f, 8.7036471958e-01f, 8.8264304936e-01f,
    8.9481776331e-01f, 9.0689059561e-01f, 9.1886323727e-01f, 9.3073733756e-01f, 9.4251450534e-01f,
    9.5419631039e-01f, 9.6578428466e-01f, 9.7727992350e-01f, 9.8868468677e-01f, 1.0000000000e+00f
};
static const float exp2_fraction[65] = {
    1.0000000000e+00f, 1.0108892861e+00f, 1.0218971487e+00f, 1.0330248790e+00f, 1.0442737824e+00f,
    1.0556451784e+00f, 1.0671404007e+00f, 1.0787607978e+00f, 1.0905077327e+00f, 1.1023825833e+00f,
    1.1143867426e+00f, 1.1265216186e+00f, 1.1387886348e+00f, 1.1511892300e+00f, 1.1637248588e+00f,
    1.1763969917e+00f, 1.1892071150e+00f, 1.2021567315e+00f, 1.2152473600e+00f, 1.2284805361e+00f,
    1.2418578121e+00f, 1.2553807570e+00f, 1.2690509572e+00f, 1.2828700161e+00f, 1.2968395547e+00f,
    1.3109612115e+00f, 1.3252366432e+00f, 1.3396675241e+00f, 1.3542555469e+00f, 1.3690024230e+00f,
    1.3839098820e+00f, 1.3989796725e+00f, 1.4142135624e+00f, 1.4296133384e+00f, 1.4451808070e+00f,
    1.4609177942e+00f, 1.4768261459e+00f, 1.4929077283e+00f, 1.5091644276e+00f, 1.5255981507e+00f,
    1.5422108254e+00f, 1.5590044002e+00f, 1.5759808451e+00f, 1.5931421513e+00f, 1.6104903319e+00f,
    1.6280274219e+00f, 1.6457554782e+00f, 1.6636765803e+00f, 1.6817928305e+00f, 1.7001063537e+00f,
    1.7186192981e+00f, 1.7373338353e+00f, 1.7562521604e+00f, 1.7753764925e+00f, 1.7947090750e+00f,
    1.8142521755e+00f, 1.8340080864e+00f, 1.8539791251e+00f, 1.8741676341e+00f, 1.8945759816e+00f,
    1.9152065614e+00f, 1.9360617935e+00f, 1.9571441242e+00f, 1.9784560264e+00f, 2.0000000000e+00f
};
/* This is only used for the OM-LSA gain blend, not profile estimation.
 * lsa/floor is in [1, 10^(36/20)] apart from rounding. Clamp the
 * fractional exponent before indexing even on an invalid input. */
static float fastLog2(float x)
{
    union {float f; uint32_t u;} bits={x};
    const int e=(int)((bits.u>>23)&255u)-127;
    const unsigned i=(bits.u>>17)&63u;
    const float f=(float)(bits.u&131071u)*(1.f/131072.f);
    return e+interp(log2_mantissa[i],log2_mantissa[i+1],f);
}
static float fastExp2(float x)
{
    const float p=am_minf(am_maxf(x*64.f,0.f),384.f);
    const unsigned n=(unsigned)p, i=n&63u;
    union {float f; uint32_t u;} v={interp(exp2_fraction[i],exp2_fraction[i+1],p-n)};
    v.u+=(n>>6)<<23;
    return v.f;
}
#if defined(__clang__) && defined(__ARM_ARCH_7EM__) && defined(__thumb2__) && \
    defined(__ARM_FEATURE_FMA) && defined(__ARM_FP) && (__ARM_FP & 4) && \
    !defined(AMPERO_NR_PORTABLE_FFT)
#define AMPERO_NR_ARM_FFT 1
#else
#define AMPERO_NR_ARM_FFT 0
#endif

#if !AMPERO_NR_ARM_FFT
static Complex rot(Complex z,Complex w){return (Complex){z.re*w.re-z.im*w.im,z.re*w.im+z.im*w.re};}
static Complex add(Complex a,Complex b){return (Complex){a.re+b.re,a.im+b.im};}
static Complex sub(Complex a,Complex b){return (Complex){a.re-b.re,a.im-b.im};}
#endif
#if AMPERO_NR_ARM_FFT
/* Fuse the two in-place radix-2 stages. Paired complex transfers cut
 * address-update and memory instructions. Keep the overlay Clang rounding
 * order: round the imaginary product first, then FMA the real product.
 * N is a multiple of four times half, and each j starts below half, so the
 * four rows fit in work[] even for the last block. Complex is two aligned
 * floats; each transfer uses only single-precision registers. */
_Static_assert(sizeof(Complex)==2*sizeof(float),"packed FFT complex pair");
static inline void fft_pairs(Complex *base,unsigned halfBytes,
                             Complex w,Complex wa,Complex wb)
{
    uintptr_t scratch, row1, row2;
    __asm__ volatile (
        "1:\n\t"
        "vldmia %[p], {s0-s1}\n\t"
        "add %[q],%[p],%[half]\n\t"
        "vldmia %[q], {s2-s3}\n\t"
        "add %[r],%[q],%[half]\n\t"
        "vldmia %[r], {s4-s5}\n\t"
        "add %[y],%[r],%[half]\n\t"
        "vldmia %[y], {s6-s7}\n\t"
        "vnmul.f32 s8,s3,%[wi]\n\t"
        "vmul.f32 s9,s3,%[wr]\n\t"
        "vnmul.f32 s10,s7,%[wi]\n\t"
        "vmul.f32 s11,s7,%[wr]\n\t"
        "vfma.f32 s8,s2,%[wr]\n\t"
        "vfma.f32 s9,s2,%[wi]\n\t"
        "vfma.f32 s10,s6,%[wr]\n\t"
        "vfma.f32 s11,s6,%[wi]\n\t"
        "vadd.f32 s2,s0,s8\n\t"
        "vadd.f32 s3,s1,s9\n\t"
        "vsub.f32 s0,s0,s8\n\t"
        "vsub.f32 s1,s1,s9\n\t"
        "vadd.f32 s6,s4,s10\n\t"
        "vadd.f32 s7,s5,s11\n\t"
        "vsub.f32 s4,s4,s10\n\t"
        "vsub.f32 s5,s5,s11\n\t"
        "vnmul.f32 s8,s7,%[ai]\n\t"
        "vmul.f32 s9,s7,%[ar]\n\t"
        "vnmul.f32 s10,s5,%[bi]\n\t"
        "vmul.f32 s11,s5,%[br]\n\t"
        "vfma.f32 s8,s6,%[ar]\n\t"
        "vfma.f32 s9,s6,%[ai]\n\t"
        "vfma.f32 s10,s4,%[br]\n\t"
        "vfma.f32 s11,s4,%[bi]\n\t"
        "vadd.f32 s4,s2,s8\n\t" "vadd.f32 s5,s3,s9\n\t"
        "vsub.f32 s6,s2,s8\n\t" "vsub.f32 s7,s3,s9\n\t"
        "vadd.f32 s2,s0,s10\n\t" "vadd.f32 s3,s1,s11\n\t"
        "vsub.f32 s8,s0,s10\n\t" "vsub.f32 s9,s1,s11\n\t"
        "vstmia %[p], {s4-s5}\n\t"
        "vstmia %[y], {s8-s9}\n\t"
        "vstmia %[r], {s6-s7}\n\t"
        "vstmia %[q], {s2-s3}\n\t"
        "add %[p],%[p],%[half],lsl #2\n\t"
        "cmp %[p],%[end]\n\t" "blo 1b"
        : [p] "+&r"(base), [y] "=&r"(scratch), [q] "=&r"(row1), [r] "=&r"(row2)
        : [end] "r"(S.work+N), [half] "r"(halfBytes),
          [wr] "t"(w.re), [wi] "t"(w.im), [ar] "t"(wa.re), [ai] "t"(wa.im),
          [br] "t"(wb.re), [bi] "t"(wb.im)
        : "cc", "memory", "s0","s1","s2","s3","s4","s5","s6","s7","s8","s9","s10","s11");
}
/* At half=1 each butterfly's four complex values are adjacent. Transfer
 * them together with one load/store rather than stepping four addresses. */
static inline void fft_first(Complex *base,float imag,Complex *end)
{
    /* W0=(1,0). W[N/4] is within one float ulp of (0,+/-1)
     * for our twiddle generator; discard only the tiny real term.
     * Keep the rounded imaginary twiddle used by the other stages. */
    __asm__ volatile (
        "1:\n\t"
        "vldmia %[p], {s0-s7}\n\t"
        "vadd.f32 s8,s0,s2\n\t" "vadd.f32 s9,s1,s3\n\t"
        "vsub.f32 s10,s0,s2\n\t" "vsub.f32 s11,s1,s3\n\t"
        "vadd.f32 s0,s4,s6\n\t" "vadd.f32 s1,s5,s7\n\t"
        "vsub.f32 s2,s4,s6\n\t" "vsub.f32 s3,s5,s7\n\t"
        "vnmul.f32 s4,s3,%[imag]\n\t" "vmul.f32 s5,s2,%[imag]\n\t"
        "vadd.f32 s12,s8,s0\n\t" "vadd.f32 s13,s9,s1\n\t"
        "vadd.f32 s14,s10,s4\n\t" "vadd.f32 s15,s11,s5\n\t"
        "vsub.f32 s16,s8,s0\n\t" "vsub.f32 s17,s9,s1\n\t"
        "vsub.f32 s18,s10,s4\n\t" "vsub.f32 s19,s11,s5\n\t"
        "vstmia %[p]!, {s12-s19}\n\t"
        "cmp %[p],%[end]\n\t" "blo 1b"
        : [p] "+&r"(base)
        : [end] "r"(end), [imag] "t"(imag)
        : "cc", "memory", "s0","s1","s2","s3","s4","s5","s6","s7","s8","s9","s10","s11",
          "s12","s13","s14","s15","s16","s17","s18","s19");
}
static inline void fft_dc(Complex *base,unsigned half,float imag)
{
    uintptr_t tmp;
    __asm__ volatile (
        "1:\n\t"
        "vldmia %[p], {s0-s1}\n\t"
        "add %[tmp],%[p],%[half]\n\t"
        "vldmia %[tmp], {s2-s3}\n\t"
        "add %[tmp],%[tmp],%[half]\n\t"
        "vldmia %[tmp], {s4-s5}\n\t"
        "add %[tmp],%[tmp],%[half]\n\t"
        "vldmia %[tmp], {s6-s7}\n\t"
        "vadd.f32 s8,s0,s2\n\t" "vadd.f32 s9,s1,s3\n\t"
        "vsub.f32 s10,s0,s2\n\t" "vsub.f32 s11,s1,s3\n\t"
        "vadd.f32 s0,s4,s6\n\t" "vadd.f32 s1,s5,s7\n\t"
        "vsub.f32 s2,s4,s6\n\t" "vsub.f32 s3,s5,s7\n\t"
        "vnmul.f32 s4,s3,%[imag]\n\t" "vmul.f32 s5,s2,%[imag]\n\t"
        "vadd.f32 s12,s8,s0\n\t" "vadd.f32 s13,s9,s1\n\t"
        "vadd.f32 s14,s10,s4\n\t" "vadd.f32 s15,s11,s5\n\t"
        "vsub.f32 s16,s8,s0\n\t" "vsub.f32 s17,s9,s1\n\t"
        "vsub.f32 s18,s10,s4\n\t" "vsub.f32 s19,s11,s5\n\t"
        "vstmia %[tmp], {s18-s19}\n\t"
        "sub %[tmp],%[tmp],%[half]\n\t"
        "vstmia %[tmp], {s16-s17}\n\t"
        "sub %[tmp],%[tmp],%[half]\n\t"
        "vstmia %[tmp], {s14-s15}\n\t"
        "vstmia %[p], {s12-s13}\n\t"
        "add %[p],%[p],%[half],lsl #2\n\t"
        "cmp %[p],%[end]\n\t" "blo 1b"
        : [p] "+&r"(base), [tmp] "=&r"(tmp)
        : [end] "r"(S.work+N), [half] "r"(half), [imag] "t"(imag)
        : "cc", "memory", "s0","s1","s2","s3","s4","s5","s6","s7","s8","s9","s10","s11",
          "s12","s13","s14","s15","s16","s17","s18","s19");
}
#endif
/* Columns remain disjoint across calls. First pair uses complex-value
 * indices instead, always aligned to groups of four values. */
static __attribute__((noinline)) void pairPart(unsigned s,int inverse,unsigned begin,unsigned end)
{
#if AMPERO_NR_ARM_FFT
    if(s==1){
        const float imag=S.twiddle[N/4].im;
        fft_first(S.work+begin,inverse?-imag:imag,S.work+end);
        return;
    }
#endif
    const unsigned length=1u<<s,half=length/2,step=N/length;
#if AMPERO_NR_ARM_FFT
    if (!begin) {
        const float imag=S.twiddle[N/4].im;
        fft_dc(S.work,half*sizeof(Complex),inverse?-imag:imag);
        begin=1;
    }
#else
    if(s==1) {
        const Complex w=S.twiddle[0],tw=S.twiddle[N/4];
        const Complex wb={tw.re,inverse?-tw.im:tw.im};
        for(unsigned k=begin;k<end;k+=4) {
            Complex *p=S.work+k;
            Complex b=rot(p[1],w),d=rot(p[3],w);
            Complex x=add(p[0],b),y=sub(p[0],b),z=rot(add(p[2],d),w),u=rot(sub(p[2],d),wb);
            p[0]=add(x,z);p[1]=add(y,u);p[2]=sub(x,z);p[3]=sub(y,u);
        }
        return;
    }
#endif
    for(unsigned j=begin;j<end;j++){
        Complex w=S.twiddle[j*step],wa=S.twiddle[j*step/2],wb=S.twiddle[(j+half)*step/2];
        if(inverse){w.im=-w.im;wa.im=-wa.im;wb.im=-wb.im;}
#if AMPERO_NR_ARM_FFT
        fft_pairs(S.work+j,half*sizeof(Complex),w,wa,wb);
#else
        for(unsigned base=j;base<N;base+=2*length){
            Complex *p=S.work+base;
            Complex a=p[0],b=rot(p[half],w),c=p[length],d=rot(p[length+half],w);
            Complex x=add(a,b),y=sub(a,b),z=rot(add(c,d),wa),u=rot(sub(c,d),wb);
            p[0]=add(x,z);p[half]=add(y,u);p[length]=sub(x,z);p[length+half]=sub(y,u);
        }
#endif
    }
}

static void pair(unsigned s,int inverse,unsigned phase)
{
    const unsigned end=s==1?N:1u<<(s-1);
    const unsigned split=3u*end/4u;
    pairPart(s,inverse,phase==2?split:0,phase==1?split:end);
}
/* A ten-bit reversal fixes the 32 palindromes; every other index belongs
 * to one of 496 disjoint swaps. Reuse the former lookup storage to stream
 * these pairs on inverse transforms; capture needs only one ARM RBIT. */
_Static_assert(N==1024,"10-bit FFT reversal");
static inline unsigned reverse10(unsigned i)
{
#if defined(__ARM_ARCH_7EM__) && defined(__clang__)
    return __builtin_bitreverse32(i)>>22;
#elif defined(__ARM_ARCH_7EM__) && defined(__thumb2__) && defined(__GNUC__)
    unsigned reversed;
    __asm__("rbit %0,%1" : "=r"(reversed) : "r"(i));
    return reversed>>22;
#else
    unsigned r=0;
    for(unsigned j=0;j<10;++j){r=(r<<1)|(i&1);i>>=1;}
    return r;
#endif
}
static __attribute__((noinline)) void fillWindow(unsigned cursor,unsigned first,unsigned last)
{
    unsigned at=(cursor+RING-N+first)%RING;
    while(first<last) {
      const unsigned span=last-first<RING-at?last-first:RING-at;
      const Complex *input=S.input+at;
      const unsigned end=first+span;
      for(;first<end;++first,++input) {
        const float w=S.window[first]/N;
        S.work[reverse10(first)]=(Complex){input->re*w,input->im*w};
      }
      at=0;
    }
}
static void capture() {
#if BACKGROUND
    if(Bg.enabled && S.request) {
        S.request=0;
        S.learnFrames=0;
        Bg.index=0;
        Bg.stage=BG_RESET;
        Bg.preroll=0;
        Bg.age=0;
        Bg.relearn=(uint8_t)S.learned;
        /* capture below consumes the first count; exactly four old
         * hops must pass before producing the first training spectrum. */
        Bg.hops=5;
        Bg.consumed=Bg.spectrum;
        if(!Bg.relearn) {
            Bg.direct=1;
            /* First window begins at the exact latched arm edge. */
            Bg.next+=N;
        }
    }
#endif
#if BACKGROUND
    if(Bg.direct && (Bg.stage==BG_PREROLL || !Bg.stage) && !Bg.age) {
        Bg.preroll=Bg.next; /* aligned cancellation/completion anchor */
        Bg.age=1;
    }
#endif
    if(S.request) { S.request=0;
      S.learning=1;S.learnFrames=0;S.warmup=4;
      for(unsigned i=0;i<BINS;i++)S.bin[i].learnMean=0;
      for(unsigned b=0;b<BANDS;++b)S.biasSum[b]=S.biasMean[b]=0;
    }
    // Parameters and learn state belong to the entire frame, even if edited
    // between its bounded jobs. Skip windows containing pre-trigger audio.
#if BACKGROUND
    if(Bg.relearn && Bg.hops)--Bg.hops;
#endif
    S.frameLearning=S.learning && S.warmup==0;
    if(S.warmup)--S.warmup;
    if(S.frameLearning)++S.learnFrames;
    // A relearn keeps reducing with the previous profile: it accumulates
    // separately and replaces the profile only when complete. Learning reads
    // the input powers, so the applied gains cannot bias it.
    S.frameLearned=S.learned;
    // No spectrum is needed for a unity frame before profiling, including
    // the four warmup hops. The audio ring still captures every input sample.
    S.frameUnity=!S.frameLearned && !S.frameLearning;
    S.frameFloor=S.floor;S.frameSensitivity=S.sensitivity;
    S.frameNoiseScale=S.noiseScale;S.framePower=S.frameNoise=0;
    for(unsigned b=0;b<BANDS;++b)S.trackSum[b]=S.meanSum[b]=0;
    S.frameSmooth=S.params[SMOOTH]*.01f;S.frameAdapt=S.params[ADAPT]*.01f;S.frameTrans=S.params[TRANS]*.01f;
    S.outputStart=(S.clock+H)%RING;
    if(S.frameUnity)return;
    fillWindow(S.clock,0,N);
  }
#ifdef AMPERO_FLEX_OVERLAY
static unsigned profileDirty;
#endif
static inline float binPower(const Complex *low,const Complex *high)
{
    const Complex a=*low,z=*high;
    return .25f*(a.re*a.re+a.im*a.im+z.re*z.re+z.im*z.im);
}
static __attribute__((noinline)) void finishProfile(void)
{
    S.noiseScale=1;
    for(unsigned i=0;i<BANDS;i++)S.scale[i]=1;
    for(unsigned b=0;b<BANDS;++b)
        S.bias[b]=S.biasMean[b]>0?am_maxf(.5f,am_minf(1.5f,S.biasSum[b]/S.biasMean[b])):1.f;
    S.learned=1;
    S.learning=0;
#ifdef AMPERO_FLEX_OVERLAY
    profileDirty=1;
#endif
}
/* Ranges are processed in ascending bin order, carrying each band's
 * calibration sums across the split. Publish only after the last range. */
static void powers(unsigned first,unsigned last,const float *snapshot) {
    /* Bin zero is paired with itself; for all other bins the negative
     * frequency lies at N-k, including the single Nyquist bin. */
    const Complex *positive=S.work+first,*negative=S.work+(N-first);
    const float divisor=(float)S.learnFrames;
    if(!first){
        if(!snapshot)S.bin[0].power=binPower(S.work,S.work);
        const float p=snapshot?snapshot[0]:S.bin[0].power;
        if(S.frameLearning)S.bin[0].learnMean+=(p-S.bin[0].learnMean)/divisor;
        ++positive;--negative;
        first=1;
    }
    if(!S.frameLearning) {
        for(unsigned k=first;k<last;++k) S.bin[k].power=binPower(positive++,negative--);
        return;
    }
    const unsigned frames=S.learnFrames;
    // Until half a second has passed, update only the raw running mean.
    const unsigned calibrate=frames*H>=AMPERO_SAMPLE_RATE*.5f ? S.bandStart[FIRST] : BINS;
    unsigned k=first;
    for(;k<last && k<calibrate;++k){
        Bin *b=&S.bin[k];
        const float p=snapshot?snapshot[k]:(b->power=binPower(positive++,negative--));
        b->learnMean+=(p-b->learnMean)/divisor;
    }
    if(k<last){
        unsigned band=FIRST;
        while(S.bandStart[band+1]<=k)++band;
        for(;k<last && band<BANDS;++band){
            const unsigned end=last<S.bandStart[band+1]?last:S.bandStart[band+1];
            float biasSum=S.biasSum[band],biasMean=S.biasMean[band];
            for(;k<end;++k){
                Bin *b=&S.bin[k];
                const float p=snapshot?snapshot[k]:(b->power=binPower(positive++,negative--));
                b->learnMean+=(p-b->learnMean)/divisor;
                // Low bias of SPP varies with L/R correlation.
                const float m=am_maxf(b->learnMean,1.e-30f),spp=presence(p/m);
                biasSum+=spp*m+(1-spp)*p;
                biasMean+=m;
            }
            S.biasSum[band]=biasSum;
            S.biasMean[band]=biasMean;
        }
    }
    if(last==BINS && frames*H>=AMPERO_SAMPLE_RATE*3
#if BACKGROUND
        && !Bg.stage
#endif
       ) {
        for(unsigned i=0;i<BINS;i++)S.bin[i].mean=am_maxf(S.bin[i].learnMean,1.e-16f);
        finishProfile();
    }
}
static void gains(unsigned first,unsigned last) {
    if(!S.frameLearned) {
        for(unsigned k=first;k<last;++k) {
            Bin *b=&S.bin[k];
            b->target=1; b->cleanPower=0; b->local=b->power;
        }
        return;
    }
    unsigned band=0;while(S.bandStart[band+1]<=first)++band;
    // Per-frame factors keep the per-bin work to four divisions and a sqrt.
    const int adapt=S.frameAdapt>0;
    const float floor=S.frameFloor, frameNoiseScale=S.frameNoiseScale, sensitivity=S.frameSensitivity;
    const float factor=(adapt?frameNoiseScale:1.f)*sensitivity,invFloor=1/floor;
    const float transient=S.frameTrans*.78f;
    float framePower=S.framePower,frameNoise=S.frameNoise;
    float leftPower=S.bin[first?first-1:first].power;
    float leftMean=S.bin[first?first-1:first].mean;
    float centerPower=S.bin[first].power;
    float centerMean=S.bin[first].mean;
    for(unsigned k=first;k<last;++k) {
      Bin *b=&S.bin[k];
      if(k==S.bandStart[band+1])++band;
      const unsigned hi=(k+1<BINS?k+1:BINS-1);
      const float rightPower=S.bin[hi].power, rightMean=S.bin[hi].mean;
      const float scaledNoise=centerMean*factor,inverse=1/scaledNoise;
      const float ratio=centerPower*inverse;
      if(adapt){framePower+=centerPower;frameNoise+=centerMean;}
      if(adapt && band>=FIRST) {
        const float noise=centerMean*frameNoiseScale,spp=presence(ratio*sensitivity);
        S.trackSum[band]+=spp*noise+(1-spp)*centerPower;S.meanSum[band]+=centerMean;
      }
      const float gamma=denMax(1.e-6f,denMin(1.e6f,ratio));
      const float instant=denMax(0.f,gamma-1);
      const float localPower=.25f*leftPower+.5f*centerPower+.25f*rightPower;
      const float localNoise=(.25f*leftMean+.5f*centerMean+.25f*rightMean)*factor;
      leftPower=centerPower;centerPower=rightPower;
      leftMean=centerMean;centerMean=rightMean;
      const float probability=presence(localPower/localNoise);
      /* Both powers are nonnegative and localNoise is positive, so
       * a rising bin's numerator cannot exceed its denominator. */
      const float onset=localPower>b->local?
          (localPower-b->local)/(localPower+localNoise):0.f;
      const float alpha=.98f-transient*onset*probability;
      const float xi=denMax(.001f,alpha*b->cleanPower*inverse+(1-alpha)*instant);
      const float w=xi/(1+xi);
      const float lsa=denMax(floor,denMin(1.f,w*lsaCorrection(w*gamma)));
      // OM-LSA's geometric presence mixture, floor^(1-P) * lsa^P. The former
      // arithmetic mixture doubled the gain of a P=0.05 noise bin at a 36 dB
      // REDUCT, which left warbling residue instead of a lower floor.
      b->target=floor*fastExp2(probability*fastLog2(lsa*invFloor));
      // Presence history: builds over ~0.1 s of steady presence, fades in
      // ~50 ms once presence is gone. It slows the release in apply().
      b->local=localPower;b->history+=(probability>b->history?.05f:.1f)*(probability-b->history);
    }
    if(adapt){S.framePower=framePower;S.frameNoise=frameNoise;}
  }
static void track() {
    if(!S.frameLearned || S.frameAdapt<=0)return;
    // Each wide band follows its noise estimate in about 0.25 s at ADAPT 100 %.
    const float rate=S.frameAdapt*.02f;
    for(unsigned b=FIRST;b<BANDS;++b) {
      const float estimate=S.trackSum[b]/denMax(1.e-30f,S.meanSum[b]*S.bias[b]);
      S.scale[b]=denMax(.25f,denMin(8.f,S.scale[b]+rate*(estimate-S.scale[b])));
    }
    // One profile scale from the third-lowest band above 2 kHz: a rig's noise
    // moves as a whole, while music rarely fills every band at once. Drops are
    // followed at once.
    float low[3]={8,8,8};
    for(unsigned b=FIRST;b<BANDS;++b) {
      float v=S.scale[b];
      for(unsigned j=0;j<3;j++)if(v<low[j]){float t=low[j];low[j]=v;v=t;}
    }
    // Rises (about 0.5 s at ADAPT 100 %) are taken only while the whole frame
    // is within +12 dB of the current noise estimate: a loud held chord is
    // far above it, while a noise step up to the +9 dB limit is not.
    const int quiet=S.framePower<16*S.noiseScale*S.frameNoise;
    S.noiseScale=low[2]<S.noiseScale?low[2]:(quiet?S.noiseScale+S.frameAdapt*.01f*(low[2]-S.noiseScale):S.noiseScale);
  }
/* DC and Nyquist are their own conjugates; the regular loop only
 * handles other bins, where both neighbors and both work indices exist. */
static __attribute__((noinline)) void applySingle(unsigned k,unsigned lo,unsigned hi,
                                                  float smoothing,float holdCoeff,float release)
{
    Bin *b=&S.bin[k];
    float neighbor=.25f*S.bin[lo].target+.5f*b->target+.25f*S.bin[hi].target;
    // Smooth valleys but don't reduce narrow musical peaks below their own
    // estimate. The DD estimator handles isolated random noise peaks.
    float target=b->target+smoothing*denMax(0.f,neighbor-b->target);
    // A partial that has been present for a while releases slowly, so a
    // decaying note keeps its tail; a brief noise blip still closes fast.
    const float hold=holdCoeff*b->history;
    float speed=target>b->gain?.65f:release*(1-hold);
    b->gain+=speed*(target-b->gain);
    b->cleanPower=b->gain*b->gain*b->power;
    S.work[k].re*=b->gain;
    S.work[k].im*=b->gain;
}
static void apply(unsigned first,unsigned last) {
    if(!S.frameLearned || S.frameFloor==1.f) {
        /* Gain is exactly unity for this whole frame. Capture sanitizes the
         * input, so this FFT is finite and its bins need no multiplication. */
        for(unsigned k=first;k<last;++k) {
            S.bin[k].gain=1.f;
            S.bin[k].cleanPower=S.bin[k].power;
        }
        return;
    }
    const float smoothing=S.frameSmooth;
    const float holdCoeff=denMin(.95f,1.6f*smoothing);
    const float release=.5f-.45f*smoothing;
    if(first==0u) {
        applySingle(0u,0u,1u,smoothing,holdCoeff,release);
        first=1;
    }
    const unsigned lastInterior=last<N/2?last:N/2;
    for(unsigned k=first;k<lastInterior;++k) {
      Bin *b=&S.bin[k];
      float neighbor=.25f*b[-1].target+.5f*b->target+.25f*b[1].target;
      // Smooth valleys but don't reduce narrow musical peaks below their own
      // estimate. The DD estimator handles isolated random noise peaks.
      float target=b->target+smoothing*denMax(0.f,neighbor-b->target);
      // A partial that has been present for a while releases slowly, so a
      // decaying note keeps its tail; a brief noise blip still closes fast.
      const float hold=holdCoeff*b->history;
      float speed=target>b->gain?.65f:release*(1-hold);
      b->gain+=speed*(target-b->gain);
      b->cleanPower=b->gain*b->gain*b->power;
      S.work[k].re*=b->gain;S.work[k].im*=b->gain;
      S.work[N-k].re*=b->gain;S.work[N-k].im*=b->gain;
    }
    if(last==BINS)applySingle(N/2,N/2-1,N/2,smoothing,holdCoeff,release);
  }
static void overlap(unsigned first,unsigned last) {
    for(unsigned i=first;i<last;++i) {
      // Forward includes 1/N; inverse is unscaled. Four Hann^2 windows sum 1.5.
      float w=S.window[i]*(2.f/3.f);unsigned at=(S.outputStart+i)%RING;
      S.ola[at].re+=S.work[i].re*w;S.ola[at].im+=S.work[i].im*w;
    }
  }
/* Render unity-gain frames directly with the two original Hann windows.
 * This covers idle, warmup, and initial Learn. Each contiguous span stops
 * before either ring wraps. The fully retained source is <=N+240 samples
 * old; output order and latency are unchanged. */
static __attribute__((noinline)) void overlapUnity(unsigned first,unsigned last)
{
    const unsigned inStart=(S.outputStart+RING-H-N)%RING;
    unsigned at=(S.outputStart+first)%RING, p=(inStart+first)%RING;
    do {
      unsigned run=RING-at;
      if(run>RING-p)run=RING-p;
      if(run>last-first)run=last-first;
      const Complex *in=S.input+p;
      Complex *out=S.ola+at;
      const unsigned end=first+run;
      for(;first<end;++first){
        const float w=S.window[first],v=w*(2.f/3.f);
        const float a=in->re*w,b=in->im*w;
        out->re+=a*v;out->im+=b*v;++in;++out;
      }
      at=(at+run)%RING;p=(p+run)%RING;
    }while(first<last);
}
/* No prior profile: the first Learn estimates the same spectrum, but the
 * audio gain is unity. Spread the forward FFT and calibration across more
 * DMA callbacks; use the same overlap-add timing without a reverse FFT.
 * The intermediate estimator history isn't consumed without a profile.
 * Initialize it from the final measured spectrum at the learned handoff. */
static void finishUnityBins(unsigned first,unsigned last)
{
    for(unsigned k=first;k<last;++k) {
        Bin *b=&S.bin[k];
        const float power=b->power;
        b->cleanPower=power;
        b->local=power;
        b->target=b->gain=1.f;
    }
}
static __attribute__((noinline)) void firstLearnJob(void)
{
    switch(S.job++){
      case 1:pair(1,0,0);break;
      case 3:pair(3,0,0);break;
      case 4:pair(5,0,0);break;
      case 5:pair(7,0,0);break;
      case 7:pair(9,0,1);break;
      case 9:pair(9,0,2);powers(0,256,NULL);break;
      case 10:powers(256,BINS,NULL);break;
      case 11:if(S.learned)finishUnityBins(0,BINS);break;
      case 14:overlapUnity(0,N/2);break;
      case 15:overlapUnity(N/2,N);break;
    }
}
static __attribute__((noinline)) void runSpectralJob(void)
{
    switch(S.job++) {
      case 0:capture();break;
      // Keep the 16-sample job interval and 1280-sample latency. Finishing
      // the final gain range leaves the spectrum ready for reversal and
      // the first inverse pair in job 11. Split OLA between jobs 14 and 15;
      // the first output sample follows job 15, so neither part is late.
      case 1:pair(1,0,0);pair(3,0,0);break;
      case 2:pair(5,0,0);pair(7,0,0);break;
      case 3:
        pair(9,0,0);
        powers(0,S.frameLearning?128:BINS,NULL);
#if BACKGROUND
        if(Bg.relearn && !Bg.hops)++Bg.spectrum;
#endif
        break;
      case 4:if(S.frameLearning)powers(128,BINS,NULL);gains(0,86);break;
      case 5:gains(86,172);break;
      case 6:gains(172,258);break;
      case 7:gains(258,344);break;
      case 8:gains(344,430);break;
      case 9:gains(430,BINS);track();break;
      case 10:apply(0,256);break;
      case 11:apply(256,BINS);
        for(unsigned j=0;j<N-32;j+=2){
            const unsigned i=S.reverse[j],r=S.reverse[j+1];
            const Complex t=S.work[i]; S.work[i]=S.work[r];S.work[r]=t;
        }
        pair(1,1,0);break;
      case 12:pair(3,1,0);pair(5,1,0);break;
      case 13:pair(7,1,0);pair(9,1,0);break;
      case 14:overlap(0,N/2);break;
      case 15:overlap(N/2,N);break;
    }
  }

/* Isolate the spectral worker so the cheap per-frame path adds no live
 * registers to the learned filters/FFT. Both share the same job clock. */
static inline void runJob(void)
{
    if(!S.job){runSpectralJob();return;}
    if(!S.frameUnity){
        if(S.frameLearned)runSpectralJob();
        else firstLearnJob();
        return;
    }
    switch(S.job++){
      case 14:
#if BACKGROUND
        if(!Bg.direct || Bg.age)
#endif
        overlapUnity(0,N/2);
        break;
      case 15:
#if BACKGROUND
        if(!Bg.direct || Bg.age)
#endif
        overlapUnity(N/2,N);
        break;
      default:break;
    }
}

static const uint16_t maxv[COUNT]={36,24,100,100,100,1,1,100,36};
static void configure(volatile uint16_t*k)
{
    unsigned old=S.params[LEARN];
    for(unsigned j=0;j<COUNT;j++){
        unsigned v=k[j]>maxv[j]?maxv[j]:k[j];
        if(v==S.params[j])continue;
        S.params[j]=v;
        if(j==REDUCT)S.floor=am_db_to_gain(-(float)v);
        if(j==SENS)S.sensitivity=am_db_to_gain(2.f*((int)v-12));
        if(j==LEVEL)S.levelTarget=am_db_to_gain((int)v-24);
    }
    if(!old&&S.params[LEARN])S.request=1;
}
/* Initialization-only sine on [-pi,pi]; use the 11th-order Taylor
 * polynomial instead of the generic SDK approximation for FFT unity. */
static float fft_sine(float a)
{
    if(a>AM_PI*.5f)a=AM_PI-a;
    else if(a< -AM_PI*.5f)a=-AM_PI-a;
    float x=a*a;
    return a*(1+x*(-1.f/6+x*(1.f/120+x*(-1.f/5040+x*(1.f/362880-x/39916800)))));
}
#if BACKGROUND && defined(__clang__)
__attribute__((minsize))
#endif
static void init(uint16_t*k,uint16_t*t)
{
    (void)t;memset(&S,0,sizeof S);S.job=16;
#if BACKGROUND
    memset(&Bg,0,sizeof Bg);
#endif
    unsigned swaps=0;
    for(unsigned i=0;i<N;i++){
        const unsigned r=reverse10(i);
        if(i<r){S.reverse[swaps++]=i; S.reverse[swaps++]=r;}
        float s=fft_sine(AM_PI*i/N);S.window[i]=s*s;
    }
    for(unsigned i=0;i<N/2;i++){
        float a=-AM_TWO_PI*i/N;
        /* Cosine computed from half-angle to retain more accuracy near DC. */
        float h=fft_sine(a*.5f);S.twiddle[i]=(Complex){1-2*h*h,fft_sine(a)};
    }
    for(unsigned i=1;i<=256;i++){float x=i/16.f;S.lsaTable[i]=am_sqrtf(x)*am_expf(.5f*exp_integral(x));}
    S.lsaTable[0]=.749306001f;
    for(unsigned i=0;i<=256;i++)S.sppTable[i]=1/(1+32.6227766f*am_expf(-.96934657f*i*.125f));
    for(unsigned i=1;i<BANDS;i++){
        unsigned a=S.bandStart[i-1]+4,b=(unsigned)(S.bandStart[i-1]*1.3f+.5f);
        S.bandStart[i]=a>b?a:b;
    }
    S.bandStart[BANDS]=BINS;
    for(unsigned i=0;i<BANDS;i++)S.bias[i]=S.scale[i]=1;
    for(unsigned i=0;i<BINS;i++)S.bin[i].target=S.bin[i].gain=1;
    S.noiseScale=1;
    memset(S.params,255,sizeof S.params);
    /* Recalled LEARN=1 is not an action: arm only on a live rising edge. */
    S.params[LEARN]=k[LEARN]!=0;
    configure(k);
    S.mix=.01f*S.params[MIX];S.active=1;S.listen=S.params[LISTEN]!=0;S.level=S.levelTarget;
}
static float approach(float x,float target)
{
    const float step=100.f/AMPERO_SAMPLE_RATE;
    return x+am_clampf(target-x,-step,step);
}
static void process(float*d,uint16_t n,volatile uint16_t*k,uint8_t*bp,uint8_t*on,uint16_t*t,uint16_t*e)
{
    (void)bp;(void)t;(void)e;configure(k);
    /* No control changes occur inside the firmware audio callback. Keeping
     * the four slew recurrences in registers doesn't change their rounding. */
    const float mixTarget=S.params[MIX]*.01f,activeTarget=*on?1.f:0.f;
    const float listenTarget=S.params[LISTEN]?1.f:0.f,levelTarget=*on?S.levelTarget:1.f;
    float mix=S.mix,active=S.active,listen=S.listen,level=S.level;
    /* The targets are constant throughout a callback. If all four slew
     * values are already at their targets on entry, the recurrence would
     * leave them there; skips are not used while any control is moving. */
    const int settled=mix==mixTarget && active==activeTarget &&
                      listen==listenTarget && level==levelTarget;
    for(unsigned j=0;j+1<n;j+=2){
        if(!settled) {
            mix=approach(mix,mixTarget);active=approach(active,activeTarget);
            listen=approach(listen,listenTarget);level=approach(level,levelTarget);
        }
        const float wetMix=active*mix;
        const unsigned read=(S.clock+RING-LATENCY)%RING;
        const Complex dry=S.input[read];
#if BACKGROUND
        const Complex wet=Bg.direct?dry:S.ola[S.clock];
#else
        const Complex wet=S.ola[S.clock];
#endif
        const float xl=d[j],xr=d[j+1];
        S.input[S.clock]=(Complex){
            __builtin_isfinite(xl)?am_clampf(xl,-8,8):0,
            __builtin_isfinite(xr)?am_clampf(xr,-8,8):0
        };
        S.ola[S.clock]=(Complex){0,0};
        const float ml=wet.re+listen*(dry.re-2*wet.re);
        const float mr=wet.im+listen*(dry.im-2*wet.im);
        d[j]=(dry.re+wetMix*(ml-dry.re))*level;
        d[j+1]=(dry.im+wetMix*(mr-dry.im))*level;
        S.clock=(S.clock+1)%RING;
        if(S.clock%H==0) {
            S.job=0;
#if BACKGROUND
            if(Bg.enabled && !S.learned && (S.request || (Bg.direct && !Bg.age &&
               (Bg.stage==BG_PREROLL || !Bg.stage))))
                Bg.next=Bg.head+j/2u+1u;
            if(Bg.direct && Bg.age && Bg.head+j/2u+1u-Bg.preroll>=N+H) {
                Bg.direct=0;
                Bg.age=0;
            }
#endif
        }
        if(S.clock%QUANTUM==0 && S.job<16)runJob();
    }
    S.mix=mix;S.active=active;S.listen=listen;S.level=level;
#if BACKGROUND
    Bg.head+=n/2u;
#endif
}
#if BACKGROUND
/* Run one bounded quantum on the same PendSV owner as process/init; the
 * real-time audio path continues unity OLA and input capture independently. */
static __attribute__((noinline,minsize)) unsigned backgroundStep(void)
{
    unsigned i=Bg.index,end;
    switch(Bg.stage) {
    case BG_RESET:
        end=i+128u<BINS?i+128u:BINS;
        for(;i<end;++i)S.bin[i].learnMean=0;
        if(end==BINS) {
            for(unsigned b=0;b<BANDS;++b)S.biasSum[b]=S.biasMean[b]=0;
            Bg.stage=Bg.relearn?BG_RE_WAIT:BG_CAPTURE;
            end=0;
        }
        break;
    case BG_CAPTURE:
        if(!i) {
            const uint32_t age=Bg.head-Bg.next;
            if(age>UINT32_MAX/2u)return NR_DEN_BG_WAIT;
            /* Pick the oldest retained, complete hop in constant time. */
            if(age>RING-N)Bg.next+=(age-(RING-N)+H-1u)&~(H-1u);
            Bg.origin=Bg.next;
        } else if(Bg.head-Bg.origin>RING-N) {
            /* No FFT or profile state yet. Discard this overwritten window. */
            Bg.index=0;
            return NR_DEN_BG_MORE;
        }
        end=i+256u;
        fillWindow(Bg.origin,i,end);
        if(end==N){ Bg.next+=H; Bg.fft=1; Bg.stage=BG_FFT; end=0; }
        break;
    case BG_FFT: {
        const unsigned fft=Bg.fft;
        const unsigned limit=fft==1?N:1u<<(fft-1u);
        const unsigned stride=fft==1?256u:(1u<<(fft-3u));
        end=i+stride;
        pairPart(fft,0,i,end);
        if(end==limit) {
            if(fft==9) { Bg.stage=BG_POWER; ++S.learnFrames; }
            else Bg.fft=fft+2u;
            end=0;
        }
        break;
    }
    case BG_POWER:
        end=i+64u<BINS?i+64u:BINS;
        S.frameLearning=1;
        powers(i,end,NULL);
        S.frameLearning=0;
        if(end==BINS) {
            Bg.stage=S.learnFrames*H>=AMPERO_SAMPLE_RATE*3?BG_HANDOFF:BG_CAPTURE;
            end=0;
        }
        break;
    case BG_HANDOFF:
        end=i+64u<BINS?i+64u:BINS;
        finishUnityBins(i,end);
        for(unsigned j=i;j<end;++j)S.bin[j].mean=am_maxf(S.bin[j].learnMean,1.e-16f);
        if(end==BINS) {
            Bg.stage=BG_PREROLL;
            end=0;
        }
        break;
    case BG_RE_WAIT:
        if(Bg.spectrum==Bg.consumed)return NR_DEN_BG_WAIT;
        Bg.consumed=Bg.spectrum;
        i=0;
        Bg.stage=BG_RE_SNAPSHOT;
        /* Fall through: a new complete spectrum exists. */
    case BG_RE_SNAPSHOT:
        if(Bg.spectrum!=Bg.consumed) {
            /* Retire the partial copy. No mean/bias was advanced. */
            Bg.stage=BG_RE_WAIT;
            end=0;
            break;
        }
        end=i+129u<BINS?i+129u:BINS;
        for(;i<end;++i)S.relearnPower[i]=S.bin[i].power;
        if(end==BINS){++S.learnFrames;Bg.stage=BG_RE_POWER;end=0;}
        break;
    case BG_RE_POWER:
        end=i+86u<BINS?i+86u:BINS;
        S.frameLearning=1;
        powers(i,end,S.relearnPower);
        S.frameLearning=0;
        if(end==BINS) {
            Bg.stage=S.learnFrames*H>=AMPERO_SAMPLE_RATE*3?BG_RE_COMMIT:BG_RE_WAIT;
            end=0;
        }
        break;
    case BG_RE_COMMIT:
        /* At most four blocks apart. All previous frame jobs finished and
         * next frame has captured but not run any spectral gain operation.
         * Single PendSV owner: no mixed profile can get into gains(). */
        if(S.job==0 || S.job>4)return NR_DEN_BG_WAIT;
        for(unsigned j=0;j<BINS;++j)S.bin[j].mean=am_maxf(S.bin[j].learnMean,1.e-16f);
        finishProfile();
        S.frameNoiseScale=S.noiseScale;
        Bg.stage=0;
        Bg.relearn=0;
        return NR_DEN_BG_FINISHED;
    case BG_PREROLL:
        if(Bg.direct)return NR_DEN_BG_WAIT;
        Bg.stage=0;
        finishProfile();
        return NR_DEN_BG_FINISHED;
    default:return NR_DEN_BG_WAIT;
    }
    Bg.index=(uint16_t)end;
    return NR_DEN_BG_MORE;
}
#endif
#ifdef AMPERO_FLEX_OVERLAY
#if BACKGROUND && defined(__clang__)
__attribute__((minsize))
#endif
static unsigned profile(float *data, unsigned restore)
{
    if (!data) {
#if BACKGROUND
        if(restore==NR_DEN_BG_ENABLE) { Bg.enabled=1; return NR_DEN_BG_SUPPORTED; }
        if(restore==NR_DEN_BG_ARMABLE)
            return !Bg.enabled?NR_DEN_BG_WAIT:(S.learned?NR_DEN_BG_RELEARN:NR_DEN_BG_SUPPORTED);
        if(restore==NR_DEN_BG_STEP)return S.request?NR_DEN_BG_MORE:backgroundStep();
        if(restore==NR_DEN_BG_CANCEL) {
            Bg.stage=0; Bg.index=0; Bg.relearn=0; S.request=0; S.learnFrames=0;
            return NR_DEN_BG_WAIT;
        }
#endif
        profileDirty=0; return NR_PROFILE_DENOISE;
    }
    if (restore) {
        if (!NrProfileValid(NR_PROFILE_DENOISE,data)) return 0;
#if BACKGROUND
        Bg.stage=0; Bg.direct=0; Bg.age=0; Bg.relearn=0;
#endif
        for (unsigned i=0;i<BINS;++i) S.bin[i].mean=data[i];
        memcpy(S.bias,data+BINS,sizeof S.bias);
        S.learned=1;
    } else {
        if (!profileDirty) return 0;
        for (unsigned i=0;i<BINS;++i) data[i]=S.bin[i].mean;
        memcpy(data+BINS,S.bias,sizeof S.bias);
        profileDirty=0;
    }
    return NR_PROFILE_DENOISE;
}
_Static_assert((int)BINS==NR_DENOISE_BINS && (int)BANDS==NR_DENOISE_BANDS,"profile schema");
#endif
AMPERO_PROFILE_EFFECT(init,process,profile);
