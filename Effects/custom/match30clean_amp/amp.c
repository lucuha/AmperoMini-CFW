/* C transcription of AMP/54_Match30Clean.bin. SHA-256: 5d23292663e451d16b2d8348b60ed8e4944eeb7121e973400e73f4080db32b7e. */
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

static float state[327];

static const float stock_constants[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.4f8b580000000p-17f,
    0x1.4f8b580000000p-17f, 0x1.4f8b580000000p-16f, 0x1.f751040000000p-16f, 0x1.a36e2e0000000p-15f,
    0x1.f751040000000p-15f, 0x1.4f8b580000000p-14f, 0x1.cd5f9a0000000p-14f, 0x1.2599ee0000000p-13f,
    0x1.64840e0000000p-13f, 0x1.b866e40000000p-13f, 0x1.10a1380000000p-12f, 0x1.450efe0000000p-12f,
    0x1.83f91e0000000p-12f, 0x1.c2e33e0000000p-12f, 0x1.0b630a0000000p-11f, 0x1.3554760000000p-11f,
    0x1.5f45e00000000p-11f, 0x1.93b3a60000000p-11f, 0x1.c8216c0000000p-11f, 0x1.0385c60000000p-10f,
    0x1.22fad60000000p-10f, 0x1.450efe0000000p-10f, 0x1.6c61520000000p-10f, 0x1.93b3a60000000p-10f,
    0x1.c044280000000p-10f, 0x1.ecd4aa0000000p-10f, 0x1.0f51ac0000000p-9f, 0x1.2988900000000p-9f,
    0x1.465e8a0000000p-9f, 0x1.6334820000000p-9f, 0x1.82a9940000000p-9f, 0x1.a36e2e0000000p-9f,
    0x1.c6d1e20000000p-9f, 0x1.eb851e0000000p-9f, 0x1.096bba0000000p-8f, 0x1.1dbcaa0000000p-8f,
    0x1.335d240000000p-8f, 0x1.49a5660000000p-8f, 0x1.613d320000000p-8f, 0x1.797cc40000000p-8f,
    0x1.93b3a60000000p-8f, 0x1.ae92500000000p-8f, 0x1.ca18be0000000p-8f, 0x1.e7967c0000000p-8f,
    0x1.02de000000000p-7f, 0x1.12ec6c0000000p-7f, 0x1.234eba0000000p-7f, 0x1.3458ce0000000p-7f,
    0x1.465e8a0000000p-7f, 0x1.58b8280000000p-7f, 0x1.6c0d700000000p-7f, 0x1.7fb69a0000000p-7f,
    0x1.945b6c0000000p-7f, 0x1.a9a8040000000p-7f, 0x1.bf9c620000000p-7f, 0x1.d638860000000p-7f,
    0x1.edd0520000000p-7f, 0x1.0307f20000000p-6f, 0x1.0fa5900000000p-6f, 0x1.1c97100000000p-6f,
    0x1.29dc720000000p-6f, 0x1.379faa0000000p-6f, 0x1.45b6c40000000p-6f, 0x1.544bb20000000p-6f,
    0x1.635e740000000p-6f, 0x1.72c51a0000000p-6f, 0x1.82a9940000000p-6f, 0x1.930be00000000p-6f,
    0x1.a3ec020000000p-6f, 0x1.b520080000000p-6f, 0x1.c6d1e20000000p-6f, 0x1.d9018e0000000p-6f,
    0x1.ebaf100000000p-6f, 0x1.feda660000000p-6f, 0x1.0941c80000000p-5f, 0x1.1355480000000p-5f,
    0x1.1da7b00000000p-5f, 0x1.2839040000000p-5f, 0x1.3309420000000p-5f, 0x1.3e2d620000000p-5f,
    0x1.497b740000000p-5f, 0x1.551d680000000p-5f, 0x1.60fe480000000p-5f, 0x1.6d330a0000000p-5f,
    0x1.79a6b60000000p-5f, 0x1.86594a0000000p-5f, 0x1.935fc40000000p-5f, 0x1.a0ba200000000p-5f,
    0x1.ae3e6c0000000p-5f, 0x1.bc2b940000000p-5f, 0x1.ca57a80000000p-5f, 0x1.d8d79e0000000p-5f,
    0x1.e7967c0000000p-5f, 0x1.f6a9400000000p-5f, 0x1.0307f20000000p-4f, 0x1.0adaba0000000p-4f,
    0x1.12e1f00000000p-4f, 0x1.1b089a0000000p-4f, 0x1.2359360000000p-4f, 0x1.2bde400000000p-4f,
    0x1.3482be0000000p-4f, 0x1.3d512e0000000p-4f, 0x1.4649900000000p-4f, 0x1.4f76600000000p-4f,
    0x1.58c2a40000000p-4f, 0x1.6243560000000p-4f, 0x1.6be37e0000000p-4f, 0x1.75c2900000000p-4f,
    0x1.7fc1160000000p-4f, 0x1.89f40a0000000p-4f, 0x1.9450f00000000p-4f, 0x1.9ed7c60000000p-4f,
    0x1.a9930c0000000p-4f, 0x1.b482be0000000p-4f, 0x1.bf9c620000000p-4f, 0x1.cadff80000000p-4f,
    0x1.d657fc0000000p-4f, 0x1.e2046c0000000p-4f, 0x1.eddace0000000p-4f, 0x1.f9e5a00000000p-4f,
    0x1.03126e0000000p-3f, 0x1.094c440000000p-3f, 0x1.0f9b140000000p-3f, 0x1.1604180000000p-3f,
    0x1.1c87540000000p-3f, 0x1.232a060000000p-3f, 0x1.29e1b00000000p-3f, 0x1.30b3920000000p-3f,
    0x1.379faa0000000p-3f, 0x1.3ea5f80000000p-3f, 0x1.45c67e0000000p-3f, 0x1.4d06780000000p-3f,
    0x1.545b6c0000000p-3f, 0x1.5bcfd40000000p-3f, 0x1.6363b20000000p-3f, 0x1.6b0c880000000p-3f,
    0x1.72d4d40000000p-3f, 0x1.7ab7560000000p-3f, 0x1.82b94e0000000p-3f, 0x1.8ad57c0000000p-3f,
    0x1.9311200000000p-3f, 0x1.9b66fa0000000p-3f, 0x1.a3d70a0000000p-3f, 0x1.ac6bce0000000p-3f,
    0x1.b51aca0000000p-3f, 0x1.bde93a0000000p-3f, 0x1.c6d1e20000000p-3f, 0x1.cfd9fe0000000p-3f,
    0x1.d9018e0000000p-3f, 0x1.e248940000000p-3f, 0x1.ebaf100000000p-3f, 0x1.f52fc20000000p-3f,
    0x1.fed5280000000p-3f, 0x1.044d020000000p-2f, 0x1.093c8a0000000p-2f, 0x1.0e3e6c0000000p-2f,
    0x1.13500a0000000p-2f, 0x1.1871600000000p-2f, 0x1.1da2720000000p-2f, 0x1.22e33e0000000p-2f,
    0x1.2836660000000p-2f, 0x1.2d99460000000p-2f, 0x1.330be00000000p-2f, 0x1.3890d60000000p-2f,
    0x1.3e25840000000p-2f, 0x1.43c9ee0000000p-2f, 0x1.4980b20000000p-2f, 0x1.4f49d00000000p-2f,
    0x1.5522a60000000p-2f, 0x1.5b0dd80000000p-2f, 0x1.6108c40000000p-2f, 0x1.67160a0000000p-2f,
    0x1.6d35a80000000p-2f, 0x1.7365020000000p-2f, 0x1.79a6b60000000p-2f, 0x1.7ffd600000000p-2f,
    0x1.8663c80000000p-2f, 0x1.8cd9e80000000p-2f, 0x1.9365020000000p-2f, 0x1.9a02760000000p-2f,
    0x1.a0b2420000000p-2f, 0x1.a774680000000p-2f, 0x1.ae48e80000000p-2f, 0x1.b52fc20000000p-2f,
    0x1.bc28f60000000p-2f, 0x1.c334820000000p-2f, 0x1.ca55080000000p-2f, 0x1.d187e80000000p-2f,
    0x1.d8cfc00000000p-2f, 0x1.e027520000000p-2f, 0x1.e793de0000000p-2f, 0x1.ef15620000000p-2f,
    0x1.f6a9400000000p-2f, 0x1.fe4f760000000p-2f, 0x1.0305540000000p-1f, 0x1.06ed680000000p-1f,
    0x1.0adea80000000p-1f, 0x1.0eda660000000p-1f, 0x1.12e0a00000000p-1f, 0x1.16f0060000000p-1f,
    0x1.1b0b3a0000000p-1f, 0x1.1f2f980000000p-1f, 0x1.235d240000000p-1f, 0x1.27967c0000000p-1f,
    0x1.2bda520000000p-1f, 0x1.3027520000000p-1f, 0x1.3480200000000p-1f, 0x1.38e3680000000p-1f,
    0x1.3d512e0000000p-1f, 0x1.41c8220000000p-1f, 0x1.464ae00000000p-1f, 0x1.4ad96a0000000p-1f,
    0x1.4f71220000000p-1f, 0x1.5414a40000000p-1f, 0x1.58c2a40000000p-1f, 0x1.5d7b200000000p-1f,
    0x1.623f680000000p-1f, 0x1.670e2c0000000p-1f, 0x1.6be8bc0000000p-1f, 0x1.70cdc80000000p-1f,
    0x1.75bea00000000p-1f, 0x1.7ab9f60000000p-1f, 0x1.7fc1160000000p-1f, 0x1.84d4020000000p-1f,
    0x1.89f16c0000000p-1f, 0x1.8f1aa00000000p-1f, 0x1.944e500000000p-1f, 0x1.998f1e0000000p-1f,
    0x1.9eda660000000p-1f, 0x1.a432ca0000000p-1f, 0x1.a995aa0000000p-1f, 0x1.af04580000000p-1f,
    0x1.b47ed00000000p-1f, 0x1.ba05140000000p-1f, 0x1.bf97240000000p-1f, 0x1.c536500000000p-1f,
    0x1.cadff80000000p-1f, 0x1.d096bc0000000p-1f, 0x1.d6594a0000000p-1f, 0x1.dc27a60000000p-1f,
    0x1.e201ce0000000p-1f, 0x1.e7e9100000000p-1f, 0x1.eddc1e0000000p-1f, 0x1.f3dc480000000p-1f,
    0x1.f9e83e0000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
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

#include "../stock_lfo.h"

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
    _Alignas(8) float scratch[3];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31eaa: ldr r0, [pc, #0x248] */
    s4 = 0x1.eaf3020000000p+2f; /* 0x31eac: vldr s4, [pc, #584] */
    s5 = 0x1.0e7ffc0000000p+3f; /* 0x31eb0: vldr s5, [pc, #584] */
    s6 = 0x1.080aaa0000000p+2f; /* 0x31eb4: vldr s6, [pc, #584] */
    s7 = 0x1.ba1b7e0000000p+2f; /* 0x31eb8: vldr s7, [pc, #584] */
    s8 = 0x1.e244f20000000p+2f; /* 0x31ebc: vldr s8, [pc, #584] */
    s9 = 0x1.ea7eea0000000p+1f; /* 0x31ec0: vldr s9, [pc, #584] */
    s10 = 0x1.8b307c0000000p-1f; /* 0x31ec4: vldr s10, [pc, #584] */
    s15 = -0x1.7036460000000p+4f; /* 0x31ec8: vldr s15, [pc, #584] */
    s20 = 0x1.7036460000000p+4f; /* 0x31ecc: vldr s20, [pc, #584] */
    s25 = -0x1.eaf3020000000p+2f; /* 0x31ed0: vldr s25, [pc, #584] */
    s16 = 0x1.642d580000000p+4f; /* 0x31ed4: vldr s16, [pc, #584] */
    s21 = 0x1.329ab40000000p+4f; /* 0x31ed8: vldr s21, [pc, #584] */
    s26 = 0x1.56b5740000000p+2f; /* 0x31edc: vldr s26, [pc, #584] */
    s11 = 0x1.dacb5a0000000p-1f; /* 0x31ee0: vldr s11, [pc, #584] */
    s17 = 0x1.61e0f40000000p+3f; /* 0x31ee4: vldr s17, [pc, #584] */
    s22 = 0x1.37cc1c0000000p+3f; /* 0x31ee8: vldr s22, [pc, #584] */
    s27 = 0x1.67c2000000000p+1f; /* 0x31eec: vldr s27, [pc, #584] */
    s12 = 0x1.315d2e0000000p-2f; /* 0x31ef0: vldr s12, [pc, #584] */
    s13 = 1.000000e+00f; /* 0x31ef4: vmov.f32 s13, #1.000000e+00 */
    s18 = 0x1.4b743e0000000p+4f; /* 0x31ef8: vldr s18, [pc, #580] */
    s23 = 0x1.4b53d80000000p+4f; /* 0x31efc: vldr s23, [pc, #580] */
    s28 = 0x1.b999f20000000p+2f; /* 0x31f00: vldr s28, [pc, #580] */
    s19 = 0x1.3cebe40000000p+4f; /* 0x31f04: vldr s19, [pc, #580] */
    s24 = 0x1.1031320000000p+4f; /* 0x31f08: vldr s24, [pc, #580] */
    s29 = 0x1.2f5a180000000p+2f; /* 0x31f0c: vldr s29, [pc, #580] */
    s1 = 0x1.30090c0000000p+1f; /* 0x31f10: vldr s1, [pc, #580] */
    s2 = 0x1.3a88420000000p-4f; /* 0x31f14: vldr s2, [pc, #580] */
    s14 = 0x1.d779060000000p-3f; /* 0x31f18: vldr s14, [pc, #580] */
    s0 = *(float *)(r0 + (20)); /* 0x31f1c: vldr s0, [r0, #20] */
    s3 = (s0 * s1); /* 0x31f20: vmul.f32 s3, s0, s1 */
    s1 = *(float *)(r0 + (28)); /* 0x31f24: vldr s1, [r0, #28] */
    s30 = s0; /* 0x31f28: vmov.f32 s30, s0 */
    s30 = s30 + (s1 * s2); /* 0x31f2c: vmla.f32 s30, s1, s2 */
    s2 = (s0 * s0); /* 0x31f30: vmul.f32 s2, s0, s0 */
    s31 = (s2 * s1); /* 0x31f34: vmul.f32 s31, s2, s1 */
    *(float *)(sp + (8)) = s31; /* 0x31f38: vstr s31, [sp, #8] */
    s31 = (s1 * s1); /* 0x31f3c: vmul.f32 s31, s1, s1 */
    *(float *)(sp + (0)) = s31; /* 0x31f40: vstr s31, [sp] */
    s31 = (s2 * s31); /* 0x31f44: vmul.f32 s31, s2, s31 */
    *(float *)(sp + (4)) = s31; /* 0x31f48: vstr s31, [sp, #4] */
    s4 = (s31 * s4); /* 0x31f4c: vmul.f32 s4, s31, s4 */
    s31 = *(float *)(sp + (8)); /* 0x31f50: vldr s31, [sp, #8] */
    s4 = s4 - (s31 * s5); /* 0x31f54: vmls.f32 s4, s31, s5 */
    s31 = *(float *)(sp + (4)); /* 0x31f58: vldr s31, [sp, #4] */
    s5 = (s31 * s15); /* 0x31f5c: vmul.f32 s5, s31, s15 */
    s31 = *(float *)(sp + (8)); /* 0x31f60: vldr s31, [sp, #8] */
    s4 = s4 - (s2 * s6); /* 0x31f64: vmls.f32 s4, s2, s6 */
    s5 = s5 + (s31 * s16); /* 0x31f68: vmla.f32 s5, s31, s16 */
    s31 = *(float *)(sp + (4)); /* 0x31f6c: vldr s31, [sp, #4] */
    s16 = (s0 * s1); /* 0x31f70: vmul.f32 s16, s0, s1 */
    s6 = (s31 * s20); /* 0x31f74: vmul.f32 s6, s31, s20 */
    s15 = (s31 * s25); /* 0x31f78: vmul.f32 s15, s31, s25 */
    s31 = *(float *)(sp + (8)); /* 0x31f7c: vldr s31, [sp, #8] */
    s5 = s5 + (s2 * s17); /* 0x31f80: vmla.f32 s5, s2, s17 */
    s6 = s6 - (s31 * s21); /* 0x31f84: vmls.f32 s6, s31, s21 */
    s15 = s15 + (s31 * s26); /* 0x31f88: vmla.f32 s15, s31, s26 */
    s31 = *(float *)(sp + (0)); /* 0x31f8c: vldr s31, [sp] */
    s17 = (s0 * s31); /* 0x31f90: vmul.f32 s17, s0, s31 */
    s4 = s4 - (s17 * s7); /* 0x31f94: vmls.f32 s4, s17, s7 */
    s5 = s5 + (s17 * s18); /* 0x31f98: vmla.f32 s5, s17, s18 */
    s7 = 0x1.d74fb60000000p-3f; /* 0x31f9c: vldr s7, [pc, #452] */
    s18 = 0x1.3a35200000000p-4f; /* 0x31fa0: vldr s18, [pc, #452] */
    s6 = s6 - (s2 * s22); /* 0x31fa4: vmls.f32 s6, s2, s22 */
    s15 = s15 + (s2 * s27); /* 0x31fa8: vmla.f32 s15, s2, s27 */
    s4 = s4 + (s16 * s8); /* 0x31fac: vmla.f32 s4, s16, s8 */
    s5 = s5 - (s16 * s19); /* 0x31fb0: vmls.f32 s5, s16, s19 */
    s7 = (s16 * s7); /* 0x31fb4: vmul.f32 s7, s16, s7 */
    s8 = (s16 * s18); /* 0x31fb8: vmul.f32 s8, s16, s18 */
    s19 = 0x1.d726220000000p-3f; /* 0x31fbc: vldr s19, [pc, #428] */
    s20 = 0x1.39e2700000000p-4f; /* 0x31fc0: vldr s20, [pc, #428] */
    s21 = 0x1.48c1400000000p+3f; /* 0x31fc4: vldr s21, [pc, #428] */
    s18 = 0x1.21c6000000000p+3f; /* 0x31fc8: vldr s18, [pc, #428] */
    s4 = s4 + (s0 * s9); /* 0x31fcc: vmla.f32 s4, s0, s9 */
    s6 = s6 - (s17 * s23); /* 0x31fd0: vmls.f32 s6, s17, s23 */
    s15 = s15 + (s17 * s28); /* 0x31fd4: vmla.f32 s15, s17, s28 */
    s9 = 0x1.4e91c80000000p+1f; /* 0x31fd8: vldr s9, [pc, #416] */
    s7 = s7 - (s1 * s14); /* 0x31fdc: vmls.f32 s7, s1, s14 */
    s3 = s3 + (s1 * s19); /* 0x31fe0: vmla.f32 s3, s1, s19 */
    s8 = s8 - (s1 * s20); /* 0x31fe4: vmls.f32 s8, s1, s20 */
    s5 = s5 - (s0 * s21); /* 0x31fe8: vmls.f32 s5, s0, s21 */
    s14 = 0x1.3a35200000000p-4f; /* 0x31fec: vldr s14, [pc, #376] */
    s25 = 0x1.d74fb60000000p-3f; /* 0x31ff0: vldr s25, [pc, #368] */
    s22 = 0x1.57ff480000000p+1f; /* 0x31ff4: vldr s22, [pc, #392] */
    s23 = 0x1.6027160000000p-1f; /* 0x31ff8: vldr s23, [pc, #392] */
    s26 = 0x1.272d340000000p+1f; /* 0x31ffc: vldr s26, [pc, #392] */
    s20 = 0x1.25f64c0000000p+1f; /* 0x32000: vldr s20, [pc, #392] */
    s21 = 0x1.8654e00000000p-1f; /* 0x32004: vldr s21, [pc, #392] */
    s17 = 0x1.ffc1b00000000p-1f; /* 0x32008: vldr s17, [pc, #392] */
    s19 = 0x1.57f4f60000000p+1f; /* 0x3200c: vldr s19, [pc, #392] */
    s4 = s4 - (s31 * s10); /* 0x32010: vmls.f32 s4, s31, s10 */
    s6 = s6 + (s16 * s24); /* 0x32014: vmla.f32 s6, s16, s24 */
    s15 = s15 - (s16 * s29); /* 0x32018: vmls.f32 s15, s16, s29 */
    s30 = s30 - (s16 * s14); /* 0x3201c: vmls.f32 s30, s16, s14 */
    s3 = s3 - (s16 * s25); /* 0x32020: vmls.f32 s3, s16, s25 */
    s7 = s7 - (s0 * s22); /* 0x32024: vmls.f32 s7, s0, s22 */
    s8 = s8 - (s0 * s23); /* 0x32028: vmls.f32 s8, s0, s23 */
    s5 = s5 + (s31 * s26); /* 0x3202c: vmla.f32 s5, s31, s26 */
    s25 = 0x1.3018a40000000p+1f; /* 0x32030: vldr s25, [pc, #360] */
    s26 = 0x1.60506a0000000p-1f; /* 0x32034: vldr s26, [pc, #360] */
    s27 = 0x1.3ad50e0000000p+1f; /* 0x32038: vldr s27, [pc, #360] */
    s22 = 0x1.120fa20000000p+1f; /* 0x3203c: vldr s22, [pc, #360] */
    s24 = 0x1.37b5400000000p-1f; /* 0x32040: vldr s24, [pc, #360] */
    s10 = 0x1.22cb5a0000000p-11f; /* 0x32044: vldr s10, [pc, #360] */
    s14 = 0x1.9d4e020000000p-12f; /* 0x32048: vldr s14, [pc, #360] */
    s16 = 0x1.9390960000000p-1f; /* 0x3204c: vldr s16, [pc, #360] */
    s23 = 0x1.5e0d1a0000000p-1f; /* 0x32050: vldr s23, [pc, #360] */
    s4 = s4 + (s1 * s11); /* 0x32054: vmla.f32 s4, s1, s11 */
    s6 = s6 + (s0 * s18); /* 0x32058: vmla.f32 s6, s0, s18 */
    s15 = s15 - (s0 * s9); /* 0x3205c: vmls.f32 s15, s0, s9 */
    s30 = s30 - (s2 * s17); /* 0x32060: vmls.f32 s30, s2, s17 */
    s7 = s7 + (s2 * s19); /* 0x32064: vmla.f32 s7, s2, s19 */
    s3 = s3 - (s2 * s25); /* 0x32068: vmls.f32 s3, s2, s25 */
    s8 = s8 + (s2 * s26); /* 0x3206c: vmla.f32 s8, s2, s26 */
    s5 = s5 - (s1 * s27); /* 0x32070: vmls.f32 s5, s1, s27 */
    s2 = 0x1.8caa180000000p-3f; /* 0x32074: vldr s2, [pc, #328] */
    s4 = (s4 + s12); /* 0x32078: vadd.f32 s4, s4, s12 */
    s6 = s6 - (s31 * s20); /* 0x3207c: vmls.f32 s6, s31, s20 */
    s15 = s15 + (s31 * s21); /* 0x32080: vmla.f32 s15, s31, s21 */
    s9 = (s30 + s10); /* 0x32084: vadd.f32 s9, s30, s10 */
    s0 = (s13 / s4); /* 0x32088: vdiv.f32 s0, s13, s4 */
    s7 = (s7 - s14); /* 0x3208c: vsub.f32 s7, s7, s14 */
    s6 = s6 + (s1 * s22); /* 0x32090: vmla.f32 s6, s1, s22 */
    s15 = s15 - (s1 * s24); /* 0x32094: vmls.f32 s15, s1, s24 */
    s3 = (s3 - s10); /* 0x32098: vsub.f32 s3, s3, s10 */
    s8 = (s8 + s14); /* 0x3209c: vadd.f32 s8, s8, s14 */
    r0 = (uintptr_t)((uint8_t *)state + 476); /* 0x320a0: ldr r0, [pc, #0x120] */
    s5 = (s5 - s16); /* 0x320a2: vsub.f32 s5, s5, s16 */
    s1 = (s6 + s23); /* 0x320a6: vadd.f32 s1, s6, s23 */
    s2 = (s15 - s2); /* 0x320aa: vsub.f32 s2, s15, s2 */
    r1 = r0 + (0x10); /* 0x320ae: add.w r1, r0, #0x10 */
    s4 = (s9 * s0); /* 0x320b2: vmul.f32 s4, s9, s0 */
    s6 = (s7 * s0); /* 0x320b6: vmul.f32 s6, s7, s0 */
    s3 = (s3 * s0); /* 0x320ba: vmul.f32 s3, s3, s0 */
    s7 = (s8 * s0); /* 0x320be: vmul.f32 s7, s8, s0 */
    *(float *)(r0 + (0)) = s4; /* 0x320c2: vstr s4, [r0] */
    s5 = (s5 * s0); /* 0x320c6: vmul.f32 s5, s5, s0 */
    *(float *)(r0 + (4)) = s6; /* 0x320ca: vstr s6, [r0, #4] */
    s1 = (s1 * s0); /* 0x320ce: vmul.f32 s1, s1, s0 */
    *(float *)(r0 + (8)) = s3; /* 0x320d2: vstr s3, [r0, #8] */
    s0 = (s2 * s0); /* 0x320d6: vmul.f32 s0, s2, s0 */
    *(float *)(r0 + (12)) = s7; /* 0x320da: vstr s7, [r0, #12] */
    *(float *)(r1 + (0)) = s5; /* 0x320de: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x320e2: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x320e6: vstr s0, [r1, #8] */
    return; /* 0x320f0: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    uintptr_t r0 = (uintptr_t)knob, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x307bc: ldr r2, [pc, #0x3fc] */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x307c2: ldrh r1, [r0] */
    s24 = *(float *)(r2 + (0)); /* 0x307c4: vldr s24, [r2] */
    s25 = 0x1.fae1480000000p-1f; /* 0x307c8: vldr s25, [pc, #1012] */
    s23 = 0x1.fae1480000000p-1f; /* 0x307cc: vldr s23, [pc, #1008] */
    s10 = 0x0.0p+0f; /* 0x307d0: vldr s10, [pc, #1008] */
    s1 = 0x0.0p+0f; /* 0x307d4: vldr s1, [pc, #1004] */
    s2 = 0x1.8bcae60000000p+1f; /* 0x307d8: vldr s2, [pc, #1004] */
    s3 = -0x1.1b40200000000p+2f; /* 0x307dc: vldr s3, [pc, #1004] */
    s11 = 0x1.55851e0000000p+0f; /* 0x307e0: vldr s11, [pc, #1004] */
    s4 = -0x1.723c8a0000000p+0f; /* 0x307e4: vldr s4, [pc, #1004] */
    s5 = 0x1.c916a80000000p-2f; /* 0x307e8: vldr s5, [pc, #1004] */
    s6 = 0x1.1b40200000000p+2f; /* 0x307ec: vldr s6, [pc, #1004] */
    s12 = 0x1.8ebec40000000p-4f; /* 0x307f0: vldr s12, [pc, #1004] */
    s7 = 0x1.9ae5ca0000000p-8f; /* 0x307f4: vldr s7, [pc, #1004] */
    s8 = -0x1.2c672a0000000p-2f; /* 0x307f8: vldr s8, [pc, #1004] */
    s9 = 0x1.3fca860000000p-5f; /* 0x307fc: vldr s9, [pc, #1004] */
    s13 = 0x1.1b40200000000p+2f; /* 0x30800: vldr s13, [pc, #984] */
    s14 = 0x1.3286ca0000000p+1f; /* 0x30804: vldr s14, [pc, #1000] */
    s15 = 0x1.8bc9040000000p-3f; /* 0x30808: vldr s15, [pc, #1000] */
    s16 = 0x1.cd187c0000000p-2f; /* 0x3080c: vldr s16, [pc, #1000] */
    s17 = 0x1.382ab40000000p-5f; /* 0x30810: vldr s17, [pc, #1000] */
    s18 = 0x1.1b40200000000p+2f; /* 0x30814: vldr s18, [pc, #964] */
    s19 = 0x1.1134460000000p+2f; /* 0x30818: vldr s19, [pc, #996] */
    s20 = 0x1.329cc20000000p-2f; /* 0x3081c: vldr s20, [pc, #996] */
    s21 = 0x1.0d6bce0000000p+0f; /* 0x30820: vldr s21, [pc, #996] */
    s22 = 0x1.3339560000000p-3f; /* 0x30824: vldr s22, [pc, #996] */
    s0 = from_bits(r1); /* 0x30828: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x3082c: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s24); /* 0x30830: vmul.f32 s0, s0, s24 */
    s0 = (s0 * s25); /* 0x30834: vmul.f32 s0, s0, s25 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x30838: ldr r1, [pc, #0x3d4] */
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x3083a: ldr r2, [pc, #0x3d8] */
    *(float *)(r1 + (4)) = s0; /* 0x3083c: vstr s0, [r1, #4] */
    r1 = *(uint16_t *)(r0 + (2)); /* 0x30840: ldrh r1, [r0, #0x2] */
    r1 = r2 + ((r1 << 2)); /* 0x30842: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x30846: ldr r2, [pc, #0x374] */
    s0 = *(float *)(r1 + (0)); /* 0x30848: vldr s0, [r1] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x3084c: ldr r1, [pc, #0x3c0] */
    *(float *)(r1 + (12)) = s0; /* 0x3084e: vstr s0, [r1, #12] */
    r1 = *(uint16_t *)(r0 + (4)); /* 0x30852: ldrh r1, [r0, #0x4] */
    s24 = *(float *)(r2 + (0)); /* 0x30854: vldr s24, [r2] */
    s0 = from_bits(r1); /* 0x30858: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x3085c: ldr r1, [pc, #0x3b0] */
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x3085e: ldr r2, [pc, #0x3b4] */
    s0 = (float)to_bits(s0); /* 0x30860: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s24); /* 0x30864: vmul.f32 s0, s0, s24 */
    *(float *)(r1 + (36)) = s0; /* 0x30868: vstr s0, [r1, #36] */
    r1 = *(uint16_t *)(r0 + (6)); /* 0x3086c: ldrh r1, [r0, #0x6] */
    r1 = r2 + ((r1 << 2)); /* 0x3086e: add.w r1, r2, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30872: vldr s0, [r1] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x30876: ldr r1, [pc, #0x398] */
    s0 = (s0 * s23); /* 0x30878: vmul.f32 s0, s0, s23 */
    *(float *)(r1 + (20)) = s0; /* 0x3087c: vstr s0, [r1, #20] */
    r0 = *(uint16_t *)(r0 + (8)); /* 0x30880: ldrh r0, [r0, #0x8] */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x30882: ldr r1, [pc, #0x338] */
    s0 = from_bits(r0); /* 0x30884: vmov s0, r0 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x30888: ldr r0, [pc, #0x384] */
    s23 = *(float *)(r1 + (0)); /* 0x3088a: vldr s23, [r1] */
    s0 = (float)to_bits(s0); /* 0x3088e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s23); /* 0x30892: vmul.f32 s0, s0, s23 */
    *(float *)(r0 + (28)) = s0; /* 0x30896: vstr s0, [r0, #28] */
    *(float *)(r0 + (44)) = s10; /* 0x3089a: vstr s10, [r0, #44] */
    *(float *)(r0 + (48)) = s1; /* 0x3089e: vstr s1, [r0, #48] */
    r0 = (uintptr_t)((uint8_t *)state + 260); /* 0x308a2: ldr r0, [pc, #0x374] */
    *(float *)(r0 + (0)) = s2; /* 0x308a4: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x308a8: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s11; /* 0x308ac: vstr s11, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 52); /* 0x308b0: ldr r0, [pc, #0x368] */
    *(float *)(r0 + (0)) = s4; /* 0x308b2: vstr s4, [r0] */
    *(float *)(r0 + (4)) = s5; /* 0x308b6: vstr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 296); /* 0x308ba: ldr r0, [pc, #0x364] */
    *(float *)(r0 + (0)) = s6; /* 0x308bc: vstr s6, [r0] */
    *(float *)(r0 + (4)) = s12; /* 0x308c0: vstr s12, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x308c4: vstr s7, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 60); /* 0x308c8: ldr r0, [pc, #0x358] */
    *(float *)(r0 + (0)) = s8; /* 0x308ca: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x308ce: vstr s9, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 332); /* 0x308d2: ldr r0, [pc, #0x354] */
    *(float *)(r0 + (0)) = s13; /* 0x308d4: vstr s13, [r0] */
    *(float *)(r0 + (4)) = s14; /* 0x308d8: vstr s14, [r0, #4] */
    *(float *)(r0 + (8)) = s15; /* 0x308dc: vstr s15, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x308e0: ldr r0, [pc, #0x348] */
    *(float *)(r0 + (0)) = s16; /* 0x308e2: vstr s16, [r0] */
    *(float *)(r0 + (4)) = s17; /* 0x308e6: vstr s17, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 368); /* 0x308ea: ldr r0, [pc, #0x344] */
    *(float *)(r0 + (0)) = s18; /* 0x308ec: vstr s18, [r0] */
    *(float *)(r0 + (4)) = s19; /* 0x308f0: vstr s19, [r0, #4] */
    *(float *)(r0 + (8)) = s20; /* 0x308f4: vstr s20, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x308f8: ldr r0, [pc, #0x338] */
    *(float *)(r0 + (0)) = s21; /* 0x308fa: vstr s21, [r0] */
    *(float *)(r0 + (4)) = s22; /* 0x308fe: vstr s22, [r0, #4] */
    update_tone(); /* 0x30902: bl 0x31ea4 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1ea4> */
    s5 = 0x1.eb44940000000p-1f; /* 0x30906: vldr s5, [pc, #816] */
    s10 = 0x1.5f5ffc0000000p-3f; /* 0x3090a: vldr s10, [pc, #816] */
    s7 = 1.000000e+00f; /* 0x3090e: vmov.f32 s7, #1.000000e+00 */
    s2 = -2.000000e+00f; /* 0x30912: vmov.f32 s2, #-2.000000e+00 */
    s9 = 2.000000e+00f; /* 0x30916: vmov.f32 s9, #2.000000e+00 */
    s3 = 0x1.0a5db00000000p+0f; /* 0x3091a: vldr s3, [pc, #804] */
    s12 = 0x1.203ff60000000p+0f; /* 0x3091e: vldr s12, [pc, #804] */
    s11 = 0x1.bf80080000000p-1f; /* 0x30922: vldr s11, [pc, #804] */
    s6 = 0x1.4e4dec0000000p-7f; /* 0x30926: vldr s6, [pc, #804] */
    s8 = 0x1.4a7b180000000p-3f; /* 0x3092a: vldr s8, [pc, #804] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x3092e: ldr r0, [pc, #0x2e0] */
    s1 = *(float *)(r0 + (4)); /* 0x30930: vldr s1, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 404); /* 0x30934: ldr r0, [pc, #0x31c] */
    s0 = (s1 * s1); /* 0x30936: vmul.f32 s0, s1, s1 */
    s4 = s0; /* 0x3093a: vmov.f32 s4, s0 */
    s2 = (s0 * s2); /* 0x3093e: vmul.f32 s2, s0, s2 */
    s4 = s4 - (s1 * s5); /* 0x30942: vmls.f32 s4, s1, s5 */
    s5 = s0; /* 0x30946: vmov.f32 s5, s0 */
    s5 = s5 - (s1 * s3); /* 0x3094a: vmls.f32 s5, s1, s3 */
    s3 = s0; /* 0x3094e: vmov.f32 s3, s0 */
    s0 = s0 - (s1 * s11); /* 0x30952: vmls.f32 s0, s1, s11 */
    s10 = (s4 - s10); /* 0x30956: vsub.f32 s10, s4, s10 */
    s3 = s3 - (s1 * s12); /* 0x3095a: vmls.f32 s3, s1, s12 */
    s2 = s2 + (s1 * s9); /* 0x3095e: vmla.f32 s2, s1, s9 */
    s4 = (s5 + s8); /* 0x30962: vadd.f32 s4, s5, s8 */
    s1 = (s7 / s10); /* 0x30966: vdiv.f32 s1, s7, s10 */
    s5 = (s2 - s6); /* 0x3096a: vsub.f32 s5, s2, s6 */
    s3 = (s3 * s1); /* 0x3096e: vmul.f32 s3, s3, s1 */
    s2 = (s2 * s1); /* 0x30972: vmul.f32 s2, s2, s1 */
    s0 = (s0 * s1); /* 0x30976: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (0)) = s3; /* 0x3097a: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s2; /* 0x3097e: vstr s2, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x30982: vstr s0, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 84); /* 0x30986: ldr r0, [pc, #0x2d0] */
    s5 = (s5 * s1); /* 0x30988: vmul.f32 s5, s5, s1 */
    s1 = (s4 * s1); /* 0x3098c: vmul.f32 s1, s4, s1 */
    *(float *)(r0 + (0)) = s5; /* 0x30990: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x30994: vstr s1, [r0, #4] */
    s0 = 0x1.52351e0000000p+3f; /* 0x30998: vldr s0, [pc, #704] */
    s1 = -0x1.6b796e0000000p+3f; /* 0x3099c: vldr s1, [pc, #704] */
    s2 = 0x1.955bf80000000p-1f; /* 0x309a0: vldr s2, [pc, #704] */
    s3 = -0x1.131f3c0000000p+0f; /* 0x309a4: vldr s3, [pc, #704] */
    s4 = 0x1.32f0180000000p-4f; /* 0x309a8: vldr s4, [pc, #704] */
    r0 = (uintptr_t)((uint8_t *)state + 440); /* 0x309ac: ldr r0, [pc, #0x2c0] */
    *(float *)(r0 + (0)) = s0; /* 0x309ae: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x309b2: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x309b6: vstr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 92); /* 0x309ba: ldr r0, [pc, #0x2b8] */
    *(float *)(r0 + (0)) = s3; /* 0x309bc: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x309c0: vstr s4, [r0, #4] */
    s2 = 0x1.2714000000000p+14f; /* 0x309c4: vldr s2, [pc, #688] */
    s0 = 0x1.3880000000000p+14f; /* 0x309c8: vldr s0, [pc, #688] */
    flags_sub(r0, 0x5c, &n, &z, &c, &v); r0 = r0 - (0x5c); /* 0x309cc: subs r0, #0x5c */
    s1 = *(float *)(r0 + (12)); /* 0x309ce: vldr s1, [r0, #12] */
    s0 = s0 - (s1 * s2); /* 0x309d2: vmls.f32 s0, s1, s2 */
    s1 = 0x1.921fb60000000p+1f; /* 0x309d6: vldr s1, [pc, #680] */
    s2 = 0x1.7c6f8c0000000p-16f; /* 0x309da: vldr s2, [pc, #680] */
    s0 = (s0 * s1); /* 0x309de: vmul.f32 s0, s0, s1 */
    s0 = (s0 * s2); /* 0x309e2: vmul.f32 s0, s0, s2 */
    s0 = stock_lfo_tan(s0); /* 0x309e6: bl 0x304b0 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x4b0> */
    s1 = 1.000000e+00f; /* 0x309ea: vmov.f32 s1, #1.000000e+00 */
    s2 = 1.000000e+00f; /* 0x309ee: vmov.f32 s2, #1.000000e+00 */
    s1 = (s0 + s1); /* 0x309f2: vadd.f32 s1, s0, s1 */
    s2 = (s0 - s2); /* 0x309f6: vsub.f32 s2, s0, s2 */
    r0 = (uintptr_t)((uint8_t *)state + 100); /* 0x309fa: ldr r0, [pc, #0x28c] */
    s3 = (s2 / s1); /* 0x309fc: vdiv.f32 s3, s2, s1 */
    s2 = (s0 / s1); /* 0x30a00: vdiv.f32 s2, s0, s1 */
    *(float *)(r0 + (0)) = s2; /* 0x30a04: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s2; /* 0x30a08: vstr s2, [r0, #4] */
    flags_sub(r0, 0x3c, &n, &z, &c, &v); r0 = r0 - (0x3c); /* 0x30a0c: subs r0, #0x3c */
    *(float *)(r0 + (0)) = s3; /* 0x30a0e: vstr s3, [r0] */
    s0 = 0x1.46a80e0000000p+0f; /* 0x30a12: vldr s0, [pc, #632] */
    r0 = 0x0; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x30a16: movs r0, #0x0 */
    s3 = 0x1.3df8240000000p-1f; /* 0x30a18: vldr s3, [pc, #628] */
    s4 = -0x1.3d9c8a0000000p+0f; /* 0x30a1c: vldr s4, [pc, #628] */
    s27 = 0x1.3d45b60000000p-1f; /* 0x30a20: vldr s27, [pc, #628] */
    s5 = -0x1.fb71d60000000p+0f; /* 0x30a24: vldr s5, [pc, #628] */
    s6 = 0x1.f737a40000000p-1f; /* 0x30a28: vldr s6, [pc, #628] */
    s7 = 0x1.b3d0980000000p-3f; /* 0x30a2c: vldr s7, [pc, #628] */
    s8 = -0x1.b309340000000p-2f; /* 0x30a30: vldr s8, [pc, #628] */
    s12 = 0x1.b243f80000000p-3f; /* 0x30a34: vldr s12, [pc, #628] */
    s9 = -0x1.ff33820000000p+0f; /* 0x30a38: vldr s9, [pc, #628] */
    s10 = 0x1.fe70920000000p-1f; /* 0x30a3c: vldr s10, [pc, #628] */
    s11 = 0x1.479e9a0000000p-1f; /* 0x30a40: vldr s11, [pc, #628] */
    s29 = -0x1.46a80e0000000p+0f; /* 0x30a44: vldr s29, [pc, #628] */
    s26 = 0x1.45c3f40000000p-1f; /* 0x30a48: vldr s26, [pc, #628] */
    s13 = -0x1.ff03fe0000000p+0f; /* 0x30a4c: vldr s13, [pc, #628] */
    s14 = 0x1.fe208a0000000p-1f; /* 0x30a50: vldr s14, [pc, #628] */
    s15 = 0x1.60673c0000000p-1f; /* 0x30a54: vldr s15, [pc, #628] */
    s16 = -0x1.46a80e0000000p+0f; /* 0x30a58: vldr s16, [pc, #608] */
    s17 = 0x1.2db6040000000p-1f; /* 0x30a5c: vldr s17, [pc, #624] */
    s18 = -0x1.fe6c580000000p+0f; /* 0x30a60: vldr s18, [pc, #624] */
    s19 = 0x1.fce0ee0000000p-1f; /* 0x30a64: vldr s19, [pc, #624] */
    s20 = 0x1.4b17120000000p-1f; /* 0x30a68: vldr s20, [pc, #624] */
    s21 = -0x1.46a80e0000000p+0f; /* 0x30a6c: vldr s21, [pc, #588] */
    s22 = 0x1.427bbe0000000p-1f; /* 0x30a70: vldr s22, [pc, #620] */
    s23 = -0x1.b8746a0000000p+0f; /* 0x30a74: vldr s23, [pc, #620] */
    s24 = 0x1.78f2680000000p-1f; /* 0x30a78: vldr s24, [pc, #620] */
    s25 = 0x1.6d06fc0000000p-1f; /* 0x30a7c: vldr s25, [pc, #620] */
    s28 = -0x1.46a80e0000000p+0f; /* 0x30a80: vldr s28, [pc, #568] */
    s1 = 0x1.2069d00000000p-1f; /* 0x30a84: vldr s1, [pc, #616] */
    s2 = -0x1.e2222c0000000p+0f; /* 0x30a88: vldr s2, [pc, #616] */
    r1 = (uintptr_t)((uint8_t *)state + 536); /* 0x30a8c: ldr r1, [pc, #0x268] */
    *(float *)(r1 + (0)) = s3; /* 0x30a8e: vstr s3, [r1] */
    s3 = 0x1.c4951e0000000p-1f; /* 0x30a92: vldr s3, [pc, #616] */
    *(float *)(r1 + (4)) = s4; /* 0x30a96: vstr s4, [r1, #4] */
    s4 = 0x1.682eac0000000p-1f; /* 0x30a9a: vldr s4, [pc, #612] */
    *(float *)(r1 + (8)) = s27; /* 0x30a9e: vstr s27, [r1, #8] */
    s27 = -0x1.46a80e0000000p+0f; /* 0x30aa2: vldr s27, [pc, #536] */
    r1 = (uintptr_t)((uint8_t *)state + 124); /* 0x30aa6: ldr r1, [pc, #0x25c] */
    *(float *)(r1 + (0)) = s5; /* 0x30aa8: vstr s5, [r1] */
    s5 = 0x1.2b3a080000000p-1f; /* 0x30aac: vldr s5, [pc, #600] */
    *(float *)(r1 + (4)) = s6; /* 0x30ab0: vstr s6, [r1, #4] */
    s6 = -0x1.afd3d80000000p+0f; /* 0x30ab4: vldr s6, [pc, #596] */
    r1 = (uintptr_t)((uint8_t *)state + 572); /* 0x30ab8: ldr r1, [pc, #0x254] */
    *(float *)(r1 + (0)) = s7; /* 0x30aba: vstr s7, [r1] */
    s7 = 0x1.602afe0000000p-1f; /* 0x30abe: vldr s7, [pc, #596] */
    *(float *)(r1 + (4)) = s8; /* 0x30ac2: vstr s8, [r1, #4] */
    s8 = 0x1.e117780000000p-1f; /* 0x30ac6: vldr s8, [pc, #592] */
    *(float *)(r1 + (8)) = s12; /* 0x30aca: vstr s12, [r1, #8] */
    s12 = -0x1.46a80e0000000p+0f; /* 0x30ace: vldr s12, [pc, #492] */
    r1 = (uintptr_t)((uint8_t *)state + 132); /* 0x30ad2: ldr r1, [pc, #0x248] */
    *(float *)(r1 + (0)) = s9; /* 0x30ad4: vstr s9, [r1] */
    s9 = 0x1.6c56280000000p-2f; /* 0x30ad8: vldr s9, [pc, #580] */
    *(float *)(r1 + (4)) = s10; /* 0x30adc: vstr s10, [r1, #4] */
    s10 = -0x1.cf7bd00000000p+0f; /* 0x30ae0: vldr s10, [pc, #576] */
    r1 = (uintptr_t)((uint8_t *)state + 608); /* 0x30ae4: ldr r1, [pc, #0x240] */
    *(float *)(r1 + (0)) = s11; /* 0x30ae6: vstr s11, [r1] */
    s11 = 0x1.a1284e0000000p-1f; /* 0x30aea: vldr s11, [pc, #576] */
    *(float *)(r1 + (4)) = s29; /* 0x30aee: vstr s29, [r1, #4] */
    *(float *)(r1 + (8)) = s26; /* 0x30af2: vstr s26, [r1, #8] */
    s26 = -0x1.c9955e0000000p-1f; /* 0x30af6: vldr s26, [pc, #568] */
    r1 = (uintptr_t)((uint8_t *)state + 140); /* 0x30afa: ldr r1, [pc, #0x238] */
    *(float *)(r1 + (0)) = s13; /* 0x30afc: vstr s13, [r1] */
    s13 = 0x1.1f67960000000p-3f; /* 0x30b00: vldr s13, [pc, #564] */
    *(float *)(r1 + (4)) = s14; /* 0x30b04: vstr s14, [r1, #4] */
    s14 = -0x1.7e477a0000000p-1f; /* 0x30b08: vldr s14, [pc, #560] */
    r1 = (uintptr_t)((uint8_t *)state + 644); /* 0x30b0c: ldr r1, [pc, #0x230] */
    *(float *)(r1 + (0)) = s15; /* 0x30b0e: vstr s15, [r1] */
    s15 = 0x1.342b740000000p-3f; /* 0x30b12: vldr s15, [pc, #560] */
    *(float *)(r1 + (4)) = s16; /* 0x30b16: vstr s16, [r1, #4] */
    s16 = 0x1.16708a0000000p+0f; /* 0x30b1a: vldr s16, [pc, #556] */
    *(float *)(r1 + (8)) = s17; /* 0x30b1e: vstr s17, [r1, #8] */
    s17 = -0x1.46a80e0000000p+0f; /* 0x30b22: vldr s17, [pc, #408] */
    r1 = (uintptr_t)((uint8_t *)state + 148); /* 0x30b26: ldr r1, [pc, #0x224] */
    *(float *)(r1 + (0)) = s18; /* 0x30b28: vstr s18, [r1] */
    s18 = 0x1.fb33da0000000p-3f; /* 0x30b2c: vldr s18, [pc, #544] */
    *(float *)(r1 + (4)) = s19; /* 0x30b30: vstr s19, [r1, #4] */
    s19 = -0x1.93c05e0000000p+0f; /* 0x30b34: vldr s19, [pc, #540] */
    r1 = (uintptr_t)((uint8_t *)state + 680); /* 0x30b38: ldr r1, [pc, #0x21c] */
    *(float *)(r1 + (0)) = s20; /* 0x30b3a: vstr s20, [r1] */
    s20 = 0x1.3567c00000000p-1f; /* 0x30b3e: vldr s20, [pc, #540] */
    *(float *)(r1 + (4)) = s21; /* 0x30b42: vstr s21, [r1, #4] */
    s21 = 0x1.1431800000000p+0f; /* 0x30b46: vldr s21, [pc, #536] */
    *(float *)(r1 + (8)) = s22; /* 0x30b4a: vstr s22, [r1, #8] */
    s22 = -0x1.46a80e0000000p+0f; /* 0x30b4e: vldr s22, [pc, #364] */
    r1 = (uintptr_t)((uint8_t *)state + 156); /* 0x30b52: ldr r1, [pc, #0x210] */
    *(float *)(r1 + (0)) = s23; /* 0x30b54: vstr s23, [r1] */
    s23 = 0x1.25214a0000000p-2f; /* 0x30b58: vldr s23, [pc, #524] */
    *(float *)(r1 + (4)) = s24; /* 0x30b5c: vstr s24, [r1, #4] */
    s24 = -0x1.4444b20000000p-1f; /* 0x30b60: vldr s24, [pc, #520] */
    r1 = (uintptr_t)((uint8_t *)state + 716); /* 0x30b64: ldr r1, [pc, #0x208] */
    r12 = (uintptr_t)((uint8_t *)state + 204); /* 0x30b66: ldr.w r12, [pc, #0x20c] */
    *(float *)(r1 + (0)) = s25; /* 0x30b6a: vstr s25, [r1] */
    s25 = 0x1.b87c560000000p-3f; /* 0x30b6e: vldr s25, [pc, #520] */
    *(float *)(r1 + (4)) = s28; /* 0x30b72: vstr s28, [r1, #4] */
    *(float *)(r1 + (8)) = s1; /* 0x30b76: vstr s1, [r1, #8] */
    r2 = r1 + (0xd8); /* 0x30b7a: add.w r2, r1, #0xd8 */
    s1 = 0x1.5043e60000000p-6f; /* 0x30b7e: vldr s1, [pc, #508] */
    r1 = r12 - (0x28); /* 0x30b82: sub.w r1, r12, #0x28 */
    *(float *)(r1 + (0)) = s2; /* 0x30b86: vstr s2, [r1] */
    s2 = 0x1.5b14220000000p-13f; /* 0x30b8a: vldr s2, [pc, #500] */
    *(float *)(r1 + (4)) = s3; /* 0x30b8e: vstr s3, [r1, #4] */
    s3 = -0x1.5dfbfe0000000p-4f; /* 0x30b92: vldr s3, [pc, #496] */
    r1 = r2 - (0xb4); /* 0x30b96: sub.w r1, r2, #0xb4 */
    r9 = r12 + (0x8); /* 0x30b9a: add.w r9, r12, #0x8 */
    *(float *)(r1 + (0)) = s4; /* 0x30b9e: vstr s4, [r1] */
    s4 = 0x1.e19fc20000000p-8f; /* 0x30ba2: vldr s4, [pc, #484] */
    *(float *)(r1 + (4)) = s27; /* 0x30ba6: vstr s27, [r1, #4] */
    *(float *)(r1 + (8)) = s5; /* 0x30baa: vstr s5, [r1, #8] */
    flags_add(r1, 0xd8, &n, &z, &c, &v); r1 = r1 + (0xd8); /* 0x30bae: adds r1, #0xd8 */
    s5 = -0x1.e0664a0000000p-2f; /* 0x30bb0: vldr s5, [pc, #472] */
    r3 = r9 - (0x28); /* 0x30bb4: sub.w r3, r9, #0x28 */
    goto L30d90; /* 0x30bb8: b 0x30d90 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0xd90> */
L30d90:
    *(float *)(r3 + (0)) = s6; /* 0x30d90: vstr s6, [r3] */
    s6 = 0x1.0cb93e0000000p-3f; /* 0x30d94: vldr s6, [pc, #924] */
    *(float *)(r3 + (4)) = s7; /* 0x30d98: vstr s7, [r3, #4] */
    s7 = -0x1.80be000000000p-8f; /* 0x30d9c: vldr s7, [pc, #920] */
    r3 = r1 - (0xb4); /* 0x30da0: sub.w r3, r1, #0xb4 */
    r8 = r9 + (0x8); /* 0x30da4: add.w r8, r9, #0x8 */
    *(float *)(r3 + (0)) = s8; /* 0x30da8: vstr s8, [r3] */
    s8 = 0x1.5930f40000000p-12f; /* 0x30dac: vldr s8, [pc, #908] */
    *(float *)(r3 + (4)) = s12; /* 0x30db0: vstr s12, [r3, #4] */
    *(float *)(r3 + (8)) = s9; /* 0x30db4: vstr s9, [r3, #8] */
    r4 = r1 + (0x24); /* 0x30db8: add.w r4, r1, #0x24 */
    s9 = -0x1.4c41140000000p-3f; /* 0x30dbc: vldr s9, [pc, #896] */
    r3 = r8 - (0x28); /* 0x30dc0: sub.w r3, r8, #0x28 */
    *(float *)(r3 + (0)) = s10; /* 0x30dc4: vstr s10, [r3] */
    s10 = 0x1.0fc8ca0000000p-3f; /* 0x30dc8: vldr s10, [pc, #888] */
    *(float *)(r3 + (4)) = s11; /* 0x30dcc: vstr s11, [r3, #4] */
    s11 = -0x1.b496760000000p-8f; /* 0x30dd0: vldr s11, [pc, #884] */
    r3 = r1 - (0x90); /* 0x30dd4: sub.w r3, r1, #0x90 */
    r5 = r8 + (0x8); /* 0x30dd8: add.w r5, r8, #0x8 */
    *(float *)(r3 + (0)) = s0; /* 0x30ddc: vstr s0, [r3] */
    s12 = 0x1.772e340000000p-11f; /* 0x30de0: vldr s12, [pc, #872] */
    *(float *)(r3 + (4)) = s26; /* 0x30de4: vstr s26, [r3, #4] */
    *(float *)(r3 + (8)) = s13; /* 0x30de8: vstr s13, [r3, #8] */
    r3 = r1 + (0x48); /* 0x30dec: add.w r3, r1, #0x48 */
    s13 = 0x1.c801c20000000p-3f; /* 0x30df0: vldr s13, [pc, #860] */
    r6 = r5 - (0x28); /* 0x30df4: sub.w r6, r5, #0x28 */
    *(float *)(r6 + (0)) = s14; /* 0x30df8: vstr s14, [r6] */
    s14 = 0x1.1a3b140000000p-4f; /* 0x30dfc: vldr s14, [pc, #852] */
    *(float *)(r6 + (4)) = s15; /* 0x30e00: vstr s15, [r6, #4] */
    s15 = -0x1.2bfc080000000p-7f; /* 0x30e04: vldr s15, [pc, #848] */
    r6 = r1 - (0x6c); /* 0x30e08: sub.w r6, r1, #0x6c */
    r7 = r1 - (0x6c); /* 0x30e0c: sub.w r7, r1, #0x6c */
    *(float *)(r6 + (0)) = s16; /* 0x30e10: vstr s16, [r6] */
    *(float *)(r7 + (4)) = s17; /* 0x30e14: vstr s17, [r7, #4] */
    *(float *)(r7 + (8)) = s18; /* 0x30e18: vstr s18, [r7, #8] */
    r7 = r5 - (0x20); /* 0x30e1c: sub.w r7, r5, #0x20 */
    r6 = r5 + (0x8); /* 0x30e20: add.w r6, r5, #0x8 */
    *(float *)(r7 + (0)) = s19; /* 0x30e24: vstr s19, [r7] */
    *(float *)(r7 + (4)) = s20; /* 0x30e28: vstr s20, [r7, #4] */
    r7 = r1 - (0x48); /* 0x30e2c: sub.w r7, r1, #0x48 */
    *(float *)(r7 + (0)) = s21; /* 0x30e30: vstr s21, [r7] */
    *(float *)(r7 + (4)) = s22; /* 0x30e34: vstr s22, [r7, #4] */
    *(float *)(r7 + (8)) = s23; /* 0x30e38: vstr s23, [r7, #8] */
    *(float *)(r12 + (0)) = s24; /* 0x30e3c: vstr s24, [r12] */
    *(float *)(r12 + (4)) = s25; /* 0x30e40: vstr s25, [r12, #4] */
    s16 = 0x1.cf42c80000000p-12f; /* 0x30e44: vldr s16, [pc, #788] */
    *(float *)(r2 + (0)) = s0; /* 0x30e48: vstr s0, [r2] */
    *(float *)(r2 + (4)) = s1; /* 0x30e4c: vstr s1, [r2, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x30e50: vstr s2, [r2, #8] */
    r12 = r1 + (0x6c); /* 0x30e54: add.w r12, r1, #0x6c */
    s1 = 0x1.a4e12c0000000p-3f; /* 0x30e58: vldr s1, [pc, #772] */
    s2 = 0x1.6c5bde0000000p-6f; /* 0x30e5c: vldr s2, [pc, #772] */
    s17 = 0x1.7eea9a0000000p-3f; /* 0x30e60: vldr s17, [pc, #772] */
    *(float *)(r9 + (0)) = s3; /* 0x30e64: vstr s3, [r9] */
    *(float *)(r9 + (4)) = s4; /* 0x30e68: vstr s4, [r9, #4] */
    r7 = r5 + (0x10); /* 0x30e6c: add.w r7, r5, #0x10 */
    s3 = 0x1.194b960000000p-6f; /* 0x30e70: vldr s3, [pc, #760] */
    *(float *)(r1 + (0)) = s0; /* 0x30e74: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x30e78: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s6; /* 0x30e7c: vstr s6, [r1, #8] */
    r2 = r1 + (0x90); /* 0x30e80: add.w r2, r1, #0x90 */
    s4 = 0x1.5f34360000000p-3f; /* 0x30e84: vldr s4, [pc, #744] */
    s5 = 0x1.78b7a20000000p-6f; /* 0x30e88: vldr s5, [pc, #744] */
    s6 = 0x1.71e3720000000p-3f; /* 0x30e8c: vldr s6, [pc, #744] */
    *(float *)(r8 + (0)) = s7; /* 0x30e90: vstr s7, [r8] */
    *(float *)(r8 + (4)) = s8; /* 0x30e94: vstr s8, [r8, #4] */
    r9 = r5 + (0x18); /* 0x30e98: add.w r9, r5, #0x18 */
    s7 = 0x1.e7bc3c0000000p-7f; /* 0x30e9c: vldr s7, [pc, #732] */
    *(float *)(r4 + (0)) = s0; /* 0x30ea0: vstr s0, [r4] */
    *(float *)(r4 + (4)) = s9; /* 0x30ea4: vstr s9, [r4, #4] */
    *(float *)(r4 + (8)) = s10; /* 0x30ea8: vstr s10, [r4, #8] */
    *(float *)(r5 + (0)) = s11; /* 0x30eac: vstr s11, [r5] */
    *(float *)(r5 + (4)) = s12; /* 0x30eb0: vstr s12, [r5, #4] */
    *(float *)(r3 + (0)) = s0; /* 0x30eb4: vstr s0, [r3] */
    r1 = r1 - (0x2c4); /* 0x30eb8: sub.w r1, r1, #0x2c4 */
    *(float *)(r3 + (4)) = s13; /* 0x30ebc: vstr s13, [r3, #4] */
    *(float *)(r3 + (8)) = s14; /* 0x30ec0: vstr s14, [r3, #8] */
    *(float *)(r6 + (0)) = s15; /* 0x30ec4: vstr s15, [r6] */
    *(float *)(r6 + (4)) = s16; /* 0x30ec8: vstr s16, [r6, #4] */
    *(float *)(r12 + (0)) = s0; /* 0x30ecc: vstr s0, [r12] */
    *(float *)(r12 + (4)) = s1; /* 0x30ed0: vstr s1, [r12, #4] */
    *(float *)(r12 + (8)) = s2; /* 0x30ed4: vstr s2, [r12, #8] */
    *(float *)(r7 + (0)) = s17; /* 0x30ed8: vstr s17, [r7] */
    *(float *)(r7 + (4)) = s3; /* 0x30edc: vstr s3, [r7, #4] */
    *(float *)(r2 + (0)) = s0; /* 0x30ee0: vstr s0, [r2] */
    *(float *)(r2 + (4)) = s4; /* 0x30ee4: vstr s4, [r2, #4] */
    *(float *)(r2 + (8)) = s5; /* 0x30ee8: vstr s5, [r2, #8] */
    *(float *)(r9 + (0)) = s6; /* 0x30eec: vstr s6, [r9] */
    *(float *)(r9 + (4)) = s7; /* 0x30ef0: vstr s7, [r9, #4] */
    *(ScalarWord *)(r1 + (12)) = r0; /* 0x30ef4: str r0, [r1, #0xc] */
    r2 = r5 - (0xe4); /* 0x30ef6: sub.w r2, r5, #0xe4 */
    *(ScalarWord *)(r1 + (16)) = r0; /* 0x30efa: str r0, [r1, #0x10] */
    *(ScalarWord *)(r1 + (20)) = r0; /* 0x30efc: str r0, [r1, #0x14] */
    *(ScalarWord *)(r1 + (24)) = r0; /* 0x30efe: str r0, [r1, #0x18] */
    *(ScalarWord *)(r1 + (28)) = r0; /* 0x30f00: str r0, [r1, #0x1c] */
    *(ScalarWord *)(r1 + (32)) = r0; /* 0x30f02: str r0, [r1, #0x20] */
    *(ScalarWord *)(r1 + (48)) = r0; /* 0x30f04: str r0, [r1, #0x30] */
    *(ScalarWord *)(r1 + (52)) = r0; /* 0x30f06: str r0, [r1, #0x34] */
    *(ScalarWord *)(r1 + (56)) = r0; /* 0x30f08: str r0, [r1, #0x38] */
    *(ScalarWord *)(r1 + (60)) = r0; /* 0x30f0a: str r0, [r1, #0x3c] */
    *(ScalarWord *)(r1 + (64)) = r0; /* 0x30f0c: str r0, [r1, #0x40] */
    *(ScalarWord *)(r1 + (68)) = r0; /* 0x30f0e: str r0, [r1, #0x44] */
    *(ScalarWord *)(r1 + (84)) = r0; /* 0x30f10: str r0, [r1, #0x54] */
    *(ScalarWord *)(r1 + (88)) = r0; /* 0x30f12: str r0, [r1, #0x58] */
    *(ScalarWord *)(r1 + (92)) = r0; /* 0x30f14: str r0, [r1, #0x5c] */
    *(ScalarWord *)(r1 + (96)) = r0; /* 0x30f16: str r0, [r1, #0x60] */
    *(ScalarWord *)(r1 + (100)) = r0; /* 0x30f18: str r0, [r1, #0x64] */
    *(ScalarWord *)(r1 + (104)) = r0; /* 0x30f1a: str r0, [r1, #0x68] */
    *(ScalarWord *)(r1 + (120)) = r0; /* 0x30f1c: str r0, [r1, #0x78] */
    *(ScalarWord *)(r1 + (124)) = r0; /* 0x30f1e: str r0, [r1, #0x7c] */
    *(ScalarWord *)(r1 + (128)) = r0; /* 0x30f20: str.w r0, [r1, #0x80] */
    *(ScalarWord *)(r1 + (132)) = r0; /* 0x30f24: str.w r0, [r1, #0x84] */
    *(ScalarWord *)(r1 + (136)) = r0; /* 0x30f28: str.w r0, [r1, #0x88] */
    *(ScalarWord *)(r1 + (140)) = r0; /* 0x30f2c: str.w r0, [r1, #0x8c] */
    *(ScalarWord *)(r1 + (156)) = r0; /* 0x30f30: str.w r0, [r1, #0x9c] */
    *(ScalarWord *)(r1 + (160)) = r0; /* 0x30f34: str.w r0, [r1, #0xa0] */
    *(ScalarWord *)(r1 + (164)) = r0; /* 0x30f38: str.w r0, [r1, #0xa4] */
    *(ScalarWord *)(r1 + (168)) = r0; /* 0x30f3c: str.w r0, [r1, #0xa8] */
    *(ScalarWord *)(r1 + (172)) = r0; /* 0x30f40: str.w r0, [r1, #0xac] */
    *(ScalarWord *)(r1 + (176)) = r0; /* 0x30f44: str.w r0, [r1, #0xb0] */
    *(ScalarWord *)(r1 + (192)) = r0; /* 0x30f48: str.w r0, [r1, #0xc0] */
    *(ScalarWord *)(r1 + (196)) = r0; /* 0x30f4c: str.w r0, [r1, #0xc4] */
    *(ScalarWord *)(r1 + (200)) = r0; /* 0x30f50: str.w r0, [r1, #0xc8] */
    *(ScalarWord *)(r1 + (204)) = r0; /* 0x30f54: str.w r0, [r1, #0xcc] */
    *(ScalarWord *)(r1 + (208)) = r0; /* 0x30f58: str.w r0, [r1, #0xd0] */
    *(ScalarWord *)(r1 + (212)) = r0; /* 0x30f5c: str.w r0, [r1, #0xd4] */
    *(ScalarWord *)(r1 + (244)) = r0; /* 0x30f60: str.w r0, [r1, #0xf4] */
    *(ScalarWord *)(r1 + (248)) = r0; /* 0x30f64: str.w r0, [r1, #0xf8] */
    *(ScalarWord *)(r1 + (252)) = r0; /* 0x30f68: str.w r0, [r1, #0xfc] */
    *(ScalarWord *)(r1 + (256)) = r0; /* 0x30f6c: str.w r0, [r1, #0x100] */
    *(ScalarWord *)(r1 + (260)) = r0; /* 0x30f70: str.w r0, [r1, #0x104] */
    *(ScalarWord *)(r1 + (264)) = r0; /* 0x30f74: str.w r0, [r1, #0x108] */
    *(ScalarWord *)(r1 + (268)) = r0; /* 0x30f78: str.w r0, [r1, #0x10c] */
    *(ScalarWord *)(r1 + (272)) = r0; /* 0x30f7c: str.w r0, [r1, #0x110] */
    *(ScalarWord *)(r2 + (108)) = r0; /* 0x30f80: str r0, [r2, #0x6c] */
    *(ScalarWord *)(r2 + (112)) = r0; /* 0x30f82: str r0, [r2, #0x70] */
    *(ScalarWord *)(r2 + (116)) = r0; /* 0x30f84: str r0, [r2, #0x74] */
    *(ScalarWord *)(r2 + (120)) = r0; /* 0x30f86: str r0, [r2, #0x78] */
    *(ScalarWord *)(r1 + (288)) = r0; /* 0x30f88: str.w r0, [r1, #0x120] */
    *(ScalarWord *)(r1 + (292)) = r0; /* 0x30f8c: str.w r0, [r1, #0x124] */
    *(ScalarWord *)(r1 + (296)) = r0; /* 0x30f90: str.w r0, [r1, #0x128] */
    *(ScalarWord *)(r1 + (300)) = r0; /* 0x30f94: str.w r0, [r1, #0x12c] */
    *(ScalarWord *)(r1 + (304)) = r0; /* 0x30f98: str.w r0, [r1, #0x130] */
    *(ScalarWord *)(r1 + (308)) = r0; /* 0x30f9c: str.w r0, [r1, #0x134] */
    *(ScalarWord *)(r1 + (324)) = r0; /* 0x30fa0: str.w r0, [r1, #0x144] */
    *(ScalarWord *)(r1 + (328)) = r0; /* 0x30fa4: str.w r0, [r1, #0x148] */
    *(ScalarWord *)(r1 + (332)) = r0; /* 0x30fa8: str.w r0, [r1, #0x14c] */
    *(ScalarWord *)(r1 + (336)) = r0; /* 0x30fac: str.w r0, [r1, #0x150] */
    *(ScalarWord *)(r1 + (340)) = r0; /* 0x30fb0: str.w r0, [r1, #0x154] */
    *(ScalarWord *)(r1 + (344)) = r0; /* 0x30fb4: str.w r0, [r1, #0x158] */
    *(ScalarWord *)(r1 + (360)) = r0; /* 0x30fb8: str.w r0, [r1, #0x168] */
    *(ScalarWord *)(r1 + (364)) = r0; /* 0x30fbc: str.w r0, [r1, #0x16c] */
    *(ScalarWord *)(r1 + (368)) = r0; /* 0x30fc0: str.w r0, [r1, #0x170] */
    *(ScalarWord *)(r1 + (372)) = r0; /* 0x30fc4: str.w r0, [r1, #0x174] */
    *(ScalarWord *)(r1 + (376)) = r0; /* 0x30fc8: str.w r0, [r1, #0x178] */
    *(ScalarWord *)(r1 + (380)) = r0; /* 0x30fcc: str.w r0, [r1, #0x17c] */
    *(ScalarWord *)(r1 + (396)) = r0; /* 0x30fd0: str.w r0, [r1, #0x18c] */
    *(ScalarWord *)(r1 + (400)) = r0; /* 0x30fd4: str.w r0, [r1, #0x190] */
    *(ScalarWord *)(r1 + (404)) = r0; /* 0x30fd8: str.w r0, [r1, #0x194] */
    *(ScalarWord *)(r1 + (408)) = r0; /* 0x30fdc: str.w r0, [r1, #0x198] */
    *(ScalarWord *)(r1 + (412)) = r0; /* 0x30fe0: str.w r0, [r1, #0x19c] */
    *(ScalarWord *)(r1 + (416)) = r0; /* 0x30fe4: str.w r0, [r1, #0x1a0] */
    *(ScalarWord *)(r1 + (432)) = r0; /* 0x30fe8: str.w r0, [r1, #0x1b0] */
    *(ScalarWord *)(r1 + (436)) = r0; /* 0x30fec: str.w r0, [r1, #0x1b4] */
    *(ScalarWord *)(r1 + (440)) = r0; /* 0x30ff0: str.w r0, [r1, #0x1b8] */
    *(ScalarWord *)(r1 + (444)) = r0; /* 0x30ff4: str.w r0, [r1, #0x1bc] */
    *(ScalarWord *)(r1 + (448)) = r0; /* 0x30ff8: str.w r0, [r1, #0x1c0] */
    *(ScalarWord *)(r1 + (452)) = r0; /* 0x30ffc: str.w r0, [r1, #0x1c4] */
    *(ScalarWord *)(r1 + (468)) = r0; /* 0x31000: str.w r0, [r1, #0x1d4] */
    *(ScalarWord *)(r1 + (472)) = r0; /* 0x31004: str.w r0, [r1, #0x1d8] */
    *(ScalarWord *)(r1 + (476)) = r0; /* 0x31008: str.w r0, [r1, #0x1dc] */
    *(ScalarWord *)(r1 + (480)) = r0; /* 0x3100c: str.w r0, [r1, #0x1e0] */
    *(ScalarWord *)(r1 + (484)) = r0; /* 0x31010: str.w r0, [r1, #0x1e4] */
    *(ScalarWord *)(r1 + (488)) = r0; /* 0x31014: str.w r0, [r1, #0x1e8] */
    *(ScalarWord *)(r1 + (504)) = r0; /* 0x31018: str.w r0, [r1, #0x1f8] */
    *(ScalarWord *)(r1 + (508)) = r0; /* 0x3101c: str.w r0, [r1, #0x1fc] */
    *(ScalarWord *)(r1 + (512)) = r0; /* 0x31020: str.w r0, [r1, #0x200] */
    *(ScalarWord *)(r1 + (516)) = r0; /* 0x31024: str.w r0, [r1, #0x204] */
    *(ScalarWord *)(r1 + (520)) = r0; /* 0x31028: str.w r0, [r1, #0x208] */
    *(ScalarWord *)(r1 + (524)) = r0; /* 0x3102c: str.w r0, [r1, #0x20c] */
    *(ScalarWord *)(r1 + (540)) = r0; /* 0x31030: str.w r0, [r1, #0x21c] */
    *(ScalarWord *)(r1 + (544)) = r0; /* 0x31034: str.w r0, [r1, #0x220] */
    *(ScalarWord *)(r1 + (548)) = r0; /* 0x31038: str.w r0, [r1, #0x224] */
    *(ScalarWord *)(r1 + (552)) = r0; /* 0x3103c: str.w r0, [r1, #0x228] */
    *(ScalarWord *)(r1 + (556)) = r0; /* 0x31040: str.w r0, [r1, #0x22c] */
    *(ScalarWord *)(r1 + (560)) = r0; /* 0x31044: str.w r0, [r1, #0x230] */
    *(ScalarWord *)(r1 + (576)) = r0; /* 0x31048: str.w r0, [r1, #0x240] */
    *(ScalarWord *)(r1 + (580)) = r0; /* 0x3104c: str.w r0, [r1, #0x244] */
    *(ScalarWord *)(r1 + (584)) = r0; /* 0x31050: str.w r0, [r1, #0x248] */
    *(ScalarWord *)(r1 + (588)) = r0; /* 0x31054: str.w r0, [r1, #0x24c] */
    *(ScalarWord *)(r1 + (592)) = r0; /* 0x31058: str.w r0, [r1, #0x250] */
    *(ScalarWord *)(r1 + (596)) = r0; /* 0x3105c: str.w r0, [r1, #0x254] */
    *(ScalarWord *)(r1 + (612)) = r0; /* 0x31060: str.w r0, [r1, #0x264] */
    *(ScalarWord *)(r1 + (616)) = r0; /* 0x31064: str.w r0, [r1, #0x268] */
    *(ScalarWord *)(r1 + (620)) = r0; /* 0x31068: str.w r0, [r1, #0x26c] */
    *(ScalarWord *)(r1 + (624)) = r0; /* 0x3106c: str.w r0, [r1, #0x270] */
    *(ScalarWord *)(r1 + (628)) = r0; /* 0x31070: str.w r0, [r1, #0x274] */
    *(ScalarWord *)(r1 + (632)) = r0; /* 0x31074: str.w r0, [r1, #0x278] */
    *(ScalarWord *)(r1 + (648)) = r0; /* 0x31078: str.w r0, [r1, #0x288] */
    *(ScalarWord *)(r1 + (652)) = r0; /* 0x3107c: str.w r0, [r1, #0x28c] */
    *(ScalarWord *)(r1 + (656)) = r0; /* 0x31080: str.w r0, [r1, #0x290] */
    *(ScalarWord *)(r1 + (660)) = r0; /* 0x31084: str.w r0, [r1, #0x294] */
    *(ScalarWord *)(r1 + (664)) = r0; /* 0x31088: str.w r0, [r1, #0x298] */
    *(ScalarWord *)(r1 + (668)) = r0; /* 0x3108c: str.w r0, [r1, #0x29c] */
    *(ScalarWord *)(r1 + (684)) = r0; /* 0x31090: str.w r0, [r1, #0x2ac] */
    *(ScalarWord *)(r1 + (688)) = r0; /* 0x31094: str.w r0, [r1, #0x2b0] */
    *(ScalarWord *)(r1 + (692)) = r0; /* 0x31098: str.w r0, [r1, #0x2b4] */
    *(ScalarWord *)(r1 + (696)) = r0; /* 0x3109c: str.w r0, [r1, #0x2b8] */
    *(ScalarWord *)(r1 + (700)) = r0; /* 0x310a0: str.w r0, [r1, #0x2bc] */
    *(ScalarWord *)(r1 + (704)) = r0; /* 0x310a4: str.w r0, [r1, #0x2c0] */
    *(ScalarWord *)(r1 + (720)) = r0; /* 0x310a8: str.w r0, [r1, #0x2d0] */
    *(ScalarWord *)(r1 + (724)) = r0; /* 0x310ac: str.w r0, [r1, #0x2d4] */
    *(ScalarWord *)(r1 + (728)) = r0; /* 0x310b0: str.w r0, [r1, #0x2d8] */
    *(ScalarWord *)(r1 + (732)) = r0; /* 0x310b4: str.w r0, [r1, #0x2dc] */
    *(ScalarWord *)(r1 + (736)) = r0; /* 0x310b8: str.w r0, [r1, #0x2e0] */
    *(ScalarWord *)(r1 + (740)) = r0; /* 0x310bc: str.w r0, [r1, #0x2e4] */
    *(ScalarWord *)(r1 + (756)) = r0; /* 0x310c0: str.w r0, [r1, #0x2f4] */
    *(ScalarWord *)(r1 + (760)) = r0; /* 0x310c4: str.w r0, [r1, #0x2f8] */
    *(ScalarWord *)(r1 + (764)) = r0; /* 0x310c8: str.w r0, [r1, #0x2fc] */
    *(ScalarWord *)(r1 + (768)) = r0; /* 0x310cc: str.w r0, [r1, #0x300] */
    *(ScalarWord *)(r1 + (772)) = r0; /* 0x310d0: str.w r0, [r1, #0x304] */
    *(ScalarWord *)(r1 + (776)) = r0; /* 0x310d4: str.w r0, [r1, #0x308] */
    *(ScalarWord *)(r1 + (792)) = r0; /* 0x310d8: str.w r0, [r1, #0x318] */
    *(ScalarWord *)(r1 + (796)) = r0; /* 0x310dc: str.w r0, [r1, #0x31c] */
    *(ScalarWord *)(r1 + (800)) = r0; /* 0x310e0: str.w r0, [r1, #0x320] */
    *(ScalarWord *)(r1 + (804)) = r0; /* 0x310e4: str.w r0, [r1, #0x324] */
    *(ScalarWord *)(r1 + (808)) = r0; /* 0x310e8: str.w r0, [r1, #0x328] */
    *(ScalarWord *)(r1 + (812)) = r0; /* 0x310ec: str.w r0, [r1, #0x32c] */
    *(ScalarWord *)(r1 + (828)) = r0; /* 0x310f0: str.w r0, [r1, #0x33c] */
    *(ScalarWord *)(r1 + (832)) = r0; /* 0x310f4: str.w r0, [r1, #0x340] */
    *(ScalarWord *)(r1 + (836)) = r0; /* 0x310f8: str.w r0, [r1, #0x344] */
    *(ScalarWord *)(r1 + (840)) = r0; /* 0x310fc: str.w r0, [r1, #0x348] */
    *(ScalarWord *)(r1 + (844)) = r0; /* 0x31100: str.w r0, [r1, #0x34c] */
    *(ScalarWord *)(r1 + (848)) = r0; /* 0x31104: str.w r0, [r1, #0x350] */
    *(ScalarWord *)(r1 + (864)) = r0; /* 0x31108: str.w r0, [r1, #0x360] */
    *(ScalarWord *)(r1 + (868)) = r0; /* 0x3110c: str.w r0, [r1, #0x364] */
    *(ScalarWord *)(r1 + (872)) = r0; /* 0x31110: str.w r0, [r1, #0x368] */
    *(ScalarWord *)(r1 + (876)) = r0; /* 0x31114: str.w r0, [r1, #0x36c] */
    *(ScalarWord *)(r1 + (880)) = r0; /* 0x31118: str.w r0, [r1, #0x370] */
    *(ScalarWord *)(r1 + (884)) = r0; /* 0x3111c: str.w r0, [r1, #0x374] */
    r1 = 0xa0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x31120: movs r1, #0xa0 */
    r0 = r3 + (0x6c); /* 0x31122: add.w r0, r3, #0x6c */
    memset((void *)r0, 0, r1); return; /* 0x3112e: b.w 0x3012c <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x12c> */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    uintptr_t r0 = (uintptr_t)data, r1 = count, r10 = 0, r11 = 0, r2 = (uintptr_t)knob, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r9 = r0; /* 0x31184: mov r9, r0 */
    r0 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x31186: ldr r0, [pc, #0x3fc] */
    r8 = r1; /* 0x31188: mov r8, r1 */
    r3 = *(uint16_t *)(r2 + (0)); /* 0x3118e: ldrh r3, [r2] */
    s0 = 0x1.fae1480000000p-1f; /* 0x31190: vldr s0, [pc, #1012] */
    s1 = from_bits(r3); /* 0x31194: vmov s1, r3 */
    s2 = *(float *)(r0 + (0)); /* 0x31198: vldr s2, [r0] */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x3119c: ldr r5, [pc, #0x3ec] */
    s1 = (float)to_bits(s1); /* 0x3119e: vcvt.f32.u32 s1, s1 */
    r10 = (uintptr_t)on; /* 0x311a2: ldr.w r10, [sp, #0x50] */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x311a6: ldr r1, [pc, #0x3e8] */
    s3 = s2; /* 0x311a8: vmov.f32 s3, s2 */
    s1 = (s1 * s2); /* 0x311ac: vmul.f32 s1, s1, s2 */
    s1 = (s1 * s0); /* 0x311b0: vmul.f32 s1, s1, s0 */
    *(float *)(r5 + (0)) = s1; /* 0x311b4: vstr s1, [r5] */
    r3 = *(uint16_t *)(r2 + (2)); /* 0x311b8: ldrh r3, [r2, #0x2] */
    r3 = r1 + ((r3 << 2)); /* 0x311ba: add.w r3, r1, r3, lsl #2 */
    s4 = *(float *)(r3 + (0)); /* 0x311be: vldr s4, [r3] */
    *(float *)(r5 + (8)) = s4; /* 0x311c2: vstr s4, [r5, #8] */
    r3 = *(uint16_t *)(r2 + (4)); /* 0x311c6: ldrh r3, [r2, #0x4] */
    s2 = from_bits(r3); /* 0x311c8: vmov s2, r3 */
    s2 = (float)to_bits(s2); /* 0x311cc: vcvt.f32.u32 s2, s2 */
    s2 = (s2 * s3); /* 0x311d0: vmul.f32 s2, s2, s3 */
    *(float *)(r5 + (32)) = s2; /* 0x311d4: vstr s2, [r5, #32] */
    r3 = *(uint16_t *)(r2 + (6)); /* 0x311d8: ldrh r3, [r2, #0x6] */
    r1 = r1 + ((r3 << 2)); /* 0x311da: add.w r1, r1, r3, lsl #2 */
    s3 = *(float *)(r1 + (0)); /* 0x311de: vldr s3, [r1] */
    s0 = (s3 * s0); /* 0x311e2: vmul.f32 s0, s3, s0 */
    *(float *)(r5 + (16)) = s0; /* 0x311e6: vstr s0, [r5, #16] */
    r1 = *(uint16_t *)(r2 + (8)); /* 0x311ea: ldrh r1, [r2, #0x8] */
    s3 = *(float *)(r0 + (0)); /* 0x311ec: vldr s3, [r0] */
    s0 = from_bits(r1); /* 0x311f0: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x311f4: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s3); /* 0x311f8: vmul.f32 s0, s0, s3 */
    *(float *)(r5 + (24)) = s0; /* 0x311fc: vstr s0, [r5, #24] */
    s3 = 0x1.0624de0000000p-8f; /* 0x31200: vldr s3, [pc, #912] */
    s0 = *(float *)(r5 + (36)); /* 0x31204: vldr s0, [r5, #36] */
    fn = s0 < s2; fz = s0 == s2; fv = (s0 != s0) || (s2 != s2); fc = s0 >= s2 || fv; /* 0x31208: vcmp.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3120c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3123e; } /* 0x31210: beq 0x3123e <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x123e> */
    fn = s2 < s0; fz = s2 == s0; fv = (s2 != s2) || (s0 != s0); fc = s2 >= s0 || fv; /* 0x31212: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31216: vmrs APSR_nzcv, fpscr */
    s5 = s3; /* 0x3121a: vmov.f32 s5, s3 */
    if (z || n != v) { goto L31230; } /* 0x3121e: ble 0x31230 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1230> */
    s0 = (s0 + s5); /* 0x31220: vadd.f32 s0, s0, s5 */
    fn = s0 < s2; fz = s0 == s2; fv = (s0 != s0) || (s2 != s2); fc = s0 >= s2 || fv; /* 0x31224: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31228: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31242; } /* 0x3122c: ble 0x31242 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1242> */
    goto L3123e; /* 0x3122e: b 0x3123e <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x123e> */
L31230:
    s0 = (s0 - s5); /* 0x31230: vsub.f32 s0, s0, s5 */
    fn = s0 < s2; fz = s0 == s2; fv = (s0 != s0) || (s2 != s2); fc = s0 >= s2 || fv; /* 0x31234: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31238: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31242; } /* 0x3123c: bhs 0x31242 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1242> */
L3123e:
    s0 = s2; /* 0x3123e: vmov.f32 s0, s2 */
L31242:
    *(float *)(r5 + (36)) = s0; /* 0x31242: vstr s0, [r5, #36] */
    s0 = *(float *)(r5 + (4)); /* 0x31246: vldr s0, [r5, #4] */
    s19 = 2.000000e+00f; /* 0x3124a: vmov.f32 s19, #2.000000e+00 */
    s18 = 1.000000e+00f; /* 0x3124e: vmov.f32 s18, #1.000000e+00 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x31252: vcmp.f32 s0, s1 */
    r6 = (uintptr_t)((uint8_t *)state + 404); /* 0x31256: ldr r6, [pc, #0x340] */
    n = fn; z = fz; c = fc; v = fv; /* 0x31258: vmrs APSR_nzcv, fpscr */
    r7 = (uintptr_t)((uint8_t *)state + 84); /* 0x3125c: ldr r7, [pc, #0x33c] */
    if (z) { goto L31314; } /* 0x3125e: beq 0x31314 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1314> */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x31260: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31264: vmrs APSR_nzcv, fpscr */
    s2 = s3; /* 0x31268: vmov.f32 s2, s3 */
    if (z || n != v) { goto L31280; } /* 0x3126c: ble 0x31280 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1280> */
    s0 = (s0 + s2); /* 0x3126e: vadd.f32 s0, s0, s2 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x31272: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31276: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31290; } /* 0x3127a: ble 0x31290 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1290> */
    goto L31e3c; /* 0x3127c: b.w 0x31e3c <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1e3c> */
L31280:
    s0 = (s0 - s2); /* 0x31280: vsub.f32 s0, s0, s2 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x31284: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31288: vmrs APSR_nzcv, fpscr */
    if (!c) { goto L31e3c; } /* 0x3128c: blo.w 0x31e3c <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1e3c> */
L31290:
    *(float *)(r5 + (4)) = s0; /* 0x31290: vstr s0, [r5, #4] */
    s5 = 0x1.eb44940000000p-1f; /* 0x31294: vldr s5, [pc, #776] */
    s10 = 0x1.5f5ffc0000000p-3f; /* 0x31298: vldr s10, [pc, #776] */
    s2 = -2.000000e+00f; /* 0x3129c: vmov.f32 s2, #-2.000000e+00 */
    s6 = 0x1.0a5db00000000p+0f; /* 0x312a0: vldr s6, [pc, #772] */
    s12 = 0x1.203ff60000000p+0f; /* 0x312a4: vldr s12, [pc, #772] */
    s11 = 0x1.bf80080000000p-1f; /* 0x312a8: vldr s11, [pc, #772] */
    s8 = 0x1.4e4dec0000000p-7f; /* 0x312ac: vldr s8, [pc, #772] */
    s9 = 0x1.4a7b180000000p-3f; /* 0x312b0: vldr s9, [pc, #772] */
    s1 = (s0 * s0); /* 0x312b4: vmul.f32 s1, s0, s0 */
    s7 = s1; /* 0x312b8: vmov.f32 s7, s1 */
    s2 = (s1 * s2); /* 0x312bc: vmul.f32 s2, s1, s2 */
    s7 = s7 - (s0 * s5); /* 0x312c0: vmls.f32 s7, s0, s5 */
    s5 = s1; /* 0x312c4: vmov.f32 s5, s1 */
    s5 = s5 - (s0 * s6); /* 0x312c8: vmls.f32 s5, s0, s6 */
    s6 = s1; /* 0x312cc: vmov.f32 s6, s1 */
    s1 = s1 - (s0 * s11); /* 0x312d0: vmls.f32 s1, s0, s11 */
    s7 = (s7 - s10); /* 0x312d4: vsub.f32 s7, s7, s10 */
    s6 = s6 - (s0 * s12); /* 0x312d8: vmls.f32 s6, s0, s12 */
    s2 = s2 + (s0 * s19); /* 0x312dc: vmla.f32 s2, s0, s19 */
    s5 = (s5 + s9); /* 0x312e0: vadd.f32 s5, s5, s9 */
    s0 = (s18 / s7); /* 0x312e4: vdiv.f32 s0, s18, s7 */
    s7 = (s2 - s8); /* 0x312e8: vsub.f32 s7, s2, s8 */
    s6 = (s6 * s0); /* 0x312ec: vmul.f32 s6, s6, s0 */
    s2 = (s2 * s0); /* 0x312f0: vmul.f32 s2, s2, s0 */
    s1 = (s1 * s0); /* 0x312f4: vmul.f32 s1, s1, s0 */
    s7 = (s7 * s0); /* 0x312f8: vmul.f32 s7, s7, s0 */
    *(float *)(r6 + (0)) = s6; /* 0x312fc: vstr s6, [r6] */
    s0 = (s5 * s0); /* 0x31300: vmul.f32 s0, s5, s0 */
    *(float *)(r6 + (4)) = s2; /* 0x31304: vstr s2, [r6, #4] */
    *(float *)(r6 + (8)) = s1; /* 0x31308: vstr s1, [r6, #8] */
    *(float *)(r7 + (0)) = s7; /* 0x3130c: vstr s7, [r7] */
    *(float *)(r7 + (4)) = s0; /* 0x31310: vstr s0, [r7, #4] */
L31314:
    s0 = *(float *)(r5 + (12)); /* 0x31314: vldr s0, [r5, #12] */
    r11 = (uintptr_t)((uint8_t *)state + 100); /* 0x31318: ldr.w r11, [pc, #0x2a0] */
    fn = s0 < s4; fz = s0 == s4; fv = (s0 != s0) || (s4 != s4); fc = s0 >= s4 || fv; /* 0x3131c: vcmp.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31320: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31394; } /* 0x31324: beq 0x31394 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1394> */
    fn = s4 < s0; fz = s4 == s0; fv = (s4 != s4) || (s0 != s0); fc = s4 >= s0 || fv; /* 0x31326: vcmpe.f32 s4, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3132a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31342; } /* 0x3132e: ble 0x31342 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1342> */
    s1 = (s0 + s3); /* 0x31330: vadd.f32 s1, s0, s3 */
    fn = s1 < s4; fz = s1 == s4; fv = (s1 != s1) || (s4 != s4); fc = s1 >= s4 || fv; /* 0x31334: vcmpe.f32 s1, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31338: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31352; } /* 0x3133c: ble 0x31352 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1352> */
    goto L31e44; /* 0x3133e: b.w 0x31e44 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1e44> */
L31342:
    s1 = (s0 - s3); /* 0x31342: vsub.f32 s1, s0, s3 */
    fn = s1 < s4; fz = s1 == s4; fv = (s1 != s1) || (s4 != s4); fc = s1 >= s4 || fv; /* 0x31346: vcmpe.f32 s1, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3134a: vmrs APSR_nzcv, fpscr */
    if (!c) { goto L31e44; } /* 0x3134e: blo.w 0x31e44 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1e44> */
L31352:
    *(float *)(r5 + (12)) = s1; /* 0x31352: vstr s1, [r5, #12] */
    s2 = 0x1.2714000000000p+14f; /* 0x31356: vldr s2, [pc, #616] */
    s0 = 0x1.3880000000000p+14f; /* 0x3135a: vldr s0, [pc, #616] */
    s0 = s0 - (s1 * s2); /* 0x3135e: vmls.f32 s0, s1, s2 */
    s2 = 0x1.921fb60000000p+1f; /* 0x31362: vldr s2, [pc, #612] */
    s1 = 0x1.7c6f8c0000000p-16f; /* 0x31366: vldr s1, [pc, #612] */
    s0 = (s0 * s2); /* 0x3136a: vmul.f32 s0, s0, s2 */
    s0 = (s0 * s1); /* 0x3136e: vmul.f32 s0, s0, s1 */
    s0 = stock_lfo_tan(s0); /* 0x31372: bl 0x304b0 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x4b0> */
    s2 = (s0 - s18); /* 0x31376: vsub.f32 s2, s0, s18 */
    s1 = (s0 + s18); /* 0x3137a: vadd.f32 s1, s0, s18 */
    r0 = (uintptr_t)((uint8_t *)state + 40); /* 0x3137e: ldr r0, [pc, #0x250] */
    s3 = (s2 / s1); /* 0x31380: vdiv.f32 s3, s2, s1 */
    s2 = (s0 / s1); /* 0x31384: vdiv.f32 s2, s0, s1 */
    *(float *)(r11 + (0)) = s2; /* 0x31388: vstr s2, [r11] */
    *(float *)(r11 + (4)) = s2; /* 0x3138c: vstr s2, [r11, #4] */
    *(float *)(r0 + (0)) = s3; /* 0x31390: vstr s3, [r0] */
L31394:
    flags_sub(r8, 0x0, &n, &z, &c, &v); /* 0x31394: cmp.w r8, #0x0 */
    r4 = 0x0; /* 0x31398: mov.w r4, #0x0 */
    if (!z && n == v) { s20 = 0x1.0624de0000000p-11f; } /* 0x3139e: vldrgt s20, [pc, #564] */
    if (!z && n == v) { s21 = 0x1.eb851e0000000p-6f; } /* 0x313a2: vldrgt s21, [pc, #564] */
    if (z || n != v) { return; } /* 0x313aa: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
L313b0:
    r0 = *(uint8_t *)(r10 + (0)); /* 0x313b0: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x313b4: cmp r0, #0x0 */
    if (z) { goto L31e2a; } /* 0x313b6: beq.w 0x31e2a <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1e2a> */
    s1 = *(float *)(r5 + (20)); /* 0x313ba: vldr s1, [r5, #20] */
    s0 = *(float *)(r5 + (16)); /* 0x313be: vldr s0, [r5, #16] */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x313c2: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x313c6: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L313de; } /* 0x313ca: bne 0x313de <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x13de> */
    s3 = *(float *)(r5 + (28)); /* 0x313cc: vldr s3, [r5, #28] */
    s2 = *(float *)(r5 + (24)); /* 0x313d0: vldr s2, [r5, #24] */
    fn = s3 < s2; fz = s3 == s2; fv = (s3 != s3) || (s2 != s2); fc = s3 >= s2 || fv; /* 0x313d4: vcmp.f32 s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x313d8: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3145e; } /* 0x313dc: beq 0x3145e <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x145e> */
L313de:
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x313de: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x313e2: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31410; } /* 0x313e6: beq 0x31410 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1410> */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x313e8: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x313ec: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31402; } /* 0x313f0: ble 0x31402 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1402> */
    s1 = (s1 + s20); /* 0x313f2: vadd.f32 s1, s1, s20 */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x313f6: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x313fa: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31414; } /* 0x313fe: ble 0x31414 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1414> */
    goto L31410; /* 0x31400: b 0x31410 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1410> */
L31402:
    s1 = (s1 - s20); /* 0x31402: vsub.f32 s1, s1, s20 */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x31406: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3140a: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31414; } /* 0x3140e: bhs 0x31414 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1414> */
L31410:
    s1 = s0; /* 0x31410: vmov.f32 s1, s0 */
L31414:
    *(float *)(r5 + (20)) = s1; /* 0x31414: vstr s1, [r5, #20] */
    s0 = *(float *)(r5 + (28)); /* 0x31418: vldr s0, [r5, #28] */
    s1 = *(float *)(r5 + (24)); /* 0x3141c: vldr s1, [r5, #24] */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x31420: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31424: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31452; } /* 0x31428: beq 0x31452 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1452> */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x3142a: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3142e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31444; } /* 0x31432: ble 0x31444 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1444> */
    s0 = (s0 + s20); /* 0x31434: vadd.f32 s0, s0, s20 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x31438: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3143c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31456; } /* 0x31440: ble 0x31456 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1456> */
    goto L31452; /* 0x31442: b 0x31452 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1452> */
L31444:
    s0 = (s0 - s20); /* 0x31444: vsub.f32 s0, s0, s20 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x31448: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3144c: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31456; } /* 0x31450: bhs 0x31456 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1456> */
L31452:
    s0 = s1; /* 0x31452: vmov.f32 s0, s1 */
L31456:
    *(float *)(r5 + (28)) = s0; /* 0x31456: vstr s0, [r5, #28] */
    update_tone(); /* 0x3145a: bl 0x31ea4 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1ea4> */
L3145e:
    r7 = r9 + ((r4 << 2)); /* 0x3145e: add.w r7, r9, r4, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 272); /* 0x31462: ldr r0, [pc, #0x178] */
    s0 = *(float *)(r7 + (0)); /* 0x31464: vldr s0, [r7] */
    s2 = (s0 * s21); /* 0x31468: vmul.f32 s2, s0, s21 */
    *(float *)(r0 + (0)) = s2; /* 0x3146c: vstr s2, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31470: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x31472: vldr s0, [r0] */
    s1 = *(float *)(r0 + (4)); /* 0x31476: vldr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x3147a: adds r0, #0xc */
    s0 = (s2 * s0); /* 0x3147c: vmul.f32 s0, s2, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x31480: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31484: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31488: subs r0, #0xc */
    s0 = s0 + (s3 * s1); /* 0x3148a: vmla.f32 s0, s3, s1 */
    s5 = *(float *)(r0 + (8)); /* 0x3148e: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 52); /* 0x31492: ldr r0, [pc, #0x14c] */
    s6 = *(float *)(r0 + (0)); /* 0x31494: vldr s6, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 284); /* 0x31498: ldr r0, [pc, #0x148] */
    s0 = s0 + (s4 * s5); /* 0x3149a: vmla.f32 s0, s4, s5 */
    s1 = *(float *)(r0 + (4)); /* 0x3149e: vldr s1, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x314a2: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 52); /* 0x314a6: ldr r0, [pc, #0x138] */
    s0 = s0 - (s1 * s6); /* 0x314a8: vmls.f32 s0, s1, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x314ac: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 284); /* 0x314b0: ldr r0, [pc, #0x130] */
    s0 = s0 - (s4 * s5); /* 0x314b2: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x314b6: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x314ba: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x314bc: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x314c0: vstr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x314c4: adds r0, #0xc */
    *(float *)(r0 + (8)) = s1; /* 0x314c6: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x314ca: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x314ce: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x314d0: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x314d4: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x314d6: vldr s1, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x314da: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x314de: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x314e0: vmul.f32 s1, s0, s1 */
    s2 = *(float *)(r0 + (4)); /* 0x314e4: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x314e8: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x314ec: subs r0, #0xc */
    s1 = s1 + (s2 * s3); /* 0x314ee: vmla.f32 s1, s2, s3 */
    s5 = *(float *)(r0 + (8)); /* 0x314f2: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 60); /* 0x314f6: ldr r0, [pc, #0xf0] */
    s6 = *(float *)(r0 + (0)); /* 0x314f8: vldr s6, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 320); /* 0x314fc: ldr r0, [pc, #0xec] */
    s1 = s1 + (s4 * s5); /* 0x314fe: vmla.f32 s1, s4, s5 */
    s3 = *(float *)(r0 + (4)); /* 0x31502: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31506: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 60); /* 0x3150a: ldr r0, [pc, #0xdc] */
    s1 = s1 - (s3 * s6); /* 0x3150c: vmls.f32 s1, s3, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31510: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 320); /* 0x31514: ldr r0, [pc, #0xd4] */
    s1 = s1 - (s4 * s5); /* 0x31516: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x3151a: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3151e: subs r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31520: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31524: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31528: adds r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x3152a: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x3152e: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31532: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x31534: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31538: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x3153a: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x3153e: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31542: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x31544: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x31548: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x3154c: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31550: subs r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x31552: vmla.f32 s0, s3, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x31556: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x3155a: ldr r0, [pc, #0x94] */
    s6 = *(float *)(r0 + (0)); /* 0x3155c: vldr s6, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 356); /* 0x31560: ldr r0, [pc, #0x90] */
    s0 = s0 + (s4 * s5); /* 0x31562: vmla.f32 s0, s4, s5 */
    s2 = *(float *)(r0 + (4)); /* 0x31566: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x3156a: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x3156e: ldr r0, [pc, #0x80] */
    s0 = s0 - (s2 * s6); /* 0x31570: vmls.f32 s0, s2, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31574: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 356); /* 0x31578: ldr r0, [pc, #0x78] */
    s0 = s0 - (s4 * s5); /* 0x3157a: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x3157e: vstr s0, [r0] */
    goto L315f8; /* 0x31582: b 0x315f8 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x15f8> */
L315f8:
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x315f8: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x315fa: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x315fe: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31602: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31604: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31608: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x3160c: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x3160e: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31612: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x31614: vldr s1, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x31618: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x3161c: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x3161e: vmul.f32 s1, s0, s1 */
    s2 = *(float *)(r0 + (4)); /* 0x31622: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31626: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3162a: subs r0, #0xc */
    s1 = s1 + (s2 * s3); /* 0x3162c: vmla.f32 s1, s2, s3 */
    s6 = *(float *)(r0 + (8)); /* 0x31630: vldr s6, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x31634: ldr r0, [pc, #0x3f8] */
    s5 = *(float *)(r0 + (0)); /* 0x31636: vldr s5, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 392); /* 0x3163a: ldr r0, [pc, #0x3f8] */
    s1 = s1 + (s4 * s6); /* 0x3163c: vmla.f32 s1, s4, s6 */
    s3 = *(float *)(r0 + (4)); /* 0x31640: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31644: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x31648: ldr r0, [pc, #0x3e4] */
    s1 = s1 - (s3 * s5); /* 0x3164a: vmls.f32 s1, s3, s5 */
    s6 = *(float *)(r0 + (4)); /* 0x3164e: vldr s6, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 392); /* 0x31652: ldr r0, [pc, #0x3e0] */
    s1 = s1 - (s4 * s6); /* 0x31654: vmls.f32 s1, s4, s6 */
    *(float *)(r0 + (0)) = s1; /* 0x31658: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3165c: subs r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x3165e: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31662: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31666: adds r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31668: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x3166c: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31670: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x31672: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31676: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x31678: vldr s0, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x3167c: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31680: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x31682: vmul.f32 s0, s1, s0 */
    s2 = *(float *)(r0 + (4)); /* 0x31686: vldr s2, [r0, #4] */
    r1 = r0 + (0xc); /* 0x3168a: add.w r1, r0, #0xc */
    r0 = (uintptr_t)((uint8_t *)state + 84); /* 0x3168e: ldr r0, [pc, #0x3a8] */
    r2 = r1 - (0xc); /* 0x31690: sub.w r2, r1, #0xc */
    s0 = s0 + (s2 * s3); /* 0x31694: vmla.f32 s0, s2, s3 */
    s4 = *(float *)(r2 + (8)); /* 0x31698: vldr s4, [r2, #8] */
    r2 = r1 - (0x18); /* 0x3169c: sub.w r2, r1, #0x18 */
    s6 = *(float *)(r0 + (0)); /* 0x316a0: vldr s6, [r0] */
    s5 = *(float *)(r2 + (8)); /* 0x316a4: vldr s5, [r2, #8] */
    s3 = *(float *)(r1 + (4)); /* 0x316a8: vldr s3, [r1, #4] */
    r2 = r1 + (0x18); /* 0x316ac: add.w r2, r1, #0x18 */
    s0 = s0 + (s4 * s5); /* 0x316b0: vmla.f32 s0, s4, s5 */
    s5 = *(float *)(r0 + (4)); /* 0x316b4: vldr s5, [r0, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x316b8: vldr s4, [r1, #8] */
    r0 = r1 + (0xc); /* 0x316bc: add.w r0, r1, #0xc */
    r3 = r0 - (0x18); /* 0x316c0: sub.w r3, r0, #0x18 */
    s0 = s0 - (s3 * s6); /* 0x316c4: vmls.f32 s0, s3, s6 */
    s0 = s0 - (s4 * s5); /* 0x316c8: vmls.f32 s0, s4, s5 */
    *(float *)(r1 + (0)) = s0; /* 0x316cc: vstr s0, [r1] */
    *(float *)(r3 + (8)) = s2; /* 0x316d0: vstr s2, [r3, #8] */
    *(float *)(r3 + (4)) = s1; /* 0x316d4: vstr s1, [r3, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x316d8: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x316dc: vstr s0, [r1, #4] */
    *(float *)(r2 + (0)) = s0; /* 0x316e0: vstr s0, [r2] */
    s1 = *(float *)(r0 + (0)); /* 0x316e4: vldr s1, [r0] */
    r1 = (uintptr_t)((uint8_t *)state + 92); /* 0x316e8: ldr r1, [pc, #0x350] */
    r3 = r0 + (0x18); /* 0x316ea: add.w r3, r0, #0x18 */
    s2 = *(float *)(r0 + (4)); /* 0x316ee: vldr s2, [r0, #4] */
    s1 = (s0 * s1); /* 0x316f2: vmul.f32 s1, s0, s1 */
    s3 = *(float *)(r2 + (4)); /* 0x316f6: vldr s3, [r2, #4] */
    s5 = *(float *)(r0 + (8)); /* 0x316fa: vldr s5, [r0, #8] */
    s4 = *(float *)(r2 + (8)); /* 0x316fe: vldr s4, [r2, #8] */
    s1 = s1 + (s3 * s2); /* 0x31702: vmla.f32 s1, s3, s2 */
    s6 = *(float *)(r1 + (0)); /* 0x31706: vldr s6, [r1] */
    s2 = *(float *)(r3 + (4)); /* 0x3170a: vldr s2, [r3, #4] */
    flags_add(r0, 0x40, &n, &z, &c, &v); r0 = r0 + (0x40); /* 0x3170e: adds r0, #0x40 */
    s1 = s1 + (s4 * s5); /* 0x31710: vmla.f32 s1, s4, s5 */
    s5 = *(float *)(r1 + (4)); /* 0x31714: vldr s5, [r1, #4] */
    s4 = *(float *)(r3 + (8)); /* 0x31718: vldr s4, [r3, #8] */
    r1 = r0 - (0x1c); /* 0x3171c: sub.w r1, r0, #0x1c */
    s1 = s1 - (s2 * s6); /* 0x31720: vmls.f32 s1, s2, s6 */
    s1 = s1 - (s4 * s5); /* 0x31724: vmls.f32 s1, s4, s5 */
    *(float *)(r3 + (0)) = s1; /* 0x31728: vstr s1, [r3] */
    *(float *)(r2 + (8)) = s3; /* 0x3172c: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x31730: vstr s0, [r2, #4] */
    *(float *)(r3 + (8)) = s2; /* 0x31734: vstr s2, [r3, #8] */
    *(float *)(r3 + (4)) = s1; /* 0x31738: vstr s1, [r3, #4] */
    *(float *)(r0 + (0)) = s1; /* 0x3173c: vstr s1, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x31740: vldr s0, [r1] */
    s3 = *(float *)(r1 + (4)); /* 0x31744: vldr s3, [r1, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x31748: vldr s2, [r0, #4] */
    s0 = (s1 * s0); /* 0x3174c: vmul.f32 s0, s1, s0 */
    s4 = *(float *)(r1 + (8)); /* 0x31750: vldr s4, [r1, #8] */
    s5 = *(float *)(r1 + (12)); /* 0x31754: vldr s5, [r1, #12] */
    r1 = r0 + (0x10); /* 0x31758: add.w r1, r0, #0x10 */
    s0 = s0 + (s2 * s3); /* 0x3175c: vmla.f32 s0, s2, s3 */
    s3 = *(float *)(r0 + (8)); /* 0x31760: vldr s3, [r0, #8] */
    r2 = r0 - (0xc); /* 0x31764: sub.w r2, r0, #0xc */
    s6 = *(float *)(r2 + (4)); /* 0x31768: vldr s6, [r2, #4] */
    s7 = *(float *)(r2 + (8)); /* 0x3176c: vldr s7, [r2, #8] */
    s0 = s0 + (s3 * s4); /* 0x31770: vmla.f32 s0, s3, s4 */
    s4 = *(float *)(r0 + (12)); /* 0x31774: vldr s4, [r0, #12] */
    s0 = s0 + (s4 * s5); /* 0x31778: vmla.f32 s0, s4, s5 */
    s5 = *(float *)(r2 + (0)); /* 0x3177c: vldr s5, [r2] */
    s4 = *(float *)(r1 + (4)); /* 0x31780: vldr s4, [r1, #4] */
    s0 = s0 - (s4 * s5); /* 0x31784: vmls.f32 s0, s4, s5 */
    s5 = *(float *)(r1 + (8)); /* 0x31788: vldr s5, [r1, #8] */
    s0 = s0 - (s5 * s6); /* 0x3178c: vmls.f32 s0, s5, s6 */
    s6 = *(float *)(r1 + (12)); /* 0x31790: vldr s6, [r1, #12] */
    s0 = s0 - (s6 * s7); /* 0x31794: vmls.f32 s0, s6, s7 */
    *(float *)(r1 + (0)) = s0; /* 0x31798: vstr s0, [r1] */
    *(float *)(r0 + (12)) = s3; /* 0x3179c: vstr s3, [r0, #12] */
    *(float *)(r0 + (8)) = s2; /* 0x317a0: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x317a4: vstr s1, [r0, #4] */
    *(float *)(r1 + (12)) = s5; /* 0x317a8: vstr s5, [r1, #12] */
    *(float *)(r1 + (8)) = s4; /* 0x317ac: vstr s4, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x317b0: vstr s0, [r1, #4] */
    *(float *)(r5 + (48)) = s0; /* 0x317b4: vstr s0, [r5, #48] */
    s1 = *(float *)(r5 + (44)); /* 0x317b8: vldr s1, [r5, #44] */
    s16 = 0x0.0p+0f; /* 0x317bc: vldr s16, [pc, #640] */
    s2 = 3.000000e+00f; /* 0x317c0: vmov.f32 s2, #3.000000e+00 */
    s3 = (s0 - s1); /* 0x317c4: vsub.f32 s3, s0, s1 */
    s22 = s1; /* 0x317c8: vmov.f32 s22, s1 */
    s17 = s1; /* 0x317cc: vmov.f32 s17, s1 */
    fn = s1 < 0.0f; fz = s1 == 0.0f; fv = (s1 != s1) || (0.0f != 0.0f); fc = s1 >= 0.0f || fv; /* 0x317d0: vcmpe.f32 s1, #0 */
    s0 = (s3 / s2); /* 0x317d4: vdiv.f32 s0, s3, s2 */
    s23 = 4.000000e+00f; /* 0x317d8: vmov.f32 s23, #4.000000e+00 */
    s22 = s22 + (s0 * s19); /* 0x317dc: vmla.f32 s22, s0, s19 */
    s17 = s17 + (s0 * s2); /* 0x317e0: vmla.f32 s17, s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x317e4: vmrs APSR_nzcv, fpscr */
    s25 = (s1 + s0); /* 0x317e8: vadd.f32 s25, s1, s0 */
    if (z || n != v) { goto L31800; } /* 0x317ec: ble 0x31800 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1800> */
    s0 = -4.000000e+00f; /* 0x317ee: vmov.f32 s0, #-4.000000e+00 */
    s0 = (s1 * s0); /* 0x317f2: vmul.f32 s0, s1, s0 */
    s0 = stock_exp(s0); /* 0x317f6: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x2c8> */
    s24 = (s18 - s0); /* 0x317fa: vsub.f32 s24, s18, s0 */
    goto L3180c; /* 0x317fe: b 0x3180c <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x180c> */
L31800:
    s0 = (s1 * s23); /* 0x31800: vmul.f32 s0, s1, s23 */
    s0 = stock_exp(s0); /* 0x31804: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x2c8> */
    s24 = (s0 - s18); /* 0x31808: vsub.f32 s24, s0, s18 */
L3180c:
    fn = s25 < 0.0f; fz = s25 == 0.0f; fv = (s25 != s25) || (0.0f != 0.0f); fc = s25 >= 0.0f || fv; /* 0x3180c: vcmpe.f32 s25, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31810: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31828; } /* 0x31814: ble 0x31828 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1828> */
    s0 = -4.000000e+00f; /* 0x31816: vmov.f32 s0, #-4.000000e+00 */
    s0 = (s25 * s0); /* 0x3181a: vmul.f32 s0, s25, s0 */
    s0 = stock_exp(s0); /* 0x3181e: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x2c8> */
    s25 = (s18 - s0); /* 0x31822: vsub.f32 s25, s18, s0 */
    goto L31834; /* 0x31826: b 0x31834 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1834> */
L31828:
    s0 = (s25 * s23); /* 0x31828: vmul.f32 s0, s25, s23 */
    s0 = stock_exp(s0); /* 0x3182c: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x2c8> */
    s25 = (s0 - s18); /* 0x31830: vsub.f32 s25, s0, s18 */
L31834:
    fn = s22 < 0.0f; fz = s22 == 0.0f; fv = (s22 != s22) || (0.0f != 0.0f); fc = s22 >= 0.0f || fv; /* 0x31834: vcmpe.f32 s22, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31838: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31850; } /* 0x3183c: ble 0x31850 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1850> */
    s0 = -4.000000e+00f; /* 0x3183e: vmov.f32 s0, #-4.000000e+00 */
    s0 = (s22 * s0); /* 0x31842: vmul.f32 s0, s22, s0 */
    s0 = stock_exp(s0); /* 0x31846: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x2c8> */
    s22 = (s18 - s0); /* 0x3184a: vsub.f32 s22, s18, s0 */
    goto L3185c; /* 0x3184e: b 0x3185c <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x185c> */
L31850:
    s0 = (s22 * s23); /* 0x31850: vmul.f32 s0, s22, s23 */
    s0 = stock_exp(s0); /* 0x31854: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x2c8> */
    s22 = (s0 - s18); /* 0x31858: vsub.f32 s22, s0, s18 */
L3185c:
    fn = s17 < 0.0f; fz = s17 == 0.0f; fv = (s17 != s17) || (0.0f != 0.0f); fc = s17 >= 0.0f || fv; /* 0x3185c: vcmpe.f32 s17, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31860: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31878; } /* 0x31864: ble 0x31878 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1878> */
    s0 = -4.000000e+00f; /* 0x31866: vmov.f32 s0, #-4.000000e+00 */
    s0 = (s17 * s0); /* 0x3186a: vmul.f32 s0, s17, s0 */
    s0 = stock_exp(s0); /* 0x3186e: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x2c8> */
    s17 = (s18 - s0); /* 0x31872: vsub.f32 s17, s18, s0 */
    goto L31884; /* 0x31876: b 0x31884 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1884> */
L31878:
    s0 = (s17 * s23); /* 0x31878: vmul.f32 s0, s17, s23 */
    s0 = stock_exp(s0); /* 0x3187c: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x2c8> */
    s17 = (s0 - s18); /* 0x31880: vsub.f32 s17, s0, s18 */
L31884:
    r1 = (uintptr_t)((uint8_t *)state + 1148); /* 0x31884: ldr r1, [pc, #0x1bc] */
    r2 = 0x90; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x31886: movs r2, #0x90 */
    r6 = r1; /* 0x31888: mov r6, r1 */
    r0 = r6 + (0x10); /* 0x3188a: add.w r0, r6, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x3188e: bl 0x300b2 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0xb2> */
    *(float *)(r6 + (12)) = s24; /* 0x31892: vstr s24, [r6, #12] */
    *(float *)(r6 + (8)) = s25; /* 0x31896: vstr s25, [r6, #8] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 1028); /* 0x3189a: ldr r3, [pc, #0x1ac] */
    r0 = 0x27; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x3189c: movs r0, #0x27 */
    *(float *)(r6 + (4)) = s22; /* 0x3189e: vstr s22, [r6, #4] */
    *(float *)(r6 + (0)) = s17; /* 0x318a2: vstr s17, [r6] */
L318a8:
    r1 = r3 + ((r0 << 2)); /* 0x318a8: add.w r1, r3, r0, lsl #2 */
    r2 = r6 + ((r0 << 2)); /* 0x318ac: add.w r2, r6, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x318b0: vldr s2, [r1] */
    s3 = *(float *)(r2 + (0)); /* 0x318b4: vldr s3, [r2] */
    s0 = *(float *)(r1 + (-4)); /* 0x318b8: vldr s0, [r1, #-4] */
    s1 = *(float *)(r2 + (-4)); /* 0x318bc: vldr s1, [r2, #-4] */
    s16 = s16 + (s2 * s3); /* 0x318c0: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x318c4: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x318c6: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x318ca: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L318a8; } /* 0x318ce: bgt 0x318a8 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x18a8> */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x318d0: ldr r0, [pc, #0x178] */
    s0 = *(float *)(r5 + (48)); /* 0x318d2: vldr s0, [r5, #48] */
    *(float *)(r0 + (44)) = s0; /* 0x318d6: vstr s0, [r0, #44] */
    flags_add(r0, 0x6c, &n, &z, &c, &v); r0 = r0 + (0x6c); /* 0x318da: adds r0, #0x6c */
    *(float *)(r0 + (0)) = s16; /* 0x318dc: vstr s16, [r0] */
    s0 = *(float *)(r11 + (0)); /* 0x318e0: vldr s0, [r11] */
    s1 = *(float *)(r0 + (4)); /* 0x318e4: vldr s1, [r0, #4] */
    flags_sub(r0, 0x8, &n, &z, &c, &v); r0 = r0 - (0x8); /* 0x318e8: subs r0, #0x8 */
    s0 = (s16 * s0); /* 0x318ea: vmul.f32 s0, s16, s0 */
    s2 = *(float *)(r0 + (4)); /* 0x318ee: vldr s2, [r0, #4] */
    flags_add(r0, 0x10, &n, &z, &c, &v); r0 = r0 + (0x10); /* 0x318f2: adds r0, #0x10 */
    s3 = *(float *)(r0 + (4)); /* 0x318f4: vldr s3, [r0, #4] */
    s0 = s0 + (s1 * s2); /* 0x318f8: vmla.f32 s0, s1, s2 */
    flags_sub(r0, 0x4c, &n, &z, &c, &v); r0 = r0 - (0x4c); /* 0x318fc: subs r0, #0x4c */
    s4 = *(float *)(r0 + (0)); /* 0x318fe: vldr s4, [r0] */
    flags_add(r0, 0x4c, &n, &z, &c, &v); r0 = r0 + (0x4c); /* 0x31902: adds r0, #0x4c */
    s0 = s0 - (s3 * s4); /* 0x31904: vmls.f32 s0, s3, s4 */
    *(float *)(r0 + (0)) = s0; /* 0x31908: vstr s0, [r0] */
    flags_sub(r0, 0x8, &n, &z, &c, &v); r0 = r0 - (0x8); /* 0x3190c: subs r0, #0x8 */
    *(float *)(r0 + (4)) = s16; /* 0x3190e: vstr s16, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x31912: adds r0, #0x8 */
    *(float *)(r0 + (4)) = s0; /* 0x31914: vstr s0, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x31918: adds r0, #0x8 */
    s3 = *(float *)(r0 + (4)); /* 0x3191a: vldr s3, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 548); /* 0x3191e: ldr r0, [pc, #0x130] */
    s1 = *(float *)(r0 + (8)); /* 0x31920: vldr s1, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 124); /* 0x31924: ldr r0, [pc, #0x12c] */
    s0 = s0 - (s3 * s1); /* 0x31926: vmls.f32 s0, s3, s1 */
    s4 = *(float *)(r0 + (0)); /* 0x3192a: vldr s4, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 548); /* 0x3192e: ldr r0, [pc, #0x120] */
    s2 = *(float *)(r0 + (4)); /* 0x31930: vldr s2, [r0, #4] */
    s0 = s0 - (s4 * s2); /* 0x31934: vmls.f32 s0, s4, s2 */
    *(float *)(r0 + (0)) = s0; /* 0x31938: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3193c: subs r0, #0xc */
    s4 = *(float *)(r0 + (8)); /* 0x3193e: vldr s4, [r0, #8] */
    s3 = *(float *)(r0 + (4)); /* 0x31942: vldr s3, [r0, #4] */
    s5 = *(float *)(r0 + (0)); /* 0x31946: vldr s5, [r0] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x3194a: adds r0, #0xc */
    s1 = (s4 * s1); /* 0x3194c: vmul.f32 s1, s4, s1 */
    *(float *)(r0 + (8)) = s2; /* 0x31950: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31954: vstr s0, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 132); /* 0x31958: ldr r0, [pc, #0xfc] */
    s1 = s1 + (s3 * s2); /* 0x3195a: vmla.f32 s1, s3, s2 */
    s4 = *(float *)(r0 + (4)); /* 0x3195e: vldr s4, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 584); /* 0x31962: ldr r0, [pc, #0xf8] */
    s1 = s1 + (s5 * s0); /* 0x31964: vmla.f32 s1, s5, s0 */
    s3 = *(float *)(r0 + (8)); /* 0x31968: vldr s3, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 132); /* 0x3196c: ldr r0, [pc, #0xe8] */
    s0 = *(float *)(r0 + (0)); /* 0x3196e: vldr s0, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 584); /* 0x31972: ldr r0, [pc, #0xe8] */
    s1 = s1 - (s4 * s3); /* 0x31974: vmls.f32 s1, s4, s3 */
    s2 = *(float *)(r0 + (4)); /* 0x31978: vldr s2, [r0, #4] */
    s1 = s1 - (s0 * s2); /* 0x3197c: vmls.f32 s1, s0, s2 */
    *(float *)(r0 + (0)) = s1; /* 0x31980: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31984: subs r0, #0xc */
    s0 = *(float *)(r0 + (8)); /* 0x31986: vldr s0, [r0, #8] */
    s4 = *(float *)(r0 + (4)); /* 0x3198a: vldr s4, [r0, #4] */
    s0 = (s0 * s3); /* 0x3198e: vmul.f32 s0, s0, s3 */
    s3 = *(float *)(r0 + (0)); /* 0x31992: vldr s3, [r0] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31996: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31998: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x3199c: vstr s1, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 140); /* 0x319a0: ldr r0, [pc, #0xbc] */
    s0 = s0 + (s4 * s2); /* 0x319a2: vmla.f32 s0, s4, s2 */
    s4 = *(float *)(r0 + (4)); /* 0x319a6: vldr s4, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 620); /* 0x319aa: ldr r0, [pc, #0xb8] */
    s0 = s0 + (s3 * s1); /* 0x319ac: vmla.f32 s0, s3, s1 */
    s2 = *(float *)(r0 + (8)); /* 0x319b0: vldr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 140); /* 0x319b4: ldr r0, [pc, #0xa8] */
    s1 = *(float *)(r0 + (0)); /* 0x319b6: vldr s1, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 620); /* 0x319ba: ldr r0, [pc, #0xa8] */
    s0 = s0 - (s4 * s2); /* 0x319bc: vmls.f32 s0, s4, s2 */
    s3 = *(float *)(r0 + (4)); /* 0x319c0: vldr s3, [r0, #4] */
    s0 = s0 - (s1 * s3); /* 0x319c4: vmls.f32 s0, s1, s3 */
    *(float *)(r0 + (0)) = s0; /* 0x319c8: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x319cc: subs r0, #0xc */
    s1 = *(float *)(r0 + (8)); /* 0x319ce: vldr s1, [r0, #8] */
    s5 = *(float *)(r0 + (4)); /* 0x319d2: vldr s5, [r0, #4] */
    s4 = *(float *)(r0 + (0)); /* 0x319d6: vldr s4, [r0] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x319da: adds r0, #0xc */
    s1 = (s1 * s2); /* 0x319dc: vmul.f32 s1, s1, s2 */
    *(float *)(r0 + (8)) = s3; /* 0x319e0: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x319e4: vstr s0, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 148); /* 0x319e8: ldr r0, [pc, #0x7c] */
    s1 = s1 + (s5 * s3); /* 0x319ea: vmla.f32 s1, s5, s3 */
    s3 = *(float *)(r0 + (4)); /* 0x319ee: vldr s3, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 656); /* 0x319f2: ldr r0, [pc, #0x78] */
    s1 = s1 + (s4 * s0); /* 0x319f4: vmla.f32 s1, s4, s0 */
    s2 = *(float *)(r0 + (8)); /* 0x319f8: vldr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 148); /* 0x319fc: ldr r0, [pc, #0x68] */
    s4 = *(float *)(r0 + (0)); /* 0x319fe: vldr s4, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 656); /* 0x31a02: ldr r0, [pc, #0x68] */
    s1 = s1 - (s3 * s2); /* 0x31a04: vmls.f32 s1, s3, s2 */
    s0 = *(float *)(r0 + (4)); /* 0x31a08: vldr s0, [r0, #4] */
    s1 = s1 - (s4 * s0); /* 0x31a0c: vmls.f32 s1, s4, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x31a10: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31a14: subs r0, #0xc */
    s3 = *(float *)(r0 + (8)); /* 0x31a16: vldr s3, [r0, #8] */
    s4 = *(float *)(r0 + (4)); /* 0x31a1a: vldr s4, [r0, #4] */
    s2 = (s3 * s2); /* 0x31a1e: vmul.f32 s2, s3, s2 */
    s3 = *(float *)(r0 + (0)); /* 0x31a22: vldr s3, [r0] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31a26: adds r0, #0xc */
    s2 = s2 + (s4 * s0); /* 0x31a28: vmla.f32 s2, s4, s0 */
    goto L31a70; /* 0x31a2c: b 0x31a70 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1a70> */
L31a70:
    *(float *)(r0 + (8)) = s0; /* 0x31a70: vstr s0, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31a74: vstr s1, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 156); /* 0x31a78: ldr r0, [pc, #0x3d0] */
    s2 = s2 + (s3 * s1); /* 0x31a7a: vmla.f32 s2, s3, s1 */
    s1 = *(float *)(r0 + (4)); /* 0x31a7e: vldr s1, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 692); /* 0x31a82: ldr r0, [pc, #0x3cc] */
    s0 = *(float *)(r0 + (8)); /* 0x31a84: vldr s0, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 156); /* 0x31a88: ldr r0, [pc, #0x3c0] */
    s2 = s2 - (s1 * s0); /* 0x31a8a: vmls.f32 s2, s1, s0 */
    s3 = *(float *)(r0 + (0)); /* 0x31a8e: vldr s3, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 692); /* 0x31a92: ldr r0, [pc, #0x3bc] */
    s1 = *(float *)(r0 + (4)); /* 0x31a94: vldr s1, [r0, #4] */
    s2 = s2 - (s3 * s1); /* 0x31a98: vmls.f32 s2, s3, s1 */
    *(float *)(r0 + (0)) = s2; /* 0x31a9c: vstr s2, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31aa0: subs r0, #0xc */
    s3 = *(float *)(r0 + (8)); /* 0x31aa2: vldr s3, [r0, #8] */
    s0 = (s3 * s0); /* 0x31aa6: vmul.f32 s0, s3, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x31aaa: vldr s3, [r0, #4] */
    s0 = s0 + (s3 * s1); /* 0x31aae: vmla.f32 s0, s3, s1 */
    s3 = *(float *)(r0 + (0)); /* 0x31ab2: vldr s3, [r0] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31ab6: adds r0, #0xc */
    *(float *)(r0 + (8)) = s1; /* 0x31ab8: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31abc: vstr s2, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 164); /* 0x31ac0: ldr r0, [pc, #0x390] */
    s0 = s0 + (s3 * s2); /* 0x31ac2: vmla.f32 s0, s3, s2 */
    s2 = *(float *)(r0 + (4)); /* 0x31ac6: vldr s2, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 728); /* 0x31aca: ldr r0, [pc, #0x38c] */
    s1 = *(float *)(r0 + (8)); /* 0x31acc: vldr s1, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 164); /* 0x31ad0: ldr r0, [pc, #0x380] */
    s0 = s0 - (s2 * s1); /* 0x31ad2: vmls.f32 s0, s2, s1 */
    s3 = *(float *)(r0 + (0)); /* 0x31ad6: vldr s3, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 728); /* 0x31ada: ldr r0, [pc, #0x37c] */
    s2 = *(float *)(r0 + (4)); /* 0x31adc: vldr s2, [r0, #4] */
    s0 = s0 - (s3 * s2); /* 0x31ae0: vmls.f32 s0, s3, s2 */
    *(float *)(r0 + (0)) = s0; /* 0x31ae4: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31ae8: subs r0, #0xc */
    s3 = *(float *)(r0 + (8)); /* 0x31aea: vldr s3, [r0, #8] */
    s1 = (s3 * s1); /* 0x31aee: vmul.f32 s1, s3, s1 */
    s3 = *(float *)(r0 + (4)); /* 0x31af2: vldr s3, [r0, #4] */
    s1 = s1 + (s3 * s2); /* 0x31af6: vmla.f32 s1, s3, s2 */
    s3 = *(float *)(r0 + (0)); /* 0x31afa: vldr s3, [r0] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31afe: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31b00: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31b04: vstr s0, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 172); /* 0x31b08: ldr r0, [pc, #0x350] */
    s1 = s1 + (s3 * s0); /* 0x31b0a: vmla.f32 s1, s3, s0 */
    s2 = *(float *)(r0 + (4)); /* 0x31b0e: vldr s2, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 764); /* 0x31b12: ldr r0, [pc, #0x34c] */
    s0 = *(float *)(r0 + (8)); /* 0x31b14: vldr s0, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 172); /* 0x31b18: ldr r0, [pc, #0x340] */
    s1 = s1 - (s2 * s0); /* 0x31b1a: vmls.f32 s1, s2, s0 */
    s3 = *(float *)(r0 + (0)); /* 0x31b1e: vldr s3, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 764); /* 0x31b22: ldr r0, [pc, #0x33c] */
    s2 = *(float *)(r0 + (4)); /* 0x31b24: vldr s2, [r0, #4] */
    s1 = s1 - (s3 * s2); /* 0x31b28: vmls.f32 s1, s3, s2 */
    *(float *)(r0 + (0)) = s1; /* 0x31b2c: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31b30: subs r0, #0xc */
    s3 = *(float *)(r0 + (8)); /* 0x31b32: vldr s3, [r0, #8] */
    s0 = (s3 * s0); /* 0x31b36: vmul.f32 s0, s3, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x31b3a: vldr s3, [r0, #4] */
    s0 = s0 + (s3 * s2); /* 0x31b3e: vmla.f32 s0, s3, s2 */
    s3 = *(float *)(r0 + (0)); /* 0x31b42: vldr s3, [r0] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31b46: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31b48: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31b4c: vstr s1, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 180); /* 0x31b50: ldr r0, [pc, #0x310] */
    s0 = s0 + (s3 * s1); /* 0x31b52: vmla.f32 s0, s3, s1 */
    s2 = *(float *)(r0 + (4)); /* 0x31b56: vldr s2, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 800); /* 0x31b5a: ldr r0, [pc, #0x30c] */
    s1 = *(float *)(r0 + (8)); /* 0x31b5c: vldr s1, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 180); /* 0x31b60: ldr r0, [pc, #0x300] */
    s0 = s0 - (s2 * s1); /* 0x31b62: vmls.f32 s0, s2, s1 */
    s3 = *(float *)(r0 + (0)); /* 0x31b66: vldr s3, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 800); /* 0x31b6a: ldr r0, [pc, #0x2fc] */
    s2 = *(float *)(r0 + (4)); /* 0x31b6c: vldr s2, [r0, #4] */
    s0 = s0 - (s3 * s2); /* 0x31b70: vmls.f32 s0, s3, s2 */
    *(float *)(r0 + (0)) = s0; /* 0x31b74: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31b78: subs r0, #0xc */
    s3 = *(float *)(r0 + (8)); /* 0x31b7a: vldr s3, [r0, #8] */
    s1 = (s3 * s1); /* 0x31b7e: vmul.f32 s1, s3, s1 */
    s3 = *(float *)(r0 + (4)); /* 0x31b82: vldr s3, [r0, #4] */
    s1 = s1 + (s3 * s2); /* 0x31b86: vmla.f32 s1, s3, s2 */
    s3 = *(float *)(r0 + (0)); /* 0x31b8a: vldr s3, [r0] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31b8e: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31b90: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31b94: vstr s0, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 188); /* 0x31b98: ldr r0, [pc, #0x2d0] */
    s1 = s1 + (s3 * s0); /* 0x31b9a: vmla.f32 s1, s3, s0 */
    s2 = *(float *)(r0 + (4)); /* 0x31b9e: vldr s2, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 836); /* 0x31ba2: ldr r0, [pc, #0x2cc] */
    s0 = *(float *)(r0 + (8)); /* 0x31ba4: vldr s0, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 188); /* 0x31ba8: ldr r0, [pc, #0x2c0] */
    s1 = s1 - (s2 * s0); /* 0x31baa: vmls.f32 s1, s2, s0 */
    s3 = *(float *)(r0 + (0)); /* 0x31bae: vldr s3, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 836); /* 0x31bb2: ldr r0, [pc, #0x2bc] */
    s2 = *(float *)(r0 + (4)); /* 0x31bb4: vldr s2, [r0, #4] */
    s1 = s1 - (s3 * s2); /* 0x31bb8: vmls.f32 s1, s3, s2 */
    *(float *)(r0 + (0)) = s1; /* 0x31bbc: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31bc0: subs r0, #0xc */
    s3 = *(float *)(r0 + (8)); /* 0x31bc2: vldr s3, [r0, #8] */
    s0 = (s3 * s0); /* 0x31bc6: vmul.f32 s0, s3, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x31bca: vldr s3, [r0, #4] */
    s0 = s0 + (s3 * s2); /* 0x31bce: vmla.f32 s0, s3, s2 */
    s3 = *(float *)(r0 + (0)); /* 0x31bd2: vldr s3, [r0] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31bd6: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31bd8: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31bdc: vstr s1, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 196); /* 0x31be0: ldr r0, [pc, #0x290] */
    s0 = s0 + (s3 * s1); /* 0x31be2: vmla.f32 s0, s3, s1 */
    s2 = *(float *)(r0 + (4)); /* 0x31be6: vldr s2, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 872); /* 0x31bea: ldr r0, [pc, #0x28c] */
    s1 = *(float *)(r0 + (8)); /* 0x31bec: vldr s1, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 196); /* 0x31bf0: ldr r0, [pc, #0x280] */
    s0 = s0 - (s2 * s1); /* 0x31bf2: vmls.f32 s0, s2, s1 */
    s3 = *(float *)(r0 + (0)); /* 0x31bf6: vldr s3, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 872); /* 0x31bfa: ldr r0, [pc, #0x27c] */
    s2 = *(float *)(r0 + (4)); /* 0x31bfc: vldr s2, [r0, #4] */
    s0 = s0 - (s3 * s2); /* 0x31c00: vmls.f32 s0, s3, s2 */
    *(float *)(r0 + (0)) = s0; /* 0x31c04: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31c08: subs r0, #0xc */
    s3 = *(float *)(r0 + (8)); /* 0x31c0a: vldr s3, [r0, #8] */
    s1 = (s3 * s1); /* 0x31c0e: vmul.f32 s1, s3, s1 */
    s3 = *(float *)(r0 + (4)); /* 0x31c12: vldr s3, [r0, #4] */
    s1 = s1 + (s3 * s2); /* 0x31c16: vmla.f32 s1, s3, s2 */
    s3 = *(float *)(r0 + (0)); /* 0x31c1a: vldr s3, [r0] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31c1e: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31c20: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31c24: vstr s0, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 204); /* 0x31c28: ldr r0, [pc, #0x250] */
    s1 = s1 + (s3 * s0); /* 0x31c2a: vmla.f32 s1, s3, s0 */
    s0 = *(float *)(r0 + (4)); /* 0x31c2e: vldr s0, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 908); /* 0x31c32: ldr r0, [pc, #0x24c] */
    s2 = *(float *)(r0 + (8)); /* 0x31c34: vldr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 204); /* 0x31c38: ldr r0, [pc, #0x240] */
    s1 = s1 - (s0 * s2); /* 0x31c3a: vmls.f32 s1, s0, s2 */
    s3 = *(float *)(r0 + (0)); /* 0x31c3e: vldr s3, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 908); /* 0x31c42: ldr r0, [pc, #0x23c] */
    s0 = *(float *)(r0 + (4)); /* 0x31c44: vldr s0, [r0, #4] */
    s1 = s1 - (s3 * s0); /* 0x31c48: vmls.f32 s1, s3, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x31c4c: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31c50: subs r0, #0xc */
    s3 = *(float *)(r0 + (8)); /* 0x31c52: vldr s3, [r0, #8] */
    s2 = (s3 * s2); /* 0x31c56: vmul.f32 s2, s3, s2 */
    s3 = *(float *)(r0 + (4)); /* 0x31c5a: vldr s3, [r0, #4] */
    s2 = s2 + (s3 * s0); /* 0x31c5e: vmla.f32 s2, s3, s0 */
    s3 = *(float *)(r0 + (0)); /* 0x31c62: vldr s3, [r0] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31c66: adds r0, #0xc */
    *(float *)(r0 + (8)) = s0; /* 0x31c68: vstr s0, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31c6c: vstr s1, [r0, #4] */
    s2 = s2 + (s3 * s1); /* 0x31c70: vmla.f32 s2, s3, s1 */
    r0 = (uintptr_t)((uint8_t *)state + 212); /* 0x31c74: ldr r0, [pc, #0x20c] */
    r1 = (uintptr_t)((uint8_t *)state + 220); /* 0x31c76: ldr r1, [pc, #0x214] */
    s1 = *(float *)(r0 + (4)); /* 0x31c78: vldr s1, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 944); /* 0x31c7c: ldr r0, [pc, #0x208] */
    s0 = *(float *)(r0 + (8)); /* 0x31c7e: vldr s0, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 212); /* 0x31c82: ldr r0, [pc, #0x200] */
    s2 = s2 - (s1 * s0); /* 0x31c84: vmls.f32 s2, s1, s0 */
    s3 = *(float *)(r0 + (0)); /* 0x31c88: vldr s3, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 944); /* 0x31c8c: ldr r0, [pc, #0x1f8] */
    s1 = *(float *)(r0 + (4)); /* 0x31c8e: vldr s1, [r0, #4] */
    s2 = s2 - (s3 * s1); /* 0x31c92: vmls.f32 s2, s3, s1 */
    *(float *)(r0 + (0)) = s2; /* 0x31c96: vstr s2, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31c9a: subs r0, #0xc */
    s3 = *(float *)(r0 + (8)); /* 0x31c9c: vldr s3, [r0, #8] */
    s0 = (s3 * s0); /* 0x31ca0: vmul.f32 s0, s3, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x31ca4: vldr s3, [r0, #4] */
    s0 = s0 + (s3 * s1); /* 0x31ca8: vmla.f32 s0, s3, s1 */
    s3 = *(float *)(r0 + (0)); /* 0x31cac: vldr s3, [r0] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31cb0: adds r0, #0xc */
    *(float *)(r0 + (8)) = s1; /* 0x31cb2: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31cb6: vstr s2, [r0, #4] */
    s0 = s0 + (s3 * s2); /* 0x31cba: vmla.f32 s0, s3, s2 */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x31cbe: adds r0, #0x24 */
    s2 = *(float *)(r1 + (4)); /* 0x31cc0: vldr s2, [r1, #4] */
    s1 = *(float *)(r0 + (8)); /* 0x31cc4: vldr s1, [r0, #8] */
    s3 = *(float *)(r1 + (0)); /* 0x31cc8: vldr s3, [r1] */
    r1 = r0 - (0xc); /* 0x31ccc: sub.w r1, r0, #0xc */
    s0 = s0 - (s2 * s1); /* 0x31cd0: vmls.f32 s0, s2, s1 */
    s2 = *(float *)(r0 + (4)); /* 0x31cd4: vldr s2, [r0, #4] */
    s0 = s0 - (s3 * s2); /* 0x31cd8: vmls.f32 s0, s3, s2 */
    *(float *)(r0 + (0)) = s0; /* 0x31cdc: vstr s0, [r0] */
    s5 = *(float *)(r1 + (8)); /* 0x31ce0: vldr s5, [r1, #8] */
    s4 = *(float *)(r1 + (4)); /* 0x31ce4: vldr s4, [r1, #4] */
    s3 = *(float *)(r1 + (0)); /* 0x31ce8: vldr s3, [r1] */
    s1 = (s5 * s1); /* 0x31cec: vmul.f32 s1, s5, s1 */
    *(float *)(r0 + (8)) = s2; /* 0x31cf0: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31cf4: vstr s0, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 228); /* 0x31cf8: ldr r0, [pc, #0x194] */
    flags_add(r1, 0x30, &n, &z, &c, &v); r1 = r1 + (0x30); /* 0x31cfa: adds r1, #0x30 */
    s1 = s1 + (s4 * s2); /* 0x31cfc: vmla.f32 s1, s4, s2 */
    s2 = *(float *)(r0 + (4)); /* 0x31d00: vldr s2, [r0, #4] */
    s1 = s1 + (s3 * s0); /* 0x31d04: vmla.f32 s1, s3, s0 */
    s0 = *(float *)(r1 + (8)); /* 0x31d08: vldr s0, [r1, #8] */
    s3 = *(float *)(r0 + (0)); /* 0x31d0c: vldr s3, [r0] */
    r0 = r1 - (0xc); /* 0x31d10: sub.w r0, r1, #0xc */
    s1 = s1 - (s2 * s0); /* 0x31d14: vmls.f32 s1, s2, s0 */
    s2 = *(float *)(r1 + (4)); /* 0x31d18: vldr s2, [r1, #4] */
    s1 = s1 - (s3 * s2); /* 0x31d1c: vmls.f32 s1, s3, s2 */
    *(float *)(r1 + (0)) = s1; /* 0x31d20: vstr s1, [r1] */
    s5 = *(float *)(r0 + (8)); /* 0x31d24: vldr s5, [r0, #8] */
    s4 = *(float *)(r0 + (4)); /* 0x31d28: vldr s4, [r0, #4] */
    s3 = *(float *)(r0 + (0)); /* 0x31d2c: vldr s3, [r0] */
    s0 = (s5 * s0); /* 0x31d30: vmul.f32 s0, s5, s0 */
    *(float *)(r1 + (8)) = s2; /* 0x31d34: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31d38: vstr s1, [r1, #4] */
    r1 = (uintptr_t)((uint8_t *)state + 236); /* 0x31d3c: ldr r1, [pc, #0x154] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x31d3e: adds r0, #0x30 */
    s0 = s0 + (s4 * s2); /* 0x31d40: vmla.f32 s0, s4, s2 */
    s2 = *(float *)(r1 + (4)); /* 0x31d44: vldr s2, [r1, #4] */
    s0 = s0 + (s3 * s1); /* 0x31d48: vmla.f32 s0, s3, s1 */
    s1 = *(float *)(r0 + (8)); /* 0x31d4c: vldr s1, [r0, #8] */
    s3 = *(float *)(r1 + (0)); /* 0x31d50: vldr s3, [r1] */
    r1 = r0 - (0xc); /* 0x31d54: sub.w r1, r0, #0xc */
    s0 = s0 - (s2 * s1); /* 0x31d58: vmls.f32 s0, s2, s1 */
    s2 = *(float *)(r0 + (4)); /* 0x31d5c: vldr s2, [r0, #4] */
    s0 = s0 - (s3 * s2); /* 0x31d60: vmls.f32 s0, s3, s2 */
    *(float *)(r0 + (0)) = s0; /* 0x31d64: vstr s0, [r0] */
    s5 = *(float *)(r1 + (8)); /* 0x31d68: vldr s5, [r1, #8] */
    s4 = *(float *)(r1 + (4)); /* 0x31d6c: vldr s4, [r1, #4] */
    s3 = *(float *)(r1 + (0)); /* 0x31d70: vldr s3, [r1] */
    s1 = (s5 * s1); /* 0x31d74: vmul.f32 s1, s5, s1 */
    *(float *)(r0 + (8)) = s2; /* 0x31d78: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31d7c: vstr s0, [r0, #4] */
    s1 = s1 + (s4 * s2); /* 0x31d80: vmla.f32 s1, s4, s2 */
    s1 = s1 + (s3 * s0); /* 0x31d84: vmla.f32 s1, s3, s0 */
    r1 = (uintptr_t)((uint8_t *)state + 244); /* 0x31d88: ldr r1, [pc, #0x10c] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x31d8a: adds r0, #0x24 */
    s0 = *(float *)(r0 + (8)); /* 0x31d8c: vldr s0, [r0, #8] */
    s2 = *(float *)(r1 + (4)); /* 0x31d90: vldr s2, [r1, #4] */
    s3 = *(float *)(r1 + (0)); /* 0x31d94: vldr s3, [r1] */
    r1 = r0 - (0xc); /* 0x31d98: sub.w r1, r0, #0xc */
    s1 = s1 - (s2 * s0); /* 0x31d9c: vmls.f32 s1, s2, s0 */
    s2 = *(float *)(r0 + (4)); /* 0x31da0: vldr s2, [r0, #4] */
    s1 = s1 - (s3 * s2); /* 0x31da4: vmls.f32 s1, s3, s2 */
    *(float *)(r0 + (0)) = s1; /* 0x31da8: vstr s1, [r0] */
    s5 = *(float *)(r1 + (8)); /* 0x31dac: vldr s5, [r1, #8] */
    s4 = *(float *)(r1 + (4)); /* 0x31db0: vldr s4, [r1, #4] */
    s3 = *(float *)(r1 + (0)); /* 0x31db4: vldr s3, [r1] */
    s0 = (s5 * s0); /* 0x31db8: vmul.f32 s0, s5, s0 */
    *(float *)(r0 + (8)) = s2; /* 0x31dbc: vstr s2, [r0, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 252); /* 0x31dc0: ldr r1, [pc, #0xd8] */
    *(float *)(r0 + (4)) = s1; /* 0x31dc2: vstr s1, [r0, #4] */
    s0 = s0 + (s4 * s2); /* 0x31dc6: vmla.f32 s0, s4, s2 */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x31dca: adds r0, #0x24 */
    s2 = *(float *)(r1 + (4)); /* 0x31dcc: vldr s2, [r1, #4] */
    s0 = s0 + (s3 * s1); /* 0x31dd0: vmla.f32 s0, s3, s1 */
    s1 = *(float *)(r0 + (8)); /* 0x31dd4: vldr s1, [r0, #8] */
    s3 = *(float *)(r1 + (0)); /* 0x31dd8: vldr s3, [r1] */
    r1 = r0 - (0xc); /* 0x31ddc: sub.w r1, r0, #0xc */
    s0 = s0 - (s2 * s1); /* 0x31de0: vmls.f32 s0, s2, s1 */
    s2 = *(float *)(r0 + (4)); /* 0x31de4: vldr s2, [r0, #4] */
    s0 = s0 - (s3 * s2); /* 0x31de8: vmls.f32 s0, s3, s2 */
    *(float *)(r0 + (0)) = s0; /* 0x31dec: vstr s0, [r0] */
    s3 = *(float *)(r1 + (8)); /* 0x31df0: vldr s3, [r1, #8] */
    s1 = (s3 * s1); /* 0x31df4: vmul.f32 s1, s3, s1 */
    s3 = *(float *)(r1 + (4)); /* 0x31df8: vldr s3, [r1, #4] */
    s1 = s1 + (s3 * s2); /* 0x31dfc: vmla.f32 s1, s3, s2 */
    s3 = *(float *)(r1 + (0)); /* 0x31e00: vldr s3, [r1] */
    *(float *)(r0 + (8)) = s2; /* 0x31e04: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31e08: vstr s0, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31e0c: ldr r0, [pc, #0x90] */
    s2 = 1.000000e+01f; /* 0x31e0e: vmov.f32 s2, #1.000000e+01 */
    s1 = s1 + (s3 * s0); /* 0x31e12: vmla.f32 s1, s3, s0 */
    s0 = *(float *)(r0 + (36)); /* 0x31e16: vldr s0, [r0, #36] */
    s0 = (s0 * s2); /* 0x31e1a: vmul.f32 s0, s0, s2 */
    s0 = (s0 * s1); /* 0x31e1e: vmul.f32 s0, s0, s1 */
    *(float *)(r7 + (0)) = s0; /* 0x31e22: vstr s0, [r7] */
    *(float *)(r7 + (4)) = s0; /* 0x31e26: vstr s0, [r7, #4] */
L31e2a:
    flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x31e2a: adds r4, r4, #0x2 */
    flags_sub(r4, r8, &n, &z, &c, &v); /* 0x31e2c: cmp r4, r8 */
    if (n != v) { goto L313b0; } /* 0x31e2e: blt.w 0x313b0 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x13b0> */
    return; /* 0x31e36: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
L31e3c:
    s0 = s1; /* 0x31e3c: vmov.f32 s0, s1 */
    goto L31290; /* 0x31e40: b.w 0x31290 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1290> */
L31e44:
    s1 = s4; /* 0x31e44: vmov.f32 s1, s4 */
    goto L31352; /* 0x31e48: b.w 0x31352 <_binary__workspace_AmperoMini_Effects_stock_AMP_54_Match30Clean_bin_start+0x1352> */
}

AMPERO_EFFECT(init, process);
