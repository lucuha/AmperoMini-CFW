/* DSP arithmetic and coefficients from DLY 08, MultiEko. */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)
#include "../stock_delay.h"
#include "../stock_lfo.h"

enum {
    DELAY_LENGTH = 176400,
    TAP_COUNT = 4,
    PRE_DELAY_LENGTH = 352,
    MOD_DELAY_LENGTH = 133
};

static struct {
    float mix;
    float feedback;
    float tone;
    float delay_frames;
    float fade;
    float head_mix;
    float mod_depth;
    float phase;
    float feedback_sample;
    float previous_tap[TAP_COUNT];
    DelayLowPass head_filter[TAP_COUNT];
    DelayLowPass feedback_filter;
    DelayLowPassCoefficients tone_coefficients;
    unsigned head_write;
    unsigned feedback_write;
    unsigned pre_delay_write;
    unsigned mod_delay_write;
    float pre_delay[PRE_DELAY_LENGTH];
    float mod_delay[MOD_DELAY_LENGTH];
    bool cleared;
} state;

static unsigned advance(unsigned index, unsigned length)
{
    ++index;
    return index == length ? 0 : index;
}

static unsigned tap_index(unsigned write, unsigned delay, unsigned length)
{
    return write >= delay ? write - delay : write + length - delay;
}

static void clear_delay(void)
{
    memset(AMPERO_SDRAM, 0, 2 * DELAY_LENGTH * sizeof(float));
    memset(state.pre_delay, 0, sizeof state.pre_delay);
    memset(state.mod_delay, 0, sizeof state.mod_delay);
    memset(state.previous_tap, 0, sizeof state.previous_tap);
    state.head_write = 0;
    state.feedback_write = 0;
    state.pre_delay_write = PRE_DELAY_LENGTH - 1;
    state.mod_delay_write = 0;
    state.feedback_sample = 0.0f;
    state.fade = 0.0f;
    state.cleared = true;
}

static void update_tone(float tone)
{
    state.tone = tone;
    const float frequency = 1000.0f + (tone * 4000.0f) * tone;
    const float tangent = stock_lfo_tan(frequency * 0x1.2acb24p-14f);
    const float squared = tangent * tangent;
    const float damping = 0x1.9d3d1ap-1f;
    const float weighted = squared * damping;
    const float scale = 1.0f / ((weighted + tangent) + damping);
    state.tone_coefficients.end = weighted * scale;
    state.tone_coefficients.middle = state.tone_coefficients.end * 2.0f;
    state.tone_coefficients.feedback1 = (0x1.9d3d1ap+0f * (squared - 1.0f)) * scale;
    state.tone_coefficients.feedback2 = ((weighted - tangent) + damping) * scale;
}

static void mix_heads(const float taps[TAP_COUNT], uint16_t mode)
{
    static const float depths[] = {
        0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,
        0.5f, 0x1.b33334p-1f, 0.5f, 0.5f, 0.25f, 0x1.b33334p-1f
    };
    const float first = taps[0];
    const float second = taps[1];
    const float third = taps[2];
    const float fourth = taps[3];
    const float one_third = 0x1.51eb86p-2f;
    if (mode >= sizeof depths / sizeof depths[0]) {
        state.head_mix = 0.0f;
        return;
    }
    state.mod_depth = depths[mode];
    switch (mode) {
    case 0: state.head_mix = second; break;
    case 1: state.head_mix = (first + second) * 0.5f; break;
    case 2: state.head_mix = (second + third) * 0.5f; break;
    case 3: state.head_mix = (third + fourth) * 0.5f; break;
    case 4: state.head_mix = (first + third) * 0.5f; break;
    case 5: state.head_mix = (second + fourth) * 0.5f; break;
    case 6: state.head_mix = (first + fourth) * 0.5f; break;
    case 7: state.head_mix = ((first + second) + third) * one_third; break;
    case 8: state.head_mix = ((second + third) + fourth) * one_third; break;
    case 9: state.head_mix = ((first + second) + fourth) * one_third; break;
    case 10: state.head_mix = ((first + third) + fourth) * one_third; break;
    case 11: state.head_mix = (((first + second) + third) + fourth) * 0.25f; break;
    }
}

