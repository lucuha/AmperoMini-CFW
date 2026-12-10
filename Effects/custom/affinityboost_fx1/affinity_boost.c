/* C transcription of AffinityBoost. Stock FX1 SHA-256: e9e051428f5967330f5c6a9f3c61d77e2d99090bd98c700ae71b9af20041bbf8 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[256];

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
static const float volume_scale_and_fir[] = {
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

static void update_tone(void)
{
    uintptr_t r0 = 0, r1 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    float scratch[3];
    sp = (uintptr_t)scratch;
    ; /* 0x2479c: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x247a2: ldr r0, [pc, #0x3f8] */
    s2 = -0x1.a6e8080000000p-2f; /* 0x247a4: vldr s2, [pc, #1016] */
    s5 = 0x1.2ec68a0000000p+0f; /* 0x247a8: vldr s5, [pc, #1016] */
    s8 = -0x1.6d49fc0000000p-1f; /* 0x247ac: vldr s8, [pc, #1016] */
    s11 = -0x1.a6e80c0000000p-1f; /* 0x247b0: vldr s11, [pc, #1016] */
    s14 = 0x1.205f060000000p+0f; /* 0x247b4: vldr s14, [pc, #1016] */
    s17 = -0x1.6d4a000000000p-2f; /* 0x247b8: vldr s17, [pc, #1016] */
    s20 = 0x1.08ccac0000000p+2f; /* 0x247bc: vldr s20, [pc, #1016] */
    s22 = -0x1.3252940000000p+4f; /* 0x247c0: vldr s22, [pc, #1016] */
    s24 = 0x1.1a8bc60000000p+5f; /* 0x247c4: vldr s24, [pc, #1016] */
    s26 = -0x1.03ab700000000p+5f; /* 0x247c8: vldr s26, [pc, #1016] */
    s28 = 0x1.db63200000000p+3f; /* 0x247cc: vldr s28, [pc, #1016] */
    s30 = -0x1.5a96b40000000p+1f; /* 0x247d0: vldr s30, [pc, #1016] */
    s3 = 0x1.ffe6aa0000000p-1f; /* 0x247d4: vldr s3, [pc, #1016] */
    s6 = 0x1.6dc3820000000p+1f; /* 0x247d8: vldr s6, [pc, #1016] */
    s9 = 0x1.b7736c0000000p+0f; /* 0x247dc: vldr s9, [pc, #1016] */
    s12 = 0x1.ffb3fa0000000p+0f; /* 0x247e0: vldr s12, [pc, #1016] */
    s15 = 0x1.5bb3640000000p+1f; /* 0x247e4: vldr s15, [pc, #1016] */
    s18 = 0x1.b7a61a0000000p-1f; /* 0x247e8: vldr s18, [pc, #1016] */
    s21 = 0x1.a000440000000p+0f; /* 0x247ec: vldr s21, [pc, #1016] */
    s23 = 0x1.e9c8960000000p+2f; /* 0x247f0: vldr s23, [pc, #1016] */
    s25 = 0x1.cdb0200000000p+3f; /* 0x247f4: vldr s25, [pc, #1016] */
    s27 = 0x1.b3aa260000000p+3f; /* 0x247f8: vldr s27, [pc, #1016] */
    s29 = 0x1.9ba9fc0000000p+2f; /* 0x247fc: vldr s29, [pc, #1016] */
    s31 = 0x1.37b59e0000000p+0f; /* 0x24800: vldr s31, [pc, #1016] */
    s4 = 0x1.1e3e520000000p-3f; /* 0x24804: vldr s4, [pc, #1016] */
    s7 = 0x1.22893a0000000p-2f; /* 0x24808: vldr s7, [pc, #1016] */
    s10 = 0x1.d575320000000p-6f; /* 0x2480c: vldr s10, [pc, #1016] */
    s13 = 0x1.0a19a80000000p-2f; /* 0x24810: vldr s13, [pc, #1016] */
    s16 = 0x1.58ed020000000p-3f; /* 0x24814: vldr s16, [pc, #1016] */
    s19 = 0x1.86f8ce0000000p-6f; /* 0x24818: vldr s19, [pc, #1016] */
    s1 = *(float *)(r0 + (28)); /* 0x2481c: vldr s1, [r0, #28] */
    *(float *)(sp + (0)) = s1; /* 0x24820: vstr s1, [sp] */
    s1 = (s1 * s1); /* 0x24824: vmul.f32 s1, s1, s1 */
    s0 = *(float *)(r0 + (20)); /* 0x24828: vldr s0, [r0, #20] */
    *(float *)(sp + (4)) = s1; /* 0x2482c: vstr s1, [sp, #4] */
    s2 = (s1 * s2); /* 0x24830: vmul.f32 s2, s1, s2 */
    s5 = (s1 * s5); /* 0x24834: vmul.f32 s5, s1, s5 */
    s8 = (s1 * s8); /* 0x24838: vmul.f32 s8, s1, s8 */
    s11 = (s1 * s11); /* 0x2483c: vmul.f32 s11, s1, s11 */
    s14 = (s1 * s14); /* 0x24840: vmul.f32 s14, s1, s14 */
    s17 = (s1 * s17); /* 0x24844: vmul.f32 s17, s1, s17 */
    s20 = (s1 * s20); /* 0x24848: vmul.f32 s20, s1, s20 */
    s22 = (s1 * s22); /* 0x2484c: vmul.f32 s22, s1, s22 */
    s24 = (s1 * s24); /* 0x24850: vmul.f32 s24, s1, s24 */
    s26 = (s1 * s26); /* 0x24854: vmul.f32 s26, s1, s26 */
    s28 = (s1 * s28); /* 0x24858: vmul.f32 s28, s1, s28 */
    s30 = (s1 * s30); /* 0x2485c: vmul.f32 s30, s1, s30 */
    s3 = (s1 * s3); /* 0x24860: vmul.f32 s3, s1, s3 */
    s6 = (s1 * s6); /* 0x24864: vmul.f32 s6, s1, s6 */
    s9 = (s1 * s9); /* 0x24868: vmul.f32 s9, s1, s9 */
    s12 = (s1 * s12); /* 0x2486c: vmul.f32 s12, s1, s12 */
    s15 = (s1 * s15); /* 0x24870: vmul.f32 s15, s1, s15 */
    s18 = (s1 * s18); /* 0x24874: vmul.f32 s18, s1, s18 */
    s21 = (s1 * s21); /* 0x24878: vmul.f32 s21, s1, s21 */
    s23 = (s1 * s23); /* 0x2487c: vmul.f32 s23, s1, s23 */
    s25 = (s1 * s25); /* 0x24880: vmul.f32 s25, s1, s25 */
    s27 = (s1 * s27); /* 0x24884: vmul.f32 s27, s1, s27 */
    s29 = (s1 * s29); /* 0x24888: vmul.f32 s29, s1, s29 */
    s31 = (s1 * s31); /* 0x2488c: vmul.f32 s31, s1, s31 */
    s1 = (s0 * s0); /* 0x24890: vmul.f32 s1, s0, s0 */
    *(float *)(sp + (8)) = s1; /* 0x24894: vstr s1, [sp, #8] */
    s2 = (s2 * s1); /* 0x24898: vmul.f32 s2, s2, s1 */
    s2 = s2 + (s3 * s0); /* 0x2489c: vmla.f32 s2, s3, s0 */
    s3 = *(float *)(sp + (4)); /* 0x248a0: vldr s3, [sp, #4] */
    s1 = s2; /* 0x248a4: vmov.f32 s1, s2 */
    s2 = *(float *)(sp + (8)); /* 0x248a8: vldr s2, [sp, #8] */
    s1 = s1 + (s3 * s4); /* 0x248ac: vmla.f32 s1, s3, s4 */
    s2 = (s5 * s2); /* 0x248b0: vmul.f32 s2, s5, s2 */
    s2 = s2 - (s6 * s0); /* 0x248b4: vmls.f32 s2, s6, s0 */
    s2 = s2 - (s3 * s7); /* 0x248b8: vmls.f32 s2, s3, s7 */
    s3 = *(float *)(sp + (8)); /* 0x248bc: vldr s3, [sp, #8] */
    s3 = (s8 * s3); /* 0x248c0: vmul.f32 s3, s8, s3 */
    s4 = *(float *)(sp + (8)); /* 0x248c4: vldr s4, [sp, #8] */
    s5 = *(float *)(sp + (8)); /* 0x248c8: vldr s5, [sp, #8] */
    s6 = *(float *)(sp + (8)); /* 0x248cc: vldr s6, [sp, #8] */
    s3 = s3 + (s9 * s0); /* 0x248d0: vmla.f32 s3, s9, s0 */
    s4 = (s11 * s4); /* 0x248d4: vmul.f32 s4, s11, s4 */
    s5 = (s14 * s5); /* 0x248d8: vmul.f32 s5, s14, s5 */
    s6 = (s17 * s6); /* 0x248dc: vmul.f32 s6, s17, s6 */
    s7 = *(float *)(sp + (8)); /* 0x248e0: vldr s7, [sp, #8] */
    s8 = *(float *)(sp + (8)); /* 0x248e4: vldr s8, [sp, #8] */
    s9 = *(float *)(sp + (8)); /* 0x248e8: vldr s9, [sp, #8] */
    s11 = *(float *)(sp + (8)); /* 0x248ec: vldr s11, [sp, #8] */
    s14 = *(float *)(sp + (8)); /* 0x248f0: vldr s14, [sp, #8] */
    s17 = *(float *)(sp + (8)); /* 0x248f4: vldr s17, [sp, #8] */
    s7 = (s20 * s7); /* 0x248f8: vmul.f32 s7, s20, s7 */
    s8 = (s22 * s8); /* 0x248fc: vmul.f32 s8, s22, s8 */
    s9 = (s24 * s9); /* 0x24900: vmul.f32 s9, s24, s9 */
    s11 = (s26 * s11); /* 0x24904: vmul.f32 s11, s26, s11 */
    s14 = (s28 * s14); /* 0x24908: vmul.f32 s14, s28, s14 */
    s17 = (s30 * s17); /* 0x2490c: vmul.f32 s17, s30, s17 */
    s20 = 0x1.cf63c80000000p+2f; /* 0x24910: vldr s20, [pc, #772] */
    s4 = s4 + (s12 * s0); /* 0x24914: vmla.f32 s4, s12, s0 */
    s5 = s5 - (s15 * s0); /* 0x24918: vmls.f32 s5, s15, s0 */
    s6 = s6 + (s18 * s0); /* 0x2491c: vmla.f32 s6, s18, s0 */
    s7 = s7 + (s21 * s0); /* 0x24920: vmla.f32 s7, s21, s0 */
    s8 = s8 - (s23 * s0); /* 0x24924: vmls.f32 s8, s23, s0 */
    s9 = s9 + (s25 * s0); /* 0x24928: vmla.f32 s9, s25, s0 */
    s11 = s11 - (s27 * s0); /* 0x2492c: vmls.f32 s11, s27, s0 */
    s14 = s14 + (s29 * s0); /* 0x24930: vmla.f32 s14, s29, s0 */
    s17 = s17 - (s31 * s0); /* 0x24934: vmls.f32 s17, s31, s0 */
    s22 = 0x1.02b5f20000000p+5f; /* 0x24938: vldr s22, [pc, #736] */
    s23 = 0x1.cd3de40000000p+5f; /* 0x2493c: vldr s23, [pc, #736] */
    s24 = 0x1.9a4c740000000p+5f; /* 0x24940: vldr s24, [pc, #736] */
    s25 = 0x1.6c36300000000p+4f; /* 0x24944: vldr s25, [pc, #736] */
    s26 = 0x1.0218760000000p+2f; /* 0x24948: vldr s26, [pc, #736] */
    s12 = 0x1.a71aba0000000p-2f; /* 0x2494c: vldr s12, [pc, #736] */
    s15 = 0x1.2eb9d40000000p+0f; /* 0x24950: vldr s15, [pc, #736] */
    s18 = 0x1.6d17500000000p-1f; /* 0x24954: vldr s18, [pc, #736] */
    s21 = 0x1.a6b55c0000000p-1f; /* 0x24958: vldr s21, [pc, #736] */
    s27 = *(float *)(sp + (4)); /* 0x2495c: vldr s27, [sp, #4] */
    s3 = s3 + (s27 * s10); /* 0x24960: vmla.f32 s3, s27, s10 */
    s10 = 0x1.2052500000000p+0f; /* 0x24964: vldr s10, [pc, #728] */
    s4 = s4 + (s27 * s13); /* 0x24968: vmla.f32 s4, s27, s13 */
    s5 = s5 - (s27 * s16); /* 0x2496c: vmls.f32 s5, s27, s16 */
    s6 = s6 + (s27 * s19); /* 0x24970: vmla.f32 s6, s27, s19 */
    s7 = s7 - (s27 * s20); /* 0x24974: vmls.f32 s7, s27, s20 */
    s8 = s8 + (s27 * s22); /* 0x24978: vmla.f32 s8, s27, s22 */
    s9 = s9 - (s27 * s23); /* 0x2497c: vmls.f32 s9, s27, s23 */
    s11 = s11 + (s27 * s24); /* 0x24980: vmla.f32 s11, s27, s24 */
    s14 = s14 - (s27 * s25); /* 0x24984: vmls.f32 s14, s27, s25 */
    s17 = s17 + (s27 * s26); /* 0x24988: vmla.f32 s17, s27, s26 */
    s13 = 0x1.6d7cac0000000p-2f; /* 0x2498c: vldr s13, [pc, #692] */
    s16 = 0x1.08ad8e0000000p+2f; /* 0x24990: vldr s16, [pc, #692] */
    s19 = 0x1.324c640000000p+4f; /* 0x24994: vldr s19, [pc, #692] */
    s20 = 0x1.1a938a0000000p+5f; /* 0x24998: vldr s20, [pc, #692] */
    s22 = 0x1.03b1a00000000p+5f; /* 0x2499c: vldr s22, [pc, #692] */
    s23 = 0x1.db53a40000000p+3f; /* 0x249a0: vldr s23, [pc, #692] */
    s24 = 0x1.5a65280000000p+1f; /* 0x249a4: vldr s24, [pc, #692] */
    s25 = *(float *)(sp + (0)); /* 0x249a8: vldr s25, [sp] */
    s12 = (s25 * s12); /* 0x249ac: vmul.f32 s12, s25, s12 */
    s15 = (s25 * s15); /* 0x249b0: vmul.f32 s15, s25, s15 */
    s18 = (s25 * s18); /* 0x249b4: vmul.f32 s18, s25, s18 */
    s21 = (s25 * s21); /* 0x249b8: vmul.f32 s21, s25, s21 */
    s28 = (s25 * s10); /* 0x249bc: vmul.f32 s28, s25, s10 */
    s25 = 0x1.6dbd300000000p+1f; /* 0x249c0: vldr s25, [pc, #668] */
    s26 = 0x1.b75a100000000p+0f; /* 0x249c4: vldr s26, [pc, #668] */
    s27 = 0x1.ff9a9e0000000p+0f; /* 0x249c8: vldr s27, [pc, #668] */
    s29 = *(float *)(sp + (8)); /* 0x249cc: vldr s29, [sp, #8] */
    s10 = s1; /* 0x249d0: vmov.f32 s10, s1 */
    s1 = *(float *)(sp + (0)); /* 0x249d4: vldr s1, [sp] */
    s10 = s10 + (s12 * s29); /* 0x249d8: vmla.f32 s10, s12, s29 */
    s12 = (s1 * s13); /* 0x249dc: vmul.f32 s12, s1, s13 */
    s13 = (s1 * s16); /* 0x249e0: vmul.f32 s13, s1, s16 */
    s16 = (s1 * s19); /* 0x249e4: vmul.f32 s16, s1, s19 */
    s19 = (s1 * s20); /* 0x249e8: vmul.f32 s19, s1, s20 */
    s20 = (s1 * s22); /* 0x249ec: vmul.f32 s20, s1, s22 */
    s2 = s2 - (s15 * s29); /* 0x249f0: vmls.f32 s2, s15, s29 */
    s3 = s3 + (s18 * s29); /* 0x249f4: vmla.f32 s3, s18, s29 */
    s22 = (s1 * s23); /* 0x249f8: vmul.f32 s22, s1, s23 */
    s23 = (s1 * s24); /* 0x249fc: vmul.f32 s23, s1, s24 */
    s15 = 0x1.5bad080000000p+1f; /* 0x24a00: vldr s15, [pc, #616] */
    s18 = 0x1.b7bf700000000p-1f; /* 0x24a04: vldr s18, [pc, #616] */
    s24 = 0x1.a07d2c0000000p+0f; /* 0x24a08: vldr s24, [pc, #616] */
    s4 = s4 + (s21 * s29); /* 0x24a0c: vmla.f32 s4, s21, s29 */
    s5 = s5 - (s28 * s29); /* 0x24a10: vmls.f32 s5, s28, s29 */
    s21 = 0x1.e9e13c0000000p+2f; /* 0x24a14: vldr s21, [pc, #608] */
    s28 = 0x1.cd90d60000000p+3f; /* 0x24a18: vldr s28, [pc, #608] */
    s6 = s6 + (s12 * s29); /* 0x24a1c: vmla.f32 s6, s12, s29 */
    s7 = s7 - (s13 * s29); /* 0x24a20: vmls.f32 s7, s13, s29 */
    s8 = s8 + (s16 * s29); /* 0x24a24: vmla.f32 s8, s16, s29 */
    s9 = s9 - (s19 * s29); /* 0x24a28: vmls.f32 s9, s19, s29 */
    s11 = s11 + (s20 * s29); /* 0x24a2c: vmla.f32 s11, s20, s29 */
    s14 = s14 - (s22 * s29); /* 0x24a30: vmls.f32 s14, s22, s29 */
    s17 = s17 + (s23 * s29); /* 0x24a34: vmla.f32 s17, s23, s29 */
    s12 = 0x1.b3917e0000000p+3f; /* 0x24a38: vldr s12, [pc, #580] */
    s13 = 0x1.9bc9360000000p+2f; /* 0x24a3c: vldr s13, [pc, #580] */
    s16 = 0x1.38182e0000000p+0f; /* 0x24a40: vldr s16, [pc, #580] */
    s1 = *(float *)(sp + (0)); /* 0x24a44: vldr s1, [sp] */
    s19 = (s1 * s25); /* 0x24a48: vmul.f32 s19, s1, s25 */
    s20 = (s1 * s26); /* 0x24a4c: vmul.f32 s20, s1, s26 */
    s22 = (s1 * s27); /* 0x24a50: vmul.f32 s22, s1, s27 */
    s15 = (s1 * s15); /* 0x24a54: vmul.f32 s15, s1, s15 */
    s18 = (s1 * s18); /* 0x24a58: vmul.f32 s18, s1, s18 */
    s23 = (s1 * s24); /* 0x24a5c: vmul.f32 s23, s1, s24 */
    s21 = (s1 * s21); /* 0x24a60: vmul.f32 s21, s1, s21 */
    s28 = (s1 * s28); /* 0x24a64: vmul.f32 s28, s1, s28 */
    s24 = 0x1.1e59b00000000p-3f; /* 0x24a68: vldr s24, [pc, #544] */
    s25 = 0x1.22743a0000000p-2f; /* 0x24a6c: vldr s25, [pc, #544] */
    s26 = 0x1.d4b1480000000p-6f; /* 0x24a70: vldr s26, [pc, #544] */
    s27 = 0x1.09ffbc0000000p-2f; /* 0x24a74: vldr s27, [pc, #544] */
    s2 = s2 + (s19 * s0); /* 0x24a78: vmla.f32 s2, s19, s0 */
    s3 = s3 - (s20 * s0); /* 0x24a7c: vmls.f32 s3, s20, s0 */
    s10 = s10 - (s1 * s0); /* 0x24a80: vmls.f32 s10, s1, s0 */
    s12 = (s1 * s12); /* 0x24a84: vmul.f32 s12, s1, s12 */
    s13 = (s1 * s13); /* 0x24a88: vmul.f32 s13, s1, s13 */
    s16 = (s1 * s16); /* 0x24a8c: vmul.f32 s16, s1, s16 */
    s19 = 0x1.58ec100000000p-3f; /* 0x24a90: vldr s19, [pc, #520] */
    s20 = 0x1.87661c0000000p-6f; /* 0x24a94: vldr s20, [pc, #520] */
    s4 = s4 - (s22 * s0); /* 0x24a98: vmls.f32 s4, s22, s0 */
    s5 = s5 + (s15 * s0); /* 0x24a9c: vmla.f32 s5, s15, s0 */
    s15 = 0x1.cf5b740000000p+2f; /* 0x24aa0: vldr s15, [pc, #512] */
    s22 = 0x1.02b5a80000000p+5f; /* 0x24aa4: vldr s22, [pc, #512] */
    s6 = s6 - (s18 * s0); /* 0x24aa8: vmls.f32 s6, s18, s0 */
    s7 = s7 - (s23 * s0); /* 0x24aac: vmls.f32 s7, s23, s0 */
    s8 = s8 + (s21 * s0); /* 0x24ab0: vmla.f32 s8, s21, s0 */
    s9 = s9 - (s28 * s0); /* 0x24ab4: vmls.f32 s9, s28, s0 */
    s18 = 0x1.cd3fd00000000p+5f; /* 0x24ab8: vldr s18, [pc, #496] */
    s21 = 0x1.9a4d2c0000000p+5f; /* 0x24abc: vldr s21, [pc, #496] */
    s23 = 0x1.6c34640000000p+4f; /* 0x24ac0: vldr s23, [pc, #496] */
    s28 = 0x1.02150e0000000p+2f; /* 0x24ac4: vldr s28, [pc, #496] */
    s11 = s11 + (s12 * s0); /* 0x24ac8: vmla.f32 s11, s12, s0 */
    s14 = s14 - (s13 * s0); /* 0x24acc: vmls.f32 s14, s13, s0 */
    s17 = s17 + (s16 * s0); /* 0x24ad0: vmla.f32 s17, s16, s0 */
    s13 = 0x1.5d020e0000000p-9f; /* 0x24ad4: vldr s13, [pc, #484] */
    s12 = 0x1.583e8e0000000p-9f; /* 0x24ad8: vldr s12, [pc, #484] */
    s16 = 0x1.5d020a0000000p-8f; /* 0x24adc: vldr s16, [pc, #484] */
    s10 = s10 - (s1 * s24); /* 0x24ae0: vmls.f32 s10, s1, s24 */
    s2 = s2 + (s1 * s25); /* 0x24ae4: vmla.f32 s2, s1, s25 */
    s3 = s3 - (s1 * s26); /* 0x24ae8: vmls.f32 s3, s1, s26 */
    s24 = 0x1.583e8e0000000p-8f; /* 0x24aec: vldr s24, [pc, #472] */
    s4 = s4 - (s1 * s27); /* 0x24af0: vmls.f32 s4, s1, s27 */
    s5 = s5 + (s1 * s19); /* 0x24af4: vmla.f32 s5, s1, s19 */
    s19 = 0x1.d4cade0000000p-6f; /* 0x24af8: vldr s19, [pc, #464] */
    s25 = 0x1.3282f80000000p-4f; /* 0x24afc: vldr s25, [pc, #464] */
    s6 = s6 - (s1 * s20); /* 0x24b00: vmls.f32 s6, s1, s20 */
    s7 = s7 + (s1 * s15); /* 0x24b04: vmla.f32 s7, s1, s15 */
    s8 = s8 - (s1 * s22); /* 0x24b08: vmls.f32 s8, s1, s22 */
    s9 = s9 + (s1 * s18); /* 0x24b0c: vmla.f32 s9, s1, s18 */
    s15 = 0x1.2784ae0000000p-5f; /* 0x24b10: vldr s15, [pc, #448] */
    s18 = 0x1.cdbc560000000p-5f; /* 0x24b14: vldr s18, [pc, #448] */
    s20 = 0x1.08f50e0000000p-4f; /* 0x24b18: vldr s20, [pc, #448] */
    s22 = 0x1.2e93300000000p-6f; /* 0x24b1c: vldr s22, [pc, #448] */
    s11 = s11 - (s1 * s21); /* 0x24b20: vmls.f32 s11, s1, s21 */
    s14 = s14 + (s1 * s23); /* 0x24b24: vmla.f32 s14, s1, s23 */
    s17 = s17 - (s1 * s28); /* 0x24b28: vmls.f32 s17, s1, s28 */
    s21 = 0x1.aece280000000p-8f; /* 0x24b2c: vldr s21, [pc, #436] */
    s23 = 0x1.95f3460000000p-8f; /* 0x24b30: vldr s23, [pc, #436] */
    s26 = 0x1.aece1e0000000p-7f; /* 0x24b34: vldr s26, [pc, #436] */
    s27 = 0x1.95f3460000000p-7f; /* 0x24b38: vldr s27, [pc, #436] */
    s10 = s10 + (s29 * s13); /* 0x24b3c: vmla.f32 s10, s29, s13 */
    s2 = s2 - (s29 * s12); /* 0x24b40: vmls.f32 s2, s29, s12 */
    s3 = s3 - (s29 * s16); /* 0x24b44: vmls.f32 s3, s29, s16 */
    s16 = 0x1.40ba440000000p-7f; /* 0x24b48: vldr s16, [pc, #424] */
    s4 = s4 + (s29 * s24); /* 0x24b4c: vmla.f32 s4, s29, s24 */
    s5 = s5 + (s29 * s13); /* 0x24b50: vmla.f32 s5, s29, s13 */
    s13 = 0x1.de5a8a0000000p-6f; /* 0x24b54: vldr s13, [pc, #416] */
    s24 = 0x1.381f200000000p-6f; /* 0x24b58: vldr s24, [pc, #416] */
    s6 = s6 - (s29 * s12); /* 0x24b5c: vmls.f32 s6, s29, s12 */
    s7 = s7 - (s29 * s19); /* 0x24b60: vmls.f32 s7, s29, s19 */
    s8 = s8 + (s29 * s25); /* 0x24b64: vmla.f32 s8, s29, s25 */
    s9 = s9 - (s29 * s15); /* 0x24b68: vmls.f32 s9, s29, s15 */
    s15 = 0x1.43dba20000000p-6f; /* 0x24b6c: vldr s15, [pc, #400] */
    s19 = 0x1.d87c420000000p-6f; /* 0x24b70: vldr s19, [pc, #400] */
    s25 = 0x1.34fdc60000000p-7f; /* 0x24b74: vldr s25, [pc, #400] */
    s12 = 0x1.dbacd80000000p-11f; /* 0x24b78: vldr s12, [pc, #400] */
    s11 = s11 - (s29 * s18); /* 0x24b7c: vmls.f32 s11, s29, s18 */
    s14 = s14 + (s29 * s20); /* 0x24b80: vmla.f32 s14, s29, s20 */
    s17 = s17 - (s29 * s22); /* 0x24b84: vmls.f32 s17, s29, s22 */
    s1 = 0x1.f360e20000000p-14f; /* 0x24b88: vldr s1, [pc, #388] */
    s18 = 0x1.cb20580000000p-10f; /* 0x24b8c: vldr s18, [pc, #388] */
    s20 = 0x1.3c3d360000000p-12f; /* 0x24b90: vldr s20, [pc, #388] */
    s22 = 0x1.baeeb40000000p-11f; /* 0x24b94: vldr s22, [pc, #388] */
    goto L24d20; /* 0x24b98: b 0x24d20 */
