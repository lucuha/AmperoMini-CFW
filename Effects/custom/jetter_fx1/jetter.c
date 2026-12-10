/* C transcription of Jetter. Stock FX1 SHA-256: 8a21d02732b75aa0c311ecfd8a9e5fa28e4d3277612660db32031df16dc949b3 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[544];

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
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s16 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23cf8: push {r4, lr} */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23cfa: ldr r1, [pc, #0x90] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x23cfc: ldr r4, [pc, #0x90] */
    ; /* 0x23cfe: vpush {d8} */
    r2 = *(uint16_t *)(r0 + (0)); /* 0x23d02: ldrh r2, [r0] */
    s1 = *(float *)(r1 + (0)); /* 0x23d04: vldr s1, [r1] */
    s0 = from_bits(r2); /* 0x23d08: vmov s0, r2 */
    s16 = 0x0.0p+0f; /* 0x23d0c: vldr s16, [pc, #132] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23d10: movs r1, #0x0 */
    s0 = (float)to_bits(s0); /* 0x23d12: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23d16: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (24)) = s0; /* 0x23d1a: vstr s0, [r4, #24] */
    r2 = *(uint16_t *)(r0 + (0x2)); /* 0x23d1e: ldrh r2, [r0, #0x2] */
    s0 = from_bits(r2); /* 0x23d20: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x23d24: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (32)) = s0; /* 0x23d28: vstr s0, [r4, #32] */
    r2 = *(uint16_t *)(r0 + (0x4)); /* 0x23d2c: ldrh r2, [r0, #0x4] */
    s0 = from_bits(r2); /* 0x23d2e: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x23d32: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23d36: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (40)) = s0; /* 0x23d3a: vstr s0, [r4, #40] */
    r2 = *(uint16_t *)(r0 + (0x6)); /* 0x23d3e: ldrh r2, [r0, #0x6] */
    s0 = from_bits(r2); /* 0x23d40: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x23d44: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23d48: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (48)) = s0; /* 0x23d4c: vstr s0, [r4, #48] */
    r3 = *(uint16_t *)(r0 + (0x8)); /* 0x23d50: ldrh r3, [r0, #0x8] */
    r0 = r4 + (0x3c); /* 0x23d52: add.w r0, r4, #0x3c */
    r2 = r0 + (0x8); /* 0x23d56: add.w r2, r0, #0x8 */
    s0 = from_bits(r3); /* 0x23d5a: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x23d5e: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (56)) = s0; /* 0x23d62: vstr s0, [r4, #56] */
    *(AliasWord *)(r4 + (0)) = r1; /* 0x23d66: str r1, [r4] */
    *(float *)(r4 + (8)) = s16; /* 0x23d68: vstr s16, [r4, #8] */
    *(AliasWord *)(r0 + (0)) = r1; /* 0x23d6c: str r1, [r0] */
    *(AliasWord *)(r0 + (0x4)) = r1; /* 0x23d6e: str r1, [r0, #0x4] */
    *(AliasWord *)(r2 + (0)) = r1; /* 0x23d70: str r1, [r2] */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x23d72: ldr r0, [pc, #0x24] */
    *(AliasWord *)(r2 + (0x4)) = r1; /* 0x23d74: str r1, [r2, #0x4] */
    r1 = 0x7d0; /* 0x23d76: mov.w r1, #0x7d0 */
    memset((void*)r0, 0, r1); /* 0x23d7a: bl 0x238b2 */
    *(float *)(r4 + (12)) = s16; /* 0x23d7e: vstr s16, [r4, #12] */
    *(float *)(r4 + (16)) = s16; /* 0x23d82: vstr s16, [r4, #16] */
    ; /* 0x23d86: vpop {d8} */
    return; /* 0x23d8a: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23d9c: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r10 = r1; /* 0x23da0: mov r10, r1 */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23da2: ldr r1, [pc, #0x3a4] */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x23da4: ldr r5, [pc, #0x3a4] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23da6: movs r4, #0x0 */
    ; /* 0x23da8: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    s20 = 5.000000e-01f; /* 0x23dac: vmov.f32 s20, #5.000000e-01 */
    s19 = 1.000000e+00f; /* 0x23db0: vmov.f32 s19, #1.000000e+00 */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x23db4: ldrh r0, [r2] */
    s1 = *(float *)(r1 + (0)); /* 0x23db6: vldr s1, [r1] */
    s0 = from_bits(r0); /* 0x23dba: vmov s0, r0 */
    r11 = (uintptr_t)on; r3 = (uintptr_t)tap;
    s0 = (float)to_bits(s0); /* 0x23dc2: vcvt.f32.u32 s0, s0 */
    s4 = (s0 * s1); /* 0x23dc6: vmul.f32 s4, s0, s1 */
    *(float *)(r5 + (20)) = s4; /* 0x23dca: vstr s4, [r5, #20] */
    r0 = *(uint16_t *)(r2 + (0x2)); /* 0x23dce: ldrh r0, [r2, #0x2] */
    s0 = from_bits(r0); /* 0x23dd0: vmov s0, r0 */
    s1 = (float)to_bits(s0); /* 0x23dd4: vcvt.f32.u32 s1, s0 */
    *(float *)(r5 + (28)) = s1; /* 0x23dd8: vstr s1, [r5, #28] */
    r0 = *(uint16_t *)(r2 + (0x4)); /* 0x23ddc: ldrh r0, [r2, #0x4] */
    s2 = *(float *)(r1 + (0)); /* 0x23dde: vldr s2, [r1] */
    s0 = from_bits(r0); /* 0x23de2: vmov s0, r0 */
    s1 = from_bits((uint32_t)truncate_signed(s1)); /* 0x23de6: vcvt.s32.f32 s1, s1 */
    s0 = (float)to_bits(s0); /* 0x23dea: vcvt.f32.u32 s0, s0 */
    s2 = (s0 * s2); /* 0x23dee: vmul.f32 s2, s0, s2 */
    *(float *)(r5 + (36)) = s2; /* 0x23df2: vstr s2, [r5, #36] */
    r0 = *(uint16_t *)(r2 + (0x6)); /* 0x23df6: ldrh r0, [r2, #0x6] */
    s3 = *(float *)(r1 + (0)); /* 0x23df8: vldr s3, [r1] */
    s0 = from_bits(r0); /* 0x23dfc: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x23e00: vcvt.f32.u32 s0, s0 */
    s3 = (s0 * s3); /* 0x23e04: vmul.f32 s3, s0, s3 */
    *(float *)(r5 + (44)) = s3; /* 0x23e08: vstr s3, [r5, #44] */
    r0 = *(uint16_t *)(r2 + (0x8)); /* 0x23e0c: ldrh r0, [r2, #0x8] */
    s0 = from_bits(r0); /* 0x23e0e: vmov s0, r0 */
    r0 = to_bits(s1); /* 0x23e12: vmov r0, s1 */
    s0 = (float)to_bits(s0); /* 0x23e16: vcvt.f32.u32 s0, s0 */
    *(float *)(r5 + (52)) = s0; /* 0x23e1a: vstr s0, [r5, #52] */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x23e1e: vcvt.s32.f32 s0, s0 */
    r2 = *(uint16_t *)(r3 + (0)); /* 0x23e22: ldrh r2, [r3] */
    r1 = to_bits(s0); /* 0x23e24: vmov r1, s0 */
    flags_sub(r1, 0x1, &n, &z, &c, &v); /* 0x23e28: cmp r1, #0x1 */
    if (z) { goto L240aa; } /* 0x23e2a: beq.w 0x240aa */
    r1 = (uintptr_t)((const uint8_t *)rate_curve + 0); /* 0x23e2e: ldr r1, [pc, #0x320] */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x23e30: add.w r0, r1, r0, lsl #2 */
    s5 = 0x1.d6cb720000000p-13f; /* 0x23e34: vldr s5, [pc, #796] */
    s0 = 0x1.305a240000000p-19f; /* 0x23e38: vldr s0, [pc, #796] */
    s1 = *(float *)(r0 + (0)); /* 0x23e3c: vldr s1, [r0] */
    s0 = s0 + (s1 * s5); /* 0x23e40: vmla.f32 s0, s1, s5 */
L23e44: flags_sub(r10, 0x0, &n, &z, &c, &v); /* 0x23e44: cmp.w r10, #0x0 */
    s1 = 0x1.db8cda0000000p-13f; /* 0x23e48: vldr s1, [pc, #784] */
    *(float *)(r5 + (4)) = s0; /* 0x23e4c: vstr s0, [r5, #4] */
    s8 = *(float *)(r5 + (24)); /* 0x23e50: vldr s8, [r5, #24] */
    s7 = *(float *)(r5 + (8)); /* 0x23e54: vldr s7, [r5, #8] */
    s6 = *(float *)(r5 + (40)); /* 0x23e58: vldr s6, [r5, #40] */
    s5 = *(float *)(r5 + (48)); /* 0x23e5c: vldr s5, [r5, #48] */
    s4 = (s4 - s8); /* 0x23e60: vsub.f32 s4, s4, s8 */
    s0 = (s0 - s7); /* 0x23e64: vsub.f32 s0, s0, s7 */
    s2 = (s2 - s6); /* 0x23e68: vsub.f32 s2, s2, s6 */
    s3 = (s3 - s5); /* 0x23e6c: vsub.f32 s3, s3, s5 */
    s27 = (s4 * s1); /* 0x23e70: vmul.f32 s27, s4, s1 */
    s26 = (s0 * s1); /* 0x23e74: vmul.f32 s26, s0, s1 */
    s25 = (s2 * s1); /* 0x23e78: vmul.f32 s25, s2, s1 */
    s24 = (s3 * s1); /* 0x23e7c: vmul.f32 s24, s3, s1 */
    ; /* 0x23e80: ittt le */
    ; /* 0x23e82: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x23e88: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s29 = 0x1.921fb60000000p+2f; /* 0x23e8c: vldr s29, [pc, #720] */
    s30 = 0x1.a400000000000p+6f; /* 0x23e90: vldr s30, [pc, #720] */
    s21 = 5.000000e+00f; /* 0x23e94: vmov.f32 s21, #5.000000e+00 */
    s31 = 0x1.dc00000000000p+6f; /* 0x23e98: vldr s31, [pc, #716] */
    s22 = 1.300000e+01f; /* 0x23e9c: vmov.f32 s22, #1.300000e+01 */
    s17 = 0x1.b333340000000p+0f; /* 0x23ea0: vldr s17, [pc, #712] */
    s18 = -0x1.b333340000000p+0f; /* 0x23ea4: vldr s18, [pc, #712] */
    r6 = (uintptr_t)((uint8_t *)state + 60); /* 0x23ea8: ldr r6, [pc, #0x2c8] */
    r7 = 0x0; z = (r7 == 0); n = ((int32_t)r7 < 0); /* 0x23eaa: movs r7, #0x0 */
    s28 = 0x1.99999a0000000p-1f; /* 0x23eac: vldr s28, [pc, #712] */
    r8 = (uintptr_t)((uint8_t *)state + 1076); /* 0x23eb0: ldr.w r8, [pc, #0x2c8] */
L23eb4: r0 = *(uint8_t *)(r11 + (0)); /* 0x23eb4: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23eb8: cmp r0, #0x0 */
    if (z) { goto L24090; } /* 0x23eba: beq.w 0x24090 */
    s0 = *(float *)(r5 + (24)); /* 0x23ebe: vldr s0, [r5, #24] */
    r0 = (uintptr_t)data;
    s0 = (s0 + s27); /* 0x23ec4: vadd.f32 s0, s0, s27 */
    r9 = r0 + (((uint32_t)r4 << 2)); /* 0x23ec8: add.w r9, r0, r4, lsl #2 */
    s16 = *(float *)(r9 + (0)); /* 0x23ecc: vldr s16, [r9] */
    *(float *)(r5 + (24)) = s0; /* 0x23ed0: vstr s0, [r5, #24] */
    s0 = *(float *)(r5 + (8)); /* 0x23ed4: vldr s0, [r5, #8] */
    s0 = (s0 + s26); /* 0x23ed8: vadd.f32 s0, s0, s26 */
    *(float *)(r5 + (8)) = s0; /* 0x23edc: vstr s0, [r5, #8] */
    s1 = *(float *)(r5 + (40)); /* 0x23ee0: vldr s1, [r5, #40] */
    s23 = (s19 / s0); /* 0x23ee4: vdiv.f32 s23, s19, s0 */
    s1 = (s1 + s25); /* 0x23ee8: vadd.f32 s1, s1, s25 */
    s0 = (s0 * s29); /* 0x23eec: vmul.f32 s0, s0, s29 */
    *(float *)(r5 + (40)) = s1; /* 0x23ef0: vstr s1, [r5, #40] */
    s1 = *(float *)(r5 + (48)); /* 0x23ef4: vldr s1, [r5, #48] */
    s1 = (s1 + s24); /* 0x23ef8: vadd.f32 s1, s1, s24 */
    *(float *)(r5 + (48)) = s1; /* 0x23efc: vstr s1, [r5, #48] */
    s1 = *(float *)(r5 + (0)); /* 0x23f00: vldr s1, [r5] */
    s1 = (float)(int32_t)to_bits(s1); /* 0x23f04: vcvt.f32.s32 s1, s1 */
    s0 = (s0 * s1); /* 0x23f08: vmul.f32 s0, s0, s1 */
    s0 = stock_lfo(s0, false); /* 0x23f0c: bl 0x239ec */
    r0 = *(AliasWord *)(r5 + (0)); /* 0x23f10: ldr r0, [r5] */
    s3 = -(s0); /* 0x23f12: vneg.f32 s3, s0 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x23f16: adds r0, r0, #0x1 */
    *(AliasWord *)(r5 + (0)) = r0; /* 0x23f18: str r0, [r5] */
    s1 = from_bits(r0); /* 0x23f1a: vmov s1, r0 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x23f1e: vcvt.f32.s32 s1, s1 */
    fn = (s1 < s23); fz = (s1 == s23); fv = (s1 != s1 || s23 != s23); fc = !fn; /* 0x23f22: vcmpe.f32 s1, s23 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f26: vmrs APSR_nzcv, fpscr */
    ; /* 0x23f2a: it ge */
    if (n == v) { *(AliasWord *)(r5 + (0)) = r7; } /* 0x23f2c: strge r7, [r5] */
    s2 = s21; /* 0x23f2e: vmov.f32 s2, s21 */
    s1 = *(float *)(r5 + (24)); /* 0x23f32: vldr s1, [r5, #24] */
    s4 = s22; /* 0x23f36: vmov.f32 s4, s22 */
    s7 = *(float *)(r5 + (12)); /* 0x23f3a: vldr s7, [r5, #12] */
    s5 = *(float *)(r5 + (48)); /* 0x23f3e: vldr s5, [r5, #48] */
    s4 = s4 + (s1 * s31); /* 0x23f42: vmla.f32 s4, s1, s31 */
    s1 = s16; /* 0x23f46: vmov.f32 s1, s16 */
    s8 = *(float *)(r5 + (40)); /* 0x23f4a: vldr s8, [r5, #40] */
    s1 = s1 + (s7 * s5); /* 0x23f4e: vmla.f32 s1, s7, s5 */
    s6 = *(float *)(r5 + (16)); /* 0x23f52: vldr s6, [r5, #16] */
    s7 = (s0 + s19); /* 0x23f56: vadd.f32 s7, s0, s19 */
    s3 = (s3 + s19); /* 0x23f5a: vadd.f32 s3, s3, s19 */
    s0 = s16; /* 0x23f5e: vmov.f32 s0, s16 */
    s2 = s2 + (s8 * s30); /* 0x23f62: vmla.f32 s2, s8, s30 */
    s0 = s0 + (s6 * s5); /* 0x23f66: vmla.f32 s0, s6, s5 */
    s6 = (s7 * s20); /* 0x23f6a: vmul.f32 s6, s7, s20 */
    s5 = (s3 * s20); /* 0x23f6e: vmul.f32 s5, s3, s20 */
    fn = (s1 < s17); fz = (s1 == s17); fv = (s1 != s1 || s17 != s17); fc = !fn; /* 0x23f72: vcmpe.f32 s1, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f76: vmrs APSR_nzcv, fpscr */
    s3 = s2; /* 0x23f7a: vmov.f32 s3, s2 */
    s2 = s2 + (s4 * s5); /* 0x23f7e: vmla.f32 s2, s4, s5 */
    s3 = s3 + (s4 * s6); /* 0x23f82: vmla.f32 s3, s4, s6 */
    if (!z && n == v) { goto L24130; } /* 0x23f86: bgt.w 0x24130 */
    ; /* 0x23f8a: nop  */
L23f8c: fn = (s1 < s18); fz = (s1 == s18); fv = (s1 != s1 || s18 != s18); fc = !fn; /* 0x23f8c: vcmpe.f32 s1, s18 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f90: vmrs APSR_nzcv, fpscr */
    if (!c) { goto L24094; } /* 0x23f94: blo 0x24094 */
    ; /* 0x23f96: nop  */
L23f98: s4 = s17; /* 0x23f98: vmov.f32 s4, s17 */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x23f9c: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fa0: vmrs APSR_nzcv, fpscr */
    if (!z && n == v) { goto L24096; } /* 0x23fa4: bgt 0x24096 */
    ; /* 0x23fa6: nop  */
L23fa8: fn = (s0 < s18); fz = (s0 == s18); fv = (s0 != s0 || s18 != s18); fc = !fn; /* 0x23fa8: vcmpe.f32 s0, s18 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fac: vmrs APSR_nzcv, fpscr */
    if (!c) { goto L24098; } /* 0x23fb0: blo 0x24098 */
    ; /* 0x23fb2: nop  */
L23fb4: s4 = from_bits((uint32_t)truncate_signed(s3)); /* 0x23fb4: vcvt.s32.f32 s4, s3 */
    r2 = *(AliasWord *)(r6 + (0)); /* 0x23fb8: ldr r2, [r6] */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x23fba: ldr r0, [pc, #0x1c4] */
    r1 = to_bits(s4); /* 0x23fbc: vmov r1, s4 */
    r3 = r0 + (((uint32_t)r2 << 2)); /* 0x23fc0: add.w r3, r0, r2, lsl #2 */
    flags_add(r2, 0x1, &n, &z, &c, &v); r2 = r2 + (0x1); /* 0x23fc4: adds r2, r2, #0x1 */
    s4 = from_bits(r1); /* 0x23fc6: vmov s4, r1 */
    *(float *)(r3 + (0)) = s1; /* 0x23fca: vstr s1, [r3] */
    flags_sub(r2, 0xf9, &n, &z, &c, &v); /* 0x23fce: cmp r2, #0xf9 */
    *(AliasWord *)(r6 + (0)) = r2; /* 0x23fd0: str r2, [r6] */
    s4 = (float)(int32_t)to_bits(s4); /* 0x23fd2: vcvt.f32.s32 s4, s4 */
    s3 = (s3 - s4); /* 0x23fd6: vsub.f32 s3, s3, s4 */
    ; /* 0x23fda: it gt */
    if (!z && n == v) { *(AliasWord *)(r6 + (0)) = r7; } /* 0x23fdc: strgt r7, [r6] */
    r2 = (uintptr_t)((uint8_t *)state + 68); /* 0x23fde: ldr r2, [pc, #0x1a4] */
    r3 = *(AliasWord *)(r6 + (0)); /* 0x23fe0: ldr r3, [r6] */
    flags_sub(r3, r1, &n, &z, &c, &v); r1 = r3 - (r1); /* 0x23fe2: subs r1, r3, r1 */
    *(AliasWord *)(r2 + (0)) = r1; /* 0x23fe4: str r1, [r2] */
    ; /* 0x23fe6: itt mi */
    if (n) { r1 = r1 + (0xfa); } /* 0x23fe8: addmi r1, #0xfa */
    if (n) { *(AliasWord *)(r2 + (0)) = r1; } /* 0x23fea: strmi r1, [r2] */
    r3 = r0 + (((uint32_t)r1 << 2)); /* 0x23fec: add.w r3, r0, r1, lsl #2 */
    flags_sub(r1, 0x1, &n, &z, &c, &v); r1 = r1 - (0x1); /* 0x23ff0: subs r1, r1, #0x1 */
    s4 = *(float *)(r3 + (0)); /* 0x23ff2: vldr s4, [r3] */
    *(AliasWord *)(r2 + (0)) = r1; /* 0x23ff6: str r1, [r2] */
    ; /* 0x23ff8: itt mi */
    if (n) { r1 = r1 + (0xfa); } /* 0x23ffa: addmi r1, #0xfa */
    if (n) { *(AliasWord *)(r2 + (0)) = r1; } /* 0x23ffc: strmi r1, [r2] */
    r0 = r0 + (((uint32_t)r1 << 2)); /* 0x23ffe: add.w r0, r0, r1, lsl #2 */
    s5 = (s19 - s3); /* 0x24002: vsub.f32 s5, s19, s3 */
    s1 = *(float *)(r0 + (0)); /* 0x24006: vldr s1, [r0] */
    s3 = (s1 * s3); /* 0x2400a: vmul.f32 s3, s1, s3 */
    s1 = from_bits((uint32_t)truncate_signed(s2)); /* 0x2400e: vcvt.s32.f32 s1, s2 */
    s3 = s3 + (s4 * s5); /* 0x24012: vmla.f32 s3, s4, s5 */
    r0 = to_bits(s1); /* 0x24016: vmov r0, s1 */
    s1 = from_bits(r0); /* 0x2401a: vmov s1, r0 */
    *(float *)(r5 + (12)) = s3; /* 0x2401e: vstr s3, [r5, #12] */
    r1 = *(AliasWord *)(r6 + (0x4)); /* 0x24022: ldr r1, [r6, #0x4] */
    s1 = (float)(int32_t)to_bits(s1); /* 0x24024: vcvt.f32.s32 s1, s1 */
    r3 = r8 + (((uint32_t)r1 << 2)); /* 0x24028: add.w r3, r8, r1, lsl #2 */
    flags_add(r1, 0x1, &n, &z, &c, &v); r1 = r1 + (0x1); /* 0x2402c: adds r1, r1, #0x1 */
    s1 = (s2 - s1); /* 0x2402e: vsub.f32 s1, s2, s1 */
    *(float *)(r3 + (0)) = s0; /* 0x24032: vstr s0, [r3] */
    flags_sub(r1, 0xf9, &n, &z, &c, &v); /* 0x24036: cmp r1, #0xf9 */
    *(AliasWord *)(r6 + (0x4)) = r1; /* 0x24038: str r1, [r6, #0x4] */
    ; /* 0x2403a: it gt */
    if (!z && n == v) { *(AliasWord *)(r6 + (0x4)) = r7; } /* 0x2403c: strgt r7, [r6, #0x4] */
    r1 = *(AliasWord *)(r6 + (0x4)); /* 0x2403e: ldr r1, [r6, #0x4] */
    flags_sub(r1, r0, &n, &z, &c, &v); r0 = r1 - (r0); /* 0x24040: subs r0, r1, r0 */
    *(AliasWord *)(r2 + (0x4)) = r0; /* 0x24042: str r0, [r2, #0x4] */
    ; /* 0x24044: itt mi */
    if (n) { r0 = r0 + (0xfa); } /* 0x24046: addmi r0, #0xfa */
    if (n) { *(AliasWord *)(r2 + (0x4)) = r0; } /* 0x24048: strmi r0, [r2, #0x4] */
    r1 = r8 + (((uint32_t)r0 << 2)); /* 0x2404a: add.w r1, r8, r0, lsl #2 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); r0 = r0 - (0x1); /* 0x2404e: subs r0, r0, #0x1 */
    s2 = *(float *)(r1 + (0)); /* 0x24050: vldr s2, [r1] */
    *(AliasWord *)(r2 + (0x4)) = r0; /* 0x24054: str r0, [r2, #0x4] */
    ; /* 0x24056: itt mi */
    if (n) { r0 = r0 + (0xfa); } /* 0x24058: addmi r0, #0xfa */
    if (n) { *(AliasWord *)(r2 + (0x4)) = r0; } /* 0x2405a: strmi r0, [r2, #0x4] */
    r0 = r8 + (((uint32_t)r0 << 2)); /* 0x2405c: add.w r0, r8, r0, lsl #2 */
    s4 = (s19 - s1); /* 0x24060: vsub.f32 s4, s19, s1 */
    s0 = *(float *)(r0 + (0)); /* 0x24064: vldr s0, [r0] */
    s1 = (s0 * s1); /* 0x24068: vmul.f32 s1, s0, s1 */
    s1 = s1 + (s2 * s4); /* 0x2406c: vmla.f32 s1, s2, s4 */
    s4 = 0x1.6666660000000p-1f; /* 0x24070: vldr s4, [pc, #276] */
    s2 = (s16 * s28); /* 0x24074: vmul.f32 s2, s16, s28 */
    *(float *)(r5 + (16)) = s1; /* 0x24078: vstr s1, [r5, #16] */
    s0 = s2; /* 0x2407c: vmov.f32 s0, s2 */
    s2 = s2 + (s3 * s4); /* 0x24080: vmla.f32 s2, s3, s4 */
    s0 = s0 + (s1 * s4); /* 0x24084: vmla.f32 s0, s1, s4 */
    *(float *)(r9 + (0)) = s2; /* 0x24088: vstr s2, [r9] */
    *(float *)(r9 + (4)) = s0; /* 0x2408c: vstr s0, [r9, #4] */
L24090: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x24090: adds r4, r4, #0x2 */
    goto L2409a; /* 0x24092: b 0x2409a */
L24094: goto L24136; /* 0x24094: b 0x24136 */
L24096: goto L2413c; /* 0x24096: b 0x2413c */
L24098: goto L24142; /* 0x24098: b 0x24142 */
L2409a: flags_sub(r4, r10, &n, &z, &c, &v); /* 0x2409a: cmp r4, r10 */
    if (n != v) { goto L23eb4; } /* 0x2409c: blt.w 0x23eb4 */
    ; /* 0x240a0: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x240a6: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
L240aa: flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x240aa: cmp r0, #0x0 */
    ; /* 0x240ac: it eq */
    if (z) { s0 = 4.000000e+00f; } /* 0x240ae: vmoveq.f32 s0, #4.000000e+00 */
    if (z) { goto L24116; } /* 0x240b2: beq 0x24116 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); /* 0x240b4: cmp r0, #0x1 */
    ; /* 0x240b6: it eq */
    if (z) { s0 = 2.000000e+00f; } /* 0x240b8: vmoveq.f32 s0, #2.000000e+00 */
    if (z) { goto L24116; } /* 0x240bc: beq 0x24116 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); /* 0x240be: cmp r0, #0x2 */
    ; /* 0x240c0: it eq */
    if (z) { s0 = 3.000000e+00f; } /* 0x240c2: vmoveq.f32 s0, #3.000000e+00 */
    if (z) { goto L24116; } /* 0x240c6: beq 0x24116 */
    flags_sub(r0, 0x3, &n, &z, &c, &v); /* 0x240c8: cmp r0, #0x3 */
    ; /* 0x240ca: it eq */
    if (z) { s0 = 0x1.5555540000000p+0f; } /* 0x240cc: vldreq s0, [pc, #188] */
    if (z) { goto L24116; } /* 0x240d0: beq 0x24116 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x240d2: cmp r0, #0x4 */
    if (z) { goto L24112; } /* 0x240d4: beq 0x24112 */
    flags_sub(r0, 0x5, &n, &z, &c, &v); /* 0x240d6: cmp r0, #0x5 */
    ; /* 0x240d8: it eq */
    if (z) { s0 = 1.500000e+00f; } /* 0x240da: vmoveq.f32 s0, #1.500000e+00 */
    if (z) { goto L24116; } /* 0x240de: beq 0x24116 */
    flags_sub(r0, 0x6, &n, &z, &c, &v); /* 0x240e0: cmp r0, #0x6 */
    ; /* 0x240e2: it eq */
    if (z) { s0 = 0x1.5555560000000p-1f; } /* 0x240e4: vldreq s0, [pc, #168] */
    if (z) { goto L24116; } /* 0x240e8: beq 0x24116 */
    flags_sub(r0, 0x7, &n, &z, &c, &v); /* 0x240ea: cmp r0, #0x7 */
    ; /* 0x240ec: it eq */
    if (z) { s0 = s20; } /* 0x240ee: vmoveq.f32 s0, s20 */
    if (z) { goto L24116; } /* 0x240f2: beq 0x24116 */
    flags_sub(r0, 0x8, &n, &z, &c, &v); /* 0x240f4: cmp r0, #0x8 */
    ; /* 0x240f6: it eq */
    if (z) { s0 = 7.500000e-01f; } /* 0x240f8: vmoveq.f32 s0, #7.500000e-01 */
    if (z) { goto L24116; } /* 0x240fc: beq 0x24116 */
    flags_sub(r0, 0x9, &n, &z, &c, &v); /* 0x240fe: cmp r0, #0x9 */
    ; /* 0x24100: it eq */
    if (z) { s0 = 0x1.5555540000000p-2f; } /* 0x24102: vldreq s0, [pc, #144] */
    if (z) { goto L24116; } /* 0x24106: beq 0x24116 */
    flags_sub(r0, 0xa, &n, &z, &c, &v); /* 0x24108: cmp r0, #0xa */
    ; /* 0x2410a: it eq */
    if (z) { s0 = 2.500000e-01f; } /* 0x2410c: vmoveq.f32 s0, #2.500000e-01 */
    if (z) { goto L24116; } /* 0x24110: beq 0x24116 */
L24112: s0 = s19; /* 0x24112: vmov.f32 s0, s19 */
L24116: s1 = from_bits(r2); /* 0x24116: vmov s1, r2 */
    s5 = 0x1.60cccc0000000p+5f; /* 0x2411a: vldr s5, [pc, #124] */
    s1 = (float)to_bits(s1); /* 0x2411e: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s5); /* 0x24122: vmul.f32 s1, s1, s5 */
    s1 = (s1 * s0); /* 0x24126: vmul.f32 s1, s1, s0 */
    s0 = (s19 / s1); /* 0x2412a: vdiv.f32 s0, s19, s1 */
    goto L23e44; /* 0x2412e: b 0x23e44 */
L24130: s1 = s17; /* 0x24130: vmov.f32 s1, s17 */
    goto L23f8c; /* 0x24134: b 0x23f8c */
L24136: s1 = s18; /* 0x24136: vmov.f32 s1, s18 */
    goto L23f98; /* 0x2413a: b 0x23f98 */
L2413c: s0 = s17; /* 0x2413c: vmov.f32 s0, s17 */
    goto L23fa8; /* 0x24140: b 0x23fa8 */
L24142: s0 = s18; /* 0x24142: vmov.f32 s0, s18 */
    goto L23fb4; /* 0x24146: b 0x23fb4 */
}

AMPERO_EFFECT(init, process);
