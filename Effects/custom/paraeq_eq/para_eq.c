/* ParaEQ: four tunable peaking sections followed by fixed-frequency shelves. */
#include "ampero_effect.h"
#pragma clang fp contract(off)
#include "../stock_eq.h"
#include "../stock_thumb_math.h"
#include "../stock_lfo.h"
#include "stock_coefficients.h"

#define PEAK_BANDS 4u
#define SHELF_BANDS 2u
#define EQ_BANDS (PEAK_BANDS + SHELF_BANDS)

typedef struct {
    uint16_t frequency;
    uint16_t q;
    uint16_t gain;
} PeakControls;

static EqHistory history[EQ_BANDS];
static float smoothed_volume;

static unsigned gain_index(uint16_t value)
{
    return value <= EQ_GAIN_MAX ? value : EQ_GAIN_MAX;
}

static EqCoefficients peak_coefficients(PeakControls controls)
{
    const float q = (float)(controls.q ? controls.q : 1u) * 0x1.99999ap-4f;
    const float angle = ((float)controls.frequency / 44100.0f) * 0x1.921fb6p+2f;
    const float amplitude = stock_peak_amplitude[gain_index(controls.gain)];
    const float alpha = stock_lfo(angle, false) / (q * 2.0f);
    const float center = stock_lfo(angle, true) * -2.0f;
    const float numerator = alpha * amplitude;
    const float denominator = alpha / amplitude;
    return (EqCoefficients){
        1.0f + numerator, center, 1.0f - numerator,
        1.0f + denominator, center, 1.0f - denominator,
    };
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    memset(history, 0, sizeof(history));
    smoothed_volume = (float)knob[14] * stock_volume_scale;
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    const float target_volume = (float)knob[14] * stock_volume_scale;
    smoothed_volume = eq_smooth_volume(smoothed_volume, target_volume);
    if (!*on || count == 0)
        return;

    EqCoefficients peaks[PEAK_BANDS];
    for (unsigned band = 0; band < PEAK_BANDS; ++band) {
        const unsigned index = band * 3u;
        const PeakControls controls = {knob[index], knob[index + 1], knob[index + 2]};
        peaks[band] = peak_coefficients(controls);
    }
    const EqCoefficients *low_shelf = &stock_shelves[0][gain_index(knob[12])];
    const EqCoefficients *high_shelf = &stock_shelves[1][gain_index(knob[13])];

    for (unsigned i = 0; i + 1 < count; i += 2) {
        float sample = data[i];
        for (unsigned band = 0; band < PEAK_BANDS; ++band)
            sample = eq_section(sample, &history[band], &peaks[band]);
        sample = eq_section(sample, &history[4], low_shelf);
        sample = eq_section(sample, &history[5], high_shelf);
        sample = sample * 2.0f;
        sample = sample * smoothed_volume;
        data[i] = sample;
        data[i + 1] = sample;
    }
}

AMPERO_EFFECT(init, process);
