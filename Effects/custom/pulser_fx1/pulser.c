/* C transcription of Pulser. Stock FX1 SHA-256: 2b43c08a95a57c4a2d2e937de9b29d2c3a7250a160a817d29489b49e94733e61 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[272];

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
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23cf8: push.w {r4, r5, r6, r7, r8, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23cfc: ldr r2, [pc, #0x260] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23cfe: movs r4, #0x0 */
    ; /* 0x23d00: vpush {d8, d9, d10, d11, d12} */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x23d04: ldrh r1, [r0] */
    s1 = *(float *)(r2 + (0)); /* 0x23d06: vldr s1, [r2] */
    s0 = from_bits(r1); /* 0x23d0a: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23d0e: ldr r1, [pc, #0x254] */
    s0 = (float)to_bits(s0); /* 0x23d10: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23d14: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (16)) = s0; /* 0x23d18: vstr s0, [r1, #16] */
    r2 = *(uint16_t *)(r0 + (0x2)); /* 0x23d1c: ldrh r2, [r0, #0x2] */
    s0 = from_bits(r2); /* 0x23d1e: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x23d22: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (24)) = s0; /* 0x23d26: vstr s0, [r1, #24] */
    r0 = *(uint16_t *)(r0 + (0x4)); /* 0x23d2a: ldrh r0, [r0, #0x4] */
    s1 = 0x0.0p+0f; /* 0x23d2c: vldr s1, [pc, #568] */
    s0 = from_bits(r0); /* 0x23d30: vmov s0, r0 */
    r0 = r1 + (0x24); /* 0x23d34: add.w r0, r1, #0x24 */
    s0 = (float)to_bits(s0); /* 0x23d38: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (32)) = s0; /* 0x23d3c: vstr s0, [r1, #32] */
    *(AliasWord *)(r1 + (0)) = r4; /* 0x23d40: str r4, [r1] */
    *(float *)(r1 + (8)) = s1; /* 0x23d42: vstr s1, [r1, #8] */
    *(AliasWord *)(r0 + (0)) = r4; /* 0x23d46: str r4, [r0] */
    r1 = 0x320; /* 0x23d48: mov.w r1, #0x320 */
    *(AliasWord *)(r0 + (0x4)) = r4; /* 0x23d4c: str r4, [r0, #0x4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x23d4e: adds r0, #0x8 */
    *(AliasWord *)(r0 + (0)) = r4; /* 0x23d50: str r4, [r0] */
    *(AliasWord *)(r0 + (0x4)) = r4; /* 0x23d52: str r4, [r0, #0x4] */
    r0 = (uintptr_t)((uint8_t *)state + 52); /* 0x23d54: ldr r0, [pc, #0x214] */
    memset((void*)r0, 0, r1); /* 0x23d56: bl 0x238b2 */
    r0 = (uintptr_t)((uint8_t *)state + 52); /* 0x23d5a: ldr r0, [pc, #0x210] */
    s0 = 1.000000e+00f; /* 0x23d5c: vmov.f32 s0, #1.000000e+00 */
    r1 = r0; /* 0x23d60: mov r1, r0 */
    *(AliasWord *)(r0 + (0x338)) = r4; /* 0x23d62: str.w r4, [r0, #0x338] */
    *(AliasWord *)(r0 + (0x33c)) = r4; /* 0x23d66: str.w r4, [r0, #0x33c] */
    *(AliasWord *)(r0 + (0x340)) = r4; /* 0x23d6a: str.w r4, [r0, #0x340] */
    *(AliasWord *)(r0 + (0x344)) = r4; /* 0x23d6e: str.w r4, [r0, #0x344] */
    *(AliasWord *)(r0 + (0x348)) = r4; /* 0x23d72: str.w r4, [r0, #0x348] */
    *(AliasWord *)(r0 + (0x34c)) = r4; /* 0x23d76: str.w r4, [r0, #0x34c] */
    *(AliasWord *)(r0 + (0x368)) = r4; /* 0x23d7a: str.w r4, [r0, #0x368] */
    *(AliasWord *)(r0 + (0x36c)) = r4; /* 0x23d7e: str.w r4, [r0, #0x36c] */
    *(AliasWord *)(r0 + (0x370)) = r4; /* 0x23d82: str.w r4, [r0, #0x370] */
    *(AliasWord *)(r0 + (0x374)) = r4; /* 0x23d86: str.w r4, [r0, #0x374] */
    *(AliasWord *)(r0 + (0x378)) = r4; /* 0x23d8a: str.w r4, [r0, #0x378] */
    *(AliasWord *)(r0 + (0x37c)) = r4; /* 0x23d8e: str.w r4, [r0, #0x37c] */
    *(AliasWord *)(r0 + (0x3a8)) = r4; /* 0x23d92: str.w r4, [r0, #0x3a8] */
    *(AliasWord *)(r0 + (0x3ac)) = r4; /* 0x23d96: str.w r4, [r0, #0x3ac] */
    *(AliasWord *)(r0 + (0x3b0)) = r4; /* 0x23d9a: str.w r4, [r0, #0x3b0] */
    *(AliasWord *)(r0 + (0x3b4)) = r4; /* 0x23d9e: str.w r4, [r0, #0x3b4] */
    *(AliasWord *)(r0 + (0x3b8)) = r4; /* 0x23da2: str.w r4, [r0, #0x3b8] */
    *(AliasWord *)(r0 + (0x3bc)) = r4; /* 0x23da6: str.w r4, [r0, #0x3bc] */
    *(AliasWord *)(r0 + (0x3c0)) = r4; /* 0x23daa: str.w r4, [r0, #0x3c0] */
    *(AliasWord *)(r0 + (0x3c4)) = r4; /* 0x23dae: str.w r4, [r0, #0x3c4] */
    *(AliasWord *)(r0 + (0x3c8)) = r4; /* 0x23db2: str.w r4, [r0, #0x3c8] */
    *(AliasWord *)(r0 + (0x3cc)) = r4; /* 0x23db6: str.w r4, [r0, #0x3cc] */
    *(AliasWord *)(r0 + (0x3d0)) = r4; /* 0x23dba: str.w r4, [r0, #0x3d0] */
    *(AliasWord *)(r0 + (0x3d4)) = r4; /* 0x23dbe: str.w r4, [r0, #0x3d4] */
    *(AliasWord *)(r0 + (0x3d8)) = r4; /* 0x23dc2: str.w r4, [r0, #0x3d8] */
    *(AliasWord *)(r0 + (0x3dc)) = r4; /* 0x23dc6: str.w r4, [r0, #0x3dc] */
    *(AliasWord *)(r0 + (0x3e0)) = r4; /* 0x23dca: str.w r4, [r0, #0x3e0] */
    r0 = r0 + (0x400); /* 0x23dce: add.w r0, r0, #0x400 */
    *(AliasWord *)(r1 + (0x3e4)) = r4; /* 0x23dd2: str.w r4, [r1, #0x3e4] */
    *(AliasWord *)(r1 + (0x3e8)) = r4; /* 0x23dd6: str.w r4, [r1, #0x3e8] */
    *(AliasWord *)(r1 + (0x3ec)) = r4; /* 0x23dda: str.w r4, [r1, #0x3ec] */
    *(AliasWord *)(r1 + (0x3f0)) = r4; /* 0x23dde: str.w r4, [r1, #0x3f0] */
    *(AliasWord *)(r1 + (0x3f4)) = r4; /* 0x23de2: str.w r4, [r1, #0x3f4] */
    *(AliasWord *)(r0 + (0x10)) = r4; /* 0x23de6: str r4, [r0, #0x10] */
    *(AliasWord *)(r0 + (0x14)) = r4; /* 0x23de8: str r4, [r0, #0x14] */
    *(AliasWord *)(r0 + (0x18)) = r4; /* 0x23dea: str r4, [r0, #0x18] */
    *(AliasWord *)(r0 + (0x1c)) = r4; /* 0x23dec: str r4, [r0, #0x1c] */
    *(AliasWord *)(r0 + (0x20)) = r4; /* 0x23dee: str r4, [r0, #0x20] */
    *(AliasWord *)(r0 + (0x24)) = r4; /* 0x23df0: str r4, [r0, #0x24] */
    *(AliasWord *)(r0 + (0x28)) = r4; /* 0x23df2: str r4, [r0, #0x28] */
    *(AliasWord *)(r0 + (0x2c)) = r4; /* 0x23df4: str r4, [r0, #0x2c] */
    *(AliasWord *)(r0 + (0x30)) = r4; /* 0x23df6: str r4, [r0, #0x30] */
    *(AliasWord *)(r0 + (0x34)) = r4; /* 0x23df8: str r4, [r0, #0x34] */
    *(AliasWord *)(r0 + (0x38)) = r4; /* 0x23dfa: str r4, [r0, #0x38] */
    *(AliasWord *)(r0 + (0x3c)) = r4; /* 0x23dfc: str r4, [r0, #0x3c] */
    *(AliasWord *)(r0 + (0x60)) = r4; /* 0x23dfe: str r4, [r0, #0x60] */
    *(AliasWord *)(r0 + (0x64)) = r4; /* 0x23e00: str r4, [r0, #0x64] */
    *(AliasWord *)(r0 + (0x68)) = r4; /* 0x23e02: str r4, [r0, #0x68] */
    *(AliasWord *)(r0 + (0x6c)) = r4; /* 0x23e04: str r4, [r0, #0x6c] */
    *(AliasWord *)(r0 + (0x70)) = r4; /* 0x23e06: str r4, [r0, #0x70] */
    *(AliasWord *)(r0 + (0x74)) = r4; /* 0x23e08: str r4, [r0, #0x74] */
    *(AliasWord *)(r0 + (0x78)) = r4; /* 0x23e0a: str r4, [r0, #0x78] */
    *(AliasWord *)(r0 + (0x7c)) = r4; /* 0x23e0c: str r4, [r0, #0x7c] */
    s1 = 0x1.6176140000000p-1f; /* 0x23e0e: vldr s1, [pc, #352] */
    s2 = 0x1.0547c80000000p-1f; /* 0x23e12: vldr s2, [pc, #352] */
    *(AliasWord *)(r0 + (0x80)) = r4; /* 0x23e16: str.w r4, [r0, #0x80] */
    *(AliasWord *)(r0 + (0x84)) = r4; /* 0x23e1a: str.w r4, [r0, #0x84] */
    *(AliasWord *)(r0 + (0x88)) = r4; /* 0x23e1e: str.w r4, [r0, #0x88] */
    *(AliasWord *)(r0 + (0x8c)) = r4; /* 0x23e22: str.w r4, [r0, #0x8c] */
    s3 = -0x1.58ef620000000p+2f; /* 0x23e26: vldr s3, [pc, #336] */
    r5 = r0 - (0xe0); /* 0x23e2a: sub.w r5, r0, #0xe0 */
    s4 = -0x1.47a9780000000p-2f; /* 0x23e2e: vldr s4, [pc, #332] */
    s5 = 0x1.4474ca0000000p+2f; /* 0x23e32: vldr s5, [pc, #332] */
    r6 = r0 - (0xd4); /* 0x23e36: sub.w r6, r0, #0xd4 */
    s6 = 0x1.f8257a0000000p-4f; /* 0x23e3a: vldr s6, [pc, #328] */
    s7 = -0x1.eeb6700000000p-2f; /* 0x23e3e: vldr s7, [pc, #328] */
    r8 = r0 - (0xb0); /* 0x23e42: sub.w r8, r0, #0xb0 */
    s8 = 0x1.6176140000000p+0f; /* 0x23e46: vldr s8, [pc, #324] */
    r7 = r0 - (0xa4); /* 0x23e4a: sub.w r7, r0, #0xa4 */
    s9 = 0x1.c074560000000p-1f; /* 0x23e4e: vldr s9, [pc, #320] */
    s10 = 0x1.c563f60000000p-1f; /* 0x23e52: vldr s10, [pc, #320] */
    s11 = 0x1.de0c8c0000000p-4f; /* 0x23e56: vldr s11, [pc, #320] */
    *(AliasWord *)(r0 + (0x90)) = r4; /* 0x23e5a: str.w r4, [r0, #0x90] */
    r1 = r0 - (0x80); /* 0x23e5e: sub.w r1, r0, #0x80 */
    *(AliasWord *)(r0 + (0x94)) = r4; /* 0x23e62: str.w r4, [r0, #0x94] */
    r2 = r0 - (0x6c); /* 0x23e66: sub.w r2, r0, #0x6c */
    *(AliasWord *)(r0 + (0x98)) = r4; /* 0x23e6a: str.w r4, [r0, #0x98] */
    r12 = r0 - (0x8); /* 0x23e6e: sub.w r12, r0, #0x8 */
    *(AliasWord *)(r0 + (0x9c)) = r4; /* 0x23e72: str.w r4, [r0, #0x9c] */
    flags_add(r0, 0x4, &n, &z, &c, &v); r3 = r0 + (0x4); /* 0x23e76: adds r3, r0, #0x4 */
    *(float *)(r5 + (0)) = s3; /* 0x23e78: vstr s3, [r5] */
    *(float *)(r5 + (4)) = s4; /* 0x23e7c: vstr s4, [r5, #4] */
    *(float *)(r5 + (8)) = s5; /* 0x23e80: vstr s5, [r5, #8] */
    *(float *)(r6 + (0)) = s0; /* 0x23e84: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s6; /* 0x23e88: vstr s6, [r6, #4] */
    *(float *)(r6 + (8)) = s7; /* 0x23e8c: vstr s7, [r6, #8] */
    *(float *)(r8 + (0)) = s1; /* 0x23e90: vstr s1, [r8] */
    *(float *)(r8 + (4)) = s8; /* 0x23e94: vstr s8, [r8, #4] */
    *(float *)(r8 + (8)) = s1; /* 0x23e98: vstr s1, [r8, #8] */
    *(float *)(r7 + (0)) = s0; /* 0x23e9c: vstr s0, [r7] */
    *(float *)(r7 + (4)) = s9; /* 0x23ea0: vstr s9, [r7, #4] */
    s12 = 0x1.de0c8c0000000p-3f; /* 0x23ea4: vldr s12, [pc, #244] */
    *(float *)(r7 + (8)) = s10; /* 0x23ea8: vstr s10, [r7, #8] */
    s13 = 0x0.0p+0f; /* 0x23eac: vldr s13, [pc, #184] */
    *(float *)(r1 + (0)) = s11; /* 0x23eb0: vstr s11, [r1] */
    s14 = -0x1.de0c8c0000000p-3f; /* 0x23eb4: vldr s14, [pc, #232] */
    *(float *)(r1 + (4)) = s12; /* 0x23eb8: vstr s12, [r1, #4] */
    s15 = -0x1.de0c8c0000000p-4f; /* 0x23ebc: vldr s15, [pc, #228] */
    *(float *)(r1 + (8)) = s13; /* 0x23ec0: vstr s13, [r1, #8] */
    *(float *)(r1 + (12)) = s14; /* 0x23ec4: vstr s14, [r1, #12] */
    s16 = -0x1.3f72680000000p+0f; /* 0x23ec8: vldr s16, [pc, #220] */
    *(float *)(r1 + (16)) = s15; /* 0x23ecc: vstr s15, [r1, #16] */
    s17 = 0x1.47ab8c0000000p-1f; /* 0x23ed0: vldr s17, [pc, #216] */
    *(float *)(r2 + (0)) = s0; /* 0x23ed4: vstr s0, [r2] */
    s18 = -0x1.1479f00000000p-1f; /* 0x23ed8: vldr s18, [pc, #212] */
    *(float *)(r2 + (4)) = s16; /* 0x23edc: vstr s16, [r2, #4] */
    s19 = 0x1.31987e0000000p-3f; /* 0x23ee0: vldr s19, [pc, #208] */
    *(float *)(r2 + (8)) = s17; /* 0x23ee4: vstr s17, [r2, #8] */
    *(float *)(r2 + (12)) = s18; /* 0x23ee8: vstr s18, [r2, #12] */
    s20 = 0x1.0547c80000000p+0f; /* 0x23eec: vldr s20, [pc, #200] */
    *(float *)(r2 + (16)) = s19; /* 0x23ef0: vstr s19, [r2, #16] */
    *(float *)(r12 + (0)) = s2; /* 0x23ef4: vstr s2, [r12] */
    *(float *)(r12 + (4)) = s20; /* 0x23ef8: vstr s20, [r12, #4] */
    s21 = 0x1.9af6420000000p-2f; /* 0x23efc: vldr s21, [pc, #188] */
    *(float *)(r12 + (8)) = s2; /* 0x23f00: vstr s2, [r12, #8] */
    s22 = 0x1.47a3fc0000000p-1f; /* 0x23f04: vldr s22, [pc, #184] */
    *(float *)(r3 + (0)) = s0; /* 0x23f08: vstr s0, [r3] */
    flags_add(r0, 0x40, &n, &z, &c, &v); r0 = r0 + (0x40); /* 0x23f0c: adds r0, #0x40 */
    s23 = -0x1.8b8cd40000000p-3f; /* 0x23f0e: vldr s23, [pc, #180] */
    *(float *)(r3 + (4)) = s21; /* 0x23f12: vstr s21, [r3, #4] */
    s3 = 0x1.1a7f3e0000000p-3f; /* 0x23f16: vldr s3, [pc, #176] */
    *(float *)(r3 + (8)) = s22; /* 0x23f1a: vstr s22, [r3, #8] */
    s4 = 0x1.8b8cd40000000p-3f; /* 0x23f1e: vldr s4, [pc, #172] */
    *(float *)(r0 + (0)) = s23; /* 0x23f22: vstr s23, [r0] */
    s5 = -0x1.1a7f3e0000000p-3f; /* 0x23f26: vldr s5, [pc, #168] */
    *(float *)(r0 + (4)) = s3; /* 0x23f2a: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s4; /* 0x23f2e: vstr s4, [r0, #8] */
    r4 = r0 + (0x10); /* 0x23f32: add.w r4, r0, #0x10 */
    s6 = -0x1.f872fa0000000p-1f; /* 0x23f36: vldr s6, [pc, #156] */
    *(float *)(r0 + (12)) = s5; /* 0x23f3a: vstr s5, [r0, #12] */
    s24 = -0x1.d17c600000000p-1f; /* 0x23f3e: vldr s24, [pc, #152] */
    *(float *)(r4 + (0)) = s0; /* 0x23f42: vstr s0, [r4] */
    s7 = 0x1.ca352a0000000p-1f; /* 0x23f46: vldr s7, [pc, #148] */
    *(float *)(r4 + (4)) = s6; /* 0x23f4a: vstr s6, [r4, #4] */
    *(float *)(r4 + (8)) = s24; /* 0x23f4e: vstr s24, [r4, #8] */
    *(float *)(r4 + (12)) = s7; /* 0x23f52: vstr s7, [r4, #12] */
    ; /* 0x23f56: vpop {d8, d9, d10, d11, d12} */
    return; /* 0x23f5a: pop.w {r4, r5, r6, r7, r8, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23fe0: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r9 = r0; /* 0x23fe4: mov r9, r0 */
    r11 = (uintptr_t)((uint8_t *)state + 0); /* 0x23fe6: ldr.w r11, [pc, #0x408] */
    r8 = r1; /* 0x23fea: mov r8, r1 */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23fec: movs r4, #0x0 */
    ; /* 0x23fee: vpush {d8, d9, d10, d11, d12, d13} */
    s18 = 5.000000e-01f; /* 0x23ff2: vmov.f32 s18, #5.000000e-01 */
    s17 = 1.000000e+00f; /* 0x23ff6: vmov.f32 s17, #1.000000e+00 */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x23ffa: ldrh r0, [r2] */
    r10 = (uintptr_t)on; r3 = (uintptr_t)tap;
    s0 = from_bits(r0); /* 0x24000: vmov s0, r0 */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x24004: ldr r0, [pc, #0x3ec] */
    s0 = (float)to_bits(s0); /* 0x24006: vcvt.f32.u32 s0, s0 */
    s1 = *(float *)(r0 + (0)); /* 0x2400a: vldr s1, [r0] */
    s2 = (s0 * s1); /* 0x2400e: vmul.f32 s2, s0, s1 */
    *(float *)(r11 + (12)) = s2; /* 0x24012: vstr s2, [r11, #12] */
    r0 = *(uint16_t *)(r2 + (0x2)); /* 0x24016: ldrh r0, [r2, #0x2] */
    s0 = from_bits(r0); /* 0x24018: vmov s0, r0 */
    s1 = (float)to_bits(s0); /* 0x2401c: vcvt.f32.u32 s1, s0 */
    *(float *)(r11 + (20)) = s1; /* 0x24020: vstr s1, [r11, #20] */
    r0 = *(uint16_t *)(r2 + (0x4)); /* 0x24024: ldrh r0, [r2, #0x4] */
    s1 = from_bits((uint32_t)truncate_signed(s1)); /* 0x24026: vcvt.s32.f32 s1, s1 */
    s0 = from_bits(r0); /* 0x2402a: vmov s0, r0 */
    r0 = to_bits(s1); /* 0x2402e: vmov r0, s1 */
    s0 = (float)to_bits(s0); /* 0x24032: vcvt.f32.u32 s0, s0 */
    *(float *)(r11 + (28)) = s0; /* 0x24036: vstr s0, [r11, #28] */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x2403a: vcvt.s32.f32 s0, s0 */
    r2 = *(uint16_t *)(r3 + (0)); /* 0x2403e: ldrh r2, [r3] */
    r1 = to_bits(s0); /* 0x24040: vmov r1, s0 */
    flags_sub(r1, 0x1, &n, &z, &c, &v); /* 0x24044: cmp r1, #0x1 */
    if (z) { goto L245e6; } /* 0x24046: beq.w 0x245e6 */
    r1 = (uintptr_t)((const uint8_t *)rate_curve + 0); /* 0x2404a: ldr r1, [pc, #0x3ac] */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x2404c: add.w r0, r1, r0, lsl #2 */
    s3 = 0x1.d6cb720000000p-13f; /* 0x24050: vldr s3, [pc, #936] */
    s0 = 0x1.305a240000000p-19f; /* 0x24054: vldr s0, [pc, #936] */
    s1 = *(float *)(r0 + (0)); /* 0x24058: vldr s1, [r0] */
    s0 = s0 + (s1 * s3); /* 0x2405c: vmla.f32 s0, s1, s3 */
L24060: flags_sub(r8, 0x0, &n, &z, &c, &v); /* 0x24060: cmp.w r8, #0x0 */
    s1 = 0x1.db8cda0000000p-13f; /* 0x24064: vldr s1, [pc, #924] */
    *(float *)(r11 + (4)) = s0; /* 0x24068: vstr s0, [r11, #4] */
    s4 = *(float *)(r11 + (16)); /* 0x2406c: vldr s4, [r11, #16] */
    s3 = *(float *)(r11 + (8)); /* 0x24070: vldr s3, [r11, #8] */
    s2 = (s2 - s4); /* 0x24074: vsub.f32 s2, s2, s4 */
    s0 = (s0 - s3); /* 0x24078: vsub.f32 s0, s0, s3 */
    s20 = (s2 * s1); /* 0x2407c: vmul.f32 s20, s2, s1 */
    s19 = (s0 * s1); /* 0x24080: vmul.f32 s19, s0, s1 */
    ; /* 0x24084: itt le */
    ; /* 0x24086: vpople {d8, d9, d10, d11, d12, d13} */
    if (z || n != v) { return; } /* 0x2408a: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s21 = 0x1.921fb60000000p+2f; /* 0x2408e: vldr s21, [pc, #888] */
    s22 = 0x1.1400000000000p+6f; /* 0x24092: vldr s22, [pc, #888] */
    r5 = (uintptr_t)((uint8_t *)state + 36); /* 0x24096: ldr r5, [pc, #0x378] */
    r6 = (uintptr_t)((uint8_t *)state + 452); /* 0x24098: ldr r6, [pc, #0x378] */
    s16 = 2.000000e+01f; /* 0x2409a: vmov.f32 s16, #2.000000e+01 */
    ; /* 0x2409e: nop  */
L240a0: r0 = *(uint8_t *)(r10 + (0)); /* 0x240a0: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x240a4: cmp r0, #0x0 */
    if (z) { goto L245d6; } /* 0x240a6: beq.w 0x245d6 */
    s0 = *(float *)(r11 + (16)); /* 0x240aa: vldr s0, [r11, #16] */
    r7 = r9 + (((uint32_t)r4 << 2)); /* 0x240ae: add.w r7, r9, r4, lsl #2 */
    s0 = (s0 + s20); /* 0x240b2: vadd.f32 s0, s0, s20 */
    s23 = *(float *)(r7 + (0)); /* 0x240b6: vldr s23, [r7] */
    *(float *)(r11 + (16)) = s0; /* 0x240ba: vstr s0, [r11, #16] */
    s0 = *(float *)(r11 + (8)); /* 0x240be: vldr s0, [r11, #8] */
    s0 = (s0 + s19); /* 0x240c2: vadd.f32 s0, s0, s19 */
    *(float *)(r11 + (8)) = s0; /* 0x240c6: vstr s0, [r11, #8] */
    s24 = (s17 / s0); /* 0x240ca: vdiv.f32 s24, s17, s0 */
    s1 = *(float *)(r11 + (0)); /* 0x240ce: vldr s1, [r11] */
    s0 = (s0 * s21); /* 0x240d2: vmul.f32 s0, s0, s21 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x240d6: vcvt.f32.s32 s1, s1 */
    s0 = (s0 * s1); /* 0x240da: vmul.f32 s0, s0, s1 */
    s0 = stock_lfo(s0, false); /* 0x240de: bl 0x239ec */
    r0 = *(AliasWord *)(r11 + (0)); /* 0x240e2: ldr.w r0, [r11] */
    s2 = -(s0); /* 0x240e6: vneg.f32 s2, s0 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x240ea: adds r0, r0, #0x1 */
    *(AliasWord *)(r11 + (0)) = r0; /* 0x240ec: str.w r0, [r11] */
    s1 = from_bits(r0); /* 0x240f0: vmov s1, r0 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x240f4: vcvt.f32.s32 s1, s1 */
    fn = (s1 < s24); fz = (s1 == s24); fv = (s1 != s1 || s24 != s24); fc = !fn; /* 0x240f8: vcmpe.f32 s1, s24 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240fc: vmrs APSR_nzcv, fpscr */
    ; /* 0x24100: itt ge */
    if (n == v) { r0 = 0x0; } /* 0x24102: movge r0, #0x0 */
    if (n == v) { *(AliasWord *)(r11 + (0)) = r0; } /* 0x24104: strge.w r0, [r11] */
    s6 = 1.000000e+00f; /* 0x24108: vmov.f32 s6, #1.000000e+00 */
    s5 = 5.000000e-01f; /* 0x2410c: vmov.f32 s5, #5.000000e-01 */
    s4 = 0x1.1400000000000p+6f; /* 0x24110: vldr s4, [pc, #760] */
    s2 = (s2 + s6); /* 0x24114: vadd.f32 s2, s2, s6 */
    s6 = (s0 + s17); /* 0x24118: vadd.f32 s6, s0, s17 */
    s1 = s16; /* 0x2411c: vmov.f32 s1, s16 */
    r0 = (uintptr_t)((uint8_t *)state + 876); /* 0x24120: ldr r0, [pc, #0x2f4] */
    s0 = (s2 * s5); /* 0x24122: vmul.f32 s0, s2, s5 */
    s2 = (s6 * s18); /* 0x24126: vmul.f32 s2, s6, s18 */
    s3 = *(float *)(r11 + (16)); /* 0x2412a: vldr s3, [r11, #16] */
    r3 = r0 - (0x18); /* 0x2412e: sub.w r3, r0, #0x18 */
    s0 = (s0 * s4); /* 0x24132: vmul.f32 s0, s0, s4 */
    s5 = (s2 * s22); /* 0x24136: vmul.f32 s5, s2, s22 */
    s2 = s1; /* 0x2413a: vmov.f32 s2, s1 */
    *(float *)(r0 + (0)) = s23; /* 0x2413e: vstr s23, [r0] */
    s2 = s2 + (s0 * s3); /* 0x24142: vmla.f32 s2, s0, s3 */
    s0 = *(float *)(r3 + (0)); /* 0x24146: vldr s0, [r3] */
    s1 = s1 + (s5 * s3); /* 0x2414a: vmla.f32 s1, s5, s3 */
    s11 = *(float *)(r3 + (4)); /* 0x2414e: vldr s11, [r3, #4] */
    s0 = (s23 * s0); /* 0x24152: vmul.f32 s0, s23, s0 */
    s5 = *(float *)(r0 + (4)); /* 0x24156: vldr s5, [r0, #4] */
    s10 = *(float *)(r3 + (8)); /* 0x2415a: vldr s10, [r3, #8] */
    s9 = *(float *)(r0 + (8)); /* 0x2415e: vldr s9, [r0, #8] */
    s0 = s0 + (s5 * s11); /* 0x24162: vmla.f32 s0, s5, s11 */
    r1 = r0 + (0xc); /* 0x24166: add.w r1, r0, #0xc */
    r2 = r0 - (0xc); /* 0x2416a: sub.w r2, r0, #0xc */
    s3 = *(float *)(r1 + (4)); /* 0x2416e: vldr s3, [r1, #4] */
    s8 = *(float *)(r2 + (4)); /* 0x24172: vldr s8, [r2, #4] */
    s4 = s1; /* 0x24176: vmov.f32 s4, s1 */
    s0 = s0 + (s9 * s10); /* 0x2417a: vmla.f32 s0, s9, s10 */
    s1 = *(float *)(r1 + (8)); /* 0x2417e: vldr s1, [r1, #8] */
    s7 = *(float *)(r2 + (8)); /* 0x24182: vldr s7, [r2, #8] */
    s6 = *(float *)(r2 + (0)); /* 0x24186: vldr s6, [r2] */
    r3 = r0 + (0x18); /* 0x2418a: add.w r3, r0, #0x18 */
    s0 = s0 - (s3 * s8); /* 0x2418e: vmls.f32 s0, s3, s8 */
    s0 = s0 - (s1 * s7); /* 0x24192: vmls.f32 s0, s1, s7 */
    s1 = (s0 / s6); /* 0x24196: vdiv.f32 s1, s0, s6 */
    *(float *)(r1 + (0)) = s1; /* 0x2419a: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s5; /* 0x2419e: vstr s5, [r0, #8] */
    *(float *)(r0 + (4)) = s23; /* 0x241a2: vstr s23, [r0, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x241a6: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x241aa: vstr s1, [r1, #4] */
    r1 = r0 + (0x30); /* 0x241ae: add.w r1, r0, #0x30 */
    flags_add(r0, 0x3c, &n, &z, &c, &v); r0 = r0 + (0x3c); /* 0x241b2: adds r0, #0x3c */
    *(float *)(r1 + (0)) = s1; /* 0x241b4: vstr s1, [r1] */
    s3 = *(float *)(r3 + (0)); /* 0x241b8: vldr s3, [r3] */
    s12 = *(float *)(r3 + (4)); /* 0x241bc: vldr s12, [r3, #4] */
    s6 = *(float *)(r1 + (4)); /* 0x241c0: vldr s6, [r1, #4] */
    s3 = (s1 * s3); /* 0x241c4: vmul.f32 s3, s1, s3 */
    s11 = *(float *)(r3 + (8)); /* 0x241c8: vldr s11, [r3, #8] */
    s10 = *(float *)(r1 + (8)); /* 0x241cc: vldr s10, [r1, #8] */
    r2 = r0 - (0x18); /* 0x241d0: sub.w r2, r0, #0x18 */
    s3 = s3 + (s6 * s12); /* 0x241d4: vmla.f32 s3, s6, s12 */
    s8 = *(float *)(r2 + (4)); /* 0x241d8: vldr s8, [r2, #4] */
    s5 = *(float *)(r0 + (4)); /* 0x241dc: vldr s5, [r0, #4] */
    s0 = *(float *)(r2 + (8)); /* 0x241e0: vldr s0, [r2, #8] */
    s9 = *(float *)(r0 + (8)); /* 0x241e4: vldr s9, [r0, #8] */
    s7 = *(float *)(r2 + (0)); /* 0x241e8: vldr s7, [r2] */
    s3 = s3 + (s10 * s11); /* 0x241ec: vmla.f32 s3, s10, s11 */
    s3 = s3 - (s5 * s8); /* 0x241f0: vmls.f32 s3, s5, s8 */
    s3 = s3 - (s9 * s0); /* 0x241f4: vmls.f32 s3, s9, s0 */
    s0 = (s3 / s7); /* 0x241f8: vdiv.f32 s0, s3, s7 */
    *(float *)(r0 + (0)) = s0; /* 0x241fc: vstr s0, [r0] */
    *(float *)(r1 + (8)) = s6; /* 0x24200: vstr s6, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x24204: vstr s1, [r1, #4] */
    s1 = s4; /* 0x24208: vmov.f32 s1, s4 */
    *(float *)(r0 + (8)) = s5; /* 0x2420c: vstr s5, [r0, #8] */
    s3 = from_bits((uint32_t)truncate_signed(s1)); /* 0x24210: vcvt.s32.f32 s3, s1 */
    *(float *)(r0 + (4)) = s0; /* 0x24214: vstr s0, [r0, #4] */
    r3 = *(AliasWord *)(r5 + (0)); /* 0x24218: ldr r3, [r5] */
    r0 = r0 - (0x374); /* 0x2421a: sub.w r0, r0, #0x374 */
    r2 = to_bits(s3); /* 0x2421e: vmov r2, s3 */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x24222: movs r1, #0x0 */
    r12 = r0 + (((uint32_t)r3 << 2)); /* 0x24224: add.w r12, r0, r3, lsl #2 */
    s3 = from_bits(r2); /* 0x24228: vmov s3, r2 */
    s3 = (float)(int32_t)to_bits(s3); /* 0x2422c: vcvt.f32.s32 s3, s3 */
    flags_add(r3, 0x1, &n, &z, &c, &v); r3 = r3 + (0x1); /* 0x24230: adds r3, r3, #0x1 */
    *(float *)(r12 + (0)) = s0; /* 0x24232: vstr s0, [r12] */
    flags_sub(r3, 0x63, &n, &z, &c, &v); /* 0x24236: cmp r3, #0x63 */
    *(AliasWord *)(r5 + (0)) = r3; /* 0x24238: str r3, [r5] */
    s1 = (s1 - s3); /* 0x2423a: vsub.f32 s1, s1, s3 */
    ; /* 0x2423e: it gt */
    if (!z && n == v) { *(AliasWord *)(r5 + (0)) = r1; } /* 0x24240: strgt r1, [r5] */
    r3 = (uintptr_t)((uint8_t *)state + 44); /* 0x24242: ldr r3, [pc, #0x1d8] */
    r12 = *(AliasWord *)(r5 + (0)); /* 0x24244: ldr.w r12, [r5] */
    flags_sub(r12, r2, &n, &z, &c, &v); r2 = r12 - (r2); /* 0x24248: subs.w r2, r12, r2 */
    *(AliasWord *)(r3 + (0)) = r2; /* 0x2424c: str r2, [r3] */
    ; /* 0x2424e: itt mi */
    if (n) { r2 = r2 + (0x64); } /* 0x24250: addmi r2, #0x64 */
    if (n) { *(AliasWord *)(r3 + (0)) = r2; } /* 0x24252: strmi r2, [r3] */
    r12 = r0 + (((uint32_t)r2 << 2)); /* 0x24254: add.w r12, r0, r2, lsl #2 */
    flags_sub(r2, 0x1, &n, &z, &c, &v); r2 = r2 - (0x1); /* 0x24258: subs r2, r2, #0x1 */
    s4 = *(float *)(r12 + (0)); /* 0x2425a: vldr s4, [r12] */
    *(AliasWord *)(r3 + (0)) = r2; /* 0x2425e: str r2, [r3] */
    ; /* 0x24260: itt mi */
    if (n) { r2 = r2 + (0x64); } /* 0x24262: addmi r2, #0x64 */
    if (n) { *(AliasWord *)(r3 + (0)) = r2; } /* 0x24264: strmi r2, [r3] */
    r0 = r0 + (((uint32_t)r2 << 2)); /* 0x24266: add.w r0, r0, r2, lsl #2 */
    r2 = *(AliasWord *)(r5 + (0x4)); /* 0x2426a: ldr r2, [r5, #0x4] */
    s5 = (s17 - s1); /* 0x2426c: vsub.f32 s5, s17, s1 */
    s3 = *(float *)(r0 + (0)); /* 0x24270: vldr s3, [r0] */
    r12 = r6 + (((uint32_t)r2 << 2)); /* 0x24274: add.w r12, r6, r2, lsl #2 */
    flags_add(r2, 0x1, &n, &z, &c, &v); r2 = r2 + (0x1); /* 0x24278: adds r2, r2, #0x1 */
    s3 = (s3 * s1); /* 0x2427a: vmul.f32 s3, s3, s1 */
    s1 = from_bits((uint32_t)truncate_signed(s2)); /* 0x2427e: vcvt.s32.f32 s1, s2 */
    *(float *)(r12 + (0)) = s0; /* 0x24282: vstr s0, [r12] */
    flags_sub(r2, 0x63, &n, &z, &c, &v); /* 0x24286: cmp r2, #0x63 */
    *(AliasWord *)(r5 + (0x4)) = r2; /* 0x24288: str r2, [r5, #0x4] */
    r0 = to_bits(s1); /* 0x2428a: vmov r0, s1 */
    s3 = s3 + (s4 * s5); /* 0x2428e: vmla.f32 s3, s4, s5 */
    s1 = from_bits(r0); /* 0x24292: vmov s1, r0 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x24296: vcvt.f32.s32 s1, s1 */
    s1 = (s2 - s1); /* 0x2429a: vsub.f32 s1, s2, s1 */
    ; /* 0x2429e: ite gt */
    if (!z && n == v) { *(AliasWord *)(r5 + (0x4)) = r1; } /* 0x242a0: strgt r1, [r5, #0x4] */
    if (z || n != v) { r1 = r2; } /* 0x242a2: movle r1, r2 */
    flags_sub(r1, r0, &n, &z, &c, &v); r0 = r1 - (r0); /* 0x242a4: subs r0, r1, r0 */
    *(AliasWord *)(r3 + (0x4)) = r0; /* 0x242a6: str r0, [r3, #0x4] */
    ; /* 0x242a8: itt mi */
    if (n) { r0 = r0 + (0x64); } /* 0x242aa: addmi r0, #0x64 */
    if (n) { *(AliasWord *)(r3 + (0x4)) = r0; } /* 0x242ac: strmi r0, [r3, #0x4] */
    r1 = r6 + (((uint32_t)r0 << 2)); /* 0x242ae: add.w r1, r6, r0, lsl #2 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); r0 = r0 - (0x1); /* 0x242b2: subs r0, r0, #0x1 */
    s0 = *(float *)(r1 + (0)); /* 0x242b4: vldr s0, [r1] */
    *(AliasWord *)(r3 + (0x4)) = r0; /* 0x242b8: str r0, [r3, #0x4] */
    ; /* 0x242ba: itt mi */
    if (n) { r0 = r0 + (0x64); } /* 0x242bc: addmi r0, #0x64 */
    if (n) { *(AliasWord *)(r3 + (0x4)) = r0; } /* 0x242be: strmi r0, [r3, #0x4] */
    r0 = r6 + (((uint32_t)r0 << 2)); /* 0x242c0: add.w r0, r6, r0, lsl #2 */
    s4 = (s17 - s1); /* 0x242c4: vsub.f32 s4, s17, s1 */
    s2 = *(float *)(r0 + (0)); /* 0x242c8: vldr s2, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 988); /* 0x242cc: ldr r0, [pc, #0x150] */
    s1 = (s2 * s1); /* 0x242ce: vmul.f32 s1, s2, s1 */
    *(float *)(r0 + (0)) = s3; /* 0x242d2: vstr s3, [r0] */
    flags_sub(r0, 0x28, &n, &z, &c, &v); r0 = r0 - (0x28); /* 0x242d6: subs r0, #0x28 */
    s9 = *(float *)(r0 + (0)); /* 0x242d8: vldr s9, [r0] */
    flags_add(r0, 0x28, &n, &z, &c, &v); r0 = r0 + (0x28); /* 0x242dc: adds r0, #0x28 */
    s1 = s1 + (s0 * s4); /* 0x242de: vmla.f32 s1, s0, s4 */
    s7 = *(float *)(r0 + (4)); /* 0x242e2: vldr s7, [r0, #4] */
    flags_sub(r0, 0x28, &n, &z, &c, &v); r0 = r0 - (0x28); /* 0x242e6: subs r0, #0x28 */
    s0 = (s3 * s9); /* 0x242e8: vmul.f32 s0, s3, s9 */
    s4 = *(float *)(r0 + (4)); /* 0x242ec: vldr s4, [r0, #4] */
    flags_add(r0, 0x28, &n, &z, &c, &v); r0 = r0 + (0x28); /* 0x242f0: adds r0, #0x28 */
    s24 = *(float *)(r0 + (8)); /* 0x242f2: vldr s24, [r0, #8] */
    flags_sub(r0, 0x28, &n, &z, &c, &v); r0 = r0 - (0x28); /* 0x242f6: subs r0, #0x28 */
    s0 = s0 + (s7 * s4); /* 0x242f8: vmla.f32 s0, s7, s4 */
    s8 = *(float *)(r0 + (8)); /* 0x242fc: vldr s8, [r0, #8] */
    flags_add(r0, 0x28, &n, &z, &c, &v); r0 = r0 + (0x28); /* 0x24300: adds r0, #0x28 */
    s23 = *(float *)(r0 + (12)); /* 0x24302: vldr s23, [r0, #12] */
    flags_sub(r0, 0x28, &n, &z, &c, &v); r0 = r0 - (0x28); /* 0x24306: subs r0, #0x28 */
    s0 = s0 + (s24 * s8); /* 0x24308: vmla.f32 s0, s24, s8 */
    s10 = *(float *)(r0 + (12)); /* 0x2430c: vldr s10, [r0, #12] */
    flags_add(r0, 0x3c, &n, &z, &c, &v); r0 = r0 + (0x3c); /* 0x24310: adds r0, #0x3c */
    r2 = r0 - (0x14); /* 0x24312: sub.w r2, r0, #0x14 */
    r1 = r0 - (0x28); /* 0x24316: sub.w r1, r0, #0x28 */
    s2 = *(float *)(r2 + (16)); /* 0x2431a: vldr s2, [r2, #16] */
    s0 = s0 + (s23 * s10); /* 0x2431e: vmla.f32 s0, s23, s10 */
    r2 = r0 - (0x3c); /* 0x24322: sub.w r2, r0, #0x3c */
    s25 = *(float *)(r0 + (4)); /* 0x24326: vldr s25, [r0, #4] */
    s14 = *(float *)(r2 + (16)); /* 0x2432a: vldr s14, [r2, #16] */
    s15 = *(float *)(r1 + (4)); /* 0x2432e: vldr s15, [r1, #4] */
    s5 = *(float *)(r0 + (8)); /* 0x24332: vldr s5, [r0, #8] */
    s0 = s0 + (s2 * s14); /* 0x24336: vmla.f32 s0, s2, s14 */
    s13 = *(float *)(r1 + (8)); /* 0x2433a: vldr s13, [r1, #8] */
    s26 = *(float *)(r0 + (12)); /* 0x2433e: vldr s26, [r0, #12] */
    s6 = *(float *)(r1 + (12)); /* 0x24342: vldr s6, [r1, #12] */
    s2 = *(float *)(r0 + (16)); /* 0x24346: vldr s2, [r0, #16] */
    s12 = *(float *)(r1 + (16)); /* 0x2434a: vldr s12, [r1, #16] */
    s0 = s0 - (s25 * s15); /* 0x2434e: vmls.f32 s0, s25, s15 */
    s11 = *(float *)(r1 + (0)); /* 0x24352: vldr s11, [r1] */
    r1 = r0 - (0x14); /* 0x24356: sub.w r1, r0, #0x14 */
    s0 = s0 - (s5 * s13); /* 0x2435a: vmls.f32 s0, s5, s13 */
    s0 = s0 - (s26 * s6); /* 0x2435e: vmls.f32 s0, s26, s6 */
    s0 = s0 - (s2 * s12); /* 0x24362: vmls.f32 s0, s2, s12 */
    s2 = (s0 / s11); /* 0x24366: vdiv.f32 s2, s0, s11 */
    s0 = (s1 * s9); /* 0x2436a: vmul.f32 s0, s1, s9 */
    *(float *)(r0 + (0)) = s2; /* 0x2436e: vstr s2, [r0] */
    *(float *)(r1 + (16)) = s23; /* 0x24372: vstr s23, [r1, #16] */
    *(float *)(r1 + (12)) = s24; /* 0x24376: vstr s24, [r1, #12] */
    *(float *)(r1 + (8)) = s7; /* 0x2437a: vstr s7, [r1, #8] */
    *(float *)(r1 + (4)) = s3; /* 0x2437e: vstr s3, [r1, #4] */
    *(float *)(r0 + (16)) = s26; /* 0x24382: vstr s26, [r0, #16] */
    *(float *)(r0 + (12)) = s5; /* 0x24386: vstr s5, [r0, #12] */
    *(float *)(r0 + (8)) = s25; /* 0x2438a: vstr s25, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x2438e: vstr s2, [r0, #4] */
    flags_add(r0, 0x14, &n, &z, &c, &v); r0 = r0 + (0x14); /* 0x24392: adds r0, #0x14 */
    r1 = r0 + (0x14); /* 0x24394: add.w r1, r0, #0x14 */
    *(float *)(r0 + (0)) = s1; /* 0x24398: vstr s1, [r0] */
    s7 = *(float *)(r0 + (4)); /* 0x2439c: vldr s7, [r0, #4] */
    s5 = *(float *)(r0 + (8)); /* 0x243a0: vldr s5, [r0, #8] */
    s3 = *(float *)(r0 + (16)); /* 0x243a4: vldr s3, [r0, #16] */
    s0 = s0 + (s7 * s4); /* 0x243a8: vmla.f32 s0, s7, s4 */
    s9 = *(float *)(r1 + (4)); /* 0x243ac: vldr s9, [r1, #4] */
    s4 = *(float *)(r1 + (12)); /* 0x243b0: vldr s4, [r1, #12] */
    s0 = s0 + (s5 * s8); /* 0x243b4: vmla.f32 s0, s5, s8 */
    s8 = *(float *)(r0 + (12)); /* 0x243b8: vldr s8, [r0, #12] */
    s0 = s0 + (s8 * s10); /* 0x243bc: vmla.f32 s0, s8, s10 */
    s10 = *(float *)(r1 + (8)); /* 0x243c0: vldr s10, [r1, #8] */
    s0 = s0 + (s3 * s14); /* 0x243c4: vmla.f32 s0, s3, s14 */
    s3 = *(float *)(r1 + (16)); /* 0x243c8: vldr s3, [r1, #16] */
    s0 = s0 - (s9 * s15); /* 0x243cc: vmls.f32 s0, s9, s15 */
    s0 = s0 - (s10 * s13); /* 0x243d0: vmls.f32 s0, s10, s13 */
    s0 = s0 - (s4 * s6); /* 0x243d4: vmls.f32 s0, s4, s6 */
    s0 = s0 - (s3 * s12); /* 0x243d8: vmls.f32 s0, s3, s12 */
    s3 = (s0 / s11); /* 0x243dc: vdiv.f32 s3, s0, s11 */
    *(float *)(r1 + (0)) = s3; /* 0x243e0: vstr s3, [r1] */
    *(float *)(r0 + (16)) = s8; /* 0x243e4: vstr s8, [r0, #16] */
    *(float *)(r0 + (12)) = s5; /* 0x243e8: vstr s5, [r0, #12] */
    goto L24424; /* 0x243ec: b 0x24424 */
L24424: *(float *)(r0 + (8)) = s7; /* 0x24424: vstr s7, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x24428: vstr s1, [r0, #4] */
    *(float *)(r1 + (16)) = s4; /* 0x2442c: vstr s4, [r1, #16] */
    *(float *)(r1 + (12)) = s10; /* 0x24430: vstr s10, [r1, #12] */
    *(float *)(r1 + (8)) = s9; /* 0x24434: vstr s9, [r1, #8] */
    *(float *)(r1 + (4)) = s3; /* 0x24438: vstr s3, [r1, #4] */
    r1 = r0 + (0x40); /* 0x2443c: add.w r1, r0, #0x40 */
    flags_add(r0, 0x28, &n, &z, &c, &v); r0 = r0 + (0x28); /* 0x24440: adds r0, #0x28 */
    *(float *)(r1 + (0)) = s2; /* 0x24442: vstr s2, [r1] */
    s11 = *(float *)(r0 + (0)); /* 0x24446: vldr s11, [r0] */
    s9 = *(float *)(r1 + (4)); /* 0x2444a: vldr s9, [r1, #4] */
    s5 = *(float *)(r0 + (4)); /* 0x2444e: vldr s5, [r0, #4] */
    s0 = (s2 * s11); /* 0x24452: vmul.f32 s0, s2, s11 */
    s1 = *(float *)(r1 + (8)); /* 0x24456: vldr s1, [r1, #8] */
    s10 = *(float *)(r0 + (8)); /* 0x2445a: vldr s10, [r0, #8] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x2445e: adds r0, #0x24 */
    s0 = s0 + (s9 * s5); /* 0x24460: vmla.f32 s0, s9, s5 */
    r2 = r0 - (0x18); /* 0x24464: sub.w r2, r0, #0x18 */
    s8 = *(float *)(r0 + (4)); /* 0x24468: vldr s8, [r0, #4] */
    s4 = *(float *)(r2 + (4)); /* 0x2446c: vldr s4, [r2, #4] */
    s6 = *(float *)(r2 + (8)); /* 0x24470: vldr s6, [r2, #8] */
    s7 = *(float *)(r2 + (0)); /* 0x24474: vldr s7, [r2] */
    s0 = s0 + (s1 * s10); /* 0x24478: vmla.f32 s0, s1, s10 */
    s1 = *(float *)(r0 + (8)); /* 0x2447c: vldr s1, [r0, #8] */
    s0 = s0 - (s8 * s4); /* 0x24480: vmls.f32 s0, s8, s4 */
    s0 = s0 - (s1 * s6); /* 0x24484: vmls.f32 s0, s1, s6 */
    s1 = (s0 / s7); /* 0x24488: vdiv.f32 s1, s0, s7 */
    s0 = (s3 * s11); /* 0x2448c: vmul.f32 s0, s3, s11 */
    *(float *)(r0 + (0)) = s1; /* 0x24490: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s9; /* 0x24494: vstr s9, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x24498: vstr s2, [r1, #4] */
    *(float *)(r0 + (8)) = s8; /* 0x2449c: vstr s8, [r0, #8] */
    r1 = r0 + (0xc); /* 0x244a0: add.w r1, r0, #0xc */
    *(float *)(r0 + (4)) = s1; /* 0x244a4: vstr s1, [r0, #4] */
    *(float *)(r1 + (0)) = s3; /* 0x244a8: vstr s3, [r1] */
    s8 = *(float *)(r1 + (4)); /* 0x244ac: vldr s8, [r1, #4] */
    s2 = *(float *)(r1 + (8)); /* 0x244b0: vldr s2, [r1, #8] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x244b4: adds r0, #0x18 */
    s0 = s0 + (s8 * s5); /* 0x244b6: vmla.f32 s0, s8, s5 */
    s5 = *(float *)(r0 + (4)); /* 0x244ba: vldr s5, [r0, #4] */
    s0 = s0 + (s2 * s10); /* 0x244be: vmla.f32 s0, s2, s10 */
    s2 = *(float *)(r0 + (8)); /* 0x244c2: vldr s2, [r0, #8] */
    s0 = s0 - (s5 * s4); /* 0x244c6: vmls.f32 s0, s5, s4 */
    s0 = s0 - (s2 * s6); /* 0x244ca: vmls.f32 s0, s2, s6 */
    s2 = (s0 / s7); /* 0x244ce: vdiv.f32 s2, s0, s7 */
    *(float *)(r0 + (0)) = s2; /* 0x244d2: vstr s2, [r0] */
    *(float *)(r1 + (8)) = s8; /* 0x244d6: vstr s8, [r1, #8] */
    *(float *)(r1 + (4)) = s3; /* 0x244da: vstr s3, [r1, #4] */
    *(float *)(r0 + (8)) = s5; /* 0x244de: vstr s5, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x244e2: vstr s2, [r0, #4] */
    flags_add(r0, 0x2c, &n, &z, &c, &v); r0 = r0 + (0x2c); /* 0x244e6: adds r0, #0x2c */
    r1 = r0 - (0x20); /* 0x244e8: sub.w r1, r0, #0x20 */
    *(float *)(r0 + (0)) = s1; /* 0x244ec: vstr s1, [r0] */
    s3 = *(float *)(r1 + (0)); /* 0x244f0: vldr s3, [r1] */
    s15 = *(float *)(r0 + (4)); /* 0x244f4: vldr s15, [r0, #4] */
    s5 = *(float *)(r1 + (4)); /* 0x244f8: vldr s5, [r1, #4] */
    s0 = (s1 * s3); /* 0x244fc: vmul.f32 s0, s1, s3 */
    s14 = *(float *)(r0 + (8)); /* 0x24500: vldr s14, [r0, #8] */
    s11 = *(float *)(r1 + (8)); /* 0x24504: vldr s11, [r1, #8] */
    s6 = *(float *)(r0 + (12)); /* 0x24508: vldr s6, [r0, #12] */
    s0 = s0 + (s15 * s5); /* 0x2450c: vmla.f32 s0, s15, s5 */
    s4 = *(float *)(r1 + (12)); /* 0x24510: vldr s4, [r1, #12] */
    r1 = r0 + (0x10); /* 0x24514: add.w r1, r0, #0x10 */
    r2 = r0 - (0x10); /* 0x24518: sub.w r2, r0, #0x10 */
    s12 = *(float *)(r1 + (4)); /* 0x2451c: vldr s12, [r1, #4] */
    s8 = *(float *)(r2 + (4)); /* 0x24520: vldr s8, [r2, #4] */
    s0 = s0 + (s14 * s11); /* 0x24524: vmla.f32 s0, s14, s11 */
    s13 = *(float *)(r1 + (8)); /* 0x24528: vldr s13, [r1, #8] */
    s7 = *(float *)(r1 + (12)); /* 0x2452c: vldr s7, [r1, #12] */
    s9 = *(float *)(r2 + (12)); /* 0x24530: vldr s9, [r2, #12] */
    s0 = s0 + (s6 * s4); /* 0x24534: vmla.f32 s0, s6, s4 */
    s6 = *(float *)(r2 + (8)); /* 0x24538: vldr s6, [r2, #8] */
    s0 = s0 - (s12 * s8); /* 0x2453c: vmls.f32 s0, s12, s8 */
    s0 = s0 - (s13 * s6); /* 0x24540: vmls.f32 s0, s13, s6 */
    s0 = s0 - (s7 * s9); /* 0x24544: vmls.f32 s0, s7, s9 */
    s10 = *(float *)(r2 + (0)); /* 0x24548: vldr s10, [r2] */
    s7 = (s0 / s10); /* 0x2454c: vdiv.f32 s7, s0, s10 */
    s0 = (s2 * s3); /* 0x24550: vmul.f32 s0, s2, s3 */
    *(float *)(r1 + (0)) = s7; /* 0x24554: vstr s7, [r1] */
    *(float *)(r0 + (12)) = s14; /* 0x24558: vstr s14, [r0, #12] */
    *(float *)(r0 + (8)) = s15; /* 0x2455c: vstr s15, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x24560: vstr s1, [r0, #4] */
    *(float *)(r1 + (12)) = s13; /* 0x24564: vstr s13, [r1, #12] */
    *(float *)(r1 + (8)) = s12; /* 0x24568: vstr s12, [r1, #8] */
    *(float *)(r1 + (4)) = s7; /* 0x2456c: vstr s7, [r1, #4] */
    r1 = r0 + (0x20); /* 0x24570: add.w r1, r0, #0x20 */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x24574: adds r0, #0x30 */
    *(float *)(r1 + (0)) = s2; /* 0x24576: vstr s2, [r1] */
    s12 = *(float *)(r1 + (4)); /* 0x2457a: vldr s12, [r1, #4] */
    s3 = *(float *)(r1 + (8)); /* 0x2457e: vldr s3, [r1, #8] */
    s1 = *(float *)(r1 + (12)); /* 0x24582: vldr s1, [r1, #12] */
    s0 = s0 + (s12 * s5); /* 0x24586: vmla.f32 s0, s12, s5 */
    s5 = *(float *)(r0 + (12)); /* 0x2458a: vldr s5, [r0, #12] */
    s0 = s0 + (s3 * s11); /* 0x2458e: vmla.f32 s0, s3, s11 */
    s0 = s0 + (s1 * s4); /* 0x24592: vmla.f32 s0, s1, s4 */
    s1 = *(float *)(r0 + (4)); /* 0x24596: vldr s1, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x2459a: vldr s4, [r0, #8] */
    s0 = s0 - (s1 * s8); /* 0x2459e: vmls.f32 s0, s1, s8 */
    s0 = s0 - (s4 * s6); /* 0x245a2: vmls.f32 s0, s4, s6 */
    s0 = s0 - (s5 * s9); /* 0x245a6: vmls.f32 s0, s5, s9 */
    s5 = (s0 / s10); /* 0x245aa: vdiv.f32 s5, s0, s10 */
    *(float *)(r0 + (0)) = s5; /* 0x245ae: vstr s5, [r0] */
    *(float *)(r1 + (12)) = s3; /* 0x245b2: vstr s3, [r1, #12] */
    *(float *)(r1 + (8)) = s12; /* 0x245b6: vstr s12, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x245ba: vstr s2, [r1, #4] */
    *(float *)(r0 + (12)) = s4; /* 0x245be: vstr s4, [r0, #12] */
    *(float *)(r0 + (8)) = s1; /* 0x245c2: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s5; /* 0x245c6: vstr s5, [r0, #4] */
    *(float *)(r7 + (0)) = s7; /* 0x245ca: vstr s7, [r7] */
    s0 = *(float *)(r0 + (0)); /* 0x245ce: vldr s0, [r0] */
    *(float *)(r7 + (4)) = s0; /* 0x245d2: vstr s0, [r7, #4] */
L245d6: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x245d6: adds r4, r4, #0x2 */
    flags_sub(r4, r8, &n, &z, &c, &v); /* 0x245d8: cmp r4, r8 */
    if (n != v) { goto L240a0; } /* 0x245da: blt.w 0x240a0 */
    ; /* 0x245de: vpop {d8, d9, d10, d11, d12, d13} */
    return; /* 0x245e2: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
L245e6: flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x245e6: cmp r0, #0x0 */
    ; /* 0x245e8: it eq */
    if (z) { s16 = 4.000000e+00f; } /* 0x245ea: vmoveq.f32 s16, #4.000000e+00 */
    if (z) { goto L24652; } /* 0x245ee: beq 0x24652 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); /* 0x245f0: cmp r0, #0x1 */
    ; /* 0x245f2: it eq */
    if (z) { s16 = 2.000000e+00f; } /* 0x245f4: vmoveq.f32 s16, #2.000000e+00 */
    if (z) { goto L24652; } /* 0x245f8: beq 0x24652 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); /* 0x245fa: cmp r0, #0x2 */
    ; /* 0x245fc: it eq */
    if (z) { s16 = 3.000000e+00f; } /* 0x245fe: vmoveq.f32 s16, #3.000000e+00 */
    if (z) { goto L24652; } /* 0x24602: beq 0x24652 */
    flags_sub(r0, 0x3, &n, &z, &c, &v); /* 0x24604: cmp r0, #0x3 */
    ; /* 0x24606: it eq */
    if (z) { s16 = 0x1.5555540000000p+0f; } /* 0x24608: vldreq s16, [pc, #96] */
    if (z) { goto L24652; } /* 0x2460c: beq 0x24652 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x2460e: cmp r0, #0x4 */
    if (z) { goto L2464e; } /* 0x24610: beq 0x2464e */
    flags_sub(r0, 0x5, &n, &z, &c, &v); /* 0x24612: cmp r0, #0x5 */
    ; /* 0x24614: it eq */
    if (z) { s16 = 1.500000e+00f; } /* 0x24616: vmoveq.f32 s16, #1.500000e+00 */
    if (z) { goto L24652; } /* 0x2461a: beq 0x24652 */
    flags_sub(r0, 0x6, &n, &z, &c, &v); /* 0x2461c: cmp r0, #0x6 */
    ; /* 0x2461e: it eq */
    if (z) { s16 = 0x1.5555560000000p-1f; } /* 0x24620: vldreq s16, [pc, #76] */
    if (z) { goto L24652; } /* 0x24624: beq 0x24652 */
    flags_sub(r0, 0x7, &n, &z, &c, &v); /* 0x24626: cmp r0, #0x7 */
    ; /* 0x24628: it eq */
    if (z) { s16 = s18; } /* 0x2462a: vmoveq.f32 s16, s18 */
    if (z) { goto L24652; } /* 0x2462e: beq 0x24652 */
    flags_sub(r0, 0x8, &n, &z, &c, &v); /* 0x24630: cmp r0, #0x8 */
    ; /* 0x24632: it eq */
    if (z) { s16 = 7.500000e-01f; } /* 0x24634: vmoveq.f32 s16, #7.500000e-01 */
    if (z) { goto L24652; } /* 0x24638: beq 0x24652 */
    flags_sub(r0, 0x9, &n, &z, &c, &v); /* 0x2463a: cmp r0, #0x9 */
    ; /* 0x2463c: it eq */
    if (z) { s16 = 0x1.5555540000000p-2f; } /* 0x2463e: vldreq s16, [pc, #52] */
    if (z) { goto L24652; } /* 0x24642: beq 0x24652 */
    flags_sub(r0, 0xa, &n, &z, &c, &v); /* 0x24644: cmp r0, #0xa */
    ; /* 0x24646: it eq */
    if (z) { s16 = 2.500000e-01f; } /* 0x24648: vmoveq.f32 s16, #2.500000e-01 */
    if (z) { goto L24652; } /* 0x2464c: beq 0x24652 */
L2464e: s16 = s17; /* 0x2464e: vmov.f32 s16, s17 */
L24652: s0 = from_bits(r2); /* 0x24652: vmov s0, r2 */
    s1 = 0x1.60cccc0000000p+5f; /* 0x24656: vldr s1, [pc, #32] */
    s0 = (float)to_bits(s0); /* 0x2465a: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x2465e: vmul.f32 s0, s0, s1 */
    s1 = (s0 * s16); /* 0x24662: vmul.f32 s1, s0, s16 */
    s0 = (s17 / s1); /* 0x24666: vdiv.f32 s0, s17, s1 */
    goto L24060; /* 0x2466a: b 0x24060 */
}

AMPERO_EFFECT(init, process);
