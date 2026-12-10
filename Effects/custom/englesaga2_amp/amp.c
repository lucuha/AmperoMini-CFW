/* C transcription of AMP/33_EngleSaga2.bin. SHA-256: a376483d9ad63ee7ae482aebbb223e635bba7931bb306cbb18f1ca170b018655. */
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

static float state[164];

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
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s16 = 0, s17 = 0, s18 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x321d2: ldr r0, [pc, #0x118] */
    s0 = *(float *)(r0 + (20)); /* 0x321d8: vldr s0, [r0, #20] */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x321dc: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x321e0: vmrs APSR_nzcv, fpscr */
    if (z) { s0 = 0x1.47ae140000000p-7f; } /* 0x321e6: vldreq s0, [pc, #264] */
    if (z) { *(float *)(r0 + (20)) = s0; } /* 0x321ea: vstreq s0, [r0, #20] */
    s1 = s0; /* 0x321ee: vmov.f32 s1, s0 */
    s2 = 1.200000e+01f; /* 0x321f2: vmov.f32 s2, #1.200000e+01 */
    s0 = -6.000000e+00f; /* 0x321f6: vmov.f32 s0, #-6.000000e+00 */
    s16 = 0x0.0p+0f; /* 0x321fa: vldr s16, [pc, #248] */
    s0 = s0 + (s1 * s2); /* 0x321fe: vmla.f32 s0, s1, s2 */
    s2 = 2.000000e+01f; /* 0x32202: vmov.f32 s2, #2.000000e+01 */
    s1 = (s0 / s2); /* 0x32206: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x3220a: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x3220e: bl 0x30418 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x418> */
    s17 = s0; /* 0x32212: vmov.f32 s17, s0 */
    s1 = s16; /* 0x32216: vmov.f32 s1, s16 */
    s0 = 1.000000e+01f; /* 0x3221a: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x3221e: bl 0x30418 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x418> */
    s16 = s0; /* 0x32222: vmov.f32 s16, s0 */
    s0 = 0x1.23ca620000000p-3f; /* 0x32226: vldr s0, [pc, #208] */
    s0 = stock_lfo_tan(s0); /* 0x3222a: bl 0x30c0c <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0xc0c> */
    s2 = s0; /* 0x3222e: vmov.f32 s2, s0 */
    s0 = 0x1.757dee0000000p-8f; /* 0x32232: vldr s0, [pc, #200] */
    s18 = s2; /* 0x32236: vmov.f32 s18, s2 */
    s0 = stock_lfo_tan(s0); /* 0x3223a: bl 0x30c0c <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0xc0c> */
    s1 = 1.000000e+00f; /* 0x3223e: vmov.f32 s1, #1.000000e+00 */
    s2 = 2.000000e+00f; /* 0x32242: vmov.f32 s2, #2.000000e+00 */
    s3 = (s1 / s16); /* 0x32246: vdiv.f32 s3, s1, s16 */
    s7 = (s17 + s1); /* 0x3224a: vadd.f32 s7, s17, s1 */
    s5 = (s16 + s1); /* 0x3224e: vadd.f32 s5, s16, s1 */
    r0 = (uintptr_t)((uint8_t *)state + 316); /* 0x32252: ldr r0, [pc, #0xac] */
    r1 = (uintptr_t)((uint8_t *)state + 64); /* 0x32254: ldr r1, [pc, #0xac] */
    s4 = (s1 / s17); /* 0x32256: vdiv.f32 s4, s1, s17 */
    s10 = (s3 + s1); /* 0x3225a: vadd.f32 s10, s3, s1 */
    s6 = (s2 / s7); /* 0x3225e: vdiv.f32 s6, s2, s7 */
    s3 = (s4 + s1); /* 0x32262: vadd.f32 s3, s4, s1 */
    s4 = s1; /* 0x32266: vmov.f32 s4, s1 */
    s9 = (s2 / s5); /* 0x3226a: vdiv.f32 s9, s2, s5 */
    s5 = s1; /* 0x3226e: vmov.f32 s5, s1 */
    s7 = (s2 / s3); /* 0x32272: vdiv.f32 s7, s2, s3 */
    s3 = s1; /* 0x32276: vmov.f32 s3, s1 */
    s3 = s3 + (s0 * s9); /* 0x3227a: vmla.f32 s3, s0, s9 */
    s5 = -s5 + (s0 * s9); /* 0x3227e: vnmls.f32 s5, s0, s9 */
    s9 = (s18 + s6); /* 0x32282: vadd.f32 s9, s18, s6 */
    s6 = (s18 - s6); /* 0x32286: vsub.f32 s6, s18, s6 */
    s8 = (s2 / s10); /* 0x3228a: vdiv.f32 s8, s2, s10 */
    s10 = (s18 + s7); /* 0x3228e: vadd.f32 s10, s18, s7 */
    s2 = (s18 - s7); /* 0x32292: vsub.f32 s2, s18, s7 */
    s7 = (s9 * s5); /* 0x32296: vmul.f32 s7, s9, s5 */
    s5 = (s6 * s5); /* 0x3229a: vmul.f32 s5, s6, s5 */
    s7 = s7 + (s6 * s3); /* 0x3229e: vmla.f32 s7, s6, s3 */
    s4 = s4 + (s0 * s8); /* 0x322a2: vmla.f32 s4, s0, s8 */
    s1 = -s1 + (s0 * s8); /* 0x322a6: vnmls.f32 s1, s0, s8 */
    s0 = (s9 * s3); /* 0x322aa: vmul.f32 s0, s9, s3 */
    s8 = (s10 * s4); /* 0x322ae: vmul.f32 s8, s10, s4 */
    s4 = (s2 * s4); /* 0x322b2: vmul.f32 s4, s2, s4 */
    s3 = (s5 / s0); /* 0x322b6: vdiv.f32 s3, s5, s0 */
    s8 = s8 + (s2 * s1); /* 0x322ba: vmla.f32 s8, s2, s1 */
    s9 = (s10 * s1); /* 0x322be: vmul.f32 s9, s10, s1 */
    s2 = (s4 / s0); /* 0x322c2: vdiv.f32 s2, s4, s0 */
    s1 = (s9 / s0); /* 0x322c6: vdiv.f32 s1, s9, s0 */
    s4 = (s8 / s0); /* 0x322ca: vdiv.f32 s4, s8, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x322ce: vstr s1, [r0] */
    s5 = (s7 / s0); /* 0x322d2: vdiv.f32 s5, s7, s0 */
    *(float *)(r0 + (4)) = s4; /* 0x322d6: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x322da: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s5; /* 0x322de: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x322e2: vstr s3, [r1, #4] */
    return; /* 0x322ea: pop {r4, pc} */
}

