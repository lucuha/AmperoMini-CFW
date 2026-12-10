/* C transcription of ZenGarden. Stock FX1 SHA-256: db3008e515d375276d5d3da25a318c7d026a7b24123557baa50f3fcbc152cda6 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[128];

#include "../stock_drive_exp.h"
static const float knob_curve[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.028a1e0000000p-4f,
    0x1.6d9be40000000p-4f, 0x1.bfd0d00000000p-4f, 0x1.028a1e0000000p-3f, 0x1.210e020000000p-3f,
    0x1.3ca42a0000000p-3f, 0x1.5604180000000p-3f, 0x1.6da1220000000p-3f, 0x1.83cf2c0000000p-3f,
    0x1.98c7e20000000p-3f, 0x1.acba740000000p-3f, 0x1.bfcb920000000p-3f, 0x1.d215760000000p-3f,
    0x1.e3ad180000000p-3f, 0x1.f4a7720000000p-3f, 0x1.028a1e0000000p-2f, 0x1.0a7efa0000000p-2f,
    0x1.12378a0000000p-2f, 0x1.19bbae0000000p-2f, 0x1.210e020000000p-2f, 0x1.2831260000000p-2f,
    0x1.2f2a5a0000000p-2f, 0x1.35f99c0000000p-2f, 0x1.3ca42a0000000p-2f, 0x1.432ca60000000p-2f,
    0x1.49930c0000000p-2f, 0x1.4fd9fe0000000p-2f, 0x1.5604180000000p-2f, 0x1.5c115e0000000p-2f,
    0x1.62046c0000000p-2f, 0x1.67dd440000000p-2f, 0x1.6da1220000000p-2f, 0x1.734aca0000000p-2f,
    0x1.78e21a0000000p-2f, 0x1.7e61d00000000p-2f, 0x1.83cf2c0000000p-2f, 0x1.8927920000000p-2f,
    0x1.8e6d9c0000000p-2f, 0x1.93a3ec0000000p-2f, 0x1.98c7e20000000p-2f, 0x1.9ddc1e0000000p-2f,
    0x1.a2e0a00000000p-2f, 0x1.a7d5660000000p-2f, 0x1.acbd120000000p-2f, 0x1.b195040000000p-2f,
    0x1.b65fd80000000p-2f, 0x1.bb1d920000000p-2f, 0x1.bfcb920000000p-2f, 0x1.c471b40000000p-2f,
    0x1.c9081c0000000p-2f, 0x1.cd94080000000p-2f, 0x1.d215760000000p-2f, 0x1.d68c6a0000000p-2f,
    0x1.daf6400000000p-2f, 0x1.df583a0000000p-2f, 0x1.e3ad180000000p-2f, 0x1.e7fa1a0000000p-2f,
    0x1.ec3c9e0000000p-2f, 0x1.f077460000000p-2f, 0x1.f4a7720000000p-2f, 0x1.f8cfc00000000p-2f,
    0x1.fced920000000p-2f, 0x1.0083120000000p-1f, 0x1.028a1e0000000p-1f, 0x1.048d3a0000000p-1f,
    0x1.068b1a0000000p-1f, 0x1.08865a0000000p-1f, 0x1.0a7efa0000000p-1f, 0x1.0c725c0000000p-1f,
    0x1.0e63200000000p-1f, 0x1.104ea40000000p-1f, 0x1.1238da0000000p-1f, 0x1.141dd20000000p-1f,
    0x1.16002a0000000p-1f, 0x1.17dfe40000000p-1f, 0x1.19bbae0000000p-1f, 0x1.1b94da0000000p-1f,
    0x1.1d6b660000000p-1f, 0x1.1f3e040000000p-1f, 0x1.210e020000000p-1f, 0x1.22da120000000p-1f,
    0x1.24a4d20000000p-1f, 0x1.266cf40000000p-1f, 0x1.2831260000000p-1f, 0x1.29f2ba0000000p-1f,
    0x1.2bb2fe0000000p-1f, 0x1.2d6f540000000p-1f, 0x1.2f290a0000000p-1f, 0x1.30e1720000000p-1f,
    0x1.3295ea0000000p-1f, 0x1.3449120000000p-1f, 0x1.35f99c0000000p-1f, 0x1.37a7860000000p-1f,
    0x1.3954220000000p-1f, 0x1.3afcce0000000p-1f, 0x1.3ca42a0000000p-1f, 0x1.3e48e80000000p-1f,
    0x1.3fec560000000p-1f, 0x1.418d260000000p-1f, 0x1.432b560000000p-1f, 0x1.44c8360000000p-1f,
    0x1.4663c80000000p-1f, 0x1.47fb6a0000000p-1f, 0x1.4991bc0000000p-1f, 0x1.4b26c00000000p-1f,
    0x1.4cb9240000000p-1f, 0x1.4e4a380000000p-1f, 0x1.4fd9fe0000000p-1f, 0x1.5167240000000p-1f,
    0x1.52f1aa0000000p-1f, 0x1.547ae20000000p-1f, 0x1.5602ca0000000p-1f, 0x1.5789620000000p-1f,
    0x1.590d5a0000000p-1f, 0x1.5a90040000000p-1f, 0x1.5c115e0000000p-1f, 0x1.5d90180000000p-1f,
    0x1.5f0d840000000p-1f, 0x1.6089a00000000p-1f, 0x1.62046c0000000p-1f, 0x1.637c9a0000000p-1f,
    0x1.64f4c60000000p-1f, 0x1.666a560000000p-1f, 0x1.67de940000000p-1f, 0x1.6951820000000p-1f,
    0x1.6ac1d20000000p-1f, 0x1.6c32220000000p-1f, 0x1.6d9fd40000000p-1f, 0x1.6f0d840000000p-1f,
    0x1.7078960000000p-1f, 0x1.71e3a80000000p-1f, 0x1.734c1a0000000p-1f, 0x1.74b33e0000000p-1f,
    0x1.7619120000000p-1f, 0x1.777d960000000p-1f, 0x1.78e0ca0000000p-1f, 0x1.7a42ae0000000p-1f,
    0x1.7ba4940000000p-1f, 0x1.7d03da0000000p-1f, 0x1.7e61d00000000p-1f, 0x1.7fbe760000000p-1f,
    0x1.8119ce0000000p-1f, 0x1.8275260000000p-1f, 0x1.83cdde0000000p-1f, 0x1.8526960000000p-1f,
    0x1.867dfe0000000p-1f, 0x1.87d2c80000000p-1f, 0x1.8927920000000p-1f, 0x1.8a7b0c0000000p-1f,
    0x1.8bcd360000000p-1f, 0x1.8d1e100000000p-1f, 0x1.8e6eec0000000p-1f, 0x1.8fbd280000000p-1f,
    0x1.910b640000000p-1f, 0x1.9258500000000p-1f, 0x1.93a3ec0000000p-1f, 0x1.94ee3a0000000p-1f,
    0x1.9638860000000p-1f, 0x1.9781840000000p-1f, 0x1.98c7e20000000p-1f, 0x1.9a0f900000000p-1f,
    0x1.9b54a00000000p-1f, 0x1.9c99ae0000000p-1f, 0x1.9ddc1e0000000p-1f, 0x1.9f1e8e0000000p-1f,
    0x1.a060fe0000000p-1f, 0x1.a1a0d00000000p-1f, 0x1.a2e0a00000000p-1f, 0x1.a41f220000000p-1f,
    0x1.a55da20000000p-1f, 0x1.a699840000000p-1f, 0x1.a7d5660000000p-1f, 0x1.a911480000000p-1f,
    0x1.aa4a8c0000000p-1f, 0x1.ab83d00000000p-1f, 0x1.acbbc20000000p-1f, 0x1.adf3b60000000p-1f,
    0x1.af2a5a0000000p-1f, 0x1.b05fae0000000p-1f, 0x1.b195040000000p-1f, 0x1.b2c9080000000p-1f,
    0x1.b3fbbe0000000p-1f, 0x1.b52d240000000p-1f, 0x1.b65e8a0000000p-1f, 0x1.b78fee0000000p-1f,
    0x1.b8beb60000000p-1f, 0x1.b9eecc0000000p-1f, 0x1.bb1c440000000p-1f, 0x1.bc49ba0000000p-1f,
    0x1.bd75e20000000p-1f, 0x1.bea20a0000000p-1f, 0x1.bfcce20000000p-1f, 0x1.c0f66a0000000p-1f,
    0x1.c21ff20000000p-1f, 0x1.c3497c0000000p-1f, 0x1.c470640000000p-1f, 0x1.c5974e0000000p-1f,
    0x1.c6be380000000p-1f, 0x1.c7e3d20000000p-1f, 0x1.c9081c0000000p-1f, 0x1.ca2c660000000p-1f,
    0x1.cb50b00000000p-1f, 0x1.cc725c0000000p-1f, 0x1.cd95580000000p-1f, 0x1.ceb5b20000000p-1f,
    0x1.cfd60e0000000p-1f, 0x1.d0f66a0000000p-1f, 0x1.d215760000000p-1f, 0x1.d334820000000p-1f,
    0x1.d452400000000p-1f, 0x1.d56eac0000000p-1f, 0x1.d68b1a0000000p-1f, 0x1.d7a7860000000p-1f,
    0x1.d8c2a40000000p-1f, 0x1.d9dc720000000p-1f, 0x1.daf6400000000p-1f, 0x1.dc100e0000000p-1f,
    0x1.dd288c0000000p-1f, 0x1.de3fbc0000000p-1f, 0x1.df56ea0000000p-1f, 0x1.e06e1a0000000p-1f,
    0x1.e183fa0000000p-1f, 0x1.e298880000000p-1f, 0x1.e3ae680000000p-1f, 0x1.e4c1a80000000p-1f,
    0x1.e5d4e80000000p-1f, 0x1.e6e82a0000000p-1f, 0x1.e7fa1a0000000p-1f, 0x1.e90c0a0000000p-1f,
    0x1.ea1cac0000000p-1f, 0x1.eb2d4e0000000p-1f, 0x1.ec3dee0000000p-1f, 0x1.ed4d400000000p-1f,
    0x1.ee5b420000000p-1f, 0x1.ef69440000000p-1f, 0x1.f077460000000p-1f, 0x1.f183fa0000000p-1f,
    0x1.f290ac0000000p-1f, 0x1.f39c0e0000000p-1f, 0x1.f4a7720000000p-1f, 0x1.f5b2d40000000p-1f,
    0x1.f6bce80000000p-1f, 0x1.f7c5ac0000000p-1f, 0x1.f8cfc00000000p-1f, 0x1.f9d8840000000p-1f,
    0x1.fadff80000000p-1f, 0x1.fbe76c0000000p-1f, 0x1.fceee00000000p-1f, 0x1.fdf5060000000p-1f,
    0x1.fefb2a0000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
};
static const float gain_scale_and_fir[] = {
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

static void init_tone(void)
{
    uintptr_t r0 = 0, r1 = 0, r2 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    ; /* 0x24288: vpush {d8, d9, d10, d11, d12} */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x2428c: ldr r2, [pc, #0x110] */
    s7 = 0x1.939fbc0000000p-4f; /* 0x2428e: vldr s7, [pc, #276] */
    s5 = 0x1.2da83a0000000p-6f; /* 0x24292: vldr s5, [pc, #276] */
    s4 = 0x1.6ac3b60000000p-3f; /* 0x24296: vldr s4, [pc, #276] */
    s6 = 0x1.9b5e1c0000000p-1f; /* 0x2429a: vldr s6, [pc, #276] */
    s8 = 0x1.50e9d00000000p-12f; /* 0x2429e: vldr s8, [pc, #276] */
    s11 = 0x1.28648e0000000p-6f; /* 0x242a2: vldr s11, [pc, #276] */
    s25 = 0x1.1abc440000000p-4f; /* 0x242a6: vldr s25, [pc, #276] */
    s2 = 0x1.fcd1e20000000p-5f; /* 0x242aa: vldr s2, [pc, #276] */
    s3 = 0x1.4904560000000p-3f; /* 0x242ae: vldr s3, [pc, #276] */
    s22 = 0x1.f5a2c40000000p-1f; /* 0x242b2: vldr s22, [pc, #276] */
    s23 = 0x1.b769080000000p-4f; /* 0x242b6: vldr s23, [pc, #276] */
    s24 = 0x1.4904580000000p-4f; /* 0x242ba: vldr s24, [pc, #276] */
    s12 = 0x1.69eb2e0000000p-3f; /* 0x242be: vldr s12, [pc, #276] */
    s15 = 0x1.a585340000000p-1f; /* 0x242c2: vldr s15, [pc, #276] */
    s17 = 0x1.6da6260000000p-4f; /* 0x242c6: vldr s17, [pc, #276] */
    s19 = 0x1.6630360000000p-4f; /* 0x242ca: vldr s19, [pc, #276] */
    s13 = 0x1.fad5c80000000p-15f; /* 0x242ce: vldr s13, [pc, #276] */
    s14 = 0x1.6d15ee0000000p-6f; /* 0x242d2: vldr s14, [pc, #276] */
    s16 = 0x1.6083ae0000000p-6f; /* 0x242d6: vldr s16, [pc, #276] */
    s1 = *(float *)(r2 + (12)); /* 0x242da: vldr s1, [r2, #12] */
    s0 = *(float *)(r2 + (20)); /* 0x242de: vldr s0, [r2, #20] */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x242e2: ldr r0, [pc, #0x114] */
    s4 = (s1 * s4); /* 0x242e4: vmul.f32 s4, s1, s4 */
    s5 = (s0 * s5); /* 0x242e8: vmul.f32 s5, s0, s5 */
    s10 = (s1 * s7); /* 0x242ec: vmul.f32 s10, s1, s7 */
    s6 = (s1 * s6); /* 0x242f0: vmul.f32 s6, s1, s6 */
    s4 = s4 - (s0 * s8); /* 0x242f4: vmls.f32 s4, s0, s8 */
    s9 = (s1 * s2); /* 0x242f8: vmul.f32 s9, s1, s2 */
    s8 = s5; /* 0x242fc: vmov.f32 s8, s5 */
    s2 = (s1 * s1); /* 0x24300: vmul.f32 s2, s1, s1 */
    s7 = (s10 * s0); /* 0x24304: vmul.f32 s7, s10, s0 */
    s6 = s6 - (s0 * s11); /* 0x24308: vmls.f32 s6, s0, s11 */
    s5 = s5 - (s1 * s22); /* 0x2430c: vmls.f32 s5, s1, s22 */
    s21 = (s1 * s3); /* 0x24310: vmul.f32 s21, s1, s3 */
    s8 = s8 - (s1 * s25); /* 0x24314: vmls.f32 s8, s1, s25 */
    s22 = (s2 * s3); /* 0x24318: vmul.f32 s22, s2, s3 */
    s7 = s7 - (s0 * s11); /* 0x2431c: vmls.f32 s7, s0, s11 */
    s3 = (s2 * s24); /* 0x24320: vmul.f32 s3, s2, s24 */
    s4 = s4 - (s21 * s0); /* 0x24324: vmls.f32 s4, s21, s0 */
    s6 = s6 + (s10 * s0); /* 0x24328: vmla.f32 s6, s10, s0 */
    s5 = s5 + (s9 * s0); /* 0x2432c: vmla.f32 s5, s9, s0 */
    s8 = s8 + (s9 * s0); /* 0x24330: vmla.f32 s8, s9, s0 */
    s7 = s7 - (s1 * s23); /* 0x24334: vmls.f32 s7, s1, s23 */
    s18 = 0x1.4f3e2c0000000p-6f; /* 0x24338: vldr s18, [pc, #180] */
    s4 = s4 + (s22 * s0); /* 0x2433c: vmla.f32 s4, s22, s0 */
    s6 = s6 - (s3 * s0); /* 0x24340: vmls.f32 s6, s3, s0 */
    s5 = s5 - (s3 * s0); /* 0x24344: vmls.f32 s5, s3, s0 */
    s8 = s8 - (s3 * s0); /* 0x24348: vmls.f32 s8, s3, s0 */
    s7 = s7 - (s3 * s0); /* 0x2434c: vmls.f32 s7, s3, s0 */
    s20 = 0x1.42abec0000000p-6f; /* 0x24350: vldr s20, [pc, #160] */
    s4 = s4 - (s2 * s12); /* 0x24354: vmls.f32 s4, s2, s12 */
    s6 = s6 - (s2 * s15); /* 0x24358: vmls.f32 s6, s2, s15 */
    s0 = (s5 + s2); /* 0x2435c: vadd.f32 s0, s5, s2 */
    s8 = s8 + (s2 * s17); /* 0x24360: vmla.f32 s8, s2, s17 */
    s7 = s7 + (s2 * s19); /* 0x24364: vmla.f32 s7, s2, s19 */
    r1 = r0 + (0xc); /* 0x24368: add.w r1, r0, #0xc */
    s1 = (s0 - s14); /* 0x2436c: vsub.f32 s1, s0, s14 */
    s0 = (s4 - s13); /* 0x24370: vsub.f32 s0, s4, s13 */
    s2 = (s6 + s16); /* 0x24374: vadd.f32 s2, s6, s16 */
    s3 = (s8 - s18); /* 0x24378: vsub.f32 s3, s8, s18 */
    *(float *)(r0 + (0)) = s1; /* 0x2437c: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x24380: vstr s0, [r0, #4] */
    s5 = (s7 + s20); /* 0x24384: vadd.f32 s5, s7, s20 */
    *(float *)(r0 + (8)) = s2; /* 0x24388: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s3; /* 0x2438c: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x24390: vstr s0, [r1, #4] */
    *(float *)(r1 + (8)) = s5; /* 0x24394: vstr s5, [r1, #8] */
    ; /* 0x24398: vpop {d8, d9, d10, d11, d12} */
    return; /* 0x2439c: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s2 = 0, s3 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23cd8: push {r4, lr} */
    r2 = *(uint16_t *)(r0 + (0)); /* 0x23cda: ldrh r2, [r0] */
    r1 = (uintptr_t)((const uint8_t *)gain_scale_and_fir + 0); /* 0x23cdc: ldr r1, [pc, #0xac] */
    s0 = from_bits(r2); /* 0x23cde: vmov s0, r2 */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x23ce2: ldr r4, [pc, #0xac] */
    s1 = *(float *)(r1 + (0)); /* 0x23ce4: vldr s1, [r1] */
    s0 = (float)to_bits(s0); /* 0x23ce8: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23cec: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (12)) = s0; /* 0x23cf0: vstr s0, [r4, #12] */
    r2 = *(uint16_t *)(r0 + (0x2)); /* 0x23cf4: ldrh r2, [r0, #0x2] */
    s0 = from_bits(r2); /* 0x23cf6: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x23cfa: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23cfe: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (28)) = s0; /* 0x23d02: vstr s0, [r4, #28] */
    r2 = *(uint16_t *)(r0 + (0x4)); /* 0x23d06: ldrh r2, [r0, #0x4] */
    s0 = from_bits(r2); /* 0x23d08: vmov s0, r2 */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23d0c: ldr r2, [pc, #0x88] */
    s0 = (float)to_bits(s0); /* 0x23d0e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23d12: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (36)) = s0; /* 0x23d16: vstr s0, [r4, #36] */
    r1 = *(uint16_t *)(r0 + (0x6)); /* 0x23d1a: ldrh r1, [r0, #0x6] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x23d1c: movs r0, #0x0 */
    s0 = 0x0.0p+0f; /* 0x23d1e: vldr s0, [pc, #116] */
    r2 = r2 + (((uint32_t)r1 << 2)); /* 0x23d22: add.w r2, r2, r1, lsl #2 */
    r1 = (uintptr_t)((uint8_t *)state + 72); /* 0x23d26: ldr r1, [pc, #0x74] */
    s1 = *(float *)(r2 + (0)); /* 0x23d28: vldr s1, [r2] */
    *(float *)(r4 + (20)) = s1; /* 0x23d2c: vstr s1, [r4, #20] */
    *(float *)(r4 + (0)) = s0; /* 0x23d30: vstr s0, [r4] */
    *(float *)(r4 + (4)) = s0; /* 0x23d34: vstr s0, [r4, #4] */
    *(AliasWord *)(r1 + (0x18)) = r0; /* 0x23d38: str r0, [r1, #0x18] */
    *(AliasWord *)(r1 + (0x1c)) = r0; /* 0x23d3a: str r0, [r1, #0x1c] */
    *(AliasWord *)(r1 + (0x20)) = r0; /* 0x23d3c: str r0, [r1, #0x20] */
    *(AliasWord *)(r1 + (0x24)) = r0; /* 0x23d3e: str r0, [r1, #0x24] */
    *(AliasWord *)(r1 + (0x28)) = r0; /* 0x23d40: str r0, [r1, #0x28] */
    *(AliasWord *)(r1 + (0x2c)) = r0; /* 0x23d42: str r0, [r1, #0x2c] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23d44: movs r1, #0xa0 */
    *(AliasWord *)(r4 + (0x38)) = r0; /* 0x23d46: str r0, [r4, #0x38] */
    *(AliasWord *)(r4 + (0x3c)) = r0; /* 0x23d48: str r0, [r4, #0x3c] */
    *(AliasWord *)(r4 + (0x40)) = r0; /* 0x23d4a: str r0, [r4, #0x40] */
    *(AliasWord *)(r4 + (0x44)) = r0; /* 0x23d4c: str r0, [r4, #0x44] */
    r0 = (uintptr_t)((uint8_t *)state + 120); /* 0x23d4e: ldr r0, [pc, #0x50] */
    memset((void*)r0, 0, r1); /* 0x23d50: bl 0x2392c */
    init_tone(); /* 0x23d54: bl 0x24288 */
    s3 = 0x1.44ca700000000p+0f; /* 0x23d58: vldr s3, [pc, #76] */
    s0 = *(float *)(r4 + (28)); /* 0x23d5c: vldr s0, [r4, #28] */
    s2 = 0x1.219bf60000000p+0f; /* 0x23d60: vldr s2, [pc, #72] */
    s1 = -0x1.1974380000000p-4f; /* 0x23d64: vldr s1, [pc, #60] */
    r0 = r4 + (0x28); /* 0x23d68: add.w r0, r4, #0x28 */
    s3 = (s0 - s3); /* 0x23d6c: vsub.f32 s3, s0, s3 */
    s0 = (s2 - s0); /* 0x23d70: vsub.f32 s0, s2, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x23d74: vstr s1, [r0] */
    r1 = r0 + (0x8); /* 0x23d78: add.w r1, r0, #0x8 */
    *(float *)(r0 + (4)) = s1; /* 0x23d7c: vstr s1, [r0, #4] */
    *(float *)(r1 + (0)) = s3; /* 0x23d80: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x23d84: vstr s0, [r1, #4] */
    return; /* 0x23d88: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23db0: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r9 = r1; /* 0x23db4: mov r9, r1 */
    r10 = r0; /* 0x23db6: mov r10, r0 */
    r0 = (uintptr_t)((const uint8_t *)gain_scale_and_fir + 0); /* 0x23db8: ldr r0, [pc, #0x3f8] */
    ; /* 0x23dba: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x23dbe: ldrh r1, [r2] */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x23dc0: ldr r5, [pc, #0x3f4] */
    s28 = 0x0.0p+0f; /* 0x23dc2: vldr s28, [pc, #1016] */
    s0 = from_bits(r1); /* 0x23dc6: vmov s0, r1 */
    s1 = *(float *)(r0 + (0)); /* 0x23dca: vldr s1, [r0] */
    r11 = (uintptr_t)on;
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23dd2: movs r4, #0x0 */
    s0 = (float)to_bits(s0); /* 0x23dd4: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23dd8: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (8)) = s0; /* 0x23ddc: vstr s0, [r5, #8] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x23de0: ldrh r1, [r2, #0x2] */
    s0 = from_bits(r1); /* 0x23de2: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x23de6: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23dea: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (24)) = s0; /* 0x23dee: vstr s0, [r5, #24] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x23df2: ldrh r1, [r2, #0x4] */
    s0 = from_bits(r1); /* 0x23df4: vmov s0, r1 */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23df8: ldr r1, [pc, #0x3c4] */
    s0 = (float)to_bits(s0); /* 0x23dfa: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23dfe: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (32)) = s0; /* 0x23e02: vstr s0, [r5, #32] */
    r0 = *(uint16_t *)(r2 + (0x6)); /* 0x23e06: ldrh r0, [r2, #0x6] */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x23e08: add.w r0, r1, r0, lsl #2 */
    s1 = *(float *)(r0 + (0)); /* 0x23e0c: vldr s1, [r0] */
    *(float *)(r5 + (16)) = s1; /* 0x23e10: vstr s1, [r5, #16] */
    s1 = *(float *)(r5 + (36)); /* 0x23e14: vldr s1, [r5, #36] */
    s2 = 0x1.47ae140000000p-8f; /* 0x23e18: vldr s2, [pc, #936] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23e1c: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e20: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23e4e; } /* 0x23e24: beq 0x23e4e */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23e26: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e2a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23e40; } /* 0x23e2e: ble 0x23e40 */
    s1 = (s1 + s2); /* 0x23e30: vadd.f32 s1, s1, s2 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23e34: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e38: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23e52; } /* 0x23e3c: ble 0x23e52 */
    goto L23e4e; /* 0x23e3e: b 0x23e4e */
L23e40: s1 = (s1 - s2); /* 0x23e40: vsub.f32 s1, s1, s2 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23e44: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e48: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23e52; } /* 0x23e4c: bhs 0x23e52 */
L23e4e: s1 = s0; /* 0x23e4e: vmov.f32 s1, s0 */
L23e52: flags_sub(r9, 0x0, &n, &z, &c, &v); /* 0x23e52: cmp.w r9, #0x0 */
    *(float *)(r5 + (36)) = s1; /* 0x23e56: vstr s1, [r5, #36] */
    ; /* 0x23e5a: itt le */
    ; /* 0x23e5c: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x23e60: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s30 = 0x1.6ac3b60000000p-3f; /* 0x23e64: vldr s30, [pc, #864] */
    s20 = 0x1.50e9d00000000p-12f; /* 0x23e68: vldr s20, [pc, #864] */
    s18 = 0x1.4904560000000p-3f; /* 0x23e6c: vldr s18, [pc, #864] */
    s21 = 0x1.69eb2e0000000p-3f; /* 0x23e70: vldr s21, [pc, #864] */
    s22 = 0x1.fad5c80000000p-15f; /* 0x23e74: vldr s22, [pc, #864] */
    s19 = 0x1.28648e0000000p-6f; /* 0x23e78: vldr s19, [pc, #864] */
    s31 = 0x1.939fbc0000000p-4f; /* 0x23e7c: vldr s31, [pc, #864] */
    r7 = (uintptr_t)((uint8_t *)state + 72); /* 0x23e80: ldr r7, [pc, #0x360] */
    s17 = -0x1.99999a0000000p+0f; /* 0x23e82: vldr s17, [pc, #868] */
    ; /* 0x23e86: nop  */
L23e88: r0 = *(uint8_t *)(r11 + (0)); /* 0x23e88: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23e8c: cmp r0, #0x0 */
    if (z) { goto L24278; } /* 0x23e8e: beq.w 0x24278 */
    s0 = *(float *)(r5 + (12)); /* 0x23e92: vldr s0, [r5, #12] */
    s1 = *(float *)(r5 + (8)); /* 0x23e96: vldr s1, [r5, #8] */
    r8 = r10 + (((uint32_t)r4 << 2)); /* 0x23e9a: add.w r8, r10, r4, lsl #2 */
    s16 = *(float *)(r8 + (0)); /* 0x23e9e: vldr s16, [r8] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23ea2: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23ea6: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L23ebe; } /* 0x23eaa: bne 0x23ebe */
    s0 = *(float *)(r5 + (20)); /* 0x23eac: vldr s0, [r5, #20] */
    s2 = *(float *)(r5 + (16)); /* 0x23eb0: vldr s2, [r5, #16] */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x23eb4: vcmp.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23eb8: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23fac; } /* 0x23ebc: beq 0x23fac */
L23ebe: *(float *)(r5 + (12)) = s1; /* 0x23ebe: vstr s1, [r5, #12] */
    s0 = *(float *)(r5 + (16)); /* 0x23ec2: vldr s0, [r5, #16] */
    *(float *)(r5 + (20)) = s0; /* 0x23ec6: vstr s0, [r5, #20] */
    s2 = 0x1.2da83a0000000p-6f; /* 0x23eca: vldr s2, [pc, #800] */
    s4 = 0x1.9b5e1c0000000p-1f; /* 0x23ece: vldr s4, [pc, #800] */
    s12 = 0x1.1abc440000000p-4f; /* 0x23ed2: vldr s12, [pc, #800] */
    s3 = 0x1.fcd1e20000000p-5f; /* 0x23ed6: vldr s3, [pc, #800] */
    s13 = 0x1.f5a2c40000000p-1f; /* 0x23eda: vldr s13, [pc, #800] */
    s25 = 0x1.b769080000000p-4f; /* 0x23ede: vldr s25, [pc, #800] */
    s9 = 0x1.4904580000000p-4f; /* 0x23ee2: vldr s9, [pc, #800] */
    s10 = 0x1.a585340000000p-1f; /* 0x23ee6: vldr s10, [pc, #800] */
    s23 = 0x1.6da6260000000p-4f; /* 0x23eea: vldr s23, [pc, #800] */
    s26 = 0x1.6630360000000p-4f; /* 0x23eee: vldr s26, [pc, #800] */
    s14 = 0x1.6d15ee0000000p-6f; /* 0x23ef2: vldr s14, [pc, #800] */
    s11 = 0x1.6083ae0000000p-6f; /* 0x23ef6: vldr s11, [pc, #800] */
    s24 = 0x1.4f3e2c0000000p-6f; /* 0x23efa: vldr s24, [pc, #800] */
    s27 = 0x1.42abec0000000p-6f; /* 0x23efe: vldr s27, [pc, #800] */
    s5 = (s1 * s4); /* 0x23f02: vmul.f32 s5, s1, s4 */
    s2 = (s0 * s2); /* 0x23f06: vmul.f32 s2, s0, s2 */
    s7 = (s1 * s31); /* 0x23f0a: vmul.f32 s7, s1, s31 */
    s4 = (s1 * s30); /* 0x23f0e: vmul.f32 s4, s1, s30 */
    s8 = (s1 * s3); /* 0x23f12: vmul.f32 s8, s1, s3 */
    s29 = s2; /* 0x23f16: vmov.f32 s29, s2 */
    s6 = (s7 * s0); /* 0x23f1a: vmul.f32 s6, s7, s0 */
    s4 = s4 - (s0 * s20); /* 0x23f1e: vmls.f32 s4, s0, s20 */
    s3 = (s1 * s1); /* 0x23f22: vmul.f32 s3, s1, s1 */
    s5 = s5 - (s0 * s19); /* 0x23f26: vmls.f32 s5, s0, s19 */
    s2 = s2 - (s1 * s13); /* 0x23f2a: vmls.f32 s2, s1, s13 */
    s15 = (s1 * s18); /* 0x23f2e: vmul.f32 s15, s1, s18 */
    s29 = s29 - (s1 * s12); /* 0x23f32: vmls.f32 s29, s1, s12 */
    s6 = s6 - (s0 * s19); /* 0x23f36: vmls.f32 s6, s0, s19 */
    s9 = (s3 * s9); /* 0x23f3a: vmul.f32 s9, s3, s9 */
    s4 = s4 - (s15 * s0); /* 0x23f3e: vmls.f32 s4, s15, s0 */
    s5 = s5 + (s7 * s0); /* 0x23f42: vmla.f32 s5, s7, s0 */
    s2 = s2 + (s8 * s0); /* 0x23f46: vmla.f32 s2, s8, s0 */
    s12 = (s3 * s18); /* 0x23f4a: vmul.f32 s12, s3, s18 */
    s29 = s29 + (s8 * s0); /* 0x23f4e: vmla.f32 s29, s8, s0 */
    s6 = s6 - (s1 * s25); /* 0x23f52: vmls.f32 s6, s1, s25 */
    r0 = (uintptr_t)((uint8_t *)state + 84); /* 0x23f56: ldr r0, [pc, #0x2cc] */
    s4 = s4 + (s12 * s0); /* 0x23f58: vmla.f32 s4, s12, s0 */
    s5 = s5 - (s9 * s0); /* 0x23f5c: vmls.f32 s5, s9, s0 */
    s2 = s2 - (s9 * s0); /* 0x23f60: vmls.f32 s2, s9, s0 */
    s29 = s29 - (s9 * s0); /* 0x23f64: vmls.f32 s29, s9, s0 */
    s6 = s6 - (s9 * s0); /* 0x23f68: vmls.f32 s6, s9, s0 */
    s4 = s4 - (s3 * s21); /* 0x23f6c: vmls.f32 s4, s3, s21 */
    s5 = s5 - (s3 * s10); /* 0x23f70: vmls.f32 s5, s3, s10 */
    s0 = (s2 + s3); /* 0x23f74: vadd.f32 s0, s2, s3 */
    s29 = s29 + (s3 * s23); /* 0x23f78: vmla.f32 s29, s3, s23 */
    s6 = s6 + (s3 * s26); /* 0x23f7c: vmla.f32 s6, s3, s26 */
    s1 = (s0 - s14); /* 0x23f80: vsub.f32 s1, s0, s14 */
    s0 = (s4 - s22); /* 0x23f84: vsub.f32 s0, s4, s22 */
    s2 = (s5 + s11); /* 0x23f88: vadd.f32 s2, s5, s11 */
    s3 = (s29 - s24); /* 0x23f8c: vsub.f32 s3, s29, s24 */
    *(float *)(r7 + (0)) = s1; /* 0x23f90: vstr s1, [r7] */
    *(float *)(r7 + (4)) = s0; /* 0x23f94: vstr s0, [r7, #4] */
    s5 = (s6 + s27); /* 0x23f98: vadd.f32 s5, s6, s27 */
    *(float *)(r7 + (8)) = s2; /* 0x23f9c: vstr s2, [r7, #8] */
    *(float *)(r0 + (0)) = s3; /* 0x23fa0: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x23fa4: vstr s0, [r0, #4] */
    *(float *)(r0 + (8)) = s5; /* 0x23fa8: vstr s5, [r0, #8] */
L23fac: s1 = *(float *)(r5 + (28)); /* 0x23fac: vldr s1, [r5, #28] */
    s0 = *(float *)(r5 + (24)); /* 0x23fb0: vldr s0, [r5, #24] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23fb4: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fb8: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23fec; } /* 0x23fbc: beq 0x23fec */
    *(float *)(r5 + (28)) = s0; /* 0x23fbe: vstr s0, [r5, #28] */
    s1 = -0x1.1974380000000p-4f; /* 0x23fc2: vldr s1, [pc, #612] */
    s3 = 0x1.44ca700000000p+0f; /* 0x23fc6: vldr s3, [pc, #612] */
    s2 = 0x1.219bf60000000p+0f; /* 0x23fca: vldr s2, [pc, #612] */
    r0 = (uintptr_t)((uint8_t *)state + 40); /* 0x23fce: ldr r0, [pc, #0x264] */
    s3 = (s0 - s3); /* 0x23fd0: vsub.f32 s3, s0, s3 */
    s0 = (s2 - s0); /* 0x23fd4: vsub.f32 s0, s2, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x23fd8: vstr s1, [r0] */
    r1 = r0 + (0x8); /* 0x23fdc: add.w r1, r0, #0x8 */
    *(float *)(r0 + (4)) = s1; /* 0x23fe0: vstr s1, [r0, #4] */
    *(float *)(r1 + (0)) = s3; /* 0x23fe4: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x23fe8: vstr s0, [r1, #4] */
L23fec: r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x23fec: ldr r0, [pc, #0x248] */
    s24 = 1.000000e+00f; /* 0x23fee: vmov.f32 s24, #1.000000e+00 */
    r1 = r0 + (0xc); /* 0x23ff2: add.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s16; /* 0x23ff6: vstr s16, [r0] */
    s0 = *(float *)(r7 + (0)); /* 0x23ffa: vldr s0, [r7] */
    s9 = *(float *)(r7 + (4)); /* 0x23ffe: vldr s9, [r7, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x24002: vldr s2, [r0, #4] */
    s0 = (s16 * s0); /* 0x24006: vmul.f32 s0, s16, s0 */
    s8 = *(float *)(r7 + (8)); /* 0x2400a: vldr s8, [r7, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x2400e: vldr s7, [r0, #8] */
    r2 = r0 - (0xc); /* 0x24012: sub.w r2, r0, #0xc */
    s0 = s0 + (s2 * s9); /* 0x24016: vmla.f32 s0, s2, s9 */
    s6 = *(float *)(r2 + (4)); /* 0x2401a: vldr s6, [r2, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x2401e: vldr s3, [r1, #4] */
    s1 = *(float *)(r1 + (8)); /* 0x24022: vldr s1, [r1, #8] */
    s5 = *(float *)(r2 + (8)); /* 0x24026: vldr s5, [r2, #8] */
    s4 = *(float *)(r2 + (0)); /* 0x2402a: vldr s4, [r2] */
    s0 = s0 + (s7 * s8); /* 0x2402e: vmla.f32 s0, s7, s8 */
    s0 = s0 - (s3 * s6); /* 0x24032: vmls.f32 s0, s3, s6 */
    s0 = s0 - (s1 * s5); /* 0x24036: vmls.f32 s0, s1, s5 */
    s1 = (s0 / s4); /* 0x2403a: vdiv.f32 s1, s0, s4 */
    *(float *)(r1 + (0)) = s1; /* 0x2403e: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s2; /* 0x24042: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s16; /* 0x24046: vstr s16, [r0, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x2404a: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x2404e: vstr s1, [r1, #4] */
    *(float *)(r5 + (0)) = s1; /* 0x24052: vstr s1, [r5] */
    s0 = *(float *)(r5 + (4)); /* 0x24056: vldr s0, [r5, #4] */
    s2 = 3.000000e+00f; /* 0x2405a: vmov.f32 s2, #3.000000e+00 */
    s3 = 2.000000e+00f; /* 0x2405e: vmov.f32 s3, #2.000000e+00 */
    s29 = 0x1.99999a0000000p-1f; /* 0x24062: vldr s29, [pc, #472] */
    s4 = (s1 - s0); /* 0x24066: vsub.f32 s4, s1, s0 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x2406a: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2406e: vmrs APSR_nzcv, fpscr */
    s1 = (s4 / s2); /* 0x24072: vdiv.f32 s1, s4, s2 */
    s27 = s0; /* 0x24076: vmov.f32 s27, s0 */
    s23 = s0; /* 0x2407a: vmov.f32 s23, s0 */
    s27 = s27 + (s1 * s3); /* 0x2407e: vmla.f32 s27, s1, s3 */
    s23 = s23 + (s1 * s2); /* 0x24082: vmla.f32 s23, s1, s2 */
    s26 = (s0 + s1); /* 0x24086: vadd.f32 s26, s0, s1 */
    if (z || n != v) { goto L2409a; } /* 0x2408a: ble 0x2409a */
    s0 = -(s0); /* 0x2408c: vneg.f32 s0, s0 */
    s0 = stock_drive_exp(s0); /* 0x24090: bl 0x23ac8 */
    s25 = (s24 - s0); /* 0x24094: vsub.f32 s25, s24, s0 */
    goto L240aa; /* 0x24098: b 0x240aa */
L2409a: s0 = (s0 * s29); /* 0x2409a: vmul.f32 s0, s0, s29 */
    s0 = stock_drive_exp(s0); /* 0x2409e: bl 0x23ac8 */
    s0 = (s24 - s0); /* 0x240a2: vsub.f32 s0, s24, s0 */
    s25 = (s0 * s17); /* 0x240a6: vmul.f32 s25, s0, s17 */
L240aa: fn = (s26 < 0.0f); fz = (s26 == 0.0f); fv = (s26 != s26 || 0.0f != 0.0f); fc = !fn; /* 0x240aa: vcmpe.f32 s26, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240ae: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L240c2; } /* 0x240b2: ble 0x240c2 */
    s0 = -(s26); /* 0x240b4: vneg.f32 s0, s26 */
    s0 = stock_drive_exp(s0); /* 0x240b8: bl 0x23ac8 */
    s26 = (s24 - s0); /* 0x240bc: vsub.f32 s26, s24, s0 */
    goto L240d2; /* 0x240c0: b 0x240d2 */
L240c2: s0 = (s26 * s29); /* 0x240c2: vmul.f32 s0, s26, s29 */
    s0 = stock_drive_exp(s0); /* 0x240c6: bl 0x23ac8 */
    s0 = (s24 - s0); /* 0x240ca: vsub.f32 s0, s24, s0 */
    s26 = (s0 * s17); /* 0x240ce: vmul.f32 s26, s0, s17 */
L240d2: fn = (s27 < 0.0f); fz = (s27 == 0.0f); fv = (s27 != s27 || 0.0f != 0.0f); fc = !fn; /* 0x240d2: vcmpe.f32 s27, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240d6: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L240ea; } /* 0x240da: ble 0x240ea */
    s0 = -(s27); /* 0x240dc: vneg.f32 s0, s27 */
    s0 = stock_drive_exp(s0); /* 0x240e0: bl 0x23ac8 */
    s27 = (s24 - s0); /* 0x240e4: vsub.f32 s27, s24, s0 */
    goto L240fa; /* 0x240e8: b 0x240fa */
L240ea: s0 = (s27 * s29); /* 0x240ea: vmul.f32 s0, s27, s29 */
    s0 = stock_drive_exp(s0); /* 0x240ee: bl 0x23ac8 */
    s0 = (s24 - s0); /* 0x240f2: vsub.f32 s0, s24, s0 */
    s27 = (s0 * s17); /* 0x240f6: vmul.f32 s27, s0, s17 */
L240fa: fn = (s23 < 0.0f); fz = (s23 == 0.0f); fv = (s23 != s23 || 0.0f != 0.0f); fc = !fn; /* 0x240fa: vcmpe.f32 s23, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240fe: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24112; } /* 0x24102: ble 0x24112 */
    s0 = -(s23); /* 0x24104: vneg.f32 s0, s23 */
    s0 = stock_drive_exp(s0); /* 0x24108: bl 0x23ac8 */
    s24 = (s24 - s0); /* 0x2410c: vsub.f32 s24, s24, s0 */
    goto L24122; /* 0x24110: b 0x24122 */
L24112: s0 = (s23 * s29); /* 0x24112: vmul.f32 s0, s23, s29 */
    s0 = stock_drive_exp(s0); /* 0x24116: bl 0x23ac8 */
    s0 = (s24 - s0); /* 0x2411a: vsub.f32 s0, s24, s0 */
    s24 = (s0 * s17); /* 0x2411e: vmul.f32 s24, s0, s17 */
L24122: r1 = (uintptr_t)((uint8_t *)state + 120); /* 0x24122: ldr r1, [pc, #0x11c] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x24124: movs r2, #0x90 */
    s23 = s28; /* 0x24126: vmov.f32 s23, s28 */
    r6 = r1; /* 0x2412a: mov r6, r1 */
    r0 = r6 + (0x10); /* 0x2412c: add.w r0, r6, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x24130: bl 0x238b2 */
    *(float *)(r6 + (12)) = s25; /* 0x24134: vstr s25, [r6, #12] */
    *(float *)(r6 + (8)) = s26; /* 0x24138: vstr s26, [r6, #8] */
    r3 = (uintptr_t)((const uint8_t *)gain_scale_and_fir + 4); /* 0x2413c: ldr r3, [pc, #0x104] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x2413e: movs r0, #0x27 */
    *(float *)(r6 + (4)) = s27; /* 0x24140: vstr s27, [r6, #4] */
    *(float *)(r6 + (0)) = s24; /* 0x24144: vstr s24, [r6] */
L24148: r1 = r3 + (((uint32_t)r0 << 2)); /* 0x24148: add.w r1, r3, r0, lsl #2 */
    r2 = r6 + (((uint32_t)r0 << 2)); /* 0x2414c: add.w r2, r6, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x24150: vldr s2, [r1] */
    s3 = *(float *)(r2 + (0)); /* 0x24154: vldr s3, [r2] */
    s0 = *(float *)(r1 + (-4)); /* 0x24158: vldr s0, [r1, #-4] */
    s1 = *(float *)(r2 + (-4)); /* 0x2415c: vldr s1, [r2, #-4] */
    s23 = s23 + (s2 * s3); /* 0x24160: vmla.f32 s23, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x24164: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x24166: cmp.w r0, #0xffffffff */
    s23 = s23 + (s0 * s1); /* 0x2416a: vmla.f32 s23, s0, s1 */
    if (!z && n == v) { goto L24148; } /* 0x2416e: bgt 0x24148 */
    s0 = 1.500000e+00f; /* 0x24170: vmov.f32 s0, #1.500000e+00 */
    r2 = (uintptr_t)((uint8_t *)state + 56); /* 0x24174: ldr r2, [pc, #0xd0] */
    s23 = s23 + (s16 * s0); /* 0x24176: vmla.f32 s23, s16, s0 */
    s0 = *(float *)(r5 + (0)); /* 0x2417a: vldr s0, [r5] */
    r1 = r2 - (0x10); /* 0x2417e: sub.w r1, r2, #0x10 */
    *(float *)(r5 + (4)) = s0; /* 0x24182: vstr s0, [r5, #4] */
    r0 = r1 + (0x18); /* 0x24186: add.w r0, r1, #0x18 */
    *(float *)(r2 + (0)) = s23; /* 0x2418a: vstr s23, [r2] */
    s0 = *(float *)(r1 + (0)); /* 0x2418e: vldr s0, [r1] */
    s5 = *(float *)(r1 + (4)); /* 0x24192: vldr s5, [r1, #4] */
    s4 = *(float *)(r2 + (4)); /* 0x24196: vldr s4, [r2, #4] */
    s0 = (s23 * s0); /* 0x2419a: vmul.f32 s0, s23, s0 */
    r3 = r0 - (0x10); /* 0x2419e: sub.w r3, r0, #0x10 */
    s1 = *(float *)(r0 + (4)); /* 0x241a2: vldr s1, [r0, #4] */
    s3 = *(float *)(r3 + (4)); /* 0x241a6: vldr s3, [r3, #4] */
    s0 = s0 + (s4 * s5); /* 0x241aa: vmla.f32 s0, s4, s5 */
    s2 = *(float *)(r3 + (0)); /* 0x241ae: vldr s2, [r3] */
    goto L2424c; /* 0x241b2: b 0x2424c */
L2424c: s0 = s0 - (s1 * s3); /* 0x2424c: vmls.f32 s0, s1, s3 */
    s1 = (s0 / s2); /* 0x24250: vdiv.f32 s1, s0, s2 */
    s0 = 7.500000e-01f; /* 0x24254: vmov.f32 s0, #7.500000e-01 */
    *(float *)(r0 + (0)) = s1; /* 0x24258: vstr s1, [r0] */
    *(float *)(r2 + (4)) = s23; /* 0x2425c: vstr s23, [r2, #4] */
    *(float *)(r0 + (4)) = s1; /* 0x24260: vstr s1, [r0, #4] */
    s0 = (s1 * s0); /* 0x24264: vmul.f32 s0, s1, s0 */
    s1 = *(float *)(r5 + (36)); /* 0x24268: vldr s1, [r5, #36] */
    s0 = (s0 * s1); /* 0x2426c: vmul.f32 s0, s0, s1 */
    *(float *)(r8 + (0)) = s0; /* 0x24270: vstr s0, [r8] */
    *(float *)(r8 + (4)) = s0; /* 0x24274: vstr s0, [r8, #4] */
L24278: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x24278: adds r4, r4, #0x2 */
    flags_sub(r4, r9, &n, &z, &c, &v); /* 0x2427a: cmp r4, r9 */
    if (n != v) { goto L23e88; } /* 0x2427c: blt.w 0x23e88 */
    ; /* 0x24280: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x24284: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
