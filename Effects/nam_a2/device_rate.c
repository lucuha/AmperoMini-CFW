#include "device_rate.h"
/* Keep the real-time SRC coefficients off the external SDRAM bus on
 * Ampero's DSP. Standalone host/ARM tests can omit the placement flag. */
#ifdef AMPERO_NAM_SRC_ITCM
#define NAM_SRC_TABLE_STORAGE __attribute__((section(".nam_src_itcm"), aligned(32)))
#else
#define NAM_SRC_TABLE_STORAGE
#endif
#include "nam_a2_src_tables.h"
#include <string.h>
#include <math.h>

/* A short mirror of the start of the ring provides a contiguous FIR
 * window even when it crosses the wrap. The coefficient/accumulator order
 * is unchanged, so this does not alter the response or latency. */
static inline unsigned push(float *history, unsigned pos, unsigned ring, float sample)
{
    history[pos] = sample;
    if (pos < NAM_SRC_MIRROR)
        history[pos + ring] = sample;
    return (pos + 1u) & (ring - 1u);
}

static inline float convolve(const float *history, unsigned pos, unsigned ring, const float *coeffs)
{
    const unsigned oldest = (pos - NAM_SRC_TAPS) & (ring - 1u);
    const float *first = history + oldest;
    float result = 0.f;
#if defined(__ARM_ARCH_7EM__) && defined(__thumb2__) && defined(__ARM_FEATURE_FMA) && defined(__ARM_FP) && (__ARM_FP & 4) && defined(__GNUC__) && !defined(AMPERO_NAM_PORTABLE_SRC)
    /* The newest sample is at the top of the window. Walk the history
     * backwards in groups of eight, but retain the reference FMA order. */
    _Static_assert(NAM_SRC_TAPS == 32, "SRC kernel assumes 32 taps");
    const float *last=first+NAM_SRC_TAPS;
    /* Fixed 32-tap kernel: remove the inner loop without changing the
     * order of the four coefficient/history loads or any fused additions. */
    __asm__ volatile (
        ".rept 4\n\t"
        "vldmia %[c]!, {s0-s7}\n\t"
        "vldmdb %[h]!, {s8-s15}\n\t"
        "vfma.f32 %[r],s0,s15\n\t"
        "vfma.f32 %[r],s1,s14\n\t"
        "vfma.f32 %[r],s2,s13\n\t"
        "vfma.f32 %[r],s3,s12\n\t"
        "vfma.f32 %[r],s4,s11\n\t"
        "vfma.f32 %[r],s5,s10\n\t"
        "vfma.f32 %[r],s6,s9\n\t"
        "vfma.f32 %[r],s7,s8\n\t"
        ".endr\n\t"
        : [c] "+&r"(coeffs), [h] "+&r"(last), [r] "+&t"(result)
        :
        : "memory","s0","s1","s2","s3","s4","s5","s6","s7",
                    "s8","s9","s10","s11","s12","s13","s14","s15");
#else
    for (unsigned i = 0; i < NAM_SRC_TAPS; ++i)
        result += coeffs[i] * first[NAM_SRC_TAPS - 1u - i];
#endif
    return result;
}

/* up_phase is always in [0, 159]. Adding 147 crosses at most one
 * interval, so a comparison and subtraction replace quotient/remainder. */
static inline void advance_up(NamA2Device *s)
{
    const unsigned next=s->up_phase+147u;
    s->next_in=next>=160u;
    s->up_phase=next-160u*s->next_in;
}

int nam_a2_device_init(NamA2Device *state, const float *weights, size_t count)
{
    if (!state)
        return 0;
#ifdef AMPERO_FLEX_NAM
    if (!nam_a2_init_packed(&state->model, weights, count)) return 0;
#else
    if (!nam_a2_init(&state->model, weights, count)) return 0;
#endif
    /* Inference init already reset its own state. Only reset the SRC here. */
    memset((unsigned char *)state + offsetof(NamA2Device,input), 0,
           sizeof *state - offsetof(NamA2Device,input));
    return 1;
}

/* Exact 160/147 and 147/160 phase clocks, without a sample counter that can
 * wrap on long sessions. Both FIRs are causal, with a fixed group delay. */
