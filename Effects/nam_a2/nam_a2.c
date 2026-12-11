/* Fixed-shape scalar NAM A2-Lite. Based on the WaveNet layout in the MIT
 * NeuralAmpModelerCore reference; see README.md and NOTICE. */
#include "nam_a2.h"
#include <math.h>
#include <string.h>

/* One schedule drives both packing and inference. */
#define FIRST_STACK(L) L(6,1) L(6,3) L(6,7) L(6,17) L(6,41) L(6,101) L(6,239)
#define LAYERS(L) FIRST_STACK(L) FIRST_STACK(L) L(15,1) L(15,13) FIRST_STACK(L)
#define KERNEL(k,d) k,
#define DILATION(k,d) d,
#define LENGTH(k,d) ((k)-1)*(d)+1,
static const uint8_t kernel[] = { LAYERS(KERNEL) };
static const uint8_t dilation[] = { LAYERS(DILATION) };
static const uint16_t history_len[] = { LAYERS(LENGTH) };
_Static_assert(sizeof history_len / sizeof *history_len == NAM_A2_LAYERS, "layer history sizes");
#if defined(AMPERO_NAM_BATCH) && defined(AMPERO_NAM_FAST_DATA)
#define FAST_FLOATS(k,d) + ((d) <= NAM_FAST_MAX_DILATION ? 3*((k-1)*(d)+1)+NAM_LAYER_EXTRA : 0)
_Static_assert(NAM_FAST_HISTORY == (0 LAYERS(FAST_FLOATS)), "short NAM history capacity");
#undef FAST_FLOATS
/* One active NAM in the firmware; accessed only from synchronous DSP work.
 * Long-delay rings stay instance-local. */
static float fast_history[NAM_FAST_HISTORY] __attribute__((aligned(32)));
/* Final FIR history is likewise shared by the single active NAM. */
static float fast_head[3][32] __attribute__((aligned(32)));
#endif
#undef LENGTH
#undef DILATION
#undef KERNEL
#undef LAYERS
#undef FIRST_STACK

static int init(NamA2Lite *state, const float *weights, size_t count, int packed)
{
    if (!state || !weights || count != NAM_A2_WEIGHTS) return 0;
    for (size_t i=0; i<count; ++i) if (!isfinite(weights[i])) return 0;
    memset(state, 0, sizeof *state);
#if defined(AMPERO_NAM_BATCH) && defined(AMPERO_NAM_FAST_DATA)
    memset(fast_history, 0, sizeof fast_history);
    memset(fast_head, 0, sizeof fast_head);
#endif
#ifdef AMPERO_FLEX_NAM
    if (!packed) return 0;
    state->weights=weights;
#else
    if (packed) {
        state->weights=weights;
        return 1;
    }
    float *dst=state->packed;
    memcpy(dst,weights,NAM_A2_WEIGHTS*sizeof *weights);
    unsigned off=3;
    for (unsigned l=0;l<NAM_A2_LAYERS;++l) {
        unsigned k=kernel[l];
        for(unsigned j=0;j<k;++j)
            for(unsigned o=0;o<3;++o)
                for(unsigned i=0;i<3;++i)
                    dst[off+j*9+o*3+i]=weights[off+(o*3+i)*k+j];
        off+=9*k+18;
    }
    state->weights=dst;
#endif
    return 1;
}

int nam_a2_init(NamA2Lite *state, const float *weights, size_t count)
{
    return init(state, weights, count, 0);
}

int nam_a2_init_packed(NamA2Lite *state, const float *weights, size_t count)
{
    return init(state, weights, count, 1);
}

#ifndef AMPERO_NAM_BATCH
/* Three parallel FMA dependency chains, preserving the accumulation order
 * within each output. Two taps per branch amortize loop control. */
#define ACCUMULATE_TAP() do { \
    const float *sample=h+3*t; \
    const float x0=sample[0], x1=sample[1], x2=sample[2]; \
    a[0]+=q[0]*x0; a[1]+=q[3]*x0; a[2]+=q[6]*x0; \
    a[0]+=q[1]*x1; a[1]+=q[4]*x1; a[2]+=q[7]*x1; \
    a[0]+=q[2]*x2; a[1]+=q[5]*x2; a[2]+=q[8]*x2; \
    t+=d; if(t>=len) t-=len; \
    q+=9; \
} while (0)

