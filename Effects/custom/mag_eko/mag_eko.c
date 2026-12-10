/* DSP arithmetic and coefficients from DLY 04, MagEko. */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)
#include "../stock_delay.h"
#include "../stock_lfo.h"

enum {
    CHANNELS = 2,
    DELAY_LENGTH = 176400,
    MOD_DELAY_LENGTH = 618,
    MOD_DELAY_FRAMES = 352,
    MOD_PERIOD = 73500
};

static const DelayLowPassCoefficients low_pass = {
    0x1.1b8fa4p-6f, 0x1.1b8fa4p-5f, -0x1.a5c5f2p+0f, 0x1.6efddap-1f,
};

typedef struct {
    unsigned phase_sample;
    unsigned mod_write;
    unsigned delay_write;
    float wet;
    DelayLowPass filter;
    float high_pass_input;
    float high_pass_output;
} Channel;

static struct {
    Channel channel[CHANNELS];
    float delay_frames;
    float fade;
    bool cleared;
} state;

static void clear_delay(void)
{
    memset(AMPERO_SDRAM, 0, CHANNELS * (MOD_DELAY_LENGTH + DELAY_LENGTH) * sizeof(float));
    for (unsigned i = 0; i < CHANNELS; ++i) {
        Channel *channel = &state.channel[i];
        channel->phase_sample = 0;
        channel->mod_write = 0;
        channel->delay_write = 0;
        channel->wet = 0.0f;
    }
    /* Bypass clears the delay lines while retaining their filter histories. */
    state.fade = 0.0f;
    state.cleared = true;
}

static void init(uint16_t *knob, uint16_t *tap)
{
    memset(state.channel, 0, sizeof state.channel);
    state.delay_frames = stock_delay_frames(knob[2], knob[3] == 1, *tap, DELAY_LENGTH);
    clear_delay();
}

static float modulated_input(Channel *channel, float *history, float input)
{
    const double phase_step = 0x1.668d5f45b5a92p-15;
    float phase = (float)((double)channel->phase_sample * phase_step);
    float modulation = __builtin_fabsf(stock_lfo(phase, false)) * 265.0f;
    const int whole = (int)modulation;
    float fraction = modulation - (float)whole;
    if (++channel->phase_sample == MOD_PERIOD)
        channel->phase_sample = 1;

    const unsigned write = channel->mod_write;
    history[write] = input * state.fade;
    channel->mod_write = write + 1u == MOD_DELAY_LENGTH ? 0u : write + 1u;
    int read = (int)write - MOD_DELAY_FRAMES - whole;
    if (read < 0)
        read += MOD_DELAY_LENGTH;
    const int earlier = read ? read - 1 : MOD_DELAY_LENGTH - 1;
    float delayed = history[earlier] * fraction;
    delayed = delayed + history[read] * (1.0f - fraction);
    return (input + delayed) * 0.5f;
}

static float delay_output(Channel *channel, float *history, float input, float feedback)
{
    float wet = stock_delay_tick(history, DELAY_LENGTH, &channel->delay_write,
                                 state.delay_frames, input * state.fade);
    float filtered = stock_delay_low_pass(&channel->filter, wet, &low_pass) * feedback;
    const float gain = 0x1.fc60dcp-1f;
    float output = filtered * gain;
    output = output + channel->high_pass_input * -gain;
    output = output - channel->high_pass_output * -0x1.f8c1b8p-1f;
    channel->high_pass_input = filtered;
    channel->high_pass_output = output;
    return output;
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)extra;
    const bool sync = knob[3] == 1;
    const uint16_t trail = knob[4];
    const float delay_target = stock_delay_frames(knob[2], sync, *tap, DELAY_LENGTH);
    const float mix = (float)knob[0] * delay_knob_scale;
    const float feedback = (float)knob[1] * delay_knob_scale;
    const float delay_speed = (delay_target - state.delay_frames) * delay_smoothing_rate;
    float *mod_history = AMPERO_SDRAM;
    float *history = mod_history + CHANNELS * MOD_DELAY_LENGTH;

    for (unsigned i = 0; i + 1 < count; i += CHANNELS) {
        state.delay_frames = sync ? delay_target : state.delay_frames + delay_speed;
        const bool enabled = *on != 0;
        if (!enabled && trail != 1) {
            if (trail == 0 && !state.cleared)
                clear_delay();
            continue;
        }

        for (unsigned ch = 0; ch < CHANNELS; ++ch) {
            Channel *channel = &state.channel[ch];
            float dry = data[i + ch];
            float input = channel->wet;
            if (enabled)
                input = input + modulated_input(channel, mod_history + ch * MOD_DELAY_LENGTH, dry);
            channel->wet = delay_output(channel, history + ch * DELAY_LENGTH, input, feedback);
            data[i + ch] = dry + channel->wet * mix;
        }
        state.fade = stock_delay_fade(state.fade, 1.0f);
        if (enabled)
            state.cleared = false;
    }
}

AMPERO_EFFECT(init, process);
