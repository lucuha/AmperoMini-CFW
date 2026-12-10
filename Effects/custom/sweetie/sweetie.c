/* DSP arithmetic and coefficients from DLY 00, Sweetie. */
#include "ampero_effect.h"
#pragma clang fp contract(off)
#include "../stock_delay.h"

enum { DELAY_LENGTH = 176400, FIR_TAPS = 40, SUBSAMPLES = 4 };

#include "stock_tables.h"

static const BiquadCoefficients pre_mix = {
    {-0x1.c7022ap+1f, -0x1.9dce0cp-3f, 0x1.ad254ap+1f},
    {-0x1.3381fap-2f, -0x1.2eaff8p-2f},
};

static const BiquadCoefficients output_filter = {
    {-0x1.784574p-3f, -0x1.ae2bfep-5f, 0x1.0cba74p-3f},
    {-0x1.3fab9ep-4f, -0x1.a2450cp-1f},
};

static struct {
    float mix;
    float feedback;
    float delay_frames;
    float fade;
    float feedback_sample;
    float prior_delay_sample;
    float dc_input;
    float dc_output;
    float tone_input;
    float tone_output;
    float fir[FIR_TAPS];
    unsigned write;
    bool cleared;
    ThirdOrderFilter pre_delay;
    ThirdOrderFilter post_tone;
    DelayLowPass pre_filter;
    DelayLowPass post_filter;
    DelayLowPass output;
} state;

static float feedback_for_knob(uint16_t knob)
{
    const unsigned index = knob > UINT8_MAX ? UINT8_MAX : knob;
    return feedback_curve[index] * 0x1.99999ap-1f;
}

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
    state.feedback = feedback_for_knob(knob[1]);
    state.delay_frames = stock_delay_frames(knob[2], knob[3] == 1, *tap, DELAY_LENGTH);
    clear_delay();
}

static float clip(float x)
{
    const float limit = 0x1.b33334p+0f;
    if (x > limit)
        return limit;
    return x < -limit ? -limit : x;
}

static float waveshape(float input)
{
    const float sign = input < 0.0f ? -1.0f : 1.0f;
    const float magnitude = input < 0.0f ? -input : input;
    const float squared = input * input;
    float denominator = (magnitude * magnitude) * magnitude;
    denominator = denominator + squared * -0x1.dde69ap-2f;
    denominator = denominator + magnitude * -0x1.241894p+0f;
    denominator = denominator + 0x1.4645a2p+1f;
    float numerator = ((magnitude * 0x1.03126ep+1f) * magnitude) * magnitude;
    numerator = numerator + squared * -0x1.920c4ap+1f;
    numerator = numerator + magnitude * 0x1.8d4fe0p+1f;
    return (numerator * sign) / denominator;
}

static float oversample(float current)
{
    float previous = state.prior_delay_sample;
    float increment = (current - previous) / 3.0f;
    memmove(state.fir + SUBSAMPLES, state.fir, (FIR_TAPS - SUBSAMPLES) * sizeof(float));
    state.fir[3] = waveshape(previous);
    state.fir[2] = waveshape(previous + increment);
    state.fir[1] = waveshape(previous + increment * 2.0f);
    state.fir[0] = waveshape(previous + increment * 3.0f);
    state.prior_delay_sample = current;

    float output = 0.0f;
    for (unsigned i = FIR_TAPS; i > 0; --i)
        output = output + fir_coefficients[i - 1] * state.fir[i - 1];
    return output;
}

static float delay_sample(float input)
{
    float shaped = stock_delay_third_order(clip(input) * state.fade, &state.pre_delay, &delay_input);
    float wet = stock_delay_tick(AMPERO_SDRAM, DELAY_LENGTH, &state.write,
                                 state.delay_frames, shaped);
    wet = oversample(wet * 1.5f);
    float time_normalized = (state.delay_frames - 882.0f) / 175518.0f;
    float tone = wet * tone_coefficients[0];
    tone = tone + state.tone_input * tone_coefficients[1];
    tone = tone - state.tone_output * (-time_normalized - 0x1.0e6d2ep+0f);
    tone = tone / (time_normalized + 0x1.3ab764p+0f);
    state.tone_input = wet;
    state.tone_output = tone;
    tone = stock_delay_third_order(tone, &state.post_tone, &delay_output);
    return clip(stock_delay_biquad(tone, &state.post_filter, &delay_post));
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
    const float feedback_speed = (feedback_for_knob(knob[1]) - state.feedback)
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

        float dry = stock_delay_biquad(data[i], &state.pre_filter, &pre_mix);
        float dc = state.feedback_sample * 0x1.f68124p-1f;
        dc = dc + state.dc_input * -0x1.f68124p-1f;
        dc = dc - state.dc_output * -0x1.ed0248p-1f;
        state.dc_input = state.feedback_sample;
        state.dc_output = dc;
        float drive = enabled ? dry + dc * state.feedback : dc * state.feedback;
        state.feedback_sample = delay_sample(drive);
        state.fade = stock_delay_fade(state.fade, 1.0f);
        float output = stock_delay_biquad(dry + state.feedback_sample * state.mix,
                              &state.output, &output_filter);
        data[i] = output;
        data[i + 1] = output;
        if (enabled)
            state.cleared = false;
    }
}

AMPERO_EFFECT(init, process);
