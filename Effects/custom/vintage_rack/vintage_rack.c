/* DSP arithmetic and coefficients from DLY 10, VintageRack. */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)
#include "../stock_delay.h"
#include "../stock_delay_tone.h"

enum { CHANNELS = 2, DELAY_LENGTH = 176400, MOD_LENGTH = 257 };

typedef struct {
    float wet;
    float phase;
    float direction;
    unsigned delay_write;
    unsigned mod_write;
} DelayChannel;

static struct {
    DelayChannel channel[CHANNELS];
    DelayLowPass filter[CHANNELS];
    DelayLowPassCoefficients coefficients;
    float mod_history[CHANNELS][MOD_LENGTH];
    float mix;
    float feedback;
    float delay_frames;
    float tone;
    float fade;
    float held[CHANNELS];
    unsigned hold_frames;
    bool cleared;
} state;

static DelayLowPassCoefficients tone_coefficients(float tone)
{
    const float angle = (1000.0f + tone * 4000.0f) * 0x1.921fb6p+1f / 44100.0f;
    return stock_delay_tone(angle);
}

static void clear_delay(void)
{
    memset(state.channel, 0, sizeof state.channel);
    state.channel[0].direction = 1.0f;
    state.channel[1].phase = 1.0f;
    state.channel[1].direction = -1.0f;
    memset(state.mod_history, 0, sizeof state.mod_history);
    memset(AMPERO_SDRAM, 0, CHANNELS * DELAY_LENGTH * sizeof(float));
    state.fade = 0.0f;
    state.cleared = true;
}

static void init(uint16_t *knob, uint16_t *tap)
{
    state.mix = (float)knob[0] * delay_knob_scale;
    state.feedback = (float)knob[1] * delay_knob_scale;
    /* The stock initializer scales the time control before truncating it. */
    const uint16_t initial_time = (uint16_t)((float)knob[2] * delay_knob_scale);
    state.delay_frames = stock_delay_frames(initial_time, knob[5] == 1, *tap, DELAY_LENGTH);
    state.tone = (float)knob[4] * delay_knob_scale;
    state.coefficients = tone_coefficients(state.tone);
    memset(state.filter, 0, sizeof state.filter);
    memset(state.held, 0, sizeof state.held);
    state.hold_frames = 0;
    clear_delay();
}

static float modulate(unsigned channel, float input, float depth)
{
    DelayChannel *state_channel = &state.channel[channel];
    float *history = state.mod_history[channel];
    state_channel->phase += state_channel->direction * 0x1.7c6f8cp-14f;
    if (state_channel->phase >= 1.0f) {
        state_channel->direction = -1.0f;
        state_channel->phase = 1.0f;
    } else if (state_channel->phase <= 0.0f) {
        state_channel->direction = 1.0f;
        state_channel->phase = 0.0f;
    }

    const float delay = 10.0f + (state_channel->phase * 91.0f) * depth;
    const int whole = (int)delay;
    const float fraction = delay - (float)whole;
    const unsigned write = state_channel->mod_write;
    history[write] = input;
    state_channel->mod_write = write + 1 == MOD_LENGTH ? 0 : write + 1;
    int read = (int)write - 144 - whole;
    if (read < 0)
        read += MOD_LENGTH;
    const int earlier = read == 0 ? MOD_LENGTH - 1 : read - 1;
    return history[earlier] * fraction + history[read] * (1.0f - fraction);
}

static float quantize(float sample)
{
    const float scale = 4095.0f;
    const float magnitude = __builtin_fabsf(sample) * scale;
    const float level = (float)(int32_t)((double)magnitude + 0.5) / scale;
    return sample < 0.0f ? -level : level;
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)extra;
    const float target_mix = (float)knob[0] * delay_knob_scale;
    const float target_feedback = (float)knob[1] * delay_knob_scale;
    const float depth = (float)knob[3] * delay_knob_scale;
    const float target_tone = (float)knob[4] * delay_knob_scale;
    const bool sync = knob[5] == 1;
    const uint16_t trail = knob[6];
    const float target_delay = stock_delay_frames(knob[2], sync, *tap, DELAY_LENGTH);
    const float mix_step = (target_mix - state.mix) * delay_smoothing_rate;
    const float feedback_step = (target_feedback - state.feedback) * delay_smoothing_rate;
    const float delay_step = (target_delay - state.delay_frames) * delay_smoothing_rate;
    const float tone_step = (target_tone - state.tone) * delay_smoothing_rate;
    float *history = AMPERO_SDRAM;

    for (unsigned i = 0; i + 1 < count; i += CHANNELS) {
        state.mix += mix_step;
        state.feedback += feedback_step;
        state.delay_frames = sync ? target_delay : state.delay_frames + delay_step;
        if (state.tone != target_tone) {
            state.tone += tone_step;
            state.coefficients = tone_coefficients(state.tone);
        }

        const bool enabled = *on != 0;
        if (!enabled && trail != 1) {
            if (trail == 0 && !state.cleared)
                clear_delay();
            continue;
        }

        for (unsigned ch = 0; ch < CHANNELS; ++ch) {
            DelayChannel *channel = &state.channel[ch];
            float input = channel->wet * state.feedback;
            if (enabled)
                input = modulate(ch, data[i + ch], depth) + input;
            if (input >= 2.0f)
                input = 2.0f;
            else if (input < -2.0f)
                input = -2.0f;
            const unsigned write = channel->delay_write;
            const unsigned next = write + 1 == DELAY_LENGTH ? 0 : write + 1;
            float *line = history + ch * DELAY_LENGTH;
            line[write] = input * state.fade;
            channel->delay_write = next;
            const unsigned whole = (unsigned)state.delay_frames;
            const float fraction = state.delay_frames - (float)whole;
            const unsigned read = next >= whole ? next - whole : next + DELAY_LENGTH - whole;
            const unsigned earlier = read == 0 ? DELAY_LENGTH - 1 : read - 1;
            channel->wet = line[read] * (1.0f - fraction) + line[earlier] * fraction;
        }
        state.fade = stock_delay_fade(state.fade, 1.0f);

        const bool take_sample = state.hold_frames == 2;
        if (take_sample)
            state.hold_frames = 0;
        ++state.hold_frames;
        for (unsigned ch = 0; ch < CHANNELS; ++ch) {
            const float filtered = stock_delay_low_pass(&state.filter[ch], state.channel[ch].wet,
                                                         &state.coefficients);
            if (take_sample)
                state.held[ch] = filtered;
            const float wet = quantize(state.held[ch]) * 0.8f;
            data[i + ch] = stock_delay_mix(data[i + ch], wet, state.mix, enabled);
        }
        if (enabled)
            state.cleared = false;
    }
}

AMPERO_EFFECT(init, process);
