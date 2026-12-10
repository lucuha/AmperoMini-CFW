/* C transcription of AMP/49_AmpageFilp.bin. SHA-256: 32498bac7fc73da1341bb628c8b934006062ce5a53a3abba87f48b1a69fcc76a. */
#include "ampero_effect.h"

#pragma clang fp contract(off)

typedef uint32_t ScalarWord __attribute__((may_alias));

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

static inline void flags_sub(uint32_t a, uint32_t b, int *n, int *z, int *c, int *v)
{
    uint32_t result = a - b;
    *n = (int32_t)result < 0;
    *z = result == 0;
    *c = a >= b;
    *v = ((a ^ b) & (a ^ result)) >> 31;
}

static inline void flags_add(uint32_t a, uint32_t b, int *n, int *z, int *c, int *v)
{
    uint32_t result = a + b;
    *n = (int32_t)result < 0;
    *z = result == 0;
    *c = result < a;
    *v = (~(a ^ b) & (a ^ result)) >> 31;
}

static float state[92];

static const float stock_constants[] = {
    0x1.0101020000000p-8f, -0x1.205bc00000000p-10f, -0x1.6f00680000000p-11f, 0x1.a36e2e0000000p-14f,
    0x1.89374c0000000p-10f, 0x1.a36e2e0000000p-9f, 0x1.3a92a40000000p-8f, 0x1.5b573e0000000p-8f,
    0x1.bda5120000000p-9f, -0x1.a36e2e0000000p-10f, -0x1.2d77320000000p-7f, -0x1.1eb8520000000p-6f,
    -0x1.7dbf480000000p-6f, -0x1.73eab40000000p-6f, -0x1.930be00000000p-7f, 0x1.3dd9800000000p-7f,
    0x1.58e21a0000000p-5f, 0x1.4a8c160000000p-4f, 0x1.e8a71e0000000p-4f, 0x1.3404ea0000000p-3f,
    0x1.57a7860000000p-3f, 0x1.57a7860000000p-3f, 0x1.3404ea0000000p-3f, 0x1.e8a71e0000000p-4f,
    0x1.4a8c160000000p-4f, 0x1.58e21a0000000p-5f, 0x1.3dd9800000000p-7f, -0x1.930be00000000p-7f,
    -0x1.73eab40000000p-6f, -0x1.7dbf480000000p-6f, -0x1.1eb8520000000p-6f, -0x1.2d77320000000p-7f,
    -0x1.a36e2e0000000p-10f, 0x1.bda5120000000p-9f, 0x1.5b573e0000000p-8f, 0x1.3a92a40000000p-8f,
    0x1.a36e2e0000000p-9f, 0x1.89374c0000000p-10f, 0x1.a36e2e0000000p-14f, -0x1.6f00680000000p-11f,
    -0x1.205bc00000000p-10f,
};


static float stock_exp(float x)
{
    static const float correction[4] = {0x1.0000000000000p+0f, 0x1.3060000000000p+0f, 0x1.6a00000000000p+0f, 0x1.ae80000000000p+0f};
    static const float base[4] = {0x0.0p+0f, 0x1.fc14640000000p-13f, 0x1.3cccfe0000000p-13f, 0x1.3f32b60000000p-13f};
    static const float slope[4] = {0x1.0000000000000p+0f, 0x1.306fe00000000p+0f, 0x1.6a09e60000000p+0f, 0x1.ae89fa0000000p+0f};
    const uint32_t bits = to_bits(x);
    if ((bits << 1) < 0x67000000u)
        return 1.0f;
    float y = x * 0x1.7154760000000p+2f;
    y = (bits & 0x80000000u ? -0.5f : 0.5f) + y;
    const int n = (int)y;
    const float multiple = (float)n;
    x = x - multiple * 0x1.62e0000000000p-3f;
    x = x - multiple * 0x1.0bfbe80000000p-17f;
    float p = 0x1.5576240000000p-3f + x * 0x1.5576240000000p-5f;
    p = 0x1.fffffe0000000p-2f + x * p;
    p = 0x1.fffffe0000000p-1f + x * p;
    p = p * x;
    unsigned index = (unsigned)n & 3u;
    float q = base[index] + slope[index] * p;
    q = q + correction[index];
    const float scale = from_bits((uint32_t)(0x1.fc00000000000p+29f + (float)(n >> 2) * 8388608.0f));
    return scale * q;
}

