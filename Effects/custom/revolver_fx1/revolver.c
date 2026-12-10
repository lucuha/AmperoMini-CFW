/* C transcription of Revolver. Stock FX1 SHA-256: 164ecca56f0584f7028bf88b7702534443326c2166d872366c933d10a1b92dc4 */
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
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r3 = 0;
    float s0 = 0, s1 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    r1 = *(uint16_t *)(r0 + (0)); /* 0x23c50: ldrh r1, [r0] */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23c52: ldr r2, [pc, #0xd0] */
    s0 = from_bits(r1); /* 0x23c54: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23c58: ldr r1, [pc, #0xcc] */
    s1 = *(float *)(r2 + (0)); /* 0x23c5a: vldr s1, [r2] */
    s0 = (float)to_bits(s0); /* 0x23c5e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23c62: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (16)) = s0; /* 0x23c66: vstr s0, [r1, #16] */
    r3 = *(uint16_t *)(r0 + (0x2)); /* 0x23c6a: ldrh r3, [r0, #0x2] */
    s0 = from_bits(r3); /* 0x23c6c: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x23c70: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (24)) = s0; /* 0x23c74: vstr s0, [r1, #24] */
    r3 = *(uint16_t *)(r0 + (0x4)); /* 0x23c78: ldrh r3, [r0, #0x4] */
    s0 = from_bits(r3); /* 0x23c7a: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x23c7e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23c82: vmul.f32 s0, s0, s1 */
    s1 = 0x0.0p+0f; /* 0x23c86: vldr s1, [pc, #164] */
    *(float *)(r1 + (32)) = s0; /* 0x23c8a: vstr s0, [r1, #32] */
    r2 = *(uint16_t *)(r0 + (0x6)); /* 0x23c8e: ldrh r2, [r0, #0x6] */
    s0 = from_bits(r2); /* 0x23c90: vmov s0, r2 */
    r2 = 0x0; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x23c94: movs r2, #0x0 */
    s0 = (float)to_bits(s0); /* 0x23c96: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (40)) = s0; /* 0x23c9a: vstr s0, [r1, #40] */
    r0 = *(uint16_t *)(r0 + (0x8)); /* 0x23c9e: ldrh r0, [r0, #0x8] */
    s0 = from_bits(r0); /* 0x23ca0: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x23ca4: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (48)) = s0; /* 0x23ca8: vstr s0, [r1, #48] */
    *(AliasWord *)(r1 + (0)) = r2; /* 0x23cac: str r2, [r1] */
    *(float *)(r1 + (8)) = s1; /* 0x23cae: vstr s1, [r1, #8] */
    *(AliasWord *)(r1 + (0x44)) = r2; /* 0x23cb2: str r2, [r1, #0x44] */
    *(AliasWord *)(r1 + (0x48)) = r2; /* 0x23cb4: str r2, [r1, #0x48] */
    *(AliasWord *)(r1 + (0x4c)) = r2; /* 0x23cb6: str r2, [r1, #0x4c] */
    *(AliasWord *)(r1 + (0x50)) = r2; /* 0x23cb8: str r2, [r1, #0x50] */
    *(AliasWord *)(r1 + (0x64)) = r2; /* 0x23cba: str r2, [r1, #0x64] */
    *(AliasWord *)(r1 + (0x68)) = r2; /* 0x23cbc: str r2, [r1, #0x68] */
    *(AliasWord *)(r1 + (0x6c)) = r2; /* 0x23cbe: str r2, [r1, #0x6c] */
    *(AliasWord *)(r1 + (0x70)) = r2; /* 0x23cc0: str r2, [r1, #0x70] */
    *(AliasWord *)(r1 + (0x84)) = r2; /* 0x23cc2: str.w r2, [r1, #0x84] */
    *(AliasWord *)(r1 + (0x88)) = r2; /* 0x23cc6: str.w r2, [r1, #0x88] */
    *(AliasWord *)(r1 + (0x8c)) = r2; /* 0x23cca: str.w r2, [r1, #0x8c] */
    *(AliasWord *)(r1 + (0x90)) = r2; /* 0x23cce: str.w r2, [r1, #0x90] */
    *(AliasWord *)(r1 + (0xa4)) = r2; /* 0x23cd2: str.w r2, [r1, #0xa4] */
    *(AliasWord *)(r1 + (0xa8)) = r2; /* 0x23cd6: str.w r2, [r1, #0xa8] */
    *(AliasWord *)(r1 + (0xac)) = r2; /* 0x23cda: str.w r2, [r1, #0xac] */
    *(AliasWord *)(r1 + (0xb0)) = r2; /* 0x23cde: str.w r2, [r1, #0xb0] */
    *(AliasWord *)(r1 + (0xc4)) = r2; /* 0x23ce2: str.w r2, [r1, #0xc4] */
    *(AliasWord *)(r1 + (0xc8)) = r2; /* 0x23ce6: str.w r2, [r1, #0xc8] */
    *(AliasWord *)(r1 + (0xcc)) = r2; /* 0x23cea: str.w r2, [r1, #0xcc] */
    *(AliasWord *)(r1 + (0xd0)) = r2; /* 0x23cee: str.w r2, [r1, #0xd0] */
    *(AliasWord *)(r1 + (0xe4)) = r2; /* 0x23cf2: str.w r2, [r1, #0xe4] */
    *(AliasWord *)(r1 + (0xe8)) = r2; /* 0x23cf6: str.w r2, [r1, #0xe8] */
    *(AliasWord *)(r1 + (0xec)) = r2; /* 0x23cfa: str.w r2, [r1, #0xec] */
    *(AliasWord *)(r1 + (0xf0)) = r2; /* 0x23cfe: str.w r2, [r1, #0xf0] */
    *(AliasWord *)(r1 + (0x104)) = r2; /* 0x23d02: str.w r2, [r1, #0x104] */
    *(AliasWord *)(r1 + (0x108)) = r2; /* 0x23d06: str.w r2, [r1, #0x108] */
    *(AliasWord *)(r1 + (0x10c)) = r2; /* 0x23d0a: str.w r2, [r1, #0x10c] */
    *(AliasWord *)(r1 + (0x110)) = r2; /* 0x23d0e: str.w r2, [r1, #0x110] */
    *(AliasWord *)(r1 + (0x124)) = r2; /* 0x23d12: str.w r2, [r1, #0x124] */
    *(AliasWord *)(r1 + (0x128)) = r2; /* 0x23d16: str.w r2, [r1, #0x128] */
    *(AliasWord *)(r1 + (0x12c)) = r2; /* 0x23d1a: str.w r2, [r1, #0x12c] */
    *(AliasWord *)(r1 + (0x130)) = r2; /* 0x23d1e: str.w r2, [r1, #0x130] */
    return; /* 0x23d22: bx lr */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    float scratch[11];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23d30: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r7 = r1; /* 0x23d34: mov r7, r1 */
    ; /* 0x23d36: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r8 = (uintptr_t)on; r3 = (uintptr_t)tap;
    r1 = *(uint16_t *)(r2 + (0)); /* 0x23d40: ldrh r1, [r2] */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23d42: ldr r0, [pc, #0x3f8] */
    r5 = 0x0; z = (r5 == 0); n = ((int32_t)r5 < 0); /* 0x23d44: movs r5, #0x0 */
    s0 = from_bits(r1); /* 0x23d46: vmov s0, r1 */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x23d4a: ldr r4, [pc, #0x3f4] */
    s1 = *(float *)(r0 + (0)); /* 0x23d4c: vldr s1, [r0] */
    s0 = (float)to_bits(s0); /* 0x23d50: vcvt.f32.u32 s0, s0 */
    s2 = (s0 * s1); /* 0x23d54: vmul.f32 s2, s0, s1 */
    *(float *)(r4 + (12)) = s2; /* 0x23d58: vstr s2, [r4, #12] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x23d5c: ldrh r1, [r2, #0x2] */
    s0 = from_bits(r1); /* 0x23d5e: vmov s0, r1 */
    s1 = (float)to_bits(s0); /* 0x23d62: vcvt.f32.u32 s1, s0 */
    *(float *)(r4 + (20)) = s1; /* 0x23d66: vstr s1, [r4, #20] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x23d6a: ldrh r1, [r2, #0x4] */
    s3 = *(float *)(r0 + (0)); /* 0x23d6c: vldr s3, [r0] */
    s0 = from_bits(r1); /* 0x23d70: vmov s0, r1 */
    s1 = from_bits((uint32_t)truncate_signed(s1)); /* 0x23d74: vcvt.s32.f32 s1, s1 */
    s0 = (float)to_bits(s0); /* 0x23d78: vcvt.f32.u32 s0, s0 */
    s3 = (s0 * s3); /* 0x23d7c: vmul.f32 s3, s0, s3 */
    *(float *)(r4 + (28)) = s3; /* 0x23d80: vstr s3, [r4, #28] */
    r0 = *(uint16_t *)(r2 + (0x6)); /* 0x23d84: ldrh r0, [r2, #0x6] */
    s0 = from_bits(r0); /* 0x23d86: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x23d8a: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (36)) = s0; /* 0x23d8e: vstr s0, [r4, #36] */
    r0 = *(uint16_t *)(r2 + (0x8)); /* 0x23d92: ldrh r0, [r2, #0x8] */
    s0 = from_bits(r0); /* 0x23d94: vmov s0, r0 */
    r0 = to_bits(s1); /* 0x23d98: vmov r0, s1 */
    s0 = (float)to_bits(s0); /* 0x23d9c: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (44)) = s0; /* 0x23da0: vstr s0, [r4, #44] */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x23da4: vcvt.s32.f32 s0, s0 */
    r1 = *(uint16_t *)(r3 + (0)); /* 0x23da8: ldrh r1, [r3] */
    r2 = to_bits(s0); /* 0x23daa: vmov r2, s0 */
    flags_sub(r2, 0x1, &n, &z, &c, &v); /* 0x23dae: cmp r2, #0x1 */
    if (z) { goto L24226; } /* 0x23db0: beq.w 0x24226 */
    r1 = (uintptr_t)((const uint8_t *)rate_curve + 0); /* 0x23db4: ldr r1, [pc, #0x38c] */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x23db6: add.w r0, r1, r0, lsl #2 */
    s4 = 0x1.d6cb720000000p-13f; /* 0x23dba: vldr s4, [pc, #908] */
    s0 = 0x1.305a240000000p-19f; /* 0x23dbe: vldr s0, [pc, #908] */
    s1 = *(float *)(r0 + (0)); /* 0x23dc2: vldr s1, [r0] */
    s0 = s0 + (s1 * s4); /* 0x23dc6: vmla.f32 s0, s1, s4 */
L23dca: flags_sub(r7, 0x0, &n, &z, &c, &v); /* 0x23dca: cmp r7, #0x0 */
    s1 = 0x1.db8cda0000000p-13f; /* 0x23dcc: vldr s1, [pc, #896] */
    *(float *)(r4 + (4)) = s0; /* 0x23dd0: vstr s0, [r4, #4] */
    s6 = *(float *)(r4 + (16)); /* 0x23dd4: vldr s6, [r4, #16] */
    s5 = *(float *)(r4 + (8)); /* 0x23dd8: vldr s5, [r4, #8] */
    s4 = *(float *)(r4 + (32)); /* 0x23ddc: vldr s4, [r4, #32] */
    s2 = (s2 - s6); /* 0x23de0: vsub.f32 s2, s2, s6 */
    s5 = (s0 - s5); /* 0x23de4: vsub.f32 s5, s0, s5 */
    s3 = (s3 - s4); /* 0x23de8: vsub.f32 s3, s3, s4 */
    s0 = (s2 * s1); /* 0x23dec: vmul.f32 s0, s2, s1 */
    *(float *)(sp + (36)) = s0; /* 0x23df0: vstr s0, [sp, #36] */
    s0 = (s5 * s1); /* 0x23df4: vmul.f32 s0, s5, s1 */
    *(float *)(sp + (32)) = s0; /* 0x23df8: vstr s0, [sp, #32] */
    s0 = (s3 * s1); /* 0x23dfc: vmul.f32 s0, s3, s1 */
    *(float *)(sp + (28)) = s0; /* 0x23e00: vstr s0, [sp, #28] */
    ; /* 0x23e04: itttt le */
    ; /* 0x23e08: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x23e0e: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    ; /* 0x23e12: nop  */
L23e14: r0 = *(uint8_t *)(r8 + (0)); /* 0x23e14: ldrb.w r0, [r8] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23e18: cmp r0, #0x0 */
    if (z) { goto L2449a; } /* 0x23e1a: beq.w 0x2449a */
    s1 = *(float *)(r4 + (16)); /* 0x23e1e: vldr s1, [r4, #16] */
    s0 = *(float *)(sp + (36)); /* 0x23e22: vldr s0, [sp, #36] */
    r0 = (uintptr_t)data;
    s18 = 1.000000e+00f; /* 0x23e28: vmov.f32 s18, #1.000000e+00 */
    s0 = (s1 + s0); /* 0x23e2c: vadd.f32 s0, s1, s0 */
    r6 = r0 + (((uint32_t)r5 << 2)); /* 0x23e30: add.w r6, r0, r5, lsl #2 */
    s16 = *(float *)(r6 + (0)); /* 0x23e34: vldr s16, [r6] */
    *(float *)(r4 + (16)) = s0; /* 0x23e38: vstr s0, [r4, #16] */
    s1 = *(float *)(r4 + (8)); /* 0x23e3c: vldr s1, [r4, #8] */
    s0 = *(float *)(sp + (32)); /* 0x23e40: vldr s0, [sp, #32] */
    s0 = (s1 + s0); /* 0x23e44: vadd.f32 s0, s1, s0 */
    *(float *)(r4 + (8)) = s0; /* 0x23e48: vstr s0, [r4, #8] */
    s26 = (s18 / s0); /* 0x23e4c: vdiv.f32 s26, s18, s0 */
    s2 = *(float *)(r4 + (32)); /* 0x23e50: vldr s2, [r4, #32] */
    s1 = *(float *)(sp + (28)); /* 0x23e54: vldr s1, [sp, #28] */
    s1 = (s2 + s1); /* 0x23e58: vadd.f32 s1, s2, s1 */
    *(float *)(r4 + (32)) = s1; /* 0x23e5c: vstr s1, [r4, #32] */
    s29 = 0x1.921fb60000000p+2f; /* 0x23e60: vldr s29, [pc, #752] */
    s1 = *(float *)(r4 + (0)); /* 0x23e64: vldr s1, [r4] */
    s0 = (s0 * s29); /* 0x23e68: vmul.f32 s0, s0, s29 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x23e6c: vcvt.f32.s32 s1, s1 */
    s0 = (s0 * s1); /* 0x23e70: vmul.f32 s0, s0, s1 */
    s0 = stock_lfo(s0, true); /* 0x23e74: bl 0x23994 */
    s1 = 0x1.6666660000000p-1f; /* 0x23e78: vldr s1, [pc, #732] */
    s1 = (s0 * s1); /* 0x23e7c: vmul.f32 s1, s0, s1 */
    s17 = 0x0.0p+0f; /* 0x23e80: vldr s17, [pc, #728] */
    s0 = -(s1); /* 0x23e84: vneg.f32 s0, s1 */
    s20 = 0x1.acbfb20000000p-1f; /* 0x23e88: vldr s20, [pc, #724] */
    s21 = 0x1.09a0280000000p-3f; /* 0x23e8c: vldr s21, [pc, #724] */
    s23 = 0x1.921ff20000000p-1f; /* 0x23e90: vldr s23, [pc, #724] */
    s22 = 0x1.f03afc0000000p-3f; /* 0x23e94: vldr s22, [pc, #724] */
    s24 = 0x1.10cb2a0000000p-2f; /* 0x23e98: vldr s24, [pc, #724] */
    s19 = -1.000000e+00f; /* 0x23e9c: vmov.f32 s19, #-1.000000e+00 */
    s27 = 0x1.5c28f60000000p-2f; /* 0x23ea0: vldr s27, [pc, #720] */
    fn = (s17 < s1); fz = (s17 == s1); fv = (s17 != s17 || s1 != s1); fc = !fn; /* 0x23ea4: vcmpe.f32 s17, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23ea8: vmrs APSR_nzcv, fpscr */
    fn = (s17 < s1); fz = (s17 == s1); fv = (s17 != s17 || s1 != s1); fc = !fn; /* 0x23eac: vcmpe.f32 s17, s1 */
    s0 = (!z && n == v) ? s0 : s1; /* 0x23eb0: vselgt.f32 s0, s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23eb4: vmrs APSR_nzcv, fpscr */
    s2 = (s0 * s20); /* 0x23eb8: vmul.f32 s2, s0, s20 */
    s1 = (s0 * s0); /* 0x23ebc: vmul.f32 s1, s0, s0 */
    s4 = (s0 * s21); /* 0x23ec0: vmul.f32 s4, s0, s21 */
    s5 = (s0 * s23); /* 0x23ec4: vmul.f32 s5, s0, s23 */
    s2 = (s2 * s0); /* 0x23ec8: vmul.f32 s2, s2, s0 */
    s1 = (s1 * s0); /* 0x23ecc: vmul.f32 s1, s1, s0 */
    s3 = (!z && n == v) ? s19 : s18; /* 0x23ed0: vselgt.f32 s3, s19, s18 */
    s2 = (s2 * s0); /* 0x23ed4: vmul.f32 s2, s2, s0 */
    s1 = s1 + (s5 * s0); /* 0x23ed8: vmla.f32 s1, s5, s0 */
    s2 = s2 + (s4 * s0); /* 0x23edc: vmla.f32 s2, s4, s0 */
    s1 = s1 - (s0 * s24); /* 0x23ee0: vmls.f32 s1, s0, s24 */
    s2 = s2 + (s0 * s22); /* 0x23ee4: vmla.f32 s2, s0, s22 */
    s1 = (s1 + s27); /* 0x23ee8: vadd.f32 s1, s1, s27 */
    s2 = (s2 * s3); /* 0x23eec: vmul.f32 s2, s2, s3 */
    s0 = (s2 / s1); /* 0x23ef0: vdiv.f32 s0, s2, s1 */
    s28 = 0x1.3333340000000p-1f; /* 0x23ef4: vldr s28, [pc, #640] */
    s1 = *(float *)(r4 + (8)); /* 0x23ef8: vldr s1, [r4, #8] */
    s1 = (s1 * s29); /* 0x23efc: vmul.f32 s1, s1, s29 */
    s25 = (s0 + s28); /* 0x23f00: vadd.f32 s25, s0, s28 */
    s0 = *(float *)(r4 + (0)); /* 0x23f04: vldr s0, [r4] */
    s0 = (float)(int32_t)to_bits(s0); /* 0x23f08: vcvt.f32.s32 s0, s0 */
    s0 = (s1 * s0); /* 0x23f0c: vmul.f32 s0, s1, s0 */
    s0 = stock_lfo(s0, true); /* 0x23f10: bl 0x23994 */
    s1 = -0x1.6666660000000p-1f; /* 0x23f14: vldr s1, [pc, #612] */
    r0 = *(AliasWord *)(r4 + (0)); /* 0x23f18: ldr r0, [r4] */
    s1 = (s0 * s1); /* 0x23f1a: vmul.f32 s1, s0, s1 */
    r0 = r0 + (0x1); /* 0x23f1e: add.w r0, r0, #0x1 */
    *(AliasWord *)(r4 + (0)) = r0; /* 0x23f22: str r0, [r4] */
    fn = (s17 < s1); fz = (s17 == s1); fv = (s17 != s17 || s1 != s1); fc = !fn; /* 0x23f24: vcmpe.f32 s17, s1 */
    s0 = -(s1); /* 0x23f28: vneg.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f2c: vmrs APSR_nzcv, fpscr */
    fn = (s17 < s1); fz = (s17 == s1); fv = (s17 != s17 || s1 != s1); fc = !fn; /* 0x23f30: vcmpe.f32 s17, s1 */
    s0 = (!z && n == v) ? s0 : s1; /* 0x23f34: vselgt.f32 s0, s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f38: vmrs APSR_nzcv, fpscr */
    s2 = (s0 * s20); /* 0x23f3c: vmul.f32 s2, s0, s20 */
    s3 = (s0 * s0); /* 0x23f40: vmul.f32 s3, s0, s0 */
    s5 = (s0 * s21); /* 0x23f44: vmul.f32 s5, s0, s21 */
    s4 = (s0 * s23); /* 0x23f48: vmul.f32 s4, s0, s23 */
    s6 = (s2 * s0); /* 0x23f4c: vmul.f32 s6, s2, s0 */
    s2 = (s3 * s0); /* 0x23f50: vmul.f32 s2, s3, s0 */
    s1 = (!z && n == v) ? s19 : s18; /* 0x23f54: vselgt.f32 s1, s19, s18 */
    s3 = (s6 * s0); /* 0x23f58: vmul.f32 s3, s6, s0 */
    s2 = s2 + (s4 * s0); /* 0x23f5c: vmla.f32 s2, s4, s0 */
    s3 = s3 + (s5 * s0); /* 0x23f60: vmla.f32 s3, s5, s0 */
    s2 = s2 - (s0 * s24); /* 0x23f64: vmls.f32 s2, s0, s24 */
    s3 = s3 + (s0 * s22); /* 0x23f68: vmla.f32 s3, s0, s22 */
    s3 = (s3 * s1); /* 0x23f6c: vmul.f32 s3, s3, s1 */
    s1 = (s2 + s27); /* 0x23f70: vadd.f32 s1, s2, s27 */
    s0 = (s3 / s1); /* 0x23f74: vdiv.f32 s0, s3, s1 */
    s2 = (s0 + s28); /* 0x23f78: vadd.f32 s2, s0, s28 */
    s0 = from_bits(r0); /* 0x23f7c: vmov s0, r0 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x23f80: vcvt.f32.s32 s0, s0 */
    fn = (s0 < s26); fz = (s0 == s26); fv = (s0 != s0 || s26 != s26); fc = !fn; /* 0x23f84: vcmpe.f32 s0, s26 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f88: vmrs APSR_nzcv, fpscr */
    ; /* 0x23f8c: itt ge */
    if (n == v) { r0 = 0x0; } /* 0x23f8e: movge r0, #0x0 */
    if (n == v) { *(AliasWord *)(r4 + (0)) = r0; } /* 0x23f90: strge r0, [r4] */
    s22 = 0x1.3fd9340000000p-7f; /* 0x23f92: vldr s22, [pc, #492] */
    s0 = *(float *)(r4 + (16)); /* 0x23f96: vldr s0, [r4, #16] */
    s19 = 0x1.3fd9340000000p-7f; /* 0x23f9a: vldr s19, [pc, #484] */
    s4 = 0x1.5c23e20000000p-10f; /* 0x23f9e: vldr s4, [pc, #484] */
    s22 = s22 + (s25 * s0); /* 0x23fa2: vmla.f32 s22, s25, s0 */
    s28 = 0x1.7bca080000000p-14f; /* 0x23fa6: vldr s28, [pc, #480] */
    s18 = 0x1.5b36da0000000p-5f; /* 0x23faa: vldr s18, [pc, #480] */
    s1 = 0x1.15c57c0000000p-8f; /* 0x23fae: vldr s1, [pc, #480] */
    s19 = s19 + (s2 * s0); /* 0x23fb2: vmla.f32 s19, s2, s0 */
    s10 = 0x1.516d6a0000000p-11f; /* 0x23fb6: vldr s10, [pc, #476] */
    s7 = 0x1.516d6a0000000p-11f; /* 0x23fba: vldr s7, [pc, #472] */
    s5 = 0x1.91a6ce0000000p-5f; /* 0x23fbe: vldr s5, [pc, #472] */
    s6 = 0x1.88cde20000000p-5f; /* 0x23fc2: vldr s6, [pc, #472] */
    s8 = 0x1.91a6ce0000000p-5f; /* 0x23fc6: vldr s8, [pc, #464] */
    s9 = 0x1.88cde20000000p-5f; /* 0x23fca: vldr s9, [pc, #464] */
    s11 = 0x1.612bf80000000p-8f; /* 0x23fce: vldr s11, [pc, #464] */
    s12 = 0x1.1a64940000000p-8f; /* 0x23fd2: vldr s12, [pc, #464] */
    s3 = 0x1.612bf80000000p-8f; /* 0x23fd6: vldr s3, [pc, #456] */
    s2 = 0x1.1a64940000000p-8f; /* 0x23fda: vldr s2, [pc, #456] */
    s0 = (s22 - s4); /* 0x23fde: vsub.f32 s0, s22, s4 */
    s24 = (s22 + s10); /* 0x23fe2: vadd.f32 s24, s22, s10 */
    s25 = (s19 - s28); /* 0x23fe6: vsub.f32 s25, s19, s28 */
    *(float *)(sp + (24)) = s0; /* 0x23fea: vstr s0, [sp, #24] */
    s26 = (s19 + s7); /* 0x23fee: vadd.f32 s26, s19, s7 */
    *(float *)(sp + (12)) = s24; /* 0x23ff2: vstr s24, [sp, #12] */
    s27 = (s22 - s18); /* 0x23ff6: vsub.f32 s27, s22, s18 */
    r0 = (uintptr_t)((uint8_t *)state + 52); /* 0x23ffa: ldr r0, [pc, #0x1ac] */
    *(float *)(sp + (8)) = s25; /* 0x23ffc: vstr s25, [sp, #8] */
    *(float *)(sp + (4)) = s26; /* 0x24000: vstr s26, [sp, #4] */
    *(float *)(sp + (0)) = s27; /* 0x24004: vstr s27, [sp] */
    s17 = -(s22); /* 0x24008: vneg.f32 s17, s22 */
    *(float *)(r0 + (0)) = s0; /* 0x2400c: vstr s0, [r0] */
    s14 = (s19 + s3); /* 0x24010: vadd.f32 s14, s19, s3 */
    s0 = -(s19); /* 0x24014: vneg.f32 s0, s19 */
    s3 = (s17 - s4); /* 0x24018: vsub.f32 s3, s17, s4 */
    s5 = (s22 + s5); /* 0x2401c: vadd.f32 s5, s22, s5 */
    s6 = (s6 - s22); /* 0x24020: vsub.f32 s6, s6, s22 */
    s7 = (s19 - s18); /* 0x24024: vsub.f32 s7, s19, s18 */
    s8 = (s19 + s8); /* 0x24028: vadd.f32 s8, s19, s8 */
    s9 = (s9 - s19); /* 0x2402c: vsub.f32 s9, s9, s19 */
    s10 = (s22 - s1); /* 0x24030: vsub.f32 s10, s22, s1 */
    s11 = (s22 + s11); /* 0x24034: vadd.f32 s11, s22, s11 */
    s12 = (s12 - s22); /* 0x24038: vsub.f32 s12, s12, s22 */
    s13 = (s19 - s1); /* 0x2403c: vsub.f32 s13, s19, s1 */
    s15 = (s2 - s19); /* 0x24040: vsub.f32 s15, s2, s19 */
    s20 = (s0 - s4); /* 0x24044: vsub.f32 s20, s0, s4 */
    s23 = (s17 - s28); /* 0x24048: vsub.f32 s23, s17, s28 */
    *(float *)(sp + (20)) = s3; /* 0x2404c: vstr s3, [sp, #20] */
    s2 = 0x1.c99b760000000p-12f; /* 0x24050: vldr s2, [pc, #344] */
    *(float *)(r0 + (4)) = s3; /* 0x24054: vstr s3, [r0, #4] */
    s2 = (s17 - s2); /* 0x24058: vsub.f32 s2, s17, s2 */
    s3 = 0x1.0dec260000000p-9f; /* 0x2405c: vldr s3, [pc, #336] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x24060: adds r0, #0x8 */
    s3 = (s22 + s3); /* 0x24062: vadd.f32 s3, s22, s3 */
    *(float *)(sp + (16)) = s3; /* 0x24066: vstr s3, [sp, #16] */
    *(float *)(r0 + (0)) = s3; /* 0x2406a: vstr s3, [r0] */
    s3 = 0x1.00baba0000000p-10f; /* 0x2406e: vldr s3, [pc, #324] */
    s30 = (s19 - s4); /* 0x24072: vsub.f32 s30, s19, s4 */
    s31 = (s3 - s22); /* 0x24076: vsub.f32 s31, s3, s22 */
    s3 = (s0 - s28); /* 0x2407a: vsub.f32 s3, s0, s28 */
    *(float *)(r0 + (4)) = s31; /* 0x2407e: vstr s31, [r0, #4] */
    flags_add(r0, 0x78, &n, &z, &c, &v); r0 = r0 + (0x78); /* 0x24082: adds r0, #0x78 */
    *(float *)(r0 + (0)) = s30; /* 0x24084: vstr s30, [r0] */
    s4 = 0x1.c99b760000000p-12f; /* 0x24088: vldr s4, [pc, #288] */
    *(float *)(r0 + (4)) = s20; /* 0x2408c: vstr s20, [r0, #4] */
    s4 = (s0 - s4); /* 0x24090: vsub.f32 s4, s0, s4 */
    s21 = 0x1.0dec260000000p-9f; /* 0x24094: vldr s21, [pc, #280] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x24098: adds r0, #0x8 */
    s22 = (s22 - s28); /* 0x2409a: vsub.f32 s22, s22, s28 */
    s29 = (s19 + s21); /* 0x2409e: vadd.f32 s29, s19, s21 */
    s21 = 0x1.00baba0000000p-10f; /* 0x240a2: vldr s21, [pc, #272] */
    *(float *)(r0 + (0)) = s29; /* 0x240a6: vstr s29, [r0] */
    s19 = (s21 - s19); /* 0x240aa: vsub.f32 s19, s21, s19 */
    s21 = (s17 - s18); /* 0x240ae: vsub.f32 s21, s17, s18 */
    s18 = (s0 - s18); /* 0x240b2: vsub.f32 s18, s0, s18 */
    *(float *)(r0 + (4)) = s19; /* 0x240b6: vstr s19, [r0, #4] */
    flags_sub(r0, 0x68, &n, &z, &c, &v); r0 = r0 - (0x68); /* 0x240ba: subs r0, #0x68 */
    s17 = (s17 - s1); /* 0x240bc: vsub.f32 s17, s17, s1 */
    *(float *)(r0 + (0)) = s22; /* 0x240c0: vstr s22, [r0] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x240c4: adds r0, #0x8 */
    r11 = r0 - (0x8); /* 0x240c6: sub.w r11, r0, #0x8 */
    r1 = r0 + (0x78); /* 0x240ca: add.w r1, r0, #0x78 */
    *(float *)(r11 + (4)) = s23; /* 0x240ce: vstr s23, [r11, #4] */
    *(float *)(r0 + (0)) = s24; /* 0x240d2: vstr s24, [r0] */
    *(float *)(r0 + (4)) = s2; /* 0x240d6: vstr s2, [r0, #4] */
    *(float *)(r1 + (0)) = s25; /* 0x240da: vstr s25, [r1] */
    r2 = r0 + (0x80); /* 0x240de: add.w r2, r0, #0x80 */
    *(float *)(r1 + (4)) = s3; /* 0x240e2: vstr s3, [r1, #4] */
    r3 = r0 + (0x18); /* 0x240e6: add.w r3, r0, #0x18 */
    *(float *)(r2 + (0)) = s26; /* 0x240ea: vstr s26, [r2] */
    r12 = r0 + (0x20); /* 0x240ee: add.w r12, r0, #0x20 */
    r9 = r0 + (0x98); /* 0x240f2: add.w r9, r0, #0x98 */
    r10 = r0 + (0xa0); /* 0x240f6: add.w r10, r0, #0xa0 */
    lr = r0 + (0x38); /* 0x240fa: add.w lr, r0, #0x38 */
    r11 = r0 + (0x40); /* 0x240fe: add.w r11, r0, #0x40 */
    flags_add(r0, 0xb8, &n, &z, &c, &v); r0 = r0 + (0xb8); /* 0x24102: adds r0, #0xb8 */
    *(float *)(r2 + (4)) = s4; /* 0x24104: vstr s4, [r2, #4] */
    r2 = r0 - (0xa0); /* 0x24108: sub.w r2, r0, #0xa0 */
    *(float *)(r3 + (0)) = s27; /* 0x2410c: vstr s27, [r3] */
    *(float *)(r2 + (4)) = s21; /* 0x24110: vstr s21, [r2, #4] */
    r2 = r0 - (0x98); /* 0x24114: sub.w r2, r0, #0x98 */
    *(float *)(r12 + (0)) = s5; /* 0x24118: vstr s5, [r12] */
    *(float *)(r2 + (4)) = s6; /* 0x2411c: vstr s6, [r2, #4] */
    r2 = r0 - (0x20); /* 0x24120: sub.w r2, r0, #0x20 */
    *(float *)(r9 + (0)) = s7; /* 0x24124: vstr s7, [r9] */
    *(float *)(r2 + (4)) = s18; /* 0x24128: vstr s18, [r2, #4] */
    s0 = (s0 - s1); /* 0x2412c: vsub.f32 s0, s0, s1 */
    *(float *)(r10 + (0)) = s8; /* 0x24130: vstr s8, [r10] */
    r1 = r0 + (0x8); /* 0x24134: add.w r1, r0, #0x8 */
    goto L241b8; /* 0x24138: b 0x241b8 */
L241b8: r2 = r0 - (0x18); /* 0x241b8: sub.w r2, r0, #0x18 */
    *(float *)(r2 + (4)) = s9; /* 0x241bc: vstr s9, [r2, #4] */
    r2 = r0 - (0x80); /* 0x241c0: sub.w r2, r0, #0x80 */
    *(float *)(lr + (0)) = s10; /* 0x241c4: vstr s10, [lr] */
    *(float *)(r2 + (4)) = s17; /* 0x241c8: vstr s17, [r2, #4] */
    r2 = r0 - (0x78); /* 0x241cc: sub.w r2, r0, #0x78 */
    *(float *)(r11 + (0)) = s11; /* 0x241d0: vstr s11, [r11] */
    *(float *)(r2 + (4)) = s12; /* 0x241d4: vstr s12, [r2, #4] */
    *(float *)(r0 + (0)) = s13; /* 0x241d8: vstr s13, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x241dc: vstr s0, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x241e0: adds r0, #0x8 */
    *(float *)(r1 + (0)) = s14; /* 0x241e2: vstr s14, [r1] */
    *(float *)(r0 + (4)) = s15; /* 0x241e6: vstr s15, [r0, #4] */
    s24 = *(float *)(r4 + (36)); /* 0x241ea: vldr s24, [r4, #36] */
    fn = (s24 < 0.0f); fz = (s24 == 0.0f); fv = (s24 != s24 || 0.0f != 0.0f); fc = !fn; /* 0x241ee: vcmpe.f32 s24, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x241f2: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L242b0; } /* 0x241f6: bne 0x242b0 */
    flags_sub(r0, 0x70, &n, &z, &c, &v); r0 = r0 - (0x70); /* 0x241f8: subs r0, #0x70 */
    s25 = *(float *)(r0 + (0)); /* 0x241fa: vldr s25, [r0] */
    s1 = 0x1.6666660000000p-2f; /* 0x241fe: vldr s1, [pc, #688] */
    s26 = s16; /* 0x24202: vmov.f32 s26, s16 */
    flags_sub(r0, 0x68, &n, &z, &c, &v); r0 = r0 - (0x68); /* 0x24206: subs r0, #0x68 */
    s26 = s26 + (s25 * s1); /* 0x24208: vmla.f32 s26, s25, s1 */
    s25 = s16; /* 0x2420c: vmov.f32 s25, s16 */
    *(float *)(r0 + (0)) = s26; /* 0x24210: vstr s26, [r0] */
    flags_add(r0, 0xe8, &n, &z, &c, &v); r0 = r0 + (0xe8); /* 0x24214: adds r0, #0xe8 */
    s26 = *(float *)(r0 + (0)); /* 0x24216: vldr s26, [r0] */
    flags_sub(r0, 0x68, &n, &z, &c, &v); r0 = r0 - (0x68); /* 0x2421a: subs r0, #0x68 */
    s25 = s25 + (s26 * s1); /* 0x2421c: vmla.f32 s25, s26, s1 */
    *(float *)(r0 + (0)) = s25; /* 0x24220: vstr s25, [r0] */
    goto L242bc; /* 0x24224: b 0x242bc */
L24226: flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x24226: cmp r0, #0x0 */
    ; /* 0x24228: it eq */
    if (z) { s0 = 4.000000e+00f; } /* 0x2422a: vmoveq.f32 s0, #4.000000e+00 */
    if (z) { goto L24292; } /* 0x2422e: beq 0x24292 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); /* 0x24230: cmp r0, #0x1 */
    ; /* 0x24232: it eq */
    if (z) { s0 = 2.000000e+00f; } /* 0x24234: vmoveq.f32 s0, #2.000000e+00 */
    if (z) { goto L24292; } /* 0x24238: beq 0x24292 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); /* 0x2423a: cmp r0, #0x2 */
    ; /* 0x2423c: it eq */
    if (z) { s0 = 3.000000e+00f; } /* 0x2423e: vmoveq.f32 s0, #3.000000e+00 */
    if (z) { goto L24292; } /* 0x24242: beq 0x24292 */
    flags_sub(r0, 0x3, &n, &z, &c, &v); /* 0x24244: cmp r0, #0x3 */
    ; /* 0x24246: it eq */
    if (z) { s0 = 0x1.5555540000000p+0f; } /* 0x24248: vldreq s0, [pc, #616] */
    if (z) { goto L24292; } /* 0x2424c: beq 0x24292 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x2424e: cmp r0, #0x4 */
    if (z) { goto L2428e; } /* 0x24250: beq 0x2428e */
    flags_sub(r0, 0x5, &n, &z, &c, &v); /* 0x24252: cmp r0, #0x5 */
    ; /* 0x24254: it eq */
    if (z) { s0 = 1.500000e+00f; } /* 0x24256: vmoveq.f32 s0, #1.500000e+00 */
    if (z) { goto L24292; } /* 0x2425a: beq 0x24292 */
    flags_sub(r0, 0x6, &n, &z, &c, &v); /* 0x2425c: cmp r0, #0x6 */
    ; /* 0x2425e: it eq */
    if (z) { s0 = 0x1.5555560000000p-1f; } /* 0x24260: vldreq s0, [pc, #596] */
    if (z) { goto L24292; } /* 0x24264: beq 0x24292 */
    flags_sub(r0, 0x7, &n, &z, &c, &v); /* 0x24266: cmp r0, #0x7 */
    ; /* 0x24268: it eq */
    if (z) { s0 = 5.000000e-01f; } /* 0x2426a: vmoveq.f32 s0, #5.000000e-01 */
    if (z) { goto L24292; } /* 0x2426e: beq 0x24292 */
    flags_sub(r0, 0x8, &n, &z, &c, &v); /* 0x24270: cmp r0, #0x8 */
    ; /* 0x24272: it eq */
    if (z) { s0 = 7.500000e-01f; } /* 0x24274: vmoveq.f32 s0, #7.500000e-01 */
    if (z) { goto L24292; } /* 0x24278: beq 0x24292 */
    flags_sub(r0, 0x9, &n, &z, &c, &v); /* 0x2427a: cmp r0, #0x9 */
    ; /* 0x2427c: it eq */
    if (z) { s0 = 0x1.5555540000000p-2f; } /* 0x2427e: vldreq s0, [pc, #572] */
    if (z) { goto L24292; } /* 0x24282: beq 0x24292 */
    flags_sub(r0, 0xa, &n, &z, &c, &v); /* 0x24284: cmp r0, #0xa */
    ; /* 0x24286: it eq */
    if (z) { s0 = 2.500000e-01f; } /* 0x24288: vmoveq.f32 s0, #2.500000e-01 */
    if (z) { goto L24292; } /* 0x2428c: beq 0x24292 */
L2428e: s0 = 1.000000e+00f; /* 0x2428e: vmov.f32 s0, #1.000000e+00 */
L24292: s1 = from_bits(r1); /* 0x24292: vmov s1, r1 */
    s5 = 0x1.60cccc0000000p+5f; /* 0x24296: vldr s5, [pc, #552] */
    s4 = 1.000000e+00f; /* 0x2429a: vmov.f32 s4, #1.000000e+00 */
    s1 = (float)to_bits(s1); /* 0x2429e: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s5); /* 0x242a2: vmul.f32 s1, s1, s5 */
    s1 = (s1 * s0); /* 0x242a6: vmul.f32 s1, s1, s0 */
    s0 = (s4 / s1); /* 0x242aa: vdiv.f32 s0, s4, s1 */
    goto L23dca; /* 0x242ae: b 0x23dca */
L242b0: r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x242b0: ldr r0, [pc, #0x210] */
    *(float *)(r0 + (0)) = s16; /* 0x242b2: vstr s16, [r0] */
    flags_add(r0, 0x80, &n, &z, &c, &v); r0 = r0 + (0x80); /* 0x242b6: adds r0, #0x80 */
    *(float *)(r0 + (0)) = s16; /* 0x242b8: vstr s16, [r0] */
L242bc: r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x242bc: ldr r0, [pc, #0x204] */
    s25 = *(float *)(sp + (24)); /* 0x242be: vldr s25, [sp, #24] */
    s28 = *(float *)(sp + (20)); /* 0x242c2: vldr s28, [sp, #20] */
    s27 = *(float *)(r0 + (4)); /* 0x242c6: vldr s27, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x242ca: adds r0, #0x8 */
    s1 = *(float *)(r0 + (4)); /* 0x242cc: vldr s1, [r0, #4] */
    flags_sub(r0, 0x8, &n, &z, &c, &v); r0 = r0 - (0x8); /* 0x242d0: subs r0, #0x8 */
    s26 = *(float *)(r0 + (0)); /* 0x242d2: vldr s26, [r0] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x242d6: adds r0, #0x8 */
    s25 = (s26 * s25); /* 0x242d8: vmul.f32 s25, s26, s25 */
    s25 = s25 + (s27 * s28); /* 0x242dc: vmla.f32 s25, s27, s28 */
    s27 = *(float *)(sp + (16)); /* 0x242e0: vldr s27, [sp, #16] */
    s25 = s25 - (s1 * s31); /* 0x242e4: vmls.f32 s25, s1, s31 */
    s1 = (s25 / s27); /* 0x242e8: vdiv.f32 s1, s25, s27 */
    *(float *)(r0 + (0)) = s1; /* 0x242ec: vstr s1, [r0] */
    flags_sub(r0, 0x8, &n, &z, &c, &v); r0 = r0 - (0x8); /* 0x242f0: subs r0, #0x8 */
    *(float *)(r0 + (4)) = s26; /* 0x242f2: vstr s26, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x242f6: adds r0, #0x8 */
    *(float *)(r0 + (4)) = s1; /* 0x242f8: vstr s1, [r0, #4] */
    flags_add(r0, 0x78, &n, &z, &c, &v); r0 = r0 + (0x78); /* 0x242fc: adds r0, #0x78 */
    s28 = *(float *)(r0 + (4)); /* 0x242fe: vldr s28, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x24302: adds r0, #0x8 */
    s27 = *(float *)(r0 + (4)); /* 0x24304: vldr s27, [r0, #4] */
    flags_sub(r0, 0x8, &n, &z, &c, &v); r0 = r0 - (0x8); /* 0x24308: subs r0, #0x8 */
    s26 = *(float *)(r0 + (0)); /* 0x2430a: vldr s26, [r0] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x2430e: adds r0, #0x8 */
    s25 = (s26 * s30); /* 0x24310: vmul.f32 s25, s26, s30 */
    s25 = s25 + (s28 * s20); /* 0x24314: vmla.f32 s25, s28, s20 */
    s20 = (s1 * s22); /* 0x24318: vmul.f32 s20, s1, s22 */
    s25 = s25 - (s27 * s19); /* 0x2431c: vmls.f32 s25, s27, s19 */
    s19 = (s25 / s29); /* 0x24320: vdiv.f32 s19, s25, s29 */
    *(float *)(r0 + (0)) = s19; /* 0x24324: vstr s19, [r0] */
    flags_sub(r0, 0x8, &n, &z, &c, &v); r0 = r0 - (0x8); /* 0x24328: subs r0, #0x8 */
    *(float *)(r0 + (4)) = s26; /* 0x2432a: vstr s26, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x2432e: adds r0, #0x8 */
    *(float *)(r0 + (4)) = s19; /* 0x24330: vstr s19, [r0, #4] */
    flags_sub(r0, 0x68, &n, &z, &c, &v); r0 = r0 - (0x68); /* 0x24334: subs r0, #0x68 */
    *(float *)(r0 + (0)) = s1; /* 0x24336: vstr s1, [r0] */
    flags_add(r0, 0x80, &n, &z, &c, &v); r0 = r0 + (0x80); /* 0x2433a: adds r0, #0x80 */
    *(float *)(r0 + (0)) = s19; /* 0x2433c: vstr s19, [r0] */
    flags_sub(r0, 0x80, &n, &z, &c, &v); r0 = r0 - (0x80); /* 0x24340: subs r0, #0x80 */
    s25 = *(float *)(r0 + (4)); /* 0x24342: vldr s25, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x24346: adds r0, #0x8 */
    s20 = s20 + (s25 * s23); /* 0x24348: vmla.f32 s20, s25, s23 */
    s22 = *(float *)(r0 + (4)); /* 0x2434c: vldr s22, [r0, #4] */
    s20 = s20 - (s22 * s2); /* 0x24350: vmls.f32 s20, s22, s2 */
    s22 = *(float *)(sp + (12)); /* 0x24354: vldr s22, [sp, #12] */
    s2 = (s20 / s22); /* 0x24358: vdiv.f32 s2, s20, s22 */
    *(float *)(r0 + (0)) = s2; /* 0x2435c: vstr s2, [r0] */
    flags_sub(r0, 0x8, &n, &z, &c, &v); r0 = r0 - (0x8); /* 0x24360: subs r0, #0x8 */
    *(float *)(r0 + (4)) = s1; /* 0x24362: vstr s1, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x24366: adds r0, #0x8 */
    *(float *)(r0 + (4)) = s2; /* 0x24368: vstr s2, [r0, #4] */
    s1 = *(float *)(sp + (8)); /* 0x2436c: vldr s1, [sp, #8] */
    flags_add(r0, 0x78, &n, &z, &c, &v); r0 = r0 + (0x78); /* 0x24370: adds r0, #0x78 */
    s20 = (s19 * s1); /* 0x24372: vmul.f32 s20, s19, s1 */
    s22 = *(float *)(r0 + (4)); /* 0x24376: vldr s22, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x2437a: adds r0, #0x8 */
    s20 = s20 + (s22 * s3); /* 0x2437c: vmla.f32 s20, s22, s3 */
    s1 = *(float *)(r0 + (4)); /* 0x24380: vldr s1, [r0, #4] */
    s3 = *(float *)(sp + (4)); /* 0x24384: vldr s3, [sp, #4] */
    s20 = s20 - (s1 * s4); /* 0x24388: vmls.f32 s20, s1, s4 */
    s1 = (s20 / s3); /* 0x2438c: vdiv.f32 s1, s20, s3 */
    *(float *)(r0 + (0)) = s1; /* 0x24390: vstr s1, [r0] */
    flags_sub(r0, 0x8, &n, &z, &c, &v); r0 = r0 - (0x8); /* 0x24394: subs r0, #0x8 */
    *(float *)(r0 + (4)) = s19; /* 0x24396: vstr s19, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x2439a: adds r0, #0x8 */
    *(float *)(r0 + (4)) = s1; /* 0x2439c: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x243a0: adds r0, #0x18 */
    r1 = r0 - (0x80); /* 0x243a2: sub.w r1, r0, #0x80 */
    *(float *)(r1 + (0)) = s2; /* 0x243a6: vstr s2, [r1] */
    *(float *)(r0 + (0)) = s1; /* 0x243aa: vstr s1, [r0] */
    s3 = *(float *)(sp + (0)); /* 0x243ae: vldr s3, [sp] */
    s19 = *(float *)(r1 + (4)); /* 0x243b2: vldr s19, [r1, #4] */
    s4 = (s2 * s3); /* 0x243b6: vmul.f32 s4, s2, s3 */
    r1 = r0 - (0x78); /* 0x243ba: sub.w r1, r0, #0x78 */
    r2 = r0 - (0x60); /* 0x243be: sub.w r2, r0, #0x60 */
    s3 = *(float *)(r1 + (4)); /* 0x243c2: vldr s3, [r1, #4] */
    s4 = s4 + (s19 * s21); /* 0x243c6: vmla.f32 s4, s19, s21 */
    fn = (s24 < 0.0f); fz = (s24 == 0.0f); fv = (s24 != s24 || 0.0f != 0.0f); fc = !fn; /* 0x243ca: vcmpe.f32 s24, #0 */
    s4 = s4 - (s3 * s6); /* 0x243ce: vmls.f32 s4, s3, s6 */
    s3 = (s4 / s5); /* 0x243d2: vdiv.f32 s3, s4, s5 */
    s4 = (s1 * s7); /* 0x243d6: vmul.f32 s4, s1, s7 */
    *(float *)(r1 + (0)) = s3; /* 0x243da: vstr s3, [r1] */
    r1 = r0 - (0x80); /* 0x243de: sub.w r1, r0, #0x80 */
    *(float *)(r1 + (4)) = s2; /* 0x243e2: vstr s2, [r1, #4] */
    r1 = r0 - (0x78); /* 0x243e6: sub.w r1, r0, #0x78 */
    *(float *)(r1 + (4)) = s3; /* 0x243ea: vstr s3, [r1, #4] */
    s5 = *(float *)(r0 + (4)); /* 0x243ee: vldr s5, [r0, #4] */
    r1 = r0 + (0x8); /* 0x243f2: add.w r1, r0, #0x8 */
    s4 = s4 + (s5 * s18); /* 0x243f6: vmla.f32 s4, s5, s18 */
    s2 = *(float *)(r1 + (4)); /* 0x243fa: vldr s2, [r1, #4] */
    s4 = s4 - (s2 * s9); /* 0x243fe: vmls.f32 s4, s2, s9 */
    s2 = (s4 / s8); /* 0x24402: vdiv.f32 s2, s4, s8 */
    s4 = (s3 * s10); /* 0x24406: vmul.f32 s4, s3, s10 */
    *(float *)(r1 + (0)) = s2; /* 0x2440a: vstr s2, [r1] */
    *(float *)(r0 + (4)) = s1; /* 0x2440e: vstr s1, [r0, #4] */
    *(float *)(r1 + (4)) = s2; /* 0x24412: vstr s2, [r1, #4] */
    r1 = r0 + (0x20); /* 0x24416: add.w r1, r0, #0x20 */
    *(float *)(r2 + (0)) = s3; /* 0x2441a: vstr s3, [r2] */
    *(float *)(r1 + (0)) = s2; /* 0x2441e: vstr s2, [r1] */
    s1 = *(float *)(r2 + (4)); /* 0x24422: vldr s1, [r2, #4] */
    flags_sub(r0, 0x58, &n, &z, &c, &v); r0 = r0 - (0x58); /* 0x24426: subs r0, #0x58 */
    s4 = s4 + (s1 * s17); /* 0x24428: vmla.f32 s4, s1, s17 */
    s1 = *(float *)(r0 + (4)); /* 0x2442c: vldr s1, [r0, #4] */
    s4 = s4 - (s1 * s12); /* 0x24430: vmls.f32 s4, s1, s12 */
    s1 = (s4 / s11); /* 0x24434: vdiv.f32 s1, s4, s11 */
    *(float *)(r0 + (0)) = s1; /* 0x24438: vstr s1, [r0] */
    *(float *)(r2 + (4)) = s3; /* 0x2443c: vstr s3, [r2, #4] */
    *(float *)(r0 + (4)) = s1; /* 0x24440: vstr s1, [r0, #4] */
    s3 = (s2 * s13); /* 0x24444: vmul.f32 s3, s2, s13 */
    s4 = *(float *)(r1 + (4)); /* 0x24448: vldr s4, [r1, #4] */
    flags_add(r0, 0x80, &n, &z, &c, &v); r0 = r0 + (0x80); /* 0x2444c: adds r0, #0x80 */
    s3 = s3 + (s4 * s0); /* 0x2444e: vmla.f32 s3, s4, s0 */
    s0 = *(float *)(r0 + (4)); /* 0x24452: vldr s0, [r0, #4] */
    s3 = s3 - (s0 * s15); /* 0x24456: vmls.f32 s3, s0, s15 */
    s0 = (s3 / s14); /* 0x2445a: vdiv.f32 s0, s3, s14 */
    *(float *)(r0 + (0)) = s0; /* 0x2445e: vstr s0, [r0] */
    n = fn; z = fz; c = fc; v = fv; /* 0x24462: vmrs APSR_nzcv, fpscr */
    *(float *)(r1 + (4)) = s2; /* 0x24466: vstr s2, [r1, #4] */
    *(float *)(r0 + (4)) = s0; /* 0x2446a: vstr s0, [r0, #4] */
    if (!z) { goto L24486; } /* 0x2446e: bne 0x24486 */
    s1 = (s1 + s16); /* 0x24470: vadd.f32 s1, s1, s16 */
    s2 = (s0 + s16); /* 0x24474: vadd.f32 s2, s0, s16 */
    s0 = *(float *)(r4 + (32)); /* 0x24478: vldr s0, [r4, #32] */
    s1 = (s1 * s0); /* 0x2447c: vmul.f32 s1, s1, s0 */
    s0 = (s2 * s0); /* 0x24480: vmul.f32 s0, s2, s0 */
    goto L24492; /* 0x24484: b 0x24492 */
L24486: s2 = *(float *)(r4 + (32)); /* 0x24486: vldr s2, [r4, #32] */
    s1 = (s1 * s2); /* 0x2448a: vmul.f32 s1, s1, s2 */
    s0 = (s0 * s2); /* 0x2448e: vmul.f32 s0, s0, s2 */
L24492: *(float *)(r6 + (0)) = s1; /* 0x24492: vstr s1, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x24496: vstr s0, [r6, #4] */
L2449a: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x2449a: adds r5, r5, #0x2 */
    flags_sub(r5, r7, &n, &z, &c, &v); /* 0x2449c: cmp r5, r7 */
    if (n != v) { goto L23e14; } /* 0x2449e: blt.w 0x23e14 */
    ; /* 0x244a4: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x244aa: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
