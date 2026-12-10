/* C transcription of Phaser90. Stock FX1 SHA-256: 82cf2c063aa61574c185b693f7ac1005e867a877c81b8999e52f6e5284553b35 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[64];

#include "../stock_lfo.h"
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
    r1 = *(uint16_t *)(r0 + (0)); /* 0x23ca8: ldrh r1, [r0] */
    r2 = 0x0; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x23caa: movs r2, #0x0 */
    s1 = 0x0.0p+0f; /* 0x23cac: vldr s1, [pc, #136] */
    s0 = from_bits(r1); /* 0x23cb0: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23cb4: ldr r1, [pc, #0x7c] */
    s0 = (float)to_bits(s0); /* 0x23cb6: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (16)) = s0; /* 0x23cba: vstr s0, [r1, #16] */
    r0 = *(uint16_t *)(r0 + (0x2)); /* 0x23cbe: ldrh r0, [r0, #0x2] */
    s0 = from_bits(r0); /* 0x23cc0: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x23cc4: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (24)) = s0; /* 0x23cc8: vstr s0, [r1, #24] */
    *(AliasWord *)(r1 + (0)) = r2; /* 0x23ccc: str r2, [r1] */
    *(float *)(r1 + (8)) = s1; /* 0x23cce: vstr s1, [r1, #8] */
    *(AliasWord *)(r1 + (0x2c)) = r2; /* 0x23cd2: str r2, [r1, #0x2c] */
    *(AliasWord *)(r1 + (0x30)) = r2; /* 0x23cd4: str r2, [r1, #0x30] */
    *(AliasWord *)(r1 + (0x34)) = r2; /* 0x23cd6: str r2, [r1, #0x34] */
    *(AliasWord *)(r1 + (0x38)) = r2; /* 0x23cd8: str r2, [r1, #0x38] */
    *(AliasWord *)(r1 + (0x3c)) = r2; /* 0x23cda: str r2, [r1, #0x3c] */
    *(AliasWord *)(r1 + (0x40)) = r2; /* 0x23cdc: str r2, [r1, #0x40] */
    *(AliasWord *)(r1 + (0x44)) = r2; /* 0x23cde: str r2, [r1, #0x44] */
    *(AliasWord *)(r1 + (0x48)) = r2; /* 0x23ce0: str r2, [r1, #0x48] */
    *(AliasWord *)(r1 + (0x4c)) = r2; /* 0x23ce2: str r2, [r1, #0x4c] */
    *(AliasWord *)(r1 + (0x50)) = r2; /* 0x23ce4: str r2, [r1, #0x50] */
    *(AliasWord *)(r1 + (0x54)) = r2; /* 0x23ce6: str r2, [r1, #0x54] */
    *(AliasWord *)(r1 + (0x58)) = r2; /* 0x23ce8: str r2, [r1, #0x58] */
    *(AliasWord *)(r1 + (0x5c)) = r2; /* 0x23cea: str r2, [r1, #0x5c] */
    *(AliasWord *)(r1 + (0x60)) = r2; /* 0x23cec: str r2, [r1, #0x60] */
    *(AliasWord *)(r1 + (0x64)) = r2; /* 0x23cee: str r2, [r1, #0x64] */
    *(AliasWord *)(r1 + (0x68)) = r2; /* 0x23cf0: str r2, [r1, #0x68] */
    *(AliasWord *)(r1 + (0x7c)) = r2; /* 0x23cf2: str r2, [r1, #0x7c] */
    *(AliasWord *)(r1 + (0x80)) = r2; /* 0x23cf4: str.w r2, [r1, #0x80] */
    *(AliasWord *)(r1 + (0x84)) = r2; /* 0x23cf8: str.w r2, [r1, #0x84] */
    *(AliasWord *)(r1 + (0x88)) = r2; /* 0x23cfc: str.w r2, [r1, #0x88] */
    *(AliasWord *)(r1 + (0x8c)) = r2; /* 0x23d00: str.w r2, [r1, #0x8c] */
    *(AliasWord *)(r1 + (0x90)) = r2; /* 0x23d04: str.w r2, [r1, #0x90] */
    *(AliasWord *)(r1 + (0x94)) = r2; /* 0x23d08: str.w r2, [r1, #0x94] */
    *(AliasWord *)(r1 + (0x98)) = r2; /* 0x23d0c: str.w r2, [r1, #0x98] */
    *(AliasWord *)(r1 + (0x9c)) = r2; /* 0x23d10: str.w r2, [r1, #0x9c] */
    *(AliasWord *)(r1 + (0xa0)) = r2; /* 0x23d14: str.w r2, [r1, #0xa0] */
    *(AliasWord *)(r1 + (0xa4)) = r2; /* 0x23d18: str.w r2, [r1, #0xa4] */
    *(AliasWord *)(r1 + (0xa8)) = r2; /* 0x23d1c: str.w r2, [r1, #0xa8] */
    *(AliasWord *)(r1 + (0xac)) = r2; /* 0x23d20: str.w r2, [r1, #0xac] */
    *(AliasWord *)(r1 + (0xb0)) = r2; /* 0x23d24: str.w r2, [r1, #0xb0] */
    *(AliasWord *)(r1 + (0xb4)) = r2; /* 0x23d28: str.w r2, [r1, #0xb4] */
    *(AliasWord *)(r1 + (0xb8)) = r2; /* 0x23d2c: str.w r2, [r1, #0xb8] */
    return; /* 0x23d30: bx lr */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r2 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23d3c: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r5 = r1; /* 0x23d40: mov r5, r1 */
    r7 = (uintptr_t)((uint8_t *)state + 0); /* 0x23d42: ldr r7, [pc, #0x3a8] */
    r9 = r0; /* 0x23d44: mov r9, r0 */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23d46: movs r4, #0x0 */
    ; /* 0x23d48: vpush {d8, d9, d10, d11, d12} */
    s19 = 1.000000e+00f; /* 0x23d4c: vmov.f32 s19, #1.000000e+00 */
    s20 = 5.000000e-01f; /* 0x23d50: vmov.f32 s20, #5.000000e-01 */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x23d54: ldrh r1, [r2] */
    r10 = (uintptr_t)on; r0 = (uintptr_t)tap;
    s0 = from_bits(r1); /* 0x23d5a: vmov s0, r1 */
    s1 = (float)to_bits(s0); /* 0x23d5e: vcvt.f32.u32 s1, s0 */
    *(float *)(r7 + (12)) = s1; /* 0x23d62: vstr s1, [r7, #12] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x23d66: ldrh r1, [r2, #0x2] */
    s1 = from_bits((uint32_t)truncate_signed(s1)); /* 0x23d68: vcvt.s32.f32 s1, s1 */
    s0 = from_bits(r1); /* 0x23d6c: vmov s0, r1 */
    r2 = to_bits(s1); /* 0x23d70: vmov r2, s1 */
    s0 = (float)to_bits(s0); /* 0x23d74: vcvt.f32.u32 s0, s0 */
    *(float *)(r7 + (20)) = s0; /* 0x23d78: vstr s0, [r7, #20] */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x23d7c: vcvt.s32.f32 s0, s0 */
    r0 = *(uint16_t *)(r0 + (0)); /* 0x23d80: ldrh r0, [r0] */
    r1 = to_bits(s0); /* 0x23d82: vmov r1, s0 */
    flags_sub(r1, 0x1, &n, &z, &c, &v); /* 0x23d86: cmp r1, #0x1 */
    if (z) { goto L24064; } /* 0x23d88: beq.w 0x24064 */
    r0 = (uintptr_t)((const uint8_t *)rate_curve + 0); /* 0x23d8c: ldr r0, [pc, #0x360] */
    r0 = r0 + (((uint32_t)r2 << 2)); /* 0x23d8e: add.w r0, r0, r2, lsl #2 */
    s2 = 0x1.d6cb720000000p-13f; /* 0x23d92: vldr s2, [pc, #864] */
    s0 = 0x1.305a240000000p-19f; /* 0x23d96: vldr s0, [pc, #864] */
    s1 = *(float *)(r0 + (0)); /* 0x23d9a: vldr s1, [r0] */
    s0 = s0 + (s1 * s2); /* 0x23d9e: vmla.f32 s0, s1, s2 */
