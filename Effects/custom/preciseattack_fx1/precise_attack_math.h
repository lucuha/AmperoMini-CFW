#ifndef AMPERO_PRECISE_ATTACK_MATH_H
#define AMPERO_PRECISE_ATTACK_MATH_H

#include "../stock_drive_exp.h"

/* The gate computes 10 raised to a binary32 exponent, then rounds to binary32. */
static inline float gate_level(float exponent)
{
    if (exponent >= 39.0f)
        return from_bits(0x7f800000u);

    const double power = (double)exponent * 0x1.a934f0979a371p+1;
    const int nearest = (int)(power + (power < 0.0 ? -0.5 : 0.5));
    const double remainder = (power - (double)nearest) * 0x1.62e42fefa39efp-1;
    /* The reduced argument is at most ln(2) / 2 in magnitude. */
    double value = 1.0 / 479001600.0;
    value = 1.0 / 39916800.0 + remainder * value;
    value = 1.0 / 3628800.0 + remainder * value;
    value = 1.0 / 362880.0 + remainder * value;
    value = 1.0 / 40320.0 + remainder * value;
    value = 1.0 / 5040.0 + remainder * value;
    value = 1.0 / 720.0 + remainder * value;
    value = 1.0 / 120.0 + remainder * value;
    value = 1.0 / 24.0 + remainder * value;
    value = 1.0 / 6.0 + remainder * value;
    value = 0.5 + remainder * value;
    value = 1.0 + remainder * value;
    value = 1.0 + remainder * value;

    const union { uint64_t bits; double value; } scale = {
        .bits = (uint64_t)(nearest + 1023) << 52,
    };
    return (float)(scale.value * value);
}

#endif
