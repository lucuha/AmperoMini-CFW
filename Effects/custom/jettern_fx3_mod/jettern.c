/* C transcription of JetterN. Stock FX3_MOD SHA-256: d68944b99fff5be6870fc31e366e4fc031f9c856d892e60f18aa599e482e4560 */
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
    ; /* 0x408f8: push {r4, lr} */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x408fa: ldr r1, [pc, #0x90] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x408fc: ldr r4, [pc, #0x90] */
    ; /* 0x408fe: vpush {d8} */
    r2 = *(uint16_t *)(r0 + (0)); /* 0x40902: ldrh r2, [r0] */
    s1 = *(float *)(r1 + (0)); /* 0x40904: vldr s1, [r1] */
    s0 = from_bits(r2); /* 0x40908: vmov s0, r2 */
    s16 = 0x0.0p+0f; /* 0x4090c: vldr s16, [pc, #132] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x40910: movs r1, #0x0 */
    s0 = (float)to_bits(s0); /* 0x40912: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x40916: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (24)) = s0; /* 0x4091a: vstr s0, [r4, #24] */
    r2 = *(uint16_t *)(r0 + (0x2)); /* 0x4091e: ldrh r2, [r0, #0x2] */
    s0 = from_bits(r2); /* 0x40920: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x40924: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (32)) = s0; /* 0x40928: vstr s0, [r4, #32] */
    r2 = *(uint16_t *)(r0 + (0x4)); /* 0x4092c: ldrh r2, [r0, #0x4] */
    s0 = from_bits(r2); /* 0x4092e: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x40932: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x40936: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (40)) = s0; /* 0x4093a: vstr s0, [r4, #40] */
    r2 = *(uint16_t *)(r0 + (0x6)); /* 0x4093e: ldrh r2, [r0, #0x6] */
    s0 = from_bits(r2); /* 0x40940: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x40944: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x40948: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (48)) = s0; /* 0x4094c: vstr s0, [r4, #48] */
    r3 = *(uint16_t *)(r0 + (0x8)); /* 0x40950: ldrh r3, [r0, #0x8] */
    r0 = r4 + (0x3c); /* 0x40952: add.w r0, r4, #0x3c */
    r2 = r0 + (0x8); /* 0x40956: add.w r2, r0, #0x8 */
    s0 = from_bits(r3); /* 0x4095a: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x4095e: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (56)) = s0; /* 0x40962: vstr s0, [r4, #56] */
    *(AliasWord *)(r4 + (0)) = r1; /* 0x40966: str r1, [r4] */
    *(float *)(r4 + (8)) = s16; /* 0x40968: vstr s16, [r4, #8] */
    *(AliasWord *)(r0 + (0)) = r1; /* 0x4096c: str r1, [r0] */
    *(AliasWord *)(r0 + (0x4)) = r1; /* 0x4096e: str r1, [r0, #0x4] */
    *(AliasWord *)(r2 + (0)) = r1; /* 0x40970: str r1, [r2] */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x40972: ldr r0, [pc, #0x24] */
    *(AliasWord *)(r2 + (0x4)) = r1; /* 0x40974: str r1, [r2, #0x4] */
    r1 = 0x7d0; /* 0x40976: mov.w r1, #0x7d0 */
    memset((void*)r0, 0, r1); /* 0x4097a: bl 0x404b2 */
    *(float *)(r4 + (12)) = s16; /* 0x4097e: vstr s16, [r4, #12] */
    *(float *)(r4 + (16)) = s16; /* 0x40982: vstr s16, [r4, #16] */
    ; /* 0x40986: vpop {d8} */
    return; /* 0x4098a: pop {r4, pc} */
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
    ; /* 0x4099c: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r10 = r1; /* 0x409a0: mov r10, r1 */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x409a2: ldr r1, [pc, #0x3a4] */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x409a4: ldr r5, [pc, #0x3a4] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x409a6: movs r4, #0x0 */
    ; /* 0x409a8: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    s20 = 5.000000e-01f; /* 0x409ac: vmov.f32 s20, #5.000000e-01 */
    s19 = 1.000000e+00f; /* 0x409b0: vmov.f32 s19, #1.000000e+00 */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x409b4: ldrh r0, [r2] */
    s1 = *(float *)(r1 + (0)); /* 0x409b6: vldr s1, [r1] */
    s0 = from_bits(r0); /* 0x409ba: vmov s0, r0 */
    r11 = (uintptr_t)on; r3 = (uintptr_t)tap;
    s0 = (float)to_bits(s0); /* 0x409c2: vcvt.f32.u32 s0, s0 */
    s4 = (s0 * s1); /* 0x409c6: vmul.f32 s4, s0, s1 */
    *(float *)(r5 + (20)) = s4; /* 0x409ca: vstr s4, [r5, #20] */
    r0 = *(uint16_t *)(r2 + (0x2)); /* 0x409ce: ldrh r0, [r2, #0x2] */
    s0 = from_bits(r0); /* 0x409d0: vmov s0, r0 */
    s1 = (float)to_bits(s0); /* 0x409d4: vcvt.f32.u32 s1, s0 */
    *(float *)(r5 + (28)) = s1; /* 0x409d8: vstr s1, [r5, #28] */
    r0 = *(uint16_t *)(r2 + (0x4)); /* 0x409dc: ldrh r0, [r2, #0x4] */
    s2 = *(float *)(r1 + (0)); /* 0x409de: vldr s2, [r1] */
    s0 = from_bits(r0); /* 0x409e2: vmov s0, r0 */
    s1 = from_bits((uint32_t)truncate_signed(s1)); /* 0x409e6: vcvt.s32.f32 s1, s1 */
    s0 = (float)to_bits(s0); /* 0x409ea: vcvt.f32.u32 s0, s0 */
    s2 = (s0 * s2); /* 0x409ee: vmul.f32 s2, s0, s2 */
    *(float *)(r5 + (36)) = s2; /* 0x409f2: vstr s2, [r5, #36] */
    r0 = *(uint16_t *)(r2 + (0x6)); /* 0x409f6: ldrh r0, [r2, #0x6] */
    s3 = *(float *)(r1 + (0)); /* 0x409f8: vldr s3, [r1] */
    s0 = from_bits(r0); /* 0x409fc: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x40a00: vcvt.f32.u32 s0, s0 */
    s3 = (s0 * s3); /* 0x40a04: vmul.f32 s3, s0, s3 */
    *(float *)(r5 + (44)) = s3; /* 0x40a08: vstr s3, [r5, #44] */
    r0 = *(uint16_t *)(r2 + (0x8)); /* 0x40a0c: ldrh r0, [r2, #0x8] */
    s0 = from_bits(r0); /* 0x40a0e: vmov s0, r0 */
    r0 = to_bits(s1); /* 0x40a12: vmov r0, s1 */
    s0 = (float)to_bits(s0); /* 0x40a16: vcvt.f32.u32 s0, s0 */
    *(float *)(r5 + (52)) = s0; /* 0x40a1a: vstr s0, [r5, #52] */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x40a1e: vcvt.s32.f32 s0, s0 */
    r2 = *(uint16_t *)(r3 + (0)); /* 0x40a22: ldrh r2, [r3] */
    r1 = to_bits(s0); /* 0x40a24: vmov r1, s0 */
    flags_sub(r1, 0x1, &n, &z, &c, &v); /* 0x40a28: cmp r1, #0x1 */
    if (z) { goto L40caa; } /* 0x40a2a: beq.w 0x40caa */
    r1 = (uintptr_t)((const uint8_t *)rate_curve + 0); /* 0x40a2e: ldr r1, [pc, #0x320] */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x40a30: add.w r0, r1, r0, lsl #2 */
    s5 = 0x1.d6cb720000000p-13f; /* 0x40a34: vldr s5, [pc, #796] */
    s0 = 0x1.305a240000000p-19f; /* 0x40a38: vldr s0, [pc, #796] */
    s1 = *(float *)(r0 + (0)); /* 0x40a3c: vldr s1, [r0] */
    s0 = s0 + (s1 * s5); /* 0x40a40: vmla.f32 s0, s1, s5 */
L40a44: flags_sub(r10, 0x0, &n, &z, &c, &v); /* 0x40a44: cmp.w r10, #0x0 */
    s1 = 0x1.db8cda0000000p-13f; /* 0x40a48: vldr s1, [pc, #784] */
    *(float *)(r5 + (4)) = s0; /* 0x40a4c: vstr s0, [r5, #4] */
    s8 = *(float *)(r5 + (24)); /* 0x40a50: vldr s8, [r5, #24] */
    s7 = *(float *)(r5 + (8)); /* 0x40a54: vldr s7, [r5, #8] */
    s6 = *(float *)(r5 + (40)); /* 0x40a58: vldr s6, [r5, #40] */
    s5 = *(float *)(r5 + (48)); /* 0x40a5c: vldr s5, [r5, #48] */
    s4 = (s4 - s8); /* 0x40a60: vsub.f32 s4, s4, s8 */
    s0 = (s0 - s7); /* 0x40a64: vsub.f32 s0, s0, s7 */
    s2 = (s2 - s6); /* 0x40a68: vsub.f32 s2, s2, s6 */
    s3 = (s3 - s5); /* 0x40a6c: vsub.f32 s3, s3, s5 */
    s27 = (s4 * s1); /* 0x40a70: vmul.f32 s27, s4, s1 */
    s26 = (s0 * s1); /* 0x40a74: vmul.f32 s26, s0, s1 */
    s25 = (s2 * s1); /* 0x40a78: vmul.f32 s25, s2, s1 */
    s24 = (s3 * s1); /* 0x40a7c: vmul.f32 s24, s3, s1 */
    ; /* 0x40a80: ittt le */
    ; /* 0x40a82: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x40a88: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s29 = 0x1.921fb60000000p+2f; /* 0x40a8c: vldr s29, [pc, #720] */
    s30 = 0x1.a400000000000p+6f; /* 0x40a90: vldr s30, [pc, #720] */
    s21 = 5.000000e+00f; /* 0x40a94: vmov.f32 s21, #5.000000e+00 */
    s31 = 0x1.dc00000000000p+6f; /* 0x40a98: vldr s31, [pc, #716] */
    s22 = 1.300000e+01f; /* 0x40a9c: vmov.f32 s22, #1.300000e+01 */
    s17 = 0x1.b333340000000p+0f; /* 0x40aa0: vldr s17, [pc, #712] */
    s18 = -0x1.b333340000000p+0f; /* 0x40aa4: vldr s18, [pc, #712] */
    r6 = (uintptr_t)((uint8_t *)state + 60); /* 0x40aa8: ldr r6, [pc, #0x2c8] */
    r7 = 0x0; z = (r7 == 0); n = ((int32_t)r7 < 0); /* 0x40aaa: movs r7, #0x0 */
    s28 = 0x1.99999a0000000p-1f; /* 0x40aac: vldr s28, [pc, #712] */
    r8 = (uintptr_t)((uint8_t *)state + 1076); /* 0x40ab0: ldr.w r8, [pc, #0x2c8] */
L40ab4: r0 = *(uint8_t *)(r11 + (0)); /* 0x40ab4: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x40ab8: cmp r0, #0x0 */
    if (z) { goto L40c90; } /* 0x40aba: beq.w 0x40c90 */
    s0 = *(float *)(r5 + (24)); /* 0x40abe: vldr s0, [r5, #24] */
    r0 = (uintptr_t)data;
    s0 = (s0 + s27); /* 0x40ac4: vadd.f32 s0, s0, s27 */
    r9 = r0 + (((uint32_t)r4 << 2)); /* 0x40ac8: add.w r9, r0, r4, lsl #2 */
    s16 = *(float *)(r9 + (0)); /* 0x40acc: vldr s16, [r9] */
    *(float *)(r5 + (24)) = s0; /* 0x40ad0: vstr s0, [r5, #24] */
    s0 = *(float *)(r5 + (8)); /* 0x40ad4: vldr s0, [r5, #8] */
    s0 = (s0 + s26); /* 0x40ad8: vadd.f32 s0, s0, s26 */
    *(float *)(r5 + (8)) = s0; /* 0x40adc: vstr s0, [r5, #8] */
    s1 = *(float *)(r5 + (40)); /* 0x40ae0: vldr s1, [r5, #40] */
    s23 = (s19 / s0); /* 0x40ae4: vdiv.f32 s23, s19, s0 */
    s1 = (s1 + s25); /* 0x40ae8: vadd.f32 s1, s1, s25 */
    s0 = (s0 * s29); /* 0x40aec: vmul.f32 s0, s0, s29 */
    *(float *)(r5 + (40)) = s1; /* 0x40af0: vstr s1, [r5, #40] */
    s1 = *(float *)(r5 + (48)); /* 0x40af4: vldr s1, [r5, #48] */
    s1 = (s1 + s24); /* 0x40af8: vadd.f32 s1, s1, s24 */
    *(float *)(r5 + (48)) = s1; /* 0x40afc: vstr s1, [r5, #48] */
    s1 = *(float *)(r5 + (0)); /* 0x40b00: vldr s1, [r5] */
    s1 = (float)(int32_t)to_bits(s1); /* 0x40b04: vcvt.f32.s32 s1, s1 */
    s0 = (s0 * s1); /* 0x40b08: vmul.f32 s0, s0, s1 */
    s0 = stock_lfo(s0, false); /* 0x40b0c: bl 0x405ec */
    r0 = *(AliasWord *)(r5 + (0)); /* 0x40b10: ldr r0, [r5] */
    s3 = -(s0); /* 0x40b12: vneg.f32 s3, s0 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x40b16: adds r0, r0, #0x1 */
    *(AliasWord *)(r5 + (0)) = r0; /* 0x40b18: str r0, [r5] */
    s1 = from_bits(r0); /* 0x40b1a: vmov s1, r0 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x40b1e: vcvt.f32.s32 s1, s1 */
    fn = (s1 < s23); fz = (s1 == s23); fv = (s1 != s1 || s23 != s23); fc = !fn; /* 0x40b22: vcmpe.f32 s1, s23 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40b26: vmrs APSR_nzcv, fpscr */
    ; /* 0x40b2a: it ge */
    if (n == v) { *(AliasWord *)(r5 + (0)) = r7; } /* 0x40b2c: strge r7, [r5] */
    s2 = s21; /* 0x40b2e: vmov.f32 s2, s21 */
    s1 = *(float *)(r5 + (24)); /* 0x40b32: vldr s1, [r5, #24] */
    s4 = s22; /* 0x40b36: vmov.f32 s4, s22 */
    s7 = *(float *)(r5 + (12)); /* 0x40b3a: vldr s7, [r5, #12] */
    s5 = *(float *)(r5 + (48)); /* 0x40b3e: vldr s5, [r5, #48] */
    s4 = s4 + (s1 * s31); /* 0x40b42: vmla.f32 s4, s1, s31 */
    s1 = s16; /* 0x40b46: vmov.f32 s1, s16 */
    s8 = *(float *)(r5 + (40)); /* 0x40b4a: vldr s8, [r5, #40] */
    s1 = s1 - (s7 * s5); /* 0x40b4e: vmls.f32 s1, s7, s5 */
    s6 = *(float *)(r5 + (16)); /* 0x40b52: vldr s6, [r5, #16] */
    s7 = (s0 + s19); /* 0x40b56: vadd.f32 s7, s0, s19 */
    s3 = (s3 + s19); /* 0x40b5a: vadd.f32 s3, s3, s19 */
    s0 = s16; /* 0x40b5e: vmov.f32 s0, s16 */
    s2 = s2 + (s8 * s30); /* 0x40b62: vmla.f32 s2, s8, s30 */
    s0 = s0 - (s6 * s5); /* 0x40b66: vmls.f32 s0, s6, s5 */
    s6 = (s7 * s20); /* 0x40b6a: vmul.f32 s6, s7, s20 */
    s5 = (s3 * s20); /* 0x40b6e: vmul.f32 s5, s3, s20 */
    fn = (s1 < s17); fz = (s1 == s17); fv = (s1 != s1 || s17 != s17); fc = !fn; /* 0x40b72: vcmpe.f32 s1, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40b76: vmrs APSR_nzcv, fpscr */
    s3 = s2; /* 0x40b7a: vmov.f32 s3, s2 */
    s2 = s2 + (s4 * s5); /* 0x40b7e: vmla.f32 s2, s4, s5 */
    s3 = s3 + (s4 * s6); /* 0x40b82: vmla.f32 s3, s4, s6 */
    if (!z && n == v) { goto L40d30; } /* 0x40b86: bgt.w 0x40d30 */
    ; /* 0x40b8a: nop  */
L40b8c: fn = (s1 < s18); fz = (s1 == s18); fv = (s1 != s1 || s18 != s18); fc = !fn; /* 0x40b8c: vcmpe.f32 s1, s18 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40b90: vmrs APSR_nzcv, fpscr */
    if (!c) { goto L40c94; } /* 0x40b94: blo 0x40c94 */
    ; /* 0x40b96: nop  */
L40b98: s4 = s17; /* 0x40b98: vmov.f32 s4, s17 */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x40b9c: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40ba0: vmrs APSR_nzcv, fpscr */
    if (!z && n == v) { goto L40c96; } /* 0x40ba4: bgt 0x40c96 */
    ; /* 0x40ba6: nop  */
L40ba8: fn = (s0 < s18); fz = (s0 == s18); fv = (s0 != s0 || s18 != s18); fc = !fn; /* 0x40ba8: vcmpe.f32 s0, s18 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40bac: vmrs APSR_nzcv, fpscr */
    if (!c) { goto L40c98; } /* 0x40bb0: blo 0x40c98 */
    ; /* 0x40bb2: nop  */
L40bb4: s4 = from_bits((uint32_t)truncate_signed(s3)); /* 0x40bb4: vcvt.s32.f32 s4, s3 */
    r2 = *(AliasWord *)(r6 + (0)); /* 0x40bb8: ldr r2, [r6] */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x40bba: ldr r0, [pc, #0x1c4] */
    r1 = to_bits(s4); /* 0x40bbc: vmov r1, s4 */
    r3 = r0 + (((uint32_t)r2 << 2)); /* 0x40bc0: add.w r3, r0, r2, lsl #2 */
    flags_add(r2, 0x1, &n, &z, &c, &v); r2 = r2 + (0x1); /* 0x40bc4: adds r2, r2, #0x1 */
    s4 = from_bits(r1); /* 0x40bc6: vmov s4, r1 */
    *(float *)(r3 + (0)) = s1; /* 0x40bca: vstr s1, [r3] */
    flags_sub(r2, 0xf9, &n, &z, &c, &v); /* 0x40bce: cmp r2, #0xf9 */
    *(AliasWord *)(r6 + (0)) = r2; /* 0x40bd0: str r2, [r6] */
    s4 = (float)(int32_t)to_bits(s4); /* 0x40bd2: vcvt.f32.s32 s4, s4 */
    s3 = (s3 - s4); /* 0x40bd6: vsub.f32 s3, s3, s4 */
    ; /* 0x40bda: it gt */
    if (!z && n == v) { *(AliasWord *)(r6 + (0)) = r7; } /* 0x40bdc: strgt r7, [r6] */
    r2 = (uintptr_t)((uint8_t *)state + 68); /* 0x40bde: ldr r2, [pc, #0x1a4] */
    r3 = *(AliasWord *)(r6 + (0)); /* 0x40be0: ldr r3, [r6] */
    flags_sub(r3, r1, &n, &z, &c, &v); r1 = r3 - (r1); /* 0x40be2: subs r1, r3, r1 */
    *(AliasWord *)(r2 + (0)) = r1; /* 0x40be4: str r1, [r2] */
    ; /* 0x40be6: itt mi */
    if (n) { r1 = r1 + (0xfa); } /* 0x40be8: addmi r1, #0xfa */
    if (n) { *(AliasWord *)(r2 + (0)) = r1; } /* 0x40bea: strmi r1, [r2] */
    r3 = r0 + (((uint32_t)r1 << 2)); /* 0x40bec: add.w r3, r0, r1, lsl #2 */
    flags_sub(r1, 0x1, &n, &z, &c, &v); r1 = r1 - (0x1); /* 0x40bf0: subs r1, r1, #0x1 */
    s4 = *(float *)(r3 + (0)); /* 0x40bf2: vldr s4, [r3] */
    *(AliasWord *)(r2 + (0)) = r1; /* 0x40bf6: str r1, [r2] */
    ; /* 0x40bf8: itt mi */
    if (n) { r1 = r1 + (0xfa); } /* 0x40bfa: addmi r1, #0xfa */
    if (n) { *(AliasWord *)(r2 + (0)) = r1; } /* 0x40bfc: strmi r1, [r2] */
    r0 = r0 + (((uint32_t)r1 << 2)); /* 0x40bfe: add.w r0, r0, r1, lsl #2 */
    s5 = (s19 - s3); /* 0x40c02: vsub.f32 s5, s19, s3 */
    s1 = *(float *)(r0 + (0)); /* 0x40c06: vldr s1, [r0] */
    s3 = (s1 * s3); /* 0x40c0a: vmul.f32 s3, s1, s3 */
    s1 = from_bits((uint32_t)truncate_signed(s2)); /* 0x40c0e: vcvt.s32.f32 s1, s2 */
    s3 = s3 + (s4 * s5); /* 0x40c12: vmla.f32 s3, s4, s5 */
    r0 = to_bits(s1); /* 0x40c16: vmov r0, s1 */
    s1 = from_bits(r0); /* 0x40c1a: vmov s1, r0 */
    *(float *)(r5 + (12)) = s3; /* 0x40c1e: vstr s3, [r5, #12] */
    r1 = *(AliasWord *)(r6 + (0x4)); /* 0x40c22: ldr r1, [r6, #0x4] */
    s1 = (float)(int32_t)to_bits(s1); /* 0x40c24: vcvt.f32.s32 s1, s1 */
    r3 = r8 + (((uint32_t)r1 << 2)); /* 0x40c28: add.w r3, r8, r1, lsl #2 */
    flags_add(r1, 0x1, &n, &z, &c, &v); r1 = r1 + (0x1); /* 0x40c2c: adds r1, r1, #0x1 */
    s1 = (s2 - s1); /* 0x40c2e: vsub.f32 s1, s2, s1 */
    *(float *)(r3 + (0)) = s0; /* 0x40c32: vstr s0, [r3] */
    flags_sub(r1, 0xf9, &n, &z, &c, &v); /* 0x40c36: cmp r1, #0xf9 */
    *(AliasWord *)(r6 + (0x4)) = r1; /* 0x40c38: str r1, [r6, #0x4] */
    ; /* 0x40c3a: it gt */
    if (!z && n == v) { *(AliasWord *)(r6 + (0x4)) = r7; } /* 0x40c3c: strgt r7, [r6, #0x4] */
    r1 = *(AliasWord *)(r6 + (0x4)); /* 0x40c3e: ldr r1, [r6, #0x4] */
    flags_sub(r1, r0, &n, &z, &c, &v); r0 = r1 - (r0); /* 0x40c40: subs r0, r1, r0 */
    *(AliasWord *)(r2 + (0x4)) = r0; /* 0x40c42: str r0, [r2, #0x4] */
    ; /* 0x40c44: itt mi */
    if (n) { r0 = r0 + (0xfa); } /* 0x40c46: addmi r0, #0xfa */
    if (n) { *(AliasWord *)(r2 + (0x4)) = r0; } /* 0x40c48: strmi r0, [r2, #0x4] */
    r1 = r8 + (((uint32_t)r0 << 2)); /* 0x40c4a: add.w r1, r8, r0, lsl #2 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); r0 = r0 - (0x1); /* 0x40c4e: subs r0, r0, #0x1 */
    s2 = *(float *)(r1 + (0)); /* 0x40c50: vldr s2, [r1] */
    *(AliasWord *)(r2 + (0x4)) = r0; /* 0x40c54: str r0, [r2, #0x4] */
    ; /* 0x40c56: itt mi */
    if (n) { r0 = r0 + (0xfa); } /* 0x40c58: addmi r0, #0xfa */
    if (n) { *(AliasWord *)(r2 + (0x4)) = r0; } /* 0x40c5a: strmi r0, [r2, #0x4] */
    r0 = r8 + (((uint32_t)r0 << 2)); /* 0x40c5c: add.w r0, r8, r0, lsl #2 */
    s4 = (s19 - s1); /* 0x40c60: vsub.f32 s4, s19, s1 */
    s0 = *(float *)(r0 + (0)); /* 0x40c64: vldr s0, [r0] */
    s1 = (s0 * s1); /* 0x40c68: vmul.f32 s1, s0, s1 */
    s1 = s1 + (s2 * s4); /* 0x40c6c: vmla.f32 s1, s2, s4 */
    s4 = 0x1.6666660000000p-1f; /* 0x40c70: vldr s4, [pc, #276] */
    s2 = (s16 * s28); /* 0x40c74: vmul.f32 s2, s16, s28 */
    *(float *)(r5 + (16)) = s1; /* 0x40c78: vstr s1, [r5, #16] */
    s0 = s2; /* 0x40c7c: vmov.f32 s0, s2 */
    s2 = s2 + (s3 * s4); /* 0x40c80: vmla.f32 s2, s3, s4 */
    s0 = s0 + (s1 * s4); /* 0x40c84: vmla.f32 s0, s1, s4 */
    *(float *)(r9 + (0)) = s2; /* 0x40c88: vstr s2, [r9] */
    *(float *)(r9 + (4)) = s0; /* 0x40c8c: vstr s0, [r9, #4] */
L40c90: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x40c90: adds r4, r4, #0x2 */
    goto L40c9a; /* 0x40c92: b 0x40c9a */
L40c94: goto L40d36; /* 0x40c94: b 0x40d36 */
L40c96: goto L40d3c; /* 0x40c96: b 0x40d3c */
L40c98: goto L40d42; /* 0x40c98: b 0x40d42 */
L40c9a: flags_sub(r4, r10, &n, &z, &c, &v); /* 0x40c9a: cmp r4, r10 */
    if (n != v) { goto L40ab4; } /* 0x40c9c: blt.w 0x40ab4 */
    ; /* 0x40ca0: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x40ca6: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
L40caa: flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x40caa: cmp r0, #0x0 */
    ; /* 0x40cac: it eq */
    if (z) { s0 = 4.000000e+00f; } /* 0x40cae: vmoveq.f32 s0, #4.000000e+00 */
    if (z) { goto L40d16; } /* 0x40cb2: beq 0x40d16 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); /* 0x40cb4: cmp r0, #0x1 */
    ; /* 0x40cb6: it eq */
    if (z) { s0 = 2.000000e+00f; } /* 0x40cb8: vmoveq.f32 s0, #2.000000e+00 */
    if (z) { goto L40d16; } /* 0x40cbc: beq 0x40d16 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); /* 0x40cbe: cmp r0, #0x2 */
    ; /* 0x40cc0: it eq */
    if (z) { s0 = 3.000000e+00f; } /* 0x40cc2: vmoveq.f32 s0, #3.000000e+00 */
    if (z) { goto L40d16; } /* 0x40cc6: beq 0x40d16 */
    flags_sub(r0, 0x3, &n, &z, &c, &v); /* 0x40cc8: cmp r0, #0x3 */
    ; /* 0x40cca: it eq */
    if (z) { s0 = 0x1.5555540000000p+0f; } /* 0x40ccc: vldreq s0, [pc, #188] */
    if (z) { goto L40d16; } /* 0x40cd0: beq 0x40d16 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x40cd2: cmp r0, #0x4 */
    if (z) { goto L40d12; } /* 0x40cd4: beq 0x40d12 */
    flags_sub(r0, 0x5, &n, &z, &c, &v); /* 0x40cd6: cmp r0, #0x5 */
    ; /* 0x40cd8: it eq */
    if (z) { s0 = 1.500000e+00f; } /* 0x40cda: vmoveq.f32 s0, #1.500000e+00 */
    if (z) { goto L40d16; } /* 0x40cde: beq 0x40d16 */
    flags_sub(r0, 0x6, &n, &z, &c, &v); /* 0x40ce0: cmp r0, #0x6 */
    ; /* 0x40ce2: it eq */
    if (z) { s0 = 0x1.5555560000000p-1f; } /* 0x40ce4: vldreq s0, [pc, #168] */
    if (z) { goto L40d16; } /* 0x40ce8: beq 0x40d16 */
    flags_sub(r0, 0x7, &n, &z, &c, &v); /* 0x40cea: cmp r0, #0x7 */
    ; /* 0x40cec: it eq */
    if (z) { s0 = s20; } /* 0x40cee: vmoveq.f32 s0, s20 */
    if (z) { goto L40d16; } /* 0x40cf2: beq 0x40d16 */
    flags_sub(r0, 0x8, &n, &z, &c, &v); /* 0x40cf4: cmp r0, #0x8 */
    ; /* 0x40cf6: it eq */
    if (z) { s0 = 7.500000e-01f; } /* 0x40cf8: vmoveq.f32 s0, #7.500000e-01 */
    if (z) { goto L40d16; } /* 0x40cfc: beq 0x40d16 */
    flags_sub(r0, 0x9, &n, &z, &c, &v); /* 0x40cfe: cmp r0, #0x9 */
    ; /* 0x40d00: it eq */
    if (z) { s0 = 0x1.5555540000000p-2f; } /* 0x40d02: vldreq s0, [pc, #144] */
    if (z) { goto L40d16; } /* 0x40d06: beq 0x40d16 */
    flags_sub(r0, 0xa, &n, &z, &c, &v); /* 0x40d08: cmp r0, #0xa */
    ; /* 0x40d0a: it eq */
    if (z) { s0 = 2.500000e-01f; } /* 0x40d0c: vmoveq.f32 s0, #2.500000e-01 */
    if (z) { goto L40d16; } /* 0x40d10: beq 0x40d16 */
L40d12: s0 = s19; /* 0x40d12: vmov.f32 s0, s19 */
L40d16: s1 = from_bits(r2); /* 0x40d16: vmov s1, r2 */
    s5 = 0x1.60cccc0000000p+5f; /* 0x40d1a: vldr s5, [pc, #124] */
    s1 = (float)to_bits(s1); /* 0x40d1e: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s5); /* 0x40d22: vmul.f32 s1, s1, s5 */
    s1 = (s1 * s0); /* 0x40d26: vmul.f32 s1, s1, s0 */
    s0 = (s19 / s1); /* 0x40d2a: vdiv.f32 s0, s19, s1 */
    goto L40a44; /* 0x40d2e: b 0x40a44 */
L40d30: s1 = s17; /* 0x40d30: vmov.f32 s1, s17 */
    goto L40b8c; /* 0x40d34: b 0x40b8c */
L40d36: s1 = s18; /* 0x40d36: vmov.f32 s1, s18 */
    goto L40b98; /* 0x40d3a: b 0x40b98 */
L40d3c: s0 = s17; /* 0x40d3c: vmov.f32 s0, s17 */
    goto L40ba8; /* 0x40d40: b 0x40ba8 */
L40d42: s0 = s18; /* 0x40d42: vmov.f32 s0, s18 */
    goto L40bb4; /* 0x40d46: b 0x40bb4 */
}

AMPERO_EFFECT(init, process);
