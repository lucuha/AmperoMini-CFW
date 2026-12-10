/* Conversions used by effects with stock software-double arithmetic. */
#ifndef AMPERO_STOCK_SOFT_DOUBLE_H
#define AMPERO_STOCK_SOFT_DOUBLE_H

#include "stock_thumb_math.h"

static inline double stock_promote_sample(float sample)
{
    const uint32_t bits = to_bits(sample);
    if ((bits & 0x7f800000u) == 0)
        sample = from_bits(bits & 0x80000000u);
    return (double)sample;
}

static inline float stock_demote_sample(double sample)
{
    /* The stock conversion flushes values below FLT_MIN. */
    if (__builtin_fabs(sample) < 0x1p-126)
        return (float)__builtin_copysign(0.0, sample);
    return (float)sample;
}

#endif
