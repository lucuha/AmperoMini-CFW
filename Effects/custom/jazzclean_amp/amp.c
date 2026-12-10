/* C transcription of AMP/04_JazzClean.bin.
 * Stock SHA-256: 9397f6881f2b903c6bee7b1c746edef2d7dcc02f1ac94981f5149f943418fed1.
 */
#include "ampero_effect.h"
#include "knob_curves.h"

#pragma clang fp contract(off)

typedef struct {
    float volume;
    float bass;
    float middle;
    float treble;
} Controls;

static Controls current;

static struct {
    double numerator[4];
    double denominator[4];
    double inputs[3];
    double outputs[3];
} tone;

static struct {
    float numerator[2];
    float denominator[2];
    float previous_input;
    float previous_output;
} bright_filter;

static Controls read_controls(const volatile uint16_t *knob)
{
    const uint16_t volume = knob[0];
    const uint16_t bass = knob[2];
    const uint16_t middle = knob[3];
    const uint16_t treble = knob[4];
    return (Controls) {
        jazz_curve(volume_and_bass_curve, volume), jazz_curve(volume_and_bass_curve, bass),
        jazz_curve(middle_and_treble_curve, middle),
        jazz_curve(middle_and_treble_curve, 255u - (treble > 255u ? 255u : treble))
    };
}

/* Stock coefficient updater at 0x30698. Each sum is accumulated in its
 * original order because the denominator includes near-cancelling terms.
 */
static void update_tone(double bass, double middle, double treble)
{
    const double bass_middle = bass * middle;
    const double bass_treble = bass * treble;
    const double middle_0 = middle * 0x1.0002ce4884c39p-10;
    const double middle_1 = middle * 0x1.031e3b3e823e1p-9;
    const double middle_2 = middle * 0x1.485c7dfcb0052p-10;
    const double middle_3 = middle * 0x1.088b5720c1322p-12;
    const double bass_middle_0 = bass_middle * 0x1.6a7a3edfd9359p-3;
    const double bass_middle_1 = bass_middle * 0x1.d293a7adb760dp-2;
    const double bass_middle_2 = bass_middle * 0x1.856ff10ba8f13p-2;
    const double bass_middle_3 = bass_middle * 0x1.a065a33778acdp-4;
    const double bass_treble_0 = bass_treble * 0x1.fd883c6e57cf4p-1;
    const double bass_treble_1 = bass_treble * 0x1.7e262d52c1db7p+1;
    const double treble_feedback = treble * 0x1.7e3c6531f9234p-71;

    double coefficient = middle_0 + bass;
    coefficient -= treble * 0x1.67f899249218fp-8;
    coefficient += bass_middle_0;
    coefficient -= bass_treble_0;
    tone.numerator[0] = coefficient + 0x1.693c0fb4c7716p-8;

    coefficient = treble * 0x1.b8c76c988c866p-7 - middle_1;
    coefficient -= bass * 0x1.7e88922a7e0b9p+1;
    coefficient -= bass_middle_1;
    coefficient += bass_treble_1;
    tone.numerator[1] = coefficient - 0x1.b92c2df8889f1p-7;

    coefficient = bass * 0x1.7d883c6e57cf4p+1 + middle_2;
    coefficient -= treble * 0x1.55c680ab81822p-7;
    coefficient += bass_middle_2;
    coefficient -= bass_treble_1;
    tone.numerator[2] = coefficient + 0x1.5524c56366d5fp-7;

    coefficient = treble * 0x1.43ed8294f820fp-9 - middle_3;
    coefficient -= bass * 0x1.fbfea90f670eep-1;
    coefficient -= bass_middle_3;
    coefficient += bass_treble_0;
    tone.numerator[3] = coefficient - 0x1.425a7d1507be4p-9;

    coefficient = bass * 0x1.60489218557a9p+0 + middle_0;
    coefficient -= treble_feedback;
    coefficient += bass_middle_0;
    tone.denominator[0] = coefficient + 0x1.f147322b7a1c4p-8;

    coefficient = treble_feedback - middle_1;
    coefficient -= bass * 0x1.aeacdb36a8c8dp+1;
    coefficient -= bass_middle_1;
    tone.denominator[1] = coefficient - 0x1.d7b65479e45cdp-7;

    coefficient = bass * 0x1.4d63f3622d120p+1 + middle_2;
    coefficient += treble_feedback;
    coefficient += bass_middle_2;
    tone.denominator[2] = coefficient + 0x1.11300a824413ap-7;

    coefficient = bass * -0x1.3b6d84debc19cp-1 - middle_3;
    coefficient -= treble_feedback;
    coefficient -= bass_middle_3;
    tone.denominator[3] = coefficient - 0x1.8fdd134d7cf54p-10;
}