static float process_heads(float input, float frames, uint16_t mode)
{
    float *const head_history = (float *)AMPERO_SDRAM + DELAY_LENGTH;
    const unsigned full_delay = (unsigned)frames;
    const float fraction = frames - (float)full_delay;
    const float remainder = 1.0f - fraction;
    const unsigned delays[TAP_COUNT] = {
        (unsigned)(frames * 0.25f), (unsigned)(frames * 0.5f),
        (unsigned)(frames * 0.75f), full_delay
    };

    head_history[state.head_write] = input * state.fade;
    state.head_write = advance(state.head_write, DELAY_LENGTH);
    float taps[TAP_COUNT];
    for (unsigned i = 0; i < TAP_COUNT; ++i) {
        const float sample = head_history[tap_index(state.head_write, delays[i], DELAY_LENGTH)];
        /* All heads use the full delay's fraction and their own previous sample. */
        const float interpolated = sample * remainder + state.previous_tap[i] * fraction;
        state.previous_tap[i] = sample;
        taps[i] = stock_delay_low_pass(&state.head_filter[i], interpolated, &state.tone_coefficients);
    }
    mix_heads(taps, mode);

    state.pre_delay[state.pre_delay_write] = state.head_mix;
    state.pre_delay_write = advance(state.pre_delay_write, PRE_DELAY_LENGTH);
    const float delayed_heads = state.pre_delay[state.pre_delay_write];

    const double phase_scale = 0x1.757decb9d2b05p-12;
    const float lfo = stock_lfo((float)((double)state.phase * phase_scale), false);
    state.phase += 1.0f;
    if (state.phase > 17640.0f)
        state.phase = (float)((double)state.phase - 0x1.13a000004bc36p+14);

    const float delay = 10.0f + (state.mod_depth * 113.0f) * ((lfo + 1.0f) * 0.5f);
    float modulated_heads = stock_delay_tick(state.mod_delay, MOD_DELAY_LENGTH,
                                            &state.mod_delay_write, delay, delayed_heads);
    modulated_heads = modulated_heads + state.feedback_sample * state.feedback;
    const float limit = 0x1.b33334p+0f;
    if (modulated_heads > limit)
        modulated_heads = limit;
    else if (modulated_heads < -limit)
        modulated_heads = -limit;

    float *const feedback_history = AMPERO_SDRAM;
    const float wet = stock_delay_tick(feedback_history, DELAY_LENGTH, &state.feedback_write,
                                       frames * 0.5f, modulated_heads * state.fade);
    state.feedback_sample = stock_delay_low_pass(&state.feedback_filter, wet, &state.tone_coefficients);
    return state.feedback_sample;
}

static void init(uint16_t *knob, uint16_t *tap)
{
    state.mix = (float)knob[0] * delay_knob_scale;
    state.feedback = (float)knob[1] * delay_knob_scale;
    state.delay_frames = stock_delay_frames(knob[2], knob[5] == 1, *tap, DELAY_LENGTH);
    state.head_mix = 0.0f;
    state.phase = 0.0f;
    memset(state.head_filter, 0, sizeof state.head_filter);
    memset(&state.feedback_filter, 0, sizeof state.feedback_filter);
    clear_delay();
    update_tone((float)knob[3] * delay_knob_scale);
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)extra;
    const float tone = (float)knob[3] * delay_knob_scale;
    const uint16_t mode = knob[4];
    const bool sync = knob[5] == 1;
    const uint16_t trail = knob[6];
    if (tone != state.tone)
        update_tone(tone);

    const float delay_target = stock_delay_frames(knob[2], sync, *tap, DELAY_LENGTH);
    const float mix_step = ((float)knob[0] * delay_knob_scale - state.mix) * delay_smoothing_rate;
    const float feedback_step = ((float)knob[1] * delay_knob_scale - state.feedback) * delay_smoothing_rate;
    const float delay_step = (delay_target - state.delay_frames) * delay_smoothing_rate;

    for (unsigned i = 0; i + 1 < count; i += 2) {
        state.mix += mix_step;
        state.feedback += feedback_step;
        state.delay_frames = sync ? delay_target : state.delay_frames + delay_step;

        const bool enabled = *on != 0;
        if (!enabled && trail != 1) {
            if (trail == 0 && !state.cleared)
                clear_delay();
            continue;
        }

        const float dry = data[i];
        const float wet = process_heads(enabled ? dry : 0.0f, state.delay_frames, mode);
        state.fade = stock_delay_fade(state.fade, 1.0f);
        const float output = stock_delay_mix(dry, wet + state.head_mix, state.mix, enabled);
        data[i] = output;
        data[i + 1] = output;
        if (enabled)
            state.cleared = false;
    }
}

AMPERO_EFFECT(init, process);
