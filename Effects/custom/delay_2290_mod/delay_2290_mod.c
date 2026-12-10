/* Stock 2290Mod SHA-256: 4cb771e02bb41569ec9e40ed980d39a70a2a6b88e1176057dbbb4af9f2a0dead */
#pragma clang fp contract(off)

#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#include "../stock_delay.h"
#include "../stock_lfo.h"

enum { CHANNELS = 2, DELAY_LENGTH = 176400, CHANNEL_STRIDE = DELAY_LENGTH + 1 };

typedef struct {
    float previous_input;
    float previous_output;
} FirstOrderFilter;

typedef struct {
    float input;
    float previous_input;
    float feedback;
} FirstOrderCoefficients;

static struct {
    unsigned write[CHANNELS];
    float wet[CHANNELS];
    FirstOrderFilter low_pass[CHANNELS];
    FirstOrderFilter high_pass[CHANNELS];
    FirstOrderCoefficients low_pass_coefficients;
    FirstOrderCoefficients high_pass_coefficients;
    unsigned low_cut;
    unsigned high_cut;
    float delay_frames;
    float feedback;
    float mod_rate;
    float depth;
    float mix;
    float level;
    float activity;
    float input_gain;
    float oscillator_count;
} state;

static const float low_cut_frequency[] = {20.0f, 100.0f, 200.0f, 400.0f};
static const float high_cut_frequency[] = {20000.0f, 8000.0f, 4000.0f, 2000.0f};

static void set_cut(FirstOrderCoefficients *coefficients, float frequency, bool high_pass)
{
    const float tangent = stock_lfo_tan((frequency * 0x1.921fb6p+1f) / 44100.0f);
    const float denominator = tangent + 1.0f;
    const float gain = (high_pass ? 1.0f : tangent) / denominator;
    coefficients->input = gain;
    coefficients->previous_input = high_pass ? -gain : gain;
    coefficients->feedback = (tangent - 1.0f) / denominator;
}

static float first_order_filter(FirstOrderFilter *filter,
                                const FirstOrderCoefficients *coefficients, float sample)
{
    float output = sample * coefficients->input;
    output = output + filter->previous_input * coefficients->previous_input;
    output = output - filter->previous_output * coefficients->feedback;
    filter->previous_input = sample;
    filter->previous_output = output;
    return output;
}

static void init(uint16_t *knob, uint16_t *tap)
{
    state.mix = knob[0] * delay_knob_scale;
    state.feedback = knob[1] * delay_knob_scale;
    state.delay_frames = stock_delay_frames(knob[2], (uint8_t)knob[9] == 1, *tap, DELAY_LENGTH);
    state.mod_rate = knob[3] * 0.01f;
    state.depth = knob[4] * delay_knob_scale;
    state.level = knob[8] * delay_knob_scale;
    state.activity = 0.0f;
    state.input_gain = 0.0f;
    state.oscillator_count = 0.0f;
    memset(state.write, 0, sizeof state.write);
    memset(state.wet, 0, sizeof state.wet);
    memset(state.low_pass, 0, sizeof state.low_pass);
    memset(state.high_pass, 0, sizeof state.high_pass);
    memset(AMPERO_SDRAM, 0, CHANNELS * CHANNEL_STRIDE * sizeof(float));

    /* Reset uses the stock filter defaults. The cut controls change the
       coefficients when their values next move. */
    state.low_cut = knob[6];
    state.high_cut = knob[7];
    set_cut(&state.high_pass_coefficients, low_cut_frequency[0], true);
    set_cut(&state.low_pass_coefficients, high_cut_frequency[0], false);
}

