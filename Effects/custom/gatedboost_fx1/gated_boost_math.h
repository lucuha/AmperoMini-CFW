/* The GatedBoost gain calculation always raises 10 to a finite control-derived exponent. */
#ifndef AMPERO_GATED_BOOST_MATH_H
#define AMPERO_GATED_BOOST_MATH_H
#include "../stock_lfo.h"
#include "../stock_exp2.h"

static inline float stock_gain_pow10(float exponent)
{
    /* Keil powf splits 16 * log2(10) into a rounded float and its residual. */
    const float log_high = from_bits(0x4254a000u);
    const float log_low = from_bits(0xbbb0f686u);
    float high = from_bits((to_bits(exponent) + 0x800u) & ~0xfffu);
    const float exponent_low = exponent - high;
    const float product = log_high * high;
    float low = log_high * exponent_low + log_low * (high + exponent_low);
    high = from_bits((to_bits(product + low) + 0x800u) & ~0xfffu);
    low = (product - high) + low;
    return stock_exp2_sixteenths(high, low);
}
#endif
