/* GraphicEQ: ten serial biquads, processing the left input to both outputs. */
#include "ampero_effect.h"
#pragma clang fp contract(off)
#include "../stock_eq.h"
#include "stock_coefficients.h"

static EqHistory history[EQ_BANDS];
static float smoothed_volume;

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    memset(history, 0, sizeof(history));
    smoothed_volume = (float)knob[EQ_BANDS] * stock_volume_scale;
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    const float target_volume = (float)knob[EQ_BANDS] * stock_volume_scale;
    smoothed_volume = eq_smooth_volume(smoothed_volume, target_volume);

    if (!*on)
        return;

    const EqCoefficients *coefficients[EQ_BANDS];
    for (unsigned band = 0; band < EQ_BANDS; ++band) {
        const uint16_t value = knob[band];
        coefficients[band] = &stock_coefficients[band][value <= EQ_GAIN_MAX ? value : EQ_GAIN_MAX];
    }

    for (unsigned i = 0; i + 1 < count; i += 2) {
        float sample = data[i];
        for (unsigned band = 0; band < EQ_BANDS; ++band)
            sample = eq_section(sample, &history[band], coefficients[band]);
        sample = sample * 2.0f;
        sample = sample * smoothed_volume;
        data[i] = sample;
        data[i + 1] = sample;
    }
}

AMPERO_EFFECT(init, process);
