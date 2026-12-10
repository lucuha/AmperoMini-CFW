/* DSP arithmetic and coefficients from DLY 03, AnalogEko. */
#include "ampero_effect.h"
#pragma clang fp contract(off)
#include "../stock_delay.h"

enum { CHANNELS = 2, DELAY_LENGTH = 176400, FILTERS = 2 };

static const DelayLowPassCoefficients low_pass[FILTERS] = {
    {0x1.1b8fa4p-6f, 0x1.1b8fa4p-5f, -0x1.a5c5f2p+0f, 0x1.6efddap-1f},
    {0x1.1cf79cp-5f, 0x1.1cf79cp-4f, -0x1.685246p+0f, 0x1.17e272p-1f},
};

/* Entries at 0x45DA8 in the stock effect. */
static const uint8_t feedback_curve[256] = {
    0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7,
    8, 8, 9, 9, 10, 11, 11, 12, 12, 13, 14, 14, 15, 15, 16, 17,
    17, 18, 19, 19, 20, 21, 21, 22, 23, 23, 24, 25, 26, 26, 27, 28,
    29, 29, 30, 31, 32, 32, 33, 34, 35, 35, 36, 37, 38, 39, 39, 40,
    41, 42, 43, 44, 44, 45, 46, 47, 48, 49, 50, 51, 51, 52, 53, 54,
    55, 56, 57, 58, 59, 60, 61, 61, 62, 63, 64, 65, 66, 67, 68, 69,
    70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85,
    86, 87, 88, 89, 90, 91, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102,
    103, 104, 105, 107, 108, 109, 110, 111, 112, 113, 114, 115, 117, 118, 119, 120,
    121, 122, 123, 124, 126, 127, 128, 129, 130, 131, 133, 134, 135, 136, 137, 138,
    140, 141, 142, 143, 144, 145, 147, 148, 149, 150, 151, 153, 154, 155, 156, 157,
    159, 160, 161, 162, 163, 165, 166, 167, 168, 169, 171, 172, 173, 174, 175, 177,
    178, 179, 180, 182, 183, 184, 185, 186, 188, 189, 190, 191, 193, 194, 195, 196,
    197, 199, 200, 201, 202, 204, 205, 206, 207, 208, 210, 211, 212, 213, 215, 216,
    217, 218, 220, 221, 222, 223, 224, 226, 227, 228, 229, 231, 232, 233, 234, 236,
    237, 238, 239, 240, 242, 243, 244, 245, 247, 248, 249, 250, 251, 253, 254, 255,
};

static struct {
    float mix;
    float feedback;
    float delay_frames;
    float fade;
    float feedback_sample[CHANNELS];
    unsigned write[CHANNELS];
    bool cleared;
    DelayLowPass filter[CHANNELS][FILTERS];
} state;

static void clear_delay(void)
{
    memset(AMPERO_SDRAM, 0, CHANNELS * DELAY_LENGTH * sizeof(float));
    memset(state.feedback_sample, 0, sizeof state.feedback_sample);
    memset(state.write, 0, sizeof state.write);
    state.fade = 0.0f;
    state.cleared = true;
}

static float feedback_for_knob(uint16_t knob)
{
    const unsigned index = knob > UINT8_MAX ? UINT8_MAX : knob;
    return (float)feedback_curve[index] * delay_knob_scale;
}

static void init(uint16_t *knob, uint16_t *tap)
{
    state.mix = (float)knob[0] * delay_knob_scale;
    state.feedback = feedback_for_knob(knob[1]);
    state.delay_frames = stock_delay_frames(knob[2], knob[3] == 1, *tap, DELAY_LENGTH);
    memset(state.filter, 0, sizeof state.filter);
    clear_delay();
}

static float update_delay(unsigned channel, float input)
{
    float *history = (float *)AMPERO_SDRAM + channel * DELAY_LENGTH;
    const float clip = 0x1.b33334p+0f;
    if (input > clip)
        input = clip;
    else if (input < -clip)
        input = -clip;
    float wet = stock_delay_tick(history, DELAY_LENGTH, &state.write[channel],
                                 state.delay_frames, input * state.fade);
    float filtered = stock_delay_low_pass(&state.filter[channel][0], wet, &low_pass[0]);
    state.feedback_sample[channel] = filtered;
    return stock_delay_low_pass(&state.filter[channel][1], filtered, &low_pass[1]);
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
    const float feedback_speed = (feedback_for_knob(knob[1]) - state.feedback) * delay_smoothing_rate;
    const float delay_speed = ((delay_target - state.delay_frames) * delay_smoothing_rate)
        * 0x1.99999ap-4f;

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
            float input = state.feedback_sample[channel] * state.feedback;
            if (enabled)
                input = data[i + channel] + input;
            float wet = update_delay(channel, input);
            data[i + channel] = stock_delay_mix(data[i + channel], wet, state.mix, enabled);
        }
        state.fade = stock_delay_fade(state.fade, 1.0f);
        if (enabled)
            state.cleared = false;
    }
}

AMPERO_EFFECT(init, process);
