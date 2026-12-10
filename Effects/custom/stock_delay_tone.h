#ifndef AMPERO_STOCK_DELAY_TONE_H
#define AMPERO_STOCK_DELAY_TONE_H

#include "stock_delay.h"

/* Double-precision tangent polynomial for the stock tone filter's small angles. */
static inline float stock_delay_tone_tangent(float angle)
{
    const double x = (double)angle;
    const double squared = x * x;
    const double fourth = squared * squared;
    double odd = -0x1.375cbdb605373p-16;
    odd = 0x1.47e88a03792a6p-14 + fourth * odd;
    odd = 0x1.344d8f2f26501p-11 + fourth * odd;
    odd = 0x1.d6d22c9560328p-9 + fourth * odd;
    odd = 0x1.664f48406d637p-6 + fourth * odd;
    odd = 0x1.111111110fe7ap-3 + fourth * odd;
    double even = 0x1.b2a7074bf7ad4p-16;
    even = 0x1.2b80f32f0a7e9p-14 + fourth * even;
    even = 0x1.026f71a8d1068p-12 + fourth * even;
    even = 0x1.7dbc8fee08315p-10 + fourth * even;
    even = 0x1.226e3e96e8493p-7 + fourth * even;
    even = 0x1.ba1ba1bb341fep-5 + fourth * even;
    const double cubic = squared * x;
    const double correction = squared * (cubic * (odd + squared * even));
    return (float)(x + (correction + 0x1.5555555555563p-2 * cubic));
}

static inline DelayLowPassCoefficients stock_delay_tone(float angle)
{
    const float damping = 0x1.69fbe8p-1f;
    const float tangent = stock_delay_tone_tangent(angle);
    const float squared = tangent * tangent;
    const float weighted = squared * damping;
    const float scale = 1.0f / ((tangent + weighted) + damping);
    DelayLowPassCoefficients coefficients;
    coefficients.end = weighted * scale;
    coefficients.middle = coefficients.end * 2.0f;
    coefficients.feedback1 = (0x1.69fbe8p+0f * (squared - 1.0f)) * scale;
    coefficients.feedback2 = ((weighted - tangent) + damping) * scale;
    return coefficients;
}

#endif