void nam_a2_process(NamA2Lite *s, const float *in, float *out, size_t frames)
{
    if (!s || !s->weights || !in || !out) return;
    for (size_t f=0; f<frames; ++f) {
        const float *w=s->weights;
        float x=isfinite(in[f]) ? in[f] : 0.f;
        float v[3]={x*w[0],x*w[1],x*w[2]}, sum[3]={0};
        float *h=s->history;
        w+=3;
        for (unsigned l=0;l<NAM_A2_LAYERS;++l) {
            unsigned k=kernel[l],d=dilation[l],len=history_len[l],p=s->pos[l];
            const float *bias=w+9*k, *mix=bias+3, *one=mix+3, *res=one+9;
            float a[3]={bias[0],bias[1],bias[2]};
            for (unsigned c=0;c<3;++c) h[3*p+c]=v[c];
            unsigned t=(p+1==len)?0:p+1;
            s->pos[l]=t;
            const float *q=w;
            /* 21 of 23 layers have six taps. Unroll those without changing
             * the sequence of additions or the history layout. */
            if (k == 6) {
                ACCUMULATE_TAP(); ACCUMULATE_TAP(); ACCUMULATE_TAP();
                ACCUMULATE_TAP(); ACCUMULATE_TAP(); ACCUMULATE_TAP();
            } else {
                for (unsigned pairs=7; pairs; --pairs) {
                    ACCUMULATE_TAP(); ACCUMULATE_TAP();
                }
                ACCUMULATE_TAP();
            }
            for(unsigned o=0;o<3;++o) {
                a[o]+=mix[o]*x;
                if(a[o]<0.f) a[o]*=0.01f;
                sum[o]+=a[o];
            }
            for(unsigned o=0;o<3;++o) {
                float r=res[o];
                for(unsigned i=0;i<3;++i) r+=one[3*o+i]*a[i];
                v[o]+=r;
            }
            w=res+3; h+=3*len;
        }
        unsigned p=s->head_pos;
        for(unsigned i=0;i<3;++i) h[3*p+i]=sum[i];
        s->head_pos=(p+1)%16;
        float y=w[48];
        for(unsigned i=0;i<3;++i)
            for(unsigned k=0;k<16;++k) y+=w[16*i+k]*h[3*((p+1+k)%16)+i];
        y*=w[49];
        out[f]=isfinite(y)?y:0.f;
    }
}

#else
/* Process blocks layer by layer, like luchlorine. Keep the original tap
 * and channel order. For the first pair, seed from the bias directly
 * instead of filling and then rereading the entire convolution buffer. */
