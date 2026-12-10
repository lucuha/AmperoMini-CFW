/* DSP arithmetic and coefficients from DLY 14, RingEko. */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)
#include "../stock_delay.h"
#include "../stock_delay_tone.h"
#include "../stock_lfo.h"

enum {
    CHANNELS = 2,
    DELAY_LENGTH = 176400
};

static struct {
    struct {
        DelayLowPass filter;
        float wet;
        float previous_frequency;
        float oscillator_sample;
        unsigned write;
    } channel[CHANNELS];
    DelayLowPassCoefficients tone_filter;
    float delay_frames;
    float mix;
    float feedback;
    float ring_mix;
    float frequency;
    float tone;
    float fade;
    bool cleared;
} state;

static void clear_delay(void)
{
    memset(AMPERO_SDRAM, 0, CHANNELS * DELAY_LENGTH * sizeof(float));
    for (unsigned ch = 0; ch < CHANNELS; ++ch) {
        state.channel[ch].wet = 0.0f;
        state.channel[ch].write = 0;
    }
    state.fade = 0.0f;
    state.cleared = true;
}

static DelayLowPassCoefficients tone_coefficients(float tone)
{
    const float angle = (500.0f + tone * 4500.0f) * 0x1.921fb6p+1f / 44100.0f;
    return stock_delay_tone(angle);
}

/* The sample counter keeps advancing after the first cycle. For large angles,
 * multiply its float significand by the relevant 96 bits of 2/pi. */
static unsigned reduce_large_angle(float *angle)
{
    static const uint32_t two_over_pi[] = {
        0x00000000u, 0xa2f9836eu, 0x4e441529u, 0xfc2757d1u
    };
    const uint32_t bits = to_bits(*angle);
    const unsigned shift = ((bits >> 23) & 0xffu) - 120u;
    const uint32_t significand = 0x80000000u | (bits << 8);
    uint32_t word[3];
    for (unsigned i = 0; i < 3; ++i) {
        word[i] = two_over_pi[i] << shift;
        word[i] |= two_over_pi[i + 1] >> (32u - shift);
    }
    const uint64_t low = (uint64_t)word[2] * significand;
    const uint64_t middle = (uint64_t)word[1] * significand + (low >> 32);
    const uint64_t high = (uint64_t)word[0] * significand + (middle >> 32);
    const unsigned quadrant = ((unsigned)(high >> 32) + 32u) >> 6;
    const int32_t fraction_high = (int32_t)((uint32_t)(high >> 32) << 26 |
                                            ((uint32_t)high >> 19) << 13);
    const float high_part = (float)fraction_high;
    const float middle_part = (float)((uint32_t)high << 13) * 0x1p-19f;
    const float low_part = (float)(uint32_t)middle * 0x1p-38f;
    const float fraction = (high_part + middle_part) + low_part;
    const float rounded = from_bits((to_bits(fraction) + 0x800u) & ~0xfffu);
    const float residual = low_part - ((rounded - high_part) - middle_part);
    *angle = (rounded * 0x1.fb5444p-44f + residual * 0x1.921fb6p-32f)
             + rounded * 0x1.92p-32f;
    return quadrant & 3u;
}

static float oscillator_cosine(float angle)
{
    if (angle < 0x1.921c92p+13f)
        return stock_lfo(angle, true);

    unsigned quadrant = reduce_large_angle(&angle);
    const float squared = angle * angle;
    float value;
    if (quadrant & 1u) {
        float polynomial = from_bits(0x3c0882dau) - squared * from_bits(0x394c6d33u);
        polynomial = from_bits(0xbe2aaaa0u) + squared * polynomial;
        value = angle + angle * (polynomial * squared);
    } else {
        float polynomial = from_bits(0x3d2a9fcau) + squared * from_bits(0xbab23ab9u);
        polynomial = from_bits(0xbeffffddu) + squared * polynomial;
        value = 1.0f + squared * polynomial;
    }
    return (quadrant + 1u) & 2u ? -value : value;
}

