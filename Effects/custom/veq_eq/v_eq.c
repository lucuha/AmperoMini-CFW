/* V-EQ: five serial biquads, processing the left input to both outputs. */
#include "ampero_effect.h"
#pragma clang fp contract(off)
#include "../stock_eq.h"
typedef struct {
    float numerator;
    float denominator;
    float center;
} EqCoefficientTerms;

#include "stock_coefficients.h"

static EqHistory history[EQ_BANDS];

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)knob;
    (void)tap;
    memset(history, 0, sizeof(history));
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    if (!*on)
        return;

    EqCoefficients coefficients[EQ_BANDS];
    for (unsigned band = 0; band < EQ_BANDS; ++band) {
        const uint16_t value = knob[band];
        const EqCoefficientTerms *terms =
            &stock_coefficients[band][value <= EQ_GAIN_MAX ? value : EQ_GAIN_MAX];
        coefficients[band] = (EqCoefficients){
            1.0f + terms->numerator, terms->center, 1.0f - terms->numerator,
            1.0f + terms->denominator, terms->center, 1.0f - terms->denominator,
        };
    }

    for (unsigned i = 0; i + 1 < count; i += 2) {
        float sample = data[i];
        for (unsigned band = 0; band < EQ_BANDS; ++band)
            sample = eq_section(sample, &history[band], &coefficients[band]);
        data[i] = sample;
        data[i + 1] = sample;
    }
}

AMPERO_EFFECT(init, process);
