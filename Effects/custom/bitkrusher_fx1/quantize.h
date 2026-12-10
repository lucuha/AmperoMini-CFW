#ifndef AMPERO_BITKRUSHER_QUANTIZE_H
#define AMPERO_BITKRUSHER_QUANTIZE_H
#include "../stock_lfo.h"

/* The stock integer conversion truncates the binary64 sum. Keep the
 * addition in binary64 so values just below a half-step stay below it. */
static inline uint32_t round_positive(float value)
{
    const double rounded = (double)value + 0.5;
    if (rounded >= 2147483648.0)
        return INT32_MAX;
    if (rounded <= -2147483648.0)
        return (uint32_t)INT32_MIN;
    return (uint32_t)(int32_t)rounded;
}

/* Callers pass an integral exponent derived from the smoothed bit control. */
static inline float quantization_levels(float exponent)
{
    return from_bits(((uint32_t)exponent + 127u) << 23);
}
#endif