float nam_a2_device_tick(NamA2Device *s, float input)
{
    if (!s || !s->model.weights)
        return input;
    s->in_pos = push(s->input, s->in_pos, NAM_SRC_INPUT_RING, input);
    float result = 0.f;
    while (!s->next_in) {
        float x = convolve(s->input, s->in_pos, NAM_SRC_INPUT_RING, nam_src_up[s->up_phase]), y = 0.f;
        nam_a2_process(&s->model, &x, &y, 1);
        s->out_pos = push(s->output, s->out_pos, NAM_SRC_OUTPUT_RING, y);
        advance_up(s);
    }
    /* Last generated index is ceil((n+1)*160/147)-1. Subtract
       ceil((r+160)/147)-1 to reach floor(n*160/147), r=n*160 % 147. */
    unsigned ahead = 1u + (s->down_phase > 134u);
    result = convolve(s->output, s->out_pos - ahead, NAM_SRC_OUTPUT_RING,
                      nam_src_down[s->down_phase]);
    --s->next_in;
    s->down_phase += 13;
    if (s->down_phase >= 147)
        s->down_phase -= 147;
    return result;
}

#ifdef AMPERO_NAM_BATCH
/* Keep the exact streaming SRC clocks. Batch only the model calls, then
 * publish their outputs to the SRC ring at their original sample times. */
void nam_a2_device_stereo(NamA2Device *s,float *samples,unsigned frames)
{
    if(!s || !s->model.weights) return;
    while(frames) {
        enum { CHUNK = 64, MODEL_CAPACITY = (CHUNK * 160 + 146) / 147 };
        /* The exact phase accumulator emits at most ceil(CHUNK*160/147).
         * One model call lets its 16-frame kernel span the old 32-frame split. */
        float model_in[MODEL_CAPACITY],model_out[MODEL_CAPACITY];
        const unsigned initial_up=s->up_phase;
        unsigned size=frames>CHUNK?CHUNK:frames, count=0;
        unsigned ip=s->in_pos,up=s->up_phase;
        /* next_in starts at zero after reset and the scalar tick also ends
         * with zero; each device sample then emits exactly one or two
         * model samples. With phase < 13, the first +147 does not carry
         * past 160, and the second advances to phase +134. Otherwise the
         * first carries and the next phase is phase -13. */
        for(unsigned i=0;i<size;++i) {
            float input=0.5f*(samples[2*i]+samples[2*i+1]);
            ip=push(s->input,ip,NAM_SRC_INPUT_RING,input);
            model_in[count++]=convolve(s->input,ip,NAM_SRC_INPUT_RING,nam_src_up[up]);
            if(up<13u) {
                model_in[count++]=convolve(s->input,ip,NAM_SRC_INPUT_RING,nam_src_up[up+147u]);
                up+=134u;

            } else {
                up-=13u;

            }
        }
        s->in_pos=ip;s->up_phase=up;s->next_in=0;
        nam_a2_process(&s->model,model_in,model_out,count);
        count=0;
        unsigned op=s->out_pos,down=s->down_phase,publish_up=initial_up;
        for(unsigned i=0;i<size;++i) {
            op=push(s->output,op,NAM_SRC_OUTPUT_RING,model_out[count++]);
            if(publish_up<13u) {
                op=push(s->output,op,NAM_SRC_OUTPUT_RING,model_out[count++]);
                publish_up+=134u;
            } else
                publish_up-=13u;
            unsigned ahead = 1u+(down>134u);
            float y=convolve(s->output,op-ahead,NAM_SRC_OUTPUT_RING,nam_src_down[down]);
            down+=13;
            if(down>=147)down-=147;
            /* Match fminf(2,y) then fmaxf(-2,y), including NaN,
             * infinities and either sign of zero after the first bound. */
            y=y<2.f?y:2.f;
            y=y>-2.f?y:-2.f;
            samples[2*i]=samples[2*i+1]=y;
        }
        s->out_pos=op;s->down_phase=down;
        samples+=2*size;
        frames-=size;
    }
}
#endif
