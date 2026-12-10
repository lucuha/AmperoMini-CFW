/* DSP arithmetic and coefficients from DLY 02, PureEko. */
#include "ampero_effect.h"
#pragma clang fp contract(off)
#include "../stock_delay.h"

enum { CHANNELS = 2, DELAY_LENGTH = 176400 };

static struct {
    float mix;
    float feedback;
    float delay_frames;
    float fade;
    float wet[CHANNELS];
    unsigned write[CHANNELS];
    bool cleared;
} state;

static void clear_delay(void)
{
    memset(AMPERO_SDRAM, 0, CHANNELS * DELAY_LENGTH * sizeof(float));
    memset(state.wet, 0, sizeof state.wet);
    memset(state.write, 0, sizeof state.write);
    state.cleared = true;
    state.fade = 0.0f;
}

static void init(uint16_t *knob, uint16_t *tap)
{
    state.mix = (float)knob[0] * delay_knob_scale;
    state.feedback = (float)knob[1] * delay_knob_scale;
    state.delay_frames = stock_delay_frames(knob[2], knob[3] == 1, *tap, DELAY_LENGTH);
    clear_delay();
}

static void update_delay(unsigned channel, float input)
{
    float *const history = (float *)AMPERO_SDRAM + channel * DELAY_LENGTH;
    if (input >= 2.0f)
        input = 2.0f;
    else if (input < -2.0f)
        input = -2.0f;
    unsigned write = state.write[channel];
    history[write] = input * state.fade;
    if (++write == DELAY_LENGTH)
        write = 0;
    state.write[channel] = write;

    unsigned whole = (unsigned)state.delay_frames;
    float fraction = state.delay_frames - (float)whole;
    unsigned read = write + DELAY_LENGTH - whole;
    if (read >= DELAY_LENGTH)
        read -= DELAY_LENGTH;
    unsigned earlier = read ? read - 1 : DELAY_LENGTH - 1;
    float wet = history[read] * (1.0f - fraction);
    state.wet[channel] = wet + history[earlier] * fraction;
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)extra;
    const bool sync = knob[3] == 1;
    const float delay_target = stock_delay_frames(knob[2], sync, *tap, DELAY_LENGTH);
    const float mix_speed = ((float)knob[0] * delay_knob_scale - state.mix) * delay_smoothing_rate;
    const float feedback_speed = ((float)knob[1] * delay_knob_scale - state.feedback) * delay_smoothing_rate;
    const float delay_speed = (delay_target - state.delay_frames) * delay_smoothing_rate;
    const uint16_t trail = knob[4];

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
            data[i + channel] = stock_delay_mix(data[i + channel], state.wet[channel],
                                          state.mix, enabled);
        }
        state.fade = state.fade + delay_fade_step;
        if (state.fade > 1.0f)
            state.fade = 1.0f;
        if (enabled)
            state.cleared = false;
    }
}

AMPERO_EFFECT(init, process);
