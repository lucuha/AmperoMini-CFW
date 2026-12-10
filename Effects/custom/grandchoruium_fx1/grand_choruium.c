/* C transcription of GrandChoruium. Stock FX1 SHA-256: 23916a6da7d695b49d866c60f62cdb3c608b84e5ca54a307651bade819ba48d3 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[704];

#include "mix.h"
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
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23e24: push {r4, r5, r6, lr} */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23e26: ldr r1, [pc, #0x20c] */
    ; /* 0x23e28: vpush {d8} */
    r2 = *(uint16_t *)(r0 + (0)); /* 0x23e2c: ldrh r2, [r0] */
    s1 = *(float *)(r1 + (0)); /* 0x23e2e: vldr s1, [r1] */
    s0 = from_bits(r2); /* 0x23e32: vmov s0, r2 */
    s2 = (float)to_bits(s0); /* 0x23e36: vcvt.f32.u32 s2, s0 */
    s0 = 0x1.3333340000000p-1f; /* 0x23e3a: vldr s0, [pc, #508] */
    s16 = 0x1.99999a0000000p-4f; /* 0x23e3e: vldr s16, [pc, #508] */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x23e42: ldr r5, [pc, #0x1fc] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23e44: movs r4, #0x0 */
    s1 = (s2 * s1); /* 0x23e46: vmul.f32 s1, s2, s1 */
    s16 = s16 + (s1 * s0); /* 0x23e4a: vmla.f32 s16, s1, s0 */
    *(float *)(r5 + (20)) = s16; /* 0x23e4e: vstr s16, [r5, #20] */
    r2 = *(uint16_t *)(r0 + (0x2)); /* 0x23e52: ldrh r2, [r0, #0x2] */
    s0 = from_bits(r2); /* 0x23e54: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x23e58: vcvt.f32.u32 s0, s0 */
    *(float *)(r5 + (28)) = s0; /* 0x23e5c: vstr s0, [r5, #28] */
    r2 = *(uint16_t *)(r0 + (0x4)); /* 0x23e60: ldrh r2, [r0, #0x4] */
    s1 = *(float *)(r1 + (0)); /* 0x23e62: vldr s1, [r1] */
    s0 = from_bits(r2); /* 0x23e66: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x23e6a: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23e6e: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (36)) = s0; /* 0x23e72: vstr s0, [r5, #36] */
    r2 = *(uint16_t *)(r0 + (0x6)); /* 0x23e76: ldrh r2, [r0, #0x6] */
    s1 = 0x0.0p+0f; /* 0x23e78: vldr s1, [pc, #456] */
    s0 = from_bits(r2); /* 0x23e7c: vmov s0, r2 */
    r0 = r5 + (0x30); /* 0x23e80: add.w r0, r5, #0x30 */
    r1 = r0 + (0x8); /* 0x23e84: add.w r1, r0, #0x8 */
    s0 = (float)to_bits(s0); /* 0x23e88: vcvt.f32.u32 s0, s0 */
    *(float *)(r5 + (44)) = s0; /* 0x23e8c: vstr s0, [r5, #44] */
    *(AliasWord *)(r5 + (0)) = r4; /* 0x23e90: str r4, [r5] */
    *(float *)(r5 + (8)) = s1; /* 0x23e92: vstr s1, [r5, #8] */
    *(AliasWord *)(r0 + (0)) = r4; /* 0x23e96: str r4, [r0] */
    *(AliasWord *)(r0 + (0x4)) = r4; /* 0x23e98: str r4, [r0, #0x4] */
    *(AliasWord *)(r1 + (0)) = r4; /* 0x23e9a: str r4, [r1] */
    r0 = (uintptr_t)((uint8_t *)state + 136); /* 0x23e9c: ldr r0, [pc, #0x1a8] */
    *(AliasWord *)(r1 + (0x4)) = r4; /* 0x23e9e: str r4, [r1, #0x4] */
    r1 = 0x960; /* 0x23ea0: mov.w r1, #0x960 */
    memset((void*)r0, 0, r1); /* 0x23ea4: bl 0x238b2 */
    r0 = (uintptr_t)((uint8_t *)state + 2184); /* 0x23ea8: ldr r0, [pc, #0x1a0] */
    r3 = r5 + (0x40); /* 0x23eaa: add.w r3, r5, #0x40 */
    *(AliasWord *)(r5 + (0x48)) = r4; /* 0x23eae: str r4, [r5, #0x48] */
    *(AliasWord *)(r5 + (0x4c)) = r4; /* 0x23eb0: str r4, [r5, #0x4c] */
    r1 = r0 + (0x160); /* 0x23eb2: add.w r1, r0, #0x160 */
    *(AliasWord *)(r5 + (0x50)) = r4; /* 0x23eb6: str r4, [r5, #0x50] */
    r2 = r0 + (0x170); /* 0x23eb8: add.w r2, r0, #0x170 */
    *(AliasWord *)(r5 + (0x54)) = r4; /* 0x23ebc: str r4, [r5, #0x54] */
    *(AliasWord *)(r0 + (0x17c)) = r4; /* 0x23ebe: str.w r4, [r0, #0x17c] */
    *(AliasWord *)(r0 + (0x180)) = r4; /* 0x23ec2: str.w r4, [r0, #0x180] */
    *(AliasWord *)(r0 + (0x184)) = r4; /* 0x23ec6: str.w r4, [r0, #0x184] */
    *(AliasWord *)(r0 + (0x188)) = r4; /* 0x23eca: str.w r4, [r0, #0x188] */
    *(AliasWord *)(r0 + (0x18c)) = r4; /* 0x23ece: str.w r4, [r0, #0x18c] */
    *(AliasWord *)(r0 + (0x190)) = r4; /* 0x23ed2: str.w r4, [r0, #0x190] */
    *(AliasWord *)(r0 + (0x194)) = r4; /* 0x23ed6: str.w r4, [r0, #0x194] */
    *(AliasWord *)(r0 + (0x198)) = r4; /* 0x23eda: str.w r4, [r0, #0x198] */
    *(AliasWord *)(r0 + (0x19c)) = r4; /* 0x23ede: str.w r4, [r0, #0x19c] */
    *(AliasWord *)(r0 + (0x1a0)) = r4; /* 0x23ee2: str.w r4, [r0, #0x1a0] */
    *(AliasWord *)(r0 + (0x1a4)) = r4; /* 0x23ee6: str.w r4, [r0, #0x1a4] */
    *(AliasWord *)(r0 + (0x1a8)) = r4; /* 0x23eea: str.w r4, [r0, #0x1a8] */
    *(AliasWord *)(r0 + (0x1ac)) = r4; /* 0x23eee: str.w r4, [r0, #0x1ac] */
    *(AliasWord *)(r0 + (0x1b0)) = r4; /* 0x23ef2: str.w r4, [r0, #0x1b0] */
    *(AliasWord *)(r0 + (0x1b4)) = r4; /* 0x23ef6: str.w r4, [r0, #0x1b4] */
    *(AliasWord *)(r0 + (0x1b8)) = r4; /* 0x23efa: str.w r4, [r0, #0x1b8] */
    *(AliasWord *)(r5 + (0x68)) = r4; /* 0x23efe: str r4, [r5, #0x68] */
    *(AliasWord *)(r5 + (0x6c)) = r4; /* 0x23f00: str r4, [r5, #0x6c] */
    *(AliasWord *)(r5 + (0x70)) = r4; /* 0x23f02: str r4, [r5, #0x70] */
    *(AliasWord *)(r5 + (0x74)) = r4; /* 0x23f04: str r4, [r5, #0x74] */
    *(AliasWord *)(r5 + (0x78)) = r4; /* 0x23f06: str r4, [r5, #0x78] */
    *(AliasWord *)(r5 + (0x7c)) = r4; /* 0x23f08: str r4, [r5, #0x7c] */
    *(AliasWord *)(r5 + (0x80)) = r4; /* 0x23f0a: str.w r4, [r5, #0x80] */
    *(AliasWord *)(r5 + (0x84)) = r4; /* 0x23f0e: str.w r4, [r5, #0x84] */
    *(AliasWord *)(r0 + (0x1e0)) = r4; /* 0x23f12: str.w r4, [r0, #0x1e0] */
    *(AliasWord *)(r0 + (0x1e4)) = r4; /* 0x23f16: str.w r4, [r0, #0x1e4] */
    *(AliasWord *)(r0 + (0x1e8)) = r4; /* 0x23f1a: str.w r4, [r0, #0x1e8] */
    *(AliasWord *)(r0 + (0x1ec)) = r4; /* 0x23f1e: str.w r4, [r0, #0x1ec] */
    *(AliasWord *)(r0 + (0x1f0)) = r4; /* 0x23f22: str.w r4, [r0, #0x1f0] */
    *(AliasWord *)(r0 + (0x1f4)) = r4; /* 0x23f26: str.w r4, [r0, #0x1f4] */
    *(AliasWord *)(r0 + (0x1f8)) = r4; /* 0x23f2a: str.w r4, [r0, #0x1f8] */
    *(AliasWord *)(r0 + (0x1fc)) = r4; /* 0x23f2e: str.w r4, [r0, #0x1fc] */
    *(AliasWord *)(r0 + (0x200)) = r4; /* 0x23f32: str.w r4, [r0, #0x200] */
    *(AliasWord *)(r0 + (0x204)) = r4; /* 0x23f36: str.w r4, [r0, #0x204] */
    *(AliasWord *)(r0 + (0x208)) = r4; /* 0x23f3a: str.w r4, [r0, #0x208] */
    *(AliasWord *)(r0 + (0x20c)) = r4; /* 0x23f3e: str.w r4, [r0, #0x20c] */
    *(AliasWord *)(r0 + (0x210)) = r4; /* 0x23f42: str.w r4, [r0, #0x210] */
    *(AliasWord *)(r0 + (0x214)) = r4; /* 0x23f46: str.w r4, [r0, #0x214] */
    *(AliasWord *)(r0 + (0x218)) = r4; /* 0x23f4a: str.w r4, [r0, #0x218] */
    *(AliasWord *)(r0 + (0x21c)) = r4; /* 0x23f4e: str.w r4, [r0, #0x21c] */
    *(AliasWord *)(r0 + (0x220)) = r4; /* 0x23f52: str.w r4, [r0, #0x220] */
    *(AliasWord *)(r0 + (0x224)) = r4; /* 0x23f56: str.w r4, [r0, #0x224] */
    *(AliasWord *)(r0 + (0x228)) = r4; /* 0x23f5a: str.w r4, [r0, #0x228] */
    s0 = 0x1.7f185c0000000p+5f; /* 0x23f5e: vldr s0, [pc, #240] */
    *(AliasWord *)(r0 + (0x22c)) = r4; /* 0x23f62: str.w r4, [r0, #0x22c] */
    r0 = r3 - (0x34); /* 0x23f66: sub.w r0, r3, #0x34 */
    s1 = -0x1.7f0e800000000p+5f; /* 0x23f6a: vldr s1, [pc, #232] */
    *(float *)(r3 + (0)) = s0; /* 0x23f6e: vstr s0, [r3] */
    s2 = -0x1.fd89260000000p-1f; /* 0x23f72: vldr s2, [pc, #228] */
    *(float *)(r3 + (4)) = s1; /* 0x23f76: vstr s1, [r3, #4] */
    s3 = 0x1.f8842a0000000p-4f; /* 0x23f7a: vldr s3, [pc, #224] */
    s4 = 0x1.1fccf80000000p-3f; /* 0x23f7e: vldr s4, [pc, #224] */
    *(float *)(r0 + (0)) = s2; /* 0x23f82: vstr s2, [r0] */
    s5 = -0x1.6a589c0000000p-4f; /* 0x23f86: vldr s5, [pc, #220] */
    *(float *)(r1 + (0)) = s3; /* 0x23f8a: vstr s3, [r1] */
    s6 = -0x1.b16e640000000p-4f; /* 0x23f8e: vldr s6, [pc, #216] */
    *(float *)(r1 + (4)) = s4; /* 0x23f92: vstr s4, [r1, #4] */
    s7 = -0x1.5d94700000000p+0f; /* 0x23f96: vldr s7, [pc, #212] */
    *(float *)(r1 + (8)) = s5; /* 0x23f9a: vstr s5, [r1, #8] */
    s8 = 0x1.9235800000000p-1f; /* 0x23f9e: vldr s8, [pc, #208] */
    *(float *)(r1 + (12)) = s6; /* 0x23fa2: vstr s6, [r1, #12] */
    s9 = -0x1.9540b60000000p-3f; /* 0x23fa6: vldr s9, [pc, #204] */
    *(float *)(r2 + (0)) = s7; /* 0x23faa: vstr s7, [r2] */
    *(float *)(r2 + (4)) = s8; /* 0x23fae: vstr s8, [r2, #4] */
    s0 = 0x1.3607800000000p-1f; /* 0x23fb2: vldr s0, [pc, #196] */
    s1 = 0x1.4d81e00000000p+1f; /* 0x23fb6: vldr s1, [pc, #196] */
    *(float *)(r2 + (8)) = s9; /* 0x23fba: vstr s9, [r2, #8] */
    flags_add(r0, 0x4c, &n, &z, &c, &v); r0 = r0 + (0x4c); /* 0x23fbe: adds r0, #0x4c */
    s3 = 0x1.64fc400000000p+0f; /* 0x23fc0: vldr s3, [pc, #188] */
    *(float *)(r0 + (0)) = s0; /* 0x23fc4: vstr s0, [r0] */
    s2 = -(s16); /* 0x23fc8: vneg.f32 s2, s16 */
    s1 = (s16 + s1); /* 0x23fcc: vadd.f32 s1, s16, s1 */
    *(float *)(r0 + (4)) = s0; /* 0x23fd0: vstr s0, [r0, #4] */
    r1 = r0 + (0x8); /* 0x23fd4: add.w r1, r0, #0x8 */
    s2 = (s2 - s3); /* 0x23fd8: vsub.f32 s2, s2, s3 */
    *(float *)(r1 + (0)) = s1; /* 0x23fdc: vstr s1, [r1] */
    r0 = r2 + (0x4c); /* 0x23fe0: add.w r0, r2, #0x4c */
    *(float *)(r1 + (4)) = s2; /* 0x23fe4: vstr s2, [r1, #4] */
    s2 = 0x1.a590b60000000p-6f; /* 0x23fe8: vldr s2, [pc, #152] */
    s1 = 0x1.a590b60000000p-4f; /* 0x23fec: vldr s1, [pc, #152] */
    s0 = 0x1.3c2c880000000p-3f; /* 0x23ff0: vldr s0, [pc, #152] */
    *(float *)(r0 + (0)) = s2; /* 0x23ff4: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23ff8: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x23ffc: vstr s0, [r0, #8] */
    s3 = -0x1.9534040000000p-4f; /* 0x24000: vldr s3, [pc, #140] */
    *(float *)(r0 + (12)) = s1; /* 0x24004: vstr s1, [r0, #12] */
    r1 = r0 + (0x14); /* 0x24008: add.w r1, r0, #0x14 */
    s4 = -0x1.eacbea0000000p-3f; /* 0x2400c: vldr s4, [pc, #132] */
    *(float *)(r0 + (16)) = s2; /* 0x24010: vstr s2, [r0, #16] */
    s5 = -0x1.b5d13c0000000p-4f; /* 0x24014: vldr s5, [pc, #128] */
    *(float *)(r1 + (0)) = s3; /* 0x24018: vstr s3, [r1] */
    s6 = -0x1.24900a0000000p-3f; /* 0x2401c: vldr s6, [pc, #124] */
    *(float *)(r1 + (4)) = s4; /* 0x24020: vstr s4, [r1, #4] */
    *(float *)(r1 + (8)) = s5; /* 0x24024: vstr s5, [r1, #8] */
    *(float *)(r1 + (12)) = s6; /* 0x24028: vstr s6, [r1, #12] */
    ; /* 0x2402c: vpop {d8} */
    return; /* 0x24030: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    float scratch[1];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x240a0: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r9 = r1; /* 0x240a4: mov r9, r1 */
    ; /* 0x240a6: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r10 = (uintptr_t)on; r12 = (uintptr_t)tap;
    r3 = *(uint16_t *)(r2 + (0)); /* 0x240b0: ldrh r3, [r2] */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x240b2: ldr r0, [pc, #0x3f8] */
    s2 = 0x1.3333340000000p-1f; /* 0x240b4: vldr s2, [pc, #1016] */
    s1 = 0x1.99999a0000000p-4f; /* 0x240b8: vldr s1, [pc, #1016] */
    s0 = from_bits(r3); /* 0x240bc: vmov s0, r3 */
    s3 = *(float *)(r0 + (0)); /* 0x240c0: vldr s3, [r0] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x240c4: ldr r1, [pc, #0x3f0] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x240c6: movs r4, #0x0 */
    s0 = (float)to_bits(s0); /* 0x240c8: vcvt.f32.u32 s0, s0 */
    s7 = 2.500000e-01f; /* 0x240cc: vmov.f32 s7, #2.500000e-01 */
    s5 = 2.000000e+00f; /* 0x240d0: vmov.f32 s5, #2.000000e+00 */
    s4 = 5.000000e-01f; /* 0x240d4: vmov.f32 s4, #5.000000e-01 */
    s0 = (s0 * s3); /* 0x240d8: vmul.f32 s0, s0, s3 */
    s1 = s1 + (s0 * s2); /* 0x240dc: vmla.f32 s1, s0, s2 */
    *(float *)(r1 + (16)) = s1; /* 0x240e0: vstr s1, [r1, #16] */
    r3 = *(uint16_t *)(r2 + (0x2)); /* 0x240e4: ldrh r3, [r2, #0x2] */
    s0 = from_bits(r3); /* 0x240e6: vmov s0, r3 */
    s2 = (float)to_bits(s0); /* 0x240ea: vcvt.f32.u32 s2, s0 */
    *(float *)(r1 + (24)) = s2; /* 0x240ee: vstr s2, [r1, #24] */
    r3 = *(uint16_t *)(r2 + (0x4)); /* 0x240f2: ldrh r3, [r2, #0x4] */
    s2 = from_bits((uint32_t)truncate_signed(s2)); /* 0x240f4: vcvt.s32.f32 s2, s2 */
    s0 = from_bits(r3); /* 0x240f8: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x240fc: vcvt.f32.u32 s0, s0 */
    s6 = (s0 * s3); /* 0x24100: vmul.f32 s6, s0, s3 */
    *(float *)(r1 + (32)) = s6; /* 0x24104: vstr s6, [r1, #32] */
    r0 = *(uint16_t *)(r2 + (0x6)); /* 0x24108: ldrh r0, [r2, #0x6] */
    s0 = from_bits(r0); /* 0x2410a: vmov s0, r0 */
    r0 = to_bits(s2); /* 0x2410e: vmov r0, s2 */
    s0 = (float)to_bits(s0); /* 0x24112: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (40)) = s0; /* 0x24116: vstr s0, [r1, #40] */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x2411a: vcvt.s32.f32 s0, s0 */
    r2 = *(uint16_t *)(r12 + (0)); /* 0x2411e: ldrh.w r2, [r12] */
    r3 = to_bits(s0); /* 0x24122: vmov r3, s0 */
    flags_sub(r3, 0x1, &n, &z, &c, &v); /* 0x24126: cmp r3, #0x1 */
    if (z) { goto L24170; } /* 0x24128: beq 0x24170 */
    r2 = (uintptr_t)((const uint8_t *)rate_curve + 0); /* 0x2412a: ldr r2, [pc, #0x390] */
    r0 = r2 + (((uint32_t)r0 << 2)); /* 0x2412c: add.w r0, r2, r0, lsl #2 */
    s2 = 0x1.d6cb720000000p-13f; /* 0x24130: vldr s2, [pc, #908] */
    s3 = 0x1.305a240000000p-19f; /* 0x24134: vldr s3, [pc, #908] */
    s0 = *(float *)(r0 + (0)); /* 0x24138: vldr s0, [r0] */
    s3 = s3 + (s0 * s2); /* 0x2413c: vmla.f32 s3, s0, s2 */
L24140: *(float *)(r1 + (4)) = s3; /* 0x24140: vstr s3, [r1, #4] */
    s2 = *(float *)(r1 + (20)); /* 0x24144: vldr s2, [r1, #20] */
    s0 = 0x1.0624de0000000p-10f; /* 0x24148: vldr s0, [pc, #892] */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x2414c: vcmp.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24150: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24208; } /* 0x24154: beq 0x24208 */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x24156: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2415a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L241fa; } /* 0x2415e: ble 0x241fa */
    s2 = (s2 + s0); /* 0x24160: vadd.f32 s2, s2, s0 */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x24164: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24168: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L2420c; } /* 0x2416c: ble 0x2420c */
    goto L24208; /* 0x2416e: b 0x24208 */
