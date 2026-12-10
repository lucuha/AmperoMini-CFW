/* Envelope-controlled band-pass wah, transcribed from the stock Toucher callbacks. */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)
#include "../stock_lfo.h"

static const float knob_scale = 0x1.010102p-8f;

static struct {
    float envelope;
    float input_1;
    float input_2;
    float output_1;
    float output_2;
} wah;

static void toucher_init(uint16_t *knob, uint16_t *tap)
{
    (void)knob;
    (void)tap;
    wah.envelope = 0.0f;
    wah.input_1 = 0.0f;
    wah.input_2 = 0.0f;
    wah.output_1 = 0.0f;
    wah.output_2 = 0.0f;
}

static float envelope_position(float input, float sensitivity)
{
    const float step = 0x1.db8b70p-13f;
    const float target = (__builtin_fabsf(input) * 80.0f) * sensitivity;
    if (target > wah.envelope) {
        wah.envelope += step;
        if (wah.envelope > target)
            wah.envelope = target;
    } else {
        wah.envelope -= step;
        if (wah.envelope < target)
            wah.envelope = target;
    }

    float envelope = wah.envelope;
    if ((int32_t)to_bits(envelope) > (int32_t)0x3f800000u)
        envelope = 1.0f;
    if (envelope < 0.0f)
        envelope = 0.0f;
    if ((int32_t)to_bits(envelope) < (int32_t)0x3f000000u)
        return envelope * 0x1.99999ap-3f;
    return (float)((double)envelope * 0x1.ccccccp+0 - 0x1.99999ap-1);
}

static void toucher_process(float *data, uint16_t count, volatile uint16_t *knob,
                            uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *ext)
{
    (void)bypass;
    (void)tap;
    (void)ext;
    const float sensitivity = knob[0] * knob_scale;
    const float range = knob[1] * knob_scale;
    const float q = 1.0f + (knob[2] * knob_scale) * 9.0f;
    const float mix = knob[3] * knob_scale;
    const bool low_mode = knob[4] == 1;
    const float low = low_mode ? 100.0f : 250.0f;
    const float high = (float)(((double)range - 0.5) * 1000.0 + (low_mode ? 1000.0 : 2100.0));
    const float q_floor = (float)((double)(q - 1.0f) * 0x1.9999999999998p-3 + 1.0);
    const float dry = 1.0f - mix;

    for (unsigned i = 0; i < count; i += 2) {
        if (!*on)
            continue;

        const float input = data[i];
        const float position = envelope_position(input, sensitivity);
        const float frequency = low + (high - low) * position;
        const float resonance = q_floor + (q - q_floor) * (1.0f - position);
        const float phase = (frequency / 44100.0f) * 0x1.921fb6p+2f;
        const float alpha = stock_lfo(phase, false) / (resonance * 2.0f);
        const float b0 = alpha * 0x1.c51688p+2f;
        const float a0 = alpha + 1.0f;
        const float a1 = stock_lfo(phase, true) * -2.0f;
        const float a2 = 1.0f - alpha;

        float output = input * b0;
        output += wah.input_1 * 0.0f;
        output += wah.input_2 * -b0;
        output -= wah.output_1 * a1;
        output -= wah.output_2 * a2;
        output /= a0;
        wah.input_2 = wah.input_1;
        wah.input_1 = input;
        wah.output_2 = wah.output_1;
        wah.output_1 = output;

        const double dry_sample = ((double)input * 0.5) * (double)dry;
        const double mixed = (double)(output * mix) + dry_sample;
        data[i] = (float)(mixed * 0.5);
        data[i + 1] = data[i];
    }
}

AMPERO_EFFECT(toucher_init, toucher_process);
