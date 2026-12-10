/* Binary32 exponential used by the stock waveshapers. */
#ifndef AMPERO_STOCK_DRIVE_EXP_H
#define AMPERO_STOCK_DRIVE_EXP_H

#include "stock_lfo.h"

static inline float stock_drive_exp(float x)
{
    static const float correction[4] = {1.0f, 0x1.306p+0f, 0x1.6ap+0f, 0x1.ae8p+0f};
    static const float base[4] = {0.0f, 0x1.fc1464p-13f, 0x1.3cccfep-13f, 0x1.3f32b6p-13f};
    static const float slope[4] = {1.0f, 0x1.306fep+0f, 0x1.6a09e6p+0f, 0x1.ae89fap+0f};
    const uint32_t bits = to_bits(x);
    const uint32_t absolute_bits = bits << 1;
    const int negative = (bits >> 31) != 0;
    if (absolute_bits < 0x67000000u)
        return 1.0f;
    if (absolute_bits > 0x85a00000u) {
        if (absolute_bits > 0xff000000u)
            return x + x;
        return negative ? 0.0f : from_bits(0x7f800000u);
    }

    const float scaled = x * 0x1.715476p+2f;
    const int32_t multiple = (int32_t)((negative ? -0.5f : 0.5f) + scaled);
    const float rounded = (float)multiple;
    x = x - rounded * 0x1.62ep-3f;
    x = x - rounded * 0x1.0bfbe8p-17f;

    float p = 0x1.557624p-3f + x * 0x1.557624p-5f;
    p = 0x1.fffffep-2f + x * p;
    p = 0x1.fffffep-1f + x * p;
    p = p * x;
    const unsigned index = (unsigned)multiple & 3u;
    float value = base[index] + slope[index] * p;
    value = value + correction[index];
    const int32_t exponent = multiple >> 2;
    if (absolute_bits <= 0x85500000u) {
        const float scale = from_bits((uint32_t)(0x1.fcp+29f + (float)exponent * 8388608.0f));
        return scale * value;
    }

    const int32_t first = exponent / 2;
    const int32_t second = exponent - first;
    const float first_scale = from_bits((uint32_t)(first + 127) << 23);
    const float second_scale = from_bits((uint32_t)(second + 127) << 23);
    return second_scale * (first_scale * value);
}
/* Satisfaction uses this polynomial with a cutoff angle below pi/4. */
static inline float stock_cutoff_tangent(float angle)
{
    if ((to_bits(angle) << 1) < 0x73000000u)
        return angle;

    const float squared = angle * angle;
    float p = from_bits(0x3b066d0cu) + squared * from_bits(0x3c22e9bbu);
    p = from_bits(0x3cce768au) + squared * p;
    p = from_bits(0x3d59b5acu) + squared * p;
    p = from_bits(0x3e08a135u) + squared * p;
    p = from_bits(0x3eaaaa29u) + squared * p;
    return angle + angle * (p * squared);
}
#endif
