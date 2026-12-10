/* C transcription of ChoruiumB. Stock FX1 SHA-256: 88d43b5ae38dad78b0090f9cea862c21724c04eea561a7b111e71578e220de13 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[704];

#include "../stock_lfo.h"
static const float knob_curve[] = {
    0x1.0101020000000p-8f,
};
static const float rate_curve[] = {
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

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23e24: push {r4, r5, r6, lr} */
    r2 = *(uint16_t *)(r0 + (0)); /* 0x23e26: ldrh r2, [r0] */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23e28: ldr r1, [pc, #0x158] */
    s0 = from_bits(r2); /* 0x23e2a: vmov s0, r2 */
    s1 = *(float *)(r1 + (0)); /* 0x23e2e: vldr s1, [r1] */
    s0 = (float)to_bits(s0); /* 0x23e32: vcvt.f32.u32 s0, s0 */
    s2 = 0x1.6666660000000p-1f; /* 0x23e36: vldr s2, [pc, #336] */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x23e3a: ldr r5, [pc, #0x150] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23e3c: movs r4, #0x0 */
    s0 = (s0 * s1); /* 0x23e3e: vmul.f32 s0, s0, s1 */
    s0 = (s0 * s2); /* 0x23e42: vmul.f32 s0, s0, s2 */
    *(float *)(r5 + (20)) = s0; /* 0x23e46: vstr s0, [r5, #20] */
    r2 = *(uint16_t *)(r0 + (0x2)); /* 0x23e4a: ldrh r2, [r0, #0x2] */
    s0 = from_bits(r2); /* 0x23e4c: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x23e50: vcvt.f32.u32 s0, s0 */
    *(float *)(r5 + (28)) = s0; /* 0x23e54: vstr s0, [r5, #28] */
    r2 = *(uint16_t *)(r0 + (0x4)); /* 0x23e58: ldrh r2, [r0, #0x4] */
    s0 = from_bits(r2); /* 0x23e5a: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x23e5e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23e62: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (36)) = s0; /* 0x23e66: vstr s0, [r5, #36] */
    r2 = *(uint16_t *)(r0 + (0x6)); /* 0x23e6a: ldrh r2, [r0, #0x6] */
    s1 = 0x0.0p+0f; /* 0x23e6c: vldr s1, [pc, #288] */
    s0 = from_bits(r2); /* 0x23e70: vmov s0, r2 */
    r1 = r5 + (0x30); /* 0x23e74: add.w r1, r5, #0x30 */
    r0 = r1 + (0x8); /* 0x23e78: add.w r0, r1, #0x8 */
    s0 = (float)to_bits(s0); /* 0x23e7c: vcvt.f32.u32 s0, s0 */
    *(float *)(r5 + (44)) = s0; /* 0x23e80: vstr s0, [r5, #44] */
    *(AliasWord *)(r5 + (0)) = r4; /* 0x23e84: str r4, [r5] */
    *(float *)(r5 + (8)) = s1; /* 0x23e86: vstr s1, [r5, #8] */
    *(AliasWord *)(r1 + (0)) = r4; /* 0x23e8a: str r4, [r1] */
    *(AliasWord *)(r1 + (0x4)) = r4; /* 0x23e8c: str r4, [r1, #0x4] */
    r1 = 0x960; /* 0x23e8e: mov.w r1, #0x960 */
    *(AliasWord *)(r0 + (0)) = r4; /* 0x23e92: str r4, [r0] */
    *(AliasWord *)(r0 + (0x4)) = r4; /* 0x23e94: str r4, [r0, #0x4] */
    r0 = (uintptr_t)((uint8_t *)state + 88); /* 0x23e96: ldr r0, [pc, #0xfc] */
    memset((void*)r0, 0, r1); /* 0x23e98: bl 0x238b2 */
    r0 = (uintptr_t)((uint8_t *)state + 2136); /* 0x23e9c: ldr r0, [pc, #0xf8] */
    *(AliasWord *)(r5 + (0x48)) = r4; /* 0x23e9e: str r4, [r5, #0x48] */
    *(AliasWord *)(r5 + (0x4c)) = r4; /* 0x23ea0: str r4, [r5, #0x4c] */
    r2 = r0 + (0x160); /* 0x23ea2: add.w r2, r0, #0x160 */
    *(AliasWord *)(r5 + (0x50)) = r4; /* 0x23ea6: str r4, [r5, #0x50] */
    r3 = r0 + (0x170); /* 0x23ea8: add.w r3, r0, #0x170 */
    *(AliasWord *)(r5 + (0x54)) = r4; /* 0x23eac: str r4, [r5, #0x54] */
    flags_add(r5, 0x40, &n, &z, &c, &v); r5 = r5 + (0x40); /* 0x23eae: adds r5, #0x40 */
    *(AliasWord *)(r0 + (0x17c)) = r4; /* 0x23eb0: str.w r4, [r0, #0x17c] */
    r1 = r0 + (0x19c); /* 0x23eb4: add.w r1, r0, #0x19c */
    *(AliasWord *)(r0 + (0x180)) = r4; /* 0x23eb8: str.w r4, [r0, #0x180] */
    r12 = r0 + (0x1ac); /* 0x23ebc: add.w r12, r0, #0x1ac */
    *(AliasWord *)(r0 + (0x184)) = r4; /* 0x23ec0: str.w r4, [r0, #0x184] */
    *(AliasWord *)(r0 + (0x188)) = r4; /* 0x23ec4: str.w r4, [r0, #0x188] */
    *(AliasWord *)(r0 + (0x18c)) = r4; /* 0x23ec8: str.w r4, [r0, #0x18c] */
    *(AliasWord *)(r0 + (0x190)) = r4; /* 0x23ecc: str.w r4, [r0, #0x190] */
    *(AliasWord *)(r0 + (0x194)) = r4; /* 0x23ed0: str.w r4, [r0, #0x194] */
    *(AliasWord *)(r0 + (0x198)) = r4; /* 0x23ed4: str.w r4, [r0, #0x198] */
    *(AliasWord *)(r0 + (0x1b8)) = r4; /* 0x23ed8: str.w r4, [r0, #0x1b8] */
    *(AliasWord *)(r0 + (0x1bc)) = r4; /* 0x23edc: str.w r4, [r0, #0x1bc] */
    *(AliasWord *)(r0 + (0x1c0)) = r4; /* 0x23ee0: str.w r4, [r0, #0x1c0] */
    *(AliasWord *)(r0 + (0x1c4)) = r4; /* 0x23ee4: str.w r4, [r0, #0x1c4] */
    *(AliasWord *)(r0 + (0x1c8)) = r4; /* 0x23ee8: str.w r4, [r0, #0x1c8] */
    *(AliasWord *)(r0 + (0x1cc)) = r4; /* 0x23eec: str.w r4, [r0, #0x1cc] */
    *(AliasWord *)(r0 + (0x1d0)) = r4; /* 0x23ef0: str.w r4, [r0, #0x1d0] */
    *(AliasWord *)(r0 + (0x1d4)) = r4; /* 0x23ef4: str.w r4, [r0, #0x1d4] */
    *(AliasWord *)(r0 + (0x1d8)) = r4; /* 0x23ef8: str.w r4, [r0, #0x1d8] */
    *(AliasWord *)(r0 + (0x1dc)) = r4; /* 0x23efc: str.w r4, [r0, #0x1dc] */
    *(AliasWord *)(r0 + (0x1e0)) = r4; /* 0x23f00: str.w r4, [r0, #0x1e0] */
    *(AliasWord *)(r0 + (0x1e4)) = r4; /* 0x23f04: str.w r4, [r0, #0x1e4] */
    *(AliasWord *)(r0 + (0x1e8)) = r4; /* 0x23f08: str.w r4, [r0, #0x1e8] */
    *(AliasWord *)(r0 + (0x1ec)) = r4; /* 0x23f0c: str.w r4, [r0, #0x1ec] */
    s5 = 0x1.ff45860000000p-1f; /* 0x23f10: vldr s5, [pc, #156] */
    *(AliasWord *)(r0 + (0x1f0)) = r4; /* 0x23f14: str.w r4, [r0, #0x1f0] */
    s6 = -0x1.ff45860000000p-1f; /* 0x23f18: vldr s6, [pc, #152] */
    *(AliasWord *)(r0 + (0x1f4)) = r4; /* 0x23f1c: str.w r4, [r0, #0x1f4] */
    r0 = r5 - (0x34); /* 0x23f20: sub.w r0, r5, #0x34 */
    s7 = -0x1.fe8b0a0000000p-1f; /* 0x23f24: vldr s7, [pc, #144] */
    *(float *)(r5 + (0)) = s5; /* 0x23f28: vstr s5, [r5] */
    s1 = 0x1.6fdaea0000000p-5f; /* 0x23f2c: vldr s1, [pc, #108] */
    *(float *)(r5 + (4)) = s6; /* 0x23f30: vstr s6, [r5, #4] */
    s0 = 0x1.13e42e0000000p-3f; /* 0x23f34: vldr s0, [pc, #104] */
    *(float *)(r0 + (0)) = s7; /* 0x23f38: vstr s7, [r0] */
    *(float *)(r2 + (0)) = s1; /* 0x23f3c: vstr s1, [r2] */
    *(float *)(r2 + (4)) = s0; /* 0x23f40: vstr s0, [r2, #4] */
    s2 = -0x1.3ad9180000000p+0f; /* 0x23f44: vldr s2, [pc, #92] */
    *(float *)(r2 + (8)) = s0; /* 0x23f48: vstr s0, [r2, #8] */
    s3 = 0x1.7d523e0000000p-1f; /* 0x23f4c: vldr s3, [pc, #88] */
    *(float *)(r2 + (12)) = s1; /* 0x23f50: vstr s1, [r2, #12] */
    s4 = -0x1.3eca5e0000000p-3f; /* 0x23f54: vldr s4, [pc, #84] */
    *(float *)(r3 + (0)) = s2; /* 0x23f58: vstr s2, [r3] */
    *(float *)(r3 + (4)) = s3; /* 0x23f5c: vstr s3, [r3, #4] */
    *(float *)(r3 + (8)) = s4; /* 0x23f60: vstr s4, [r3, #8] */
    *(float *)(r1 + (0)) = s1; /* 0x23f64: vstr s1, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x23f68: vstr s0, [r1, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x23f6c: vstr s0, [r1, #8] */
    *(float *)(r1 + (12)) = s1; /* 0x23f70: vstr s1, [r1, #12] */
    *(float *)(r12 + (0)) = s2; /* 0x23f74: vstr s2, [r12] */
    *(float *)(r12 + (4)) = s3; /* 0x23f78: vstr s3, [r12, #4] */
    *(float *)(r12 + (8)) = s4; /* 0x23f7c: vstr s4, [r12, #8] */
    return; /* 0x23f80: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23fbc: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r9 = r1; /* 0x23fc0: mov r9, r1 */
    ; /* 0x23fc2: vpush {d8, d9, d10, d11, d12, d13} */
    r10 = (uintptr_t)on; r3 = (uintptr_t)tap;
    r1 = *(uint16_t *)(r2 + (0)); /* 0x23fca: ldrh r1, [r2] */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23fcc: ldr r0, [pc, #0x3f4] */
    s2 = 0x1.6666660000000p-1f; /* 0x23fce: vldr s2, [pc, #1016] */
    s0 = from_bits(r1); /* 0x23fd2: vmov s0, r1 */
    s1 = *(float *)(r0 + (0)); /* 0x23fd6: vldr s1, [r0] */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x23fda: ldr r5, [pc, #0x3f0] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23fdc: movs r4, #0x0 */
    s0 = (float)to_bits(s0); /* 0x23fde: vcvt.f32.u32 s0, s0 */
    s21 = 5.000000e-01f; /* 0x23fe2: vmov.f32 s21, #5.000000e-01 */
    s17 = 1.000000e+00f; /* 0x23fe6: vmov.f32 s17, #1.000000e+00 */
    s0 = (s0 * s1); /* 0x23fea: vmul.f32 s0, s0, s1 */
    s3 = (s0 * s2); /* 0x23fee: vmul.f32 s3, s0, s2 */
    s2 = s1; /* 0x23ff2: vmov.f32 s2, s1 */
    *(float *)(r5 + (16)) = s3; /* 0x23ff6: vstr s3, [r5, #16] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x23ffa: ldrh r1, [r2, #0x2] */
    s0 = from_bits(r1); /* 0x23ffc: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x24000: vcvt.f32.u32 s0, s0 */
    *(float *)(r5 + (24)) = s0; /* 0x24004: vstr s0, [r5, #24] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x24008: ldrh r1, [r2, #0x4] */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x2400a: vcvt.s32.f32 s0, s0 */
    s1 = from_bits(r1); /* 0x2400e: vmov s1, r1 */
    s1 = (float)to_bits(s1); /* 0x24012: vcvt.f32.u32 s1, s1 */
    s2 = (s1 * s2); /* 0x24016: vmul.f32 s2, s1, s2 */
    *(float *)(r5 + (32)) = s2; /* 0x2401a: vstr s2, [r5, #32] */
    r0 = *(uint16_t *)(r2 + (0x6)); /* 0x2401e: ldrh r0, [r2, #0x6] */
    s1 = from_bits(r0); /* 0x24020: vmov s1, r0 */
    r0 = to_bits(s0); /* 0x24024: vmov r0, s0 */
    s1 = (float)to_bits(s1); /* 0x24028: vcvt.f32.u32 s1, s1 */
    *(float *)(r5 + (40)) = s1; /* 0x2402c: vstr s1, [r5, #40] */
    s1 = from_bits((uint32_t)truncate_signed(s1)); /* 0x24030: vcvt.s32.f32 s1, s1 */
    r2 = *(uint16_t *)(r3 + (0)); /* 0x24034: ldrh r2, [r3] */
    r1 = to_bits(s1); /* 0x24036: vmov r1, s1 */
    flags_sub(r1, 0x1, &n, &z, &c, &v); /* 0x2403a: cmp r1, #0x1 */
    if (z) { goto L24436; } /* 0x2403c: beq.w 0x24436 */
    r1 = (uintptr_t)((const uint8_t *)rate_curve + 0); /* 0x24040: ldr r1, [pc, #0x38c] */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x24042: add.w r0, r1, r0, lsl #2 */
    s4 = 0x1.d6cb720000000p-13f; /* 0x24046: vldr s4, [pc, #908] */
    s0 = 0x1.305a240000000p-19f; /* 0x2404a: vldr s0, [pc, #908] */
    s1 = *(float *)(r0 + (0)); /* 0x2404e: vldr s1, [r0] */
    s0 = s0 + (s1 * s4); /* 0x24052: vmla.f32 s0, s1, s4 */
    ; /* 0x24056: nop  */
L24058: flags_sub(r9, 0x0, &n, &z, &c, &v); /* 0x24058: cmp.w r9, #0x0 */
    s1 = 0x1.db8cda0000000p-13f; /* 0x2405c: vldr s1, [pc, #892] */
    *(float *)(r5 + (4)) = s0; /* 0x24060: vstr s0, [r5, #4] */
    s6 = *(float *)(r5 + (20)); /* 0x24064: vldr s6, [r5, #20] */
    s5 = *(float *)(r5 + (8)); /* 0x24068: vldr s5, [r5, #8] */
    s4 = *(float *)(r5 + (36)); /* 0x2406c: vldr s4, [r5, #36] */
    s3 = (s3 - s6); /* 0x24070: vsub.f32 s3, s3, s6 */
    s0 = (s0 - s5); /* 0x24074: vsub.f32 s0, s0, s5 */
    s2 = (s2 - s4); /* 0x24078: vsub.f32 s2, s2, s4 */
    s20 = (s3 * s1); /* 0x2407c: vmul.f32 s20, s3, s1 */
    s19 = (s0 * s1); /* 0x24080: vmul.f32 s19, s0, s1 */
    s18 = (s2 * s1); /* 0x24084: vmul.f32 s18, s2, s1 */
    ; /* 0x24088: ittt le */
    ; /* 0x2408a: vpople {d8, d9, d10, d11, d12, d13} */
    if (z || n != v) { return; } /* 0x24090: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s25 = 0x1.921fb60000000p+2f; /* 0x24094: vldr s25, [pc, #840] */
    s26 = 0x1.45f3060000000p-1f; /* 0x24098: vldr s26, [pc, #840] */
    s22 = 1.000000e+01f; /* 0x2409c: vmov.f32 s22, #1.000000e+01 */
    s23 = 0x1.6c00000000000p+6f; /* 0x240a0: vldr s23, [pc, #836] */
    s24 = 0x1.2000000000000p+7f; /* 0x240a4: vldr s24, [pc, #836] */
    r11 = (uintptr_t)((uint8_t *)state + 2532); /* 0x240a8: ldr.w r11, [pc, #0x344] */
    r6 = 0x0; z = (r6 == 0); n = ((int32_t)r6 < 0); /* 0x240ac: movs r6, #0x0 */
    r7 = r11 - (0x4dc); /* 0x240ae: subw r7, r11, #0x4dc */
    ; /* 0x240b2: nop  */
L240b4: r0 = *(uint8_t *)(r10 + (0)); /* 0x240b4: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x240b8: cmp r0, #0x0 */
    if (z) { goto L24424; } /* 0x240ba: beq.w 0x24424 */
    s0 = *(float *)(r5 + (20)); /* 0x240be: vldr s0, [r5, #20] */
    r0 = (uintptr_t)data;
    r1 = (uintptr_t)((uint8_t *)state + 72); /* 0x240c4: ldr r1, [pc, #0x32c] */
    s0 = (s0 + s20); /* 0x240c6: vadd.f32 s0, s0, s20 */
    r8 = r0 + (((uint32_t)r4 << 2)); /* 0x240ca: add.w r8, r0, r4, lsl #2 */
    r2 = r1 - (0x8); /* 0x240ce: sub.w r2, r1, #0x8 */
    s16 = *(float *)(r8 + (0)); /* 0x240d2: vldr s16, [r8] */
    *(float *)(r5 + (20)) = s0; /* 0x240d6: vstr s0, [r5, #20] */
    s0 = *(float *)(r5 + (8)); /* 0x240da: vldr s0, [r5, #8] */
    r0 = r1 + (0x8); /* 0x240de: add.w r0, r1, #0x8 */
    s2 = (s0 + s19); /* 0x240e2: vadd.f32 s2, s0, s19 */
    *(float *)(r5 + (8)) = s2; /* 0x240e6: vstr s2, [r5, #8] */
    s0 = *(float *)(r5 + (36)); /* 0x240ea: vldr s0, [r5, #36] */
    s27 = (s17 / s2); /* 0x240ee: vdiv.f32 s27, s17, s2 */
    s0 = (s0 + s18); /* 0x240f2: vadd.f32 s0, s0, s18 */
    *(float *)(r5 + (36)) = s0; /* 0x240f6: vstr s0, [r5, #36] */
    *(float *)(r1 + (0)) = s16; /* 0x240fa: vstr s16, [r1] */
    s0 = *(float *)(r2 + (0)); /* 0x240fe: vldr s0, [r2] */
    s5 = *(float *)(r2 + (4)); /* 0x24102: vldr s5, [r2, #4] */
    s4 = *(float *)(r1 + (4)); /* 0x24106: vldr s4, [r1, #4] */
    s0 = (s16 * s0); /* 0x2410a: vmul.f32 s0, s16, s0 */
    r2 = r0 - (0x44); /* 0x2410e: sub.w r2, r0, #0x44 */
    s1 = *(float *)(r0 + (4)); /* 0x24112: vldr s1, [r0, #4] */
    s3 = *(float *)(r2 + (0)); /* 0x24116: vldr s3, [r2] */
    s0 = s0 + (s4 * s5); /* 0x2411a: vmla.f32 s0, s4, s5 */
    s0 = s0 - (s1 * s3); /* 0x2411e: vmls.f32 s0, s1, s3 */
    *(float *)(r0 + (0)) = s0; /* 0x24122: vstr s0, [r0] */
    *(float *)(r1 + (4)) = s16; /* 0x24126: vstr s16, [r1, #4] */
    *(float *)(r0 + (4)) = s0; /* 0x2412a: vstr s0, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 2516); /* 0x2412e: ldr r0, [pc, #0x2c8] */
    r1 = r0 - (0x1c); /* 0x24130: sub.w r1, r0, #0x1c */
    *(float *)(r0 + (0)) = s0; /* 0x24134: vstr s0, [r0] */
    s1 = *(float *)(r1 + (0)); /* 0x24138: vldr s1, [r1] */
    s14 = *(float *)(r1 + (4)); /* 0x2413c: vldr s14, [r1, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x24140: vldr s4, [r0, #4] */
    s1 = (s0 * s1); /* 0x24144: vmul.f32 s1, s0, s1 */
    s13 = *(float *)(r1 + (8)); /* 0x24148: vldr s13, [r1, #8] */
    s5 = *(float *)(r0 + (8)); /* 0x2414c: vldr s5, [r0, #8] */
    s12 = *(float *)(r1 + (12)); /* 0x24150: vldr s12, [r1, #12] */
    s1 = s1 + (s4 * s14); /* 0x24154: vmla.f32 s1, s4, s14 */
    s11 = *(float *)(r0 + (12)); /* 0x24158: vldr s11, [r0, #12] */
    r2 = r0 - (0xc); /* 0x2415c: sub.w r2, r0, #0xc */
    s6 = *(float *)(r11 + (4)); /* 0x24160: vldr s6, [r11, #4] */
    s10 = *(float *)(r2 + (0)); /* 0x24164: vldr s10, [r2] */
    s8 = *(float *)(r2 + (4)); /* 0x24168: vldr s8, [r2, #4] */
    s1 = s1 + (s5 * s13); /* 0x2416c: vmla.f32 s1, s5, s13 */
    s3 = *(float *)(r11 + (8)); /* 0x24170: vldr s3, [r11, #8] */
    s7 = *(float *)(r2 + (8)); /* 0x24174: vldr s7, [r2, #8] */
    s9 = *(float *)(r11 + (12)); /* 0x24178: vldr s9, [r11, #12] */
    s1 = s1 + (s11 * s12); /* 0x2417c: vmla.f32 s1, s11, s12 */
    s1 = s1 - (s6 * s10); /* 0x24180: vmls.f32 s1, s6, s10 */
    s1 = s1 - (s3 * s8); /* 0x24184: vmls.f32 s1, s3, s8 */
    s1 = s1 - (s9 * s7); /* 0x24188: vmls.f32 s1, s9, s7 */
    *(float *)(r11 + (0)) = s1; /* 0x2418c: vstr s1, [r11] */
    *(float *)(r0 + (12)) = s5; /* 0x24190: vstr s5, [r0, #12] */
    *(float *)(r0 + (8)) = s4; /* 0x24194: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x24198: vstr s0, [r0, #4] */
    *(float *)(r11 + (12)) = s3; /* 0x2419c: vstr s3, [r11, #12] */
    *(float *)(r11 + (8)) = s6; /* 0x241a0: vstr s6, [r11, #8] */
    *(float *)(r11 + (4)) = s1; /* 0x241a4: vstr s1, [r11, #4] */
    s0 = *(float *)(r5 + (0)); /* 0x241a8: vldr s0, [r5] */
    s1 = (s2 * s25); /* 0x241ac: vmul.f32 s1, s2, s25 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x241b0: vcvt.f32.s32 s0, s0 */
    s0 = (s1 * s0); /* 0x241b4: vmul.f32 s0, s1, s0 */
    s0 = stock_lfo(s0, false); /* 0x241b8: bl 0x23b18 */
    s0 = stock_lfo_asin(s0); /* 0x241bc: bl 0x239ec */
    r0 = *(AliasWord *)(r5 + (0)); /* 0x241c0: ldr r0, [r5] */
    s0 = (s0 * s26); /* 0x241c2: vmul.f32 s0, s0, s26 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x241c6: adds r0, r0, #0x1 */
    *(AliasWord *)(r5 + (0)) = r0; /* 0x241c8: str r0, [r5] */
    s1 = from_bits(r0); /* 0x241ca: vmov s1, r0 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x241ce: vcvt.f32.s32 s1, s1 */
    fn = (s1 < s27); fz = (s1 == s27); fv = (s1 != s1 || s27 != s27); fc = !fn; /* 0x241d2: vcmpe.f32 s1, s27 */
    n = fn; z = fz; c = fc; v = fv; /* 0x241d6: vmrs APSR_nzcv, fpscr */
    s1 = -(s0); /* 0x241da: vneg.f32 s1, s0 */
    ; /* 0x241de: it ge */
    if (n == v) { *(AliasWord *)(r5 + (0)) = r6; } /* 0x241e0: strge r6, [r5] */
    s2 = *(float *)(r5 + (20)); /* 0x241e2: vldr s2, [r5, #20] */
    s0 = (s0 + s17); /* 0x241e6: vadd.f32 s0, s0, s17 */
    s3 = (s1 + s17); /* 0x241ea: vadd.f32 s3, s1, s17 */
    r0 = (uintptr_t)((uint8_t *)state + 48); /* 0x241ee: ldr r0, [pc, #0x20c] */
    r1 = (uintptr_t)((uint8_t *)state + 88); /* 0x241f0: ldr r1, [pc, #0x20c] */
    s1 = (s0 * s21); /* 0x241f2: vmul.f32 s1, s0, s21 */
    s0 = (s3 * s21); /* 0x241f6: vmul.f32 s0, s3, s21 */
    r3 = *(AliasWord *)(r0 + (0)); /* 0x241fa: ldr r3, [r0] */
    s1 = (s23 * s1); /* 0x241fc: vmul.f32 s1, s23, s1 */
    s3 = (s23 * s0); /* 0x24200: vmul.f32 s3, s23, s0 */
    s0 = s22; /* 0x24204: vmov.f32 s0, s22 */
    r12 = r1 + (((uint32_t)r3 << 2)); /* 0x24208: add.w r12, r1, r3, lsl #2 */
    s0 = s0 + (s1 * s2); /* 0x2420c: vmla.f32 s0, s1, s2 */
    s1 = s22; /* 0x24210: vmov.f32 s1, s22 */
    flags_add(r3, 0x1, &n, &z, &c, &v); r3 = r3 + (0x1); /* 0x24214: adds r3, r3, #0x1 */
    s1 = s1 + (s3 * s2); /* 0x24216: vmla.f32 s1, s3, s2 */
    flags_sub(r3, 0x12c, &n, &z, &c, &v); /* 0x2421a: cmp.w r3, #0x12c */
    s2 = (s0 + s24); /* 0x2421e: vadd.f32 s2, s0, s24 */
    s0 = *(float *)(r11 + (0)); /* 0x24222: vldr s0, [r11] */
    s1 = (s1 + s24); /* 0x24226: vadd.f32 s1, s1, s24 */
    s3 = from_bits((uint32_t)truncate_signed(s2)); /* 0x2422a: vcvt.s32.f32 s3, s2 */
    *(float *)(r12 + (0)) = s0; /* 0x2422e: vstr s0, [r12] */
    *(AliasWord *)(r0 + (0)) = r3; /* 0x24232: str r3, [r0] */
    r2 = to_bits(s3); /* 0x24234: vmov r2, s3 */
    s3 = from_bits(r2); /* 0x24238: vmov s3, r2 */
    s3 = (float)(int32_t)to_bits(s3); /* 0x2423c: vcvt.f32.s32 s3, s3 */
    s2 = (s2 - s3); /* 0x24240: vsub.f32 s2, s2, s3 */
    ; /* 0x24244: it ge */
    if (n == v) { *(AliasWord *)(r0 + (0)) = r6; } /* 0x24246: strge r6, [r0] */
    r3 = (uintptr_t)((uint8_t *)state + 56); /* 0x24248: ldr r3, [pc, #0x1b8] */
    r12 = *(AliasWord *)(r0 + (0)); /* 0x2424a: ldr.w r12, [r0] */
    flags_sub(r12, r2, &n, &z, &c, &v); r2 = r12 - (r2); /* 0x2424e: subs.w r2, r12, r2 */
    *(AliasWord *)(r3 + (0)) = r2; /* 0x24252: str r2, [r3] */
    ; /* 0x24254: itt mi */
    if (n) { r2 = r2 + (0x12c); } /* 0x24256: addmi.w r2, r2, #0x12c */
    if (n) { *(AliasWord *)(r3 + (0)) = r2; } /* 0x2425a: strmi r2, [r3] */
    r12 = r1 + (((uint32_t)r2 << 2)); /* 0x2425c: add.w r12, r1, r2, lsl #2 */
    flags_sub(r2, 0x1, &n, &z, &c, &v); r2 = r2 - (0x1); /* 0x24260: subs r2, r2, #0x1 */
    s3 = *(float *)(r12 + (0)); /* 0x24262: vldr s3, [r12] */
    *(AliasWord *)(r3 + (0)) = r2; /* 0x24266: str r2, [r3] */
    ; /* 0x24268: itt mi */
    if (n) { r2 = r2 + (0x12c); } /* 0x2426a: addmi.w r2, r2, #0x12c */
    if (n) { *(AliasWord *)(r3 + (0)) = r2; } /* 0x2426e: strmi r2, [r3] */
    r1 = r1 + (((uint32_t)r2 << 2)); /* 0x24270: add.w r1, r1, r2, lsl #2 */
    r2 = *(AliasWord *)(r0 + (0x4)); /* 0x24274: ldr r2, [r0, #0x4] */
    s5 = (s17 - s2); /* 0x24276: vsub.f32 s5, s17, s2 */
    s4 = *(float *)(r1 + (0)); /* 0x2427a: vldr s4, [r1] */
    r12 = r7 + (((uint32_t)r2 << 2)); /* 0x2427e: add.w r12, r7, r2, lsl #2 */
    flags_add(r2, 0x1, &n, &z, &c, &v); r2 = r2 + (0x1); /* 0x24282: adds r2, r2, #0x1 */
    s2 = (s4 * s2); /* 0x24284: vmul.f32 s2, s4, s2 */
    *(float *)(r12 + (0)) = s0; /* 0x24288: vstr s0, [r12] */
    flags_sub(r2, 0x12c, &n, &z, &c, &v); /* 0x2428c: cmp.w r2, #0x12c */
    *(AliasWord *)(r0 + (0x4)) = r2; /* 0x24290: str r2, [r0, #0x4] */
    s2 = s2 + (s3 * s5); /* 0x24292: vmla.f32 s2, s3, s5 */
    s3 = from_bits((uint32_t)truncate_signed(s1)); /* 0x24296: vcvt.s32.f32 s3, s1 */
    r1 = to_bits(s3); /* 0x2429a: vmov r1, s3 */
    s3 = from_bits(r1); /* 0x2429e: vmov s3, r1 */
    s3 = (float)(int32_t)to_bits(s3); /* 0x242a2: vcvt.f32.s32 s3, s3 */
    s1 = (s1 - s3); /* 0x242a6: vsub.f32 s1, s1, s3 */
    ; /* 0x242aa: it ge */
    if (n == v) { *(AliasWord *)(r0 + (0x4)) = r6; } /* 0x242ac: strge r6, [r0, #0x4] */
    r0 = *(AliasWord *)(r0 + (0x4)); /* 0x242ae: ldr r0, [r0, #0x4] */
    flags_sub(r0, r1, &n, &z, &c, &v); r0 = r0 - (r1); /* 0x242b0: subs r0, r0, r1 */
    *(AliasWord *)(r3 + (0x4)) = r0; /* 0x242b2: str r0, [r3, #0x4] */
    ; /* 0x242b4: itt mi */
    if (n) { r0 = r0 + (0x12c); } /* 0x242b6: addmi.w r0, r0, #0x12c */
    if (n) { *(AliasWord *)(r3 + (0x4)) = r0; } /* 0x242ba: strmi r0, [r3, #0x4] */
    r1 = r7 + (((uint32_t)r0 << 2)); /* 0x242bc: add.w r1, r7, r0, lsl #2 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); r0 = r0 - (0x1); /* 0x242c0: subs r0, r0, #0x1 */
    s0 = *(float *)(r1 + (0)); /* 0x242c2: vldr s0, [r1] */
    *(AliasWord *)(r3 + (0x4)) = r0; /* 0x242c6: str r0, [r3, #0x4] */
    ; /* 0x242c8: itt mi */
    if (n) { r0 = r0 + (0x12c); } /* 0x242ca: addmi.w r0, r0, #0x12c */
    if (n) { *(AliasWord *)(r3 + (0x4)) = r0; } /* 0x242ce: strmi r0, [r3, #0x4] */
    r0 = r7 + (((uint32_t)r0 << 2)); /* 0x242d0: add.w r0, r7, r0, lsl #2 */
    r1 = (uintptr_t)((uint8_t *)state + 2576); /* 0x242d4: ldr r1, [pc, #0x130] */
    s4 = (s17 - s1); /* 0x242d6: vsub.f32 s4, s17, s1 */
    s3 = *(float *)(r0 + (0)); /* 0x242da: vldr s3, [r0] */
    r2 = r1 - (0x1c); /* 0x242de: sub.w r2, r1, #0x1c */
    *(float *)(r1 + (0)) = s2; /* 0x242e2: vstr s2, [r1] */
    s1 = (s3 * s1); /* 0x242e6: vmul.f32 s1, s3, s1 */
    s12 = *(float *)(r2 + (0)); /* 0x242ea: vldr s12, [r2] */
    s3 = *(float *)(r1 + (4)); /* 0x242ee: vldr s3, [r1, #4] */
    s5 = *(float *)(r1 + (8)); /* 0x242f2: vldr s5, [r1, #8] */
    s1 = s1 + (s0 * s4); /* 0x242f6: vmla.f32 s1, s0, s4 */
    s0 = (s2 * s12); /* 0x242fa: vmul.f32 s0, s2, s12 */
    s4 = *(float *)(r2 + (4)); /* 0x242fe: vldr s4, [r2, #4] */
    s6 = *(float *)(r2 + (8)); /* 0x24302: vldr s6, [r2, #8] */
    s14 = *(float *)(r1 + (12)); /* 0x24306: vldr s14, [r1, #12] */
    s0 = s0 + (s3 * s4); /* 0x2430a: vmla.f32 s0, s3, s4 */
    s7 = *(float *)(r2 + (12)); /* 0x2430e: vldr s7, [r2, #12] */
    r0 = r1 + (0x10); /* 0x24312: add.w r0, r1, #0x10 */
    r3 = r0 - (0x1c); /* 0x24316: sub.w r3, r0, #0x1c */
    s8 = *(float *)(r0 + (4)); /* 0x2431a: vldr s8, [r0, #4] */
    s9 = *(float *)(r3 + (0)); /* 0x2431e: vldr s9, [r3] */
    s0 = s0 + (s5 * s6); /* 0x24322: vmla.f32 s0, s5, s6 */
    s10 = *(float *)(r0 + (8)); /* 0x24326: vldr s10, [r0, #8] */
    s11 = *(float *)(r3 + (4)); /* 0x2432a: vldr s11, [r3, #4] */
    s15 = *(float *)(r0 + (12)); /* 0x2432e: vldr s15, [r0, #12] */
    s13 = *(float *)(r3 + (8)); /* 0x24332: vldr s13, [r3, #8] */
    s0 = s0 + (s14 * s7); /* 0x24336: vmla.f32 s0, s14, s7 */
    s0 = s0 - (s8 * s9); /* 0x2433a: vmls.f32 s0, s8, s9 */
    s0 = s0 - (s10 * s11); /* 0x2433e: vmls.f32 s0, s10, s11 */
    s0 = s0 - (s15 * s13); /* 0x24342: vmls.f32 s0, s15, s13 */
    *(float *)(r0 + (0)) = s0; /* 0x24346: vstr s0, [r0] */
    *(float *)(r1 + (12)) = s5; /* 0x2434a: vstr s5, [r1, #12] */
    *(float *)(r1 + (8)) = s3; /* 0x2434e: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x24352: vstr s2, [r1, #4] */
    *(float *)(r0 + (12)) = s10; /* 0x24356: vstr s10, [r0, #12] */
    *(float *)(r0 + (8)) = s8; /* 0x2435a: vstr s8, [r0, #8] */
    r1 = r0 + (0x10); /* 0x2435e: add.w r1, r0, #0x10 */
    *(float *)(r0 + (4)) = s0; /* 0x24362: vstr s0, [r0, #4] */
    *(float *)(r1 + (0)) = s1; /* 0x24366: vstr s1, [r1] */
    s2 = (s1 * s12); /* 0x2436a: vmul.f32 s2, s1, s12 */
    s10 = *(float *)(r1 + (4)); /* 0x2436e: vldr s10, [r1, #4] */
    s8 = *(float *)(r1 + (8)); /* 0x24372: vldr s8, [r1, #8] */
    s14 = *(float *)(r1 + (12)); /* 0x24376: vldr s14, [r1, #12] */
    s2 = s2 + (s10 * s4); /* 0x2437a: vmla.f32 s2, s10, s4 */
    flags_add(r0, 0x20, &n, &z, &c, &v); r0 = r0 + (0x20); /* 0x2437e: adds r0, #0x20 */
    s5 = *(float *)(r0 + (4)); /* 0x24380: vldr s5, [r0, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x24384: vldr s3, [r0, #8] */
    s12 = *(float *)(r0 + (12)); /* 0x24388: vldr s12, [r0, #12] */
    s2 = s2 + (s8 * s6); /* 0x2438c: vmla.f32 s2, s8, s6 */
    s2 = s2 + (s14 * s7); /* 0x24390: vmla.f32 s2, s14, s7 */
    s2 = s2 - (s5 * s9); /* 0x24394: vmls.f32 s2, s5, s9 */
    s2 = s2 - (s3 * s11); /* 0x24398: vmls.f32 s2, s3, s11 */
    s2 = s2 - (s12 * s13); /* 0x2439c: vmls.f32 s2, s12, s13 */
    *(float *)(r0 + (0)) = s2; /* 0x243a0: vstr s2, [r0] */
    *(float *)(r1 + (12)) = s8; /* 0x243a4: vstr s8, [r1, #12] */
    *(float *)(r1 + (8)) = s10; /* 0x243a8: vstr s10, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x243ac: vstr s1, [r1, #4] */
    *(float *)(r0 + (12)) = s3; /* 0x243b0: vstr s3, [r0, #12] */
    *(float *)(r0 + (8)) = s5; /* 0x243b4: vstr s5, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x243b8: vstr s2, [r0, #4] */
    s1 = *(float *)(r5 + (36)); /* 0x243bc: vldr s1, [r5, #36] */
    goto L2440c; /* 0x243c0: b 0x2440c */
L2440c: s2 = s16; /* 0x2440c: vmov.f32 s2, s16 */
    s2 = s2 + (s0 * s1); /* 0x24410: vmla.f32 s2, s0, s1 */
    *(float *)(r8 + (0)) = s2; /* 0x24414: vstr s2, [r8] */
    s0 = *(float *)(r0 + (0)); /* 0x24418: vldr s0, [r0] */
    s16 = s16 + (s0 * s1); /* 0x2441c: vmla.f32 s16, s0, s1 */
    *(float *)(r8 + (4)) = s16; /* 0x24420: vstr s16, [r8, #4] */
L24424: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x24424: adds r4, r4, #0x2 */
    flags_sub(r4, r9, &n, &z, &c, &v); /* 0x24426: cmp r4, r9 */
    if (n != v) { goto L240b4; } /* 0x24428: blt.w 0x240b4 */
    ; /* 0x2442c: vpop {d8, d9, d10, d11, d12, d13} */
    return; /* 0x24432: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
L24436: flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x24436: cmp r0, #0x0 */
    ; /* 0x24438: it eq */
    if (z) { s0 = 4.000000e+00f; } /* 0x2443a: vmoveq.f32 s0, #4.000000e+00 */
    if (z) { goto L244a2; } /* 0x2443e: beq 0x244a2 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); /* 0x24440: cmp r0, #0x1 */
    ; /* 0x24442: it eq */
    if (z) { s0 = 2.000000e+00f; } /* 0x24444: vmoveq.f32 s0, #2.000000e+00 */
    if (z) { goto L244a2; } /* 0x24448: beq 0x244a2 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); /* 0x2444a: cmp r0, #0x2 */
    ; /* 0x2444c: it eq */
    if (z) { s0 = 3.000000e+00f; } /* 0x2444e: vmoveq.f32 s0, #3.000000e+00 */
    if (z) { goto L244a2; } /* 0x24452: beq 0x244a2 */
    flags_sub(r0, 0x3, &n, &z, &c, &v); /* 0x24454: cmp r0, #0x3 */
    ; /* 0x24456: it eq */
    if (z) { s0 = 0x1.5555540000000p+0f; } /* 0x24458: vldreq s0, [pc, #96] */
    if (z) { goto L244a2; } /* 0x2445c: beq 0x244a2 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x2445e: cmp r0, #0x4 */
    if (z) { goto L2449e; } /* 0x24460: beq 0x2449e */
    flags_sub(r0, 0x5, &n, &z, &c, &v); /* 0x24462: cmp r0, #0x5 */
    ; /* 0x24464: it eq */
    if (z) { s0 = 1.500000e+00f; } /* 0x24466: vmoveq.f32 s0, #1.500000e+00 */
    if (z) { goto L244a2; } /* 0x2446a: beq 0x244a2 */
    flags_sub(r0, 0x6, &n, &z, &c, &v); /* 0x2446c: cmp r0, #0x6 */
    ; /* 0x2446e: it eq */
    if (z) { s0 = 0x1.5555560000000p-1f; } /* 0x24470: vldreq s0, [pc, #76] */
    if (z) { goto L244a2; } /* 0x24474: beq 0x244a2 */
    flags_sub(r0, 0x7, &n, &z, &c, &v); /* 0x24476: cmp r0, #0x7 */
    ; /* 0x24478: it eq */
    if (z) { s0 = s21; } /* 0x2447a: vmoveq.f32 s0, s21 */
    if (z) { goto L244a2; } /* 0x2447e: beq 0x244a2 */
    flags_sub(r0, 0x8, &n, &z, &c, &v); /* 0x24480: cmp r0, #0x8 */
    ; /* 0x24482: it eq */
    if (z) { s0 = 7.500000e-01f; } /* 0x24484: vmoveq.f32 s0, #7.500000e-01 */
    if (z) { goto L244a2; } /* 0x24488: beq 0x244a2 */
    flags_sub(r0, 0x9, &n, &z, &c, &v); /* 0x2448a: cmp r0, #0x9 */
    ; /* 0x2448c: it eq */
    if (z) { s0 = 0x1.5555540000000p-2f; } /* 0x2448e: vldreq s0, [pc, #52] */
    if (z) { goto L244a2; } /* 0x24492: beq 0x244a2 */
    flags_sub(r0, 0xa, &n, &z, &c, &v); /* 0x24494: cmp r0, #0xa */
    ; /* 0x24496: it eq */
    if (z) { s0 = 2.500000e-01f; } /* 0x24498: vmoveq.f32 s0, #2.500000e-01 */
    if (z) { goto L244a2; } /* 0x2449c: beq 0x244a2 */
L2449e: s0 = s17; /* 0x2449e: vmov.f32 s0, s17 */
L244a2: s1 = from_bits(r2); /* 0x244a2: vmov s1, r2 */
    s4 = 0x1.60cccc0000000p+5f; /* 0x244a6: vldr s4, [pc, #32] */
    s1 = (float)to_bits(s1); /* 0x244aa: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s4); /* 0x244ae: vmul.f32 s1, s1, s4 */
    s1 = (s1 * s0); /* 0x244b2: vmul.f32 s1, s1, s0 */
    s0 = (s17 / s1); /* 0x244b6: vdiv.f32 s0, s17, s1 */
    goto L24058; /* 0x244ba: b 0x24058 */
}

AMPERO_EFFECT(init, process);