L24d20: s10 = s10 - (s0 * s21); /* 0x24d20: vmls.f32 s10, s0, s21 */
    s2 = s2 + (s0 * s23); /* 0x24d24: vmla.f32 s2, s0, s23 */
    s4 = s4 - (s0 * s27); /* 0x24d28: vmls.f32 s4, s0, s27 */
    s5 = s5 - (s0 * s21); /* 0x24d2c: vmls.f32 s5, s0, s21 */
    s3 = s3 + (s0 * s26); /* 0x24d30: vmla.f32 s3, s0, s26 */
    s9 = s9 - (s0 * s24); /* 0x24d34: vmls.f32 s9, s0, s24 */
    s6 = s6 + (s0 * s23); /* 0x24d38: vmla.f32 s6, s0, s23 */
    s7 = s7 - (s0 * s16); /* 0x24d3c: vmls.f32 s7, s0, s16 */
    s8 = s8 + (s0 * s13); /* 0x24d40: vmla.f32 s8, s0, s13 */
    s11 = s11 - (s0 * s15); /* 0x24d44: vmls.f32 s11, s0, s15 */
    s14 = s14 + (s0 * s19); /* 0x24d48: vmla.f32 s14, s0, s19 */
    s17 = s17 - (s0 * s25); /* 0x24d4c: vmls.f32 s17, s0, s25 */
    r0 = (uintptr_t)((uint8_t *)state + 172); /* 0x24d50: ldr r0, [pc, #0xa4] */
    s0 = (s10 - s12); /* 0x24d52: vsub.f32 s0, s10, s12 */
    s1 = (s2 + s1); /* 0x24d56: vadd.f32 s1, s2, s1 */
    s3 = (s3 + s18); /* 0x24d5a: vadd.f32 s3, s3, s18 */
    *(float *)(r0 + (0)) = s0; /* 0x24d5e: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x24d62: vstr s1, [r0, #4] */
    s2 = (s4 - s20); /* 0x24d66: vsub.f32 s2, s4, s20 */
    s26 = 0x1.7d5eac0000000p-13f; /* 0x24d6a: vldr s26, [pc, #112] */
    *(float *)(r0 + (8)) = s3; /* 0x24d6e: vstr s3, [r0, #8] */
    s28 = 0x1.8db4ae0000000p-5f; /* 0x24d72: vldr s28, [pc, #108] */
    s4 = (s5 - s22); /* 0x24d76: vsub.f32 s4, s5, s22 */
    s29 = 0x1.f32f880000000p-4f; /* 0x24d7a: vldr s29, [pc, #104] */
    *(float *)(r0 + (12)) = s2; /* 0x24d7e: vstr s2, [r0, #12] */
    s21 = 0x1.b762980000000p-5f; /* 0x24d82: vldr s21, [pc, #100] */
    s0 = (s6 + s26); /* 0x24d86: vadd.f32 s0, s6, s26 */
    s27 = 0x1.7e303a0000000p-4f; /* 0x24d8a: vldr s27, [pc, #96] */
    s1 = (s7 + s28); /* 0x24d8e: vadd.f32 s1, s7, s28 */
    *(float *)(r0 + (16)) = s4; /* 0x24d92: vstr s4, [r0, #16] */
    s13 = 0x1.a283320000000p-4f; /* 0x24d96: vldr s13, [pc, #88] */
    s3 = (s8 - s29); /* 0x24d9a: vsub.f32 s3, s8, s29 */
    r1 = r0 + (0x18); /* 0x24d9e: add.w r1, r0, #0x18 */
    s16 = 0x1.d41ebc0000000p-6f; /* 0x24da2: vldr s16, [pc, #80] */
    s5 = (s9 + s21); /* 0x24da6: vadd.f32 s5, s9, s21 */
    *(float *)(r0 + (20)) = s0; /* 0x24daa: vstr s0, [r0, #20] */
    s2 = (s11 + s27); /* 0x24dae: vadd.f32 s2, s11, s27 */
    *(float *)(r1 + (0)) = s1; /* 0x24db2: vstr s1, [r1] */
    s4 = (s14 - s13); /* 0x24db6: vsub.f32 s4, s14, s13 */
    *(float *)(r1 + (4)) = s3; /* 0x24dba: vstr s3, [r1, #4] */
    s6 = (s17 + s16); /* 0x24dbe: vadd.f32 s6, s17, s16 */
    *(float *)(r1 + (8)) = s5; /* 0x24dc2: vstr s5, [r1, #8] */
    *(float *)(r1 + (12)) = s2; /* 0x24dc6: vstr s2, [r1, #12] */
    *(float *)(r1 + (16)) = s4; /* 0x24dca: vstr s4, [r1, #16] */
    *(float *)(r1 + (20)) = s6; /* 0x24dce: vstr s6, [r1, #20] */
    ; /* 0x24dd4: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x24dd8: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23cd8: push.w {r4, r5, r6, r7, r8, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23cdc: ldr r2, [pc, #0x2bc] */
    ; /* 0x23cde: vpush {d8, d9, d10} */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x23ce2: ldrh r1, [r0] */
    r1 = r2 + (((uint32_t)r1 << 2)); /* 0x23ce4: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x23ce8: ldr r2, [pc, #0x2b4] */
    s16 = *(float *)(r1 + (0)); /* 0x23cea: vldr s16, [r1] */
    r1 = (uintptr_t)((const uint8_t *)volume_scale_and_fir + 0); /* 0x23cee: ldr r1, [pc, #0x2b4] */
    *(float *)(r2 + (12)) = s16; /* 0x23cf0: vstr s16, [r2, #12] */
    r3 = *(uint16_t *)(r0 + (0x2)); /* 0x23cf4: ldrh r3, [r0, #0x2] */
    s1 = *(float *)(r1 + (0)); /* 0x23cf6: vldr s1, [r1] */
    s0 = from_bits(r3); /* 0x23cfa: vmov s0, r3 */
    s2 = s1; /* 0x23cfe: vmov.f32 s2, s1 */
    s0 = (float)to_bits(s0); /* 0x23d02: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23d06: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (36)) = s0; /* 0x23d0a: vstr s0, [r2, #36] */
    r3 = *(uint16_t *)(r0 + (0x4)); /* 0x23d0e: ldrh r3, [r0, #0x4] */
    s0 = from_bits(r3); /* 0x23d10: vmov s0, r3 */
    s3 = (float)to_bits(s0); /* 0x23d14: vcvt.f32.u32 s3, s0 */
    s1 = 0x1.3333340000000p-1f; /* 0x23d18: vldr s1, [pc, #652] */
    s0 = 0x1.99999a0000000p-3f; /* 0x23d1c: vldr s0, [pc, #652] */
    s2 = (s3 * s2); /* 0x23d20: vmul.f32 s2, s3, s2 */
    s0 = s0 + (s2 * s1); /* 0x23d24: vmla.f32 s0, s2, s1 */
    *(float *)(r2 + (28)) = s0; /* 0x23d28: vstr s0, [r2, #28] */
    r0 = *(uint16_t *)(r0 + (0x6)); /* 0x23d2c: ldrh r0, [r0, #0x6] */
    s3 = *(float *)(r1 + (0)); /* 0x23d2e: vldr s3, [r1] */
    s1 = from_bits(r0); /* 0x23d32: vmov s1, r0 */
    s2 = 0x1.3333340000000p-1f; /* 0x23d36: vldr s2, [pc, #624] */
    s0 = 0x1.99999a0000000p-3f; /* 0x23d3a: vldr s0, [pc, #624] */
    s17 = 0x0.0p+0f; /* 0x23d3e: vldr s17, [pc, #624] */
    s1 = (float)to_bits(s1); /* 0x23d42: vcvt.f32.u32 s1, s1 */
    r0 = (uintptr_t)((uint8_t *)state + 88); /* 0x23d46: ldr r0, [pc, #0x26c] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23d48: movs r1, #0x0 */
    s1 = (s1 * s3); /* 0x23d4a: vmul.f32 s1, s1, s3 */
    s0 = s0 + (s1 * s2); /* 0x23d4e: vmla.f32 s0, s1, s2 */
    *(float *)(r2 + (20)) = s0; /* 0x23d52: vstr s0, [r2, #20] */
    *(float *)(r2 + (0)) = s17; /* 0x23d56: vstr s17, [r2] */
    *(float *)(r2 + (4)) = s17; /* 0x23d5a: vstr s17, [r2, #4] */
    *(AliasWord *)(r0 + (0xc)) = r1; /* 0x23d5e: str r1, [r0, #0xc] */
    *(AliasWord *)(r0 + (0x10)) = r1; /* 0x23d60: str r1, [r0, #0x10] */
    *(AliasWord *)(r0 + (0x14)) = r1; /* 0x23d62: str r1, [r0, #0x14] */
    *(AliasWord *)(r0 + (0x18)) = r1; /* 0x23d64: str r1, [r0, #0x18] */
    *(AliasWord *)(r0 + (0x1c)) = r1; /* 0x23d66: str r1, [r0, #0x1c] */
    *(AliasWord *)(r0 + (0x20)) = r1; /* 0x23d68: str r1, [r0, #0x20] */
    *(AliasWord *)(r0 + (0x3c)) = r1; /* 0x23d6a: str r1, [r0, #0x3c] */
    *(AliasWord *)(r0 + (0x40)) = r1; /* 0x23d6c: str r1, [r0, #0x40] */
    *(AliasWord *)(r0 + (0x44)) = r1; /* 0x23d6e: str r1, [r0, #0x44] */
    *(AliasWord *)(r0 + (0x48)) = r1; /* 0x23d70: str r1, [r0, #0x48] */
    *(AliasWord *)(r0 + (0x4c)) = r1; /* 0x23d72: str r1, [r0, #0x4c] */
    *(AliasWord *)(r0 + (0x50)) = r1; /* 0x23d74: str r1, [r0, #0x50] */
    *(AliasWord *)(r0 + (0x84)) = r1; /* 0x23d76: str.w r1, [r0, #0x84] */
    *(AliasWord *)(r0 + (0x88)) = r1; /* 0x23d7a: str.w r1, [r0, #0x88] */
    *(AliasWord *)(r0 + (0x8c)) = r1; /* 0x23d7e: str.w r1, [r0, #0x8c] */
    *(AliasWord *)(r0 + (0x90)) = r1; /* 0x23d82: str.w r1, [r0, #0x90] */
    *(AliasWord *)(r0 + (0x94)) = r1; /* 0x23d86: str.w r1, [r0, #0x94] */
    *(AliasWord *)(r0 + (0x98)) = r1; /* 0x23d8a: str.w r1, [r0, #0x98] */
    *(AliasWord *)(r0 + (0x9c)) = r1; /* 0x23d8e: str.w r1, [r0, #0x9c] */
    *(AliasWord *)(r0 + (0xa0)) = r1; /* 0x23d92: str.w r1, [r0, #0xa0] */
    *(AliasWord *)(r0 + (0xa4)) = r1; /* 0x23d96: str.w r1, [r0, #0xa4] */
    *(AliasWord *)(r0 + (0xa8)) = r1; /* 0x23d9a: str.w r1, [r0, #0xa8] */
    *(AliasWord *)(r0 + (0xac)) = r1; /* 0x23d9e: str.w r1, [r0, #0xac] */
    *(AliasWord *)(r0 + (0xb0)) = r1; /* 0x23da2: str.w r1, [r0, #0xb0] */
    *(AliasWord *)(r0 + (0xc0)) = r1; /* 0x23da6: str.w r1, [r0, #0xc0] */
    *(AliasWord *)(r0 + (0xc4)) = r1; /* 0x23daa: str.w r1, [r0, #0xc4] */
    *(AliasWord *)(r0 + (0xc8)) = r1; /* 0x23dae: str.w r1, [r0, #0xc8] */
    *(AliasWord *)(r0 + (0xcc)) = r1; /* 0x23db2: str.w r1, [r0, #0xcc] */
    *(AliasWord *)(r0 + (0xd0)) = r1; /* 0x23db6: str.w r1, [r0, #0xd0] */
    *(AliasWord *)(r0 + (0xd4)) = r1; /* 0x23dba: str.w r1, [r0, #0xd4] */
    *(AliasWord *)(r0 + (0xe4)) = r1; /* 0x23dbe: str.w r1, [r0, #0xe4] */
    *(AliasWord *)(r0 + (0xe8)) = r1; /* 0x23dc2: str.w r1, [r0, #0xe8] */
    *(AliasWord *)(r0 + (0xec)) = r1; /* 0x23dc6: str.w r1, [r0, #0xec] */
    *(AliasWord *)(r0 + (0xf0)) = r1; /* 0x23dca: str.w r1, [r0, #0xf0] */
    *(AliasWord *)(r0 + (0xf4)) = r1; /* 0x23dce: str.w r1, [r0, #0xf4] */
    *(AliasWord *)(r0 + (0xf8)) = r1; /* 0x23dd2: str.w r1, [r0, #0xf8] */
    *(AliasWord *)(r0 + (0x108)) = r1; /* 0x23dd6: str.w r1, [r0, #0x108] */
    *(AliasWord *)(r0 + (0x10c)) = r1; /* 0x23dda: str.w r1, [r0, #0x10c] */
    *(AliasWord *)(r0 + (0x110)) = r1; /* 0x23dde: str.w r1, [r0, #0x110] */
    *(AliasWord *)(r0 + (0x114)) = r1; /* 0x23de2: str.w r1, [r0, #0x114] */
    *(AliasWord *)(r0 + (0x118)) = r1; /* 0x23de6: str.w r1, [r0, #0x118] */
    *(AliasWord *)(r0 + (0x11c)) = r1; /* 0x23dea: str.w r1, [r0, #0x11c] */
    *(AliasWord *)(r0 + (0x12c)) = r1; /* 0x23dee: str.w r1, [r0, #0x12c] */
    *(AliasWord *)(r0 + (0x130)) = r1; /* 0x23df2: str.w r1, [r0, #0x130] */
    *(AliasWord *)(r0 + (0x134)) = r1; /* 0x23df6: str.w r1, [r0, #0x134] */
    *(AliasWord *)(r0 + (0x138)) = r1; /* 0x23dfa: str.w r1, [r0, #0x138] */
    *(AliasWord *)(r0 + (0x13c)) = r1; /* 0x23dfe: str.w r1, [r0, #0x13c] */
    *(AliasWord *)(r0 + (0x140)) = r1; /* 0x23e02: str.w r1, [r0, #0x140] */
    *(AliasWord *)(r0 + (0x150)) = r1; /* 0x23e06: str.w r1, [r0, #0x150] */
    *(AliasWord *)(r0 + (0x154)) = r1; /* 0x23e0a: str.w r1, [r0, #0x154] */
    *(AliasWord *)(r0 + (0x158)) = r1; /* 0x23e0e: str.w r1, [r0, #0x158] */
    *(AliasWord *)(r0 + (0x15c)) = r1; /* 0x23e12: str.w r1, [r0, #0x15c] */
    *(AliasWord *)(r0 + (0x160)) = r1; /* 0x23e16: str.w r1, [r0, #0x160] */
    *(AliasWord *)(r0 + (0x164)) = r1; /* 0x23e1a: str.w r1, [r0, #0x164] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23e1e: movs r1, #0xa0 */
    r0 = r0 + (0x168); /* 0x23e20: add.w r0, r0, #0x168 */
    memset((void*)r0, 0, r1); /* 0x23e24: bl 0x2392c */
    s0 = 0x1.eb26460000000p-1f; /* 0x23e28: vldr s0, [pc, #396] */
    s1 = -0x1.c93b100000000p+0f; /* 0x23e2c: vldr s1, [pc, #396] */
    s2 = 0x1.a753400000000p-1f; /* 0x23e30: vldr s2, [pc, #396] */
    s3 = -0x1.dbfac60000000p+0f; /* 0x23e34: vldr s3, [pc, #396] */
    s4 = 0x1.b8288a0000000p-1f; /* 0x23e38: vldr s4, [pc, #396] */
    r0 = (uintptr_t)((uint8_t *)state + 88); /* 0x23e3c: ldr r0, [pc, #0x174] */
    *(float *)(r0 + (0)) = s0; /* 0x23e3e: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23e42: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x23e46: vstr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 40); /* 0x23e4a: ldr r0, [pc, #0x180] */
    *(float *)(r0 + (0)) = s3; /* 0x23e4c: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x23e50: vstr s4, [r0, #4] */
    s8 = 0x1.7da49e0000000p+4f; /* 0x23e54: vldr s8, [pc, #376] */
    s0 = 0x1.1efed60000000p+1f; /* 0x23e58: vldr s0, [pc, #376] */
    s7 = -0x1.7da49e0000000p+4f; /* 0x23e5c: vldr s7, [pc, #376] */
    s3 = 0x1.1efed60000000p+1f; /* 0x23e60: vldr s3, [pc, #368] */
    s4 = 0x1.2726180000000p-1f; /* 0x23e64: vldr s4, [pc, #372] */
    s6 = -0x1.fa428e0000000p+0f; /* 0x23e68: vldr s6, [pc, #372] */
    s2 = 0x1.668d9e0000000p-3f; /* 0x23e6c: vldr s2, [pc, #372] */
    s5 = 0x1.f4852c0000000p-1f; /* 0x23e70: vldr s5, [pc, #372] */
    s1 = 0x1.84ddde0000000p-2f; /* 0x23e74: vldr s1, [pc, #372] */
    s3 = -s3 + (s16 * s7); /* 0x23e78: vnmls.f32 s3, s16, s7 */
    r0 = (uintptr_t)((uint8_t *)state + 136); /* 0x23e7c: ldr r0, [pc, #0x170] */
    s0 = s0 + (s16 * s8); /* 0x23e7e: vmla.f32 s0, s16, s8 */
    r1 = r0 - (0xc); /* 0x23e82: sub.w r1, r0, #0xc */
    s2 = -s2 + (s16 * s6); /* 0x23e86: vnmls.f32 s2, s16, s6 */
    s1 = -s1 + (s16 * s5); /* 0x23e8a: vnmls.f32 s1, s16, s5 */
    s4 = (s16 + s4); /* 0x23e8e: vadd.f32 s4, s16, s4 */
    *(float *)(r1 + (0)) = s3; /* 0x23e92: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s17; /* 0x23e96: vstr s17, [r1, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x23e9a: vstr s0, [r1, #8] */
    *(float *)(r0 + (0)) = s4; /* 0x23e9e: vstr s4, [r0] */
    *(float *)(r0 + (4)) = s2; /* 0x23ea2: vstr s2, [r0, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x23ea6: vstr s1, [r0, #8] */
    update_tone(); /* 0x23eaa: bl 0x2479c */
    s20 = 0x1.5454bc0000000p-1f; /* 0x23eae: vldr s20, [pc, #324] */
    r0 = (uintptr_t)((uint8_t *)state + 268); /* 0x23eb2: ldr r0, [pc, #0x144] */
    s21 = -0x1.50394a0000000p+0f; /* 0x23eb4: vldr s21, [pc, #324] */
    s0 = 0x1.50394a0000000p+0f; /* 0x23eb8: vldr s0, [pc, #324] */
    s1 = 0x1.4c29800000000p-1f; /* 0x23ebc: vldr s1, [pc, #324] */
    s2 = -0x1.fd43860000000p+0f; /* 0x23ec0: vldr s2, [pc, #324] */
    s3 = 0x1.fa8dde0000000p-1f; /* 0x23ec4: vldr s3, [pc, #324] */
    s4 = 0x1.1f59c20000000p+0f; /* 0x23ec8: vldr s4, [pc, #324] */
    r3 = r0 + (0x24); /* 0x23ecc: add.w r3, r0, #0x24 */
    s5 = -0x1.50394a0000000p+0f; /* 0x23ed0: vldr s5, [pc, #296] */
    s6 = 0x1.c838560000000p-3f; /* 0x23ed4: vldr s6, [pc, #316] */
    s7 = -0x1.9338c00000000p+0f; /* 0x23ed8: vldr s7, [pc, #316] */
    r4 = (uintptr_t)((uint8_t *)state + 56); /* 0x23edc: ldr r4, [pc, #0x13c] */
    s8 = 0x1.354f600000000p-1f; /* 0x23ede: vldr s8, [pc, #320] */
    r2 = r0 + (0x48); /* 0x23ee2: add.w r2, r0, #0x48 */
    s9 = -0x1.b061ba0000000p-2f; /* 0x23ee6: vldr s9, [pc, #316] */
    s10 = 0x1.5a88e20000000p-8f; /* 0x23eea: vldr s10, [pc, #316] */
    s11 = -0x1.0af0cc0000000p-1f; /* 0x23eee: vldr s11, [pc, #316] */
    *(float *)(r0 + (0)) = s20; /* 0x23ef2: vstr s20, [r0] */
    *(float *)(r0 + (4)) = s21; /* 0x23ef6: vstr s21, [r0, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x23efa: vstr s1, [r0, #8] */
    r12 = r0 + (0x6c); /* 0x23efe: add.w r12, r0, #0x6c */
    r1 = r0 + (0x90); /* 0x23f02: add.w r1, r0, #0x90 */
    r0 = r4 - (0x8); /* 0x23f06: sub.w r0, r4, #0x8 */
    r5 = r4 + (0x8); /* 0x23f0a: add.w r5, r4, #0x8 */
    *(float *)(r0 + (0)) = s2; /* 0x23f0e: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x23f12: vstr s3, [r0, #4] */
    *(float *)(r3 + (0)) = s4; /* 0x23f16: vstr s4, [r3] */
    *(float *)(r3 + (4)) = s5; /* 0x23f1a: vstr s5, [r3, #4] */
    *(float *)(r3 + (8)) = s6; /* 0x23f1e: vstr s6, [r3, #8] */
    *(float *)(r4 + (0)) = s7; /* 0x23f22: vstr s7, [r4] */
    *(float *)(r4 + (4)) = s8; /* 0x23f26: vstr s8, [r4, #4] */
    *(float *)(r2 + (0)) = s0; /* 0x23f2a: vstr s0, [r2] */
    *(float *)(r2 + (4)) = s9; /* 0x23f2e: vstr s9, [r2, #4] */
    s12 = 0x1.8cdfac0000000p-3f; /* 0x23f32: vldr s12, [pc, #252] */
    *(float *)(r2 + (8)) = s10; /* 0x23f36: vstr s10, [r2, #8] */
    *(float *)(r5 + (0)) = s11; /* 0x23f3a: vstr s11, [r5] */
    s13 = 0x1.eb851e0000000p-3f; /* 0x23f3e: vldr s13, [pc, #244] */
    *(float *)(r5 + (4)) = s12; /* 0x23f42: vstr s12, [r5, #4] */
    s14 = 0x1.69ec2c0000000p-6f; /* 0x23f46: vldr s14, [pc, #240] */
    *(float *)(r12 + (0)) = s0; /* 0x23f4a: vstr s0, [r12] */
    s15 = 0x1.6692a00000000p+0f; /* 0x23f4e: vldr s15, [pc, #236] */
    *(float *)(r12 + (4)) = s13; /* 0x23f52: vstr s13, [r12, #4] */
    r6 = r4 + (0x10); /* 0x23f56: add.w r6, r4, #0x10 */
    s16 = 0x1.2da4d80000000p-1f; /* 0x23f5a: vldr s16, [pc, #228] */
    *(float *)(r12 + (8)) = s14; /* 0x23f5e: vstr s14, [r12, #8] */
    s17 = 0x1.b667da0000000p-1f; /* 0x23f62: vldr s17, [pc, #224] */
    *(float *)(r6 + (0)) = s15; /* 0x23f66: vstr s15, [r6] */
    *(float *)(r6 + (4)) = s16; /* 0x23f6a: vstr s16, [r6, #4] */
    s18 = 0x1.2bb3100000000p-1f; /* 0x23f6e: vldr s18, [pc, #216] */
    *(float *)(r1 + (0)) = s17; /* 0x23f72: vstr s17, [r1] */
    s19 = 0x1.5a94ce0000000p+0f; /* 0x23f76: vldr s19, [pc, #212] */
    *(float *)(r1 + (4)) = s0; /* 0x23f7a: vstr s0, [r1, #4] */
    r7 = r4 + (0x18); /* 0x23f7e: add.w r7, r4, #0x18 */
    s20 = 0x1.193f680000000p-1f; /* 0x23f82: vldr s20, [pc, #204] */
    *(float *)(r1 + (8)) = s18; /* 0x23f86: vstr s18, [r1, #8] */
    *(float *)(r7 + (0)) = s19; /* 0x23f8a: vstr s19, [r7] */
    *(float *)(r7 + (4)) = s20; /* 0x23f8e: vstr s20, [r7, #4] */
    ; /* 0x23f92: vpop {d8, d9, d10} */
    return; /* 0x23f96: pop.w {r4, r5, r6, r7, r8, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x24054: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x24058: ldr r4, [pc, #0x3fc] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r9 = r1 - (0x0); /* 0x2405a: subs.w r9, r1, #0x0 */
    r0 = (uintptr_t)((const uint8_t *)volume_scale_and_fir + 0); /* 0x2405e: ldr r0, [pc, #0x3fc] */
    ; /* 0x24060: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x24064: ldrh r1, [r2] */
    s1 = 0x1.3333340000000p-1f; /* 0x24066: vldr s1, [pc, #1016] */
    s0 = 0x1.99999a0000000p-3f; /* 0x2406a: vldr s0, [pc, #1016] */
    s19 = 0x0.0p+0f; /* 0x2406e: vldr s19, [pc, #1016] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x24072: ldr r3, [pc, #0x3f8] */
    r7 = 0x0; /* 0x24074: mov.w r7, #0x0 */
    r10 = (uintptr_t)on;
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x2407c: add.w r1, r3, r1, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x24080: vldr s2, [r1] */
    *(float *)(r4 + (8)) = s2; /* 0x24084: vstr s2, [r4, #8] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x24088: ldrh r1, [r2, #0x2] */
    s3 = *(float *)(r0 + (0)); /* 0x2408a: vldr s3, [r0] */
    s2 = from_bits(r1); /* 0x2408e: vmov s2, r1 */
    s2 = (float)to_bits(s2); /* 0x24092: vcvt.f32.u32 s2, s2 */
    s2 = (s2 * s3); /* 0x24096: vmul.f32 s2, s2, s3 */
    *(float *)(r4 + (32)) = s2; /* 0x2409a: vstr s2, [r4, #32] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x2409e: ldrh r1, [r2, #0x4] */
    s2 = from_bits(r1); /* 0x240a0: vmov s2, r1 */
    s2 = (float)to_bits(s2); /* 0x240a4: vcvt.f32.u32 s2, s2 */
    s3 = (s2 * s3); /* 0x240a8: vmul.f32 s3, s2, s3 */
    s2 = s0; /* 0x240ac: vmov.f32 s2, s0 */
    s2 = s2 + (s3 * s1); /* 0x240b0: vmla.f32 s2, s3, s1 */
    *(float *)(r4 + (24)) = s2; /* 0x240b4: vstr s2, [r4, #24] */
    r1 = *(uint16_t *)(r2 + (0x6)); /* 0x240b8: ldrh r1, [r2, #0x6] */
    s3 = *(float *)(r0 + (0)); /* 0x240ba: vldr s3, [r0] */
    s2 = from_bits(r1); /* 0x240be: vmov s2, r1 */
    s2 = (float)to_bits(s2); /* 0x240c2: vcvt.f32.u32 s2, s2 */
    s2 = (s2 * s3); /* 0x240c6: vmul.f32 s2, s2, s3 */
    s0 = s0 + (s2 * s1); /* 0x240ca: vmla.f32 s0, s2, s1 */
    *(float *)(r4 + (16)) = s0; /* 0x240ce: vstr s0, [r4, #16] */
    ; /* 0x240d2: ittt le */
    ; /* 0x240d4: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x240da: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s22 = 0x1.7da49e0000000p+4f; /* 0x240de: vldr s22, [pc, #912] */
    s23 = 0x1.2726180000000p-1f; /* 0x240e2: vldr s23, [pc, #912] */
    s20 = 0x1.668d9e0000000p-3f; /* 0x240e6: vldr s20, [pc, #912] */
    r5 = (uintptr_t)((uint8_t *)state + 136); /* 0x240ea: ldr r5, [pc, #0x390] */
    s21 = 0x1.19999a0000000p+0f; /* 0x240ec: vldr s21, [pc, #912] */
    s18 = -0x1.6666660000000p+0f; /* 0x240f0: vldr s18, [pc, #912] */
    s17 = 1.000000e+00f; /* 0x240f4: vmov.f32 s17, #1.000000e+00 */
