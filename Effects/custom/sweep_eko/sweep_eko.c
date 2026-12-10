/* DSP arithmetic and coefficients from DLY 11, SweepEko. */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)
#include "../stock_delay_mod.h"
#include "../stock_lfo.h"

enum { CHANNELS = 2, DELAY_LENGTH = 176400 };

typedef struct {
    unsigned write;
    float delayed;
    float phase;
    float direction;
    DelayLowPass filter;
} Channel;

static struct {
    float mix;
    float feedback;
    float delay_frames;
    float sweep_depth;
    float sweep_rate;
    float fade;
    bool cleared;
    Channel channel[CHANNELS];
} state;

static float sweep_rate(uint16_t knob, bool sync, uint16_t tap)
{
    return stock_delay_mod_rate(knob, sync, tap, 0x1.305a24p-19f, 0x1.d6cb72p-13f);
}

static void clear_delay(void)
{
    memset(AMPERO_SDRAM, 0, CHANNELS * DELAY_LENGTH * sizeof(float));
    state.channel[0].write = 0;
    state.channel[0].delayed = 0.0f;
    state.channel[1].delayed = 0.0f;
    state.fade = 0.0f;
    state.cleared = true;
}

static void init(uint16_t *knob, uint16_t *tap)
{
    memset(state.channel, 0, sizeof state.channel);
    state.channel[0].direction = 1.0f;
    state.channel[1].direction = -1.0f;
    state.channel[1].phase = 1.0f;
    state.mix = (float)knob[0] * delay_knob_scale;
    state.feedback = (float)knob[1] * delay_knob_scale;
    state.delay_frames = stock_delay_frames(knob[2], knob[6] == 1, *tap, DELAY_LENGTH);
    state.sweep_depth = (float)knob[3] * delay_knob_scale;
    state.sweep_rate = sweep_rate(knob[4], knob[5] == 1, *tap);
    clear_delay();
}

static float sweep_output(Channel *channel, float *history, float input)
{
    const float limit = 0x1.b33334p+0f;
    input = input * state.fade;
    if (input > limit)
        input = limit;
    else if (input < -limit)
        input = -limit;
    channel->delayed = stock_delay_tick(history, DELAY_LENGTH, &channel->write,
                                       state.delay_frames, input * state.fade);

    channel->phase = channel->phase + channel->direction * state.sweep_rate;
    if (channel->phase >= 1.0f) {
        channel->phase = 1.0f;
        channel->direction = -1.0f;
    } else if (channel->phase < 0.0f) {
        channel->phase = 0.0f;
        channel->direction = 1.0f;
    }

    float frequency = 100.0f + (channel->phase * 2900.0f) * state.sweep_depth;
    float tangent = stock_lfo_tan((frequency * 0x1.921fb6p+1f) / 44100.0f);
    float squared = tangent * tangent;
    float denominator = (tangent + 5.0f * squared) + 5.0f;
    float gain = tangent / denominator;
    BiquadCoefficients filter = {
        .b = {gain, 0.0f, -gain},
        .a = {
            (10.0f * (squared - 1.0f)) / denominator,
            ((5.0f * squared - tangent) + 5.0f) / denominator,
        },
    };
    return stock_delay_biquad(channel->delayed, &channel->filter, &filter) * 4.0f;
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)extra;
    const bool sweep_sync = knob[5] == 1;
    const bool time_sync = knob[6] == 1;
    const uint16_t trail = knob[7];
    const float delay_target = stock_delay_frames(knob[2], time_sync, *tap, DELAY_LENGTH);
    const float rate_target = sweep_rate(knob[4], sweep_sync, *tap);
    const float mix_speed = ((float)knob[0] * delay_knob_scale - state.mix) * delay_smoothing_rate;
    const float feedback_speed = ((float)knob[1] * delay_knob_scale - state.feedback)
        * delay_smoothing_rate;
    const float depth_speed = ((float)knob[3] * delay_knob_scale - state.sweep_depth)
        * delay_smoothing_rate;
    const float delay_speed = (delay_target - state.delay_frames) * delay_smoothing_rate;
    const float rate_speed = (rate_target - state.sweep_rate) * delay_smoothing_rate;
    float *history = AMPERO_SDRAM;

    for (unsigned i = 0; i + 1 < count; i += CHANNELS) {
        state.mix = state.mix + mix_speed;
        state.feedback = state.feedback + feedback_speed;
        state.sweep_depth = state.sweep_depth + depth_speed;
        state.delay_frames = time_sync ? delay_target : state.delay_frames + delay_speed;
        state.sweep_rate = sweep_sync ? rate_target : state.sweep_rate + rate_speed;
        const bool enabled = *on != 0;
        if (!enabled && trail != 1) {
            if (trail == 0 && !state.cleared)
                clear_delay();
            continue;
        }

        for (unsigned ch = 0; ch < CHANNELS; ++ch) {
            Channel *channel = &state.channel[ch];
            float dry = data[i + ch];
            float input = channel->delayed * state.feedback;
            if (enabled)
                input = dry + input;
            float wet = sweep_output(channel, history + ch * DELAY_LENGTH, input);
            data[i + ch] = dry + wet * state.mix;
        }
        state.fade = stock_delay_fade(state.fade, 1.0f);
        if (enabled)
            state.cleared = false;
    }
}

AMPERO_EFFECT(init, process);
