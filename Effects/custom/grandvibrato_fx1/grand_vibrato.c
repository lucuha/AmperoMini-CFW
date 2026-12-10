/* C transcription of GrandVibrato. Stock FX1 SHA-256: 156fce2e0931096fb2e024f59a09baa53dc2ad528847af1c9f3700eb5ec2b03b */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[704];

#include "delay.h"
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
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s16 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23cf8: push {r4, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23cfa: ldr r2, [pc, #0x22c] */
    ; /* 0x23cfc: vpush {d8} */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x23d00: ldrh r1, [r0] */
    s1 = *(float *)(r2 + (0)); /* 0x23d02: vldr s1, [r2] */
    s0 = from_bits(r1); /* 0x23d06: vmov s0, r1 */
    s2 = (float)to_bits(s0); /* 0x23d0a: vcvt.f32.u32 s2, s0 */
    s0 = 0x1.cccccc0000000p-1f; /* 0x23d0e: vldr s0, [pc, #540] */
    s16 = 0x1.99999a0000000p-4f; /* 0x23d12: vldr s16, [pc, #540] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23d16: ldr r1, [pc, #0x21c] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23d18: movs r4, #0x0 */
    s1 = (s2 * s1); /* 0x23d1a: vmul.f32 s1, s2, s1 */
    s16 = s16 + (s1 * s0); /* 0x23d1e: vmla.f32 s16, s1, s0 */
    *(float *)(r1 + (16)) = s16; /* 0x23d22: vstr s16, [r1, #16] */
    r1 = *(uint16_t *)(r0 + (0x2)); /* 0x23d26: ldrh r1, [r0, #0x2] */
    s0 = from_bits(r1); /* 0x23d28: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23d2c: ldr r1, [pc, #0x204] */
    s0 = (float)to_bits(s0); /* 0x23d2e: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (24)) = s0; /* 0x23d32: vstr s0, [r1, #24] */
    r1 = *(uint16_t *)(r0 + (0x4)); /* 0x23d36: ldrh r1, [r0, #0x4] */
    s1 = *(float *)(r2 + (0)); /* 0x23d38: vldr s1, [r2] */
    s0 = from_bits(r1); /* 0x23d3c: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23d40: ldr r1, [pc, #0x1f0] */
    s0 = (float)to_bits(s0); /* 0x23d42: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23d46: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (32)) = s0; /* 0x23d4a: vstr s0, [r1, #32] */
    r2 = *(uint16_t *)(r0 + (0x6)); /* 0x23d4e: ldrh r2, [r0, #0x6] */
    s1 = 0x0.0p+0f; /* 0x23d50: vldr s1, [pc, #484] */
    s0 = from_bits(r2); /* 0x23d54: vmov s0, r2 */
    r0 = r1 + (0x2c); /* 0x23d58: add.w r0, r1, #0x2c */
    r2 = r0 - (0x2c); /* 0x23d5c: sub.w r2, r0, #0x2c */
    s0 = (float)to_bits(s0); /* 0x23d60: vcvt.f32.u32 s0, s0 */
    r1 = r0 + (0x8); /* 0x23d64: add.w r1, r0, #0x8 */
    *(float *)(r2 + (40)) = s0; /* 0x23d68: vstr s0, [r2, #40] */
    *(AliasWord *)(r2 + (0)) = r4; /* 0x23d6c: str r4, [r2] */
    *(float *)(r2 + (8)) = s1; /* 0x23d6e: vstr s1, [r2, #8] */
    *(AliasWord *)(r0 + (0)) = r4; /* 0x23d72: str r4, [r0] */
    *(AliasWord *)(r0 + (0x4)) = r4; /* 0x23d74: str r4, [r0, #0x4] */
    *(AliasWord *)(r1 + (0)) = r4; /* 0x23d76: str r4, [r1] */
    r0 = (uintptr_t)((uint8_t *)state + 140); /* 0x23d78: ldr r0, [pc, #0x1c0] */
    *(AliasWord *)(r1 + (0x4)) = r4; /* 0x23d7a: str r4, [r1, #0x4] */
    r1 = 0x960; /* 0x23d7c: mov.w r1, #0x960 */
    memset((void*)r0, 0, r1); /* 0x23d80: bl 0x238b2 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x23d84: ldr r0, [pc, #0x1ac] */
    s0 = 1.000000e+00f; /* 0x23d86: vmov.f32 s0, #1.000000e+00 */
    r1 = r0; /* 0x23d8a: mov r1, r0 */
    *(AliasWord *)(r0 + (0x4c)) = r4; /* 0x23d8c: str r4, [r0, #0x4c] */
    *(AliasWord *)(r0 + (0x50)) = r4; /* 0x23d8e: str r4, [r0, #0x50] */
    r0 = (uintptr_t)((uint8_t *)state + 2188); /* 0x23d90: ldr r0, [pc, #0x1ac] */
    *(AliasWord *)(r1 + (0x54)) = r4; /* 0x23d92: str r4, [r1, #0x54] */
    *(AliasWord *)(r1 + (0x58)) = r4; /* 0x23d94: str r4, [r1, #0x58] */
    *(AliasWord *)(r0 + (0x180)) = r4; /* 0x23d96: str.w r4, [r0, #0x180] */
    *(AliasWord *)(r0 + (0x184)) = r4; /* 0x23d9a: str.w r4, [r0, #0x184] */
    *(AliasWord *)(r0 + (0x188)) = r4; /* 0x23d9e: str.w r4, [r0, #0x188] */
    *(AliasWord *)(r0 + (0x18c)) = r4; /* 0x23da2: str.w r4, [r0, #0x18c] */
    *(AliasWord *)(r0 + (0x190)) = r4; /* 0x23da6: str.w r4, [r0, #0x190] */
    *(AliasWord *)(r0 + (0x194)) = r4; /* 0x23daa: str.w r4, [r0, #0x194] */
    *(AliasWord *)(r0 + (0x198)) = r4; /* 0x23dae: str.w r4, [r0, #0x198] */
    *(AliasWord *)(r0 + (0x19c)) = r4; /* 0x23db2: str.w r4, [r0, #0x19c] */
    *(AliasWord *)(r0 + (0x1a0)) = r4; /* 0x23db6: str.w r4, [r0, #0x1a0] */
    *(AliasWord *)(r0 + (0x1a4)) = r4; /* 0x23dba: str.w r4, [r0, #0x1a4] */
    *(AliasWord *)(r0 + (0x1a8)) = r4; /* 0x23dbe: str.w r4, [r0, #0x1a8] */
    *(AliasWord *)(r0 + (0x1ac)) = r4; /* 0x23dc2: str.w r4, [r0, #0x1ac] */
    *(AliasWord *)(r0 + (0x1b0)) = r4; /* 0x23dc6: str.w r4, [r0, #0x1b0] */
    *(AliasWord *)(r0 + (0x1b4)) = r4; /* 0x23dca: str.w r4, [r0, #0x1b4] */
    *(AliasWord *)(r0 + (0x1b8)) = r4; /* 0x23dce: str.w r4, [r0, #0x1b8] */
    *(AliasWord *)(r0 + (0x1bc)) = r4; /* 0x23dd2: str.w r4, [r0, #0x1bc] */
    *(AliasWord *)(r1 + (0x6c)) = r4; /* 0x23dd6: str r4, [r1, #0x6c] */
    *(AliasWord *)(r1 + (0x70)) = r4; /* 0x23dd8: str r4, [r1, #0x70] */
    *(AliasWord *)(r1 + (0x74)) = r4; /* 0x23dda: str r4, [r1, #0x74] */
    *(AliasWord *)(r1 + (0x78)) = r4; /* 0x23ddc: str r4, [r1, #0x78] */
    *(AliasWord *)(r1 + (0x7c)) = r4; /* 0x23dde: str r4, [r1, #0x7c] */
    *(AliasWord *)(r1 + (0x80)) = r4; /* 0x23de0: str.w r4, [r1, #0x80] */
    *(AliasWord *)(r1 + (0x84)) = r4; /* 0x23de4: str.w r4, [r1, #0x84] */
    *(AliasWord *)(r1 + (0x88)) = r4; /* 0x23de8: str.w r4, [r1, #0x88] */
    *(AliasWord *)(r0 + (0x1e8)) = r4; /* 0x23dec: str.w r4, [r0, #0x1e8] */
    *(AliasWord *)(r0 + (0x1ec)) = r4; /* 0x23df0: str.w r4, [r0, #0x1ec] */
    *(AliasWord *)(r0 + (0x1f0)) = r4; /* 0x23df4: str.w r4, [r0, #0x1f0] */
    *(AliasWord *)(r0 + (0x1f4)) = r4; /* 0x23df8: str.w r4, [r0, #0x1f4] */
    *(AliasWord *)(r0 + (0x1f8)) = r4; /* 0x23dfc: str.w r4, [r0, #0x1f8] */
    *(AliasWord *)(r0 + (0x1fc)) = r4; /* 0x23e00: str.w r4, [r0, #0x1fc] */
    *(AliasWord *)(r0 + (0x200)) = r4; /* 0x23e04: str.w r4, [r0, #0x200] */
    *(AliasWord *)(r0 + (0x204)) = r4; /* 0x23e08: str.w r4, [r0, #0x204] */
    *(AliasWord *)(r0 + (0x208)) = r4; /* 0x23e0c: str.w r4, [r0, #0x208] */
    *(AliasWord *)(r0 + (0x20c)) = r4; /* 0x23e10: str.w r4, [r0, #0x20c] */
    *(AliasWord *)(r0 + (0x210)) = r4; /* 0x23e14: str.w r4, [r0, #0x210] */
    *(AliasWord *)(r0 + (0x214)) = r4; /* 0x23e18: str.w r4, [r0, #0x214] */
    *(AliasWord *)(r0 + (0x218)) = r4; /* 0x23e1c: str.w r4, [r0, #0x218] */
    *(AliasWord *)(r0 + (0x21c)) = r4; /* 0x23e20: str.w r4, [r0, #0x21c] */
    *(AliasWord *)(r0 + (0x220)) = r4; /* 0x23e24: str.w r4, [r0, #0x220] */
    s1 = 0x1.7f185c0000000p+5f; /* 0x23e28: vldr s1, [pc, #280] */
    *(AliasWord *)(r0 + (0x224)) = r4; /* 0x23e2c: str.w r4, [r0, #0x224] */
    r3 = r1 + (0x3c); /* 0x23e30: add.w r3, r1, #0x3c */
    *(AliasWord *)(r0 + (0x228)) = r4; /* 0x23e34: str.w r4, [r0, #0x228] */
    r12 = r1 + (0x44); /* 0x23e38: add.w r12, r1, #0x44 */
    *(AliasWord *)(r0 + (0x22c)) = r4; /* 0x23e3c: str.w r4, [r0, #0x22c] */
    r2 = r0 + (0x160); /* 0x23e40: add.w r2, r0, #0x160 */
    *(AliasWord *)(r0 + (0x230)) = r4; /* 0x23e44: str.w r4, [r0, #0x230] */
    r1 = r0 + (0x170); /* 0x23e48: add.w r1, r0, #0x170 */
    s2 = -0x1.7f0e800000000p+5f; /* 0x23e4c: vldr s2, [pc, #248] */
    *(AliasWord *)(r0 + (0x234)) = r4; /* 0x23e50: str.w r4, [r0, #0x234] */
    *(float *)(r3 + (0)) = s1; /* 0x23e54: vstr s1, [r3] */
    s3 = -0x1.fd89260000000p-1f; /* 0x23e58: vldr s3, [pc, #240] */
    *(float *)(r3 + (4)) = s2; /* 0x23e5c: vstr s2, [r3, #4] */
    s4 = 0x1.f8842a0000000p-4f; /* 0x23e60: vldr s4, [pc, #236] */
    *(float *)(r12 + (0)) = s0; /* 0x23e64: vstr s0, [r12] */
    s5 = 0x1.1fccf80000000p-3f; /* 0x23e68: vldr s5, [pc, #232] */
    *(float *)(r12 + (4)) = s3; /* 0x23e6c: vstr s3, [r12, #4] */
    s6 = -0x1.6a589c0000000p-4f; /* 0x23e70: vldr s6, [pc, #228] */
    *(float *)(r2 + (0)) = s4; /* 0x23e74: vstr s4, [r2] */
    s7 = -0x1.b16e640000000p-4f; /* 0x23e78: vldr s7, [pc, #224] */
    *(float *)(r2 + (4)) = s5; /* 0x23e7c: vstr s5, [r2, #4] */
    *(float *)(r2 + (8)) = s6; /* 0x23e80: vstr s6, [r2, #8] */
    s8 = -0x1.5d94700000000p+0f; /* 0x23e84: vldr s8, [pc, #216] */
    s9 = 0x1.9235800000000p-1f; /* 0x23e88: vldr s9, [pc, #216] */
    s10 = -0x1.9540b60000000p-3f; /* 0x23e8c: vldr s10, [pc, #216] */
    *(float *)(r2 + (12)) = s7; /* 0x23e90: vstr s7, [r2, #12] */
    *(float *)(r1 + (0)) = s0; /* 0x23e94: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s8; /* 0x23e98: vstr s8, [r1, #4] */
    *(float *)(r1 + (8)) = s9; /* 0x23e9c: vstr s9, [r1, #8] */
    s2 = 0x1.4d81e00000000p+1f; /* 0x23ea0: vldr s2, [pc, #204] */
    *(float *)(r1 + (12)) = s10; /* 0x23ea4: vstr s10, [r1, #12] */
    s1 = 0x1.3607800000000p-1f; /* 0x23ea8: vldr s1, [pc, #192] */
    r0 = r3 + (0x20); /* 0x23eac: add.w r0, r3, #0x20 */
    s4 = 0x1.64fc400000000p+0f; /* 0x23eb0: vldr s4, [pc, #192] */
    s3 = -(s16); /* 0x23eb4: vneg.f32 s3, s16 */
    s2 = (s16 + s2); /* 0x23eb8: vadd.f32 s2, s16, s2 */
    *(float *)(r0 + (0)) = s1; /* 0x23ebc: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23ec0: vstr s1, [r0, #4] */
    r1 = r0 + (0x8); /* 0x23ec4: add.w r1, r0, #0x8 */
    s3 = (s3 - s4); /* 0x23ec8: vsub.f32 s3, s3, s4 */
    *(float *)(r1 + (0)) = s2; /* 0x23ecc: vstr s2, [r1] */
    s2 = 0x1.a590b60000000p-4f; /* 0x23ed0: vldr s2, [pc, #168] */
    *(float *)(r1 + (4)) = s3; /* 0x23ed4: vstr s3, [r1, #4] */
    s3 = 0x1.a590b60000000p-6f; /* 0x23ed8: vldr s3, [pc, #156] */
    r1 = r2 + (0x60); /* 0x23edc: add.w r1, r2, #0x60 */
    s1 = 0x1.3c2c880000000p-3f; /* 0x23ee0: vldr s1, [pc, #156] */
    *(float *)(r1 + (0)) = s3; /* 0x23ee4: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s2; /* 0x23ee8: vstr s2, [r1, #4] */
    *(float *)(r1 + (8)) = s1; /* 0x23eec: vstr s1, [r1, #8] */
    *(float *)(r1 + (12)) = s2; /* 0x23ef0: vstr s2, [r1, #12] */
    r0 = r1 + (0x14); /* 0x23ef4: add.w r0, r1, #0x14 */
    s4 = -0x1.9534040000000p-4f; /* 0x23ef8: vldr s4, [pc, #136] */
    *(float *)(r1 + (16)) = s3; /* 0x23efc: vstr s3, [r1, #16] */
    s5 = -0x1.eacbea0000000p-3f; /* 0x23f00: vldr s5, [pc, #132] */
    *(float *)(r0 + (0)) = s0; /* 0x23f04: vstr s0, [r0] */
    s6 = -0x1.b5d13c0000000p-4f; /* 0x23f08: vldr s6, [pc, #128] */
    *(float *)(r0 + (4)) = s4; /* 0x23f0c: vstr s4, [r0, #4] */
    s7 = -0x1.24900a0000000p-3f; /* 0x23f10: vldr s7, [pc, #124] */
    *(float *)(r0 + (8)) = s5; /* 0x23f14: vstr s5, [r0, #8] */
    *(float *)(r0 + (12)) = s6; /* 0x23f18: vstr s6, [r0, #12] */
    *(float *)(r0 + (16)) = s7; /* 0x23f1c: vstr s7, [r0, #16] */
    ; /* 0x23f20: vpop {d8} */
    return; /* 0x23f24: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s3 = 0, s30 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23f98: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23f9c: ldr.w r12, [pc, #0x400] */
    r9 = r1; /* 0x23fa0: mov r9, r1 */
    ; /* 0x23fa2: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r10 = (uintptr_t)on; r3 = (uintptr_t)tap;
    r0 = *(uint16_t *)(r2 + (0)); /* 0x23faa: ldrh r0, [r2] */
    s2 = 0x1.cccccc0000000p-1f; /* 0x23fac: vldr s2, [pc, #1012] */
    s1 = 0x1.99999a0000000p-4f; /* 0x23fb0: vldr s1, [pc, #1012] */
    s0 = from_bits(r0); /* 0x23fb4: vmov s0, r0 */
    s3 = *(float *)(r12 + (0)); /* 0x23fb8: vldr s3, [r12] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23fbc: ldr r1, [pc, #0x3ec] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23fbe: movs r4, #0x0 */
    s0 = (float)to_bits(s0); /* 0x23fc0: vcvt.f32.u32 s0, s0 */
    s25 = 2.500000e-01f; /* 0x23fc4: vmov.f32 s25, #2.500000e-01 */
    s24 = 5.000000e-01f; /* 0x23fc8: vmov.f32 s24, #5.000000e-01 */
    s23 = 1.000000e+00f; /* 0x23fcc: vmov.f32 s23, #1.000000e+00 */
    s0 = (s0 * s3); /* 0x23fd0: vmul.f32 s0, s0, s3 */
    s1 = s1 + (s0 * s2); /* 0x23fd4: vmla.f32 s1, s0, s2 */
    *(float *)(r1 + (12)) = s1; /* 0x23fd8: vstr s1, [r1, #12] */
    r0 = *(uint16_t *)(r2 + (0x2)); /* 0x23fdc: ldrh r0, [r2, #0x2] */
    s0 = from_bits(r0); /* 0x23fde: vmov s0, r0 */
    s2 = (float)to_bits(s0); /* 0x23fe2: vcvt.f32.u32 s2, s0 */
    *(float *)(r1 + (20)) = s2; /* 0x23fe6: vstr s2, [r1, #20] */
    r0 = *(uint16_t *)(r2 + (0x4)); /* 0x23fea: ldrh r0, [r2, #0x4] */
    s2 = from_bits((uint32_t)truncate_signed(s2)); /* 0x23fec: vcvt.s32.f32 s2, s2 */
    s0 = from_bits(r0); /* 0x23ff0: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x23ff4: vcvt.f32.u32 s0, s0 */
    s4 = (s0 * s3); /* 0x23ff8: vmul.f32 s4, s0, s3 */
    *(float *)(r1 + (28)) = s4; /* 0x23ffc: vstr s4, [r1, #28] */
    r0 = *(uint16_t *)(r2 + (0x6)); /* 0x24000: ldrh r0, [r2, #0x6] */
    s0 = from_bits(r0); /* 0x24002: vmov s0, r0 */
    r0 = to_bits(s2); /* 0x24006: vmov r0, s2 */
    s0 = (float)to_bits(s0); /* 0x2400a: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (36)) = s0; /* 0x2400e: vstr s0, [r1, #36] */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x24012: vcvt.s32.f32 s0, s0 */
    r3 = *(uint16_t *)(r3 + (0)); /* 0x24016: ldrh r3, [r3] */
    r2 = to_bits(s0); /* 0x24018: vmov r2, s0 */
    s0 = 2.000000e+00f; /* 0x2401c: vmov.f32 s0, #2.000000e+00 */
    flags_sub(r2, 0x1, &n, &z, &c, &v); /* 0x24020: cmp r2, #0x1 */
    if (z) { goto L2406c; } /* 0x24022: beq 0x2406c */
    r2 = (uintptr_t)((const uint8_t *)rate_curve + 0); /* 0x24024: ldr r2, [pc, #0x388] */
    r0 = r2 + (((uint32_t)r0 << 2)); /* 0x24026: add.w r0, r2, r0, lsl #2 */
    s3 = 0x1.d6cb720000000p-13f; /* 0x2402a: vldr s3, [pc, #904] */
    s2 = 0x1.305a240000000p-19f; /* 0x2402e: vldr s2, [pc, #904] */
    s0 = *(float *)(r0 + (0)); /* 0x24032: vldr s0, [r0] */
    s2 = s2 + (s0 * s3); /* 0x24036: vmla.f32 s2, s0, s3 */
    ; /* 0x2403a: nop  */
L2403c: *(float *)(r1 + (4)) = s2; /* 0x2403c: vstr s2, [r1, #4] */
    s0 = *(float *)(r1 + (16)); /* 0x24040: vldr s0, [r1, #16] */
    s3 = 0x1.0624de0000000p-10f; /* 0x24044: vldr s3, [pc, #884] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24048: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2404c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L240f8; } /* 0x24050: beq 0x240f8 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24052: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24056: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L240ea; } /* 0x2405a: ble 0x240ea */
    s0 = (s0 + s3); /* 0x2405c: vadd.f32 s0, s0, s3 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24060: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24064: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L240fc; } /* 0x24068: ble 0x240fc */
    goto L240f8; /* 0x2406a: b 0x240f8 */
L2406c: flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x2406c: cmp r0, #0x0 */
    ; /* 0x2406e: ite eq */
    if (z) { s0 = 4.000000e+00f; } /* 0x24070: vmoveq.f32 s0, #4.000000e+00 */
    if (!z) { flags_sub(r0, 0x1, &n, &z, &c, &v); } /* 0x24074: cmpne r0, #0x1 */
    if (z) { goto L240d0; } /* 0x24076: beq 0x240d0 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); /* 0x24078: cmp r0, #0x2 */
    ; /* 0x2407a: it eq */
    if (z) { s0 = 3.000000e+00f; } /* 0x2407c: vmoveq.f32 s0, #3.000000e+00 */
    if (z) { goto L240d0; } /* 0x24080: beq 0x240d0 */
    flags_sub(r0, 0x3, &n, &z, &c, &v); /* 0x24082: cmp r0, #0x3 */
    ; /* 0x24084: it eq */
    if (z) { s0 = 0x1.5555540000000p+0f; } /* 0x24086: vldreq s0, [pc, #824] */
    if (z) { goto L240d0; } /* 0x2408a: beq 0x240d0 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x2408c: cmp r0, #0x4 */
    if (z) { goto L240cc; } /* 0x2408e: beq 0x240cc */
    flags_sub(r0, 0x5, &n, &z, &c, &v); /* 0x24090: cmp r0, #0x5 */
    ; /* 0x24092: it eq */
    if (z) { s0 = 1.500000e+00f; } /* 0x24094: vmoveq.f32 s0, #1.500000e+00 */
    if (z) { goto L240d0; } /* 0x24098: beq 0x240d0 */
    flags_sub(r0, 0x6, &n, &z, &c, &v); /* 0x2409a: cmp r0, #0x6 */
    ; /* 0x2409c: it eq */
    if (z) { s0 = 0x1.5555560000000p-1f; } /* 0x2409e: vldreq s0, [pc, #804] */
    if (z) { goto L240d0; } /* 0x240a2: beq 0x240d0 */
    flags_sub(r0, 0x7, &n, &z, &c, &v); /* 0x240a4: cmp r0, #0x7 */
    ; /* 0x240a6: it eq */
    if (z) { s0 = s24; } /* 0x240a8: vmoveq.f32 s0, s24 */
    if (z) { goto L240d0; } /* 0x240ac: beq 0x240d0 */
    flags_sub(r0, 0x8, &n, &z, &c, &v); /* 0x240ae: cmp r0, #0x8 */
    ; /* 0x240b0: it eq */
    if (z) { s0 = 7.500000e-01f; } /* 0x240b2: vmoveq.f32 s0, #7.500000e-01 */
    if (z) { goto L240d0; } /* 0x240b6: beq 0x240d0 */
    flags_sub(r0, 0x9, &n, &z, &c, &v); /* 0x240b8: cmp r0, #0x9 */
    ; /* 0x240ba: it eq */
    if (z) { s0 = 0x1.5555540000000p-2f; } /* 0x240bc: vldreq s0, [pc, #776] */
    if (z) { goto L240d0; } /* 0x240c0: beq 0x240d0 */
    flags_sub(r0, 0xa, &n, &z, &c, &v); /* 0x240c2: cmp r0, #0xa */
    ; /* 0x240c4: it eq */
    if (z) { s0 = s25; } /* 0x240c6: vmoveq.f32 s0, s25 */
    if (z) { goto L240d0; } /* 0x240ca: beq 0x240d0 */
L240cc: s0 = s23; /* 0x240cc: vmov.f32 s0, s23 */
L240d0: s2 = from_bits(r3); /* 0x240d0: vmov s2, r3 */
    s3 = 0x1.60cccc0000000p+5f; /* 0x240d4: vldr s3, [pc, #756] */
    s2 = (float)to_bits(s2); /* 0x240d8: vcvt.f32.u32 s2, s2 */
    s2 = (s2 * s3); /* 0x240dc: vmul.f32 s2, s2, s3 */
    s0 = (s2 * s0); /* 0x240e0: vmul.f32 s0, s2, s0 */
    s2 = (s23 / s0); /* 0x240e4: vdiv.f32 s2, s23, s0 */
    goto L2403c; /* 0x240e8: b 0x2403c */
L240ea: s0 = (s0 - s3); /* 0x240ea: vsub.f32 s0, s0, s3 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x240ee: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240f2: vmrs APSR_nzcv, fpscr */
    if (c) { goto L240fc; } /* 0x240f6: bhs 0x240fc */
L240f8: s0 = s1; /* 0x240f8: vmov.f32 s0, s1 */
L240fc: flags_sub(r9, 0x0, &n, &z, &c, &v); /* 0x240fc: cmp.w r9, #0x0 */
    s1 = 0x1.db8cda0000000p-13f; /* 0x24100: vldr s1, [pc, #716] */
    *(float *)(r1 + (16)) = s0; /* 0x24104: vstr s0, [r1, #16] */
    s3 = *(float *)(r1 + (8)); /* 0x24108: vldr s3, [r1, #8] */
    s0 = *(float *)(r1 + (32)); /* 0x2410c: vldr s0, [r1, #32] */
    s2 = (s2 - s3); /* 0x24110: vsub.f32 s2, s2, s3 */
    s0 = (s4 - s0); /* 0x24114: vsub.f32 s0, s4, s0 */
    s21 = (s2 * s1); /* 0x24118: vmul.f32 s21, s2, s1 */
    s17 = (s0 * s1); /* 0x2411c: vmul.f32 s17, s0, s1 */
    ; /* 0x24120: ittt le */
    ; /* 0x24122: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x24128: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s26 = 0x1.3333340000000p-2f; /* 0x2412c: vldr s26, [pc, #676] */
    s27 = 0x1.921fb60000000p+2f; /* 0x24130: vldr s27, [pc, #676] */
    r7 = (uintptr_t)((uint8_t *)state + 1340); /* 0x24134: ldr r7, [pc, #0x2a4] */
    ; /* 0x24136: nop  */
L24138: r0 = *(uint8_t *)(r10 + (0)); /* 0x24138: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x2413c: cmp r0, #0x0 */
    if (z) { goto L246ca; } /* 0x2413e: beq.w 0x246ca */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x24142: ldr r5, [pc, #0x268] */
    s1 = *(float *)(r5 + (16)); /* 0x24144: vldr s1, [r5, #16] */
    s0 = *(float *)(r5 + (12)); /* 0x24148: vldr s0, [r5, #12] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x2414c: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24150: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24186; } /* 0x24154: beq 0x24186 */
    s0 = 0x1.3607800000000p-1f; /* 0x24156: vldr s0, [pc, #648] */
    s2 = 0x1.4d81e00000000p+1f; /* 0x2415a: vldr s2, [pc, #648] */
    s3 = -(s1); /* 0x2415e: vneg.f32 s3, s1 */
    s4 = 0x1.64fc400000000p+0f; /* 0x24162: vldr s4, [pc, #644] */
    r0 = r5 + (0x5c); /* 0x24166: add.w r0, r5, #0x5c */
    s2 = (s1 + s2); /* 0x2416a: vadd.f32 s2, s1, s2 */
    s3 = (s3 - s4); /* 0x2416e: vsub.f32 s3, s3, s4 */
    *(float *)(r0 + (0)) = s0; /* 0x24172: vstr s0, [r0] */
    r1 = r0 + (0x8); /* 0x24176: add.w r1, r0, #0x8 */
    *(float *)(r0 + (4)) = s0; /* 0x2417a: vstr s0, [r0, #4] */
    *(float *)(r1 + (0)) = s2; /* 0x2417e: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x24182: vstr s3, [r1, #4] */
L24186: s0 = *(float *)(r5 + (8)); /* 0x24186: vldr s0, [r5, #8] */
    r0 = (uintptr_t)data;
    s16 = s24; /* 0x2418c: vmov.f32 s16, s24 */
    s4 = (s0 + s21); /* 0x24190: vadd.f32 s4, s0, s21 */
    r8 = r0 + (((uint32_t)r4 << 2)); /* 0x24194: add.w r8, r0, r4, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x24198: ldr r0, [pc, #0x250] */
    r11 = (uintptr_t)((uint8_t *)state + 2696); /* 0x2419a: ldr.w r11, [pc, #0x254] */
    *(float *)(r5 + (8)) = s4; /* 0x2419e: vstr s4, [r5, #8] */
    s0 = *(float *)(r5 + (32)); /* 0x241a2: vldr s0, [r5, #32] */
    s2 = (s0 + s17); /* 0x241a6: vadd.f32 s2, s0, s17 */
    *(float *)(r5 + (32)) = s2; /* 0x241aa: vstr s2, [r5, #32] */
    s0 = *(float *)(r8 + (0)); /* 0x241ae: vldr s0, [r8] */
    s0 = (s0 * s25); /* 0x241b2: vmul.f32 s0, s0, s25 */
    s2 = (s0 * s2); /* 0x241b6: vmul.f32 s2, s0, s2 */
    *(float *)(r0 + (0)) = s2; /* 0x241ba: vstr s2, [r0] */
    flags_sub(r0, 0x10, &n, &z, &c, &v); r0 = r0 - (0x10); /* 0x241be: subs r0, #0x10 */
    s3 = *(float *)(r0 + (0)); /* 0x241c0: vldr s3, [r0] */
    flags_add(r0, 0x10, &n, &z, &c, &v); r0 = r0 + (0x10); /* 0x241c4: adds r0, #0x10 */
    s7 = *(float *)(r0 + (4)); /* 0x241c6: vldr s7, [r0, #4] */
    flags_sub(r0, 0x10, &n, &z, &c, &v); r0 = r0 - (0x10); /* 0x241ca: subs r0, #0x10 */
    s3 = (s2 * s3); /* 0x241cc: vmul.f32 s3, s2, s3 */
    s8 = *(float *)(r0 + (4)); /* 0x241d0: vldr s8, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x241d4: adds r0, #0x18 */
    s0 = *(float *)(r0 + (4)); /* 0x241d6: vldr s0, [r0, #4] */
    s3 = s3 + (s7 * s8); /* 0x241da: vmla.f32 s3, s7, s8 */
    flags_sub(r0, 0x10, &n, &z, &c, &v); r0 = r0 - (0x10); /* 0x241de: subs r0, #0x10 */
    s6 = *(float *)(r0 + (4)); /* 0x241e0: vldr s6, [r0, #4] */
    s5 = *(float *)(r0 + (0)); /* 0x241e4: vldr s5, [r0] */
    flags_add(r0, 0x10, &n, &z, &c, &v); r0 = r0 + (0x10); /* 0x241e8: adds r0, #0x10 */
    s3 = s3 - (s0 * s6); /* 0x241ea: vmls.f32 s3, s0, s6 */
    s0 = (s3 / s5); /* 0x241ee: vdiv.f32 s0, s3, s5 */
    s3 = s16; /* 0x241f2: vmov.f32 s3, s16 */
    s3 = s3 + (s1 * s26); /* 0x241f6: vmla.f32 s3, s1, s26 */
    *(float *)(r0 + (0)) = s0; /* 0x241fa: vstr s0, [r0] */
    flags_sub(r0, 0x8, &n, &z, &c, &v); r0 = r0 - (0x8); /* 0x241fe: subs r0, #0x8 */
    s1 = s0; /* 0x24200: vmov.f32 s1, s0 */
    *(float *)(r0 + (4)) = s2; /* 0x24204: vstr s2, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x24208: adds r0, #0x8 */
    *(float *)(r0 + (4)) = s0; /* 0x2420a: vstr s0, [r0, #4] */
    s2 = *(float *)(r11 + (0)); /* 0x2420e: vldr s2, [r11] */
    r0 = r11 - (0x7c); /* 0x24212: sub.w r0, r11, #0x7c */
    r1 = r0 - (0x20); /* 0x24216: sub.w r1, r0, #0x20 */
    s1 = s1 + (s2 * s3); /* 0x2421a: vmla.f32 s1, s2, s3 */
    r2 = r0 - (0x10); /* 0x2421e: sub.w r2, r0, #0x10 */
    *(float *)(r0 + (0)) = s1; /* 0x24222: vstr s1, [r0] */
    s15 = *(float *)(r1 + (0)); /* 0x24226: vldr s15, [r1] */
    s5 = *(float *)(r0 + (4)); /* 0x2422a: vldr s5, [r0, #4] */
    s6 = *(float *)(r1 + (4)); /* 0x2422e: vldr s6, [r1, #4] */
    s2 = (s1 * s15); /* 0x24232: vmul.f32 s2, s1, s15 */
    s7 = *(float *)(r0 + (8)); /* 0x24236: vldr s7, [r0, #8] */
    s8 = *(float *)(r1 + (8)); /* 0x2423a: vldr s8, [r1, #8] */
    s19 = *(float *)(r0 + (12)); /* 0x2423e: vldr s19, [r0, #12] */
    s2 = s2 + (s5 * s6); /* 0x24242: vmla.f32 s2, s5, s6 */
    s9 = *(float *)(r1 + (12)); /* 0x24246: vldr s9, [r1, #12] */
    r1 = r0 + (0x10); /* 0x2424a: add.w r1, r0, #0x10 */
    s11 = *(float *)(r2 + (4)); /* 0x2424e: vldr s11, [r2, #4] */
    s10 = *(float *)(r1 + (4)); /* 0x24252: vldr s10, [r1, #4] */
    s12 = *(float *)(r1 + (8)); /* 0x24256: vldr s12, [r1, #8] */
    s2 = s2 + (s7 * s8); /* 0x2425a: vmla.f32 s2, s7, s8 */
    s13 = *(float *)(r2 + (8)); /* 0x2425e: vldr s13, [r2, #8] */
    s20 = *(float *)(r1 + (12)); /* 0x24262: vldr s20, [r1, #12] */
    s14 = *(float *)(r2 + (12)); /* 0x24266: vldr s14, [r2, #12] */
    s18 = *(float *)(r2 + (0)); /* 0x2426a: vldr s18, [r2] */
    s2 = s2 + (s19 * s9); /* 0x2426e: vmla.f32 s2, s19, s9 */
    s2 = s2 - (s10 * s11); /* 0x24272: vmls.f32 s2, s10, s11 */
    s2 = s2 - (s12 * s13); /* 0x24276: vmls.f32 s2, s12, s13 */
    s2 = s2 - (s20 * s14); /* 0x2427a: vmls.f32 s2, s20, s14 */
    s19 = (s2 / s18); /* 0x2427e: vdiv.f32 s19, s2, s18 */
    *(float *)(r1 + (0)) = s19; /* 0x24282: vstr s19, [r1] */
    *(float *)(r0 + (12)) = s7; /* 0x24286: vstr s7, [r0, #12] */
    *(float *)(r0 + (8)) = s5; /* 0x2428a: vstr s5, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x2428e: vstr s1, [r0, #4] */
    flags_add(r0, 0x10, &n, &z, &c, &v); r0 = r0 + (0x10); /* 0x24292: adds r0, #0x10 */
    *(float *)(r0 + (12)) = s12; /* 0x24294: vstr s12, [r0, #12] */
    *(float *)(r0 + (8)) = s10; /* 0x24298: vstr s10, [r0, #8] */
    r6 = r0 + (0x94); /* 0x2429c: add.w r6, r0, #0x94 */
    *(float *)(r0 + (4)) = s19; /* 0x242a0: vstr s19, [r0, #4] */
    s1 = *(float *)(r6 + (0)); /* 0x242a4: vldr s1, [r6] */
    flags_add(r0, 0x10, &n, &z, &c, &v); r0 = r0 + (0x10); /* 0x242a8: adds r0, #0x10 */
    r1 = r0 + (0x10); /* 0x242aa: add.w r1, r0, #0x10 */
    s0 = s0 + (s1 * s3); /* 0x242ae: vmla.f32 s0, s1, s3 */
    *(float *)(r0 + (0)) = s0; /* 0x242b2: vstr s0, [r0] */
    s3 = (s0 * s15); /* 0x242b6: vmul.f32 s3, s0, s15 */
    s2 = *(float *)(r0 + (4)); /* 0x242ba: vldr s2, [r0, #4] */
    s1 = *(float *)(r0 + (8)); /* 0x242be: vldr s1, [r0, #8] */
    s10 = *(float *)(r0 + (12)); /* 0x242c2: vldr s10, [r0, #12] */
    s3 = s3 + (s2 * s6); /* 0x242c6: vmla.f32 s3, s2, s6 */
    s6 = *(float *)(r1 + (4)); /* 0x242ca: vldr s6, [r1, #4] */
    s5 = *(float *)(r1 + (8)); /* 0x242ce: vldr s5, [r1, #8] */
    s7 = *(float *)(r1 + (12)); /* 0x242d2: vldr s7, [r1, #12] */
    s3 = s3 + (s1 * s8); /* 0x242d6: vmla.f32 s3, s1, s8 */
    s3 = s3 + (s10 * s9); /* 0x242da: vmla.f32 s3, s10, s9 */
    s3 = s3 - (s6 * s11); /* 0x242de: vmls.f32 s3, s6, s11 */
    s3 = s3 - (s5 * s13); /* 0x242e2: vmls.f32 s3, s5, s13 */
    s3 = s3 - (s7 * s14); /* 0x242e6: vmls.f32 s3, s7, s14 */
    s7 = (s3 / s18); /* 0x242ea: vdiv.f32 s7, s3, s18 */
    s18 = (s23 / s4); /* 0x242ee: vdiv.f32 s18, s23, s4 */
    *(float *)(r1 + (0)) = s7; /* 0x242f2: vstr s7, [r1] */
    *(float *)(r0 + (12)) = s1; /* 0x242f6: vstr s1, [r0, #12] */
    *(float *)(r0 + (8)) = s2; /* 0x242fa: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x242fe: vstr s0, [r0, #4] */
    *(float *)(r1 + (12)) = s5; /* 0x24302: vstr s5, [r1, #12] */
    *(float *)(r1 + (8)) = s6; /* 0x24306: vstr s6, [r1, #8] */
    *(float *)(r1 + (4)) = s7; /* 0x2430a: vstr s7, [r1, #4] */
    s0 = *(float *)(r5 + (0)); /* 0x2430e: vldr s0, [r5] */
    s1 = (s4 * s27); /* 0x24312: vmul.f32 s1, s4, s27 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x24316: vcvt.f32.s32 s0, s0 */
    s0 = (s1 * s0); /* 0x2431a: vmul.f32 s0, s1, s0 */
    s0 = stock_lfo(s0, false); /* 0x2431e: bl 0x239ec */
    r0 = *(AliasWord *)(r5 + (0)); /* 0x24322: ldr r0, [r5] */
    s2 = -(s0); /* 0x24324: vneg.f32 s2, s0 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x24328: adds r0, r0, #0x1 */
    *(AliasWord *)(r5 + (0)) = r0; /* 0x2432a: str r0, [r5] */
    s1 = from_bits(r0); /* 0x2432c: vmov s1, r0 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x24330: vcvt.f32.s32 s1, s1 */
    fn = (s1 < s18); fz = (s1 == s18); fv = (s1 != s1 || s18 != s18); fc = !fn; /* 0x24334: vcmpe.f32 s1, s18 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24338: vmrs APSR_nzcv, fpscr */
    ; /* 0x2433c: itt ge */
    if (n == v) { r0 = 0x0; } /* 0x2433e: movge r0, #0x0 */
    if (n == v) { *(AliasWord *)(r5 + (0)) = r0; } /* 0x24340: strge r0, [r5] */
    s0 = (s0 + s23); /* 0x24342: vadd.f32 s0, s0, s23 */
    s30 = 0x1.5c00000000000p+7f; /* 0x24346: vldr s30, [pc, #172] */
    s20 = *(float *)(r5 + (16)); /* 0x2434a: vldr s20, [r5, #16] */
    s1 = (s2 + s23); /* 0x2434e: vadd.f32 s1, s2, s23 */
    s0 = (s0 * s16); /* 0x24352: vmul.f32 s0, s0, s16 */
    s22 = (s1 * s16); /* 0x24356: vmul.f32 s22, s1, s16 */
    s0 = (s30 * s0); /* 0x2435a: vmul.f32 s0, s30, s0 */
    s0 = (s0 * s20); /* 0x2435e: vmul.f32 s0, s0, s20 */
    s16 = vibrato_delay(s0);
    s0 = s30 * s22; goto L24396;
L24396: s0 = (s0 * s20); /* 0x24396: vmul.f32 s0, s0, s20 */
    s0 = vibrato_delay(s0); goto L2442c;
L2442c: s1 = 0x1.4000000000000p+6f; /* 0x2442c: vldr s1, [pc, #684] */
    r0 = (uintptr_t)((uint8_t *)state + 2588); /* 0x24430: ldr r0, [pc, #0x2ac] */
    r12 = 0x0; /* 0x24432: mov.w r12, #0x0 */
    r1 = (uintptr_t)((uint8_t *)state + 140); /* 0x24436: ldr r1, [pc, #0x2b0] */
    s0 = (s0 + s1); /* 0x24438: vadd.f32 s0, s0, s1 */
    s1 = (s16 + s1); /* 0x2443c: vadd.f32 s1, s16, s1 */
    s3 = *(float *)(r0 + (0)); /* 0x24440: vldr s3, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 44); /* 0x24444: ldr r0, [pc, #0x29c] */
    s2 = from_bits((uint32_t)truncate_signed(s1)); /* 0x24446: vcvt.s32.f32 s2, s1 */
    r3 = *(AliasWord *)(r0 + (0)); /* 0x2444a: ldr r3, [r0] */
    r2 = to_bits(s2); /* 0x2444c: vmov r2, s2 */
    r5 = r1 + (((uint32_t)r3 << 2)); /* 0x24450: add.w r5, r1, r3, lsl #2 */
    s2 = from_bits(r2); /* 0x24454: vmov s2, r2 */
    flags_add(r3, 0x1, &n, &z, &c, &v); r3 = r3 + (0x1); /* 0x24458: adds r3, r3, #0x1 */
    *(float *)(r5 + (0)) = s3; /* 0x2445a: vstr s3, [r5] */
    s2 = (float)(int32_t)to_bits(s2); /* 0x2445e: vcvt.f32.s32 s2, s2 */
    flags_sub(r3, 0x12c, &n, &z, &c, &v); /* 0x24462: cmp.w r3, #0x12c */
    *(AliasWord *)(r0 + (0)) = r3; /* 0x24466: str r3, [r0] */
    s1 = (s1 - s2); /* 0x24468: vsub.f32 s1, s1, s2 */
    ; /* 0x2446c: it ge */
    if (n == v) { *(AliasWord *)(r0 + (0)) = r12; } /* 0x2446e: strge.w r12, [r0] */
    r3 = (uintptr_t)((uint8_t *)state + 52); /* 0x24472: ldr r3, [pc, #0x278] */
    r5 = *(AliasWord *)(r0 + (0)); /* 0x24474: ldr r5, [r0] */
    flags_sub(r5, r2, &n, &z, &c, &v); r2 = r5 - (r2); /* 0x24476: subs r2, r5, r2 */
    *(AliasWord *)(r3 + (0)) = r2; /* 0x24478: str r2, [r3] */
    ; /* 0x2447a: itt mi */
    if (n) { r2 = r2 + (0x12c); } /* 0x2447c: addmi.w r2, r2, #0x12c */
    if (n) { *(AliasWord *)(r3 + (0)) = r2; } /* 0x24480: strmi r2, [r3] */
    r5 = r1 + (((uint32_t)r2 << 2)); /* 0x24482: add.w r5, r1, r2, lsl #2 */
    flags_sub(r2, 0x1, &n, &z, &c, &v); r2 = r2 - (0x1); /* 0x24486: subs r2, r2, #0x1 */
    s3 = *(float *)(r5 + (0)); /* 0x24488: vldr s3, [r5] */
    *(AliasWord *)(r3 + (0)) = r2; /* 0x2448c: str r2, [r3] */
    ; /* 0x2448e: itt mi */
    if (n) { r2 = r2 + (0x12c); } /* 0x24490: addmi.w r2, r2, #0x12c */
    if (n) { *(AliasWord *)(r3 + (0)) = r2; } /* 0x24494: strmi r2, [r3] */
    r1 = r1 + (((uint32_t)r2 << 2)); /* 0x24496: add.w r1, r1, r2, lsl #2 */
    r2 = *(AliasWord *)(r0 + (0x4)); /* 0x2449a: ldr r2, [r0, #0x4] */
    s4 = (s23 - s1); /* 0x2449c: vsub.f32 s4, s23, s1 */
    s2 = *(float *)(r1 + (0)); /* 0x244a0: vldr s2, [r1] */
    r1 = (uintptr_t)((uint8_t *)state + 2620); /* 0x244a4: ldr r1, [pc, #0x248] */
    r5 = r7 + (((uint32_t)r2 << 2)); /* 0x244a6: add.w r5, r7, r2, lsl #2 */
    flags_add(r2, 0x1, &n, &z, &c, &v); r2 = r2 + (0x1); /* 0x244aa: adds r2, r2, #0x1 */
    s1 = (s2 * s1); /* 0x244ac: vmul.f32 s1, s2, s1 */
    s2 = from_bits((uint32_t)truncate_signed(s0)); /* 0x244b0: vcvt.s32.f32 s2, s0 */
    flags_sub(r2, 0x12c, &n, &z, &c, &v); /* 0x244b4: cmp.w r2, #0x12c */
    s1 = s1 + (s3 * s4); /* 0x244b8: vmla.f32 s1, s3, s4 */
    s3 = *(float *)(r1 + (0)); /* 0x244bc: vldr s3, [r1] */
    r1 = to_bits(s2); /* 0x244c0: vmov r1, s2 */
    *(float *)(r5 + (0)) = s3; /* 0x244c4: vstr s3, [r5] */
    *(AliasWord *)(r0 + (0x4)) = r2; /* 0x244c8: str r2, [r0, #0x4] */
    s2 = from_bits(r1); /* 0x244ca: vmov s2, r1 */
    s2 = (float)(int32_t)to_bits(s2); /* 0x244ce: vcvt.f32.s32 s2, s2 */
    s0 = (s0 - s2); /* 0x244d2: vsub.f32 s0, s0, s2 */
    ; /* 0x244d6: it ge */
    if (n == v) { *(AliasWord *)(r0 + (0x4)) = r12; } /* 0x244d8: strge.w r12, [r0, #0x4] */
    r0 = *(AliasWord *)(r0 + (0x4)); /* 0x244dc: ldr r0, [r0, #0x4] */
    flags_sub(r0, r1, &n, &z, &c, &v); r0 = r0 - (r1); /* 0x244de: subs r0, r0, r1 */
    *(AliasWord *)(r3 + (0x4)) = r0; /* 0x244e0: str r0, [r3, #0x4] */
    ; /* 0x244e2: itt mi */
    if (n) { r0 = r0 + (0x12c); } /* 0x244e4: addmi.w r0, r0, #0x12c */
    if (n) { *(AliasWord *)(r3 + (0x4)) = r0; } /* 0x244e8: strmi r0, [r3, #0x4] */
    r1 = r7 + (((uint32_t)r0 << 2)); /* 0x244ea: add.w r1, r7, r0, lsl #2 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); r0 = r0 - (0x1); /* 0x244ee: subs r0, r0, #0x1 */
    s3 = *(float *)(r1 + (0)); /* 0x244f0: vldr s3, [r1] */
    *(AliasWord *)(r3 + (0x4)) = r0; /* 0x244f4: str r0, [r3, #0x4] */
    ; /* 0x244f6: itt mi */
    if (n) { r0 = r0 + (0x12c); } /* 0x244f8: addmi.w r0, r0, #0x12c */
    if (n) { *(AliasWord *)(r3 + (0x4)) = r0; } /* 0x244fc: strmi r0, [r3, #0x4] */
    r0 = r7 + (((uint32_t)r0 << 2)); /* 0x244fe: add.w r0, r7, r0, lsl #2 */
    s4 = (s23 - s0); /* 0x24502: vsub.f32 s4, s23, s0 */
    s2 = *(float *)(r0 + (0)); /* 0x24506: vldr s2, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 108); /* 0x2450a: ldr r0, [pc, #0x1e8] */
    s0 = (s2 * s0); /* 0x2450c: vmul.f32 s0, s2, s0 */
    r2 = r0 - (0x10); /* 0x24510: sub.w r2, r0, #0x10 */
    *(float *)(r0 + (0)) = s1; /* 0x24514: vstr s1, [r0] */
    s8 = *(float *)(r0 + (4)); /* 0x24518: vldr s8, [r0, #4] */
    s0 = s0 + (s3 * s4); /* 0x2451c: vmla.f32 s0, s3, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x24520: vldr s4, [r2] */
    s7 = *(float *)(r2 + (4)); /* 0x24524: vldr s7, [r2, #4] */
    r1 = r0 + (0x8); /* 0x24528: add.w r1, r0, #0x8 */
    s3 = (s1 * s4); /* 0x2452c: vmul.f32 s3, s1, s4 */
    r3 = r0 - (0x8); /* 0x24530: sub.w r3, r0, #0x8 */
    s2 = *(float *)(r1 + (4)); /* 0x24534: vldr s2, [r1, #4] */
    s6 = *(float *)(r3 + (4)); /* 0x24538: vldr s6, [r3, #4] */
    s3 = s3 + (s8 * s7); /* 0x2453c: vmla.f32 s3, s8, s7 */
    s5 = *(float *)(r3 + (0)); /* 0x24540: vldr s5, [r3] */
    s3 = s3 - (s2 * s6); /* 0x24544: vmls.f32 s3, s2, s6 */
    s2 = (s3 / s5); /* 0x24548: vdiv.f32 s2, s3, s5 */
    s3 = (s0 * s4); /* 0x2454c: vmul.f32 s3, s0, s4 */
    *(float *)(r1 + (0)) = s2; /* 0x24550: vstr s2, [r1] */
    *(float *)(r0 + (4)) = s1; /* 0x24554: vstr s1, [r0, #4] */
    flags_add(r0, 0x10, &n, &z, &c, &v); r0 = r0 + (0x10); /* 0x24558: adds r0, #0x10 */
    *(float *)(r1 + (4)) = s2; /* 0x2455a: vstr s2, [r1, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x2455e: vstr s0, [r0] */
    s4 = *(float *)(r0 + (4)); /* 0x24562: vldr s4, [r0, #4] */
    r1 = r0 + (0x8); /* 0x24566: add.w r1, r0, #0x8 */
    s3 = s3 + (s4 * s7); /* 0x2456a: vmla.f32 s3, s4, s7 */
    s1 = *(float *)(r1 + (4)); /* 0x2456e: vldr s1, [r1, #4] */
    s3 = s3 - (s1 * s6); /* 0x24572: vmls.f32 s3, s1, s6 */
    s1 = (s3 / s5); /* 0x24576: vdiv.f32 s1, s3, s5 */
    *(float *)(r1 + (0)) = s1; /* 0x2457a: vstr s1, [r1] */
    *(float *)(r0 + (4)) = s0; /* 0x2457e: vstr s0, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 2676); /* 0x24582: ldr r0, [pc, #0x174] */
    *(float *)(r1 + (4)) = s1; /* 0x24584: vstr s1, [r1, #4] */
    r1 = r0 - (0x28); /* 0x24588: sub.w r1, r0, #0x28 */
    *(float *)(r0 + (0)) = s2; /* 0x2458c: vstr s2, [r0] */
    s15 = *(float *)(r1 + (0)); /* 0x24590: vldr s15, [r1] */
    s3 = *(float *)(r0 + (4)); /* 0x24594: vldr s3, [r0, #4] */
    s4 = *(float *)(r1 + (4)); /* 0x24598: vldr s4, [r1, #4] */
    s0 = (s2 * s15); /* 0x2459c: vmul.f32 s0, s2, s15 */
    s5 = *(float *)(r0 + (8)); /* 0x245a0: vldr s5, [r0, #8] */
    s6 = *(float *)(r1 + (8)); /* 0x245a4: vldr s6, [r1, #8] */
    s7 = *(float *)(r0 + (12)); /* 0x245a8: vldr s7, [r0, #12] */
    s0 = s0 + (s3 * s4); /* 0x245ac: vmla.f32 s0, s3, s4 */
    s8 = *(float *)(r1 + (12)); /* 0x245b0: vldr s8, [r1, #12] */
    s18 = *(float *)(r0 + (16)); /* 0x245b4: vldr s18, [r0, #16] */
    s9 = *(float *)(r1 + (16)); /* 0x245b8: vldr s9, [r1, #16] */
    r2 = r0 - (0x14); /* 0x245bc: sub.w r2, r0, #0x14 */
    s10 = *(float *)(r11 + (4)); /* 0x245c0: vldr s10, [r11, #4] */
    s0 = s0 + (s5 * s6); /* 0x245c4: vmla.f32 s0, s5, s6 */
    s11 = *(float *)(r2 + (4)); /* 0x245c8: vldr s11, [r2, #4] */
    s12 = *(float *)(r11 + (8)); /* 0x245cc: vldr s12, [r11, #8] */
    s13 = *(float *)(r2 + (8)); /* 0x245d0: vldr s13, [r2, #8] */
    s14 = *(float *)(r11 + (12)); /* 0x245d4: vldr s14, [r11, #12] */
    s16 = *(float *)(r2 + (12)); /* 0x245d8: vldr s16, [r2, #12] */
    s0 = s0 + (s7 * s8); /* 0x245dc: vmla.f32 s0, s7, s8 */
    s19 = *(float *)(r11 + (16)); /* 0x245e0: vldr s19, [r11, #16] */
    s20 = *(float *)(r2 + (16)); /* 0x245e4: vldr s20, [r2, #16] */
    s22 = *(float *)(r2 + (0)); /* 0x245e8: vldr s22, [r2] */
    s0 = s0 + (s18 * s9); /* 0x245ec: vmla.f32 s0, s18, s9 */
    s0 = s0 - (s10 * s11); /* 0x245f0: vmls.f32 s0, s10, s11 */
    s0 = s0 - (s12 * s13); /* 0x245f4: vmls.f32 s0, s12, s13 */
    s0 = s0 - (s14 * s16); /* 0x245f8: vmls.f32 s0, s14, s16 */
    s0 = s0 - (s19 * s20); /* 0x245fc: vmls.f32 s0, s19, s20 */
    s18 = (s0 / s22); /* 0x24600: vdiv.f32 s18, s0, s22 */
    *(float *)(r11 + (0)) = s18; /* 0x24604: vstr s18, [r11] */
    *(float *)(r0 + (16)) = s7; /* 0x24608: vstr s7, [r0, #16] */
    *(float *)(r0 + (12)) = s5; /* 0x2460c: vstr s5, [r0, #12] */
    *(float *)(r0 + (8)) = s3; /* 0x24610: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x24614: vstr s2, [r0, #4] */
    *(float *)(r11 + (16)) = s14; /* 0x24618: vstr s14, [r11, #16] */
    *(float *)(r11 + (12)) = s12; /* 0x2461c: vstr s12, [r11, #12] */
    *(float *)(r11 + (8)) = s10; /* 0x24620: vstr s10, [r11, #8] */
    *(float *)(r11 + (4)) = s18; /* 0x24624: vstr s18, [r11, #4] */
    flags_add(r0, 0x28, &n, &z, &c, &v); r0 = r0 + (0x28); /* 0x24628: adds r0, #0x28 */
    s0 = (s1 * s15); /* 0x2462a: vmul.f32 s0, s1, s15 */
    *(float *)(r0 + (0)) = s1; /* 0x2462e: vstr s1, [r0] */
    s10 = *(float *)(r0 + (4)); /* 0x24632: vldr s10, [r0, #4] */
    s12 = *(float *)(r0 + (8)); /* 0x24636: vldr s12, [r0, #8] */
    s7 = *(float *)(r0 + (12)); /* 0x2463a: vldr s7, [r0, #12] */
    s0 = s0 + (s10 * s4); /* 0x2463e: vmla.f32 s0, s10, s4 */
    s15 = *(float *)(r0 + (16)); /* 0x24642: vldr s15, [r0, #16] */
    s5 = *(float *)(r6 + (4)); /* 0x24646: vldr s5, [r6, #4] */
    s3 = *(float *)(r6 + (8)); /* 0x2464a: vldr s3, [r6, #8] */
    s2 = *(float *)(r6 + (12)); /* 0x2464e: vldr s2, [r6, #12] */
    s14 = *(float *)(r6 + (16)); /* 0x24652: vldr s14, [r6, #16] */
    s0 = s0 + (s12 * s6); /* 0x24656: vmla.f32 s0, s12, s6 */
    s0 = s0 + (s7 * s8); /* 0x2465a: vmla.f32 s0, s7, s8 */
    s0 = s0 + (s15 * s9); /* 0x2465e: vmla.f32 s0, s15, s9 */
    s0 = s0 - (s5 * s11); /* 0x24662: vmls.f32 s0, s5, s11 */
    s0 = s0 - (s3 * s13); /* 0x24666: vmls.f32 s0, s3, s13 */
    s0 = s0 - (s2 * s16); /* 0x2466a: vmls.f32 s0, s2, s16 */
    s0 = s0 - (s14 * s20); /* 0x2466e: vmls.f32 s0, s14, s20 */
    s4 = (s0 / s22); /* 0x24672: vdiv.f32 s4, s0, s22 */
    s0 = 0x1.11105e0000000p-4f; /* 0x24676: vldr s0, [pc, #136] */
    *(float *)(r6 + (0)) = s4; /* 0x2467a: vstr s4, [r6] */
    *(float *)(r0 + (16)) = s7; /* 0x2467e: vstr s7, [r0, #16] */
    *(float *)(r0 + (12)) = s12; /* 0x24682: vstr s12, [r0, #12] */
    *(float *)(r0 + (8)) = s10; /* 0x24686: vstr s10, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x2468a: vstr s1, [r0, #4] */
    *(float *)(r6 + (16)) = s2; /* 0x2468e: vstr s2, [r6, #16] */
    s1 = 0x1.5c28f60000000p-1f; /* 0x24692: vldr s1, [pc, #104] */
    *(float *)(r6 + (12)) = s3; /* 0x24696: vstr s3, [r6, #12] */
    *(float *)(r6 + (8)) = s5; /* 0x2469a: vstr s5, [r6, #8] */
    r0 = r3 - (0x10); /* 0x2469e: sub.w r0, r3, #0x10 */
    *(float *)(r6 + (4)) = s4; /* 0x246a2: vstr s4, [r6, #4] */
    s2 = (s18 * s1); /* 0x246a6: vmul.f32 s2, s18, s1 */
    s3 = *(float *)(r0 + (0)); /* 0x246aa: vldr s3, [r0] */
    s2 = s2 + (s3 * s0); /* 0x246ae: vmla.f32 s2, s3, s0 */
    *(float *)(r8 + (0)) = s2; /* 0x246b2: vstr s2, [r8] */
    s3 = *(float *)(r6 + (0)); /* 0x246b6: vldr s3, [r6] */
    s2 = *(float *)(r0 + (0)); /* 0x246ba: vldr s2, [r0] */
    s1 = (s3 * s1); /* 0x246be: vmul.f32 s1, s3, s1 */
    s1 = s1 + (s2 * s0); /* 0x246c2: vmla.f32 s1, s2, s0 */
    *(float *)(r8 + (4)) = s1; /* 0x246c6: vstr s1, [r8, #4] */
L246ca: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x246ca: adds r4, r4, #0x2 */
    flags_sub(r4, r9, &n, &z, &c, &v); /* 0x246cc: cmp r4, r9 */
    if (n != v) { goto L24138; } /* 0x246ce: blt.w 0x24138 */
    ; /* 0x246d2: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x246d8: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