L240f8: s0 = *(float *)(r4 + (36)); /* 0x240f8: vldr s0, [r4, #36] */
    s1 = *(float *)(r4 + (32)); /* 0x240fc: vldr s1, [r4, #32] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24100: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24104: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24136; } /* 0x24108: beq 0x24136 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x2410a: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2410e: vmrs APSR_nzcv, fpscr */
    s2 = 0x1.a36e2e0000000p-14f; /* 0x24112: vldr s2, [pc, #884] */
    if (z || n != v) { goto L24128; } /* 0x24116: ble 0x24128 */
    s0 = (s0 + s2); /* 0x24118: vadd.f32 s0, s0, s2 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x2411c: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24120: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L2413a; } /* 0x24124: ble 0x2413a */
    goto L24136; /* 0x24126: b 0x24136 */
L24128: s0 = (s0 - s2); /* 0x24128: vsub.f32 s0, s0, s2 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x2412c: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24130: vmrs APSR_nzcv, fpscr */
    if (c) { goto L2413a; } /* 0x24134: bhs 0x2413a */
L24136: s0 = s1; /* 0x24136: vmov.f32 s0, s1 */
L2413a: *(float *)(r4 + (36)) = s0; /* 0x2413a: vstr s0, [r4, #36] */
    r0 = *(uint8_t *)(r10 + (0)); /* 0x2413e: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x24142: cmp r0, #0x0 */
    if (z) { goto L24774; } /* 0x24144: beq.w 0x24774 */
    r0 = (uintptr_t)data;
    s1 = *(float *)(r4 + (12)); /* 0x2414a: vldr s1, [r4, #12] */
    s0 = *(float *)(r4 + (8)); /* 0x2414e: vldr s0, [r4, #8] */
    r8 = r0 + (((uint32_t)r7 << 2)); /* 0x24152: add.w r8, r0, r7, lsl #2 */
    s16 = *(float *)(r8 + (0)); /* 0x24156: vldr s16, [r8] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x2415a: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2415e: vmrs APSR_nzcv, fpscr */
    if (z) { goto L241b2; } /* 0x24162: beq 0x241b2 */
    *(float *)(r4 + (12)) = s0; /* 0x24164: vstr s0, [r4, #12] */
    s1 = 0x1.1efed60000000p+1f; /* 0x24168: vldr s1, [pc, #800] */
    s6 = -0x1.7da49e0000000p+4f; /* 0x2416c: vldr s6, [pc, #800] */
    s5 = -0x1.fa428e0000000p+0f; /* 0x24170: vldr s5, [pc, #800] */
    s3 = 0x1.f4852c0000000p-1f; /* 0x24174: vldr s3, [pc, #800] */
    s2 = 0x1.84ddde0000000p-2f; /* 0x24178: vldr s2, [pc, #800] */
    r0 = (uintptr_t)((uint8_t *)state + 124); /* 0x2417c: ldr r0, [pc, #0x320] */
    s4 = s20; /* 0x2417e: vmov.f32 s4, s20 */
    s2 = -s2 + (s0 * s3); /* 0x24182: vnmls.f32 s2, s0, s3 */
    s3 = s1; /* 0x24186: vmov.f32 s3, s1 */
    s1 = -s1 + (s0 * s6); /* 0x2418a: vnmls.f32 s1, s0, s6 */
    s3 = s3 + (s0 * s22); /* 0x2418e: vmla.f32 s3, s0, s22 */
    s4 = -s4 + (s0 * s5); /* 0x24192: vnmls.f32 s4, s0, s5 */
    s5 = (s0 + s23); /* 0x24196: vadd.f32 s5, s0, s23 */
    *(float *)(r0 + (0)) = s1; /* 0x2419a: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s19; /* 0x2419e: vstr s19, [r0, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x241a2: vstr s3, [r0, #8] */
    *(float *)(r5 + (0)) = s5; /* 0x241a6: vstr s5, [r5] */
    *(float *)(r5 + (4)) = s4; /* 0x241aa: vstr s4, [r5, #4] */
    *(float *)(r5 + (8)) = s2; /* 0x241ae: vstr s2, [r5, #8] */