L24170: flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x24170: cmp r0, #0x0 */
    ; /* 0x24172: it eq */
    if (z) { s0 = 4.000000e+00f; } /* 0x24174: vmoveq.f32 s0, #4.000000e+00 */
    if (z) { goto L241dc; } /* 0x24178: beq 0x241dc */
    flags_sub(r0, 0x1, &n, &z, &c, &v); /* 0x2417a: cmp r0, #0x1 */
    ; /* 0x2417c: it eq */
    if (z) { s0 = s5; } /* 0x2417e: vmoveq.f32 s0, s5 */
    if (z) { goto L241dc; } /* 0x24182: beq 0x241dc */
    flags_sub(r0, 0x2, &n, &z, &c, &v); /* 0x24184: cmp r0, #0x2 */
    ; /* 0x24186: it eq */
    if (z) { s0 = 3.000000e+00f; } /* 0x24188: vmoveq.f32 s0, #3.000000e+00 */
    if (z) { goto L241dc; } /* 0x2418c: beq 0x241dc */
    flags_sub(r0, 0x3, &n, &z, &c, &v); /* 0x2418e: cmp r0, #0x3 */
    ; /* 0x24190: it eq */
    if (z) { s0 = 0x1.5555540000000p+0f; } /* 0x24192: vldreq s0, [pc, #824] */
    if (z) { goto L241dc; } /* 0x24196: beq 0x241dc */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x24198: cmp r0, #0x4 */
    if (z) { goto L241d8; } /* 0x2419a: beq 0x241d8 */
    flags_sub(r0, 0x5, &n, &z, &c, &v); /* 0x2419c: cmp r0, #0x5 */
    ; /* 0x2419e: it eq */
    if (z) { s0 = 1.500000e+00f; } /* 0x241a0: vmoveq.f32 s0, #1.500000e+00 */
    if (z) { goto L241dc; } /* 0x241a4: beq 0x241dc */
    flags_sub(r0, 0x6, &n, &z, &c, &v); /* 0x241a6: cmp r0, #0x6 */
    ; /* 0x241a8: it eq */
    if (z) { s0 = 0x1.5555560000000p-1f; } /* 0x241aa: vldreq s0, [pc, #804] */
    if (z) { goto L241dc; } /* 0x241ae: beq 0x241dc */
    flags_sub(r0, 0x7, &n, &z, &c, &v); /* 0x241b0: cmp r0, #0x7 */
    ; /* 0x241b2: it eq */
    if (z) { s0 = s4; } /* 0x241b4: vmoveq.f32 s0, s4 */
    if (z) { goto L241dc; } /* 0x241b8: beq 0x241dc */
    flags_sub(r0, 0x8, &n, &z, &c, &v); /* 0x241ba: cmp r0, #0x8 */
    ; /* 0x241bc: it eq */
    if (z) { s0 = 7.500000e-01f; } /* 0x241be: vmoveq.f32 s0, #7.500000e-01 */
    if (z) { goto L241dc; } /* 0x241c2: beq 0x241dc */
    flags_sub(r0, 0x9, &n, &z, &c, &v); /* 0x241c4: cmp r0, #0x9 */
    ; /* 0x241c6: it eq */
    if (z) { s0 = 0x1.5555540000000p-2f; } /* 0x241c8: vldreq s0, [pc, #776] */
    if (z) { goto L241dc; } /* 0x241cc: beq 0x241dc */
    flags_sub(r0, 0xa, &n, &z, &c, &v); /* 0x241ce: cmp r0, #0xa */
    ; /* 0x241d0: it eq */
    if (z) { s0 = s7; } /* 0x241d2: vmoveq.f32 s0, s7 */
    if (z) { goto L241dc; } /* 0x241d6: beq 0x241dc */
