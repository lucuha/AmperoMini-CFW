/* C transcription of Helicopter. Stock FX1 SHA-256: 746be158a1d40b98b59459d6b064b4e1fb9c72350dc21d6003ee2307f7cce651 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[32];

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
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23dd6: ldr r2, [pc, #0x40] */
    s0 = from_bits(r1); /* 0x23dd8: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23ddc: ldr r1, [pc, #0x3c] */
    s1 = *(float *)(r2 + (0)); /* 0x23dde: vldr s1, [r2] */
    s0 = (float)to_bits(s0); /* 0x23de2: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23de6: vmul.f32 s0, s0, s1 */
    s1 = 0x0.0p+0f; /* 0x23dea: vldr s1, [pc, #52] */
    *(float *)(r1 + (16)) = s0; /* 0x23dee: vstr s0, [r1, #16] */
    r2 = *(uint16_t *)(r0 + (0x2)); /* 0x23df2: ldrh r2, [r0, #0x2] */
    s0 = from_bits(r2); /* 0x23df4: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x23df8: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (24)) = s0; /* 0x23dfc: vstr s0, [r1, #24] */
    r0 = *(uint16_t *)(r0 + (0x4)); /* 0x23e00: ldrh r0, [r0, #0x4] */
    s0 = from_bits(r0); /* 0x23e02: vmov s0, r0 */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x23e06: movs r0, #0x0 */
    s0 = (float)to_bits(s0); /* 0x23e08: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (32)) = s0; /* 0x23e0c: vstr s0, [r1, #32] */
    *(AliasWord *)(r1 + (0)) = r0; /* 0x23e10: str r0, [r1] */
    *(float *)(r1 + (8)) = s1; /* 0x23e12: vstr s1, [r1, #8] */
    return; /* 0x23e16: bx lr */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s3 = 0, s4 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23e24: push.w {r4, r5, r6, r7, r8, lr} */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x23e28: ldr r4, [pc, #0x208] */
    ; /* 0x23e2a: vpush {d8, d9, d10, d11, d12} */
    s19 = 2.000000e+00f; /* 0x23e2e: vmov.f32 s19, #2.000000e+00 */
    s17 = 1.000000e+00f; /* 0x23e32: vmov.f32 s17, #1.000000e+00 */
    s18 = 5.000000e-01f; /* 0x23e36: vmov.f32 s18, #5.000000e-01 */
    r3 = *(uint16_t *)(r2 + (0)); /* 0x23e3a: ldrh r3, [r2] */
    r7 = (uintptr_t)on; r5 = (uintptr_t)tap;
    s0 = from_bits(r3); /* 0x23e40: vmov s0, r3 */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23e44: ldr r3, [pc, #0x1f0] */
    s0 = (float)to_bits(s0); /* 0x23e46: vcvt.f32.u32 s0, s0 */
    s1 = *(float *)(r3 + (0)); /* 0x23e4a: vldr s1, [r3] */
    s1 = (s0 * s1); /* 0x23e4e: vmul.f32 s1, s0, s1 */
    *(float *)(r4 + (12)) = s1; /* 0x23e52: vstr s1, [r4, #12] */
    r3 = *(uint16_t *)(r2 + (0x2)); /* 0x23e56: ldrh r3, [r2, #0x2] */
    s0 = from_bits(r3); /* 0x23e58: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x23e5c: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (20)) = s0; /* 0x23e60: vstr s0, [r4, #20] */
    r2 = *(uint16_t *)(r2 + (0x4)); /* 0x23e64: ldrh r2, [r2, #0x4] */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x23e66: vcvt.s32.f32 s0, s0 */
    s2 = from_bits(r2); /* 0x23e6a: vmov s2, r2 */
    r2 = to_bits(s0); /* 0x23e6e: vmov r2, s0 */
    s2 = (float)to_bits(s2); /* 0x23e72: vcvt.f32.u32 s2, s2 */
    *(float *)(r4 + (28)) = s2; /* 0x23e76: vstr s2, [r4, #28] */
    s2 = from_bits((uint32_t)truncate_signed(s2)); /* 0x23e7a: vcvt.s32.f32 s2, s2 */
    r3 = *(uint16_t *)(r5 + (0)); /* 0x23e7e: ldrh r3, [r5] */
    r12 = to_bits(s2); /* 0x23e80: vmov r12, s2 */
    flags_sub(r12, 0x1, &n, &z, &c, &v); /* 0x23e84: cmp.w r12, #0x1 */
    if (z) { goto L23f88; } /* 0x23e88: beq 0x23f88 */
    r3 = (uintptr_t)((const uint8_t *)rate_curve + 0); /* 0x23e8a: ldr r3, [pc, #0x1b0] */
    r2 = r3 + (((uint32_t)r2 << 2)); /* 0x23e8c: add.w r2, r3, r2, lsl #2 */
    s3 = 0x1.d6cb720000000p-13f; /* 0x23e90: vldr s3, [pc, #428] */
    s0 = 0x1.305a240000000p-19f; /* 0x23e94: vldr s0, [pc, #428] */
    s2 = *(float *)(r2 + (0)); /* 0x23e98: vldr s2, [r2] */
    s0 = s0 + (s2 * s3); /* 0x23e9c: vmla.f32 s0, s2, s3 */
L23ea0: flags_add(r1, 0x1, &n, &z, &c, &v); r1 = r1 + (0x1); /* 0x23ea0: adds r1, r1, #0x1 */
    c = ((uint32_t)r1 >> 0) & 1; r6 = (uint32_t)r1 >> 1; z = (r6 == 0); n = ((int32_t)r6 < 0); /* 0x23ea2: lsrs r6, r1, #0x1 */
    *(float *)(r4 + (4)) = s0; /* 0x23ea4: vstr s0, [r4, #4] */
    s2 = 0x1.db8cda0000000p-13f; /* 0x23ea8: vldr s2, [pc, #412] */
    s4 = *(float *)(r4 + (16)); /* 0x23eac: vldr s4, [r4, #16] */
    s3 = *(float *)(r4 + (8)); /* 0x23eb0: vldr s3, [r4, #8] */
    flags_sub(r6, 0x0, &n, &z, &c, &v); /* 0x23eb4: cmp r6, #0x0 */
    s1 = (s1 - s4); /* 0x23eb6: vsub.f32 s1, s1, s4 */
    s0 = (s0 - s3); /* 0x23eba: vsub.f32 s0, s0, s3 */
    s21 = (s1 * s2); /* 0x23ebe: vmul.f32 s21, s1, s2 */
    s20 = (s0 * s2); /* 0x23ec2: vmul.f32 s20, s0, s2 */
    ; /* 0x23ec6: itt le */
    ; /* 0x23ec8: vpople {d8, d9, d10, d11, d12} */
    if (z || n != v) { return; } /* 0x23ecc: pople.w {r4, r5, r6, r7, r8, pc} */
    r5 = r0; /* 0x23ed0: mov r5, r0 */
    s23 = 0x1.921fb60000000p+2f; /* 0x23ed2: vldr s23, [pc, #376] */
    s24 = 0x1.45f3060000000p-1f; /* 0x23ed6: vldr s24, [pc, #376] */
    s22 = -5.000000e-01f; /* 0x23eda: vmov.f32 s22, #-5.000000e-01 */
    r8 = 0x0; /* 0x23ede: mov.w r8, #0x0 */
L23ee2: r0 = *(uint8_t *)(r7 + (0)); /* 0x23ee2: ldrb r0, [r7] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23ee4: cmp r0, #0x0 */
    if (z) { goto L23f9e; } /* 0x23ee6: beq 0x23f9e */
    s0 = *(float *)(r4 + (16)); /* 0x23ee8: vldr s0, [r4, #16] */
    s16 = *(float *)(r5 + (0)); /* 0x23eec: vldr s16, [r5] */
    s0 = (s0 + s21); /* 0x23ef0: vadd.f32 s0, s0, s21 */
    *(float *)(r4 + (16)) = s0; /* 0x23ef4: vstr s0, [r4, #16] */
    s0 = *(float *)(r4 + (8)); /* 0x23ef8: vldr s0, [r4, #8] */
    s0 = (s0 + s20); /* 0x23efc: vadd.f32 s0, s0, s20 */
    *(float *)(r4 + (8)) = s0; /* 0x23f00: vstr s0, [r4, #8] */
    s25 = (s17 / s0); /* 0x23f04: vdiv.f32 s25, s17, s0 */
    s1 = *(float *)(r4 + (0)); /* 0x23f08: vldr s1, [r4] */
    s0 = (s0 * s23); /* 0x23f0c: vmul.f32 s0, s0, s23 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x23f10: vcvt.f32.s32 s1, s1 */
    s0 = (s0 * s1); /* 0x23f14: vmul.f32 s0, s0, s1 */
    s0 = stock_lfo(s0, false); /* 0x23f18: bl 0x23ac8 */
    s0 = stock_lfo_asin(s0); /* 0x23f1c: bl 0x2399c */
    s0 = (s0 * s24); /* 0x23f20: vmul.f32 s0, s0, s24 */
    r0 = to_bits(s0); /* 0x23f24: vmov r0, s0 */
    flags_sub(r0, 0x3f000000, &n, &z, &c, &v); /* 0x23f28: cmp.w r0, #0x3f000000 */
    ; /* 0x23f2c: it gt */
    if (!z && n == v) { s0 = s18; } /* 0x23f2e: vmovgt.f32 s0, s18 */
    if (!z && n == v) { goto L23f42; } /* 0x23f32: bgt 0x23f42 */
    r0 = to_bits(s0); /* 0x23f34: vmov r0, s0 */
    flags_sub(r0, 0xbf000000, &n, &z, &c, &v); /* 0x23f38: cmp.w r0, #0xbf000000 */
    ; /* 0x23f3c: it hi */
    if (c && !z) { s0 = s22; } /* 0x23f3e: vmovhi.f32 s0, s22 */
L23f42: s0 = (s0 * s19); /* 0x23f42: vmul.f32 s0, s0, s19 */
    r0 = *(AliasWord *)(r4 + (0)); /* 0x23f46: ldr r0, [r4] */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x23f48: adds r0, r0, #0x1 */
    *(AliasWord *)(r4 + (0)) = r0; /* 0x23f4a: str r0, [r4] */
    s1 = from_bits(r0); /* 0x23f4c: vmov s1, r0 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x23f50: vcvt.f32.s32 s1, s1 */
    fn = (s1 < s25); fz = (s1 == s25); fv = (s1 != s1 || s25 != s25); fc = !fn; /* 0x23f54: vcmpe.f32 s1, s25 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f58: vmrs APSR_nzcv, fpscr */
    ; /* 0x23f5c: it ge */
    if (n == v) { *(AliasWord *)(r4 + (0)) = r8; } /* 0x23f5e: strge.w r8, [r4] */
    s1 = *(float *)(r4 + (16)); /* 0x23f62: vldr s1, [r4, #16] */
    s2 = (s0 + s17); /* 0x23f66: vadd.f32 s2, s0, s17 */
    s0 = (s17 - s0); /* 0x23f6a: vsub.f32 s0, s17, s0 */
    s2 = (s2 * s18); /* 0x23f6e: vmul.f32 s2, s2, s18 */
    s3 = (s0 * s18); /* 0x23f72: vmul.f32 s3, s0, s18 */
    s0 = (s17 - s1); /* 0x23f76: vsub.f32 s0, s17, s1 */
    s4 = (s2 * s16); /* 0x23f7a: vmul.f32 s4, s2, s16 */
    s3 = (s3 * s16); /* 0x23f7e: vmul.f32 s3, s3, s16 */
    s2 = (s0 * s16); /* 0x23f82: vmul.f32 s2, s0, s16 */
    goto L23f8a; /* 0x23f86: b 0x23f8a */
L23f88: goto L23fac; /* 0x23f88: b 0x23fac */
L23f8a: s0 = s2; /* 0x23f8a: vmov.f32 s0, s2 */
    s2 = s2 + (s3 * s1); /* 0x23f8e: vmla.f32 s2, s3, s1 */
    s0 = s0 + (s4 * s1); /* 0x23f92: vmla.f32 s0, s4, s1 */
    *(float *)(r5 + (0)) = s0; /* 0x23f96: vstr s0, [r5] */
    *(float *)(r5 + (4)) = s2; /* 0x23f9a: vstr s2, [r5, #4] */
L23f9e: flags_add(r5, 0x8, &n, &z, &c, &v); r5 = r5 + (0x8); /* 0x23f9e: adds r5, #0x8 */
    flags_sub(r6, 0x1, &n, &z, &c, &v); r6 = r6 - (0x1); /* 0x23fa0: subs r6, r6, #0x1 */
    if (!z) { goto L23ee2; } /* 0x23fa2: bne 0x23ee2 */
    ; /* 0x23fa4: vpop {d8, d9, d10, d11, d12} */
    return; /* 0x23fa8: pop.w {r4, r5, r6, r7, r8, pc} */
L23fac: flags_sub(r2, 0x0, &n, &z, &c, &v); /* 0x23fac: cmp r2, #0x0 */
    ; /* 0x23fae: it eq */
    if (z) { s0 = 4.000000e+00f; } /* 0x23fb0: vmoveq.f32 s0, #4.000000e+00 */
    if (z) { goto L24018; } /* 0x23fb4: beq 0x24018 */
    flags_sub(r2, 0x1, &n, &z, &c, &v); /* 0x23fb6: cmp r2, #0x1 */
    ; /* 0x23fb8: it eq */
    if (z) { s0 = s19; } /* 0x23fba: vmoveq.f32 s0, s19 */
    if (z) { goto L24018; } /* 0x23fbe: beq 0x24018 */
    flags_sub(r2, 0x2, &n, &z, &c, &v); /* 0x23fc0: cmp r2, #0x2 */
    ; /* 0x23fc2: it eq */
    if (z) { s0 = 3.000000e+00f; } /* 0x23fc4: vmoveq.f32 s0, #3.000000e+00 */
    if (z) { goto L24018; } /* 0x23fc8: beq 0x24018 */
    flags_sub(r2, 0x3, &n, &z, &c, &v); /* 0x23fca: cmp r2, #0x3 */
    ; /* 0x23fcc: it eq */
    if (z) { s0 = 0x1.5555540000000p+0f; } /* 0x23fce: vldreq s0, [pc, #132] */
    if (z) { goto L24018; } /* 0x23fd2: beq 0x24018 */
    flags_sub(r2, 0x4, &n, &z, &c, &v); /* 0x23fd4: cmp r2, #0x4 */
    if (z) { goto L24014; } /* 0x23fd6: beq 0x24014 */
    flags_sub(r2, 0x5, &n, &z, &c, &v); /* 0x23fd8: cmp r2, #0x5 */
    ; /* 0x23fda: it eq */
    if (z) { s0 = 1.500000e+00f; } /* 0x23fdc: vmoveq.f32 s0, #1.500000e+00 */
    if (z) { goto L24018; } /* 0x23fe0: beq 0x24018 */
    flags_sub(r2, 0x6, &n, &z, &c, &v); /* 0x23fe2: cmp r2, #0x6 */
    ; /* 0x23fe4: it eq */
    if (z) { s0 = 0x1.5555560000000p-1f; } /* 0x23fe6: vldreq s0, [pc, #112] */
    if (z) { goto L24018; } /* 0x23fea: beq 0x24018 */
    flags_sub(r2, 0x7, &n, &z, &c, &v); /* 0x23fec: cmp r2, #0x7 */
    ; /* 0x23fee: it eq */
    if (z) { s0 = s18; } /* 0x23ff0: vmoveq.f32 s0, s18 */
    if (z) { goto L24018; } /* 0x23ff4: beq 0x24018 */
    flags_sub(r2, 0x8, &n, &z, &c, &v); /* 0x23ff6: cmp r2, #0x8 */
    ; /* 0x23ff8: it eq */
    if (z) { s0 = 7.500000e-01f; } /* 0x23ffa: vmoveq.f32 s0, #7.500000e-01 */
    if (z) { goto L24018; } /* 0x23ffe: beq 0x24018 */
    flags_sub(r2, 0x9, &n, &z, &c, &v); /* 0x24000: cmp r2, #0x9 */
    ; /* 0x24002: it eq */
    if (z) { s0 = 0x1.5555540000000p-2f; } /* 0x24004: vldreq s0, [pc, #84] */
    if (z) { goto L24018; } /* 0x24008: beq 0x24018 */
    flags_sub(r2, 0xa, &n, &z, &c, &v); /* 0x2400a: cmp r2, #0xa */
    ; /* 0x2400c: it eq */
    if (z) { s0 = 2.500000e-01f; } /* 0x2400e: vmoveq.f32 s0, #2.500000e-01 */
    if (z) { goto L24018; } /* 0x24012: beq 0x24018 */
L24014: s0 = s17; /* 0x24014: vmov.f32 s0, s17 */
L24018: s2 = from_bits(r3); /* 0x24018: vmov s2, r3 */
    s3 = 0x1.60cccc0000000p+5f; /* 0x2401c: vldr s3, [pc, #64] */
    s2 = (float)to_bits(s2); /* 0x24020: vcvt.f32.u32 s2, s2 */
    s2 = (s2 * s3); /* 0x24024: vmul.f32 s2, s2, s3 */
    s2 = (s2 * s0); /* 0x24028: vmul.f32 s2, s2, s0 */
    s0 = (s17 / s2); /* 0x2402c: vdiv.f32 s0, s17, s2 */
    goto L23ea0; /* 0x24030: b 0x23ea0 */
}

AMPERO_EFFECT(init, process);