L241b2: s1 = *(float *)(r4 + (28)); /* 0x241b2: vldr s1, [r4, #28] */
    s0 = *(float *)(r4 + (24)); /* 0x241b6: vldr s0, [r4, #24] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x241ba: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x241be: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L241d6; } /* 0x241c2: bne 0x241d6 */
    s2 = *(float *)(r4 + (20)); /* 0x241c4: vldr s2, [r4, #20] */
    s1 = *(float *)(r4 + (16)); /* 0x241c8: vldr s1, [r4, #16] */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x241cc: vcmp.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x241d0: vmrs APSR_nzcv, fpscr */
    if (z) { goto L241e6; } /* 0x241d4: beq 0x241e6 */
L241d6: *(float *)(r4 + (28)) = s0; /* 0x241d6: vstr s0, [r4, #28] */
    s0 = *(float *)(r4 + (16)); /* 0x241da: vldr s0, [r4, #16] */
    *(float *)(r4 + (20)) = s0; /* 0x241de: vstr s0, [r4, #20] */
    update_tone(); /* 0x241e2: bl 0x2479c */
L241e6: r0 = (uintptr_t)((uint8_t *)state + 100); /* 0x241e6: ldr r0, [pc, #0x2bc] */
    s1 = (s16 * s21); /* 0x241e8: vmul.f32 s1, s16, s21 */
    r3 = r0 - (0xc); /* 0x241ec: sub.w r3, r0, #0xc */
    r11 = (uintptr_t)((uint8_t *)state + 40); /* 0x241f0: ldr.w r11, [pc, #0x2b4] */
    r6 = r0 + (0xc); /* 0x241f4: add.w r6, r0, #0xc */
    *(float *)(r0 + (0)) = s1; /* 0x241f8: vstr s1, [r0] */
    s0 = *(float *)(r3 + (0)); /* 0x241fc: vldr s0, [r3] */
    s9 = *(float *)(r3 + (4)); /* 0x24200: vldr s9, [r3, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x24204: vldr s2, [r0, #4] */
    s0 = (s1 * s0); /* 0x24208: vmul.f32 s0, s1, s0 */
    s8 = *(float *)(r3 + (8)); /* 0x2420c: vldr s8, [r3, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x24210: vldr s7, [r0, #8] */
    s4 = *(float *)(r11 + (0)); /* 0x24214: vldr s4, [r11] */
    s0 = s0 + (s2 * s9); /* 0x24218: vmla.f32 s0, s2, s9 */
    s3 = *(float *)(r6 + (4)); /* 0x2421c: vldr s3, [r6, #4] */
    s6 = *(float *)(r11 + (4)); /* 0x24220: vldr s6, [r11, #4] */
    s5 = *(float *)(r6 + (8)); /* 0x24224: vldr s5, [r6, #8] */
    r1 = r0 + (0x30); /* 0x24228: add.w r1, r0, #0x30 */
    r12 = r0 + (0x18); /* 0x2422c: add.w r12, r0, #0x18 */
    s0 = s0 + (s7 * s8); /* 0x24230: vmla.f32 s0, s7, s8 */
    r2 = r0 + (0x3c); /* 0x24234: add.w r2, r0, #0x3c */
    s0 = s0 - (s3 * s4); /* 0x24238: vmls.f32 s0, s3, s4 */
    s0 = s0 - (s5 * s6); /* 0x2423c: vmls.f32 s0, s5, s6 */
    *(float *)(r6 + (0)) = s0; /* 0x24240: vstr s0, [r6] */
    *(float *)(r0 + (8)) = s2; /* 0x24244: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x24248: vstr s1, [r0, #4] */
    *(float *)(r6 + (8)) = s3; /* 0x2424c: vstr s3, [r6, #8] */
    *(float *)(r6 + (4)) = s0; /* 0x24250: vstr s0, [r6, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x24254: vstr s0, [r1] */
    s2 = *(float *)(r12 + (0)); /* 0x24258: vldr s2, [r12] */
    s10 = *(float *)(r12 + (4)); /* 0x2425c: vldr s10, [r12, #4] */
    s4 = *(float *)(r1 + (4)); /* 0x24260: vldr s4, [r1, #4] */
    s2 = (s0 * s2); /* 0x24264: vmul.f32 s2, s0, s2 */
    s9 = *(float *)(r12 + (8)); /* 0x24268: vldr s9, [r12, #8] */
    s8 = *(float *)(r1 + (8)); /* 0x2426c: vldr s8, [r1, #8] */
    s7 = *(float *)(r5 + (4)); /* 0x24270: vldr s7, [r5, #4] */
    s2 = s2 + (s4 * s10); /* 0x24274: vmla.f32 s2, s4, s10 */
    s3 = *(float *)(r2 + (4)); /* 0x24278: vldr s3, [r2, #4] */
    s1 = *(float *)(r2 + (8)); /* 0x2427c: vldr s1, [r2, #8] */
    s6 = *(float *)(r5 + (8)); /* 0x24280: vldr s6, [r5, #8] */
    s5 = *(float *)(r5 + (0)); /* 0x24284: vldr s5, [r5] */
    s2 = s2 + (s8 * s9); /* 0x24288: vmla.f32 s2, s8, s9 */
    s2 = s2 - (s3 * s7); /* 0x2428c: vmls.f32 s2, s3, s7 */
    s2 = s2 - (s1 * s6); /* 0x24290: vmls.f32 s2, s1, s6 */
    s1 = (s2 / s5); /* 0x24294: vdiv.f32 s1, s2, s5 */
    s2 = 3.000000e+00f; /* 0x24298: vmov.f32 s2, #3.000000e+00 */
    *(float *)(r2 + (0)) = s1; /* 0x2429c: vstr s1, [r2] */
    *(float *)(r1 + (8)) = s4; /* 0x242a0: vstr s4, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x242a4: vstr s0, [r1, #4] */
    *(float *)(r2 + (8)) = s3; /* 0x242a8: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x242ac: vstr s1, [r2, #4] */
    *(float *)(r4 + (0)) = s1; /* 0x242b0: vstr s1, [r4] */
    s28 = *(float *)(r4 + (4)); /* 0x242b4: vldr s28, [r4, #4] */
    s5 = 0x1.c28f5c0000000p-3f; /* 0x242b8: vldr s5, [pc, #496] */
    s27 = 0x1.59999a0000000p+0f; /* 0x242bc: vldr s27, [pc, #496] */
    s4 = 0x1.99999a0000000p-4f; /* 0x242c0: vldr s4, [pc, #496] */
    s16 = 0x1.4ccccc0000000p-1f; /* 0x242c4: vldr s16, [pc, #496] */
    s6 = (s1 - s28); /* 0x242c8: vsub.f32 s6, s1, s28 */
    s25 = 0x1.f5c2900000000p-1f; /* 0x242cc: vldr s25, [pc, #492] */
    s31 = 0x1.6666660000000p+0f; /* 0x242d0: vldr s31, [pc, #492] */
    s1 = *(float *)(r4 + (12)); /* 0x242d4: vldr s1, [r4, #12] */
    fn = (s28 < 0.0f); fz = (s28 == 0.0f); fv = (s28 != s28 || 0.0f != 0.0f); fc = !fn; /* 0x242d8: vcmpe.f32 s28, #0 */
    s3 = 2.000000e+00f; /* 0x242dc: vmov.f32 s3, #2.000000e+00 */
    n = fn; z = fz; c = fc; v = fv; /* 0x242e0: vmrs APSR_nzcv, fpscr */
    s0 = (s6 / s2); /* 0x242e4: vdiv.f32 s0, s6, s2 */
    s30 = s28; /* 0x242e8: vmov.f32 s30, s28 */
    s24 = s28; /* 0x242ec: vmov.f32 s24, s28 */
    s27 = s27 - (s1 * s5); /* 0x242f0: vmls.f32 s27, s1, s5 */
    s16 = s16 - (s1 * s4); /* 0x242f4: vmls.f32 s16, s1, s4 */
    s30 = s30 + (s0 * s3); /* 0x242f8: vmla.f32 s30, s0, s3 */
    s24 = s24 + (s0 * s2); /* 0x242fc: vmla.f32 s24, s0, s2 */
    s29 = (s28 + s0); /* 0x24300: vadd.f32 s29, s28, s0 */
    if (z || n != v) { goto L24318; } /* 0x24304: ble 0x24318 */
    s0 = (s28 * s18); /* 0x24306: vmul.f32 s0, s28, s18 */
    s0 = stock_drive_exp(s0); /* 0x2430a: bl 0x23ac8 */
    s0 = (s17 - s0); /* 0x2430e: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s27); /* 0x24312: vmul.f32 s0, s0, s27 */
    goto L24328; /* 0x24316: b 0x24328 */
