#ifndef AMPERO_REVERB_WAVE_H
#define AMPERO_REVERB_WAVE_H

/* Four-delay reverbs build their 2,048-sample modulation wave at reset.
 * The stock routine computes sine in binary64 from a binary32 phase.
 * Reducing to the nearest quadrant keeps both polynomials within pi/4.
 */
static inline double reverb_wave_sine(double phase)
{
    const unsigned quadrant = (unsigned)(phase * 0x1.45f306dc9c883p-1 + 0.5);
    const double x = (phase - quadrant * 0x1.921fb54400000p+0)
                     - quadrant * 0x1.0b4611a626331p-34;
    const double xx = x * x;
    double result;
    if (quadrant & 1) {
        double p = -1.0 / 87178291200.0 + xx / 20922789888000.0;
        p = 1.0 / 479001600.0 + xx * p;
        p = -1.0 / 3628800.0 + xx * p;
        p = 1.0 / 40320.0 + xx * p;
        p = -1.0 / 720.0 + xx * p;
        p = 1.0 / 24.0 + xx * p;
        p = -0.5 + xx * p;
        result = 1.0 + xx * p;
    } else {
        double p = -1.0 / 1307674368000.0 + xx / 355687428096000.0;
        p = 1.0 / 6227020800.0 + xx * p;
        p = -1.0 / 39916800.0 + xx * p;
        p = 1.0 / 362880.0 + xx * p;
        p = -1.0 / 5040.0 + xx * p;
        p = 1.0 / 120.0 + xx * p;
        p = -1.0 / 6.0 + xx * p;
        result = x + x * xx * p;
    }
    return quadrant & 2 ? -result : result;
}

static void initialize_reverb_wave(float *wave)
{
    for (unsigned index = 0; index < 2049; ++index) {
        const float phase = (float)index * 0x1.921fb6p+2f * 0x1p-11f;
        wave[index] = (float)reverb_wave_sine(phase);
    }
}

#endif