L23da2: flags_sub(r5, 0x0, &n, &z, &c, &v); /* 0x23da2: cmp r5, #0x0 */
    s1 = 0x1.db8cda0000000p-13f; /* 0x23da4: vldr s1, [pc, #852] */
    *(float *)(r7 + (4)) = s0; /* 0x23da8: vstr s0, [r7, #4] */
    s2 = *(float *)(r7 + (8)); /* 0x23dac: vldr s2, [r7, #8] */
    s0 = (s0 - s2); /* 0x23db0: vsub.f32 s0, s0, s2 */
    s21 = (s0 * s1); /* 0x23db4: vmul.f32 s21, s0, s1 */
    ; /* 0x23db8: itt le */
    ; /* 0x23dba: vpople {d8, d9, d10, d11, d12} */
    if (z || n != v) { return; } /* 0x23dbe: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s22 = 0x1.921fb60000000p+2f; /* 0x23dc2: vldr s22, [pc, #828] */
    s23 = 0x1.5eebb40000000p-3f; /* 0x23dc6: vldr s23, [pc, #828] */
    s16 = 0x1.6f587e0000000p-4f; /* 0x23dca: vldr s16, [pc, #828] */
    s18 = 0x1.51beaa0000000p-7f; /* 0x23dce: vldr s18, [pc, #828] */
    r11 = (uintptr_t)((uint8_t *)state + 28); /* 0x23dd2: ldr.w r11, [pc, #0x33c] */
    r8 = r11 + (0x18); /* 0x23dd6: add.w r8, r11, #0x18 */
    s24 = 0x1.c28f5c0000000p-2f; /* 0x23dda: vldr s24, [pc, #824] */
    ; /* 0x23dde: nop  */
