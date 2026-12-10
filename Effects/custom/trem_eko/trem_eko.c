/* DSP arithmetic and coefficients from DLY 12, TremEko. */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)
#include "../stock_delay_mod.h"
#include "../stock_lfo.h"

enum { CHANNELS = 2, DELAY_LENGTH = 176400 };

static struct {
    float mix;
    float feedback;
    float delay_frames;
    float depth;
    float rate;
    float oscillator_rate;
    float oscillator_count;
    float fade;
    float wet[CHANNELS];
    unsigned write[CHANNELS];
    bool cleared;
} state;

static float trem_rate(uint16_t knob, bool sync, uint16_t tap)
{
    return stock_delay_mod_rate(knob, sync, tap, 0x1.4f8b58p-15f, 0x1.c2e34p-12f);
}

static void clear_delay(void)
{
    memset(AMPERO_SDRAM, 0, CHANNELS * DELAY_LENGTH * sizeof(float));
    memset(state.write, 0, sizeof state.write);
    state.mix = 0.0f;
    state.fade = 0.0f;
    state.cleared = true;
}

static void init(uint16_t *knob, uint16_t *tap)
{
    state.feedback = (float)knob[1] * delay_knob_scale;
    state.delay_frames = stock_delay_frames(knob[2], knob[6] == 1, *tap, DELAY_LENGTH);
    state.depth = (float)knob[3] * delay_knob_scale;
    state.rate = trem_rate(knob[4], knob[5] == 1, *tap);
    clear_delay();
}

/* The counter is continuous. Use the stock fixed-point reduction once its
 * phase exceeds the range of the fast floating-point argument reduction. */
static float trem_sine(float phase)
{
    const uint32_t bits = to_bits(phase);
    const uint32_t magnitude = bits & 0x7fffffffu;
    if (magnitude < 0x46490e49u)
        return stock_lfo(phase, false);
    if (magnitude >= 0x7f800000u)
        return from_bits(0x7fc00000u);

    static const uint32_t two_over_pi[] = {
        0x00000000u, 0xa2f9836eu, 0x4e441529u, 0xfc2757d1u,
        0xf534ddc0u, 0xdb629599u, 0x3c439041u, 0xfe5163abu,
    };
    const unsigned offset = (magnitude >> 23) - 120;
    const unsigned shift = offset & 31u;
    const uint32_t *digits = two_over_pi + (offset >> 5);
    const uint32_t significand = 0x80000000u | (bits << 8);
    uint32_t leading = digits[0];
    uint32_t middle = digits[1];
    uint32_t trailing = digits[2];
    if (shift) {
        const unsigned remaining = 32 - shift;
        leading = (leading << shift) | (middle >> remaining);
        middle = (middle << shift) | (trailing >> remaining);
        trailing = (trailing << shift) | (digits[3] >> remaining);
    }

    const uint64_t low_product = (uint64_t)trailing * significand;
    const uint64_t mid_product = (uint64_t)middle * significand + (low_product >> 32);
    const uint64_t high_product = (uint64_t)leading * significand + (mid_product >> 32);
    const uint32_t whole_bits = (uint32_t)(high_product >> 32);
    const uint32_t fraction = (uint32_t)high_product;
    unsigned quadrant = (whole_bits + 32) >> 6;

    const int32_t signed_fraction = (int32_t)((whole_bits << 26) | ((fraction >> 19) << 13));
    const float leading_fraction = (float)signed_fraction;
    const float middle_fraction = (float)(fraction << 13) * 0x1p-19f;
    const float trailing_fraction = (float)(uint32_t)mid_product * 0x1p-38f;
    const float combined = (leading_fraction + middle_fraction) + trailing_fraction;
    const float high = from_bits((to_bits(combined) + 0x800u) & ~0xfffu);
    const float low = trailing_fraction - ((high - leading_fraction) - middle_fraction);
    float reduced = high * 0x1.92p-32f;
    reduced = reduced + low * 0x1.921fb6p-32f;
    reduced = reduced + high * 0x1.fb5444p-44f;
    if (bits >> 31) {
        reduced = -reduced;
        quadrant = 0u - quadrant;
    }
    return stock_lfo_polynomial(reduced, quadrant, false);
}

static float trem_gain(float direction)
{
    if (state.oscillator_rate != state.rate) {
        state.oscillator_count = (state.oscillator_rate / state.rate) * state.oscillator_count;
        state.oscillator_rate = state.rate;
    }
    const float angle = ((state.rate * 0x1.921fb6p+2f) * 0.5f) * state.oscillator_count;
    const float amplitude = (1.0f + direction * trem_sine(angle)) * 0.5f;
    state.oscillator_count = state.oscillator_count + 1.0f;
    return 1.0f + amplitude * state.depth;
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)extra;
    const bool trem_sync = knob[5] == 1;
    const bool time_sync = knob[6] == 1;
    const uint16_t trail = knob[7];
    const float delay_target = stock_delay_frames(knob[2], time_sync, *tap, DELAY_LENGTH);
    const float rate_target = trem_rate(knob[4], trem_sync, *tap);
    const float mix_speed = ((float)knob[0] * delay_knob_scale - state.mix) * delay_smoothing_rate;
    const float feedback_speed = ((float)knob[1] * delay_knob_scale - state.feedback)
        * delay_smoothing_rate;
    const float depth_speed = ((float)knob[3] * delay_knob_scale - state.depth) * delay_smoothing_rate;
    const float delay_speed = (delay_target - state.delay_frames) * delay_smoothing_rate;
    const float rate_speed = (rate_target - state.rate) * delay_smoothing_rate;
    float *history = AMPERO_SDRAM;

    for (unsigned i = 0; i + 1 < count; i += CHANNELS) {
        state.mix = state.mix + mix_speed;
        state.feedback = state.feedback + feedback_speed;
        state.depth = state.depth + depth_speed;
        state.delay_frames = time_sync ? delay_target : state.delay_frames + delay_speed;
        state.rate = trem_sync ? rate_target : state.rate + rate_speed;
        const bool enabled = *on != 0;
        if (!enabled && trail != 1) {
            if (trail == 0 && !state.cleared)
                clear_delay();
            continue;
        }

        for (unsigned ch = 0; ch < CHANNELS; ++ch) {
            const float dry = data[i + ch];
            float input;
            if (enabled) {
                const float gain = trem_gain(ch == 0 ? 1.0f : -1.0f);
                input = gain * dry + state.wet[ch] * state.feedback;
            } else {
                input = state.wet[ch] * state.feedback;
            }
            const float limit = 0x1.b33334p+0f;
            if (input > limit)
                input = limit;
            else if (input < -limit)
                input = -limit;
            state.wet[ch] = stock_delay_tick(history + ch * DELAY_LENGTH, DELAY_LENGTH,
                                            &state.write[ch], state.delay_frames, input * state.fade);
            data[i + ch] = stock_delay_mix(dry, state.wet[ch], state.mix, enabled);
        }
        state.fade = stock_delay_fade(state.fade, 1.0f);
        if (enabled)
            state.cleared = false;
    }
}

AMPERO_EFFECT(init, process);