L24318: s0 = (s28 * s31); /* 0x24318: vmul.f32 s0, s28, s31 */
    s0 = stock_drive_exp(s0); /* 0x2431c: bl 0x23ac8 */
    s0 = (s17 - s0); /* 0x24320: vsub.f32 s0, s17, s0 */
    s0 = -(s16 * s0); /* 0x24324: vnmul.f32 s0, s16, s0 */
L24328: s26 = 0x1.47ae000000000p-6f; /* 0x24328: vldr s26, [pc, #408] */
    fn = (s29 < 0.0f); fz = (s29 == 0.0f); fv = (s29 != s29 || 0.0f != 0.0f); fc = !fn; /* 0x2432c: vcmpe.f32 s29, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24330: vmrs APSR_nzcv, fpscr */
    s28 = (s28 * s26); /* 0x24334: vmul.f32 s28, s28, s26 */
    s28 = s28 + (s0 * s25); /* 0x24338: vmla.f32 s28, s0, s25 */
    if (z || n != v) { goto L24350; } /* 0x2433c: ble 0x24350 */
    s0 = (s29 * s18); /* 0x2433e: vmul.f32 s0, s29, s18 */
    s0 = stock_drive_exp(s0); /* 0x24342: bl 0x23ac8 */
    s0 = (s17 - s0); /* 0x24346: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s27); /* 0x2434a: vmul.f32 s0, s0, s27 */
    goto L24360; /* 0x2434e: b 0x24360 */
