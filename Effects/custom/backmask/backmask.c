/* DSP arithmetic and coefficients from DLY 06, Backmask. */
#include "ampero_effect.h"
#pragma clang fp contract(off)
#include "../stock_delay.h"

enum {
    CHANNELS = 2,
    DELAY_LENGTH = 176401,
    MAX_DELAY_FRAMES = 88200,
    WINDOW_FRAMES = 128
};

typedef struct {
    int write;
    int next_reverse_read;
    int window_position;
    float feedback_sample;
} ChannelState;

static struct {
    float mix;
    float feedback;
    float delay_frames;
    float wet_level;
    float input_gain;
    float output_gain;
    ChannelState channel[CHANNELS];
} state;

static void init(uint16_t *knob, uint16_t *tap)
{
    state.mix = (float)knob[0] * delay_knob_scale;
    state.feedback = (float)knob[1] * delay_knob_scale;
    state.delay_frames = stock_delay_frames(knob[2], (uint8_t)knob[3] == 1,
                                            *tap, MAX_DELAY_FRAMES);
    state.wet_level = 0.5f;
    state.input_gain = 0.0f;
    state.output_gain = 0.0f;
    memset(state.channel, 0, sizeof state.channel);
    for (unsigned channel = 0; channel < CHANNELS; ++channel)
        state.channel[channel].next_reverse_read = -1;
    memset(AMPERO_SDRAM, 0, CHANNELS * DELAY_LENGTH * sizeof(float));
}

static int wrap_read(int read)
{
    return read < 0 ? read + DELAY_LENGTH : read;
}

static float interpolate(const float *history, int read, float fraction)
{
    float value = history[wrap_read(read - 1)] * fraction;
    return value + history[read] * (1.0f - fraction);
}

static float update_delay(unsigned channel, float input)
{
    ChannelState *const info = &state.channel[channel];
    float *const history = (float *)AMPERO_SDRAM + channel * DELAY_LENGTH;
    const int whole = (int)state.delay_frames;
    const float fraction = state.delay_frames - (float)whole;
    history[info->write] = input;
    int forward_read = wrap_read(info->write - whole);
    info->feedback_sample = interpolate(history, forward_read, fraction);

    if (info->window_position >= whole) {
        info->next_reverse_read = info->write - 1;
        info->window_position = 0;
    }
    int reverse_read = wrap_read(info->next_reverse_read);
    float reversed = interpolate(history, reverse_read, fraction);
    info->next_reverse_read = wrap_read(reverse_read - 1);
    float position = (float)info->window_position;
    if (position < (float)WINDOW_FRAMES) {
        reversed = (position / (float)WINDOW_FRAMES) * reversed;
    } else {
        float remaining = ((float)whole - position) - 1.0f;
        if (remaining < (float)WINDOW_FRAMES)
            reversed = (remaining / (float)WINDOW_FRAMES) * reversed;
    }
    if (++info->write == DELAY_LENGTH)
        info->write = 0;
    ++info->window_position;
    return reversed;
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)extra;
    bool enabled = *on != 0;
    bool trailing = enabled || (uint8_t)knob[4] != 0;
    bool sync = (uint8_t)knob[3] == 1;
    float mix_target = trailing ? (float)knob[0] * delay_knob_scale : 0.0f;
    float feedback_target = (float)knob[1] * delay_knob_scale;
    float delay_target = stock_delay_frames(knob[2], sync, *tap, MAX_DELAY_FRAMES);
    float delay_speed = (delay_target - state.delay_frames) * delay_smoothing_rate;

    for (unsigned i = 0; i + 1 < count; i += CHANNELS) {
        state.mix = stock_delay_fade(state.mix, mix_target);
        state.feedback = stock_delay_fade(state.feedback, feedback_target);
        state.wet_level = stock_delay_fade(state.wet_level, 0.5f);
        state.input_gain = stock_delay_fade(state.input_gain, (float)enabled);
        state.output_gain = stock_delay_fade(state.output_gain, (float)trailing);
        state.delay_frames = (uint8_t)knob[3] != 0 ? delay_target : state.delay_frames + delay_speed;

        float crossfade = state.mix < 0.5f ? state.mix : 1.0f - state.mix;
        float branch_gain = (crossfade * crossfade) * 4.0f;
        for (unsigned channel = 0; channel < CHANNELS; ++channel) {
            float dry = data[i + channel];
            float input = dry * state.input_gain;
            const float feedback = state.channel[channel].feedback_sample * state.feedback;
            input = input + feedback * state.output_gain;
            float reversed = update_delay(channel, input);
            const float wet = reversed * state.output_gain;
            const float dry_enabled = dry * state.input_gain;
            float mixed = state.mix < 0.5f
                ? dry_enabled + wet * branch_gain
                : wet + dry_enabled * branch_gain;
            mixed = (mixed * 2.0f) * state.wet_level;
            data[i + channel] = mixed + dry * (1.0f - state.input_gain);
        }
    }
}

AMPERO_EFFECT(init, process);