static void update_tone(void)
{
    uintptr_t r0 = 0, r1 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    _Alignas(8) float scratch[2];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x30b6e: ldr r0, [pc, #0x3f8] */
    s2 = 0x1.5954280000000p-1f; /* 0x30b70: vldr s2, [pc, #1016] */
    s6 = -0x1.50ddce0000000p+1f; /* 0x30b74: vldr s6, [pc, #1016] */
    s8 = 0x1.ec9b380000000p+1f; /* 0x30b78: vldr s8, [pc, #1016] */
    s11 = -0x1.3ff1200000000p+1f; /* 0x30b7c: vldr s11, [pc, #1016] */
    s13 = 0x1.377ac80000000p-1f; /* 0x30b80: vldr s13, [pc, #1016] */
    s16 = 0x1.ffcfe20000000p+2f; /* 0x30b84: vldr s16, [pc, #1016] */
    s19 = -0x1.f25d1a0000000p+4f; /* 0x30b88: vldr s19, [pc, #1016] */
    s22 = 0x1.6bbb260000000p+5f; /* 0x30b8c: vldr s22, [pc, #1016] */
    s25 = -0x1.d7a51c0000000p+4f; /* 0x30b90: vldr s25, [pc, #1016] */
    s28 = 0x1.ca5fd00000000p+2f; /* 0x30b94: vldr s28, [pc, #1016] */
    s3 = 0x1.fae1040000000p-1f; /* 0x30b98: vldr s3, [pc, #1016] */
    s7 = 0x1.e461180000000p+1f; /* 0x30b9c: vldr s7, [pc, #1016] */
    s9 = 0x1.5ae7540000000p+2f; /* 0x30ba0: vldr s9, [pc, #1016] */
    s12 = 0x1.b95b0c0000000p+1f; /* 0x30ba4: vldr s12, [pc, #1016] */
    s14 = 0x1.a4d4ee0000000p-1f; /* 0x30ba8: vldr s14, [pc, #1016] */
    s17 = 0x1.0dcbbc0000000p+3f; /* 0x30bac: vldr s17, [pc, #1016] */
    s20 = 0x1.ff86100000000p+4f; /* 0x30bb0: vldr s20, [pc, #1016] */
    s23 = 0x1.6b5e540000000p+5f; /* 0x30bb4: vldr s23, [pc, #1016] */
    s26 = 0x1.ca7c260000000p+4f; /* 0x30bb8: vldr s26, [pc, #1016] */
    s29 = 0x1.b17ec00000000p+2f; /* 0x30bbc: vldr s29, [pc, #1016] */
    s4 = 0x1.88e3460000000p-8f; /* 0x30bc0: vldr s4, [pc, #1016] */
    s10 = 0x1.15ec7c0000000p-10f; /* 0x30bc4: vldr s10, [pc, #1016] */
    s15 = 0x1.4368240000000p-8f; /* 0x30bc8: vldr s15, [pc, #1016] */
    s18 = 0x1.64ecd60000000p-2f; /* 0x30bcc: vldr s18, [pc, #1016] */
    s21 = 0x1.356ef00000000p+0f; /* 0x30bd0: vldr s21, [pc, #1016] */
    s24 = 0x1.90127c0000000p+0f; /* 0x30bd4: vldr s24, [pc, #1016] */
    s27 = 0x1.c8d65a0000000p-1f; /* 0x30bd8: vldr s27, [pc, #1016] */
    s30 = 0x1.8467cc0000000p-3f; /* 0x30bdc: vldr s30, [pc, #1016] */
    s1 = 0x1.5cdf260000000p-1f; /* 0x30be0: vldr s1, [pc, #1016] */
    s0 = *(float *)(r0 + (20)); /* 0x30be4: vldr s0, [r0, #20] */
    s5 = (s0 * s1); /* 0x30be8: vmul.f32 s5, s0, s1 */
    s1 = *(float *)(r0 + (28)); /* 0x30bec: vldr s1, [r0, #28] */
    s31 = (s1 * s1); /* 0x30bf0: vmul.f32 s31, s1, s1 */
    *(float *)(sp + (0)) = s31; /* 0x30bf4: vstr s31, [sp] */
    s31 = (s0 * s0); /* 0x30bf8: vmul.f32 s31, s0, s0 */
    *(float *)(sp + (4)) = s31; /* 0x30bfc: vstr s31, [sp, #4] */
    s2 = (s31 * s2); /* 0x30c00: vmul.f32 s2, s31, s2 */
    s31 = *(float *)(sp + (0)); /* 0x30c04: vldr s31, [sp] */
    s2 = (s2 * s31); /* 0x30c08: vmul.f32 s2, s2, s31 */
    s31 = *(float *)(sp + (4)); /* 0x30c0c: vldr s31, [sp, #4] */
    s6 = (s31 * s6); /* 0x30c10: vmul.f32 s6, s31, s6 */
    s31 = *(float *)(sp + (0)); /* 0x30c14: vldr s31, [sp] */
    s6 = (s6 * s31); /* 0x30c18: vmul.f32 s6, s6, s31 */
    s31 = *(float *)(sp + (4)); /* 0x30c1c: vldr s31, [sp, #4] */
    s8 = (s31 * s8); /* 0x30c20: vmul.f32 s8, s31, s8 */
    s31 = *(float *)(sp + (0)); /* 0x30c24: vldr s31, [sp] */
    s8 = (s8 * s31); /* 0x30c28: vmul.f32 s8, s8, s31 */
    s31 = *(float *)(sp + (4)); /* 0x30c2c: vldr s31, [sp, #4] */
    s11 = (s31 * s11); /* 0x30c30: vmul.f32 s11, s31, s11 */
    s31 = *(float *)(sp + (0)); /* 0x30c34: vldr s31, [sp] */
    s11 = (s11 * s31); /* 0x30c38: vmul.f32 s11, s11, s31 */
    s31 = *(float *)(sp + (4)); /* 0x30c3c: vldr s31, [sp, #4] */
    s13 = (s31 * s13); /* 0x30c40: vmul.f32 s13, s31, s13 */
    s31 = *(float *)(sp + (0)); /* 0x30c44: vldr s31, [sp] */
    s13 = (s13 * s31); /* 0x30c48: vmul.f32 s13, s13, s31 */
    s31 = *(float *)(sp + (4)); /* 0x30c4c: vldr s31, [sp, #4] */
    s16 = (s31 * s16); /* 0x30c50: vmul.f32 s16, s31, s16 */
    s31 = *(float *)(sp + (0)); /* 0x30c54: vldr s31, [sp] */
    s16 = (s16 * s31); /* 0x30c58: vmul.f32 s16, s16, s31 */
    s31 = *(float *)(sp + (4)); /* 0x30c5c: vldr s31, [sp, #4] */
    s19 = (s31 * s19); /* 0x30c60: vmul.f32 s19, s31, s19 */
    s31 = *(float *)(sp + (0)); /* 0x30c64: vldr s31, [sp] */
    s19 = (s19 * s31); /* 0x30c68: vmul.f32 s19, s19, s31 */
    s31 = *(float *)(sp + (4)); /* 0x30c6c: vldr s31, [sp, #4] */
    s22 = (s31 * s22); /* 0x30c70: vmul.f32 s22, s31, s22 */
    s31 = *(float *)(sp + (0)); /* 0x30c74: vldr s31, [sp] */
    s22 = (s22 * s31); /* 0x30c78: vmul.f32 s22, s22, s31 */
    s31 = *(float *)(sp + (4)); /* 0x30c7c: vldr s31, [sp, #4] */
    s25 = (s31 * s25); /* 0x30c80: vmul.f32 s25, s31, s25 */
    s31 = *(float *)(sp + (0)); /* 0x30c84: vldr s31, [sp] */
    s25 = (s25 * s31); /* 0x30c88: vmul.f32 s25, s25, s31 */
    s31 = *(float *)(sp + (4)); /* 0x30c8c: vldr s31, [sp, #4] */
    s28 = (s31 * s28); /* 0x30c90: vmul.f32 s28, s31, s28 */
    s31 = *(float *)(sp + (0)); /* 0x30c94: vldr s31, [sp] */
    s28 = (s28 * s31); /* 0x30c98: vmul.f32 s28, s28, s31 */
    s31 = *(float *)(sp + (4)); /* 0x30c9c: vldr s31, [sp, #4] */
    s3 = (s31 * s3); /* 0x30ca0: vmul.f32 s3, s31, s3 */
    s2 = s2 - (s3 * s1); /* 0x30ca4: vmls.f32 s2, s3, s1 */
    s2 = s2 - (s31 * s4); /* 0x30ca8: vmls.f32 s2, s31, s4 */
    s31 = *(float *)(sp + (0)); /* 0x30cac: vldr s31, [sp] */
    s2 = s2 - (s5 * s31); /* 0x30cb0: vmls.f32 s2, s5, s31 */
    s31 = *(float *)(sp + (4)); /* 0x30cb4: vldr s31, [sp, #4] */
    s3 = (s31 * s7); /* 0x30cb8: vmul.f32 s3, s31, s7 */
    s5 = (s31 * s17); /* 0x30cbc: vmul.f32 s5, s31, s17 */
    s4 = (s31 * s14); /* 0x30cc0: vmul.f32 s4, s31, s14 */
    s7 = (s31 * s20); /* 0x30cc4: vmul.f32 s7, s31, s20 */
    s6 = s6 + (s3 * s1); /* 0x30cc8: vmla.f32 s6, s3, s1 */
    s3 = (s31 * s9); /* 0x30ccc: vmul.f32 s3, s31, s9 */
    s9 = (s31 * s23); /* 0x30cd0: vmul.f32 s9, s31, s23 */
    s17 = (s31 * s29); /* 0x30cd4: vmul.f32 s17, s31, s29 */
    s2 = s2 + (s0 * s1); /* 0x30cd8: vmla.f32 s2, s0, s1 */
    s8 = s8 - (s3 * s1); /* 0x30cdc: vmls.f32 s8, s3, s1 */
    s3 = (s31 * s12); /* 0x30ce0: vmul.f32 s3, s31, s12 */
    s12 = (s31 * s26); /* 0x30ce4: vmul.f32 s12, s31, s26 */
    s13 = s13 - (s4 * s1); /* 0x30ce8: vmls.f32 s13, s4, s1 */
    s16 = s16 - (s5 * s1); /* 0x30cec: vmls.f32 s16, s5, s1 */
    s11 = s11 + (s3 * s1); /* 0x30cf0: vmla.f32 s11, s3, s1 */
    s19 = s19 + (s7 * s1); /* 0x30cf4: vmla.f32 s19, s7, s1 */
    s22 = s22 - (s9 * s1); /* 0x30cf8: vmls.f32 s22, s9, s1 */
    s25 = s25 + (s12 * s1); /* 0x30cfc: vmla.f32 s25, s12, s1 */
    s28 = s28 - (s17 * s1); /* 0x30d00: vmls.f32 s28, s17, s1 */
    s14 = 0x1.6476e20000000p-7f; /* 0x30d04: vldr s14, [pc, #728] */
    s6 = s6 + (s31 * s14); /* 0x30d08: vmla.f32 s6, s31, s14 */
    s3 = 0x1.528abe0000000p+1f; /* 0x30d0c: vldr s3, [pc, #724] */
    s4 = 0x1.ec82a60000000p+1f; /* 0x30d10: vldr s4, [pc, #724] */
    s5 = 0x1.3e44300000000p+1f; /* 0x30d14: vldr s5, [pc, #724] */
    s7 = 0x1.34520a0000000p-1f; /* 0x30d18: vldr s7, [pc, #724] */
    s9 = 0x1.0263aa0000000p+3f; /* 0x30d1c: vldr s9, [pc, #724] */
    s12 = 0x1.f4d6960000000p+4f; /* 0x30d20: vldr s12, [pc, #724] */
    s17 = 0x1.6bba060000000p+5f; /* 0x30d24: vldr s17, [pc, #724] */
    s20 = 0x1.d52ba00000000p+4f; /* 0x30d28: vldr s20, [pc, #724] */
    s8 = s8 + (s31 * s10); /* 0x30d2c: vmla.f32 s8, s31, s10 */
    s10 = 0x1.c571600000000p+2f; /* 0x30d30: vldr s10, [pc, #720] */
    s11 = s11 - (s31 * s14); /* 0x30d34: vmls.f32 s11, s31, s14 */
    s13 = s13 + (s31 * s15); /* 0x30d38: vmla.f32 s13, s31, s15 */
    s16 = s16 - (s31 * s18); /* 0x30d3c: vmls.f32 s16, s31, s18 */
    s19 = s19 + (s31 * s21); /* 0x30d40: vmla.f32 s19, s31, s21 */
    s22 = s22 - (s31 * s24); /* 0x30d44: vmls.f32 s22, s31, s24 */
    s25 = s25 + (s31 * s27); /* 0x30d48: vmla.f32 s25, s31, s27 */
    s28 = s28 - (s31 * s30); /* 0x30d4c: vmls.f32 s28, s31, s30 */
    s3 = (s0 * s3); /* 0x30d50: vmul.f32 s3, s0, s3 */
    s4 = (s0 * s4); /* 0x30d54: vmul.f32 s4, s0, s4 */
    s5 = (s0 * s5); /* 0x30d58: vmul.f32 s5, s0, s5 */
    s7 = (s0 * s7); /* 0x30d5c: vmul.f32 s7, s0, s7 */
    s9 = (s0 * s9); /* 0x30d60: vmul.f32 s9, s0, s9 */
    s12 = (s0 * s12); /* 0x30d64: vmul.f32 s12, s0, s12 */
    s14 = (s0 * s17); /* 0x30d68: vmul.f32 s14, s0, s17 */
    s15 = (s0 * s20); /* 0x30d6c: vmul.f32 s15, s0, s20 */
    s27 = (s0 * s10); /* 0x30d70: vmul.f32 s27, s0, s10 */
    s10 = 0x1.e6bc520000000p+1f; /* 0x30d74: vldr s10, [pc, #656] */
    s17 = 0x1.5ace860000000p+2f; /* 0x30d78: vldr s17, [pc, #656] */
    s18 = 0x1.b6ffd20000000p+1f; /* 0x30d7c: vldr s18, [pc, #656] */
    s20 = 0x1.a07c560000000p-1f; /* 0x30d80: vldr s20, [pc, #656] */
    s21 = 0x1.1069f60000000p+3f; /* 0x30d84: vldr s21, [pc, #656] */
    s23 = 0x1.00ffb20000000p+5f; /* 0x30d88: vldr s23, [pc, #656] */
    s24 = 0x1.6b4c060000000p+5f; /* 0x30d8c: vldr s24, [pc, #656] */
    s26 = 0x1.c802d40000000p+4f; /* 0x30d90: vldr s26, [pc, #656] */
    s31 = *(float *)(sp + (0)); /* 0x30d94: vldr s31, [sp] */
    s6 = s6 + (s3 * s31); /* 0x30d98: vmla.f32 s6, s3, s31 */
    s8 = s8 - (s4 * s31); /* 0x30d9c: vmls.f32 s8, s4, s31 */
    s3 = 0x1.acd4d40000000p+2f; /* 0x30da0: vldr s3, [pc, #644] */
    s4 = (s0 * s10); /* 0x30da4: vmul.f32 s4, s0, s10 */
    s10 = (s0 * s17); /* 0x30da8: vmul.f32 s10, s0, s17 */
    s17 = (s0 * s18); /* 0x30dac: vmul.f32 s17, s0, s18 */
    s18 = (s0 * s20); /* 0x30db0: vmul.f32 s18, s0, s20 */
    s20 = (s0 * s21); /* 0x30db4: vmul.f32 s20, s0, s21 */
    s21 = (s0 * s23); /* 0x30db8: vmul.f32 s21, s0, s23 */
    s23 = (s0 * s24); /* 0x30dbc: vmul.f32 s23, s0, s24 */
    s24 = (s0 * s26); /* 0x30dc0: vmul.f32 s24, s0, s26 */
    s26 = 0x1.8cdb7e0000000p-8f; /* 0x30dc4: vldr s26, [pc, #612] */
    s11 = s11 + (s5 * s31); /* 0x30dc8: vmla.f32 s11, s5, s31 */
    s13 = s13 - (s7 * s31); /* 0x30dcc: vmls.f32 s13, s7, s31 */
    s16 = s16 - (s9 * s31); /* 0x30dd0: vmls.f32 s16, s9, s31 */
    s19 = s19 + (s12 * s31); /* 0x30dd4: vmla.f32 s19, s12, s31 */
    s22 = s22 - (s14 * s31); /* 0x30dd8: vmls.f32 s22, s14, s31 */
    s25 = s25 + (s15 * s31); /* 0x30ddc: vmla.f32 s25, s15, s31 */
    s28 = s28 - (s27 * s31); /* 0x30de0: vmls.f32 s28, s27, s31 */
    s27 = (s0 * s3); /* 0x30de4: vmul.f32 s27, s0, s3 */
    s14 = 0x1.6421be0000000p-7f; /* 0x30de8: vldr s14, [pc, #580] */
    s15 = 0x1.32e0960000000p-10f; /* 0x30dec: vldr s15, [pc, #580] */
    s3 = 0x1.642ae20000000p-7f; /* 0x30df0: vldr s3, [pc, #580] */
    s5 = 0x1.40110e0000000p-8f; /* 0x30df4: vldr s5, [pc, #580] */
    s7 = 0x1.68638a0000000p-2f; /* 0x30df8: vldr s7, [pc, #580] */
    s9 = 0x1.36ca040000000p+0f; /* 0x30dfc: vldr s9, [pc, #580] */
    s12 = 0x1.8fba880000000p+0f; /* 0x30e00: vldr s12, [pc, #580] */
    s2 = s2 + (s0 * s26); /* 0x30e04: vmla.f32 s2, s0, s26 */
    s26 = 0x1.c620140000000p-1f; /* 0x30e08: vldr s26, [pc, #576] */
    s6 = s6 - (s4 * s1); /* 0x30e0c: vmls.f32 s6, s4, s1 */
    s8 = s8 + (s10 * s1); /* 0x30e10: vmla.f32 s8, s10, s1 */
    s10 = 0x1.803a180000000p-3f; /* 0x30e14: vldr s10, [pc, #568] */
    s4 = 0x1.7d46c20000000p-10f; /* 0x30e18: vldr s4, [pc, #568] */
    s11 = s11 - (s17 * s1); /* 0x30e1c: vmls.f32 s11, s17, s1 */
    s13 = s13 + (s18 * s1); /* 0x30e20: vmla.f32 s13, s18, s1 */
    s16 = s16 + (s20 * s1); /* 0x30e24: vmla.f32 s16, s20, s1 */
    s19 = s19 - (s21 * s1); /* 0x30e28: vmls.f32 s19, s21, s1 */
    s22 = s22 + (s23 * s1); /* 0x30e2c: vmla.f32 s22, s23, s1 */
    s25 = s25 - (s24 * s1); /* 0x30e30: vmls.f32 s25, s24, s1 */
    s28 = s28 + (s27 * s1); /* 0x30e34: vmla.f32 s28, s27, s1 */
    s17 = 0x1.198b620000000p-6f; /* 0x30e38: vldr s17, [pc, #540] */
    s23 = 0x1.8199700000000p-11f; /* 0x30e3c: vldr s23, [pc, #540] */
    s24 = 0x1.14a9c60000000p-16f; /* 0x30e40: vldr s24, [pc, #540] */
    s18 = 0x1.78f4220000000p-11f; /* 0x30e44: vldr s18, [pc, #540] */
    s20 = 0x1.2a04a20000000p-7f; /* 0x30e48: vldr s20, [pc, #540] */
    s21 = 0x1.0794040000000p-10f; /* 0x30e4c: vldr s21, [pc, #540] */
    s6 = s6 - (s0 * s14); /* 0x30e50: vmls.f32 s6, s0, s14 */
    s8 = s8 - (s0 * s15); /* 0x30e54: vmls.f32 s8, s0, s15 */
    s14 = 0x1.0912220000000p-7f; /* 0x30e58: vldr s14, [pc, #532] */
    s2 = s2 - (s31 * s23); /* 0x30e5c: vmls.f32 s2, s31, s23 */
    s15 = 0x1.0c93a60000000p-9f; /* 0x30e60: vldr s15, [pc, #528] */
    s11 = s11 + (s0 * s3); /* 0x30e64: vmla.f32 s11, s0, s3 */
    s13 = s13 - (s0 * s5); /* 0x30e68: vmls.f32 s13, s0, s5 */
    s16 = s16 + (s0 * s7); /* 0x30e6c: vmla.f32 s16, s0, s7 */
    s19 = s19 - (s0 * s9); /* 0x30e70: vmls.f32 s19, s0, s9 */
    s22 = s22 + (s0 * s12); /* 0x30e74: vmla.f32 s22, s0, s12 */
    s25 = s25 - (s0 * s26); /* 0x30e78: vmls.f32 s25, s0, s26 */
    s28 = s28 + (s0 * s10); /* 0x30e7c: vmla.f32 s28, s0, s10 */
    s0 = 0x1.18a6800000000p-6f; /* 0x30e80: vldr s0, [pc, #500] */
    s3 = 0x1.1deedc0000000p-10f; /* 0x30e84: vldr s3, [pc, #500] */
    s5 = 0x1.11f2280000000p-13f; /* 0x30e88: vldr s5, [pc, #500] */
    s7 = 0x1.f761240000000p-11f; /* 0x30e8c: vldr s7, [pc, #500] */
    s9 = 0x1.3a31920000000p-7f; /* 0x30e90: vldr s9, [pc, #500] */
    s10 = 0x1.fc14960000000p-10f; /* 0x30e94: vldr s10, [pc, #500] */
    s12 = 0x1.f55dfc0000000p-8f; /* 0x30e98: vldr s12, [pc, #500] */
    s6 = s6 + (s31 * s4); /* 0x30e9c: vmla.f32 s6, s31, s4 */
    s8 = s8 + (s31 * s24); /* 0x30ea0: vmla.f32 s8, s31, s24 */
    s2 = s2 + (s1 * s3); /* 0x30ea4: vmla.f32 s2, s1, s3 */
    s3 = 0x1.bb3dc60000000p-18f; /* 0x30ea8: vldr s3, [pc, #488] */
    s23 = 0x1.c9c7880000000p-21f; /* 0x30eac: vldr s23, [pc, #488] */
    s11 = s11 - (s31 * s4); /* 0x30eb0: vmls.f32 s11, s31, s4 */
    s13 = s13 + (s31 * s18); /* 0x30eb4: vmla.f32 s13, s31, s18 */
    s16 = s16 - (s31 * s20); /* 0x30eb8: vmls.f32 s16, s31, s20 */
    s19 = s19 + (s31 * s17); /* 0x30ebc: vmla.f32 s19, s31, s17 */
    s22 = s22 + (s31 * s21); /* 0x30ec0: vmla.f32 s22, s31, s21 */
    s25 = s25 - (s31 * s17); /* 0x30ec4: vmls.f32 s25, s31, s17 */
    s28 = s28 + (s31 * s14); /* 0x30ec8: vmla.f32 s28, s31, s14 */
    s4 = 0x1.9e3a3a0000000p-17f; /* 0x30ecc: vldr s4, [pc, #460] */
    s14 = 0x1.bce64c0000000p-21f; /* 0x30ed0: vldr s14, [pc, #460] */
    s17 = 0x1.82d2ea0000000p-18f; /* 0x30ed4: vldr s17, [pc, #460] */
    s18 = 0x1.9d97c00000000p-12f; /* 0x30ed8: vldr s18, [pc, #460] */
    s20 = 0x1.3028e00000000p-11f; /* 0x30edc: vldr s20, [pc, #460] */
    s21 = 0x1.73b0e80000000p-13f; /* 0x30ee0: vldr s21, [pc, #460] */
    s24 = 0x1.30ed340000000p-11f; /* 0x30ee4: vldr s24, [pc, #460] */
    s26 = 0x1.c46d420000000p-13f; /* 0x30ee8: vldr s26, [pc, #460] */
    s6 = s6 - (s1 * s15); /* 0x30eec: vmls.f32 s6, s1, s15 */
    s8 = s8 - (s1 * s5); /* 0x30ef0: vmls.f32 s8, s1, s5 */
    s11 = s11 + (s1 * s15); /* 0x30ef4: vmla.f32 s11, s1, s15 */
    s19 = s19 - (s1 * s0); /* 0x30ef8: vmls.f32 s19, s1, s0 */
    s25 = s25 + (s1 * s0); /* 0x30efc: vmla.f32 s25, s1, s0 */
    s13 = s13 - (s1 * s7); /* 0x30f00: vmls.f32 s13, s1, s7 */
    r0 = (uintptr_t)((uint8_t *)state + 80); /* 0x30f04: ldr r0, [pc, #0x1b4] */
    s2 = (s2 + s3); /* 0x30f06: vadd.f32 s2, s2, s3 */
    s16 = s16 + (s1 * s9); /* 0x30f0a: vmla.f32 s16, s1, s9 */
    s22 = s22 - (s1 * s10); /* 0x30f0e: vmls.f32 s22, s1, s10 */
    s28 = s28 - (s1 * s12); /* 0x30f12: vmls.f32 s28, s1, s12 */
    s0 = (s6 + s23); /* 0x30f16: vadd.f32 s0, s6, s23 */
    *(float *)(r0 + (0)) = s2; /* 0x30f1a: vstr s2, [r0] */
    s1 = (s8 - s4); /* 0x30f1e: vsub.f32 s1, s8, s4 */
    s2 = (s11 - s14); /* 0x30f22: vsub.f32 s2, s11, s14 */
    s3 = (s13 + s17); /* 0x30f26: vadd.f32 s3, s13, s17 */
    *(float *)(r0 + (4)) = s0; /* 0x30f2a: vstr s0, [r0, #4] */
    s4 = (s16 + s18); /* 0x30f2e: vadd.f32 s4, s16, s18 */
    *(float *)(r0 + (8)) = s1; /* 0x30f32: vstr s1, [r0, #8] */
    s5 = (s19 - s20); /* 0x30f36: vsub.f32 s5, s19, s20 */
    *(float *)(r0 + (12)) = s2; /* 0x30f3a: vstr s2, [r0, #12] */
    r1 = r0 + (0x14); /* 0x30f3e: add.w r1, r0, #0x14 */
    s6 = (s22 - s21); /* 0x30f42: vsub.f32 s6, s22, s21 */
    *(float *)(r0 + (16)) = s3; /* 0x30f46: vstr s3, [r0, #16] */
    s7 = (s25 + s24); /* 0x30f4a: vadd.f32 s7, s25, s24 */
    *(float *)(r1 + (0)) = s4; /* 0x30f4e: vstr s4, [r1] */
    s8 = (s28 - s26); /* 0x30f52: vsub.f32 s8, s28, s26 */
    *(float *)(r1 + (4)) = s5; /* 0x30f56: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s6; /* 0x30f5a: vstr s6, [r1, #8] */
    *(float *)(r1 + (12)) = s7; /* 0x30f5e: vstr s7, [r1, #12] */
    *(float *)(r1 + (16)) = s8; /* 0x30f62: vstr s8, [r1, #16] */
    goto L310c0; /* 0x30f66: b 0x310c0 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x10c0> */
L310c0:
    return; /* 0x310c6: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    uintptr_t r0 = (uintptr_t)knob, r1 = 0, r2 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r2 = *(uint16_t *)(r0 + (0)); /* 0x304da: ldrh r2, [r0] */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x304dc: ldr r1, [pc, #0x144] */
    s0 = from_bits(r2); /* 0x304de: vmov s0, r2 */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x304e2: ldr r4, [pc, #0x144] */
    s1 = *(float *)(r1 + (0)); /* 0x304e4: vldr s1, [r1] */
    s0 = (float)to_bits(s0); /* 0x304e8: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x304ec: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (12)) = s0; /* 0x304f0: vstr s0, [r4, #12] */
    r2 = *(uint16_t *)(r0 + (2)); /* 0x304f4: ldrh r2, [r0, #0x2] */
    s0 = from_bits(r2); /* 0x304f6: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x304fa: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x304fe: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (20)) = s0; /* 0x30502: vstr s0, [r4, #20] */
    r0 = *(uint16_t *)(r0 + (4)); /* 0x30506: ldrh r0, [r0, #0x4] */
    s0 = 0x0.0p+0f; /* 0x30508: vldr s0, [pc, #288] */
    s2 = s1; /* 0x3050c: vmov.f32 s2, s1 */
    s1 = from_bits(r0); /* 0x30510: vmov s1, r0 */
    r0 = (uintptr_t)((uint8_t *)state + 32); /* 0x30514: ldr r0, [pc, #0x118] */
    r1 = 0x0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x30516: movs r1, #0x0 */
    s1 = (float)to_bits(s1); /* 0x30518: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s2); /* 0x3051c: vmul.f32 s1, s1, s2 */
    *(float *)(r4 + (28)) = s1; /* 0x30520: vstr s1, [r4, #28] */
    *(float *)(r4 + (0)) = s0; /* 0x30524: vstr s0, [r4] */
    *(float *)(r4 + (4)) = s0; /* 0x30528: vstr s0, [r4, #4] */
    *(ScalarWord *)(r0 + (24)) = r1; /* 0x3052c: str r1, [r0, #0x18] */
    *(ScalarWord *)(r0 + (28)) = r1; /* 0x3052e: str r1, [r0, #0x1c] */
    *(ScalarWord *)(r0 + (32)) = r1; /* 0x30530: str r1, [r0, #0x20] */
    *(ScalarWord *)(r0 + (36)) = r1; /* 0x30532: str r1, [r0, #0x24] */
    *(ScalarWord *)(r0 + (40)) = r1; /* 0x30534: str r1, [r0, #0x28] */
    *(ScalarWord *)(r0 + (44)) = r1; /* 0x30536: str r1, [r0, #0x2c] */
    *(ScalarWord *)(r0 + (88)) = r1; /* 0x30538: str r1, [r0, #0x58] */
    *(ScalarWord *)(r0 + (92)) = r1; /* 0x3053a: str r1, [r0, #0x5c] */
    *(ScalarWord *)(r0 + (96)) = r1; /* 0x3053c: str r1, [r0, #0x60] */
    *(ScalarWord *)(r0 + (100)) = r1; /* 0x3053e: str r1, [r0, #0x64] */
    *(ScalarWord *)(r0 + (104)) = r1; /* 0x30540: str r1, [r0, #0x68] */
    *(ScalarWord *)(r0 + (108)) = r1; /* 0x30542: str r1, [r0, #0x6c] */
    *(ScalarWord *)(r0 + (112)) = r1; /* 0x30544: str r1, [r0, #0x70] */
    *(ScalarWord *)(r0 + (116)) = r1; /* 0x30546: str r1, [r0, #0x74] */
    *(ScalarWord *)(r0 + (120)) = r1; /* 0x30548: str r1, [r0, #0x78] */
    *(ScalarWord *)(r0 + (124)) = r1; /* 0x3054a: str r1, [r0, #0x7c] */
    *(ScalarWord *)(r0 + (152)) = r1; /* 0x3054c: str.w r1, [r0, #0x98] */
    *(ScalarWord *)(r0 + (156)) = r1; /* 0x30550: str.w r1, [r0, #0x9c] */
    *(ScalarWord *)(r0 + (160)) = r1; /* 0x30554: str.w r1, [r0, #0xa0] */
    *(ScalarWord *)(r0 + (164)) = r1; /* 0x30558: str.w r1, [r0, #0xa4] */
    *(ScalarWord *)(r0 + (168)) = r1; /* 0x3055c: str.w r1, [r0, #0xa8] */
    *(ScalarWord *)(r0 + (172)) = r1; /* 0x30560: str.w r1, [r0, #0xac] */
    r1 = 0xa0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x30564: movs r1, #0xa0 */
    flags_add(r0, 0xb0, &n, &z, &c, &v); r0 = r0 + (0xb0); /* 0x30566: adds r0, #0xb0 */
    memset((void *)r0, 0, r1); /* 0x30568: bl 0x3012c <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x12c> */
    r0 = (uintptr_t)((uint8_t *)state + 32); /* 0x3056c: ldr r0, [pc, #0xc0] */
    s0 = 0x1.eaf8980000000p+3f; /* 0x3056e: vldr s0, [pc, #196] */
    s1 = 0x1.cca3180000000p+3f; /* 0x30572: vldr s1, [pc, #196] */
    s2 = 0x1.f4da120000000p+0f; /* 0x30576: vldr s2, [pc, #196] */
    *(float *)(r0 + (0)) = s0; /* 0x3057a: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x3057e: vstr s1, [r0, #4] */
    r1 = r0 + (0xc); /* 0x30582: add.w r1, r0, #0xc */
    s3 = 1.000000e+00f; /* 0x30586: vmov.f32 s3, #1.000000e+00 */
    s4 = 0x1.9846fa0000000p-1f; /* 0x3058a: vldr s4, [pc, #180] */
    *(float *)(r0 + (8)) = s2; /* 0x3058e: vstr s2, [r0, #8] */
    s5 = 0x1.d358020000000p-6f; /* 0x30592: vldr s5, [pc, #176] */
    *(float *)(r1 + (0)) = s3; /* 0x30596: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s4; /* 0x3059a: vstr s4, [r1, #4] */
    *(float *)(r1 + (8)) = s5; /* 0x3059e: vstr s5, [r1, #8] */
    update_tone(); /* 0x305a2: bl 0x30b68 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0xb68> */
    s1 = *(float *)(r4 + (12)); /* 0x305a6: vldr s1, [r4, #12] */
    s5 = 0x1.0094a20000000p+0f; /* 0x305aa: vldr s5, [pc, #156] */
    s6 = 0x1.fed6c80000000p-1f; /* 0x305ae: vldr s6, [pc, #156] */
    s0 = (s1 * s1); /* 0x305b2: vmul.f32 s0, s1, s1 */
    s2 = -2.000000e+00f; /* 0x305b6: vmov.f32 s2, #-2.000000e+00 */
    s11 = 0x1.ffb5b20000000p-1f; /* 0x305ba: vldr s11, [pc, #148] */
    s3 = 2.000000e+00f; /* 0x305be: vmov.f32 s3, #2.000000e+00 */
    s4 = s0; /* 0x305c2: vmov.f32 s4, s0 */
    s2 = (s0 * s2); /* 0x305c6: vmul.f32 s2, s0, s2 */
    s4 = s4 - (s1 * s5); /* 0x305ca: vmls.f32 s4, s1, s5 */
    s5 = s0; /* 0x305ce: vmov.f32 s5, s0 */
    s10 = 0x1.0025280000000p+0f; /* 0x305d2: vldr s10, [pc, #128] */
    s5 = s5 - (s1 * s6); /* 0x305d6: vmls.f32 s5, s1, s6 */
    s6 = s0; /* 0x305da: vmov.f32 s6, s0 */
    s2 = s2 + (s1 * s3); /* 0x305de: vmla.f32 s2, s1, s3 */
    s6 = s6 - (s1 * s11); /* 0x305e2: vmls.f32 s6, s1, s11 */
    s0 = s0 - (s1 * s10); /* 0x305e6: vmls.f32 s0, s1, s10 */
    r0 = (uintptr_t)((uint8_t *)state + 160); /* 0x305ea: ldr r0, [pc, #0x78] */
    s8 = 0x1.73b0140000000p-9f; /* 0x305ec: vldr s8, [pc, #104] */
    s7 = 0x1.5911000000000p-19f; /* 0x305f0: vldr s7, [pc, #104] */
    s9 = 0x1.7359d00000000p-9f; /* 0x305f4: vldr s9, [pc, #104] */
    s1 = (s6 - s8); /* 0x305f8: vsub.f32 s1, s6, s8 */
    *(float *)(r0 + (0)) = s4; /* 0x305fc: vstr s4, [r0] */
    s3 = (s2 - s7); /* 0x30600: vsub.f32 s3, s2, s7 */
    *(float *)(r0 + (4)) = s2; /* 0x30604: vstr s2, [r0, #4] */
    r1 = r0 + (0xc); /* 0x30608: add.w r1, r0, #0xc */
    s0 = (s0 + s9); /* 0x3060c: vadd.f32 s0, s0, s9 */
    *(float *)(r0 + (8)) = s5; /* 0x30610: vstr s5, [r0, #8] */
    *(float *)(r1 + (0)) = s1; /* 0x30614: vstr s1, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x30618: vstr s3, [r1, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x3061c: vstr s0, [r1, #8] */
    return; /* 0x30620: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    uintptr_t lr = 0, r0 = (uintptr_t)data, r1 = count, r10 = 0, r11 = 0, r12 = 0, r2 = (uintptr_t)knob, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    _Alignas(8) float scratch[9];
    sp = (uintptr_t)scratch;
    flags_sub(r1, 0x0, &n, &z, &c, &v); r9 = r1 - (0x0); /* 0x3066c: subs.w r9, r1, #0x0 */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30670: ldr r1, [pc, #0x3fc] */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x30678: ldrh r0, [r2] */
    s27 = 0x0.0p+0f; /* 0x3067a: vldr s27, [pc, #1016] */
    s0 = from_bits(r0); /* 0x3067e: vmov s0, r0 */
    s1 = *(float *)(r1 + (0)); /* 0x30682: vldr s1, [r1] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x30686: ldr r0, [pc, #0x3f0] */
    r7 = 0x0; /* 0x30688: mov.w r7, #0x0 */
    s0 = (float)to_bits(s0); /* 0x3068c: vcvt.f32.u32 s0, s0 */
    r10 = (uintptr_t)on; /* 0x30690: ldr.w r10, [sp, #0x98] */
    s0 = (s0 * s1); /* 0x30694: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (8)) = s0; /* 0x30698: vstr s0, [r0, #8] */
    r3 = *(uint16_t *)(r2 + (2)); /* 0x3069c: ldrh r3, [r2, #0x2] */
    s0 = from_bits(r3); /* 0x3069e: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x306a2: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x306a6: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (16)) = s0; /* 0x306aa: vstr s0, [r0, #16] */
    r2 = *(uint16_t *)(r2 + (4)); /* 0x306ae: ldrh r2, [r2, #0x4] */
    s0 = from_bits(r2); /* 0x306b0: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x306b4: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x306b8: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (24)) = s0; /* 0x306bc: vstr s0, [r0, #24] */
    if (z || n != v) { return; } /* 0x306ca: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s26 = 0x1.a36e2e0000000p-14f; /* 0x306ce: vldr s26, [pc, #940] */
    s29 = 0x1.0094a20000000p+0f; /* 0x306d2: vldr s29, [pc, #940] */
    s28 = -2.000000e+00f; /* 0x306d6: vmov.f32 s28, #-2.000000e+00 */
    s30 = 0x1.fed6c80000000p-1f; /* 0x306da: vldr s30, [pc, #936] */
    s31 = 0x1.ffb5b20000000p-1f; /* 0x306de: vldr s31, [pc, #936] */
    s19 = 2.000000e+00f; /* 0x306e2: vmov.f32 s19, #2.000000e+00 */
L306e6:
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x306e6: ldr r4, [pc, #0x390] */
    s0 = *(float *)(r4 + (12)); /* 0x306e8: vldr s0, [r4, #12] */
    s2 = *(float *)(r4 + (8)); /* 0x306ec: vldr s2, [r4, #8] */
    fn = s0 < s2; fz = s0 == s2; fv = (s0 != s0) || (s2 != s2); fc = s0 >= s2 || fv; /* 0x306f0: vcmp.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x306f4: vmrs APSR_nzcv, fpscr */
    if (z) { goto L30722; } /* 0x306f8: beq 0x30722 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x722> */
    fn = s2 < s0; fz = s2 == s0; fv = (s2 != s2) || (s0 != s0); fc = s2 >= s0 || fv; /* 0x306fa: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x306fe: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30714; } /* 0x30702: ble 0x30714 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x714> */
    s1 = (s0 + s26); /* 0x30704: vadd.f32 s1, s0, s26 */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x30708: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3070c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30726; } /* 0x30710: ble 0x30726 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x726> */
    goto L30722; /* 0x30712: b 0x30722 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x722> */
L30714:
    s1 = (s0 - s26); /* 0x30714: vsub.f32 s1, s0, s26 */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x30718: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3071c: vmrs APSR_nzcv, fpscr */
    if (c) { goto L30726; } /* 0x30720: bhs 0x30726 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x726> */
L30722:
    s1 = s2; /* 0x30722: vmov.f32 s1, s2 */
L30726:
    *(float *)(r4 + (12)) = s1; /* 0x30726: vstr s1, [r4, #12] */
    s0 = *(float *)(r4 + (20)); /* 0x3072a: vldr s0, [r4, #20] */
    s3 = *(float *)(r4 + (16)); /* 0x3072e: vldr s3, [r4, #16] */
    fn = s0 < s3; fz = s0 == s3; fv = (s0 != s0) || (s3 != s3); fc = s0 >= s3 || fv; /* 0x30732: vcmp.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30736: vmrs APSR_nzcv, fpscr */
    if (z) { goto L30764; } /* 0x3073a: beq 0x30764 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x764> */
    fn = s3 < s0; fz = s3 == s0; fv = (s3 != s3) || (s0 != s0); fc = s3 >= s0 || fv; /* 0x3073c: vcmpe.f32 s3, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30740: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30756; } /* 0x30744: ble 0x30756 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x756> */
    s0 = (s0 + s26); /* 0x30746: vadd.f32 s0, s0, s26 */
    fn = s0 < s3; fz = s0 == s3; fv = (s0 != s0) || (s3 != s3); fc = s0 >= s3 || fv; /* 0x3074a: vcmpe.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3074e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30768; } /* 0x30752: ble 0x30768 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x768> */
    goto L30764; /* 0x30754: b 0x30764 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x764> */
L30756:
    s0 = (s0 - s26); /* 0x30756: vsub.f32 s0, s0, s26 */
    fn = s0 < s3; fz = s0 == s3; fv = (s0 != s0) || (s3 != s3); fc = s0 >= s3 || fv; /* 0x3075a: vcmpe.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3075e: vmrs APSR_nzcv, fpscr */
    if (c) { goto L30768; } /* 0x30762: bhs 0x30768 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x768> */
L30764:
    s0 = s3; /* 0x30764: vmov.f32 s0, s3 */
L30768:
    *(float *)(r4 + (20)) = s0; /* 0x30768: vstr s0, [r4, #20] */
    s1 = *(float *)(r4 + (28)); /* 0x3076c: vldr s1, [r4, #28] */
    s2 = *(float *)(r4 + (24)); /* 0x30770: vldr s2, [r4, #24] */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x30774: vcmp.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30778: vmrs APSR_nzcv, fpscr */
    if (z) { goto L307a6; } /* 0x3077c: beq 0x307a6 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x7a6> */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x3077e: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30782: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30798; } /* 0x30786: ble 0x30798 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x798> */
    s1 = (s1 + s26); /* 0x30788: vadd.f32 s1, s1, s26 */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x3078c: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30790: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L307aa; } /* 0x30794: ble 0x307aa <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x7aa> */
    goto L307a6; /* 0x30796: b 0x307a6 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x7a6> */
L30798:
    s1 = (s1 - s26); /* 0x30798: vsub.f32 s1, s1, s26 */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x3079c: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x307a0: vmrs APSR_nzcv, fpscr */
    if (c) { goto L307aa; } /* 0x307a4: bhs 0x307aa <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x7aa> */
L307a6:
    s1 = s2; /* 0x307a6: vmov.f32 s1, s2 */
L307aa:
    *(float *)(r4 + (28)) = s1; /* 0x307aa: vstr s1, [r4, #28] */
    r0 = *(uint8_t *)(r10 + (0)); /* 0x307ae: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x307b2: cmp r0, #0x0 */
    if (z) { goto L30b46; } /* 0x307b4: beq.w 0x30b46 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0xb46> */
    r0 = (uintptr_t)data; /* 0x307b8: ldr r0, [sp, #0x64] */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x307ba: vcmp.f32 s1, s2 */
    r8 = r0 + ((r7 << 2)); /* 0x307be: add.w r8, r0, r7, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x307c2: vmrs APSR_nzcv, fpscr */
    s18 = *(float *)(r8 + (0)); /* 0x307c6: vldr s18, [r8] */
    if (z) { fn = s0 < s3; fz = s0 == s3; fv = (s0 != s0) || (s3 != s3); fc = s0 >= s3 || fv; } /* 0x307cc: vcmpeq.f32 s0, s3 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x307d0: vmrseq APSR_nzcv, fpscr */
    if (!z) { update_tone(); } /* 0x307d4: blne 0x30b68 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0xb68> */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x307d8: ldr r0, [pc, #0x29c] */
    s0 = *(float *)(r0 + (12)); /* 0x307da: vldr s0, [r0, #12] */
    s1 = *(float *)(r0 + (8)); /* 0x307de: vldr s1, [r0, #8] */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x307e2: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x307e6: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3084e; } /* 0x307ea: beq 0x3084e <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x84e> */
    s7 = 0x1.0025280000000p+0f; /* 0x307ec: vldr s7, [pc, #668] */
    s4 = 0x1.73b0140000000p-9f; /* 0x307f0: vldr s4, [pc, #668] */
    s3 = 0x1.5911000000000p-19f; /* 0x307f4: vldr s3, [pc, #668] */
    s5 = 0x1.7359d00000000p-9f; /* 0x307f8: vldr s5, [pc, #668] */
    s1 = (s0 * s0); /* 0x307fc: vmul.f32 s1, s0, s0 */
    r0 = (uintptr_t)((uint8_t *)state + 160); /* 0x30800: ldr r0, [pc, #0x298] */
    r1 = r0 + (0xc); /* 0x30802: add.w r1, r0, #0xc */
    s8 = s1; /* 0x30806: vmov.f32 s8, s1 */
    s2 = (s1 * s28); /* 0x3080a: vmul.f32 s2, s1, s28 */
    s6 = s1; /* 0x3080e: vmov.f32 s6, s1 */
    s8 = s8 - (s0 * s7); /* 0x30812: vmls.f32 s8, s0, s7 */
    s7 = s1; /* 0x30816: vmov.f32 s7, s1 */
    s6 = s6 - (s0 * s31); /* 0x3081a: vmls.f32 s6, s0, s31 */
    s7 = s7 - (s0 * s29); /* 0x3081e: vmls.f32 s7, s0, s29 */
    s2 = s2 + (s0 * s19); /* 0x30822: vmla.f32 s2, s0, s19 */
    s1 = s1 - (s0 * s30); /* 0x30826: vmls.f32 s1, s0, s30 */
    s0 = (s6 - s4); /* 0x3082a: vsub.f32 s0, s6, s4 */
    *(float *)(r0 + (0)) = s7; /* 0x3082e: vstr s7, [r0] */
    s3 = (s2 - s3); /* 0x30832: vsub.f32 s3, s2, s3 */
    *(float *)(r0 + (4)) = s2; /* 0x30836: vstr s2, [r0, #4] */
    s4 = (s8 + s5); /* 0x3083a: vadd.f32 s4, s8, s5 */
    *(float *)(r0 + (8)) = s1; /* 0x3083e: vstr s1, [r0, #8] */
    *(float *)(r1 + (0)) = s0; /* 0x30842: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x30846: vstr s3, [r1, #4] */
    *(float *)(r1 + (8)) = s4; /* 0x3084a: vstr s4, [r1, #8] */
L3084e:
    r0 = (uintptr_t)((uint8_t *)state + 56); /* 0x3084e: ldr r0, [pc, #0x250] */
    lr = r0 - (0x18); /* 0x30850: sub.w lr, r0, #0x18 */
    *(float *)(r0 + (0)) = s18; /* 0x30854: vstr s18, [r0] */
    r4 = r0 + (0xc); /* 0x30858: add.w r4, r0, #0xc */
    r11 = r0 - (0xc); /* 0x3085c: sub.w r11, r0, #0xc */
    flags_add(r0, 0x40, &n, &z, &c, &v); r0 = r0 + (0x40); /* 0x30860: adds r0, #0x40 */
    r12 = r0 - (0x28); /* 0x30862: sub.w r12, r0, #0x28 */
    r1 = r0 + (0x14); /* 0x30866: add.w r1, r0, #0x14 */
    r5 = r0 - (0x14); /* 0x3086a: sub.w r5, r0, #0x14 */
    r2 = r0 + (0x40); /* 0x3086e: add.w r2, r0, #0x40 */
    r3 = r0 + (0x4c); /* 0x30872: add.w r3, r0, #0x4c */
    s16 = 0x1.4000000000000p+5f; /* 0x30876: vldr s16, [pc, #556] */
    s17 = -0x1.4000000000000p+5f; /* 0x3087a: vldr s17, [pc, #556] */
    s0 = *(float *)(lr + (0)); /* 0x3087e: vldr s0, [lr] */
    s8 = *(float *)(lr + (4)); /* 0x30882: vldr s8, [lr, #4] */
    s9 = *(float *)(lr + (8)); /* 0x30886: vldr s9, [lr, #8] */
    lr = r0 - (0x40); /* 0x3088a: sub.w lr, r0, #0x40 */
    s0 = (s18 * s0); /* 0x3088e: vmul.f32 s0, s18, s0 */
    s3 = *(float *)(lr + (4)); /* 0x30892: vldr s3, [lr, #4] */
    s7 = *(float *)(lr + (8)); /* 0x30896: vldr s7, [lr, #8] */
    s6 = *(float *)(r11 + (4)); /* 0x3089a: vldr s6, [r11, #4] */
    s0 = s0 + (s3 * s8); /* 0x3089e: vmla.f32 s0, s3, s8 */
    s2 = *(float *)(r4 + (4)); /* 0x308a2: vldr s2, [r4, #4] */
    s1 = *(float *)(r4 + (8)); /* 0x308a6: vldr s1, [r4, #8] */
    s5 = *(float *)(r11 + (8)); /* 0x308aa: vldr s5, [r11, #8] */
    s4 = *(float *)(r11 + (0)); /* 0x308ae: vldr s4, [r11] */
    r6 = 0x4; z = r6 == 0; n = (int32_t)r6 < 0; /* 0x308b2: movs r6, #0x4 */
    s0 = s0 + (s7 * s9); /* 0x308b4: vmla.f32 s0, s7, s9 */
    s20 = 1.000000e+00f; /* 0x308b8: vmov.f32 s20, #1.000000e+00 */
    s23 = 5.000000e-01f; /* 0x308bc: vmov.f32 s23, #5.000000e-01 */
    s8 = 3.000000e+00f; /* 0x308c0: vmov.f32 s8, #3.000000e+00 */
    r11 = r0 + (0x34); /* 0x308c4: add.w r11, r0, #0x34 */
    s0 = s0 - (s2 * s6); /* 0x308c8: vmls.f32 s0, s2, s6 */
    s0 = s0 - (s1 * s5); /* 0x308cc: vmls.f32 s0, s1, s5 */
    s1 = (s0 / s4); /* 0x308d0: vdiv.f32 s1, s0, s4 */
    *(float *)(r4 + (0)) = s1; /* 0x308d4: vstr s1, [r4] */
    *(float *)(lr + (8)) = s3; /* 0x308d8: vstr s3, [lr, #8] */
    *(float *)(lr + (4)) = s18; /* 0x308dc: vstr s18, [lr, #4] */
    *(float *)(r4 + (8)) = s2; /* 0x308e0: vstr s2, [r4, #8] */
    lr = (uintptr_t)((uint8_t *)state + 0); /* 0x308e4: ldr.w lr, [pc, #0x190] */
    *(float *)(r4 + (4)) = s1; /* 0x308e8: vstr s1, [r4, #4] */
    *(float *)(r0 + (0)) = s1; /* 0x308ec: vstr s1, [r0] */
    s18 = 0x1.99999a0000000p-3f; /* 0x308f0: vldr s18, [pc, #440] */
    s0 = *(float *)(r12 + (0)); /* 0x308f4: vldr s0, [r12] */
    s25 = *(float *)(r12 + (4)); /* 0x308f8: vldr s25, [r12, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x308fc: vldr s4, [r0, #4] */
    s0 = (s1 * s0); /* 0x30900: vmul.f32 s0, s1, s0 */
    s24 = *(float *)(r12 + (8)); /* 0x30904: vldr s24, [r12, #8] */
    s6 = *(float *)(r0 + (8)); /* 0x30908: vldr s6, [r0, #8] */
    s9 = *(float *)(r12 + (12)); /* 0x3090c: vldr s9, [r12, #12] */
    s0 = s0 + (s4 * s25); /* 0x30910: vmla.f32 s0, s4, s25 */
    s2 = *(float *)(r0 + (12)); /* 0x30914: vldr s2, [r0, #12] */
    s11 = *(float *)(r12 + (16)); /* 0x30918: vldr s11, [r12, #16] */
    s10 = *(float *)(r0 + (16)); /* 0x3091c: vldr s10, [r0, #16] */
    s12 = *(float *)(r5 + (4)); /* 0x30920: vldr s12, [r5, #4] */
    s5 = *(float *)(r1 + (4)); /* 0x30924: vldr s5, [r1, #4] */
    s0 = s0 + (s6 * s24); /* 0x30928: vmla.f32 s0, s6, s24 */
    s13 = *(float *)(r5 + (8)); /* 0x3092c: vldr s13, [r5, #8] */
    s3 = *(float *)(r1 + (8)); /* 0x30930: vldr s3, [r1, #8] */
    s14 = *(float *)(r5 + (12)); /* 0x30934: vldr s14, [r5, #12] */
    s7 = *(float *)(r1 + (12)); /* 0x30938: vldr s7, [r1, #12] */
    s15 = *(float *)(r1 + (16)); /* 0x3093c: vldr s15, [r1, #16] */
    s0 = s0 + (s2 * s9); /* 0x30940: vmla.f32 s0, s2, s9 */
    s21 = *(float *)(r5 + (16)); /* 0x30944: vldr s21, [r5, #16] */
    s22 = *(float *)(r5 + (0)); /* 0x30948: vldr s22, [r5] */
    r5 = sp + (0x10); /* 0x3094c: add r5, sp, #0x10 */
    r4 = sp; /* 0x3094e: mov r4, sp */
    s0 = s0 + (s10 * s11); /* 0x30950: vmla.f32 s0, s10, s11 */
    s0 = s0 - (s5 * s12); /* 0x30954: vmls.f32 s0, s5, s12 */
    s0 = s0 - (s3 * s13); /* 0x30958: vmls.f32 s0, s3, s13 */
    s0 = s0 - (s7 * s14); /* 0x3095c: vmls.f32 s0, s7, s14 */
    s0 = s0 - (s15 * s21); /* 0x30960: vmls.f32 s0, s15, s21 */
    s9 = (s0 / s22); /* 0x30964: vdiv.f32 s9, s0, s22 */
    *(float *)(r1 + (0)) = s9; /* 0x30968: vstr s9, [r1] */
    *(float *)(r0 + (16)) = s2; /* 0x3096c: vstr s2, [r0, #16] */
    *(float *)(r0 + (12)) = s6; /* 0x30970: vstr s6, [r0, #12] */
    *(float *)(r0 + (8)) = s4; /* 0x30974: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x30978: vstr s1, [r0, #4] */
    *(float *)(r1 + (16)) = s7; /* 0x3097c: vstr s7, [r1, #16] */
    *(float *)(r1 + (12)) = s3; /* 0x30980: vstr s3, [r1, #12] */
    *(float *)(r1 + (8)) = s5; /* 0x30984: vstr s5, [r1, #8] */
    flags_add(r0, 0x28, &n, &z, &c, &v); r0 = r0 + (0x28); /* 0x30988: adds r0, #0x28 */
    *(float *)(r1 + (4)) = s9; /* 0x3098a: vstr s9, [r1, #4] */
    *(float *)(r2 + (0)) = s9; /* 0x3098e: vstr s9, [r2] */
    s0 = *(float *)(r0 + (0)); /* 0x30992: vldr s0, [r0] */
    s11 = *(float *)(r0 + (4)); /* 0x30996: vldr s11, [r0, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x3099a: vldr s3, [r2, #4] */
    s0 = (s9 * s0); /* 0x3099e: vmul.f32 s0, s9, s0 */
    s10 = *(float *)(r0 + (8)); /* 0x309a2: vldr s10, [r0, #8] */
    s7 = *(float *)(r2 + (8)); /* 0x309a6: vldr s7, [r2, #8] */
    s6 = *(float *)(r11 + (4)); /* 0x309aa: vldr s6, [r11, #4] */
    s0 = s0 + (s3 * s11); /* 0x309ae: vmla.f32 s0, s3, s11 */
    s2 = *(float *)(r3 + (4)); /* 0x309b2: vldr s2, [r3, #4] */
    s1 = *(float *)(r3 + (8)); /* 0x309b6: vldr s1, [r3, #8] */
    s5 = *(float *)(r11 + (8)); /* 0x309ba: vldr s5, [r11, #8] */
    s4 = *(float *)(r11 + (0)); /* 0x309be: vldr s4, [r11] */
    s0 = s0 + (s7 * s10); /* 0x309c2: vmla.f32 s0, s7, s10 */
    s0 = s0 - (s2 * s6); /* 0x309c6: vmls.f32 s0, s2, s6 */
    s0 = s0 - (s1 * s5); /* 0x309ca: vmls.f32 s0, s1, s5 */
    s1 = (s0 / s4); /* 0x309ce: vdiv.f32 s1, s0, s4 */
    *(float *)(r3 + (0)) = s1; /* 0x309d2: vstr s1, [r3] */
    *(float *)(r2 + (8)) = s3; /* 0x309d6: vstr s3, [r2, #8] */
    s0 = (s1 * s23); /* 0x309da: vmul.f32 s0, s1, s23 */
    *(float *)(r2 + (4)) = s9; /* 0x309de: vstr s9, [r2, #4] */
    *(float *)(r3 + (8)) = s2; /* 0x309e2: vstr s2, [r3, #8] */
    *(float *)(r3 + (4)) = s1; /* 0x309e6: vstr s1, [r3, #4] */
    *(float *)(lr + (0)) = s0; /* 0x309ea: vstr s0, [lr] */
    s1 = *(float *)(lr + (4)); /* 0x309ee: vldr s1, [lr, #4] */
    *(float *)(sp + (0)) = s1; /* 0x309f2: vstr s1, [sp] */
    s2 = (s0 - s1); /* 0x309f6: vsub.f32 s2, s0, s1 */
    s3 = s1; /* 0x309fa: vmov.f32 s3, s1 */
    s0 = (s2 / s8); /* 0x309fe: vdiv.f32 s0, s2, s8 */
    s2 = s1; /* 0x30a02: vmov.f32 s2, s1 */
    s3 = s3 + (s0 * s19); /* 0x30a06: vmla.f32 s3, s0, s19 */
    s2 = s2 + (s0 * s8); /* 0x30a0a: vmla.f32 s2, s0, s8 */
    s0 = (s1 + s0); /* 0x30a0e: vadd.f32 s0, s1, s0 */
    *(float *)(sp + (4)) = s0; /* 0x30a12: vstr s0, [sp, #4] */
    *(float *)(sp + (8)) = s3; /* 0x30a16: vstr s3, [sp, #8] */
    *(float *)(sp + (12)) = s2; /* 0x30a1a: vstr s2, [sp, #12] */
L30a20:
    s0 = *(float *)(r4 + (0)); /* 0x30a20: vldr s0, [r4] */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x30a24: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30a28: vmrs APSR_nzcv, fpscr */
    if (!c) { s1 = -s0; } /* 0x30a2e: vneglo.f32 s1, s0 */
    if (c) { s1 = s0; } /* 0x30a32: vmovhs.f32 s1, s0 */
    fn = s0 < s16; fz = s0 == s16; fv = (s0 != s0) || (s16 != s16); fc = s0 >= s16 || fv; /* 0x30a36: vcmpe.f32 s0, s16 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30a3a: vmrs APSR_nzcv, fpscr */
    if (n == v) { s0 = s16; } /* 0x30a40: vmovge.f32 s0, s16 */
    if (n == v) { goto L30ac6; } /* 0x30a44: bge 0x30ac6 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0xac6> */
    fn = s0 < s17; fz = s0 == s17; fv = (s0 != s0) || (s17 != s17); fc = s0 >= s17 || fv; /* 0x30a46: vcmpe.f32 s0, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30a4a: vmrs APSR_nzcv, fpscr */
    if (!c || z) { s0 = s17; } /* 0x30a50: vmovls.f32 s0, s17 */
    if (!c || z) { goto L30ac6; } /* 0x30a54: bls 0x30ac6 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0xac6> */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x30a56: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30a5a: vmrs APSR_nzcv, fpscr */
    s0 = s18; /* 0x30a5e: vmov.f32 s0, s18 */
    s0 = -(s0 * s1); /* 0x30a62: vnmul.f32 s0, s0, s1 */
    if (z || n != v) { goto L30aba; } /* 0x30a66: ble 0x30aba <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0xaba> */
    s0 = stock_exp(s0); /* 0x30a68: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x2c8> */
    goto L30ab0; /* 0x30a6c: b 0x30ab0 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0xab0> */
L30ab0:
    s0 = (s20 - s0); /* 0x30ab0: vsub.f32 s0, s20, s0 */
    s0 = (s0 * s16); /* 0x30ab4: vmul.f32 s0, s0, s16 */
    goto L30ac6; /* 0x30ab8: b 0x30ac6 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0xac6> */
L30aba:
    s0 = stock_exp(s0); /* 0x30aba: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x2c8> */
    s0 = (s20 - s0); /* 0x30abe: vsub.f32 s0, s20, s0 */
    s0 = (s0 * s17); /* 0x30ac2: vmul.f32 s0, s0, s17 */
L30ac6:
    flags_add(r4, 0x4, &n, &z, &c, &v); r4 = r4 + (0x4); /* 0x30ac6: adds r4, r4, #0x4 */
    flags_sub(r6, 0x1, &n, &z, &c, &v); r6 = r6 - (0x1); /* 0x30ac8: subs r6, r6, #0x1 */
    *(float *)r5 = s0; r5 += sizeof(float); /* 0x30aca: vstmia r5!, {s0} */
    if (!z) { goto L30a20; } /* 0x30ace: bne 0x30a20 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0xa20> */
    r1 = (uintptr_t)((uint8_t *)state + 208); /* 0x30ad0: ldr r1, [pc, #0x88] */
    r2 = 0x90; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x30ad2: movs r2, #0x90 */
    s16 = s27; /* 0x30ad4: vmov.f32 s16, s27 */
    r4 = r1; /* 0x30ad8: mov r4, r1 */
    r0 = r4 + (0x10); /* 0x30ada: add.w r0, r4, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x30ade: bl 0x300b2 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0xb2> */
    s0 = *(float *)(sp + (16)); /* 0x30ae2: vldr s0, [sp, #16] */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 4); /* 0x30ae6: ldr r1, [pc, #0x78] */
    r0 = 0x27; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x30ae8: movs r0, #0x27 */
    *(float *)(r4 + (12)) = s0; /* 0x30aea: vstr s0, [r4, #12] */
    s0 = *(float *)(sp + (20)); /* 0x30aee: vldr s0, [sp, #20] */
    *(float *)(r4 + (8)) = s0; /* 0x30af2: vstr s0, [r4, #8] */
    s0 = *(float *)(sp + (24)); /* 0x30af6: vldr s0, [sp, #24] */
    *(float *)(r4 + (4)) = s0; /* 0x30afa: vstr s0, [r4, #4] */
    s0 = *(float *)(sp + (28)); /* 0x30afe: vldr s0, [sp, #28] */
    *(float *)(r4 + (0)) = s0; /* 0x30b02: vstr s0, [r4] */
L30b08:
    r2 = r1 + ((r0 << 2)); /* 0x30b08: add.w r2, r1, r0, lsl #2 */
    r3 = r4 + ((r0 << 2)); /* 0x30b0c: add.w r3, r4, r0, lsl #2 */
    s2 = *(float *)(r2 + (0)); /* 0x30b10: vldr s2, [r2] */
    s3 = *(float *)(r3 + (0)); /* 0x30b14: vldr s3, [r3] */
    s0 = *(float *)(r2 + (-4)); /* 0x30b18: vldr s0, [r2, #-4] */
    s1 = *(float *)(r3 + (-4)); /* 0x30b1c: vldr s1, [r3, #-4] */
    s16 = s16 + (s2 * s3); /* 0x30b20: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x30b24: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x30b26: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x30b2a: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L30b08; } /* 0x30b2e: bgt 0x30b08 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0xb08> */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x30b30: ldr r0, [pc, #0x30] */
    s0 = (s16 * s18); /* 0x30b32: vmul.f32 s0, s16, s18 */
    s1 = *(float *)(r0 + (0)); /* 0x30b36: vldr s1, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x30b3a: vstr s1, [r0, #4] */
    *(float *)(r8 + (0)) = s0; /* 0x30b3e: vstr s0, [r8] */
    *(float *)(r8 + (4)) = s0; /* 0x30b42: vstr s0, [r8, #4] */
L30b46:
    flags_add(r7, 0x2, &n, &z, &c, &v); r7 = r7 + (0x2); /* 0x30b46: adds r7, r7, #0x2 */
    flags_sub(r7, r9, &n, &z, &c, &v); /* 0x30b48: cmp r7, r9 */
    if (n != v) { goto L306e6; } /* 0x30b4a: blt.w 0x306e6 <_binary__workspace_AmperoMini_Effects_stock_AMP_49_AmpageFilp_bin_start+0x6e6> */
    return; /* 0x30b56: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
