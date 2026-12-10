/* Operations shared by the scalar stock effect transcriptions. */
#ifndef AMPERO_STOCK_THUMB_MATH_H
#define AMPERO_STOCK_THUMB_MATH_H

typedef uintptr_t AliasWord __attribute__((__may_alias__));

static inline uint32_t to_bits(float value)
{
    union { float f; uint32_t u; } bits = {.f = value};
    return bits.u;
}

static inline float from_bits(uint32_t value)
{
    union { float f; uint32_t u; } bits = {.u = value};
    return bits.f;
}

static inline int32_t truncate_signed(float value)
{
    if (value >= 0x1p31f)
        return INT32_MAX;
    if (value <= -0x1p31f)
        return INT32_MIN;
    return value == value ? (int32_t)value : 0;
}

static inline uint32_t truncate_unsigned(float value)
{
    if (value >= 0x1p32f)
        return UINT32_MAX;
    return value > 0.0f ? (uint32_t)value : 0u;
}

static inline void flags_sub(uint32_t a, uint32_t b, int *n, int *z, int *c, int *v)
{
    const uint32_t result = a - b;
    *n = (int32_t)result < 0;
    *z = result == 0;
    *c = a >= b;
    *v = ((a ^ b) & (a ^ result)) >> 31;
}

static inline void flags_add(uint32_t a, uint32_t b, int *n, int *z, int *c, int *v)
{
    const uint32_t result = a + b;
    *n = (int32_t)result < 0;
    *z = result == 0;
    *c = result < a;
    *v = (~(a ^ b) & (a ^ result)) >> 31;
}

#endif