static inline void pair(float *restrict z, const float *x, const float *y,
                        const float *w, unsigned n, const float *bias)
{
#if defined(__ARM_ARCH_7EM__) && defined(__thumb2__) && defined(__ARM_FEATURE_FMA) && defined(__ARM_FP) && (__ARM_FP & 4) && defined(__GNUC__) && !defined(AMPERO_NAM_PORTABLE_PAIR)
    /* M7 scalar FPv5: both tap matrices stay in s0..s17. Load/store each
     * three-channel frame as one group. Within each channel the VFMA order
     * is identical to the portable pair; there is no coefficient repacking.
     * x, y, z and w are float-aligned (VLDM/VSTM require word alignment).
     * Single aligned load seeds each accumulator trio. In the primary
     * firmware weights/bias are read from the fast active-model buffer.
     * A possible odd frame is handled first, then two frames per branch;
     * the per-frame order is unchanged.
     */
#define NAM_PAIR_ONE(seed) \
    "vldmia %[x]!, {s18-s20}\n\t" \
    "vldmia %[y]!, {s21-s23}\n\t" \
    seed \
    "vfma.f32 s24,s0,s18\n\t"   "vfma.f32 s25,s3,s18\n\t"   "vfma.f32 s26,s6,s18\n\t" \
    "vfma.f32 s24,s1,s19\n\t"   "vfma.f32 s25,s4,s19\n\t"   "vfma.f32 s26,s7,s19\n\t" \
    "vfma.f32 s24,s2,s20\n\t"   "vfma.f32 s25,s5,s20\n\t"   "vfma.f32 s26,s8,s20\n\t" \
    "vfma.f32 s24,s9,s21\n\t"   "vfma.f32 s25,s12,s21\n\t"  "vfma.f32 s26,s15,s21\n\t" \
    "vfma.f32 s24,s10,s22\n\t"  "vfma.f32 s25,s13,s22\n\t"  "vfma.f32 s26,s16,s22\n\t" \
    "vfma.f32 s24,s11,s23\n\t"  "vfma.f32 s25,s14,s23\n\t"  "vfma.f32 s26,s17,s23\n\t" \
    "vstmia %[z]!, {s24-s26}\n\t"
#define NAM_PAIR_ASM(seed) \
    "lsrs %[n],%[n],#1\n\t" \
    "bcc 1f\n\t" \
    NAM_PAIR_ONE(seed) \
    "cmp %[n],#0\n\t" "beq 2f\n\t" \
    "1:\n\t" \
    NAM_PAIR_ONE(seed) \
    NAM_PAIR_ONE(seed) \
    "subs %[n],%[n],#1\n\t" "bne 1b\n\t" \
    "2:\n\t"
/* Fixed full-size batches amortize control four frames at a time.
 * Mixed/partial/tick calls retain the original odd-frame-safe path. */
#ifdef AMPERO_NAM_FAST_DATA
#define NAM_PAIR_FULL(seed) \
    "movs %[n],#4\n\t" \
    "1:\n\t" \
    NAM_PAIR_ONE(seed) NAM_PAIR_ONE(seed) NAM_PAIR_ONE(seed) NAM_PAIR_ONE(seed) \
    "subs %[n],%[n],#1\n\t" "bne 1b\n\t"
#endif
#define NAM_PAIR_RW [x] "+&r"(x), [y] "+&r"(y), [z] "+&r"(z), [n] "+&r"(n)
#define NAM_PAIR_CLOBBER "cc","memory","s0","s1","s2","s3","s4","s5","s6","s7","s8","s9", \
    "s10","s11","s12","s13","s14","s15","s16","s17","s18","s19","s20","s21","s22","s23","s24","s25","s26"
#ifdef AMPERO_NAM_FAST_DATA
    _Static_assert(NAM_BATCH == 16, "full tap microkernel requires 16 frames");
    if (n == NAM_BATCH) {
        if (bias) {
            __asm__ volatile (
                "vldmia %[w], {s0-s17}\n\t"
                NAM_PAIR_FULL("vldmia %[bias], {s24-s26}\n\t")
                : NAM_PAIR_RW : [w] "r"(w), [bias] "r"(bias)
                : NAM_PAIR_CLOBBER);
        } else {
            __asm__ volatile (
                "vldmia %[w], {s0-s17}\n\t"
                NAM_PAIR_FULL("vldmia %[z], {s24-s26}\n\t")
                : NAM_PAIR_RW : [w] "r"(w) : NAM_PAIR_CLOBBER);
        }
        return;
    }
#endif
    if (!n) return;
    if (bias) {
        __asm__ volatile (
            "vldmia %[w], {s0-s17}\n\t"
            NAM_PAIR_ASM("vldmia %[bias], {s24-s26}\n\t")
            : NAM_PAIR_RW : [w] "r"(w), [bias] "r"(bias)
            : NAM_PAIR_CLOBBER);
    } else {
        __asm__ volatile (
            "vldmia %[w], {s0-s17}\n\t"
            NAM_PAIR_ASM("vldmia %[z], {s24-s26}\n\t")
            : NAM_PAIR_RW : [w] "r"(w) : NAM_PAIR_CLOBBER);
    }
#ifdef AMPERO_NAM_FAST_DATA
#undef NAM_PAIR_FULL
#endif
#undef NAM_PAIR_ASM
#undef NAM_PAIR_ONE
#undef NAM_PAIR_RW
#undef NAM_PAIR_CLOBBER
#else
    const float a0=w[0],a1=w[1],a2=w[2],a3=w[3],a4=w[4],a5=w[5],a6=w[6],a7=w[7],a8=w[8];
    const float b0=w[9],b1=w[10],b2=w[11],b3=w[12],b4=w[13],b5=w[14],b6=w[15],b7=w[16],b8=w[17];
    for (unsigned f=0; f<n; ++f,z+=3,x+=3,y+=3) {
        float o0=bias?bias[0]:z[0],o1=bias?bias[1]:z[1],o2=bias?bias[2]:z[2];
        o0+=a0*x[0]; o1+=a3*x[0]; o2+=a6*x[0];
        o0+=a1*x[1]; o1+=a4*x[1]; o2+=a7*x[1];
        o0+=a2*x[2]; o1+=a5*x[2]; o2+=a8*x[2];
        o0+=b0*y[0]; o1+=b3*y[0]; o2+=b6*y[0];
        o0+=b1*y[1]; o1+=b4*y[1]; o2+=b7*y[1];
        o0+=b2*y[2]; o1+=b5*y[2]; o2+=b8*y[2];
        z[0]=o0; z[1]=o1; z[2]=o2;
    }
#endif
}

