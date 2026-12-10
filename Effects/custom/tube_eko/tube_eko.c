/* DSP arithmetic and coefficients from DLY 05, TubeEko. */
#include "ampero_effect.h"
#pragma clang fp contract(off)
#include "../stock_delay.h"

enum { CHANNELS = 2, DELAY_LENGTH = 176400, FILTERS = 2 };

static const DelayLowPassCoefficients low_pass[FILTERS] = {
    {0x1.244cacp-6f, 0x1.244cacp-5f, -0x1.b2c558p+0f, 0x1.8a1446p-1f},
    {0x1.40fa04p-5f, 0x1.40fa04p-4f, -0x1.95da4ep+0f, 0x1.7bf31ep-1f},
};

static struct {
    float mix;
    float feedback;
    float delay_frames;
    float fade;
    float wet[CHANNELS];
    unsigned write[CHANNELS];
    bool cleared;
    DelayLowPass filter[CHANNELS][FILTERS];
} state;

static void clear_delay(void)
{
    memset(AMPERO_SDRAM, 0, CHANNELS * DELAY_LENGTH * sizeof(float));
    memset(state.wet, 0, sizeof state.wet);
    memset(state.write, 0, sizeof state.write);
    state.fade = 0.0f;
    state.cleared = true;
}

static void init(uint16_t *knob, uint16_t *tap)
{
    state.mix = (float)knob[0] * delay_knob_scale;
    state.feedback = (float)knob[1] * delay_knob_scale;
    state.delay_frames = stock_delay_frames(knob[2], knob[3] == 1, *tap, DELAY_LENGTH);
    memset(state.filter, 0, sizeof state.filter);
    clear_delay();
}

static void update_delay(unsigned channel, float input)
{
    float *history = (float *)AMPERO_SDRAM + channel * DELAY_LENGTH;
    const float clip = 0x1.b33334p+0f;
    if (input > clip)
        input = clip;
    else if (input < -clip)
        input = -clip;

    state.wet[channel] = stock_delay_tick(history, DELAY_LENGTH, &state.write[channel],
                                          state.delay_frames, input * state.fade);
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)extra;
    const bool sync = knob[3] == 1;
    const uint16_t trail = knob[4];
    const float delay_target = stock_delay_frames(knob[2], sync, *tap, DELAY_LENGTH);
    const float mix_target = (float)knob[0] * delay_knob_scale;
    const float mix_speed = (mix_target - state.mix) * delay_smoothing_rate;
    const float feedback_speed = ((float)knob[1] * delay_knob_scale - state.feedback)
        * delay_smoothing_rate;
    const float delay_speed = (delay_target - state.delay_frames) * delay_smoothing_rate;

    for (unsigned i = 0; i + 1 < count; i += CHANNELS) {
        state.mix = state.mix + mix_speed;
        state.feedback = state.feedback + feedback_speed;
        state.delay_frames = sync ? delay_target : state.delay_frames + delay_speed;
        bool enabled = *on != 0;
        if (!enabled && trail != 1) {
            if (trail == 0 && !state.cleared)
                clear_delay();
            continue;
        }

        for (unsigned channel = 0; channel < CHANNELS; ++channel) {
            float input = state.wet[channel] * state.feedback;
            if (enabled)
                input = data[i + channel] + input;
            update_delay(channel, input);
            float wet = state.wet[channel];
            for (unsigned stage = 0; stage < FILTERS; ++stage)
                wet = stock_delay_low_pass(&state.filter[channel][stage], wet, &low_pass[stage]);
            data[i + channel] = data[i + channel] + wet * (enabled ? mix_target : state.mix);
        }
        state.fade = stock_delay_fade(state.fade, 1.0f);
        if (enabled)
            state.cleared = false;
    }
}

AMPERO_EFFECT(init, process);
