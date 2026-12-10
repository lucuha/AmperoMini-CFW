/* C transcription of BitKrusher. Stock FX2_DRV SHA-256: a3fb745698087560c5bc094bf7de4ac27e05d447ed9675249df0874abf5d271b */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[64];

#include "../bitkrusher_fx1/quantize.h"
static const float knob_curve[] = {
    0x1.0101020000000p-8f,
};
static const float crush_curve[] = {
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
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x2a884: push {r4, r5, r6, lr} */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x2a886: ldr r1, [pc, #0x1ec] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x2a888: ldr r4, [pc, #0x1ec] */
    ; /* 0x2a88a: vpush {d8, d9, d10} */
    r12 = *(uint16_t *)(r0 + (0)); /* 0x2a88e: ldrh.w r12, [r0] */
    s7 = 0x1.cccccc0000000p-1f; /* 0x2a892: vldr s7, [pc, #488] */
    s5 = 0x1.99999a0000000p-1f; /* 0x2a896: vldr s5, [pc, #488] */
    s4 = 1.000000e+00f; /* 0x2a89a: vmov.f32 s4, #1.000000e+00 */
    s0 = 1.000000e+00f; /* 0x2a89e: vmov.f32 s0, #1.000000e+00 */
    s1 = 2.000000e+00f; /* 0x2a8a2: vmov.f32 s1, #2.000000e+00 */
    s6 = 0x1.fc00000000000p+7f; /* 0x2a8a6: vldr s6, [pc, #476] */
    s2 = 0x0.0p+0f; /* 0x2a8aa: vldr s2, [pc, #476] */
    s3 = from_bits(r12); /* 0x2a8ae: vmov s3, r12 */
    s8 = *(float *)(r1 + (0)); /* 0x2a8b2: vldr s8, [r1] */
    r5 = (uintptr_t)((const uint8_t *)crush_curve + 0); /* 0x2a8b6: ldr r5, [pc, #0x1d8] */
    r3 = 0x0; z = (r3 == 0); n = ((int32_t)r3 < 0); /* 0x2a8b8: movs r3, #0x0 */
    s3 = (float)to_bits(s3); /* 0x2a8ba: vcvt.f32.u32 s3, s3 */
    r2 = (uintptr_t)((uint8_t *)state + 52); /* 0x2a8be: ldr r2, [pc, #0x1cc] */
    s3 = (s3 * s8); /* 0x2a8c0: vmul.f32 s3, s3, s8 */
    *(float *)(r4 + (16)) = s3; /* 0x2a8c4: vstr s3, [r4, #16] */
    r12 = *(uint16_t *)(r0 + (0x2)); /* 0x2a8c8: ldrh.w r12, [r0, #0x2] */
    r12 = r5 + (((uint32_t)r12 << 2)); /* 0x2a8cc: add.w r12, r5, r12, lsl #2 */
    s3 = *(float *)(r12 + (0)); /* 0x2a8d0: vldr s3, [r12] */
    s3 = (s3 * s7); /* 0x2a8d4: vmul.f32 s3, s3, s7 */
    *(float *)(r4 + (24)) = s3; /* 0x2a8d8: vstr s3, [r4, #24] */
    r12 = *(uint16_t *)(r0 + (0x4)); /* 0x2a8dc: ldrh.w r12, [r0, #0x4] */
    s1 = s1 + (s3 * s6); /* 0x2a8e0: vmla.f32 s1, s3, s6 */
    s3 = from_bits(r12); /* 0x2a8e4: vmov s3, r12 */
    s6 = s8; /* 0x2a8e8: vmov.f32 s6, s8 */
    s3 = (float)to_bits(s3); /* 0x2a8ec: vcvt.f32.u32 s3, s3 */
    s1 = from_bits((uint32_t)truncate_signed(s1)); /* 0x2a8f0: vcvt.s32.f32 s1, s1 */
    s3 = (s3 * s8); /* 0x2a8f4: vmul.f32 s3, s3, s8 */
    s4 = s4 - (s3 * s5); /* 0x2a8f8: vmls.f32 s4, s3, s5 */
    s3 = (float)(int32_t)to_bits(s1); /* 0x2a8fc: vcvt.f32.s32 s3, s1 */
    *(float *)(r4 + (32)) = s4; /* 0x2a900: vstr s4, [r4, #32] */
    r12 = *(uint16_t *)(r0 + (0x6)); /* 0x2a904: ldrh.w r12, [r0, #0x6] */
    s1 = from_bits(r12); /* 0x2a908: vmov s1, r12 */
    s1 = (float)to_bits(s1); /* 0x2a90c: vcvt.f32.u32 s1, s1 */
    s0 = s0 - (s1 * s6); /* 0x2a910: vmls.f32 s0, s1, s6 */
    *(float *)(r4 + (40)) = s0; /* 0x2a914: vstr s0, [r4, #40] */
    r0 = *(uint16_t *)(r0 + (0x8)); /* 0x2a918: ldrh r0, [r0, #0x8] */
    s1 = from_bits(r0); /* 0x2a91a: vmov s1, r0 */
    s1 = (float)to_bits(s1); /* 0x2a91e: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s6); /* 0x2a922: vmul.f32 s1, s1, s6 */
    *(float *)(r4 + (48)) = s1; /* 0x2a926: vstr s1, [r4, #48] */
    *(float *)(r4 + (0)) = s2; /* 0x2a92a: vstr s2, [r4] */
    *(float *)(r4 + (4)) = s2; /* 0x2a92e: vstr s2, [r4, #4] */
    *(float *)(r4 + (8)) = s3; /* 0x2a932: vstr s3, [r4, #8] */
    *(AliasWord *)(r2 + (0x18)) = r3; /* 0x2a936: str r3, [r2, #0x18] */
    *(AliasWord *)(r2 + (0x1c)) = r3; /* 0x2a938: str r3, [r2, #0x1c] */
    *(AliasWord *)(r2 + (0x20)) = r3; /* 0x2a93a: str r3, [r2, #0x20] */
    *(AliasWord *)(r2 + (0x24)) = r3; /* 0x2a93c: str r3, [r2, #0x24] */
    *(AliasWord *)(r2 + (0x28)) = r3; /* 0x2a93e: str r3, [r2, #0x28] */
    *(AliasWord *)(r2 + (0x2c)) = r3; /* 0x2a940: str r3, [r2, #0x2c] */
    *(AliasWord *)(r2 + (0x48)) = r3; /* 0x2a942: str r3, [r2, #0x48] */
    *(AliasWord *)(r2 + (0x4c)) = r3; /* 0x2a944: str r3, [r2, #0x4c] */
    *(AliasWord *)(r2 + (0x50)) = r3; /* 0x2a946: str r3, [r2, #0x50] */
    *(AliasWord *)(r2 + (0x54)) = r3; /* 0x2a948: str r3, [r2, #0x54] */
    *(AliasWord *)(r2 + (0x58)) = r3; /* 0x2a94a: str r3, [r2, #0x58] */
    s2 = 0x1.1940000000000p+12f; /* 0x2a94c: vldr s2, [pc, #324] */
    s1 = 0x1.f400000000000p+8f; /* 0x2a950: vldr s1, [pc, #324] */
    s19 = 0x1.5888000000000p+15f; /* 0x2a954: vldr s19, [pc, #324] */
    s17 = 0x1.921fb60000000p+2f; /* 0x2a958: vldr s17, [pc, #324] */
    s1 = s1 + (s0 * s2); /* 0x2a95c: vmla.f32 s1, s0, s2 */
    *(AliasWord *)(r2 + (0x5c)) = r3; /* 0x2a960: str r3, [r2, #0x5c] */
    s0 = (s1 / s19); /* 0x2a962: vdiv.f32 s0, s1, s19 */
    s21 = (s0 * s17); /* 0x2a966: vmul.f32 s21, s0, s17 */
    s0 = s21; /* 0x2a96a: vmov.f32 s0, s21 */
    s0 = stock_lfo(s0, false); /* 0x2a96e: bl 0x2a550 */
    s20 = 0x1.69fbe80000000p+0f; /* 0x2a972: vldr s20, [pc, #304] */
    s16 = (s0 / s20); /* 0x2a976: vdiv.f32 s16, s0, s20 */
    s0 = s21; /* 0x2a97a: vmov.f32 s0, s21 */
    s0 = stock_lfo(s0, true); /* 0x2a97e: bl 0x29d9c */
    s1 = 1.000000e+00f; /* 0x2a982: vmov.f32 s1, #1.000000e+00 */
    s18 = 5.000000e-01f; /* 0x2a986: vmov.f32 s18, #5.000000e-01 */
    s0 = (s1 - s0); /* 0x2a98a: vsub.f32 s0, s1, s0 */
    r5 = (uintptr_t)((uint8_t *)state + 52); /* 0x2a98e: ldr r5, [pc, #0xfc] */
    s0 = (s0 * s18); /* 0x2a990: vmul.f32 s0, s0, s18 */
    *(float *)(r5 + (0)) = s0; /* 0x2a994: vstr s0, [r5] */
    s0 = s21; /* 0x2a998: vmov.f32 s0, s21 */
    s0 = stock_lfo(s0, true); /* 0x2a99c: bl 0x29d9c */
    s2 = 1.000000e+00f; /* 0x2a9a0: vmov.f32 s2, #1.000000e+00 */
    s1 = 1.000000e+00f; /* 0x2a9a4: vmov.f32 s1, #1.000000e+00 */
    s0 = (s2 - s0); /* 0x2a9a8: vsub.f32 s0, s2, s0 */
    s1 = (s16 + s1); /* 0x2a9ac: vadd.f32 s1, s16, s1 */
    r6 = r5 + (0xc); /* 0x2a9b0: add.w r6, r5, #0xc */
    *(float *)(r5 + (4)) = s0; /* 0x2a9b4: vstr s0, [r5, #4] */
    s0 = *(float *)(r5 + (0)); /* 0x2a9b8: vldr s0, [r5] */
    *(float *)(r5 + (8)) = s0; /* 0x2a9bc: vstr s0, [r5, #8] */
    *(float *)(r6 + (0)) = s1; /* 0x2a9c0: vstr s1, [r6] */
    s0 = s21; /* 0x2a9c4: vmov.f32 s0, s21 */
    s0 = stock_lfo(s0, true); /* 0x2a9c8: bl 0x29d9c */
    s21 = -2.000000e+00f; /* 0x2a9cc: vmov.f32 s21, #-2.000000e+00 */
    s1 = 1.000000e+00f; /* 0x2a9d0: vmov.f32 s1, #1.000000e+00 */
    s0 = (s0 * s21); /* 0x2a9d4: vmul.f32 s0, s0, s21 */
    s1 = (s1 - s16); /* 0x2a9d8: vsub.f32 s1, s1, s16 */
    *(float *)(r6 + (4)) = s0; /* 0x2a9dc: vstr s0, [r6, #4] */
    *(float *)(r6 + (8)) = s1; /* 0x2a9e0: vstr s1, [r6, #8] */
    s1 = 0x1.2c00000000000p+8f; /* 0x2a9e4: vldr s1, [pc, #192] */
    s0 = 0x1.9000000000000p+7f; /* 0x2a9e8: vldr s0, [pc, #192] */
    s2 = *(float *)(r4 + (48)); /* 0x2a9ec: vldr s2, [r4, #48] */
    s0 = s0 + (s2 * s1); /* 0x2a9f0: vmla.f32 s0, s2, s1 */
    s1 = (s0 / s19); /* 0x2a9f4: vdiv.f32 s1, s0, s19 */
    s17 = (s1 * s17); /* 0x2a9f8: vmul.f32 s17, s1, s17 */
    s0 = s17; /* 0x2a9fc: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, false); /* 0x2aa00: bl 0x2a550 */
    s16 = (s0 / s20); /* 0x2aa04: vdiv.f32 s16, s0, s20 */
    s0 = s17; /* 0x2aa08: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x2aa0c: bl 0x29d9c */
    s1 = 1.000000e+00f; /* 0x2aa10: vmov.f32 s1, #1.000000e+00 */
    r4 = r5 + (0x30); /* 0x2aa14: add.w r4, r5, #0x30 */
    s0 = (s0 + s1); /* 0x2aa18: vadd.f32 s0, s0, s1 */
    s0 = (s0 * s18); /* 0x2aa1c: vmul.f32 s0, s0, s18 */
    *(float *)(r4 + (0)) = s0; /* 0x2aa20: vstr s0, [r4] */
    s0 = s17; /* 0x2aa24: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x2aa28: bl 0x29d9c */
    s2 = -1.000000e+00f; /* 0x2aa2c: vmov.f32 s2, #-1.000000e+00 */
    s1 = 1.000000e+00f; /* 0x2aa30: vmov.f32 s1, #1.000000e+00 */
    s0 = (s2 - s0); /* 0x2aa34: vsub.f32 s0, s2, s0 */
    s1 = (s16 + s1); /* 0x2aa38: vadd.f32 s1, s16, s1 */
    r5 = r4 + (0xc); /* 0x2aa3c: add.w r5, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x2aa40: vstr s0, [r4, #4] */
    s0 = *(float *)(r4 + (0)); /* 0x2aa44: vldr s0, [r4] */
    *(float *)(r4 + (8)) = s0; /* 0x2aa48: vstr s0, [r4, #8] */
    *(float *)(r5 + (0)) = s1; /* 0x2aa4c: vstr s1, [r5] */
    s0 = s17; /* 0x2aa50: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x2aa54: bl 0x29d9c */
    s1 = 1.000000e+00f; /* 0x2aa58: vmov.f32 s1, #1.000000e+00 */
    s0 = (s0 * s21); /* 0x2aa5c: vmul.f32 s0, s0, s21 */
    s1 = (s1 - s16); /* 0x2aa60: vsub.f32 s1, s1, s16 */
    *(float *)(r5 + (4)) = s0; /* 0x2aa64: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x2aa68: vstr s1, [r5, #8] */
    ; /* 0x2aa6c: vpop {d8, d9, d10} */
    return; /* 0x2aa70: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x2aab0: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x2aab4: ldr r5, [pc, #0x3fc] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x2aab6: subs r7, r1, #0x0 */
    r8 = r0; /* 0x2aab8: mov r8, r0 */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x2aaba: ldr r0, [pc, #0x3f4] */
    ; /* 0x2aabc: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x2aac0: ldrh r1, [r2] */
    s1 = 0x1.cccccc0000000p-1f; /* 0x2aac2: vldr s1, [pc, #1012] */
    s5 = 1.000000e+00f; /* 0x2aac6: vmov.f32 s5, #1.000000e+00 */
    s4 = 0x1.99999a0000000p-1f; /* 0x2aaca: vldr s4, [pc, #1008] */
    s2 = 2.000000e+00f; /* 0x2aace: vmov.f32 s2, #2.000000e+00 */
    s6 = 0x1.fc00000000000p+7f; /* 0x2aad2: vldr s6, [pc, #1004] */
    s0 = from_bits(r1); /* 0x2aad6: vmov s0, r1 */
    s3 = *(float *)(r0 + (0)); /* 0x2aada: vldr s3, [r0] */
    r9 = (uintptr_t)on;
    r4 = 0x0; /* 0x2aae2: mov.w r4, #0x0 */
    s0 = (float)to_bits(s0); /* 0x2aae6: vcvt.f32.u32 s0, s0 */
    s16 = s5; /* 0x2aaea: vmov.f32 s16, s5 */
    s3 = (s0 * s3); /* 0x2aaee: vmul.f32 s3, s0, s3 */
    *(float *)(r5 + (12)) = s3; /* 0x2aaf2: vstr s3, [r5, #12] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x2aaf6: ldrh r1, [r2, #0x2] */
    r3 = (uintptr_t)((const uint8_t *)crush_curve + 0); /* 0x2aaf8: ldr r3, [pc, #0x3c8] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x2aafa: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x2aafe: vldr s0, [r1] */
    s1 = (s0 * s1); /* 0x2ab02: vmul.f32 s1, s0, s1 */
    *(float *)(r5 + (20)) = s1; /* 0x2ab06: vstr s1, [r5, #20] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x2ab0a: ldrh r1, [r2, #0x4] */
    s7 = *(float *)(r0 + (0)); /* 0x2ab0c: vldr s7, [r0] */
    s0 = from_bits(r1); /* 0x2ab10: vmov s0, r1 */
    s2 = s2 + (s1 * s6); /* 0x2ab14: vmla.f32 s2, s1, s6 */
    s0 = (float)to_bits(s0); /* 0x2ab18: vcvt.f32.u32 s0, s0 */
    s7 = (s0 * s7); /* 0x2ab1c: vmul.f32 s7, s0, s7 */
    s0 = s16; /* 0x2ab20: vmov.f32 s0, s16 */
    s0 = s0 - (s7 * s4); /* 0x2ab24: vmls.f32 s0, s7, s4 */
    *(float *)(r5 + (28)) = s0; /* 0x2ab28: vstr s0, [r5, #28] */
    r1 = *(uint16_t *)(r2 + (0x6)); /* 0x2ab2c: ldrh r1, [r2, #0x6] */
    s7 = *(float *)(r0 + (0)); /* 0x2ab2e: vldr s7, [r0] */
    s4 = from_bits(r1); /* 0x2ab32: vmov s4, r1 */
    s4 = (float)to_bits(s4); /* 0x2ab36: vcvt.f32.u32 s4, s4 */
    s16 = s16 - (s4 * s7); /* 0x2ab3a: vmls.f32 s16, s4, s7 */
    *(float *)(r5 + (36)) = s16; /* 0x2ab3e: vstr s16, [r5, #36] */
    r1 = *(uint16_t *)(r2 + (0x8)); /* 0x2ab42: ldrh r1, [r2, #0x8] */
    s4 = from_bits(r1); /* 0x2ab44: vmov s4, r1 */
    s4 = (float)to_bits(s4); /* 0x2ab48: vcvt.f32.u32 s4, s4 */
    s4 = (s4 * s7); /* 0x2ab4c: vmul.f32 s4, s4, s7 */
    *(float *)(r5 + (44)) = s4; /* 0x2ab50: vstr s4, [r5, #44] */
    *(float *)(r5 + (32)) = s0; /* 0x2ab54: vstr s0, [r5, #32] */
    s0 = from_bits((uint32_t)truncate_signed(s2)); /* 0x2ab58: vcvt.s32.f32 s0, s2 */
    *(float *)(r5 + (24)) = s1; /* 0x2ab5c: vstr s1, [r5, #24] */
    *(float *)(r5 + (16)) = s3; /* 0x2ab60: vstr s3, [r5, #16] */
    s17 = (float)(int32_t)to_bits(s0); /* 0x2ab64: vcvt.f32.s32 s17, s0 */
    ; /* 0x2ab68: itt le */
    ; /* 0x2ab6a: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x2ab6e: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s29 = 0x1.1940000000000p+12f; /* 0x2ab72: vldr s29, [pc, #852] */
    s30 = 0x1.f400000000000p+8f; /* 0x2ab76: vldr s30, [pc, #852] */
    s21 = 0x1.5888000000000p+15f; /* 0x2ab7a: vldr s21, [pc, #852] */
    s24 = 0x1.921fb60000000p+2f; /* 0x2ab7e: vldr s24, [pc, #852] */
    s25 = 0x1.69fbe80000000p+0f; /* 0x2ab82: vldr s25, [pc, #852] */
    s26 = 5.000000e-01f; /* 0x2ab86: vmov.f32 s26, #5.000000e-01 */
    s27 = -2.000000e+00f; /* 0x2ab8a: vmov.f32 s27, #-2.000000e+00 */
    s31 = 0x1.2c00000000000p+8f; /* 0x2ab8e: vldr s31, [pc, #844] */
    s28 = 1.500000e+01f; /* 0x2ab92: vmov.f32 s28, #1.500000e+01 */
    ;
    s16 = s5; /* 0x2ab9a: vmov.f32 s16, s5 */
    ; /* 0x2ab9e: nop  */
L2aba0: r0 = *(uint8_t *)(r9 + (0)); /* 0x2aba0: ldrb.w r0, [r9] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x2aba4: cmp r0, #0x0 */
    if (z) { goto L2aea6; } /* 0x2aba6: beq.w 0x2aea6 */
    s1 = *(float *)(r5 + (40)); /* 0x2abaa: vldr s1, [r5, #40] */
    s0 = *(float *)(r5 + (36)); /* 0x2abae: vldr s0, [r5, #36] */
    r6 = r8 + (((uint32_t)r4 << 2)); /* 0x2abb2: add.w r6, r8, r4, lsl #2 */
    s19 = *(float *)(r6 + (0)); /* 0x2abb6: vldr s19, [r6] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x2abba: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2abbe: vmrs APSR_nzcv, fpscr */
    if (z) { goto L2ac38; } /* 0x2abc2: beq 0x2ac38 */
    s1 = s30; /* 0x2abc4: vmov.f32 s1, s30 */
    *(float *)(r5 + (40)) = s0; /* 0x2abc8: vstr s0, [r5, #40] */
    s1 = s1 + (s0 * s29); /* 0x2abcc: vmla.f32 s1, s0, s29 */
    s0 = (s1 / s21); /* 0x2abd0: vdiv.f32 s0, s1, s21 */
    s20 = (s0 * s24); /* 0x2abd4: vmul.f32 s20, s0, s24 */
    s0 = s20; /* 0x2abd8: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, false); /* 0x2abdc: bl 0x2a550 */
    s18 = (s0 / s25); /* 0x2abe0: vdiv.f32 s18, s0, s25 */
    s0 = s20; /* 0x2abe4: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, true); /* 0x2abe8: bl 0x29d9c */
    s0 = (s16 - s0); /* 0x2abec: vsub.f32 s0, s16, s0 */
    r10 = (uintptr_t)((uint8_t *)state + 52); /* 0x2abf0: ldr.w r10, [pc, #0x2f4] */
    s0 = (s0 * s26); /* 0x2abf4: vmul.f32 s0, s0, s26 */
    *(float *)(r10 + (0)) = s0; /* 0x2abf8: vstr s0, [r10] */
    s0 = s20; /* 0x2abfc: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, true); /* 0x2ac00: bl 0x29d9c */
    s0 = (s16 - s0); /* 0x2ac04: vsub.f32 s0, s16, s0 */
    s1 = (s18 + s16); /* 0x2ac08: vadd.f32 s1, s18, s16 */
    r11 = r10 + (0xc); /* 0x2ac0c: add.w r11, r10, #0xc */
    *(float *)(r10 + (4)) = s0; /* 0x2ac10: vstr s0, [r10, #4] */
    s0 = *(float *)(r10 + (0)); /* 0x2ac14: vldr s0, [r10] */
    *(float *)(r10 + (8)) = s0; /* 0x2ac18: vstr s0, [r10, #8] */
    *(float *)(r11 + (0)) = s1; /* 0x2ac1c: vstr s1, [r11] */
    s0 = s20; /* 0x2ac20: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, true); /* 0x2ac24: bl 0x29d9c */
    s0 = (s0 * s27); /* 0x2ac28: vmul.f32 s0, s0, s27 */
    s1 = (s16 - s18); /* 0x2ac2c: vsub.f32 s1, s16, s18 */
    *(float *)(r11 + (4)) = s0; /* 0x2ac30: vstr s0, [r11, #4] */
    *(float *)(r11 + (8)) = s1; /* 0x2ac34: vstr s1, [r11, #8] */
L2ac38: s1 = *(float *)(r5 + (48)); /* 0x2ac38: vldr s1, [r5, #48] */
    s0 = *(float *)(r5 + (44)); /* 0x2ac3c: vldr s0, [r5, #44] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x2ac40: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2ac44: vmrs APSR_nzcv, fpscr */
    if (z) { goto L2acc2; } /* 0x2ac48: beq 0x2acc2 */
    *(float *)(r5 + (48)) = s0; /* 0x2ac4a: vstr s0, [r5, #48] */
    s1 = 0x1.9000000000000p+7f; /* 0x2ac4e: vldr s1, [pc, #668] */
    s1 = s1 + (s0 * s31); /* 0x2ac52: vmla.f32 s1, s0, s31 */
    s0 = (s1 / s21); /* 0x2ac56: vdiv.f32 s0, s1, s21 */
    s20 = (s0 * s24); /* 0x2ac5a: vmul.f32 s20, s0, s24 */
    s0 = s20; /* 0x2ac5e: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, false); /* 0x2ac62: bl 0x2a550 */
    s18 = (s0 / s25); /* 0x2ac66: vdiv.f32 s18, s0, s25 */
    s0 = s20; /* 0x2ac6a: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, true); /* 0x2ac6e: bl 0x29d9c */
    s0 = (s0 + s16); /* 0x2ac72: vadd.f32 s0, s0, s16 */
    r10 = (uintptr_t)((uint8_t *)state + 100); /* 0x2ac76: ldr.w r10, [pc, #0x278] */
    s0 = (s0 * s26); /* 0x2ac7a: vmul.f32 s0, s0, s26 */
    *(float *)(r10 + (0)) = s0; /* 0x2ac7e: vstr s0, [r10] */
    s0 = s20; /* 0x2ac82: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, true); /* 0x2ac86: bl 0x29d9c */
    s1 = -1.000000e+00f; /* 0x2ac8a: vmov.f32 s1, #-1.000000e+00 */
    r11 = r10 + (0xc); /* 0x2ac8e: add.w r11, r10, #0xc */
    s0 = (s1 - s0); /* 0x2ac92: vsub.f32 s0, s1, s0 */
    s1 = (s18 + s16); /* 0x2ac96: vadd.f32 s1, s18, s16 */
    *(float *)(r10 + (4)) = s0; /* 0x2ac9a: vstr s0, [r10, #4] */
    s0 = *(float *)(r10 + (0)); /* 0x2ac9e: vldr s0, [r10] */
    *(float *)(r10 + (8)) = s0; /* 0x2aca2: vstr s0, [r10, #8] */
    *(float *)(r11 + (0)) = s1; /* 0x2aca6: vstr s1, [r11] */
    s0 = s20; /* 0x2acaa: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, true); /* 0x2acae: bl 0x29d9c */
    s0 = (s0 * s27); /* 0x2acb2: vmul.f32 s0, s0, s27 */
    s1 = (s16 - s18); /* 0x2acb6: vsub.f32 s1, s16, s18 */
    *(float *)(r11 + (4)) = s0; /* 0x2acba: vstr s0, [r11, #4] */
    *(float *)(r11 + (8)) = s1; /* 0x2acbe: vstr s1, [r11, #8] */
L2acc2: s0 = *(float *)(r5 + (8)); /* 0x2acc2: vldr s0, [r5, #8] */
    fn = (s0 < s17); fz = (s0 == s17); fv = (s0 != s0 || s17 != s17); fc = !fn; /* 0x2acc6: vcmp.f32 s0, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2acca: vmrs APSR_nzcv, fpscr */
    if (z) { goto L2acf8; } /* 0x2acce: beq 0x2acf8 */
    fn = (s17 < s0); fz = (s17 == s0); fv = (s17 != s17 || s0 != s0); fc = !fn; /* 0x2acd0: vcmpe.f32 s17, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2acd4: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L2acea; } /* 0x2acd8: ble 0x2acea */
    s0 = (s0 + s16); /* 0x2acda: vadd.f32 s0, s0, s16 */
    fn = (s0 < s17); fz = (s0 == s17); fv = (s0 != s0 || s17 != s17); fc = !fn; /* 0x2acde: vcmpe.f32 s0, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2ace2: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L2acfc; } /* 0x2ace6: ble 0x2acfc */
    goto L2acf8; /* 0x2ace8: b 0x2acf8 */
L2acea: s0 = (s0 - s16); /* 0x2acea: vsub.f32 s0, s0, s16 */
    fn = (s0 < s17); fz = (s0 == s17); fv = (s0 != s0 || s17 != s17); fc = !fn; /* 0x2acee: vcmpe.f32 s0, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2acf2: vmrs APSR_nzcv, fpscr */
    if (c) { goto L2acfc; } /* 0x2acf6: bhs 0x2acfc */
L2acf8: s0 = s17; /* 0x2acf8: vmov.f32 s0, s17 */
L2acfc: *(float *)(r5 + (8)) = s0; /* 0x2acfc: vstr s0, [r5, #8] */
    s1 = *(float *)(r5 + (0)); /* 0x2ad00: vldr s1, [r5] */
    s0 = (s1 - s0); /* 0x2ad04: vsub.f32 s0, s1, s0 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x2ad08: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2ad0c: vmrs APSR_nzcv, fpscr */
    ; /* 0x2ad10: itt lt */
    if (n != v) { s18 = *(float *)(r5 + (4)); } /* 0x2ad12: vldrlt s18, [r5, #4] */
    if (n != v) { s0 = s1; } /* 0x2ad16: vmovlt.f32 s0, s1 */
    if (n != v) { goto L2ad34; } /* 0x2ad1a: blt 0x2ad34 */
    s1 = (s16 - s0); /* 0x2ad1c: vsub.f32 s1, s16, s0 */
    s18 = (s1 * s19); /* 0x2ad20: vmul.f32 s18, s1, s19 */
    s1 = *(float *)(r5 + (4)); /* 0x2ad24: vldr s1, [r5, #4] */
    s18 = s18 + (s1 * s0); /* 0x2ad28: vmla.f32 s18, s1, s0 */
    *(float *)(r5 + (4)) = s18; /* 0x2ad2c: vstr s18, [r5, #4] */
    *(float *)(r5 + (0)) = s0; /* 0x2ad30: vstr s0, [r5] */
L2ad34: s0 = (s0 + s16); /* 0x2ad34: vadd.f32 s0, s0, s16 */
    *(float *)(r5 + (0)) = s0; /* 0x2ad38: vstr s0, [r5] */
    s1 = *(float *)(r5 + (32)); /* 0x2ad3c: vldr s1, [r5, #32] */
    s0 = s16; /* 0x2ad40: vmov.f32 s0, s16 */
    s0 = s0 + (s1 * s28); /* 0x2ad44: vmla.f32 s0, s1, s28 */
    r0 = to_bits(s0); /* 0x2ad48: vmov r0, s0 */
    r0 = round_positive(from_bits(r0)); /* 0x2ad4c: bl 0x2b364 */
    ;
    ; /* 0x2ad54: bl 0x2af38 */
    ; /* 0x2ad58: bl 0x2b088 */
    s0 = from_bits(r0); /* 0x2ad5c: vmov s0, r0 */
    s1 = (float)(int32_t)to_bits(s0); /* 0x2ad60: vcvt.f32.s32 s1, s0 */
    s0 = 2.000000e+00f; /* 0x2ad64: vmov.f32 s0, #2.000000e+00 */
    s0 = quantization_levels(s1); /* 0x2ad68: bl 0x29eec */
    s0 = (s0 - s16); /* 0x2ad6c: vsub.f32 s0, s0, s16 */
    s1 = __builtin_fabsf(s18); /* 0x2ad70: vabs.f32 s1, s18 */
    s20 = from_bits((uint32_t)truncate_signed(s0)); /* 0x2ad74: vcvt.s32.f32 s20, s0 */
    s0 = (float)(int32_t)to_bits(s20); /* 0x2ad78: vcvt.f32.s32 s0, s20 */
    s0 = (s1 * s0); /* 0x2ad7c: vmul.f32 s0, s1, s0 */
    r0 = to_bits(s0); /* 0x2ad80: vmov r0, s0 */
    r0 = round_positive(from_bits(r0)); /* 0x2ad84: bl 0x2b364 */
    ;
    ; /* 0x2ad8c: bl 0x2af38 */
    ; /* 0x2ad90: bl 0x2b088 */
    fn = (s18 < 0.0f); fz = (s18 == 0.0f); fv = (s18 != s18 || 0.0f != 0.0f); fc = !fn; /* 0x2ad94: vcmpe.f32 s18, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2ad98: vmrs APSR_nzcv, fpscr */
    s0 = from_bits(r0); /* 0x2ad9c: vmov s0, r0 */
    s1 = (float)(int32_t)to_bits(s20); /* 0x2ada0: vcvt.f32.s32 s1, s20 */
    s0 = (float)to_bits(s0); /* 0x2ada4: vcvt.f32.u32 s0, s0 */
    s2 = (s0 / s1); /* 0x2ada8: vdiv.f32 s2, s0, s1 */
    ; /* 0x2adac: ite ge */
    if (n == v) { r0 = 0x1; } /* 0x2adae: movge r0, #0x1 */
    if (n != v) { r0 = 0xffffffff; } /* 0x2adb0: movlt.w r0, #0xffffffff */
    s0 = from_bits(r0); /* 0x2adb4: vmov s0, r0 */
    r2 = (uintptr_t)((uint8_t *)state + 76); /* 0x2adb8: ldr r2, [pc, #0x138] */
    s0 = (float)(int32_t)to_bits(s0); /* 0x2adba: vcvt.f32.s32 s0, s0 */
    r12 = r2 - (0x18); /* 0x2adbe: sub.w r12, r2, #0x18 */
    r3 = r2 + (0xc); /* 0x2adc2: add.w r3, r2, #0xc */
    r10 = r2 - (0xc); /* 0x2adc6: sub.w r10, r2, #0xc */
    s2 = (s2 * s0); /* 0x2adca: vmul.f32 s2, s2, s0 */
    r0 = r2 + (0x30); /* 0x2adce: add.w r0, r2, #0x30 */
    r11 = r0 - (0x18); /* 0x2add2: sub.w r11, r0, #0x18 */
    *(float *)(r2 + (0)) = s2; /* 0x2add6: vstr s2, [r2] */
    s0 = *(float *)(r12 + (0)); /* 0x2adda: vldr s0, [r12] */
    s9 = *(float *)(r12 + (4)); /* 0x2adde: vldr s9, [r12, #4] */
    s4 = *(float *)(r2 + (4)); /* 0x2ade2: vldr s4, [r2, #4] */
    s1 = (s2 * s0); /* 0x2ade6: vmul.f32 s1, s2, s0 */
    s10 = *(float *)(r12 + (8)); /* 0x2adea: vldr s10, [r12, #8] */
    s8 = *(float *)(r2 + (8)); /* 0x2adee: vldr s8, [r2, #8] */
    s7 = *(float *)(r10 + (4)); /* 0x2adf2: vldr s7, [r10, #4] */
    s1 = s1 + (s4 * s9); /* 0x2adf6: vmla.f32 s1, s4, s9 */
    s3 = *(float *)(r3 + (4)); /* 0x2adfa: vldr s3, [r3, #4] */
    s0 = *(float *)(r3 + (8)); /* 0x2adfe: vldr s0, [r3, #8] */
    s6 = *(float *)(r10 + (8)); /* 0x2ae02: vldr s6, [r10, #8] */
    s5 = *(float *)(r10 + (0)); /* 0x2ae06: vldr s5, [r10] */
    r1 = r0 + (0xc); /* 0x2ae0a: add.w r1, r0, #0xc */
    s1 = s1 + (s8 * s10); /* 0x2ae0e: vmla.f32 s1, s8, s10 */
    lr = r0 - (0xc); /* 0x2ae12: sub.w lr, r0, #0xc */
    s1 = s1 - (s3 * s7); /* 0x2ae16: vmls.f32 s1, s3, s7 */
    s1 = s1 - (s0 * s6); /* 0x2ae1a: vmls.f32 s1, s0, s6 */
    s0 = (s1 / s5); /* 0x2ae1e: vdiv.f32 s0, s1, s5 */
    *(float *)(r3 + (0)) = s0; /* 0x2ae22: vstr s0, [r3] */
    *(float *)(r2 + (8)) = s4; /* 0x2ae26: vstr s4, [r2, #8] */
    *(float *)(r2 + (4)) = s2; /* 0x2ae2a: vstr s2, [r2, #4] */
    *(float *)(r3 + (8)) = s3; /* 0x2ae2e: vstr s3, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x2ae32: vstr s0, [r3, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x2ae36: vstr s0, [r0] */
    s1 = *(float *)(r11 + (0)); /* 0x2ae3a: vldr s1, [r11] */
    s10 = *(float *)(r11 + (4)); /* 0x2ae3e: vldr s10, [r11, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x2ae42: vldr s4, [r0, #4] */
    s1 = (s0 * s1); /* 0x2ae46: vmul.f32 s1, s0, s1 */
    s9 = *(float *)(r11 + (8)); /* 0x2ae4a: vldr s9, [r11, #8] */
    s8 = *(float *)(r0 + (8)); /* 0x2ae4e: vldr s8, [r0, #8] */
    s7 = *(float *)(lr + (4)); /* 0x2ae52: vldr s7, [lr, #4] */
    s1 = s1 + (s4 * s10); /* 0x2ae56: vmla.f32 s1, s4, s10 */
    s3 = *(float *)(r1 + (4)); /* 0x2ae5a: vldr s3, [r1, #4] */
    s2 = *(float *)(r1 + (8)); /* 0x2ae5e: vldr s2, [r1, #8] */
    s6 = *(float *)(lr + (8)); /* 0x2ae62: vldr s6, [lr, #8] */
    s5 = *(float *)(lr + (0)); /* 0x2ae66: vldr s5, [lr] */
    s1 = s1 + (s8 * s9); /* 0x2ae6a: vmla.f32 s1, s8, s9 */
    s1 = s1 - (s3 * s7); /* 0x2ae6e: vmls.f32 s1, s3, s7 */
    s1 = s1 - (s2 * s6); /* 0x2ae72: vmls.f32 s1, s2, s6 */
    s2 = (s1 / s5); /* 0x2ae76: vdiv.f32 s2, s1, s5 */
    *(float *)(r1 + (0)) = s2; /* 0x2ae7a: vstr s2, [r1] */
    *(float *)(r0 + (8)) = s4; /* 0x2ae7e: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x2ae82: vstr s0, [r0, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x2ae86: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x2ae8a: vstr s2, [r1, #4] */
    s1 = *(float *)(r5 + (16)); /* 0x2ae8e: vldr s1, [r5, #16] */
    s0 = (s16 - s1); /* 0x2ae92: vsub.f32 s0, s16, s1 */
    s0 = (s0 * s19); /* 0x2ae96: vmul.f32 s0, s0, s19 */
    s0 = s0 + (s2 * s1); /* 0x2ae9a: vmla.f32 s0, s2, s1 */
    *(float *)(r6 + (0)) = s0; /* 0x2ae9e: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x2aea2: vstr s0, [r6, #4] */
L2aea6: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x2aea6: adds r4, r4, #0x2 */
    flags_sub(r4, r7, &n, &z, &c, &v); /* 0x2aea8: cmp r4, r7 */
    if (n != v) { goto L2aba0; } /* 0x2aeaa: blt.w 0x2aba0 */
    goto L2aef8; /* 0x2aeae: b 0x2aef8 */
L2aef8: ; /* 0x2aef8: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x2aefc: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
