/*
 * 自制效果用的快速数学函数（无 C 库）。精度约为 1e-4 量级，适合音频处理。
 * Fast math for custom effects (there is no C library). Accuracy is around
 * 1e-4, which suits audio work; check it before using these for anything else.
 */

#ifndef AMPERO_EFFECT_MATH_H
#define AMPERO_EFFECT_MATH_H

#include <stdint.h>

#define AM_PI       3.14159265358979f
#define AM_TWO_PI   6.28318530717959f

static inline float am_fabsf(float x) { return __builtin_fabsf(x); }
static inline float am_sqrtf(float x) { return __builtin_sqrtf(x); } /* VSQRT */
static inline float am_minf(float a, float b) { return a < b ? a : b; }
static inline float am_maxf(float a, float b) { return a > b ? a : b; }
static inline float am_clampf(float x, float lo, float hi) { return am_minf(am_maxf(x, lo), hi); }

static inline float am_floorf(float x)
{
    float t = (float)(int32_t)x;
    return t > x ? t - 1.f : t;
}

/* sin(x) for any x: range reduction to [-pi, pi], then a 7th-order odd polynomial. */
static inline float am_sinf(float x)
{
    x -= AM_TWO_PI * am_floorf((x + AM_PI) * (1.f / AM_TWO_PI));
    if (x > 0.5f * AM_PI) x = AM_PI - x;
    else if (x < -0.5f * AM_PI) x = -AM_PI - x;
    float x2 = x * x;
    return x * (1.f + x2 * (-1.6666654e-1f + x2 * (8.3321608e-3f + x2 * -1.9515296e-4f)));
}

static inline float am_cosf(float x) { return am_sinf(x + 0.5f * AM_PI); }

/* 2^x, valid for -126 < x < 128. */
static inline float am_exp2f(float x)
{
    if (x < -126.f) return 0.f;
    if (x > 127.f) x = 127.f;
    /* Center the polynomial interval so exponents immediately below an
     * integer do not suffer a large discontinuity (notably x near 0). */
    const int32_t i = (int32_t)(x + (x >= 0.f ? .5f : -.5f));
    const float f = x - (float)i;
    const float p = 1.f + f * (6.9314718e-1f + f * (2.4022650e-1f + f * (5.5504109e-2f
                   + f * (9.6181291e-3f + f * (1.3333558e-3f + f * (1.5403530e-4f
                   + f * 1.5252734e-5f))))));
    union { float f; uint32_t u; } v = { p };
    v.u += (uint32_t)i << 23;
    return v.f;
}

/* log2(x) for x > 0. */
static inline float am_log2f(float x)
{
    union { float f; uint32_t u; } v = { x };
    float e = (float)((int32_t)((v.u >> 23) & 0xFF) - 127);
    v.u = (v.u & 0x007FFFFF) | 0x3F800000; /* mantissa in [1, 2) */
    float m = v.f;
    if (m > 1.41421356f) { m *= 0.5f; e += 1.f; } /* now in [0.707, 1.414) */
    float s = (m - 1.f) / (m + 1.f), s2 = s * s;  /* ln m = 2 atanh s */
    return e + s * (2.8853901f + s2 * (0.9617967f + s2 * (0.5770780f + s2 * 0.4121986f)));
}

static inline float am_expf(float x) { return am_exp2f(x * 1.4426950409f); }
static inline float am_logf(float x) { return am_log2f(x) * 0.6931471806f; }
static inline float am_powf(float base, float e) { return base <= 0.f ? 0.f : am_exp2f(e * am_log2f(base)); }

/* Decibels to linear gain and back. */
static inline float am_db_to_gain(float db) { return am_exp2f(db * 0.1660964047f); }
static inline float am_gain_to_db(float g) { return 6.0205999f * am_log2f(g); }

/* Smooth saturation: tanh(x) with a rational approximation, exact at the limits. */
static inline float am_tanhf(float x)
{
    if (x > 4.97f) return 1.f;
    if (x < -4.97f) return -1.f;
    float x2 = x * x;
    return x * (135135.f + x2 * (17325.f + x2 * (378.f + x2)))
             / (135135.f + x2 * (62370.f + x2 * (3150.f + x2 * 28.f)));
}

/* 1 - exp(-x) for a nonnegative exponent magnitude.
 * Avoid cancellation for slow envelope/tone controls. */
static inline float am_one_minus_exp_neg(float x)
{
    if (x <= .125f)
        return x * (1.f + x * (-.5f + x * (1.f/6.f + x * (-1.f/24.f + x * (1.f/120.f - x/720.f)))));
    return 1.f - am_expf(-x);
}

/* One-pole smoothing coefficient for a time constant in milliseconds. */
static inline float am_smooth_coeff(float ms)
{
    return am_one_minus_exp_neg(1000.f / (ms * 44100.f));
}

#endif