L24350: s0 = (s29 * s31); /* 0x24350: vmul.f32 s0, s29, s31 */
    s0 = stock_drive_exp(s0); /* 0x24354: bl 0x23ac8 */
    s0 = (s17 - s0); /* 0x24358: vsub.f32 s0, s17, s0 */
    s0 = -(s16 * s0); /* 0x2435c: vnmul.f32 s0, s16, s0 */
L24360: fn = (s30 < 0.0f); fz = (s30 == 0.0f); fv = (s30 != s30 || 0.0f != 0.0f); fc = !fn; /* 0x24360: vcmpe.f32 s30, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24364: vmrs APSR_nzcv, fpscr */
    s29 = (s29 * s26); /* 0x24368: vmul.f32 s29, s29, s26 */
    s29 = s29 + (s0 * s25); /* 0x2436c: vmla.f32 s29, s0, s25 */
    if (z || n != v) { goto L24384; } /* 0x24370: ble 0x24384 */
    s0 = (s30 * s18); /* 0x24372: vmul.f32 s0, s30, s18 */
    s0 = stock_drive_exp(s0); /* 0x24376: bl 0x23ac8 */
    s0 = (s17 - s0); /* 0x2437a: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s27); /* 0x2437e: vmul.f32 s0, s0, s27 */
    goto L24394; /* 0x24382: b 0x24394 */