static inline void single(float *restrict z, const float *x, const float *w, unsigned n)
{
#if defined(__ARM_ARCH_7EM__) && defined(__thumb2__) && defined(__ARM_FEATURE_FMA) && defined(__ARM_FP) && (__ARM_FP & 4) && defined(__GNUC__) && !defined(AMPERO_NAM_PORTABLE_PAIR)
    if (!n) return;
    __asm__ volatile (
        "vldmia %[w], {s0-s8}\n\t"
        "1:\n\t"
        "vldmia %[x]!, {s9-s11}\n\t"
        "vldmia %[z], {s12-s14}\n\t"
        "vfma.f32 s12,s0,s9\n\t" "vfma.f32 s13,s3,s9\n\t" "vfma.f32 s14,s6,s9\n\t"
        "vfma.f32 s12,s1,s10\n\t" "vfma.f32 s13,s4,s10\n\t" "vfma.f32 s14,s7,s10\n\t"
        "vfma.f32 s12,s2,s11\n\t" "vfma.f32 s13,s5,s11\n\t" "vfma.f32 s14,s8,s11\n\t"
        "vstmia %[z]!, {s12-s14}\n\t"
        "subs %[n],%[n],#1\n\t" "bne 1b"
        : [x] "+&r"(x), [z] "+&r"(z), [n] "+&r"(n)
        : [w] "r"(w)
        : "cc","memory","s0","s1","s2","s3","s4","s5","s6","s7","s8",
          "s9","s10","s11","s12","s13","s14");
#else
    for (unsigned f=0; f<n; ++f,z+=3,x+=3)
        for (unsigned o=0;o<3;++o) {
            float v=z[o];
            v+=w[3*o]*x[0]; v+=w[3*o+1]*x[1]; v+=w[3*o+2]*x[2];
            z[o]=v;
        }
#endif
}

#ifdef AMPERO_NAM_FAST_DATA
/* Firmware runs one NAM instance, synchronously on the audio task. These
 * arrays are overwritten for every batch and carry no model state. */
static struct {
    float condition[NAM_BATCH], residual[3*NAM_BATCH], sum[3*NAM_BATCH], conv[3*NAM_BATCH];
} fast_work __attribute__((aligned(32)));
#endif

/* Finish the layer in frame order. Keep the condition/residual coefficients
 * in FP registers and move three channels together. VFMA order matches C;
 * activation preserves zero and propagates unordered inputs. */
