/* C transcription of JetterB. Stock FX1 SHA-256: 25554dfda1b993c66db9d88a762bde85aec0de6330e64229805a1586d75e5ae8 */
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
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s2 = 0, s3 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23cf8: push {r4, r5, r6, lr} */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23cfa: ldr r1, [pc, #0xec] */
    r5 = 0x0; z = (r5 == 0); n = ((int32_t)r5 < 0); /* 0x23cfc: movs r5, #0x0 */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x23cfe: ldr r4, [pc, #0xec] */
    ; /* 0x23d00: vpush {d8} */
    r2 = *(uint16_t *)(r0 + (0)); /* 0x23d04: ldrh r2, [r0] */
    s1 = *(float *)(r1 + (0)); /* 0x23d06: vldr s1, [r1] */
    s0 = from_bits(r2); /* 0x23d0a: vmov s0, r2 */
    s16 = 0x0.0p+0f; /* 0x23d0e: vldr s16, [pc, #224] */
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
    r2 = *(uint16_t *)(r0 + (0x8)); /* 0x23d50: ldrh r2, [r0, #0x8] */
    r0 = r4 + (0x3c); /* 0x23d52: add.w r0, r4, #0x3c */
    r1 = r0 + (0x8); /* 0x23d56: add.w r1, r0, #0x8 */
    s0 = from_bits(r2); /* 0x23d5a: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x23d5e: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (56)) = s0; /* 0x23d62: vstr s0, [r4, #56] */
    *(AliasWord *)(r4 + (0)) = r5; /* 0x23d66: str r5, [r4] */
    *(float *)(r4 + (8)) = s16; /* 0x23d68: vstr s16, [r4, #8] */
    *(AliasWord *)(r0 + (0)) = r5; /* 0x23d6c: str r5, [r0] */
    *(AliasWord *)(r0 + (0x4)) = r5; /* 0x23d6e: str r5, [r0, #0x4] */
    *(AliasWord *)(r1 + (0)) = r5; /* 0x23d70: str r5, [r1] */
    r0 = (uintptr_t)((uint8_t *)state + 84); /* 0x23d72: ldr r0, [pc, #0x80] */
    *(AliasWord *)(r1 + (0x4)) = r5; /* 0x23d74: str r5, [r1, #0x4] */
    r1 = 0x7d0; /* 0x23d76: mov.w r1, #0x7d0 */
    memset((void*)r0, 0, r1); /* 0x23d7a: bl 0x238b2 */
    r0 = (uintptr_t)((uint8_t *)state + 1108); /* 0x23d7e: ldr r0, [pc, #0x78] */
    r1 = r4 + (0x4c); /* 0x23d80: add.w r1, r4, #0x4c */
    *(float *)(r4 + (12)) = s16; /* 0x23d84: vstr s16, [r4, #12] */
    *(float *)(r4 + (16)) = s16; /* 0x23d88: vstr s16, [r4, #16] */
    r2 = r0 + (0x400); /* 0x23d8c: add.w r2, r0, #0x400 */
    *(AliasWord *)(r0 + (0x3dc)) = r5; /* 0x23d90: str.w r5, [r0, #0x3dc] */
    *(AliasWord *)(r0 + (0x3e0)) = r5; /* 0x23d94: str.w r5, [r0, #0x3e0] */
    *(AliasWord *)(r0 + (0x3e4)) = r5; /* 0x23d98: str.w r5, [r0, #0x3e4] */
    *(AliasWord *)(r0 + (0x3e8)) = r5; /* 0x23d9c: str.w r5, [r0, #0x3e8] */
    *(AliasWord *)(r0 + (0x3ec)) = r5; /* 0x23da0: str.w r5, [r0, #0x3ec] */
    *(AliasWord *)(r0 + (0x3f0)) = r5; /* 0x23da4: str.w r5, [r0, #0x3f0] */
    *(AliasWord *)(r0 + (0x3f4)) = r5; /* 0x23da8: str.w r5, [r0, #0x3f4] */
    *(AliasWord *)(r0 + (0x3f8)) = r5; /* 0x23dac: str.w r5, [r0, #0x3f8] */
    *(AliasWord *)(r0 + (0x3fc)) = r5; /* 0x23db0: str.w r5, [r0, #0x3fc] */
    r0 = r0 + (0x3d0); /* 0x23db4: add.w r0, r0, #0x3d0 */
    *(AliasWord *)(r2 + (0)) = r5; /* 0x23db8: str r5, [r2] */
    s1 = 0x1.00bf3a0000000p+0f; /* 0x23dba: vldr s1, [pc, #68] */
    *(AliasWord *)(r2 + (0x4)) = r5; /* 0x23dbe: str r5, [r2, #0x4] */
    s0 = -0x1.fa327c0000000p+0f; /* 0x23dc0: vldr s0, [pc, #56] */
    *(AliasWord *)(r2 + (0x8)) = r5; /* 0x23dc4: str r5, [r2, #0x8] */
    s2 = 0x1.f2f7580000000p-1f; /* 0x23dc6: vldr s2, [pc, #60] */
    *(float *)(r0 + (0)) = s1; /* 0x23dca: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x23dce: vstr s0, [r0, #4] */
    s3 = 0x1.f475ce0000000p-1f; /* 0x23dd2: vldr s3, [pc, #52] */
    *(float *)(r0 + (8)) = s2; /* 0x23dd6: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s0; /* 0x23dda: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x23dde: vstr s3, [r1, #4] */
    ; /* 0x23de2: vpop {d8} */
    return; /* 0x23de6: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23e0c: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r10 = r1; /* 0x23e10: mov r10, r1 */
    ; /* 0x23e12: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r11 = (uintptr_t)on; r3 = (uintptr_t)tap;
    r0 = *(uint16_t *)(r2 + (0)); /* 0x23e1a: ldrh r0, [r2] */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23e1c: ldr r1, [pc, #0x3f4] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23e1e: movs r4, #0x0 */
    s0 = from_bits(r0); /* 0x23e20: vmov s0, r0 */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x23e24: ldr r5, [pc, #0x3f0] */
    s1 = *(float *)(r1 + (0)); /* 0x23e26: vldr s1, [r1] */
    s0 = (float)to_bits(s0); /* 0x23e2a: vcvt.f32.u32 s0, s0 */
    s19 = 5.000000e-01f; /* 0x23e2e: vmov.f32 s19, #5.000000e-01 */
    s18 = 1.000000e+00f; /* 0x23e32: vmov.f32 s18, #1.000000e+00 */
    s4 = (s0 * s1); /* 0x23e36: vmul.f32 s4, s0, s1 */
    *(float *)(r5 + (20)) = s4; /* 0x23e3a: vstr s4, [r5, #20] */
    r0 = *(uint16_t *)(r2 + (0x2)); /* 0x23e3e: ldrh r0, [r2, #0x2] */
    s0 = from_bits(r0); /* 0x23e40: vmov s0, r0 */
    s1 = (float)to_bits(s0); /* 0x23e44: vcvt.f32.u32 s1, s0 */
    *(float *)(r5 + (28)) = s1; /* 0x23e48: vstr s1, [r5, #28] */
    r0 = *(uint16_t *)(r2 + (0x4)); /* 0x23e4c: ldrh r0, [r2, #0x4] */
    s2 = *(float *)(r1 + (0)); /* 0x23e4e: vldr s2, [r1] */
    s0 = from_bits(r0); /* 0x23e52: vmov s0, r0 */
    s1 = from_bits((uint32_t)truncate_signed(s1)); /* 0x23e56: vcvt.s32.f32 s1, s1 */
    s0 = (float)to_bits(s0); /* 0x23e5a: vcvt.f32.u32 s0, s0 */
    s2 = (s0 * s2); /* 0x23e5e: vmul.f32 s2, s0, s2 */
    *(float *)(r5 + (36)) = s2; /* 0x23e62: vstr s2, [r5, #36] */
    r0 = *(uint16_t *)(r2 + (0x6)); /* 0x23e66: ldrh r0, [r2, #0x6] */
    s3 = *(float *)(r1 + (0)); /* 0x23e68: vldr s3, [r1] */
    s0 = from_bits(r0); /* 0x23e6c: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x23e70: vcvt.f32.u32 s0, s0 */
    s3 = (s0 * s3); /* 0x23e74: vmul.f32 s3, s0, s3 */
    *(float *)(r5 + (44)) = s3; /* 0x23e78: vstr s3, [r5, #44] */
    r0 = *(uint16_t *)(r2 + (0x8)); /* 0x23e7c: ldrh r0, [r2, #0x8] */
    s0 = from_bits(r0); /* 0x23e7e: vmov s0, r0 */
    r0 = to_bits(s1); /* 0x23e82: vmov r0, s1 */
    s0 = (float)to_bits(s0); /* 0x23e86: vcvt.f32.u32 s0, s0 */
    *(float *)(r5 + (52)) = s0; /* 0x23e8a: vstr s0, [r5, #52] */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x23e8e: vcvt.s32.f32 s0, s0 */
    r2 = *(uint16_t *)(r3 + (0)); /* 0x23e92: ldrh r2, [r3] */
    r1 = to_bits(s0); /* 0x23e94: vmov r1, s0 */
    flags_sub(r1, 0x1, &n, &z, &c, &v); /* 0x23e98: cmp r1, #0x1 */
    if (z) { goto L241bc; } /* 0x23e9a: beq.w 0x241bc */
    r1 = (uintptr_t)((const uint8_t *)rate_curve + 0); /* 0x23e9e: ldr r1, [pc, #0x37c] */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x23ea0: add.w r0, r1, r0, lsl #2 */
    s5 = 0x1.d6cb720000000p-13f; /* 0x23ea4: vldr s5, [pc, #888] */
    s0 = 0x1.305a240000000p-19f; /* 0x23ea8: vldr s0, [pc, #888] */
    s1 = *(float *)(r0 + (0)); /* 0x23eac: vldr s1, [r0] */
    s0 = s0 + (s1 * s5); /* 0x23eb0: vmla.f32 s0, s1, s5 */
L23eb4: flags_sub(r10, 0x0, &n, &z, &c, &v); /* 0x23eb4: cmp.w r10, #0x0 */
    s1 = 0x1.db8cda0000000p-13f; /* 0x23eb8: vldr s1, [pc, #876] */
    *(float *)(r5 + (4)) = s0; /* 0x23ebc: vstr s0, [r5, #4] */
    s8 = *(float *)(r5 + (24)); /* 0x23ec0: vldr s8, [r5, #24] */
    s7 = *(float *)(r5 + (8)); /* 0x23ec4: vldr s7, [r5, #8] */
    s6 = *(float *)(r5 + (40)); /* 0x23ec8: vldr s6, [r5, #40] */
    s5 = *(float *)(r5 + (48)); /* 0x23ecc: vldr s5, [r5, #48] */
    s4 = (s4 - s8); /* 0x23ed0: vsub.f32 s4, s4, s8 */
    s0 = (s0 - s7); /* 0x23ed4: vsub.f32 s0, s0, s7 */
    s2 = (s2 - s6); /* 0x23ed8: vsub.f32 s2, s2, s6 */
    s3 = (s3 - s5); /* 0x23edc: vsub.f32 s3, s3, s5 */
    s25 = (s4 * s1); /* 0x23ee0: vmul.f32 s25, s4, s1 */
    s24 = (s0 * s1); /* 0x23ee4: vmul.f32 s24, s0, s1 */
    s23 = (s2 * s1); /* 0x23ee8: vmul.f32 s23, s2, s1 */
    s22 = (s3 * s1); /* 0x23eec: vmul.f32 s22, s3, s1 */
    ; /* 0x23ef0: ittt le */
    ; /* 0x23ef2: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x23ef8: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s27 = 0x1.921fb60000000p+2f; /* 0x23efc: vldr s27, [pc, #812] */
    s28 = 0x1.a400000000000p+6f; /* 0x23f00: vldr s28, [pc, #812] */
    s20 = 5.000000e+00f; /* 0x23f04: vmov.f32 s20, #5.000000e+00 */
    s29 = 0x1.dc00000000000p+6f; /* 0x23f08: vldr s29, [pc, #808] */
    s21 = 1.300000e+01f; /* 0x23f0c: vmov.f32 s21, #1.300000e+01 */
    s16 = 0x1.b333340000000p+0f; /* 0x23f10: vldr s16, [pc, #804] */
    s17 = -0x1.b333340000000p+0f; /* 0x23f14: vldr s17, [pc, #804] */
    r6 = (uintptr_t)((uint8_t *)state + 60); /* 0x23f18: ldr r6, [pc, #0x324] */
    r7 = 0x0; z = (r7 == 0); n = ((int32_t)r7 < 0); /* 0x23f1a: movs r7, #0x0 */
    s26 = 0x1.99999a0000000p-1f; /* 0x23f1c: vldr s26, [pc, #804] */
    r8 = (uintptr_t)((uint8_t *)state + 1084); /* 0x23f20: ldr.w r8, [pc, #0x324] */
L23f24: r0 = *(uint8_t *)(r11 + (0)); /* 0x23f24: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23f28: cmp r0, #0x0 */
    if (z) { goto L241aa; } /* 0x23f2a: beq.w 0x241aa */
    s0 = *(float *)(r5 + (24)); /* 0x23f2e: vldr s0, [r5, #24] */
    r0 = (uintptr_t)data;
    s0 = (s0 + s25); /* 0x23f34: vadd.f32 s0, s0, s25 */
    r9 = r0 + (((uint32_t)r4 << 2)); /* 0x23f38: add.w r9, r0, r4, lsl #2 */
    s30 = *(float *)(r9 + (0)); /* 0x23f3c: vldr s30, [r9] */
    *(float *)(r5 + (24)) = s0; /* 0x23f40: vstr s0, [r5, #24] */
    s0 = *(float *)(r5 + (8)); /* 0x23f44: vldr s0, [r5, #8] */
    s0 = (s0 + s24); /* 0x23f48: vadd.f32 s0, s0, s24 */
    *(float *)(r5 + (8)) = s0; /* 0x23f4c: vstr s0, [r5, #8] */
    s1 = *(float *)(r5 + (40)); /* 0x23f50: vldr s1, [r5, #40] */
    s31 = (s18 / s0); /* 0x23f54: vdiv.f32 s31, s18, s0 */
    s1 = (s1 + s23); /* 0x23f58: vadd.f32 s1, s1, s23 */
    s0 = (s0 * s27); /* 0x23f5c: vmul.f32 s0, s0, s27 */
    *(float *)(r5 + (40)) = s1; /* 0x23f60: vstr s1, [r5, #40] */
    s1 = *(float *)(r5 + (48)); /* 0x23f64: vldr s1, [r5, #48] */
    s1 = (s1 + s22); /* 0x23f68: vadd.f32 s1, s1, s22 */
    *(float *)(r5 + (48)) = s1; /* 0x23f6c: vstr s1, [r5, #48] */
    s1 = *(float *)(r5 + (0)); /* 0x23f70: vldr s1, [r5] */
    s1 = (float)(int32_t)to_bits(s1); /* 0x23f74: vcvt.f32.s32 s1, s1 */
    s0 = (s0 * s1); /* 0x23f78: vmul.f32 s0, s0, s1 */
    s0 = stock_lfo(s0, false); /* 0x23f7c: bl 0x239ec */
    r0 = *(AliasWord *)(r5 + (0)); /* 0x23f80: ldr r0, [r5] */
    s4 = -(s0); /* 0x23f82: vneg.f32 s4, s0 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x23f86: adds r0, r0, #0x1 */
    *(AliasWord *)(r5 + (0)) = r0; /* 0x23f88: str r0, [r5] */
    s1 = from_bits(r0); /* 0x23f8a: vmov s1, r0 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x23f8e: vcvt.f32.s32 s1, s1 */
    fn = (s1 < s31); fz = (s1 == s31); fv = (s1 != s1 || s31 != s31); fc = !fn; /* 0x23f92: vcmpe.f32 s1, s31 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f96: vmrs APSR_nzcv, fpscr */
    ; /* 0x23f9a: it ge */
    if (n == v) { *(AliasWord *)(r5 + (0)) = r7; } /* 0x23f9c: strge r7, [r5] */
    s2 = s20; /* 0x23f9e: vmov.f32 s2, s20 */
    s1 = *(float *)(r5 + (24)); /* 0x23fa2: vldr s1, [r5, #24] */
    s3 = s21; /* 0x23fa6: vmov.f32 s3, s21 */
    s7 = *(float *)(r5 + (12)); /* 0x23faa: vldr s7, [r5, #12] */
    s5 = *(float *)(r5 + (48)); /* 0x23fae: vldr s5, [r5, #48] */
    s3 = s3 + (s1 * s29); /* 0x23fb2: vmla.f32 s3, s1, s29 */
    s1 = s30; /* 0x23fb6: vmov.f32 s1, s30 */
    s8 = *(float *)(r5 + (40)); /* 0x23fba: vldr s8, [r5, #40] */
    s1 = s1 + (s7 * s5); /* 0x23fbe: vmla.f32 s1, s7, s5 */
    s6 = *(float *)(r5 + (16)); /* 0x23fc2: vldr s6, [r5, #16] */
    s7 = (s0 + s18); /* 0x23fc6: vadd.f32 s7, s0, s18 */
    s4 = (s4 + s18); /* 0x23fca: vadd.f32 s4, s4, s18 */
    s0 = s30; /* 0x23fce: vmov.f32 s0, s30 */
    s2 = s2 + (s8 * s28); /* 0x23fd2: vmla.f32 s2, s8, s28 */
    s0 = s0 + (s6 * s5); /* 0x23fd6: vmla.f32 s0, s6, s5 */
    s5 = (s7 * s19); /* 0x23fda: vmul.f32 s5, s7, s19 */
    s6 = (s4 * s19); /* 0x23fde: vmul.f32 s6, s4, s19 */
    fn = (s1 < s16); fz = (s1 == s16); fv = (s1 != s1 || s16 != s16); fc = !fn; /* 0x23fe2: vcmpe.f32 s1, s16 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fe6: vmrs APSR_nzcv, fpscr */
    s4 = s2; /* 0x23fea: vmov.f32 s4, s2 */
    s2 = s2 + (s3 * s6); /* 0x23fee: vmla.f32 s2, s3, s6 */
    s4 = s4 + (s3 * s5); /* 0x23ff2: vmla.f32 s4, s3, s5 */
    if (!z && n == v) { goto L24298; } /* 0x23ff6: bgt.w 0x24298 */
    ; /* 0x23ffa: nop  */
L23ffc: fn = (s1 < s17); fz = (s1 == s17); fv = (s1 != s1 || s17 != s17); fc = !fn; /* 0x23ffc: vcmpe.f32 s1, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24000: vmrs APSR_nzcv, fpscr */
    if (!c) { goto L242a0; } /* 0x24004: blo.w 0x242a0 */
L24008: s3 = s16; /* 0x24008: vmov.f32 s3, s16 */
    fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x2400c: vcmpe.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24010: vmrs APSR_nzcv, fpscr */
    if (!z && n == v) { goto L242a8; } /* 0x24014: bgt.w 0x242a8 */
L24018: fn = (s0 < s17); fz = (s0 == s17); fv = (s0 != s0 || s17 != s17); fc = !fn; /* 0x24018: vcmpe.f32 s0, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2401c: vmrs APSR_nzcv, fpscr */
    if (!c) { goto L242b0; } /* 0x24020: blo.w 0x242b0 */
L24024: s3 = from_bits((uint32_t)truncate_signed(s4)); /* 0x24024: vcvt.s32.f32 s3, s4 */
    r2 = *(AliasWord *)(r6 + (0)); /* 0x24028: ldr r2, [r6] */
    r0 = (uintptr_t)((uint8_t *)state + 84); /* 0x2402a: ldr r0, [pc, #0x220] */
    r1 = to_bits(s3); /* 0x2402c: vmov r1, s3 */
    r3 = r0 + (((uint32_t)r2 << 2)); /* 0x24030: add.w r3, r0, r2, lsl #2 */
    flags_add(r2, 0x1, &n, &z, &c, &v); r2 = r2 + (0x1); /* 0x24034: adds r2, r2, #0x1 */
    s3 = from_bits(r1); /* 0x24036: vmov s3, r1 */
    *(float *)(r3 + (0)) = s1; /* 0x2403a: vstr s1, [r3] */
    flags_sub(r2, 0xf9, &n, &z, &c, &v); /* 0x2403e: cmp r2, #0xf9 */
    *(AliasWord *)(r6 + (0)) = r2; /* 0x24040: str r2, [r6] */
    s3 = (float)(int32_t)to_bits(s3); /* 0x24042: vcvt.f32.s32 s3, s3 */
    s3 = (s4 - s3); /* 0x24046: vsub.f32 s3, s4, s3 */
    ; /* 0x2404a: it gt */
    if (!z && n == v) { *(AliasWord *)(r6 + (0)) = r7; } /* 0x2404c: strgt r7, [r6] */
    r2 = (uintptr_t)((uint8_t *)state + 68); /* 0x2404e: ldr r2, [pc, #0x200] */
    r3 = *(AliasWord *)(r6 + (0)); /* 0x24050: ldr r3, [r6] */
    flags_sub(r3, r1, &n, &z, &c, &v); r1 = r3 - (r1); /* 0x24052: subs r1, r3, r1 */
    *(AliasWord *)(r2 + (0)) = r1; /* 0x24054: str r1, [r2] */
    ; /* 0x24056: itt mi */
    if (n) { r1 = r1 + (0xfa); } /* 0x24058: addmi r1, #0xfa */
    if (n) { *(AliasWord *)(r2 + (0)) = r1; } /* 0x2405a: strmi r1, [r2] */
    r3 = r0 + (((uint32_t)r1 << 2)); /* 0x2405c: add.w r3, r0, r1, lsl #2 */
    flags_sub(r1, 0x1, &n, &z, &c, &v); r1 = r1 - (0x1); /* 0x24060: subs r1, r1, #0x1 */
    s4 = *(float *)(r3 + (0)); /* 0x24062: vldr s4, [r3] */
    *(AliasWord *)(r2 + (0)) = r1; /* 0x24066: str r1, [r2] */
    ; /* 0x24068: itt mi */
    if (n) { r1 = r1 + (0xfa); } /* 0x2406a: addmi r1, #0xfa */
    if (n) { *(AliasWord *)(r2 + (0)) = r1; } /* 0x2406c: strmi r1, [r2] */
    r0 = r0 + (((uint32_t)r1 << 2)); /* 0x2406e: add.w r0, r0, r1, lsl #2 */
    s5 = (s18 - s3); /* 0x24072: vsub.f32 s5, s18, s3 */
    s1 = *(float *)(r0 + (0)); /* 0x24076: vldr s1, [r0] */
    s3 = (s1 * s3); /* 0x2407a: vmul.f32 s3, s1, s3 */
    s1 = s0; /* 0x2407e: vmov.f32 s1, s0 */
    s0 = from_bits((uint32_t)truncate_signed(s2)); /* 0x24082: vcvt.s32.f32 s0, s2 */
    s3 = s3 + (s4 * s5); /* 0x24086: vmla.f32 s3, s4, s5 */
    r0 = to_bits(s0); /* 0x2408a: vmov r0, s0 */
    s0 = from_bits(r0); /* 0x2408e: vmov s0, r0 */
    *(float *)(r5 + (12)) = s3; /* 0x24092: vstr s3, [r5, #12] */
    r1 = *(AliasWord *)(r6 + (0x4)); /* 0x24096: ldr r1, [r6, #0x4] */
    s0 = (float)(int32_t)to_bits(s0); /* 0x24098: vcvt.f32.s32 s0, s0 */
    r3 = r8 + (((uint32_t)r1 << 2)); /* 0x2409c: add.w r3, r8, r1, lsl #2 */
    flags_add(r1, 0x1, &n, &z, &c, &v); r1 = r1 + (0x1); /* 0x240a0: adds r1, r1, #0x1 */
    s2 = (s2 - s0); /* 0x240a2: vsub.f32 s2, s2, s0 */
    *(float *)(r3 + (0)) = s1; /* 0x240a6: vstr s1, [r3] */
    flags_sub(r1, 0xf9, &n, &z, &c, &v); /* 0x240aa: cmp r1, #0xf9 */
    *(AliasWord *)(r6 + (0x4)) = r1; /* 0x240ac: str r1, [r6, #0x4] */
    ; /* 0x240ae: it gt */
    if (!z && n == v) { *(AliasWord *)(r6 + (0x4)) = r7; } /* 0x240b0: strgt r7, [r6, #0x4] */
    r1 = *(AliasWord *)(r6 + (0x4)); /* 0x240b2: ldr r1, [r6, #0x4] */
    flags_sub(r1, r0, &n, &z, &c, &v); r0 = r1 - (r0); /* 0x240b4: subs r0, r1, r0 */
    *(AliasWord *)(r2 + (0x4)) = r0; /* 0x240b6: str r0, [r2, #0x4] */
    ; /* 0x240b8: itt mi */
    if (n) { r0 = r0 + (0xfa); } /* 0x240ba: addmi r0, #0xfa */
    if (n) { *(AliasWord *)(r2 + (0x4)) = r0; } /* 0x240bc: strmi r0, [r2, #0x4] */
    r1 = r8 + (((uint32_t)r0 << 2)); /* 0x240be: add.w r1, r8, r0, lsl #2 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); r0 = r0 - (0x1); /* 0x240c2: subs r0, r0, #0x1 */
    s0 = *(float *)(r1 + (0)); /* 0x240c4: vldr s0, [r1] */
    *(AliasWord *)(r2 + (0x4)) = r0; /* 0x240c8: str r0, [r2, #0x4] */
    ; /* 0x240ca: itt mi */
    if (n) { r0 = r0 + (0xfa); } /* 0x240cc: addmi r0, #0xfa */
    if (n) { *(AliasWord *)(r2 + (0x4)) = r0; } /* 0x240ce: strmi r0, [r2, #0x4] */
    r0 = r8 + (((uint32_t)r0 << 2)); /* 0x240d0: add.w r0, r8, r0, lsl #2 */
    s4 = (s18 - s2); /* 0x240d4: vsub.f32 s4, s18, s2 */
    s1 = *(float *)(r0 + (0)); /* 0x240d8: vldr s1, [r0] */
    s2 = (s1 * s2); /* 0x240dc: vmul.f32 s2, s1, s2 */
    s2 = s2 + (s0 * s4); /* 0x240e0: vmla.f32 s2, s0, s4 */
    s4 = 0x1.6666660000000p-1f; /* 0x240e4: vldr s4, [pc, #364] */
    s0 = (s30 * s26); /* 0x240e8: vmul.f32 s0, s30, s26 */
    r1 = (uintptr_t)((uint8_t *)state + 2096); /* 0x240ec: ldr r1, [pc, #0x168] */
    lr = (uintptr_t)((uint8_t *)state + 76); /* 0x240ee: ldr.w lr, [pc, #0x16c] */
    *(float *)(r5 + (16)) = s2; /* 0x240f2: vstr s2, [r5, #16] */
    s1 = s0; /* 0x240f6: vmov.f32 s1, s0 */
    s0 = s0 + (s3 * s4); /* 0x240fa: vmla.f32 s0, s3, s4 */
    r12 = r1 - (0xc); /* 0x240fe: sub.w r12, r1, #0xc */
    s1 = s1 + (s2 * s4); /* 0x24102: vmla.f32 s1, s2, s4 */
    r2 = r1 + (0xc); /* 0x24106: add.w r2, r1, #0xc */
    r3 = r1 + (0x18); /* 0x2410a: add.w r3, r1, #0x18 */
    *(float *)(r1 + (0)) = s0; /* 0x2410e: vstr s0, [r1] */
    s9 = *(float *)(r12 + (0)); /* 0x24112: vldr s9, [r12] */
    s8 = *(float *)(r1 + (4)); /* 0x24116: vldr s8, [r1, #4] */
    s7 = *(float *)(r12 + (4)); /* 0x2411a: vldr s7, [r12, #4] */
    s2 = (s0 * s9); /* 0x2411e: vmul.f32 s2, s0, s9 */
    s10 = *(float *)(r1 + (8)); /* 0x24122: vldr s10, [r1, #8] */
    s6 = *(float *)(r12 + (8)); /* 0x24126: vldr s6, [r12, #8] */
    s5 = *(float *)(r2 + (4)); /* 0x2412a: vldr s5, [r2, #4] */
    s2 = s2 + (s8 * s7); /* 0x2412e: vmla.f32 s2, s8, s7 */
    s4 = *(float *)(lr + (0)); /* 0x24132: vldr s4, [lr] */
    s11 = *(float *)(r2 + (8)); /* 0x24136: vldr s11, [r2, #8] */
    s3 = *(float *)(lr + (4)); /* 0x2413a: vldr s3, [lr, #4] */
    r0 = r1 + (0x24); /* 0x2413e: add.w r0, r1, #0x24 */
    s2 = s2 + (s10 * s6); /* 0x24142: vmla.f32 s2, s10, s6 */
    s2 = s2 - (s5 * s4); /* 0x24146: vmls.f32 s2, s5, s4 */
    s2 = s2 - (s11 * s3); /* 0x2414a: vmls.f32 s2, s11, s3 */
    *(float *)(r2 + (0)) = s2; /* 0x2414e: vstr s2, [r2] */
    *(float *)(r1 + (8)) = s8; /* 0x24152: vstr s8, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x24156: vstr s0, [r1, #4] */
    *(float *)(r2 + (8)) = s5; /* 0x2415a: vstr s5, [r2, #8] */
    *(float *)(r2 + (4)) = s2; /* 0x2415e: vstr s2, [r2, #4] */
    *(float *)(r3 + (0)) = s1; /* 0x24162: vstr s1, [r3] */
    s0 = (s1 * s9); /* 0x24166: vmul.f32 s0, s1, s9 */
    s8 = *(float *)(r3 + (4)); /* 0x2416a: vldr s8, [r3, #4] */
    s10 = *(float *)(r3 + (8)); /* 0x2416e: vldr s10, [r3, #8] */
    s5 = *(float *)(r0 + (4)); /* 0x24172: vldr s5, [r0, #4] */
    s0 = s0 + (s8 * s7); /* 0x24176: vmla.f32 s0, s8, s7 */
    s9 = *(float *)(r0 + (8)); /* 0x2417a: vldr s9, [r0, #8] */
    s0 = s0 + (s10 * s6); /* 0x2417e: vmla.f32 s0, s10, s6 */
    s0 = s0 - (s5 * s4); /* 0x24182: vmls.f32 s0, s5, s4 */
    s0 = s0 - (s9 * s3); /* 0x24186: vmls.f32 s0, s9, s3 */
    *(float *)(r0 + (0)) = s0; /* 0x2418a: vstr s0, [r0] */
    *(float *)(r3 + (8)) = s8; /* 0x2418e: vstr s8, [r3, #8] */
    *(float *)(r3 + (4)) = s1; /* 0x24192: vstr s1, [r3, #4] */
    *(float *)(r0 + (8)) = s5; /* 0x24196: vstr s5, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x2419a: vstr s0, [r0, #4] */
    *(float *)(r9 + (0)) = s2; /* 0x2419e: vstr s2, [r9] */
    s0 = *(float *)(r0 + (0)); /* 0x241a2: vldr s0, [r0] */
    *(float *)(r9 + (4)) = s0; /* 0x241a6: vstr s0, [r9, #4] */
L241aa: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x241aa: adds r4, r4, #0x2 */
    flags_sub(r4, r10, &n, &z, &c, &v); /* 0x241ac: cmp r4, r10 */
    if (n != v) { goto L23f24; } /* 0x241ae: blt.w 0x23f24 */
    ; /* 0x241b2: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x241b8: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
L241bc: flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x241bc: cmp r0, #0x0 */
    ; /* 0x241be: it eq */
    if (z) { s0 = 4.000000e+00f; } /* 0x241c0: vmoveq.f32 s0, #4.000000e+00 */
    if (z) { goto L2427e; } /* 0x241c4: beq 0x2427e */
    flags_sub(r0, 0x1, &n, &z, &c, &v); /* 0x241c6: cmp r0, #0x1 */
    ; /* 0x241c8: it eq */
    if (z) { s0 = 2.000000e+00f; } /* 0x241ca: vmoveq.f32 s0, #2.000000e+00 */
    if (z) { goto L2427e; } /* 0x241ce: beq 0x2427e */
    flags_sub(r0, 0x2, &n, &z, &c, &v); /* 0x241d0: cmp r0, #0x2 */
    ; /* 0x241d2: it eq */
    if (z) { s0 = 3.000000e+00f; } /* 0x241d4: vmoveq.f32 s0, #3.000000e+00 */
    if (z) { goto L2427e; } /* 0x241d8: beq 0x2427e */
    flags_sub(r0, 0x3, &n, &z, &c, &v); /* 0x241da: cmp r0, #0x3 */
    ; /* 0x241dc: it eq */
    if (z) { s0 = 0x1.5555540000000p+0f; } /* 0x241de: vldreq s0, [pc, #128] */
    if (z) { goto L2427e; } /* 0x241e2: beq 0x2427e */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x241e4: cmp r0, #0x4 */
    if (z) { goto L2427a; } /* 0x241e6: beq 0x2427a */
    flags_sub(r0, 0x5, &n, &z, &c, &v); /* 0x241e8: cmp r0, #0x5 */
    ; /* 0x241ea: it eq */
    if (z) { s0 = 1.500000e+00f; } /* 0x241ec: vmoveq.f32 s0, #1.500000e+00 */
    if (z) { goto L2427e; } /* 0x241f0: beq 0x2427e */
    flags_sub(r0, 0x6, &n, &z, &c, &v); /* 0x241f2: cmp r0, #0x6 */
    ; /* 0x241f4: it eq */
    if (z) { s0 = 0x1.5555560000000p-1f; } /* 0x241f6: vldreq s0, [pc, #108] */
    if (z) { goto L2427e; } /* 0x241fa: beq 0x2427e */
    flags_sub(r0, 0x7, &n, &z, &c, &v); /* 0x241fc: cmp r0, #0x7 */
    ; /* 0x241fe: it eq */
    if (z) { s0 = s19; } /* 0x24200: vmoveq.f32 s0, s19 */
    if (z) { goto L2427e; } /* 0x24204: beq 0x2427e */
    flags_sub(r0, 0x8, &n, &z, &c, &v); /* 0x24206: cmp r0, #0x8 */
    ; /* 0x24208: it eq */
    if (z) { s0 = 7.500000e-01f; } /* 0x2420a: vmoveq.f32 s0, #7.500000e-01 */
    if (z) { goto L2427e; } /* 0x2420e: beq 0x2427e */
    flags_sub(r0, 0x9, &n, &z, &c, &v); /* 0x24210: cmp r0, #0x9 */
    goto L24268; /* 0x24212: b 0x24268 */
L24268: ; /* 0x24268: it eq */
    if (z) { s0 = 0x1.5555540000000p-2f; } /* 0x2426a: vldreq s0, [pc, #76] */
    if (z) { goto L2427e; } /* 0x2426e: beq 0x2427e */
    flags_sub(r0, 0xa, &n, &z, &c, &v); /* 0x24270: cmp r0, #0xa */
    ; /* 0x24272: it eq */
    if (z) { s0 = 2.500000e-01f; } /* 0x24274: vmoveq.f32 s0, #2.500000e-01 */
    if (z) { goto L2427e; } /* 0x24278: beq 0x2427e */
L2427a: s0 = s18; /* 0x2427a: vmov.f32 s0, s18 */
L2427e: s1 = from_bits(r2); /* 0x2427e: vmov s1, r2 */
    s5 = 0x1.60cccc0000000p+5f; /* 0x24282: vldr s5, [pc, #56] */
    s1 = (float)to_bits(s1); /* 0x24286: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s5); /* 0x2428a: vmul.f32 s1, s1, s5 */
    s1 = (s1 * s0); /* 0x2428e: vmul.f32 s1, s1, s0 */
    s0 = (s18 / s1); /* 0x24292: vdiv.f32 s0, s18, s1 */
    goto L23eb4; /* 0x24296: b 0x23eb4 */
L24298: s1 = s16; /* 0x24298: vmov.f32 s1, s16 */
    goto L23ffc; /* 0x2429c: b 0x23ffc */
L242a0: s1 = s17; /* 0x242a0: vmov.f32 s1, s17 */
    goto L24008; /* 0x242a4: b 0x24008 */
L242a8: s0 = s16; /* 0x242a8: vmov.f32 s0, s16 */
    goto L24018; /* 0x242ac: b 0x24018 */
L242b0: s0 = s17; /* 0x242b0: vmov.f32 s0, s17 */
    goto L24024; /* 0x242b4: b 0x24024 */
}

AMPERO_EFFECT(init, process);
