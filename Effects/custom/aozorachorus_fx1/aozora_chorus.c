/* C transcription of AozoraChorus. Stock FX1 SHA-256: 8cefc0d766889f75cbf84aa55f567ebea8185b7af07ca059ad9840f44dd1d937 */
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
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23e24: push {r4, r5, r6, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23e26: ldr r2, [pc, #0x30c] */
    ; /* 0x23e28: vpush {d8, d9, d10, d11, d12} */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x23e2c: ldrh r1, [r0] */
    s2 = *(float *)(r2 + (0)); /* 0x23e2e: vldr s2, [r2] */
    s0 = from_bits(r1); /* 0x23e32: vmov s0, r1 */
    s3 = (float)to_bits(s0); /* 0x23e36: vcvt.f32.u32 s3, s0 */
    s1 = 0x1.3333340000000p-1f; /* 0x23e3a: vldr s1, [pc, #764] */
    s0 = 2.500000e-01f; /* 0x23e3e: vmov.f32 s0, #2.500000e-01 */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x23e42: ldr r5, [pc, #0x2f8] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23e44: movs r4, #0x0 */
    s2 = (s3 * s2); /* 0x23e46: vmul.f32 s2, s3, s2 */
    s0 = s0 + (s2 * s1); /* 0x23e4a: vmla.f32 s0, s2, s1 */
    *(float *)(r5 + (24)) = s0; /* 0x23e4e: vstr s0, [r5, #24] */
    r1 = *(uint16_t *)(r0 + (0x2)); /* 0x23e52: ldrh r1, [r0, #0x2] */
    s0 = from_bits(r1); /* 0x23e54: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x23e58: vcvt.f32.u32 s0, s0 */
    *(float *)(r5 + (32)) = s0; /* 0x23e5c: vstr s0, [r5, #32] */
    r1 = *(uint16_t *)(r0 + (0x4)); /* 0x23e60: ldrh r1, [r0, #0x4] */
    s1 = *(float *)(r2 + (0)); /* 0x23e62: vldr s1, [r2] */
    s0 = from_bits(r1); /* 0x23e66: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x23e6a: vcvt.f32.u32 s0, s0 */
    s16 = (s0 * s1); /* 0x23e6e: vmul.f32 s16, s0, s1 */
    *(float *)(r5 + (40)) = s16; /* 0x23e72: vstr s16, [r5, #40] */
    s17 = 0x0.0p+0f; /* 0x23e76: vldr s17, [pc, #712] */
    r0 = *(uint16_t *)(r0 + (0x6)); /* 0x23e7a: ldrh r0, [r0, #0x6] */
    r1 = 0x820; /* 0x23e7c: mov.w r1, #0x820 */
    s0 = from_bits(r0); /* 0x23e80: vmov s0, r0 */
    r0 = r5 + (0x34); /* 0x23e84: add.w r0, r5, #0x34 */
    s0 = (float)to_bits(s0); /* 0x23e88: vcvt.f32.u32 s0, s0 */
    *(float *)(r5 + (48)) = s0; /* 0x23e8c: vstr s0, [r5, #48] */
    *(AliasWord *)(r5 + (0)) = r4; /* 0x23e90: str r4, [r5] */
    *(float *)(r5 + (8)) = s17; /* 0x23e92: vstr s17, [r5, #8] */
    *(AliasWord *)(r0 + (0)) = r4; /* 0x23e96: str r4, [r0] */
    *(AliasWord *)(r0 + (0x4)) = r4; /* 0x23e98: str r4, [r0, #0x4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x23e9a: adds r0, #0x8 */
    *(AliasWord *)(r0 + (0)) = r4; /* 0x23e9c: str r4, [r0] */
    *(AliasWord *)(r0 + (0x4)) = r4; /* 0x23e9e: str r4, [r0, #0x4] */
    r0 = (uintptr_t)((uint8_t *)state + 100); /* 0x23ea0: ldr r0, [pc, #0x2a0] */
    memset((void*)r0, 0, r1); /* 0x23ea2: bl 0x238b2 */
    r0 = (uintptr_t)((uint8_t *)state + 2148); /* 0x23ea6: ldr r0, [pc, #0x2a0] */
    *(float *)(r5 + (12)) = s17; /* 0x23ea8: vstr s17, [r5, #12] */
    *(float *)(r5 + (16)) = s17; /* 0x23eac: vstr s17, [r5, #16] */
    *(AliasWord *)(r0 + (0x2c)) = r4; /* 0x23eb0: str r4, [r0, #0x2c] */
    *(AliasWord *)(r0 + (0x30)) = r4; /* 0x23eb2: str r4, [r0, #0x30] */
    *(AliasWord *)(r0 + (0x34)) = r4; /* 0x23eb4: str r4, [r0, #0x34] */
    *(AliasWord *)(r0 + (0x38)) = r4; /* 0x23eb6: str r4, [r0, #0x38] */
    *(AliasWord *)(r0 + (0x3c)) = r4; /* 0x23eb8: str r4, [r0, #0x3c] */
    *(AliasWord *)(r0 + (0x40)) = r4; /* 0x23eba: str r4, [r0, #0x40] */
    *(AliasWord *)(r0 + (0x50)) = r4; /* 0x23ebc: str r4, [r0, #0x50] */
    *(AliasWord *)(r0 + (0x54)) = r4; /* 0x23ebe: str r4, [r0, #0x54] */
    *(AliasWord *)(r0 + (0x58)) = r4; /* 0x23ec0: str r4, [r0, #0x58] */
    *(AliasWord *)(r0 + (0x5c)) = r4; /* 0x23ec2: str r4, [r0, #0x5c] */
    *(AliasWord *)(r0 + (0x60)) = r4; /* 0x23ec4: str r4, [r0, #0x60] */
    *(AliasWord *)(r0 + (0x64)) = r4; /* 0x23ec6: str r4, [r0, #0x64] */
    *(AliasWord *)(r0 + (0x74)) = r4; /* 0x23ec8: str r4, [r0, #0x74] */
    *(AliasWord *)(r0 + (0x78)) = r4; /* 0x23eca: str r4, [r0, #0x78] */
    *(AliasWord *)(r0 + (0x7c)) = r4; /* 0x23ecc: str r4, [r0, #0x7c] */
    *(AliasWord *)(r0 + (0x80)) = r4; /* 0x23ece: str.w r4, [r0, #0x80] */
    *(AliasWord *)(r0 + (0x84)) = r4; /* 0x23ed2: str.w r4, [r0, #0x84] */
    *(AliasWord *)(r0 + (0x88)) = r4; /* 0x23ed6: str.w r4, [r0, #0x88] */
    *(AliasWord *)(r0 + (0xb0)) = r4; /* 0x23eda: str.w r4, [r0, #0xb0] */
    *(AliasWord *)(r0 + (0xb4)) = r4; /* 0x23ede: str.w r4, [r0, #0xb4] */
    *(AliasWord *)(r0 + (0xb8)) = r4; /* 0x23ee2: str.w r4, [r0, #0xb8] */
    *(AliasWord *)(r0 + (0xbc)) = r4; /* 0x23ee6: str.w r4, [r0, #0xbc] */
    *(AliasWord *)(r0 + (0xc0)) = r4; /* 0x23eea: str.w r4, [r0, #0xc0] */
    *(AliasWord *)(r0 + (0xc4)) = r4; /* 0x23eee: str.w r4, [r0, #0xc4] */
    *(AliasWord *)(r0 + (0xc8)) = r4; /* 0x23ef2: str.w r4, [r0, #0xc8] */
    *(AliasWord *)(r0 + (0xcc)) = r4; /* 0x23ef6: str.w r4, [r0, #0xcc] */
    *(AliasWord *)(r0 + (0xd0)) = r4; /* 0x23efa: str.w r4, [r0, #0xd0] */
    *(AliasWord *)(r0 + (0xd4)) = r4; /* 0x23efe: str.w r4, [r0, #0xd4] */
    *(AliasWord *)(r0 + (0xe4)) = r4; /* 0x23f02: str.w r4, [r0, #0xe4] */
    *(AliasWord *)(r0 + (0xe8)) = r4; /* 0x23f06: str.w r4, [r0, #0xe8] */
    *(AliasWord *)(r0 + (0xec)) = r4; /* 0x23f0a: str.w r4, [r0, #0xec] */
    *(AliasWord *)(r0 + (0xf0)) = r4; /* 0x23f0e: str.w r4, [r0, #0xf0] */
    *(AliasWord *)(r0 + (0xf4)) = r4; /* 0x23f12: str.w r4, [r0, #0xf4] */
    *(AliasWord *)(r0 + (0xf8)) = r4; /* 0x23f16: str.w r4, [r0, #0xf8] */
    *(AliasWord *)(r0 + (0x118)) = r4; /* 0x23f1a: str.w r4, [r0, #0x118] */
    *(AliasWord *)(r0 + (0x11c)) = r4; /* 0x23f1e: str.w r4, [r0, #0x11c] */
    *(AliasWord *)(r0 + (0x120)) = r4; /* 0x23f22: str.w r4, [r0, #0x120] */
    *(AliasWord *)(r0 + (0x124)) = r4; /* 0x23f26: str.w r4, [r0, #0x124] */
    *(AliasWord *)(r0 + (0x128)) = r4; /* 0x23f2a: str.w r4, [r0, #0x128] */
    *(AliasWord *)(r0 + (0x12c)) = r4; /* 0x23f2e: str.w r4, [r0, #0x12c] */
    *(AliasWord *)(r0 + (0x130)) = r4; /* 0x23f32: str.w r4, [r0, #0x130] */
    *(AliasWord *)(r0 + (0x134)) = r4; /* 0x23f36: str.w r4, [r0, #0x134] */
    *(AliasWord *)(r0 + (0x138)) = r4; /* 0x23f3a: str.w r4, [r0, #0x138] */
    *(AliasWord *)(r0 + (0x13c)) = r4; /* 0x23f3e: str.w r4, [r0, #0x13c] */
    *(AliasWord *)(r0 + (0x140)) = r4; /* 0x23f42: str.w r4, [r0, #0x140] */
    *(AliasWord *)(r0 + (0x144)) = r4; /* 0x23f46: str.w r4, [r0, #0x144] */
    *(AliasWord *)(r0 + (0x148)) = r4; /* 0x23f4a: str.w r4, [r0, #0x148] */
    *(AliasWord *)(r0 + (0x14c)) = r4; /* 0x23f4e: str.w r4, [r0, #0x14c] */
    *(AliasWord *)(r0 + (0x150)) = r4; /* 0x23f52: str.w r4, [r0, #0x150] */
    *(AliasWord *)(r0 + (0x154)) = r4; /* 0x23f56: str.w r4, [r0, #0x154] */
    *(AliasWord *)(r0 + (0x174)) = r4; /* 0x23f5a: str.w r4, [r0, #0x174] */
    *(AliasWord *)(r0 + (0x178)) = r4; /* 0x23f5e: str.w r4, [r0, #0x178] */
    *(AliasWord *)(r0 + (0x17c)) = r4; /* 0x23f62: str.w r4, [r0, #0x17c] */
    *(AliasWord *)(r0 + (0x180)) = r4; /* 0x23f66: str.w r4, [r0, #0x180] */
    *(AliasWord *)(r0 + (0x184)) = r4; /* 0x23f6a: str.w r4, [r0, #0x184] */
    *(AliasWord *)(r0 + (0x188)) = r4; /* 0x23f6e: str.w r4, [r0, #0x188] */
    *(AliasWord *)(r0 + (0x18c)) = r4; /* 0x23f72: str.w r4, [r0, #0x18c] */
    *(AliasWord *)(r0 + (0x190)) = r4; /* 0x23f76: str.w r4, [r0, #0x190] */
    *(AliasWord *)(r0 + (0x194)) = r4; /* 0x23f7a: str.w r4, [r0, #0x194] */
    *(AliasWord *)(r0 + (0x198)) = r4; /* 0x23f7e: str.w r4, [r0, #0x198] */
    *(AliasWord *)(r0 + (0x19c)) = r4; /* 0x23f82: str.w r4, [r0, #0x19c] */
    *(AliasWord *)(r0 + (0x1a0)) = r4; /* 0x23f86: str.w r4, [r0, #0x1a0] */
    s0 = -0x1.c7022a0000000p+1f; /* 0x23f8a: vldr s0, [pc, #448] */
    s1 = -0x1.9dce0c0000000p-3f; /* 0x23f8e: vldr s1, [pc, #448] */
    s2 = 0x1.ad254a0000000p+1f; /* 0x23f92: vldr s2, [pc, #448] */
    s3 = -0x1.3381fa0000000p-2f; /* 0x23f96: vldr s3, [pc, #448] */
    s4 = -0x1.2eaff80000000p-2f; /* 0x23f9a: vldr s4, [pc, #448] */
    s5 = 0x1.3ee2cc0000000p+1f; /* 0x23f9e: vldr s5, [pc, #448] */
    r3 = r0 + (0x68); /* 0x23fa2: add.w r3, r0, #0x68 */
    s6 = -0x1.3aa39a0000000p+2f; /* 0x23fa6: vldr s6, [pc, #444] */
    s7 = 0x1.36646a0000000p+1f; /* 0x23faa: vldr s7, [pc, #444] */
    s8 = -0x1.ee69e00000000p+0f; /* 0x23fae: vldr s8, [pc, #444] */
    s9 = 0x1.dce77a0000000p-1f; /* 0x23fb2: vldr s9, [pc, #444] */
    s10 = 0x1.64b1b40000000p-5f; /* 0x23fb6: vldr s10, [pc, #444] */
    s11 = 0x1.64b1b40000000p-4f; /* 0x23fba: vldr s11, [pc, #444] */
    s12 = -0x1.64b1b40000000p-4f; /* 0x23fbe: vldr s12, [pc, #444] */
    s13 = -0x1.64b1b40000000p-5f; /* 0x23fc2: vldr s13, [pc, #444] */
    s14 = -0x1.174bd00000000p+1f; /* 0x23fc6: vldr s14, [pc, #444] */
    r2 = r0 + (0xa0); /* 0x23fca: add.w r2, r0, #0xa0 */
    s15 = 0x1.e672860000000p+0f; /* 0x23fce: vldr s15, [pc, #440] */
    s18 = -0x1.b6846a0000000p-1f; /* 0x23fd2: vldr s18, [pc, #440] */
    s19 = 0x1.20216a0000000p-3f; /* 0x23fd6: vldr s19, [pc, #440] */
    s20 = -0x1.7845740000000p-3f; /* 0x23fda: vldr s20, [pc, #440] */
    r1 = r0 + (0xd8); /* 0x23fde: add.w r1, r0, #0xd8 */
    s21 = -0x1.ae2bfe0000000p-5f; /* 0x23fe2: vldr s21, [pc, #436] */
    s22 = 0x1.0cba740000000p-3f; /* 0x23fe6: vldr s22, [pc, #436] */
    s23 = -0x1.3fab9e0000000p-4f; /* 0x23fea: vldr s23, [pc, #436] */
    s24 = -0x1.a2450c0000000p-1f; /* 0x23fee: vldr s24, [pc, #436] */
    *(AliasWord *)(r0 + (0x1a4)) = r4; /* 0x23ff2: str.w r4, [r0, #0x1a4] */
    *(AliasWord *)(r0 + (0x1a8)) = r4; /* 0x23ff6: str.w r4, [r0, #0x1a8] */
    *(AliasWord *)(r0 + (0x1ac)) = r4; /* 0x23ffa: str.w r4, [r0, #0x1ac] */
    *(AliasWord *)(r0 + (0x1b0)) = r4; /* 0x23ffe: str.w r4, [r0, #0x1b0] */
    flags_add(r0, 0x20, &n, &z, &c, &v); r0 = r0 + (0x20); /* 0x24002: adds r0, #0x20 */
    *(float *)(r0 + (0)) = s0; /* 0x24004: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x24008: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x2400c: vstr s2, [r0, #8] */
    r0 = r5 + (0x44); /* 0x24010: add.w r0, r5, #0x44 */
    *(float *)(r0 + (0)) = s3; /* 0x24014: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x24018: vstr s4, [r0, #4] */
    *(float *)(r3 + (0)) = s5; /* 0x2401c: vstr s5, [r3] */
    flags_add(r0, 0x10, &n, &z, &c, &v); r0 = r0 + (0x10); /* 0x24020: adds r0, #0x10 */
    *(float *)(r3 + (4)) = s6; /* 0x24022: vstr s6, [r3, #4] */
    *(float *)(r3 + (8)) = s7; /* 0x24026: vstr s7, [r3, #8] */
    *(float *)(r0 + (0)) = s8; /* 0x2402a: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x2402e: vstr s9, [r0, #4] */
    r0 = r1 - (0x4c); /* 0x24032: sub.w r0, r1, #0x4c */
    *(float *)(r0 + (0)) = s10; /* 0x24036: vstr s10, [r0] */
    *(float *)(r0 + (4)) = s11; /* 0x2403a: vstr s11, [r0, #4] */
    *(float *)(r0 + (8)) = s17; /* 0x2403e: vstr s17, [r0, #8] */
    *(float *)(r0 + (12)) = s12; /* 0x24042: vstr s12, [r0, #12] */
    *(float *)(r0 + (16)) = s13; /* 0x24046: vstr s13, [r0, #16] */
    *(float *)(r2 + (0)) = s14; /* 0x2404a: vstr s14, [r2] */
    *(float *)(r2 + (4)) = s15; /* 0x2404e: vstr s15, [r2, #4] */
    *(float *)(r2 + (8)) = s18; /* 0x24052: vstr s18, [r2, #8] */
    *(float *)(r2 + (12)) = s19; /* 0x24056: vstr s19, [r2, #12] */
    *(float *)(r1 + (0)) = s20; /* 0x2405a: vstr s20, [r1] */
    *(float *)(r1 + (4)) = s21; /* 0x2405e: vstr s21, [r1, #4] */
    r0 = r5 + (0x5c); /* 0x24062: add.w r0, r5, #0x5c */
    *(float *)(r1 + (8)) = s22; /* 0x24066: vstr s22, [r1, #8] */
    *(float *)(r0 + (0)) = s23; /* 0x2406a: vstr s23, [r0] */
    *(float *)(r0 + (4)) = s24; /* 0x2406e: vstr s24, [r0, #4] */
    s0 = 0x1.c717dc0000000p-1f; /* 0x24072: vldr s0, [pc, #308] */
    s1 = 0x1.ccd3ec0000000p-6f; /* 0x24076: vldr s1, [pc, #308] */
    s4 = 0x1.c717dc0000000p+0f; /* 0x2407a: vldr s4, [pc, #308] */
    s3 = 0x1.130bc40000000p-9f; /* 0x2407e: vldr s3, [pc, #308] */
    s2 = 0x1.aa72720000000p-6f; /* 0x24082: vldr s2, [pc, #308] */
    s1 = s1 + (s16 * s0); /* 0x24086: vmla.f32 s1, s16, s0 */
    s3 = s3 - (s16 * s4); /* 0x2408a: vmls.f32 s3, s16, s4 */
    r0 = r1 - (0x94); /* 0x2408e: sub.w r0, r1, #0x94 */
    s4 = -0x1.d8e5cc0000000p+0f; /* 0x24092: vldr s4, [pc, #296] */
    r1 = r5 + (0x4c); /* 0x24096: add.w r1, r5, #0x4c */
    s5 = 0x1.b3f1b00000000p-1f; /* 0x2409a: vldr s5, [pc, #292] */
    s2 = -s2 + (s16 * s0); /* 0x2409e: vnmls.f32 s2, s16, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x240a2: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x240a6: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x240aa: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s4; /* 0x240ae: vstr s4, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x240b2: vstr s5, [r1, #4] */
    s1 = 0x1.16180e0000000p-5f; /* 0x240b6: vldr s1, [pc, #268] */
    s0 = 0x1.a124160000000p-4f; /* 0x240ba: vldr s0, [pc, #268] */
    flags_add(r0, 0xb8, &n, &z, &c, &v); r0 = r0 + (0xb8); /* 0x240be: adds r0, #0xb8 */
    s2 = -0x1.49a7e40000000p+0f; /* 0x240c0: vldr s2, [pc, #264] */
    r2 = r0 + (0x10); /* 0x240c4: add.w r2, r0, #0x10 */
    s3 = 0x1.b5ed700000000p-1f; /* 0x240c8: vldr s3, [pc, #260] */
    s4 = -0x1.db92440000000p-3f; /* 0x240cc: vldr s4, [pc, #260] */
    s5 = -0x1.bf8a8e0000000p-3f; /* 0x240d0: vldr s5, [pc, #260] */
    r1 = r0 + (0x5c); /* 0x240d4: add.w r1, r0, #0x5c */
    *(float *)(r0 + (0)) = s1; /* 0x240d8: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x240dc: vstr s0, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x240e0: vstr s0, [r0, #8] */
    *(float *)(r0 + (12)) = s1; /* 0x240e4: vstr s1, [r0, #12] */
    *(float *)(r2 + (0)) = s2; /* 0x240e8: vstr s2, [r2] */
    *(float *)(r2 + (4)) = s3; /* 0x240ec: vstr s3, [r2, #4] */
    s6 = 0x1.3fa0e20000000p-3f; /* 0x240f0: vldr s6, [pc, #232] */
    *(float *)(r2 + (8)) = s4; /* 0x240f4: vstr s4, [r2, #8] */
    s7 = 0x1.bf8a8e0000000p-3f; /* 0x240f8: vldr s7, [pc, #228] */
    *(float *)(r1 + (0)) = s5; /* 0x240fc: vstr s5, [r1] */
    s8 = -0x1.3fa0e20000000p-3f; /* 0x24100: vldr s8, [pc, #224] */
    *(float *)(r1 + (4)) = s6; /* 0x24104: vstr s6, [r1, #4] */
    s9 = -0x1.0d4d4a0000000p+0f; /* 0x24108: vldr s9, [pc, #220] */
    *(float *)(r1 + (8)) = s7; /* 0x2410c: vstr s7, [r1, #8] */
    r3 = r0 + (0x6c); /* 0x24110: add.w r3, r0, #0x6c */
    s10 = -0x1.7b5a6c0000000p-1f; /* 0x24114: vldr s10, [pc, #212] */
    *(float *)(r1 + (12)) = s8; /* 0x24118: vstr s8, [r1, #12] */
    s11 = 0x1.975c100000000p-1f; /* 0x2411c: vldr s11, [pc, #208] */
    *(float *)(r3 + (0)) = s9; /* 0x24120: vstr s9, [r3] */
    *(float *)(r3 + (4)) = s10; /* 0x24124: vstr s10, [r3, #4] */
    *(float *)(r3 + (8)) = s11; /* 0x24128: vstr s11, [r3, #8] */
    ; /* 0x2412c: vpop {d8, d9, d10, d11, d12} */
    return; /* 0x24130: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x241f4: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r11 = r0; /* 0x241f8: mov r11, r0 */
    r9 = r1; /* 0x241fa: mov r9, r1 */
    ; /* 0x241fc: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r10 = (uintptr_t)on; r3 = (uintptr_t)tap;
    r0 = *(uint16_t *)(r2 + (0)); /* 0x24204: ldrh r0, [r2] */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x24206: ldr r1, [pc, #0x3f8] */
    s0 = 2.500000e-01f; /* 0x24208: vmov.f32 s0, #2.500000e-01 */
    s2 = 0x1.3333340000000p-1f; /* 0x2420c: vldr s2, [pc, #1012] */
    s1 = from_bits(r0); /* 0x24210: vmov s1, r0 */
    s3 = *(float *)(r1 + (0)); /* 0x24214: vldr s3, [r1] */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x24218: ldr r5, [pc, #0x3ec] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x2421a: movs r4, #0x0 */
    s1 = (float)to_bits(s1); /* 0x2421c: vcvt.f32.u32 s1, s1 */
    s27 = 2.000000e+00f; /* 0x24220: vmov.f32 s27, #2.000000e+00 */
    s28 = 5.000000e-01f; /* 0x24224: vmov.f32 s28, #5.000000e-01 */
    s26 = 1.000000e+00f; /* 0x24228: vmov.f32 s26, #1.000000e+00 */
    s3 = (s1 * s3); /* 0x2422c: vmul.f32 s3, s1, s3 */
    s1 = s0; /* 0x24230: vmov.f32 s1, s0 */
    s1 = s1 + (s3 * s2); /* 0x24234: vmla.f32 s1, s3, s2 */
    *(float *)(r5 + (20)) = s1; /* 0x24238: vstr s1, [r5, #20] */
    r0 = *(uint16_t *)(r2 + (0x2)); /* 0x2423c: ldrh r0, [r2, #0x2] */
    s2 = from_bits(r0); /* 0x2423e: vmov s2, r0 */
    s3 = (float)to_bits(s2); /* 0x24242: vcvt.f32.u32 s3, s2 */
    *(float *)(r5 + (28)) = s3; /* 0x24246: vstr s3, [r5, #28] */
    r0 = *(uint16_t *)(r2 + (0x4)); /* 0x2424a: ldrh r0, [r2, #0x4] */
    s4 = *(float *)(r1 + (0)); /* 0x2424c: vldr s4, [r1] */
    s2 = from_bits(r0); /* 0x24250: vmov s2, r0 */
    s3 = from_bits((uint32_t)truncate_signed(s3)); /* 0x24254: vcvt.s32.f32 s3, s3 */
    s2 = (float)to_bits(s2); /* 0x24258: vcvt.f32.u32 s2, s2 */
    s2 = (s2 * s4); /* 0x2425c: vmul.f32 s2, s2, s4 */
    *(float *)(r5 + (36)) = s2; /* 0x24260: vstr s2, [r5, #36] */
    r0 = *(uint16_t *)(r2 + (0x6)); /* 0x24264: ldrh r0, [r2, #0x6] */
    s2 = from_bits(r0); /* 0x24266: vmov s2, r0 */
    r0 = to_bits(s3); /* 0x2426a: vmov r0, s3 */
    s2 = (float)to_bits(s2); /* 0x2426e: vcvt.f32.u32 s2, s2 */
    *(float *)(r5 + (44)) = s2; /* 0x24272: vstr s2, [r5, #44] */
    s2 = from_bits((uint32_t)truncate_signed(s2)); /* 0x24276: vcvt.s32.f32 s2, s2 */
    r2 = *(uint16_t *)(r3 + (0)); /* 0x2427a: ldrh r2, [r3] */
    r1 = to_bits(s2); /* 0x2427c: vmov r1, s2 */
    flags_sub(r1, 0x1, &n, &z, &c, &v); /* 0x24280: cmp r1, #0x1 */
    if (z) { goto L2491e; } /* 0x24282: beq.w 0x2491e */
    r1 = (uintptr_t)((const uint8_t *)rate_curve + 0); /* 0x24286: ldr r1, [pc, #0x384] */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x24288: add.w r0, r1, r0, lsl #2 */
    s3 = 0x1.d6cb720000000p-13f; /* 0x2428c: vldr s3, [pc, #896] */
    s0 = 0x1.305a240000000p-19f; /* 0x24290: vldr s0, [pc, #896] */
    s2 = *(float *)(r0 + (0)); /* 0x24294: vldr s2, [r0] */
    s0 = s0 + (s2 * s3); /* 0x24298: vmla.f32 s0, s2, s3 */
L2429c: flags_sub(r9, 0x0, &n, &z, &c, &v); /* 0x2429c: cmp.w r9, #0x0 */
    s2 = 0x1.db8cda0000000p-13f; /* 0x242a0: vldr s2, [pc, #884] */
    *(float *)(r5 + (4)) = s0; /* 0x242a4: vstr s0, [r5, #4] */
    s4 = *(float *)(r5 + (24)); /* 0x242a8: vldr s4, [r5, #24] */
    s3 = *(float *)(r5 + (8)); /* 0x242ac: vldr s3, [r5, #8] */
    s1 = (s1 - s4); /* 0x242b0: vsub.f32 s1, s1, s4 */
    s0 = (s0 - s3); /* 0x242b4: vsub.f32 s0, s0, s3 */
    s23 = (s1 * s2); /* 0x242b8: vmul.f32 s23, s1, s2 */
    s17 = (s0 * s2); /* 0x242bc: vmul.f32 s17, s0, s2 */
    ; /* 0x242c0: itt le */
    ; /* 0x242c2: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x242c6: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s29 = 0x1.c717dc0000000p-1f; /* 0x242ca: vldr s29, [pc, #848] */
    s30 = 0x1.ccd3ec0000000p-6f; /* 0x242ce: vldr s30, [pc, #848] */
    s31 = 0x1.130bc40000000p-9f; /* 0x242d2: vldr s31, [pc, #848] */
    r7 = (uintptr_t)((uint8_t *)state + 1140); /* 0x242d6: ldr r7, [pc, #0x350] */
L242d8: r0 = *(uint8_t *)(r10 + (0)); /* 0x242d8: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x242dc: cmp r0, #0x0 */
    if (z) { goto L2490e; } /* 0x242de: beq.w 0x2490e */
    s1 = *(float *)(r5 + (40)); /* 0x242e2: vldr s1, [r5, #40] */
    s0 = *(float *)(r5 + (36)); /* 0x242e6: vldr s0, [r5, #36] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x242ea: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x242ee: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24334; } /* 0x242f2: beq 0x24334 */
    *(float *)(r5 + (40)) = s0; /* 0x242f4: vstr s0, [r5, #40] */
    s5 = 0x1.c717dc0000000p+0f; /* 0x242f8: vldr s5, [pc, #816] */
    s1 = 0x1.aa72720000000p-6f; /* 0x242fc: vldr s1, [pc, #816] */
    r0 = (uintptr_t)((uint8_t *)state + 2216); /* 0x24300: ldr r0, [pc, #0x330] */
    s2 = -0x1.d8e5cc0000000p+0f; /* 0x24302: vldr s2, [pc, #820] */
    r1 = (uintptr_t)((uint8_t *)state + 76); /* 0x24306: ldr r1, [pc, #0x334] */
    s3 = 0x1.b3f1b00000000p-1f; /* 0x24308: vldr s3, [pc, #820] */
    s4 = s31; /* 0x2430c: vmov.f32 s4, s31 */
    s1 = -s1 + (s0 * s29); /* 0x24310: vnmls.f32 s1, s0, s29 */
    s4 = s4 - (s0 * s5); /* 0x24314: vmls.f32 s4, s0, s5 */
    s5 = s30; /* 0x24318: vmov.f32 s5, s30 */
    s5 = s5 + (s0 * s29); /* 0x2431c: vmla.f32 s5, s0, s29 */
    *(float *)(r0 + (0)) = s5; /* 0x24320: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x24324: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x24328: vstr s1, [r0, #8] */
    *(float *)(r1 + (0)) = s2; /* 0x2432c: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x24330: vstr s3, [r1, #4] */
L24334: s0 = *(float *)(r5 + (24)); /* 0x24334: vldr s0, [r5, #24] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x24338: ldr r0, [pc, #0x2cc] */
    r8 = r11 + (((uint32_t)r4 << 2)); /* 0x2433a: add.w r8, r11, r4, lsl #2 */
    r1 = (uintptr_t)((uint8_t *)state + 2216); /* 0x2433e: ldr r1, [pc, #0x2f4] */
    s0 = (s0 + s23); /* 0x24340: vadd.f32 s0, s0, s23 */
    r3 = (uintptr_t)((uint8_t *)state + 84); /* 0x24344: ldr r3, [pc, #0x308] */
    *(float *)(r0 + (24)) = s0; /* 0x24346: vstr s0, [r0, #24] */
    s0 = *(float *)(r0 + (8)); /* 0x2434a: vldr s0, [r0, #8] */
    s3 = (s0 + s17); /* 0x2434e: vadd.f32 s3, s0, s17 */
    *(float *)(r0 + (8)) = s3; /* 0x24352: vstr s3, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 2192); /* 0x24356: ldr r0, [pc, #0x2ec] */
    s1 = *(float *)(r8 + (0)); /* 0x24358: vldr s1, [r8] */
    *(float *)(r0 + (0)) = s1; /* 0x2435c: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x24360: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x24362: vldr s0, [r0] */
    s10 = *(float *)(r0 + (4)); /* 0x24366: vldr s10, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x2436a: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x2436c: vmul.f32 s0, s1, s0 */
    s8 = *(float *)(r0 + (8)); /* 0x24370: vldr s8, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x24374: subs r0, #0xc */
    s9 = *(float *)(r0 + (8)); /* 0x24376: vldr s9, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x2437a: ldr r0, [pc, #0x2cc] */
    s7 = *(float *)(r0 + (0)); /* 0x2437c: vldr s7, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 2204); /* 0x24380: ldr r0, [pc, #0x2c8] */
    s5 = *(float *)(r0 + (8)); /* 0x24382: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x24386: ldr r0, [pc, #0x2c0] */
    s6 = *(float *)(r0 + (4)); /* 0x24388: vldr s6, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 2192); /* 0x2438c: ldr r0, [pc, #0x2b4] */
    s4 = *(float *)(r0 + (4)); /* 0x2438e: vldr s4, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x24392: adds r0, #0xc */
    s0 = s0 + (s4 * s10); /* 0x24394: vmla.f32 s0, s4, s10 */
    s2 = *(float *)(r0 + (4)); /* 0x24398: vldr s2, [r0, #4] */
    s0 = s0 + (s8 * s9); /* 0x2439c: vmla.f32 s0, s8, s9 */
    s0 = s0 - (s2 * s7); /* 0x243a0: vmls.f32 s0, s2, s7 */
    s0 = s0 - (s5 * s6); /* 0x243a4: vmls.f32 s0, s5, s6 */
    *(float *)(r0 + (0)) = s0; /* 0x243a8: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x243ac: subs r0, #0xc */
    *(float *)(r0 + (8)) = s4; /* 0x243ae: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x243b2: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x243b6: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x243b8: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x243bc: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x243c0: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x243c2: vstr s0, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x243c6: ldr r0, [pc, #0x274] */
    s1 = *(float *)(r1 + (0)); /* 0x243c8: vldr s1, [r1] */
    s10 = *(float *)(r1 + (4)); /* 0x243cc: vldr s10, [r1, #4] */
    flags_add(r1, 0xc, &n, &z, &c, &v); r1 = r1 + (0xc); /* 0x243d0: adds r1, #0xc */
    s6 = *(float *)(r0 + (0)); /* 0x243d2: vldr s6, [r0] */
    s8 = *(float *)(r1 + (8)); /* 0x243d6: vldr s8, [r1, #8] */
    flags_sub(r1, 0xc, &n, &z, &c, &v); r1 = r1 - (0xc); /* 0x243da: subs r1, #0xc */
    s7 = *(float *)(r0 + (4)); /* 0x243dc: vldr s7, [r0, #4] */
    r0 = r1 + (0x18); /* 0x243e0: add.w r0, r1, #0x18 */
    s1 = (s0 * s1); /* 0x243e4: vmul.f32 s1, s0, s1 */
    s5 = *(float *)(r0 + (8)); /* 0x243e8: vldr s5, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x243ec: subs r0, #0xc */
    s9 = *(float *)(r1 + (8)); /* 0x243ee: vldr s9, [r1, #8] */
    s2 = *(float *)(r0 + (4)); /* 0x243f2: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x243f6: adds r0, #0xc */
    s1 = s1 + (s2 * s10); /* 0x243f8: vmla.f32 s1, s2, s10 */
    s4 = *(float *)(r0 + (4)); /* 0x243fc: vldr s4, [r0, #4] */
    s1 = s1 + (s8 * s9); /* 0x24400: vmla.f32 s1, s8, s9 */
    s1 = s1 - (s4 * s6); /* 0x24404: vmls.f32 s1, s4, s6 */
    s1 = s1 - (s5 * s7); /* 0x24408: vmls.f32 s1, s5, s7 */
    *(float *)(r0 + (0)) = s1; /* 0x2440c: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x24410: subs r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x24412: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x24416: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x2441a: adds r0, #0xc */
    *(float *)(r0 + (8)) = s4; /* 0x2441c: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x24420: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x24424: adds r0, #0x18 */
    r2 = r0 - (0xc); /* 0x24426: sub.w r2, r0, #0xc */
    *(float *)(r0 + (0)) = s1; /* 0x2442a: vstr s1, [r0] */
    r1 = r0 + (0xc); /* 0x2442e: add.w r1, r0, #0xc */
    s0 = *(float *)(r2 + (0)); /* 0x24432: vldr s0, [r2] */
    s10 = *(float *)(r2 + (4)); /* 0x24436: vldr s10, [r2, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x2443a: vldr s4, [r0, #4] */
    s0 = (s1 * s0); /* 0x2443e: vmul.f32 s0, s1, s0 */
    s9 = *(float *)(r2 + (8)); /* 0x24442: vldr s9, [r2, #8] */
    s8 = *(float *)(r0 + (8)); /* 0x24446: vldr s8, [r0, #8] */
    s6 = *(float *)(r3 + (0)); /* 0x2444a: vldr s6, [r3] */
    s0 = s0 + (s4 * s10); /* 0x2444e: vmla.f32 s0, s4, s10 */
    s2 = *(float *)(r1 + (4)); /* 0x24452: vldr s2, [r1, #4] */
    s7 = *(float *)(r3 + (4)); /* 0x24456: vldr s7, [r3, #4] */
    s5 = *(float *)(r1 + (8)); /* 0x2445a: vldr s5, [r1, #8] */
    s0 = s0 + (s8 * s9); /* 0x2445e: vmla.f32 s0, s8, s9 */
    s0 = s0 - (s2 * s6); /* 0x24462: vmls.f32 s0, s2, s6 */
    s0 = s0 - (s5 * s7); /* 0x24466: vmls.f32 s0, s5, s7 */
    *(float *)(r1 + (0)) = s0; /* 0x2446a: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s4; /* 0x2446e: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x24472: vstr s1, [r0, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x24476: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x2447a: vstr s0, [r1, #4] */
    s4 = 0x1.6666660000000p-2f; /* 0x2447e: vldr s4, [pc, #468] */
    r1 = r3 - (0x54); /* 0x24482: sub.w r1, r3, #0x54 */
    s1 = s0; /* 0x24486: vmov.f32 s1, s0 */
    s2 = *(float *)(r1 + (12)); /* 0x2448a: vldr s2, [r1, #12] */
    flags_add(r0, 0x3c, &n, &z, &c, &v); r0 = r0 + (0x3c); /* 0x2448e: adds r0, #0x3c */
    r1 = r0 - (0x24); /* 0x24490: sub.w r1, r0, #0x24 */
    s1 = s1 + (s2 * s4); /* 0x24494: vmla.f32 s1, s2, s4 */
    r6 = r0 + (0x14); /* 0x24498: add.w r6, r0, #0x14 */
    r2 = r0 - (0x10); /* 0x2449c: sub.w r2, r0, #0x10 */
    *(float *)(r0 + (0)) = s1; /* 0x244a0: vstr s1, [r0] */
    s2 = *(float *)(r1 + (0)); /* 0x244a4: vldr s2, [r1] */
    s10 = *(float *)(r1 + (4)); /* 0x244a8: vldr s10, [r1, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x244ac: vldr s4, [r0, #4] */
    s2 = (s1 * s2); /* 0x244b0: vmul.f32 s2, s1, s2 */
    s11 = *(float *)(r1 + (8)); /* 0x244b4: vldr s11, [r1, #8] */
    s5 = *(float *)(r0 + (8)); /* 0x244b8: vldr s5, [r0, #8] */
    s12 = *(float *)(r1 + (12)); /* 0x244bc: vldr s12, [r1, #12] */
    s2 = s2 + (s4 * s10); /* 0x244c0: vmla.f32 s2, s4, s10 */
    s6 = *(float *)(r0 + (12)); /* 0x244c4: vldr s6, [r0, #12] */
    s14 = *(float *)(r1 + (16)); /* 0x244c8: vldr s14, [r1, #16] */
    s13 = *(float *)(r0 + (16)); /* 0x244cc: vldr s13, [r0, #16] */
    s15 = *(float *)(r2 + (0)); /* 0x244d0: vldr s15, [r2] */
    s7 = *(float *)(r6 + (4)); /* 0x244d4: vldr s7, [r6, #4] */
    s2 = s2 + (s5 * s11); /* 0x244d8: vmla.f32 s2, s5, s11 */
    s16 = *(float *)(r2 + (4)); /* 0x244dc: vldr s16, [r2, #4] */
    s8 = *(float *)(r6 + (8)); /* 0x244e0: vldr s8, [r6, #8] */
    s18 = *(float *)(r2 + (8)); /* 0x244e4: vldr s18, [r2, #8] */
    s9 = *(float *)(r6 + (12)); /* 0x244e8: vldr s9, [r6, #12] */
    s20 = *(float *)(r2 + (12)); /* 0x244ec: vldr s20, [r2, #12] */
    s2 = s2 + (s6 * s12); /* 0x244f0: vmla.f32 s2, s6, s12 */
    s19 = *(float *)(r6 + (16)); /* 0x244f4: vldr s19, [r6, #16] */
    r1 = r0 + (0x34); /* 0x244f8: add.w r1, r0, #0x34 */
    s2 = s2 + (s13 * s14); /* 0x244fc: vmla.f32 s2, s13, s14 */
    s2 = s2 - (s7 * s15); /* 0x24500: vmls.f32 s2, s7, s15 */
    s2 = s2 - (s8 * s16); /* 0x24504: vmls.f32 s2, s8, s16 */
    s2 = s2 - (s9 * s18); /* 0x24508: vmls.f32 s2, s9, s18 */
    s2 = s2 - (s19 * s20); /* 0x2450c: vmls.f32 s2, s19, s20 */
    *(float *)(r6 + (0)) = s2; /* 0x24510: vstr s2, [r6] */
    *(float *)(r0 + (16)) = s6; /* 0x24514: vstr s6, [r0, #16] */
    *(float *)(r0 + (12)) = s5; /* 0x24518: vstr s5, [r0, #12] */
    *(float *)(r0 + (8)) = s4; /* 0x2451c: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x24520: vstr s1, [r0, #4] */
    *(float *)(r6 + (16)) = s9; /* 0x24524: vstr s9, [r6, #16] */
    *(float *)(r6 + (12)) = s8; /* 0x24528: vstr s8, [r6, #12] */
    *(float *)(r6 + (8)) = s7; /* 0x2452c: vstr s7, [r6, #8] */
    *(float *)(r6 + (4)) = s2; /* 0x24530: vstr s2, [r6, #4] */
    flags_add(r0, 0x28, &n, &z, &c, &v); r0 = r0 + (0x28); /* 0x24534: adds r0, #0x28 */
    *(float *)(r1 + (0)) = s0; /* 0x24536: vstr s0, [r1] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x2453a: adds r3, #0x8 */
    s1 = *(float *)(r0 + (0)); /* 0x2453c: vldr s1, [r0] */
    s9 = *(float *)(r0 + (4)); /* 0x24540: vldr s9, [r0, #4] */
    s8 = *(float *)(r0 + (8)); /* 0x24544: vldr s8, [r0, #8] */
    s7 = *(float *)(r1 + (8)); /* 0x24548: vldr s7, [r1, #8] */
    s5 = *(float *)(r3 + (0)); /* 0x2454c: vldr s5, [r3] */
    s6 = *(float *)(r3 + (4)); /* 0x24550: vldr s6, [r3, #4] */
    r2 = r0 + (0x18); /* 0x24554: add.w r2, r0, #0x18 */
    s16 = (s0 * s1); /* 0x24558: vmul.f32 s16, s0, s1 */
    s1 = *(float *)(r1 + (4)); /* 0x2455c: vldr s1, [r1, #4] */
    s2 = *(float *)(r2 + (4)); /* 0x24560: vldr s2, [r2, #4] */
    s4 = *(float *)(r2 + (8)); /* 0x24564: vldr s4, [r2, #8] */
    s16 = s16 + (s1 * s9); /* 0x24568: vmla.f32 s16, s1, s9 */
    s18 = (s26 / s3); /* 0x2456c: vdiv.f32 s18, s26, s3 */
    r0 = r3 - (0x5c); /* 0x24570: sub.w r0, r3, #0x5c */
    s16 = s16 + (s7 * s8); /* 0x24574: vmla.f32 s16, s7, s8 */
    s16 = s16 - (s2 * s5); /* 0x24578: vmls.f32 s16, s2, s5 */
    s16 = s16 - (s4 * s6); /* 0x2457c: vmls.f32 s16, s4, s6 */
    *(float *)(r2 + (0)) = s16; /* 0x24580: vstr s16, [r2] */
    *(float *)(r1 + (8)) = s1; /* 0x24584: vstr s1, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x24588: vstr s0, [r1, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x2458c: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s16; /* 0x24590: vstr s16, [r2, #4] */
    s1 = 0x1.921fb60000000p+2f; /* 0x24594: vldr s1, [pc, #192] */
    s0 = *(float *)(r0 + (0)); /* 0x24598: vldr s0, [r0] */
    s1 = (s3 * s1); /* 0x2459c: vmul.f32 s1, s3, s1 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x245a0: vcvt.f32.s32 s0, s0 */
    s0 = (s1 * s0); /* 0x245a4: vmul.f32 s0, s1, s0 */
    s0 = stock_lfo(s0, false); /* 0x245a8: bl 0x23b18 */
    s0 = stock_lfo_asin(s0); /* 0x245ac: bl 0x239ec */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x245b0: ldr r0, [pc, #0x54] */
    s1 = 0x1.45f3060000000p-1f; /* 0x245b2: vldr s1, [pc, #168] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x245b6: ldr r1, [pc, #0x50] */
    r0 = *(AliasWord *)(r0 + (0)); /* 0x245b8: ldr r0, [r0] */
    s5 = (s0 * s1); /* 0x245ba: vmul.f32 s5, s0, s1 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x245be: adds r0, r0, #0x1 */
    *(AliasWord *)(r1 + (0)) = r0; /* 0x245c0: str r0, [r1] */
    s0 = from_bits(r0); /* 0x245c2: vmov s0, r0 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x245c6: vcvt.f32.s32 s0, s0 */
    fn = (s0 < s18); fz = (s0 == s18); fv = (s0 != s0 || s18 != s18); fc = !fn; /* 0x245ca: vcmpe.f32 s0, s18 */
    n = fn; z = fz; c = fc; v = fv; /* 0x245ce: vmrs APSR_nzcv, fpscr */
    s1 = -(s5); /* 0x245d2: vneg.f32 s1, s5 */
    ; /* 0x245d6: itt ge */
    if (n == v) { r0 = 0x0; } /* 0x245d8: movge r0, #0x0 */
    if (n == v) { *(AliasWord *)(r5 + (0)) = r0; } /* 0x245da: strge r0, [r5] */
    s3 = 0x1.fe00000000000p+7f; /* 0x245dc: vldr s3, [pc, #128] */
    s5 = (s5 + s26); /* 0x245e0: vadd.f32 s5, s5, s26 */
    s6 = (s1 + s26); /* 0x245e4: vadd.f32 s6, s1, s26 */
    s0 = s27; /* 0x245e8: vmov.f32 s0, s27 */
    s4 = *(float *)(r5 + (24)); /* 0x245ec: vldr s4, [r5, #24] */
    s1 = (s5 * s28); /* 0x245f0: vmul.f32 s1, s5, s28 */
    s2 = s0; /* 0x245f4: vmov.f32 s2, s0 */
    s5 = (s6 * s28); /* 0x245f8: vmul.f32 s5, s6, s28 */
    goto L24664; /* 0x245fc: b 0x24664 */
L24664: s1 = (s1 * s3); /* 0x24664: vmul.f32 s1, s1, s3 */
    s3 = (s5 * s3); /* 0x24668: vmul.f32 s3, s5, s3 */
    r1 = (uintptr_t)((uint8_t *)state + 52); /* 0x2466c: ldr r1, [pc, #0x32c] */
    r12 = 0x0; /* 0x2466e: mov.w r12, #0x0 */
    r2 = (uintptr_t)((uint8_t *)state + 100); /* 0x24672: ldr r2, [pc, #0x32c] */
    s0 = s0 + (s1 * s4); /* 0x24674: vmla.f32 s0, s1, s4 */
    s2 = s2 + (s3 * s4); /* 0x24678: vmla.f32 s2, s3, s4 */
    s3 = *(float *)(r6 + (0)); /* 0x2467c: vldr s3, [r6] */
    r6 = *(AliasWord *)(r1 + (0)); /* 0x24680: ldr r6, [r1] */
    s1 = from_bits((uint32_t)truncate_signed(s0)); /* 0x24682: vcvt.s32.f32 s1, s0 */
    r0 = r2 + (((uint32_t)r6 << 2)); /* 0x24686: add.w r0, r2, r6, lsl #2 */
    flags_add(r6, 0x1, &n, &z, &c, &v); r6 = r6 + (0x1); /* 0x2468a: adds r6, r6, #0x1 */
    r3 = to_bits(s1); /* 0x2468c: vmov r3, s1 */
    *(float *)(r0 + (0)) = s3; /* 0x24690: vstr s3, [r0] */
    flags_sub(r6, 0x104, &n, &z, &c, &v); /* 0x24694: cmp.w r6, #0x104 */
    *(AliasWord *)(r1 + (0)) = r6; /* 0x24698: str r6, [r1] */
    s1 = from_bits(r3); /* 0x2469a: vmov s1, r3 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x2469e: vcvt.f32.s32 s1, s1 */
    s0 = (s0 - s1); /* 0x246a2: vsub.f32 s0, s0, s1 */
    ; /* 0x246a6: it ge */
    if (n == v) { *(AliasWord *)(r1 + (0)) = r12; } /* 0x246a8: strge.w r12, [r1] */
    r0 = (uintptr_t)((uint8_t *)state + 60); /* 0x246ac: ldr r0, [pc, #0x2f4] */
    r6 = *(AliasWord *)(r1 + (0)); /* 0x246ae: ldr r6, [r1] */
    flags_sub(r6, r3, &n, &z, &c, &v); r3 = r6 - (r3); /* 0x246b0: subs r3, r6, r3 */
    *(AliasWord *)(r0 + (0)) = r3; /* 0x246b2: str r3, [r0] */
    ; /* 0x246b4: itt mi */
    if (n) { r3 = r3 + (0x104); } /* 0x246b6: addmi.w r3, r3, #0x104 */
    if (n) { *(AliasWord *)(r0 + (0)) = r3; } /* 0x246ba: strmi r3, [r0] */
    r6 = r2 + (((uint32_t)r3 << 2)); /* 0x246bc: add.w r6, r2, r3, lsl #2 */
    flags_sub(r3, 0x1, &n, &z, &c, &v); r3 = r3 - (0x1); /* 0x246c0: subs r3, r3, #0x1 */
    s4 = *(float *)(r6 + (0)); /* 0x246c2: vldr s4, [r6] */
    *(AliasWord *)(r0 + (0)) = r3; /* 0x246c6: str r3, [r0] */
    ; /* 0x246c8: itt mi */
    if (n) { r3 = r3 + (0x104); } /* 0x246ca: addmi.w r3, r3, #0x104 */
    if (n) { *(AliasWord *)(r0 + (0)) = r3; } /* 0x246ce: strmi r3, [r0] */
    r2 = r2 + (((uint32_t)r3 << 2)); /* 0x246d0: add.w r2, r2, r3, lsl #2 */
    r3 = *(AliasWord *)(r1 + (0x4)); /* 0x246d4: ldr r3, [r1, #0x4] */
    s5 = (s26 - s0); /* 0x246d6: vsub.f32 s5, s26, s0 */
    s1 = *(float *)(r2 + (0)); /* 0x246da: vldr s1, [r2] */
    r6 = r7 + (((uint32_t)r3 << 2)); /* 0x246de: add.w r6, r7, r3, lsl #2 */
    flags_add(r3, 0x1, &n, &z, &c, &v); r3 = r3 + (0x1); /* 0x246e2: adds r3, r3, #0x1 */
    s1 = (s1 * s0); /* 0x246e4: vmul.f32 s1, s1, s0 */
    s0 = from_bits((uint32_t)truncate_signed(s2)); /* 0x246e8: vcvt.s32.f32 s0, s2 */
    *(float *)(r6 + (0)) = s3; /* 0x246ec: vstr s3, [r6] */
    flags_sub(r3, 0x104, &n, &z, &c, &v); /* 0x246f0: cmp.w r3, #0x104 */
    *(AliasWord *)(r1 + (0x4)) = r3; /* 0x246f4: str r3, [r1, #0x4] */
    r2 = to_bits(s0); /* 0x246f6: vmov r2, s0 */
    s1 = s1 + (s4 * s5); /* 0x246fa: vmla.f32 s1, s4, s5 */
    s0 = from_bits(r2); /* 0x246fe: vmov s0, r2 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x24702: vcvt.f32.s32 s0, s0 */
    s2 = (s2 - s0); /* 0x24706: vsub.f32 s2, s2, s0 */
    ; /* 0x2470a: it ge */
    if (n == v) { *(AliasWord *)(r1 + (0x4)) = r12; } /* 0x2470c: strge.w r12, [r1, #0x4] */
    r1 = *(AliasWord *)(r1 + (0x4)); /* 0x24710: ldr r1, [r1, #0x4] */
    flags_sub(r1, r2, &n, &z, &c, &v); r1 = r1 - (r2); /* 0x24712: subs r1, r1, r2 */
    *(AliasWord *)(r0 + (0x4)) = r1; /* 0x24714: str r1, [r0, #0x4] */
    ; /* 0x24716: itt mi */
    if (n) { r1 = r1 + (0x104); } /* 0x24718: addmi.w r1, r1, #0x104 */
    if (n) { *(AliasWord *)(r0 + (0x4)) = r1; } /* 0x2471c: strmi r1, [r0, #0x4] */
    r2 = r7 + (((uint32_t)r1 << 2)); /* 0x2471e: add.w r2, r7, r1, lsl #2 */
    flags_sub(r1, 0x1, &n, &z, &c, &v); r1 = r1 - (0x1); /* 0x24722: subs r1, r1, #0x1 */
    s3 = *(float *)(r2 + (0)); /* 0x24724: vldr s3, [r2] */
    *(AliasWord *)(r0 + (0x4)) = r1; /* 0x24728: str r1, [r0, #0x4] */
    ; /* 0x2472a: itt mi */
    if (n) { r1 = r1 + (0x104); } /* 0x2472c: addmi.w r1, r1, #0x104 */
    if (n) { *(AliasWord *)(r0 + (0x4)) = r1; } /* 0x24730: strmi r1, [r0, #0x4] */
    r0 = r7 + (((uint32_t)r1 << 2)); /* 0x24732: add.w r0, r7, r1, lsl #2 */
    s4 = (s26 - s2); /* 0x24736: vsub.f32 s4, s26, s2 */
    s0 = *(float *)(r0 + (0)); /* 0x2473a: vldr s0, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 2428); /* 0x2473e: ldr r0, [pc, #0x268] */
    r2 = r0 - (0x1c); /* 0x24740: sub.w r2, r0, #0x1c */
    s2 = (s0 * s2); /* 0x24744: vmul.f32 s2, s0, s2 */
    *(float *)(r0 + (0)) = s1; /* 0x24748: vstr s1, [r0] */
    s20 = *(float *)(r2 + (0)); /* 0x2474c: vldr s20, [r2] */
    s19 = *(float *)(r2 + (4)); /* 0x24750: vldr s19, [r2, #4] */
    s2 = s2 + (s3 * s4); /* 0x24754: vmla.f32 s2, s3, s4 */
    s0 = (s1 * s20); /* 0x24758: vmul.f32 s0, s1, s20 */
    s3 = *(float *)(r0 + (4)); /* 0x2475c: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x24760: vldr s4, [r0, #8] */
    s18 = *(float *)(r2 + (8)); /* 0x24764: vldr s18, [r2, #8] */
    s0 = s0 + (s3 * s19); /* 0x24768: vmla.f32 s0, s3, s19 */
    s7 = *(float *)(r0 + (12)); /* 0x2476c: vldr s7, [r0, #12] */
    s11 = *(float *)(r2 + (12)); /* 0x24770: vldr s11, [r2, #12] */
    r1 = r0 + (0x10); /* 0x24774: add.w r1, r0, #0x10 */
    r3 = r0 - (0xc); /* 0x24778: sub.w r3, r0, #0xc */
    s5 = *(float *)(r1 + (4)); /* 0x2477c: vldr s5, [r1, #4] */
    s0 = s0 + (s4 * s18); /* 0x24780: vmla.f32 s0, s4, s18 */
    s15 = *(float *)(r3 + (0)); /* 0x24784: vldr s15, [r3] */
    s6 = *(float *)(r1 + (8)); /* 0x24788: vldr s6, [r1, #8] */
    s10 = *(float *)(r3 + (4)); /* 0x2478c: vldr s10, [r3, #4] */
    s8 = *(float *)(r1 + (12)); /* 0x24790: vldr s8, [r1, #12] */
    s9 = *(float *)(r3 + (8)); /* 0x24794: vldr s9, [r3, #8] */
    s0 = s0 + (s7 * s11); /* 0x24798: vmla.f32 s0, s7, s11 */
    s0 = s0 - (s5 * s15); /* 0x2479c: vmls.f32 s0, s5, s15 */
    s0 = s0 - (s6 * s10); /* 0x247a0: vmls.f32 s0, s6, s10 */
    s0 = s0 - (s8 * s9); /* 0x247a4: vmls.f32 s0, s8, s9 */
    *(float *)(r1 + (0)) = s0; /* 0x247a8: vstr s0, [r1] */
    *(float *)(r0 + (12)) = s4; /* 0x247ac: vstr s4, [r0, #12] */
    *(float *)(r0 + (8)) = s3; /* 0x247b0: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x247b4: vstr s1, [r0, #4] */
    *(float *)(r1 + (12)) = s6; /* 0x247b8: vstr s6, [r1, #12] */
    flags_add(r0, 0x5c, &n, &z, &c, &v); r0 = r0 + (0x5c); /* 0x247bc: adds r0, #0x5c */
    *(float *)(r1 + (8)) = s5; /* 0x247be: vstr s5, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x247c2: vstr s0, [r1, #4] */
    r2 = r0 - (0x1c); /* 0x247c6: sub.w r2, r0, #0x1c */
    *(float *)(r0 + (0)) = s0; /* 0x247ca: vstr s0, [r0] */
    s14 = *(float *)(r2 + (0)); /* 0x247ce: vldr s14, [r2] */
    s3 = *(float *)(r0 + (4)); /* 0x247d2: vldr s3, [r0, #4] */
    s4 = *(float *)(r2 + (4)); /* 0x247d6: vldr s4, [r2, #4] */
    s1 = (s0 * s14); /* 0x247da: vmul.f32 s1, s0, s14 */
    s5 = *(float *)(r0 + (8)); /* 0x247de: vldr s5, [r0, #8] */
    s6 = *(float *)(r2 + (8)); /* 0x247e2: vldr s6, [r2, #8] */
    s22 = *(float *)(r0 + (12)); /* 0x247e6: vldr s22, [r0, #12] */
    s1 = s1 + (s3 * s4); /* 0x247ea: vmla.f32 s1, s3, s4 */
    s7 = *(float *)(r2 + (12)); /* 0x247ee: vldr s7, [r2, #12] */
    r1 = r0 + (0x10); /* 0x247f2: add.w r1, r0, #0x10 */
    r3 = r0 - (0xc); /* 0x247f6: sub.w r3, r0, #0xc */
    s8 = *(float *)(r1 + (4)); /* 0x247fa: vldr s8, [r1, #4] */
    s12 = *(float *)(r3 + (0)); /* 0x247fe: vldr s12, [r3] */
    s1 = s1 + (s5 * s6); /* 0x24802: vmla.f32 s1, s5, s6 */
    s13 = *(float *)(r1 + (8)); /* 0x24806: vldr s13, [r1, #8] */
    s21 = *(float *)(r3 + (4)); /* 0x2480a: vldr s21, [r3, #4] */
    s24 = *(float *)(r1 + (12)); /* 0x2480e: vldr s24, [r1, #12] */
    s25 = *(float *)(r3 + (8)); /* 0x24812: vldr s25, [r3, #8] */
    s1 = s1 + (s22 * s7); /* 0x24816: vmla.f32 s1, s22, s7 */
    s1 = s1 - (s8 * s12); /* 0x2481a: vmls.f32 s1, s8, s12 */
    s1 = s1 - (s13 * s21); /* 0x2481e: vmls.f32 s1, s13, s21 */
    s1 = s1 - (s24 * s25); /* 0x24822: vmls.f32 s1, s24, s25 */
    *(float *)(r1 + (0)) = s1; /* 0x24826: vstr s1, [r1] */
    *(float *)(r0 + (12)) = s5; /* 0x2482a: vstr s5, [r0, #12] */
    *(float *)(r0 + (8)) = s3; /* 0x2482e: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x24832: vstr s0, [r0, #4] */
    *(float *)(r1 + (12)) = s13; /* 0x24836: vstr s13, [r1, #12] */
    flags_sub(r0, 0x3c, &n, &z, &c, &v); r0 = r0 - (0x3c); /* 0x2483a: subs r0, #0x3c */
    *(float *)(r1 + (8)) = s8; /* 0x2483c: vstr s8, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x24840: vstr s1, [r1, #4] */
    *(float *)(r0 + (0)) = s2; /* 0x24844: vstr s2, [r0] */
    s0 = (s2 * s20); /* 0x24848: vmul.f32 s0, s2, s20 */
    s5 = *(float *)(r0 + (4)); /* 0x2484c: vldr s5, [r0, #4] */
    s8 = *(float *)(r0 + (8)); /* 0x24850: vldr s8, [r0, #8] */
    s20 = *(float *)(r0 + (12)); /* 0x24854: vldr s20, [r0, #12] */
    r1 = r0 + (0x10); /* 0x24858: add.w r1, r0, #0x10 */
    s0 = s0 + (s5 * s19); /* 0x2485c: vmla.f32 s0, s5, s19 */
    s13 = *(float *)(r1 + (4)); /* 0x24860: vldr s13, [r1, #4] */
    s3 = *(float *)(r1 + (8)); /* 0x24864: vldr s3, [r1, #8] */
    s22 = *(float *)(r1 + (12)); /* 0x24868: vldr s22, [r1, #12] */
    s0 = s0 + (s8 * s18); /* 0x2486c: vmla.f32 s0, s8, s18 */
    s0 = s0 + (s20 * s11); /* 0x24870: vmla.f32 s0, s20, s11 */
    s0 = s0 - (s13 * s15); /* 0x24874: vmls.f32 s0, s13, s15 */
    s0 = s0 - (s3 * s10); /* 0x24878: vmls.f32 s0, s3, s10 */
    s0 = s0 - (s22 * s9); /* 0x2487c: vmls.f32 s0, s22, s9 */
    *(float *)(r1 + (0)) = s0; /* 0x24880: vstr s0, [r1] */
    *(float *)(r0 + (12)) = s8; /* 0x24884: vstr s8, [r0, #12] */
    *(float *)(r0 + (8)) = s5; /* 0x24888: vstr s5, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x2488c: vstr s2, [r0, #4] */
    *(float *)(r1 + (12)) = s3; /* 0x24890: vstr s3, [r1, #12] */
    flags_add(r0, 0x5c, &n, &z, &c, &v); r0 = r0 + (0x5c); /* 0x24894: adds r0, #0x5c */
    *(float *)(r1 + (8)) = s13; /* 0x24896: vstr s13, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x2489a: vstr s0, [r1, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x2489e: vstr s0, [r0] */
    s2 = (s0 * s14); /* 0x248a2: vmul.f32 s2, s0, s14 */
    s9 = *(float *)(r0 + (4)); /* 0x248a6: vldr s9, [r0, #4] */
    s8 = *(float *)(r0 + (8)); /* 0x248aa: vldr s8, [r0, #8] */
    s11 = *(float *)(r0 + (12)); /* 0x248ae: vldr s11, [r0, #12] */
    s2 = s2 + (s9 * s4); /* 0x248b2: vmla.f32 s2, s9, s4 */
    r1 = r0 + (0x10); /* 0x248b6: add.w r1, r0, #0x10 */
    s5 = *(float *)(r1 + (4)); /* 0x248ba: vldr s5, [r1, #4] */
    s3 = *(float *)(r1 + (8)); /* 0x248be: vldr s3, [r1, #8] */
    s10 = *(float *)(r1 + (12)); /* 0x248c2: vldr s10, [r1, #12] */
    s2 = s2 + (s8 * s6); /* 0x248c6: vmla.f32 s2, s8, s6 */
    s2 = s2 + (s11 * s7); /* 0x248ca: vmla.f32 s2, s11, s7 */
    s2 = s2 - (s5 * s12); /* 0x248ce: vmls.f32 s2, s5, s12 */
    s2 = s2 - (s3 * s21); /* 0x248d2: vmls.f32 s2, s3, s21 */
    s2 = s2 - (s10 * s25); /* 0x248d6: vmls.f32 s2, s10, s25 */
    *(float *)(r1 + (0)) = s2; /* 0x248da: vstr s2, [r1] */
    *(float *)(r0 + (12)) = s8; /* 0x248de: vstr s8, [r0, #12] */
    *(float *)(r0 + (8)) = s9; /* 0x248e2: vstr s9, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x248e6: vstr s0, [r0, #4] */
    *(float *)(r1 + (12)) = s3; /* 0x248ea: vstr s3, [r1, #12] */
    *(float *)(r1 + (8)) = s5; /* 0x248ee: vstr s5, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x248f2: vstr s2, [r1, #4] */
    *(float *)(r5 + (12)) = s1; /* 0x248f6: vstr s1, [r5, #12] */
    s0 = (s1 + s16); /* 0x248fa: vadd.f32 s0, s1, s16 */
    s1 = (s2 + s16); /* 0x248fe: vadd.f32 s1, s2, s16 */
    *(float *)(r5 + (16)) = s2; /* 0x24902: vstr s2, [r5, #16] */
    *(float *)(r8 + (0)) = s0; /* 0x24906: vstr s0, [r8] */
    *(float *)(r8 + (4)) = s1; /* 0x2490a: vstr s1, [r8, #4] */
L2490e: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x2490e: adds r4, r4, #0x2 */
    flags_sub(r4, r9, &n, &z, &c, &v); /* 0x24910: cmp r4, r9 */
    if (n != v) { goto L242d8; } /* 0x24912: blt.w 0x242d8 */
    ; /* 0x24916: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x2491a: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
L2491e: flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x2491e: cmp r0, #0x0 */
    ; /* 0x24920: it eq */
    if (z) { s0 = 4.000000e+00f; } /* 0x24922: vmoveq.f32 s0, #4.000000e+00 */
    if (z) { goto L24982; } /* 0x24926: beq 0x24982 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); /* 0x24928: cmp r0, #0x1 */
    ; /* 0x2492a: it eq */
    if (z) { s0 = s27; } /* 0x2492c: vmoveq.f32 s0, s27 */
    if (z) { goto L24982; } /* 0x24930: beq 0x24982 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); /* 0x24932: cmp r0, #0x2 */
    ; /* 0x24934: it eq */
    if (z) { s0 = 3.000000e+00f; } /* 0x24936: vmoveq.f32 s0, #3.000000e+00 */
    if (z) { goto L24982; } /* 0x2493a: beq 0x24982 */
    flags_sub(r0, 0x3, &n, &z, &c, &v); /* 0x2493c: cmp r0, #0x3 */
    ; /* 0x2493e: it eq */
    if (z) { s0 = 0x1.5555540000000p+0f; } /* 0x24940: vldreq s0, [pc, #104] */
    if (z) { goto L24982; } /* 0x24944: beq 0x24982 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x24946: cmp r0, #0x4 */
    if (z) { goto L2497e; } /* 0x24948: beq 0x2497e */
    flags_sub(r0, 0x5, &n, &z, &c, &v); /* 0x2494a: cmp r0, #0x5 */
    ; /* 0x2494c: it eq */
    if (z) { s0 = 1.500000e+00f; } /* 0x2494e: vmoveq.f32 s0, #1.500000e+00 */
    if (z) { goto L24982; } /* 0x24952: beq 0x24982 */
    flags_sub(r0, 0x6, &n, &z, &c, &v); /* 0x24954: cmp r0, #0x6 */
    ; /* 0x24956: it eq */
    if (z) { s0 = 0x1.5555560000000p-1f; } /* 0x24958: vldreq s0, [pc, #84] */
    if (z) { goto L24982; } /* 0x2495c: beq 0x24982 */
    flags_sub(r0, 0x7, &n, &z, &c, &v); /* 0x2495e: cmp r0, #0x7 */
    ; /* 0x24960: it eq */
    if (z) { s0 = s28; } /* 0x24962: vmoveq.f32 s0, s28 */
    if (z) { goto L24982; } /* 0x24966: beq 0x24982 */
    flags_sub(r0, 0x8, &n, &z, &c, &v); /* 0x24968: cmp r0, #0x8 */
    ; /* 0x2496a: it eq */
    if (z) { s0 = 7.500000e-01f; } /* 0x2496c: vmoveq.f32 s0, #7.500000e-01 */
    if (z) { goto L24982; } /* 0x24970: beq 0x24982 */
    flags_sub(r0, 0x9, &n, &z, &c, &v); /* 0x24972: cmp r0, #0x9 */
    ; /* 0x24974: ite eq */
    if (z) { s0 = 0x1.5555540000000p-2f; } /* 0x24976: vldreq s0, [pc, #60] */
    if (!z) { flags_sub(r0, 0xa, &n, &z, &c, &v); } /* 0x2497a: cmpne r0, #0xa */
    if (z) { goto L24982; } /* 0x2497c: beq 0x24982 */
L2497e: s0 = s26; /* 0x2497e: vmov.f32 s0, s26 */
L24982: s2 = from_bits(r2); /* 0x24982: vmov s2, r2 */
    s3 = 0x1.60cccc0000000p+5f; /* 0x24986: vldr s3, [pc, #48] */
    s2 = (float)to_bits(s2); /* 0x2498a: vcvt.f32.u32 s2, s2 */
    s2 = (s2 * s3); /* 0x2498e: vmul.f32 s2, s2, s3 */
    s2 = (s2 * s0); /* 0x24992: vmul.f32 s2, s2, s0 */
    s0 = (s26 / s2); /* 0x24996: vdiv.f32 s0, s26, s2 */
    goto L2429c; /* 0x2499a: b 0x2429c */
}

AMPERO_EFFECT(init, process);
