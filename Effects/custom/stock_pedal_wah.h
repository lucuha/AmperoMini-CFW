/* Two-stage filter shared by the stock VoxyWah, CryWah and BassPress. */
#ifndef AMPERO_STOCK_PEDAL_WAH_H
#define AMPERO_STOCK_PEDAL_WAH_H

#include "ampero_effect.h"
#include "stock_thumb_math.h"
#pragma clang fp contract(off)
#include "stock_lfo.h"

static const struct wah_model {
    float prefilter_phase;
    float minimum_frequency;
    float frequency_span;
    float filter_gain;
    float resonance_shape;
    float dry_gain;
    bool slew_range_knob;
} model;

struct wah_coefficients {
    float b0, b1, b2;
    float a0, a1, a2;
};

struct wah_history {
    float input_1, input_2;
    float output_1, output_2;
};

static struct {
    struct wah_coefficients prefilter;
    struct wah_history prefilter_history;
    struct wah_history wah_history;
    float range_knob;
    float position;
    float q;
    float volume;
} pedal;

static const float knob_scale = 0x1.010102p-8f;

static float sweep_position(float range)
{
    const double value = range;
    if (range < 0.5f)
        return (float)(0x1.99999ap-3 * value);
    return (float)((0x1.ccccccp+0 * value) - 0x1.99999ap-1);
}

static float slew(float value, float target)
{
    const float step = 0x1.a36e2ep-14f;
    if (value < target) {
        value += step;
        return value < target ? value : target;
    }
    if (value > target) {
        value -= step;
        return value > target ? value : target;
    }
    return target;
}

static float filter_sample(float input, struct wah_coefficients c, struct wah_history *history)
{
    float output = input * c.b0;
    output += history->input_1 * c.b1;
    output += history->input_2 * c.b2;
    output -= history->output_1 * c.a1;
    output -= history->output_2 * c.a2;
    output /= c.a0;
    history->input_2 = history->input_1;
    history->input_1 = input;
    history->output_2 = history->output_1;
    history->output_1 = output;
    return output;
}

static void pedal_wah_init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    pedal.range_knob = knob[0] * knob_scale;
    pedal.position = sweep_position(pedal.range_knob);
    pedal.q = knob[1] * knob_scale;
    pedal.volume = knob[2] * knob_scale;
    pedal.prefilter_history = (struct wah_history){0};
    pedal.wah_history = (struct wah_history){0};

    const float sine = stock_lfo(model.prefilter_phase, false);
    const float cosine = stock_lfo(model.prefilter_phase, true);
    const float alpha = sine / 0x1.69fbe8p+0f;
    const float b0 = (cosine + 1.0f) * 0.5f;
    pedal.prefilter = (struct wah_coefficients){
        b0, -1.0f - cosine, b0, alpha + 1.0f, cosine * -2.0f, 1.0f - alpha,
    };
}

static void pedal_wah_process(float *data, uint16_t count, volatile uint16_t *knob,
                               uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *ext)
{
    (void)bypass;
    (void)tap;
    (void)ext;
    const float range = knob[0] * knob_scale;
    const float q = knob[1] * knob_scale;
    const float volume = knob[2] * knob_scale;
    const float position_target = sweep_position(range);

    for (unsigned i = 0; i < count; i += 2) {
        if (model.slew_range_knob)
            pedal.range_knob = slew(pedal.range_knob, range);
        pedal.q = slew(pedal.q, q);
        pedal.volume = slew(pedal.volume, volume);
        if (!*on)
            continue;

        const float input = data[i];
        const float filtered = filter_sample(input, pedal.prefilter, &pedal.prefilter_history);
        const float wanted = model.slew_range_knob ? sweep_position(pedal.range_knob) : position_target;
        pedal.position = slew(pedal.position, wanted);
        const float frequency = model.minimum_frequency + model.frequency_span * pedal.position;
        const float maximum_q = 1.0f + pedal.q * 9.0f;
        const float minimum_q = 1.0f + (maximum_q - 1.0f) * (1.0f - model.resonance_shape);
        const float resonance = minimum_q + (maximum_q - minimum_q) * (1.0f - pedal.position);
        const float phase = (frequency / 44100.0f) * 0x1.921fb6p+2f;
        const float alpha = stock_lfo(phase, false) / (resonance * 2.0f);
        const float b0 = alpha * model.filter_gain;
        const struct wah_coefficients bandpass = {
            b0, 0.0f, -b0, alpha + 1.0f, stock_lfo(phase, true) * -2.0f, 1.0f - alpha,
        };
        const float wah = filter_sample(filtered, bandpass, &pedal.wah_history);
        const float output = (wah + (input * 0.5f) * model.dry_gain) * pedal.volume;
        data[i] = output;
        data[i + 1] = output;
    }
}

AMPERO_EFFECT(pedal_wah_init, pedal_wah_process);

#endif
