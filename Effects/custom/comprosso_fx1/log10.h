/* Stock binary32 logarithm used by the compressor side chain. */
#ifndef AMPERO_COMPROSSO_LOG10_H
#define AMPERO_COMPROSSO_LOG10_H

#include "../stock_drive_exp.h"
#include "../gatedboost_fx1/gated_boost_math.h"

static inline float compressor_log10(float sample)
{
    static const float log_high[8] = { 0x0.0p+0f, 0x1.a300000000000p-5f, 0x1.8ce0000000000p-4f, 0x1.1b20000000000p-3f, 0x1.68a0000000000p-3f, 0x1.afc0000000000p-3f, 0x1.f1a0000000000p-3f, 0x1.1780000000000p-2f };
    static const float log_low[8] = { 0x0.0p+0f, 0x1.53ac140000000p-18f, 0x1.1838860000000p-16f, 0x1.e71eca0000000p-15f, 0x1.445b060000000p-18f, 0x1.3e3a240000000p-15f, 0x1.deeb660000000p-15f, 0x1.b4a7a40000000p-15f };
    uint32_t bits = to_bits(sample);
    if (bits == 0u)
        return from_bits(0xff800000u);
    if (bits >= 0x7f800000u)
        return sample;

    int adjustment = 0;
    if (bits < 0x00800000u) {
        bits = to_bits(sample * 8388608.0f);
        adjustment = -23;
    }
    const uint32_t selector = bits + 0x80000u;
    const int exponent = (int)(selector >> 23) - 127;
    const unsigned index = (selector >> 20) & 7u;
    const float normalized = from_bits(bits - ((uint32_t)exponent << 23));
    const float total = (float)(exponent + adjustment);

    if (exponent + adjustment == 0 && index == 0u) {
        const float delta = normalized - 1.0f;
        const float squared = delta * delta;
        float p = from_bits(0xbdde7972u) + delta * from_bits(0x3da94f92u);
        p = from_bits(0x3e143e2du) + delta * p;
        p = from_bits(0xbe5e5bd8u) + delta * p;
        float result = squared * p;
        result = result + delta * from_bits(0x3c4b7b15u);
        return result + delta * 0.421875f;
    }

    const float reference = from_bits(0x3f800000u + (index << 20));
    const float quotient = (normalized - reference) / (normalized + reference);
    const float squared = quotient * quotient;
    const float polynomial = from_bits(0x3e943d3bu) + squared * from_bits(0x3e3202deu);
    const float correction = (quotient * squared) * polynomial;
    const float high = log_high[index] + total * from_bits(0x3e9a2000u);
    const float low = log_low[index] + total * from_bits(0x369a84fcu);
    return high + ((low + correction) + quotient * from_bits(0x3f5e5bd9u));
}

#endif