static float process_channel(unsigned channel, float dry, float delay, unsigned phase_reverse)
{
    float *history = (float *)AMPERO_SDRAM + channel * CHANNEL_STRIDE;
    const unsigned write = state.write[channel];
    const unsigned whole = (unsigned)delay;
    const float fraction = delay - (float)whole;
    const float dry_input = dry * state.input_gain;
    const float feedback = state.wet[channel] * state.feedback;
    history[write] = dry_input + feedback * state.activity;
    state.write[channel] = write + 1 == DELAY_LENGTH ? 0 : write + 1;

    int read = (int)write - (int)whole;
    if (read < 0)
        read += DELAY_LENGTH;
    const int earlier = read == 0 ? DELAY_LENGTH - 1 : read - 1;
    float echo = history[earlier] * fraction + history[read] * (1.0f - fraction);
    echo = first_order_filter(&state.low_pass[channel], &state.low_pass_coefficients, echo);
    echo = first_order_filter(&state.high_pass[channel], &state.high_pass_coefficients, echo);
    state.wet[channel] = echo;

    if (phase_reverse == 1 || phase_reverse == 2) {
        const unsigned reversed = phase_reverse - 1;
        state.wet[reversed] = -state.wet[reversed];
    } else if (phase_reverse == 3) {
        state.wet[channel] = -state.wet[channel];
    }

    const float wet_output = state.wet[channel] * state.activity;
    float output;
    if (state.mix < 0.5f) {
        const float wet_weight = (state.mix * state.mix) * 4.0f;
        output = dry_input + wet_output * wet_weight;
    } else {
        const float dry_mix = 1.0f - state.mix;
        const float dry_weight = (dry_mix * dry_mix) * 4.0f;
        output = wet_output + dry_input * dry_weight;
    }
    output = (output * 2.0f) * state.level;
    return output + dry * (1.0f - state.input_gain);
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)extra;
    const float mix = knob[0] * delay_knob_scale;
    const float feedback = knob[1] * delay_knob_scale;
    const uint16_t time = knob[2];
    const float mod_rate = knob[3] * 0.01f;
    const float depth = knob[4] * delay_knob_scale;
    const unsigned phase_reverse = knob[5];
    const unsigned low_cut = knob[6];
    const unsigned high_cut = knob[7];
    const float level = knob[8] * delay_knob_scale;
    const uint8_t sync = (uint8_t)knob[9];
    const uint8_t trail = (uint8_t)knob[10];
    const float input_gain = *on;
    const bool active = input_gain != 0.0f || trail != 0;
    const float delay_target = stock_delay_frames(time, sync == 1, *tap, DELAY_LENGTH);
    const float delay_step = (delay_target - state.delay_frames) * 0x1.db6ca2p-13f;

    if (low_cut != state.low_cut) {
        state.low_cut = low_cut;
        set_cut(&state.high_pass_coefficients, low_cut_frequency[low_cut < 3 ? low_cut : 3], true);
    }
    if (high_cut != state.high_cut) {
        state.high_cut = high_cut;
        set_cut(&state.low_pass_coefficients, high_cut_frequency[high_cut < 3 ? high_cut : 3], false);
    }

    for (unsigned i = 0; i < count; i += CHANNELS) {
        state.feedback = stock_delay_fade(state.feedback, feedback);
        state.mod_rate = stock_delay_fade(state.mod_rate, mod_rate);
        state.depth = stock_delay_fade(state.depth, depth);
        state.mix = stock_delay_fade(state.mix, active ? mix : 0.0f);
        state.level = stock_delay_fade(state.level, active ? level : 0.5f);
        state.input_gain = stock_delay_fade(state.input_gain, input_gain);
        state.activity = stock_delay_fade(state.activity, active ? 1.0f : 0.0f);
        state.delay_frames = sync ? delay_target : state.delay_frames + delay_step;

        const float rate = (state.mod_rate + 0.1f) * 0x1.7c6f8cp-16f;
        const float period = 1.0f / rate;
        const float angle = (rate * 0x1.921fb6p+2f) * state.oscillator_count;
        const float modulation = (stock_lfo(angle, false) + 1.0f) * 0.5f;
        state.oscillator_count += 1.0f;
        if (state.oscillator_count >= period)
            state.oscillator_count = 0.0f;
        float delay = state.delay_frames + (100.0f * state.depth) * modulation;
        if (delay > DELAY_LENGTH)
            delay = DELAY_LENGTH;

        data[i] = process_channel(0, data[i], delay, phase_reverse);
        data[i + 1] = process_channel(1, data[i + 1], delay, phase_reverse);
    }
}

AMPERO_EFFECT(init, process);
