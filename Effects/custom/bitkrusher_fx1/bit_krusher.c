/* C transcription of BitKrusher. Stock FX1 SHA-256: 808fc57f86c45963c6a356ed6548b50e68c6157f843479307835261d371a44fb */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[64];

#include "quantize.h"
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
    ; /* 0x24484: push {r4, r5, r6, lr} */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x24486: ldr r1, [pc, #0x1ec] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x24488: ldr r4, [pc, #0x1ec] */
    ; /* 0x2448a: vpush {d8, d9, d10} */
    r12 = *(uint16_t *)(r0 + (0)); /* 0x2448e: ldrh.w r12, [r0] */
    s7 = 0x1.cccccc0000000p-1f; /* 0x24492: vldr s7, [pc, #488] */
    s5 = 0x1.99999a0000000p-1f; /* 0x24496: vldr s5, [pc, #488] */
    s4 = 1.000000e+00f; /* 0x2449a: vmov.f32 s4, #1.000000e+00 */
    s0 = 1.000000e+00f; /* 0x2449e: vmov.f32 s0, #1.000000e+00 */
    s1 = 2.000000e+00f; /* 0x244a2: vmov.f32 s1, #2.000000e+00 */
    s6 = 0x1.fc00000000000p+7f; /* 0x244a6: vldr s6, [pc, #476] */
    s2 = 0x0.0p+0f; /* 0x244aa: vldr s2, [pc, #476] */
    s3 = from_bits(r12); /* 0x244ae: vmov s3, r12 */
    s8 = *(float *)(r1 + (0)); /* 0x244b2: vldr s8, [r1] */
    r5 = (uintptr_t)((const uint8_t *)crush_curve + 0); /* 0x244b6: ldr r5, [pc, #0x1d8] */
    r3 = 0x0; z = (r3 == 0); n = ((int32_t)r3 < 0); /* 0x244b8: movs r3, #0x0 */
    s3 = (float)to_bits(s3); /* 0x244ba: vcvt.f32.u32 s3, s3 */
    r2 = (uintptr_t)((uint8_t *)state + 52); /* 0x244be: ldr r2, [pc, #0x1cc] */
    s3 = (s3 * s8); /* 0x244c0: vmul.f32 s3, s3, s8 */
    *(float *)(r4 + (16)) = s3; /* 0x244c4: vstr s3, [r4, #16] */
    r12 = *(uint16_t *)(r0 + (0x2)); /* 0x244c8: ldrh.w r12, [r0, #0x2] */
    r12 = r5 + (((uint32_t)r12 << 2)); /* 0x244cc: add.w r12, r5, r12, lsl #2 */
    s3 = *(float *)(r12 + (0)); /* 0x244d0: vldr s3, [r12] */
    s3 = (s3 * s7); /* 0x244d4: vmul.f32 s3, s3, s7 */
    *(float *)(r4 + (24)) = s3; /* 0x244d8: vstr s3, [r4, #24] */
    r12 = *(uint16_t *)(r0 + (0x4)); /* 0x244dc: ldrh.w r12, [r0, #0x4] */
    s1 = s1 + (s3 * s6); /* 0x244e0: vmla.f32 s1, s3, s6 */
    s3 = from_bits(r12); /* 0x244e4: vmov s3, r12 */
    s6 = s8; /* 0x244e8: vmov.f32 s6, s8 */
    s3 = (float)to_bits(s3); /* 0x244ec: vcvt.f32.u32 s3, s3 */
    s1 = from_bits((uint32_t)truncate_signed(s1)); /* 0x244f0: vcvt.s32.f32 s1, s1 */
    s3 = (s3 * s8); /* 0x244f4: vmul.f32 s3, s3, s8 */
    s4 = s4 - (s3 * s5); /* 0x244f8: vmls.f32 s4, s3, s5 */
    s3 = (float)(int32_t)to_bits(s1); /* 0x244fc: vcvt.f32.s32 s3, s1 */
    *(float *)(r4 + (32)) = s4; /* 0x24500: vstr s4, [r4, #32] */
    r12 = *(uint16_t *)(r0 + (0x6)); /* 0x24504: ldrh.w r12, [r0, #0x6] */
    s1 = from_bits(r12); /* 0x24508: vmov s1, r12 */
    s1 = (float)to_bits(s1); /* 0x2450c: vcvt.f32.u32 s1, s1 */
    s0 = s0 - (s1 * s6); /* 0x24510: vmls.f32 s0, s1, s6 */
    *(float *)(r4 + (40)) = s0; /* 0x24514: vstr s0, [r4, #40] */
    r0 = *(uint16_t *)(r0 + (0x8)); /* 0x24518: ldrh r0, [r0, #0x8] */
    s1 = from_bits(r0); /* 0x2451a: vmov s1, r0 */
    s1 = (float)to_bits(s1); /* 0x2451e: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s6); /* 0x24522: vmul.f32 s1, s1, s6 */
    *(float *)(r4 + (48)) = s1; /* 0x24526: vstr s1, [r4, #48] */
    *(float *)(r4 + (0)) = s2; /* 0x2452a: vstr s2, [r4] */
    *(float *)(r4 + (4)) = s2; /* 0x2452e: vstr s2, [r4, #4] */
    *(float *)(r4 + (8)) = s3; /* 0x24532: vstr s3, [r4, #8] */
    *(AliasWord *)(r2 + (0x18)) = r3; /* 0x24536: str r3, [r2, #0x18] */
    *(AliasWord *)(r2 + (0x1c)) = r3; /* 0x24538: str r3, [r2, #0x1c] */
    *(AliasWord *)(r2 + (0x20)) = r3; /* 0x2453a: str r3, [r2, #0x20] */
    *(AliasWord *)(r2 + (0x24)) = r3; /* 0x2453c: str r3, [r2, #0x24] */
    *(AliasWord *)(r2 + (0x28)) = r3; /* 0x2453e: str r3, [r2, #0x28] */
    *(AliasWord *)(r2 + (0x2c)) = r3; /* 0x24540: str r3, [r2, #0x2c] */
    *(AliasWord *)(r2 + (0x48)) = r3; /* 0x24542: str r3, [r2, #0x48] */
    *(AliasWord *)(r2 + (0x4c)) = r3; /* 0x24544: str r3, [r2, #0x4c] */
    *(AliasWord *)(r2 + (0x50)) = r3; /* 0x24546: str r3, [r2, #0x50] */
    *(AliasWord *)(r2 + (0x54)) = r3; /* 0x24548: str r3, [r2, #0x54] */
    *(AliasWord *)(r2 + (0x58)) = r3; /* 0x2454a: str r3, [r2, #0x58] */
    s2 = 0x1.1940000000000p+12f; /* 0x2454c: vldr s2, [pc, #324] */
    s1 = 0x1.f400000000000p+8f; /* 0x24550: vldr s1, [pc, #324] */
    s19 = 0x1.5888000000000p+15f; /* 0x24554: vldr s19, [pc, #324] */
    s17 = 0x1.921fb60000000p+2f; /* 0x24558: vldr s17, [pc, #324] */
    s1 = s1 + (s0 * s2); /* 0x2455c: vmla.f32 s1, s0, s2 */
    *(AliasWord *)(r2 + (0x5c)) = r3; /* 0x24560: str r3, [r2, #0x5c] */
    s0 = (s1 / s19); /* 0x24562: vdiv.f32 s0, s1, s19 */
    s21 = (s0 * s17); /* 0x24566: vmul.f32 s21, s0, s17 */
    s0 = s21; /* 0x2456a: vmov.f32 s0, s21 */
    s0 = stock_lfo(s0, false); /* 0x2456e: bl 0x24150 */
    s20 = 0x1.69fbe80000000p+0f; /* 0x24572: vldr s20, [pc, #304] */
    s16 = (s0 / s20); /* 0x24576: vdiv.f32 s16, s0, s20 */
    s0 = s21; /* 0x2457a: vmov.f32 s0, s21 */
    s0 = stock_lfo(s0, true); /* 0x2457e: bl 0x2399c */
    s1 = 1.000000e+00f; /* 0x24582: vmov.f32 s1, #1.000000e+00 */
    s18 = 5.000000e-01f; /* 0x24586: vmov.f32 s18, #5.000000e-01 */
    s0 = (s1 - s0); /* 0x2458a: vsub.f32 s0, s1, s0 */
    r5 = (uintptr_t)((uint8_t *)state + 52); /* 0x2458e: ldr r5, [pc, #0xfc] */
    s0 = (s0 * s18); /* 0x24590: vmul.f32 s0, s0, s18 */
    *(float *)(r5 + (0)) = s0; /* 0x24594: vstr s0, [r5] */
    s0 = s21; /* 0x24598: vmov.f32 s0, s21 */
    s0 = stock_lfo(s0, true); /* 0x2459c: bl 0x2399c */
    s2 = 1.000000e+00f; /* 0x245a0: vmov.f32 s2, #1.000000e+00 */
    s1 = 1.000000e+00f; /* 0x245a4: vmov.f32 s1, #1.000000e+00 */
    s0 = (s2 - s0); /* 0x245a8: vsub.f32 s0, s2, s0 */
    s1 = (s16 + s1); /* 0x245ac: vadd.f32 s1, s16, s1 */
    r6 = r5 + (0xc); /* 0x245b0: add.w r6, r5, #0xc */
    *(float *)(r5 + (4)) = s0; /* 0x245b4: vstr s0, [r5, #4] */
    s0 = *(float *)(r5 + (0)); /* 0x245b8: vldr s0, [r5] */
    *(float *)(r5 + (8)) = s0; /* 0x245bc: vstr s0, [r5, #8] */
    *(float *)(r6 + (0)) = s1; /* 0x245c0: vstr s1, [r6] */
    s0 = s21; /* 0x245c4: vmov.f32 s0, s21 */
    s0 = stock_lfo(s0, true); /* 0x245c8: bl 0x2399c */
    s21 = -2.000000e+00f; /* 0x245cc: vmov.f32 s21, #-2.000000e+00 */
    s1 = 1.000000e+00f; /* 0x245d0: vmov.f32 s1, #1.000000e+00 */
    s0 = (s0 * s21); /* 0x245d4: vmul.f32 s0, s0, s21 */
    s1 = (s1 - s16); /* 0x245d8: vsub.f32 s1, s1, s16 */
    *(float *)(r6 + (4)) = s0; /* 0x245dc: vstr s0, [r6, #4] */
    *(float *)(r6 + (8)) = s1; /* 0x245e0: vstr s1, [r6, #8] */
    s1 = 0x1.2c00000000000p+8f; /* 0x245e4: vldr s1, [pc, #192] */
    s0 = 0x1.9000000000000p+7f; /* 0x245e8: vldr s0, [pc, #192] */
    s2 = *(float *)(r4 + (48)); /* 0x245ec: vldr s2, [r4, #48] */
    s0 = s0 + (s2 * s1); /* 0x245f0: vmla.f32 s0, s2, s1 */
    s1 = (s0 / s19); /* 0x245f4: vdiv.f32 s1, s0, s19 */
    s17 = (s1 * s17); /* 0x245f8: vmul.f32 s17, s1, s17 */
    s0 = s17; /* 0x245fc: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, false); /* 0x24600: bl 0x24150 */
    s16 = (s0 / s20); /* 0x24604: vdiv.f32 s16, s0, s20 */
    s0 = s17; /* 0x24608: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x2460c: bl 0x2399c */
    s1 = 1.000000e+00f; /* 0x24610: vmov.f32 s1, #1.000000e+00 */
    r4 = r5 + (0x30); /* 0x24614: add.w r4, r5, #0x30 */
    s0 = (s0 + s1); /* 0x24618: vadd.f32 s0, s0, s1 */
    s0 = (s0 * s18); /* 0x2461c: vmul.f32 s0, s0, s18 */
    *(float *)(r4 + (0)) = s0; /* 0x24620: vstr s0, [r4] */
    s0 = s17; /* 0x24624: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x24628: bl 0x2399c */
    s2 = -1.000000e+00f; /* 0x2462c: vmov.f32 s2, #-1.000000e+00 */
    s1 = 1.000000e+00f; /* 0x24630: vmov.f32 s1, #1.000000e+00 */
    s0 = (s2 - s0); /* 0x24634: vsub.f32 s0, s2, s0 */
    s1 = (s16 + s1); /* 0x24638: vadd.f32 s1, s16, s1 */
    r5 = r4 + (0xc); /* 0x2463c: add.w r5, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x24640: vstr s0, [r4, #4] */
    s0 = *(float *)(r4 + (0)); /* 0x24644: vldr s0, [r4] */
    *(float *)(r4 + (8)) = s0; /* 0x24648: vstr s0, [r4, #8] */
    *(float *)(r5 + (0)) = s1; /* 0x2464c: vstr s1, [r5] */
    s0 = s17; /* 0x24650: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x24654: bl 0x2399c */
    s1 = 1.000000e+00f; /* 0x24658: vmov.f32 s1, #1.000000e+00 */
    s0 = (s0 * s21); /* 0x2465c: vmul.f32 s0, s0, s21 */
    s1 = (s1 - s16); /* 0x24660: vsub.f32 s1, s1, s16 */
    *(float *)(r5 + (4)) = s0; /* 0x24664: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x24668: vstr s1, [r5, #8] */
    ; /* 0x2466c: vpop {d8, d9, d10} */
    return; /* 0x24670: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x246b0: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x246b4: ldr r5, [pc, #0x3fc] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x246b6: subs r7, r1, #0x0 */
    r8 = r0; /* 0x246b8: mov r8, r0 */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x246ba: ldr r0, [pc, #0x3f4] */
    ; /* 0x246bc: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x246c0: ldrh r1, [r2] */
    s4 = 0x1.cccccc0000000p-1f; /* 0x246c2: vldr s4, [pc, #1012] */
    s16 = 1.000000e+00f; /* 0x246c6: vmov.f32 s16, #1.000000e+00 */
    s5 = 0x1.99999a0000000p-1f; /* 0x246ca: vldr s5, [pc, #1008] */
    s3 = 2.000000e+00f; /* 0x246ce: vmov.f32 s3, #2.000000e+00 */
    s6 = 0x1.fc00000000000p+7f; /* 0x246d2: vldr s6, [pc, #1004] */
    s0 = from_bits(r1); /* 0x246d6: vmov s0, r1 */
    s1 = *(float *)(r0 + (0)); /* 0x246da: vldr s1, [r0] */
    r9 = (uintptr_t)on;
    r4 = 0x0; /* 0x246e2: mov.w r4, #0x0 */
    s0 = (float)to_bits(s0); /* 0x246e6: vcvt.f32.u32 s0, s0 */
    s2 = s16; /* 0x246ea: vmov.f32 s2, s16 */
    s1 = (s0 * s1); /* 0x246ee: vmul.f32 s1, s0, s1 */
    *(float *)(r5 + (12)) = s1; /* 0x246f2: vstr s1, [r5, #12] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x246f6: ldrh r1, [r2, #0x2] */
    r3 = (uintptr_t)((const uint8_t *)crush_curve + 0); /* 0x246f8: ldr r3, [pc, #0x3c8] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x246fa: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x246fe: vldr s0, [r1] */
    s0 = (s0 * s4); /* 0x24702: vmul.f32 s0, s0, s4 */
    *(float *)(r5 + (20)) = s0; /* 0x24706: vstr s0, [r5, #20] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x2470a: ldrh r1, [r2, #0x4] */
    s7 = *(float *)(r0 + (0)); /* 0x2470c: vldr s7, [r0] */
    s4 = from_bits(r1); /* 0x24710: vmov s4, r1 */
    s3 = s3 + (s0 * s6); /* 0x24714: vmla.f32 s3, s0, s6 */
    s4 = (float)to_bits(s4); /* 0x24718: vcvt.f32.u32 s4, s4 */
    s7 = (s4 * s7); /* 0x2471c: vmul.f32 s7, s4, s7 */
    s4 = s16; /* 0x24720: vmov.f32 s4, s16 */
    s4 = s4 - (s7 * s5); /* 0x24724: vmls.f32 s4, s7, s5 */
    *(float *)(r5 + (28)) = s4; /* 0x24728: vstr s4, [r5, #28] */
    r1 = *(uint16_t *)(r2 + (0x6)); /* 0x2472c: ldrh r1, [r2, #0x6] */
    s7 = *(float *)(r0 + (0)); /* 0x2472e: vldr s7, [r0] */
    s5 = from_bits(r1); /* 0x24732: vmov s5, r1 */
    s5 = (float)to_bits(s5); /* 0x24736: vcvt.f32.u32 s5, s5 */
    s2 = s2 - (s5 * s7); /* 0x2473a: vmls.f32 s2, s5, s7 */
    *(float *)(r5 + (36)) = s2; /* 0x2473e: vstr s2, [r5, #36] */
    r1 = *(uint16_t *)(r2 + (0x8)); /* 0x24742: ldrh r1, [r2, #0x8] */
    s2 = from_bits(r1); /* 0x24744: vmov s2, r1 */
    s2 = (float)to_bits(s2); /* 0x24748: vcvt.f32.u32 s2, s2 */
    s2 = (s2 * s7); /* 0x2474c: vmul.f32 s2, s2, s7 */
    *(float *)(r5 + (44)) = s2; /* 0x24750: vstr s2, [r5, #44] */
    *(float *)(r5 + (32)) = s4; /* 0x24754: vstr s4, [r5, #32] */
    *(float *)(r5 + (24)) = s0; /* 0x24758: vstr s0, [r5, #24] */
    s0 = from_bits((uint32_t)truncate_signed(s3)); /* 0x2475c: vcvt.s32.f32 s0, s3 */
    *(float *)(r5 + (16)) = s1; /* 0x24760: vstr s1, [r5, #16] */
    s18 = (float)(int32_t)to_bits(s0); /* 0x24764: vcvt.f32.s32 s18, s0 */
    ; /* 0x24768: itt le */
    ; /* 0x2476a: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x2476e: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s30 = 0x1.f400000000000p+8f; /* 0x24772: vldr s30, [pc, #852] */
    s21 = 0x1.5888000000000p+15f; /* 0x24776: vldr s21, [pc, #852] */
    s24 = 0x1.921fb60000000p+2f; /* 0x2477a: vldr s24, [pc, #852] */
    s25 = 0x1.69fbe80000000p+0f; /* 0x2477e: vldr s25, [pc, #852] */
    s26 = 5.000000e-01f; /* 0x24782: vmov.f32 s26, #5.000000e-01 */
    s27 = -2.000000e+00f; /* 0x24786: vmov.f32 s27, #-2.000000e+00 */
    s31 = 0x1.2c00000000000p+8f; /* 0x2478a: vldr s31, [pc, #844] */
    s29 = 1.500000e+01f; /* 0x2478e: vmov.f32 s29, #1.500000e+01 */
    ;
    s28 = 4.000000e+00f; /* 0x24796: vmov.f32 s28, #4.000000e+00 */
    ; /* 0x2479a: nop  */
L2479c: r0 = *(uint8_t *)(r9 + (0)); /* 0x2479c: ldrb.w r0, [r9] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x247a0: cmp r0, #0x0 */
    if (z) { goto L24b18; } /* 0x247a2: beq.w 0x24b18 */
    s1 = *(float *)(r5 + (40)); /* 0x247a6: vldr s1, [r5, #40] */
    s0 = *(float *)(r5 + (36)); /* 0x247aa: vldr s0, [r5, #36] */
    r6 = r8 + (((uint32_t)r4 << 2)); /* 0x247ae: add.w r6, r8, r4, lsl #2 */
    s17 = *(float *)(r6 + (0)); /* 0x247b2: vldr s17, [r6] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x247b6: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x247ba: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24838; } /* 0x247be: beq 0x24838 */
    s1 = s30; /* 0x247c0: vmov.f32 s1, s30 */
    s2 = 0x1.1940000000000p+12f; /* 0x247c4: vldr s2, [pc, #800] */
    *(float *)(r5 + (40)) = s0; /* 0x247c8: vstr s0, [r5, #40] */
    s1 = s1 + (s0 * s2); /* 0x247cc: vmla.f32 s1, s0, s2 */
    s0 = (s1 / s21); /* 0x247d0: vdiv.f32 s0, s1, s21 */
    s20 = (s0 * s24); /* 0x247d4: vmul.f32 s20, s0, s24 */
    s0 = s20; /* 0x247d8: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, false); /* 0x247dc: bl 0x24150 */
    s19 = (s0 / s25); /* 0x247e0: vdiv.f32 s19, s0, s25 */
    s0 = s20; /* 0x247e4: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, true); /* 0x247e8: bl 0x2399c */
    s0 = (s16 - s0); /* 0x247ec: vsub.f32 s0, s16, s0 */
    r10 = (uintptr_t)((uint8_t *)state + 52); /* 0x247f0: ldr.w r10, [pc, #0x2f8] */
    s0 = (s0 * s26); /* 0x247f4: vmul.f32 s0, s0, s26 */
    *(float *)(r10 + (0)) = s0; /* 0x247f8: vstr s0, [r10] */
    s0 = s20; /* 0x247fc: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, true); /* 0x24800: bl 0x2399c */
    s0 = (s16 - s0); /* 0x24804: vsub.f32 s0, s16, s0 */
    s1 = (s19 + s16); /* 0x24808: vadd.f32 s1, s19, s16 */
    r11 = r10 + (0xc); /* 0x2480c: add.w r11, r10, #0xc */
    *(float *)(r10 + (4)) = s0; /* 0x24810: vstr s0, [r10, #4] */
    s0 = *(float *)(r10 + (0)); /* 0x24814: vldr s0, [r10] */
    *(float *)(r10 + (8)) = s0; /* 0x24818: vstr s0, [r10, #8] */
    *(float *)(r11 + (0)) = s1; /* 0x2481c: vstr s1, [r11] */
    s0 = s20; /* 0x24820: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, true); /* 0x24824: bl 0x2399c */
    s0 = (s0 * s27); /* 0x24828: vmul.f32 s0, s0, s27 */
    s1 = (s16 - s19); /* 0x2482c: vsub.f32 s1, s16, s19 */
    *(float *)(r11 + (4)) = s0; /* 0x24830: vstr s0, [r11, #4] */
    *(float *)(r11 + (8)) = s1; /* 0x24834: vstr s1, [r11, #8] */
L24838: s1 = *(float *)(r5 + (48)); /* 0x24838: vldr s1, [r5, #48] */
    s0 = *(float *)(r5 + (44)); /* 0x2483c: vldr s0, [r5, #44] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24840: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24844: vmrs APSR_nzcv, fpscr */
    if (z) { goto L248c2; } /* 0x24848: beq 0x248c2 */
    *(float *)(r5 + (48)) = s0; /* 0x2484a: vstr s0, [r5, #48] */
    s1 = 0x1.9000000000000p+7f; /* 0x2484e: vldr s1, [pc, #672] */
    s1 = s1 + (s0 * s31); /* 0x24852: vmla.f32 s1, s0, s31 */
    s0 = (s1 / s21); /* 0x24856: vdiv.f32 s0, s1, s21 */
    s20 = (s0 * s24); /* 0x2485a: vmul.f32 s20, s0, s24 */
    s0 = s20; /* 0x2485e: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, false); /* 0x24862: bl 0x24150 */
    s19 = (s0 / s25); /* 0x24866: vdiv.f32 s19, s0, s25 */
    s0 = s20; /* 0x2486a: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, true); /* 0x2486e: bl 0x2399c */
    s0 = (s0 + s16); /* 0x24872: vadd.f32 s0, s0, s16 */
    r10 = (uintptr_t)((uint8_t *)state + 100); /* 0x24876: ldr.w r10, [pc, #0x27c] */
    s0 = (s0 * s26); /* 0x2487a: vmul.f32 s0, s0, s26 */
    *(float *)(r10 + (0)) = s0; /* 0x2487e: vstr s0, [r10] */
    s0 = s20; /* 0x24882: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, true); /* 0x24886: bl 0x2399c */
    s1 = -1.000000e+00f; /* 0x2488a: vmov.f32 s1, #-1.000000e+00 */
    r11 = r10 + (0xc); /* 0x2488e: add.w r11, r10, #0xc */
    s0 = (s1 - s0); /* 0x24892: vsub.f32 s0, s1, s0 */
    s1 = (s19 + s16); /* 0x24896: vadd.f32 s1, s19, s16 */
    *(float *)(r10 + (4)) = s0; /* 0x2489a: vstr s0, [r10, #4] */
    s0 = *(float *)(r10 + (0)); /* 0x2489e: vldr s0, [r10] */
    *(float *)(r10 + (8)) = s0; /* 0x248a2: vstr s0, [r10, #8] */
    *(float *)(r11 + (0)) = s1; /* 0x248a6: vstr s1, [r11] */
    s0 = s20; /* 0x248aa: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, true); /* 0x248ae: bl 0x2399c */
    s0 = (s0 * s27); /* 0x248b2: vmul.f32 s0, s0, s27 */
    s1 = (s16 - s19); /* 0x248b6: vsub.f32 s1, s16, s19 */
    *(float *)(r11 + (4)) = s0; /* 0x248ba: vstr s0, [r11, #4] */
    *(float *)(r11 + (8)) = s1; /* 0x248be: vstr s1, [r11, #8] */
L248c2: s0 = *(float *)(r5 + (8)); /* 0x248c2: vldr s0, [r5, #8] */
    fn = (s0 < s18); fz = (s0 == s18); fv = (s0 != s0 || s18 != s18); fc = !fn; /* 0x248c6: vcmp.f32 s0, s18 */
    n = fn; z = fz; c = fc; v = fv; /* 0x248ca: vmrs APSR_nzcv, fpscr */
    if (z) { goto L248f8; } /* 0x248ce: beq 0x248f8 */
    fn = (s18 < s0); fz = (s18 == s0); fv = (s18 != s18 || s0 != s0); fc = !fn; /* 0x248d0: vcmpe.f32 s18, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x248d4: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L248ea; } /* 0x248d8: ble 0x248ea */
    s0 = (s0 + s16); /* 0x248da: vadd.f32 s0, s0, s16 */
    fn = (s0 < s18); fz = (s0 == s18); fv = (s0 != s0 || s18 != s18); fc = !fn; /* 0x248de: vcmpe.f32 s0, s18 */
    n = fn; z = fz; c = fc; v = fv; /* 0x248e2: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L248fc; } /* 0x248e6: ble 0x248fc */
    goto L248f8; /* 0x248e8: b 0x248f8 */
L248ea: s0 = (s0 - s16); /* 0x248ea: vsub.f32 s0, s0, s16 */
    fn = (s0 < s18); fz = (s0 == s18); fv = (s0 != s0 || s18 != s18); fc = !fn; /* 0x248ee: vcmpe.f32 s0, s18 */
    n = fn; z = fz; c = fc; v = fv; /* 0x248f2: vmrs APSR_nzcv, fpscr */
    if (c) { goto L248fc; } /* 0x248f6: bhs 0x248fc */
L248f8: s0 = s18; /* 0x248f8: vmov.f32 s0, s18 */
L248fc: *(float *)(r5 + (8)) = s0; /* 0x248fc: vstr s0, [r5, #8] */
    s1 = *(float *)(r5 + (0)); /* 0x24900: vldr s1, [r5] */
    s0 = (s1 - s0); /* 0x24904: vsub.f32 s0, s1, s0 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x24908: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2490c: vmrs APSR_nzcv, fpscr */
    ; /* 0x24910: itt lt */
    if (n != v) { s19 = *(float *)(r5 + (4)); } /* 0x24912: vldrlt s19, [r5, #4] */
    if (n != v) { s0 = s1; } /* 0x24916: vmovlt.f32 s0, s1 */
    if (n != v) { goto L24934; } /* 0x2491a: blt 0x24934 */
    s1 = (s16 - s0); /* 0x2491c: vsub.f32 s1, s16, s0 */
    s19 = (s1 * s17); /* 0x24920: vmul.f32 s19, s1, s17 */
    s1 = *(float *)(r5 + (4)); /* 0x24924: vldr s1, [r5, #4] */
    s19 = s19 + (s1 * s0); /* 0x24928: vmla.f32 s19, s1, s0 */
    *(float *)(r5 + (4)) = s19; /* 0x2492c: vstr s19, [r5, #4] */
    *(float *)(r5 + (0)) = s0; /* 0x24930: vstr s0, [r5] */
L24934: s0 = (s0 + s16); /* 0x24934: vadd.f32 s0, s0, s16 */
    *(float *)(r5 + (0)) = s0; /* 0x24938: vstr s0, [r5] */
    s1 = *(float *)(r5 + (32)); /* 0x2493c: vldr s1, [r5, #32] */
    s0 = s16; /* 0x24940: vmov.f32 s0, s16 */
    s0 = s0 + (s1 * s29); /* 0x24944: vmla.f32 s0, s1, s29 */
    r0 = to_bits(s0); /* 0x24948: vmov r0, s0 */
    r0 = round_positive(from_bits(r0)); /* 0x2494c: bl 0x24f8c */
    ;
    ; /* 0x24954: bl 0x24b60 */
    ; /* 0x24958: bl 0x24cb0 */
    s0 = from_bits(r0); /* 0x2495c: vmov s0, r0 */
    s1 = (float)(int32_t)to_bits(s0); /* 0x24960: vcvt.f32.s32 s1, s0 */
    s0 = 2.000000e+00f; /* 0x24964: vmov.f32 s0, #2.000000e+00 */
    s0 = quantization_levels(s1); /* 0x24968: bl 0x23aec */
    s0 = (s0 - s16); /* 0x2496c: vsub.f32 s0, s0, s16 */
    s1 = __builtin_fabsf(s19); /* 0x24970: vabs.f32 s1, s19 */
    s20 = from_bits((uint32_t)truncate_signed(s0)); /* 0x24974: vcvt.s32.f32 s20, s0 */
    s0 = (float)(int32_t)to_bits(s20); /* 0x24978: vcvt.f32.s32 s0, s20 */
    s0 = (s1 * s0); /* 0x2497c: vmul.f32 s0, s1, s0 */
    r0 = to_bits(s0); /* 0x24980: vmov r0, s0 */
    r0 = round_positive(from_bits(r0)); /* 0x24984: bl 0x24f8c */
    ;
    ; /* 0x2498c: bl 0x24b60 */
    ; /* 0x24990: bl 0x24cb0 */
    fn = (s19 < 0.0f); fz = (s19 == 0.0f); fv = (s19 != s19 || 0.0f != 0.0f); fc = !fn; /* 0x24994: vcmpe.f32 s19, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24998: vmrs APSR_nzcv, fpscr */
    s0 = from_bits(r0); /* 0x2499c: vmov s0, r0 */
    s1 = (float)(int32_t)to_bits(s20); /* 0x249a0: vcvt.f32.s32 s1, s20 */
    s0 = (float)to_bits(s0); /* 0x249a4: vcvt.f32.u32 s0, s0 */
    s2 = (s0 / s1); /* 0x249a8: vdiv.f32 s2, s0, s1 */
    ; /* 0x249ac: ite ge */
    if (n == v) { r0 = 0x1; } /* 0x249ae: movge r0, #0x1 */
    if (n != v) { r0 = 0xffffffff; } /* 0x249b0: movlt.w r0, #0xffffffff */
    s0 = from_bits(r0); /* 0x249b4: vmov s0, r0 */
    r2 = (uintptr_t)((uint8_t *)state + 76); /* 0x249b8: ldr r2, [pc, #0x13c] */
    s0 = (float)(int32_t)to_bits(s0); /* 0x249ba: vcvt.f32.s32 s0, s0 */
    r12 = r2 - (0x18); /* 0x249be: sub.w r12, r2, #0x18 */
    r3 = r2 + (0xc); /* 0x249c2: add.w r3, r2, #0xc */
    r10 = r2 - (0xc); /* 0x249c6: sub.w r10, r2, #0xc */
    s2 = (s2 * s0); /* 0x249ca: vmul.f32 s2, s2, s0 */
    r0 = r2 + (0x30); /* 0x249ce: add.w r0, r2, #0x30 */
    r11 = r0 - (0x18); /* 0x249d2: sub.w r11, r0, #0x18 */
    *(float *)(r2 + (0)) = s2; /* 0x249d6: vstr s2, [r2] */
    s0 = *(float *)(r12 + (0)); /* 0x249da: vldr s0, [r12] */
    s11 = *(float *)(r12 + (4)); /* 0x249de: vldr s11, [r12, #4] */
    s4 = *(float *)(r2 + (4)); /* 0x249e2: vldr s4, [r2, #4] */
    s1 = (s2 * s0); /* 0x249e6: vmul.f32 s1, s2, s0 */
    s10 = *(float *)(r12 + (8)); /* 0x249ea: vldr s10, [r12, #8] */
    s9 = *(float *)(r2 + (8)); /* 0x249ee: vldr s9, [r2, #8] */
    s8 = *(float *)(r10 + (4)); /* 0x249f2: vldr s8, [r10, #4] */
    s1 = s1 + (s4 * s11); /* 0x249f6: vmla.f32 s1, s4, s11 */
    s3 = *(float *)(r3 + (4)); /* 0x249fa: vldr s3, [r3, #4] */
    s6 = *(float *)(r3 + (8)); /* 0x249fe: vldr s6, [r3, #8] */
    s7 = *(float *)(r10 + (8)); /* 0x24a02: vldr s7, [r10, #8] */
    s5 = *(float *)(r10 + (0)); /* 0x24a06: vldr s5, [r10] */
    r1 = r0 + (0xc); /* 0x24a0a: add.w r1, r0, #0xc */
    s1 = s1 + (s9 * s10); /* 0x24a0e: vmla.f32 s1, s9, s10 */
    lr = r0 - (0xc); /* 0x24a12: sub.w lr, r0, #0xc */
    s1 = s1 - (s3 * s8); /* 0x24a16: vmls.f32 s1, s3, s8 */
    s1 = s1 - (s6 * s7); /* 0x24a1a: vmls.f32 s1, s6, s7 */
    s0 = (s1 / s5); /* 0x24a1e: vdiv.f32 s0, s1, s5 */
    *(float *)(r3 + (0)) = s0; /* 0x24a22: vstr s0, [r3] */
    *(float *)(r2 + (8)) = s4; /* 0x24a26: vstr s4, [r2, #8] */
    *(float *)(r2 + (4)) = s2; /* 0x24a2a: vstr s2, [r2, #4] */
    *(float *)(r3 + (8)) = s3; /* 0x24a2e: vstr s3, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x24a32: vstr s0, [r3, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x24a36: vstr s0, [r0] */
    s2 = *(float *)(r11 + (0)); /* 0x24a3a: vldr s2, [r11] */
    s10 = *(float *)(r11 + (4)); /* 0x24a3e: vldr s10, [r11, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x24a42: vldr s3, [r0, #4] */
    s2 = (s0 * s2); /* 0x24a46: vmul.f32 s2, s0, s2 */
    s9 = *(float *)(r11 + (8)); /* 0x24a4a: vldr s9, [r11, #8] */
    s8 = *(float *)(r0 + (8)); /* 0x24a4e: vldr s8, [r0, #8] */
    s7 = *(float *)(lr + (4)); /* 0x24a52: vldr s7, [lr, #4] */
    s2 = s2 + (s3 * s10); /* 0x24a56: vmla.f32 s2, s3, s10 */
    s4 = *(float *)(r1 + (4)); /* 0x24a5a: vldr s4, [r1, #4] */
    s1 = *(float *)(r1 + (8)); /* 0x24a5e: vldr s1, [r1, #8] */
    s6 = *(float *)(lr + (8)); /* 0x24a62: vldr s6, [lr, #8] */
    s5 = *(float *)(lr + (0)); /* 0x24a66: vldr s5, [lr] */
    s2 = s2 + (s8 * s9); /* 0x24a6a: vmla.f32 s2, s8, s9 */
    s2 = s2 - (s4 * s7); /* 0x24a6e: vmls.f32 s2, s4, s7 */
    s2 = s2 - (s1 * s6); /* 0x24a72: vmls.f32 s2, s1, s6 */
    s1 = (s2 / s5); /* 0x24a76: vdiv.f32 s1, s2, s5 */
    *(float *)(r1 + (0)) = s1; /* 0x24a7a: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x24a7e: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x24a82: vstr s0, [r0, #4] */
    *(float *)(r1 + (8)) = s4; /* 0x24a86: vstr s4, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x24a8a: vstr s1, [r1, #4] */
    s0 = *(float *)(r5 + (16)); /* 0x24a8e: vldr s0, [r5, #16] */
    r0 = to_bits(s0); /* 0x24a92: vmov r0, s0 */
    flags_sub(r0, 0x3f000000, &n, &z, &c, &v); /* 0x24a96: cmp.w r0, #0x3f000000 */
    if (n == v) { goto L24afc; } /* 0x24a9a: bge 0x24afc */
    s0 = (s0 * s0); /* 0x24a9c: vmul.f32 s0, s0, s0 */
    s2 = (s0 * s28); /* 0x24aa0: vmul.f32 s2, s0, s28 */
    s0 = s17; /* 0x24aa4: vmov.f32 s0, s17 */
    s0 = s0 + (s1 * s2); /* 0x24aa8: vmla.f32 s0, s1, s2 */
    goto L24b10; /* 0x24aac: b 0x24b10 */
L24afc: s0 = (s16 - s0); /* 0x24afc: vsub.f32 s0, s16, s0 */
    s0 = (s0 * s0); /* 0x24b00: vmul.f32 s0, s0, s0 */
    s2 = (s0 * s28); /* 0x24b04: vmul.f32 s2, s0, s28 */
    s0 = s1; /* 0x24b08: vmov.f32 s0, s1 */
    s0 = s0 + (s17 * s2); /* 0x24b0c: vmla.f32 s0, s17, s2 */
L24b10: *(float *)(r6 + (0)) = s0; /* 0x24b10: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x24b14: vstr s0, [r6, #4] */
L24b18: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x24b18: adds r4, r4, #0x2 */
    flags_sub(r4, r7, &n, &z, &c, &v); /* 0x24b1a: cmp r4, r7 */
    if (n != v) { goto L2479c; } /* 0x24b1c: blt.w 0x2479c */
    ; /* 0x24b20: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x24b24: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