L241d8: s0 = 1.000000e+00f; /* 0x241d8: vmov.f32 s0, #1.000000e+00 */
L241dc: s2 = from_bits(r2); /* 0x241dc: vmov s2, r2 */
    s3 = 0x1.60cccc0000000p+5f; /* 0x241e0: vldr s3, [pc, #756] */
    s8 = 1.000000e+00f; /* 0x241e4: vmov.f32 s8, #1.000000e+00 */
    s2 = (float)to_bits(s2); /* 0x241e8: vcvt.f32.u32 s2, s2 */
    s2 = (s2 * s3); /* 0x241ec: vmul.f32 s2, s2, s3 */
    s0 = (s2 * s0); /* 0x241f0: vmul.f32 s0, s2, s0 */
    s3 = (s8 / s0); /* 0x241f4: vdiv.f32 s3, s8, s0 */
    goto L24140; /* 0x241f8: b 0x24140 */
L241fa: s2 = (s2 - s0); /* 0x241fa: vsub.f32 s2, s2, s0 */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x241fe: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24202: vmrs APSR_nzcv, fpscr */
    if (c) { goto L2420c; } /* 0x24206: bhs 0x2420c */
L24208: s2 = s1; /* 0x24208: vmov.f32 s2, s1 */
L2420c: r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x2420c: ldr r0, [pc, #0x2a8] */
    flags_sub(r9, 0x0, &n, &z, &c, &v); /* 0x2420e: cmp.w r9, #0x0 */
    s0 = 0x1.db8cda0000000p-13f; /* 0x24212: vldr s0, [pc, #712] */
    *(float *)(r0 + (20)) = s2; /* 0x24216: vstr s2, [r0, #20] */
    s2 = *(float *)(r0 + (8)); /* 0x2421a: vldr s2, [r0, #8] */
    s1 = *(float *)(r0 + (36)); /* 0x2421e: vldr s1, [r0, #36] */
    s2 = (s3 - s2); /* 0x24222: vsub.f32 s2, s3, s2 */
    s3 = (s6 - s1); /* 0x24226: vsub.f32 s3, s6, s1 */
    s1 = (s2 * s0); /* 0x2422a: vmul.f32 s1, s2, s0 */
    s19 = (s3 * s0); /* 0x2422e: vmul.f32 s19, s3, s0 */
    *(float *)(sp + (0)) = s1; /* 0x24232: vstr s1, [sp] */
    ; /* 0x24236: ittee gt */
    if (!z && n == v) { r0 = (uintptr_t)((uint8_t *)state + 136); } /* 0x24238: ldrgt r0, [pc, #0x2a4] */
    if (!z && n == v) { r7 = r0 + (0x4b0); } /* 0x2423a: addgt.w r7, r0, #0x4b0 */
    ; /* 0x24240: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    ; /* 0x24244: itt le */
    if (z || n != v) { return; } /* 0x24248: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
L2424c: r0 = *(uint8_t *)(r10 + (0)); /* 0x2424c: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x24250: cmp r0, #0x0 */
    if (z) { goto L2484e; } /* 0x24252: beq.w 0x2484e */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x24256: ldr r5, [pc, #0x260] */
    s0 = *(float *)(r5 + (20)); /* 0x24258: vldr s0, [r5, #20] */
    s1 = *(float *)(r5 + (16)); /* 0x2425c: vldr s1, [r5, #16] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24260: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24264: vmrs APSR_nzcv, fpscr */
    if (z) { goto L2429a; } /* 0x24268: beq 0x2429a */
    s1 = 0x1.3607800000000p-1f; /* 0x2426a: vldr s1, [pc, #632] */
    s2 = 0x1.4d81e00000000p+1f; /* 0x2426e: vldr s2, [pc, #632] */
    s3 = -(s0); /* 0x24272: vneg.f32 s3, s0 */
    s4 = 0x1.64fc400000000p+0f; /* 0x24276: vldr s4, [pc, #628] */
    r0 = r5 + (0x58); /* 0x2427a: add.w r0, r5, #0x58 */
    s0 = (s0 + s2); /* 0x2427e: vadd.f32 s0, s0, s2 */
    s2 = (s3 - s4); /* 0x24282: vsub.f32 s2, s3, s4 */
    *(float *)(r0 + (0)) = s1; /* 0x24286: vstr s1, [r0] */
    r1 = r0 + (0x8); /* 0x2428a: add.w r1, r0, #0x8 */
    *(float *)(r0 + (4)) = s1; /* 0x2428e: vstr s1, [r0, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x24292: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s2; /* 0x24296: vstr s2, [r1, #4] */
L2429a: s2 = *(float *)(r5 + (8)); /* 0x2429a: vldr s2, [r5, #8] */
    s0 = *(float *)(sp + (0)); /* 0x2429e: vldr s0, [sp] */
    r0 = (uintptr_t)data;
    s1 = 2.500000e-01f; /* 0x242a4: vmov.f32 s1, #2.500000e-01 */
    s6 = (s2 + s0); /* 0x242a8: vadd.f32 s6, s2, s0 */
    r8 = r0 + (((uint32_t)r4 << 2)); /* 0x242ac: add.w r8, r0, r4, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x242b0: ldr r0, [pc, #0x204] */
    r11 = (uintptr_t)((uint8_t *)state + 2684); /* 0x242b2: ldr.w r11, [pc, #0x23c] */
    *(float *)(r0 + (8)) = s6; /* 0x242b6: vstr s6, [r0, #8] */
    s0 = *(float *)(r0 + (36)); /* 0x242ba: vldr s0, [r0, #36] */
    s0 = (s0 + s19); /* 0x242be: vadd.f32 s0, s0, s19 */
    *(float *)(r0 + (36)) = s0; /* 0x242c2: vstr s0, [r0, #36] */
    s0 = *(float *)(r8 + (0)); /* 0x242c6: vldr s0, [r8] */
    flags_add(r0, 0x48, &n, &z, &c, &v); r0 = r0 + (0x48); /* 0x242ca: adds r0, #0x48 */
    s1 = (s0 * s1); /* 0x242cc: vmul.f32 s1, s0, s1 */
    *(float *)(r0 + (0)) = s1; /* 0x242d0: vstr s1, [r0] */
    flags_sub(r0, 0x8, &n, &z, &c, &v); r0 = r0 - (0x8); /* 0x242d4: subs r0, #0x8 */
    s0 = *(float *)(r0 + (0)); /* 0x242d6: vldr s0, [r0] */
    s4 = *(float *)(r0 + (4)); /* 0x242da: vldr s4, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x242de: adds r0, #0x8 */
    s0 = (s1 * s0); /* 0x242e0: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x242e4: vldr s3, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x242e8: adds r0, #0x8 */
    r1 = r0 - (0x44); /* 0x242ea: sub.w r1, r0, #0x44 */
    s0 = s0 + (s3 * s4); /* 0x242ee: vmla.f32 s0, s3, s4 */
    s2 = *(float *)(r1 + (0)); /* 0x242f2: vldr s2, [r1] */
    s5 = *(float *)(r0 + (4)); /* 0x242f6: vldr s5, [r0, #4] */
    r1 = r0 - (0x8); /* 0x242fa: sub.w r1, r0, #0x8 */
    s0 = s0 - (s5 * s2); /* 0x242fe: vmls.f32 s0, s5, s2 */
    *(float *)(r0 + (0)) = s0; /* 0x24302: vstr s0, [r0] */
    *(float *)(r1 + (4)) = s1; /* 0x24306: vstr s1, [r1, #4] */
    *(float *)(r0 + (4)) = s0; /* 0x2430a: vstr s0, [r0, #4] */
    s7 = 0x1.cccccc0000000p-1f; /* 0x2430e: vldr s7, [pc, #484] */
    s2 = *(float *)(r11 + (0)); /* 0x24312: vldr s2, [r11] */
    s1 = s0; /* 0x24316: vmov.f32 s1, s0 */
    r0 = r11 - (0x78); /* 0x2431a: sub.w r0, r11, #0x78 */
    s1 = s1 + (s2 * s7); /* 0x2431e: vmla.f32 s1, s2, s7 */
    r1 = r0 - (0x1c); /* 0x24322: sub.w r1, r0, #0x1c */
    r2 = r0 - (0xc); /* 0x24326: sub.w r2, r0, #0xc */
    r6 = r0 + (0xa0); /* 0x2432a: add.w r6, r0, #0xa0 */
    *(float *)(r0 + (0)) = s1; /* 0x2432e: vstr s1, [r0] */
    s13 = *(float *)(r1 + (0)); /* 0x24332: vldr s13, [r1] */
    s2 = s1; /* 0x24336: vmov.f32 s2, s1 */
    s4 = *(float *)(r0 + (4)); /* 0x2433a: vldr s4, [r0, #4] */
    s1 = (s2 * s13); /* 0x2433e: vmul.f32 s1, s2, s13 */
    s10 = *(float *)(r1 + (4)); /* 0x24342: vldr s10, [r1, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x24346: vldr s3, [r0, #8] */
    s5 = *(float *)(r1 + (8)); /* 0x2434a: vldr s5, [r1, #8] */
    s1 = s1 + (s4 * s10); /* 0x2434e: vmla.f32 s1, s4, s10 */
    s16 = *(float *)(r0 + (12)); /* 0x24352: vldr s16, [r0, #12] */
    s9 = *(float *)(r1 + (12)); /* 0x24356: vldr s9, [r1, #12] */
    r1 = r0 + (0x10); /* 0x2435a: add.w r1, r0, #0x10 */
    s12 = *(float *)(r2 + (0)); /* 0x2435e: vldr s12, [r2] */
    s15 = *(float *)(r1 + (4)); /* 0x24362: vldr s15, [r1, #4] */
    s1 = s1 + (s3 * s5); /* 0x24366: vmla.f32 s1, s3, s5 */
    s8 = *(float *)(r2 + (4)); /* 0x2436a: vldr s8, [r2, #4] */
    s14 = *(float *)(r1 + (8)); /* 0x2436e: vldr s14, [r1, #8] */
    s11 = *(float *)(r2 + (8)); /* 0x24372: vldr s11, [r2, #8] */
    s17 = *(float *)(r1 + (12)); /* 0x24376: vldr s17, [r1, #12] */
    s1 = s1 + (s16 * s9); /* 0x2437a: vmla.f32 s1, s16, s9 */
    s1 = s1 - (s15 * s12); /* 0x2437e: vmls.f32 s1, s15, s12 */
    s1 = s1 - (s14 * s8); /* 0x24382: vmls.f32 s1, s14, s8 */
    s1 = s1 - (s17 * s11); /* 0x24386: vmls.f32 s1, s17, s11 */
    *(float *)(r1 + (0)) = s1; /* 0x2438a: vstr s1, [r1] */
    *(float *)(r0 + (12)) = s3; /* 0x2438e: vstr s3, [r0, #12] */
    *(float *)(r0 + (8)) = s4; /* 0x24392: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x24396: vstr s2, [r0, #4] */
    *(float *)(r1 + (12)) = s14; /* 0x2439a: vstr s14, [r1, #12] */
    *(float *)(r1 + (8)) = s15; /* 0x2439e: vstr s15, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x243a2: vstr s1, [r1, #4] */
    s1 = *(float *)(r6 + (0)); /* 0x243a6: vldr s1, [r6] */
    flags_add(r0, 0x20, &n, &z, &c, &v); r0 = r0 + (0x20); /* 0x243aa: adds r0, #0x20 */
    s0 = s0 + (s1 * s7); /* 0x243ac: vmla.f32 s0, s1, s7 */
    *(float *)(r0 + (0)) = s0; /* 0x243b0: vstr s0, [r0] */
    s1 = (s0 * s13); /* 0x243b4: vmul.f32 s1, s0, s13 */
    s7 = *(float *)(r0 + (4)); /* 0x243b8: vldr s7, [r0, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x243bc: vldr s3, [r0, #8] */
    s13 = *(float *)(r0 + (12)); /* 0x243c0: vldr s13, [r0, #12] */
    s1 = s1 + (s7 * s10); /* 0x243c4: vmla.f32 s1, s7, s10 */
    r1 = r0 + (0x10); /* 0x243c8: add.w r1, r0, #0x10 */
    s16 = 1.000000e+00f; /* 0x243cc: vmov.f32 s16, #1.000000e+00 */
    s4 = *(float *)(r1 + (4)); /* 0x243d0: vldr s4, [r1, #4] */
    s2 = *(float *)(r1 + (8)); /* 0x243d4: vldr s2, [r1, #8] */
    s10 = *(float *)(r1 + (12)); /* 0x243d8: vldr s10, [r1, #12] */
    s1 = s1 + (s3 * s5); /* 0x243dc: vmla.f32 s1, s3, s5 */
    s17 = (s16 / s6); /* 0x243e0: vdiv.f32 s17, s16, s6 */
    s1 = s1 + (s13 * s9); /* 0x243e4: vmla.f32 s1, s13, s9 */
    s1 = s1 - (s4 * s12); /* 0x243e8: vmls.f32 s1, s4, s12 */
    s1 = s1 - (s2 * s8); /* 0x243ec: vmls.f32 s1, s2, s8 */
    s1 = s1 - (s10 * s11); /* 0x243f0: vmls.f32 s1, s10, s11 */
    *(float *)(r1 + (0)) = s1; /* 0x243f4: vstr s1, [r1] */
    *(float *)(r0 + (12)) = s3; /* 0x243f8: vstr s3, [r0, #12] */
    *(float *)(r0 + (8)) = s7; /* 0x243fc: vstr s7, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x24400: vstr s0, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x24404: ldr r0, [pc, #0xb0] */
    *(float *)(r1 + (12)) = s2; /* 0x24406: vstr s2, [r1, #12] */
    *(float *)(r1 + (8)) = s4; /* 0x2440a: vstr s4, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x2440e: vstr s1, [r1, #4] */
    s0 = 0x1.921fb60000000p+2f; /* 0x24412: vldr s0, [pc, #228] */
    s1 = *(float *)(r0 + (0)); /* 0x24416: vldr s1, [r0] */
    s0 = (s6 * s0); /* 0x2441a: vmul.f32 s0, s6, s0 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x2441e: vcvt.f32.s32 s1, s1 */
    s0 = (s0 * s1); /* 0x24422: vmul.f32 s0, s0, s1 */
    s0 = stock_lfo(s0, false); /* 0x24426: bl 0x23b18 */
    s0 = stock_lfo_asin(s0); /* 0x2442a: bl 0x239ec */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x2442e: ldr r0, [pc, #0x88] */
    s1 = 0x1.45f3060000000p-1f; /* 0x24430: vldr s1, [pc, #200] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x24434: ldr r1, [pc, #0x80] */
    r0 = *(AliasWord *)(r0 + (0)); /* 0x24436: ldr r0, [r0] */
    s3 = (s0 * s1); /* 0x24438: vmul.f32 s3, s0, s1 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x2443c: adds r0, r0, #0x1 */
    *(AliasWord *)(r1 + (0)) = r0; /* 0x2443e: str r0, [r1] */
    s0 = from_bits(r0); /* 0x24440: vmov s0, r0 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x24444: vcvt.f32.s32 s0, s0 */
    fn = (s0 < s17); fz = (s0 == s17); fv = (s0 != s0 || s17 != s17); fc = !fn; /* 0x24448: vcmpe.f32 s0, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2444c: vmrs APSR_nzcv, fpscr */
    s6 = -(s3); /* 0x24450: vneg.f32 s6, s3 */
    ; /* 0x24454: itt ge */
    if (n == v) { r0 = 0x0; } /* 0x24456: movge r0, #0x0 */
    if (n == v) { *(AliasWord *)(r5 + (0)) = r0; } /* 0x24458: strge r0, [r5] */
    s2 = 5.000000e-01f; /* 0x2445a: vmov.f32 s2, #5.000000e-01 */
    s3 = (s3 + s16); /* 0x2445e: vadd.f32 s3, s3, s16 */
    s6 = (s6 + s16); /* 0x24462: vadd.f32 s6, s6, s16 */
    s5 = 0x1.5c00000000000p+7f; /* 0x24466: vldr s5, [pc, #152] */
    s0 = 2.000000e+00f; /* 0x2446a: vmov.f32 s0, #2.000000e+00 */
    s18 = (s3 * s2); /* 0x2446e: vmul.f32 s18, s3, s2 */
    s17 = (s6 * s2); /* 0x24472: vmul.f32 s17, s6, s2 */
    s1 = *(float *)(r5 + (20)); /* 0x24476: vldr s1, [r5, #20] */
    s3 = s0; /* 0x2447a: vmov.f32 s3, s0 */
    s6 = (s5 * s18); /* 0x2447e: vmul.f32 s6, s5, s18 */
    s2 = (s5 * s17); /* 0x24482: vmul.f32 s2, s5, s17 */
    s4 = 0x1.4000000000000p+6f; /* 0x24486: vldr s4, [pc, #124] */
    r0 = (uintptr_t)((uint8_t *)state + 2580); /* 0x2448a: ldr r0, [pc, #0x7c] */
    s3 = s3 + (s6 * s1); /* 0x2448c: vmla.f32 s3, s6, s1 */
    s0 = s0 + (s2 * s1); /* 0x24490: vmla.f32 s0, s2, s1 */
    r1 = (uintptr_t)((uint8_t *)state + 136); /* 0x24494: ldr r1, [pc, #0x48] */
    s1 = (s3 + s4); /* 0x24496: vadd.f32 s1, s3, s4 */
    s2 = (s0 + s4); /* 0x2449a: vadd.f32 s2, s0, s4 */
    s0 = *(float *)(r0 + (0)); /* 0x2449e: vldr s0, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 48); /* 0x244a2: ldr r0, [pc, #0x68] */
    s3 = from_bits((uint32_t)truncate_signed(s1)); /* 0x244a4: vcvt.s32.f32 s3, s1 */
    goto L24510; /* 0x244a8: b 0x24510 */
L24510: r2 = to_bits(s3); /* 0x24510: vmov r2, s3 */
    r3 = *(AliasWord *)(r0 + (0)); /* 0x24514: ldr r3, [r0] */
    lr = 0x0; /* 0x24516: mov.w lr, #0x0 */
    s3 = from_bits(r2); /* 0x2451a: vmov s3, r2 */
    r12 = r1 + (((uint32_t)r3 << 2)); /* 0x2451e: add.w r12, r1, r3, lsl #2 */
    flags_add(r3, 0x1, &n, &z, &c, &v); r3 = r3 + (0x1); /* 0x24522: adds r3, r3, #0x1 */
    s3 = (float)(int32_t)to_bits(s3); /* 0x24524: vcvt.f32.s32 s3, s3 */
    *(float *)(r12 + (0)) = s0; /* 0x24528: vstr s0, [r12] */
    flags_sub(r3, 0x12c, &n, &z, &c, &v); /* 0x2452c: cmp.w r3, #0x12c */
    *(AliasWord *)(r0 + (0)) = r3; /* 0x24530: str r3, [r0] */
    s1 = (s1 - s3); /* 0x24532: vsub.f32 s1, s1, s3 */
    ; /* 0x24536: it ge */
    if (n == v) { *(AliasWord *)(r0 + (0)) = lr; } /* 0x24538: strge.w lr, [r0] */
    r3 = (uintptr_t)((uint8_t *)state + 56); /* 0x2453c: ldr r3, [pc, #0x328] */
    r12 = *(AliasWord *)(r0 + (0)); /* 0x2453e: ldr.w r12, [r0] */
    flags_sub(r12, r2, &n, &z, &c, &v); r2 = r12 - (r2); /* 0x24542: subs.w r2, r12, r2 */
    *(AliasWord *)(r3 + (0)) = r2; /* 0x24546: str r2, [r3] */
    ; /* 0x24548: itt mi */
    if (n) { r2 = r2 + (0x12c); } /* 0x2454a: addmi.w r2, r2, #0x12c */
    if (n) { *(AliasWord *)(r3 + (0)) = r2; } /* 0x2454e: strmi r2, [r3] */
    r12 = r1 + (((uint32_t)r2 << 2)); /* 0x24550: add.w r12, r1, r2, lsl #2 */
    flags_sub(r2, 0x1, &n, &z, &c, &v); r2 = r2 - (0x1); /* 0x24554: subs r2, r2, #0x1 */
    s3 = *(float *)(r12 + (0)); /* 0x24556: vldr s3, [r12] */
    *(AliasWord *)(r3 + (0)) = r2; /* 0x2455a: str r2, [r3] */
    ; /* 0x2455c: itt mi */
    if (n) { r2 = r2 + (0x12c); } /* 0x2455e: addmi.w r2, r2, #0x12c */
    if (n) { *(AliasWord *)(r3 + (0)) = r2; } /* 0x24562: strmi r2, [r3] */
    r1 = r1 + (((uint32_t)r2 << 2)); /* 0x24564: add.w r1, r1, r2, lsl #2 */
    r2 = *(AliasWord *)(r0 + (0x4)); /* 0x24568: ldr r2, [r0, #0x4] */
    s4 = (s16 - s1); /* 0x2456a: vsub.f32 s4, s16, s1 */
    s0 = *(float *)(r1 + (0)); /* 0x2456e: vldr s0, [r1] */
    r1 = (uintptr_t)((uint8_t *)state + 2612); /* 0x24572: ldr r1, [pc, #0x2f8] */
    r12 = r7 + (((uint32_t)r2 << 2)); /* 0x24574: add.w r12, r7, r2, lsl #2 */
    flags_add(r2, 0x1, &n, &z, &c, &v); r2 = r2 + (0x1); /* 0x24578: adds r2, r2, #0x1 */
    s1 = (s0 * s1); /* 0x2457a: vmul.f32 s1, s0, s1 */
    s0 = from_bits((uint32_t)truncate_signed(s2)); /* 0x2457e: vcvt.s32.f32 s0, s2 */
    flags_sub(r2, 0x12c, &n, &z, &c, &v); /* 0x24582: cmp.w r2, #0x12c */
    s1 = s1 + (s3 * s4); /* 0x24586: vmla.f32 s1, s3, s4 */
    s3 = *(float *)(r1 + (0)); /* 0x2458a: vldr s3, [r1] */
    r1 = to_bits(s0); /* 0x2458e: vmov r1, s0 */
    *(float *)(r12 + (0)) = s3; /* 0x24592: vstr s3, [r12] */
    *(AliasWord *)(r0 + (0x4)) = r2; /* 0x24596: str r2, [r0, #0x4] */
    s0 = from_bits(r1); /* 0x24598: vmov s0, r1 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x2459c: vcvt.f32.s32 s0, s0 */
    s2 = (s2 - s0); /* 0x245a0: vsub.f32 s2, s2, s0 */
    ; /* 0x245a4: it ge */
    if (n == v) { *(AliasWord *)(r0 + (0x4)) = lr; } /* 0x245a6: strge.w lr, [r0, #0x4] */
    r0 = *(AliasWord *)(r0 + (0x4)); /* 0x245aa: ldr r0, [r0, #0x4] */
    flags_sub(r0, r1, &n, &z, &c, &v); r0 = r0 - (r1); /* 0x245ac: subs r0, r0, r1 */
    *(AliasWord *)(r3 + (0x4)) = r0; /* 0x245ae: str r0, [r3, #0x4] */
    ; /* 0x245b0: itt mi */
    if (n) { r0 = r0 + (0x12c); } /* 0x245b2: addmi.w r0, r0, #0x12c */
    if (n) { *(AliasWord *)(r3 + (0x4)) = r0; } /* 0x245b6: strmi r0, [r3, #0x4] */
    r1 = r7 + (((uint32_t)r0 << 2)); /* 0x245b8: add.w r1, r7, r0, lsl #2 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); r0 = r0 - (0x1); /* 0x245bc: subs r0, r0, #0x1 */
    s3 = *(float *)(r1 + (0)); /* 0x245be: vldr s3, [r1] */
    *(AliasWord *)(r3 + (0x4)) = r0; /* 0x245c2: str r0, [r3, #0x4] */
    ; /* 0x245c4: itt mi */
    if (n) { r0 = r0 + (0x12c); } /* 0x245c6: addmi.w r0, r0, #0x12c */
    if (n) { *(AliasWord *)(r3 + (0x4)) = r0; } /* 0x245ca: strmi r0, [r3, #0x4] */
    r0 = r7 + (((uint32_t)r0 << 2)); /* 0x245cc: add.w r0, r7, r0, lsl #2 */
    s4 = (s16 - s2); /* 0x245d0: vsub.f32 s4, s16, s2 */
    s0 = *(float *)(r0 + (0)); /* 0x245d4: vldr s0, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 104); /* 0x245d8: ldr r0, [pc, #0x294] */
    s2 = (s0 * s2); /* 0x245da: vmul.f32 s2, s0, s2 */
    *(float *)(r0 + (0)) = s1; /* 0x245de: vstr s1, [r0] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x245e2: adds r0, #0x8 */
    r2 = r0 - (0x18); /* 0x245e4: sub.w r2, r0, #0x18 */
    s2 = s2 + (s3 * s4); /* 0x245e8: vmla.f32 s2, s3, s4 */
    s6 = *(float *)(r2 + (0)); /* 0x245ec: vldr s6, [r2] */
    r2 = r0 - (0x8); /* 0x245f0: sub.w r2, r0, #0x8 */
    r1 = r0 - (0x10); /* 0x245f4: sub.w r1, r0, #0x10 */
    s8 = *(float *)(r2 + (4)); /* 0x245f8: vldr s8, [r2, #4] */
    r2 = r0 - (0x18); /* 0x245fc: sub.w r2, r0, #0x18 */
    s4 = (s1 * s6); /* 0x24600: vmul.f32 s4, s1, s6 */
    s5 = *(float *)(r2 + (4)); /* 0x24604: vldr s5, [r2, #4] */
    s0 = *(float *)(r0 + (4)); /* 0x24608: vldr s0, [r0, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x2460c: vldr s3, [r1, #4] */
    s4 = s4 + (s8 * s5); /* 0x24610: vmla.f32 s4, s8, s5 */
    s7 = *(float *)(r1 + (0)); /* 0x24614: vldr s7, [r1] */
    r1 = r0 - (0x8); /* 0x24618: sub.w r1, r0, #0x8 */
    s4 = s4 - (s0 * s3); /* 0x2461c: vmls.f32 s4, s0, s3 */
    s0 = (s4 / s7); /* 0x24620: vdiv.f32 s0, s4, s7 */
    s4 = (s2 * s6); /* 0x24624: vmul.f32 s4, s2, s6 */
    *(float *)(r0 + (0)) = s0; /* 0x24628: vstr s0, [r0] */
    *(float *)(r1 + (4)) = s1; /* 0x2462c: vstr s1, [r1, #4] */
    *(float *)(r0 + (4)) = s0; /* 0x24630: vstr s0, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x24634: adds r0, #0x8 */
    r1 = r0 + (0x8); /* 0x24636: add.w r1, r0, #0x8 */
    *(float *)(r0 + (0)) = s2; /* 0x2463a: vstr s2, [r0] */
    s6 = *(float *)(r0 + (4)); /* 0x2463e: vldr s6, [r0, #4] */
    s1 = *(float *)(r1 + (4)); /* 0x24642: vldr s1, [r1, #4] */
    s4 = s4 + (s6 * s5); /* 0x24646: vmla.f32 s4, s6, s5 */
    s4 = s4 - (s1 * s3); /* 0x2464a: vmls.f32 s4, s1, s3 */
    s1 = (s4 / s7); /* 0x2464e: vdiv.f32 s1, s4, s7 */
    *(float *)(r1 + (0)) = s1; /* 0x24652: vstr s1, [r1] */
    *(float *)(r0 + (4)) = s2; /* 0x24656: vstr s2, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 2664); /* 0x2465a: ldr r0, [pc, #0x218] */
    *(float *)(r1 + (4)) = s1; /* 0x2465c: vstr s1, [r1, #4] */
    r1 = r0 - (0x24); /* 0x24660: sub.w r1, r0, #0x24 */
    *(float *)(r0 + (0)) = s0; /* 0x24664: vstr s0, [r0] */
    s9 = *(float *)(r1 + (0)); /* 0x24668: vldr s9, [r1] */
    s5 = *(float *)(r0 + (4)); /* 0x2466c: vldr s5, [r0, #4] */
    s15 = *(float *)(r1 + (4)); /* 0x24670: vldr s15, [r1, #4] */
    s16 = (s0 * s9); /* 0x24674: vmul.f32 s16, s0, s9 */
    s20 = *(float *)(r0 + (8)); /* 0x24678: vldr s20, [r0, #8] */
    s14 = *(float *)(r1 + (8)); /* 0x2467c: vldr s14, [r1, #8] */
    s8 = *(float *)(r0 + (12)); /* 0x24680: vldr s8, [r0, #12] */
    s16 = s16 + (s5 * s15); /* 0x24684: vmla.f32 s16, s5, s15 */
    s13 = *(float *)(r1 + (12)); /* 0x24688: vldr s13, [r1, #12] */
    s21 = *(float *)(r0 + (16)); /* 0x2468c: vldr s21, [r0, #16] */
    s12 = *(float *)(r1 + (16)); /* 0x24690: vldr s12, [r1, #16] */
    r2 = r0 - (0x10); /* 0x24694: sub.w r2, r0, #0x10 */
    s11 = *(float *)(r11 + (4)); /* 0x24698: vldr s11, [r11, #4] */
    s16 = s16 + (s20 * s14); /* 0x2469c: vmla.f32 s16, s20, s14 */
    s7 = *(float *)(r2 + (0)); /* 0x246a0: vldr s7, [r2] */
    s6 = *(float *)(r11 + (8)); /* 0x246a4: vldr s6, [r11, #8] */
    s4 = *(float *)(r2 + (4)); /* 0x246a8: vldr s4, [r2, #4] */
    s3 = *(float *)(r11 + (12)); /* 0x246ac: vldr s3, [r11, #12] */
    s2 = *(float *)(r2 + (8)); /* 0x246b0: vldr s2, [r2, #8] */
    s16 = s16 + (s8 * s13); /* 0x246b4: vmla.f32 s16, s8, s13 */
    s22 = *(float *)(r11 + (16)); /* 0x246b8: vldr s22, [r11, #16] */
    s10 = *(float *)(r2 + (12)); /* 0x246bc: vldr s10, [r2, #12] */
    s16 = s16 + (s21 * s12); /* 0x246c0: vmla.f32 s16, s21, s12 */
    s16 = s16 - (s11 * s7); /* 0x246c4: vmls.f32 s16, s11, s7 */
    s16 = s16 - (s6 * s4); /* 0x246c8: vmls.f32 s16, s6, s4 */
    s16 = s16 - (s3 * s2); /* 0x246cc: vmls.f32 s16, s3, s2 */
    s16 = s16 - (s22 * s10); /* 0x246d0: vmls.f32 s16, s22, s10 */
    *(float *)(r11 + (0)) = s16; /* 0x246d4: vstr s16, [r11] */
    *(float *)(r0 + (16)) = s8; /* 0x246d8: vstr s8, [r0, #16] */
    *(float *)(r0 + (12)) = s20; /* 0x246dc: vstr s20, [r0, #12] */
    *(float *)(r0 + (8)) = s5; /* 0x246e0: vstr s5, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x246e4: vstr s0, [r0, #4] */
    *(float *)(r11 + (16)) = s3; /* 0x246e8: vstr s3, [r11, #16] */
    *(float *)(r11 + (12)) = s6; /* 0x246ec: vstr s6, [r11, #12] */
    *(float *)(r11 + (8)) = s11; /* 0x246f0: vstr s11, [r11, #8] */
    flags_add(r0, 0x28, &n, &z, &c, &v); r0 = r0 + (0x28); /* 0x246f4: adds r0, #0x28 */
    *(float *)(r11 + (4)) = s16; /* 0x246f6: vstr s16, [r11, #4] */
    *(float *)(r0 + (0)) = s1; /* 0x246fa: vstr s1, [r0] */
    s0 = (s1 * s9); /* 0x246fe: vmul.f32 s0, s1, s9 */
    s11 = *(float *)(r0 + (4)); /* 0x24702: vldr s11, [r0, #4] */
    s9 = *(float *)(r0 + (8)); /* 0x24706: vldr s9, [r0, #8] */
    s8 = *(float *)(r0 + (12)); /* 0x2470a: vldr s8, [r0, #12] */
    s0 = s0 + (s11 * s15); /* 0x2470e: vmla.f32 s0, s11, s15 */
    s21 = *(float *)(r0 + (16)); /* 0x24712: vldr s21, [r0, #16] */
    s6 = *(float *)(r6 + (4)); /* 0x24716: vldr s6, [r6, #4] */
    s5 = *(float *)(r6 + (8)); /* 0x2471a: vldr s5, [r6, #8] */
    s3 = *(float *)(r6 + (12)); /* 0x2471e: vldr s3, [r6, #12] */
    s20 = *(float *)(r6 + (16)); /* 0x24722: vldr s20, [r6, #16] */
    s0 = s0 + (s9 * s14); /* 0x24726: vmla.f32 s0, s9, s14 */
    r11 = (uintptr_t)((uint8_t *)state + 80); /* 0x2472a: ldr.w r11, [pc, #0x14c] */
    s0 = s0 + (s8 * s13); /* 0x2472e: vmla.f32 s0, s8, s13 */
    s0 = s0 + (s21 * s12); /* 0x24732: vmla.f32 s0, s21, s12 */
    s0 = s0 - (s6 * s7); /* 0x24736: vmls.f32 s0, s6, s7 */
    s0 = s0 - (s5 * s4); /* 0x2473a: vmls.f32 s0, s5, s4 */
    s0 = s0 - (s3 * s2); /* 0x2473e: vmls.f32 s0, s3, s2 */
    s0 = s0 - (s20 * s10); /* 0x24742: vmls.f32 s0, s20, s10 */
    *(float *)(r6 + (0)) = s0; /* 0x24746: vstr s0, [r6] */
    *(float *)(r0 + (16)) = s8; /* 0x2474a: vstr s8, [r0, #16] */
    *(float *)(r0 + (12)) = s9; /* 0x2474e: vstr s9, [r0, #12] */
    *(float *)(r0 + (8)) = s11; /* 0x24752: vstr s11, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x24756: vstr s1, [r0, #4] */
    *(float *)(r6 + (16)) = s3; /* 0x2475a: vstr s3, [r6, #16] */
    *(float *)(r6 + (12)) = s5; /* 0x2475e: vstr s5, [r6, #12] */
    *(float *)(r6 + (8)) = s6; /* 0x24762: vstr s6, [r6, #8] */
    *(float *)(r6 + (4)) = s0; /* 0x24766: vstr s0, [r6, #4] */
    const float dry_scale = 0x1.11105ep-4f;
    const float dry_level = *(float *)r11 * dry_scale;
    const float wet_level = *(float *)(r5 + 36);
    *(float *)r8 = mix_chorus(s18, s16, wet_level, dry_level);
    *(float *)(r8 + 4) = mix_chorus(s17, s0, wet_level, dry_level); goto L2484e;
L2484e: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x2484e: adds r4, r4, #0x2 */
    flags_sub(r4, r9, &n, &z, &c, &v); /* 0x24850: cmp r4, r9 */
    if (n != v) { goto L2424c; } /* 0x24852: blt.w 0x2424c */
    ; /* 0x24858: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x2485e: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