static inline void post_layer(const float *conv, const float *condition, float *sum,
                             float *residual, const float *mix, unsigned n)
{
#if defined(__ARM_ARCH_7EM__) && defined(__thumb2__) && defined(__ARM_FEATURE_FMA) && defined(__ARM_FP) && (__ARM_FP & 4) && defined(__GNUC__) && !defined(AMPERO_NAM_PORTABLE_POST)
    if (!n) return;
    static const float slope=.01f;
    /* Opt-in: combine residual bias and FIR accumulators with the input
       residual. FMA order within a dot product is unchanged, but moving
       the original residual to the start changes rounding. */
#if defined(AMPERO_NAM_RESIDUAL_FMA)
#define NAM_RESIDUAL_START \
        "vadd.f32 s22,s22,s12\n\t" "vadd.f32 s23,s23,s13\n\t" "vadd.f32 s24,s24,s14\n\t"
#define NAM_RESIDUAL_DEST0 "s22"
#define NAM_RESIDUAL_DEST1 "s23"
#define NAM_RESIDUAL_DEST2 "s24"
#define NAM_RESIDUAL_END
#else
#define NAM_RESIDUAL_START \
        "vmov.f32 s25,s12\n\t" "vmov.f32 s26,s13\n\t" "vmov.f32 s27,s14\n\t"
#define NAM_RESIDUAL_DEST0 "s25"
#define NAM_RESIDUAL_DEST1 "s26"
#define NAM_RESIDUAL_DEST2 "s27"
#define NAM_RESIDUAL_END \
        "vadd.f32 s22,s22,s25\n\t" "vadd.f32 s23,s23,s26\n\t" "vadd.f32 s24,s24,s27\n\t"
#endif
    /* The tuned RT1052 build uses FPv5-D16. For the positive slope < 1,
     * max(x, slope*x) selects x for positive inputs and the rounded
     * product for negative inputs. Preserve signed zero. Both operands
     * are NaN together for NaN inputs. Issue all three products before
     * their maxima, avoiding three FPSCR-to-APSR transfers per frame.
     * As elsewhere in this path FP exception flags are not consumed;
     * the extra positive products can also set inexact/underflow. */
#if defined(AMPERO_NAM_FPV5_ACTIVATION) && !defined(AMPERO_NAM_PORTABLE_ACTIVATION)
#define NAM_ACTIVATE \
        "vmul.f32 s29,s16,s28\n\t" \
        "vmul.f32 s30,s17,s28\n\t" \
        "vmul.f32 s31,s18,s28\n\t" \
        "vmaxnm.f32 s16,s16,s29\n\t" \
        "vmaxnm.f32 s17,s17,s30\n\t" \
        "vmaxnm.f32 s18,s18,s31\n\t"
#else
#define NAM_ACTIVATE \
        "vcmp.f32 s16,#0.0\n\t" "vmrs APSR_nzcv,FPSCR\n\t" "it mi\n\t" "vmulmi.f32 s16,s16,s28\n\t" \
        "vcmp.f32 s17,#0.0\n\t" "vmrs APSR_nzcv,FPSCR\n\t" "it mi\n\t" "vmulmi.f32 s17,s17,s28\n\t" \
        "vcmp.f32 s18,#0.0\n\t" "vmrs APSR_nzcv,FPSCR\n\t" "it mi\n\t" "vmulmi.f32 s18,s18,s28\n\t"
#endif
    __asm__ volatile (
        "vldmia %[w], {s0-s14}\n\t"
        "vldr s28, %[slope]\n\t"
        "lsrs %[n],%[n],#1\n\t"
        "bcc 1f\n\t"
        "vldmia %[conv]!, {s16-s18}\n\t"
        "vldmia %[x]!, {s15}\n\t"
        "vldmia %[sum], {s19-s21}\n\t"
        "vldmia %[r], {s22-s24}\n\t"
        "vfma.f32 s16,s0,s15\n\t"
        "vfma.f32 s17,s1,s15\n\t"
        "vfma.f32 s18,s2,s15\n\t"
        NAM_ACTIVATE
        "vadd.f32 s19,s19,s16\n\t"
        "vadd.f32 s20,s20,s17\n\t"
        "vadd.f32 s21,s21,s18\n\t"
        "vstmia %[sum]!, {s19-s21}\n\t"
        NAM_RESIDUAL_START
        "vfma.f32 " NAM_RESIDUAL_DEST0 ",s3,s16\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST1 ",s6,s16\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST2 ",s9,s16\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST0 ",s4,s17\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST1 ",s7,s17\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST2 ",s10,s17\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST0 ",s5,s18\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST1 ",s8,s18\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST2 ",s11,s18\n\t"
        NAM_RESIDUAL_END
        "vstmia %[r]!, {s22-s24}\n\t"
        "cmp %[n],#0\n\t" "beq 2f\n\t"
        "1:\n\t"
        "vldmia %[conv]!, {s16-s18}\n\t"
        "vldmia %[x]!, {s15}\n\t"
        "vldmia %[sum], {s19-s21}\n\t"
        "vldmia %[r], {s22-s24}\n\t"
        "vfma.f32 s16,s0,s15\n\t"
        "vfma.f32 s17,s1,s15\n\t"
        "vfma.f32 s18,s2,s15\n\t"
        NAM_ACTIVATE
        "vadd.f32 s19,s19,s16\n\t"
        "vadd.f32 s20,s20,s17\n\t"
        "vadd.f32 s21,s21,s18\n\t"
        "vstmia %[sum]!, {s19-s21}\n\t"
        NAM_RESIDUAL_START
        "vfma.f32 " NAM_RESIDUAL_DEST0 ",s3,s16\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST1 ",s6,s16\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST2 ",s9,s16\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST0 ",s4,s17\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST1 ",s7,s17\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST2 ",s10,s17\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST0 ",s5,s18\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST1 ",s8,s18\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST2 ",s11,s18\n\t"
        NAM_RESIDUAL_END
        "vstmia %[r]!, {s22-s24}\n\t"
        "vldmia %[conv]!, {s16-s18}\n\t"
        "vldmia %[x]!, {s15}\n\t"
        "vldmia %[sum], {s19-s21}\n\t"
        "vldmia %[r], {s22-s24}\n\t"
        "vfma.f32 s16,s0,s15\n\t"
        "vfma.f32 s17,s1,s15\n\t"
        "vfma.f32 s18,s2,s15\n\t"
        NAM_ACTIVATE
        "vadd.f32 s19,s19,s16\n\t"
        "vadd.f32 s20,s20,s17\n\t"
        "vadd.f32 s21,s21,s18\n\t"
        "vstmia %[sum]!, {s19-s21}\n\t"
        NAM_RESIDUAL_START
        "vfma.f32 " NAM_RESIDUAL_DEST0 ",s3,s16\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST1 ",s6,s16\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST2 ",s9,s16\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST0 ",s4,s17\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST1 ",s7,s17\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST2 ",s10,s17\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST0 ",s5,s18\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST1 ",s8,s18\n\t"
        "vfma.f32 " NAM_RESIDUAL_DEST2 ",s11,s18\n\t"
        NAM_RESIDUAL_END
        "vstmia %[r]!, {s22-s24}\n\t"
        "subs %[n],%[n],#1\n\t" "bne 1b\n\t"
        "2:\n\t"
        : [x] "+&r"(condition), [conv] "+&r"(conv), [sum] "+&r"(sum), [r] "+&r"(residual), [n] "+&r"(n)
        : [w] "r"(mix), [slope] "m"(slope)
        : "cc", "memory",
          "s0","s1","s2","s3","s4","s5","s6","s7","s8","s9","s10","s11","s12","s13","s14",
          "s15","s16","s17","s18","s19","s20","s21","s22","s23","s24","s25","s26","s27","s28","s29","s30","s31");
#undef NAM_ACTIVATE
#undef NAM_RESIDUAL_START
#undef NAM_RESIDUAL_DEST0
#undef NAM_RESIDUAL_DEST1
#undef NAM_RESIDUAL_DEST2
#undef NAM_RESIDUAL_END
#else
    const float *one=mix+3, *res=one+9;
    /* Hoist weights and interleave three independent residual FMAs. */
    const float m0=mix[0], m1=mix[1], m2=mix[2];
    const float o00=one[0], o01=one[1], o02=one[2];
    const float o10=one[3], o11=one[4], o12=one[5];
    const float o20=one[6], o21=one[7], o22=one[8];
    const float b0=res[0], b1=res[1], b2=res[2];
    for(unsigned f=0;f<n;++f) {
        const unsigned j=3*f;
        const float x=condition[f];
        float a0=conv[j]+m0*x, a1=conv[j+1]+m1*x, a2=conv[j+2]+m2*x;
        if (a0<0.f) a0*=.01f;
        if (a1<0.f) a1*=.01f;
        if (a2<0.f) a2*=.01f;
        sum[j]+=a0; sum[j+1]+=a1; sum[j+2]+=a2;
        float r0=b0, r1=b1, r2=b2;
        r0+=o00*a0; r1+=o10*a0; r2+=o20*a0;
        r0+=o01*a1; r1+=o11*a1; r2+=o21*a1;
        r0+=o02*a2; r1+=o12*a2; r2+=o22*a2;
        residual[j]+=r0; residual[j+1]+=r1; residual[j+2]+=r2;
    }
#endif
}

