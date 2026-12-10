#include "device_rate.h"
#include "nam_a2_src_tables.h"
#include <string.h>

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
    for (unsigned i = 0; i < NAM_SRC_TAPS; ++i)
        result += coeffs[i] * first[NAM_SRC_TAPS - 1u - i];
    return result;
}

int nam_a2_device_init(NamA2Device *state, const float *weights, size_t count)
{
    if (!state)
        return 0;
    memset(state, 0, sizeof *state);
#ifdef AMPERO_FLEX_NAM
    return nam_a2_init_packed(&state->model, weights, count);
#else
    return nam_a2_init(&state->model, weights, count);
#endif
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
        unsigned next = s->up_phase + 147;
        s->next_in = next / 160;
        s->up_phase = next % 160;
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