L24384: s0 = (s30 * s31); /* 0x24384: vmul.f32 s0, s30, s31 */
    s0 = stock_drive_exp(s0); /* 0x24388: bl 0x23ac8 */
    s0 = (s17 - s0); /* 0x2438c: vsub.f32 s0, s17, s0 */
    s0 = -(s16 * s0); /* 0x24390: vnmul.f32 s0, s16, s0 */
L24394: fn = (s24 < 0.0f); fz = (s24 == 0.0f); fv = (s24 != s24 || 0.0f != 0.0f); fc = !fn; /* 0x24394: vcmpe.f32 s24, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24398: vmrs APSR_nzcv, fpscr */
    s30 = (s30 * s26); /* 0x2439c: vmul.f32 s30, s30, s26 */
    s30 = s30 + (s0 * s25); /* 0x243a0: vmla.f32 s30, s0, s25 */
    if (z || n != v) { goto L243b8; } /* 0x243a4: ble 0x243b8 */
    s0 = (s24 * s18); /* 0x243a6: vmul.f32 s0, s24, s18 */
    s0 = stock_drive_exp(s0); /* 0x243aa: bl 0x23ac8 */
    s0 = (s17 - s0); /* 0x243ae: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s27); /* 0x243b2: vmul.f32 s0, s0, s27 */
    goto L243c8; /* 0x243b6: b 0x243c8 */
L243b8: s0 = (s24 * s31); /* 0x243b8: vmul.f32 s0, s24, s31 */
    s0 = stock_drive_exp(s0); /* 0x243bc: bl 0x23ac8 */
    s0 = (s17 - s0); /* 0x243c0: vsub.f32 s0, s17, s0 */
    s0 = -(s16 * s0); /* 0x243c4: vnmul.f32 s0, s16, s0 */
L243c8: s24 = (s24 * s26); /* 0x243c8: vmul.f32 s24, s24, s26 */
    r1 = (uintptr_t)((uint8_t *)state + 448); /* 0x243cc: ldr r1, [pc, #0xf8] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x243ce: movs r2, #0x90 */
    s16 = s19; /* 0x243d0: vmov.f32 s16, s19 */
    r11 = r1; /* 0x243d4: mov r11, r1 */
    s24 = s24 + (s0 * s25); /* 0x243d6: vmla.f32 s24, s0, s25 */
    r0 = r11 + (0x10); /* 0x243da: add.w r0, r11, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x243de: bl 0x238b2 */
    *(float *)(r11 + (12)) = s28; /* 0x243e2: vstr s28, [r11, #12] */
    *(float *)(r11 + (8)) = s29; /* 0x243e6: vstr s29, [r11, #8] */
    r3 = (uintptr_t)((const uint8_t *)volume_scale_and_fir + 4); /* 0x243ea: ldr r3, [pc, #0xe0] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x243ec: movs r0, #0x27 */
    *(float *)(r11 + (4)) = s30; /* 0x243ee: vstr s30, [r11, #4] */
    *(float *)(r11 + (0)) = s24; /* 0x243f2: vstr s24, [r11] */
    ; /* 0x243f6: nop  */
L243f8: r1 = r3 + (((uint32_t)r0 << 2)); /* 0x243f8: add.w r1, r3, r0, lsl #2 */
    r2 = r11 + (((uint32_t)r0 << 2)); /* 0x243fc: add.w r2, r11, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x24400: vldr s2, [r1] */
    s3 = *(float *)(r2 + (0)); /* 0x24404: vldr s3, [r2] */
    s0 = *(float *)(r1 + (-4)); /* 0x24408: vldr s0, [r1, #-4] */
    s1 = *(float *)(r2 + (-4)); /* 0x2440c: vldr s1, [r2, #-4] */
    s16 = s16 + (s2 * s3); /* 0x24410: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x24414: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x24416: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x2441a: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L243f8; } /* 0x2441e: bgt 0x243f8 */
    s0 = *(float *)(r4 + (0)); /* 0x24420: vldr s0, [r4] */
    s1 = 5.000000e-01f; /* 0x24424: vmov.f32 s1, #5.000000e-01 */
    *(float *)(r4 + (4)) = s0; /* 0x24428: vstr s0, [r4, #4] */
    s0 = *(float *)(r6 + (0)); /* 0x2442c: vldr s0, [r6] */
    r0 = (uintptr_t)((uint8_t *)state + 220); /* 0x24430: ldr r0, [pc, #0x9c] */
    s16 = s16 + (s0 * s1); /* 0x24432: vmla.f32 s16, s0, s1 */
    r2 = r0 - (0x30); /* 0x24436: sub.w r2, r0, #0x30 */
    *(float *)(r0 + (0)) = s16; /* 0x2443a: vstr s16, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x2443e: vldr s0, [r2] */
    s2 = *(float *)(r2 + (4)); /* 0x24442: vldr s2, [r2, #4] */
    s1 = *(float *)(r0 + (4)); /* 0x24446: vldr s1, [r0, #4] */
    s0 = (s16 * s0); /* 0x2444a: vmul.f32 s0, s16, s0 */
    s3 = *(float *)(r2 + (8)); /* 0x2444e: vldr s3, [r2, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x24452: vldr s7, [r0, #8] */
    goto L244d4; /* 0x24456: b 0x244d4 */
