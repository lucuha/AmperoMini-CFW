/* C transcription of Ekoverb. Stock DLY SHA-256: e2d268de02491238fa92dc2005dc633826dbf8025b96ae9c8eaf4cd7a33fe8e2 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[160];

#include "delay_reverb.h"
static const float decay_curve[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.028a1e0000000p-4f,
    0x1.6d9be40000000p-4f, 0x1.bfd0d00000000p-4f, 0x1.028a1e0000000p-3f, 0x1.210e020000000p-3f,
    0x1.3ca42a0000000p-3f, 0x1.5604180000000p-3f, 0x1.6da1220000000p-3f, 0x1.83cf2c0000000p-3f,
    0x1.98c7e20000000p-3f, 0x1.acba740000000p-3f, 0x1.bfcb920000000p-3f, 0x1.d215760000000p-3f,
    0x1.e3ad180000000p-3f, 0x1.f4a7720000000p-3f, 0x1.028a1e0000000p-2f, 0x1.0a7efa0000000p-2f,
    0x1.12378a0000000p-2f, 0x1.19bbae0000000p-2f, 0x1.210e020000000p-2f, 0x1.2831260000000p-2f,
    0x1.2f2a5a0000000p-2f, 0x1.35f99c0000000p-2f, 0x1.3ca42a0000000p-2f, 0x1.432ca60000000p-2f,
    0x1.49930c0000000p-2f, 0x1.4fd9fe0000000p-2f, 0x1.5604180000000p-2f, 0x1.5c115e0000000p-2f,
    0x1.62046c0000000p-2f, 0x1.67dd440000000p-2f, 0x1.6da1220000000p-2f, 0x1.734aca0000000p-2f,
    0x1.78e21a0000000p-2f, 0x1.7e61d00000000p-2f, 0x1.83cf2c0000000p-2f, 0x1.8927920000000p-2f,
    0x1.8e6d9c0000000p-2f, 0x1.93a3ec0000000p-2f, 0x1.98c7e20000000p-2f, 0x1.9ddc1e0000000p-2f,
    0x1.a2e0a00000000p-2f, 0x1.a7d5660000000p-2f, 0x1.acbd120000000p-2f, 0x1.b195040000000p-2f,
    0x1.b65fd80000000p-2f, 0x1.bb1d920000000p-2f, 0x1.bfcb920000000p-2f, 0x1.c471b40000000p-2f,
    0x1.c9081c0000000p-2f, 0x1.cd94080000000p-2f, 0x1.d215760000000p-2f, 0x1.d68c6a0000000p-2f,
    0x1.daf6400000000p-2f, 0x1.df583a0000000p-2f, 0x1.e3ad180000000p-2f, 0x1.e7fa1a0000000p-2f,
    0x1.ec3c9e0000000p-2f, 0x1.f077460000000p-2f, 0x1.f4a7720000000p-2f, 0x1.f8cfc00000000p-2f,
    0x1.fced920000000p-2f, 0x1.0083120000000p-1f, 0x1.028a1e0000000p-1f, 0x1.048d3a0000000p-1f,
    0x1.068b1a0000000p-1f, 0x1.08865a0000000p-1f, 0x1.0a7efa0000000p-1f, 0x1.0c725c0000000p-1f,
    0x1.0e63200000000p-1f, 0x1.104ea40000000p-1f, 0x1.1238da0000000p-1f, 0x1.141dd20000000p-1f,
    0x1.16002a0000000p-1f, 0x1.17dfe40000000p-1f, 0x1.19bbae0000000p-1f, 0x1.1b94da0000000p-1f,
    0x1.1d6b660000000p-1f, 0x1.1f3e040000000p-1f, 0x1.210e020000000p-1f, 0x1.22da120000000p-1f,
    0x1.24a4d20000000p-1f, 0x1.266cf40000000p-1f, 0x1.2831260000000p-1f, 0x1.29f2ba0000000p-1f,
    0x1.2bb2fe0000000p-1f, 0x1.2d6f540000000p-1f, 0x1.2f290a0000000p-1f, 0x1.30e1720000000p-1f,
    0x1.3295ea0000000p-1f, 0x1.3449120000000p-1f, 0x1.35f99c0000000p-1f, 0x1.37a7860000000p-1f,
    0x1.3954220000000p-1f, 0x1.3afcce0000000p-1f, 0x1.3ca42a0000000p-1f, 0x1.3e48e80000000p-1f,
    0x1.3fec560000000p-1f, 0x1.418d260000000p-1f, 0x1.432b560000000p-1f, 0x1.44c8360000000p-1f,
    0x1.4663c80000000p-1f, 0x1.47fb6a0000000p-1f, 0x1.4991bc0000000p-1f, 0x1.4b26c00000000p-1f,
    0x1.4cb9240000000p-1f, 0x1.4e4a380000000p-1f, 0x1.4fd9fe0000000p-1f, 0x1.5167240000000p-1f,
    0x1.52f1aa0000000p-1f, 0x1.547ae20000000p-1f, 0x1.5602ca0000000p-1f, 0x1.5789620000000p-1f,
    0x1.590d5a0000000p-1f, 0x1.5a90040000000p-1f, 0x1.5c115e0000000p-1f, 0x1.5d90180000000p-1f,
    0x1.5f0d840000000p-1f, 0x1.6089a00000000p-1f, 0x1.62046c0000000p-1f, 0x1.637c9a0000000p-1f,
    0x1.64f4c60000000p-1f, 0x1.666a560000000p-1f, 0x1.67de940000000p-1f, 0x1.6951820000000p-1f,
    0x1.6ac1d20000000p-1f, 0x1.6c32220000000p-1f, 0x1.6d9fd40000000p-1f, 0x1.6f0d840000000p-1f,
    0x1.7078960000000p-1f, 0x1.71e3a80000000p-1f, 0x1.734c1a0000000p-1f, 0x1.74b33e0000000p-1f,
    0x1.7619120000000p-1f, 0x1.777d960000000p-1f, 0x1.78e0ca0000000p-1f, 0x1.7a42ae0000000p-1f,
    0x1.7ba4940000000p-1f, 0x1.7d03da0000000p-1f, 0x1.7e61d00000000p-1f, 0x1.7fbe760000000p-1f,
    0x1.8119ce0000000p-1f, 0x1.8275260000000p-1f, 0x1.83cdde0000000p-1f, 0x1.8526960000000p-1f,
    0x1.867dfe0000000p-1f, 0x1.87d2c80000000p-1f, 0x1.8927920000000p-1f, 0x1.8a7b0c0000000p-1f,
    0x1.8bcd360000000p-1f, 0x1.8d1e100000000p-1f, 0x1.8e6eec0000000p-1f, 0x1.8fbd280000000p-1f,
    0x1.910b640000000p-1f, 0x1.9258500000000p-1f, 0x1.93a3ec0000000p-1f, 0x1.94ee3a0000000p-1f,
    0x1.9638860000000p-1f, 0x1.9781840000000p-1f, 0x1.98c7e20000000p-1f, 0x1.9a0f900000000p-1f,
    0x1.9b54a00000000p-1f, 0x1.9c99ae0000000p-1f, 0x1.9ddc1e0000000p-1f, 0x1.9f1e8e0000000p-1f,
    0x1.a060fe0000000p-1f, 0x1.a1a0d00000000p-1f, 0x1.a2e0a00000000p-1f, 0x1.a41f220000000p-1f,
    0x1.a55da20000000p-1f, 0x1.a699840000000p-1f, 0x1.a7d5660000000p-1f, 0x1.a911480000000p-1f,
    0x1.aa4a8c0000000p-1f, 0x1.ab83d00000000p-1f, 0x1.acbbc20000000p-1f, 0x1.adf3b60000000p-1f,
    0x1.af2a5a0000000p-1f, 0x1.b05fae0000000p-1f, 0x1.b195040000000p-1f, 0x1.b2c9080000000p-1f,
    0x1.b3fbbe0000000p-1f, 0x1.b52d240000000p-1f, 0x1.b65e8a0000000p-1f, 0x1.b78fee0000000p-1f,
    0x1.b8beb60000000p-1f, 0x1.b9eecc0000000p-1f, 0x1.bb1c440000000p-1f, 0x1.bc49ba0000000p-1f,
    0x1.bd75e20000000p-1f, 0x1.bea20a0000000p-1f, 0x1.bfcce20000000p-1f, 0x1.c0f66a0000000p-1f,
    0x1.c21ff20000000p-1f, 0x1.c3497c0000000p-1f, 0x1.c470640000000p-1f, 0x1.c5974e0000000p-1f,
    0x1.c6be380000000p-1f, 0x1.c7e3d20000000p-1f, 0x1.c9081c0000000p-1f, 0x1.ca2c660000000p-1f,
    0x1.cb50b00000000p-1f, 0x1.cc725c0000000p-1f, 0x1.cd95580000000p-1f, 0x1.ceb5b20000000p-1f,
    0x1.cfd60e0000000p-1f, 0x1.d0f66a0000000p-1f, 0x1.d215760000000p-1f, 0x1.d334820000000p-1f,
    0x1.d452400000000p-1f, 0x1.d56eac0000000p-1f, 0x1.d68b1a0000000p-1f, 0x1.d7a7860000000p-1f,
    0x1.d8c2a40000000p-1f, 0x1.d9dc720000000p-1f, 0x1.daf6400000000p-1f, 0x1.dc100e0000000p-1f,
    0x1.dd288c0000000p-1f, 0x1.de3fbc0000000p-1f, 0x1.df56ea0000000p-1f, 0x1.e06e1a0000000p-1f,
    0x1.e183fa0000000p-1f, 0x1.e298880000000p-1f, 0x1.e3ae680000000p-1f, 0x1.e4c1a80000000p-1f,
    0x1.e5d4e80000000p-1f, 0x1.e6e82a0000000p-1f, 0x1.e7fa1a0000000p-1f, 0x1.e90c0a0000000p-1f,
    0x1.ea1cac0000000p-1f, 0x1.eb2d4e0000000p-1f, 0x1.ec3dee0000000p-1f, 0x1.ed4d400000000p-1f,
    0x1.ee5b420000000p-1f, 0x1.ef69440000000p-1f, 0x1.f077460000000p-1f, 0x1.f183fa0000000p-1f,
    0x1.f290ac0000000p-1f, 0x1.f39c0e0000000p-1f, 0x1.f4a7720000000p-1f, 0x1.f5b2d40000000p-1f,
    0x1.f6bce80000000p-1f, 0x1.f7c5ac0000000p-1f, 0x1.f8cfc00000000p-1f, 0x1.f9d8840000000p-1f,
    0x1.fadff80000000p-1f, 0x1.fbe76c0000000p-1f, 0x1.fceee00000000p-1f, 0x1.fdf5060000000p-1f,
    0x1.fefb2a0000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
};
static const float knob_scale[] = {
    0x1.0101020000000p-8f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x45f50: push.w {r4, r5, r6, r7, r8, lr} */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x45f54: ldr r5, [pc, #0x240] */
    r6 = (uintptr_t)tap;
    r1 = (uintptr_t)((const uint8_t *)knob_scale + 0); /* 0x45f58: ldr r1, [pc, #0x238] */
    s1 = 1.000000e+00f; /* 0x45f5a: vmov.f32 s1, #1.000000e+00 */
    ; /* 0x45f5e: vpush {d8} */
    r2 = *(uint16_t *)(r0 + (0)); /* 0x45f62: ldrh r2, [r0] */
    s3 = 0x1.cccccc0000000p-2f; /* 0x45f64: vldr s3, [pc, #564] */
    s0 = 5.000000e-01f; /* 0x45f68: vmov.f32 s0, #5.000000e-01 */
    s16 = 0x0.0p+0f; /* 0x45f6c: vldr s16, [pc, #560] */
    s2 = from_bits(r2); /* 0x45f70: vmov s2, r2 */
    s4 = *(float *)(r1 + (0)); /* 0x45f74: vldr s4, [r1] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x45f78: movs r4, #0x0 */
    s2 = (float)to_bits(s2); /* 0x45f7a: vcvt.f32.u32 s2, s2 */
    s2 = (s2 * s4); /* 0x45f7e: vmul.f32 s2, s2, s4 */
    *(float *)(r5 + (4)) = s2; /* 0x45f82: vstr s2, [r5, #4] */
    r2 = *(uint16_t *)(r0 + (0x2)); /* 0x45f86: ldrh r2, [r0, #0x2] */
    s2 = from_bits(r2); /* 0x45f88: vmov s2, r2 */
    s2 = (float)to_bits(s2); /* 0x45f8c: vcvt.f32.u32 s2, s2 */
    s2 = (s2 * s4); /* 0x45f90: vmul.f32 s2, s2, s4 */
    *(float *)(r5 + (12)) = s2; /* 0x45f94: vstr s2, [r5, #12] */
    r2 = *(uint16_t *)(r0 + (0x4)); /* 0x45f98: ldrh r2, [r0, #0x4] */
    s2 = from_bits(r2); /* 0x45f9a: vmov s2, r2 */
    s2 = (float)to_bits(s2); /* 0x45f9e: vcvt.f32.u32 s2, s2 */
    *(float *)(r5 + (20)) = s2; /* 0x45fa2: vstr s2, [r5, #20] */
    r2 = *(uint16_t *)(r0 + (0x6)); /* 0x45fa6: ldrh r2, [r0, #0x6] */
    s2 = from_bits(r2); /* 0x45fa8: vmov s2, r2 */
    s2 = (float)to_bits(s2); /* 0x45fac: vcvt.f32.u32 s2, s2 */
    s2 = (s2 * s4); /* 0x45fb0: vmul.f32 s2, s2, s4 */
    *(float *)(r5 + (28)) = s2; /* 0x45fb4: vstr s2, [r5, #28] */
    r2 = *(uint16_t *)(r0 + (0x8)); /* 0x45fb8: ldrh r2, [r0, #0x8] */
    s2 = from_bits(r2); /* 0x45fba: vmov s2, r2 */
    r2 = (uintptr_t)((const uint8_t *)decay_curve + 0); /* 0x45fbe: ldr r2, [pc, #0x1e4] */
    s2 = (float)to_bits(s2); /* 0x45fc0: vcvt.f32.u32 s2, s2 */
    s1 = s1 - (s2 * s4); /* 0x45fc4: vmls.f32 s1, s2, s4 */
    *(float *)(r5 + (44)) = s1; /* 0x45fc8: vstr s1, [r5, #44] */
    r1 = *(uint16_t *)(r0 + (0xa)); /* 0x45fcc: ldrh r1, [r0, #0xa] */
    r1 = r2 + (((uint32_t)r1 << 2)); /* 0x45fce: add.w r1, r2, r1, lsl #2 */
    s1 = *(float *)(r1 + (0)); /* 0x45fd2: vldr s1, [r1] */
    s0 = s0 + (s1 * s3); /* 0x45fd6: vmla.f32 s0, s1, s3 */
    *(float *)(r5 + (36)) = s0; /* 0x45fda: vstr s0, [r5, #36] */
    r1 = *(uint16_t *)(r0 + (0xc)); /* 0x45fde: ldrh r1, [r0, #0xc] */
    s0 = from_bits(r1); /* 0x45fe0: vmov s0, r1 */
    r1 = 0x00158880u; /* 0x45fe4: ldr r1, [pc, #0x1c0] */
    s0 = (float)to_bits(s0); /* 0x45fe6: vcvt.f32.u32 s0, s0 */
    *(float *)(r5 + (52)) = s0; /* 0x45fea: vstr s0, [r5, #52] */
    r0 = *(uint16_t *)(r0 + (0xe)); /* 0x45fee: ldrh r0, [r0, #0xe] */
    s0 = from_bits(r0); /* 0x45ff0: vmov s0, r0 */
    r0 = r5 + (0x54); /* 0x45ff4: add.w r0, r5, #0x54 */
    s0 = (float)to_bits(s0); /* 0x45ff8: vcvt.f32.u32 s0, s0 */
    *(float *)(r5 + (60)) = s0; /* 0x45ffc: vstr s0, [r5, #60] */
    *(float *)(r5 + (72)) = s16; /* 0x46000: vstr s16, [r5, #72] */
    *(AliasWord *)(r0 + (0)) = r4; /* 0x46004: str r4, [r0] */
    flags_add(r0, 0x4, &n, &z, &c, &v); r0 = r0 + (0x4); /* 0x46006: adds r0, r0, #0x4 */
    *(AliasWord *)(r0 + (0)) = r4; /* 0x46008: str r4, [r0] */
    flags_add(r0, 0x4, &n, &z, &c, &v); r0 = r0 + (0x4); /* 0x4600a: adds r0, r0, #0x4 */
    *(float *)(r0 + (0)) = s16; /* 0x4600c: vstr s16, [r0] */
    flags_add(r0, 0x4, &n, &z, &c, &v); r0 = r0 + (0x4); /* 0x46010: adds r0, r0, #0x4 */
    *(float *)(r0 + (0)) = s16; /* 0x46012: vstr s16, [r0] */
    flags_add(r0, 0x4, &n, &z, &c, &v); r0 = r0 + (0x4); /* 0x46016: adds r0, r0, #0x4 */
    *(float *)(r0 + (0)) = s16; /* 0x46018: vstr s16, [r0] */
    r0 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x4601c: ldr r0, [pc, #0x18c] */
    memset((void *)r0, 0, r1); /* 0x4601e: bl 0x454b2 */
    r7 = 0x1; z = (r7 == 0); n = ((int32_t)r7 < 0); /* 0x46022: movs r7, #0x1 */
    *(uint8_t *)(r5 + (0)) = r7; /* 0x46024: strb r7, [r5] */
    update_high_cut(); /* 0x46026: bl 0x46d30 */
    r0 = (uintptr_t)((uint8_t *)state + 112); /* 0x4602a: ldr r0, [pc, #0x184] */
    r2 = r0 + (0x10); /* 0x4602c: add.w r2, r0, #0x10 */
    r3 = r0 + (0x20); /* 0x46030: add.w r3, r0, #0x20 */
    *(AliasWord *)(r0 + (0)) = r4; /* 0x46034: str r4, [r0] */
    r1 = r0 + (0x30); /* 0x46036: add.w r1, r0, #0x30 */
    *(AliasWord *)(r2 + (0)) = r4; /* 0x4603a: str r4, [r2] */
    r12 = r0 + (0x40); /* 0x4603c: add.w r12, r0, #0x40 */
    *(float *)(r3 + (0)) = s16; /* 0x46040: vstr s16, [r3] */
    *(float *)(r1 + (0)) = s16; /* 0x46044: vstr s16, [r1] */
    *(float *)(r12 + (0)) = s16; /* 0x46048: vstr s16, [r12] */
    *(AliasWord *)(r0 + (0x4)) = r4; /* 0x4604c: str r4, [r0, #0x4] */
    *(AliasWord *)(r2 + (0x4)) = r4; /* 0x4604e: str r4, [r2, #0x4] */
    *(float *)(r3 + (4)) = s16; /* 0x46050: vstr s16, [r3, #4] */
    *(float *)(r1 + (4)) = s16; /* 0x46054: vstr s16, [r1, #4] */
    *(float *)(r12 + (4)) = s16; /* 0x46058: vstr s16, [r12, #4] */
    *(AliasWord *)(r0 + (0x8)) = r4; /* 0x4605c: str r4, [r0, #0x8] */
    *(AliasWord *)(r2 + (0x8)) = r4; /* 0x4605e: str r4, [r2, #0x8] */
    *(float *)(r3 + (8)) = s16; /* 0x46060: vstr s16, [r3, #8] */
    *(float *)(r1 + (8)) = s16; /* 0x46064: vstr s16, [r1, #8] */
    *(float *)(r12 + (8)) = s16; /* 0x46068: vstr s16, [r12, #8] */
    *(AliasWord *)(r0 + (0xc)) = r4; /* 0x4606c: str r4, [r0, #0xc] */
    *(AliasWord *)(r2 + (0xc)) = r4; /* 0x4606e: str r4, [r2, #0xc] */
    *(float *)(r3 + (12)) = s16; /* 0x46070: vstr s16, [r3, #12] */
    *(float *)(r1 + (12)) = s16; /* 0x46074: vstr s16, [r1, #12] */
    r0 = ((uintptr_t)AMPERO_SDRAM + 705600); /* 0x46078: ldr r0, [pc, #0x138] */
    r1 = 0xc800; /* 0x4607a: mov.w r1, #0xc800 */
    *(float *)(r12 + (12)) = s16; /* 0x4607e: vstr s16, [r12, #12] */
    memset((void *)r0, 0, r1); /* 0x46082: bl 0x454b2 */
    r0 = (uintptr_t)((uint8_t *)state + 256); /* 0x46086: ldr r0, [pc, #0x134] */
    s0 = 0x1.0000000000000p+11f; /* 0x46088: vldr s0, [pc, #300] */
    *(uint8_t *)(r5 + (0x1)) = r7; /* 0x4608c: strb r7, [r5, #0x1] */
    s1 = 0x1.1160000000000p+11f; /* 0x4608e: vldr s1, [pc, #304] */
    s2 = 0x1.2c20000000000p+11f; /* 0x46092: vldr s2, [pc, #304] */
    s3 = 0x1.86a0000000000p+11f; /* 0x46096: vldr s3, [pc, #304] */
    *(float *)(r0 + (0)) = s0; /* 0x4609a: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x4609e: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x460a2: vstr s2, [r0, #8] */
    *(float *)(r0 + (12)) = s3; /* 0x460a6: vstr s3, [r0, #12] */
    s5 = 0x1.6a09020000000p-1f; /* 0x460aa: vldr s5, [pc, #288] */
    s1 = *(float *)(r5 + (36)); /* 0x460ae: vldr s1, [r5, #36] */
    flags_sub(r0, 0x40, &n, &z, &c, &v); r0 = r0 - (0x40); /* 0x460b2: subs r0, #0x40 */
    s0 = (s1 * s5); /* 0x460b4: vmul.f32 s0, s1, s5 */
    *(float *)(r0 + (0)) = s16; /* 0x460b8: vstr s16, [r0] */
    s2 = -(s1 * s5); /* 0x460bc: vnmul.f32 s2, s1, s5 */
    *(float *)(r0 + (4)) = s0; /* 0x460c0: vstr s0, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x460c4: vstr s0, [r0, #8] */
    *(float *)(r0 + (12)) = s16; /* 0x460c8: vstr s16, [r0, #12] */
    s3 = -(s1 * s5); /* 0x460cc: vnmul.f32 s3, s1, s5 */
    *(float *)(r0 + (16)) = s2; /* 0x460d0: vstr s2, [r0, #16] */
    *(float *)(r0 + (20)) = s16; /* 0x460d4: vstr s16, [r0, #20] */
    *(float *)(r0 + (24)) = s16; /* 0x460d8: vstr s16, [r0, #24] */
    *(float *)(r0 + (28)) = s3; /* 0x460dc: vstr s3, [r0, #28] */
    s4 = -(s1 * s5); /* 0x460e0: vnmul.f32 s4, s1, s5 */
    *(float *)(r0 + (32)) = s0; /* 0x460e4: vstr s0, [r0, #32] */
    *(float *)(r0 + (36)) = s16; /* 0x460e8: vstr s16, [r0, #36] */
    *(float *)(r0 + (40)) = s16; /* 0x460ec: vstr s16, [r0, #40] */
    s1 = -(s1 * s5); /* 0x460f0: vnmul.f32 s1, s1, s5 */
    *(float *)(r0 + (44)) = s4; /* 0x460f4: vstr s4, [r0, #44] */
    *(float *)(r0 + (48)) = s16; /* 0x460f8: vstr s16, [r0, #48] */
    *(float *)(r0 + (52)) = s0; /* 0x460fc: vstr s0, [r0, #52] */
    *(float *)(r0 + (56)) = s1; /* 0x46100: vstr s1, [r0, #56] */
    *(float *)(r0 + (60)) = s16; /* 0x46104: vstr s16, [r0, #60] */
    s0 = *(float *)(r5 + (20)); /* 0x46108: vldr s0, [r5, #20] */
    r2 = *(uint16_t *)(r6 + (0)); /* 0x4610c: ldrh r2, [r6] */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x4610e: vcvt.s32.f32 s0, s0 */
    r1 = to_bits(s0); /* 0x46112: vmov r1, s0 */
    s0 = *(float *)(r5 + (52)); /* 0x46116: vldr s0, [r5, #52] */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x4611a: vcvt.s32.f32 s0, s0 */
    r0 = to_bits(s0); /* 0x4611e: vmov r0, s0 */
    s0 = stock_delay_frames(r1, r0 == 1, r2, 176400.0f); /* 0x46122: bl 0x46f1c */
    r0 = (uintptr_t)((uint8_t *)state + 112); /* 0x46126: ldr r0, [pc, #0x88] */
    *(float *)(r5 + (80)) = s0; /* 0x46128: vstr s0, [r5, #80] */
    *(AliasWord *)(r0 + (0xac)) = r4; /* 0x4612c: str.w r4, [r0, #0xac] */
    *(AliasWord *)(r0 + (0xb0)) = r4; /* 0x46130: str.w r4, [r0, #0xb0] */
    *(AliasWord *)(r0 + (0xb4)) = r4; /* 0x46134: str.w r4, [r0, #0xb4] */
    *(AliasWord *)(r0 + (0xb8)) = r4; /* 0x46138: str.w r4, [r0, #0xb8] */
    *(AliasWord *)(r0 + (0xbc)) = r4; /* 0x4613c: str.w r4, [r0, #0xbc] */
    *(AliasWord *)(r0 + (0xc0)) = r4; /* 0x46140: str.w r4, [r0, #0xc0] */
    *(AliasWord *)(r0 + (0xc4)) = r4; /* 0x46144: str.w r4, [r0, #0xc4] */
    *(AliasWord *)(r0 + (0xc8)) = r4; /* 0x46148: str.w r4, [r0, #0xc8] */
    *(AliasWord *)(r0 + (0xcc)) = r4; /* 0x4614c: str.w r4, [r0, #0xcc] */
    *(AliasWord *)(r0 + (0xd0)) = r4; /* 0x46150: str.w r4, [r0, #0xd0] */
    *(AliasWord *)(r0 + (0xd4)) = r4; /* 0x46154: str.w r4, [r0, #0xd4] */
    *(AliasWord *)(r0 + (0xd8)) = r4; /* 0x46158: str.w r4, [r0, #0xd8] */
    *(AliasWord *)(r0 + (0xdc)) = r4; /* 0x4615c: str.w r4, [r0, #0xdc] */
    *(AliasWord *)(r0 + (0xe0)) = r4; /* 0x46160: str.w r4, [r0, #0xe0] */
    *(AliasWord *)(r0 + (0xe4)) = r4; /* 0x46164: str.w r4, [r0, #0xe4] */
    *(AliasWord *)(r0 + (0xe8)) = r4; /* 0x46168: str.w r4, [r0, #0xe8] */
    *(AliasWord *)(r0 + (0xec)) = r4; /* 0x4616c: str.w r4, [r0, #0xec] */
    *(AliasWord *)(r0 + (0xf0)) = r4; /* 0x46170: str.w r4, [r0, #0xf0] */
    *(AliasWord *)(r0 + (0xf4)) = r4; /* 0x46174: str.w r4, [r0, #0xf4] */
    *(AliasWord *)(r0 + (0xf8)) = r4; /* 0x46178: str.w r4, [r0, #0xf8] */
    *(AliasWord *)(r0 + (0xfc)) = r4; /* 0x4617c: str.w r4, [r0, #0xfc] */
    *(AliasWord *)(r0 + (0x100)) = r4; /* 0x46180: str.w r4, [r0, #0x100] */
    *(AliasWord *)(r0 + (0x104)) = r4; /* 0x46184: str.w r4, [r0, #0x104] */
    *(AliasWord *)(r0 + (0x108)) = r4; /* 0x46188: str.w r4, [r0, #0x108] */
    ; /* 0x4618c: vpop {d8} */
    return; /* 0x46190: pop.w {r4, r5, r6, r7, r8, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x461d0: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r7 = r1; /* 0x461d4: mov r7, r1 */
    r8 = r0; /* 0x461d6: mov r8, r0 */
    ; /* 0x461d8: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r9 = (uintptr_t)on; r1 = (uintptr_t)tap;
    r3 = *(uint16_t *)(r2 + (0)); /* 0x461e0: ldrh r3, [r2] */
    r0 = (uintptr_t)((const uint8_t *)knob_scale + 0); /* 0x461e2: ldr r0, [pc, #0x3f8] */
    r6 = (uintptr_t)((uint8_t *)state + 0); /* 0x461e4: ldr r6, [pc, #0x3f8] */
    s18 = 1.000000e+00f; /* 0x461e6: vmov.f32 s18, #1.000000e+00 */
    s3 = 0x1.cccccc0000000p-2f; /* 0x461ea: vldr s3, [pc, #1016] */
    s0 = from_bits(r3); /* 0x461ee: vmov s0, r3 */
    s2 = *(float *)(r0 + (0)); /* 0x461f2: vldr s2, [r0] */
    r4 = r6; /* 0x461f6: mov r4, r6 */
    r0 = (uintptr_t)((const uint8_t *)decay_curve + 0); /* 0x461f8: ldr r0, [pc, #0x3ec] */
    s0 = (float)to_bits(s0); /* 0x461fa: vcvt.f32.u32 s0, s0 */
    s4 = s2; /* 0x461fe: vmov.f32 s4, s2 */
    s1 = 5.000000e-01f; /* 0x46202: vmov.f32 s1, #5.000000e-01 */
    s0 = (s0 * s2); /* 0x46206: vmul.f32 s0, s0, s2 */
    *(float *)(r6 + (8)) = s0; /* 0x4620a: vstr s0, [r6, #8] */
    r3 = *(uint16_t *)(r2 + (0x2)); /* 0x4620e: ldrh r3, [r2, #0x2] */
    s0 = from_bits(r3); /* 0x46210: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x46214: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s2); /* 0x46218: vmul.f32 s0, s0, s2 */
    *(float *)(r6 + (16)) = s0; /* 0x4621c: vstr s0, [r6, #16] */
    r3 = *(uint16_t *)(r2 + (0x4)); /* 0x46220: ldrh r3, [r2, #0x4] */
    s0 = from_bits(r3); /* 0x46222: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x46226: vcvt.f32.u32 s0, s0 */
    *(float *)(r6 + (24)) = s0; /* 0x4622a: vstr s0, [r6, #24] */
    r3 = *(uint16_t *)(r2 + (0x6)); /* 0x4622e: ldrh r3, [r2, #0x6] */
    s2 = from_bits(r3); /* 0x46230: vmov s2, r3 */
    s2 = (float)to_bits(s2); /* 0x46234: vcvt.f32.u32 s2, s2 */
    s2 = (s2 * s4); /* 0x46238: vmul.f32 s2, s2, s4 */
    *(float *)(r4 + (32)) = s2; /* 0x4623c: vstr s2, [r4, #32] */
    r3 = *(uint16_t *)(r2 + (0x8)); /* 0x46240: ldrh r3, [r2, #0x8] */
    s2 = from_bits(r3); /* 0x46242: vmov s2, r3 */
    s5 = (float)to_bits(s2); /* 0x46246: vcvt.f32.u32 s5, s2 */
    s2 = s18; /* 0x4624a: vmov.f32 s2, s18 */
    s2 = s2 - (s5 * s4); /* 0x4624e: vmls.f32 s2, s5, s4 */
    *(float *)(r4 + (48)) = s2; /* 0x46252: vstr s2, [r4, #48] */
    r3 = *(uint16_t *)(r2 + (0xa)); /* 0x46256: ldrh r3, [r2, #0xa] */
    r0 = r0 + (((uint32_t)r3 << 2)); /* 0x46258: add.w r0, r0, r3, lsl #2 */
    s2 = *(float *)(r0 + (0)); /* 0x4625c: vldr s2, [r0] */
    s1 = s1 + (s2 * s3); /* 0x46260: vmla.f32 s1, s2, s3 */
    *(float *)(r4 + (40)) = s1; /* 0x46264: vstr s1, [r4, #40] */
    r0 = *(uint16_t *)(r2 + (0xc)); /* 0x46268: ldrh r0, [r2, #0xc] */
    s1 = from_bits(r0); /* 0x4626a: vmov s1, r0 */
    s1 = (float)to_bits(s1); /* 0x4626e: vcvt.f32.u32 s1, s1 */
    *(float *)(r4 + (56)) = s1; /* 0x46272: vstr s1, [r4, #56] */
    r0 = *(uint16_t *)(r2 + (0xe)); /* 0x46276: ldrh r0, [r2, #0xe] */
    s2 = from_bits(r0); /* 0x46278: vmov s2, r0 */
    s2 = (float)to_bits(s2); /* 0x4627c: vcvt.f32.u32 s2, s2 */
    *(float *)(r4 + (64)) = s2; /* 0x46280: vstr s2, [r4, #64] */
    *(float *)(r4 + (68)) = s18; /* 0x46284: vstr s18, [r4, #68] */
    *(float *)(r4 + (20)) = s0; /* 0x46288: vstr s0, [r4, #20] */
    *(float *)(r4 + (52)) = s1; /* 0x4628c: vstr s1, [r4, #52] */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x46290: vcvt.s32.f32 s0, s0 */
    *(float *)(r4 + (60)) = s2; /* 0x46294: vstr s2, [r4, #60] */
    r2 = *(uint16_t *)(r1 + (0)); /* 0x46298: ldrh r2, [r1] */
    r1 = to_bits(s0); /* 0x4629a: vmov r1, s0 */
    s0 = from_bits((uint32_t)truncate_signed(s1)); /* 0x4629e: vcvt.s32.f32 s0, s1 */
    r0 = to_bits(s0); /* 0x462a2: vmov r0, s0 */
    s0 = stock_delay_frames(r1, r0 == 1, r2, 176400.0f); /* 0x462a6: bl 0x46f1c */
    *(float *)(r4 + (76)) = s0; /* 0x462aa: vstr s0, [r4, #76] */
    s1 = 0x1.db8cda0000000p-13f; /* 0x462ae: vldr s1, [pc, #828] */
    s7 = *(float *)(r4 + (80)); /* 0x462b2: vldr s7, [r4, #80] */
    s10 = *(float *)(r4 + (8)); /* 0x462b6: vldr s10, [r4, #8] */
    s12 = *(float *)(r4 + (4)); /* 0x462ba: vldr s12, [r4, #4] */
    s6 = *(float *)(r4 + (16)); /* 0x462be: vldr s6, [r4, #16] */
    s11 = *(float *)(r4 + (12)); /* 0x462c2: vldr s11, [r4, #12] */
    s3 = *(float *)(r4 + (32)); /* 0x462c6: vldr s3, [r4, #32] */
    s9 = *(float *)(r4 + (28)); /* 0x462ca: vldr s9, [r4, #28] */
    s2 = *(float *)(r4 + (48)); /* 0x462ce: vldr s2, [r4, #48] */
    s8 = *(float *)(r4 + (44)); /* 0x462d2: vldr s8, [r4, #44] */
    s4 = *(float *)(r4 + (40)); /* 0x462d6: vldr s4, [r4, #40] */
    s5 = *(float *)(r4 + (36)); /* 0x462da: vldr s5, [r4, #36] */
    s7 = (s0 - s7); /* 0x462de: vsub.f32 s7, s0, s7 */
    s10 = (s10 - s12); /* 0x462e2: vsub.f32 s10, s10, s12 */
    s6 = (s6 - s11); /* 0x462e6: vsub.f32 s6, s6, s11 */
    s3 = (s3 - s9); /* 0x462ea: vsub.f32 s3, s3, s9 */
    s2 = (s2 - s8); /* 0x462ee: vsub.f32 s2, s2, s8 */
    s0 = (s4 - s5); /* 0x462f2: vsub.f32 s0, s4, s5 */
    s25 = (s10 * s1); /* 0x462f6: vmul.f32 s25, s10, s1 */
    s24 = (s6 * s1); /* 0x462fa: vmul.f32 s24, s6, s1 */
    s28 = (s7 * s1); /* 0x462fe: vmul.f32 s28, s7, s1 */
    s23 = (s3 * s1); /* 0x46302: vmul.f32 s23, s3, s1 */
    s27 = (s2 * s1); /* 0x46306: vmul.f32 s27, s2, s1 */
    s26 = (s0 * s1); /* 0x4630a: vmul.f32 s26, s0, s1 */
    flags_sub(r7, 0x0, &n, &z, &c, &v); /* 0x4630e: cmp r7, #0x0 */
    r5 = 0x0; /* 0x46310: mov.w r5, #0x0 */
    ; /* 0x46314: itt le */
    ; /* 0x46316: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x4631a: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s30 = 0x1.921fb60000000p+1f; /* 0x4631e: vldr s30, [pc, #720] */
    s29 = 2.000000e+00f; /* 0x46322: vmov.f32 s29, #2.000000e+00 */
    s17 = 0x0.0p+0f; /* 0x46326: vldr s17, [pc, #716] */
    ; /* 0x4632a: nop  */
L4632c: s0 = *(float *)(r6 + (4)); /* 0x4632c: vldr s0, [r6, #4] */
    r4 = r8 + (((uint32_t)r5 << 2)); /* 0x46330: add.w r4, r8, r5, lsl #2 */
    s0 = (s0 + s25); /* 0x46334: vadd.f32 s0, s0, s25 */
    s16 = *(float *)(r4 + (0)); /* 0x46338: vldr s16, [r4] */
    s22 = *(float *)(r4 + (4)); /* 0x4633c: vldr s22, [r4, #4] */
    *(float *)(r6 + (4)) = s0; /* 0x46340: vstr s0, [r6, #4] */
    s0 = *(float *)(r6 + (12)); /* 0x46344: vldr s0, [r6, #12] */
    s0 = (s0 + s24); /* 0x46348: vadd.f32 s0, s0, s24 */
    *(float *)(r6 + (12)) = s0; /* 0x4634c: vstr s0, [r6, #12] */
    s0 = *(float *)(r6 + (28)); /* 0x46350: vldr s0, [r6, #28] */
    s0 = (s0 + s23); /* 0x46354: vadd.f32 s0, s0, s23 */
    *(float *)(r6 + (28)) = s0; /* 0x46358: vstr s0, [r6, #28] */
    r0 = *(AliasWord *)(r6 + (0x34)); /* 0x4635c: ldr r0, [r6, #0x34] */
    flags_sub(r0, 0x3f800000, &n, &z, &c, &v); /* 0x4635e: cmp.w r0, #0x3f800000 */
    ; /* 0x46362: itee eq */
    if (z) { s0 = *(float *)(r6 + (76)); } /* 0x46364: vldreq s0, [r6, #76] */
    if (!z) { s0 = *(float *)(r6 + (80)); } /* 0x46368: vldrne s0, [r6, #80] */
    if (!z) { s0 = (s0 + s28); } /* 0x4636c: vaddne.f32 s0, s0, s28 */
    *(float *)(r6 + (80)) = s0; /* 0x46370: vstr s0, [r6, #80] */
    s0 = *(float *)(r6 + (44)); /* 0x46374: vldr s0, [r6, #44] */
    s1 = *(float *)(r6 + (48)); /* 0x46378: vldr s1, [r6, #48] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x4637c: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x46380: vmrs APSR_nzcv, fpscr */
    if (z) { goto L4641e; } /* 0x46384: beq 0x4641e */
    s1 = (s0 + s27); /* 0x46386: vadd.f32 s1, s0, s27 */
    *(float *)(r6 + (44)) = s1; /* 0x4638a: vstr s1, [r6, #44] */
    update_high_cut(); goto L4641e;
L4641e: s0 = *(float *)(r6 + (36)); /* 0x4641e: vldr s0, [r6, #36] */
    s1 = *(float *)(r6 + (40)); /* 0x46422: vldr s1, [r6, #40] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x46426: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x4642a: vmrs APSR_nzcv, fpscr */
    if (z) { goto L46492; } /* 0x4642e: beq 0x46492 */
    s0 = (s0 + s26); /* 0x46430: vadd.f32 s0, s0, s26 */
    *(float *)(r6 + (36)) = s0; /* 0x46434: vstr s0, [r6, #36] */
    s2 = 0x1.6a09020000000p-1f; /* 0x46438: vldr s2, [pc, #472] */
    r0 = (uintptr_t)((uint8_t *)state + 192); /* 0x4643c: ldr r0, [pc, #0x1d8] */
    s1 = (s0 * s2); /* 0x4643e: vmul.f32 s1, s0, s2 */
    *(float *)(r0 + (0)) = s17; /* 0x46442: vstr s17, [r0] */
    s4 = -(s0 * s2); /* 0x46446: vnmul.f32 s4, s0, s2 */
    *(float *)(r0 + (4)) = s1; /* 0x4644a: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x4644e: vstr s1, [r0, #8] */
    *(float *)(r0 + (12)) = s17; /* 0x46452: vstr s17, [r0, #12] */
    s3 = -(s0 * s2); /* 0x46456: vnmul.f32 s3, s0, s2 */
    *(float *)(r0 + (16)) = s4; /* 0x4645a: vstr s4, [r0, #16] */
    *(float *)(r0 + (20)) = s17; /* 0x4645e: vstr s17, [r0, #20] */
    *(float *)(r0 + (24)) = s17; /* 0x46462: vstr s17, [r0, #24] */
    *(float *)(r0 + (28)) = s3; /* 0x46466: vstr s3, [r0, #28] */
    s5 = -(s0 * s2); /* 0x4646a: vnmul.f32 s5, s0, s2 */
    *(float *)(r0 + (32)) = s1; /* 0x4646e: vstr s1, [r0, #32] */
    *(float *)(r0 + (36)) = s17; /* 0x46472: vstr s17, [r0, #36] */
    *(float *)(r0 + (40)) = s17; /* 0x46476: vstr s17, [r0, #40] */
    s0 = -(s0 * s2); /* 0x4647a: vnmul.f32 s0, s0, s2 */
    *(float *)(r0 + (44)) = s5; /* 0x4647e: vstr s5, [r0, #44] */
    *(float *)(r0 + (48)) = s17; /* 0x46482: vstr s17, [r0, #48] */
    *(float *)(r0 + (52)) = s1; /* 0x46486: vstr s1, [r0, #52] */
    *(float *)(r0 + (56)) = s0; /* 0x4648a: vstr s0, [r0, #56] */
    *(float *)(r0 + (60)) = s17; /* 0x4648e: vstr s17, [r0, #60] */
L46492: r0 = *(uint8_t *)(r9 + (0)); /* 0x46492: ldrb.w r0, [r9] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x46496: cmp r0, #0x0 */
    if (z) { goto L4688c; } /* 0x46498: beq.w 0x4688c */
    r3 = (uintptr_t)((uint8_t *)state + 100); /* 0x4649c: ldr r3, [pc, #0x17c] */
    s2 = *(float *)(r6 + (12)); /* 0x4649e: vldr s2, [r6, #12] */
    s0 = s16; /* 0x464a2: vmov.f32 s0, s16 */
    s1 = *(float *)(r3 + (0)); /* 0x464a6: vldr s1, [r3] */
    s3 = *(float *)(r6 + (80)); /* 0x464aa: vldr s3, [r6, #80] */
    r2 = 0x3fd9999au; /* 0x464ae: ldr r2, [pc, #0x170] */
    s0 = s0 + (s1 * s2); /* 0x464b0: vmla.f32 s0, s1, s2 */
    s2 = from_bits((uint32_t)truncate_signed(s3)); /* 0x464b4: vcvt.s32.f32 s2, s3 */
    r0 = to_bits(s2); /* 0x464b8: vmov r0, s2 */
    r1 = to_bits(s0); /* 0x464bc: vmov r1, s0 */
    s1 = s0; /* 0x464c0: vmov.f32 s1, s0 */
    s2 = from_bits(r0); /* 0x464c4: vmov s2, r0 */
    flags_sub(r1, r2, &n, &z, &c, &v); /* 0x464c8: cmp r1, r2 */
    s2 = (float)(int32_t)to_bits(s2); /* 0x464ca: vcvt.f32.s32 s2, s2 */
    s2 = (s3 - s2); /* 0x464ce: vsub.f32 s2, s3, s2 */
    ; /* 0x464d2: it ge */
    if (n == v) { s1 = 0x1.b333340000000p+0f; } /* 0x464d4: vldrge s1, [pc, #332] */
    if (n == v) { goto L464e6; } /* 0x464d8: bge 0x464e6 */
    r1 = to_bits(s1); /* 0x464da: vmov r1, s1 */
    r2 = 0xbfd9999au; /* 0x464de: ldr r2, [pc, #0x148] */
    flags_sub(r1, r2, &n, &z, &c, &v); /* 0x464e0: cmp r1, r2 */
    if (c && !z) { goto L46d04; } /* 0x464e2: bhi.w 0x46d04 */
L464e6: r1 = (uintptr_t)((uint8_t *)state + 84); /* 0x464e6: ldr r1, [pc, #0x144] */
    s3 = *(float *)(r6 + (72)); /* 0x464e8: vldr s3, [r6, #72] */
    r2 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x464ec: ldr r2, [pc, #0x140] */
    r10 = 0x0002b10fu; /* 0x464ee: ldr.w r10, [pc, #0x144] */
    r12 = *(AliasWord *)(r1 + (0)); /* 0x464f2: ldr.w r12, [r1] */
    s1 = (s1 * s3); /* 0x464f6: vmul.f32 s1, s1, s3 */
    r11 = r2 + (((uint32_t)r12 << 2)); /* 0x464fa: add.w r11, r2, r12, lsl #2 */
    r12 = r12 + (0x1); /* 0x464fe: add.w r12, r12, #0x1 */
    *(float *)(r11 + (0)) = s1; /* 0x46502: vstr s1, [r11] */
    flags_sub(r12, r10, &n, &z, &c, &v); /* 0x46506: cmp r12, r10 */
    *(AliasWord *)(r1 + (0)) = r12; /* 0x46508: str.w r12, [r1] */
    ; /* 0x4650c: itt gt */
    if (!z && n == v) { r12 = 0x0; } /* 0x4650e: movgt.w r12, #0x0 */
    if (!z && n == v) { *(AliasWord *)(r1 + (0)) = r12; } /* 0x46512: strgt.w r12, [r1] */
    r1 = (uintptr_t)((uint8_t *)state + 88); /* 0x46516: ldr r1, [pc, #0x120] */
    flags_sub(r12, r0, &n, &z, &c, &v); r0 = r12 - (r0); /* 0x46518: subs.w r0, r12, r0 */
    *(AliasWord *)(r1 + (0)) = r0; /* 0x4651c: str r0, [r1] */
    if (!n) { goto L4652a; } /* 0x4651e: bpl 0x4652a */
    r0 = r0 + (0x2b000); /* 0x46520: add.w r0, r0, #0x2b000 */
    r0 = r0 + (0x110); /* 0x46524: add.w r0, r0, #0x110 */
    *(AliasWord *)(r1 + (0)) = r0; /* 0x46528: str r0, [r1] */
L4652a: r12 = (uintptr_t)((uint8_t *)state + 92); /* 0x4652a: ldr.w r12, [pc, #0x110] */
    r10 = r2 + (((uint32_t)r0 << 2)); /* 0x4652e: add.w r10, r2, r0, lsl #2 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); r0 = r0 - (0x1); /* 0x46532: subs r0, r0, #0x1 */
    s1 = *(float *)(r10 + (0)); /* 0x46534: vldr s1, [r10] */
    *(float *)(r12 + (0)) = s1; /* 0x46538: vstr s1, [r12] */
    *(AliasWord *)(r1 + (0)) = r0; /* 0x4653c: str r0, [r1] */
    if (!n) { goto L4654a; } /* 0x4653e: bpl 0x4654a */
    r0 = r0 + (0x2b000); /* 0x46540: add.w r0, r0, #0x2b000 */
    r0 = r0 + (0x110); /* 0x46544: add.w r0, r0, #0x110 */
    *(AliasWord *)(r1 + (0)) = r0; /* 0x46548: str r0, [r1] */
L4654a: s4 = (s18 - s2); /* 0x4654a: vsub.f32 s4, s18, s2 */
    r0 = r2 + (((uint32_t)r0 << 2)); /* 0x4654e: add.w r0, r2, r0, lsl #2 */
    r1 = (uintptr_t)((uint8_t *)state + 96); /* 0x46552: ldr r1, [pc, #0xec] */
    s4 = (s1 * s4); /* 0x46554: vmul.f32 s4, s1, s4 */
    s1 = *(float *)(r0 + (0)); /* 0x46558: vldr s1, [r0] */
    *(float *)(r1 + (0)) = s1; /* 0x4655c: vstr s1, [r1] */
    s4 = s4 + (s1 * s2); /* 0x46560: vmla.f32 s4, s1, s2 */
    *(float *)(r3 + (0)) = s4; /* 0x46564: vstr s4, [r3] */
    s2 = *(float *)(r6 + (68)); /* 0x46568: vldr s2, [r6, #68] */
    fn = (s3 < s2); fz = (s3 == s2); fv = (s3 != s3 || s2 != s2); fc = !fn; /* 0x4656c: vcmp.f32 s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x46570: vmrs APSR_nzcv, fpscr */
    if (z) { goto L465a2; } /* 0x46574: beq 0x465a2 */
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x46576: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x4657a: vmrs APSR_nzcv, fpscr */
    s1 = 0x1.0624de0000000p-11f; /* 0x4657e: vldr s1, [pc, #196] */
    if (z || n != v) { goto L46594; } /* 0x46582: ble 0x46594 */
    s1 = (s3 + s1); /* 0x46584: vadd.f32 s1, s3, s1 */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x46588: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x4658c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L465a6; } /* 0x46590: ble 0x465a6 */
    goto L465a2; /* 0x46592: b 0x465a2 */
L46594: s1 = (s3 - s1); /* 0x46594: vsub.f32 s1, s3, s1 */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x46598: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x4659c: vmrs APSR_nzcv, fpscr */
    if (c) { goto L465a6; } /* 0x465a0: bhs 0x465a6 */
L465a2: s1 = s2; /* 0x465a2: vmov.f32 s1, s2 */
L465a6: r0 = (uintptr_t)((uint8_t *)state + 192); /* 0x465a6: ldr r0, [pc, #0x70] */
    *(float *)(r6 + (72)) = s1; /* 0x465a8: vstr s1, [r6, #72] */
    r11 = r0 - (0x10); /* 0x465ac: sub.w r11, r0, #0x10 */
    s2 = *(float *)(r0 + (0)); /* 0x465b0: vldr s2, [r0] */
    s1 = *(float *)(r11 + (0)); /* 0x465b4: vldr s1, [r11] */
    s11 = *(float *)(r0 + (16)); /* 0x465b8: vldr s11, [r0, #16] */
    s10 = *(float *)(r0 + (32)); /* 0x465bc: vldr s10, [r0, #32] */
    s9 = *(float *)(r0 + (48)); /* 0x465c0: vldr s9, [r0, #48] */
    s2 = (s2 * s1); /* 0x465c4: vmul.f32 s2, s2, s1 */
    s6 = *(float *)(r0 + (4)); /* 0x465c8: vldr s6, [r0, #4] */
    s8 = *(float *)(r0 + (20)); /* 0x465cc: vldr s8, [r0, #20] */
    s7 = *(float *)(r0 + (36)); /* 0x465d0: vldr s7, [r0, #36] */
    s5 = *(float *)(r0 + (52)); /* 0x465d4: vldr s5, [r0, #52] */
    goto L46648; /* 0x465d8: b 0x46648 */
L46648: s3 = *(float *)(r11 + (4)); /* 0x46648: vldr s3, [r11, #4] */
    s21 = (s11 * s1); /* 0x4664c: vmul.f32 s21, s11, s1 */
    s20 = (s10 * s1); /* 0x46650: vmul.f32 s20, s10, s1 */
    s19 = (s9 * s1); /* 0x46654: vmul.f32 s19, s9, s1 */
    s2 = s2 + (s6 * s3); /* 0x46658: vmla.f32 s2, s6, s3 */
    s1 = *(float *)(r11 + (8)); /* 0x4665c: vldr s1, [r11, #8] */
    s21 = s21 + (s8 * s3); /* 0x46660: vmla.f32 s21, s8, s3 */
    s20 = s20 + (s7 * s3); /* 0x46664: vmla.f32 s20, s7, s3 */
    s19 = s19 + (s5 * s3); /* 0x46668: vmla.f32 s19, s5, s3 */
    s6 = *(float *)(r0 + (8)); /* 0x4666c: vldr s6, [r0, #8] */
    s11 = *(float *)(r0 + (24)); /* 0x46670: vldr s11, [r0, #24] */
    s10 = *(float *)(r0 + (40)); /* 0x46674: vldr s10, [r0, #40] */
    s9 = *(float *)(r0 + (56)); /* 0x46678: vldr s9, [r0, #56] */
    s2 = s2 + (s6 * s1); /* 0x4667c: vmla.f32 s2, s6, s1 */
    s21 = s21 + (s11 * s1); /* 0x46680: vmla.f32 s21, s11, s1 */
    s20 = s20 + (s10 * s1); /* 0x46684: vmla.f32 s20, s10, s1 */
    s19 = s19 + (s9 * s1); /* 0x46688: vmla.f32 s19, s9, s1 */
    s5 = *(float *)(r0 + (12)); /* 0x4668c: vldr s5, [r0, #12] */
    s8 = *(float *)(r0 + (28)); /* 0x46690: vldr s8, [r0, #28] */
    s7 = *(float *)(r0 + (44)); /* 0x46694: vldr s7, [r0, #44] */
    s6 = *(float *)(r0 + (60)); /* 0x46698: vldr s6, [r0, #60] */
    s3 = *(float *)(r11 + (12)); /* 0x4669c: vldr s3, [r11, #12] */
    s1 = 0x1.3333340000000p-2f; /* 0x466a0: vldr s1, [pc, #1016] */
    r10 = r0 + (0x40); /* 0x466a4: add.w r10, r0, #0x40 */
    s2 = s2 + (s5 * s3); /* 0x466a8: vmla.f32 s2, s5, s3 */
    s21 = s21 + (s8 * s3); /* 0x466ac: vmla.f32 s21, s8, s3 */
    s20 = s20 + (s7 * s3); /* 0x466b0: vmla.f32 s20, s7, s3 */
    s19 = s19 + (s6 * s3); /* 0x466b4: vmla.f32 s19, s6, s3 */
    s5 = *(float *)(r6 + (4)); /* 0x466b8: vldr s5, [r6, #4] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x466bc: movs r0, #0x0 */
    s2 = s2 + (s0 * s1); /* 0x466be: vmla.f32 s2, s0, s1 */
    s21 = s21 + (s0 * s1); /* 0x466c2: vmla.f32 s21, s0, s1 */
    s20 = s20 + (s0 * s1); /* 0x466c6: vmla.f32 s20, s0, s1 */
    s19 = s19 + (s0 * s1); /* 0x466ca: vmla.f32 s19, s0, s1 */
    s31 = (s4 * s5); /* 0x466ce: vmul.f32 s31, s4, s5 */
    s1 = *(float *)(r10 + (0)); /* 0x466d2: vldr s1, [r10] */
    s0 = s2; /* 0x466d6: vmov.f32 s0, s2 */
    s0 = reverb_line(r0, s0, s1); /* 0x466da: bl 0x46e1c */
    *(float *)(r11 + (0)) = s0; /* 0x466de: vstr s0, [r11] */
    r0 = 0x1; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x466e2: movs r0, #0x1 */
    s1 = *(float *)(r10 + (4)); /* 0x466e4: vldr s1, [r10, #4] */
    s0 = s21; /* 0x466e8: vmov.f32 s0, s21 */
    s0 = reverb_line(r0, s0, s1); /* 0x466ec: bl 0x46e1c */
    *(float *)(r11 + (4)) = s0; /* 0x466f0: vstr s0, [r11, #4] */
    r0 = 0x2; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x466f4: movs r0, #0x2 */
    s1 = *(float *)(r10 + (8)); /* 0x466f6: vldr s1, [r10, #8] */
    s0 = s20; /* 0x466fa: vmov.f32 s0, s20 */
    s0 = reverb_line(r0, s0, s1); /* 0x466fe: bl 0x46e1c */
    *(float *)(r11 + (8)) = s0; /* 0x46702: vstr s0, [r11, #8] */
    r0 = 0x3; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x46706: movs r0, #0x3 */
    s1 = *(float *)(r10 + (12)); /* 0x46708: vldr s1, [r10, #12] */
    s0 = s19; /* 0x4670c: vmov.f32 s0, s19 */
    s0 = reverb_line(r0, s0, s1); /* 0x46710: bl 0x46e1c */
    s2 = *(float *)(r11 + (0)); /* 0x46714: vldr s2, [r11] */
    r1 = r10 + (0x1c); /* 0x46718: add.w r1, r10, #0x1c */
    r3 = (uintptr_t)((uint8_t *)state + 104); /* 0x4671c: ldr r3, [pc, #0x380] */
    r2 = r1 - (0xc); /* 0x4671e: sub.w r2, r1, #0xc */
    *(float *)(r1 + (0)) = s2; /* 0x46722: vstr s2, [r1] */
    s4 = *(float *)(r2 + (0)); /* 0x46726: vldr s4, [r2] */
    s3 = *(float *)(r1 + (4)); /* 0x4672a: vldr s3, [r1, #4] */
    s5 = *(float *)(r2 + (4)); /* 0x4672e: vldr s5, [r2, #4] */
    s1 = (s2 * s4); /* 0x46732: vmul.f32 s1, s2, s4 */
    s8 = *(float *)(r1 + (8)); /* 0x46736: vldr s8, [r1, #8] */
    s6 = *(float *)(r2 + (8)); /* 0x4673a: vldr s6, [r2, #8] */
    r0 = r1 + (0xc); /* 0x4673e: add.w r0, r1, #0xc */
    s1 = s1 + (s3 * s5); /* 0x46742: vmla.f32 s1, s3, s5 */
    s9 = *(float *)(r0 + (4)); /* 0x46746: vldr s9, [r0, #4] */
    s7 = *(float *)(r3 + (0)); /* 0x4674a: vldr s7, [r3] */
    s10 = *(float *)(r0 + (8)); /* 0x4674e: vldr s10, [r0, #8] */
    s1 = s1 + (s8 * s6); /* 0x46752: vmla.f32 s1, s8, s6 */
    s8 = *(float *)(r3 + (4)); /* 0x46756: vldr s8, [r3, #4] */
    s1 = s1 - (s9 * s7); /* 0x4675a: vmls.f32 s1, s9, s7 */
    s1 = s1 - (s10 * s8); /* 0x4675e: vmls.f32 s1, s10, s8 */
    *(float *)(r0 + (0)) = s1; /* 0x46762: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x46766: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x4676a: vstr s2, [r1, #4] */
    *(float *)(r0 + (8)) = s9; /* 0x4676e: vstr s9, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x46772: vstr s1, [r0, #4] */
    *(float *)(r11 + (0)) = s1; /* 0x46776: vstr s1, [r11] */
    s9 = *(float *)(r11 + (4)); /* 0x4677a: vldr s9, [r11, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x4677e: adds r0, #0xc */
    r1 = r0 + (0xc); /* 0x46780: add.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s9; /* 0x46784: vstr s9, [r0] */
    s2 = (s9 * s4); /* 0x46788: vmul.f32 s2, s9, s4 */
    s3 = *(float *)(r0 + (4)); /* 0x4678c: vldr s3, [r0, #4] */
    s10 = *(float *)(r0 + (8)); /* 0x46790: vldr s10, [r0, #8] */
    s11 = *(float *)(r1 + (8)); /* 0x46794: vldr s11, [r1, #8] */
    s2 = s2 + (s3 * s5); /* 0x46798: vmla.f32 s2, s3, s5 */
    s2 = s2 + (s10 * s6); /* 0x4679c: vmla.f32 s2, s10, s6 */
    s10 = *(float *)(r1 + (4)); /* 0x467a0: vldr s10, [r1, #4] */
    s2 = s2 - (s10 * s7); /* 0x467a4: vmls.f32 s2, s10, s7 */
    s2 = s2 - (s11 * s8); /* 0x467a8: vmls.f32 s2, s11, s8 */
    *(float *)(r1 + (0)) = s2; /* 0x467ac: vstr s2, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x467b0: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s9; /* 0x467b4: vstr s9, [r0, #4] */
    *(float *)(r1 + (8)) = s10; /* 0x467b8: vstr s10, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x467bc: vstr s2, [r1, #4] */
    *(float *)(r11 + (4)) = s2; /* 0x467c0: vstr s2, [r11, #4] */
    s9 = *(float *)(r11 + (8)); /* 0x467c4: vldr s9, [r11, #8] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x467c8: adds r0, #0x18 */
    r1 = r0 + (0xc); /* 0x467ca: add.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s9; /* 0x467ce: vstr s9, [r0] */
    s3 = (s9 * s4); /* 0x467d2: vmul.f32 s3, s9, s4 */
    s10 = *(float *)(r0 + (4)); /* 0x467d6: vldr s10, [r0, #4] */
    s11 = *(float *)(r0 + (8)); /* 0x467da: vldr s11, [r0, #8] */
    s12 = *(float *)(r1 + (8)); /* 0x467de: vldr s12, [r1, #8] */
    s3 = s3 + (s10 * s5); /* 0x467e2: vmla.f32 s3, s10, s5 */
    s4 = (s0 * s4); /* 0x467e6: vmul.f32 s4, s0, s4 */
    s3 = s3 + (s11 * s6); /* 0x467ea: vmla.f32 s3, s11, s6 */
    s11 = *(float *)(r1 + (4)); /* 0x467ee: vldr s11, [r1, #4] */
    s3 = s3 - (s11 * s7); /* 0x467f2: vmls.f32 s3, s11, s7 */
    s3 = s3 - (s12 * s8); /* 0x467f6: vmls.f32 s3, s12, s8 */
    *(float *)(r1 + (0)) = s3; /* 0x467fa: vstr s3, [r1] */
    *(float *)(r0 + (8)) = s10; /* 0x467fe: vstr s10, [r0, #8] */
    *(float *)(r0 + (4)) = s9; /* 0x46802: vstr s9, [r0, #4] */
    *(float *)(r1 + (8)) = s11; /* 0x46806: vstr s11, [r1, #8] */
    *(float *)(r1 + (4)) = s3; /* 0x4680a: vstr s3, [r1, #4] */
    r1 = r0 + (0x18); /* 0x4680e: add.w r1, r0, #0x18 */
    *(float *)(r11 + (8)) = s3; /* 0x46812: vstr s3, [r11, #8] */
    *(float *)(r1 + (0)) = s0; /* 0x46816: vstr s0, [r1] */
    s9 = *(float *)(r1 + (4)); /* 0x4681a: vldr s9, [r1, #4] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x4681e: adds r0, #0x24 */
    s4 = s4 + (s9 * s5); /* 0x46820: vmla.f32 s4, s9, s5 */
    s5 = *(float *)(r1 + (8)); /* 0x46824: vldr s5, [r1, #8] */
    s4 = s4 + (s5 * s6); /* 0x46828: vmla.f32 s4, s5, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x4682c: vldr s5, [r0, #4] */
    s6 = *(float *)(r0 + (8)); /* 0x46830: vldr s6, [r0, #8] */
    s4 = s4 - (s5 * s7); /* 0x46834: vmls.f32 s4, s5, s7 */
    s1 = (s1 + s3); /* 0x46838: vadd.f32 s1, s1, s3 */
    s3 = (s16 + s31); /* 0x4683c: vadd.f32 s3, s16, s31 */
    s4 = s4 - (s6 * s8); /* 0x46840: vmls.f32 s4, s6, s8 */
    *(float *)(r0 + (0)) = s4; /* 0x46844: vstr s4, [r0] */
    *(float *)(r1 + (8)) = s9; /* 0x46848: vstr s9, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x4684c: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s5; /* 0x46850: vstr s5, [r0, #8] */
    *(float *)(r0 + (4)) = s4; /* 0x46854: vstr s4, [r0, #4] */
    *(float *)(r11 + (12)) = s4; /* 0x46858: vstr s4, [r11, #12] */
    s0 = *(float *)(r6 + (28)); /* 0x4685c: vldr s0, [r6, #28] */
    s2 = (s2 + s4); /* 0x46860: vadd.f32 s2, s2, s4 */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x46864: movs r0, #0x0 */
    *(uint8_t *)(r6 + (0)) = r0; /* 0x46866: strb r0, [r6] */
    s1 = (s1 * s0); /* 0x46868: vmul.f32 s1, s1, s0 */
    *(uint8_t *)(r6 + (0x1)) = r0; /* 0x4686c: strb r0, [r6, #0x1] */
    s0 = (s2 * s0); /* 0x4686e: vmul.f32 s0, s2, s0 */
    s2 = (s22 + s31); /* 0x46872: vadd.f32 s2, s22, s31 */
    s1 = (s3 + s1); /* 0x46876: vadd.f32 s1, s3, s1 */
    s0 = (s2 + s0); /* 0x4687a: vadd.f32 s0, s2, s0 */
    *(float *)(r4 + (0)) = s1; /* 0x4687e: vstr s1, [r4] */
    *(float *)(r4 + (4)) = s0; /* 0x46882: vstr s0, [r4, #4] */
    goto L46cf4; /* 0x46886: b.w 0x46cf4 */
L4688c: s0 = *(float *)(r6 + (60)); /* 0x4688c: vldr s0, [r6, #60] */
    r0 = to_bits(s0); /* 0x46890: vmov r0, s0 */
    flags_sub(r0, 0x3f800000, &n, &z, &c, &v); /* 0x46894: cmp.w r0, #0x3f800000 */
    if (z) { goto L468ba; } /* 0x46898: beq 0x468ba */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x4689a: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x4689e: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L46cf4; } /* 0x468a2: bne.w 0x46cf4 */
    *(float *)(r4 + (0)) = s16; /* 0x468a6: vstr s16, [r4] */
    *(float *)(r4 + (4)) = s22; /* 0x468aa: vstr s22, [r4, #4] */
    r0 = *(uint8_t *)(r6 + (0)); /* 0x468ae: ldrb r0, [r6] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x468b0: cmp r0, #0x0 */
    if (!z) { goto L46c8a; } /* 0x468b2: bne.w 0x46c8a */
    goto L46c5e; /* 0x468b6: b.w 0x46c5e */
L468ba: r2 = (uintptr_t)((uint8_t *)state + 100); /* 0x468ba: ldr r2, [pc, #0x1e8] */
    s1 = *(float *)(r6 + (12)); /* 0x468bc: vldr s1, [r6, #12] */
    s2 = *(float *)(r6 + (80)); /* 0x468c0: vldr s2, [r6, #80] */
    s0 = *(float *)(r2 + (0)); /* 0x468c4: vldr s0, [r2] */
    r1 = 0x3fd9999au; /* 0x468c8: ldr r1, [pc, #0x1dc] */
    s3 = from_bits((uint32_t)truncate_signed(s2)); /* 0x468ca: vcvt.s32.f32 s3, s2 */
    s1 = (s0 * s1); /* 0x468ce: vmul.f32 s1, s0, s1 */
    s0 = s1; /* 0x468d2: vmov.f32 s0, s1 */
    r0 = to_bits(s0); /* 0x468d6: vmov r0, s0 */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x468da: cmp r0, r1 */
    r0 = to_bits(s3); /* 0x468dc: vmov r0, s3 */
    s3 = from_bits(r0); /* 0x468e0: vmov s3, r0 */
    s3 = (float)(int32_t)to_bits(s3); /* 0x468e4: vcvt.f32.s32 s3, s3 */
    s2 = (s2 - s3); /* 0x468e8: vsub.f32 s2, s2, s3 */
    ; /* 0x468ec: it ge */
    if (n == v) { s0 = 0x1.b333340000000p+0f; } /* 0x468ee: vldrge s0, [pc, #-716] */
    if (n == v) { goto L46900; } /* 0x468f2: bge 0x46900 */
    r1 = to_bits(s0); /* 0x468f4: vmov r1, s0 */
    r3 = 0xbfd9999au; /* 0x468f8: ldr r3, [pc, #0x1b0] */
    flags_sub(r1, r3, &n, &z, &c, &v); /* 0x468fa: cmp r1, r3 */
    if (c && !z) { goto L46d0c; } /* 0x468fc: bhi.w 0x46d0c */
L46900: r3 = (uintptr_t)((uint8_t *)state + 84); /* 0x46900: ldr r3, [pc, #0x1ac] */
    s3 = *(float *)(r6 + (72)); /* 0x46902: vldr s3, [r6, #72] */
    r1 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x46906: ldr r1, [pc, #0x1ac] */
    r10 = 0x0002b10fu; /* 0x46908: ldr.w r10, [pc, #0x1ac] */
    r12 = *(AliasWord *)(r3 + (0)); /* 0x4690c: ldr.w r12, [r3] */
    s0 = (s0 * s3); /* 0x46910: vmul.f32 s0, s0, s3 */
    r11 = r1 + (((uint32_t)r12 << 2)); /* 0x46914: add.w r11, r1, r12, lsl #2 */
    r12 = r12 + (0x1); /* 0x46918: add.w r12, r12, #0x1 */
    *(float *)(r11 + (0)) = s0; /* 0x4691c: vstr s0, [r11] */
    flags_sub(r12, r10, &n, &z, &c, &v); /* 0x46920: cmp r12, r10 */
    *(AliasWord *)(r3 + (0)) = r12; /* 0x46922: str.w r12, [r3] */
    ; /* 0x46926: itt gt */
    if (!z && n == v) { r12 = 0x0; } /* 0x46928: movgt.w r12, #0x0 */
    if (!z && n == v) { *(AliasWord *)(r3 + (0)) = r12; } /* 0x4692c: strgt.w r12, [r3] */
    r3 = (uintptr_t)((uint8_t *)state + 88); /* 0x46930: ldr r3, [pc, #0x188] */
    flags_sub(r12, r0, &n, &z, &c, &v); r0 = r12 - (r0); /* 0x46932: subs.w r0, r12, r0 */
    *(AliasWord *)(r3 + (0)) = r0; /* 0x46936: str r0, [r3] */
    if (!n) { goto L46944; } /* 0x46938: bpl 0x46944 */
    r0 = r0 + (0x2b000); /* 0x4693a: add.w r0, r0, #0x2b000 */
    r0 = r0 + (0x110); /* 0x4693e: add.w r0, r0, #0x110 */
    *(AliasWord *)(r3 + (0)) = r0; /* 0x46942: str r0, [r3] */
L46944: r12 = (uintptr_t)((uint8_t *)state + 92); /* 0x46944: ldr.w r12, [pc, #0x178] */
    r10 = r1 + (((uint32_t)r0 << 2)); /* 0x46948: add.w r10, r1, r0, lsl #2 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); r0 = r0 - (0x1); /* 0x4694c: subs r0, r0, #0x1 */
    s0 = *(float *)(r10 + (0)); /* 0x4694e: vldr s0, [r10] */
    *(float *)(r12 + (0)) = s0; /* 0x46952: vstr s0, [r12] */
    *(AliasWord *)(r3 + (0)) = r0; /* 0x46956: str r0, [r3] */
    if (!n) { goto L46964; } /* 0x46958: bpl 0x46964 */
    r0 = r0 + (0x2b000); /* 0x4695a: add.w r0, r0, #0x2b000 */
    r0 = r0 + (0x110); /* 0x4695e: add.w r0, r0, #0x110 */
    *(AliasWord *)(r3 + (0)) = r0; /* 0x46962: str r0, [r3] */
L46964: s4 = (s18 - s2); /* 0x46964: vsub.f32 s4, s18, s2 */
    r3 = r0; /* 0x46968: mov r3, r0 */
    r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x4696a: ldr r0, [pc, #0x158] */
    r1 = r1 + (((uint32_t)r3 << 2)); /* 0x4696c: add.w r1, r1, r3, lsl #2 */
    s4 = (s0 * s4); /* 0x46970: vmul.f32 s4, s0, s4 */
    s0 = *(float *)(r1 + (0)); /* 0x46974: vldr s0, [r1] */
    *(float *)(r0 + (0)) = s0; /* 0x46978: vstr s0, [r0] */
    s4 = s4 + (s0 * s2); /* 0x4697c: vmla.f32 s4, s0, s2 */
    *(float *)(r2 + (0)) = s4; /* 0x46980: vstr s4, [r2] */
    s2 = *(float *)(r6 + (68)); /* 0x46984: vldr s2, [r6, #68] */
    fn = (s3 < s2); fz = (s3 == s2); fv = (s3 != s3 || s2 != s2); fc = !fn; /* 0x46988: vcmp.f32 s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x4698c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L469be; } /* 0x46990: beq 0x469be */
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x46992: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x46996: vmrs APSR_nzcv, fpscr */
    s0 = 0x1.0624de0000000p-11f; /* 0x4699a: vldr s0, [pc, #-856] */
    if (z || n != v) { goto L469b0; } /* 0x4699e: ble 0x469b0 */
    s0 = (s3 + s0); /* 0x469a0: vadd.f32 s0, s3, s0 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x469a4: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x469a8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L469c2; } /* 0x469ac: ble 0x469c2 */
    goto L469be; /* 0x469ae: b 0x469be */
L469b0: s0 = (s3 - s0); /* 0x469b0: vsub.f32 s0, s3, s0 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x469b4: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x469b8: vmrs APSR_nzcv, fpscr */
    if (c) { goto L469c2; } /* 0x469bc: bhs 0x469c2 */
L469be: s0 = s2; /* 0x469be: vmov.f32 s0, s2 */
L469c2: r0 = (uintptr_t)((uint8_t *)state + 192); /* 0x469c2: ldr r0, [pc, #0x104] */
    *(float *)(r6 + (72)) = s0; /* 0x469c4: vstr s0, [r6, #72] */
    r11 = r0 - (0x10); /* 0x469c8: sub.w r11, r0, #0x10 */
    s0 = *(float *)(r0 + (0)); /* 0x469cc: vldr s0, [r0] */
    s2 = *(float *)(r11 + (0)); /* 0x469d0: vldr s2, [r11] */
    s3 = *(float *)(r11 + (4)); /* 0x469d4: vldr s3, [r11, #4] */
    s11 = *(float *)(r0 + (16)); /* 0x469d8: vldr s11, [r0, #16] */
    s10 = *(float *)(r0 + (32)); /* 0x469dc: vldr s10, [r0, #32] */
    s8 = *(float *)(r0 + (48)); /* 0x469e0: vldr s8, [r0, #48] */
    s0 = (s0 * s2); /* 0x469e4: vmul.f32 s0, s0, s2 */
    s21 = (s11 * s2); /* 0x469e8: vmul.f32 s21, s11, s2 */
    s20 = (s10 * s2); /* 0x469ec: vmul.f32 s20, s10, s2 */
    s19 = (s8 * s2); /* 0x469f0: vmul.f32 s19, s8, s2 */
    s5 = *(float *)(r0 + (4)); /* 0x469f4: vldr s5, [r0, #4] */
    s9 = *(float *)(r0 + (20)); /* 0x469f8: vldr s9, [r0, #20] */
    s7 = *(float *)(r0 + (36)); /* 0x469fc: vldr s7, [r0, #36] */
    s6 = *(float *)(r0 + (52)); /* 0x46a00: vldr s6, [r0, #52] */
    s2 = *(float *)(r11 + (8)); /* 0x46a04: vldr s2, [r11, #8] */
    s0 = s0 + (s5 * s3); /* 0x46a08: vmla.f32 s0, s5, s3 */
    s21 = s21 + (s9 * s3); /* 0x46a0c: vmla.f32 s21, s9, s3 */
    s20 = s20 + (s7 * s3); /* 0x46a10: vmla.f32 s20, s7, s3 */
    s19 = s19 + (s6 * s3); /* 0x46a14: vmla.f32 s19, s6, s3 */
    s8 = *(float *)(r0 + (8)); /* 0x46a18: vldr s8, [r0, #8] */
    s11 = *(float *)(r0 + (24)); /* 0x46a1c: vldr s11, [r0, #24] */
    s10 = *(float *)(r0 + (40)); /* 0x46a20: vldr s10, [r0, #40] */
    s5 = *(float *)(r0 + (56)); /* 0x46a24: vldr s5, [r0, #56] */
    s0 = s0 + (s8 * s2); /* 0x46a28: vmla.f32 s0, s8, s2 */
    s3 = *(float *)(r11 + (12)); /* 0x46a2c: vldr s3, [r11, #12] */
    s21 = s21 + (s11 * s2); /* 0x46a30: vmla.f32 s21, s11, s2 */
    s20 = s20 + (s10 * s2); /* 0x46a34: vmla.f32 s20, s10, s2 */
    s19 = s19 + (s5 * s2); /* 0x46a38: vmla.f32 s19, s5, s2 */
    s9 = *(float *)(r0 + (12)); /* 0x46a3c: vldr s9, [r0, #12] */
    s8 = *(float *)(r0 + (28)); /* 0x46a40: vldr s8, [r0, #28] */
    s7 = *(float *)(r0 + (44)); /* 0x46a44: vldr s7, [r0, #44] */
    s6 = *(float *)(r0 + (60)); /* 0x46a48: vldr s6, [r0, #60] */
    s2 = 0x1.3333340000000p-2f; /* 0x46a4c: vldr s2, [pc, #76] */
    s0 = s0 + (s9 * s3); /* 0x46a50: vmla.f32 s0, s9, s3 */
    s21 = s21 + (s8 * s3); /* 0x46a54: vmla.f32 s21, s8, s3 */
    s20 = s20 + (s7 * s3); /* 0x46a58: vmla.f32 s20, s7, s3 */
    s19 = s19 + (s6 * s3); /* 0x46a5c: vmla.f32 s19, s6, s3 */
    s5 = *(float *)(r6 + (4)); /* 0x46a60: vldr s5, [r6, #4] */
    r10 = r0 + (0x40); /* 0x46a64: add.w r10, r0, #0x40 */
    s0 = s0 + (s1 * s2); /* 0x46a68: vmla.f32 s0, s1, s2 */
    s21 = s21 + (s1 * s2); /* 0x46a6c: vmla.f32 s21, s1, s2 */
    s20 = s20 + (s1 * s2); /* 0x46a70: vmla.f32 s20, s1, s2 */
    s19 = s19 + (s1 * s2); /* 0x46a74: vmla.f32 s19, s1, s2 */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x46a78: movs r0, #0x0 */
    s31 = (s4 * s5); /* 0x46a7a: vmul.f32 s31, s4, s5 */
    s1 = *(float *)(r10 + (0)); /* 0x46a7e: vldr s1, [r10] */
    s0 = reverb_line(r0, s0, s1); /* 0x46a82: bl 0x46e1c */
    *(float *)(r11 + (0)) = s0; /* 0x46a86: vstr s0, [r11] */
    r0 = 0x1; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x46a8a: movs r0, #0x1 */
    s1 = *(float *)(r10 + (4)); /* 0x46a8c: vldr s1, [r10, #4] */
    s0 = s21; /* 0x46a90: vmov.f32 s0, s21 */
    s0 = reverb_line(r0, s0, s1); /* 0x46a94: bl 0x46e1c */
    goto L46acc; /* 0x46a98: b 0x46acc */
L46acc: *(float *)(r11 + (4)) = s0; /* 0x46acc: vstr s0, [r11, #4] */
    r0 = 0x2; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x46ad0: movs r0, #0x2 */
    s1 = *(float *)(r10 + (8)); /* 0x46ad2: vldr s1, [r10, #8] */
    s0 = s20; /* 0x46ad6: vmov.f32 s0, s20 */
    s0 = reverb_line(r0, s0, s1); /* 0x46ada: bl 0x46e1c */
    *(float *)(r11 + (8)) = s0; /* 0x46ade: vstr s0, [r11, #8] */
    r0 = 0x3; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x46ae2: movs r0, #0x3 */
    s1 = *(float *)(r10 + (12)); /* 0x46ae4: vldr s1, [r10, #12] */
    s0 = s19; /* 0x46ae8: vmov.f32 s0, s19 */
    s0 = reverb_line(r0, s0, s1); /* 0x46aec: bl 0x46e1c */
    s2 = *(float *)(r11 + (0)); /* 0x46af0: vldr s2, [r11] */
    r0 = r10 + (0x1c); /* 0x46af4: add.w r0, r10, #0x1c */
    r3 = (uintptr_t)((uint8_t *)state + 104); /* 0x46af8: ldr r3, [pc, #0x218] */
    r2 = r0 - (0xc); /* 0x46afa: sub.w r2, r0, #0xc */
    *(float *)(r0 + (0)) = s2; /* 0x46afe: vstr s2, [r0] */
    s3 = *(float *)(r2 + (0)); /* 0x46b02: vldr s3, [r2] */
    s9 = *(float *)(r0 + (4)); /* 0x46b06: vldr s9, [r0, #4] */
    s8 = *(float *)(r2 + (4)); /* 0x46b0a: vldr s8, [r2, #4] */
    s1 = (s2 * s3); /* 0x46b0e: vmul.f32 s1, s2, s3 */
    s6 = *(float *)(r0 + (8)); /* 0x46b12: vldr s6, [r0, #8] */
    s7 = *(float *)(r2 + (8)); /* 0x46b16: vldr s7, [r2, #8] */
    r1 = r0 + (0xc); /* 0x46b1a: add.w r1, r0, #0xc */
    s1 = s1 + (s9 * s8); /* 0x46b1e: vmla.f32 s1, s9, s8 */
    s4 = *(float *)(r1 + (4)); /* 0x46b22: vldr s4, [r1, #4] */
    s5 = *(float *)(r3 + (0)); /* 0x46b26: vldr s5, [r3] */
    s10 = *(float *)(r1 + (8)); /* 0x46b2a: vldr s10, [r1, #8] */
    s1 = s1 + (s6 * s7); /* 0x46b2e: vmla.f32 s1, s6, s7 */
    s6 = *(float *)(r3 + (4)); /* 0x46b32: vldr s6, [r3, #4] */
    s1 = s1 - (s4 * s5); /* 0x46b36: vmls.f32 s1, s4, s5 */
    s1 = s1 - (s10 * s6); /* 0x46b3a: vmls.f32 s1, s10, s6 */
    *(float *)(r1 + (0)) = s1; /* 0x46b3e: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s9; /* 0x46b42: vstr s9, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x46b46: vstr s2, [r0, #4] */
    *(float *)(r1 + (8)) = s4; /* 0x46b4a: vstr s4, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x46b4e: vstr s1, [r1, #4] */
    *(float *)(r11 + (0)) = s1; /* 0x46b52: vstr s1, [r11] */
    s9 = *(float *)(r11 + (4)); /* 0x46b56: vldr s9, [r11, #4] */
    r1 = r0 + (0x18); /* 0x46b5a: add.w r1, r0, #0x18 */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x46b5e: adds r0, #0x24 */
    *(float *)(r1 + (0)) = s9; /* 0x46b60: vstr s9, [r1] */
    s2 = (s9 * s3); /* 0x46b64: vmul.f32 s2, s9, s3 */
    s10 = *(float *)(r1 + (4)); /* 0x46b68: vldr s10, [r1, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x46b6c: vldr s4, [r1, #8] */
    s11 = *(float *)(r0 + (8)); /* 0x46b70: vldr s11, [r0, #8] */
    s2 = s2 + (s10 * s8); /* 0x46b74: vmla.f32 s2, s10, s8 */
    s2 = s2 + (s4 * s7); /* 0x46b78: vmla.f32 s2, s4, s7 */
    s4 = *(float *)(r0 + (4)); /* 0x46b7c: vldr s4, [r0, #4] */
    s2 = s2 - (s4 * s5); /* 0x46b80: vmls.f32 s2, s4, s5 */
    s2 = s2 - (s11 * s6); /* 0x46b84: vmls.f32 s2, s11, s6 */
    *(float *)(r0 + (0)) = s2; /* 0x46b88: vstr s2, [r0] */
    *(float *)(r1 + (8)) = s10; /* 0x46b8c: vstr s10, [r1, #8] */
    *(float *)(r1 + (4)) = s9; /* 0x46b90: vstr s9, [r1, #4] */
    *(float *)(r0 + (8)) = s4; /* 0x46b94: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x46b98: vstr s2, [r0, #4] */
    *(float *)(r11 + (4)) = s2; /* 0x46b9c: vstr s2, [r11, #4] */
    s9 = *(float *)(r11 + (8)); /* 0x46ba0: vldr s9, [r11, #8] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x46ba4: adds r0, #0xc */
    r1 = r0 + (0xc); /* 0x46ba6: add.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s9; /* 0x46baa: vstr s9, [r0] */
    s4 = (s9 * s3); /* 0x46bae: vmul.f32 s4, s9, s3 */
    s10 = *(float *)(r0 + (4)); /* 0x46bb2: vldr s10, [r0, #4] */
    s11 = *(float *)(r0 + (8)); /* 0x46bb6: vldr s11, [r0, #8] */
    s12 = *(float *)(r1 + (8)); /* 0x46bba: vldr s12, [r1, #8] */
    s4 = s4 + (s10 * s8); /* 0x46bbe: vmla.f32 s4, s10, s8 */
    s3 = (s0 * s3); /* 0x46bc2: vmul.f32 s3, s0, s3 */
    s4 = s4 + (s11 * s7); /* 0x46bc6: vmla.f32 s4, s11, s7 */
    s11 = *(float *)(r1 + (4)); /* 0x46bca: vldr s11, [r1, #4] */
    s4 = s4 - (s11 * s5); /* 0x46bce: vmls.f32 s4, s11, s5 */
    s4 = s4 - (s12 * s6); /* 0x46bd2: vmls.f32 s4, s12, s6 */
    *(float *)(r1 + (0)) = s4; /* 0x46bd6: vstr s4, [r1] */
    *(float *)(r0 + (8)) = s10; /* 0x46bda: vstr s10, [r0, #8] */
    *(float *)(r0 + (4)) = s9; /* 0x46bde: vstr s9, [r0, #4] */
    *(float *)(r1 + (8)) = s11; /* 0x46be2: vstr s11, [r1, #8] */
    *(float *)(r1 + (4)) = s4; /* 0x46be6: vstr s4, [r1, #4] */
    r1 = r0 + (0x18); /* 0x46bea: add.w r1, r0, #0x18 */
    *(float *)(r11 + (8)) = s4; /* 0x46bee: vstr s4, [r11, #8] */
    *(float *)(r1 + (0)) = s0; /* 0x46bf2: vstr s0, [r1] */
    s9 = *(float *)(r1 + (4)); /* 0x46bf6: vldr s9, [r1, #4] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x46bfa: adds r0, #0x24 */
    s3 = s3 + (s9 * s8); /* 0x46bfc: vmla.f32 s3, s9, s8 */
    s8 = *(float *)(r1 + (8)); /* 0x46c00: vldr s8, [r1, #8] */
    s3 = s3 + (s8 * s7); /* 0x46c04: vmla.f32 s3, s8, s7 */
    s7 = *(float *)(r0 + (4)); /* 0x46c08: vldr s7, [r0, #4] */
    s3 = s3 - (s7 * s5); /* 0x46c0c: vmls.f32 s3, s7, s5 */
    s5 = *(float *)(r0 + (8)); /* 0x46c10: vldr s5, [r0, #8] */
    s1 = (s1 + s4); /* 0x46c14: vadd.f32 s1, s1, s4 */
    s4 = (s16 + s31); /* 0x46c18: vadd.f32 s4, s16, s31 */
    s3 = s3 - (s5 * s6); /* 0x46c1c: vmls.f32 s3, s5, s6 */
    *(float *)(r0 + (0)) = s3; /* 0x46c20: vstr s3, [r0] */
    *(float *)(r1 + (8)) = s9; /* 0x46c24: vstr s9, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x46c28: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x46c2c: vstr s7, [r0, #8] */
    *(float *)(r0 + (4)) = s3; /* 0x46c30: vstr s3, [r0, #4] */
    *(float *)(r11 + (12)) = s3; /* 0x46c34: vstr s3, [r11, #12] */
    s0 = *(float *)(r6 + (28)); /* 0x46c38: vldr s0, [r6, #28] */
    s2 = (s2 + s3); /* 0x46c3c: vadd.f32 s2, s2, s3 */
    s1 = (s1 * s0); /* 0x46c40: vmul.f32 s1, s1, s0 */
    s0 = (s2 * s0); /* 0x46c44: vmul.f32 s0, s2, s0 */
    s2 = (s22 + s31); /* 0x46c48: vadd.f32 s2, s22, s31 */
    s1 = (s4 + s1); /* 0x46c4c: vadd.f32 s1, s4, s1 */
    s0 = (s2 + s0); /* 0x46c50: vadd.f32 s0, s2, s0 */
    *(float *)(r4 + (0)) = s1; /* 0x46c54: vstr s1, [r4] */
    *(float *)(r4 + (4)) = s0; /* 0x46c58: vstr s0, [r4, #4] */
    goto L46cf4; /* 0x46c5c: b 0x46cf4 */
L46c5e: r1 = (uintptr_t)((uint8_t *)state + 84); /* 0x46c5e: ldr r1, [pc, #0xb8] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x46c60: movs r0, #0x0 */
    *(AliasWord *)(r1 + (0)) = r0; /* 0x46c62: str r0, [r1] */
    flags_add(r1, 0x4, &n, &z, &c, &v); r1 = r1 + (0x4); /* 0x46c64: adds r1, r1, #0x4 */
    *(AliasWord *)(r1 + (0)) = r0; /* 0x46c66: str r0, [r1] */
    flags_add(r1, 0x4, &n, &z, &c, &v); r0 = r1 + (0x4); /* 0x46c68: adds r0, r1, #0x4 */
    r1 = 0x00158880u; /* 0x46c6a: ldr r1, [pc, #0xb0] */
    *(float *)(r0 + (0)) = s17; /* 0x46c6c: vstr s17, [r0] */
    flags_add(r0, 0x4, &n, &z, &c, &v); r0 = r0 + (0x4); /* 0x46c70: adds r0, r0, #0x4 */
    *(float *)(r0 + (0)) = s17; /* 0x46c72: vstr s17, [r0] */
    flags_add(r0, 0x4, &n, &z, &c, &v); r0 = r0 + (0x4); /* 0x46c76: adds r0, r0, #0x4 */
    *(float *)(r0 + (0)) = s17; /* 0x46c78: vstr s17, [r0] */
    r0 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x46c7c: ldr r0, [pc, #0xa0] */
    memset((void *)r0, 0, r1); /* 0x46c7e: bl 0x454b2 */
    r0 = 0x1; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x46c82: movs r0, #0x1 */
    *(uint8_t *)(r6 + (0)) = r0; /* 0x46c84: strb r0, [r6] */
    *(float *)(r6 + (72)) = s17; /* 0x46c86: vstr s17, [r6, #72] */
L46c8a: r0 = *(uint8_t *)(r6 + (0x1)); /* 0x46c8a: ldrb r0, [r6, #0x1] */
    if (r0 != 0) goto L46cf4; /* 0x46c8c: cbnz r0, 0x46cf4 */
    r2 = (uintptr_t)((uint8_t *)state + 112); /* 0x46c8e: ldr r2, [pc, #0x94] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x46c90: movs r0, #0x0 */
    r3 = r2 + (0x10); /* 0x46c92: add.w r3, r2, #0x10 */
    r12 = r2 + (0x20); /* 0x46c96: add.w r12, r2, #0x20 */
    *(AliasWord *)(r2 + (0)) = r0; /* 0x46c9a: str r0, [r2] */
    r4 = r2 + (0x30); /* 0x46c9c: add.w r4, r2, #0x30 */
    *(AliasWord *)(r3 + (0)) = r0; /* 0x46ca0: str r0, [r3] */
    r1 = r2 + (0x40); /* 0x46ca2: add.w r1, r2, #0x40 */
    *(float *)(r12 + (0)) = s17; /* 0x46ca6: vstr s17, [r12] */
    *(float *)(r4 + (0)) = s17; /* 0x46caa: vstr s17, [r4] */
    *(float *)(r1 + (0)) = s17; /* 0x46cae: vstr s17, [r1] */
    *(AliasWord *)(r2 + (0x4)) = r0; /* 0x46cb2: str r0, [r2, #0x4] */
    *(AliasWord *)(r3 + (0x4)) = r0; /* 0x46cb4: str r0, [r3, #0x4] */
    *(float *)(r12 + (4)) = s17; /* 0x46cb6: vstr s17, [r12, #4] */
    *(float *)(r4 + (4)) = s17; /* 0x46cba: vstr s17, [r4, #4] */
    *(float *)(r1 + (4)) = s17; /* 0x46cbe: vstr s17, [r1, #4] */
    *(AliasWord *)(r2 + (0x8)) = r0; /* 0x46cc2: str r0, [r2, #0x8] */
    *(AliasWord *)(r3 + (0x8)) = r0; /* 0x46cc4: str r0, [r3, #0x8] */
    *(float *)(r12 + (8)) = s17; /* 0x46cc6: vstr s17, [r12, #8] */
    *(float *)(r4 + (8)) = s17; /* 0x46cca: vstr s17, [r4, #8] */
    *(float *)(r1 + (8)) = s17; /* 0x46cce: vstr s17, [r1, #8] */
    *(AliasWord *)(r2 + (0xc)) = r0; /* 0x46cd2: str r0, [r2, #0xc] */
    *(AliasWord *)(r3 + (0xc)) = r0; /* 0x46cd4: str r0, [r3, #0xc] */
    *(float *)(r12 + (12)) = s17; /* 0x46cd6: vstr s17, [r12, #12] */
    *(float *)(r4 + (12)) = s17; /* 0x46cda: vstr s17, [r4, #12] */
    *(float *)(r1 + (12)) = s17; /* 0x46cde: vstr s17, [r1, #12] */
    r0 = ((uintptr_t)AMPERO_SDRAM + 705600); /* 0x46ce2: ldr r0, [pc, #0x44] */
    r1 = 0xc800; /* 0x46ce4: mov.w r1, #0xc800 */
    memset((void *)r0, 0, r1); /* 0x46ce8: bl 0x454b2 */
    r0 = 0x1; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x46cec: movs r0, #0x1 */
    *(uint8_t *)(r6 + (0x1)) = r0; /* 0x46cee: strb r0, [r6, #0x1] */
    *(float *)(r6 + (72)) = s17; /* 0x46cf0: vstr s17, [r6, #72] */
L46cf4: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x46cf4: adds r5, r5, #0x2 */
    flags_sub(r5, r7, &n, &z, &c, &v); /* 0x46cf6: cmp r5, r7 */
    if (n != v) { goto L4632c; } /* 0x46cf8: blt.w 0x4632c */
    ; /* 0x46cfc: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x46d00: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
L46d04: s1 = -0x1.b333340000000p+0f; /* 0x46d04: vldr s1, [pc, #36] */
    goto L464e6; /* 0x46d08: b.w 0x464e6 */
L46d0c: s0 = -0x1.b333340000000p+0f; /* 0x46d0c: vldr s0, [pc, #28] */
    goto L46900; /* 0x46d10: b 0x46900 */
}

AMPERO_EFFECT(init, process);
