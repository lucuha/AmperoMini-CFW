/* C transcription of TremJet. Stock FX3_MOD SHA-256: 24593a1a2c7b6a9f964f7a4a7e906776fe0a15cf04c4d1a57f9ddbc4a0275c3e */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[440];

#include "mix.h"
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
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s16 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x408f8: push {r4, lr} */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x408fa: ldr r1, [pc, #0xb4] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x408fc: ldr r4, [pc, #0xb4] */
    ; /* 0x408fe: vpush {d8} */
    r2 = *(uint16_t *)(r0 + (0)); /* 0x40902: ldrh r2, [r0] */
    s1 = *(float *)(r1 + (0)); /* 0x40904: vldr s1, [r1] */
    s0 = from_bits(r2); /* 0x40908: vmov s0, r2 */
    s16 = 0x0.0p+0f; /* 0x4090c: vldr s16, [pc, #168] */
    s0 = (float)to_bits(s0); /* 0x40910: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x40914: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (28)) = s0; /* 0x40918: vstr s0, [r4, #28] */
    r2 = *(uint16_t *)(r0 + (0x2)); /* 0x4091c: ldrh r2, [r0, #0x2] */
    s0 = from_bits(r2); /* 0x4091e: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x40922: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (36)) = s0; /* 0x40926: vstr s0, [r4, #36] */
    r2 = *(uint16_t *)(r0 + (0x4)); /* 0x4092a: ldrh r2, [r0, #0x4] */
    s0 = from_bits(r2); /* 0x4092c: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x40930: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x40934: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (44)) = s0; /* 0x40938: vstr s0, [r4, #44] */
    r2 = *(uint16_t *)(r0 + (0x6)); /* 0x4093c: ldrh r2, [r0, #0x6] */
    s0 = from_bits(r2); /* 0x4093e: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x40942: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x40946: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (52)) = s0; /* 0x4094a: vstr s0, [r4, #52] */
    r1 = *(uint16_t *)(r0 + (0x8)); /* 0x4094e: ldrh r1, [r0, #0x8] */
    s0 = from_bits(r1); /* 0x40950: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x40954: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (60)) = s0; /* 0x40958: vstr s0, [r4, #60] */
    r1 = *(uint16_t *)(r0 + (0xa)); /* 0x4095c: ldrh r1, [r0, #0xa] */
    s0 = from_bits(r1); /* 0x4095e: vmov s0, r1 */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x40962: movs r1, #0x0 */
    s0 = (float)to_bits(s0); /* 0x40964: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (68)) = s0; /* 0x40968: vstr s0, [r4, #68] */
    r2 = *(uint16_t *)(r0 + (0xc)); /* 0x4096c: ldrh r2, [r0, #0xc] */
    r0 = r4 + (0x50); /* 0x4096e: add.w r0, r4, #0x50 */
    s0 = from_bits(r2); /* 0x40972: vmov s0, r2 */
    r2 = r0 + (0x8); /* 0x40976: add.w r2, r0, #0x8 */
    s0 = (float)to_bits(s0); /* 0x4097a: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (76)) = s0; /* 0x4097e: vstr s0, [r4, #76] */
    *(AliasWord *)(r4 + (0)) = r1; /* 0x40982: str r1, [r4] */
    *(AliasWord *)(r4 + (0x4)) = r1; /* 0x40984: str r1, [r4, #0x4] */
    *(float *)(r4 + (8)) = s16; /* 0x40986: vstr s16, [r4, #8] */
    *(float *)(r4 + (12)) = s16; /* 0x4098a: vstr s16, [r4, #12] */
    *(AliasWord *)(r0 + (0)) = r1; /* 0x4098e: str r1, [r0] */
    *(AliasWord *)(r0 + (0x4)) = r1; /* 0x40990: str r1, [r0, #0x4] */
    *(AliasWord *)(r2 + (0)) = r1; /* 0x40992: str r1, [r2] */
    r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x40994: ldr r0, [pc, #0x24] */
    *(AliasWord *)(r2 + (0x4)) = r1; /* 0x40996: str r1, [r2, #0x4] */
    r1 = 0x640; /* 0x40998: mov.w r1, #0x640 */
    memset((void*)r0, 0, r1); /* 0x4099c: bl 0x404b2 */
    *(float *)(r4 + (16)) = s16; /* 0x409a0: vstr s16, [r4, #16] */
    *(float *)(r4 + (20)) = s16; /* 0x409a4: vstr s16, [r4, #20] */
    ; /* 0x409a8: vpop {d8} */
    return; /* 0x409ac: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x409c0: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r10 = r1; /* 0x409c4: mov r10, r1 */
    ; /* 0x409c6: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r11 = (uintptr_t)on; r0 = (uintptr_t)tap;
    r1 = *(uint16_t *)(r2 + (0)); /* 0x409ce: ldrh r1, [r2] */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x409d0: ldr r5, [pc, #0x3f4] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x409d2: movs r4, #0x0 */
    s0 = from_bits(r1); /* 0x409d4: vmov s0, r1 */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x409d8: ldr r1, [pc, #0x3f0] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x409da: ldr r3, [pc, #0x3f0] */
    s0 = (float)to_bits(s0); /* 0x409dc: vcvt.f32.u32 s0, s0 */
    s1 = *(float *)(r1 + (0)); /* 0x409e0: vldr s1, [r1] */
    s7 = 4.000000e+00f; /* 0x409e4: vmov.f32 s7, #4.000000e+00 */
    s8 = 2.000000e+00f; /* 0x409e8: vmov.f32 s8, #2.000000e+00 */
    s14 = (s0 * s1); /* 0x409ec: vmul.f32 s14, s0, s1 */
    s9 = 3.000000e+00f; /* 0x409f0: vmov.f32 s9, #3.000000e+00 */
    *(float *)(r5 + (24)) = s14; /* 0x409f4: vstr s14, [r5, #24] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x409f8: ldrh r1, [r2, #0x2] */
    s0 = from_bits(r1); /* 0x409fa: vmov s0, r1 */
    s1 = (float)to_bits(s0); /* 0x409fe: vcvt.f32.u32 s1, s0 */
    *(float *)(r5 + (32)) = s1; /* 0x40a02: vstr s1, [r5, #32] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x40a06: ldrh r1, [r2, #0x4] */
    s2 = *(float *)(r3 + (0)); /* 0x40a08: vldr s2, [r3] */
    s0 = from_bits(r1); /* 0x40a0c: vmov s0, r1 */
    s1 = from_bits((uint32_t)truncate_signed(s1)); /* 0x40a10: vcvt.s32.f32 s1, s1 */
    s0 = (float)to_bits(s0); /* 0x40a14: vcvt.f32.u32 s0, s0 */
    s13 = (s0 * s2); /* 0x40a18: vmul.f32 s13, s0, s2 */
    *(float *)(r5 + (40)) = s13; /* 0x40a1c: vstr s13, [r5, #40] */
    r1 = *(uint16_t *)(r2 + (0x6)); /* 0x40a20: ldrh r1, [r2, #0x6] */
    s2 = *(float *)(r3 + (0)); /* 0x40a22: vldr s2, [r3] */
    s0 = from_bits(r1); /* 0x40a26: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x40a2a: vcvt.f32.u32 s0, s0 */
    s12 = (s0 * s2); /* 0x40a2e: vmul.f32 s12, s0, s2 */
    *(float *)(r5 + (48)) = s12; /* 0x40a32: vstr s12, [r5, #48] */
    r1 = *(uint16_t *)(r2 + (0x8)); /* 0x40a36: ldrh r1, [r2, #0x8] */
    s0 = from_bits(r1); /* 0x40a38: vmov s0, r1 */
    s16 = (float)to_bits(s0); /* 0x40a3c: vcvt.f32.u32 s16, s0 */
    *(float *)(r5 + (56)) = s16; /* 0x40a40: vstr s16, [r5, #56] */
    r1 = *(uint16_t *)(r2 + (0xa)); /* 0x40a44: ldrh r1, [r2, #0xa] */
    s0 = from_bits(r1); /* 0x40a46: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x40a4a: vcvt.f32.u32 s0, s0 */
    *(float *)(r5 + (64)) = s0; /* 0x40a4e: vstr s0, [r5, #64] */
    r1 = *(uint16_t *)(r2 + (0xc)); /* 0x40a52: ldrh r1, [r2, #0xc] */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x40a54: vcvt.s32.f32 s0, s0 */
    s2 = from_bits(r1); /* 0x40a58: vmov s2, r1 */
    r2 = to_bits(s0); /* 0x40a5c: vmov r2, s0 */
    s17 = (float)to_bits(s2); /* 0x40a60: vcvt.f32.u32 s17, s2 */
    flags_sub(r2, 0x1, &n, &z, &c, &v); /* 0x40a64: cmp r2, #0x1 */
    *(float *)(r5 + (72)) = s17; /* 0x40a66: vstr s17, [r5, #72] */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x40a6a: ldrh r1, [r0] */
    r0 = to_bits(s1); /* 0x40a6c: vmov r0, s1 */
    s3 = 0x1.5555540000000p+0f; /* 0x40a70: vldr s3, [pc, #860] */
    s6 = 1.500000e+00f; /* 0x40a74: vmov.f32 s6, #1.500000e+00 */
    s4 = 0x1.5555560000000p-1f; /* 0x40a78: vldr s4, [pc, #856] */
    s10 = 7.500000e-01f; /* 0x40a7c: vmov.f32 s10, #7.500000e-01 */
    s11 = 0x1.5555540000000p-2f; /* 0x40a80: vldr s11, [pc, #852] */
    r3 = (uintptr_t)((const uint8_t *)rate_curve + 0); /* 0x40a84: ldr r3, [pc, #0x354] */
    s5 = 2.500000e-01f; /* 0x40a86: vmov.f32 s5, #2.500000e-01 */
    s15 = 0x1.d6cb720000000p-13f; /* 0x40a8a: vldr s15, [pc, #852] */
    s2 = 0x1.305a240000000p-19f; /* 0x40a8e: vldr s2, [pc, #852] */
    s31 = 5.000000e-01f; /* 0x40a92: vmov.f32 s31, #5.000000e-01 */
    s30 = 0x1.60cccc0000000p+5f; /* 0x40a96: vldr s30, [pc, #848] */
    if (z) { goto L40e42; } /* 0x40a9a: beq.w 0x40e42 */
    r0 = r3 + (((uint32_t)r0 << 2)); /* 0x40a9e: add.w r0, r3, r0, lsl #2 */
    s1 = s2; /* 0x40aa2: vmov.f32 s1, s2 */
    s0 = *(float *)(r0 + (0)); /* 0x40aa6: vldr s0, [r0] */
    s1 = s1 + (s0 * s15); /* 0x40aaa: vmla.f32 s1, s0, s15 */
    ; /* 0x40aae: nop  */
L40ab0: s0 = from_bits((uint32_t)truncate_signed(s17)); /* 0x40ab0: vcvt.s32.f32 s0, s17 */
    s16 = from_bits((uint32_t)truncate_signed(s16)); /* 0x40ab4: vcvt.s32.f32 s16, s16 */
    r2 = to_bits(s0); /* 0x40ab8: vmov r2, s0 */
    r0 = to_bits(s16); /* 0x40abc: vmov r0, s16 */
    flags_sub(r2, 0x1, &n, &z, &c, &v); /* 0x40ac0: cmp r2, #0x1 */
    if (z) { goto L40ec8; } /* 0x40ac2: beq.w 0x40ec8 */
    r0 = r3 + (((uint32_t)r0 << 2)); /* 0x40ac6: add.w r0, r3, r0, lsl #2 */
    s0 = *(float *)(r0 + (0)); /* 0x40aca: vldr s0, [r0] */
    s2 = s2 + (s0 * s15); /* 0x40ace: vmla.f32 s2, s0, s15 */
    ; /* 0x40ad2: nop  */
L40ad4: s3 = *(float *)(r5 + (8)); /* 0x40ad4: vldr s3, [r5, #8] */
    s0 = 0x1.db8cda0000000p-13f; /* 0x40ad8: vldr s0, [pc, #784] */
    s4 = *(float *)(r5 + (28)); /* 0x40adc: vldr s4, [r5, #28] */
    s5 = *(float *)(r5 + (44)); /* 0x40ae0: vldr s5, [r5, #44] */
    s7 = *(float *)(r5 + (52)); /* 0x40ae4: vldr s7, [r5, #52] */
    s6 = *(float *)(r5 + (12)); /* 0x40ae8: vldr s6, [r5, #12] */
    s3 = (s1 - s3); /* 0x40aec: vsub.f32 s3, s1, s3 */
    s4 = (s14 - s4); /* 0x40af0: vsub.f32 s4, s14, s4 */
    s5 = (s13 - s5); /* 0x40af4: vsub.f32 s5, s13, s5 */
    s1 = (s12 - s7); /* 0x40af8: vsub.f32 s1, s12, s7 */
    s2 = (s2 - s6); /* 0x40afc: vsub.f32 s2, s2, s6 */
    s27 = (s4 * s0); /* 0x40b00: vmul.f32 s27, s4, s0 */
    s26 = (s3 * s0); /* 0x40b04: vmul.f32 s26, s3, s0 */
    s25 = (s5 * s0); /* 0x40b08: vmul.f32 s25, s5, s0 */
    s24 = (s1 * s0); /* 0x40b0c: vmul.f32 s24, s1, s0 */
    s19 = (s2 * s0); /* 0x40b10: vmul.f32 s19, s2, s0 */
    flags_sub(r10, 0x0, &n, &z, &c, &v); /* 0x40b14: cmp.w r10, #0x0 */
    ; /* 0x40b18: ittt le */
    ; /* 0x40b1a: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x40b20: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    r7 = 0x0; z = (r7 == 0); n = ((int32_t)r7 < 0); /* 0x40b24: movs r7, #0x0 */
    r6 = (uintptr_t)((uint8_t *)state + 80); /* 0x40b26: ldr r6, [pc, #0x2c8] */
    r8 = (uintptr_t)((uint8_t *)state + 896); /* 0x40b28: ldr.w r8, [pc, #0x2d4] */
    ; goto L40b30;
L40b30: s16 = 1.000000e+00f; /* 0x40b30: vmov.f32 s16, #1.000000e+00 */
L40b34: r0 = *(uint8_t *)(r11 + (0)); /* 0x40b34: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x40b38: cmp r0, #0x0 */
    if (z) { goto L40e30; } /* 0x40b3a: beq.w 0x40e30 */
    s0 = *(float *)(r5 + (28)); /* 0x40b3e: vldr s0, [r5, #28] */
    r0 = (uintptr_t)data;
    s0 = (s0 + s27); /* 0x40b44: vadd.f32 s0, s0, s27 */
    r9 = r0 + (((uint32_t)r4 << 2)); /* 0x40b48: add.w r9, r0, r4, lsl #2 */
    s17 = *(float *)(r9 + (0)); /* 0x40b4c: vldr s17, [r9] */
    *(float *)(r5 + (28)) = s0; /* 0x40b50: vstr s0, [r5, #28] */
    s0 = *(float *)(r5 + (8)); /* 0x40b54: vldr s0, [r5, #8] */
    s0 = (s0 + s26); /* 0x40b58: vadd.f32 s0, s0, s26 */
    *(float *)(r5 + (8)) = s0; /* 0x40b5c: vstr s0, [r5, #8] */
    s1 = *(float *)(r5 + (44)); /* 0x40b60: vldr s1, [r5, #44] */
    s29 = (s16 / s0); /* 0x40b64: vdiv.f32 s29, s16, s0 */
    s1 = (s1 + s25); /* 0x40b68: vadd.f32 s1, s1, s25 */
    *(float *)(r5 + (44)) = s1; /* 0x40b6c: vstr s1, [r5, #44] */
    s1 = *(float *)(r5 + (52)); /* 0x40b70: vldr s1, [r5, #52] */
    s1 = (s1 + s24); /* 0x40b74: vadd.f32 s1, s1, s24 */
    *(float *)(r5 + (52)) = s1; /* 0x40b78: vstr s1, [r5, #52] */
    s1 = *(float *)(r5 + (12)); /* 0x40b7c: vldr s1, [r5, #12] */
    s1 = (s1 + s19); /* 0x40b80: vadd.f32 s1, s1, s19 */
    *(float *)(r5 + (12)) = s1; /* 0x40b84: vstr s1, [r5, #12] */
    s28 = (s16 / s1); /* 0x40b88: vdiv.f32 s28, s16, s1 */
    s22 = 0x1.921fb60000000p+2f; /* 0x40b8c: vldr s22, [pc, #628] */
    s1 = *(float *)(r5 + (0)); /* 0x40b90: vldr s1, [r5] */
    s0 = (s0 * s22); /* 0x40b94: vmul.f32 s0, s0, s22 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x40b98: vcvt.f32.s32 s1, s1 */
    s0 = (s0 * s1); /* 0x40b9c: vmul.f32 s0, s0, s1 */
    s0 = stock_lfo(s0, false); /* 0x40ba0: bl 0x405ec */
    s18 = s0; /* 0x40ba4: vmov.f32 s18, s0 */
    s1 = *(float *)(r5 + (12)); /* 0x40ba8: vldr s1, [r5, #12] */
    s0 = *(float *)(r5 + (4)); /* 0x40bac: vldr s0, [r5, #4] */
    s23 = -(s18); /* 0x40bb0: vneg.f32 s23, s18 */
    s1 = (s1 * s22); /* 0x40bb4: vmul.f32 s1, s1, s22 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x40bb8: vcvt.f32.s32 s0, s0 */
    s0 = (s1 * s0); /* 0x40bbc: vmul.f32 s0, s1, s0 */
    s0 = stock_lfo(s0, false); /* 0x40bc0: bl 0x405ec */
    r0 = *(AliasWord *)(r5 + (0)); /* 0x40bc4: ldr r0, [r5] */
    s1 = s0; /* 0x40bc6: vmov.f32 s1, s0 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x40bca: adds r0, r0, #0x1 */
    *(AliasWord *)(r5 + (0)) = r0; /* 0x40bcc: str r0, [r5] */
    s0 = from_bits(r0); /* 0x40bce: vmov s0, r0 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x40bd2: vcvt.f32.s32 s0, s0 */
    fn = (s0 < s29); fz = (s0 == s29); fv = (s0 != s0 || s29 != s29); fc = !fn; /* 0x40bd6: vcmpe.f32 s0, s29 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40bda: vmrs APSR_nzcv, fpscr */
    ; /* 0x40bde: it ge */
    if (n == v) { *(AliasWord *)(r5 + (0)) = r7; } /* 0x40be0: strge r7, [r5] */
    r0 = *(AliasWord *)(r5 + (0x4)); /* 0x40be2: ldr r0, [r5, #0x4] */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x40be4: adds r0, r0, #0x1 */
    *(AliasWord *)(r5 + (0x4)) = r0; /* 0x40be6: str r0, [r5, #0x4] */
    s0 = from_bits(r0); /* 0x40be8: vmov s0, r0 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x40bec: vcvt.f32.s32 s0, s0 */
    fn = (s0 < s28); fz = (s0 == s28); fv = (s0 != s0 || s28 != s28); fc = !fn; /* 0x40bf0: vcmpe.f32 s0, s28 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40bf4: vmrs APSR_nzcv, fpscr */
    ; /* 0x40bf8: it ge */
    if (n == v) { *(AliasWord *)(r5 + (0x4)) = r7; } /* 0x40bfa: strge r7, [r5, #0x4] */
    s0 = 0x1.dc00000000000p+6f; /* 0x40bfc: vldr s0, [pc, #520] */
    s5 = 1.300000e+01f; /* 0x40c00: vmov.f32 s5, #1.300000e+01 */
    s3 = s30; /* 0x40c04: vmov.f32 s3, s30 */
    s4 = 0x1.b333340000000p+0f; /* 0x40c08: vldr s4, [pc, #512] */
    s8 = *(float *)(r5 + (28)); /* 0x40c0c: vldr s8, [r5, #28] */
    s7 = *(float *)(r5 + (16)); /* 0x40c10: vldr s7, [r5, #16] */
    s2 = *(float *)(r5 + (44)); /* 0x40c14: vldr s2, [r5, #44] */
    s5 = s5 + (s8 * s0); /* 0x40c18: vmla.f32 s5, s8, s0 */
    s0 = s17; /* 0x40c1c: vmov.f32 s0, s17 */
    s6 = *(float *)(r5 + (20)); /* 0x40c20: vldr s6, [r5, #20] */
    s0 = s0 + (s7 * s2); /* 0x40c24: vmla.f32 s0, s7, s2 */
    s9 = (s1 + s16); /* 0x40c28: vadd.f32 s9, s1, s16 */
    s7 = (s18 + s16); /* 0x40c2c: vadd.f32 s7, s18, s16 */
    s8 = (s23 + s16); /* 0x40c30: vadd.f32 s8, s23, s16 */
    s1 = s17; /* 0x40c34: vmov.f32 s1, s17 */
    s18 = (s9 * s31); /* 0x40c38: vmul.f32 s18, s9, s31 */
    s1 = s1 + (s6 * s2); /* 0x40c3c: vmla.f32 s1, s6, s2 */
    s7 = (s7 * s31); /* 0x40c40: vmul.f32 s7, s7, s31 */
    s6 = (s8 * s31); /* 0x40c44: vmul.f32 s6, s8, s31 */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x40c48: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40c4c: vmrs APSR_nzcv, fpscr */
    s2 = s3; /* 0x40c50: vmov.f32 s2, s3 */
    s3 = s3 + (s5 * s6); /* 0x40c54: vmla.f32 s3, s5, s6 */
    s2 = s2 + (s5 * s7); /* 0x40c58: vmla.f32 s2, s5, s7 */
    if (!z && n == v) { goto L40f50; } /* 0x40c5c: bgt.w 0x40f50 */
L40c60: s5 = -0x1.b333340000000p+0f; /* 0x40c60: vldr s5, [pc, #428] */
    fn = (s0 < s5); fz = (s0 == s5); fv = (s0 != s0 || s5 != s5); fc = !fn; /* 0x40c64: vcmpe.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40c68: vmrs APSR_nzcv, fpscr */
    if (!c) { goto L40f58; } /* 0x40c6c: blo.w 0x40f58 */
L40c70: fn = (s1 < s4); fz = (s1 == s4); fv = (s1 != s1 || s4 != s4); fc = !fn; /* 0x40c70: vcmpe.f32 s1, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40c74: vmrs APSR_nzcv, fpscr */
    if (!z && n == v) { goto L40f60; } /* 0x40c78: bgt.w 0x40f60 */
L40c7c: fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x40c7c: vcmpe.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40c80: vmrs APSR_nzcv, fpscr */
    if (!c) { goto L40f68; } /* 0x40c84: blo.w 0x40f68 */
L40c88: s4 = from_bits((uint32_t)truncate_signed(s2)); /* 0x40c88: vcvt.s32.f32 s4, s2 */
    r2 = *(AliasWord *)(r6 + (0)); /* 0x40c8c: ldr r2, [r6] */
    r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x40c8e: ldr r0, [pc, #0x184] */
    r1 = to_bits(s4); /* 0x40c90: vmov r1, s4 */
    r3 = r0 + (((uint32_t)r2 << 2)); /* 0x40c94: add.w r3, r0, r2, lsl #2 */
    flags_add(r2, 0x1, &n, &z, &c, &v); r2 = r2 + (0x1); /* 0x40c98: adds r2, r2, #0x1 */
    s4 = from_bits(r1); /* 0x40c9a: vmov s4, r1 */
    *(float *)(r3 + (0)) = s0; /* 0x40c9e: vstr s0, [r3] */
    flags_sub(r2, 0xc7, &n, &z, &c, &v); /* 0x40ca2: cmp r2, #0xc7 */
    *(AliasWord *)(r6 + (0)) = r2; /* 0x40ca4: str r2, [r6] */
    s4 = (float)(int32_t)to_bits(s4); /* 0x40ca6: vcvt.f32.s32 s4, s4 */
    s2 = (s2 - s4); /* 0x40caa: vsub.f32 s2, s2, s4 */
    ; /* 0x40cae: it gt */
    if (!z && n == v) { *(AliasWord *)(r6 + (0)) = r7; } /* 0x40cb0: strgt r7, [r6] */
    r2 = (uintptr_t)((uint8_t *)state + 88); /* 0x40cb2: ldr r2, [pc, #0x164] */
    r3 = *(AliasWord *)(r6 + (0)); /* 0x40cb4: ldr r3, [r6] */
    flags_sub(r3, r1, &n, &z, &c, &v); r1 = r3 - (r1); /* 0x40cb6: subs r1, r3, r1 */
    *(AliasWord *)(r2 + (0)) = r1; /* 0x40cb8: str r1, [r2] */
    ; /* 0x40cba: itt mi */
    if (n) { r1 = r1 + (0xc8); } /* 0x40cbc: addmi r1, #0xc8 */
    if (n) { *(AliasWord *)(r2 + (0)) = r1; } /* 0x40cbe: strmi r1, [r2] */
    r3 = r0 + (((uint32_t)r1 << 2)); /* 0x40cc0: add.w r3, r0, r1, lsl #2 */
    flags_sub(r1, 0x1, &n, &z, &c, &v); r1 = r1 - (0x1); /* 0x40cc4: subs r1, r1, #0x1 */
    s4 = *(float *)(r3 + (0)); /* 0x40cc6: vldr s4, [r3] */
    *(AliasWord *)(r2 + (0)) = r1; /* 0x40cca: str r1, [r2] */
    ; /* 0x40ccc: itt mi */
    if (n) { r1 = r1 + (0xc8); } /* 0x40cce: addmi r1, #0xc8 */
    if (n) { *(AliasWord *)(r2 + (0)) = r1; } /* 0x40cd0: strmi r1, [r2] */
    r0 = r0 + (((uint32_t)r1 << 2)); /* 0x40cd2: add.w r0, r0, r1, lsl #2 */
    s5 = (s16 - s2); /* 0x40cd6: vsub.f32 s5, s16, s2 */
    s0 = *(float *)(r0 + (0)); /* 0x40cda: vldr s0, [r0] */
    s0 = (s0 * s2); /* 0x40cde: vmul.f32 s0, s0, s2 */
    s2 = s1; /* 0x40ce2: vmov.f32 s2, s1 */
    s1 = from_bits((uint32_t)truncate_signed(s3)); /* 0x40ce6: vcvt.s32.f32 s1, s3 */
    s0 = s0 + (s4 * s5); /* 0x40cea: vmla.f32 s0, s4, s5 */
    r0 = to_bits(s1); /* 0x40cee: vmov r0, s1 */
    s1 = from_bits(r0); /* 0x40cf2: vmov s1, r0 */
    *(float *)(r5 + (16)) = s0; /* 0x40cf6: vstr s0, [r5, #16] */
    r1 = *(AliasWord *)(r6 + (0x4)); /* 0x40cfa: ldr r1, [r6, #0x4] */
    s1 = (float)(int32_t)to_bits(s1); /* 0x40cfc: vcvt.f32.s32 s1, s1 */
    r3 = r8 + (((uint32_t)r1 << 2)); /* 0x40d00: add.w r3, r8, r1, lsl #2 */
    flags_add(r1, 0x1, &n, &z, &c, &v); r1 = r1 + (0x1); /* 0x40d04: adds r1, r1, #0x1 */
    s1 = (s3 - s1); /* 0x40d06: vsub.f32 s1, s3, s1 */
    *(float *)(r3 + (0)) = s2; /* 0x40d0a: vstr s2, [r3] */
    flags_sub(r1, 0xc7, &n, &z, &c, &v); /* 0x40d0e: cmp r1, #0xc7 */
    *(AliasWord *)(r6 + (0x4)) = r1; /* 0x40d10: str r1, [r6, #0x4] */
    ; /* 0x40d12: it gt */
    if (!z && n == v) { *(AliasWord *)(r6 + (0x4)) = r7; } /* 0x40d14: strgt r7, [r6, #0x4] */
    r1 = *(AliasWord *)(r6 + (0x4)); /* 0x40d16: ldr r1, [r6, #0x4] */
    flags_sub(r1, r0, &n, &z, &c, &v); r0 = r1 - (r0); /* 0x40d18: subs r0, r1, r0 */
    *(AliasWord *)(r2 + (0x4)) = r0; /* 0x40d1a: str r0, [r2, #0x4] */
    ; /* 0x40d1c: itt mi */
    if (n) { r0 = r0 + (0xc8); } /* 0x40d1e: addmi r0, #0xc8 */
    if (n) { *(AliasWord *)(r2 + (0x4)) = r0; } /* 0x40d20: strmi r0, [r2, #0x4] */
    r1 = r8 + (((uint32_t)r0 << 2)); /* 0x40d22: add.w r1, r8, r0, lsl #2 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); r0 = r0 - (0x1); /* 0x40d26: subs r0, r0, #0x1 */
    s2 = *(float *)(r1 + (0)); /* 0x40d28: vldr s2, [r1] */
    *(AliasWord *)(r2 + (0x4)) = r0; /* 0x40d2c: str r0, [r2, #0x4] */
    ; /* 0x40d2e: itt mi */
    if (n) { r0 = r0 + (0xc8); } /* 0x40d30: addmi r0, #0xc8 */
    if (n) { *(AliasWord *)(r2 + (0x4)) = r0; } /* 0x40d32: strmi r0, [r2, #0x4] */
    r0 = r8 + (((uint32_t)r0 << 2)); /* 0x40d34: add.w r0, r8, r0, lsl #2 */
    s4 = (s16 - s1); /* 0x40d38: vsub.f32 s4, s16, s1 */
    s3 = *(float *)(r0 + (0)); /* 0x40d3c: vldr s3, [r0] */
    r0 = to_bits(s0); /* 0x40d40: vmov r0, s0 */
    s28 = (s3 * s1); /* 0x40d44: vmul.f32 s28, s3, s1 */
    s28 = s28 + (s2 * s4); /* 0x40d48: vmla.f32 s28, s2, s4 */
    *(float *)(r5 + (20)) = s28; /* 0x40d4c: vstr s28, [r5, #20] */
    s17 *= 0x1.99999ap-1f;
    s29 = mix_trem_jet(s17, s0);
    r0 = to_bits(mix_trem_jet(s17, s28)); goto L40da8;
L40da8: s1 = *(float *)(r5 + (52)); /* 0x40da8: vldr s1, [r5, #52] */
    s0 = from_bits(r0); /* 0x40dac: vmov s0, r0 */
    s4 = (s29 * s18); /* 0x40db0: vmul.f32 s4, s29, s18 */
    s3 = (s16 - s1); /* 0x40db4: vsub.f32 s3, s16, s1 */
    s5 = (s0 * s18); /* 0x40db8: vmul.f32 s5, s0, s18 */
    s2 = (s3 * s29); /* 0x40dbc: vmul.f32 s2, s3, s29 */
    s0 = (s3 * s0); /* 0x40dc0: vmul.f32 s0, s3, s0 */
    goto L40e20; /* 0x40dc4: b 0x40e20 */
L40e20: s2 = s2 + (s4 * s1); /* 0x40e20: vmla.f32 s2, s4, s1 */
    s0 = s0 + (s5 * s1); /* 0x40e24: vmla.f32 s0, s5, s1 */
    *(float *)(r9 + (0)) = s2; /* 0x40e28: vstr s2, [r9] */
    *(float *)(r9 + (4)) = s0; /* 0x40e2c: vstr s0, [r9, #4] */
L40e30: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x40e30: adds r4, r4, #0x2 */
    flags_sub(r4, r10, &n, &z, &c, &v); /* 0x40e32: cmp r4, r10 */
    if (n != v) { goto L40b34; } /* 0x40e34: blt.w 0x40b34 */
    ; /* 0x40e38: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x40e3e: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
L40e42: flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x40e42: cmp r0, #0x0 */
    ; /* 0x40e44: it eq */
    if (z) { s0 = s7; } /* 0x40e46: vmoveq.f32 s0, s7 */
    if (z) { goto L40eae; } /* 0x40e4a: beq 0x40eae */
    flags_sub(r0, 0x1, &n, &z, &c, &v); /* 0x40e4c: cmp r0, #0x1 */
    ; /* 0x40e4e: it eq */
    if (z) { s0 = s8; } /* 0x40e50: vmoveq.f32 s0, s8 */
    if (z) { goto L40eae; } /* 0x40e54: beq 0x40eae */
    flags_sub(r0, 0x2, &n, &z, &c, &v); /* 0x40e56: cmp r0, #0x2 */
    ; /* 0x40e58: it eq */
    if (z) { s0 = s9; } /* 0x40e5a: vmoveq.f32 s0, s9 */
    if (z) { goto L40eae; } /* 0x40e5e: beq 0x40eae */
    flags_sub(r0, 0x3, &n, &z, &c, &v); /* 0x40e60: cmp r0, #0x3 */
    ; /* 0x40e62: it eq */
    if (z) { s0 = s3; } /* 0x40e64: vmoveq.f32 s0, s3 */
    if (z) { goto L40eae; } /* 0x40e68: beq 0x40eae */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x40e6a: cmp r0, #0x4 */
    if (z) { goto L40eaa; } /* 0x40e6c: beq 0x40eaa */
    flags_sub(r0, 0x5, &n, &z, &c, &v); /* 0x40e6e: cmp r0, #0x5 */
    ; /* 0x40e70: it eq */
    if (z) { s0 = s6; } /* 0x40e72: vmoveq.f32 s0, s6 */
    if (z) { goto L40eae; } /* 0x40e76: beq 0x40eae */
    flags_sub(r0, 0x6, &n, &z, &c, &v); /* 0x40e78: cmp r0, #0x6 */
    ; /* 0x40e7a: it eq */
    if (z) { s0 = s4; } /* 0x40e7c: vmoveq.f32 s0, s4 */
    if (z) { goto L40eae; } /* 0x40e80: beq 0x40eae */
    flags_sub(r0, 0x7, &n, &z, &c, &v); /* 0x40e82: cmp r0, #0x7 */
    ; /* 0x40e84: it eq */
    if (z) { s0 = s31; } /* 0x40e86: vmoveq.f32 s0, s31 */
    if (z) { goto L40eae; } /* 0x40e8a: beq 0x40eae */
    flags_sub(r0, 0x8, &n, &z, &c, &v); /* 0x40e8c: cmp r0, #0x8 */
    ; /* 0x40e8e: it eq */
    if (z) { s0 = s10; } /* 0x40e90: vmoveq.f32 s0, s10 */
    if (z) { goto L40eae; } /* 0x40e94: beq 0x40eae */
    flags_sub(r0, 0x9, &n, &z, &c, &v); /* 0x40e96: cmp r0, #0x9 */
    ; /* 0x40e98: it eq */
    if (z) { s0 = s11; } /* 0x40e9a: vmoveq.f32 s0, s11 */
    if (z) { goto L40eae; } /* 0x40e9e: beq 0x40eae */
    flags_sub(r0, 0xa, &n, &z, &c, &v); /* 0x40ea0: cmp r0, #0xa */
    ; /* 0x40ea2: it eq */
    if (z) { s0 = s5; } /* 0x40ea4: vmoveq.f32 s0, s5 */
    if (z) { goto L40eae; } /* 0x40ea8: beq 0x40eae */
L40eaa: s0 = 1.000000e+00f; /* 0x40eaa: vmov.f32 s0, #1.000000e+00 */
L40eae: s1 = from_bits(r1); /* 0x40eae: vmov s1, r1 */
    s18 = 1.000000e+00f; /* 0x40eb2: vmov.f32 s18, #1.000000e+00 */
    s1 = (float)to_bits(s1); /* 0x40eb6: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s30); /* 0x40eba: vmul.f32 s1, s1, s30 */
    s0 = (s1 * s0); /* 0x40ebe: vmul.f32 s0, s1, s0 */
    s1 = (s18 / s0); /* 0x40ec2: vdiv.f32 s1, s18, s0 */
    goto L40ab0; /* 0x40ec6: b 0x40ab0 */
L40ec8: flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x40ec8: cmp r0, #0x0 */
    ; /* 0x40eca: it eq */
    if (z) { s0 = s7; } /* 0x40ecc: vmoveq.f32 s0, s7 */
    if (z) { goto L40f34; } /* 0x40ed0: beq 0x40f34 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); /* 0x40ed2: cmp r0, #0x1 */
    ; /* 0x40ed4: it eq */
    if (z) { s0 = s8; } /* 0x40ed6: vmoveq.f32 s0, s8 */
    if (z) { goto L40f34; } /* 0x40eda: beq 0x40f34 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); /* 0x40edc: cmp r0, #0x2 */
    ; /* 0x40ede: it eq */
    if (z) { s0 = s9; } /* 0x40ee0: vmoveq.f32 s0, s9 */
    if (z) { goto L40f34; } /* 0x40ee4: beq 0x40f34 */
    flags_sub(r0, 0x3, &n, &z, &c, &v); /* 0x40ee6: cmp r0, #0x3 */
    ; /* 0x40ee8: it eq */
    if (z) { s0 = s3; } /* 0x40eea: vmoveq.f32 s0, s3 */
    if (z) { goto L40f34; } /* 0x40eee: beq 0x40f34 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x40ef0: cmp r0, #0x4 */
    if (z) { goto L40f30; } /* 0x40ef2: beq 0x40f30 */
    flags_sub(r0, 0x5, &n, &z, &c, &v); /* 0x40ef4: cmp r0, #0x5 */
    ; /* 0x40ef6: it eq */
    if (z) { s0 = s6; } /* 0x40ef8: vmoveq.f32 s0, s6 */
    if (z) { goto L40f34; } /* 0x40efc: beq 0x40f34 */
    flags_sub(r0, 0x6, &n, &z, &c, &v); /* 0x40efe: cmp r0, #0x6 */
    ; /* 0x40f00: it eq */
    if (z) { s0 = s4; } /* 0x40f02: vmoveq.f32 s0, s4 */
    if (z) { goto L40f34; } /* 0x40f06: beq 0x40f34 */
    flags_sub(r0, 0x7, &n, &z, &c, &v); /* 0x40f08: cmp r0, #0x7 */
    ; /* 0x40f0a: it eq */
    if (z) { s0 = s31; } /* 0x40f0c: vmoveq.f32 s0, s31 */
    if (z) { goto L40f34; } /* 0x40f10: beq 0x40f34 */
    flags_sub(r0, 0x8, &n, &z, &c, &v); /* 0x40f12: cmp r0, #0x8 */
    ; /* 0x40f14: it eq */
    if (z) { s0 = s10; } /* 0x40f16: vmoveq.f32 s0, s10 */
    if (z) { goto L40f34; } /* 0x40f1a: beq 0x40f34 */
    flags_sub(r0, 0x9, &n, &z, &c, &v); /* 0x40f1c: cmp r0, #0x9 */
    ; /* 0x40f1e: it eq */
    if (z) { s0 = s11; } /* 0x40f20: vmoveq.f32 s0, s11 */
    if (z) { goto L40f34; } /* 0x40f24: beq 0x40f34 */
    flags_sub(r0, 0xa, &n, &z, &c, &v); /* 0x40f26: cmp r0, #0xa */
    ; /* 0x40f28: it eq */
    if (z) { s0 = s5; } /* 0x40f2a: vmoveq.f32 s0, s5 */
    if (z) { goto L40f34; } /* 0x40f2e: beq 0x40f34 */
L40f30: s0 = 1.000000e+00f; /* 0x40f30: vmov.f32 s0, #1.000000e+00 */
L40f34: s2 = from_bits(r1); /* 0x40f34: vmov s2, r1 */
    s3 = 1.000000e+00f; /* 0x40f38: vmov.f32 s3, #1.000000e+00 */
    s2 = (float)to_bits(s2); /* 0x40f3c: vcvt.f32.u32 s2, s2 */
    s2 = (s2 * s30); /* 0x40f40: vmul.f32 s2, s2, s30 */
    s0 = (s2 * s0); /* 0x40f44: vmul.f32 s0, s2, s0 */
    s2 = (s3 / s0); /* 0x40f48: vdiv.f32 s2, s3, s0 */
    goto L40ad4; /* 0x40f4c: b 0x40ad4 */
L40f50: s0 = s4; /* 0x40f50: vmov.f32 s0, s4 */
    goto L40c60; /* 0x40f54: b 0x40c60 */
L40f58: s0 = s5; /* 0x40f58: vmov.f32 s0, s5 */
    goto L40c70; /* 0x40f5c: b 0x40c70 */
L40f60: s1 = s4; /* 0x40f60: vmov.f32 s1, s4 */
    goto L40c7c; /* 0x40f64: b 0x40c7c */
L40f68: s1 = s5; /* 0x40f68: vmov.f32 s1, s5 */
    goto L40c88; /* 0x40f6c: b 0x40c88 */
}

AMPERO_EFFECT(init, process);