L244d4: s0 = s0 + (s1 * s2); /* 0x244d4: vmla.f32 s0, s1, s2 */
    s2 = *(float *)(r2 + (12)); /* 0x244d8: vldr s2, [r2, #12] */
    s6 = *(float *)(r0 + (12)); /* 0x244dc: vldr s6, [r0, #12] */
    s5 = *(float *)(r2 + (16)); /* 0x244e0: vldr s5, [r2, #16] */
    s4 = *(float *)(r0 + (16)); /* 0x244e4: vldr s4, [r0, #16] */
    r1 = r0 + (0x18); /* 0x244e8: add.w r1, r0, #0x18 */
    s0 = s0 + (s7 * s3); /* 0x244ec: vmla.f32 s0, s7, s3 */
    s3 = *(float *)(r2 + (20)); /* 0x244f0: vldr s3, [r2, #20] */
    r2 = r0 - (0x18); /* 0x244f4: sub.w r2, r0, #0x18 */
    s8 = *(float *)(r1 + (4)); /* 0x244f8: vldr s8, [r1, #4] */
    s9 = *(float *)(r1 + (12)); /* 0x244fc: vldr s9, [r1, #12] */
    s10 = *(float *)(r2 + (16)); /* 0x24500: vldr s10, [r2, #16] */
    s0 = s0 + (s6 * s2); /* 0x24504: vmla.f32 s0, s6, s2 */
    s2 = *(float *)(r0 + (20)); /* 0x24508: vldr s2, [r0, #20] */
    s12 = *(float *)(r2 + (20)); /* 0x2450c: vldr s12, [r2, #20] */
    s11 = *(float *)(r2 + (0)); /* 0x24510: vldr s11, [r2] */
    s0 = s0 + (s4 * s5); /* 0x24514: vmla.f32 s0, s4, s5 */
    s5 = *(float *)(r2 + (4)); /* 0x24518: vldr s5, [r2, #4] */
    s0 = s0 + (s2 * s3); /* 0x2451c: vmla.f32 s0, s2, s3 */
    s2 = *(float *)(r2 + (8)); /* 0x24520: vldr s2, [r2, #8] */
    s3 = *(float *)(r1 + (8)); /* 0x24524: vldr s3, [r1, #8] */
    s0 = s0 - (s8 * s5); /* 0x24528: vmls.f32 s0, s8, s5 */
    s5 = *(float *)(r2 + (12)); /* 0x2452c: vldr s5, [r2, #12] */
    s0 = s0 - (s3 * s2); /* 0x24530: vmls.f32 s0, s3, s2 */
    s2 = *(float *)(r1 + (16)); /* 0x24534: vldr s2, [r1, #16] */
    s0 = s0 - (s9 * s5); /* 0x24538: vmls.f32 s0, s9, s5 */
    s5 = *(float *)(r1 + (20)); /* 0x2453c: vldr s5, [r1, #20] */
    s0 = s0 - (s2 * s10); /* 0x24540: vmls.f32 s0, s2, s10 */
    s10 = 5.000000e-01f; /* 0x24544: vmov.f32 s10, #5.000000e-01 */
    s0 = s0 - (s5 * s12); /* 0x24548: vmls.f32 s0, s5, s12 */
    s5 = (s0 / s11); /* 0x2454c: vdiv.f32 s5, s0, s11 */
    *(float *)(r1 + (0)) = s5; /* 0x24550: vstr s5, [r1] */
    *(float *)(r0 + (20)) = s4; /* 0x24554: vstr s4, [r0, #20] */
    *(float *)(r0 + (16)) = s6; /* 0x24558: vstr s6, [r0, #16] */
    *(float *)(r0 + (12)) = s7; /* 0x2455c: vstr s7, [r0, #12] */
    *(float *)(r0 + (8)) = s1; /* 0x24560: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s16; /* 0x24564: vstr s16, [r0, #4] */
    *(float *)(r1 + (20)) = s2; /* 0x24568: vstr s2, [r1, #20] */
    *(float *)(r1 + (16)) = s9; /* 0x2456c: vstr s9, [r1, #16] */
    *(float *)(r1 + (12)) = s3; /* 0x24570: vstr s3, [r1, #12] */
    *(float *)(r1 + (8)) = s8; /* 0x24574: vstr s8, [r1, #8] */
    *(float *)(r1 + (4)) = s5; /* 0x24578: vstr s5, [r1, #4] */
    s0 = (s5 * s10); /* 0x2457c: vmul.f32 s0, s5, s10 */
    s1 = *(float *)(r4 + (36)); /* 0x24580: vldr s1, [r4, #36] */
    flags_add(r0, 0x3c, &n, &z, &c, &v); r0 = r0 + (0x3c); /* 0x24584: adds r0, #0x3c */
    s1 = (s0 * s1); /* 0x24586: vmul.f32 s1, s0, s1 */
    *(float *)(r0 + (0)) = s1; /* 0x2458a: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x2458e: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x24590: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x24594: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x24598: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x2459a: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x2459e: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x245a2: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x245a6: subs r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x245a8: vmla.f32 s0, s3, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x245ac: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 48); /* 0x245b0: ldr r0, [pc, #0x1d4] */
    s6 = *(float *)(r0 + (0)); /* 0x245b2: vldr s6, [r0] */
    s0 = s0 + (s4 * s5); /* 0x245b6: vmla.f32 s0, s4, s5 */
    r0 = r1 + (0x30); /* 0x245ba: add.w r0, r1, #0x30 */
    s2 = *(float *)(r0 + (4)); /* 0x245be: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x245c2: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 48); /* 0x245c6: ldr r0, [pc, #0x1c0] */
    s0 = s0 - (s2 * s6); /* 0x245c8: vmls.f32 s0, s2, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x245cc: vldr s5, [r0, #4] */
    r0 = r1 + (0x3c); /* 0x245d0: add.w r0, r1, #0x3c */
    r1 = r0 - (0xc); /* 0x245d4: sub.w r1, r0, #0xc */
    s0 = s0 - (s4 * s5); /* 0x245d8: vmls.f32 s0, s4, s5 */
    *(float *)(r1 + (0)) = s0; /* 0x245dc: vstr s0, [r1] */
    r1 = r0 - (0x18); /* 0x245e0: sub.w r1, r0, #0x18 */
    *(float *)(r1 + (8)) = s3; /* 0x245e4: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x245e8: vstr s1, [r1, #4] */
    r1 = r0 - (0xc); /* 0x245ec: sub.w r1, r0, #0xc */
    *(float *)(r1 + (8)) = s2; /* 0x245f0: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x245f4: vstr s0, [r1, #4] */
    r1 = r0 + (0xc); /* 0x245f8: add.w r1, r0, #0xc */
    r2 = r0 + (0x18); /* 0x245fc: add.w r2, r0, #0x18 */
    *(float *)(r1 + (0)) = s0; /* 0x24600: vstr s0, [r1] */
    s1 = *(float *)(r0 + (0)); /* 0x24604: vldr s1, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x24608: vldr s3, [r0, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x2460c: vldr s2, [r1, #4] */
    s1 = (s0 * s1); /* 0x24610: vmul.f32 s1, s0, s1 */
    s5 = *(float *)(r0 + (8)); /* 0x24614: vldr s5, [r0, #8] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x24618: adds r0, #0xc */
    s1 = s1 + (s2 * s3); /* 0x2461a: vmla.f32 s1, s2, s3 */
    s4 = *(float *)(r0 + (8)); /* 0x2461e: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 56); /* 0x24622: ldr r0, [pc, #0x168] */
    s3 = *(float *)(r2 + (4)); /* 0x24624: vldr s3, [r2, #4] */
    s6 = *(float *)(r0 + (0)); /* 0x24628: vldr s6, [r0] */
    s1 = s1 + (s4 * s5); /* 0x2462c: vmla.f32 s1, s4, s5 */
    s4 = *(float *)(r2 + (8)); /* 0x24630: vldr s4, [r2, #8] */
    s5 = *(float *)(r0 + (4)); /* 0x24634: vldr s5, [r0, #4] */
    r0 = r1 + (0x24); /* 0x24638: add.w r0, r1, #0x24 */
    r3 = r0 - (0x24); /* 0x2463c: sub.w r3, r0, #0x24 */
    r1 = r0 - (0xc); /* 0x24640: sub.w r1, r0, #0xc */
    s1 = s1 - (s3 * s6); /* 0x24644: vmls.f32 s1, s3, s6 */
    s1 = s1 - (s4 * s5); /* 0x24648: vmls.f32 s1, s4, s5 */
    *(float *)(r2 + (0)) = s1; /* 0x2464c: vstr s1, [r2] */
    *(float *)(r3 + (8)) = s2; /* 0x24650: vstr s2, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x24654: vstr s0, [r3, #4] */
    *(float *)(r2 + (8)) = s3; /* 0x24658: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x2465c: vstr s1, [r2, #4] */
    *(float *)(r0 + (0)) = s1; /* 0x24660: vstr s1, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x24664: vldr s0, [r1] */
    s3 = *(float *)(r1 + (4)); /* 0x24668: vldr s3, [r1, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x2466c: vldr s2, [r0, #4] */
    s0 = (s1 * s0); /* 0x24670: vmul.f32 s0, s1, s0 */
    s5 = *(float *)(r1 + (8)); /* 0x24674: vldr s5, [r1, #8] */
    s4 = *(float *)(r0 + (8)); /* 0x24678: vldr s4, [r0, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 64); /* 0x2467c: ldr r1, [pc, #0x110] */
    r2 = r0 + (0xc); /* 0x2467e: add.w r2, r0, #0xc */
    s0 = s0 + (s2 * s3); /* 0x24682: vmla.f32 s0, s2, s3 */
    s3 = *(float *)(r2 + (4)); /* 0x24686: vldr s3, [r2, #4] */
    s6 = *(float *)(r1 + (0)); /* 0x2468a: vldr s6, [r1] */
    r3 = r0 + (0x18); /* 0x2468e: add.w r3, r0, #0x18 */
    s0 = s0 + (s4 * s5); /* 0x24692: vmla.f32 s0, s4, s5 */
    s4 = *(float *)(r2 + (8)); /* 0x24696: vldr s4, [r2, #8] */
    s5 = *(float *)(r1 + (4)); /* 0x2469a: vldr s5, [r1, #4] */
    r1 = r0 + (0x24); /* 0x2469e: add.w r1, r0, #0x24 */
    s0 = s0 - (s3 * s6); /* 0x246a2: vmls.f32 s0, s3, s6 */
    s0 = s0 - (s4 * s5); /* 0x246a6: vmls.f32 s0, s4, s5 */
    *(float *)(r2 + (0)) = s0; /* 0x246aa: vstr s0, [r2] */
    *(float *)(r0 + (8)) = s2; /* 0x246ae: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x246b2: vstr s1, [r0, #4] */
    *(float *)(r2 + (8)) = s3; /* 0x246b6: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x246ba: vstr s0, [r2, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x246be: vstr s0, [r1] */
    s1 = *(float *)(r3 + (0)); /* 0x246c2: vldr s1, [r3] */
    s3 = *(float *)(r3 + (4)); /* 0x246c6: vldr s3, [r3, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x246ca: vldr s2, [r1, #4] */
    s1 = (s0 * s1); /* 0x246ce: vmul.f32 s1, s0, s1 */
    s4 = *(float *)(r3 + (8)); /* 0x246d2: vldr s4, [r3, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 72); /* 0x246d6: ldr r2, [pc, #0xbc] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x246d8: adds r0, #0x30 */
    s1 = s1 + (s2 * s3); /* 0x246da: vmla.f32 s1, s2, s3 */
    s3 = *(float *)(r1 + (8)); /* 0x246de: vldr s3, [r1, #8] */
    s5 = *(float *)(r2 + (4)); /* 0x246e2: vldr s5, [r2, #4] */
    s1 = s1 + (s3 * s4); /* 0x246e6: vmla.f32 s1, s3, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x246ea: vldr s4, [r2] */
    s3 = *(float *)(r0 + (4)); /* 0x246ee: vldr s3, [r0, #4] */
    r2 = r0 + (0x18); /* 0x246f2: add.w r2, r0, #0x18 */
    s1 = s1 - (s3 * s4); /* 0x246f6: vmls.f32 s1, s3, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x246fa: vldr s4, [r0, #8] */
    s1 = s1 - (s4 * s5); /* 0x246fe: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x24702: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s2; /* 0x24706: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x2470a: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x2470e: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x24712: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x24716: adds r0, #0xc */
    r1 = (uintptr_t)((uint8_t *)state + 80); /* 0x24718: ldr r1, [pc, #0x7c] */
    *(float *)(r2 + (0)) = s1; /* 0x2471a: vstr s1, [r2] */
    s0 = *(float *)(r0 + (0)); /* 0x2471e: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x24722: vldr s2, [r0, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x24726: vldr s3, [r2, #4] */
    s0 = (s1 * s0); /* 0x2472a: vmul.f32 s0, s1, s0 */
    s4 = *(float *)(r0 + (8)); /* 0x2472e: vldr s4, [r0, #8] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x24732: adds r0, #0x18 */
    s5 = *(float *)(r1 + (4)); /* 0x24734: vldr s5, [r1, #4] */
    s0 = s0 + (s3 * s2); /* 0x24738: vmla.f32 s0, s3, s2 */
    s2 = *(float *)(r2 + (8)); /* 0x2473c: vldr s2, [r2, #8] */
    s0 = s0 + (s2 * s4); /* 0x24740: vmla.f32 s0, s2, s4 */
    s4 = *(float *)(r1 + (0)); /* 0x24744: vldr s4, [r1] */
    s2 = *(float *)(r0 + (4)); /* 0x24748: vldr s2, [r0, #4] */
    s0 = s0 - (s2 * s4); /* 0x2474c: vmls.f32 s0, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x24750: vldr s4, [r0, #8] */
    s0 = s0 - (s4 * s5); /* 0x24754: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x24758: vstr s0, [r0] */
    *(float *)(r2 + (8)) = s3; /* 0x2475c: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x24760: vstr s1, [r2, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x24764: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x24768: vstr s0, [r0, #4] */
    *(float *)(r8 + (0)) = s0; /* 0x2476c: vstr s0, [r8] */
    *(float *)(r8 + (4)) = s0; /* 0x24770: vstr s0, [r8, #4] */
L24774: flags_add(r7, 0x2, &n, &z, &c, &v); r7 = r7 + (0x2); /* 0x24774: adds r7, r7, #0x2 */
    flags_sub(r7, r9, &n, &z, &c, &v); /* 0x24776: cmp r7, r9 */
    if (n != v) { goto L240f8; } /* 0x24778: blt.w 0x240f8 */
    ; /* 0x2477c: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x24782: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