/* Four FIR coefficients and their samples per load. Preserve the three
 * independent accumulation chains and the order of all operations. */
static inline float head_fir(const float *w, const float *h0, const float *h1,
                             const float *h2)
{
    float y0=w[48], y1=0.f, y2=0.f;
#if defined(__ARM_ARCH_7EM__) && defined(__thumb2__) && defined(__ARM_FEATURE_FMA) && defined(__ARM_FP) && (__ARM_FP & 4) && defined(__GNUC__) && !defined(AMPERO_NAM_PORTABLE_HEAD)
    const float *w0=w, *w1=w+16, *w2=w+32;
#define FIR_FOUR \
        "vldmia %[w0]!, {s0-s3}\n\t" \
        "vldmia %[h0]!, {s4-s7}\n\t" \
        "vldmia %[w1]!, {s8-s11}\n\t" \
        "vldmia %[h1]!, {s12-s15}\n\t" \
        "vldmia %[w2]!, {s16-s19}\n\t" \
        "vldmia %[h2]!, {s20-s23}\n\t" \
        "vfma.f32 %[y0],s0,s4\n\t" "vfma.f32 %[y1],s8,s12\n\t" "vfma.f32 %[y2],s16,s20\n\t" \
        "vfma.f32 %[y0],s1,s5\n\t" "vfma.f32 %[y1],s9,s13\n\t" "vfma.f32 %[y2],s17,s21\n\t" \
        "vfma.f32 %[y0],s2,s6\n\t" "vfma.f32 %[y1],s10,s14\n\t" "vfma.f32 %[y2],s18,s22\n\t" \
        "vfma.f32 %[y0],s3,s7\n\t" "vfma.f32 %[y1],s11,s15\n\t" "vfma.f32 %[y2],s19,s23\n\t"
    __asm__ volatile (
        FIR_FOUR FIR_FOUR FIR_FOUR FIR_FOUR
        : [w0] "+&r"(w0), [w1] "+&r"(w1), [w2] "+&r"(w2),
          [h0] "+&r"(h0), [h1] "+&r"(h1), [h2] "+&r"(h2),
          [y0] "+&t"(y0), [y1] "+&t"(y1), [y2] "+&t"(y2)
        :
        : "cc", "memory", "s0","s1","s2","s3","s4","s5","s6","s7","s8","s9","s10","s11",
                           "s12","s13","s14","s15","s16","s17","s18","s19","s20","s21","s22","s23");
#undef FIR_FOUR
#else
    for(unsigned k=0;k<16;++k) {
        y0+=w[k]*h0[k];
        y1+=w[16+k]*h1[k];
        y2+=w[32+k]*h2[k];
    }
#endif
    return ((y0+y1)+y2)*w[49];
}

