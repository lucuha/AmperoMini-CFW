/* DSP arithmetic and coefficients from DLY 07, PingPong. */
#include "ampero_effect.h"
#pragma clang fp contract(off)
#include "../stock_delay.h"

enum { CHANNELS = 2, DELAY_LENGTH = 176400, FILTERS = 2 };

typedef struct {
    float edge;
    float center;
    float divisor;
    float feedback1;
    float feedback2;
} FilterCoefficients;

/* The stock initializer derives these constant coefficients from two fixed angles. */
static const FilterCoefficients coefficients[FILTERS] = {
    {0x1.60657cp-2f, 0x1.60657cp-1f, 0x1.799f3ep+0f, -0x1.3f3506p-1f, 0x1.0cc184p-1f},
    {0x1.ff959ap-1f, -0x1.ff959ap+0f, 0x1.091d10p+0f, -0x1.ff2b34p+0f, 0x1.edc5e0p-1f},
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

static float filter_sample(float input, DelayLowPass *stage, const FilterCoefficients *coeff)
{
    float output = input * coeff->edge;
    output = output + stage->input[0] * coeff->center;
    output = output + stage->input[1] * coeff->edge;
    output = output - stage->output[0] * coeff->feedback1;
    output = output - stage->output[1] * coeff->feedback2;
    output = output / coeff->divisor;
    stage->input[1] = stage->input[0];
    stage->input[0] = input;
    stage->output[1] = stage->output[0];
    stage->output[0] = output;
    return output;
}

static float update_delay(unsigned channel, float input)
{
    if (input >= 2.0f)
        input = 2.0f;
    else if (input < -2.0f)
        input = -2.0f;
    return stock_delay_tick((float *)AMPERO_SDRAM + channel * DELAY_LENGTH, DELAY_LENGTH,
                            &state.write[channel], state.delay_frames, input * state.fade);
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

        float first_input = state.wet[0] * state.feedback;
        if (enabled)
            first_input = data[i] + first_input;
        float wet[CHANNELS] = {
            update_delay(0, state.wet[1]),
            update_delay(1, first_input),
        };
        for (unsigned channel = 0; channel < CHANNELS; ++channel) {
            for (unsigned stage = 0; stage < FILTERS; ++stage)
                wet[channel] = filter_sample(wet[channel], &state.filter[channel][stage],
                                             &coefficients[stage]);
            state.wet[channel] = wet[channel];
        }

        data[i] = data[i] + wet[1] * state.mix;
        data[i + 1] = data[i + 1] + wet[0] * state.mix;
        state.fade = stock_delay_fade(state.fade, 1.0f);
        if (enabled)
            state.cleared = false;
    }
}

AMPERO_EFFECT(init, process);
