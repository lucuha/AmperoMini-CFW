/* DSP arithmetic and coefficients from DLY 09, Slapback. */
#include "ampero_effect.h"
#pragma clang fp contract(off)
#include "../stock_delay.h"

enum {
    CHANNELS = 2,
    PRE_DELAY_LENGTH = 80,
    PRE_DELAY_FRAMES = 29,
    DELAY_LENGTH = 13230
};

static const DelayLowPassCoefficients low_pass = {
    0x1.138edcp-6f, 0x1.138edcp-5f, -0x1.99de90p+0f, 0x1.562efcp-1f
};

static struct {
    float mix;
    float feedback;
    float delay_frames;
    float fade;
    float wet[CHANNELS];
    bool cleared;
    unsigned pre_write[CHANNELS];
    unsigned delay_write[CHANNELS];
    float pre_delay[CHANNELS][PRE_DELAY_LENGTH];
    DelayLowPass filter[2];
} state;

static void clear_delay(void)
{
    memset(state.pre_write, 0, sizeof state.pre_write);
    memset(state.delay_write, 0, sizeof state.delay_write);
    memset(state.wet, 0, sizeof state.wet);
    memset(state.pre_delay, 0, sizeof state.pre_delay);
    memset(AMPERO_SDRAM, 0, CHANNELS * DELAY_LENGTH * sizeof(float));
    state.cleared = true;
    state.fade = 0.0f;
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    state.mix = (float)knob[0] * delay_knob_scale;
    state.feedback = (float)knob[1] * delay_knob_scale;
    state.delay_frames = stock_delay_frames(knob[2], false, 0, DELAY_LENGTH);
    memset(state.filter, 0, sizeof state.filter);
    clear_delay();
}

static float update_delay(unsigned channel, float input)
{
    float *history = (float *)AMPERO_SDRAM + channel * DELAY_LENGTH;
    float *pre = state.pre_delay[channel];
    unsigned write = state.pre_write[channel];
    pre[write] = input * state.fade;
    if (++write == PRE_DELAY_LENGTH)
        write = 0;
    state.pre_write[channel] = write;
    unsigned read = (write + PRE_DELAY_LENGTH - (PRE_DELAY_FRAMES + 1)) % PRE_DELAY_LENGTH;

    write = state.delay_write[channel];
    history[write] = pre[read];
    if (++write == DELAY_LENGTH)
        write = 0;
    state.delay_write[channel] = write;
    unsigned whole = (unsigned)state.delay_frames;
    float fraction = state.delay_frames - (float)whole;
    read = write + DELAY_LENGTH - whole;
    if (read >= DELAY_LENGTH)
        read -= DELAY_LENGTH;
    unsigned earlier = read ? read - 1 : DELAY_LENGTH - 1;
    float wet = history[earlier] * fraction;
    wet = wet + history[read] * (1.0f - fraction);
    state.wet[channel] = wet;
    return wet;
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    const float mix_speed = ((float)knob[0] * delay_knob_scale - state.mix) * delay_smoothing_rate;
    const float feedback_speed = ((float)knob[1] * delay_knob_scale - state.feedback) * delay_smoothing_rate;
    const float delay_speed = (stock_delay_frames(knob[2], false, 0, DELAY_LENGTH) - state.delay_frames) * delay_smoothing_rate;
    const uint16_t trail = knob[3];

    for (unsigned i = 0; i + 1 < count; i += CHANNELS) {
        state.mix = state.mix + mix_speed;
        state.feedback = state.feedback + feedback_speed;
        state.delay_frames = state.delay_frames + delay_speed;

        bool enabled = *on != 0;
        if (!enabled && trail != 1) {
            if (trail == 0 && !state.cleared)
                clear_delay();
            continue;
        }
        float left = enabled ? data[i] : 0.0f;
        float right = enabled ? data[i + 1] : 0.0f;
        left = left + state.wet[0] * state.feedback;
        right = right + state.wet[1] * state.feedback;
        float first_wet = update_delay(0, left);
        update_delay(1, right);
        state.fade = state.fade + delay_fade_step;
        if (state.fade > 1.0f)
            state.fade = 1.0f;

        float first_filtered = stock_delay_low_pass(&state.filter[0], first_wet, &low_pass);
        float second_filtered = stock_delay_low_pass(&state.filter[1], first_filtered, &low_pass);
        if (enabled)
            state.cleared = false;
        data[i] = data[i] + first_filtered * state.mix;
        data[i + 1] = data[i + 1] + (second_filtered * state.mix) * 0x1.4cccccp+0f;
    }
}

AMPERO_EFFECT(init, process);
