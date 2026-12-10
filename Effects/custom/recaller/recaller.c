/* DSP arithmetic and coefficients from DLY 01, Recaller. */
#include "ampero_effect.h"
#pragma clang fp contract(off)
#include "../stock_delay.h"

enum { DELAY_LENGTH = 176400 };

static const BiquadCoefficients delay_filter = {
    {0x1.77769ep-5f, 0x1.77769ep-4f, 0x1.77769ep-5f},
    {-0x1.5e9ba0p+0f, 0x1.010202p-1f},
};

static const ThirdOrderCoefficients tone_filter = {
    {0x1.7be1fcp-4f, 0x1.7c08aap-4f, -0x1.7b94a0p-4f, -0x1.7bbb4ep-4f},
    {-0x1.4eb6e2p+1f, 0x1.3188f0p+1f, -0x1.8b34e2p-1f},
};

static const BiquadCoefficients high_cut = {
    {0x1.205bc0p-8f, 0x1.23a29cp-7f, 0x1.205bc0p-8f},
    {-0x1.966784p+0f, 0x1.2d12acp-1f},
};

static const BiquadCoefficients low_cut = {
    {0x1.bb19d6p-1f, -0x1.bb19d6p+0f, 0x1.bb19d6p-1f},
    {-0x1.bbcd36p+0f, 0x1.80aa64p-1f},
};

static struct {
    float mix;
    float feedback;
    float delay_frames;
    float fade;
    float feedback_sample;
    float pre_input;
    float pre_output;
    float variable_input;
    float variable_output;
    unsigned write;
    bool cleared;
    DelayLowPass delay_in;
    DelayLowPass delay_out;
    ThirdOrderFilter tone;
    DelayLowPass high[2];
    DelayLowPass low;
} state;

static void clear_delay(void)
{
    memset(AMPERO_SDRAM, 0, DELAY_LENGTH * sizeof(float));
    state.feedback_sample = 0.0f;
    state.write = 0;
    state.fade = 0.0f;
    state.cleared = true;
}

static void init(uint16_t *knob, uint16_t *tap)
{
    memset(&state, 0, sizeof state);
    state.mix = (float)knob[0] * delay_knob_scale;
    state.feedback = (float)knob[1] * delay_knob_scale;
    state.delay_frames = stock_delay_frames(knob[2], knob[3] == 1, *tap, DELAY_LENGTH);
    clear_delay();
}

static float clip(float input)
{
    const float limit = 0x1.b33334p+0f;
    if (input > limit)
        return limit;
    return input < -limit ? -limit : input;
}

static float delay_sample(float input)
{
    float x = stock_delay_biquad(clip(input) * state.fade, &state.delay_in, &delay_filter);
    float filtered = x * 0x1.71e9d8p-5f;
    filtered = filtered + state.pre_input * 0x1.71e9d8p-5f;
    filtered = filtered - state.pre_output * -0x1.426b5ap-1f;
    state.pre_input = x;
    state.pre_output = filtered;

    float wet = stock_delay_tick(AMPERO_SDRAM, DELAY_LENGTH, &state.write,
                                 state.delay_frames, filtered);
    float time_normalized = (state.delay_frames - 882.0f) / 175518.0f;
    float variable = wet * 0x1.bae626p-4f;
    variable = variable + state.variable_input * 0x1.bae626p-4f;
    variable = variable - state.variable_output * (-time_normalized - 0x1.114676p-2f);
    variable = variable / (time_normalized + 0x1.eeb98ap-2f);
    state.variable_input = wet;
    state.variable_output = variable;

    filtered = stock_delay_biquad(variable, &state.delay_out, &delay_filter);
    filtered = stock_delay_third_order(filtered, &state.tone, &tone_filter);
    filtered = stock_delay_biquad(filtered, &state.high[0], &high_cut);
    filtered = stock_delay_biquad(filtered, &state.high[1], &high_cut);
    filtered = stock_delay_biquad(filtered, &state.low, &low_cut);
    float feedback = filtered * -0x1.483484p+1f;
    feedback = feedback * state.feedback;
    state.feedback_sample = clip(feedback * 0x1.666666p-2f);
    return filtered * -0x1.8f5c28p-2f;
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)extra;
    const bool sync = knob[3] == 1;
    const uint16_t trail = knob[4];
    const float delay_target = stock_delay_frames(knob[2], sync, *tap, DELAY_LENGTH);
    const float mix_speed = ((float)knob[0] * delay_knob_scale - state.mix) * delay_smoothing_rate;
    const float feedback_speed = ((float)knob[1] * delay_knob_scale - state.feedback)
        * delay_smoothing_rate;
    const float delay_speed = (delay_target - state.delay_frames) * delay_smoothing_rate;

    for (unsigned i = 0; i + 1 < count; i += 2) {
        state.mix = state.mix + mix_speed;
        state.feedback = state.feedback + feedback_speed;
        state.delay_frames = sync ? delay_target : state.delay_frames + delay_speed;
        bool enabled = *on != 0;
        if (!enabled && trail != 1) {
            if (trail == 0 && !state.cleared)
                clear_delay();
            continue;
        }

        float dry = -(data[i] * 0x1.2b923cp+1f);
        float input = state.feedback_sample;
        if (enabled)
            input = dry * -0x1.c92492p+0f + input;
        float wet = delay_sample(input);
        state.fade = stock_delay_fade(state.fade, 1.0f);
        float dry_gain = enabled ? 1.0f - state.mix : 1.0f;
        float mixed = dry_gain * dry + wet * state.mix;
        float output = mixed * 0x1.99999ap-1f;
        data[i] = output;
        data[i + 1] = output;
        if (enabled)
            state.cleared = false;
    }
}

AMPERO_EFFECT(init, process);
