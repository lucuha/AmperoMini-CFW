/* C transcription of BluesButter. Stock FX1 SHA-256: 4baf1c9ee8e416f1e7ab5f8ccb1e5995844c6629ef00b1722337289caec61cab */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[192];

#include "../stock_drive_exp.h"
static const float knob_curve[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.0624de0000000p-12f,
    0x1.743e960000000p-11f, 0x1.57689c0000000p-10f, 0x1.0774680000000p-9f, 0x1.704ff40000000p-9f,
    0x1.e4f7660000000p-9f, 0x1.3165d40000000p-8f, 0x1.74e65c0000000p-8f, 0x1.bcfd4c0000000p-8f,
    0x1.0481700000000p-7f, 0x1.2c7b8a0000000p-7f, 0x1.566cf40000000p-7f, 0x1.8255b00000000p-7f,
    0x1.af8df80000000p-7f, 0x1.debd900000000p-7f, 0x1.079e5a0000000p-6f, 0x1.20d9940000000p-6f,
    0x1.3a92a40000000p-6f, 0x1.55475a0000000p-6f, 0x1.7079e60000000p-6f, 0x1.8c7e280000000p-6f,
    0x1.a92a300000000p-6f, 0x1.c67dfe0000000p-6f, 0x1.e479920000000p-6f, 0x1.01797c0000000p-5f,
    0x1.111f0c0000000p-5f, 0x1.2103860000000p-5f, 0x1.313be20000000p-5f, 0x1.41b3280000000p-5f,
    0x1.527e520000000p-5f, 0x1.6388660000000p-5f, 0x1.74e65c0000000p-5f, 0x1.86833c0000000p-5f,
    0x1.985f060000000p-5f, 0x1.aa8eb40000000p-5f, 0x1.bcfd4c0000000p-5f, 0x1.cfaace0000000p-5f,
    0x1.e2973a0000000p-5f, 0x1.f5c2900000000p-5f, 0x1.0496680000000p-4f, 0x1.0e6afc0000000p-4f,
    0x1.185f060000000p-4f, 0x1.2272860000000p-4f, 0x1.2ca57a0000000p-4f, 0x1.36ed680000000p-4f,
    0x1.415f460000000p-4f, 0x1.4be61c0000000p-4f, 0x1.568c6a0000000p-4f, 0x1.6147ae0000000p-4f,
    0x1.6c2ce40000000p-4f, 0x1.7727140000000p-4f, 0x1.8240b80000000p-4f, 0x1.8d6f540000000p-4f,
    0x1.98bd660000000p-4f, 0x1.a420700000000p-4f, 0x1.afa2f00000000p-4f, 0x1.bb44e60000000p-4f,
    0x1.c6fbd20000000p-4f, 0x1.d2c7b80000000p-4f, 0x1.deb3140000000p-4f, 0x1.eabde40000000p-4f,
    0x1.f6ddac0000000p-4f, 0x1.0189380000000p-3f, 0x1.07ae140000000p-3f, 0x1.0de2ac0000000p-3f,
    0x1.1426fe0000000p-3f, 0x1.1a708e0000000p-3f, 0x1.20c9da0000000p-3f, 0x1.272da20000000p-3f,
    0x1.2da1220000000p-3f, 0x1.3419e40000000p-3f, 0x1.3aa25e0000000p-3f, 0x1.413a920000000p-3f,
    0x1.47d8060000000p-3f, 0x1.4e85340000000p-3f, 0x1.5537a00000000p-3f, 0x1.5bf9c60000000p-3f,
    0x1.62c66a0000000p-3f, 0x1.69a2c60000000p-3f, 0x1.7084620000000p-3f, 0x1.77707a0000000p-3f,
    0x1.7e6c4c0000000p-3f, 0x1.856d5c0000000p-3f, 0x1.8c7e280000000p-3f, 0x1.9399700000000p-3f,
    0x1.9abf340000000p-3f, 0x1.a1ea360000000p-3f, 0x1.a924f20000000p-3f, 0x1.b06a2c0000000p-3f,
    0x1.b7b9e00000000p-3f, 0x1.bf14120000000p-3f, 0x1.c678c00000000p-3f, 0x1.cde2ac0000000p-3f,
    0x1.d55c520000000p-3f, 0x1.dce0760000000p-3f, 0x1.e46f160000000p-3f, 0x1.ec02f20000000p-3f,
    0x1.f3a68c0000000p-3f, 0x1.fb4f620000000p-3f, 0x1.01815a0000000p-2f, 0x1.0560420000000p-2f,
    0x1.0944680000000p-2f, 0x1.0d2dcc0000000p-2f, 0x1.111c6e0000000p-2f, 0x1.15104e0000000p-2f,
    0x1.1906cc0000000p-2f, 0x1.1d028a0000000p-2f, 0x1.2103860000000p-2f, 0x1.2509c00000000p-2f,
    0x1.2915380000000p-2f, 0x1.2d25ee0000000p-2f, 0x1.3139440000000p-2f, 0x1.3551d60000000p-2f,
    0x1.396fa80000000p-2f, 0x1.3d90180000000p-2f, 0x1.41b8660000000p-2f, 0x1.45e3540000000p-2f,
    0x1.4a13800000000p-2f, 0x1.4e464a0000000p-2f, 0x1.5280f20000000p-2f, 0x1.56be380000000p-2f,
    0x1.5b00bc0000000p-2f, 0x1.5f45e00000000p-2f, 0x1.6390420000000p-2f, 0x1.67dfe40000000p-2f,
    0x1.6c34c20000000p-2f, 0x1.708c400000000p-2f, 0x1.74e8fc0000000p-2f, 0x1.794af40000000p-2f,
    0x1.7daf8e0000000p-2f, 0x1.8219660000000p-2f, 0x1.8685dc0000000p-2f, 0x1.8afa300000000p-2f,
    0x1.8f6e820000000p-2f, 0x1.93eab40000000p-2f, 0x1.9869840000000p-2f, 0x1.9ced920000000p-2f,
    0x1.a1743e0000000p-2f, 0x1.a6002a0000000p-2f, 0x1.aa8eb40000000p-2f, 0x1.af227e0000000p-2f,
    0x1.b3bb840000000p-2f, 0x1.b8572a0000000p-2f, 0x1.bcf80e0000000p-2f, 0x1.c19e300000000p-2f,
    0x1.c646f20000000p-2f, 0x1.caf2520000000p-2f, 0x1.cfa2f00000000p-2f, 0x1.d458ce0000000p-2f,
    0x1.d911480000000p-2f, 0x1.ddcf040000000p-2f, 0x1.e28f5c0000000p-2f, 0x1.e754f40000000p-2f,
    0x1.ec1fc80000000p-2f, 0x1.f0ea9e0000000p-2f, 0x1.f5bd520000000p-2f, 0x1.fa92a40000000p-2f,
    0x1.ff6a940000000p-2f, 0x1.0223e20000000p-1f, 0x1.0493c80000000p-1f, 0x1.07064e0000000p-1f,
    0x1.097b740000000p-1f, 0x1.0bf09a0000000p-1f, 0x1.0e69ae0000000p-1f, 0x1.10e4100000000p-1f,
    0x1.135fc40000000p-1f, 0x1.15de160000000p-1f, 0x1.185db80000000p-1f, 0x1.1adea80000000p-1f,
    0x1.1d62380000000p-1f, 0x1.1fe8680000000p-1f, 0x1.226fe80000000p-1f, 0x1.24f8b60000000p-1f,
    0x1.2784240000000p-1f, 0x1.2a12300000000p-1f, 0x1.2ca03c0000000p-1f, 0x1.2f30e80000000p-1f,
    0x1.31c4320000000p-1f, 0x1.3458ce0000000p-1f, 0x1.36eeb80000000p-1f, 0x1.3987400000000p-1f,
    0x1.3c21180000000p-1f, 0x1.3ebd900000000p-1f, 0x1.415b580000000p-1f, 0x1.43fa6e0000000p-1f,
    0x1.469c240000000p-1f, 0x1.493f2a0000000p-1f, 0x1.4be4ce0000000p-1f, 0x1.4e8a720000000p-1f,
    0x1.5134040000000p-1f, 0x1.53dd980000000p-1f, 0x1.5689ca0000000p-1f, 0x1.59389c0000000p-1f,
    0x1.5be76c0000000p-1f, 0x1.5e98dc0000000p-1f, 0x1.614cec0000000p-1f, 0x1.64024c0000000p-1f,
    0x1.66b8fa0000000p-1f, 0x1.6970f80000000p-1f, 0x1.6c2b940000000p-1f, 0x1.6ee7820000000p-1f,
    0x1.71a60e0000000p-1f, 0x1.74649a0000000p-1f, 0x1.7725c40000000p-1f, 0x1.79e98e0000000p-1f,
    0x1.7caea80000000p-1f, 0x1.7f75100000000p-1f, 0x1.823cc80000000p-1f, 0x1.8507200000000p-1f,
    0x1.87d2c80000000p-1f, 0x1.8a9fbe0000000p-1f, 0x1.8d6e040000000p-1f, 0x1.903eea0000000p-1f,
    0x1.93126e0000000p-1f, 0x1.95e5f40000000p-1f, 0x1.98bc160000000p-1f, 0x1.9b938a0000000p-1f,
    0x1.9e6c4c0000000p-1f, 0x1.a147ae0000000p-1f, 0x1.a423100000000p-1f, 0x1.a702600000000p-1f,
    0x1.a9e1b00000000p-1f, 0x1.acc3a00000000p-1f, 0x1.afa6de0000000p-1f, 0x1.b28b6e0000000p-1f,
    0x1.b5714c0000000p-1f, 0x1.b859c80000000p-1f, 0x1.bb43960000000p-1f, 0x1.be2eb20000000p-1f,
    0x1.c11b1e0000000p-1f, 0x1.c40a280000000p-1f, 0x1.c6fa820000000p-1f, 0x1.c9ec2c0000000p-1f,
    0x1.cce0760000000p-1f, 0x1.cfd4c00000000p-1f, 0x1.d2cba80000000p-1f, 0x1.d5c3de0000000p-1f,
    0x1.d8beb60000000p-1f, 0x1.dbb98c0000000p-1f, 0x1.deb7020000000p-1f, 0x1.e1b5c80000000p-1f,
    0x1.e4b5dc0000000p-1f, 0x1.e7b7420000000p-1f, 0x1.eabb440000000p-1f, 0x1.edc0980000000p-1f,
    0x1.f0c73a0000000p-1f, 0x1.f3cf2c0000000p-1f, 0x1.f6d9be0000000p-1f, 0x1.f9e4500000000p-1f,
    0x1.fcf1800000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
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

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    r1 = *(uint16_t *)(r0 + (0)); /* 0x23cd8: ldrh r1, [r0] */
    r2 = (uintptr_t)((const uint8_t *)gain_scale_and_fir + 0); /* 0x23cda: ldr r2, [pc, #0x254] */
    s0 = from_bits(r1); /* 0x23cdc: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23ce0: ldr r1, [pc, #0x250] */
    s1 = *(float *)(r2 + (0)); /* 0x23ce2: vldr s1, [r2] */
    s0 = (float)to_bits(s0); /* 0x23ce6: vcvt.f32.u32 s0, s0 */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23cea: ldr r2, [pc, #0x24c] */
    s0 = (s0 * s1); /* 0x23cec: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (12)) = s0; /* 0x23cf0: vstr s0, [r1, #12] */
    r1 = *(uint16_t *)(r0 + (0x2)); /* 0x23cf4: ldrh r1, [r0, #0x2] */
    r1 = r2 + (((uint32_t)r1 << 2)); /* 0x23cf6: add.w r1, r2, r1, lsl #2 */
    s1 = *(float *)(r1 + (0)); /* 0x23cfa: vldr s1, [r1] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23cfe: ldr r1, [pc, #0x234] */
    *(float *)(r1 + (4)) = s1; /* 0x23d00: vstr s1, [r1, #4] */
    r0 = *(uint16_t *)(r0 + (0x4)); /* 0x23d04: ldrh r0, [r0, #0x4] */
    r1 = (uintptr_t)((const uint8_t *)gain_scale_and_fir + 0); /* 0x23d06: ldr r1, [pc, #0x228] */
    s2 = from_bits(r0); /* 0x23d08: vmov s2, r0 */
    s4 = *(float *)(r1 + (0)); /* 0x23d0c: vldr s4, [r1] */
    s6 = (float)to_bits(s2); /* 0x23d10: vcvt.f32.u32 s6, s2 */
    s5 = 0x0.0p+0f; /* 0x23d14: vldr s5, [pc, #548] */
    s7 = 0x0.0p+0f; /* 0x23d18: vldr s7, [pc, #544] */
    s8 = 0x1.ff6b900000000p-1f; /* 0x23d1c: vldr s8, [pc, #544] */
    s2 = -0x1.ff6b900000000p-1f; /* 0x23d20: vldr s2, [pc, #544] */
    s3 = -0x1.fed7200000000p-1f; /* 0x23d24: vldr s3, [pc, #544] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x23d28: ldr r0, [pc, #0x208] */
    s4 = (s6 * s4); /* 0x23d2a: vmul.f32 s4, s6, s4 */
    *(float *)(r0 + (20)) = s4; /* 0x23d2e: vstr s4, [r0, #20] */
    *(float *)(r0 + (32)) = s5; /* 0x23d32: vstr s5, [r0, #32] */
    *(float *)(r0 + (36)) = s7; /* 0x23d36: vstr s7, [r0, #36] */
    flags_add(r0, 0x28, &n, &z, &c, &v); r0 = r0 + (0x28); /* 0x23d3a: adds r0, #0x28 */
    *(float *)(r0 + (0)) = s8; /* 0x23d3c: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s2; /* 0x23d40: vstr s2, [r0, #4] */
    flags_sub(r0, 0x10, &n, &z, &c, &v); r0 = r0 - (0x10); /* 0x23d44: subs r0, #0x10 */
    *(float *)(r0 + (0)) = s3; /* 0x23d46: vstr s3, [r0] */
    s5 = 0x1.34c6a40000000p+1f; /* 0x23d4a: vldr s5, [pc, #512] */
    s4 = 0x1.b2d17a0000000p-3f; /* 0x23d4e: vldr s4, [pc, #512] */
    s2 = 0x1.7b86600000000p-3f; /* 0x23d52: vldr s2, [pc, #512] */
    s7 = 0x1.1e87d60000000p+6f; /* 0x23d56: vldr s7, [pc, #512] */
    s8 = 0x1.b812e20000000p+5f; /* 0x23d5a: vldr s8, [pc, #512] */
    s3 = 0x1.01e12a0000000p+1f; /* 0x23d5e: vldr s3, [pc, #512] */
    s13 = 0x1.a829cc0000000p+5f; /* 0x23d62: vldr s13, [pc, #512] */
    s12 = 0x1.e9780c0000000p+0f; /* 0x23d66: vldr s12, [pc, #512] */
    s9 = 0x1.3aa80c0000000p-4f; /* 0x23d6a: vldr s9, [pc, #512] */
    s11 = -0x1.16934a0000000p+6f; /* 0x23d6e: vldr s11, [pc, #512] */
    s10 = 0x1.fa45080000000p-1f; /* 0x23d72: vldr s10, [pc, #512] */
    s6 = s5; /* 0x23d76: vmov.f32 s6, s5 */
    r0 = (uintptr_t)((uint8_t *)state + 104); /* 0x23d7a: ldr r0, [pc, #0x1fc] */
    s6 = s6 + (s0 * s7); /* 0x23d7c: vmla.f32 s6, s0, s7 */
    s7 = s4; /* 0x23d80: vmov.f32 s7, s4 */
    s4 = s4 - (s0 * s12); /* 0x23d84: vmls.f32 s4, s0, s12 */
    s7 = s7 - (s0 * s8); /* 0x23d88: vmls.f32 s7, s0, s8 */
    s8 = s2; /* 0x23d8c: vmov.f32 s8, s2 */
    s2 = s2 - (s0 * s9); /* 0x23d90: vmls.f32 s2, s0, s9 */
    s9 = s3; /* 0x23d94: vmov.f32 s9, s3 */
    s8 = s8 + (s0 * s13); /* 0x23d98: vmla.f32 s8, s0, s13 */
    s9 = -s9 + (s0 * s11); /* 0x23d9c: vnmls.f32 s9, s0, s11 */
    s3 = -s3 + (s0 * s10); /* 0x23da0: vnmls.f32 s3, s0, s10 */
    *(float *)(r0 + (0)) = s6; /* 0x23da4: vstr s6, [r0] */
    s0 = (s0 + s5); /* 0x23da8: vadd.f32 s0, s0, s5 */
    *(float *)(r0 + (4)) = s7; /* 0x23dac: vstr s7, [r0, #4] */
    *(float *)(r0 + (8)) = s9; /* 0x23db0: vstr s9, [r0, #8] */
    r1 = r0 + (0x10); /* 0x23db4: add.w r1, r0, #0x10 */
    *(float *)(r0 + (12)) = s8; /* 0x23db8: vstr s8, [r0, #12] */
    *(float *)(r1 + (0)) = s0; /* 0x23dbc: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s4; /* 0x23dc0: vstr s4, [r1, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x23dc4: vstr s3, [r1, #8] */
    *(float *)(r1 + (12)) = s2; /* 0x23dc8: vstr s2, [r1, #12] */
    s0 = -0x1.4def6a0000000p-1f; /* 0x23dcc: vldr s0, [pc, #428] */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x23dd0: ldr r0, [pc, #0x1ac] */
    s2 = 0x1.4def6a0000000p-1f; /* 0x23dd2: vldr s2, [pc, #432] */
    s3 = -0x1.f4852c0000000p-1f; /* 0x23dd6: vldr s3, [pc, #432] */
    *(float *)(r0 + (0)) = s0; /* 0x23dda: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s2; /* 0x23dde: vstr s2, [r0, #4] */
    flags_sub(r0, 0x24, &n, &z, &c, &v); r0 = r0 - (0x24); /* 0x23de2: subs r0, #0x24 */
    *(float *)(r0 + (0)) = s3; /* 0x23de4: vstr s3, [r0] */
    s3 = -0x1.fa428e0000000p+0f; /* 0x23de8: vldr s3, [pc, #416] */
    s4 = 0x1.f4852c0000000p-1f; /* 0x23dec: vldr s4, [pc, #416] */
    s0 = (s1 * s1); /* 0x23df0: vmul.f32 s0, s1, s1 */
    s2 = 0x1.0a8f940000000p-9f; /* 0x23df4: vldr s2, [pc, #412] */
    s12 = 0x1.fd42920000000p-1f; /* 0x23df8: vldr s12, [pc, #412] */
    s11 = 0x1.0762a60000000p+1f; /* 0x23dfc: vldr s11, [pc, #412] */
    s5 = 0x1.0f9ebe0000000p+0f; /* 0x23e00: vldr s5, [pc, #412] */
    s3 = (s0 * s3); /* 0x23e04: vmul.f32 s3, s0, s3 */
    s4 = (s0 * s4); /* 0x23e08: vmul.f32 s4, s0, s4 */
    s10 = -0x1.6f5ab20000000p-5f; /* 0x23e0c: vldr s10, [pc, #404] */
    s6 = 0x1.6f5ab20000000p-5f; /* 0x23e10: vldr s6, [pc, #404] */
    s7 = 0x1.906fd40000000p-2f; /* 0x23e14: vldr s7, [pc, #404] */
    s8 = 0x1.1ba7f80000000p-1f; /* 0x23e18: vldr s8, [pc, #404] */
    s9 = 0x1.63e01c0000000p-3f; /* 0x23e1c: vldr s9, [pc, #404] */
    s0 = s0 - (s1 * s12); /* 0x23e20: vmls.f32 s0, s1, s12 */
    s3 = s3 + (s1 * s11); /* 0x23e24: vmla.f32 s3, s1, s11 */
    s4 = s4 - (s1 * s5); /* 0x23e28: vmls.f32 s4, s1, s5 */
    r0 = r1 + (0x30); /* 0x23e2c: add.w r0, r1, #0x30 */
    s11 = -0x1.0a8f9a0000000p-8f; /* 0x23e30: vldr s11, [pc, #388] */
    s5 = s2; /* 0x23e34: vmov.f32 s5, s2 */
    s2 = -s2 + (s1 * s6); /* 0x23e38: vnmls.f32 s2, s1, s6 */
    s5 = -s5 + (s1 * s10); /* 0x23e3c: vnmls.f32 s5, s1, s10 */
    s0 = (s0 - s7); /* 0x23e40: vsub.f32 s0, s0, s7 */
    s1 = (s3 + s8); /* 0x23e44: vadd.f32 s1, s3, s8 */
    r1 = r0 + (0xc); /* 0x23e48: add.w r1, r0, #0xc */
    s3 = (s4 - s9); /* 0x23e4c: vsub.f32 s3, s4, s9 */
    *(float *)(r0 + (0)) = s5; /* 0x23e50: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s11; /* 0x23e54: vstr s11, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x23e58: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s0; /* 0x23e5c: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x23e60: vstr s1, [r1, #4] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x23e64: movs r0, #0x0 */
    *(float *)(r1 + (8)) = s3; /* 0x23e66: vstr s3, [r1, #8] */
    s0 = 0x1.32e4160000000p-1f; /* 0x23e6a: vldr s0, [pc, #336] */
    flags_add(r1, 0x24, &n, &z, &c, &v); r1 = r1 + (0x24); /* 0x23e6e: adds r1, #0x24 */
    s1 = -0x1.f6d4980000000p-1f; /* 0x23e70: vldr s1, [pc, #332] */
    s2 = 0x1.9be1080000000p-2f; /* 0x23e74: vldr s2, [pc, #332] */
    s3 = -0x1.7bb01a0000000p+0f; /* 0x23e78: vldr s3, [pc, #332] */
    r3 = (uintptr_t)((uint8_t *)state + 88); /* 0x23e7c: ldr r3, [pc, #0x14c] */
    s4 = 0x1.23b1400000000p-1f; /* 0x23e7e: vldr s4, [pc, #336] */
    s5 = 0x1.f6d4980000000p-1f; /* 0x23e82: vldr s5, [pc, #336] */
    r2 = r1 + (0x24); /* 0x23e86: add.w r2, r1, #0x24 */
    s6 = 0x1.5309420000000p-3f; /* 0x23e8a: vldr s6, [pc, #332] */
    s7 = 0x1.7d00060000000p-11f; /* 0x23e8e: vldr s7, [pc, #332] */
    s8 = 0x1.415d980000000p-1f; /* 0x23e92: vldr s8, [pc, #332] */
    r12 = r3 + (0x8); /* 0x23e96: add.w r12, r3, #0x8 */
    s9 = 0x1.6dfd5c0000000p-3f; /* 0x23e9a: vldr s9, [pc, #328] */
    *(float *)(r1 + (0)) = s0; /* 0x23e9e: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x23ea2: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x23ea6: vstr s2, [r1, #8] */
    *(float *)(r3 + (0)) = s3; /* 0x23eaa: vstr s3, [r3] */
    *(float *)(r3 + (4)) = s4; /* 0x23eae: vstr s4, [r3, #4] */
    *(float *)(r2 + (0)) = s5; /* 0x23eb2: vstr s5, [r2] */
    *(float *)(r2 + (4)) = s6; /* 0x23eb6: vstr s6, [r2, #4] */
    *(float *)(r2 + (8)) = s7; /* 0x23eba: vstr s7, [r2, #8] */
    r1 = r3 - (0x58); /* 0x23ebe: sub.w r1, r3, #0x58 */
    *(float *)(r12 + (0)) = s8; /* 0x23ec2: vstr s8, [r12] */
    *(float *)(r12 + (4)) = s9; /* 0x23ec6: vstr s9, [r12, #4] */
    *(AliasWord *)(r1 + (0x30)) = r0; /* 0x23eca: str r0, [r1, #0x30] */
    r2 = r1; /* 0x23ecc: mov r2, r1 */
    *(AliasWord *)(r1 + (0x34)) = r0; /* 0x23ece: str r0, [r1, #0x34] */
    r1 = (uintptr_t)((uint8_t *)state + 104); /* 0x23ed0: ldr r1, [pc, #0xa4] */
    *(AliasWord *)(r2 + (0x38)) = r0; /* 0x23ed2: str r0, [r2, #0x38] */
    *(AliasWord *)(r2 + (0x3c)) = r0; /* 0x23ed4: str r0, [r2, #0x3c] */
    *(AliasWord *)(r1 + (0x20)) = r0; /* 0x23ed6: str r0, [r1, #0x20] */
    *(AliasWord *)(r1 + (0x24)) = r0; /* 0x23ed8: str r0, [r1, #0x24] */
    *(AliasWord *)(r1 + (0x28)) = r0; /* 0x23eda: str r0, [r1, #0x28] */
    *(AliasWord *)(r1 + (0x2c)) = r0; /* 0x23edc: str r0, [r1, #0x2c] */
    *(AliasWord *)(r1 + (0x30)) = r0; /* 0x23ede: str r0, [r1, #0x30] */
    *(AliasWord *)(r1 + (0x34)) = r0; /* 0x23ee0: str r0, [r1, #0x34] */
    *(AliasWord *)(r1 + (0x38)) = r0; /* 0x23ee2: str r0, [r1, #0x38] */
    *(AliasWord *)(r1 + (0x3c)) = r0; /* 0x23ee4: str r0, [r1, #0x3c] */
    *(AliasWord *)(r2 + (0x48)) = r0; /* 0x23ee6: str r0, [r2, #0x48] */
    *(AliasWord *)(r2 + (0x4c)) = r0; /* 0x23ee8: str r0, [r2, #0x4c] */
    *(AliasWord *)(r2 + (0x50)) = r0; /* 0x23eea: str r0, [r2, #0x50] */
    *(AliasWord *)(r2 + (0x54)) = r0; /* 0x23eec: str r0, [r2, #0x54] */
    *(AliasWord *)(r1 + (0x58)) = r0; /* 0x23eee: str r0, [r1, #0x58] */
    *(AliasWord *)(r1 + (0x5c)) = r0; /* 0x23ef0: str r0, [r1, #0x5c] */
    *(AliasWord *)(r1 + (0x60)) = r0; /* 0x23ef2: str r0, [r1, #0x60] */
    *(AliasWord *)(r1 + (0x64)) = r0; /* 0x23ef4: str r0, [r1, #0x64] */
    *(AliasWord *)(r1 + (0x68)) = r0; /* 0x23ef6: str r0, [r1, #0x68] */
    *(AliasWord *)(r1 + (0x6c)) = r0; /* 0x23ef8: str r0, [r1, #0x6c] */
    *(AliasWord *)(r1 + (0x7c)) = r0; /* 0x23efa: str r0, [r1, #0x7c] */
    *(AliasWord *)(r1 + (0x80)) = r0; /* 0x23efc: str.w r0, [r1, #0x80] */
    *(AliasWord *)(r1 + (0x84)) = r0; /* 0x23f00: str.w r0, [r1, #0x84] */
    *(AliasWord *)(r1 + (0x88)) = r0; /* 0x23f04: str.w r0, [r1, #0x88] */
    *(AliasWord *)(r1 + (0x8c)) = r0; /* 0x23f08: str.w r0, [r1, #0x8c] */
    *(AliasWord *)(r1 + (0x90)) = r0; /* 0x23f0c: str.w r0, [r1, #0x90] */
    *(AliasWord *)(r1 + (0xa0)) = r0; /* 0x23f10: str.w r0, [r1, #0xa0] */
    *(AliasWord *)(r1 + (0xa4)) = r0; /* 0x23f14: str.w r0, [r1, #0xa4] */
    *(AliasWord *)(r1 + (0xa8)) = r0; /* 0x23f18: str.w r0, [r1, #0xa8] */
    *(AliasWord *)(r1 + (0xac)) = r0; /* 0x23f1c: str.w r0, [r1, #0xac] */
    *(AliasWord *)(r1 + (0xb0)) = r0; /* 0x23f20: str.w r0, [r1, #0xb0] */
    *(AliasWord *)(r1 + (0xb4)) = r0; /* 0x23f24: str.w r0, [r1, #0xb4] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23f28: movs r1, #0xa0 */
    r0 = (uintptr_t)((uint8_t *)state + 288); /* 0x23f2a: ldr r0, [pc, #0xbc] */
    memset((void*)r0, 0, r1); return;
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23fec: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x23ff0: subs r7, r1, #0x0 */
    r1 = (uintptr_t)((const uint8_t *)gain_scale_and_fir + 0); /* 0x23ff2: ldr r1, [pc, #0x3fc] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x23ff4: ldr r4, [pc, #0x3fc] */
    r5 = 0x0; /* 0x23ff6: mov.w r5, #0x0 */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23ffa: ldr r3, [pc, #0x3fc] */
    ; /* 0x23ffc: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x24000: ldrh r0, [r2] */
    s1 = *(float *)(r1 + (0)); /* 0x24002: vldr s1, [r1] */
    s0 = from_bits(r0); /* 0x24006: vmov s0, r0 */
    r8 = (uintptr_t)on;
    s0 = (float)to_bits(s0); /* 0x2400e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x24012: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (8)) = s0; /* 0x24016: vstr s0, [r4, #8] */
    r0 = *(uint16_t *)(r2 + (0x2)); /* 0x2401a: ldrh r0, [r2, #0x2] */
    r0 = r3 + (((uint32_t)r0 << 2)); /* 0x2401c: add.w r0, r3, r0, lsl #2 */
    s0 = *(float *)(r0 + (0)); /* 0x24020: vldr s0, [r0] */
    *(float *)(r4 + (0)) = s0; /* 0x24024: vstr s0, [r4] */
    r0 = *(uint16_t *)(r2 + (0x4)); /* 0x24028: ldrh r0, [r2, #0x4] */
    s0 = from_bits(r0); /* 0x2402a: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x2402e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x24032: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (16)) = s0; /* 0x24036: vstr s0, [r4, #16] */
    ; /* 0x2403a: ittt le */
    ; /* 0x2403c: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x24042: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s17 = 0x1.0624de0000000p-11f; /* 0x24046: vldr s17, [pc, #948] */
    s23 = 0x1.1e87d60000000p+6f; /* 0x2404a: vldr s23, [pc, #948] */
    s22 = 0x1.34c6a40000000p+1f; /* 0x2404e: vldr s22, [pc, #948] */
    s24 = 0x1.b812e20000000p+5f; /* 0x24052: vldr s24, [pc, #948] */
    s18 = 0x1.b2d17a0000000p-3f; /* 0x24056: vldr s18, [pc, #948] */
    s19 = 0x1.01e12a0000000p+1f; /* 0x2405a: vldr s19, [pc, #948] */
    s20 = 0x1.7b86600000000p-3f; /* 0x2405e: vldr s20, [pc, #948] */
    s21 = 0x1.0a8f940000000p-9f; /* 0x24062: vldr s21, [pc, #948] */
    ; /* 0x24066: nop  */
L24068: r0 = *(uint8_t *)(r8 + (0)); /* 0x24068: ldrb.w r0, [r8] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x2406c: cmp r0, #0x0 */
    if (z) { goto L2468c; } /* 0x2406e: beq.w 0x2468c */
    s0 = *(float *)(r4 + (12)); /* 0x24072: vldr s0, [r4, #12] */
    s3 = *(float *)(r4 + (8)); /* 0x24076: vldr s3, [r4, #8] */
    fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x2407a: vcmp.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2407e: vmrs APSR_nzcv, fpscr */
    if (z) { goto L240ac; } /* 0x24082: beq 0x240ac */
    fn = (s3 < s0); fz = (s3 == s0); fv = (s3 != s3 || s0 != s0); fc = !fn; /* 0x24084: vcmpe.f32 s3, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24088: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L2409e; } /* 0x2408c: ble 0x2409e */
    s0 = (s0 + s17); /* 0x2408e: vadd.f32 s0, s0, s17 */
    fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x24092: vcmpe.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24096: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L240b0; } /* 0x2409a: ble 0x240b0 */
    goto L240ac; /* 0x2409c: b 0x240ac */
L2409e: s0 = (s0 - s17); /* 0x2409e: vsub.f32 s0, s0, s17 */
    fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x240a2: vcmpe.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240a6: vmrs APSR_nzcv, fpscr */
    if (c) { goto L240b0; } /* 0x240aa: bhs 0x240b0 */
L240ac: s0 = s3; /* 0x240ac: vmov.f32 s0, s3 */
L240b0: *(float *)(r4 + (12)) = s0; /* 0x240b0: vstr s0, [r4, #12] */
    s1 = *(float *)(r4 + (4)); /* 0x240b4: vldr s1, [r4, #4] */
    s5 = *(float *)(r4 + (0)); /* 0x240b8: vldr s5, [r4] */
    fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x240bc: vcmp.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240c0: vmrs APSR_nzcv, fpscr */
    if (z) { goto L240ee; } /* 0x240c4: beq 0x240ee */
    fn = (s5 < s1); fz = (s5 == s1); fv = (s5 != s5 || s1 != s1); fc = !fn; /* 0x240c6: vcmpe.f32 s5, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240ca: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L240e0; } /* 0x240ce: ble 0x240e0 */
    s1 = (s1 + s17); /* 0x240d0: vadd.f32 s1, s1, s17 */
    fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x240d4: vcmpe.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240d8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L240f2; } /* 0x240dc: ble 0x240f2 */
    goto L240ee; /* 0x240de: b 0x240ee */
L240e0: s1 = (s1 - s17); /* 0x240e0: vsub.f32 s1, s1, s17 */
    fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x240e4: vcmpe.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240e8: vmrs APSR_nzcv, fpscr */
    if (c) { goto L240f2; } /* 0x240ec: bhs 0x240f2 */
L240ee: s1 = s5; /* 0x240ee: vmov.f32 s1, s5 */
L240f2: *(float *)(r4 + (4)) = s1; /* 0x240f2: vstr s1, [r4, #4] */
    s4 = *(float *)(r4 + (20)); /* 0x240f6: vldr s4, [r4, #20] */
    s6 = *(float *)(r4 + (16)); /* 0x240fa: vldr s6, [r4, #16] */
    fn = (s4 < s6); fz = (s4 == s6); fv = (s4 != s4 || s6 != s6); fc = !fn; /* 0x240fe: vcmp.f32 s4, s6 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24102: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24130; } /* 0x24106: beq 0x24130 */
    fn = (s6 < s4); fz = (s6 == s4); fv = (s6 != s6 || s4 != s4); fc = !fn; /* 0x24108: vcmpe.f32 s6, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2410c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24122; } /* 0x24110: ble 0x24122 */
    s2 = (s4 + s17); /* 0x24112: vadd.f32 s2, s4, s17 */
    fn = (s2 < s6); fz = (s2 == s6); fv = (s2 != s2 || s6 != s6); fc = !fn; /* 0x24116: vcmpe.f32 s2, s6 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2411a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24134; } /* 0x2411e: ble 0x24134 */
    goto L24130; /* 0x24120: b 0x24130 */
L24122: s2 = (s4 - s17); /* 0x24122: vsub.f32 s2, s4, s17 */
    fn = (s2 < s6); fz = (s2 == s6); fv = (s2 != s2 || s6 != s6); fc = !fn; /* 0x24126: vcmpe.f32 s2, s6 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2412a: vmrs APSR_nzcv, fpscr */
    if (c) { goto L24134; } /* 0x2412e: bhs 0x24134 */
L24130: s2 = s6; /* 0x24130: vmov.f32 s2, s6 */
L24134: r0 = (uintptr_t)data;
    fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x24136: vcmp.f32 s0, s3 */
    r6 = r0 + (((uint32_t)r5 << 2)); /* 0x2413a: add.w r6, r0, r5, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2413e: vmrs APSR_nzcv, fpscr */
    *(float *)(r4 + (20)) = s2; /* 0x24142: vstr s2, [r4, #20] */
    s6 = *(float *)(r6 + (0)); /* 0x24146: vldr s6, [r6] */
    if (z) { goto L241c2; } /* 0x2414a: beq 0x241c2 */
    s7 = 0x1.a829cc0000000p+5f; /* 0x2414c: vldr s7, [pc, #716] */
    s8 = 0x1.e9780c0000000p+0f; /* 0x24150: vldr s8, [pc, #716] */
    s9 = 0x1.3aa80c0000000p-4f; /* 0x24154: vldr s9, [pc, #716] */
    s2 = s18; /* 0x24158: vmov.f32 s2, s18 */
    s3 = s19; /* 0x2415c: vmov.f32 s3, s19 */
    s10 = -0x1.16934a0000000p+6f; /* 0x24160: vldr s10, [pc, #708] */
    s11 = 0x1.fa45080000000p-1f; /* 0x24164: vldr s11, [pc, #708] */
    s14 = s20; /* 0x24168: vmov.f32 s14, s20 */
    s12 = s22; /* 0x2416c: vmov.f32 s12, s22 */
    s13 = s2; /* 0x24170: vmov.f32 s13, s2 */
    s14 = s14 + (s0 * s7); /* 0x24174: vmla.f32 s14, s0, s7 */
    s12 = s12 + (s0 * s23); /* 0x24178: vmla.f32 s12, s0, s23 */
    s7 = s3; /* 0x2417c: vmov.f32 s7, s3 */
    s13 = s13 - (s0 * s24); /* 0x24180: vmls.f32 s13, s0, s24 */
    r1 = (uintptr_t)((uint8_t *)state + 104); /* 0x24184: ldr r1, [pc, #0x2a8] */
    s7 = -s7 + (s0 * s10); /* 0x24186: vnmls.f32 s7, s0, s10 */
    s4 = s20; /* 0x2418a: vmov.f32 s4, s20 */
    s2 = s2 - (s0 * s8); /* 0x2418e: vmls.f32 s2, s0, s8 */
    s4 = s4 - (s0 * s9); /* 0x24192: vmls.f32 s4, s0, s9 */
    s3 = -s3 + (s0 * s11); /* 0x24196: vnmls.f32 s3, s0, s11 */
    *(float *)(r1 + (0)) = s12; /* 0x2419a: vstr s12, [r1] */
    s0 = (s0 + s22); /* 0x2419e: vadd.f32 s0, s0, s22 */
    *(float *)(r1 + (4)) = s13; /* 0x241a2: vstr s13, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x241a6: vstr s7, [r1, #8] */
    r0 = r1 + (0x10); /* 0x241aa: add.w r0, r1, #0x10 */
    *(float *)(r1 + (12)) = s14; /* 0x241ae: vstr s14, [r1, #12] */
    *(float *)(r0 + (0)) = s0; /* 0x241b2: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s2; /* 0x241b6: vstr s2, [r0, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x241ba: vstr s3, [r0, #8] */
    *(float *)(r0 + (12)) = s4; /* 0x241be: vstr s4, [r0, #12] */
L241c2: fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x241c2: vcmp.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x241c6: vmrs APSR_nzcv, fpscr */
    if (z) { goto L2424a; } /* 0x241ca: beq 0x2424a */
    s3 = -0x1.fa428e0000000p+0f; /* 0x241cc: vldr s3, [pc, #612] */
    s4 = 0x1.f4852c0000000p-1f; /* 0x241d0: vldr s4, [pc, #612] */
    s2 = 0x1.fd42920000000p-1f; /* 0x241d4: vldr s2, [pc, #612] */
    s12 = 0x1.0762a60000000p+1f; /* 0x241d8: vldr s12, [pc, #612] */
    s10 = 0x1.0f9ebe0000000p+0f; /* 0x241dc: vldr s10, [pc, #612] */
    s5 = -0x1.6f5ab20000000p-5f; /* 0x241e0: vldr s5, [pc, #612] */
    s13 = 0x1.6f5ab20000000p-5f; /* 0x241e4: vldr s13, [pc, #612] */
    s8 = 0x1.906fd40000000p-2f; /* 0x241e8: vldr s8, [pc, #612] */
    s9 = 0x1.1ba7f80000000p-1f; /* 0x241ec: vldr s9, [pc, #612] */
    s11 = 0x1.63e01c0000000p-3f; /* 0x241f0: vldr s11, [pc, #612] */
    r1 = (uintptr_t)((uint8_t *)state + 168); /* 0x241f4: ldr r1, [pc, #0x264] */
    s7 = -0x1.0a8f9a0000000p-8f; /* 0x241f6: vldr s7, [pc, #616] */
    s0 = (s1 * s1); /* 0x241fa: vmul.f32 s0, s1, s1 */
    r0 = r1 + (0xc); /* 0x241fe: add.w r0, r1, #0xc */
    s4 = (s0 * s4); /* 0x24202: vmul.f32 s4, s0, s4 */
    s3 = (s0 * s3); /* 0x24206: vmul.f32 s3, s0, s3 */
    s0 = s0 - (s1 * s2); /* 0x2420a: vmls.f32 s0, s1, s2 */
    s2 = s21; /* 0x2420e: vmov.f32 s2, s21 */
    s4 = s4 - (s1 * s10); /* 0x24212: vmls.f32 s4, s1, s10 */
    s2 = -s2 + (s1 * s5); /* 0x24216: vnmls.f32 s2, s1, s5 */
    s5 = s21; /* 0x2421a: vmov.f32 s5, s21 */
    s3 = s3 + (s1 * s12); /* 0x2421e: vmla.f32 s3, s1, s12 */
    s5 = -s5 + (s1 * s13); /* 0x24222: vnmls.f32 s5, s1, s13 */
    s1 = (s0 - s8); /* 0x24226: vsub.f32 s1, s0, s8 */
    *(float *)(r1 + (0)) = s2; /* 0x2422a: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s7; /* 0x2422e: vstr s7, [r1, #4] */
    s0 = (s4 - s11); /* 0x24232: vsub.f32 s0, s4, s11 */
    s2 = (s3 + s9); /* 0x24236: vadd.f32 s2, s3, s9 */
    *(float *)(r1 + (8)) = s5; /* 0x2423a: vstr s5, [r1, #8] */
    *(float *)(r0 + (0)) = s1; /* 0x2423e: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s2; /* 0x24242: vstr s2, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x24246: vstr s0, [r0, #8] */
L2424a: r11 = (uintptr_t)((uint8_t *)state + 40); /* 0x2424a: ldr.w r11, [pc, #0x218] */
    s0 = 5.000000e-01f; /* 0x2424e: vmov.f32 s0, #5.000000e-01 */
    r9 = r11 + (0x20); /* 0x24252: add.w r9, r11, #0x20 */
    r0 = (uintptr_t)((uint8_t *)state + 136); /* 0x24256: ldr r0, [pc, #0x210] */
    s1 = (s6 * s0); /* 0x24258: vmul.f32 s1, s6, s0 */
    lr = r9 - (0x18); /* 0x2425c: sub.w lr, r9, #0x18 */
    r12 = r11 + (0x10); /* 0x24260: add.w r12, r11, #0x10 */
    *(float *)(lr + (0)) = s1; /* 0x24264: vstr s1, [lr] */
    s0 = *(float *)(r11 + (0)); /* 0x24268: vldr s0, [r11] */
    s6 = *(float *)(r11 + (4)); /* 0x2426c: vldr s6, [r11, #4] */
    r11 = r9 - (0x18); /* 0x24270: sub.w r11, r9, #0x18 */
    s0 = (s1 * s0); /* 0x24274: vmul.f32 s0, s1, s0 */
    s4 = *(float *)(r11 + (4)); /* 0x24278: vldr s4, [r11, #4] */
    r11 = r9 - (0x30); /* 0x2427c: sub.w r11, r9, #0x30 */
    s2 = *(float *)(r12 + (4)); /* 0x24280: vldr s2, [r12, #4] */
    s0 = s0 + (s4 * s6); /* 0x24284: vmla.f32 s0, s4, s6 */
    s3 = *(float *)(r11 + (0)); /* 0x24288: vldr s3, [r11] */
    r11 = r9 - (0x18); /* 0x2428c: sub.w r11, r9, #0x18 */
    r3 = r0 - (0x20); /* 0x24290: sub.w r3, r0, #0x20 */
    r2 = r0 + (0x10); /* 0x24294: add.w r2, r0, #0x10 */
    r1 = r0 - (0x10); /* 0x24298: sub.w r1, r0, #0x10 */
    s0 = s0 - (s2 * s3); /* 0x2429c: vmls.f32 s0, s2, s3 */
    r10 = r9 + (0x8); /* 0x242a0: add.w r10, r9, #0x8 */
    s5 = 6.000000e+00f; /* 0x242a4: vmov.f32 s5, #6.000000e+00 */
    *(float *)(r12 + (0)) = s0; /* 0x242a8: vstr s0, [r12] */
    *(float *)(r11 + (4)) = s1; /* 0x242ac: vstr s1, [r11, #4] */
    *(float *)(r12 + (4)) = s0; /* 0x242b0: vstr s0, [r12, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x242b4: vstr s0, [r0] */
    s2 = *(float *)(r3 + (0)); /* 0x242b8: vldr s2, [r3] */
    s10 = *(float *)(r3 + (4)); /* 0x242bc: vldr s10, [r3, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x242c0: vldr s4, [r0, #4] */
    s2 = (s0 * s2); /* 0x242c4: vmul.f32 s2, s0, s2 */
    s9 = *(float *)(r3 + (8)); /* 0x242c8: vldr s9, [r3, #8] */
    s3 = *(float *)(r0 + (8)); /* 0x242cc: vldr s3, [r0, #8] */
    s15 = *(float *)(r3 + (12)); /* 0x242d0: vldr s15, [r3, #12] */
    s2 = s2 + (s4 * s10); /* 0x242d4: vmla.f32 s2, s4, s10 */
    s14 = *(float *)(r0 + (12)); /* 0x242d8: vldr s14, [r0, #12] */
    s1 = *(float *)(r1 + (4)); /* 0x242dc: vldr s1, [r1, #4] */
    s7 = *(float *)(r2 + (4)); /* 0x242e0: vldr s7, [r2, #4] */
    s13 = *(float *)(r1 + (8)); /* 0x242e4: vldr s13, [r1, #8] */
    s6 = *(float *)(r2 + (8)); /* 0x242e8: vldr s6, [r2, #8] */
    s2 = s2 + (s3 * s9); /* 0x242ec: vmla.f32 s2, s3, s9 */
    s12 = *(float *)(r2 + (12)); /* 0x242f0: vldr s12, [r2, #12] */
    s11 = *(float *)(r1 + (12)); /* 0x242f4: vldr s11, [r1, #12] */
    s8 = *(float *)(r1 + (0)); /* 0x242f8: vldr s8, [r1] */
    s2 = s2 + (s14 * s15); /* 0x242fc: vmla.f32 s2, s14, s15 */
    s2 = s2 - (s7 * s1); /* 0x24300: vmls.f32 s2, s7, s1 */
    s2 = s2 - (s6 * s13); /* 0x24304: vmls.f32 s2, s6, s13 */
    s2 = s2 - (s12 * s11); /* 0x24308: vmls.f32 s2, s12, s11 */
    s1 = (s2 / s8); /* 0x2430c: vdiv.f32 s1, s2, s8 */
    *(float *)(r2 + (0)) = s1; /* 0x24310: vstr s1, [r2] */
    *(float *)(r0 + (12)) = s3; /* 0x24314: vstr s3, [r0, #12] */
    *(float *)(r0 + (8)) = s4; /* 0x24318: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x2431c: vstr s0, [r0, #4] */
    *(float *)(r2 + (12)) = s6; /* 0x24320: vstr s6, [r2, #12] */
    *(float *)(r2 + (8)) = s7; /* 0x24324: vstr s7, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x24328: vstr s1, [r2, #4] */
    r0 = r9 - (0x8); /* 0x2432c: sub.w r0, r9, #0x8 */
    *(float *)(r9 + (0)) = s1; /* 0x24330: vstr s1, [r9] */
    s0 = *(float *)(r0 + (0)); /* 0x24334: vldr s0, [r0] */
    s6 = *(float *)(r0 + (4)); /* 0x24338: vldr s6, [r0, #4] */
    s4 = *(float *)(r9 + (4)); /* 0x2433c: vldr s4, [r9, #4] */
    s0 = (s1 * s0); /* 0x24340: vmul.f32 s0, s1, s0 */
    flags_sub(r0, 0x24, &n, &z, &c, &v); r0 = r0 - (0x24); /* 0x24344: subs r0, #0x24 */
    s2 = *(float *)(r10 + (4)); /* 0x24346: vldr s2, [r10, #4] */
    s3 = *(float *)(r0 + (0)); /* 0x2434a: vldr s3, [r0] */
    s0 = s0 + (s4 * s6); /* 0x2434e: vmla.f32 s0, s4, s6 */
    s0 = s0 - (s2 * s3); /* 0x24352: vmls.f32 s0, s2, s3 */
    s3 = 3.000000e+00f; /* 0x24356: vmov.f32 s3, #3.000000e+00 */
    *(float *)(r10 + (0)) = s0; /* 0x2435a: vstr s0, [r10] */
    s2 = (s0 * s5); /* 0x2435e: vmul.f32 s2, s0, s5 */
    *(float *)(r9 + (4)) = s1; /* 0x24362: vstr s1, [r9, #4] */
    *(float *)(r10 + (4)) = s0; /* 0x24366: vstr s0, [r10, #4] */
    *(float *)(r4 + (36)) = s2; /* 0x2436a: vstr s2, [r4, #36] */
    s0 = *(float *)(r4 + (32)); /* 0x2436e: vldr s0, [r4, #32] */
    s16 = 0x0.0p+0f; /* 0x24372: vldr s16, [pc, #248] */
    s30 = 0x1.47ae140000000p-4f; /* 0x24376: vldr s30, [pc, #248] */
    s2 = (s2 - s0); /* 0x2437a: vsub.f32 s2, s2, s0 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x2437e: vcmpe.f32 s0, #0 */
    s4 = 2.000000e+00f; /* 0x24382: vmov.f32 s4, #2.000000e+00 */
    s26 = 1.000000e+00f; /* 0x24386: vmov.f32 s26, #1.000000e+00 */
    s1 = (s2 / s3); /* 0x2438a: vdiv.f32 s1, s2, s3 */
    s31 = 8.000000e+00f; /* 0x2438e: vmov.f32 s31, #8.000000e+00 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24392: vmrs APSR_nzcv, fpscr */
    s29 = s0; /* 0x24396: vmov.f32 s29, s0 */
    s25 = s0; /* 0x2439a: vmov.f32 s25, s0 */
    s29 = s29 + (s1 * s4); /* 0x2439e: vmla.f32 s29, s1, s4 */
    s25 = s25 + (s1 * s3); /* 0x243a2: vmla.f32 s25, s1, s3 */
    s28 = (s0 + s1); /* 0x243a6: vadd.f32 s28, s0, s1 */
    if (z || n != v) { goto L243c2; } /* 0x243aa: ble 0x243c2 */
    s1 = -8.000000e+00f; /* 0x243ac: vmov.f32 s1, #-8.000000e+00 */
    s0 = (s0 * s1); /* 0x243b0: vmul.f32 s0, s0, s1 */
    s0 = stock_drive_exp(s0); /* 0x243b4: bl 0x23ac8 */
    s0 = (s26 - s0); /* 0x243b8: vsub.f32 s0, s26, s0 */
    s27 = (s0 * s30); /* 0x243bc: vmul.f32 s27, s0, s30 */
    goto L243d6; /* 0x243c0: b 0x243d6 */
L243c2: s0 = (s0 * s31); /* 0x243c2: vmul.f32 s0, s0, s31 */
    s0 = stock_drive_exp(s0); /* 0x243c6: bl 0x23ac8 */
    s0 = (s26 - s0); /* 0x243ca: vsub.f32 s0, s26, s0 */
    s1 = -0x1.47ae140000000p-4f; /* 0x243ce: vldr s1, [pc, #164] */
    s27 = (s0 * s1); /* 0x243d2: vmul.f32 s27, s0, s1 */
L243d6: fn = (s28 < 0.0f); fz = (s28 == 0.0f); fv = (s28 != s28 || 0.0f != 0.0f); fc = !fn; /* 0x243d6: vcmpe.f32 s28, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x243da: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24482; } /* 0x243de: ble 0x24482 */
    s0 = -8.000000e+00f; /* 0x243e0: vmov.f32 s0, #-8.000000e+00 */
    s0 = (s28 * s0); /* 0x243e4: vmul.f32 s0, s28, s0 */
    s0 = stock_drive_exp(s0); /* 0x243e8: bl 0x23ac8 */
    goto L24478; /* 0x243ec: b 0x24478 */
L24478: s0 = (s26 - s0); /* 0x24478: vsub.f32 s0, s26, s0 */
    s28 = (s0 * s30); /* 0x2447c: vmul.f32 s28, s0, s30 */
    goto L24496; /* 0x24480: b 0x24496 */
L24482: s0 = (s28 * s31); /* 0x24482: vmul.f32 s0, s28, s31 */
    s0 = stock_drive_exp(s0); /* 0x24486: bl 0x23ac8 */
    s0 = (s26 - s0); /* 0x2448a: vsub.f32 s0, s26, s0 */
    s1 = -0x1.47ae140000000p-4f; /* 0x2448e: vldr s1, [pc, #-28] */
    s28 = (s0 * s1); /* 0x24492: vmul.f32 s28, s0, s1 */
L24496: fn = (s29 < 0.0f); fz = (s29 == 0.0f); fv = (s29 != s29 || 0.0f != 0.0f); fc = !fn; /* 0x24496: vcmpe.f32 s29, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2449a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L244b6; } /* 0x2449e: ble 0x244b6 */
    s0 = -8.000000e+00f; /* 0x244a0: vmov.f32 s0, #-8.000000e+00 */
    s0 = (s29 * s0); /* 0x244a4: vmul.f32 s0, s29, s0 */
    s0 = stock_drive_exp(s0); /* 0x244a8: bl 0x23ac8 */
    s0 = (s26 - s0); /* 0x244ac: vsub.f32 s0, s26, s0 */
    s29 = (s0 * s30); /* 0x244b0: vmul.f32 s29, s0, s30 */
    goto L244ca; /* 0x244b4: b 0x244ca */
L244b6: s0 = (s29 * s31); /* 0x244b6: vmul.f32 s0, s29, s31 */
    s0 = stock_drive_exp(s0); /* 0x244ba: bl 0x23ac8 */
    s0 = (s26 - s0); /* 0x244be: vsub.f32 s0, s26, s0 */
    s1 = -0x1.47ae140000000p-4f; /* 0x244c2: vldr s1, [pc, #-80] */
    s29 = (s0 * s1); /* 0x244c6: vmul.f32 s29, s0, s1 */
L244ca: fn = (s25 < 0.0f); fz = (s25 == 0.0f); fv = (s25 != s25 || 0.0f != 0.0f); fc = !fn; /* 0x244ca: vcmpe.f32 s25, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x244ce: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L244ea; } /* 0x244d2: ble 0x244ea */
    s0 = -8.000000e+00f; /* 0x244d4: vmov.f32 s0, #-8.000000e+00 */
    s0 = (s25 * s0); /* 0x244d8: vmul.f32 s0, s25, s0 */
    s0 = stock_drive_exp(s0); /* 0x244dc: bl 0x23ac8 */
    s0 = (s26 - s0); /* 0x244e0: vsub.f32 s0, s26, s0 */
    s25 = (s0 * s30); /* 0x244e4: vmul.f32 s25, s0, s30 */
    goto L244fe; /* 0x244e8: b 0x244fe */
L244ea: s0 = (s25 * s31); /* 0x244ea: vmul.f32 s0, s25, s31 */
    s0 = stock_drive_exp(s0); /* 0x244ee: bl 0x23ac8 */
    s0 = (s26 - s0); /* 0x244f2: vsub.f32 s0, s26, s0 */
    s1 = -0x1.47ae140000000p-4f; /* 0x244f6: vldr s1, [pc, #-132] */
    s25 = (s0 * s1); /* 0x244fa: vmul.f32 s25, s0, s1 */
L244fe: r1 = (uintptr_t)((uint8_t *)state + 288); /* 0x244fe: ldr r1, [pc, #0x1a0] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x24500: movs r2, #0x90 */
    r9 = r1; /* 0x24502: mov r9, r1 */
    r0 = r9 + (0x10); /* 0x24504: add.w r0, r9, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x24508: bl 0x238b2 */
    *(float *)(r9 + (12)) = s27; /* 0x2450c: vstr s27, [r9, #12] */
    *(float *)(r9 + (8)) = s28; /* 0x24510: vstr s28, [r9, #8] */
    r3 = (uintptr_t)((const uint8_t *)gain_scale_and_fir + 4); /* 0x24514: ldr r3, [pc, #0x18c] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x24516: movs r0, #0x27 */
    *(float *)(r9 + (4)) = s29; /* 0x24518: vstr s29, [r9, #4] */
    *(float *)(r9 + (0)) = s25; /* 0x2451c: vstr s25, [r9] */
L24520: r1 = r3 + (((uint32_t)r0 << 2)); /* 0x24520: add.w r1, r3, r0, lsl #2 */
    r2 = r9 + (((uint32_t)r0 << 2)); /* 0x24524: add.w r2, r9, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x24528: vldr s2, [r1] */
    s3 = *(float *)(r2 + (0)); /* 0x2452c: vldr s3, [r2] */
    s0 = *(float *)(r1 + (-4)); /* 0x24530: vldr s0, [r1, #-4] */
    s1 = *(float *)(r2 + (-4)); /* 0x24534: vldr s1, [r2, #-4] */
    s16 = s16 + (s2 * s3); /* 0x24538: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x2453c: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x2453e: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x24542: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L24520; } /* 0x24546: bgt 0x24520 */
    r1 = (uintptr_t)((uint8_t *)state + 192); /* 0x24548: ldr r1, [pc, #0x15c] */
    s0 = *(float *)(r4 + (36)); /* 0x2454a: vldr s0, [r4, #36] */
    r12 = r1 - (0x18); /* 0x2454e: sub.w r12, r1, #0x18 */
    r11 = (uintptr_t)((uint8_t *)state + 88); /* 0x24552: ldr.w r11, [pc, #0x158] */
    *(float *)(r4 + (32)) = s0; /* 0x24556: vstr s0, [r4, #32] */
    *(float *)(r1 + (0)) = s16; /* 0x2455a: vstr s16, [r1] */
    s0 = *(float *)(r12 + (0)); /* 0x2455e: vldr s0, [r12] */
    s5 = *(float *)(r12 + (4)); /* 0x24562: vldr s5, [r12, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x24566: vldr s3, [r1, #4] */
    s0 = (s16 * s0); /* 0x2456a: vmul.f32 s0, s16, s0 */
    s6 = *(float *)(r12 + (8)); /* 0x2456e: vldr s6, [r12, #8] */
    s4 = *(float *)(r1 + (8)); /* 0x24572: vldr s4, [r1, #8] */
    r0 = r1 + (0xc); /* 0x24576: add.w r0, r1, #0xc */
    s0 = s0 + (s3 * s5); /* 0x2457a: vmla.f32 s0, s3, s5 */
    r10 = r0 - (0x18); /* 0x2457e: sub.w r10, r0, #0x18 */
    s2 = *(float *)(r0 + (4)); /* 0x24582: vldr s2, [r0, #4] */
    s1 = *(float *)(r10 + (4)); /* 0x24586: vldr s1, [r10, #4] */
    s7 = *(float *)(r0 + (8)); /* 0x2458a: vldr s7, [r0, #8] */
    s8 = *(float *)(r10 + (8)); /* 0x2458e: vldr s8, [r10, #8] */
    s0 = s0 + (s4 * s6); /* 0x24592: vmla.f32 s0, s4, s6 */
    s9 = *(float *)(r10 + (0)); /* 0x24596: vldr s9, [r10] */
    r2 = r0 + (0x18); /* 0x2459a: add.w r2, r0, #0x18 */
    r9 = r0 + (0xc); /* 0x2459e: add.w r9, r0, #0xc */
    r3 = r0 + (0x24); /* 0x245a2: add.w r3, r0, #0x24 */
    r12 = r0 + (0x3c); /* 0x245a6: add.w r12, r0, #0x3c */
    s0 = s0 - (s2 * s1); /* 0x245aa: vmls.f32 s0, s2, s1 */
    r10 = r0 + (0x30); /* 0x245ae: add.w r10, r0, #0x30 */
    s4 = 0x1.9000000000000p+5f; /* 0x245b2: vldr s4, [pc, #252] */
    s0 = s0 - (s7 * s8); /* 0x245b6: vmls.f32 s0, s7, s8 */
    s1 = (s0 / s9); /* 0x245ba: vdiv.f32 s1, s0, s9 */
    *(float *)(r0 + (0)) = s1; /* 0x245be: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x245c2: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s16; /* 0x245c6: vstr s16, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x245ca: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x245ce: vstr s1, [r0, #4] */
    *(float *)(r2 + (0)) = s1; /* 0x245d2: vstr s1, [r2] */
    s0 = *(float *)(r9 + (0)); /* 0x245d6: vldr s0, [r9] */
    s9 = *(float *)(r9 + (4)); /* 0x245da: vldr s9, [r9, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x245de: vldr s3, [r2, #4] */
    s0 = (s1 * s0); /* 0x245e2: vmul.f32 s0, s1, s0 */
    s10 = *(float *)(r9 + (8)); /* 0x245e6: vldr s10, [r9, #8] */
    s8 = *(float *)(r2 + (8)); /* 0x245ea: vldr s8, [r2, #8] */
    s7 = *(float *)(r11 + (0)); /* 0x245ee: vldr s7, [r11] */
    s0 = s0 + (s3 * s9); /* 0x245f2: vmla.f32 s0, s3, s9 */
    s2 = *(float *)(r3 + (4)); /* 0x245f6: vldr s2, [r3, #4] */
    s6 = *(float *)(r11 + (4)); /* 0x245fa: vldr s6, [r11, #4] */
    s5 = *(float *)(r3 + (8)); /* 0x245fe: vldr s5, [r3, #8] */
    flags_add(r0, 0x48, &n, &z, &c, &v); r0 = r0 + (0x48); /* 0x24602: adds r0, #0x48 */
    r1 = r11 + (0x8); /* 0x24604: add.w r1, r11, #0x8 */
    s0 = s0 + (s8 * s10); /* 0x24608: vmla.f32 s0, s8, s10 */
    s0 = s0 - (s2 * s7); /* 0x2460c: vmls.f32 s0, s2, s7 */
    s0 = s0 - (s5 * s6); /* 0x24610: vmls.f32 s0, s5, s6 */
    *(float *)(r3 + (0)) = s0; /* 0x24614: vstr s0, [r3] */
    *(float *)(r2 + (8)) = s3; /* 0x24618: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x2461c: vstr s1, [r2, #4] */
    *(float *)(r3 + (8)) = s2; /* 0x24620: vstr s2, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x24624: vstr s0, [r3, #4] */
    *(float *)(r12 + (0)) = s0; /* 0x24628: vstr s0, [r12] */
    s1 = *(float *)(r10 + (0)); /* 0x2462c: vldr s1, [r10] */
    s10 = *(float *)(r10 + (4)); /* 0x24630: vldr s10, [r10, #4] */
    s3 = *(float *)(r12 + (4)); /* 0x24634: vldr s3, [r12, #4] */
    s1 = (s0 * s1); /* 0x24638: vmul.f32 s1, s0, s1 */
    s7 = *(float *)(r10 + (8)); /* 0x2463c: vldr s7, [r10, #8] */
    s6 = *(float *)(r12 + (8)); /* 0x24640: vldr s6, [r12, #8] */
    s5 = *(float *)(r1 + (0)); /* 0x24644: vldr s5, [r1] */
    s1 = s1 + (s3 * s10); /* 0x24648: vmla.f32 s1, s3, s10 */
    s2 = *(float *)(r0 + (4)); /* 0x2464c: vldr s2, [r0, #4] */
    s9 = *(float *)(r1 + (4)); /* 0x24650: vldr s9, [r1, #4] */
    s8 = *(float *)(r0 + (8)); /* 0x24654: vldr s8, [r0, #8] */
    s1 = s1 + (s6 * s7); /* 0x24658: vmla.f32 s1, s6, s7 */
    s1 = s1 - (s2 * s5); /* 0x2465c: vmls.f32 s1, s2, s5 */
    s1 = s1 - (s8 * s9); /* 0x24660: vmls.f32 s1, s8, s9 */
    *(float *)(r0 + (0)) = s1; /* 0x24664: vstr s1, [r0] */
    *(float *)(r12 + (8)) = s3; /* 0x24668: vstr s3, [r12, #8] */
    *(float *)(r12 + (4)) = s0; /* 0x2466c: vstr s0, [r12, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x24670: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x24674: vstr s1, [r0, #4] */
    s0 = (s1 * s4); /* 0x24678: vmul.f32 s0, s1, s4 */
    s1 = *(float *)(r4 + (20)); /* 0x2467c: vldr s1, [r4, #20] */
    s0 = (s0 * s1); /* 0x24680: vmul.f32 s0, s0, s1 */
    *(float *)(r6 + (0)) = s0; /* 0x24684: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x24688: vstr s0, [r6, #4] */
L2468c: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x2468c: adds r5, r5, #0x2 */
    flags_sub(r5, r7, &n, &z, &c, &v); /* 0x2468e: cmp r5, r7 */
    if (n != v) { goto L24068; } /* 0x24690: blt.w 0x24068 */
    ; /* 0x24694: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x2469a: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