L23de0: r0 = *(uint8_t *)(r10 + (0)); /* 0x23de0: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23de4: cmp r0, #0x0 */
    if (z) { goto L24054; } /* 0x23de6: beq.w 0x24054 */
    s0 = *(float *)(r7 + (8)); /* 0x23dea: vldr s0, [r7, #8] */
    r6 = r9 + (((uint32_t)r4 << 2)); /* 0x23dee: add.w r6, r9, r4, lsl #2 */
    s0 = (s0 + s21); /* 0x23df2: vadd.f32 s0, s0, s21 */
    s17 = *(float *)(r6 + (0)); /* 0x23df6: vldr s17, [r6] */
    *(float *)(r7 + (8)) = s0; /* 0x23dfa: vstr s0, [r7, #8] */
    s25 = (s19 / s0); /* 0x23dfe: vdiv.f32 s25, s19, s0 */
    s1 = *(float *)(r7 + (0)); /* 0x23e02: vldr s1, [r7] */
    s0 = (s0 * s22); /* 0x23e06: vmul.f32 s0, s0, s22 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x23e0a: vcvt.f32.s32 s1, s1 */
    s0 = (s0 * s1); /* 0x23e0e: vmul.f32 s0, s0, s1 */
    s0 = stock_lfo(s0, false); /* 0x23e12: bl 0x2399c */
    r0 = *(AliasWord *)(r7 + (0)); /* 0x23e16: ldr r0, [r7] */
    s2 = -(s0); /* 0x23e18: vneg.f32 s2, s0 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x23e1c: adds r0, r0, #0x1 */
    *(AliasWord *)(r7 + (0)) = r0; /* 0x23e1e: str r0, [r7] */
    s1 = from_bits(r0); /* 0x23e20: vmov s1, r0 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x23e24: vcvt.f32.s32 s1, s1 */
    fn = (s1 < s25); fz = (s1 == s25); fv = (s1 != s1 || s25 != s25); fc = !fn; /* 0x23e28: vcmpe.f32 s1, s25 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e2c: vmrs APSR_nzcv, fpscr */
    ; /* 0x23e30: itt ge */
    if (n == v) { r0 = 0x0; } /* 0x23e32: movge r0, #0x0 */
    if (n == v) { *(AliasWord *)(r7 + (0)) = r0; } /* 0x23e34: strge r0, [r7] */
    s1 = 1.000000e+00f; /* 0x23e36: vmov.f32 s1, #1.000000e+00 */
    s5 = (s0 + s19); /* 0x23e3a: vadd.f32 s5, s0, s19 */
    s6 = (s2 + s1); /* 0x23e3e: vadd.f32 s6, s2, s1 */
    s3 = 5.000000e-01f; /* 0x23e42: vmov.f32 s3, #5.000000e-01 */
    s0 = s16; /* 0x23e46: vmov.f32 s0, s16 */
    s4 = 0x1.5eebb40000000p-3f; /* 0x23e4a: vldr s4, [pc, #696] */
    s1 = 0x1.6f587e0000000p-4f; /* 0x23e4e: vldr s1, [pc, #696] */
    s2 = (s5 * s20); /* 0x23e52: vmul.f32 s2, s5, s20 */
    s3 = (s6 * s3); /* 0x23e56: vmul.f32 s3, s6, s3 */
    r0 = (uintptr_t)((uint8_t *)state + 36); /* 0x23e5a: ldr r0, [pc, #0x2bc] */
    s0 = s0 + (s2 * s23); /* 0x23e5c: vmla.f32 s0, s2, s23 */
    s1 = s1 + (s3 * s4); /* 0x23e60: vmla.f32 s1, s3, s4 */
    r1 = r0 + (0x48); /* 0x23e64: add.w r1, r0, #0x48 */
    r2 = r0 + (0x50); /* 0x23e68: add.w r2, r0, #0x50 */
    s2 = s0; /* 0x23e6c: vmov.f32 s2, s0 */
    s8 = -(s1); /* 0x23e70: vneg.f32 s8, s1 */
    s0 = -(s2); /* 0x23e74: vneg.f32 s0, s2 */
    s5 = (s2 - s18); /* 0x23e78: vsub.f32 s5, s2, s18 */
    s9 = (s0 - s18); /* 0x23e7c: vsub.f32 s9, s0, s18 */
    s6 = (s2 + s18); /* 0x23e80: vadd.f32 s6, s2, s18 */
    s7 = (s18 - s2); /* 0x23e84: vsub.f32 s7, s18, s2 */
    *(float *)(r11 + (0)) = s5; /* 0x23e88: vstr s5, [r11] */
    *(float *)(r11 + (4)) = s9; /* 0x23e8c: vstr s9, [r11, #4] */
    s2 = (s1 - s18); /* 0x23e90: vsub.f32 s2, s1, s18 */
    *(float *)(r0 + (0)) = s6; /* 0x23e94: vstr s6, [r0] */
    s8 = (s8 - s18); /* 0x23e98: vsub.f32 s8, s8, s18 */
    *(float *)(r0 + (4)) = s7; /* 0x23e9c: vstr s7, [r0, #4] */
    s3 = (s1 + s18); /* 0x23ea0: vadd.f32 s3, s1, s18 */
    s4 = (s18 - s1); /* 0x23ea4: vsub.f32 s4, s18, s1 */
    *(float *)(r1 + (0)) = s2; /* 0x23ea8: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s8; /* 0x23eac: vstr s8, [r1, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x23eb0: adds r0, #0x8 */
    *(float *)(r2 + (0)) = s3; /* 0x23eb2: vstr s3, [r2] */
    *(float *)(r2 + (4)) = s4; /* 0x23eb6: vstr s4, [r2, #4] */
    *(float *)(r0 + (0)) = s17; /* 0x23eba: vstr s17, [r0] */
    s1 = (s17 * s5); /* 0x23ebe: vmul.f32 s1, s17, s5 */
    s10 = *(float *)(r0 + (4)); /* 0x23ec2: vldr s10, [r0, #4] */
    s0 = *(float *)(r8 + (4)); /* 0x23ec6: vldr s0, [r8, #4] */
    s1 = s1 + (s10 * s9); /* 0x23eca: vmla.f32 s1, s10, s9 */
    s1 = s1 - (s0 * s7); /* 0x23ece: vmls.f32 s1, s0, s7 */
    s0 = (s1 / s6); /* 0x23ed2: vdiv.f32 s0, s1, s6 */
    *(float *)(r8 + (0)) = s0; /* 0x23ed6: vstr s0, [r8] */
    *(float *)(r0 + (4)) = s17; /* 0x23eda: vstr s17, [r0, #4] */
    flags_add(r0, 0x38, &n, &z, &c, &v); r0 = r0 + (0x38); /* 0x23ede: adds r0, #0x38 */
    *(float *)(r8 + (4)) = s0; /* 0x23ee0: vstr s0, [r8, #4] */
    s1 = *(float *)(r0 + (0)); /* 0x23ee4: vldr s1, [r0] */
    flags_sub(r0, 0x28, &n, &z, &c, &v); r0 = r0 - (0x28); /* 0x23ee8: subs r0, #0x28 */
    s0 = s0 - (s1 * s24); /* 0x23eea: vmls.f32 s0, s1, s24 */
    *(float *)(r0 + (0)) = s0; /* 0x23eee: vstr s0, [r0] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x23ef2: adds r0, #0x8 */
    r1 = r0 - (0x8); /* 0x23ef4: sub.w r1, r0, #0x8 */
    s10 = (s0 * s5); /* 0x23ef8: vmul.f32 s10, s0, s5 */
    s11 = *(float *)(r1 + (4)); /* 0x23efc: vldr s11, [r1, #4] */
    s1 = *(float *)(r0 + (4)); /* 0x23f00: vldr s1, [r0, #4] */
    s10 = s10 + (s11 * s9); /* 0x23f04: vmla.f32 s10, s11, s9 */
    s10 = s10 - (s1 * s7); /* 0x23f08: vmls.f32 s10, s1, s7 */
    s1 = (s10 / s6); /* 0x23f0c: vdiv.f32 s1, s10, s6 */
    *(float *)(r0 + (0)) = s1; /* 0x23f10: vstr s1, [r0] */
    *(float *)(r1 + (4)) = s0; /* 0x23f14: vstr s0, [r1, #4] */
    *(float *)(r0 + (4)) = s1; /* 0x23f18: vstr s1, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x23f1c: adds r0, #0x8 */
    s10 = (s1 * s5); /* 0x23f1e: vmul.f32 s10, s1, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x23f22: vstr s1, [r0] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x23f26: adds r0, #0x8 */
    r1 = r0 - (0x8); /* 0x23f28: sub.w r1, r0, #0x8 */
    s0 = *(float *)(r0 + (4)); /* 0x23f2c: vldr s0, [r0, #4] */
    s11 = *(float *)(r1 + (4)); /* 0x23f30: vldr s11, [r1, #4] */
    s10 = s10 + (s11 * s9); /* 0x23f34: vmla.f32 s10, s11, s9 */
    s10 = s10 - (s0 * s7); /* 0x23f38: vmls.f32 s10, s0, s7 */
    s0 = (s10 / s6); /* 0x23f3c: vdiv.f32 s0, s10, s6 */
    *(float *)(r0 + (0)) = s0; /* 0x23f40: vstr s0, [r0] */
    *(float *)(r1 + (4)) = s1; /* 0x23f44: vstr s1, [r1, #4] */
    *(float *)(r0 + (4)) = s0; /* 0x23f48: vstr s0, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x23f4c: adds r0, #0x8 */
    s1 = (s0 * s5); /* 0x23f4e: vmul.f32 s1, s0, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x23f52: vstr s0, [r0] */
    s10 = *(float *)(r0 + (4)); /* 0x23f56: vldr s10, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x23f5a: adds r0, #0x8 */
    s1 = s1 + (s10 * s9); /* 0x23f5c: vmla.f32 s1, s10, s9 */
    s5 = *(float *)(r0 + (4)); /* 0x23f60: vldr s5, [r0, #4] */
    s1 = s1 - (s5 * s7); /* 0x23f64: vmls.f32 s1, s5, s7 */
    s5 = (s1 / s6); /* 0x23f68: vdiv.f32 s5, s1, s6 */
    s1 = (s17 * s2); /* 0x23f6c: vmul.f32 s1, s17, s2 */
    *(float *)(r0 + (0)) = s5; /* 0x23f70: vstr s5, [r0] */
    flags_sub(r0, 0x8, &n, &z, &c, &v); r0 = r0 - (0x8); /* 0x23f74: subs r0, #0x8 */
    *(float *)(r0 + (4)) = s0; /* 0x23f76: vstr s0, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x23f7a: adds r0, #0x8 */
    *(float *)(r0 + (4)) = s5; /* 0x23f7c: vstr s5, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x23f80: adds r0, #0x18 */
    r1 = r0 + (0x8); /* 0x23f82: add.w r1, r0, #0x8 */
    *(float *)(r0 + (0)) = s17; /* 0x23f86: vstr s17, [r0] */
    s0 = *(float *)(r0 + (4)); /* 0x23f8a: vldr s0, [r0, #4] */
    s1 = s1 + (s0 * s8); /* 0x23f8e: vmla.f32 s1, s0, s8 */
    s0 = *(float *)(r1 + (4)); /* 0x23f92: vldr s0, [r1, #4] */
    s1 = s1 - (s0 * s4); /* 0x23f96: vmls.f32 s1, s0, s4 */
    s0 = (s1 / s3); /* 0x23f9a: vdiv.f32 s0, s1, s3 */
    *(float *)(r1 + (0)) = s0; /* 0x23f9e: vstr s0, [r1] */
    *(float *)(r0 + (4)) = s17; /* 0x23fa2: vstr s17, [r0, #4] */
    flags_add(r0, 0x38, &n, &z, &c, &v); r0 = r0 + (0x38); /* 0x23fa6: adds r0, #0x38 */
    *(float *)(r1 + (4)) = s0; /* 0x23fa8: vstr s0, [r1, #4] */
    s6 = 0x1.c28f5c0000000p-2f; /* 0x23fac: vldr s6, [pc, #356] */
    s1 = *(float *)(r0 + (0)); /* 0x23fb0: vldr s1, [r0] */
    r1 = r0 - (0x28); /* 0x23fb4: sub.w r1, r0, #0x28 */
    r2 = r0 - (0x20); /* 0x23fb8: sub.w r2, r0, #0x20 */
    s0 = s0 - (s1 * s6); /* 0x23fbc: vmls.f32 s0, s1, s6 */
    *(float *)(r1 + (0)) = s0; /* 0x23fc0: vstr s0, [r1] */
    s6 = (s0 * s2); /* 0x23fc4: vmul.f32 s6, s0, s2 */
    s1 = *(float *)(r1 + (4)); /* 0x23fc8: vldr s1, [r1, #4] */
    s6 = s6 + (s1 * s8); /* 0x23fcc: vmla.f32 s6, s1, s8 */
    s1 = *(float *)(r2 + (4)); /* 0x23fd0: vldr s1, [r2, #4] */
    s6 = s6 - (s1 * s4); /* 0x23fd4: vmls.f32 s6, s1, s4 */
    s1 = (s6 / s3); /* 0x23fd8: vdiv.f32 s1, s6, s3 */
    *(float *)(r2 + (0)) = s1; /* 0x23fdc: vstr s1, [r2] */
    *(float *)(r1 + (4)) = s0; /* 0x23fe0: vstr s0, [r1, #4] */
    r1 = r0 - (0x18); /* 0x23fe4: sub.w r1, r0, #0x18 */
    *(float *)(r2 + (4)) = s1; /* 0x23fe8: vstr s1, [r2, #4] */
    *(float *)(r1 + (0)) = s1; /* 0x23fec: vstr s1, [r1] */
    s6 = (s1 * s2); /* 0x23ff0: vmul.f32 s6, s1, s2 */
    s0 = *(float *)(r1 + (4)); /* 0x23ff4: vldr s0, [r1, #4] */
    r2 = r0 - (0x10); /* 0x23ff8: sub.w r2, r0, #0x10 */
    s6 = s6 + (s0 * s8); /* 0x23ffc: vmla.f32 s6, s0, s8 */
    s0 = *(float *)(r2 + (4)); /* 0x24000: vldr s0, [r2, #4] */
    s6 = s6 - (s0 * s4); /* 0x24004: vmls.f32 s6, s0, s4 */
    s0 = (s6 / s3); /* 0x24008: vdiv.f32 s0, s6, s3 */
    *(float *)(r2 + (0)) = s0; /* 0x2400c: vstr s0, [r2] */
    *(float *)(r1 + (4)) = s1; /* 0x24010: vstr s1, [r1, #4] */
    r1 = r0 - (0x8); /* 0x24014: sub.w r1, r0, #0x8 */
    *(float *)(r2 + (4)) = s0; /* 0x24018: vstr s0, [r2, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x2401c: vstr s0, [r1] */
    s1 = (s0 * s2); /* 0x24020: vmul.f32 s1, s0, s2 */
    s2 = *(float *)(r1 + (4)); /* 0x24024: vldr s2, [r1, #4] */
    s1 = s1 + (s2 * s8); /* 0x24028: vmla.f32 s1, s2, s8 */
    s2 = *(float *)(r0 + (4)); /* 0x2402c: vldr s2, [r0, #4] */
    s1 = s1 - (s2 * s4); /* 0x24030: vmls.f32 s1, s2, s4 */
    s2 = (s1 / s3); /* 0x24034: vdiv.f32 s2, s1, s3 */
    *(float *)(r0 + (0)) = s2; /* 0x24038: vstr s2, [r0] */
    *(float *)(r1 + (4)) = s0; /* 0x2403c: vstr s0, [r1, #4] */
    s0 = (s5 + s17); /* 0x24040: vadd.f32 s0, s5, s17 */
    s1 = (s2 + s17); /* 0x24044: vadd.f32 s1, s2, s17 */
    *(float *)(r0 + (4)) = s2; /* 0x24048: vstr s2, [r0, #4] */
    *(float *)(r6 + (0)) = s0; /* 0x2404c: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s1; /* 0x24050: vstr s1, [r6, #4] */
