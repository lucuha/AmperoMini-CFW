/* Triangle-swept resonant wah, transcribed from the stock Crier callbacks. */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)
#include "../stock_lfo.h"
#include "rate_curve.h"

static const float knob_scale = 0x1.010102p-8f;
static const float control_step = 0x1.db8cdap-13f;

static struct {
    float depth;
    float volume;
    float rate;
    float phase;
    float direction;
    float input_1;
    float input_2;
    float output_1;
    float output_2;
} wah;

static void crier_init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    wah.depth = knob[0] * knob_scale;
    wah.volume = knob[2] * knob_scale;
    wah.rate = 0.0f;
    wah.phase = 0.0f;
    wah.direction = 1.0f;
    wah.input_1 = 0.0f;
    wah.input_2 = 0.0f;
    wah.output_1 = 0.0f;
    wah.output_2 = 0.0f;
}

static float phase_rate(uint16_t rate, uint16_t sync, uint16_t tap)
{
    static const float beats[] = {
        4.0f, 2.0f, 3.0f, 0x1.555554p+0f, 1.0f, 1.5f,
        0x1.555556p-1f, 0.5f, 0.75f, 0x1.555554p-2f, 0.25f,
    };
    if (sync == 1) {
        const float beat_fraction = rate < sizeof(beats) / sizeof(beats[0]) ? beats[rate] : 1.0f;
        const float samples = (tap * 0x1.60ccccp+5f) * beat_fraction;
        return 2.0f / samples;
    }
    return 0x1.305a24p-19f + crier_rate_curve(rate) * 0x1.d6cb72p-13f;
}

static void crier_process(float *data, uint16_t count, volatile uint16_t *knob,
                          uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *ext)
{
    (void)bypass;
    (void)ext;
    const float depth = knob[0] * knob_scale;
    const uint16_t rate = knob[1];
    const float volume = knob[2] * knob_scale;
    const float low = knob[3] * knob_scale;
    const float q = 1.0f + (9u * knob[4]) * knob_scale;
    const float high = knob[5] * knob_scale;
    const float rate_target = phase_rate(rate, knob[6], *tap);
    const float depth_step = (depth - wah.depth) * control_step;
    const float rate_step = (rate_target - wah.rate) * control_step;
    const float volume_step = (volume - wah.volume) * control_step;
    const float floor = 200.0f + low * 300.0f;
    const float span = (1000.0f + high * 4000.0f) - floor;

    for (unsigned i = 0; i < count; i += 2) {
        if (!*on)
            continue;

        wah.depth += depth_step;
        wah.rate += rate_step;
        wah.volume += volume_step;
        wah.phase += wah.direction * wah.rate;
        if ((int32_t)to_bits(wah.phase) >= (int32_t)0x3f800000u) {
            wah.phase = 1.0f;
            wah.direction = -1.0f;
        } else if (wah.phase < 0.0f) {
            wah.phase = 0.0f;
            wah.direction = 1.0f;
        }

        const float frequency = floor + (span * wah.phase) * depth;
        const float g = stock_lfo_tan((frequency * 0x1.921fb6p+1f) / 44100.0f);
        const float g_squared = g * g;
        const float denominator = (g + g_squared * q) + q;
        const float b0 = g / denominator;
        const float a1 = ((q * 2.0f) * (g_squared - 1.0f)) / denominator;
        const float a2 = ((g_squared * q - g) + q) / denominator;

        const float input = data[i];
        float output = input * b0;
        output += wah.input_1 * 0.0f;
        output += wah.input_2 * -b0;
        output -= wah.output_1 * a1;
        output -= wah.output_2 * a2;

        wah.input_2 = wah.input_1;
        wah.input_1 = input;
        wah.output_2 = wah.output_1;
        wah.output_1 = output;
        const float wet = (output * 5.0f) * wah.volume;
        data[i] = wet;
        data[i + 1] = wet;
    }
}

AMPERO_EFFECT(crier_init, crier_process);