/* Four frames per inner branch, followed by a scalar tail. Both spans
 * are whole/aligned 3ch frames and never overlap. */
static inline void copy_frames(float *restrict d, const float *restrict src, unsigned n)
{
#if defined(__ARM_ARCH_7EM__) && defined(__thumb2__) && defined(__ARM_FP) && (__ARM_FP & 4) && \
    defined(__GNUC__) && !defined(AMPERO_NAM_PORTABLE_RING)
    if (!n) return;
    unsigned packets=n/4,tail=n%4;
    if (packets) {
        __asm__ volatile (
            "1:\n\t"
            "vldmia %[src]!, {s0-s11}\n\t"
            "vstmia %[dst]!, {s0-s11}\n\t"
            "subs %[n],%[n],#1\n\t" "bne 1b"
            : [dst] "+&r"(d), [src] "+&r"(src), [n] "+&r"(packets)
            : : "cc", "memory","s0","s1","s2","s3","s4","s5","s6","s7","s8","s9","s10","s11");
    }
    while(tail--) {
        *d++=*src++;*d++=*src++;*d++=*src++;
    }
#else
    memcpy(d,src,3*n*sizeof(float));
#endif
}

static void batch(NamA2Lite *s, const float *in, float *out, unsigned n)
{
#ifdef AMPERO_NAM_FAST_DATA
    float *const condition=fast_work.condition, *const residual=fast_work.residual;
    float *const sum=fast_work.sum, *const conv=fast_work.conv;
#else
    float *const condition=s->condition, *const residual=s->residual;
    float *const sum=s->sum, *const conv=s->conv;
#endif
    const float *w=s->weights;
    for(unsigned f=0;f<n;++f) {
        float x=isfinite(in[f])?in[f]:0.f;
        condition[f]=x;
        for(unsigned c=0;c<3;++c) residual[3*f+c]=x*w[c];
    }
    memset(sum,0,3*n*sizeof(float));
    w+=3;
    float *bulk=s->history;
#ifdef AMPERO_NAM_FAST_DATA
    float *fast=fast_history;
#endif
    for(unsigned l=0;l<NAM_A2_LAYERS;++l) {
        const unsigned k=kernel[l],d=dilation[l],len=history_len[l]+NAM_BATCH-1;
        const unsigned stride=3*(len+NAM_BATCH-1);
        float *h;
#ifdef AMPERO_NAM_FAST_DATA
        if (d<=NAM_FAST_MAX_DILATION) {
            h=fast;
            fast+=stride;
        } else
#endif
        {
            h=bulk;
            bulk+=stride;
        }
        const unsigned pos=s->pos[l], space=len-pos;
        unsigned run=n<space?n:space;
        copy_frames(h+3*pos,residual,run);
        if (run<n) {
            const unsigned wrap=n-run; /* At most NAM_BATCH-1. */
            copy_frames(h,residual+3*run,wrap);
            copy_frames(h+3*len,residual+3*run,wrap);
        }
        /* The mirror was zeroed at init. Refresh only the part overwritten
         * above, preserving the contiguous read window near the ring end. */
        if (pos<NAM_BATCH-1) {
            const unsigned available=NAM_BATCH-1-pos;
            const unsigned mirror_run=run<available?run:available;
            copy_frames(h+3*(len+pos),residual,mirror_run);
        }
        unsigned next=pos+n;
        s->pos[l]=next<len?next:next-len;
        const float *bias=w+9*k,*mix=bias+3;
        unsigned t=pos+len-(k-1)*d;
        if(t>=len)t-=len;
        unsigned other=t+d;
        if(other>=len)other-=len;
        pair(conv,h+3*t,h+3*other,w,n,bias);
        t=other+d;
        if(t>=len)t-=len;
        unsigned tap=2;
        for(;tap+1<k;tap+=2) {
            unsigned other=t+d;
            if(other>=len)other-=len;
            pair(conv,h+3*t,h+3*other,w+9*tap,n,NULL);
            t=other+d;
            if(t>=len)t-=len;
        }
        if(tap<k) single(conv,h+3*t,w+9*tap,n);
        post_layer(conv, condition, sum, residual, mix, n);
        w=mix+15;
    }
#ifdef AMPERO_NAM_FAST_DATA
    float (*head)[32]=fast_head;
#else
    float (*head)[32]=s->head_history;
#endif
    unsigned p=s->head_pos;
    for(unsigned f=0;f<n;++f) {
        for (unsigned c=0;c<3;++c)
            head[c][p+16]=head[c][p]=sum[3*f+c];
        p=(p+1)&15u;
        const float *const h0=head[0]+p, *const h1=head[1]+p, *const h2=head[2]+p;
        /* Mirrored planar rings give each channel a contiguous FIR window.
         * Each sum is independent so the FPU can overlap the three chains. */
        const float y=head_fir(w,h0,h1,h2);
        out[f]=isfinite(y)?y:0.f;
    }
    s->head_pos=p;
}

void nam_a2_process(NamA2Lite *s,const float *in,float *out,size_t frames)
{
    if (!s || !s->weights || !in || !out) return;
    while(frames) {
        unsigned n=frames>NAM_BATCH?NAM_BATCH:(unsigned)frames;
        batch(s,in,out,n);
        in+=n; out+=n; frames-=n;
    }
}
#endif
