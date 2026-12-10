/* C transcription of ShiverT. Stock FX3_MOD SHA-256: 71e670a29b49d52a21ec567b8d373a25c0d316b29cf951a3a1fbf983879b872b */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[512];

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
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0;
    float s0 = 0, s1 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    r1 = *(uint16_t *)(r0 + (0)); /* 0x408f8: ldrh r1, [r0] */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x408fa: ldr r2, [pc, #0x70] */
    s0 = from_bits(r1); /* 0x408fc: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x40900: ldr r1, [pc, #0x6c] */
    s1 = *(float *)(r2 + (0)); /* 0x40902: vldr s1, [r2] */
    s0 = (float)to_bits(s0); /* 0x40906: vcvt.f32.u32 s0, s0 */
    r2 = 0x0; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x4090a: movs r2, #0x0 */
    s0 = (s0 * s1); /* 0x4090c: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (16)) = s0; /* 0x40910: vstr s0, [r1, #16] */
    r3 = *(uint16_t *)(r0 + (0x2)); /* 0x40914: ldrh r3, [r0, #0x2] */
    s0 = from_bits(r3); /* 0x40916: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x4091a: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (24)) = s0; /* 0x4091e: vstr s0, [r1, #24] */
    r3 = *(uint16_t *)(r0 + (0x4)); /* 0x40922: ldrh r3, [r0, #0x4] */
    s0 = from_bits(r3); /* 0x40924: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x40928: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x4092c: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (32)) = s0; /* 0x40930: vstr s0, [r1, #32] */
    r12 = *(uint16_t *)(r0 + (0x6)); /* 0x40934: ldrh.w r12, [r0, #0x6] */
    r0 = r1 + (0x2c); /* 0x40938: add.w r0, r1, #0x2c */
    s0 = 0x0.0p+0f; /* 0x4093c: vldr s0, [pc, #52] */
    s1 = from_bits(r12); /* 0x40940: vmov s1, r12 */
    r3 = r0 + (0x8); /* 0x40944: add.w r3, r0, #0x8 */
    s1 = (float)to_bits(s1); /* 0x40948: vcvt.f32.u32 s1, s1 */
    *(float *)(r1 + (40)) = s1; /* 0x4094c: vstr s1, [r1, #40] */
    *(AliasWord *)(r1 + (0)) = r2; /* 0x40950: str r2, [r1] */
    *(float *)(r1 + (8)) = s0; /* 0x40952: vstr s0, [r1, #8] */
    *(float *)(r1 + (12)) = s0; /* 0x40956: vstr s0, [r1, #12] */
    *(AliasWord *)(r0 + (0)) = r2; /* 0x4095a: str r2, [r0] */
    r1 = 0x7d0; /* 0x4095c: mov.w r1, #0x7d0 */
    *(AliasWord *)(r0 + (0x4)) = r2; /* 0x40960: str r2, [r0, #0x4] */
    *(AliasWord *)(r3 + (0)) = r2; /* 0x40962: str r2, [r3] */
    r0 = (uintptr_t)((uint8_t *)state + 60); /* 0x40964: ldr r0, [pc, #0x10] */
    *(AliasWord *)(r3 + (0x4)) = r2; /* 0x40966: str r2, [r3, #0x4] */
    memset((void*)r0, 0, r1); return;
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s3 = 0, s4 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x4097c: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r10 = r1; /* 0x40980: mov r10, r1 */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x40982: ldr r0, [pc, #0x354] */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x40984: ldr r5, [pc, #0x354] */
    ; /* 0x40986: vpush {d8, d9, d10, d11, d12, d13, d14} */
    s18 = 1.000000e+01f; /* 0x4098a: vmov.f32 s18, #1.000000e+01 */
    r11 = (uintptr_t)on; r1 = (uintptr_t)tap;
    r3 = *(uint16_t *)(r2 + (0)); /* 0x40992: ldrh r3, [r2] */
    s22 = 0x1.bc00000000000p+7f; /* 0x40994: vldr s22, [pc, #840] */
    s0 = from_bits(r3); /* 0x40998: vmov s0, r3 */
    s1 = *(float *)(r0 + (0)); /* 0x4099c: vldr s1, [r0] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x409a0: movs r4, #0x0 */
    s0 = (float)to_bits(s0); /* 0x409a2: vcvt.f32.u32 s0, s0 */
    s21 = 5.000000e-01f; /* 0x409a6: vmov.f32 s21, #5.000000e-01 */
    s19 = 1.000000e+00f; /* 0x409aa: vmov.f32 s19, #1.000000e+00 */
    s0 = (s0 * s1); /* 0x409ae: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (16)) = s0; /* 0x409b2: vstr s0, [r5, #16] */
    r3 = *(uint16_t *)(r2 + (0x2)); /* 0x409b6: ldrh r3, [r2, #0x2] */
    s0 = from_bits(r3); /* 0x409b8: vmov s0, r3 */
    s1 = (float)to_bits(s0); /* 0x409bc: vcvt.f32.u32 s1, s0 */
    *(float *)(r5 + (20)) = s1; /* 0x409c0: vstr s1, [r5, #20] */
    r3 = *(uint16_t *)(r2 + (0x4)); /* 0x409c4: ldrh r3, [r2, #0x4] */
    s2 = *(float *)(r0 + (0)); /* 0x409c6: vldr s2, [r0] */
    s0 = from_bits(r3); /* 0x409ca: vmov s0, r3 */
    s1 = from_bits((uint32_t)truncate_signed(s1)); /* 0x409ce: vcvt.s32.f32 s1, s1 */
    s0 = (float)to_bits(s0); /* 0x409d2: vcvt.f32.u32 s0, s0 */
    s2 = (s0 * s2); /* 0x409d6: vmul.f32 s2, s0, s2 */
    *(float *)(r5 + (28)) = s2; /* 0x409da: vstr s2, [r5, #28] */
    r0 = *(uint16_t *)(r2 + (0x6)); /* 0x409de: ldrh r0, [r2, #0x6] */
    s0 = from_bits(r0); /* 0x409e0: vmov s0, r0 */
    r0 = to_bits(s1); /* 0x409e4: vmov r0, s1 */
    s0 = (float)to_bits(s0); /* 0x409e8: vcvt.f32.u32 s0, s0 */
    *(float *)(r5 + (36)) = s0; /* 0x409ec: vstr s0, [r5, #36] */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x409f0: vcvt.s32.f32 s0, s0 */
    r1 = *(uint16_t *)(r1 + (0)); /* 0x409f4: ldrh r1, [r1] */
    r2 = to_bits(s0); /* 0x409f6: vmov r2, s0 */
    flags_sub(r2, 0x1, &n, &z, &c, &v); /* 0x409fa: cmp r2, #0x1 */
    if (z) { goto L40ac0; } /* 0x409fc: beq 0x40ac0 */
    r1 = (uintptr_t)((const uint8_t *)rate_curve + 0); /* 0x409fe: ldr r1, [pc, #0x2e4] */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x40a00: add.w r0, r1, r0, lsl #2 */
    s3 = 0x1.d6cb720000000p-13f; /* 0x40a04: vldr s3, [pc, #736] */
    s0 = 0x1.305a240000000p-19f; /* 0x40a08: vldr s0, [pc, #736] */
    s1 = *(float *)(r0 + (0)); /* 0x40a0c: vldr s1, [r0] */
    s0 = s0 + (s1 * s3); /* 0x40a10: vmla.f32 s0, s1, s3 */
L40a14: flags_sub(r10, 0x0, &n, &z, &c, &v); /* 0x40a14: cmp.w r10, #0x0 */
    s1 = 0x1.db8cda0000000p-13f; /* 0x40a18: vldr s1, [pc, #724] */
    *(float *)(r5 + (4)) = s0; /* 0x40a1c: vstr s0, [r5, #4] */
    s4 = *(float *)(r5 + (8)); /* 0x40a20: vldr s4, [r5, #8] */
    s3 = *(float *)(r5 + (32)); /* 0x40a24: vldr s3, [r5, #32] */
    s0 = (s0 - s4); /* 0x40a28: vsub.f32 s0, s0, s4 */
    s2 = (s2 - s3); /* 0x40a2c: vsub.f32 s2, s2, s3 */
    s25 = (s0 * s1); /* 0x40a30: vmul.f32 s25, s0, s1 */
    s24 = (s2 * s1); /* 0x40a34: vmul.f32 s24, s2, s1 */
    ; /* 0x40a38: ittt le */
    ; /* 0x40a3a: vpople {d8, d9, d10, d11, d12, d13, d14} */
    if (z || n != v) { return; } /* 0x40a40: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s26 = 3.000000e+01f; /* 0x40a44: vmov.f32 s26, #3.000000e+01 */
    s16 = 0x1.db8b700000000p-13f; /* 0x40a48: vldr s16, [pc, #680] */
    s23 = 0x1.db8b700000000p-14f; /* 0x40a4c: vldr s23, [pc, #680] */
    s27 = 0x1.921fb60000000p+2f; /* 0x40a50: vldr s27, [pc, #680] */
    r6 = (uintptr_t)((uint8_t *)state + 44); /* 0x40a54: ldr r6, [pc, #0x2a8] */
    r7 = 0x0; z = (r7 == 0); n = ((int32_t)r7 < 0); /* 0x40a56: movs r7, #0x0 */
    r8 = (uintptr_t)((uint8_t *)state + 1060); /* 0x40a58: ldr.w r8, [pc, #0x2a8] */
L40a5c: r0 = *(uint8_t *)(r11 + (0)); /* 0x40a5c: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x40a60: cmp r0, #0x0 */
    if (z) { goto L40cb2; } /* 0x40a62: beq.w 0x40cb2 */
    s0 = *(float *)(r5 + (8)); /* 0x40a66: vldr s0, [r5, #8] */
    r0 = (uintptr_t)data;
    s1 = (s0 + s25); /* 0x40a6c: vadd.f32 s1, s0, s25 */
    r9 = r0 + (((uint32_t)r4 << 2)); /* 0x40a70: add.w r9, r0, r4, lsl #2 */
    s20 = *(float *)(r9 + (0)); /* 0x40a74: vldr s20, [r9] */
    *(float *)(r5 + (8)) = s1; /* 0x40a78: vstr s1, [r5, #8] */
    s2 = *(float *)(r5 + (32)); /* 0x40a7c: vldr s2, [r5, #32] */
    s0 = __builtin_fabsf(s20); /* 0x40a80: vabs.f32 s0, s20 */
    s2 = (s2 + s24); /* 0x40a84: vadd.f32 s2, s2, s24 */
    s0 = (s0 * s26); /* 0x40a88: vmul.f32 s0, s0, s26 */
    *(float *)(r5 + (32)) = s2; /* 0x40a8c: vstr s2, [r5, #32] */
    s3 = *(float *)(r5 + (16)); /* 0x40a90: vldr s3, [r5, #16] */
    s2 = *(float *)(r5 + (12)); /* 0x40a94: vldr s2, [r5, #12] */
    s0 = (s0 * s3); /* 0x40a98: vmul.f32 s0, s0, s3 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x40a9c: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40aa0: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L40b46; } /* 0x40aa4: ble 0x40b46 */
    s3 = s16; /* 0x40aa6: vmov.f32 s3, s16 */
    s2 = (s2 + s3); /* 0x40aaa: vadd.f32 s2, s2, s3 */
    *(float *)(r5 + (12)) = s2; /* 0x40aae: vstr s2, [r5, #12] */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x40ab2: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40ab6: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L40b5c; } /* 0x40aba: ble 0x40b5c */
    goto L40cc4; /* 0x40abc: b.w 0x40cc4 */
L40ac0: flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x40ac0: cmp r0, #0x0 */
    ; /* 0x40ac2: it eq */
    if (z) { s16 = 4.000000e+00f; } /* 0x40ac4: vmoveq.f32 s16, #4.000000e+00 */
    if (z) { goto L40b2c; } /* 0x40ac8: beq 0x40b2c */
    flags_sub(r0, 0x1, &n, &z, &c, &v); /* 0x40aca: cmp r0, #0x1 */
    ; /* 0x40acc: it eq */
    if (z) { s16 = 2.000000e+00f; } /* 0x40ace: vmoveq.f32 s16, #2.000000e+00 */
    if (z) { goto L40b2c; } /* 0x40ad2: beq 0x40b2c */
    flags_sub(r0, 0x2, &n, &z, &c, &v); /* 0x40ad4: cmp r0, #0x2 */
    ; /* 0x40ad6: it eq */
    if (z) { s16 = 3.000000e+00f; } /* 0x40ad8: vmoveq.f32 s16, #3.000000e+00 */
    if (z) { goto L40b2c; } /* 0x40adc: beq 0x40b2c */
    flags_sub(r0, 0x3, &n, &z, &c, &v); /* 0x40ade: cmp r0, #0x3 */
    ; /* 0x40ae0: it eq */
    if (z) { s16 = 0x1.5555540000000p+0f; } /* 0x40ae2: vldreq s16, [pc, #548] */
    if (z) { goto L40b2c; } /* 0x40ae6: beq 0x40b2c */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x40ae8: cmp r0, #0x4 */
    if (z) { goto L40b28; } /* 0x40aea: beq 0x40b28 */
    flags_sub(r0, 0x5, &n, &z, &c, &v); /* 0x40aec: cmp r0, #0x5 */
    ; /* 0x40aee: it eq */
    if (z) { s16 = 1.500000e+00f; } /* 0x40af0: vmoveq.f32 s16, #1.500000e+00 */
    if (z) { goto L40b2c; } /* 0x40af4: beq 0x40b2c */
    flags_sub(r0, 0x6, &n, &z, &c, &v); /* 0x40af6: cmp r0, #0x6 */
    ; /* 0x40af8: it eq */
    if (z) { s16 = 0x1.5555560000000p-1f; } /* 0x40afa: vldreq s16, [pc, #528] */
    if (z) { goto L40b2c; } /* 0x40afe: beq 0x40b2c */
    flags_sub(r0, 0x7, &n, &z, &c, &v); /* 0x40b00: cmp r0, #0x7 */
    ; /* 0x40b02: it eq */
    if (z) { s16 = s21; } /* 0x40b04: vmoveq.f32 s16, s21 */
    if (z) { goto L40b2c; } /* 0x40b08: beq 0x40b2c */
    flags_sub(r0, 0x8, &n, &z, &c, &v); /* 0x40b0a: cmp r0, #0x8 */
    ; /* 0x40b0c: it eq */
    if (z) { s16 = 7.500000e-01f; } /* 0x40b0e: vmoveq.f32 s16, #7.500000e-01 */
    if (z) { goto L40b2c; } /* 0x40b12: beq 0x40b2c */
    flags_sub(r0, 0x9, &n, &z, &c, &v); /* 0x40b14: cmp r0, #0x9 */
    ; /* 0x40b16: it eq */
    if (z) { s16 = 0x1.5555540000000p-2f; } /* 0x40b18: vldreq s16, [pc, #500] */
    if (z) { goto L40b2c; } /* 0x40b1c: beq 0x40b2c */
    flags_sub(r0, 0xa, &n, &z, &c, &v); /* 0x40b1e: cmp r0, #0xa */
    ; /* 0x40b20: it eq */
    if (z) { s16 = 2.500000e-01f; } /* 0x40b22: vmoveq.f32 s16, #2.500000e-01 */
    if (z) { goto L40b2c; } /* 0x40b26: beq 0x40b2c */
L40b28: s16 = s19; /* 0x40b28: vmov.f32 s16, s19 */
L40b2c: s0 = from_bits(r1); /* 0x40b2c: vmov s0, r1 */
    s1 = 0x1.60cccc0000000p+5f; /* 0x40b30: vldr s1, [pc, #480] */
    s0 = (float)to_bits(s0); /* 0x40b34: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x40b38: vmul.f32 s0, s0, s1 */
    s1 = (s0 * s16); /* 0x40b3c: vmul.f32 s1, s0, s16 */
    s0 = (s19 / s1); /* 0x40b40: vdiv.f32 s0, s19, s1 */
    goto L40a14; /* 0x40b44: b 0x40a14 */
L40b46: s3 = s23; /* 0x40b46: vmov.f32 s3, s23 */
    s2 = (s2 - s3); /* 0x40b4a: vsub.f32 s2, s2, s3 */
    *(float *)(r5 + (12)) = s2; /* 0x40b4e: vstr s2, [r5, #12] */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x40b52: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40b56: vmrs APSR_nzcv, fpscr */
    if (!c) { goto L40c58; } /* 0x40b5a: blo 0x40c58 */
L40b5c: r0 = *(AliasWord *)(r5 + (0xc)); /* 0x40b5c: ldr r0, [r5, #0xc] */
    s17 = from_bits(r0); /* 0x40b5e: vmov s17, r0 */
    r0 = to_bits(s17); /* 0x40b62: vmov r0, s17 */
    flags_sub(r0, 0x3f800000, &n, &z, &c, &v); /* 0x40b66: cmp.w r0, #0x3f800000 */
    if (!z && n == v) { goto L40c5a; } /* 0x40b6a: bgt 0x40c5a */
L40b6c: fn = (s17 < 0.0f); fz = (s17 == 0.0f); fv = (s17 != s17 || 0.0f != 0.0f); fc = !fn; /* 0x40b6c: vcmpe.f32 s17, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40b70: vmrs APSR_nzcv, fpscr */
    if (!c) { goto L40c5c; } /* 0x40b74: blo 0x40c5c */
    ; /* 0x40b76: nop  */
L40b78: s28 = (s19 / s1); /* 0x40b78: vdiv.f32 s28, s19, s1 */
    s0 = *(float *)(r5 + (0)); /* 0x40b7c: vldr s0, [r5] */
    s1 = (s1 * s27); /* 0x40b80: vmul.f32 s1, s1, s27 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x40b84: vcvt.f32.s32 s0, s0 */
    s0 = (s1 * s0); /* 0x40b88: vmul.f32 s0, s1, s0 */
    s0 = stock_lfo(s0, false); /* 0x40b8c: bl 0x405ec */
    r0 = *(AliasWord *)(r5 + (0)); /* 0x40b90: ldr r0, [r5] */
    s3 = -(s0); /* 0x40b92: vneg.f32 s3, s0 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x40b96: adds r0, r0, #0x1 */
    *(AliasWord *)(r5 + (0)) = r0; /* 0x40b98: str r0, [r5] */
    s1 = from_bits(r0); /* 0x40b9a: vmov s1, r0 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x40b9e: vcvt.f32.s32 s1, s1 */
    fn = (s1 < s28); fz = (s1 == s28); fv = (s1 != s1 || s28 != s28); fc = !fn; /* 0x40ba2: vcmpe.f32 s1, s28 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40ba6: vmrs APSR_nzcv, fpscr */
    ; /* 0x40baa: it ge */
    if (n == v) { *(AliasWord *)(r5 + (0)) = r7; } /* 0x40bac: strge r7, [r5] */
    s1 = s18; /* 0x40bae: vmov.f32 s1, s18 */
    s2 = (s0 + s19); /* 0x40bb2: vadd.f32 s2, s0, s19 */
    s3 = (s3 + s19); /* 0x40bb6: vadd.f32 s3, s3, s19 */
    s0 = (s19 - s17); /* 0x40bba: vsub.f32 s0, s19, s17 */
    r2 = *(AliasWord *)(r6 + (0)); /* 0x40bbe: ldr r2, [r6] */
    s2 = (s2 * s21); /* 0x40bc0: vmul.f32 s2, s2, s21 */
    s3 = (s3 * s21); /* 0x40bc4: vmul.f32 s3, s3, s21 */
    r0 = (uintptr_t)((uint8_t *)state + 60); /* 0x40bc8: ldr r0, [pc, #0x14c] */
    s4 = (s2 * s22); /* 0x40bca: vmul.f32 s4, s2, s22 */
    s2 = s1; /* 0x40bce: vmov.f32 s2, s1 */
    s3 = (s3 * s22); /* 0x40bd2: vmul.f32 s3, s3, s22 */
    r3 = r0 + (((uint32_t)r2 << 2)); /* 0x40bd6: add.w r3, r0, r2, lsl #2 */
    s2 = s2 + (s4 * s0); /* 0x40bda: vmla.f32 s2, s4, s0 */
    flags_add(r2, 0x1, &n, &z, &c, &v); r2 = r2 + (0x1); /* 0x40bde: adds r2, r2, #0x1 */
    s1 = s1 + (s3 * s0); /* 0x40be0: vmla.f32 s1, s3, s0 */
    *(float *)(r3 + (0)) = s20; /* 0x40be4: vstr s20, [r3] */
    flags_sub(r2, 0xf9, &n, &z, &c, &v); /* 0x40be8: cmp r2, #0xf9 */
    *(AliasWord *)(r6 + (0)) = r2; /* 0x40bea: str r2, [r6] */
    s0 = from_bits((uint32_t)truncate_signed(s2)); /* 0x40bec: vcvt.s32.f32 s0, s2 */
    s3 = s1; /* 0x40bf0: vmov.f32 s3, s1 */
    r1 = to_bits(s0); /* 0x40bf4: vmov r1, s0 */
    s0 = from_bits(r1); /* 0x40bf8: vmov s0, r1 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x40bfc: vcvt.f32.s32 s0, s0 */
    s0 = (s2 - s0); /* 0x40c00: vsub.f32 s0, s2, s0 */
    ; /* 0x40c04: it gt */
    if (!z && n == v) { *(AliasWord *)(r6 + (0)) = r7; } /* 0x40c06: strgt r7, [r6] */
    r2 = (uintptr_t)((uint8_t *)state + 52); /* 0x40c08: ldr r2, [pc, #0x110] */
    r3 = *(AliasWord *)(r6 + (0)); /* 0x40c0a: ldr r3, [r6] */
    flags_sub(r3, r1, &n, &z, &c, &v); r1 = r3 - (r1); /* 0x40c0c: subs r1, r3, r1 */
    *(AliasWord *)(r2 + (0)) = r1; /* 0x40c0e: str r1, [r2] */
    ; /* 0x40c10: itt mi */
    if (n) { r1 = r1 + (0xfa); } /* 0x40c12: addmi r1, #0xfa */
    if (n) { *(AliasWord *)(r2 + (0)) = r1; } /* 0x40c14: strmi r1, [r2] */
    r3 = r0 + (((uint32_t)r1 << 2)); /* 0x40c16: add.w r3, r0, r1, lsl #2 */
    flags_sub(r1, 0x1, &n, &z, &c, &v); r1 = r1 - (0x1); /* 0x40c1a: subs r1, r1, #0x1 */
    s1 = *(float *)(r3 + (0)); /* 0x40c1c: vldr s1, [r3] */
    *(AliasWord *)(r2 + (0)) = r1; /* 0x40c20: str r1, [r2] */
    ; /* 0x40c22: itt mi */
    if (n) { r1 = r1 + (0xfa); } /* 0x40c24: addmi r1, #0xfa */
    if (n) { *(AliasWord *)(r2 + (0)) = r1; } /* 0x40c26: strmi r1, [r2] */
    r0 = r0 + (((uint32_t)r1 << 2)); /* 0x40c28: add.w r0, r0, r1, lsl #2 */
    r1 = *(AliasWord *)(r6 + (0x4)); /* 0x40c2c: ldr r1, [r6, #0x4] */
    s4 = (s19 - s0); /* 0x40c2e: vsub.f32 s4, s19, s0 */
    s2 = *(float *)(r0 + (0)); /* 0x40c32: vldr s2, [r0] */
    r3 = r8 + (((uint32_t)r1 << 2)); /* 0x40c36: add.w r3, r8, r1, lsl #2 */
    s0 = (s2 * s0); /* 0x40c3a: vmul.f32 s0, s2, s0 */
    s0 = s0 + (s1 * s4); /* 0x40c3e: vmla.f32 s0, s1, s4 */
    s1 = from_bits((uint32_t)truncate_signed(s3)); /* 0x40c42: vcvt.s32.f32 s1, s3 */
    r0 = to_bits(s1); /* 0x40c46: vmov r0, s1 */
    s1 = from_bits(r0); /* 0x40c4a: vmov s1, r0 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x40c4e: vcvt.f32.s32 s1, s1 */
    s2 = (s3 - s1); /* 0x40c52: vsub.f32 s2, s3, s1 */
    goto L40c5e; /* 0x40c56: b 0x40c5e */
L40c58: goto L40cc4; /* 0x40c58: b 0x40cc4 */
L40c5a: goto L40cca; /* 0x40c5a: b 0x40cca */
L40c5c: goto L40cd0; /* 0x40c5c: b 0x40cd0 */
L40c5e: flags_add(r1, 0x1, &n, &z, &c, &v); r1 = r1 + (0x1); /* 0x40c5e: adds r1, r1, #0x1 */
    *(float *)(r3 + (0)) = s20; /* 0x40c60: vstr s20, [r3] */
    flags_sub(r1, 0xf9, &n, &z, &c, &v); /* 0x40c64: cmp r1, #0xf9 */
    *(AliasWord *)(r6 + (0x4)) = r1; /* 0x40c66: str r1, [r6, #0x4] */
    ; /* 0x40c68: it gt */
    if (!z && n == v) { *(AliasWord *)(r6 + (0x4)) = r7; } /* 0x40c6a: strgt r7, [r6, #0x4] */
    r1 = *(AliasWord *)(r6 + (0x4)); /* 0x40c6c: ldr r1, [r6, #0x4] */
    flags_sub(r1, r0, &n, &z, &c, &v); r0 = r1 - (r0); /* 0x40c6e: subs r0, r1, r0 */
    *(AliasWord *)(r2 + (0x4)) = r0; /* 0x40c70: str r0, [r2, #0x4] */
    ; /* 0x40c72: itt mi */
    if (n) { r0 = r0 + (0xfa); } /* 0x40c74: addmi r0, #0xfa */
    if (n) { *(AliasWord *)(r2 + (0x4)) = r0; } /* 0x40c76: strmi r0, [r2, #0x4] */
    r1 = r8 + (((uint32_t)r0 << 2)); /* 0x40c78: add.w r1, r8, r0, lsl #2 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); r0 = r0 - (0x1); /* 0x40c7c: subs r0, r0, #0x1 */
    s3 = *(float *)(r1 + (0)); /* 0x40c7e: vldr s3, [r1] */
    *(AliasWord *)(r2 + (0x4)) = r0; /* 0x40c82: str r0, [r2, #0x4] */
    ; /* 0x40c84: itt mi */
    if (n) { r0 = r0 + (0xfa); } /* 0x40c86: addmi r0, #0xfa */
    if (n) { *(AliasWord *)(r2 + (0x4)) = r0; } /* 0x40c88: strmi r0, [r2, #0x4] */
    r0 = r8 + (((uint32_t)r0 << 2)); /* 0x40c8a: add.w r0, r8, r0, lsl #2 */
    s4 = (s19 - s2); /* 0x40c8e: vsub.f32 s4, s19, s2 */
    s1 = *(float *)(r0 + (0)); /* 0x40c92: vldr s1, [r0] */
    s2 = (s1 * s2); /* 0x40c96: vmul.f32 s2, s1, s2 */
    s1 = *(float *)(r5 + (32)); /* 0x40c9a: vldr s1, [r5, #32] */
    s2 = s2 + (s3 * s4); /* 0x40c9e: vmla.f32 s2, s3, s4 */
    s0 = (s0 * s1); /* 0x40ca2: vmul.f32 s0, s0, s1 */
    *(float *)(r9 + (0)) = s0; /* 0x40ca6: vstr s0, [r9] */
    s1 = (s2 * s1); /* 0x40caa: vmul.f32 s1, s2, s1 */
    *(float *)(r9 + (4)) = s1; /* 0x40cae: vstr s1, [r9, #4] */
L40cb2: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x40cb2: adds r4, r4, #0x2 */
    flags_sub(r4, r10, &n, &z, &c, &v); /* 0x40cb4: cmp r4, r10 */
    if (n != v) { goto L40a5c; } /* 0x40cb6: blt.w 0x40a5c */
    ; /* 0x40cba: vpop {d8, d9, d10, d11, d12, d13, d14} */
    return; /* 0x40cc0: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
L40cc4: *(float *)(r5 + (12)) = s0; /* 0x40cc4: vstr s0, [r5, #12] */
    goto L40b5c; /* 0x40cc8: b 0x40b5c */
L40cca: s17 = s19; /* 0x40cca: vmov.f32 s17, s19 */
    goto L40b6c; /* 0x40cce: b 0x40b6c */
L40cd0: s17 = 0x0.0p+0f; /* 0x40cd0: vldr s17, [pc, #76] */
    goto L40b78; /* 0x40cd4: b 0x40b78 */
}

AMPERO_EFFECT(init, process);