static void update_tone(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31bb0: ldr r0, [pc, #0x3a0] */
    s5 = 0x1.1eb0420000000p+0f; /* 0x31bb2: vldr s5, [pc, #932] */
    s6 = 0x1.2b5b220000000p-6f; /* 0x31bb6: vldr s6, [pc, #932] */
    s3 = 0x1.70a8320000000p+1f; /* 0x31bba: vldr s3, [pc, #932] */
    s0 = 0x1.5a6fc00000000p-8f; /* 0x31bbe: vldr s0, [pc, #932] */
    s2 = *(float *)(r0 + (36)); /* 0x31bc2: vldr s2, [r0, #36] */
    s1 = *(float *)(r0 + (44)); /* 0x31bc6: vldr s1, [r0, #44] */
    s17 = 0x1.a7ef9a0000000p-8f; /* 0x31bca: vldr s17, [pc, #924] */
    s16 = 0x1.8ee0320000000p+1f; /* 0x31bce: vldr s16, [pc, #924] */
    s10 = 0x1.17fb340000000p-6f; /* 0x31bd2: vldr s10, [pc, #924] */
    s4 = 0x1.c47dde0000000p-1f; /* 0x31bd6: vldr s4, [pc, #924] */
    s5 = (s2 * s5); /* 0x31bda: vmul.f32 s5, s2, s5 */
    s6 = (s1 * s6); /* 0x31bde: vmul.f32 s6, s1, s6 */
    s7 = (s2 * s3); /* 0x31be2: vmul.f32 s7, s2, s3 */
    s8 = (s1 * s0); /* 0x31be6: vmul.f32 s8, s1, s0 */
    s18 = 0x1.d5da820000000p-5f; /* 0x31bea: vldr s18, [pc, #908] */
    s14 = 0x1.88ec380000000p-1f; /* 0x31bee: vldr s14, [pc, #908] */
    s15 = 0x1.4144da0000000p-3f; /* 0x31bf2: vldr s15, [pc, #908] */
    s13 = 0x1.16d24e0000000p+1f; /* 0x31bf6: vldr s13, [pc, #908] */
    s11 = 0x1.2424520000000p-3f; /* 0x31bfa: vldr s11, [pc, #908] */
    s12 = 0x1.0700680000000p+1f; /* 0x31bfe: vldr s12, [pc, #908] */
    s9 = 0x1.614d9e0000000p-5f; /* 0x31c02: vldr s9, [pc, #908] */
    s3 = 0x1.49a4b40000000p-1f; /* 0x31c06: vldr s3, [pc, #908] */
    s5 = s5 - (s1 * s17); /* 0x31c0a: vmls.f32 s5, s1, s17 */
    s6 = s6 - (s2 * s16); /* 0x31c0e: vmls.f32 s6, s2, s16 */
    s7 = s7 - (s1 * s10); /* 0x31c12: vmls.f32 s7, s1, s10 */
    s8 = s8 - (s2 * s4); /* 0x31c16: vmls.f32 s8, s2, s4 */
    s0 = *(float *)(r0 + (52)); /* 0x31c1a: vldr s0, [r0, #52] */
    s17 = 0x1.61c0d20000000p+1f; /* 0x31c1e: vldr s17, [pc, #888] */
    s16 = 0x1.f08a980000000p+2f; /* 0x31c22: vldr s16, [pc, #888] */
    s10 = 0x1.cf1f960000000p+2f; /* 0x31c26: vldr s10, [pc, #888] */
    s4 = 0x1.1eead00000000p+1f; /* 0x31c2a: vldr s4, [pc, #888] */
    s5 = s5 + (s0 * s18); /* 0x31c2e: vmla.f32 s5, s0, s18 */
    s6 = s6 - (s0 * s15); /* 0x31c32: vmls.f32 s6, s0, s15 */
    s7 = s7 + (s0 * s11); /* 0x31c36: vmla.f32 s7, s0, s11 */
    s8 = s8 - (s0 * s9); /* 0x31c3a: vmls.f32 s8, s0, s9 */
    s14 = (s2 * s14); /* 0x31c3e: vmul.f32 s14, s2, s14 */
    s13 = (s2 * s13); /* 0x31c42: vmul.f32 s13, s2, s13 */
    s12 = (s2 * s12); /* 0x31c46: vmul.f32 s12, s2, s12 */
    s3 = (s2 * s3); /* 0x31c4a: vmul.f32 s3, s2, s3 */
    s15 = 0x1.20a3580000000p-5f; /* 0x31c4e: vldr s15, [pc, #856] */
    s11 = 0x1.9c97960000000p-4f; /* 0x31c52: vldr s11, [pc, #856] */
    s9 = 0x1.87d23c0000000p-4f; /* 0x31c56: vldr s9, [pc, #856] */
    s19 = 0x1.ee316c0000000p-6f; /* 0x31c5a: vldr s19, [pc, #856] */
    s5 = s5 + (s14 * s1); /* 0x31c5e: vmla.f32 s5, s14, s1 */
    s6 = s6 - (s13 * s1); /* 0x31c62: vmls.f32 s6, s13, s1 */
    s7 = s7 + (s12 * s1); /* 0x31c66: vmla.f32 s7, s12, s1 */
    s8 = s8 - (s3 * s1); /* 0x31c6a: vmls.f32 s8, s3, s1 */
    s21 = (s2 * s17); /* 0x31c6e: vmul.f32 s21, s2, s17 */
    s20 = (s2 * s16); /* 0x31c72: vmul.f32 s20, s2, s16 */
    s10 = (s2 * s10); /* 0x31c76: vmul.f32 s10, s2, s10 */
    s4 = (s2 * s4); /* 0x31c7a: vmul.f32 s4, s2, s4 */
    s12 = 0x1.ed7cc60000000p-7f; /* 0x31c7e: vldr s12, [pc, #824] */
    s14 = 0x1.eb851e0000000p-5f; /* 0x31c82: vldr s14, [pc, #824] */
    s13 = 0x1.a774380000000p-7f; /* 0x31c86: vldr s13, [pc, #824] */
    s18 = 0x1.4382440000000p+1f; /* 0x31c8a: vldr s18, [pc, #824] */
    s17 = 0x1.e1c1220000000p+2f; /* 0x31c8e: vldr s17, [pc, #824] */
    s16 = 0x1.de3ede0000000p+2f; /* 0x31c92: vldr s16, [pc, #824] */
    s3 = 0x1.3c7dbc0000000p+1f; /* 0x31c96: vldr s3, [pc, #824] */
    s5 = s5 + (s21 * s0); /* 0x31c9a: vmla.f32 s5, s21, s0 */
    s6 = s6 - (s20 * s0); /* 0x31c9e: vmls.f32 s6, s20, s0 */
    s7 = s7 + (s10 * s0); /* 0x31ca2: vmla.f32 s7, s10, s0 */
    s8 = s8 - (s4 * s0); /* 0x31ca6: vmls.f32 s8, s4, s0 */
    s15 = (s1 * s15); /* 0x31caa: vmul.f32 s15, s1, s15 */
    s11 = (s1 * s11); /* 0x31cae: vmul.f32 s11, s1, s11 */
    s9 = (s1 * s9); /* 0x31cb2: vmul.f32 s9, s1, s9 */
    s19 = (s1 * s19); /* 0x31cb6: vmul.f32 s19, s1, s19 */
    s10 = 0x1.e1864e0000000p-6f; /* 0x31cba: vldr s10, [pc, #792] */
    s21 = 0x1.d266540000000p-6f; /* 0x31cbe: vldr s21, [pc, #792] */
    s23 = 0x1.5fe6ec0000000p-4f; /* 0x31cc2: vldr s23, [pc, #792] */
    s25 = 0x1.62011c0000000p-4f; /* 0x31cc6: vldr s25, [pc, #792] */
    s4 = 0x1.dacf0e0000000p-6f; /* 0x31cca: vldr s4, [pc, #792] */
    s20 = (s2 * s18); /* 0x31cce: vmul.f32 s20, s2, s18 */
    s18 = (s2 * s17); /* 0x31cd2: vmul.f32 s18, s2, s17 */
    s17 = (s2 * s16); /* 0x31cd6: vmul.f32 s17, s2, s16 */
    s5 = s5 - (s15 * s0); /* 0x31cda: vmls.f32 s5, s15, s0 */
    s6 = s6 + (s11 * s0); /* 0x31cde: vmla.f32 s6, s11, s0 */
    s7 = s7 - (s9 * s0); /* 0x31ce2: vmls.f32 s7, s9, s0 */
    s8 = s8 + (s19 * s0); /* 0x31ce6: vmla.f32 s8, s19, s0 */
    s16 = (s2 * s3); /* 0x31cea: vmul.f32 s16, s2, s3 */
    s3 = (s0 * s0); /* 0x31cee: vmul.f32 s3, s0, s0 */
    s15 = 0x1.6a2c180000000p-7f; /* 0x31cf2: vldr s15, [pc, #756] */
    s19 = 0x1.2d16720000000p-7f; /* 0x31cf6: vldr s19, [pc, #756] */
    s22 = 0x1.3c5c3c0000000p-6f; /* 0x31cfa: vldr s22, [pc, #756] */
    s24 = 0x1.b93d680000000p-5f; /* 0x31cfe: vldr s24, [pc, #756] */
    s26 = 0x1.97f07c0000000p-5f; /* 0x31d02: vldr s26, [pc, #756] */
    s28 = 0x1.f384b20000000p-7f; /* 0x31d06: vldr s28, [pc, #756] */
    s5 = s5 - (s20 * s3); /* 0x31d0a: vmls.f32 s5, s20, s3 */
    s6 = s6 + (s18 * s3); /* 0x31d0e: vmla.f32 s6, s18, s3 */
    s7 = s7 - (s17 * s3); /* 0x31d12: vmls.f32 s7, s17, s3 */
    s8 = s8 + (s16 * s3); /* 0x31d16: vmla.f32 s8, s16, s3 */
    s27 = (s1 * s4); /* 0x31d1a: vmul.f32 s27, s1, s4 */
    s9 = (s2 * s12); /* 0x31d1e: vmul.f32 s9, s2, s12 */
    s10 = (s1 * s10); /* 0x31d22: vmul.f32 s10, s1, s10 */
    s11 = (s2 * s13); /* 0x31d26: vmul.f32 s11, s2, s13 */
    s21 = (s1 * s21); /* 0x31d2a: vmul.f32 s21, s1, s21 */
    s23 = (s1 * s23); /* 0x31d2e: vmul.f32 s23, s1, s23 */
    s25 = (s1 * s25); /* 0x31d32: vmul.f32 s25, s1, s25 */
    s4 = (s1 * s1); /* 0x31d36: vmul.f32 s4, s1, s1 */
    s14 = (s1 * s14); /* 0x31d3a: vmul.f32 s14, s1, s14 */
    s16 = 0x1.541e860000000p-6f; /* 0x31d3e: vldr s16, [pc, #704] */
    s17 = 0x1.0008940000000p-5f; /* 0x31d42: vldr s17, [pc, #704] */
    s18 = 0x1.e54ce60000000p-5f; /* 0x31d46: vldr s18, [pc, #704] */
    s20 = 0x1.3b53d40000000p-6f; /* 0x31d4a: vldr s20, [pc, #704] */
    s9 = s9 + (s1 * s15); /* 0x31d4e: vmla.f32 s9, s1, s15 */
    s10 = s10 - (s2 * s12); /* 0x31d52: vmls.f32 s10, s2, s12 */
    s11 = s11 - (s1 * s19); /* 0x31d56: vmls.f32 s11, s1, s19 */
    s5 = s5 + (s21 * s3); /* 0x31d5a: vmla.f32 s5, s21, s3 */
    s6 = s6 - (s23 * s3); /* 0x31d5e: vmls.f32 s6, s23, s3 */
    s7 = s7 + (s25 * s3); /* 0x31d62: vmla.f32 s7, s25, s3 */
    s8 = s8 - (s27 * s3); /* 0x31d66: vmls.f32 s8, s27, s3 */
    s15 = (s4 * s22); /* 0x31d6a: vmul.f32 s15, s4, s22 */
    s19 = (s4 * s24); /* 0x31d6e: vmul.f32 s19, s4, s24 */
    s12 = (s14 * s0); /* 0x31d72: vmul.f32 s12, s14, s0 */
    s22 = (s4 * s26); /* 0x31d76: vmul.f32 s22, s4, s26 */
    s24 = (s4 * s28); /* 0x31d7a: vmul.f32 s24, s4, s28 */
    s25 = 0x1.1810ce0000000p-1f; /* 0x31d7e: vldr s25, [pc, #656] */
    s26 = 0x1.f1b2400000000p-5f; /* 0x31d82: vldr s26, [pc, #656] */
    s27 = 0x1.8edd7a0000000p+0f; /* 0x31d86: vldr s27, [pc, #656] */
    s28 = 0x1.79a1ca0000000p+0f; /* 0x31d8a: vldr s28, [pc, #656] */
    s29 = 0x1.db32ba0000000p-2f; /* 0x31d8e: vldr s29, [pc, #656] */
    s21 = 0x1.f6f0e20000000p-7f; /* 0x31d92: vldr s21, [pc, #656] */
    s23 = 0x1.64e43a0000000p-5f; /* 0x31d96: vldr s23, [pc, #656] */
    s12 = s12 - (s1 * s17); /* 0x31d9a: vmls.f32 s12, s1, s17 */
    s17 = 0x1.50a4620000000p-5f; /* 0x31d9e: vldr s17, [pc, #652] */
    s9 = s9 + (s0 * s16); /* 0x31da2: vmla.f32 s9, s0, s16 */
    s16 = 0x1.a5f1820000000p-7f; /* 0x31da6: vldr s16, [pc, #648] */
    s10 = s10 + (s0 * s18); /* 0x31daa: vmla.f32 s10, s0, s18 */
    s11 = s11 - (s0 * s20); /* 0x31dae: vmls.f32 s11, s0, s20 */
    s5 = s5 - (s15 * s0); /* 0x31db2: vmls.f32 s5, s15, s0 */
    s6 = s6 + (s19 * s0); /* 0x31db6: vmla.f32 s6, s19, s0 */
    s7 = s7 - (s22 * s0); /* 0x31dba: vmls.f32 s7, s22, s0 */
    s8 = s8 + (s24 * s0); /* 0x31dbe: vmla.f32 s8, s24, s0 */
    s15 = 0x1.47ae140000000p-6f; /* 0x31dc2: vldr s15, [pc, #624] */
    s20 = 3.000000e+00f; /* 0x31dc6: vmov.f32 s20, #3.000000e+00 */
    s18 = 0x1.5c98880000000p-6f; /* 0x31dca: vldr s18, [pc, #620] */
    s22 = 0x1.ee501a0000000p-1f; /* 0x31dce: vldr s22, [pc, #620] */
    s19 = 0x1.10572a0000000p+0f; /* 0x31dd2: vldr s19, [pc, #620] */
    s25 = (s2 * s25); /* 0x31dd6: vmul.f32 s25, s2, s25 */
    s27 = (s2 * s27); /* 0x31dda: vmul.f32 s27, s2, s27 */
    s28 = (s2 * s28); /* 0x31dde: vmul.f32 s28, s2, s28 */
    s29 = (s2 * s29); /* 0x31de2: vmul.f32 s29, s2, s29 */
    s24 = 0x1.0572620000000p-4f; /* 0x31de6: vldr s24, [pc, #604] */
    s12 = s12 - (s0 * s26); /* 0x31dea: vmls.f32 s12, s0, s26 */
    s26 = 0x1.58b7f60000000p+1f; /* 0x31dee: vldr s26, [pc, #600] */
    s5 = s5 - (s4 * s21); /* 0x31df2: vmls.f32 s5, s4, s21 */
    s21 = 0x1.9882b60000000p+1f; /* 0x31df6: vldr s21, [pc, #596] */
    s6 = s6 + (s4 * s23); /* 0x31dfa: vmla.f32 s6, s4, s23 */
    s23 = 0x1.3eb3de0000000p+1f; /* 0x31dfe: vldr s23, [pc, #592] */
    s7 = s7 - (s4 * s17); /* 0x31e02: vmls.f32 s7, s4, s17 */
    s17 = 0x1.863fb20000000p-1f; /* 0x31e06: vldr s17, [pc, #588] */
    s8 = s8 + (s4 * s16); /* 0x31e0a: vmla.f32 s8, s4, s16 */
    s16 = (s2 * s22); /* 0x31e0e: vmul.f32 s16, s2, s22 */
    s22 = (s2 * s26); /* 0x31e12: vmul.f32 s22, s2, s26 */
    s23 = (s2 * s23); /* 0x31e16: vmul.f32 s23, s2, s23 */
    s17 = (s2 * s17); /* 0x31e1a: vmul.f32 s17, s2, s17 */
    s26 = 0x1.ada3f20000000p-5f; /* 0x31e1e: vldr s26, [pc, #568] */
    s9 = s9 + (s25 * s1); /* 0x31e22: vmla.f32 s9, s25, s1 */
    s25 = 0x1.382ed80000000p-3f; /* 0x31e26: vldr s25, [pc, #564] */
    s10 = s10 + (s28 * s1); /* 0x31e2a: vmla.f32 s10, s28, s1 */
    s28 = 0x1.2e30a20000000p-3f; /* 0x31e2e: vldr s28, [pc, #560] */
    s11 = s11 - (s29 * s1); /* 0x31e32: vmls.f32 s11, s29, s1 */
    s29 = 0x1.85ab000000000p-5f; /* 0x31e36: vldr s29, [pc, #556] */
    s12 = s12 - (s27 * s1); /* 0x31e3a: vmls.f32 s12, s27, s1 */
    s5 = s5 - (s3 * s26); /* 0x31e3e: vmls.f32 s5, s3, s26 */
    s6 = s6 + (s3 * s25); /* 0x31e42: vmla.f32 s6, s3, s25 */
    s7 = s7 - (s3 * s28); /* 0x31e46: vmls.f32 s7, s3, s28 */
    s8 = s8 + (s3 * s29); /* 0x31e4a: vmla.f32 s8, s3, s29 */
    s20 = (s2 * s20); /* 0x31e4e: vmul.f32 s20, s2, s20 */
    s18 = (s4 * s18); /* 0x31e52: vmul.f32 s18, s4, s18 */
    s24 = (s4 * s24); /* 0x31e56: vmul.f32 s24, s4, s24 */
    s9 = s9 + (s2 * s0); /* 0x31e5a: vmla.f32 s9, s2, s0 */
    s10 = s10 + (s20 * s0); /* 0x31e5e: vmla.f32 s10, s20, s0 */
    s11 = s11 - (s2 * s0); /* 0x31e62: vmls.f32 s11, s2, s0 */
    s12 = s12 - (s20 * s0); /* 0x31e66: vmls.f32 s12, s20, s0 */
    s5 = s5 + (s18 * s3); /* 0x31e6a: vmla.f32 s5, s18, s3 */
    s6 = s6 - (s24 * s3); /* 0x31e6e: vmls.f32 s6, s24, s3 */
    s7 = s7 + (s24 * s3); /* 0x31e72: vmla.f32 s7, s24, s3 */
    s8 = s8 - (s18 * s3); /* 0x31e76: vmls.f32 s8, s18, s3 */
    s19 = (s2 * s19); /* 0x31e7a: vmul.f32 s19, s2, s19 */
    s21 = (s2 * s21); /* 0x31e7e: vmul.f32 s21, s2, s21 */
    s15 = (s1 * s15); /* 0x31e82: vmul.f32 s15, s1, s15 */
    s16 = (s16 * s1); /* 0x31e86: vmul.f32 s16, s16, s1 */
    s22 = (s22 * s1); /* 0x31e8a: vmul.f32 s22, s22, s1 */
    s23 = (s23 * s1); /* 0x31e8e: vmul.f32 s23, s23, s1 */
    s17 = (s17 * s1); /* 0x31e92: vmul.f32 s17, s17, s1 */
    s18 = 0x1.3bd4fa0000000p-12f; /* 0x31e96: vldr s18, [pc, #464] */
    s20 = 0x1.0f02ac0000000p-12f; /* 0x31e9a: vldr s20, [pc, #464] */
    s9 = s9 - (s15 * s0); /* 0x31e9e: vmls.f32 s9, s15, s0 */
    s10 = s10 - (s14 * s0); /* 0x31ea2: vmls.f32 s10, s14, s0 */
    s11 = s11 + (s15 * s0); /* 0x31ea6: vmla.f32 s11, s15, s0 */
    s12 = s12 - (s2 * s13); /* 0x31eaa: vmls.f32 s12, s2, s13 */
    s5 = s5 + (s16 * s0); /* 0x31eae: vmla.f32 s5, s16, s0 */
    s6 = s6 - (s22 * s0); /* 0x31eb2: vmls.f32 s6, s22, s0 */
    s7 = s7 + (s23 * s0); /* 0x31eb6: vmla.f32 s7, s23, s0 */
    s8 = s8 - (s17 * s0); /* 0x31eba: vmls.f32 s8, s17, s0 */
    s15 = 0x1.667be00000000p-7f; /* 0x31ebe: vldr s15, [pc, #432] */
    s2 = 0x1.fe8c220000000p-6f; /* 0x31ec2: vldr s2, [pc, #432] */
    s14 = 0x1.e35e6a0000000p-6f; /* 0x31ec6: vldr s14, [pc, #432] */
    s13 = 0x1.3020760000000p-7f; /* 0x31eca: vldr s13, [pc, #432] */
    s9 = s9 - (s4 * s15); /* 0x31ece: vmls.f32 s9, s4, s15 */
    s0 = (s19 * s1); /* 0x31ed2: vmul.f32 s0, s19, s1 */
    s1 = (s21 * s1); /* 0x31ed6: vmul.f32 s1, s21, s1 */
    s15 = 0x1.7c99da0000000p-6f; /* 0x31eda: vldr s15, [pc, #420] */
    s10 = s10 - (s4 * s14); /* 0x31ede: vmls.f32 s10, s4, s14 */
    s14 = 0x1.0211040000000p-4f; /* 0x31ee2: vldr s14, [pc, #416] */
    s11 = s11 + (s4 * s13); /* 0x31ee6: vmla.f32 s11, s4, s13 */
    s13 = 0x1.d111cc0000000p-5f; /* 0x31eea: vldr s13, [pc, #412] */
    s12 = s12 + (s4 * s2); /* 0x31eee: vmla.f32 s12, s4, s2 */
    s2 = 0x1.166f180000000p-6f; /* 0x31ef2: vldr s2, [pc, #408] */
    s5 = s5 - (s0 * s3); /* 0x31ef6: vmls.f32 s5, s0, s3 */
    s6 = s6 + (s1 * s3); /* 0x31efa: vmla.f32 s6, s1, s3 */
    s7 = s7 - (s1 * s3); /* 0x31efe: vmls.f32 s7, s1, s3 */
    s8 = s8 + (s0 * s3); /* 0x31f02: vmla.f32 s8, s0, s3 */
    r0 = (uintptr_t)((uint8_t *)state + 252); /* 0x31f06: ldr r0, [pc, #0x188] */
    s0 = (s9 + s18); /* 0x31f08: vadd.f32 s0, s9, s18 */
    s1 = (s10 - s18); /* 0x31f0c: vsub.f32 s1, s10, s18 */
    s3 = (s11 + s20); /* 0x31f10: vadd.f32 s3, s11, s20 */
    s4 = (s12 - s20); /* 0x31f14: vsub.f32 s4, s12, s20 */
    s5 = (s5 + s15); /* 0x31f18: vadd.f32 s5, s5, s15 */
    s6 = (s6 - s14); /* 0x31f1c: vsub.f32 s6, s6, s14 */
    s7 = (s7 + s13); /* 0x31f20: vadd.f32 s7, s7, s13 */
    s2 = (s8 - s2); /* 0x31f24: vsub.f32 s2, s8, s2 */
    r1 = r0 + (0x10); /* 0x31f28: add.w r1, r0, #0x10 */
    *(float *)(r0 + (0)) = s0; /* 0x31f2c: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x31f30: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x31f34: vstr s1, [r0, #8] */
    *(float *)(r0 + (12)) = s3; /* 0x31f38: vstr s3, [r0, #12] */
    *(float *)(r1 + (0)) = s5; /* 0x31f3c: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s6; /* 0x31f40: vstr s6, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x31f44: vstr s7, [r1, #8] */
    *(float *)(r1 + (12)) = s2; /* 0x31f48: vstr s2, [r1, #12] */
    return; /* 0x31f50: bx lr */
}

static void update_fixed_tone(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x32098: ldr r0, [pc, #0xd8] */
    r1 = 0x3e99999au; /* 0x3209a: ldr r1, [pc, #0xdc] */
    s0 = *(float *)(r0 + (12)); /* 0x3209c: vldr s0, [r0, #12] */
    r0 = to_bits(s0); /* 0x320a0: vmov r0, s0 */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x320a4: cmp r0, r1 */
    if (n != v) { s0 = 0x1.3333340000000p-2f; } /* 0x320a8: vldrlt s0, [pc, #208] */
    s1 = (s0 * s0); /* 0x320ac: vmul.f32 s1, s0, s0 */
    s6 = 0x1.137a6a0000000p-1f; /* 0x320b0: vldr s6, [pc, #216] */
    s7 = -0x1.0dc3160000000p-1f; /* 0x320b4: vldr s7, [pc, #216] */
    s2 = -0x1.df1bce0000000p+0f; /* 0x320b8: vldr s2, [pc, #196] */
    s8 = -0x1.137a6a0000000p-1f; /* 0x320bc: vldr s8, [pc, #212] */
    s3 = 0x1.8818760000000p-1f; /* 0x320c0: vldr s3, [pc, #192] */
    s4 = 0x1.0dc3160000000p-1f; /* 0x320c4: vldr s4, [pc, #208] */
    s6 = (s1 * s6); /* 0x320c8: vmul.f32 s6, s1, s6 */
    s5 = 0x1.b0f9680000000p-4f; /* 0x320cc: vldr s5, [pc, #184] */
    s7 = (s1 * s7); /* 0x320d0: vmul.f32 s7, s1, s7 */
    s20 = 0x1.fd50720000000p-1f; /* 0x320d4: vldr s20, [pc, #196] */
    s2 = (s1 * s2); /* 0x320d8: vmul.f32 s2, s1, s2 */
    s8 = (s1 * s8); /* 0x320dc: vmul.f32 s8, s1, s8 */
    s16 = 0x1.1699fe0000000p-1f; /* 0x320e0: vldr s16, [pc, #200] */
    s3 = (s1 * s3); /* 0x320e4: vmul.f32 s3, s1, s3 */
    s4 = (s1 * s4); /* 0x320e8: vmul.f32 s4, s1, s4 */
    s19 = 0x1.df38820000000p+0f; /* 0x320ec: vldr s19, [pc, #176] */
    s9 = 0x1.0a92ec0000000p-1f; /* 0x320f0: vldr s9, [pc, #188] */
    s5 = (s1 * s5); /* 0x320f4: vmul.f32 s5, s1, s5 */
    s18 = 0x1.8ac8020000000p-1f; /* 0x320f8: vldr s18, [pc, #168] */
    s10 = 0x1.1678ce0000000p-1f; /* 0x320fc: vldr s10, [pc, #180] */
    s1 = s1 - (s0 * s20); /* 0x32100: vmls.f32 s1, s0, s20 */
    s17 = 0x1.b2c45e0000000p-4f; /* 0x32104: vldr s17, [pc, #160] */
    s11 = 0x1.0ab41c0000000p-1f; /* 0x32108: vldr s11, [pc, #172] */
    s6 = s6 - (s0 * s16); /* 0x3210c: vmls.f32 s6, s0, s16 */
    s2 = s2 + (s0 * s19); /* 0x32110: vmla.f32 s2, s0, s19 */
    s7 = s7 + (s0 * s9); /* 0x32114: vmla.f32 s7, s0, s9 */
    r0 = (uintptr_t)((uint8_t *)state + 140); /* 0x32118: ldr r0, [pc, #0xb0] */
    s12 = 0x1.0eb0a80000000p-6f; /* 0x3211a: vldr s12, [pc, #160] */
    s3 = s3 - (s0 * s18); /* 0x3211e: vmls.f32 s3, s0, s18 */
    s8 = s8 + (s0 * s10); /* 0x32122: vmla.f32 s8, s0, s10 */
    s5 = s5 - (s0 * s17); /* 0x32126: vmls.f32 s5, s0, s17 */
    s4 = s4 - (s0 * s11); /* 0x3212a: vmls.f32 s4, s0, s11 */
    s13 = 0x1.f0efba0000000p-10f; /* 0x3212e: vldr s13, [pc, #144] */
    s14 = 0x1.0863460000000p-6f; /* 0x32132: vldr s14, [pc, #144] */
    s0 = (s1 - s12); /* 0x32136: vsub.f32 s0, s1, s12 */
    *(float *)(r0 + (0)) = s6; /* 0x3213a: vstr s6, [r0] */
    s15 = 0x1.8c19b20000000p-10f; /* 0x3213e: vldr s15, [pc, #136] */
    *(float *)(r0 + (4)) = s7; /* 0x32142: vstr s7, [r0, #4] */
    s1 = (s2 - s13); /* 0x32146: vsub.f32 s1, s2, s13 */
    *(float *)(r0 + (8)) = s8; /* 0x3214a: vstr s8, [r0, #8] */
    r1 = r0 + (0x10); /* 0x3214e: add.w r1, r0, #0x10 */
    s2 = (s3 + s14); /* 0x32152: vadd.f32 s2, s3, s14 */
    *(float *)(r0 + (12)) = s4; /* 0x32156: vstr s4, [r0, #12] */
    s3 = (s5 + s15); /* 0x3215a: vadd.f32 s3, s5, s15 */
    *(float *)(r1 + (0)) = s0; /* 0x3215e: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x32162: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x32166: vstr s2, [r1, #8] */
    *(float *)(r1 + (12)) = s3; /* 0x3216a: vstr s3, [r1, #12] */
    return; /* 0x32172: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    uintptr_t r0 = (uintptr_t)knob, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int n = 0, z = 0;
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30f2e: ldr r2, [pc, #0x2dc] */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x30f34: ldrh r1, [r0] */
    r1 = r2 + ((r1 << 2)); /* 0x30f36: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x30f3a: ldr r2, [pc, #0x2d8] */
    s0 = *(float *)(r1 + (0)); /* 0x30f3c: vldr s0, [r1] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x30f40: ldr r1, [pc, #0x2cc] */
    *(float *)(r1 + (12)) = s0; /* 0x30f42: vstr s0, [r1, #12] */
    r1 = *(uint16_t *)(r0 + (2)); /* 0x30f46: ldrh r1, [r0, #0x2] */
    s1 = *(float *)(r2 + (0)); /* 0x30f48: vldr s1, [r2] */
    s0 = from_bits(r1); /* 0x30f4c: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x30f50: ldr r1, [pc, #0x2bc] */
    s0 = (float)to_bits(s0); /* 0x30f52: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30f56: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (20)) = s0; /* 0x30f5a: vstr s0, [r1, #20] */
    r1 = *(uint16_t *)(r0 + (4)); /* 0x30f5e: ldrh r1, [r0, #0x4] */
    s1 = *(float *)(r2 + (0)); /* 0x30f60: vldr s1, [r2] */
    s0 = from_bits(r1); /* 0x30f64: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x30f68: ldr r1, [pc, #0x2a4] */
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30f6a: ldr r2, [pc, #0x2a0] */
    s0 = (float)to_bits(s0); /* 0x30f6c: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30f70: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (28)) = s0; /* 0x30f74: vstr s0, [r1, #28] */
    r1 = *(uint16_t *)(r0 + (6)); /* 0x30f78: ldrh r1, [r0, #0x6] */
    r1 = r2 + ((r1 << 2)); /* 0x30f7a: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x30f7e: ldr r2, [pc, #0x294] */
    s0 = *(float *)(r1 + (0)); /* 0x30f80: vldr s0, [r1] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x30f84: ldr r1, [pc, #0x288] */
    *(float *)(r1 + (36)) = s0; /* 0x30f86: vstr s0, [r1, #36] */
    r1 = *(uint16_t *)(r0 + (8)); /* 0x30f8a: ldrh r1, [r0, #0x8] */
    s1 = *(float *)(r2 + (0)); /* 0x30f8c: vldr s1, [r2] */
    s0 = from_bits(r1); /* 0x30f90: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x30f94: ldr r1, [pc, #0x278] */
    s0 = (float)to_bits(s0); /* 0x30f96: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30f9a: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (44)) = s0; /* 0x30f9e: vstr s0, [r1, #44] */
    r0 = *(uint16_t *)(r0 + (10)); /* 0x30fa2: ldrh r0, [r0, #0xa] */
    r1 = r2; /* 0x30fa4: mov r1, r2 */
    s0 = from_bits(r0); /* 0x30fa6: vmov s0, r0 */
    s1 = *(float *)(r1 + (0)); /* 0x30faa: vldr s1, [r1] */
    r0 = 0x0; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x30fae: movs r0, #0x0 */
    s3 = (float)to_bits(s0); /* 0x30fb0: vcvt.f32.u32 s3, s0 */
    s0 = 0x0.0p+0f; /* 0x30fb4: vldr s0, [pc, #608] */
    s2 = 0x0.0p+0f; /* 0x30fb8: vldr s2, [pc, #604] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x30fbc: ldr r1, [pc, #0x250] */
    s1 = (s3 * s1); /* 0x30fbe: vmul.f32 s1, s3, s1 */
    *(float *)(r1 + (52)) = s1; /* 0x30fc2: vstr s1, [r1, #52] */
    *(float *)(r1 + (0)) = s0; /* 0x30fc6: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s2; /* 0x30fca: vstr s2, [r1, #4] */
    r1 = (uintptr_t)((uint8_t *)state + 104); /* 0x30fce: ldr r1, [pc, #0x24c] */
    *(ScalarWord *)(r1 + (12)) = r0; /* 0x30fd0: str r0, [r1, #0xc] */
    *(ScalarWord *)(r1 + (16)) = r0; /* 0x30fd2: str r0, [r1, #0x10] */
    *(ScalarWord *)(r1 + (20)) = r0; /* 0x30fd4: str r0, [r1, #0x14] */
    *(ScalarWord *)(r1 + (24)) = r0; /* 0x30fd6: str r0, [r1, #0x18] */
    *(ScalarWord *)(r1 + (28)) = r0; /* 0x30fd8: str r0, [r1, #0x1c] */
    *(ScalarWord *)(r1 + (32)) = r0; /* 0x30fda: str r0, [r1, #0x20] */
    *(ScalarWord *)(r1 + (68)) = r0; /* 0x30fdc: str r0, [r1, #0x44] */
    *(ScalarWord *)(r1 + (72)) = r0; /* 0x30fde: str r0, [r1, #0x48] */
    *(ScalarWord *)(r1 + (76)) = r0; /* 0x30fe0: str r0, [r1, #0x4c] */
    *(ScalarWord *)(r1 + (80)) = r0; /* 0x30fe2: str r0, [r1, #0x50] */
    *(ScalarWord *)(r1 + (84)) = r0; /* 0x30fe4: str r0, [r1, #0x54] */
    *(ScalarWord *)(r1 + (88)) = r0; /* 0x30fe6: str r0, [r1, #0x58] */
    *(ScalarWord *)(r1 + (92)) = r0; /* 0x30fe8: str r0, [r1, #0x5c] */
    *(ScalarWord *)(r1 + (96)) = r0; /* 0x30fea: str r0, [r1, #0x60] */
    *(ScalarWord *)(r1 + (124)) = r0; /* 0x30fec: str r0, [r1, #0x7c] */
    *(ScalarWord *)(r1 + (128)) = r0; /* 0x30fee: str.w r0, [r1, #0x80] */
    *(ScalarWord *)(r1 + (132)) = r0; /* 0x30ff2: str.w r0, [r1, #0x84] */
    *(ScalarWord *)(r1 + (136)) = r0; /* 0x30ff6: str.w r0, [r1, #0x88] */
    *(ScalarWord *)(r1 + (140)) = r0; /* 0x30ffa: str.w r0, [r1, #0x8c] */
    *(ScalarWord *)(r1 + (144)) = r0; /* 0x30ffe: str.w r0, [r1, #0x90] */
    *(ScalarWord *)(r1 + (180)) = r0; /* 0x31002: str.w r0, [r1, #0xb4] */
    *(ScalarWord *)(r1 + (184)) = r0; /* 0x31006: str.w r0, [r1, #0xb8] */
    *(ScalarWord *)(r1 + (188)) = r0; /* 0x3100a: str.w r0, [r1, #0xbc] */
    *(ScalarWord *)(r1 + (192)) = r0; /* 0x3100e: str.w r0, [r1, #0xc0] */
    *(ScalarWord *)(r1 + (196)) = r0; /* 0x31012: str.w r0, [r1, #0xc4] */
    *(ScalarWord *)(r1 + (200)) = r0; /* 0x31016: str.w r0, [r1, #0xc8] */
    *(ScalarWord *)(r1 + (204)) = r0; /* 0x3101a: str.w r0, [r1, #0xcc] */
    *(ScalarWord *)(r1 + (208)) = r0; /* 0x3101e: str.w r0, [r1, #0xd0] */
    *(ScalarWord *)(r1 + (224)) = r0; /* 0x31022: str.w r0, [r1, #0xe0] */
    *(ScalarWord *)(r1 + (228)) = r0; /* 0x31026: str.w r0, [r1, #0xe4] */
    *(ScalarWord *)(r1 + (232)) = r0; /* 0x3102a: str.w r0, [r1, #0xe8] */
    *(ScalarWord *)(r1 + (236)) = r0; /* 0x3102e: str.w r0, [r1, #0xec] */
    *(ScalarWord *)(r1 + (240)) = r0; /* 0x31032: str.w r0, [r1, #0xf0] */
    *(ScalarWord *)(r1 + (244)) = r0; /* 0x31036: str.w r0, [r1, #0xf4] */
    *(ScalarWord *)(r1 + (260)) = r0; /* 0x3103a: str.w r0, [r1, #0x104] */
    *(ScalarWord *)(r1 + (264)) = r0; /* 0x3103e: str.w r0, [r1, #0x108] */
    *(ScalarWord *)(r1 + (268)) = r0; /* 0x31042: str.w r0, [r1, #0x10c] */
    *(ScalarWord *)(r1 + (272)) = r0; /* 0x31046: str.w r0, [r1, #0x110] */
    *(ScalarWord *)(r1 + (276)) = r0; /* 0x3104a: str.w r0, [r1, #0x114] */
    *(ScalarWord *)(r1 + (280)) = r0; /* 0x3104e: str.w r0, [r1, #0x118] */
    *(ScalarWord *)(r1 + (296)) = r0; /* 0x31052: str.w r0, [r1, #0x128] */
    *(ScalarWord *)(r1 + (300)) = r0; /* 0x31056: str.w r0, [r1, #0x12c] */
    *(ScalarWord *)(r1 + (304)) = r0; /* 0x3105a: str.w r0, [r1, #0x130] */
    *(ScalarWord *)(r1 + (308)) = r0; /* 0x3105e: str.w r0, [r1, #0x134] */
    *(ScalarWord *)(r1 + (312)) = r0; /* 0x31062: str.w r0, [r1, #0x138] */
    *(ScalarWord *)(r1 + (316)) = r0; /* 0x31066: str.w r0, [r1, #0x13c] */
    *(ScalarWord *)(r1 + (332)) = r0; /* 0x3106a: str.w r0, [r1, #0x14c] */
    *(ScalarWord *)(r1 + (336)) = r0; /* 0x3106e: str.w r0, [r1, #0x150] */
    *(ScalarWord *)(r1 + (340)) = r0; /* 0x31072: str.w r0, [r1, #0x154] */
    *(ScalarWord *)(r1 + (344)) = r0; /* 0x31076: str.w r0, [r1, #0x158] */
    *(ScalarWord *)(r1 + (348)) = r0; /* 0x3107a: str.w r0, [r1, #0x15c] */
    *(ScalarWord *)(r1 + (352)) = r0; /* 0x3107e: str.w r0, [r1, #0x160] */
    *(ScalarWord *)(r1 + (368)) = r0; /* 0x31082: str.w r0, [r1, #0x170] */
    *(ScalarWord *)(r1 + (372)) = r0; /* 0x31086: str.w r0, [r1, #0x174] */
    *(ScalarWord *)(r1 + (376)) = r0; /* 0x3108a: str.w r0, [r1, #0x178] */
    *(ScalarWord *)(r1 + (380)) = r0; /* 0x3108e: str.w r0, [r1, #0x17c] */
    *(ScalarWord *)(r1 + (384)) = r0; /* 0x31092: str.w r0, [r1, #0x180] */
    *(ScalarWord *)(r1 + (388)) = r0; /* 0x31096: str.w r0, [r1, #0x184] */
    r1 = 0xa0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x3109a: movs r1, #0xa0 */
    r0 = (uintptr_t)((uint8_t *)state + 496); /* 0x3109c: ldr r0, [pc, #0x180] */
    memset((void *)r0, 0, r1); /* 0x3109e: bl 0x3012c <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x12c> */
    s0 = 0x1.d804e20000000p+11f; /* 0x310a2: vldr s0, [pc, #384] */
    r0 = (uintptr_t)((uint8_t *)state + 104); /* 0x310a6: ldr r0, [pc, #0x174] */
    s1 = -0x1.d543280000000p+12f; /* 0x310a8: vldr s1, [pc, #380] */
    s2 = 0x1.d287980000000p+11f; /* 0x310ac: vldr s2, [pc, #380] */
    s3 = -0x1.f0b6aa0000000p+0f; /* 0x310b0: vldr s3, [pc, #380] */
    r1 = (uintptr_t)((uint8_t *)state + 56); /* 0x310b4: ldr r1, [pc, #0x17c] */
    s4 = 0x1.e1f4ae0000000p-1f; /* 0x310b6: vldr s4, [pc, #384] */
    *(float *)(r0 + (0)) = s0; /* 0x310ba: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x310be: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x310c2: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s3; /* 0x310c6: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s4; /* 0x310ca: vstr s4, [r1, #4] */
    update_fixed_tone(); /* 0x310ce: bl 0x32094 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x2094> */
    s18 = 0x1.6cbcfa0000000p-2f; /* 0x310d2: vldr s18, [pc, #360] */
    s0 = s18; /* 0x310d6: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, false); /* 0x310da: bl 0x30a7c <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0xa7c> */
    s1 = 0x1.69fbe80000000p+0f; /* 0x310de: vldr s1, [pc, #352] */
    s17 = (s0 / s1); /* 0x310e2: vdiv.f32 s17, s0, s1 */
    s0 = s18; /* 0x310e6: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x310ea: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x2c8> */
    s16 = 1.000000e+00f; /* 0x310ee: vmov.f32 s16, #1.000000e+00 */
    s1 = 5.000000e-01f; /* 0x310f2: vmov.f32 s1, #5.000000e-01 */
    s0 = (s16 - s0); /* 0x310f6: vsub.f32 s0, s16, s0 */
    r4 = (uintptr_t)((uint8_t *)state + 204); /* 0x310fa: ldr r4, [pc, #0x148] */
    s0 = (s0 * s1); /* 0x310fc: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (0)) = s0; /* 0x31100: vstr s0, [r4] */
    s0 = s18; /* 0x31104: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x31108: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x2c8> */
    s0 = (s16 - s0); /* 0x3110c: vsub.f32 s0, s16, s0 */
    s1 = (s17 + s16); /* 0x31110: vadd.f32 s1, s17, s16 */
    r5 = r4 + (0xc); /* 0x31114: add.w r5, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x31118: vstr s0, [r4, #4] */
    s0 = *(float *)(r4 + (0)); /* 0x3111c: vldr s0, [r4] */
    *(float *)(r4 + (8)) = s0; /* 0x31120: vstr s0, [r4, #8] */
    *(float *)(r5 + (0)) = s1; /* 0x31124: vstr s1, [r5] */
    s0 = s18; /* 0x31128: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x3112c: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x2c8> */
    s1 = -2.000000e+00f; /* 0x31130: vmov.f32 s1, #-2.000000e+00 */
    s0 = (s0 * s1); /* 0x31134: vmul.f32 s0, s0, s1 */
    s1 = (s16 - s17); /* 0x31138: vsub.f32 s1, s16, s17 */
    *(float *)(r5 + (4)) = s0; /* 0x3113c: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x31140: vstr s1, [r5, #8] */
    update_tone(); /* 0x31144: bl 0x31bac <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1bac> */
    update_presence(); /* 0x31148: bl 0x321d0 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x21d0> */
    r2 = r4 + (0x94); /* 0x3114c: add.w r2, r4, #0x94 */
    r12 = (uintptr_t)((uint8_t *)state + 72); /* 0x31150: ldr.w r12, [pc, #0x108] */
    s2 = 0x1.7babea0000000p-1f; /* 0x31154: vldr s2, [pc, #248] */
    s0 = -0x1.758e880000000p+0f; /* 0x31158: vldr s0, [pc, #236] */
    s3 = 0x1.6fc5920000000p-1f; /* 0x3115c: vldr s3, [pc, #244] */
    *(float *)(r2 + (0)) = s2; /* 0x31160: vstr s2, [r2] */
    s4 = -0x1.fc38200000000p+0f; /* 0x31164: vldr s4, [pc, #240] */
    *(float *)(r2 + (4)) = s0; /* 0x31168: vstr s0, [r2, #4] */
    s5 = 0x1.f88b000000000p-1f; /* 0x3116c: vldr s5, [pc, #240] */
    *(float *)(r2 + (8)) = s3; /* 0x31170: vstr s3, [r2, #8] */
    s6 = 0x1.de13d40000000p-1f; /* 0x31174: vldr s6, [pc, #236] */
    *(float *)(r12 + (0)) = s4; /* 0x31178: vstr s4, [r12] */
    r3 = r2 + (0x24); /* 0x3117c: add.w r3, r2, #0x24 */
    *(float *)(r12 + (4)) = s5; /* 0x31180: vstr s5, [r12, #4] */
    s7 = 0x1.0e541a0000000p-1f; /* 0x31184: vldr s7, [pc, #224] */
    *(float *)(r3 + (0)) = s6; /* 0x31188: vstr s6, [r3] */
    r4 = r12 + (0x8); /* 0x3118c: add.w r4, r12, #0x8 */
    s8 = 0x1.e554180000000p-5f; /* 0x31190: vldr s8, [pc, #216] */
    *(float *)(r3 + (4)) = s0; /* 0x31194: vstr s0, [r3, #4] */
    s9 = 0x1.960fe40000000p-3f; /* 0x31198: vldr s9, [pc, #212] */
    *(float *)(r3 + (8)) = s7; /* 0x3119c: vstr s7, [r3, #8] */
    s1 = 0x1.758e880000000p+0f; /* 0x311a0: vldr s1, [pc, #168] */
    *(float *)(r4 + (0)) = s8; /* 0x311a4: vstr s8, [r4] */
    r1 = r2 + (0x48); /* 0x311a8: add.w r1, r2, #0x48 */
    s10 = -0x1.2cda540000000p-6f; /* 0x311ac: vldr s10, [pc, #196] */
    *(float *)(r4 + (4)) = s9; /* 0x311b0: vstr s9, [r4, #4] */
    s11 = 0x1.e760cc0000000p-14f; /* 0x311b4: vldr s11, [pc, #192] */
    *(float *)(r1 + (0)) = s1; /* 0x311b8: vstr s1, [r1] */
    s12 = -0x1.6d1a6a0000000p+0f; /* 0x311bc: vldr s12, [pc, #188] */
    *(float *)(r1 + (4)) = s10; /* 0x311c0: vstr s10, [r1, #4] */
    r5 = r4 + (0x8); /* 0x311c4: add.w r5, r4, #0x8 */
    s13 = 0x1.c6ce060000000p-2f; /* 0x311c8: vldr s13, [pc, #180] */
    *(float *)(r1 + (8)) = s11; /* 0x311cc: vstr s11, [r1, #8] */
    s14 = 0x1.5edf440000000p+0f; /* 0x311d0: vldr s14, [pc, #176] */
    *(float *)(r5 + (0)) = s12; /* 0x311d4: vstr s12, [r5] */
    r0 = r1 + (0x24); /* 0x311d8: add.w r0, r1, #0x24 */
    *(float *)(r5 + (4)) = s13; /* 0x311dc: vstr s13, [r5, #4] */
    s15 = 0x1.6858ec0000000p-2f; /* 0x311e0: vldr s15, [pc, #164] */
    *(float *)(r0 + (0)) = s14; /* 0x311e4: vstr s14, [r0] */
    s16 = 0x1.2fe5160000000p+0f; /* 0x311e8: vldr s16, [pc, #160] */
    *(float *)(r0 + (4)) = s1; /* 0x311ec: vstr s1, [r0, #4] */
    r6 = r4 + (0x10); /* 0x311f0: add.w r6, r4, #0x10 */
    s17 = 0x1.eb83420000000p-2f; /* 0x311f4: vldr s17, [pc, #152] */
    *(float *)(r0 + (8)) = s15; /* 0x311f8: vstr s15, [r0, #8] */
    *(float *)(r6 + (0)) = s16; /* 0x311fc: vstr s16, [r6] */
    *(float *)(r6 + (4)) = s17; /* 0x31200: vstr s17, [r6, #4] */
    return; /* 0x31208: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    uintptr_t lr = 0, r0 = (uintptr_t)data, r1 = count, r10 = 0, r11 = 0, r12 = 0, r2 = (uintptr_t)knob, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    _Alignas(8) float scratch[15];
    sp = (uintptr_t)scratch;
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x31298: ldr r3, [pc, #0x3fc] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x3129a: subs r7, r1, #0x0 */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x3129c: ldr r1, [pc, #0x3fc] */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x312a4: ldrh r0, [r2] */
    s16 = 0x0.0p+0f; /* 0x312a6: vldr s16, [pc, #1016] */
    r8 = (uintptr_t)on; /* 0x312aa: ldr.w r8, [sp, #0xb0] */
    r5 = 0x0; /* 0x312ae: mov.w r5, #0x0 */
    r12 = r3 + ((r0 << 2)); /* 0x312b2: add.w r12, r3, r0, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x312b6: ldr r0, [pc, #0x3ec] */
    s0 = *(float *)(r12 + (0)); /* 0x312b8: vldr s0, [r12] */
    *(float *)(r0 + (8)) = s0; /* 0x312bc: vstr s0, [r0, #8] */
    r12 = *(uint16_t *)(r2 + (2)); /* 0x312c0: ldrh.w r12, [r2, #0x2] */
    s1 = *(float *)(r1 + (0)); /* 0x312c4: vldr s1, [r1] */
    s0 = from_bits(r12); /* 0x312c8: vmov s0, r12 */
    s0 = (float)to_bits(s0); /* 0x312cc: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x312d0: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (16)) = s0; /* 0x312d4: vstr s0, [r0, #16] */
    r12 = *(uint16_t *)(r2 + (4)); /* 0x312d8: ldrh.w r12, [r2, #0x4] */
    s0 = from_bits(r12); /* 0x312dc: vmov s0, r12 */
    s0 = (float)to_bits(s0); /* 0x312e0: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x312e4: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (24)) = s0; /* 0x312e8: vstr s0, [r0, #24] */
    r12 = *(uint16_t *)(r2 + (6)); /* 0x312ec: ldrh.w r12, [r2, #0x6] */
    r3 = r3 + ((r12 << 2)); /* 0x312f0: add.w r3, r3, r12, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x312f4: vldr s0, [r3] */
    *(float *)(r0 + (32)) = s0; /* 0x312f8: vstr s0, [r0, #32] */
    r3 = *(uint16_t *)(r2 + (8)); /* 0x312fc: ldrh r3, [r2, #0x8] */
    s0 = from_bits(r3); /* 0x312fe: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x31302: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31306: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (40)) = s0; /* 0x3130a: vstr s0, [r0, #40] */
    r2 = *(uint16_t *)(r2 + (10)); /* 0x3130e: ldrh r2, [r2, #0xa] */
    s0 = from_bits(r2); /* 0x31310: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x31314: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31318: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (48)) = s0; /* 0x3131c: vstr s0, [r0, #48] */
    if (z || n != v) { return; } /* 0x3132a: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s17 = 0x1.a36e2e0000000p-14f; /* 0x3132e: vldr s17, [pc, #888] */
    s19 = 0x1.137a6a0000000p-1f; /* 0x31332: vldr s19, [pc, #888] */
    s20 = 0x1.1699fe0000000p-1f; /* 0x31336: vldr s20, [pc, #888] */
    s21 = -0x1.0dc3160000000p-1f; /* 0x3133a: vldr s21, [pc, #888] */
    s22 = 0x1.0a92ec0000000p-1f; /* 0x3133e: vldr s22, [pc, #888] */
    s31 = -0x1.137a6a0000000p-1f; /* 0x31342: vldr s31, [pc, #888] */
    s23 = 0x1.1678ce0000000p-1f; /* 0x31346: vldr s23, [pc, #888] */
    s30 = 0x1.0dc3160000000p-1f; /* 0x3134a: vldr s30, [pc, #888] */
    s24 = 0x1.0ab41c0000000p-1f; /* 0x3134e: vldr s24, [pc, #888] */
    s25 = 0x1.fd50720000000p-1f; /* 0x31352: vldr s25, [pc, #888] */
    s26 = 0x1.0eb0a80000000p-6f; /* 0x31356: vldr s26, [pc, #888] */
    s27 = 0x1.df38820000000p+0f; /* 0x3135a: vldr s27, [pc, #888] */
    s28 = 0x1.f0efba0000000p-10f; /* 0x3135e: vldr s28, [pc, #888] */
L31362:
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x31362: ldr r4, [pc, #0x340] */
    s0 = *(float *)(r4 + (12)); /* 0x31364: vldr s0, [r4, #12] */
    s5 = *(float *)(r4 + (8)); /* 0x31368: vldr s5, [r4, #8] */
    fn = s0 < s5; fz = s0 == s5; fv = (s0 != s0) || (s5 != s5); fc = s0 >= s5 || fv; /* 0x3136c: vcmp.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31370: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3139e; } /* 0x31374: beq 0x3139e <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x139e> */
    fn = s5 < s0; fz = s5 == s0; fv = (s5 != s5) || (s0 != s0); fc = s5 >= s0 || fv; /* 0x31376: vcmpe.f32 s5, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3137a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31390; } /* 0x3137e: ble 0x31390 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1390> */
    s0 = (s0 + s17); /* 0x31380: vadd.f32 s0, s0, s17 */
    fn = s0 < s5; fz = s0 == s5; fv = (s0 != s0) || (s5 != s5); fc = s0 >= s5 || fv; /* 0x31384: vcmpe.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31388: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L313a2; } /* 0x3138c: ble 0x313a2 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x13a2> */
    goto L3139e; /* 0x3138e: b 0x3139e <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x139e> */
L31390:
    s0 = (s0 - s17); /* 0x31390: vsub.f32 s0, s0, s17 */
    fn = s0 < s5; fz = s0 == s5; fv = (s0 != s0) || (s5 != s5); fc = s0 >= s5 || fv; /* 0x31394: vcmpe.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31398: vmrs APSR_nzcv, fpscr */
    if (c) { goto L313a2; } /* 0x3139c: bhs 0x313a2 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x13a2> */
L3139e:
    s0 = s5; /* 0x3139e: vmov.f32 s0, s5 */
L313a2:
    *(float *)(r4 + (12)) = s0; /* 0x313a2: vstr s0, [r4, #12] */
    s1 = *(float *)(r4 + (28)); /* 0x313a6: vldr s1, [r4, #28] */
    s3 = *(float *)(r4 + (24)); /* 0x313aa: vldr s3, [r4, #24] */
    fn = s1 < s3; fz = s1 == s3; fv = (s1 != s1) || (s3 != s3); fc = s1 >= s3 || fv; /* 0x313ae: vcmp.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x313b2: vmrs APSR_nzcv, fpscr */
    if (z) { goto L313e0; } /* 0x313b6: beq 0x313e0 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x13e0> */
    fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; /* 0x313b8: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x313bc: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L313d2; } /* 0x313c0: ble 0x313d2 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x13d2> */
    s2 = (s1 + s17); /* 0x313c2: vadd.f32 s2, s1, s17 */
    fn = s2 < s3; fz = s2 == s3; fv = (s2 != s2) || (s3 != s3); fc = s2 >= s3 || fv; /* 0x313c6: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x313ca: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L313e4; } /* 0x313ce: ble 0x313e4 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x13e4> */
    goto L313e0; /* 0x313d0: b 0x313e0 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x13e0> */
L313d2:
    s2 = (s1 - s17); /* 0x313d2: vsub.f32 s2, s1, s17 */
    fn = s2 < s3; fz = s2 == s3; fv = (s2 != s2) || (s3 != s3); fc = s2 >= s3 || fv; /* 0x313d6: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x313da: vmrs APSR_nzcv, fpscr */
    if (c) { goto L313e4; } /* 0x313de: bhs 0x313e4 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x13e4> */
L313e0:
    s2 = s3; /* 0x313e0: vmov.f32 s2, s3 */
L313e4:
    *(float *)(r4 + (28)) = s2; /* 0x313e4: vstr s2, [r4, #28] */
    s1 = *(float *)(r4 + (44)); /* 0x313e8: vldr s1, [r4, #44] */
    s2 = *(float *)(r4 + (40)); /* 0x313ec: vldr s2, [r4, #40] */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x313f0: vcmp.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x313f4: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31422; } /* 0x313f8: beq 0x31422 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1422> */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x313fa: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x313fe: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31414; } /* 0x31402: ble 0x31414 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1414> */
    s4 = (s1 + s17); /* 0x31404: vadd.f32 s4, s1, s17 */
    fn = s4 < s2; fz = s4 == s2; fv = (s4 != s4) || (s2 != s2); fc = s4 >= s2 || fv; /* 0x31408: vcmpe.f32 s4, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3140c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31426; } /* 0x31410: ble 0x31426 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1426> */
    goto L31422; /* 0x31412: b 0x31422 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1422> */
L31414:
    s4 = (s1 - s17); /* 0x31414: vsub.f32 s4, s1, s17 */
    fn = s4 < s2; fz = s4 == s2; fv = (s4 != s4) || (s2 != s2); fc = s4 >= s2 || fv; /* 0x31418: vcmpe.f32 s4, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3141c: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31426; } /* 0x31420: bhs 0x31426 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1426> */
L31422:
    s4 = s2; /* 0x31422: vmov.f32 s4, s2 */
L31426:
    *(float *)(r4 + (44)) = s4; /* 0x31426: vstr s4, [r4, #44] */
    s3 = *(float *)(r4 + (52)); /* 0x3142a: vldr s3, [r4, #52] */
    s1 = *(float *)(r4 + (48)); /* 0x3142e: vldr s1, [r4, #48] */
    fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; /* 0x31432: vcmp.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31436: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31464; } /* 0x3143a: beq 0x31464 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1464> */
    fn = s1 < s3; fz = s1 == s3; fv = (s1 != s1) || (s3 != s3); fc = s1 >= s3 || fv; /* 0x3143c: vcmpe.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31440: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31456; } /* 0x31444: ble 0x31456 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1456> */
    s3 = (s3 + s17); /* 0x31446: vadd.f32 s3, s3, s17 */
    fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; /* 0x3144a: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3144e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31468; } /* 0x31452: ble 0x31468 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1468> */
    goto L31464; /* 0x31454: b 0x31464 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1464> */
L31456:
    s3 = (s3 - s17); /* 0x31456: vsub.f32 s3, s3, s17 */
    fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; /* 0x3145a: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3145e: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31468; } /* 0x31462: bhs 0x31468 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1468> */
L31464:
    s3 = s1; /* 0x31464: vmov.f32 s3, s1 */
L31468:
    *(float *)(r4 + (52)) = s3; /* 0x31468: vstr s3, [r4, #52] */
    r0 = *(uint8_t *)(r8 + (0)); /* 0x3146c: ldrb.w r0, [r8] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x31470: cmp r0, #0x0 */
    if (z) { goto L31b6c; } /* 0x31472: beq.w 0x31b6c <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1b6c> */
    r0 = (uintptr_t)data; /* 0x31476: ldr r0, [sp, #0x7c] */
    fn = s0 < s5; fz = s0 == s5; fv = (s0 != s0) || (s5 != s5); fc = s0 >= s5 || fv; /* 0x31478: vcmp.f32 s0, s5 */
    r6 = r0 + ((r5 << 2)); /* 0x3147c: add.w r6, r0, r5, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31480: vmrs APSR_nzcv, fpscr */
    s18 = *(float *)(r6 + (0)); /* 0x31484: vldr s18, [r6] */
    if (z) { goto L3152a; } /* 0x31488: beq 0x3152a <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x152a> */
    r0 = to_bits(s0); /* 0x3148a: vmov r0, s0 */
    r1 = 0x3e99999au; /* 0x3148e: ldr r1, [pc, #0x24c] */
    flags_sub(r1, r0, &n, &z, &c, &v); /* 0x31490: cmp r1, r0 */
    if (!z && n == v) { s0 = 0x1.3333340000000p-2f; } /* 0x31494: vldrgt s0, [pc, #584] */
    s5 = (s0 * s0); /* 0x31498: vmul.f32 s5, s0, s0 */
    s8 = -0x1.df1bce0000000p+0f; /* 0x3149c: vldr s8, [pc, #580] */
    s7 = 0x1.8818760000000p-1f; /* 0x314a0: vldr s7, [pc, #580] */
    s6 = 0x1.b0f9680000000p-4f; /* 0x314a4: vldr s6, [pc, #580] */
    s13 = 0x1.8ac8020000000p-1f; /* 0x314a8: vldr s13, [pc, #580] */
    s15 = 0x1.b2c45e0000000p-4f; /* 0x314ac: vldr s15, [pc, #580] */
    s14 = 0x1.0863460000000p-6f; /* 0x314b0: vldr s14, [pc, #580] */
    s29 = 0x1.8c19b20000000p-10f; /* 0x314b4: vldr s29, [pc, #580] */
    s12 = (s5 * s6); /* 0x314b8: vmul.f32 s12, s5, s6 */
    s10 = (s5 * s8); /* 0x314bc: vmul.f32 s10, s5, s8 */
    s11 = (s5 * s7); /* 0x314c0: vmul.f32 s11, s5, s7 */
    s6 = (s5 * s19); /* 0x314c4: vmul.f32 s6, s5, s19 */
    s7 = (s5 * s21); /* 0x314c8: vmul.f32 s7, s5, s21 */
    s8 = (s5 * s31); /* 0x314cc: vmul.f32 s8, s5, s31 */
    s9 = (s5 * s30); /* 0x314d0: vmul.f32 s9, s5, s30 */
    s5 = s5 - (s0 * s25); /* 0x314d4: vmls.f32 s5, s0, s25 */
    s6 = s6 - (s0 * s20); /* 0x314d8: vmls.f32 s6, s0, s20 */
    s10 = s10 + (s0 * s27); /* 0x314dc: vmla.f32 s10, s0, s27 */
    s7 = s7 + (s0 * s22); /* 0x314e0: vmla.f32 s7, s0, s22 */
    r1 = (uintptr_t)((uint8_t *)state + 140); /* 0x314e4: ldr r1, [pc, #0x218] */
    s11 = s11 - (s0 * s13); /* 0x314e6: vmls.f32 s11, s0, s13 */
    s8 = s8 + (s0 * s23); /* 0x314ea: vmla.f32 s8, s0, s23 */
    s12 = s12 - (s0 * s15); /* 0x314ee: vmls.f32 s12, s0, s15 */
    s9 = s9 - (s0 * s24); /* 0x314f2: vmls.f32 s9, s0, s24 */
    s0 = (s5 - s26); /* 0x314f6: vsub.f32 s0, s5, s26 */
    *(float *)(r1 + (0)) = s6; /* 0x314fa: vstr s6, [r1] */
    *(float *)(r1 + (4)) = s7; /* 0x314fe: vstr s7, [r1, #4] */
    s5 = (s10 - s28); /* 0x31502: vsub.f32 s5, s10, s28 */
    *(float *)(r1 + (8)) = s8; /* 0x31506: vstr s8, [r1, #8] */
    r0 = r1 + (0x10); /* 0x3150a: add.w r0, r1, #0x10 */
    s10 = (s11 + s14); /* 0x3150e: vadd.f32 s10, s11, s14 */
    *(float *)(r1 + (12)) = s9; /* 0x31512: vstr s9, [r1, #12] */
    s11 = (s12 + s29); /* 0x31516: vadd.f32 s11, s12, s29 */
    *(float *)(r0 + (0)) = s0; /* 0x3151a: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s5; /* 0x3151e: vstr s5, [r0, #4] */
    *(float *)(r0 + (8)) = s10; /* 0x31522: vstr s10, [r0, #8] */
    *(float *)(r0 + (12)) = s11; /* 0x31526: vstr s11, [r0, #12] */
L3152a:
    fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; /* 0x3152a: vcmp.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3152e: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L31550; } /* 0x31532: bne 0x31550 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1550> */
    s1 = *(float *)(r4 + (36)); /* 0x31534: vldr s1, [r4, #36] */
    s0 = *(float *)(r4 + (32)); /* 0x31538: vldr s0, [r4, #32] */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x3153c: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31540: vmrs APSR_nzcv, fpscr */
    if (z) { fn = s4 < s2; fz = s4 == s2; fv = (s4 != s4) || (s2 != s2); fc = s4 >= s2 || fv; } /* 0x31546: vcmpeq.f32 s4, s2 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x3154a: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L3155c; } /* 0x3154e: beq 0x3155c <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x155c> */
L31550:
    s0 = *(float *)(r4 + (32)); /* 0x31550: vldr s0, [r4, #32] */
    *(float *)(r4 + (36)) = s0; /* 0x31554: vstr s0, [r4, #36] */
    update_tone(); /* 0x31558: bl 0x31bac <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1bac> */
L3155c:
    s1 = *(float *)(r4 + (20)); /* 0x3155c: vldr s1, [r4, #20] */
    s0 = *(float *)(r4 + (16)); /* 0x31560: vldr s0, [r4, #16] */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x31564: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31568: vmrs APSR_nzcv, fpscr */
    if (!z) { *(float *)(r4 + (20)) = s0; } /* 0x3156e: vstrne s0, [r4, #20] */
    if (!z) { update_presence(); } /* 0x31572: blne 0x321d0 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x21d0> */
    r0 = (uintptr_t)((uint8_t *)state + 116); /* 0x31576: ldr r0, [pc, #0x18c] */
    s5 = 5.000000e-01f; /* 0x31578: vmov.f32 s5, #5.000000e-01 */
    r12 = r0 - (0xc); /* 0x3157c: sub.w r12, r0, #0xc */
    *(float *)(r0 + (0)) = s18; /* 0x31580: vstr s18, [r0] */
    s0 = *(float *)(r12 + (0)); /* 0x31584: vldr s0, [r12] */
    r9 = r0 + (0xc); /* 0x31588: add.w r9, r0, #0xc */
    flags_add(r0, 0x38, &n, &z, &c, &v); r0 = r0 + (0x38); /* 0x3158c: adds r0, #0x38 */
    s8 = *(float *)(r12 + (4)); /* 0x3158e: vldr s8, [r12, #4] */
    s9 = *(float *)(r12 + (8)); /* 0x31592: vldr s9, [r12, #8] */
    r12 = r0 - (0x38); /* 0x31596: sub.w r12, r0, #0x38 */
    s0 = (s18 * s0); /* 0x3159a: vmul.f32 s0, s18, s0 */
    s1 = *(float *)(r12 + (4)); /* 0x3159e: vldr s1, [r12, #4] */
    s7 = *(float *)(r12 + (8)); /* 0x315a2: vldr s7, [r12, #8] */
    r12 = (uintptr_t)((uint8_t *)state + 56); /* 0x315a6: ldr.w r12, [pc, #0x160] */
    r4 = r0 - (0x38); /* 0x315aa: sub.w r4, r0, #0x38 */
    s0 = s0 + (s1 * s8); /* 0x315ae: vmla.f32 s0, s1, s8 */
    s2 = *(float *)(r9 + (4)); /* 0x315b2: vldr s2, [r9, #4] */
    s3 = *(float *)(r12 + (0)); /* 0x315b6: vldr s3, [r12] */
    s6 = *(float *)(r12 + (4)); /* 0x315ba: vldr s6, [r12, #4] */
    s4 = *(float *)(r9 + (8)); /* 0x315be: vldr s4, [r9, #8] */
    r10 = r0 - (0x20); /* 0x315c2: sub.w r10, r0, #0x20 */
    s0 = s0 + (s7 * s9); /* 0x315c6: vmla.f32 s0, s7, s9 */
    r1 = r0 + (0x10); /* 0x315ca: add.w r1, r0, #0x10 */
    r11 = r0 - (0x10); /* 0x315ce: sub.w r11, r0, #0x10 */
    r2 = r0 + (0x38); /* 0x315d2: add.w r2, r0, #0x38 */
    lr = r0 + (0x20); /* 0x315d6: add.w lr, r0, #0x20 */
    r12 = r0 + (0x2c); /* 0x315da: add.w r12, r0, #0x2c */
    s0 = s0 - (s2 * s3); /* 0x315de: vmls.f32 s0, s2, s3 */
    r3 = r0 + (0x44); /* 0x315e2: add.w r3, r0, #0x44 */
    s0 = s0 - (s4 * s6); /* 0x315e6: vmls.f32 s0, s4, s6 */
    *(float *)(r9 + (0)) = s0; /* 0x315ea: vstr s0, [r9] */
    *(float *)(r4 + (8)) = s1; /* 0x315ee: vstr s1, [r4, #8] */
    *(float *)(r4 + (4)) = s18; /* 0x315f2: vstr s18, [r4, #4] */
    *(float *)(r9 + (8)) = s2; /* 0x315f6: vstr s2, [r9, #8] */
    *(float *)(r9 + (4)) = s0; /* 0x315fa: vstr s0, [r9, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x315fe: vstr s0, [r0] */
    s6 = *(float *)(r10 + (0)); /* 0x31602: vldr s6, [r10] */
    s7 = *(float *)(r10 + (4)); /* 0x31606: vldr s7, [r10, #4] */
    s1 = *(float *)(r0 + (4)); /* 0x3160a: vldr s1, [r0, #4] */
    s6 = (s0 * s6); /* 0x3160e: vmul.f32 s6, s0, s6 */
    s8 = *(float *)(r10 + (8)); /* 0x31612: vldr s8, [r10, #8] */
    s2 = *(float *)(r0 + (8)); /* 0x31616: vldr s2, [r0, #8] */
    s10 = *(float *)(r10 + (12)); /* 0x3161a: vldr s10, [r10, #12] */
    s6 = s6 + (s1 * s7); /* 0x3161e: vmla.f32 s6, s1, s7 */
    s9 = *(float *)(r0 + (12)); /* 0x31622: vldr s9, [r0, #12] */
    s11 = *(float *)(r11 + (4)); /* 0x31626: vldr s11, [r11, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x3162a: vldr s3, [r1, #4] */
    s12 = *(float *)(r11 + (8)); /* 0x3162e: vldr s12, [r11, #8] */
    s4 = *(float *)(r1 + (8)); /* 0x31632: vldr s4, [r1, #8] */
    s6 = s6 + (s2 * s8); /* 0x31636: vmla.f32 s6, s2, s8 */
    s13 = *(float *)(r1 + (12)); /* 0x3163a: vldr s13, [r1, #12] */
    s14 = *(float *)(r11 + (12)); /* 0x3163e: vldr s14, [r11, #12] */
    s15 = *(float *)(r11 + (0)); /* 0x31642: vldr s15, [r11] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x31646: ldr r4, [pc, #0x5c] */
    s6 = s6 + (s9 * s10); /* 0x31648: vmla.f32 s6, s9, s10 */
    s6 = s6 - (s3 * s11); /* 0x3164c: vmls.f32 s6, s3, s11 */
    s6 = s6 - (s4 * s12); /* 0x31650: vmls.f32 s6, s4, s12 */
    s6 = s6 - (s13 * s14); /* 0x31654: vmls.f32 s6, s13, s14 */
    s7 = (s6 / s15); /* 0x31658: vdiv.f32 s7, s6, s15 */
    *(float *)(r1 + (0)) = s7; /* 0x3165c: vstr s7, [r1] */
    *(float *)(r0 + (12)) = s2; /* 0x31660: vstr s2, [r0, #12] */
    *(float *)(r0 + (8)) = s1; /* 0x31664: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31668: vstr s0, [r0, #4] */
    *(float *)(r1 + (12)) = s4; /* 0x3166c: vstr s4, [r1, #12] */
    *(float *)(r1 + (8)) = s3; /* 0x31670: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s7; /* 0x31674: vstr s7, [r1, #4] */
    *(float *)(r2 + (0)) = s7; /* 0x31678: vstr s7, [r2] */
    s0 = *(float *)(lr + (0)); /* 0x3167c: vldr s0, [lr] */
    s11 = *(float *)(lr + (4)); /* 0x31680: vldr s11, [lr, #4] */
    s1 = *(float *)(r2 + (4)); /* 0x31684: vldr s1, [r2, #4] */
    s10 = *(float *)(lr + (8)); /* 0x31688: vldr s10, [lr, #8] */
    s9 = *(float *)(r2 + (8)); /* 0x3168c: vldr s9, [r2, #8] */
    s8 = *(float *)(r12 + (4)); /* 0x31690: vldr s8, [r12, #4] */
    goto L3170c; /* 0x31694: b 0x3170c <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x170c> */
L3170c:
    s0 = (s7 * s0); /* 0x3170c: vmul.f32 s0, s7, s0 */
    s2 = *(float *)(r3 + (4)); /* 0x31710: vldr s2, [r3, #4] */
    s3 = *(float *)(r3 + (8)); /* 0x31714: vldr s3, [r3, #8] */
    s6 = *(float *)(r12 + (8)); /* 0x31718: vldr s6, [r12, #8] */
    s0 = s0 + (s1 * s11); /* 0x3171c: vmla.f32 s0, s1, s11 */
    s4 = *(float *)(r12 + (0)); /* 0x31720: vldr s4, [r12] */
    s0 = s0 + (s9 * s10); /* 0x31724: vmla.f32 s0, s9, s10 */
    s0 = s0 - (s2 * s8); /* 0x31728: vmls.f32 s0, s2, s8 */
    s8 = 2.000000e+00f; /* 0x3172c: vmov.f32 s8, #2.000000e+00 */
    s0 = s0 - (s3 * s6); /* 0x31730: vmls.f32 s0, s3, s6 */
    s3 = (s0 / s4); /* 0x31734: vdiv.f32 s3, s0, s4 */
    *(float *)(r3 + (0)) = s3; /* 0x31738: vstr s3, [r3] */
    *(float *)(r2 + (8)) = s1; /* 0x3173c: vstr s1, [r2, #8] */
    *(float *)(r2 + (4)) = s7; /* 0x31740: vstr s7, [r2, #4] */
    *(float *)(r3 + (8)) = s2; /* 0x31744: vstr s2, [r3, #8] */
    *(float *)(r3 + (4)) = s3; /* 0x31748: vstr s3, [r3, #4] */
    s0 = (s3 * s5); /* 0x3174c: vmul.f32 s0, s3, s5 */
    s1 = *(float *)(r4 + (12)); /* 0x31750: vldr s1, [r4, #12] */
    s7 = 3.000000e+00f; /* 0x31754: vmov.f32 s7, #3.000000e+00 */
    s2 = 1.000000e+00f; /* 0x31758: vmov.f32 s2, #1.000000e+00 */
    s29 = (s0 * s1); /* 0x3175c: vmul.f32 s29, s0, s1 */
    s3 = -1.000000e+00f; /* 0x31760: vmov.f32 s3, #-1.000000e+00 */
    s5 = -3.000000e+00f; /* 0x31764: vmov.f32 s5, #-3.000000e+00 */
    *(float *)(r4 + (0)) = s29; /* 0x31768: vstr s29, [r4] */
    s0 = *(float *)(r4 + (4)); /* 0x3176c: vldr s0, [r4, #4] */
    r2 = sp + (0x20); /* 0x31770: add r2, sp, #0x20 */
    r3 = sp + (0x8); /* 0x31772: add r3, sp, #0x8 */
    s4 = 0x1.0000000000000p-10f; /* 0x31774: vldr s4, [pc, #1016] */
    s6 = -0x1.6666660000000p+1f; /* 0x31778: vldr s6, [pc, #1016] */
    s9 = (s29 - s0); /* 0x3177c: vsub.f32 s9, s29, s0 */
    *(float *)(sp + (32)) = s0; /* 0x31780: vstr s0, [sp, #32] */
    r0 = 0x0; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x31784: movs r0, #0x0 */
    s1 = (s9 / s7); /* 0x31786: vdiv.f32 s1, s9, s7 */
    s9 = s0; /* 0x3178a: vmov.f32 s9, s0 */
    s9 = s9 + (s1 * s8); /* 0x3178e: vmla.f32 s9, s1, s8 */
    s8 = s0; /* 0x31792: vmov.f32 s8, s0 */
    s0 = (s0 + s1); /* 0x31796: vadd.f32 s0, s0, s1 */
    s8 = s8 + (s1 * s7); /* 0x3179a: vmla.f32 s8, s1, s7 */
    *(float *)(sp + (36)) = s0; /* 0x3179e: vstr s0, [sp, #36] */
    *(float *)(sp + (40)) = s9; /* 0x317a2: vstr s9, [sp, #40] */
    *(float *)(sp + (44)) = s8; /* 0x317a6: vstr s8, [sp, #44] */
L317ac:
    r1 = r2 + ((r0 << 2)); /* 0x317ac: add.w r1, r2, r0, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x317b0: vldr s0, [r1] */
    r1 = to_bits(s0); /* 0x317b4: vmov r1, s0 */
    fn = s16 < s0; fz = s16 == s0; fv = (s16 != s16) || (s0 != s0); fc = s16 >= s0 || fv; /* 0x317b8: vcmpe.f32 s16, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x317bc: vmrs APSR_nzcv, fpscr */
    s1 = -s0; /* 0x317c0: vneg.f32 s1, s0 */
    s1 = (!z && n == v) ? s1 : s0; /* 0x317c4: vselgt.f32 s1, s1, s0 */
    flags_sub(r1, 0x3f800000, &n, &z, &c, &v); /* 0x317c8: cmp.w r1, #0x3f800000 */
    if (n == v) { r1 = r3 + ((r0 << 2)); } /* 0x317ce: addge.w r1, r3, r0, lsl #2 */
    if (n == v) { *(float *)(r1 + (0)) = s2; } /* 0x317d2: vstrge s2, [r1] */
    if (n == v) { goto L31870; } /* 0x317d6: bge 0x31870 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1870> */
    r1 = to_bits(s0); /* 0x317d8: vmov r1, s0 */
    flags_add(r1, 0x40800000, &n, &z, &c, &v); /* 0x317dc: cmn.w r1, #0x40800000 */
    if (c) { r1 = r3 + ((r0 << 2)); } /* 0x317e2: addhs.w r1, r3, r0, lsl #2 */
    if (c) { *(float *)(r1 + (0)) = s3; } /* 0x317e6: vstrhs s3, [r1] */
    if (c) { goto L31870; } /* 0x317ea: bhs 0x31870 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1870> */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x317ec: vcmpe.f32 s0, #0 */
    r1 = r3 + ((r0 << 2)); /* 0x317f0: add.w r1, r3, r0, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x317f4: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31834; } /* 0x317f8: ble 0x31834 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1834> */
    s0 = (s1 * s5); /* 0x317fa: vmul.f32 s0, s1, s5 */
    s7 = s2; /* 0x317fe: vmov.f32 s7, s2 */
    s7 = s7 + (s0 * s4); /* 0x31802: vmla.f32 s7, s0, s4 */
    s0 = (s7 * s7); /* 0x31806: vmul.f32 s0, s7, s7 */
    s0 = (s0 * s0); /* 0x3180a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3180e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31812: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31816: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3181a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3181e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31822: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31826: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3182a: vmul.f32 s0, s0, s0 */
    s0 = (s2 - s0); /* 0x3182e: vsub.f32 s0, s2, s0 */
    goto L3186c; /* 0x31832: b 0x3186c <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x186c> */
L31834:
    s1 = (s1 * s6); /* 0x31834: vmul.f32 s1, s1, s6 */
    s0 = s2; /* 0x31838: vmov.f32 s0, s2 */
    s0 = s0 + (s1 * s4); /* 0x3183c: vmla.f32 s0, s1, s4 */
    s0 = (s0 * s0); /* 0x31840: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31844: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31848: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3184c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31850: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31854: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31858: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3185c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31860: vmul.f32 s0, s0, s0 */
    s1 = (s0 * s0); /* 0x31864: vmul.f32 s1, s0, s0 */
    s0 = (s1 - s2); /* 0x31868: vsub.f32 s0, s1, s2 */
L3186c:
    *(float *)(r1 + (0)) = s0; /* 0x3186c: vstr s0, [r1] */
L31870:
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x31870: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x31872: cmp r0, #0x4 */
    if (n != v) { goto L317ac; } /* 0x31874: blt 0x317ac <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x17ac> */
    r1 = (uintptr_t)((uint8_t *)state + 496); /* 0x31876: ldr r1, [pc, #0x300] */
    r2 = 0x90; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x31878: movs r2, #0x90 */
    s18 = s16; /* 0x3187a: vmov.f32 s18, s16 */
    r4 = r1; /* 0x3187e: mov r4, r1 */
    r0 = r4 + (0x10); /* 0x31880: add.w r0, r4, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x31884: bl 0x300b2 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0xb2> */
    s0 = *(float *)(sp + (8)); /* 0x31888: vldr s0, [sp, #8] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 1028); /* 0x3188c: ldr r3, [pc, #0x2ec] */
    r1 = 0x27; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x3188e: movs r1, #0x27 */
    *(float *)(r4 + (12)) = s0; /* 0x31890: vstr s0, [r4, #12] */
    s0 = *(float *)(sp + (12)); /* 0x31894: vldr s0, [sp, #12] */
    *(float *)(r4 + (8)) = s0; /* 0x31898: vstr s0, [r4, #8] */
    s0 = *(float *)(sp + (16)); /* 0x3189c: vldr s0, [sp, #16] */
    *(float *)(r4 + (4)) = s0; /* 0x318a0: vstr s0, [r4, #4] */
    s0 = *(float *)(sp + (20)); /* 0x318a4: vldr s0, [sp, #20] */
    *(float *)(r4 + (0)) = s0; /* 0x318a8: vstr s0, [r4] */
L318ac:
    r2 = r3 + ((r1 << 2)); /* 0x318ac: add.w r2, r3, r1, lsl #2 */
    r0 = r4 + ((r1 << 2)); /* 0x318b0: add.w r0, r4, r1, lsl #2 */
    s1 = *(float *)(r2 + (0)); /* 0x318b4: vldr s1, [r2] */
    s3 = *(float *)(r0 + (0)); /* 0x318b8: vldr s3, [r0] */
    s0 = *(float *)(r2 + (-4)); /* 0x318bc: vldr s0, [r2, #-4] */
    s2 = *(float *)(r0 + (-4)); /* 0x318c0: vldr s2, [r0, #-4] */
    s18 = s18 + (s1 * s3); /* 0x318c4: vmla.f32 s18, s1, s3 */
    flags_sub(r1, 0x2, &n, &z, &c, &v); r1 = r1 - (0x2); /* 0x318c8: subs r1, r1, #0x2 */
    flags_sub(r1, 0xffffffff, &n, &z, &c, &v); /* 0x318ca: cmp.w r1, #0xffffffff */
    s18 = s18 + (s0 * s2); /* 0x318ce: vmla.f32 s18, s0, s2 */
    if (!z && n == v) { goto L318ac; } /* 0x318d2: bgt 0x318ac <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x18ac> */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x318d4: ldr r2, [pc, #0x2a8] */
    r0 = (uintptr_t)((uint8_t *)state + 284); /* 0x318d6: ldr r0, [pc, #0x2ac] */
    *(float *)(r2 + (4)) = s29; /* 0x318d8: vstr s29, [r2, #4] */
    r3 = r0 - (0x20); /* 0x318dc: sub.w r3, r0, #0x20 */
    *(float *)(r0 + (0)) = s18; /* 0x318e0: vstr s18, [r0] */
    s0 = *(float *)(r3 + (0)); /* 0x318e4: vldr s0, [r3] */
    s2 = *(float *)(r3 + (4)); /* 0x318e8: vldr s2, [r3, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x318ec: vldr s3, [r0, #4] */
    s0 = (s18 * s0); /* 0x318f0: vmul.f32 s0, s18, s0 */
    s1 = *(float *)(r3 + (8)); /* 0x318f4: vldr s1, [r3, #8] */
    s5 = *(float *)(r0 + (8)); /* 0x318f8: vldr s5, [r0, #8] */
    s6 = *(float *)(r3 + (12)); /* 0x318fc: vldr s6, [r3, #12] */
    s0 = s0 + (s3 * s2); /* 0x31900: vmla.f32 s0, s3, s2 */
    s4 = *(float *)(r0 + (12)); /* 0x31904: vldr s4, [r0, #12] */
    r1 = r0 + (0x10); /* 0x31908: add.w r1, r0, #0x10 */
    r3 = r0 - (0x10); /* 0x3190c: sub.w r3, r0, #0x10 */
    s2 = *(float *)(r1 + (4)); /* 0x31910: vldr s2, [r1, #4] */
    s7 = *(float *)(r3 + (12)); /* 0x31914: vldr s7, [r3, #12] */
    s0 = s0 + (s5 * s1); /* 0x31918: vmla.f32 s0, s5, s1 */
    s1 = *(float *)(r3 + (4)); /* 0x3191c: vldr s1, [r3, #4] */
    s0 = s0 + (s4 * s6); /* 0x31920: vmla.f32 s0, s4, s6 */
    s6 = *(float *)(r3 + (8)); /* 0x31924: vldr s6, [r3, #8] */
    s4 = *(float *)(r1 + (8)); /* 0x31928: vldr s4, [r1, #8] */
    s0 = s0 - (s2 * s1); /* 0x3192c: vmls.f32 s0, s2, s1 */
    s1 = *(float *)(r1 + (12)); /* 0x31930: vldr s1, [r1, #12] */
    s0 = s0 - (s4 * s6); /* 0x31934: vmls.f32 s0, s4, s6 */
    s6 = *(float *)(r3 + (0)); /* 0x31938: vldr s6, [r3] */
    s0 = s0 - (s1 * s7); /* 0x3193c: vmls.f32 s0, s1, s7 */
    s7 = 4.000000e+00f; /* 0x31940: vmov.f32 s7, #4.000000e+00 */
    s1 = (s0 / s6); /* 0x31944: vdiv.f32 s1, s0, s6 */
    *(float *)(r1 + (0)) = s1; /* 0x31948: vstr s1, [r1] */
    *(float *)(r0 + (12)) = s5; /* 0x3194c: vstr s5, [r0, #12] */
    *(float *)(r0 + (8)) = s3; /* 0x31950: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s18; /* 0x31954: vstr s18, [r0, #4] */
    *(float *)(r1 + (12)) = s4; /* 0x31958: vstr s4, [r1, #12] */
    *(float *)(r1 + (8)) = s2; /* 0x3195c: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31960: vstr s1, [r1, #4] */
    s0 = (s1 * s7); /* 0x31964: vmul.f32 s0, s1, s7 */
    s1 = *(float *)(r2 + (28)); /* 0x31968: vldr s1, [r2, #28] */
    flags_add(r0, 0x2c, &n, &z, &c, &v); r0 = r0 + (0x2c); /* 0x3196c: adds r0, #0x2c */
    s1 = (s0 * s1); /* 0x3196e: vmul.f32 s1, s0, s1 */
    *(float *)(r0 + (0)) = s1; /* 0x31972: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31976: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x31978: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x3197c: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31980: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x31982: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x31986: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x3198a: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3198e: subs r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x31990: vmla.f32 s0, s3, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x31994: vldr s5, [r0, #8] */
    r0 = r2 + (0x40); /* 0x31998: add.w r0, r2, #0x40 */
    s6 = *(float *)(r0 + (0)); /* 0x3199c: vldr s6, [r0] */
    r0 = r1 + (0x28); /* 0x319a0: add.w r0, r1, #0x28 */
    s0 = s0 + (s4 * s5); /* 0x319a4: vmla.f32 s0, s4, s5 */
    s2 = *(float *)(r0 + (4)); /* 0x319a8: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x319ac: vldr s4, [r0, #8] */
    r0 = r2 + (0x40); /* 0x319b0: add.w r0, r2, #0x40 */
    s5 = *(float *)(r0 + (4)); /* 0x319b4: vldr s5, [r0, #4] */
    s0 = s0 - (s2 * s6); /* 0x319b8: vmls.f32 s0, s2, s6 */
    r0 = r1 + (0x34); /* 0x319bc: add.w r0, r1, #0x34 */
    r1 = r0 - (0xc); /* 0x319c0: sub.w r1, r0, #0xc */
    s0 = s0 - (s4 * s5); /* 0x319c4: vmls.f32 s0, s4, s5 */
    *(float *)(r1 + (0)) = s0; /* 0x319c8: vstr s0, [r1] */
    r1 = r0 - (0x18); /* 0x319cc: sub.w r1, r0, #0x18 */
    *(float *)(r1 + (8)) = s3; /* 0x319d0: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x319d4: vstr s1, [r1, #4] */
    r1 = r0 - (0xc); /* 0x319d8: sub.w r1, r0, #0xc */
    *(float *)(r1 + (8)) = s2; /* 0x319dc: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x319e0: vstr s0, [r1, #4] */
    r1 = r0 + (0xc); /* 0x319e4: add.w r1, r0, #0xc */
    *(float *)(r1 + (0)) = s0; /* 0x319e8: vstr s0, [r1] */
    s1 = *(float *)(r0 + (0)); /* 0x319ec: vldr s1, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x319f0: vldr s2, [r0, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x319f4: vldr s3, [r1, #4] */
    s1 = (s0 * s1); /* 0x319f8: vmul.f32 s1, s0, s1 */
    s5 = *(float *)(r0 + (8)); /* 0x319fc: vldr s5, [r0, #8] */
    r1 = r0 + (0x18); /* 0x31a00: add.w r1, r0, #0x18 */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31a04: adds r0, #0xc */
    s1 = s1 + (s3 * s2); /* 0x31a06: vmla.f32 s1, s3, s2 */
    s4 = *(float *)(r0 + (8)); /* 0x31a0a: vldr s4, [r0, #8] */
    r0 = r2 + (0x48); /* 0x31a0e: add.w r0, r2, #0x48 */
    s2 = *(float *)(r1 + (4)); /* 0x31a12: vldr s2, [r1, #4] */
    s6 = *(float *)(r0 + (0)); /* 0x31a16: vldr s6, [r0] */
    s1 = s1 + (s4 * s5); /* 0x31a1a: vmla.f32 s1, s4, s5 */
    s4 = *(float *)(r1 + (8)); /* 0x31a1e: vldr s4, [r1, #8] */
    s5 = *(float *)(r0 + (4)); /* 0x31a22: vldr s5, [r0, #4] */
    r0 = r1 + (0x18); /* 0x31a26: add.w r0, r1, #0x18 */
    r3 = r0 - (0x24); /* 0x31a2a: sub.w r3, r0, #0x24 */
    r2 = r0 - (0xc); /* 0x31a2e: sub.w r2, r0, #0xc */
    s1 = s1 - (s2 * s6); /* 0x31a32: vmls.f32 s1, s2, s6 */
    s1 = s1 - (s4 * s5); /* 0x31a36: vmls.f32 s1, s4, s5 */
    *(float *)(r1 + (0)) = s1; /* 0x31a3a: vstr s1, [r1] */
    *(float *)(r3 + (8)) = s3; /* 0x31a3e: vstr s3, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x31a42: vstr s0, [r3, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x31a46: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31a4a: vstr s1, [r1, #4] */
    *(float *)(r0 + (0)) = s1; /* 0x31a4e: vstr s1, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x31a52: vldr s0, [r2] */
    s2 = *(float *)(r2 + (4)); /* 0x31a56: vldr s2, [r2, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x31a5a: vldr s3, [r0, #4] */
    s0 = (s1 * s0); /* 0x31a5e: vmul.f32 s0, s1, s0 */
    s6 = *(float *)(r2 + (8)); /* 0x31a62: vldr s6, [r2, #8] */
    s5 = *(float *)(r0 + (8)); /* 0x31a66: vldr s5, [r0, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 80); /* 0x31a6a: ldr r1, [pc, #0x11c] */
    r3 = r0 + (0xc); /* 0x31a6c: add.w r3, r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x31a70: vmla.f32 s0, s3, s2 */
    s2 = *(float *)(r3 + (4)); /* 0x31a74: vldr s2, [r3, #4] */
    s4 = *(float *)(r1 + (0)); /* 0x31a78: vldr s4, [r1] */
    r2 = r0 + (0x18); /* 0x31a7c: add.w r2, r0, #0x18 */
    s0 = s0 + (s5 * s6); /* 0x31a80: vmla.f32 s0, s5, s6 */
    s5 = *(float *)(r3 + (8)); /* 0x31a84: vldr s5, [r3, #8] */
    s6 = *(float *)(r1 + (4)); /* 0x31a88: vldr s6, [r1, #4] */
    r1 = r0 + (0x24); /* 0x31a8c: add.w r1, r0, #0x24 */
    s0 = s0 - (s2 * s4); /* 0x31a90: vmls.f32 s0, s2, s4 */
    s0 = s0 - (s5 * s6); /* 0x31a94: vmls.f32 s0, s5, s6 */
    *(float *)(r3 + (0)) = s0; /* 0x31a98: vstr s0, [r3] */
    *(float *)(r0 + (8)) = s3; /* 0x31a9c: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31aa0: vstr s1, [r0, #4] */
    *(float *)(r3 + (8)) = s2; /* 0x31aa4: vstr s2, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x31aa8: vstr s0, [r3, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x31aac: vstr s0, [r1] */
    s1 = *(float *)(r2 + (0)); /* 0x31ab0: vldr s1, [r2] */
    s2 = *(float *)(r2 + (4)); /* 0x31ab4: vldr s2, [r2, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x31ab8: vldr s3, [r1, #4] */
    s1 = (s0 * s1); /* 0x31abc: vmul.f32 s1, s0, s1 */
    s5 = *(float *)(r2 + (8)); /* 0x31ac0: vldr s5, [r2, #8] */
    s4 = *(float *)(r1 + (8)); /* 0x31ac4: vldr s4, [r1, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 88); /* 0x31ac8: ldr r2, [pc, #0xc0] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x31aca: adds r0, #0x30 */
    s1 = s1 + (s3 * s2); /* 0x31acc: vmla.f32 s1, s3, s2 */
    s2 = *(float *)(r0 + (4)); /* 0x31ad0: vldr s2, [r0, #4] */
    s6 = *(float *)(r2 + (0)); /* 0x31ad4: vldr s6, [r2] */
    r3 = r0 + (0xc); /* 0x31ad8: add.w r3, r0, #0xc */
    s1 = s1 + (s4 * s5); /* 0x31adc: vmla.f32 s1, s4, s5 */
    s4 = *(float *)(r0 + (8)); /* 0x31ae0: vldr s4, [r0, #8] */
    s5 = *(float *)(r2 + (4)); /* 0x31ae4: vldr s5, [r2, #4] */
    r2 = r0 + (0x18); /* 0x31ae8: add.w r2, r0, #0x18 */
    s1 = s1 - (s2 * s6); /* 0x31aec: vmls.f32 s1, s2, s6 */
    s1 = s1 - (s4 * s5); /* 0x31af0: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31af4: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x31af8: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x31afc: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x31b00: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31b04: vstr s1, [r0, #4] */
    *(float *)(r2 + (0)) = s1; /* 0x31b08: vstr s1, [r2] */
    s0 = *(float *)(r3 + (0)); /* 0x31b0c: vldr s0, [r3] */
    s2 = *(float *)(r3 + (4)); /* 0x31b10: vldr s2, [r3, #4] */
    s0 = (s1 * s0); /* 0x31b14: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r2 + (4)); /* 0x31b18: vldr s3, [r2, #4] */
    s4 = *(float *)(r3 + (8)); /* 0x31b1c: vldr s4, [r3, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 96); /* 0x31b20: ldr r1, [pc, #0x6c] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x31b22: adds r0, #0x24 */
    s0 = s0 + (s3 * s2); /* 0x31b24: vmla.f32 s0, s3, s2 */
    s2 = *(float *)(r2 + (8)); /* 0x31b28: vldr s2, [r2, #8] */
    s5 = *(float *)(r1 + (4)); /* 0x31b2c: vldr s5, [r1, #4] */
    s0 = s0 + (s2 * s4); /* 0x31b30: vmla.f32 s0, s2, s4 */
    s4 = *(float *)(r1 + (0)); /* 0x31b34: vldr s4, [r1] */
    s2 = *(float *)(r0 + (4)); /* 0x31b38: vldr s2, [r0, #4] */
    s0 = s0 - (s2 * s4); /* 0x31b3c: vmls.f32 s0, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x31b40: vldr s4, [r0, #8] */
    s0 = s0 - (s4 * s5); /* 0x31b44: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x31b48: vstr s0, [r0] */
    *(float *)(r2 + (8)) = s3; /* 0x31b4c: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x31b50: vstr s1, [r2, #4] */
    s1 = 0x1.4ccccc0000000p-1f; /* 0x31b54: vldr s1, [pc, #60] */
    *(float *)(r0 + (8)) = s2; /* 0x31b58: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31b5c: vstr s0, [r0, #4] */
    s0 = (s0 * s1); /* 0x31b60: vmul.f32 s0, s0, s1 */
    *(float *)(r6 + (0)) = s0; /* 0x31b64: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x31b68: vstr s0, [r6, #4] */
L31b6c:
    flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x31b6c: adds r5, r5, #0x2 */
    goto L31b98; /* 0x31b6e: b 0x31b98 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1b98> */
L31b98:
    flags_sub(r5, r7, &n, &z, &c, &v); /* 0x31b98: cmp r5, r7 */
    if (n != v) { goto L31362; } /* 0x31b9a: blt.w 0x31362 <_binary__workspace_AmperoMini_Effects_stock_AMP_33_EngleSaga2_bin_start+0x1362> */
    return; /* 0x31ba6: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
