/* C transcription of AMP/25_Marshell800.bin. SHA-256: 9c805b9046fbc93629491d8a2a5e789a2b099df2cd78e8157478f2fa14688275. */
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

static float state[114];

static const float stock_constants[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.4f8b580000000p-16f,
    0x1.f751040000000p-15f, 0x1.2599ee0000000p-13f, 0x1.0624de0000000p-12f, 0x1.a36e2e0000000p-12f,
    0x1.2ad81a0000000p-11f, 0x1.98f1d40000000p-11f, 0x1.0b630a0000000p-10f, 0x1.522a700000000p-10f,
    0x1.a0cf180000000p-10f, 0x1.f751040000000p-10f, 0x1.2c27a60000000p-9f, 0x1.5f45e00000000p-9f,
    0x1.97a2480000000p-9f, 0x1.d3ed520000000p-9f, 0x1.0a13800000000p-8f, 0x1.2ccf6c0000000p-8f,
    0x1.50dae40000000p-8f, 0x1.7785720000000p-8f, 0x1.a027520000000p-8f, 0x1.cac0840000000p-8f,
    0x1.f751040000000p-8f, 0x1.13404e0000000p-7f, 0x1.2b7fe00000000p-7f, 0x1.450efe0000000p-7f,
    0x1.5f99c40000000p-7f, 0x1.7b20320000000p-7f, 0x1.97a2480000000p-7f, 0x1.b573ea0000000p-7f,
    0x1.d441360000000p-7f, 0x1.f3b6460000000p-7f, 0x1.0a3d700000000p-6f, 0x1.1b47840000000p-6f,
    0x1.2ca57a0000000p-6f, 0x1.3e81460000000p-6f, 0x1.5104d60000000p-6f, 0x1.64063a0000000p-6f,
    0x1.7785720000000p-6f, 0x1.8b82800000000p-6f, 0x1.a027520000000p-6f, 0x1.b520080000000p-6f,
    0x1.cac0840000000p-6f, 0x1.e0ded20000000p-6f, 0x1.f77af60000000p-6f, 0x1.074a780000000p-5f,
    0x1.132b560000000p-5f, 0x1.1f36260000000p-5f, 0x1.2b94da0000000p-5f, 0x1.3832760000000p-5f,
    0x1.450efe0000000p-5f, 0x1.523f680000000p-5f, 0x1.5f99c40000000p-5f, 0x1.6d48020000000p-5f,
    0x1.7b20320000000p-5f, 0x1.89613e0000000p-5f, 0x1.97cc3a0000000p-5f, 0x1.a676200000000p-5f,
    0x1.b573ea0000000p-5f, 0x1.c49ba60000000p-5f, 0x1.d417440000000p-5f, 0x1.e3d1cc0000000p-5f,
    0x1.f3cb3e0000000p-5f, 0x1.020c4a0000000p-4f, 0x1.0a47ec0000000p-4f, 0x1.12ad820000000p-4f,
    0x1.1b328c0000000p-4f, 0x1.23d70a0000000p-4f, 0x1.2ca57a0000000p-4f, 0x1.3588e40000000p-4f,
    0x1.3e963e0000000p-4f, 0x1.47b8900000000p-4f, 0x1.5104d60000000p-4f, 0x1.5a7b0c0000000p-4f,
    0x1.64063a0000000p-4f, 0x1.6db0de0000000p-4f, 0x1.7785720000000p-4f, 0x1.81797c0000000p-4f,
    0x1.8b8cfc0000000p-4f, 0x1.95bff00000000p-4f, 0x1.a01cd60000000p-4f, 0x1.aa8eb40000000p-4f,
    0x1.b52a840000000p-4f, 0x1.bfe5ca0000000p-4f, 0x1.cac0840000000p-4f, 0x1.d5bab20000000p-4f,
    0x1.e0d4560000000p-4f, 0x1.ec17ec0000000p-4f, 0x1.f77af60000000p-4f, 0x1.017eba0000000p-3f,
    0x1.074fb60000000p-3f, 0x1.0d306a0000000p-3f, 0x1.1326180000000p-3f, 0x1.1926420000000p-3f,
    0x1.1f3b640000000p-3f, 0x1.2560420000000p-3f, 0x1.2b94da0000000p-3f, 0x1.31de6a0000000p-3f,
    0x1.3832760000000p-3f, 0x1.3e9b7c0000000p-3f, 0x1.45143c0000000p-3f, 0x1.4b9cb60000000p-3f,
    0x1.5234ec0000000p-3f, 0x1.58dcdc0000000p-3f, 0x1.5f99c40000000p-3f, 0x1.6666660000000p-3f,
    0x1.6d42c40000000p-3f, 0x1.742edc0000000p-3f, 0x1.7b2aae0000000p-3f, 0x1.82363c0000000p-3f,
    0x1.8956c00000000p-3f, 0x1.9087020000000p-3f, 0x1.97c6fc0000000p-3f, 0x1.9f16b20000000p-3f,
    0x1.a676200000000p-3f, 0x1.adea8a0000000p-3f, 0x1.b5696e0000000p-3f, 0x1.bcfd4c0000000p-3f,
    0x1.c4a0e40000000p-3f, 0x1.cc54360000000p-3f, 0x1.d41c820000000p-3f, 0x1.dbef4a0000000p-3f,
    0x1.e3d70a0000000p-3f, 0x1.ebce860000000p-3f, 0x1.f3d5ba0000000p-3f, 0x1.fbecaa0000000p-3f,
    0x1.020c4a0000000p-2f, 0x1.06277c0000000p-2f, 0x1.0a4d2c0000000p-2f, 0x1.0e7ab80000000p-2f,
    0x1.12b0200000000p-2f, 0x1.16ed680000000p-2f, 0x1.1b352a0000000p-2f, 0x1.1f822c0000000p-2f,
    0x1.23d9aa0000000p-2f, 0x1.2839040000000p-2f, 0x1.2ca03c0000000p-2f, 0x1.3111f00000000p-2f,
    0x1.3588e40000000p-2f, 0x1.3a0a520000000p-2f, 0x1.3e939e0000000p-2f, 0x1.4324c80000000p-2f,
    0x1.47bdd00000000p-2f, 0x1.4c5eb40000000p-2f, 0x1.510a140000000p-2f, 0x1.55bab20000000p-2f,
    0x1.5a75ce0000000p-2f, 0x1.5f38c60000000p-2f, 0x1.64063a0000000p-2f, 0x1.68d8ec0000000p-2f,
    0x1.6db61c0000000p-2f, 0x1.7298880000000p-2f, 0x1.7785720000000p-2f, 0x1.7c7cd80000000p-2f,
    0x1.81797c0000000p-2f, 0x1.867dfe0000000p-2f, 0x1.8b8cfc0000000p-2f, 0x1.90a3d80000000p-2f,
    0x1.95c2900000000p-2f, 0x1.9ae9240000000p-2f, 0x1.a017980000000p-2f, 0x1.a550880000000p-2f,
    0x1.aa8eb40000000p-2f, 0x1.afd75e0000000p-2f, 0x1.b527e60000000p-2f, 0x1.ba82e80000000p-2f,
    0x1.bfe32a0000000p-2f, 0x1.c54de80000000p-2f, 0x1.cabde40000000p-2f, 0x1.d0385c0000000p-2f,
    0x1.d5bab20000000p-2f, 0x1.db47840000000p-2f, 0x1.e0d9940000000p-2f, 0x1.e676200000000p-2f,
    0x1.ec17ec0000000p-2f, 0x1.f1c4320000000p-2f, 0x1.f778580000000p-2f, 0x1.fd36f80000000p-2f,
    0x1.017d6c0000000p-1f, 0x1.04649a0000000p-1f, 0x1.074fb60000000p-1f, 0x1.0a3ec00000000p-1f,
    0x1.0d31ba0000000p-1f, 0x1.1028a20000000p-1f, 0x1.1324c80000000p-1f, 0x1.1624de0000000p-1f,
    0x1.1927920000000p-1f, 0x1.1c2f840000000p-1f, 0x1.1f3cb40000000p-1f, 0x1.224c840000000p-1f,
    0x1.2561920000000p-1f, 0x1.28793e0000000p-1f, 0x1.2b96280000000p-1f, 0x1.2eb7020000000p-1f,
    0x1.31dd1a0000000p-1f, 0x1.3505d00000000p-1f, 0x1.3833c60000000p-1f, 0x1.3b65aa0000000p-1f,
    0x1.3e9b7c0000000p-1f, 0x1.41d53c0000000p-1f, 0x1.4512ec0000000p-1f, 0x1.4855da0000000p-1f,
    0x1.4b9b660000000p-1f, 0x1.4ee6320000000p-1f, 0x1.5234ec0000000p-1f, 0x1.5587940000000p-1f,
    0x1.58df7a0000000p-1f, 0x1.5c3a000000000p-1f, 0x1.5f99c40000000p-1f, 0x1.62fd760000000p-1f,
    0x1.6665160000000p-1f, 0x1.69d0a60000000p-1f, 0x1.6d41740000000p-1f, 0x1.70b4e20000000p-1f,
    0x1.742d8c0000000p-1f, 0x1.77aa260000000p-1f, 0x1.7b2aae0000000p-1f, 0x1.7eaf260000000p-1f,
    0x1.8238da0000000p-1f, 0x1.85c52e0000000p-1f, 0x1.8956c00000000p-1f, 0x1.8cec420000000p-1f,
    0x1.9085b20000000p-1f, 0x1.9424600000000p-1f, 0x1.97c5ac0000000p-1f, 0x1.9b6c380000000p-1f,
    0x1.9f16b20000000p-1f, 0x1.a2c51a0000000p-1f, 0x1.a677700000000p-1f, 0x1.aa2db60000000p-1f,
    0x1.ade93a0000000p-1f, 0x1.b1a8ac0000000p-1f, 0x1.b56c0e0000000p-1f, 0x1.b9335e0000000p-1f,
    0x1.bcfe9c0000000p-1f, 0x1.c0cdc80000000p-1f, 0x1.c4a2340000000p-1f, 0x1.c87a8e0000000p-1f,
    0x1.cc56d60000000p-1f, 0x1.d0370c0000000p-1f, 0x1.d41b320000000p-1f, 0x1.d804960000000p-1f,
    0x1.dbf09a0000000p-1f, 0x1.dfe1da0000000p-1f, 0x1.e3d70a0000000p-1f, 0x1.e7d0280000000p-1f,
    0x1.ebce860000000p-1f, 0x1.efcf800000000p-1f, 0x1.f3d5ba0000000p-1f, 0x1.f7dfe40000000p-1f,
    0x1.fbedfa0000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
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
#include "../gatedboost_fx1/gated_boost_math.h"
static void update_presence(void)
{
    uintptr_t r0 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31e06: ldr r0, [pc, #0x98] */
    s1 = 3.000000e+00f; /* 0x31e08: vmov.f32 s1, #3.000000e+00 */
    s2 = 0x1.4000000000000p+5f; /* 0x31e0c: vldr s2, [pc, #148] */
    s0 = *(float *)(r0 + (20)); /* 0x31e14: vldr s0, [r0, #20] */
    s0 = (s0 * s1); /* 0x31e18: vmul.f32 s0, s0, s1 */
    s1 = (s0 / s2); /* 0x31e1c: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x31e20: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x31e24: bl 0x30418 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x418> */
    s19 = 0x1.6cbcfa0000000p+0f; /* 0x31e28: vldr s19, [pc, #124] */
    s17 = s0; /* 0x31e2c: vmov.f32 s17, s0 */
    s0 = s19; /* 0x31e30: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, false); /* 0x31e34: bl 0x30a7c <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0xa7c> */
    s1 = 0x1.3333340000000p-1f; /* 0x31e38: vldr s1, [pc, #112] */
    s16 = 1.000000e+00f; /* 0x31e3c: vmov.f32 s16, #1.000000e+00 */
    r4 = (uintptr_t)((uint8_t *)state + 320); /* 0x31e40: ldr r4, [pc, #0x6c] */
    s18 = (s0 / s1); /* 0x31e42: vdiv.f32 s18, s0, s1 */
    s0 = s16; /* 0x31e46: vmov.f32 s0, s16 */
    s0 = s0 + (s18 * s17); /* 0x31e4a: vmla.f32 s0, s18, s17 */
    *(float *)(r4 + (0)) = s0; /* 0x31e4e: vstr s0, [r4] */
    s0 = s19; /* 0x31e52: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, true); /* 0x31e56: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x2c8> */
    s21 = (s18 / s17); /* 0x31e5a: vdiv.f32 s21, s18, s17 */
    s20 = -2.000000e+00f; /* 0x31e5e: vmov.f32 s20, #-2.000000e+00 */
    s1 = s16; /* 0x31e62: vmov.f32 s1, s16 */
    s0 = (s0 * s20); /* 0x31e66: vmul.f32 s0, s0, s20 */
    s1 = s1 - (s18 * s17); /* 0x31e6a: vmls.f32 s1, s18, s17 */
    r5 = r4 + (0xc); /* 0x31e6e: add.w r5, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x31e72: vstr s0, [r4, #4] */
    s0 = s19; /* 0x31e76: vmov.f32 s0, s19 */
    *(float *)(r4 + (8)) = s1; /* 0x31e7a: vstr s1, [r4, #8] */
    s2 = (s21 + s16); /* 0x31e7e: vadd.f32 s2, s21, s16 */
    *(float *)(r5 + (0)) = s2; /* 0x31e82: vstr s2, [r5] */
    s0 = stock_lfo(s0, true); /* 0x31e86: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x2c8> */
    s0 = (s0 * s20); /* 0x31e8a: vmul.f32 s0, s0, s20 */
    s1 = (s16 - s21); /* 0x31e8e: vsub.f32 s1, s16, s21 */
    *(float *)(r5 + (4)) = s0; /* 0x31e92: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x31e96: vstr s1, [r5, #8] */
    return; /* 0x31e9e: pop {r4, r5, r6, pc} */
}

static void update_tone(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31818: ldr r0, [pc, #0x3a0] */
    s5 = 0x1.2202b80000000p+0f; /* 0x3181a: vldr s5, [pc, #932] */
    s6 = 0x1.d649b80000000p-7f; /* 0x3181e: vldr s6, [pc, #932] */
    s3 = 0x1.6efebe0000000p+1f; /* 0x31822: vldr s3, [pc, #932] */
    s0 = 0x1.1638140000000p-8f; /* 0x31826: vldr s0, [pc, #932] */
    s2 = *(float *)(r0 + (36)); /* 0x3182a: vldr s2, [r0, #36] */
    s1 = *(float *)(r0 + (44)); /* 0x3182e: vldr s1, [r0, #44] */
    s17 = 0x1.4621c00000000p-8f; /* 0x31832: vldr s17, [pc, #924] */
    s16 = 0x1.9086b60000000p+1f; /* 0x31836: vldr s16, [pc, #924] */
    s10 = 0x1.be54e40000000p-7f; /* 0x3183a: vldr s10, [pc, #924] */
    s4 = 0x1.bde4c20000000p-1f; /* 0x3183e: vldr s4, [pc, #924] */
    s5 = (s2 * s5); /* 0x31842: vmul.f32 s5, s2, s5 */
    s6 = (s1 * s6); /* 0x31846: vmul.f32 s6, s1, s6 */
    s7 = (s2 * s3); /* 0x3184a: vmul.f32 s7, s2, s3 */
    s8 = (s1 * s0); /* 0x3184e: vmul.f32 s8, s1, s0 */
    s18 = 0x1.7497c60000000p-8f; /* 0x31852: vldr s18, [pc, #908] */
    s14 = 0x1.bb74620000000p-1f; /* 0x31856: vldr s14, [pc, #908] */
    s15 = 0x1.f5302e0000000p-7f; /* 0x3185a: vldr s15, [pc, #908] */
    s13 = 0x1.38c0ae0000000p+1f; /* 0x3185e: vldr s13, [pc, #908] */
    s11 = 0x1.c01e120000000p-7f; /* 0x31862: vldr s11, [pc, #908] */
    s12 = 0x1.24ef020000000p+1f; /* 0x31866: vldr s12, [pc, #908] */
    s9 = 0x1.0a598a0000000p-8f; /* 0x3186a: vldr s9, [pc, #908] */
    s3 = 0x1.6c2dbc0000000p-1f; /* 0x3186e: vldr s3, [pc, #908] */
    s5 = s5 - (s1 * s17); /* 0x31872: vmls.f32 s5, s1, s17 */
    s6 = s6 - (s2 * s16); /* 0x31876: vmls.f32 s6, s2, s16 */
    s7 = s7 - (s1 * s10); /* 0x3187a: vmls.f32 s7, s1, s10 */
    s8 = s8 - (s2 * s4); /* 0x3187e: vmls.f32 s8, s2, s4 */
    s0 = *(float *)(r0 + (52)); /* 0x31882: vldr s0, [r0, #52] */
    s17 = 0x1.f9a5080000000p-3f; /* 0x31886: vldr s17, [pc, #888] */
    s16 = 0x1.5f50480000000p-1f; /* 0x3188a: vldr s16, [pc, #888] */
    s10 = 0x1.44261a0000000p-1f; /* 0x3188e: vldr s10, [pc, #888] */
    s4 = 0x1.8cfc4c0000000p-3f; /* 0x31892: vldr s4, [pc, #888] */
    s5 = s5 + (s0 * s18); /* 0x31896: vmla.f32 s5, s0, s18 */
    s6 = s6 - (s0 * s15); /* 0x3189a: vmls.f32 s6, s0, s15 */
    s7 = s7 + (s0 * s11); /* 0x3189e: vmla.f32 s7, s0, s11 */
    s8 = s8 - (s0 * s9); /* 0x318a2: vmls.f32 s8, s0, s9 */
    s14 = (s2 * s14); /* 0x318a6: vmul.f32 s14, s2, s14 */
    s13 = (s2 * s13); /* 0x318aa: vmul.f32 s13, s2, s13 */
    s12 = (s2 * s12); /* 0x318ae: vmul.f32 s12, s2, s12 */
    s3 = (s2 * s3); /* 0x318b2: vmul.f32 s3, s2, s3 */
    s15 = 0x1.2015fe0000000p-9f; /* 0x318b6: vldr s15, [pc, #856] */
    s11 = 0x1.a407ee0000000p-8f; /* 0x318ba: vldr s11, [pc, #856] */
    s9 = 0x1.95c2a80000000p-8f; /* 0x318be: vldr s9, [pc, #856] */
    s19 = 0x1.038b7a0000000p-9f; /* 0x318c2: vldr s19, [pc, #856] */
    s5 = s5 + (s14 * s1); /* 0x318c6: vmla.f32 s5, s14, s1 */
    s6 = s6 - (s13 * s1); /* 0x318ca: vmls.f32 s6, s13, s1 */
    s7 = s7 + (s12 * s1); /* 0x318ce: vmla.f32 s7, s12, s1 */
    s8 = s8 - (s3 * s1); /* 0x318d2: vmls.f32 s8, s3, s1 */
    s21 = (s2 * s17); /* 0x318d6: vmul.f32 s21, s2, s17 */
    s20 = (s2 * s16); /* 0x318da: vmul.f32 s20, s2, s16 */
    s10 = (s2 * s10); /* 0x318de: vmul.f32 s10, s2, s10 */
    s4 = (s2 * s4); /* 0x318e2: vmul.f32 s4, s2, s4 */
    s12 = 0x1.6948640000000p-6f; /* 0x318e6: vldr s12, [pc, #824] */
    s14 = 0x1.0e56040000000p-4f; /* 0x318ea: vldr s14, [pc, #824] */
    s13 = 0x1.2ff8d60000000p-6f; /* 0x318ee: vldr s13, [pc, #824] */
    s18 = 0x1.c998a80000000p-3f; /* 0x318f2: vldr s18, [pc, #824] */
    s17 = 0x1.53add80000000p-1f; /* 0x318f6: vldr s17, [pc, #824] */
    s16 = 0x1.5029320000000p-1f; /* 0x318fa: vldr s16, [pc, #824] */
    s3 = 0x1.bb86100000000p-3f; /* 0x318fe: vldr s3, [pc, #824] */
    s5 = s5 + (s21 * s0); /* 0x31902: vmla.f32 s5, s21, s0 */
    s6 = s6 - (s20 * s0); /* 0x31906: vmls.f32 s6, s20, s0 */
    s7 = s7 + (s10 * s0); /* 0x3190a: vmla.f32 s7, s10, s0 */
    s8 = s8 - (s4 * s0); /* 0x3190e: vmls.f32 s8, s4, s0 */
    s15 = (s1 * s15); /* 0x31912: vmul.f32 s15, s1, s15 */
    s11 = (s1 * s11); /* 0x31916: vmul.f32 s11, s1, s11 */
    s9 = (s1 * s9); /* 0x3191a: vmul.f32 s9, s1, s9 */
    s19 = (s1 * s19); /* 0x3191e: vmul.f32 s19, s1, s19 */
    s10 = 0x1.8defa80000000p-5f; /* 0x31922: vldr s10, [pc, #792] */
    s21 = 0x1.931c860000000p-10f; /* 0x31926: vldr s21, [pc, #792] */
    s23 = 0x1.383d9a0000000p-8f; /* 0x3192a: vldr s23, [pc, #792] */
    s25 = 0x1.4225da0000000p-8f; /* 0x3192e: vldr s25, [pc, #792] */
    s4 = 0x1.babd700000000p-10f; /* 0x31932: vldr s4, [pc, #792] */
    s20 = (s2 * s18); /* 0x31936: vmul.f32 s20, s2, s18 */
    s18 = (s2 * s17); /* 0x3193a: vmul.f32 s18, s2, s17 */
    s17 = (s2 * s16); /* 0x3193e: vmul.f32 s17, s2, s16 */
    s5 = s5 - (s15 * s0); /* 0x31942: vmls.f32 s5, s15, s0 */
    s6 = s6 + (s11 * s0); /* 0x31946: vmla.f32 s6, s11, s0 */
    s7 = s7 - (s9 * s0); /* 0x3194a: vmls.f32 s7, s9, s0 */
    s8 = s8 + (s19 * s0); /* 0x3194e: vmla.f32 s8, s19, s0 */
    s16 = (s2 * s3); /* 0x31952: vmul.f32 s16, s2, s3 */
    s3 = (s0 * s0); /* 0x31956: vmul.f32 s3, s0, s0 */
    s15 = 0x1.35806a0000000p-6f; /* 0x3195a: vldr s15, [pc, #756] */
    s19 = 0x1.e8d6ee0000000p-7f; /* 0x3195e: vldr s19, [pc, #756] */
    s22 = 0x1.94dec20000000p-9f; /* 0x31962: vldr s22, [pc, #756] */
    s24 = 0x1.18f6000000000p-7f; /* 0x31966: vldr s24, [pc, #756] */
    s26 = 0x1.0244f00000000p-7f; /* 0x3196a: vldr s26, [pc, #756] */
    s28 = 0x1.3a1a7a0000000p-9f; /* 0x3196e: vldr s28, [pc, #756] */
    s5 = s5 - (s20 * s3); /* 0x31972: vmls.f32 s5, s20, s3 */
    s6 = s6 + (s18 * s3); /* 0x31976: vmla.f32 s6, s18, s3 */
    s7 = s7 - (s17 * s3); /* 0x3197a: vmls.f32 s7, s17, s3 */
    s8 = s8 + (s16 * s3); /* 0x3197e: vmla.f32 s8, s16, s3 */
    s27 = (s1 * s4); /* 0x31982: vmul.f32 s27, s1, s4 */
    s9 = (s2 * s12); /* 0x31986: vmul.f32 s9, s2, s12 */
    s10 = (s1 * s10); /* 0x3198a: vmul.f32 s10, s1, s10 */
    s11 = (s2 * s13); /* 0x3198e: vmul.f32 s11, s2, s13 */
    s21 = (s1 * s21); /* 0x31992: vmul.f32 s21, s1, s21 */
    s23 = (s1 * s23); /* 0x31996: vmul.f32 s23, s1, s23 */
    s25 = (s1 * s25); /* 0x3199a: vmul.f32 s25, s1, s25 */
    s4 = (s1 * s1); /* 0x3199e: vmul.f32 s4, s1, s1 */
    s14 = (s1 * s14); /* 0x319a2: vmul.f32 s14, s1, s14 */
    s16 = 0x1.7977900000000p-6f; /* 0x319a6: vldr s16, [pc, #704] */
    s17 = 0x1.ae7a1c0000000p-5f; /* 0x319aa: vldr s17, [pc, #704] */
    s18 = 0x1.0a14cc0000000p-4f; /* 0x319ae: vldr s18, [pc, #704] */
    s20 = 0x1.57b14c0000000p-6f; /* 0x319b2: vldr s20, [pc, #704] */
    s9 = s9 + (s1 * s15); /* 0x319b6: vmla.f32 s9, s1, s15 */
    s10 = s10 - (s2 * s12); /* 0x319ba: vmls.f32 s10, s2, s12 */
    s11 = s11 - (s1 * s19); /* 0x319be: vmls.f32 s11, s1, s19 */
    s5 = s5 + (s21 * s3); /* 0x319c2: vmla.f32 s5, s21, s3 */
    s6 = s6 - (s23 * s3); /* 0x319c6: vmls.f32 s6, s23, s3 */
    s7 = s7 + (s25 * s3); /* 0x319ca: vmla.f32 s7, s25, s3 */
    s8 = s8 - (s27 * s3); /* 0x319ce: vmls.f32 s8, s27, s3 */
    s15 = (s4 * s22); /* 0x319d2: vmul.f32 s15, s4, s22 */
    s19 = (s4 * s24); /* 0x319d6: vmul.f32 s19, s4, s24 */
    s12 = (s14 * s0); /* 0x319da: vmul.f32 s12, s14, s0 */
    s22 = (s4 * s26); /* 0x319de: vmul.f32 s22, s4, s26 */
    s24 = (s4 * s28); /* 0x319e2: vmul.f32 s24, s4, s28 */
    s25 = 0x1.aec2a20000000p-1f; /* 0x319e6: vldr s25, [pc, #656] */
    s26 = 0x1.12865c0000000p-4f; /* 0x319ea: vldr s26, [pc, #656] */
    s27 = 0x1.2ff4ec0000000p+1f; /* 0x319ee: vldr s27, [pc, #656] */
    s28 = 0x1.1cd7e00000000p+1f; /* 0x319f2: vldr s28, [pc, #656] */
    s29 = 0x1.624e6e0000000p-1f; /* 0x319f6: vldr s29, [pc, #656] */
    s21 = 0x1.38312a0000000p-6f; /* 0x319fa: vldr s21, [pc, #656] */
    s23 = 0x1.b85b160000000p-5f; /* 0x319fe: vldr s23, [pc, #656] */
    s12 = s12 - (s1 * s17); /* 0x31a02: vmls.f32 s12, s1, s17 */
    s17 = 0x1.9c735e0000000p-5f; /* 0x31a06: vldr s17, [pc, #652] */
    s9 = s9 + (s0 * s16); /* 0x31a0a: vmla.f32 s9, s0, s16 */
    s16 = 0x1.0061ba0000000p-6f; /* 0x31a0e: vldr s16, [pc, #648] */
    s10 = s10 + (s0 * s18); /* 0x31a12: vmla.f32 s10, s0, s18 */
    s11 = s11 - (s0 * s20); /* 0x31a16: vmls.f32 s11, s0, s20 */
    s5 = s5 - (s15 * s0); /* 0x31a1a: vmls.f32 s5, s15, s0 */
    s6 = s6 + (s19 * s0); /* 0x31a1e: vmla.f32 s6, s19, s0 */
    s7 = s7 - (s22 * s0); /* 0x31a22: vmls.f32 s7, s22, s0 */
    s8 = s8 + (s24 * s0); /* 0x31a26: vmla.f32 s8, s24, s0 */
    s15 = 0x1.6872b00000000p-6f; /* 0x31a2a: vldr s15, [pc, #624] */
    s20 = 3.000000e+00f; /* 0x31a2e: vmov.f32 s20, #3.000000e+00 */
    s18 = 0x1.a6ecfa0000000p-9f; /* 0x31a32: vldr s18, [pc, #620] */
    s22 = 0x1.1f8cc20000000p-3f; /* 0x31a36: vldr s22, [pc, #620] */
    s19 = 0x1.2c5f980000000p-3f; /* 0x31a3a: vldr s19, [pc, #620] */
    s25 = (s2 * s25); /* 0x31a3e: vmul.f32 s25, s2, s25 */
    s27 = (s2 * s27); /* 0x31a42: vmul.f32 s27, s2, s27 */
    s28 = (s2 * s28); /* 0x31a46: vmul.f32 s28, s2, s28 */
    s29 = (s2 * s29); /* 0x31a4a: vmul.f32 s29, s2, s29 */
    s24 = 0x1.3d31ba0000000p-7f; /* 0x31a4e: vldr s24, [pc, #604] */
    s12 = s12 - (s0 * s26); /* 0x31a52: vmls.f32 s12, s0, s26 */
    s26 = 0x1.8f179c0000000p-2f; /* 0x31a56: vldr s26, [pc, #600] */
    s5 = s5 - (s4 * s21); /* 0x31a5a: vmls.f32 s5, s4, s21 */
    s21 = 0x1.c28f5c0000000p-2f; /* 0x31a5e: vldr s21, [pc, #596] */
    s6 = s6 + (s4 * s23); /* 0x31a62: vmla.f32 s6, s4, s23 */
    s23 = 0x1.6edc1a0000000p-2f; /* 0x31a66: vldr s23, [pc, #592] */
    s7 = s7 - (s4 * s17); /* 0x31a6a: vmls.f32 s7, s4, s17 */
    s17 = 0x1.be2b800000000p-4f; /* 0x31a6e: vldr s17, [pc, #588] */
    s8 = s8 + (s4 * s16); /* 0x31a72: vmla.f32 s8, s4, s16 */
    s16 = (s2 * s22); /* 0x31a76: vmul.f32 s16, s2, s22 */
    s22 = (s2 * s26); /* 0x31a7a: vmul.f32 s22, s2, s26 */
    s23 = (s2 * s23); /* 0x31a7e: vmul.f32 s23, s2, s23 */
    s17 = (s2 * s17); /* 0x31a82: vmul.f32 s17, s2, s17 */
    s26 = 0x1.511fea0000000p-8f; /* 0x31a86: vldr s26, [pc, #568] */
    s9 = s9 + (s25 * s1); /* 0x31a8a: vmla.f32 s9, s25, s1 */
    s25 = 0x1.e5a3f40000000p-7f; /* 0x31a8e: vldr s25, [pc, #564] */
    s10 = s10 + (s28 * s1); /* 0x31a92: vmla.f32 s10, s28, s1 */
    s28 = 0x1.d1d3880000000p-7f; /* 0x31a96: vldr s28, [pc, #560] */
    s11 = s11 - (s29 * s1); /* 0x31a9a: vmls.f32 s11, s29, s1 */
    s29 = 0x1.297ef20000000p-8f; /* 0x31a9e: vldr s29, [pc, #556] */
    s12 = s12 - (s27 * s1); /* 0x31aa2: vmls.f32 s12, s27, s1 */
    s5 = s5 - (s3 * s26); /* 0x31aa6: vmls.f32 s5, s3, s26 */
    s6 = s6 + (s3 * s25); /* 0x31aaa: vmla.f32 s6, s3, s25 */
    s7 = s7 - (s3 * s28); /* 0x31aae: vmls.f32 s7, s3, s28 */
    s8 = s8 + (s3 * s29); /* 0x31ab2: vmla.f32 s8, s3, s29 */
    s20 = (s2 * s20); /* 0x31ab6: vmul.f32 s20, s2, s20 */
    s18 = (s4 * s18); /* 0x31aba: vmul.f32 s18, s4, s18 */
    s24 = (s4 * s24); /* 0x31abe: vmul.f32 s24, s4, s24 */
    s9 = s9 + (s2 * s0); /* 0x31ac2: vmla.f32 s9, s2, s0 */
    s10 = s10 + (s20 * s0); /* 0x31ac6: vmla.f32 s10, s20, s0 */
    s11 = s11 - (s2 * s0); /* 0x31aca: vmls.f32 s11, s2, s0 */
    s12 = s12 - (s20 * s0); /* 0x31ace: vmls.f32 s12, s20, s0 */
    s5 = s5 + (s18 * s3); /* 0x31ad2: vmla.f32 s5, s18, s3 */
    s6 = s6 - (s24 * s3); /* 0x31ad6: vmls.f32 s6, s24, s3 */
    s7 = s7 + (s24 * s3); /* 0x31ada: vmla.f32 s7, s24, s3 */
    s8 = s8 - (s18 * s3); /* 0x31ade: vmls.f32 s8, s18, s3 */
    s19 = (s2 * s19); /* 0x31ae2: vmul.f32 s19, s2, s19 */
    s21 = (s2 * s21); /* 0x31ae6: vmul.f32 s21, s2, s21 */
    s15 = (s1 * s15); /* 0x31aea: vmul.f32 s15, s1, s15 */
    s16 = (s16 * s1); /* 0x31aee: vmul.f32 s16, s16, s1 */
    s22 = (s22 * s1); /* 0x31af2: vmul.f32 s22, s22, s1 */
    s23 = (s23 * s1); /* 0x31af6: vmul.f32 s23, s23, s1 */
    s17 = (s17 * s1); /* 0x31afa: vmul.f32 s17, s17, s1 */
    s18 = 0x1.fcafae0000000p-12f; /* 0x31afe: vldr s18, [pc, #464] */
    s20 = 0x1.abfe1e0000000p-12f; /* 0x31b02: vldr s20, [pc, #464] */
    s9 = s9 - (s15 * s0); /* 0x31b06: vmls.f32 s9, s15, s0 */
    s10 = s10 - (s14 * s0); /* 0x31b0a: vmls.f32 s10, s14, s0 */
    s11 = s11 + (s15 * s0); /* 0x31b0e: vmla.f32 s11, s15, s0 */
    s12 = s12 - (s2 * s13); /* 0x31b12: vmls.f32 s12, s2, s13 */
    s5 = s5 + (s16 * s0); /* 0x31b16: vmla.f32 s5, s16, s0 */
    s6 = s6 - (s22 * s0); /* 0x31b1a: vmls.f32 s6, s22, s0 */
    s7 = s7 + (s23 * s0); /* 0x31b1e: vmla.f32 s7, s23, s0 */
    s8 = s8 - (s17 * s0); /* 0x31b22: vmls.f32 s8, s17, s0 */
    s15 = 0x1.2f41560000000p-6f; /* 0x31b26: vldr s15, [pc, #432] */
    s2 = 0x1.abf89c0000000p-5f; /* 0x31b2a: vldr s2, [pc, #432] */
    s14 = 0x1.910f2c0000000p-5f; /* 0x31b2e: vldr s14, [pc, #432] */
    s13 = 0x1.f2dd020000000p-7f; /* 0x31b32: vldr s13, [pc, #432] */
    s9 = s9 - (s4 * s15); /* 0x31b36: vmls.f32 s9, s4, s15 */
    s0 = (s19 * s1); /* 0x31b3a: vmul.f32 s0, s19, s1 */
    s1 = (s21 * s1); /* 0x31b3e: vmul.f32 s1, s21, s1 */
    s15 = 0x1.ab38680000000p-6f; /* 0x31b42: vldr s15, [pc, #420] */
    s10 = s10 - (s4 * s14); /* 0x31b46: vmls.f32 s10, s4, s14 */
    s14 = 0x1.1daf7c0000000p-4f; /* 0x31b4a: vldr s14, [pc, #416] */
    s11 = s11 + (s4 * s13); /* 0x31b4e: vmla.f32 s11, s4, s13 */
    s13 = 0x1.fb50be0000000p-5f; /* 0x31b52: vldr s13, [pc, #412] */
    s12 = s12 + (s4 * s2); /* 0x31b56: vmla.f32 s12, s4, s2 */
    s2 = 0x1.2afdb00000000p-6f; /* 0x31b5a: vldr s2, [pc, #408] */
    s5 = s5 - (s0 * s3); /* 0x31b5e: vmls.f32 s5, s0, s3 */
    s6 = s6 + (s1 * s3); /* 0x31b62: vmla.f32 s6, s1, s3 */
    s7 = s7 - (s1 * s3); /* 0x31b66: vmls.f32 s7, s1, s3 */
    s8 = s8 + (s0 * s3); /* 0x31b6a: vmla.f32 s8, s0, s3 */
    r0 = (uintptr_t)((uint8_t *)state + 256); /* 0x31b6e: ldr r0, [pc, #0x188] */
    s0 = (s9 + s18); /* 0x31b70: vadd.f32 s0, s9, s18 */
    s1 = (s10 - s18); /* 0x31b74: vsub.f32 s1, s10, s18 */
    s3 = (s11 + s20); /* 0x31b78: vadd.f32 s3, s11, s20 */
    s4 = (s12 - s20); /* 0x31b7c: vsub.f32 s4, s12, s20 */
    s5 = (s5 + s15); /* 0x31b80: vadd.f32 s5, s5, s15 */
    s6 = (s6 - s14); /* 0x31b84: vsub.f32 s6, s6, s14 */
    s7 = (s7 + s13); /* 0x31b88: vadd.f32 s7, s7, s13 */
    s2 = (s8 - s2); /* 0x31b8c: vsub.f32 s2, s8, s2 */
    r1 = r0 + (0x10); /* 0x31b90: add.w r1, r0, #0x10 */
    *(float *)(r0 + (0)) = s0; /* 0x31b94: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x31b98: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x31b9c: vstr s1, [r0, #8] */
    *(float *)(r0 + (12)) = s3; /* 0x31ba0: vstr s3, [r0, #12] */
    *(float *)(r1 + (0)) = s5; /* 0x31ba4: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s6; /* 0x31ba8: vstr s6, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x31bac: vstr s7, [r1, #8] */
    *(float *)(r1 + (12)) = s2; /* 0x31bb0: vstr s2, [r1, #12] */
    return; /* 0x31bb8: bx lr */
}

static void update_fixed_tone(void)
{
    uintptr_t r0 = 0, r1 = 0, r2 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x31cfc: ldr r2, [pc, #0x100] */
    s2 = -0x1.7380880000000p+1f; /* 0x31cfe: vldr s2, [pc, #192] */
    s3 = 0x1.6701100000000p+1f; /* 0x31d02: vldr s3, [pc, #192] */
    s4 = -0x1.ce021e0000000p-1f; /* 0x31d06: vldr s4, [pc, #192] */
    s15 = 0x1.7081660000000p+1f; /* 0x31d0a: vldr s15, [pc, #196] */
    s14 = 0x1.6a01d60000000p+1f; /* 0x31d0e: vldr s14, [pc, #196] */
    s11 = 0x1.74cfc80000000p+1f; /* 0x31d12: vldr s11, [pc, #204] */
    s10 = 0x1.658d8a0000000p+1f; /* 0x31d16: vldr s10, [pc, #204] */
    s12 = 0x1.d9fe900000000p-1f; /* 0x31d1a: vldr s12, [pc, #188] */
    s5 = 0x1.c8c5220000000p-1f; /* 0x31d1e: vldr s5, [pc, #200] */
    r0 = (uintptr_t)((uint8_t *)state + 144); /* 0x31d22: ldr r0, [pc, #0xd8] */
    s6 = 0x1.1f3fe60000000p-5f; /* 0x31d24: vldr s6, [pc, #196] */
    s7 = 0x1.1167e80000000p-5f; /* 0x31d28: vldr s7, [pc, #196] */
    s8 = 0x1.1f3d820000000p-5f; /* 0x31d2c: vldr s8, [pc, #196] */
    s9 = 0x1.116a4c0000000p-5f; /* 0x31d30: vldr s9, [pc, #196] */
    r1 = r0 + (0x10); /* 0x31d34: add.w r1, r0, #0x10 */
    s0 = *(float *)(r2 + (12)); /* 0x31d3c: vldr s0, [r2, #12] */
    s16 = 0x1.02e70c0000000p+0f; /* 0x31d40: vldr s16, [pc, #152] */
    s17 = 0x1.f3fcf20000000p-1f; /* 0x31d44: vldr s17, [pc, #132] */
    s1 = (s0 * s0); /* 0x31d48: vmul.f32 s1, s0, s0 */
    s2 = (s1 * s2); /* 0x31d4c: vmul.f32 s2, s1, s2 */
    s13 = s1; /* 0x31d50: vmov.f32 s13, s1 */
    s3 = (s1 * s3); /* 0x31d54: vmul.f32 s3, s1, s3 */
    s4 = (s1 * s4); /* 0x31d58: vmul.f32 s4, s1, s4 */
    s1 = s1 - (s0 * s16); /* 0x31d5c: vmls.f32 s1, s0, s16 */
    s16 = s2; /* 0x31d60: vmov.f32 s16, s2 */
    s13 = s13 - (s0 * s17); /* 0x31d64: vmls.f32 s13, s0, s17 */
    s16 = s16 + (s0 * s15); /* 0x31d68: vmla.f32 s16, s0, s15 */
    s15 = s3; /* 0x31d6c: vmov.f32 s15, s3 */
    s2 = s2 + (s0 * s11); /* 0x31d70: vmla.f32 s2, s0, s11 */
    s15 = s15 - (s0 * s14); /* 0x31d74: vmls.f32 s15, s0, s14 */
    s14 = s4; /* 0x31d78: vmov.f32 s14, s4 */
    s3 = s3 - (s0 * s10); /* 0x31d7c: vmls.f32 s3, s0, s10 */
    s14 = s14 + (s0 * s12); /* 0x31d80: vmla.f32 s14, s0, s12 */
    s4 = s4 + (s0 * s5); /* 0x31d84: vmla.f32 s4, s0, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31d88: vstr s1, [r0] */
    s0 = (s13 - s6); /* 0x31d8c: vsub.f32 s0, s13, s6 */
    *(float *)(r0 + (4)) = s2; /* 0x31d90: vstr s2, [r0, #4] */
    s1 = (s16 + s7); /* 0x31d94: vadd.f32 s1, s16, s7 */
    *(float *)(r0 + (8)) = s3; /* 0x31d98: vstr s3, [r0, #8] */
    s5 = (s15 + s8); /* 0x31d9c: vadd.f32 s5, s15, s8 */
    *(float *)(r0 + (12)) = s4; /* 0x31da0: vstr s4, [r0, #12] */
    s6 = (s14 - s9); /* 0x31da4: vsub.f32 s6, s14, s9 */
    *(float *)(r1 + (0)) = s0; /* 0x31da8: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x31dac: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s5; /* 0x31db0: vstr s5, [r1, #8] */
    *(float *)(r1 + (12)) = s6; /* 0x31db4: vstr s6, [r1, #12] */
    return; /* 0x31dbc: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    uintptr_t r0 = (uintptr_t)knob, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int n = 0, z = 0;
    r1 = *(uint16_t *)(r0 + (0)); /* 0x30db2: ldrh r1, [r0] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30db4: ldr r3, [pc, #0x1ac] */
    r1 = r3 + ((r1 << 2)); /* 0x30db6: add.w r1, r3, r1, lsl #2 */
    s1 = 0x1.fae1480000000p-1f; /* 0x30dba: vldr s1, [pc, #428] */
    s0 = *(float *)(r1 + (0)); /* 0x30dbe: vldr s0, [r1] */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x30dc2: ldr r2, [pc, #0x1a8] */
    s0 = (s0 * s1); /* 0x30dc4: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (12)) = s0; /* 0x30dc8: vstr s0, [r2, #12] */
    r1 = *(uint16_t *)(r0 + (2)); /* 0x30dcc: ldrh r1, [r0, #0x2] */
    r1 = r3 + ((r1 << 2)); /* 0x30dce: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30dd2: vldr s0, [r1] */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x30dd6: ldr r1, [pc, #0x198] */
    *(float *)(r2 + (20)) = s0; /* 0x30dd8: vstr s0, [r2, #20] */
    r12 = *(uint16_t *)(r0 + (4)); /* 0x30ddc: ldrh.w r12, [r0, #0x4] */
    s1 = *(float *)(r1 + (0)); /* 0x30de0: vldr s1, [r1] */
    s0 = from_bits(r12); /* 0x30de4: vmov s0, r12 */
    s0 = (float)to_bits(s0); /* 0x30de8: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30dec: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (28)) = s0; /* 0x30df0: vstr s0, [r2, #28] */
    r12 = *(uint16_t *)(r0 + (6)); /* 0x30df4: ldrh.w r12, [r0, #0x6] */
    r3 = r3 + ((r12 << 2)); /* 0x30df8: add.w r3, r3, r12, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x30dfc: vldr s0, [r3] */
    *(float *)(r2 + (36)) = s0; /* 0x30e00: vstr s0, [r2, #36] */
    r3 = *(uint16_t *)(r0 + (8)); /* 0x30e04: ldrh r3, [r0, #0x8] */
    s0 = from_bits(r3); /* 0x30e06: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30e0a: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30e0e: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (44)) = s0; /* 0x30e12: vstr s0, [r2, #44] */
    r0 = *(uint16_t *)(r0 + (10)); /* 0x30e16: ldrh r0, [r0, #0xa] */
    s0 = 0x0.0p+0f; /* 0x30e18: vldr s0, [pc, #344] */
    s2 = s1; /* 0x30e1c: vmov.f32 s2, s1 */
    s1 = from_bits(r0); /* 0x30e20: vmov s1, r0 */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x30e24: ldr r0, [pc, #0x150] */
    r1 = 0x0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x30e26: movs r1, #0x0 */
    s1 = (float)to_bits(s1); /* 0x30e28: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s2); /* 0x30e2c: vmul.f32 s1, s1, s2 */
    *(float *)(r2 + (52)) = s1; /* 0x30e30: vstr s1, [r2, #52] */
    *(float *)(r2 + (0)) = s0; /* 0x30e34: vstr s0, [r2] */
    *(float *)(r2 + (4)) = s0; /* 0x30e38: vstr s0, [r2, #4] */
    *(ScalarWord *)(r0 + (12)) = r1; /* 0x30e3c: str r1, [r0, #0xc] */
    *(ScalarWord *)(r0 + (16)) = r1; /* 0x30e3e: str r1, [r0, #0x10] */
    *(ScalarWord *)(r0 + (20)) = r1; /* 0x30e40: str r1, [r0, #0x14] */
    *(ScalarWord *)(r0 + (24)) = r1; /* 0x30e42: str r1, [r0, #0x18] */
    *(ScalarWord *)(r0 + (28)) = r1; /* 0x30e44: str r1, [r0, #0x1c] */
    *(ScalarWord *)(r0 + (32)) = r1; /* 0x30e46: str r1, [r0, #0x20] */
    *(ScalarWord *)(r0 + (48)) = r1; /* 0x30e48: str r1, [r0, #0x30] */
    *(ScalarWord *)(r0 + (52)) = r1; /* 0x30e4a: str r1, [r0, #0x34] */
    *(ScalarWord *)(r0 + (56)) = r1; /* 0x30e4c: str r1, [r0, #0x38] */
    *(ScalarWord *)(r0 + (60)) = r1; /* 0x30e4e: str r1, [r0, #0x3c] */
    *(ScalarWord *)(r0 + (64)) = r1; /* 0x30e50: str r1, [r0, #0x40] */
    *(ScalarWord *)(r0 + (68)) = r1; /* 0x30e52: str r1, [r0, #0x44] */
    *(ScalarWord *)(r0 + (160)) = r1; /* 0x30e54: str.w r1, [r0, #0xa0] */
    *(ScalarWord *)(r0 + (164)) = r1; /* 0x30e58: str.w r1, [r0, #0xa4] */
    *(ScalarWord *)(r0 + (168)) = r1; /* 0x30e5c: str.w r1, [r0, #0xa8] */
    *(ScalarWord *)(r0 + (172)) = r1; /* 0x30e60: str.w r1, [r0, #0xac] */
    *(ScalarWord *)(r0 + (176)) = r1; /* 0x30e64: str.w r1, [r0, #0xb0] */
    *(ScalarWord *)(r0 + (180)) = r1; /* 0x30e68: str.w r1, [r0, #0xb4] */
    *(ScalarWord *)(r0 + (104)) = r1; /* 0x30e6c: str r1, [r0, #0x68] */
    *(ScalarWord *)(r0 + (108)) = r1; /* 0x30e6e: str r1, [r0, #0x6c] */
    *(ScalarWord *)(r0 + (112)) = r1; /* 0x30e70: str r1, [r0, #0x70] */
    *(ScalarWord *)(r0 + (116)) = r1; /* 0x30e72: str r1, [r0, #0x74] */
    *(ScalarWord *)(r0 + (120)) = r1; /* 0x30e74: str r1, [r0, #0x78] */
    *(ScalarWord *)(r0 + (124)) = r1; /* 0x30e76: str r1, [r0, #0x7c] */
    *(ScalarWord *)(r0 + (128)) = r1; /* 0x30e78: str.w r1, [r0, #0x80] */
    *(ScalarWord *)(r0 + (132)) = r1; /* 0x30e7c: str.w r1, [r0, #0x84] */
    *(ScalarWord *)(r0 + (216)) = r1; /* 0x30e80: str.w r1, [r0, #0xd8] */
    *(ScalarWord *)(r0 + (220)) = r1; /* 0x30e84: str.w r1, [r0, #0xdc] */
    *(ScalarWord *)(r0 + (224)) = r1; /* 0x30e88: str.w r1, [r0, #0xe0] */
    *(ScalarWord *)(r0 + (228)) = r1; /* 0x30e8c: str.w r1, [r0, #0xe4] */
    *(ScalarWord *)(r0 + (232)) = r1; /* 0x30e90: str.w r1, [r0, #0xe8] */
    *(ScalarWord *)(r0 + (236)) = r1; /* 0x30e94: str.w r1, [r0, #0xec] */
    *(ScalarWord *)(r0 + (240)) = r1; /* 0x30e98: str.w r1, [r0, #0xf0] */
    *(ScalarWord *)(r0 + (244)) = r1; /* 0x30e9c: str.w r1, [r0, #0xf4] */
    *(ScalarWord *)(r0 + (272)) = r1; /* 0x30ea0: str.w r1, [r0, #0x110] */
    *(ScalarWord *)(r0 + (276)) = r1; /* 0x30ea4: str.w r1, [r0, #0x114] */
    *(ScalarWord *)(r0 + (280)) = r1; /* 0x30ea8: str.w r1, [r0, #0x118] */
    *(ScalarWord *)(r0 + (284)) = r1; /* 0x30eac: str.w r1, [r0, #0x11c] */
    *(ScalarWord *)(r0 + (288)) = r1; /* 0x30eb0: str.w r1, [r0, #0x120] */
    *(ScalarWord *)(r0 + (292)) = r1; /* 0x30eb4: str.w r1, [r0, #0x124] */
    r1 = 0xa0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x30eb8: movs r1, #0xa0 */
    r0 = r0 + (0x128); /* 0x30eba: add.w r0, r0, #0x128 */
    memset((void *)r0, 0, r1); /* 0x30ebe: bl 0x3012c <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x12c> */
    r1 = (uintptr_t)((uint8_t *)state + 72); /* 0x30ec2: ldr r1, [pc, #0xb4] */
    s1 = 0x1.11bb540000000p+2f; /* 0x30ec4: vldr s1, [pc, #184] */
    s2 = -0x1.0d02060000000p+3f; /* 0x30ec8: vldr s2, [pc, #184] */
    r12 = (uintptr_t)((uint8_t *)state + 56); /* 0x30ecc: ldr.w r12, [pc, #0xc0] */
    r2 = r1 + (0x24); /* 0x30ed0: add.w r2, r1, #0x24 */
    s3 = 0x1.085dbc0000000p+2f; /* 0x30ed4: vldr s3, [pc, #176] */
    *(float *)(r1 + (0)) = s1; /* 0x30ed8: vstr s1, [r1] */
    s4 = -0x1.eb87f60000000p+0f; /* 0x30edc: vldr s4, [pc, #172] */
    *(float *)(r1 + (4)) = s2; /* 0x30ee0: vstr s2, [r1, #4] */
    s5 = 0x1.d7e7300000000p-1f; /* 0x30ee4: vldr s5, [pc, #172] */
    *(float *)(r1 + (8)) = s3; /* 0x30ee8: vstr s3, [r1, #8] */
    s6 = 0x1.0d02060000000p+3f; /* 0x30eec: vldr s6, [pc, #168] */
    *(float *)(r12 + (0)) = s4; /* 0x30ef0: vstr s4, [r12] */
    s7 = 0x1.0c60e40000000p+3f; /* 0x30ef4: vldr s7, [pc, #164] */
    *(float *)(r12 + (4)) = s5; /* 0x30ef8: vstr s5, [r12, #4] */
    s8 = 0x1.5c38140000000p+0f; /* 0x30efc: vldr s8, [pc, #160] */
    *(float *)(r2 + (0)) = s6; /* 0x30f00: vstr s6, [r2] */
    s9 = 0x1.db35140000000p-1f; /* 0x30f04: vldr s9, [pc, #156] */
    *(float *)(r2 + (4)) = s7; /* 0x30f08: vstr s7, [r2, #4] */
    r4 = r12 + (0x8); /* 0x30f0c: add.w r4, r12, #0x8 */
    s10 = 0x1.c6975e0000000p-4f; /* 0x30f10: vldr s10, [pc, #148] */
    *(float *)(r2 + (8)) = s8; /* 0x30f14: vstr s8, [r2, #8] */
    s11 = 0x1.024dd20000000p+0f; /* 0x30f18: vldr s11, [pc, #144] */
    *(float *)(r4 + (0)) = s9; /* 0x30f1c: vstr s9, [r4] */
    r0 = r1 + (0x88); /* 0x30f20: add.w r0, r1, #0x88 */
    s0 = -0x1.fff2e40000000p+0f; /* 0x30f24: vldr s0, [pc, #84] */
    *(float *)(r4 + (4)) = s10; /* 0x30f28: vstr s10, [r4, #4] */
    s12 = 0x1.fb645a0000000p-1f; /* 0x30f2c: vldr s12, [pc, #128] */
    *(float *)(r0 + (0)) = s11; /* 0x30f30: vstr s11, [r0] */
    s13 = 0x1.014e3c0000000p+0f; /* 0x30f34: vldr s13, [pc, #124] */
    *(float *)(r0 + (4)) = s0; /* 0x30f38: vstr s0, [r0, #4] */
    r3 = r0 + (0xc); /* 0x30f3c: add.w r3, r0, #0xc */
    *(float *)(r0 + (8)) = s12; /* 0x30f40: vstr s12, [r0, #8] */
    s14 = 0x1.fd63880000000p-1f; /* 0x30f44: vldr s14, [pc, #112] */
    *(float *)(r3 + (0)) = s13; /* 0x30f48: vstr s13, [r3] */
    *(float *)(r3 + (4)) = s0; /* 0x30f4c: vstr s0, [r3, #4] */
    *(float *)(r3 + (8)) = s14; /* 0x30f50: vstr s14, [r3, #8] */
    update_fixed_tone(); /* 0x30f54: bl 0x31cfc <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x1cfc> */
    update_tone(); /* 0x30f58: bl 0x31814 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x1814> */
    update_presence(); return; /* 0x30f60: b.w 0x31e04 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x1e04> */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    uintptr_t lr = 0, r0 = (uintptr_t)data, r1 = count, r10 = 0, r11 = 0, r12 = 0, r2 = (uintptr_t)knob, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    _Alignas(8) float scratch[17];
    sp = (uintptr_t)scratch;
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30fc0: ldr r3, [pc, #0x3fc] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r6 = r1 - (0x0); /* 0x30fc2: subs r6, r1, #0x0 */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x30fca: ldrh r0, [r2] */
    s1 = 0x1.fae1480000000p-1f; /* 0x30fcc: vldr s1, [pc, #1012] */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x30fd0: ldr r1, [pc, #0x3f4] */
    s16 = 0x0.0p+0f; /* 0x30fd2: vldr s16, [pc, #1016] */
    r12 = r3 + ((r0 << 2)); /* 0x30fd6: add.w r12, r3, r0, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x30fda: ldr r0, [pc, #0x3f4] */
    r7 = (uintptr_t)on; /* 0x30fdc: ldr r7, [sp, #0xb8] */
    r4 = 0x0; /* 0x30fde: mov.w r4, #0x0 */
    s0 = *(float *)(r12 + (0)); /* 0x30fe2: vldr s0, [r12] */
    s0 = (s0 * s1); /* 0x30fe6: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (8)) = s0; /* 0x30fea: vstr s0, [r0, #8] */
    r12 = *(uint16_t *)(r2 + (2)); /* 0x30fee: ldrh.w r12, [r2, #0x2] */
    r12 = r3 + ((r12 << 2)); /* 0x30ff2: add.w r12, r3, r12, lsl #2 */
    s0 = *(float *)(r12 + (0)); /* 0x30ff6: vldr s0, [r12] */
    *(float *)(r0 + (16)) = s0; /* 0x30ffa: vstr s0, [r0, #16] */
    r12 = *(uint16_t *)(r2 + (4)); /* 0x30ffe: ldrh.w r12, [r2, #0x4] */
    s1 = *(float *)(r1 + (0)); /* 0x31002: vldr s1, [r1] */
    s0 = from_bits(r12); /* 0x31006: vmov s0, r12 */
    s0 = (float)to_bits(s0); /* 0x3100a: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x3100e: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (24)) = s0; /* 0x31012: vstr s0, [r0, #24] */
    r12 = *(uint16_t *)(r2 + (6)); /* 0x31016: ldrh.w r12, [r2, #0x6] */
    r3 = r3 + ((r12 << 2)); /* 0x3101a: add.w r3, r3, r12, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x3101e: vldr s0, [r3] */
    *(float *)(r0 + (32)) = s0; /* 0x31022: vstr s0, [r0, #32] */
    r3 = *(uint16_t *)(r2 + (8)); /* 0x31026: ldrh r3, [r2, #0x8] */
    s0 = from_bits(r3); /* 0x31028: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x3102c: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31030: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (40)) = s0; /* 0x31034: vstr s0, [r0, #40] */
    r2 = *(uint16_t *)(r2 + (10)); /* 0x31038: ldrh r2, [r2, #0xa] */
    s0 = from_bits(r2); /* 0x3103a: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x3103e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31042: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (48)) = s0; /* 0x31046: vstr s0, [r0, #48] */
    if (z || n != v) { return; } /* 0x31054: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s17 = 0x1.a36e2e0000000p-14f; /* 0x31058: vldr s17, [pc, #888] */
    s22 = 0x1.02e70c0000000p+0f; /* 0x3105c: vldr s22, [pc, #888] */
    s19 = -0x1.7380880000000p+1f; /* 0x31060: vldr s19, [pc, #888] */
    s23 = 0x1.74cfc80000000p+1f; /* 0x31064: vldr s23, [pc, #888] */
    s20 = 0x1.6701100000000p+1f; /* 0x31068: vldr s20, [pc, #888] */
    s24 = 0x1.658d8a0000000p+1f; /* 0x3106c: vldr s24, [pc, #888] */
    s21 = -0x1.ce021e0000000p-1f; /* 0x31070: vldr s21, [pc, #888] */
    s25 = 0x1.c8c5220000000p-1f; /* 0x31074: vldr s25, [pc, #888] */
L31078:
    r8 = (uintptr_t)((uint8_t *)state + 0); /* 0x31078: ldr.w r8, [pc, #0x354] */
    s0 = *(float *)(r8 + (12)); /* 0x3107c: vldr s0, [r8, #12] */
    s5 = *(float *)(r8 + (8)); /* 0x31080: vldr s5, [r8, #8] */
    fn = s0 < s5; fz = s0 == s5; fv = (s0 != s0) || (s5 != s5); fc = s0 >= s5 || fv; /* 0x31084: vcmp.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31088: vmrs APSR_nzcv, fpscr */
    if (z) { goto L310b6; } /* 0x3108c: beq 0x310b6 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x10b6> */
    fn = s5 < s0; fz = s5 == s0; fv = (s5 != s5) || (s0 != s0); fc = s5 >= s0 || fv; /* 0x3108e: vcmpe.f32 s5, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31092: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L310a8; } /* 0x31096: ble 0x310a8 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x10a8> */
    s0 = (s0 + s17); /* 0x31098: vadd.f32 s0, s0, s17 */
    fn = s0 < s5; fz = s0 == s5; fv = (s0 != s0) || (s5 != s5); fc = s0 >= s5 || fv; /* 0x3109c: vcmpe.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x310a0: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L310ba; } /* 0x310a4: ble 0x310ba <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x10ba> */
    goto L310b6; /* 0x310a6: b 0x310b6 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x10b6> */
L310a8:
    s0 = (s0 - s17); /* 0x310a8: vsub.f32 s0, s0, s17 */
    fn = s0 < s5; fz = s0 == s5; fv = (s0 != s0) || (s5 != s5); fc = s0 >= s5 || fv; /* 0x310ac: vcmpe.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x310b0: vmrs APSR_nzcv, fpscr */
    if (c) { goto L310ba; } /* 0x310b4: bhs 0x310ba <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x10ba> */
L310b6:
    s0 = s5; /* 0x310b6: vmov.f32 s0, s5 */
L310ba:
    *(float *)(r8 + (12)) = s0; /* 0x310ba: vstr s0, [r8, #12] */
    s2 = *(float *)(r8 + (28)); /* 0x310be: vldr s2, [r8, #28] */
    s1 = *(float *)(r8 + (24)); /* 0x310c2: vldr s1, [r8, #24] */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x310c6: vcmp.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x310ca: vmrs APSR_nzcv, fpscr */
    if (z) { goto L310f8; } /* 0x310ce: beq 0x310f8 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x10f8> */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x310d0: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x310d4: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L310ea; } /* 0x310d8: ble 0x310ea <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x10ea> */
    s2 = (s2 + s17); /* 0x310da: vadd.f32 s2, s2, s17 */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x310de: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x310e2: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L310fc; } /* 0x310e6: ble 0x310fc <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x10fc> */
    goto L310f8; /* 0x310e8: b 0x310f8 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x10f8> */
L310ea:
    s2 = (s2 - s17); /* 0x310ea: vsub.f32 s2, s2, s17 */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x310ee: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x310f2: vmrs APSR_nzcv, fpscr */
    if (c) { goto L310fc; } /* 0x310f6: bhs 0x310fc <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x10fc> */
L310f8:
    s2 = s1; /* 0x310f8: vmov.f32 s2, s1 */
L310fc:
    *(float *)(r8 + (28)) = s2; /* 0x310fc: vstr s2, [r8, #28] */
    s2 = *(float *)(r8 + (44)); /* 0x31100: vldr s2, [r8, #44] */
    s1 = *(float *)(r8 + (40)); /* 0x31104: vldr s1, [r8, #40] */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x31108: vcmp.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3110c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3113a; } /* 0x31110: beq 0x3113a <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x113a> */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x31112: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31116: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3112c; } /* 0x3111a: ble 0x3112c <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x112c> */
    s3 = (s2 + s17); /* 0x3111c: vadd.f32 s3, s2, s17 */
    fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; /* 0x31120: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31124: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3113e; } /* 0x31128: ble 0x3113e <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x113e> */
    goto L3113a; /* 0x3112a: b 0x3113a <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x113a> */
L3112c:
    s3 = (s2 - s17); /* 0x3112c: vsub.f32 s3, s2, s17 */
    fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; /* 0x31130: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31134: vmrs APSR_nzcv, fpscr */
    if (c) { goto L3113e; } /* 0x31138: bhs 0x3113e <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x113e> */
L3113a:
    s3 = s1; /* 0x3113a: vmov.f32 s3, s1 */
L3113e:
    *(float *)(r8 + (44)) = s3; /* 0x3113e: vstr s3, [r8, #44] */
    s4 = *(float *)(r8 + (52)); /* 0x31142: vldr s4, [r8, #52] */
    s2 = *(float *)(r8 + (48)); /* 0x31146: vldr s2, [r8, #48] */
    fn = s4 < s2; fz = s4 == s2; fv = (s4 != s4) || (s2 != s2); fc = s4 >= s2 || fv; /* 0x3114a: vcmp.f32 s4, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3114e: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3117c; } /* 0x31152: beq 0x3117c <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x117c> */
    fn = s2 < s4; fz = s2 == s4; fv = (s2 != s2) || (s4 != s4); fc = s2 >= s4 || fv; /* 0x31154: vcmpe.f32 s2, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31158: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3116e; } /* 0x3115c: ble 0x3116e <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x116e> */
    s4 = (s4 + s17); /* 0x3115e: vadd.f32 s4, s4, s17 */
    fn = s4 < s2; fz = s4 == s2; fv = (s4 != s4) || (s2 != s2); fc = s4 >= s2 || fv; /* 0x31162: vcmpe.f32 s4, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31166: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31180; } /* 0x3116a: ble 0x31180 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x1180> */
    goto L3117c; /* 0x3116c: b 0x3117c <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x117c> */
L3116e:
    s4 = (s4 - s17); /* 0x3116e: vsub.f32 s4, s4, s17 */
    fn = s4 < s2; fz = s4 == s2; fv = (s4 != s4) || (s2 != s2); fc = s4 >= s2 || fv; /* 0x31172: vcmpe.f32 s4, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31176: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31180; } /* 0x3117a: bhs 0x31180 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x1180> */
L3117c:
    s4 = s2; /* 0x3117c: vmov.f32 s4, s2 */
L31180:
    *(float *)(r8 + (52)) = s4; /* 0x31180: vstr s4, [r8, #52] */
    r0 = *(uint8_t *)(r7 + (0)); /* 0x31184: ldrb r0, [r7] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x31186: cmp r0, #0x0 */
    if (z) { goto L317e0; } /* 0x31188: beq.w 0x317e0 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x17e0> */
    r0 = (uintptr_t)data; /* 0x3118c: ldr r0, [sp, #0x84] */
    fn = s0 < s5; fz = s0 == s5; fv = (s0 != s0) || (s5 != s5); fc = s0 >= s5 || fv; /* 0x3118e: vcmp.f32 s0, s5 */
    r5 = r0 + ((r4 << 2)); /* 0x31192: add.w r5, r0, r4, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31196: vmrs APSR_nzcv, fpscr */
    s18 = *(float *)(r5 + (0)); /* 0x3119a: vldr s18, [r5] */
    if (z) { goto L31236; } /* 0x3119e: beq 0x31236 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x1236> */
    s10 = 0x1.f3fcf20000000p-1f; /* 0x311a0: vldr s10, [pc, #592] */
    s12 = 0x1.7081660000000p+1f; /* 0x311a4: vldr s12, [pc, #592] */
    s14 = 0x1.6a01d60000000p+1f; /* 0x311a8: vldr s14, [pc, #592] */
    s26 = 0x1.d9fe900000000p-1f; /* 0x311ac: vldr s26, [pc, #592] */
    s11 = 0x1.1f3fe60000000p-5f; /* 0x311b0: vldr s11, [pc, #592] */
    s13 = 0x1.1167e80000000p-5f; /* 0x311b4: vldr s13, [pc, #592] */
    s15 = 0x1.1f3d820000000p-5f; /* 0x311b8: vldr s15, [pc, #592] */
    s27 = 0x1.116a4c0000000p-5f; /* 0x311bc: vldr s27, [pc, #592] */
    s5 = (s0 * s0); /* 0x311c0: vmul.f32 s5, s0, s0 */
    r0 = (uintptr_t)((uint8_t *)state + 144); /* 0x311c4: ldr r0, [pc, #0x24c] */
    r1 = r0 + (0x10); /* 0x311c6: add.w r1, r0, #0x10 */
    s7 = (s5 * s19); /* 0x311ca: vmul.f32 s7, s5, s19 */
    s6 = s5; /* 0x311ce: vmov.f32 s6, s5 */
    s8 = (s5 * s20); /* 0x311d2: vmul.f32 s8, s5, s20 */
    s6 = s6 - (s0 * s10); /* 0x311d6: vmls.f32 s6, s0, s10 */
    s10 = s7; /* 0x311da: vmov.f32 s10, s7 */
    s9 = (s5 * s21); /* 0x311de: vmul.f32 s9, s5, s21 */
    s10 = s10 + (s0 * s12); /* 0x311e2: vmla.f32 s10, s0, s12 */
    s12 = s8; /* 0x311e6: vmov.f32 s12, s8 */
    s5 = s5 - (s0 * s22); /* 0x311ea: vmls.f32 s5, s0, s22 */
    s12 = s12 - (s0 * s14); /* 0x311ee: vmls.f32 s12, s0, s14 */
    s14 = s9; /* 0x311f2: vmov.f32 s14, s9 */
    s7 = s7 + (s0 * s23); /* 0x311f6: vmla.f32 s7, s0, s23 */
    s8 = s8 - (s0 * s24); /* 0x311fa: vmls.f32 s8, s0, s24 */
    s14 = s14 + (s0 * s26); /* 0x311fe: vmla.f32 s14, s0, s26 */
    s9 = s9 + (s0 * s25); /* 0x31202: vmla.f32 s9, s0, s25 */
    *(float *)(r0 + (0)) = s5; /* 0x31206: vstr s5, [r0] */
    s0 = (s6 - s11); /* 0x3120a: vsub.f32 s0, s6, s11 */
    *(float *)(r0 + (4)) = s7; /* 0x3120e: vstr s7, [r0, #4] */
    s5 = (s10 + s13); /* 0x31212: vadd.f32 s5, s10, s13 */
    *(float *)(r0 + (8)) = s8; /* 0x31216: vstr s8, [r0, #8] */
    s6 = (s12 + s15); /* 0x3121a: vadd.f32 s6, s12, s15 */
    *(float *)(r0 + (12)) = s9; /* 0x3121e: vstr s9, [r0, #12] */
    s10 = (s14 - s27); /* 0x31222: vsub.f32 s10, s14, s27 */
    *(float *)(r1 + (0)) = s0; /* 0x31226: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x3122a: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s6; /* 0x3122e: vstr s6, [r1, #8] */
    *(float *)(r1 + (12)) = s10; /* 0x31232: vstr s10, [r1, #12] */
L31236:
    s5 = *(float *)(r8 + (36)); /* 0x31236: vldr s5, [r8, #36] */
    s0 = *(float *)(r8 + (32)); /* 0x3123a: vldr s0, [r8, #32] */
    fn = s5 < s0; fz = s5 == s0; fv = (s5 != s5) || (s0 != s0); fc = s5 >= s0 || fv; /* 0x3123e: vcmp.f32 s5, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31242: vmrs APSR_nzcv, fpscr */
    if (z) { fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; } /* 0x31248: vcmpeq.f32 s3, s1 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x3124c: vmrseq APSR_nzcv, fpscr */
    if (z) { fn = s4 < s2; fz = s4 == s2; fv = (s4 != s4) || (s2 != s2); fc = s4 >= s2 || fv; } /* 0x31250: vcmpeq.f32 s4, s2 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x31254: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L31262; } /* 0x31258: beq 0x31262 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x1262> */
    *(float *)(r8 + (36)) = s0; /* 0x3125a: vstr s0, [r8, #36] */
    update_tone(); /* 0x3125e: bl 0x31814 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x1814> */
L31262:
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31262: ldr r0, [pc, #0x16c] */
    s1 = *(float *)(r0 + (20)); /* 0x31264: vldr s1, [r0, #20] */
    s0 = *(float *)(r0 + (16)); /* 0x31268: vldr s0, [r0, #16] */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x3126c: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31270: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31306; } /* 0x31274: beq 0x31306 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x1306> */
    s1 = 3.000000e+00f; /* 0x31276: vmov.f32 s1, #3.000000e+00 */
    *(float *)(r0 + (20)) = s0; /* 0x3127a: vstr s0, [r0, #20] */
    s0 = (s0 * s1); /* 0x3127e: vmul.f32 s0, s0, s1 */
    s2 = 0x1.4000000000000p+5f; /* 0x31282: vldr s2, [pc, #404] */
    s1 = (s0 / s2); /* 0x31286: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x3128a: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x3128e: bl 0x30418 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x418> */
    s28 = s0; /* 0x31292: vmov.f32 s28, s0 */
    s31 = 0x1.6cbcfa0000000p+0f; /* 0x31296: vldr s31, [pc, #388] */
    s0 = s31; /* 0x3129a: vmov.f32 s0, s31 */
    s0 = stock_lfo(s0, false); /* 0x3129e: bl 0x30a7c <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0xa7c> */
    s1 = 0x1.3333340000000p-1f; /* 0x312a2: vldr s1, [pc, #380] */
    s27 = 1.000000e+00f; /* 0x312a6: vmov.f32 s27, #1.000000e+00 */
    r9 = (uintptr_t)((uint8_t *)state + 320); /* 0x312aa: ldr.w r9, [pc, #0x178] */
    s29 = (s0 / s1); /* 0x312ae: vdiv.f32 s29, s0, s1 */
    s0 = s27; /* 0x312b2: vmov.f32 s0, s27 */
    s0 = s0 + (s29 * s28); /* 0x312b6: vmla.f32 s0, s29, s28 */
    *(float *)(r9 + (0)) = s0; /* 0x312ba: vstr s0, [r9] */
    s0 = s31; /* 0x312be: vmov.f32 s0, s31 */
    s0 = stock_lfo(s0, true); /* 0x312c2: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x2c8> */
    s26 = (s29 / s28); /* 0x312c6: vdiv.f32 s26, s29, s28 */
    s30 = -2.000000e+00f; /* 0x312ca: vmov.f32 s30, #-2.000000e+00 */
    s1 = s27; /* 0x312ce: vmov.f32 s1, s27 */
    s0 = (s0 * s30); /* 0x312d2: vmul.f32 s0, s0, s30 */
    s1 = s1 - (s29 * s28); /* 0x312d6: vmls.f32 s1, s29, s28 */
    r8 = r9 + (0xc); /* 0x312da: add.w r8, r9, #0xc */
    *(float *)(r9 + (4)) = s0; /* 0x312de: vstr s0, [r9, #4] */
    s0 = s31; /* 0x312e2: vmov.f32 s0, s31 */
    *(float *)(r9 + (8)) = s1; /* 0x312e6: vstr s1, [r9, #8] */
    s2 = (s26 + s27); /* 0x312ea: vadd.f32 s2, s26, s27 */
    *(float *)(r8 + (0)) = s2; /* 0x312ee: vstr s2, [r8] */
    s0 = stock_lfo(s0, true); /* 0x312f2: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x2c8> */
    s0 = (s0 * s30); /* 0x312f6: vmul.f32 s0, s0, s30 */
    s1 = (s27 - s26); /* 0x312fa: vsub.f32 s1, s27, s26 */
    *(float *)(r8 + (4)) = s0; /* 0x312fe: vstr s0, [r8, #4] */
    *(float *)(r8 + (8)) = s1; /* 0x31302: vstr s1, [r8, #8] */
L31306:
    r0 = (uintptr_t)((uint8_t *)state + 84); /* 0x31306: ldr r0, [pc, #0x120] */
    r8 = r0 + (0x30); /* 0x31308: add.w r8, r0, #0x30 */
    *(float *)(r0 + (0)) = s18; /* 0x3130c: vstr s18, [r0] */
    r2 = r0 + (0x5c); /* 0x31310: add.w r2, r0, #0x5c */
    flags_add(r0, 0x3c, &n, &z, &c, &v); r0 = r0 + (0x3c); /* 0x31314: adds r0, #0x3c */
    lr = r0 - (0x48); /* 0x31316: sub.w lr, r0, #0x48 */
    r3 = r0 + (0x30); /* 0x3131a: add.w r3, r0, #0x30 */
    s0 = *(float *)(lr + (0)); /* 0x3131e: vldr s0, [lr] */
    s7 = *(float *)(lr + (4)); /* 0x31322: vldr s7, [lr, #4] */
    lr = r0 - (0x3c); /* 0x31326: sub.w lr, r0, #0x3c */
    s1 = (s18 * s0); /* 0x3132a: vmul.f32 s1, s18, s0 */
    s0 = *(float *)(lr + (8)); /* 0x3132e: vldr s0, [lr, #8] */
    lr = r0 - (0x48); /* 0x31332: sub.w lr, r0, #0x48 */
    r1 = r0 + (0x10); /* 0x31336: add.w r1, r0, #0x10 */
    s6 = *(float *)(lr + (8)); /* 0x3133a: vldr s6, [lr, #8] */
    lr = (uintptr_t)((uint8_t *)state + 56); /* 0x3133e: ldr.w lr, [pc, #0xec] */
    r9 = r0 + (0x58); /* 0x31342: add.w r9, r0, #0x58 */
    r10 = r0 + (0x40); /* 0x31346: add.w r10, r0, #0x40 */
    r12 = r0 + (0x64); /* 0x3134a: add.w r12, r0, #0x64 */
    s5 = *(float *)(lr + (0)); /* 0x3134e: vldr s5, [lr] */
    lr = r0 - (0x30); /* 0x31352: sub.w lr, r0, #0x30 */
    r11 = r0 + (0x4c); /* 0x31356: add.w r11, r0, #0x4c */
    s3 = *(float *)(lr + (8)); /* 0x3135a: vldr s3, [lr, #8] */
    lr = (uintptr_t)((uint8_t *)state + 56); /* 0x3135e: ldr.w lr, [pc, #0xcc] */
    s4 = *(float *)(lr + (4)); /* 0x31362: vldr s4, [lr, #4] */
    lr = r0 - (0x3c); /* 0x31366: sub.w lr, r0, #0x3c */
    s2 = *(float *)(lr + (4)); /* 0x3136a: vldr s2, [lr, #4] */
    lr = r0 - (0x30); /* 0x3136e: sub.w lr, r0, #0x30 */
    s1 = s1 + (s2 * s7); /* 0x31372: vmla.f32 s1, s2, s7 */
    s1 = s1 + (s0 * s6); /* 0x31376: vmla.f32 s1, s0, s6 */
    s0 = *(float *)(lr + (4)); /* 0x3137a: vldr s0, [lr, #4] */
    s1 = s1 - (s0 * s5); /* 0x3137e: vmls.f32 s1, s0, s5 */
    s1 = s1 - (s3 * s4); /* 0x31382: vmls.f32 s1, s3, s4 */
    *(float *)(lr + (0)) = s1; /* 0x31386: vstr s1, [lr] */
    lr = r0 - (0x3c); /* 0x3138a: sub.w lr, r0, #0x3c */
    *(float *)(lr + (8)) = s2; /* 0x3138e: vstr s2, [lr, #8] */
    *(float *)(lr + (4)) = s18; /* 0x31392: vstr s18, [lr, #4] */
    lr = r0 - (0x30); /* 0x31396: sub.w lr, r0, #0x30 */
    *(float *)(lr + (8)) = s0; /* 0x3139a: vstr s0, [lr, #8] */
    *(float *)(lr + (4)) = s1; /* 0x3139e: vstr s1, [lr, #4] */
    lr = r0 - (0x18); /* 0x313a2: sub.w lr, r0, #0x18 */
    *(float *)(lr + (0)) = s1; /* 0x313a6: vstr s1, [lr] */
    lr = r0 - (0x24); /* 0x313aa: sub.w lr, r0, #0x24 */
    s0 = *(float *)(lr + (0)); /* 0x313ae: vldr s0, [lr] */
    s7 = *(float *)(lr + (4)); /* 0x313b2: vldr s7, [lr, #4] */
    lr = r0 - (0x18); /* 0x313b6: sub.w lr, r0, #0x18 */
    s0 = (s1 * s0); /* 0x313ba: vmul.f32 s0, s1, s0 */
    goto L31430; /* 0x313be: b 0x31430 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x1430> */
L31430:
    s3 = *(float *)(lr + (8)); /* 0x31430: vldr s3, [lr, #8] */
    lr = r0 - (0x24); /* 0x31434: sub.w lr, r0, #0x24 */
    s4 = *(float *)(r8 + (8)); /* 0x31438: vldr s4, [r8, #8] */
    s6 = *(float *)(lr + (8)); /* 0x3143c: vldr s6, [lr, #8] */
    lr = (uintptr_t)((uint8_t *)state + 64); /* 0x31440: ldr.w lr, [pc, #0x3b0] */
    s8 = *(float *)(lr + (0)); /* 0x31444: vldr s8, [lr] */
    s5 = *(float *)(lr + (4)); /* 0x31448: vldr s5, [lr, #4] */
    lr = r0 - (0x18); /* 0x3144c: sub.w lr, r0, #0x18 */
    s2 = *(float *)(lr + (4)); /* 0x31450: vldr s2, [lr, #4] */
    s0 = s0 + (s2 * s7); /* 0x31454: vmla.f32 s0, s2, s7 */
    s0 = s0 + (s3 * s6); /* 0x31458: vmla.f32 s0, s3, s6 */
    s3 = *(float *)(r8 + (4)); /* 0x3145c: vldr s3, [r8, #4] */
    s0 = s0 - (s3 * s8); /* 0x31460: vmls.f32 s0, s3, s8 */
    s0 = s0 - (s4 * s5); /* 0x31464: vmls.f32 s0, s4, s5 */
    *(float *)(r8 + (0)) = s0; /* 0x31468: vstr s0, [r8] */
    *(float *)(lr + (8)) = s2; /* 0x3146c: vstr s2, [lr, #8] */
    *(float *)(lr + (4)) = s1; /* 0x31470: vstr s1, [lr, #4] */
    *(float *)(r8 + (8)) = s3; /* 0x31474: vstr s3, [r8, #8] */
    *(float *)(r8 + (4)) = s0; /* 0x31478: vstr s0, [r8, #4] */
    *(float *)(r2 + (0)) = s0; /* 0x3147c: vstr s0, [r2] */
    s1 = *(float *)(r0 + (0)); /* 0x31480: vldr s1, [r0] */
    s4 = *(float *)(r0 + (4)); /* 0x31484: vldr s4, [r0, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x31488: vldr s3, [r2, #4] */
    s1 = (s0 * s1); /* 0x3148c: vmul.f32 s1, s0, s1 */
    s14 = *(float *)(r0 + (8)); /* 0x31490: vldr s14, [r0, #8] */
    s6 = *(float *)(r2 + (8)); /* 0x31494: vldr s6, [r2, #8] */
    s13 = *(float *)(r0 + (12)); /* 0x31498: vldr s13, [r0, #12] */
    s1 = s1 + (s3 * s4); /* 0x3149c: vmla.f32 s1, s3, s4 */
    s12 = *(float *)(r2 + (12)); /* 0x314a0: vldr s12, [r2, #12] */
    s11 = *(float *)(r1 + (4)); /* 0x314a4: vldr s11, [r1, #4] */
    s2 = *(float *)(r3 + (4)); /* 0x314a8: vldr s2, [r3, #4] */
    s10 = *(float *)(r1 + (8)); /* 0x314ac: vldr s10, [r1, #8] */
    s5 = *(float *)(r3 + (8)); /* 0x314b0: vldr s5, [r3, #8] */
    s1 = s1 + (s6 * s14); /* 0x314b4: vmla.f32 s1, s6, s14 */
    s8 = *(float *)(r3 + (12)); /* 0x314b8: vldr s8, [r3, #12] */
    s9 = *(float *)(r1 + (12)); /* 0x314bc: vldr s9, [r1, #12] */
    s7 = *(float *)(r1 + (0)); /* 0x314c0: vldr s7, [r1] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x314c4: ldr r0, [pc, #0x330] */
    s1 = s1 + (s12 * s13); /* 0x314c6: vmla.f32 s1, s12, s13 */
    s1 = s1 - (s2 * s11); /* 0x314ca: vmls.f32 s1, s2, s11 */
    s1 = s1 - (s5 * s10); /* 0x314ce: vmls.f32 s1, s5, s10 */
    s1 = s1 - (s8 * s9); /* 0x314d2: vmls.f32 s1, s8, s9 */
    s4 = (s1 / s7); /* 0x314d6: vdiv.f32 s4, s1, s7 */
    *(float *)(r3 + (0)) = s4; /* 0x314da: vstr s4, [r3] */
    *(float *)(r2 + (12)) = s6; /* 0x314de: vstr s6, [r2, #12] */
    *(float *)(r2 + (8)) = s3; /* 0x314e2: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x314e6: vstr s0, [r2, #4] */
    *(float *)(r3 + (12)) = s5; /* 0x314ea: vstr s5, [r3, #12] */
    *(float *)(r3 + (8)) = s2; /* 0x314ee: vstr s2, [r3, #8] */
    *(float *)(r3 + (4)) = s4; /* 0x314f2: vstr s4, [r3, #4] */
    *(float *)(r9 + (0)) = s4; /* 0x314f6: vstr s4, [r9] */
    s0 = *(float *)(r10 + (0)); /* 0x314fa: vldr s0, [r10] */
    s8 = *(float *)(r10 + (4)); /* 0x314fe: vldr s8, [r10, #4] */
    s2 = *(float *)(r9 + (4)); /* 0x31502: vldr s2, [r9, #4] */
    s0 = (s4 * s0); /* 0x31506: vmul.f32 s0, s4, s0 */
    s6 = *(float *)(r10 + (8)); /* 0x3150a: vldr s6, [r10, #8] */
    s5 = *(float *)(r9 + (8)); /* 0x3150e: vldr s5, [r9, #8] */
    s7 = *(float *)(r11 + (4)); /* 0x31512: vldr s7, [r11, #4] */
    s0 = s0 + (s2 * s8); /* 0x31516: vmla.f32 s0, s2, s8 */
    s1 = *(float *)(r12 + (4)); /* 0x3151a: vldr s1, [r12, #4] */
    s9 = *(float *)(r12 + (8)); /* 0x3151e: vldr s9, [r12, #8] */
    s10 = *(float *)(r11 + (8)); /* 0x31522: vldr s10, [r11, #8] */
    s3 = *(float *)(r11 + (0)); /* 0x31526: vldr s3, [r11] */
    s0 = s0 + (s5 * s6); /* 0x3152a: vmla.f32 s0, s5, s6 */
    s0 = s0 - (s1 * s7); /* 0x3152e: vmls.f32 s0, s1, s7 */
    s0 = s0 - (s9 * s10); /* 0x31532: vmls.f32 s0, s9, s10 */
    s26 = (s0 / s3); /* 0x31536: vdiv.f32 s26, s0, s3 */
    *(float *)(r12 + (0)) = s26; /* 0x3153a: vstr s26, [r12] */
    *(float *)(r9 + (8)) = s2; /* 0x3153e: vstr s2, [r9, #8] */
    *(float *)(r9 + (4)) = s4; /* 0x31542: vstr s4, [r9, #4] */
    *(float *)(r12 + (8)) = s1; /* 0x31546: vstr s1, [r12, #8] */
    *(float *)(r12 + (4)) = s26; /* 0x3154a: vstr s26, [r12, #4] */
    *(float *)(r0 + (0)) = s26; /* 0x3154e: vstr s26, [r0] */
    s0 = *(float *)(r0 + (4)); /* 0x31552: vldr s0, [r0, #4] */
    s1 = 3.000000e+00f; /* 0x31556: vmov.f32 s1, #3.000000e+00 */
    r1 = 0x40200000u; /* 0x3155a: ldr r1, [pc, #0x2a0] */
    r3 = sp + (0x30); /* 0x3155c: add r3, sp, #0x30 */
    s9 = 2.000000e+00f; /* 0x3155e: vmov.f32 s9, #2.000000e+00 */
    s2 = 2.500000e+00f; /* 0x31562: vmov.f32 s2, #2.500000e+00 */
    s4 = -3.000000e+00f; /* 0x31566: vmov.f32 s4, #-3.000000e+00 */
    s3 = 1.000000e+00f; /* 0x3156a: vmov.f32 s3, #1.000000e+00 */
    s5 = -1.500000e+01f; /* 0x3156e: vmov.f32 s5, #-1.500000e+01 */
    r12 = sp + (0x8); /* 0x31572: add.w r12, sp, #0x8 */
    s6 = 0x1.0000000000000p-10f; /* 0x31576: vldr s6, [pc, #648] */
    s8 = (s26 - s0); /* 0x3157a: vsub.f32 s8, s26, s0 */
    *(float *)(sp + (48)) = s0; /* 0x3157e: vstr s0, [sp, #48] */
    r0 = 0x0; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x31582: movs r0, #0x0 */
    s7 = (s8 / s1); /* 0x31584: vdiv.f32 s7, s8, s1 */
    s8 = s0; /* 0x31588: vmov.f32 s8, s0 */
    s8 = s8 + (s7 * s9); /* 0x3158c: vmla.f32 s8, s7, s9 */
    s9 = s0; /* 0x31590: vmov.f32 s9, s0 */
    s0 = (s0 + s7); /* 0x31594: vadd.f32 s0, s0, s7 */
    s9 = s9 + (s7 * s1); /* 0x31598: vmla.f32 s9, s7, s1 */
    *(float *)(sp + (52)) = s0; /* 0x3159c: vstr s0, [sp, #52] */
    *(float *)(sp + (56)) = s8; /* 0x315a0: vstr s8, [sp, #56] */
    *(float *)(sp + (60)) = s9; /* 0x315a4: vstr s9, [sp, #60] */
L315a8:
    r2 = r3 + ((r0 << 2)); /* 0x315a8: add.w r2, r3, r0, lsl #2 */
    s0 = *(float *)(r2 + (0)); /* 0x315ac: vldr s0, [r2] */
    r2 = to_bits(s0); /* 0x315b0: vmov r2, s0 */
    fn = s16 < s0; fz = s16 == s0; fv = (s16 != s16) || (s0 != s0); fc = s16 >= s0 || fv; /* 0x315b4: vcmpe.f32 s16, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315b8: vmrs APSR_nzcv, fpscr */
    s1 = -s0; /* 0x315bc: vneg.f32 s1, s0 */
    s1 = (!z && n == v) ? s1 : s0; /* 0x315c0: vselgt.f32 s1, s1, s0 */
    flags_sub(r2, r1, &n, &z, &c, &v); /* 0x315c4: cmp r2, r1 */
    if (n == v) { r2 = r12 + ((r0 << 2)); } /* 0x315c8: addge.w r2, r12, r0, lsl #2 */
    if (n == v) { *(float *)(r2 + (0)) = s2; } /* 0x315cc: vstrge s2, [r2] */
    if (n == v) { goto L3166e; } /* 0x315d0: bge 0x3166e <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x166e> */
    r2 = to_bits(s0); /* 0x315d2: vmov r2, s0 */
    flags_add(r2, 0x3fc00000, &n, &z, &c, &v); /* 0x315d6: cmn.w r2, #0x3fc00000 */
    if (c) { r2 = r12 + ((r0 << 2)); } /* 0x315dc: addhs.w r2, r12, r0, lsl #2 */
    if (c) { *(float *)(r2 + (0)) = s4; } /* 0x315e0: vstrhs s4, [r2] */
    if (c) { goto L3166e; } /* 0x315e4: bhs 0x3166e <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x166e> */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x315e6: vcmpe.f32 s0, #0 */
    r2 = r12 + ((r0 << 2)); /* 0x315ea: add.w r2, r12, r0, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315ee: vmrs APSR_nzcv, fpscr */
    s0 = (s1 * s5); /* 0x315f2: vmul.f32 s0, s1, s5 */
    if (z || n != v) { goto L31632; } /* 0x315f6: ble 0x31632 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x1632> */
    s7 = s3; /* 0x315f8: vmov.f32 s7, s3 */
    s7 = s7 + (s0 * s6); /* 0x315fc: vmla.f32 s7, s0, s6 */
    s0 = (s7 * s7); /* 0x31600: vmul.f32 s0, s7, s7 */
    s0 = (s0 * s0); /* 0x31604: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31608: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3160c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31610: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31614: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31618: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3161c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31620: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31624: vmul.f32 s0, s0, s0 */
    s0 = (s3 - s0); /* 0x31628: vsub.f32 s0, s3, s0 */
    s0 = (s0 * s2); /* 0x3162c: vmul.f32 s0, s0, s2 */
    goto L3166a; /* 0x31630: b 0x3166a <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x166a> */
L31632:
    s1 = s3; /* 0x31632: vmov.f32 s1, s3 */
    s1 = s1 + (s0 * s6); /* 0x31636: vmla.f32 s1, s0, s6 */
    s0 = (s1 * s1); /* 0x3163a: vmul.f32 s0, s1, s1 */
    s0 = (s0 * s0); /* 0x3163e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31642: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31646: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3164a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3164e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31652: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31656: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3165a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3165e: vmul.f32 s0, s0, s0 */
    s0 = (s3 - s0); /* 0x31662: vsub.f32 s0, s3, s0 */
    s0 = (s0 * s4); /* 0x31666: vmul.f32 s0, s0, s4 */
L3166a:
    *(float *)(r2 + (0)) = s0; /* 0x3166a: vstr s0, [r2] */
L3166e:
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x3166e: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x31670: cmp r0, #0x4 */
    if (n != v) { goto L315a8; } /* 0x31672: blt 0x315a8 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x15a8> */
    r1 = (uintptr_t)((uint8_t *)state + 368); /* 0x31674: ldr r1, [pc, #0x18c] */
    r2 = 0x90; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x31676: movs r2, #0x90 */
    s18 = s16; /* 0x31678: vmov.f32 s18, s16 */
    r8 = r1; /* 0x3167c: mov r8, r1 */
    r0 = r8 + (0x10); /* 0x3167e: add.w r0, r8, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x31682: bl 0x300b2 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0xb2> */
    s0 = *(float *)(sp + (8)); /* 0x31686: vldr s0, [sp, #8] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 1028); /* 0x3168a: ldr r3, [pc, #0x17c] */
    r0 = 0x27; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x3168c: movs r0, #0x27 */
    *(float *)(r8 + (12)) = s0; /* 0x3168e: vstr s0, [r8, #12] */
    s0 = *(float *)(sp + (12)); /* 0x31692: vldr s0, [sp, #12] */
    *(float *)(r8 + (8)) = s0; /* 0x31696: vstr s0, [r8, #8] */
    s0 = *(float *)(sp + (16)); /* 0x3169a: vldr s0, [sp, #16] */
    *(float *)(r8 + (4)) = s0; /* 0x3169e: vstr s0, [r8, #4] */
    s0 = *(float *)(sp + (20)); /* 0x316a2: vldr s0, [sp, #20] */
    *(float *)(r8 + (0)) = s0; /* 0x316a6: vstr s0, [r8] */
L316ac:
    r1 = r3 + ((r0 << 2)); /* 0x316ac: add.w r1, r3, r0, lsl #2 */
    r2 = r8 + ((r0 << 2)); /* 0x316b0: add.w r2, r8, r0, lsl #2 */
    s3 = *(float *)(r1 + (0)); /* 0x316b4: vldr s3, [r1] */
    s2 = *(float *)(r2 + (0)); /* 0x316b8: vldr s2, [r2] */
    s0 = *(float *)(r1 + (-4)); /* 0x316bc: vldr s0, [r1, #-4] */
    s1 = *(float *)(r2 + (-4)); /* 0x316c0: vldr s1, [r2, #-4] */
    s18 = s18 + (s3 * s2); /* 0x316c4: vmla.f32 s18, s3, s2 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x316c8: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x316ca: cmp.w r0, #0xffffffff */
    s18 = s18 + (s0 * s1); /* 0x316ce: vmla.f32 s18, s0, s1 */
    if (!z && n == v) { goto L316ac; } /* 0x316d2: bgt 0x316ac <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x16ac> */
    s0 = 0x1.4ccccc0000000p-1f; /* 0x316d4: vldr s0, [pc, #308] */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x316d8: ldr r2, [pc, #0x11c] */
    r1 = (uintptr_t)((uint8_t *)state + 288); /* 0x316da: ldr r1, [pc, #0x134] */
    s4 = (s18 * s0); /* 0x316dc: vmul.f32 s4, s18, s0 */
    *(float *)(r2 + (4)) = s26; /* 0x316e0: vstr s26, [r2, #4] */
    r10 = r1 - (0x20); /* 0x316e4: sub.w r10, r1, #0x20 */
    *(float *)(r1 + (0)) = s4; /* 0x316e8: vstr s4, [r1] */
    s0 = *(float *)(r10 + (0)); /* 0x316ec: vldr s0, [r10] */
    s14 = *(float *)(r10 + (4)); /* 0x316f0: vldr s14, [r10, #4] */
    s1 = *(float *)(r1 + (4)); /* 0x316f4: vldr s1, [r1, #4] */
    s0 = (s4 * s0); /* 0x316f8: vmul.f32 s0, s4, s0 */
    s13 = *(float *)(r10 + (8)); /* 0x316fc: vldr s13, [r10, #8] */
    s6 = *(float *)(r1 + (8)); /* 0x31700: vldr s6, [r1, #8] */
    s5 = *(float *)(r10 + (12)); /* 0x31704: vldr s5, [r10, #12] */
    s0 = s0 + (s1 * s14); /* 0x31708: vmla.f32 s0, s1, s14 */
    s7 = *(float *)(r1 + (12)); /* 0x3170c: vldr s7, [r1, #12] */
    r0 = r1 + (0x10); /* 0x31710: add.w r0, r1, #0x10 */
    r12 = r0 - (0x20); /* 0x31714: sub.w r12, r0, #0x20 */
    s3 = *(float *)(r0 + (4)); /* 0x31718: vldr s3, [r0, #4] */
    s12 = *(float *)(r12 + (4)); /* 0x3171c: vldr s12, [r12, #4] */
    s0 = s0 + (s6 * s13); /* 0x31720: vmla.f32 s0, s6, s13 */
    s11 = *(float *)(r12 + (8)); /* 0x31724: vldr s11, [r12, #8] */
    s2 = *(float *)(r0 + (8)); /* 0x31728: vldr s2, [r0, #8] */
    s9 = *(float *)(r0 + (12)); /* 0x3172c: vldr s9, [r0, #12] */
    s10 = *(float *)(r12 + (12)); /* 0x31730: vldr s10, [r12, #12] */
    s8 = *(float *)(r12 + (0)); /* 0x31734: vldr s8, [r12] */
    s0 = s0 + (s7 * s5); /* 0x31738: vmla.f32 s0, s7, s5 */
    r9 = r0 + (0x28); /* 0x3173c: add.w r9, r0, #0x28 */
    r3 = r0 + (0x10); /* 0x31740: add.w r3, r0, #0x10 */
    r8 = r0 + (0x34); /* 0x31744: add.w r8, r0, #0x34 */
    r11 = r0 + (0x1c); /* 0x31748: add.w r11, r0, #0x1c */
    s0 = s0 - (s3 * s12); /* 0x3174c: vmls.f32 s0, s3, s12 */
    s0 = s0 - (s2 * s11); /* 0x31750: vmls.f32 s0, s2, s11 */
    s0 = s0 - (s9 * s10); /* 0x31754: vmls.f32 s0, s9, s10 */
    s5 = (s0 / s8); /* 0x31758: vdiv.f32 s5, s0, s8 */
    *(float *)(r0 + (0)) = s5; /* 0x3175c: vstr s5, [r0] */
    *(float *)(r1 + (12)) = s6; /* 0x31760: vstr s6, [r1, #12] */
    *(float *)(r1 + (8)) = s1; /* 0x31764: vstr s1, [r1, #8] */
    *(float *)(r1 + (4)) = s4; /* 0x31768: vstr s4, [r1, #4] */
    *(float *)(r0 + (12)) = s2; /* 0x3176c: vstr s2, [r0, #12] */
    *(float *)(r0 + (8)) = s3; /* 0x31770: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s5; /* 0x31774: vstr s5, [r0, #4] */
    s0 = *(float *)(r2 + (28)); /* 0x31778: vldr s0, [r2, #28] */
    s2 = (s5 * s0); /* 0x3177c: vmul.f32 s2, s5, s0 */
    *(float *)(r9 + (0)) = s2; /* 0x31780: vstr s2, [r9] */
    s1 = *(float *)(r3 + (0)); /* 0x31784: vldr s1, [r3] */
    s10 = *(float *)(r3 + (4)); /* 0x31788: vldr s10, [r3, #4] */
    s3 = *(float *)(r9 + (4)); /* 0x3178c: vldr s3, [r9, #4] */
    s1 = (s2 * s1); /* 0x31790: vmul.f32 s1, s2, s1 */
    s9 = *(float *)(r3 + (8)); /* 0x31794: vldr s9, [r3, #8] */
    s8 = *(float *)(r9 + (8)); /* 0x31798: vldr s8, [r9, #8] */
    s7 = *(float *)(r11 + (4)); /* 0x3179c: vldr s7, [r11, #4] */
    s1 = s1 + (s3 * s10); /* 0x317a0: vmla.f32 s1, s3, s10 */
    s0 = *(float *)(r8 + (4)); /* 0x317a4: vldr s0, [r8, #4] */
    s4 = *(float *)(r8 + (8)); /* 0x317a8: vldr s4, [r8, #8] */
    s6 = *(float *)(r11 + (8)); /* 0x317ac: vldr s6, [r11, #8] */
    s5 = *(float *)(r11 + (0)); /* 0x317b0: vldr s5, [r11] */
    s1 = s1 + (s8 * s9); /* 0x317b4: vmla.f32 s1, s8, s9 */
    s1 = s1 - (s0 * s7); /* 0x317b8: vmls.f32 s1, s0, s7 */
    s1 = s1 - (s4 * s6); /* 0x317bc: vmls.f32 s1, s4, s6 */
    s4 = (s1 / s5); /* 0x317c0: vdiv.f32 s4, s1, s5 */
    *(float *)(r8 + (0)) = s4; /* 0x317c4: vstr s4, [r8] */
    *(float *)(r9 + (8)) = s3; /* 0x317c8: vstr s3, [r9, #8] */
    *(float *)(r9 + (4)) = s2; /* 0x317cc: vstr s2, [r9, #4] */
    *(float *)(r8 + (8)) = s0; /* 0x317d0: vstr s0, [r8, #8] */
    *(float *)(r8 + (4)) = s4; /* 0x317d4: vstr s4, [r8, #4] */
    *(float *)(r5 + (0)) = s4; /* 0x317d8: vstr s4, [r5] */
    *(float *)(r5 + (4)) = s4; /* 0x317dc: vstr s4, [r5, #4] */
L317e0:
    flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x317e0: adds r4, r4, #0x2 */
    flags_sub(r4, r6, &n, &z, &c, &v); /* 0x317e2: cmp r4, r6 */
    if (n != v) { goto L31078; } /* 0x317e4: blt.w 0x31078 <_binary__workspace_AmperoMini_Effects_stock_AMP_25_Marshell800_bin_start+0x1078> */
    return; /* 0x317f0: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
