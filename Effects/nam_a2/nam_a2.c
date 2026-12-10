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
}

static inline void single(float *restrict z, const float *x, const float *w, unsigned n)
{
    for (unsigned f=0; f<n; ++f,z+=3,x+=3)
        for (unsigned o=0;o<3;++o) {
            float v=z[o];
            v+=w[3*o]*x[0]; v+=w[3*o+1]*x[1]; v+=w[3*o+2]*x[2];
            z[o]=v;
        }
}

#ifdef AMPERO_NAM_FAST_DATA
/* Firmware runs one NAM instance, synchronously on the audio task. These
 * arrays are overwritten for every batch and carry no model state. */
static struct {
    float condition[NAM_BATCH], residual[3*NAM_BATCH], sum[3*NAM_BATCH], conv[3*NAM_BATCH];
} fast_work __attribute__((aligned(32)));
#endif

static inline float leaky(float v)
{
    return v<0.f?.01f*v:v;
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
        memcpy(h+3*pos,residual,3*run*sizeof(float));
        if (run<n) {
            const unsigned wrap=n-run; /* At most NAM_BATCH-1. */
            memcpy(h,residual+3*run,3*wrap*sizeof(float));
            memcpy(h+3*len,residual+3*run,3*wrap*sizeof(float));
        }
        /* The mirror was zeroed at init. Refresh only the part overwritten
         * above, preserving the contiguous read window near the ring end. */
        if (pos<NAM_BATCH-1) {
            const unsigned available=NAM_BATCH-1-pos;
            const unsigned mirror_run=run<available?run:available;
            memcpy(h+3*(len+pos),residual,3*mirror_run*sizeof(float));
        }
        unsigned next=pos+n;
        s->pos[l]=next<len?next:next-len;
        const float *bias=w+9*k,*mix=bias+3,*one=mix+3,*res=one+9;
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
            a0=leaky(a0);
            a1=leaky(a1);
            a2=leaky(a2);
            sum[j]+=a0; sum[j+1]+=a1; sum[j+2]+=a2;
            float r0=b0, r1=b1, r2=b2;
            r0+=o00*a0; r1+=o10*a0; r2+=o20*a0;
            r0+=o01*a1; r1+=o11*a1; r2+=o21*a1;
            r0+=o02*a2; r1+=o12*a2; r2+=o22*a2;
            residual[j]+=r0; residual[j+1]+=r1; residual[j+2]+=r2;
        }
        w=res+3;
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
        float y0=w[48], y1=0.f, y2=0.f;
        for(unsigned k=0;k<16;++k) {
            y0+=w[k]*h0[k];
            y1+=w[16+k]*h1[k];
            y2+=w[32+k]*h2[k];
        }
        const float y=((y0+y1)+y2)*w[49];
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
