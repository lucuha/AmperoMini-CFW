/* C transcription of GreenPhaser. Stock FX1 SHA-256: 455518bd9dfd55b63439651903c0a06142bf6c8bd70ae1fdf707fc82b860ef62 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[128];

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
    uintptr_t r0 = 0, r1 = 0, r2 = 0;
    float s0 = 0, s1 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    r1 = *(uint16_t *)(r0 + (0)); /* 0x23dd4: ldrh r1, [r0] */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23dd6: ldr r2, [pc, #0xa0] */
    s0 = from_bits(r1); /* 0x23dd8: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23ddc: ldr r1, [pc, #0x9c] */
    s1 = *(float *)(r2 + (0)); /* 0x23dde: vldr s1, [r2] */
    s0 = (float)to_bits(s0); /* 0x23de2: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23de6: vmul.f32 s0, s0, s1 */
    s1 = 0x0.0p+0f; /* 0x23dea: vldr s1, [pc, #148] */
    *(float *)(r1 + (24)) = s0; /* 0x23dee: vstr s0, [r1, #24] */
    r2 = *(uint16_t *)(r0 + (0x2)); /* 0x23df2: ldrh r2, [r0, #0x2] */
    s0 = from_bits(r2); /* 0x23df4: vmov s0, r2 */
    r2 = 0x0; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x23df8: movs r2, #0x0 */
    s0 = (float)to_bits(s0); /* 0x23dfa: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (16)) = s0; /* 0x23dfe: vstr s0, [r1, #16] */
    r0 = *(uint16_t *)(r0 + (0x4)); /* 0x23e02: ldrh r0, [r0, #0x4] */
    s0 = from_bits(r0); /* 0x23e04: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x23e08: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (32)) = s0; /* 0x23e0c: vstr s0, [r1, #32] */
    *(AliasWord *)(r1 + (0)) = r2; /* 0x23e10: str r2, [r1] */
    *(float *)(r1 + (8)) = s1; /* 0x23e12: vstr s1, [r1, #8] */
    *(AliasWord *)(r1 + (0x34)) = r2; /* 0x23e16: str r2, [r1, #0x34] */
    *(AliasWord *)(r1 + (0x38)) = r2; /* 0x23e18: str r2, [r1, #0x38] */
    *(AliasWord *)(r1 + (0x3c)) = r2; /* 0x23e1a: str r2, [r1, #0x3c] */
    *(AliasWord *)(r1 + (0x40)) = r2; /* 0x23e1c: str r2, [r1, #0x40] */
    *(AliasWord *)(r1 + (0x44)) = r2; /* 0x23e1e: str r2, [r1, #0x44] */
    *(AliasWord *)(r1 + (0x48)) = r2; /* 0x23e20: str r2, [r1, #0x48] */
    *(AliasWord *)(r1 + (0x4c)) = r2; /* 0x23e22: str r2, [r1, #0x4c] */
    *(AliasWord *)(r1 + (0x50)) = r2; /* 0x23e24: str r2, [r1, #0x50] */
    *(AliasWord *)(r1 + (0x54)) = r2; /* 0x23e26: str r2, [r1, #0x54] */
    *(AliasWord *)(r1 + (0x58)) = r2; /* 0x23e28: str r2, [r1, #0x58] */
    *(AliasWord *)(r1 + (0x5c)) = r2; /* 0x23e2a: str r2, [r1, #0x5c] */
    *(AliasWord *)(r1 + (0x60)) = r2; /* 0x23e2c: str r2, [r1, #0x60] */
    *(AliasWord *)(r1 + (0x64)) = r2; /* 0x23e2e: str r2, [r1, #0x64] */
    *(AliasWord *)(r1 + (0x68)) = r2; /* 0x23e30: str r2, [r1, #0x68] */
    *(AliasWord *)(r1 + (0x6c)) = r2; /* 0x23e32: str r2, [r1, #0x6c] */
    *(AliasWord *)(r1 + (0x70)) = r2; /* 0x23e34: str r2, [r1, #0x70] */
    *(AliasWord *)(r1 + (0x84)) = r2; /* 0x23e36: str.w r2, [r1, #0x84] */
    *(AliasWord *)(r1 + (0x88)) = r2; /* 0x23e3a: str.w r2, [r1, #0x88] */
    *(AliasWord *)(r1 + (0x8c)) = r2; /* 0x23e3e: str.w r2, [r1, #0x8c] */
    *(AliasWord *)(r1 + (0x90)) = r2; /* 0x23e42: str.w r2, [r1, #0x90] */
    *(AliasWord *)(r1 + (0x94)) = r2; /* 0x23e46: str.w r2, [r1, #0x94] */
    *(AliasWord *)(r1 + (0x98)) = r2; /* 0x23e4a: str.w r2, [r1, #0x98] */
    *(AliasWord *)(r1 + (0x9c)) = r2; /* 0x23e4e: str.w r2, [r1, #0x9c] */
    *(AliasWord *)(r1 + (0xa0)) = r2; /* 0x23e52: str.w r2, [r1, #0xa0] */
    *(AliasWord *)(r1 + (0xa4)) = r2; /* 0x23e56: str.w r2, [r1, #0xa4] */
    *(AliasWord *)(r1 + (0xa8)) = r2; /* 0x23e5a: str.w r2, [r1, #0xa8] */
    *(AliasWord *)(r1 + (0xac)) = r2; /* 0x23e5e: str.w r2, [r1, #0xac] */
    *(AliasWord *)(r1 + (0xb0)) = r2; /* 0x23e62: str.w r2, [r1, #0xb0] */
    *(AliasWord *)(r1 + (0xb4)) = r2; /* 0x23e66: str.w r2, [r1, #0xb4] */
    *(AliasWord *)(r1 + (0xb8)) = r2; /* 0x23e6a: str.w r2, [r1, #0xb8] */
    *(AliasWord *)(r1 + (0xbc)) = r2; /* 0x23e6e: str.w r2, [r1, #0xbc] */
    *(AliasWord *)(r1 + (0xc0)) = r2; /* 0x23e72: str.w r2, [r1, #0xc0] */
    return; /* 0x23e76: bx lr */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23e84: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r9 = r0; /* 0x23e88: mov r9, r0 */
    r6 = r1; /* 0x23e8a: mov r6, r1 */
    ; /* 0x23e8c: vpush {d8, d9, d10, d11, d12, d13} */
    r10 = (uintptr_t)on; r3 = (uintptr_t)tap;
    r0 = *(uint16_t *)(r2 + (0)); /* 0x23e94: ldrh r0, [r2] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x23e96: ldr r4, [pc, #0x3f8] */
    r5 = 0x0; z = (r5 == 0); n = ((int32_t)r5 < 0); /* 0x23e98: movs r5, #0x0 */
    s0 = from_bits(r0); /* 0x23e9a: vmov s0, r0 */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23e9e: ldr r0, [pc, #0x3f4] */
    s19 = 1.000000e+00f; /* 0x23ea0: vmov.f32 s19, #1.000000e+00 */
    s0 = (float)to_bits(s0); /* 0x23ea4: vcvt.f32.u32 s0, s0 */
    s1 = *(float *)(r0 + (0)); /* 0x23ea8: vldr s1, [r0] */
    s18 = 5.000000e-01f; /* 0x23eac: vmov.f32 s18, #5.000000e-01 */
    s2 = (s0 * s1); /* 0x23eb0: vmul.f32 s2, s0, s1 */
    *(float *)(r4 + (20)) = s2; /* 0x23eb4: vstr s2, [r4, #20] */
    r0 = *(uint16_t *)(r2 + (0x2)); /* 0x23eb8: ldrh r0, [r2, #0x2] */
    s0 = from_bits(r0); /* 0x23eba: vmov s0, r0 */
    s1 = (float)to_bits(s0); /* 0x23ebe: vcvt.f32.u32 s1, s0 */
    *(float *)(r4 + (12)) = s1; /* 0x23ec2: vstr s1, [r4, #12] */
    r0 = *(uint16_t *)(r2 + (0x4)); /* 0x23ec6: ldrh r0, [r2, #0x4] */
    s1 = from_bits((uint32_t)truncate_signed(s1)); /* 0x23ec8: vcvt.s32.f32 s1, s1 */
    s0 = from_bits(r0); /* 0x23ecc: vmov s0, r0 */
    r2 = to_bits(s1); /* 0x23ed0: vmov r2, s1 */
    s0 = (float)to_bits(s0); /* 0x23ed4: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (28)) = s0; /* 0x23ed8: vstr s0, [r4, #28] */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x23edc: vcvt.s32.f32 s0, s0 */
    r0 = *(uint16_t *)(r3 + (0)); /* 0x23ee0: ldrh r0, [r3] */
    r1 = to_bits(s0); /* 0x23ee2: vmov r1, s0 */
    flags_sub(r1, 0x1, &n, &z, &c, &v); /* 0x23ee6: cmp r1, #0x1 */
    if (z) { goto L2421c; } /* 0x23ee8: beq.w 0x2421c */
    r0 = (uintptr_t)((const uint8_t *)rate_curve + 0); /* 0x23eec: ldr r0, [pc, #0x3a8] */
    r0 = r0 + (((uint32_t)r2 << 2)); /* 0x23eee: add.w r0, r0, r2, lsl #2 */
    s3 = 0x1.d6cb720000000p-13f; /* 0x23ef2: vldr s3, [pc, #936] */
    s0 = 0x1.305a240000000p-19f; /* 0x23ef6: vldr s0, [pc, #936] */
    s1 = *(float *)(r0 + (0)); /* 0x23efa: vldr s1, [r0] */
    s0 = s0 + (s1 * s3); /* 0x23efe: vmla.f32 s0, s1, s3 */
L23f02: flags_sub(r6, 0x0, &n, &z, &c, &v); /* 0x23f02: cmp r6, #0x0 */
    s1 = 0x1.db8cda0000000p-13f; /* 0x23f04: vldr s1, [pc, #924] */
    *(float *)(r4 + (4)) = s0; /* 0x23f08: vstr s0, [r4, #4] */
    s4 = *(float *)(r4 + (24)); /* 0x23f0c: vldr s4, [r4, #24] */
    s3 = *(float *)(r4 + (8)); /* 0x23f10: vldr s3, [r4, #8] */
    s2 = (s2 - s4); /* 0x23f14: vsub.f32 s2, s2, s4 */
    s0 = (s0 - s3); /* 0x23f18: vsub.f32 s0, s0, s3 */
    s21 = (s2 * s1); /* 0x23f1c: vmul.f32 s21, s2, s1 */
    s20 = (s0 * s1); /* 0x23f20: vmul.f32 s20, s0, s1 */
    ; /* 0x23f24: itt le */
    ; /* 0x23f26: vpople {d8, d9, d10, d11, d12, d13} */
    if (z || n != v) { return; } /* 0x23f2a: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s22 = 0x1.921fb60000000p+2f; /* 0x23f2e: vldr s22, [pc, #888] */
    s23 = 0x1.45f3060000000p-1f; /* 0x23f32: vldr s23, [pc, #888] */
    s16 = 0x1.b900000000000p+9f; /* 0x23f36: vldr s16, [pc, #888] */
    r8 = (uintptr_t)((uint8_t *)state + 36); /* 0x23f3a: ldr.w r8, [pc, #0x378] */
    s25 = 1.000000e+01f; /* 0x23f3e: vmov.f32 s25, #1.000000e+01 */
    s24 = -0x1.b900000000000p+9f; /* 0x23f42: vldr s24, [pc, #884] */
    r11 = r8 + (0x8); /* 0x23f46: add.w r11, r8, #0x8 */
    ; /* 0x23f4a: nop  */
L23f4c: r0 = *(uint8_t *)(r10 + (0)); /* 0x23f4c: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23f50: cmp r0, #0x0 */
    if (z) { goto L2420c; } /* 0x23f52: beq.w 0x2420c */
    s0 = *(float *)(r4 + (24)); /* 0x23f56: vldr s0, [r4, #24] */
    r7 = r9 + (((uint32_t)r5 << 2)); /* 0x23f5a: add.w r7, r9, r5, lsl #2 */
    s0 = (s0 + s21); /* 0x23f5e: vadd.f32 s0, s0, s21 */
    s17 = *(float *)(r7 + (0)); /* 0x23f62: vldr s17, [r7] */
    *(float *)(r4 + (24)) = s0; /* 0x23f66: vstr s0, [r4, #24] */
    s0 = *(float *)(r4 + (8)); /* 0x23f6a: vldr s0, [r4, #8] */
    s0 = (s0 + s20); /* 0x23f6e: vadd.f32 s0, s0, s20 */
    *(float *)(r4 + (8)) = s0; /* 0x23f72: vstr s0, [r4, #8] */
    s26 = (s19 / s0); /* 0x23f76: vdiv.f32 s26, s19, s0 */
    s1 = *(float *)(r4 + (0)); /* 0x23f7a: vldr s1, [r4] */
    s0 = (s0 * s22); /* 0x23f7e: vmul.f32 s0, s0, s22 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x23f82: vcvt.f32.s32 s1, s1 */
    s0 = (s0 * s1); /* 0x23f86: vmul.f32 s0, s0, s1 */
    s0 = stock_lfo(s0, false); /* 0x23f8a: bl 0x23ac8 */
    s0 = stock_lfo_asin(s0); /* 0x23f8e: bl 0x2399c */
    r0 = *(AliasWord *)(r4 + (0)); /* 0x23f92: ldr r0, [r4] */
    s0 = (s0 * s23); /* 0x23f94: vmul.f32 s0, s0, s23 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x23f98: adds r0, r0, #0x1 */
    *(AliasWord *)(r4 + (0)) = r0; /* 0x23f9a: str r0, [r4] */
    s1 = from_bits(r0); /* 0x23f9c: vmov s1, r0 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x23fa0: vcvt.f32.s32 s1, s1 */
    fn = (s1 < s26); fz = (s1 == s26); fv = (s1 != s1 || s26 != s26); fc = !fn; /* 0x23fa4: vcmpe.f32 s1, s26 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fa8: vmrs APSR_nzcv, fpscr */
    s1 = -(s0); /* 0x23fac: vneg.f32 s1, s0 */
    ; /* 0x23fb0: itt ge */
    if (n == v) { r0 = 0x0; } /* 0x23fb2: movge r0, #0x0 */
    if (n == v) { *(AliasWord *)(r4 + (0)) = r0; } /* 0x23fb4: strge r0, [r4] */
    s2 = 1.000000e+00f; /* 0x23fb6: vmov.f32 s2, #1.000000e+00 */
    s0 = (s0 + s19); /* 0x23fba: vadd.f32 s0, s0, s19 */
    s3 = (s1 + s2); /* 0x23fbe: vadd.f32 s3, s1, s2 */
    s1 = *(float *)(r4 + (24)); /* 0x23fc2: vldr s1, [r4, #24] */
    s2 = (s0 * s18); /* 0x23fc6: vmul.f32 s2, s0, s18 */
    s0 = (s3 * s18); /* 0x23fca: vmul.f32 s0, s3, s18 */
    s2 = (s2 * s1); /* 0x23fce: vmul.f32 s2, s2, s1 */
    s0 = (s0 * s1); /* 0x23fd2: vmul.f32 s0, s0, s1 */
    s4 = (s2 * s18); /* 0x23fd6: vmul.f32 s4, s2, s18 */
    s3 = (s0 * s18); /* 0x23fda: vmul.f32 s3, s0, s18 */
    s0 = (s4 * s4); /* 0x23fde: vmul.f32 s0, s4, s4 */
    s1 = (s3 * s3); /* 0x23fe2: vmul.f32 s1, s3, s3 */
    s0 = (s0 * s4); /* 0x23fe6: vmul.f32 s0, s0, s4 */
    s2 = (s1 * s3); /* 0x23fea: vmul.f32 s2, s1, s3 */
    s1 = (s0 * s4); /* 0x23fee: vmul.f32 s1, s0, s4 */
    s0 = (s2 * s3); /* 0x23ff2: vmul.f32 s0, s2, s3 */
    s1 = (s1 * s4); /* 0x23ff6: vmul.f32 s1, s1, s4 */
    s0 = (s0 * s3); /* 0x23ffa: vmul.f32 s0, s0, s3 */
    s2 = (s1 * s18); /* 0x23ffe: vmul.f32 s2, s1, s18 */
    s1 = (s0 * s18); /* 0x24002: vmul.f32 s1, s0, s18 */
    s0 = s25; /* 0x24006: vmov.f32 s0, s25 */
    s2 = s2 + (s4 * s18); /* 0x2400a: vmla.f32 s2, s4, s18 */
    s1 = s1 + (s3 * s18); /* 0x2400e: vmla.f32 s1, s3, s18 */
    s3 = -0x1.b900000000000p+9f; /* 0x24012: vldr s3, [pc, #676] */
    s5 = s0; /* 0x24016: vmov.f32 s5, s0 */
    s7 = s0; /* 0x2401a: vmov.f32 s7, s0 */
    s8 = s0; /* 0x2401e: vmov.f32 s8, s0 */
    s4 = (s2 * s18); /* 0x24022: vmul.f32 s4, s2, s18 */
    s6 = (s1 * s18); /* 0x24026: vmul.f32 s6, s1, s18 */
    s2 = s0; /* 0x2402a: vmov.f32 s2, s0 */
    s1 = s0; /* 0x2402e: vmov.f32 s1, s0 */
    s2 = -s2 + (s4 * s16); /* 0x24032: vnmls.f32 s2, s4, s16 */
    s5 = -s5 + (s4 * s24); /* 0x24036: vnmls.f32 s5, s4, s24 */
    s1 = s1 + (s4 * s16); /* 0x2403a: vmla.f32 s1, s4, s16 */
    s7 = s7 - (s4 * s16); /* 0x2403e: vmls.f32 s7, s4, s16 */
    s4 = s0; /* 0x24042: vmov.f32 s4, s0 */
    s8 = -s8 + (s6 * s3); /* 0x24046: vnmls.f32 s8, s6, s3 */
    s4 = -s4 + (s6 * s16); /* 0x2404a: vnmls.f32 s4, s6, s16 */
    s3 = s0; /* 0x2404e: vmov.f32 s3, s0 */
    *(float *)(r8 + (0)) = s2; /* 0x24052: vstr s2, [r8] */
    r0 = (uintptr_t)((uint8_t *)state + 116); /* 0x24056: ldr r0, [pc, #0x264] */
    *(float *)(r8 + (4)) = s5; /* 0x24058: vstr s5, [r8, #4] */
    s3 = s3 + (s6 * s16); /* 0x2405c: vmla.f32 s3, s6, s16 */
    *(float *)(r11 + (0)) = s1; /* 0x24060: vstr s1, [r11] */
    s0 = s0 - (s6 * s16); /* 0x24064: vmls.f32 s0, s6, s16 */
    *(float *)(r11 + (4)) = s7; /* 0x24068: vstr s7, [r11, #4] */
    *(float *)(r0 + (0)) = s4; /* 0x2406c: vstr s4, [r0] */
    *(float *)(r0 + (4)) = s8; /* 0x24070: vstr s8, [r0, #4] */
    r1 = r0 + (0x8); /* 0x24074: add.w r1, r0, #0x8 */
    flags_sub(r0, 0x40, &n, &z, &c, &v); r0 = r0 - (0x40); /* 0x24078: subs r0, #0x40 */
    *(float *)(r1 + (0)) = s3; /* 0x2407a: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x2407e: vstr s0, [r1, #4] */
    *(float *)(r0 + (0)) = s17; /* 0x24082: vstr s17, [r0] */
    s9 = (s17 * s2); /* 0x24086: vmul.f32 s9, s17, s2 */
    s10 = *(float *)(r0 + (4)); /* 0x2408a: vldr s10, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x2408e: adds r0, #0x8 */
    s9 = s9 + (s10 * s5); /* 0x24090: vmla.f32 s9, s10, s5 */
    s6 = *(float *)(r0 + (4)); /* 0x24094: vldr s6, [r0, #4] */
    s9 = s9 - (s6 * s7); /* 0x24098: vmls.f32 s9, s6, s7 */
    s6 = (s9 / s1); /* 0x2409c: vdiv.f32 s6, s9, s1 */
    *(float *)(r0 + (0)) = s6; /* 0x240a0: vstr s6, [r0] */
    flags_sub(r0, 0x8, &n, &z, &c, &v); r0 = r0 - (0x8); /* 0x240a4: subs r0, #0x8 */
    s10 = (s6 * s2); /* 0x240a6: vmul.f32 s10, s6, s2 */
    *(float *)(r0 + (4)) = s17; /* 0x240aa: vstr s17, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x240ae: adds r0, #0x8 */
    *(float *)(r0 + (4)) = s6; /* 0x240b0: vstr s6, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x240b4: adds r0, #0x8 */
    *(float *)(r0 + (0)) = s6; /* 0x240b6: vstr s6, [r0] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x240ba: adds r0, #0x8 */
    r1 = r0 - (0x8); /* 0x240bc: sub.w r1, r0, #0x8 */
    s9 = *(float *)(r0 + (4)); /* 0x240c0: vldr s9, [r0, #4] */
    s11 = *(float *)(r1 + (4)); /* 0x240c4: vldr s11, [r1, #4] */
    s10 = s10 + (s11 * s5); /* 0x240c8: vmla.f32 s10, s11, s5 */
    s10 = s10 - (s9 * s7); /* 0x240cc: vmls.f32 s10, s9, s7 */
    s9 = (s10 / s1); /* 0x240d0: vdiv.f32 s9, s10, s1 */
    *(float *)(r0 + (0)) = s9; /* 0x240d4: vstr s9, [r0] */
    *(float *)(r1 + (4)) = s6; /* 0x240d8: vstr s6, [r1, #4] */
    *(float *)(r0 + (4)) = s9; /* 0x240dc: vstr s9, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x240e0: adds r0, #0x8 */
    s10 = (s9 * s2); /* 0x240e2: vmul.f32 s10, s9, s2 */
    *(float *)(r0 + (0)) = s9; /* 0x240e6: vstr s9, [r0] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x240ea: adds r0, #0x8 */
    r1 = r0 - (0x8); /* 0x240ec: sub.w r1, r0, #0x8 */
    s6 = *(float *)(r0 + (4)); /* 0x240f0: vldr s6, [r0, #4] */
    s11 = *(float *)(r1 + (4)); /* 0x240f4: vldr s11, [r1, #4] */
    s10 = s10 + (s11 * s5); /* 0x240f8: vmla.f32 s10, s11, s5 */
    s10 = s10 - (s6 * s7); /* 0x240fc: vmls.f32 s10, s6, s7 */
    s6 = (s10 / s1); /* 0x24100: vdiv.f32 s6, s10, s1 */
    *(float *)(r0 + (0)) = s6; /* 0x24104: vstr s6, [r0] */
    *(float *)(r1 + (4)) = s9; /* 0x24108: vstr s9, [r1, #4] */
    *(float *)(r0 + (4)) = s6; /* 0x2410c: vstr s6, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x24110: adds r0, #0x8 */
    s2 = (s6 * s2); /* 0x24112: vmul.f32 s2, s6, s2 */
    *(float *)(r0 + (0)) = s6; /* 0x24116: vstr s6, [r0] */
    s9 = *(float *)(r0 + (4)); /* 0x2411a: vldr s9, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x2411e: adds r0, #0x8 */
    r1 = r0 - (0x8); /* 0x24120: sub.w r1, r0, #0x8 */
    s2 = s2 + (s9 * s5); /* 0x24124: vmla.f32 s2, s9, s5 */
    s5 = *(float *)(r0 + (4)); /* 0x24128: vldr s5, [r0, #4] */
    s2 = s2 - (s5 * s7); /* 0x2412c: vmls.f32 s2, s5, s7 */
    s5 = (s2 / s1); /* 0x24130: vdiv.f32 s5, s2, s1 */
    s1 = (s17 * s4); /* 0x24134: vmul.f32 s1, s17, s4 */
    *(float *)(r0 + (0)) = s5; /* 0x24138: vstr s5, [r0] */
    *(float *)(r1 + (4)) = s6; /* 0x2413c: vstr s6, [r1, #4] */
    *(float *)(r0 + (4)) = s5; /* 0x24140: vstr s5, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x24144: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s17; /* 0x24146: vstr s17, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x2414a: vldr s2, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x2414e: adds r0, #0x8 */
    r1 = r0 - (0x8); /* 0x24150: sub.w r1, r0, #0x8 */
    s1 = s1 + (s2 * s8); /* 0x24154: vmla.f32 s1, s2, s8 */
    s2 = *(float *)(r0 + (4)); /* 0x24158: vldr s2, [r0, #4] */
    s1 = s1 - (s2 * s0); /* 0x2415c: vmls.f32 s1, s2, s0 */
    s2 = (s1 / s3); /* 0x24160: vdiv.f32 s2, s1, s3 */
    *(float *)(r0 + (0)) = s2; /* 0x24164: vstr s2, [r0] */
    *(float *)(r1 + (4)) = s17; /* 0x24168: vstr s17, [r1, #4] */
    *(float *)(r0 + (4)) = s2; /* 0x2416c: vstr s2, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x24170: adds r0, #0x8 */
    s6 = (s2 * s4); /* 0x24172: vmul.f32 s6, s2, s4 */
    *(float *)(r0 + (0)) = s2; /* 0x24176: vstr s2, [r0] */
    s1 = *(float *)(r0 + (4)); /* 0x2417a: vldr s1, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x2417e: adds r0, #0x8 */
    r1 = r0 - (0x8); /* 0x24180: sub.w r1, r0, #0x8 */
    s6 = s6 + (s1 * s8); /* 0x24184: vmla.f32 s6, s1, s8 */
    s1 = *(float *)(r0 + (4)); /* 0x24188: vldr s1, [r0, #4] */
    s6 = s6 - (s1 * s0); /* 0x2418c: vmls.f32 s6, s1, s0 */
    s1 = (s6 / s3); /* 0x24190: vdiv.f32 s1, s6, s3 */
    *(float *)(r0 + (0)) = s1; /* 0x24194: vstr s1, [r0] */
    *(float *)(r1 + (4)) = s2; /* 0x24198: vstr s2, [r1, #4] */
    *(float *)(r0 + (4)) = s1; /* 0x2419c: vstr s1, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x241a0: adds r0, #0x8 */
    s6 = (s1 * s4); /* 0x241a2: vmul.f32 s6, s1, s4 */
    *(float *)(r0 + (0)) = s1; /* 0x241a6: vstr s1, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x241aa: vldr s2, [r0, #4] */
    r1 = r0 + (0x8); /* 0x241ae: add.w r1, r0, #0x8 */
    s6 = s6 + (s2 * s8); /* 0x241b2: vmla.f32 s6, s2, s8 */
    s2 = *(float *)(r1 + (4)); /* 0x241b6: vldr s2, [r1, #4] */
    s6 = s6 - (s2 * s0); /* 0x241ba: vmls.f32 s6, s2, s0 */
    s2 = (s6 / s3); /* 0x241be: vdiv.f32 s2, s6, s3 */
    *(float *)(r1 + (0)) = s2; /* 0x241c2: vstr s2, [r1] */
    *(float *)(r0 + (4)) = s1; /* 0x241c6: vstr s1, [r0, #4] */
    flags_add(r0, 0x10, &n, &z, &c, &v); r0 = r0 + (0x10); /* 0x241ca: adds r0, #0x10 */
    *(float *)(r1 + (4)) = s2; /* 0x241cc: vstr s2, [r1, #4] */
    *(float *)(r0 + (0)) = s2; /* 0x241d0: vstr s2, [r0] */
    s1 = (s2 * s4); /* 0x241d4: vmul.f32 s1, s2, s4 */
    s4 = *(float *)(r0 + (4)); /* 0x241d8: vldr s4, [r0, #4] */
    r1 = r0 + (0x8); /* 0x241dc: add.w r1, r0, #0x8 */
    s1 = s1 + (s4 * s8); /* 0x241e0: vmla.f32 s1, s4, s8 */
    s4 = *(float *)(r1 + (4)); /* 0x241e4: vldr s4, [r1, #4] */
    s1 = s1 - (s4 * s0); /* 0x241e8: vmls.f32 s1, s4, s0 */
    s0 = (s1 / s3); /* 0x241ec: vdiv.f32 s0, s1, s3 */
    s1 = (s5 + s17); /* 0x241f0: vadd.f32 s1, s5, s17 */
    *(float *)(r1 + (0)) = s0; /* 0x241f4: vstr s0, [r1] */
    *(float *)(r0 + (4)) = s2; /* 0x241f8: vstr s2, [r0, #4] */
    *(float *)(r1 + (4)) = s0; /* 0x241fc: vstr s0, [r1, #4] */
    s0 = (s0 + s17); /* 0x24200: vadd.f32 s0, s0, s17 */
    *(float *)(r7 + (0)) = s1; /* 0x24204: vstr s1, [r7] */
    *(float *)(r7 + (4)) = s0; /* 0x24208: vstr s0, [r7, #4] */
L2420c: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x2420c: adds r5, r5, #0x2 */
    flags_sub(r5, r6, &n, &z, &c, &v); /* 0x2420e: cmp r5, r6 */
    if (n != v) { goto L23f4c; } /* 0x24210: blt.w 0x23f4c */
    ; /* 0x24214: vpop {d8, d9, d10, d11, d12, d13} */
    return; /* 0x24218: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
L2421c: flags_sub(r2, 0x0, &n, &z, &c, &v); /* 0x2421c: cmp r2, #0x0 */
    ; /* 0x2421e: it eq */
    if (z) { s16 = 4.000000e+00f; } /* 0x24220: vmoveq.f32 s16, #4.000000e+00 */
    if (z) { goto L24288; } /* 0x24224: beq 0x24288 */
    flags_sub(r2, 0x1, &n, &z, &c, &v); /* 0x24226: cmp r2, #0x1 */
    ; /* 0x24228: it eq */
    if (z) { s16 = 2.000000e+00f; } /* 0x2422a: vmoveq.f32 s16, #2.000000e+00 */
    if (z) { goto L24288; } /* 0x2422e: beq 0x24288 */
    flags_sub(r2, 0x2, &n, &z, &c, &v); /* 0x24230: cmp r2, #0x2 */
    ; /* 0x24232: it eq */
    if (z) { s16 = 3.000000e+00f; } /* 0x24234: vmoveq.f32 s16, #3.000000e+00 */
    if (z) { goto L24288; } /* 0x24238: beq 0x24288 */
    flags_sub(r2, 0x3, &n, &z, &c, &v); /* 0x2423a: cmp r2, #0x3 */
    ; /* 0x2423c: it eq */
    if (z) { s16 = 0x1.5555540000000p+0f; } /* 0x2423e: vldreq s16, [pc, #128] */
    if (z) { goto L24288; } /* 0x24242: beq 0x24288 */
    flags_sub(r2, 0x4, &n, &z, &c, &v); /* 0x24244: cmp r2, #0x4 */
    if (z) { goto L24284; } /* 0x24246: beq 0x24284 */
    flags_sub(r2, 0x5, &n, &z, &c, &v); /* 0x24248: cmp r2, #0x5 */
    ; /* 0x2424a: it eq */
    if (z) { s16 = 1.500000e+00f; } /* 0x2424c: vmoveq.f32 s16, #1.500000e+00 */
    if (z) { goto L24288; } /* 0x24250: beq 0x24288 */
    flags_sub(r2, 0x6, &n, &z, &c, &v); /* 0x24252: cmp r2, #0x6 */
    ; /* 0x24254: it eq */
    if (z) { s16 = 0x1.5555560000000p-1f; } /* 0x24256: vldreq s16, [pc, #108] */
    if (z) { goto L24288; } /* 0x2425a: beq 0x24288 */
    flags_sub(r2, 0x7, &n, &z, &c, &v); /* 0x2425c: cmp r2, #0x7 */
    ; /* 0x2425e: it eq */
    if (z) { s16 = s18; } /* 0x24260: vmoveq.f32 s16, s18 */
    if (z) { goto L24288; } /* 0x24264: beq 0x24288 */
    flags_sub(r2, 0x8, &n, &z, &c, &v); /* 0x24266: cmp r2, #0x8 */
    ; /* 0x24268: it eq */
    if (z) { s16 = 7.500000e-01f; } /* 0x2426a: vmoveq.f32 s16, #7.500000e-01 */
    if (z) { goto L24288; } /* 0x2426e: beq 0x24288 */
    flags_sub(r2, 0x9, &n, &z, &c, &v); /* 0x24270: cmp r2, #0x9 */
    ; /* 0x24272: it eq */
    if (z) { s16 = 0x1.5555540000000p-2f; } /* 0x24274: vldreq s16, [pc, #80] */
    if (z) { goto L24288; } /* 0x24278: beq 0x24288 */
    flags_sub(r2, 0xa, &n, &z, &c, &v); /* 0x2427a: cmp r2, #0xa */
    ; /* 0x2427c: it eq */
    if (z) { s16 = 2.500000e-01f; } /* 0x2427e: vmoveq.f32 s16, #2.500000e-01 */
    if (z) { goto L24288; } /* 0x24282: beq 0x24288 */
L24284: s16 = s19; /* 0x24284: vmov.f32 s16, s19 */
L24288: s0 = from_bits(r0); /* 0x24288: vmov s0, r0 */
    goto L242cc; /* 0x2428c: b 0x242cc */
L242cc: s0 = (float)to_bits(s0); /* 0x242cc: vcvt.f32.u32 s0, s0 */
    s1 = 0x1.60cccc0000000p+5f; /* 0x242d0: vldr s1, [pc, #16] */
    s0 = (s0 * s1); /* 0x242d4: vmul.f32 s0, s0, s1 */
    s1 = (s0 * s16); /* 0x242d8: vmul.f32 s1, s0, s16 */
    s0 = (s19 / s1); /* 0x242dc: vdiv.f32 s0, s19, s1 */
    goto L23f02; /* 0x242e0: b 0x23f02 */
}

AMPERO_EFFECT(init, process);
