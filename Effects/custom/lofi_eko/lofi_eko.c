/* DSP arithmetic and coefficients from DLY 13, LofiEko. */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)
#include "../bitkrusher_fx1/quantize.h"
#include "../stock_delay_mod.h"

enum { CHANNELS = 2, DELAY_LENGTH = 176400 };

typedef struct {
    unsigned write;
    float delayed;
    float hold_count;
    float held;
    DelayLowPass low_pass;
} LofiChannel;

static struct {
    float mix;
    float feedback;
    float delay_frames;
    float fidelity;
    float crush;
    float fade;
    bool cleared;
    LofiChannel channel[CHANNELS];
} state;

static const DelayLowPassCoefficients low_pass = {
    .end = 0x1.138edcp-6f,
    .middle = 0x1.138edcp-5f,
    .feedback1 = -0x1.99de90p+0f,
    .feedback2 = 0x1.562efcp-1f,
};

static void clear_delay(void)
{
    memset(AMPERO_SDRAM, 0, CHANNELS * DELAY_LENGTH * sizeof(float));
    /* Stock resets the left write head and preserves the right head's position. */
    state.channel[0].write = 0;
    state.channel[0].delayed = 0.0f;
    state.channel[1].delayed = 0.0f;
    state.fade = 0.0f;
    state.cleared = true;
}

/* MCU percentage controls are transmitted as 0..255, not 0..100. */
static float percentage(uint16_t knob)
{
    return (float)ampero_bound_knob8(knob) * delay_knob_scale;
}

static float fidelity(uint16_t bit)
{
    return 1.0f - percentage(bit);
}

static void init(uint16_t *knob, uint16_t *tap)
{
    state.mix = percentage(knob[0]);
    state.feedback = percentage(knob[1]);
    state.delay_frames = stock_delay_frames(knob[2], knob[5] == 1, *tap, DELAY_LENGTH);
    state.fidelity = fidelity(knob[3]);
    state.crush = stock_delay_mod_curve(knob[4]);
    for (unsigned ch = 0; ch < CHANNELS; ++ch) {
        state.channel[ch].hold_count = 0.0f;
        state.channel[ch].held = 0.0f;
        memset(&state.channel[ch].low_pass, 0, sizeof state.channel[ch].low_pass);
    }
    clear_delay();
}

static float crush_sample(LofiChannel *channel, float delayed, float hold_frames, float levels)
{
    const float elapsed = channel->hold_count - hold_frames;
    if (elapsed >= 0.0f) {
        const float updated = (1.0f - elapsed) * delayed;
        channel->held = updated + channel->held * elapsed;
        channel->hold_count = elapsed;
    }
    channel->hold_count = channel->hold_count + 1.0f;

    const float held = channel->held;
    const float magnitude = (float)round_positive(__builtin_fabsf(held) * levels) / levels;
    return stock_delay_low_pass(&channel->low_pass, held < 0.0f ? -magnitude : magnitude,
                                &low_pass);
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)extra;
    const bool sync = knob[5] == 1;
    const uint16_t trail = knob[6];
    const float delay_target = stock_delay_frames(knob[2], sync, *tap, DELAY_LENGTH);
    const float mix_speed = (percentage(knob[0]) - state.mix) * delay_smoothing_rate;
    const float feedback_speed = (percentage(knob[1]) - state.feedback)
        * delay_smoothing_rate;
    const float fidelity_speed = (fidelity(knob[3]) - state.fidelity) * delay_smoothing_rate;
    const float crush_speed = (stock_delay_mod_curve(knob[4]) - state.crush) * delay_smoothing_rate;
    const float delay_speed = (delay_target - state.delay_frames) * delay_smoothing_rate;
    float *history = AMPERO_SDRAM;

    for (unsigned i = 0; i + 1 < count; i += CHANNELS) {
        state.mix = state.mix + mix_speed;
        state.feedback = state.feedback + feedback_speed;
        state.fidelity = state.fidelity + fidelity_speed;
        state.crush = state.crush + crush_speed;
        state.delay_frames = sync ? delay_target : state.delay_frames + delay_speed;

        const bool enabled = *on != 0;
        if (!enabled && (trail != 1 || state.cleared)) {
            if (trail == 0 && !state.cleared)
                clear_delay();
            continue;
        }

        /* Stock writes unspecified s29/s30 values while bypassed with Trail.
         * Keep dry audio and let only the existing delay history feed the tail. */
        const float hold_frames = (float)(int)(2.0f + state.crush * 62.0f);
        const float bits = (float)round_positive(8.0f + state.fidelity * 8.0f);
        const float levels = quantization_levels(bits) - 1.0f;
        for (unsigned ch = 0; ch < CHANNELS; ++ch) {
            LofiChannel *channel = &state.channel[ch];
            const float dry = data[i + ch];
            float input = channel->delayed * state.feedback;
            if (enabled)
                input = dry + input;
            channel->delayed = stock_delay_tick(history + ch * DELAY_LENGTH, DELAY_LENGTH,
                                                &channel->write, state.delay_frames,
                                                input * state.fade);
            const float wet = crush_sample(channel, channel->delayed, hold_frames, levels);
            data[i + ch] = dry + wet * state.mix;
        }
        state.fade = stock_delay_fade(state.fade, 1.0f);
        if (enabled)
            state.cleared = false;
    }
}

AMPERO_EFFECT(init, process);
