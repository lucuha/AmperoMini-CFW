/* Range reduction and polynomials used by the stock modulation oscillators. */
#ifndef AMPERO_STOCK_LFO_H
#define AMPERO_STOCK_LFO_H
#include <stdbool.h>

/* The reduction threshold of these effects covers their phase range. */
static inline unsigned stock_lfo_quadrant(float *phase)
{
    const uint32_t bits = to_bits(*phase);
    if ((bits & 0x7fffffffu) < 0x3f490fdbu)
        return 0u;

    const float scaled = *phase * from_bits(0x3f22f983u);
    const float round = bits >> 31 ? -8388608.0f : 8388608.0f;
    const float multiple = (scaled + round) - round;
    *phase = *phase - multiple * from_bits(0x3fc90000u);
    *phase = *phase - multiple * from_bits(0x39fda000u);
    *phase = *phase - multiple * from_bits(0x33a22000u);
    *phase = *phase - multiple * from_bits(0x2c34611au);
    return (unsigned)(int32_t)multiple & 3u;
}

static inline float stock_lfo_polynomial(float phase, unsigned quadrant, bool cosine)
{
    const float squared = phase * phase;
    float value;
    if (((quadrant & 1u) == 0u) == cosine) {
        float p = from_bits(0x3d2a9fcau) + squared * from_bits(0xbab23ab9u);
        p = from_bits(0xbeffffddu) + squared * p;
        value = 1.0f + squared * p;
    } else {
        float p = from_bits(0x3c0882dau) - squared * from_bits(0x394c6d33u);
        p = from_bits(0xbe2aaaa0u) + squared * p;
        value = phase + phase * (p * squared);
    }

    const bool negate = cosine ? ((quadrant + 1u) & 2u) != 0u : (quadrant & 2u) != 0u;
    return negate ? -value : value;
}

/* Callers supply bounded phases from their LFO counters or filter controls. */
static inline float stock_lfo(float phase, bool cosine)
{
    const uint32_t magnitude = to_bits(phase) & 0x7fffffffu;
    if (magnitude < 0x39800000u)
        return cosine ? 1.0f : phase;
    if (magnitude >= 0x46490e49u)
        return from_bits(0x7fc00000u);

    const unsigned quadrant = stock_lfo_quadrant(&phase);
    return stock_lfo_polynomial(phase, quadrant, cosine);
}
/* Degree-five arcsine approximation used after the oscillator in sweep effects. */
static inline float stock_lfo_asin(float value)
{
    const uint32_t bits = to_bits(value);
    const uint32_t magnitude = bits & 0x7fffffffu;
    if (magnitude < 0x39000000u)
        return value;
    if (magnitude > 0x3f800000u)
        return from_bits(0x7fc00000u);

    float reduced = value;
    float squared = reduced * reduced;
    float high = 0.0f;
    float low = 0.0f;
    if (magnitude > 0x3f000000u) {
        squared = (1.0f - from_bits(magnitude)) * 0.5f;
        float root = __builtin_sqrtf(squared);
        const bool negative = (bits >> 31) != 0;
        if (negative)
            root = -root;
        reduced = root * -2.0f;
        high = from_bits(negative ? 0xbfc90000u : 0x3fc90000u);
        low = from_bits(negative ? 0xb9fdaa22u : 0x39fdaa22u);
    }

    float p = from_bits(0x3cd88ac7u) + squared * from_bits(0x3d1cfe24u);
    p = from_bits(0x3d38671eu) + squared * p;
    p = from_bits(0x3d99931bu) + squared * p;
    p = from_bits(0x3e2aaaafu) + squared * p;
    return ((low + reduced) + (reduced * squared) * p) + high;
}

/* Tangent and arctangent used to make the ramp wave in CustomTrem. */
static inline float stock_lfo_tan(float phase)
{
    const uint32_t magnitude = to_bits(phase) & 0x7fffffffu;
    if (magnitude < 0x39800000u)
        return phase;
    if (magnitude >= 0x46490e49u)
        return from_bits(0x7fc00000u);
    const unsigned quadrant = stock_lfo_quadrant(&phase);
    const float squared = phase * phase;
    float p = from_bits(0x3b066d0cu) + squared * from_bits(0x3c22e9bbu);
    p = from_bits(0x3cce768au) + squared * p;
    p = from_bits(0x3d59b5acu) + squared * p;
    p = from_bits(0x3e08a135u) + squared * p;
    p = from_bits(0x3eaaaa29u) + squared * p;
    const float value = phase + phase * (p * squared);
    return quadrant & 1u ? -1.0f / value : value;
}

static inline float stock_lfo_atan(float value)
{
    const uint32_t bits = to_bits(value);
    const uint32_t magnitude = bits & 0x7fffffffu;
    if (magnitude < 0x39000000u)
        return value;
    const bool negative = (bits >> 31) != 0;
    if (magnitude >= 0x4b800000u)
        return from_bits(magnitude > 0x7f800000u ? bits :
                         negative ? 0xbfc90fdbu : 0x3fc90fdbu);

    float high = 0.0f;
    float low = 0.0f;
    if (magnitude > 0x3f800000u) {
        high = from_bits(negative ? 0xbfc90000u : 0x3fc90000u);
        low = from_bits(negative ? 0xb9fdaa22u : 0x39fdaa22u);
        value = -1.0f / value;
    }
    if ((to_bits(value) & 0x7fffffffu) > 0x3f000000u) {
        const bool reduced_negative = (to_bits(value) >> 31) != 0;
        const float offset = reduced_negative ? -0.5f : 0.5f;
        high = high + from_bits(reduced_negative ? 0xbeed6000u : 0x3eed6000u);
        low = low + from_bits(reduced_negative ? 0xb7ce0ac3u : 0x37ce0ac3u);
        value = (value - offset) / (1.0f + value * offset);
    }

    const float squared = value * value;
    float p = from_bits(0x3dd5b88fu) + squared * from_bits(0xbd65ad2du);
    p = from_bits(0xbe11b50fu) + squared * p;
    p = from_bits(0x3e4cc861u) + squared * p;
    p = from_bits(0xbeaaaaa8u) + squared * p;
    return ((low + (value * squared) * p) + value) + high;
}
#endif