L24054: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x24054: adds r4, r4, #0x2 */
    flags_sub(r4, r5, &n, &z, &c, &v); /* 0x24056: cmp r4, r5 */
    if (n != v) { goto L23de0; } /* 0x24058: blt.w 0x23de0 */
    ; /* 0x2405c: vpop {d8, d9, d10, d11, d12} */
    return; /* 0x24060: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
L24064: flags_sub(r2, 0x0, &n, &z, &c, &v); /* 0x24064: cmp r2, #0x0 */
    ; /* 0x24066: it eq */
    if (z) { s16 = 4.000000e+00f; } /* 0x24068: vmoveq.f32 s16, #4.000000e+00 */
    if (z) { goto L240d0; } /* 0x2406c: beq 0x240d0 */
    flags_sub(r2, 0x1, &n, &z, &c, &v); /* 0x2406e: cmp r2, #0x1 */
    ; /* 0x24070: it eq */
    if (z) { s16 = 2.000000e+00f; } /* 0x24072: vmoveq.f32 s16, #2.000000e+00 */
    if (z) { goto L240d0; } /* 0x24076: beq 0x240d0 */
    flags_sub(r2, 0x2, &n, &z, &c, &v); /* 0x24078: cmp r2, #0x2 */
    ; /* 0x2407a: it eq */
    if (z) { s16 = 3.000000e+00f; } /* 0x2407c: vmoveq.f32 s16, #3.000000e+00 */
    if (z) { goto L240d0; } /* 0x24080: beq 0x240d0 */
    flags_sub(r2, 0x3, &n, &z, &c, &v); /* 0x24082: cmp r2, #0x3 */
    ; /* 0x24084: it eq */
    if (z) { s16 = 0x1.5555540000000p+0f; } /* 0x24086: vldreq s16, [pc, #148] */
    if (z) { goto L240d0; } /* 0x2408a: beq 0x240d0 */
    flags_sub(r2, 0x4, &n, &z, &c, &v); /* 0x2408c: cmp r2, #0x4 */
    if (z) { goto L240cc; } /* 0x2408e: beq 0x240cc */
    flags_sub(r2, 0x5, &n, &z, &c, &v); /* 0x24090: cmp r2, #0x5 */
    ; /* 0x24092: it eq */
    if (z) { s16 = 1.500000e+00f; } /* 0x24094: vmoveq.f32 s16, #1.500000e+00 */
    if (z) { goto L240d0; } /* 0x24098: beq 0x240d0 */
    flags_sub(r2, 0x6, &n, &z, &c, &v); /* 0x2409a: cmp r2, #0x6 */
    ; /* 0x2409c: it eq */
    if (z) { s16 = 0x1.5555560000000p-1f; } /* 0x2409e: vldreq s16, [pc, #128] */
    if (z) { goto L240d0; } /* 0x240a2: beq 0x240d0 */
    flags_sub(r2, 0x7, &n, &z, &c, &v); /* 0x240a4: cmp r2, #0x7 */
    ; /* 0x240a6: it eq */
    if (z) { s16 = s20; } /* 0x240a8: vmoveq.f32 s16, s20 */
    if (z) { goto L240d0; } /* 0x240ac: beq 0x240d0 */
    flags_sub(r2, 0x8, &n, &z, &c, &v); /* 0x240ae: cmp r2, #0x8 */
    ; /* 0x240b0: it eq */
    if (z) { s16 = 7.500000e-01f; } /* 0x240b2: vmoveq.f32 s16, #7.500000e-01 */
    if (z) { goto L240d0; } /* 0x240b6: beq 0x240d0 */
    flags_sub(r2, 0x9, &n, &z, &c, &v); /* 0x240b8: cmp r2, #0x9 */
    ; /* 0x240ba: it eq */
    if (z) { s16 = 0x1.5555540000000p-2f; } /* 0x240bc: vldreq s16, [pc, #100] */
    if (z) { goto L240d0; } /* 0x240c0: beq 0x240d0 */
    flags_sub(r2, 0xa, &n, &z, &c, &v); /* 0x240c2: cmp r2, #0xa */
    ; /* 0x240c4: it eq */
    if (z) { s16 = 2.500000e-01f; } /* 0x240c6: vmoveq.f32 s16, #2.500000e-01 */
    if (z) { goto L240d0; } /* 0x240ca: beq 0x240d0 */
L240cc: s16 = s19; /* 0x240cc: vmov.f32 s16, s19 */
L240d0: s0 = from_bits(r0); /* 0x240d0: vmov s0, r0 */
    s1 = 0x1.60cccc0000000p+5f; /* 0x240d4: vldr s1, [pc, #80] */
    s0 = (float)to_bits(s0); /* 0x240d8: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x240dc: vmul.f32 s0, s0, s1 */
    s1 = (s0 * s16); /* 0x240e0: vmul.f32 s1, s0, s16 */
    s0 = (s19 / s1); /* 0x240e4: vdiv.f32 s0, s19, s1 */
    goto L23da2; /* 0x240e8: b 0x23da2 */
}

AMPERO_EFFECT(init, process);
