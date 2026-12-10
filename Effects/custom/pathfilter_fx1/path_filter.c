/* C transcription of PathFilter. Stock FX1 SHA-256: d7542321bfccad2e3c3106b32e6f506b829162045f3375df9b3fa4efc738a54c */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[64];

#include "../stock_lfo.h"
static const float knob_curve[] = {
    0x1.0101020000000p-8f,
};
static const float rate_curve[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.4f8b580000000p-17f,
    0x1.4f8b580000000p-17f, 0x1.4f8b580000000p-16f, 0x1.f751040000000p-16f, 0x1.a36e2e0000000p-15f,
    0x1.f751040000000p-15f, 0x1.4f8b580000000p-14f, 0x1.cd5f9a0000000p-14f, 0x1.2599ee0000000p-13f,
    0x1.64840e0000000p-13f, 0x1.b866e40000000p-13f, 0x1.10a1380000000p-12f, 0x1.450efe0000000p-12f,
    0x1.83f91e0000000p-12f, 0x1.c2e33e0000000p-12f, 0x1.0b630a0000000p-11f, 0x1.3554760000000p-11f,
    0x1.5f45e00000000p-11f, 0x1.93b3a60000000p-11f, 0x1.c8216c0000000p-11f, 0x1.0385c60000000p-10f,
    0x1.22fad60000000p-10f, 0x1.450efe0000000p-10f, 0x1.6c61520000000p-10f, 0x1.93b3a60000000p-10f,
    0x1.c044280000000p-10f, 0x1.ecd4aa0000000p-10f, 0x1.0f51ac0000000p-9f, 0x1.2988900000000p-9f,
    0x1.465e8a0000000p-9f, 0x1.6334820000000p-9f, 0x1.82a9940000000p-9f, 0x1.a36e2e0000000p-9f,
    0x1.c6d1e20000000p-9f, 0x1.eb851e0000000p-9f, 0x1.096bba0000000p-8f, 0x1.1dbcaa0000000p-8f,
    0x1.335d240000000p-8f, 0x1.49a5660000000p-8f, 0x1.613d320000000p-8f, 0x1.797cc40000000p-8f,
    0x1.93b3a60000000p-8f, 0x1.ae92500000000p-8f, 0x1.ca18be0000000p-8f, 0x1.e7967c0000000p-8f,
    0x1.02de000000000p-7f, 0x1.12ec6c0000000p-7f, 0x1.234eba0000000p-7f, 0x1.3458ce0000000p-7f,
    0x1.465e8a0000000p-7f, 0x1.58b8280000000p-7f, 0x1.6c0d700000000p-7f, 0x1.7fb69a0000000p-7f,
    0x1.945b6c0000000p-7f, 0x1.a9a8040000000p-7f, 0x1.bf9c620000000p-7f, 0x1.d638860000000p-7f,
    0x1.edd0520000000p-7f, 0x1.0307f20000000p-6f, 0x1.0fa5900000000p-6f, 0x1.1c97100000000p-6f,
    0x1.29dc720000000p-6f, 0x1.379faa0000000p-6f, 0x1.45b6c40000000p-6f, 0x1.544bb20000000p-6f,
    0x1.635e740000000p-6f, 0x1.72c51a0000000p-6f, 0x1.82a9940000000p-6f, 0x1.930be00000000p-6f,
    0x1.a3ec020000000p-6f, 0x1.b520080000000p-6f, 0x1.c6d1e20000000p-6f, 0x1.d9018e0000000p-6f,
    0x1.ebaf100000000p-6f, 0x1.feda660000000p-6f, 0x1.0941c80000000p-5f, 0x1.1355480000000p-5f,
    0x1.1da7b00000000p-5f, 0x1.2839040000000p-5f, 0x1.3309420000000p-5f, 0x1.3e2d620000000p-5f,
    0x1.497b740000000p-5f, 0x1.551d680000000p-5f, 0x1.60fe480000000p-5f, 0x1.6d330a0000000p-5f,
    0x1.79a6b60000000p-5f, 0x1.86594a0000000p-5f, 0x1.935fc40000000p-5f, 0x1.a0ba200000000p-5f,
    0x1.ae3e6c0000000p-5f, 0x1.bc2b940000000p-5f, 0x1.ca57a80000000p-5f, 0x1.d8d79e0000000p-5f,
    0x1.e7967c0000000p-5f, 0x1.f6a9400000000p-5f, 0x1.0307f20000000p-4f, 0x1.0adaba0000000p-4f,
    0x1.12e1f00000000p-4f, 0x1.1b089a0000000p-4f, 0x1.2359360000000p-4f, 0x1.2bde400000000p-4f,
    0x1.3482be0000000p-4f, 0x1.3d512e0000000p-4f, 0x1.4649900000000p-4f, 0x1.4f76600000000p-4f,
    0x1.58c2a40000000p-4f, 0x1.6243560000000p-4f, 0x1.6be37e0000000p-4f, 0x1.75c2900000000p-4f,
    0x1.7fc1160000000p-4f, 0x1.89f40a0000000p-4f, 0x1.9450f00000000p-4f, 0x1.9ed7c60000000p-4f,
    0x1.a9930c0000000p-4f, 0x1.b482be0000000p-4f, 0x1.bf9c620000000p-4f, 0x1.cadff80000000p-4f,
    0x1.d657fc0000000p-4f, 0x1.e2046c0000000p-4f, 0x1.eddace0000000p-4f, 0x1.f9e5a00000000p-4f,
    0x1.03126e0000000p-3f, 0x1.094c440000000p-3f, 0x1.0f9b140000000p-3f, 0x1.1604180000000p-3f,
    0x1.1c87540000000p-3f, 0x1.232a060000000p-3f, 0x1.29e1b00000000p-3f, 0x1.30b3920000000p-3f,
    0x1.379faa0000000p-3f, 0x1.3ea5f80000000p-3f, 0x1.45c67e0000000p-3f, 0x1.4d06780000000p-3f,
    0x1.545b6c0000000p-3f, 0x1.5bcfd40000000p-3f, 0x1.6363b20000000p-3f, 0x1.6b0c880000000p-3f,
    0x1.72d4d40000000p-3f, 0x1.7ab7560000000p-3f, 0x1.82b94e0000000p-3f, 0x1.8ad57c0000000p-3f,
    0x1.9311200000000p-3f, 0x1.9b66fa0000000p-3f, 0x1.a3d70a0000000p-3f, 0x1.ac6bce0000000p-3f,
    0x1.b51aca0000000p-3f, 0x1.bde93a0000000p-3f, 0x1.c6d1e20000000p-3f, 0x1.cfd9fe0000000p-3f,
    0x1.d9018e0000000p-3f, 0x1.e248940000000p-3f, 0x1.ebaf100000000p-3f, 0x1.f52fc20000000p-3f,
    0x1.fed5280000000p-3f, 0x1.044d020000000p-2f, 0x1.093c8a0000000p-2f, 0x1.0e3e6c0000000p-2f,
    0x1.13500a0000000p-2f, 0x1.1871600000000p-2f, 0x1.1da2720000000p-2f, 0x1.22e33e0000000p-2f,
    0x1.2836660000000p-2f, 0x1.2d99460000000p-2f, 0x1.330be00000000p-2f, 0x1.3890d60000000p-2f,
    0x1.3e25840000000p-2f, 0x1.43c9ee0000000p-2f, 0x1.4980b20000000p-2f, 0x1.4f49d00000000p-2f,
    0x1.5522a60000000p-2f, 0x1.5b0dd80000000p-2f, 0x1.6108c40000000p-2f, 0x1.67160a0000000p-2f,
    0x1.6d35a80000000p-2f, 0x1.7365020000000p-2f, 0x1.79a6b60000000p-2f, 0x1.7ffd600000000p-2f,
    0x1.8663c80000000p-2f, 0x1.8cd9e80000000p-2f, 0x1.9365020000000p-2f, 0x1.9a02760000000p-2f,
    0x1.a0b2420000000p-2f, 0x1.a774680000000p-2f, 0x1.ae48e80000000p-2f, 0x1.b52fc20000000p-2f,
    0x1.bc28f60000000p-2f, 0x1.c334820000000p-2f, 0x1.ca55080000000p-2f, 0x1.d187e80000000p-2f,
    0x1.d8cfc00000000p-2f, 0x1.e027520000000p-2f, 0x1.e793de0000000p-2f, 0x1.ef15620000000p-2f,
    0x1.f6a9400000000p-2f, 0x1.fe4f760000000p-2f, 0x1.0305540000000p-1f, 0x1.06ed680000000p-1f,
    0x1.0adea80000000p-1f, 0x1.0eda660000000p-1f, 0x1.12e0a00000000p-1f, 0x1.16f0060000000p-1f,
    0x1.1b0b3a0000000p-1f, 0x1.1f2f980000000p-1f, 0x1.235d240000000p-1f, 0x1.27967c0000000p-1f,
    0x1.2bda520000000p-1f, 0x1.3027520000000p-1f, 0x1.3480200000000p-1f, 0x1.38e3680000000p-1f,
    0x1.3d512e0000000p-1f, 0x1.41c8220000000p-1f, 0x1.464ae00000000p-1f, 0x1.4ad96a0000000p-1f,
    0x1.4f71220000000p-1f, 0x1.5414a40000000p-1f, 0x1.58c2a40000000p-1f, 0x1.5d7b200000000p-1f,
    0x1.623f680000000p-1f, 0x1.670e2c0000000p-1f, 0x1.6be8bc0000000p-1f, 0x1.70cdc80000000p-1f,
    0x1.75bea00000000p-1f, 0x1.7ab9f60000000p-1f, 0x1.7fc1160000000p-1f, 0x1.84d4020000000p-1f,
    0x1.89f16c0000000p-1f, 0x1.8f1aa00000000p-1f, 0x1.944e500000000p-1f, 0x1.998f1e0000000p-1f,
    0x1.9eda660000000p-1f, 0x1.a432ca0000000p-1f, 0x1.a995aa0000000p-1f, 0x1.af04580000000p-1f,
    0x1.b47ed00000000p-1f, 0x1.ba05140000000p-1f, 0x1.bf97240000000p-1f, 0x1.c536500000000p-1f,
    0x1.cadff80000000p-1f, 0x1.d096bc0000000p-1f, 0x1.d6594a0000000p-1f, 0x1.dc27a60000000p-1f,
    0x1.e201ce0000000p-1f, 0x1.e7e9100000000p-1f, 0x1.eddc1e0000000p-1f, 0x1.f3dc480000000p-1f,
    0x1.f9e83e0000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s2 = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23df8: push {r4, r5, r6, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23dfa: ldr r2, [pc, #0x12c] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23dfc: ldr r1, [pc, #0x12c] */
    ; /* 0x23dfe: vpush {d8, d9} */
    r4 = *(uint16_t *)(r0 + (0)); /* 0x23e02: ldrh r4, [r0] */
    s0 = 0x0.0p+0f; /* 0x23e04: vldr s0, [pc, #296] */
    s1 = from_bits(r4); /* 0x23e08: vmov s1, r4 */
    s2 = *(float *)(r2 + (0)); /* 0x23e0c: vldr s2, [r2] */
    r3 = (uintptr_t)((uint8_t *)state + 44); /* 0x23e10: ldr r3, [pc, #0x120] */
    r12 = 0x0; /* 0x23e12: mov.w r12, #0x0 */
    s1 = (float)to_bits(s1); /* 0x23e16: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s2); /* 0x23e1a: vmul.f32 s1, s1, s2 */
    *(float *)(r1 + (12)) = s1; /* 0x23e1e: vstr s1, [r1, #12] */
    r4 = *(uint16_t *)(r0 + (0x2)); /* 0x23e22: ldrh r4, [r0, #0x2] */
    s1 = from_bits(r4); /* 0x23e24: vmov s1, r4 */
    s1 = (float)to_bits(s1); /* 0x23e28: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s2); /* 0x23e2c: vmul.f32 s1, s1, s2 */
    *(float *)(r1 + (16)) = s1; /* 0x23e30: vstr s1, [r1, #16] */
    r4 = *(uint16_t *)(r0 + (0x4)); /* 0x23e34: ldrh r4, [r0, #0x4] */
    s1 = from_bits(r4); /* 0x23e36: vmov s1, r4 */
    s1 = (float)to_bits(s1); /* 0x23e3a: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s2); /* 0x23e3e: vmul.f32 s1, s1, s2 */
    *(float *)(r1 + (20)) = s1; /* 0x23e42: vstr s1, [r1, #20] */
    r4 = *(uint16_t *)(r0 + (0x6)); /* 0x23e46: ldrh r4, [r0, #0x6] */
    s1 = from_bits(r4); /* 0x23e48: vmov s1, r4 */
    s1 = (float)to_bits(s1); /* 0x23e4c: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s2); /* 0x23e50: vmul.f32 s1, s1, s2 */
    *(float *)(r1 + (24)) = s1; /* 0x23e54: vstr s1, [r1, #24] */
    r2 = *(uint16_t *)(r0 + (0x8)); /* 0x23e58: ldrh r2, [r0, #0x8] */
    s1 = from_bits(r2); /* 0x23e5a: vmov s1, r2 */
    s1 = (float)to_bits(s1); /* 0x23e5e: vcvt.f32.u32 s1, s1 */
    *(float *)(r1 + (32)) = s1; /* 0x23e62: vstr s1, [r1, #32] */
    r0 = *(uint16_t *)(r0 + (0xa)); /* 0x23e66: ldrh r0, [r0, #0xa] */
    s1 = from_bits(r0); /* 0x23e68: vmov s1, r0 */
    s1 = (float)to_bits(s1); /* 0x23e6c: vcvt.f32.u32 s1, s1 */
    *(float *)(r1 + (40)) = s1; /* 0x23e70: vstr s1, [r1, #40] */
    *(float *)(r1 + (0)) = s0; /* 0x23e74: vstr s0, [r1] */
    *(float *)(r1 + (8)) = s0; /* 0x23e78: vstr s0, [r1, #8] */
    *(AliasWord *)(r3 + (0x48)) = r12; /* 0x23e7c: str.w r12, [r3, #0x48] */
    *(AliasWord *)(r3 + (0x4c)) = r12; /* 0x23e80: str.w r12, [r3, #0x4c] */
    *(AliasWord *)(r3 + (0x50)) = r12; /* 0x23e84: str.w r12, [r3, #0x50] */
    *(AliasWord *)(r3 + (0x54)) = r12; /* 0x23e88: str.w r12, [r3, #0x54] */
    *(AliasWord *)(r3 + (0x58)) = r12; /* 0x23e8c: str.w r12, [r3, #0x58] */
    *(AliasWord *)(r3 + (0x5c)) = r12; /* 0x23e90: str.w r12, [r3, #0x5c] */
    *(AliasWord *)(r3 + (0x18)) = r12; /* 0x23e94: str.w r12, [r3, #0x18] */
    *(AliasWord *)(r3 + (0x1c)) = r12; /* 0x23e98: str.w r12, [r3, #0x1c] */
    *(AliasWord *)(r3 + (0x20)) = r12; /* 0x23e9c: str.w r12, [r3, #0x20] */
    *(AliasWord *)(r3 + (0x24)) = r12; /* 0x23ea0: str.w r12, [r3, #0x24] */
    *(AliasWord *)(r3 + (0x28)) = r12; /* 0x23ea4: str.w r12, [r3, #0x28] */
    s18 = 0x1.d2dd6a0000000p-7f; /* 0x23ea8: vldr s18, [pc, #140] */
    *(AliasWord *)(r3 + (0x2c)) = r12; /* 0x23eac: str.w r12, [r3, #0x2c] */
    s0 = s18; /* 0x23eb0: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, false); /* 0x23eb4: bl 0x23aec */
    s1 = 0x1.69fbe80000000p+0f; /* 0x23eb8: vldr s1, [pc, #128] */
    s17 = (s0 / s1); /* 0x23ebc: vdiv.f32 s17, s0, s1 */
    s0 = s18; /* 0x23ec0: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x23ec4: bl 0x2399c */
    s16 = 1.000000e+00f; /* 0x23ec8: vmov.f32 s16, #1.000000e+00 */
    s1 = 5.000000e-01f; /* 0x23ecc: vmov.f32 s1, #5.000000e-01 */
    s0 = (s0 + s16); /* 0x23ed0: vadd.f32 s0, s0, s16 */
    r4 = (uintptr_t)((uint8_t *)state + 44); /* 0x23ed4: ldr r4, [pc, #0x5c] */
    s0 = (s0 * s1); /* 0x23ed6: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (0)) = s0; /* 0x23eda: vstr s0, [r4] */
    s0 = s18; /* 0x23ede: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x23ee2: bl 0x2399c */
    s1 = -1.000000e+00f; /* 0x23ee6: vmov.f32 s1, #-1.000000e+00 */
    r5 = r4 + (0xc); /* 0x23eea: add.w r5, r4, #0xc */
    s0 = (s1 - s0); /* 0x23eee: vsub.f32 s0, s1, s0 */
    s1 = (s17 + s16); /* 0x23ef2: vadd.f32 s1, s17, s16 */
    *(float *)(r4 + (4)) = s0; /* 0x23ef6: vstr s0, [r4, #4] */
    s0 = *(float *)(r4 + (0)); /* 0x23efa: vldr s0, [r4] */
    *(float *)(r4 + (8)) = s0; /* 0x23efe: vstr s0, [r4, #8] */
    *(float *)(r5 + (0)) = s1; /* 0x23f02: vstr s1, [r5] */
    s0 = s18; /* 0x23f06: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x23f0a: bl 0x2399c */
    s1 = -2.000000e+00f; /* 0x23f0e: vmov.f32 s1, #-2.000000e+00 */
    s0 = (s0 * s1); /* 0x23f12: vmul.f32 s0, s0, s1 */
    s1 = (s16 - s17); /* 0x23f16: vsub.f32 s1, s16, s17 */
    *(float *)(r5 + (4)) = s0; /* 0x23f1a: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x23f1e: vstr s1, [r5, #8] */
    ; /* 0x23f22: vpop {d8, d9} */
    return; /* 0x23f26: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23f40: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r9 = r1; /* 0x23f44: mov r9, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23f46: ldr r1, [pc, #0x388] */
    r10 = r0; /* 0x23f48: mov r10, r0 */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23f4a: ldr r0, [pc, #0x380] */
    ; /* 0x23f4c: vpush {d8, d9, d10, d11, d12, d13, d14} */
    r11 = (uintptr_t)on; r3 = (uintptr_t)tap;
    r12 = *(uint16_t *)(r2 + (0)); /* 0x23f54: ldrh.w r12, [r2] */
    s24 = 0x0.0p+0f; /* 0x23f58: vldr s24, [pc, #888] */
    s0 = from_bits(r12); /* 0x23f5c: vmov s0, r12 */
    s1 = *(float *)(r0 + (0)); /* 0x23f60: vldr s1, [r0] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23f64: movs r4, #0x0 */
    s0 = (float)to_bits(s0); /* 0x23f66: vcvt.f32.u32 s0, s0 */
    s22 = 2.500000e-01f; /* 0x23f6a: vmov.f32 s22, #2.500000e-01 */
    s21 = 3.000000e+00f; /* 0x23f6e: vmov.f32 s21, #3.000000e+00 */
    s20 = 4.000000e+00f; /* 0x23f72: vmov.f32 s20, #4.000000e+00 */
    s0 = (s0 * s1); /* 0x23f76: vmul.f32 s0, s0, s1 */
    s17 = 2.000000e+00f; /* 0x23f7a: vmov.f32 s17, #2.000000e+00 */
    s19 = 1.000000e+00f; /* 0x23f7e: vmov.f32 s19, #1.000000e+00 */
    *(float *)(r1 + (12)) = s0; /* 0x23f82: vstr s0, [r1, #12] */
    r12 = *(uint16_t *)(r2 + (0x2)); /* 0x23f86: ldrh.w r12, [r2, #0x2] */
    s0 = from_bits(r12); /* 0x23f8a: vmov s0, r12 */
    s0 = (float)to_bits(s0); /* 0x23f8e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23f92: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (16)) = s0; /* 0x23f96: vstr s0, [r1, #16] */
    r12 = *(uint16_t *)(r2 + (0x4)); /* 0x23f9a: ldrh.w r12, [r2, #0x4] */
    s0 = from_bits(r12); /* 0x23f9e: vmov s0, r12 */
    s0 = (float)to_bits(s0); /* 0x23fa2: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23fa6: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (20)) = s0; /* 0x23faa: vstr s0, [r1, #20] */
    r12 = *(uint16_t *)(r2 + (0x6)); /* 0x23fae: ldrh.w r12, [r2, #0x6] */
    s0 = from_bits(r12); /* 0x23fb2: vmov s0, r12 */
    s0 = (float)to_bits(s0); /* 0x23fb6: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23fba: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (24)) = s0; /* 0x23fbe: vstr s0, [r1, #24] */
    r0 = *(uint16_t *)(r2 + (0x8)); /* 0x23fc2: ldrh r0, [r2, #0x8] */
    s0 = from_bits(r0); /* 0x23fc4: vmov s0, r0 */
    s1 = (float)to_bits(s0); /* 0x23fc8: vcvt.f32.u32 s1, s0 */
    *(float *)(r1 + (28)) = s1; /* 0x23fcc: vstr s1, [r1, #28] */
    r0 = *(uint16_t *)(r2 + (0xa)); /* 0x23fd0: ldrh r0, [r2, #0xa] */
    s1 = from_bits((uint32_t)truncate_signed(s1)); /* 0x23fd2: vcvt.s32.f32 s1, s1 */
    s0 = from_bits(r0); /* 0x23fd6: vmov s0, r0 */
    r0 = to_bits(s1); /* 0x23fda: vmov r0, s1 */
    s0 = (float)to_bits(s0); /* 0x23fde: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (36)) = s0; /* 0x23fe2: vstr s0, [r1, #36] */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x23fe6: vcvt.s32.f32 s0, s0 */
    r3 = *(uint16_t *)(r3 + (0)); /* 0x23fea: ldrh r3, [r3] */
    r2 = to_bits(s0); /* 0x23fec: vmov r2, s0 */
    flags_sub(r2, 0x1, &n, &z, &c, &v); /* 0x23ff0: cmp r2, #0x1 */
    if (z) { goto L24246; } /* 0x23ff2: beq.w 0x24246 */
    r2 = (uintptr_t)((const uint8_t *)rate_curve + 0); /* 0x23ff6: ldr r2, [pc, #0x2e0] */
    r0 = r2 + (((uint32_t)r0 << 2)); /* 0x23ff8: add.w r0, r2, r0, lsl #2 */
    s2 = 0x1.d6cb720000000p-13f; /* 0x23ffc: vldr s2, [pc, #732] */
    s0 = 0x1.305a240000000p-19f; /* 0x24000: vldr s0, [pc, #732] */
    s1 = *(float *)(r0 + (0)); /* 0x24004: vldr s1, [r0] */
    s0 = s0 + (s1 * s2); /* 0x24008: vmla.f32 s0, s1, s2 */
L2400c: flags_sub(r9, 0x0, &n, &z, &c, &v); /* 0x2400c: cmp.w r9, #0x0 */
    s1 = 0x1.db8cda0000000p-13f; /* 0x24010: vldr s1, [pc, #720] */
    *(float *)(r1 + (4)) = s0; /* 0x24014: vstr s0, [r1, #4] */
    s2 = *(float *)(r1 + (8)); /* 0x24018: vldr s2, [r1, #8] */
    s0 = (s0 - s2); /* 0x2401c: vsub.f32 s0, s0, s2 */
    s25 = (s0 * s1); /* 0x24020: vmul.f32 s25, s0, s1 */
    ; /* 0x24024: itt le */
    ; /* 0x24026: vpople {d8, d9, d10, d11, d12, d13, d14} */
    if (z || n != v) { return; } /* 0x2402a: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    r5 = (uintptr_t)((uint8_t *)state + 80); /* 0x2402e: ldr r5, [pc, #0x2b8] */
    s16 = 0x1.a400000000000p+8f; /* 0x24030: vldr s16, [pc, #696] */
    s26 = 0x1.a400000000000p+10f; /* 0x24034: vldr s26, [pc, #696] */
    s23 = 0x1.c516880000000p+2f; /* 0x24038: vldr s23, [pc, #696] */
L2403c: r0 = *(uint8_t *)(r11 + (0)); /* 0x2403c: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x24040: cmp r0, #0x0 */
    if (z) { goto L2413e; } /* 0x24042: beq 0x2413e */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x24044: ldr r0, [pc, #0x288] */
    r8 = r10 + (((uint32_t)r4 << 2)); /* 0x24046: add.w r8, r10, r4, lsl #2 */
    r1 = (uintptr_t)((uint8_t *)state + 68); /* 0x2404a: ldr r1, [pc, #0x2ac] */
    s0 = *(float *)(r8 + (0)); /* 0x2404c: vldr s0, [r8] */
    s1 = *(float *)(r0 + (8)); /* 0x24050: vldr s1, [r0, #8] */
    r3 = r1 - (0x18); /* 0x24054: sub.w r3, r1, #0x18 */
    r2 = r1 - (0xc); /* 0x24058: sub.w r2, r1, #0xc */
    s4 = (s1 + s25); /* 0x2405c: vadd.f32 s4, s1, s25 */
    *(float *)(r0 + (8)) = s4; /* 0x24060: vstr s4, [r0, #8] */
    *(float *)(r1 + (0)) = s0; /* 0x24064: vstr s0, [r1] */
    s2 = *(float *)(r3 + (0)); /* 0x24068: vldr s2, [r3] */
    s11 = *(float *)(r3 + (4)); /* 0x2406c: vldr s11, [r3, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x24070: vldr s3, [r1, #4] */
    s2 = (s0 * s2); /* 0x24074: vmul.f32 s2, s0, s2 */
    s10 = *(float *)(r3 + (8)); /* 0x24078: vldr s10, [r3, #8] */
    s9 = *(float *)(r1 + (8)); /* 0x2407c: vldr s9, [r1, #8] */
    s7 = *(float *)(r2 + (4)); /* 0x24080: vldr s7, [r2, #4] */
    s2 = s2 + (s3 * s11); /* 0x24084: vmla.f32 s2, s3, s11 */
    s5 = *(float *)(r5 + (4)); /* 0x24088: vldr s5, [r5, #4] */
    s1 = *(float *)(r2 + (8)); /* 0x2408c: vldr s1, [r2, #8] */
    s8 = *(float *)(r5 + (8)); /* 0x24090: vldr s8, [r5, #8] */
    s6 = *(float *)(r2 + (0)); /* 0x24094: vldr s6, [r2] */
    s2 = s2 + (s9 * s10); /* 0x24098: vmla.f32 s2, s9, s10 */
    s2 = s2 - (s5 * s7); /* 0x2409c: vmls.f32 s2, s5, s7 */
    s2 = s2 - (s8 * s1); /* 0x240a0: vmls.f32 s2, s8, s1 */
    s1 = (s2 / s6); /* 0x240a4: vdiv.f32 s1, s2, s6 */
    *(float *)(r5 + (0)) = s1; /* 0x240a8: vstr s1, [r5] */
    *(float *)(r1 + (8)) = s3; /* 0x240ac: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x240b0: vstr s0, [r1, #4] */
    *(float *)(r5 + (8)) = s5; /* 0x240b4: vstr s5, [r5, #8] */
    *(float *)(r5 + (4)) = s1; /* 0x240b8: vstr s1, [r5, #4] */
    s1 = (s19 / s4); /* 0x240bc: vdiv.f32 s1, s19, s4 */
    s0 = *(float *)(r0 + (0)); /* 0x240c0: vldr s0, [r0] */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x240c4: vcmpe.f32 s0, #0 */
    s1 = (s1 * s22); /* 0x240c8: vmul.f32 s1, s1, s22 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240cc: vmrs APSR_nzcv, fpscr */
    if (n != v) { goto L240e2; } /* 0x240d0: blt 0x240e2 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x240d2: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240d6: vmrs APSR_nzcv, fpscr */
    ; /* 0x240da: it ls */
    if (!c || z) { s18 = *(float *)(r0 + (12)); } /* 0x240dc: vldrls s18, [r0, #12] */
    if (!c || z) { goto L24146; } /* 0x240e0: bls 0x24146 */
L240e2: fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x240e2: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240e6: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24100; } /* 0x240ea: ble 0x24100 */
    s2 = (s1 * s17); /* 0x240ec: vmul.f32 s2, s1, s17 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x240f0: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240f4: vmrs APSR_nzcv, fpscr */
    ; /* 0x240f8: it ls */
    if (!c || z) { s18 = *(float *)(r0 + (16)); } /* 0x240fa: vldrls s18, [r0, #16] */
    if (!c || z) { goto L24146; } /* 0x240fe: bls 0x24146 */
L24100: s2 = (s1 * s17); /* 0x24100: vmul.f32 s2, s1, s17 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x24104: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24108: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24122; } /* 0x2410c: ble 0x24122 */
    s2 = (s1 * s21); /* 0x2410e: vmul.f32 s2, s1, s21 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x24112: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24116: vmrs APSR_nzcv, fpscr */
    ; /* 0x2411a: it ls */
    if (!c || z) { s18 = *(float *)(r0 + (20)); } /* 0x2411c: vldrls s18, [r0, #20] */
    if (!c || z) { goto L24146; } /* 0x24120: bls 0x24146 */
L24122: s2 = (s1 * s21); /* 0x24122: vmul.f32 s2, s1, s21 */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x24126: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2412a: vmrs APSR_nzcv, fpscr */
    if (c) { goto L24146; } /* 0x2412e: bhs 0x24146 */
    s2 = (s1 * s20); /* 0x24130: vmul.f32 s2, s1, s20 */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x24134: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24138: vmrs APSR_nzcv, fpscr */
    goto L24140; /* 0x2413c: b 0x24140 */
L2413e: goto L24236; /* 0x2413e: b 0x24236 */
L24140: ; /* 0x24140: it ge */
    if (n == v) { s18 = *(float *)(r0 + (24)); } /* 0x24142: vldrge s18, [r0, #24] */
L24146: s1 = (s1 * s20); /* 0x24146: vmul.f32 s1, s1, s20 */
    s0 = (s0 + s19); /* 0x2414a: vadd.f32 s0, s0, s19 */
    *(float *)(r0 + (0)) = s0; /* 0x2414e: vstr s0, [r0] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24152: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24156: vmrs APSR_nzcv, fpscr */
    ; /* 0x2415a: it ls */
    if (!c || z) { *(float *)(r0 + (0)) = s24; } /* 0x2415c: vstrls s24, [r0] */
    s2 = 0x1.5888000000000p+15f; /* 0x24160: vldr s2, [pc, #408] */
    s1 = 0x1.921fb60000000p+2f; /* 0x24164: vldr s1, [pc, #408] */
    s0 = s16; /* 0x24168: vmov.f32 s0, s16 */
    s28 = s17; /* 0x2416c: vmov.f32 s28, s17 */
    s0 = s0 + (s26 * s18); /* 0x24170: vmla.f32 s0, s26, s18 */
    s3 = (s0 / s2); /* 0x24174: vdiv.f32 s3, s0, s2 */
    s0 = (s19 - s18); /* 0x24178: vsub.f32 s0, s19, s18 */
    s28 = s28 + (s20 * s0); /* 0x2417c: vmla.f32 s28, s20, s0 */
    s27 = (s3 * s1); /* 0x24180: vmul.f32 s27, s3, s1 */
    s0 = s27; /* 0x24184: vmov.f32 s0, s27 */
    s0 = stock_lfo(s0, false); /* 0x24188: bl 0x23aec */
    s1 = (s28 * s17); /* 0x2418c: vmul.f32 s1, s28, s17 */
    r6 = (uintptr_t)((uint8_t *)state + 92); /* 0x24190: ldr r6, [pc, #0x170] */
    r7 = r6 + (0xc); /* 0x24192: add.w r7, r6, #0xc */
    s28 = (s0 / s1); /* 0x24196: vdiv.f32 s28, s0, s1 */
    s0 = (s28 * s23); /* 0x2419a: vmul.f32 s0, s28, s23 */
    s1 = -(s28 * s23); /* 0x2419e: vnmul.f32 s1, s28, s23 */
    s2 = (s28 + s19); /* 0x241a2: vadd.f32 s2, s28, s19 */
    *(float *)(r6 + (0)) = s0; /* 0x241a6: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s24; /* 0x241aa: vstr s24, [r6, #4] */
    *(float *)(r6 + (8)) = s1; /* 0x241ae: vstr s1, [r6, #8] */
    *(float *)(r7 + (0)) = s2; /* 0x241b2: vstr s2, [r7] */
    s0 = s27; /* 0x241b6: vmov.f32 s0, s27 */
    s0 = stock_lfo(s0, true); /* 0x241ba: bl 0x2399c */
    s1 = -2.000000e+00f; /* 0x241be: vmov.f32 s1, #-2.000000e+00 */
    s2 = (s19 - s28); /* 0x241c2: vsub.f32 s2, s19, s28 */
    s0 = (s0 * s1); /* 0x241c6: vmul.f32 s0, s0, s1 */
    r0 = r6 + (0x18); /* 0x241ca: add.w r0, r6, #0x18 */
    r1 = r0 + (0xc); /* 0x241ce: add.w r1, r0, #0xc */
    *(float *)(r7 + (4)) = s0; /* 0x241d2: vstr s0, [r7, #4] */
    *(float *)(r7 + (8)) = s2; /* 0x241d6: vstr s2, [r7, #8] */
    s3 = *(float *)(r5 + (0)); /* 0x241da: vldr s3, [r5] */
    *(float *)(r0 + (0)) = s3; /* 0x241de: vstr s3, [r0] */
    s1 = *(float *)(r6 + (0)); /* 0x241e2: vldr s1, [r6] */
    s10 = *(float *)(r6 + (4)); /* 0x241e6: vldr s10, [r6, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x241ea: vldr s4, [r0, #4] */
    s1 = (s3 * s1); /* 0x241ee: vmul.f32 s1, s3, s1 */
    s9 = *(float *)(r6 + (8)); /* 0x241f2: vldr s9, [r6, #8] */
    s8 = *(float *)(r0 + (8)); /* 0x241f6: vldr s8, [r0, #8] */
    s5 = *(float *)(r1 + (4)); /* 0x241fa: vldr s5, [r1, #4] */
    s1 = s1 + (s4 * s10); /* 0x241fe: vmla.f32 s1, s4, s10 */
    s7 = *(float *)(r1 + (8)); /* 0x24202: vldr s7, [r1, #8] */
    s6 = *(float *)(r7 + (0)); /* 0x24206: vldr s6, [r7] */
    s1 = s1 + (s8 * s9); /* 0x2420a: vmla.f32 s1, s8, s9 */
    s1 = s1 - (s5 * s0); /* 0x2420e: vmls.f32 s1, s5, s0 */
    s1 = s1 - (s7 * s2); /* 0x24212: vmls.f32 s1, s7, s2 */
    s0 = (s1 / s6); /* 0x24216: vdiv.f32 s0, s1, s6 */
    *(float *)(r1 + (0)) = s0; /* 0x2421a: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s4; /* 0x2421e: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s3; /* 0x24222: vstr s3, [r0, #4] */
    *(float *)(r1 + (8)) = s5; /* 0x24226: vstr s5, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x2422a: vstr s0, [r1, #4] */
    *(float *)(r8 + (0)) = s0; /* 0x2422e: vstr s0, [r8] */
    *(float *)(r8 + (4)) = s0; /* 0x24232: vstr s0, [r8, #4] */
L24236: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x24236: adds r4, r4, #0x2 */
    flags_sub(r4, r9, &n, &z, &c, &v); /* 0x24238: cmp r4, r9 */
    if (n != v) { goto L2403c; } /* 0x2423a: blt.w 0x2403c */
    ; /* 0x2423e: vpop {d8, d9, d10, d11, d12, d13, d14} */
    return; /* 0x24242: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
L24246: flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x24246: cmp r0, #0x0 */
    ; /* 0x24248: it eq */
    if (z) { s16 = s20; } /* 0x2424a: vmoveq.f32 s16, s20 */
    if (z) { goto L242b2; } /* 0x2424e: beq 0x242b2 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); /* 0x24250: cmp r0, #0x1 */
    ; /* 0x24252: it eq */
    if (z) { s16 = s17; } /* 0x24254: vmoveq.f32 s16, s17 */
    if (z) { goto L242b2; } /* 0x24258: beq 0x242b2 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); /* 0x2425a: cmp r0, #0x2 */
    ; /* 0x2425c: it eq */
    if (z) { s16 = s21; } /* 0x2425e: vmoveq.f32 s16, s21 */
    if (z) { goto L242b2; } /* 0x24262: beq 0x242b2 */
    flags_sub(r0, 0x3, &n, &z, &c, &v); /* 0x24264: cmp r0, #0x3 */
    ; /* 0x24266: it eq */
    if (z) { s16 = 0x1.5555540000000p+0f; } /* 0x24268: vldreq s16, [pc, #156] */
    if (z) { goto L242b2; } /* 0x2426c: beq 0x242b2 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x2426e: cmp r0, #0x4 */
    if (z) { goto L242ae; } /* 0x24270: beq 0x242ae */
    flags_sub(r0, 0x5, &n, &z, &c, &v); /* 0x24272: cmp r0, #0x5 */
    ; /* 0x24274: it eq */
    if (z) { s16 = 1.500000e+00f; } /* 0x24276: vmoveq.f32 s16, #1.500000e+00 */
    if (z) { goto L242b2; } /* 0x2427a: beq 0x242b2 */
    flags_sub(r0, 0x6, &n, &z, &c, &v); /* 0x2427c: cmp r0, #0x6 */
    ; /* 0x2427e: it eq */
    if (z) { s16 = 0x1.5555560000000p-1f; } /* 0x24280: vldreq s16, [pc, #136] */
    if (z) { goto L242b2; } /* 0x24284: beq 0x242b2 */
    flags_sub(r0, 0x7, &n, &z, &c, &v); /* 0x24286: cmp r0, #0x7 */
    ; /* 0x24288: it eq */
    if (z) { s16 = 5.000000e-01f; } /* 0x2428a: vmoveq.f32 s16, #5.000000e-01 */
    if (z) { goto L242b2; } /* 0x2428e: beq 0x242b2 */
    flags_sub(r0, 0x8, &n, &z, &c, &v); /* 0x24290: cmp r0, #0x8 */
    ; /* 0x24292: it eq */
    if (z) { s16 = 7.500000e-01f; } /* 0x24294: vmoveq.f32 s16, #7.500000e-01 */
    if (z) { goto L242b2; } /* 0x24298: beq 0x242b2 */
    flags_sub(r0, 0x9, &n, &z, &c, &v); /* 0x2429a: cmp r0, #0x9 */
    ; /* 0x2429c: it eq */
    if (z) { s16 = 0x1.5555540000000p-2f; } /* 0x2429e: vldreq s16, [pc, #112] */
    if (z) { goto L242b2; } /* 0x242a2: beq 0x242b2 */
    flags_sub(r0, 0xa, &n, &z, &c, &v); /* 0x242a4: cmp r0, #0xa */
    ; /* 0x242a6: it eq */
    if (z) { s16 = s22; } /* 0x242a8: vmoveq.f32 s16, s22 */
    if (z) { goto L242b2; } /* 0x242ac: beq 0x242b2 */
L242ae: s16 = s19; /* 0x242ae: vmov.f32 s16, s19 */
L242b2: s0 = from_bits(r3); /* 0x242b2: vmov s0, r3 */
    s1 = 0x1.60cccc0000000p+5f; /* 0x242b6: vldr s1, [pc, #92] */
    s0 = (float)to_bits(s0); /* 0x242ba: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x242be: vmul.f32 s0, s0, s1 */
    s1 = (s0 * s16); /* 0x242c2: vmul.f32 s1, s0, s16 */
    s0 = (s19 / s1); /* 0x242c6: vdiv.f32 s0, s19, s1 */
    goto L2400c; /* 0x242ca: b 0x2400c */
}

AMPERO_EFFECT(init, process);