static void update_bright_filter(float volume)
{
    const float squared = volume * volume;
    bright_filter.numerator[0] = squared - volume * 0x1.0d3172p+0f;
    bright_filter.numerator[1] = volume * 0x1.e59d1ap-1f - squared;
    bright_filter.denominator[0] = -volume + squared - 0x1.a62e56p-5f;
    bright_filter.denominator[1] = volume - squared - 0x1.a62e56p-5f;
}

static float slew(float value, float target)
{
    const float step = 0x1.a36e2ep-14f;
    if (value < target) {
        const float next = value + step;
        return next <= target ? next : target;
    }
    if (value > target) {
        const float next = value - step;
        return next >= target ? next : target;
    }
    return target;
}

static double process_tone(double input)
{
    double output = input * tone.numerator[0];
    output += tone.inputs[0] * tone.numerator[1];
    output += tone.inputs[1] * tone.numerator[2];
    output += tone.inputs[2] * tone.numerator[3];
    output -= tone.outputs[0] * tone.denominator[1];
    output -= tone.outputs[1] * tone.denominator[2];
    output -= tone.outputs[2] * tone.denominator[3];
    output /= tone.denominator[0];

    tone.inputs[2] = tone.inputs[1];
    tone.inputs[1] = tone.inputs[0];
    tone.inputs[0] = input;
    tone.outputs[2] = tone.outputs[1];
    tone.outputs[1] = tone.outputs[0];
    tone.outputs[0] = output;
    return output;
}

static float process_bright(double input)
{
    const float sample = (float)(input * 0x1.333334p+3);
    float output = sample * bright_filter.numerator[0];
    output += bright_filter.previous_input * bright_filter.numerator[1];
    output -= bright_filter.previous_output * bright_filter.denominator[1];
    output /= bright_filter.denominator[0];
    bright_filter.previous_input = sample;
    bright_filter.previous_output = output;
    return output;
}

static void init(uint16_t *knob, uint16_t *tap_tempo)
{
    (void)tap_tempo;
    current = read_controls(knob);
    memset(tone.inputs, 0, sizeof tone.inputs);
    memset(tone.outputs, 0, sizeof tone.outputs);
    bright_filter.previous_input = 0.0f;
    bright_filter.previous_output = 0.0f;
    update_tone(current.bass, current.middle, current.treble);
    update_bright_filter(current.volume);
}

static void process(float *data, uint16_t frame_size, volatile uint16_t *knob,
                    uint8_t *bypass_type, uint8_t *module_switch,
                    uint16_t *tap_tempo, uint16_t *ext_param)
{
    (void)bypass_type;
    (void)tap_tempo;
    (void)ext_param;
    const Controls target = read_controls(knob);
    const uint16_t bright = knob[1];

    for (unsigned index = 0; index < frame_size; index += 2) {
        current.volume = slew(current.volume, target.volume);
        current.bass = slew(current.bass, target.bass);
        current.middle = slew(current.middle, target.middle);
        current.treble = slew(current.treble, target.treble);

        if (!*module_switch)
            continue;

        /* Stock rebuilds coefficients during a ramp, up to the last step
         * before its target, and leaves the filters idle during bypass.
         */
        if (current.volume != target.volume)
            update_bright_filter(current.volume);
        if (current.bass != target.bass || current.middle != target.middle ||
            current.treble != target.treble)
            update_tone(current.bass, current.middle, current.treble);

        const double filtered = process_tone(data[index]);
        const float sample = bright ? process_bright(filtered)
                                           : (float)((double)current.volume * filtered * 6.0);
        const float output = sample * 10.0f;
        data[index] = output;
        data[index + 1] = output;
    }
}

AMPERO_EFFECT(init, process);
