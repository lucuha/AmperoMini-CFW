/* DSP arithmetic from Detune. The stock FX1, FX2_DRV, and FX3_MOD code is identical after relocation. */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)
#include "../stock_lfo.h"

enum {
    DELAY_LENGTH = 4096,
    MIN_DELAY = 12,
    SWEEP_LENGTH = DELAY_LENGTH - 2 * MIN_DELAY,
};

static const float knob_scale = 0x1.010102p-8f;
static const float filter_b = 0x1.11cf44p-1f;
static const float filter_a = 0x1.1cf444p-4f;

static struct {
    float range;
    float wet;
    float dry;
    float delay;
    float previous_wet;
    float previous_filtered;
    unsigned write;
} state;

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    state.range = (float)knob[0] * knob_scale;
    state.wet = (float)knob[1] * knob_scale;
    state.dry = (float)knob[2] * knob_scale;
    state.delay = 0.0f;
    state.previous_wet = 0.0f;
    state.previous_filtered = 0.0f;
    state.write = 0;
    memset(AMPERO_SDRAM, 0, 2 * DELAY_LENGTH * sizeof(float));
}

static float smooth(float previous, uint16_t knob)
{
    const float target = (float)knob * knob_scale;
    const float step = 0x1.0624dep-10f;
    if (previous < target) {
        const float next = previous + step;
        return next <= target ? next : target;
    }
    if (previous > target) {
        const float next = previous - step;
        return next >= target ? next : target;
    }
    return target;
}

/* Reduce the base-two exponent to about zero and round the resulting ratio to float. */
static float pitch_ratio(float range)
{
    const float exponent = (range - 0.5f) / 12.0f;
    const int whole = (int)(exponent + 0.5f);
    const double x = ((double)exponent - whole) * 0x1.62e42fefa39efp-1;
    double p = 1.0 / 87178291200.0;
    p = 1.0 / 6227020800.0 + x * p;
    p = 1.0 / 479001600.0 + x * p;
    p = 1.0 / 39916800.0 + x * p;
    p = 1.0 / 3628800.0 + x * p;
    p = 1.0 / 362880.0 + x * p;
    p = 1.0 / 40320.0 + x * p;
    p = 1.0 / 5040.0 + x * p;
    p = 1.0 / 720.0 + x * p;
    p = 1.0 / 120.0 + x * p;
    p = 1.0 / 24.0 + x * p;
    p = 1.0 / 6.0 + x * p;
    p = 0.5 + x * p;
    const double scale = (double)(1u << whole);
    return (float)((1.0 + x * (1.0 + x * p)) * scale);
}

static float wrap_delay(float delay)
{
    while (delay > (float)(DELAY_LENGTH - MIN_DELAY))
        delay -= (float)SWEEP_LENGTH;
    while (delay < (float)MIN_DELAY)
        delay += (float)SWEEP_LENGTH;
    return delay;
}

static float read_head(const float *history, int index, float fraction)
{
    if (index < 0)
        index += DELAY_LENGTH;
    int previous = index - 1;
    if (previous < 0)
        previous += DELAY_LENGTH;
    return history[index] * (1.0f - fraction) + history[previous] * fraction;
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    state.range = smooth(state.range, knob[0]);
    state.wet = smooth(state.wet, knob[1]);
    state.dry = smooth(state.dry, knob[2]);
    if (!*on || count == 0)
        return;

    float *history = AMPERO_SDRAM;
    const float ratio = pitch_ratio(state.range);
    const float step = 1.0f - ratio;
    const float half_sweep = (float)SWEEP_LENGTH * 0.5f;
    for (unsigned i = 0; i < count; i += 2) {
        const float input = data[i];
        if (ratio == 1.0f)
            state.delay = half_sweep + (float)MIN_DELAY;
        state.delay = wrap_delay(state.delay + step);
        const float other_delay = wrap_delay(state.delay + half_sweep);

        history[state.write] = input;
        history[DELAY_LENGTH + state.write] = input;
        const int next = (int)state.write + 1;
        state.write = (unsigned)next & (DELAY_LENGTH - 1);

        const int delay_whole = (int)state.delay;
        const int other_whole = (int)other_delay;
        const float first = read_head(history, next - delay_whole,
                                      state.delay - (float)delay_whole);
        const float second = read_head(history + DELAY_LENGTH, next - other_whole,
                                       other_delay - (float)other_whole);
        const float phase = ((state.delay - (float)MIN_DELAY) * 0x1.921fb6p+2f) /
                            ((float)SWEEP_LENGTH * 2.0f);
        const float blend = __builtin_fabsf(stock_lfo(phase, true));
        const float wet = first * (1.0f - blend) + second * blend;

        float filtered = wet * filter_b + state.previous_wet * filter_b;
        filtered = filtered - state.previous_filtered * filter_a;
        state.previous_wet = wet;
        state.previous_filtered = filtered;
        const float output = (filtered * state.wet) * 0x1.666666p-1f + input * state.dry;
        data[i] = output;
        data[i + 1] = output;
    }
}

AMPERO_EFFECT(init, process);
