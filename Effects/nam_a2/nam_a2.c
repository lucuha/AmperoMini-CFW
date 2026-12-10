/* Fixed-shape scalar NAM A2-Lite. Based on the WaveNet layout in the MIT
 * NeuralAmpModelerCore reference; see README.md and NOTICE. */
#include "nam_a2.h"
#include <math.h>
#include <string.h>

static const uint8_t kernel[] = {6,6,6,6,6,6,6,6,6,6,6,6,6,6,15,15,6,6,6,6,6,6,6};
static const uint8_t dilation[] = {1,3,7,17,41,101,239,1,3,7,17,41,101,239,1,13,1,3,7,17,41,101,239};

static int init(NamA2Lite *state, const float *weights, size_t count, int packed)
{
    if (!state || !weights || count != NAM_A2_WEIGHTS) return 0;
    for (size_t i=0; i<count; ++i) if (!isfinite(weights[i])) return 0;
    memset(state, 0, sizeof *state);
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
            unsigned k=kernel[l],d=dilation[l],len=(k-1)*d+1,p=s->pos[l];
            const float *bias=w+9*k, *mix=bias+3, *one=mix+3, *res=one+9;
            float a[3]={bias[0],bias[1],bias[2]};
            for (unsigned c=0;c<3;++c) h[3*p+c]=v[c];
            unsigned t=(p+1==len)?0:p+1;
            s->pos[l]=t;
            const float *q=w;
            unsigned pairs=k/2;
            do {
                ACCUMULATE_TAP();
                ACCUMULATE_TAP();
            } while (--pairs);
            if (k & 1) { ACCUMULATE_TAP(); }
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
