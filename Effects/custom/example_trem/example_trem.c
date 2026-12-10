/*
 * 自制效果示例：带正弦/方波和节拍同步的颤音。
 * Example custom effect: a tremolo with sine or square shape and tap-tempo sync.
 *
 * Parameters (see effect.json):
 *   knob[0] Depth 0..100 %
 *   knob[1] Rate  0..100  -> 0.5..12 Hz, or the note value when Sync is on
 *   knob[2] Shape 0 Sine, 1 Square
 *   knob[3] Sync  0 Off, 1 On
 *   knob[4] Level 0..100  -> -12..+12 dB around 50
 */

#include "ampero_effect.h"
#include "effect_math.h"

static float phase;
static float depth, rate_hz, level; /* smoothed */
static float smooth;

static float knob_rate_hz(uint16_t rate, uint16_t sync, uint16_t tap_ms)
{
    if (sync && tap_ms) {
        /* 0..100 spread over 1/1, 1/2, 1/4, 1/8, 1/16 notes */
        static const float beats[5] = { 4.f, 2.f, 1.f, 0.5f, 0.25f };
        uint16_t i = rate / 21;
        return 1000.f / ((float)tap_ms * beats[i > 4 ? 4 : i]);
    }
    return 0.5f * am_powf(24.f, (float)rate * 0.01f); /* 0.5..12 Hz, log scale */
}

static float knob_level(uint16_t level_knob)
{
    return am_db_to_gain(((float)level_knob - 50.f) * 0.24f);
}

static void trem_init(uint16_t *knob, uint16_t *tapTempo)
{
    phase = 0.f;
    depth = (float)knob[0] * 0.01f;
    rate_hz = knob_rate_hz(knob[1], knob[3], *tapTempo);
    level = knob_level(knob[4]);
    smooth = am_smooth_coeff(20.f);
}

static void trem_process(float *data, uint16_t frameSize, volatile uint16_t *knob,
                         uint8_t *bypassType, uint8_t *moduleSwitch,
                         uint16_t *tapTempo, uint16_t *extParam)
{
    (void)bypassType;
    (void)extParam;
    if (!*moduleSwitch)
        return;

    const float target_depth = (float)knob[0] * 0.01f;
    const float target_rate = knob_rate_hz(knob[1], knob[3], *tapTempo);
    const float target_level = knob_level(knob[4]);
    const int square = knob[2] != 0;

    for (uint16_t i = 0; i < frameSize; i += 2) {
        depth += smooth * (target_depth - depth);
        rate_hz += smooth * (target_rate - rate_hz);
        level += smooth * (target_level - level);

        phase += rate_hz * (1.f / AMPERO_SAMPLE_RATE);
        if (phase >= 1.f)
            phase -= 1.f;

        float lfo = am_sinf(AM_TWO_PI * phase); /* -1..1 */
        if (square)
            lfo = am_tanhf(lfo * 4.f); /* rounded square, no clicks */

        float gain = level * (1.f - depth * 0.5f * (1.f - lfo));
        data[i] *= gain;
        data[i + 1] *= gain;
    }
}

AMPERO_EFFECT(trem_init, trem_process);