static float ring_carrier(unsigned ch, float frequency)
{
    const float cycles_per_sample = (100.0f + ((frequency * 2000.0f) * frequency) * frequency)
                                    / 44100.0f;
    if (state.channel[ch].previous_frequency != cycles_per_sample) {
        state.channel[ch].oscillator_sample *=
            state.channel[ch].previous_frequency / cycles_per_sample;
        state.channel[ch].previous_frequency = cycles_per_sample;
    }
    const float full_turn = 0x1.921fb6p+2f;
    float angle = (cycles_per_sample * full_turn) * state.channel[ch].oscillator_sample;
    if (angle > full_turn)
        angle -= full_turn;
    state.channel[ch].oscillator_sample += 1.0f;
    return oscillator_cosine(angle);
}

static void init(uint16_t *knob, uint16_t *tap)
{
    memset(&state, 0, sizeof state);
    state.mix = (float)knob[0] * delay_knob_scale;
    state.feedback = (float)knob[1] * delay_knob_scale;
    state.ring_mix = (float)knob[3] * delay_knob_scale;
    state.frequency = (float)knob[4] * delay_knob_scale;
    state.tone = (float)knob[5] * delay_knob_scale;
    state.tone_filter = tone_coefficients(state.tone);
    state.delay_frames = stock_delay_frames(knob[2], knob[6] == 1, *tap, DELAY_LENGTH);
    clear_delay();
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)extra;
    const float mix = (float)knob[0] * delay_knob_scale;
    const float feedback = (float)knob[1] * delay_knob_scale;
    const float ring_mix = (float)knob[3] * delay_knob_scale;
    const float frequency = (float)knob[4] * delay_knob_scale;
    const float tone = (float)knob[5] * delay_knob_scale;
    const bool sync = knob[6] == 1;
    const uint16_t trail = knob[7];
    const float delay_target = stock_delay_frames(knob[2], sync, *tap, DELAY_LENGTH);
    const float mix_step = (mix - state.mix) * delay_smoothing_rate;
    const float feedback_step = (feedback - state.feedback) * delay_smoothing_rate;
    const float ring_mix_step = (ring_mix - state.ring_mix) * delay_smoothing_rate;
    const float frequency_step = (frequency - state.frequency) * delay_smoothing_rate;
    const float tone_step = (tone - state.tone) * delay_smoothing_rate;
    const float delay_step = (delay_target - state.delay_frames) * delay_smoothing_rate;
    float *history = AMPERO_SDRAM;

    for (unsigned i = 0; i + 1 < count; i += CHANNELS) {
        if (state.tone != tone) {
            state.tone += tone_step;
            state.tone_filter = tone_coefficients(state.tone);
        }
        state.mix += mix_step;
        state.feedback += feedback_step;
        state.ring_mix += ring_mix_step;
        state.frequency += frequency_step;
        state.delay_frames = sync ? delay_target : state.delay_frames + delay_step;

        const bool enabled = *on != 0;
        if (!enabled && trail != 1) {
            if (trail == 0 && !state.cleared)
                clear_delay();
            continue;
        }

        float ring[CHANNELS] = {0.0f, 0.0f};
        for (unsigned ch = 0; ch < CHANNELS; ++ch) {
            const float dry = data[i + ch];
            if (enabled)
                ring[ch] = (dry * ring_carrier(ch, state.frequency)) * state.fade;
            float input = state.channel[ch].wet * state.feedback;
            if (enabled)
                input = dry + input;
            if (input > 0x1.b33334p+0f)
                input = 0x1.b33334p+0f;
            else if (input < -0x1.b33334p+0f)
                input = -0x1.b33334p+0f;
            state.channel[ch].wet = stock_delay_tick(history + ch * DELAY_LENGTH,
                                                     DELAY_LENGTH, &state.channel[ch].write,
                                                     state.delay_frames, input * state.fade);
        }
        state.fade = stock_delay_fade(state.fade, 1.0f);
        for (unsigned ch = 0; ch < CHANNELS; ++ch) {
            float wet = state.channel[ch].wet * state.mix;
            if (enabled)
                wet = wet + ring[ch] * state.ring_mix;
            data[i + ch] = stock_delay_low_pass(&state.channel[ch].filter, wet,
                                               &state.tone_filter) + data[i + ch];
        }
        if (enabled)
            state.cleared = false;
    }
}

AMPERO_EFFECT(init, process);
