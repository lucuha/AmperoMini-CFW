/* C transcription of ClassicPS. Stock FX1 SHA-256: e3ea91848fec9a525914181e2769bb4ebcc9c880c19c8d5de4125b764290d69a */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[256];

#include "tracker.h"
static const float knob_curve[] = {
    0x1.0101020000000p-8f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x245b0: push.w {r4, r5, r6, r7, r8, r9, r10, lr} */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x245b4: ldr r1, [pc, #0x2e0] */
    r5 = 0x0; z = (r5 == 0); n = ((int32_t)r5 < 0); /* 0x245b6: movs r5, #0x0 */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x245b8: ldr r4, [pc, #0x2e0] */
    r6 = (uintptr_t)((uint8_t *)state + 160); /* 0x245ba: ldr r6, [pc, #0x2e4] */
    r7 = r6 + (0x18); /* 0x245bc: add.w r7, r6, #0x18 */
    ; /* 0x245c0: vpush {d8, d9, d10} */
    s16 = 1.000000e+00f; /* 0x245c4: vmov.f32 s16, #1.000000e+00 */
    r2 = *(uint16_t *)(r0 + (0x6)); /* 0x245c8: ldrh r2, [r0, #0x6] */
    s1 = *(float *)(r1 + (0)); /* 0x245ca: vldr s1, [r1] */
    s0 = from_bits(r2); /* 0x245ce: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x245d2: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x245d6: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (28)) = s0; /* 0x245da: vstr s0, [r4, #28] */
    *(float *)(r4 + (24)) = s0; /* 0x245de: vstr s0, [r4, #24] */
    r2 = *(uint16_t *)(r0 + (0x2)); /* 0x245e2: ldrh r2, [r0, #0x2] */
    s0 = from_bits(r2); /* 0x245e4: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x245e8: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x245ec: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (4)) = s0; /* 0x245f0: vstr s0, [r4, #4] */
    *(float *)(r4 + (0)) = s0; /* 0x245f4: vstr s0, [r4] */
    r2 = *(uint16_t *)(r0 + (0)); /* 0x245f8: ldrh r2, [r0] */
    r3 = r6 + (((intptr_t)(int32_t)((uint32_t)r2 << 2))); /* 0x245fa: add.w r3, r6, r2, lsl #2 */
    r2 = r7 + (((intptr_t)(int32_t)((uint32_t)r2 << 2))); /* 0x245fe: add.w r2, r7, r2, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x24602: vldr s0, [r3] */
    *(float *)(r4 + (8)) = s0; /* 0x24606: vstr s0, [r4, #8] */
    s0 = *(float *)(r2 + (0)); /* 0x2460a: vldr s0, [r2] */
    *(float *)(r4 + (12)) = s0; /* 0x2460e: vstr s0, [r4, #12] */
    r0 = *(uint16_t *)(r0 + (0x4)); /* 0x24612: ldrh r0, [r0, #0x4] */
    s0 = from_bits(r0); /* 0x24614: vmov s0, r0 */
    s2 = (float)to_bits(s0); /* 0x24618: vcvt.f32.u32 s2, s0 */
    s0 = 0x1.5888000000000p+15f; /* 0x2461c: vldr s0, [pc, #644] */
    r8 = r6; /* 0x24620: mov r8, r6 */
    s1 = (s2 * s1); /* 0x24622: vmul.f32 s1, s2, s1 */
    *(float *)(r4 + (20)) = s1; /* 0x24626: vstr s1, [r4, #20] */
    *(float *)(r4 + (16)) = s1; /* 0x2462a: vstr s1, [r4, #16] */
    *(float *)(r4 + (32)) = s16; /* 0x2462e: vstr s16, [r4, #32] */
    *(float *)(r4 + (36)) = s0; /* 0x24632: vstr s0, [r4, #36] */
    *(ClassicWord *)(r8 + (0x48)) = r5; /* 0x24636: str.w r5, [r8, #0x48] */
    *(ClassicWord *)(r8 + (0x4c)) = r5; /* 0x2463a: str.w r5, [r8, #0x4c] */
    *(ClassicWord *)(r8 + (0x50)) = r5; /* 0x2463e: str.w r5, [r8, #0x50] */
    *(ClassicWord *)(r8 + (0x54)) = r5; /* 0x24642: str.w r5, [r8, #0x54] */
    *(ClassicWord *)(r8 + (0x58)) = r5; /* 0x24646: str.w r5, [r8, #0x58] */
    *(ClassicWord *)(r8 + (0x5c)) = r5; /* 0x2464a: str.w r5, [r8, #0x5c] */
    *(ClassicWord *)(r8 + (0x60)) = r5; /* 0x2464e: str.w r5, [r8, #0x60] */
    *(ClassicWord *)(r8 + (0x64)) = r5; /* 0x24652: str.w r5, [r8, #0x64] */
    *(ClassicWord *)(r8 + (0x68)) = r5; /* 0x24656: str.w r5, [r8, #0x68] */
    *(ClassicWord *)(r8 + (0x6c)) = r5; /* 0x2465a: str.w r5, [r8, #0x6c] */
    *(ClassicWord *)(r8 + (0x70)) = r5; /* 0x2465e: str.w r5, [r8, #0x70] */
    *(ClassicWord *)(r8 + (0x74)) = r5; /* 0x24662: str.w r5, [r8, #0x74] */
    *(ClassicWord *)(r8 + (0x78)) = r5; /* 0x24666: str.w r5, [r8, #0x78] */
    *(ClassicWord *)(r8 + (0x7c)) = r5; /* 0x2466a: str.w r5, [r8, #0x7c] */
    *(ClassicWord *)(r8 + (0x80)) = r5; /* 0x2466e: str.w r5, [r8, #0x80] */
    *(ClassicWord *)(r8 + (0x84)) = r5; /* 0x24672: str.w r5, [r8, #0x84] */
    *(ClassicWord *)(r8 + (0x88)) = r5; /* 0x24676: str.w r5, [r8, #0x88] */
    *(ClassicWord *)(r8 + (0x8c)) = r5; /* 0x2467a: str.w r5, [r8, #0x8c] */
    *(ClassicWord *)(r8 + (0xa8)) = r5; /* 0x2467e: str.w r5, [r8, #0xa8] */
    *(ClassicWord *)(r8 + (0xac)) = r5; /* 0x24682: str.w r5, [r8, #0xac] */
    *(ClassicWord *)(r8 + (0xb0)) = r5; /* 0x24686: str.w r5, [r8, #0xb0] */
    *(ClassicWord *)(r8 + (0xb4)) = r5; /* 0x2468a: str.w r5, [r8, #0xb4] */
    *(ClassicWord *)(r8 + (0xb8)) = r5; /* 0x2468e: str.w r5, [r8, #0xb8] */
    s19 = 0x1.757dee0000000p-9f; /* 0x24692: vldr s19, [pc, #532] */
    *(ClassicWord *)(r8 + (0xbc)) = r5; /* 0x24696: str.w r5, [r8, #0xbc] */
    s0 = s19; /* 0x2469a: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, false); /* 0x2469e: bl 0x2427c */
    s1 = 0x1.69fbe80000000p+0f; /* 0x246a2: vldr s1, [pc, #520] */
    s18 = (s0 / s1); /* 0x246a6: vdiv.f32 s18, s0, s1 */
    s0 = (s18 + s16); /* 0x246aa: vadd.f32 s0, s18, s16 */
    s17 = (s16 / s0); /* 0x246ae: vdiv.f32 s17, s16, s0 */
    s0 = s19; /* 0x246b2: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, true); /* 0x246b6: bl 0x23ac8 */
    s2 = -1.000000e+00f; /* 0x246ba: vmov.f32 s2, #-1.000000e+00 */
    s4 = (s0 + s16); /* 0x246be: vadd.f32 s4, s0, s16 */
    s19 = -2.000000e+00f; /* 0x246c2: vmov.f32 s19, #-2.000000e+00 */
    s1 = 5.000000e-01f; /* 0x246c6: vmov.f32 s1, #5.000000e-01 */
    s2 = (s2 - s0); /* 0x246ca: vsub.f32 s2, s2, s0 */
    s0 = (s0 * s19); /* 0x246ce: vmul.f32 s0, s0, s19 */
    s1 = (s4 * s1); /* 0x246d2: vmul.f32 s1, s4, s1 */
    r0 = r6 + (0x9c); /* 0x246d6: add.w r0, r6, #0x9c */
    s2 = (s2 * s17); /* 0x246da: vmul.f32 s2, s2, s17 */
    s4 = (s0 * s17); /* 0x246de: vmul.f32 s4, s0, s17 */
    s0 = (s1 * s17); /* 0x246e2: vmul.f32 s0, s1, s17 */
    s3 = (s16 - s18); /* 0x246e6: vsub.f32 s3, s16, s18 */
    *(float *)(r0 + (0)) = s0; /* 0x246ea: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s2; /* 0x246ee: vstr s2, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x246f2: vstr s0, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x246f6: subs r0, #0xc */
    s3 = (s3 * s17); /* 0x246f8: vmul.f32 s3, s3, s17 */
    *(float *)(r0 + (0)) = s4; /* 0x246fc: vstr s4, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x24700: vstr s3, [r0, #4] */
    s20 = 0x1.9136460000000p+1f; /* 0x24704: vldr s20, [pc, #424] */
    s0 = s20; /* 0x24708: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, false); /* 0x2470c: bl 0x2427c */
    s1 = 0x1.69fbe80000000p+0f; /* 0x24710: vldr s1, [pc, #408] */
    s18 = (s0 / s1); /* 0x24714: vdiv.f32 s18, s0, s1 */
    s0 = (s18 + s16); /* 0x24718: vadd.f32 s0, s18, s16 */
    s17 = (s16 / s0); /* 0x2471c: vdiv.f32 s17, s16, s0 */
    s0 = s20; /* 0x24720: vmov.f32 s0, s20 */
    s0 = stock_lfo(s0, true); /* 0x24724: bl 0x23ac8 */
    s1 = (s16 - s0); /* 0x24728: vsub.f32 s1, s16, s0 */
    s2 = 5.000000e-01f; /* 0x2472c: vmov.f32 s2, #5.000000e-01 */
    s0 = (s0 * s19); /* 0x24730: vmul.f32 s0, s0, s19 */
    s3 = (s16 - s18); /* 0x24734: vsub.f32 s3, s16, s18 */
    s4 = (s1 * s2); /* 0x24738: vmul.f32 s4, s1, s2 */
    s1 = (s1 * s17); /* 0x2473c: vmul.f32 s1, s1, s17 */
    s2 = (s0 * s17); /* 0x24740: vmul.f32 s2, s0, s17 */
    r0 = r6 + (0x3c); /* 0x24744: add.w r0, r6, #0x3c */
    s0 = (s4 * s17); /* 0x24748: vmul.f32 s0, s4, s17 */
    s3 = (s3 * s17); /* 0x2474c: vmul.f32 s3, s3, s17 */
    r1 = r0 - (0xc); /* 0x24750: sub.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s0; /* 0x24754: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x24758: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x2475c: vstr s0, [r0, #8] */
    *(float *)(r1 + (0)) = s2; /* 0x24760: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x24764: vstr s3, [r1, #4] */
    *(float *)(r4 + (40)) = s16; /* 0x24768: vstr s16, [r4, #40] */
    r0 = 0x100; /* 0x2476c: mov.w r0, #0x100 */
    s1 = 0x1.47ae140000000p-8f; /* 0x24770: vldr s1, [pc, #320] */
    *(ClassicWord *)(r4 + (0x2c)) = r0; /* 0x24774: str r0, [r4, #0x2c] */
    r0 = 0xea0; /* 0x24776: mov.w r0, #0xea0 */
    s0 = *(float *)(r4 + (36)); /* 0x2477a: vldr s0, [r4, #36] */
    s0 = (s0 * s1); /* 0x2477e: vmul.f32 s0, s0, s1 */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x24782: vcvt.s32.f32 s0, s0 */
    r9 = to_bits(s0); /* 0x24786: vmov r9, s0 */
    *(ClassicWord *)(r4 + (0x44)) = r9; /* 0x2478a: str.w r9, [r4, #0x44] */
    r1 = 0xea0 - (r9); /* 0x2478e: rsb.w r1, r9, #0xea0 */
    *(ClassicWord *)(r4 + (0x30)) = r0; /* 0x24792: str r0, [r4, #0x30] */
    s0 = from_bits(r1); /* 0x24794: vmov s0, r1 */
    r1 = 0xc8; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x24798: movs r1, #0xc8 */
    r0 = r6 + (0xc0); /* 0x2479a: add.w r0, r6, #0xc0 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x2479e: vcvt.f32.s32 s0, s0 */
    *(float *)(r4 + (52)) = s0; /* 0x247a2: vstr s0, [r4, #52] */
    memset((void*)r0, 0, r1); /* 0x247a6: bl 0x2392c */
    *(ClassicWord *)(r4 + (0x98)) = r5; /* 0x247aa: str.w r5, [r4, #0x98] */
    r0 = 0x1e; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x247ae: movs r0, #0x1e */
    *(ClassicWord *)(r4 + (0x9c)) = r5; /* 0x247b0: str.w r5, [r4, #0x9c] */
    r1 = 0x3e80; /* 0x247b4: mov.w r1, #0x3e80 */
    s0 = 0x0.0p+0f; /* 0x247b8: vldr s0, [pc, #252] */
    *(ClassicWord *)(r4 + (0x4c)) = r5; /* 0x247bc: str r5, [r4, #0x4c] */
    *(ClassicWord *)(r4 + (0x50)) = r5; /* 0x247be: str r5, [r4, #0x50] */
    s2 = 0x0.0p+0f; /* 0x247c0: vldr s2, [pc, #244] */
    *(float *)(r4 + (84)) = s0; /* 0x247c4: vstr s0, [r4, #84] */
    *(float *)(r4 + (88)) = s2; /* 0x247c8: vstr s2, [r4, #88] */
    s1 = 0x0.0p+0f; /* 0x247cc: vldr s1, [pc, #232] */
    *(ClassicWord *)(r4 + (0x38)) = r5; /* 0x247d0: str r5, [r4, #0x38] */
    *(float *)(r4 + (60)) = s1; /* 0x247d2: vstr s1, [r4, #60] */
    s0 = from_bits(r9); /* 0x247d6: vmov s0, r9 */
    *(ClassicWord *)(r8 + (0x188)) = r5; /* 0x247da: str.w r5, [r8, #0x188] */
    *(ClassicWord *)(r8 + (0x18c)) = r5; /* 0x247de: str.w r5, [r8, #0x18c] */
    *(ClassicWord *)(r8 + (0x190)) = r5; /* 0x247e2: str.w r5, [r8, #0x190] */
    s2 = (float)(int32_t)to_bits(s0); /* 0x247e6: vcvt.f32.s32 s2, s0 */
    *(ClassicWord *)(r4 + (0x48)) = r5; /* 0x247ea: str r5, [r4, #0x48] */
    s0 = 0x0.0p+0f; /* 0x247ec: vldr s0, [pc, #200] */
    *(ClassicWord *)(r4 + (0x40)) = r0; /* 0x247f0: str r0, [r4, #0x40] */
    s1 = 0x0.0p+0f; /* 0x247f2: vldr s1, [pc, #196] */
    *(float *)(r4 + (92)) = s0; /* 0x247f6: vstr s0, [r4, #92] */
    *(ClassicWord *)(r4 + (0x60)) = r5; /* 0x247fa: str r5, [r4, #0x60] */
    *(float *)(r4 + (100)) = s1; /* 0x247fc: vstr s1, [r4, #100] */
    r0 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x24800: ldr r0, [pc, #0xb8] */
    *(float *)(r4 + (104)) = s2; /* 0x24802: vstr s2, [r4, #104] */
    memset((void*)r0, 0, r1); /* 0x24806: bl 0x2392c */
    s0 = 0x1.9000000000000p+6f; /* 0x2480a: vldr s0, [pc, #180] */
    *(ClassicWord *)(r4 + (0x6c)) = r5; /* 0x2480e: str r5, [r4, #0x6c] */
    r1 = 0x190; /* 0x24810: mov.w r1, #0x190 */
    *(float *)(r4 + (112)) = s0; /* 0x24814: vstr s0, [r4, #112] */
    r0 = r6 + (0x194); /* 0x24818: add.w r0, r6, #0x194 */
    memset((void*)r0, 0, r1); /* 0x2481c: bl 0x2392c */
    *(ClassicWord *)(r4 + (0x74)) = r5; /* 0x24820: str r5, [r4, #0x74] */
    *(ClassicWord *)(r4 + (0x78)) = r5; /* 0x24822: str r5, [r4, #0x78] */
    *(ClassicWord *)(r4 + (0x7c)) = r5; /* 0x24824: str r5, [r4, #0x7c] */
    *(ClassicWord *)(r4 + (0x80)) = r5; /* 0x24826: str.w r5, [r4, #0x80] */
    *(ClassicWord *)(r4 + (0x84)) = r5; /* 0x2482a: str.w r5, [r4, #0x84] */
    *(ClassicWord *)(r4 + (0x88)) = r5; /* 0x2482e: str.w r5, [r4, #0x88] */
    *(ClassicWord *)(r4 + (0x8c)) = r5; /* 0x24832: str.w r5, [r4, #0x8c] */
    s4 = 0x0.0p+0f; /* 0x24836: vldr s4, [pc, #128] */
    *(ClassicWord *)(r4 + (0x90)) = r5; /* 0x2483a: str.w r5, [r4, #0x90] */
    s5 = 0x0.0p+0f; /* 0x2483e: vldr s5, [pc, #120] */
    *(ClassicWord *)(r4 + (0x94)) = r5; /* 0x24842: str.w r5, [r4, #0x94] */
    s6 = 0x0.0p+0f; /* 0x24846: vldr s6, [pc, #112] */
    *(float *)(r6 + (0)) = s4; /* 0x2484a: vstr s4, [r6] */
    s7 = 0x0.0p+0f; /* 0x2484e: vldr s7, [pc, #104] */
    *(float *)(r6 + (4)) = s5; /* 0x24852: vstr s5, [r6, #4] */
    *(float *)(r6 + (8)) = s6; /* 0x24856: vstr s6, [r6, #8] */
    s2 = -1.200000e+01f; /* 0x2485a: vmov.f32 s2, #-1.200000e+01 */
    *(float *)(r6 + (12)) = s7; /* 0x2485e: vstr s7, [r6, #12] */
    s0 = -2.400000e+01f; /* 0x24862: vmov.f32 s0, #-2.400000e+01 */
    *(float *)(r6 + (16)) = s2; /* 0x24866: vstr s2, [r6, #16] */
    *(float *)(r6 + (20)) = s0; /* 0x2486a: vstr s0, [r6, #20] */
    *(float *)(r7 + (0)) = s0; /* 0x2486e: vstr s0, [r7] */
    s1 = 1.200000e+01f; /* 0x24872: vmov.f32 s1, #1.200000e+01 */
    *(float *)(r7 + (4)) = s2; /* 0x24876: vstr s2, [r7, #4] */
    s3 = 2.400000e+01f; /* 0x2487a: vmov.f32 s3, #2.400000e+01 */
    *(float *)(r7 + (8)) = s1; /* 0x2487e: vstr s1, [r7, #8] */
    *(float *)(r7 + (12)) = s3; /* 0x24882: vstr s3, [r7, #12] */
    *(float *)(r7 + (16)) = s1; /* 0x24886: vstr s1, [r7, #16] */
    *(float *)(r7 + (20)) = s3; /* 0x2488a: vstr s3, [r7, #20] */
    ; /* 0x2488e: vpop {d8, d9, d10} */
    return; /* 0x24892: pop.w {r4, r5, r6, r7, r8, r9, r10, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x248c4: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r12 = (uintptr_t)((uint8_t *)state + 160); /* 0x248c8: ldr.w r12, [pc, #0x404] */
    r5 = r1; /* 0x248cc: mov r5, r1 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x248ce: ldr r0, [pc, #0x3f8] */
    r4 = 0x1; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x248d0: movs r4, #0x1 */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x248d2: ldr r1, [pc, #0x3f8] */
    ; /* 0x248d4: vpush {d8, d9, d10, d11, d12, d13, d14} */
    r3 = *(uint16_t *)(r2 + (0)); /* 0x248d8: ldrh r3, [r2] */
    r12 = r12 + (((intptr_t)(int32_t)((uint32_t)r3 << 2))); /* 0x248da: add.w r12, r12, r3, lsl #2 */
    r6 = (uintptr_t)((uint8_t *)state + 184); /* 0x248de: ldr r6, [pc, #0x3f4] */
    r9 = (uintptr_t)on;
    s3 = *(float *)(r12 + (0)); /* 0x248e4: vldr s3, [r12] */
    r3 = r6 + (((intptr_t)(int32_t)((uint32_t)r3 << 2))); /* 0x248e8: add.w r3, r6, r3, lsl #2 */
    *(float *)(r0 + (8)) = s3; /* 0x248ec: vstr s3, [r0, #8] */
    s5 = *(float *)(r3 + (0)); /* 0x248f0: vldr s5, [r3] */
    s4 = from_bits(r5); /* 0x248f4: vmov s4, r5 */
    *(float *)(r0 + (12)) = s5; /* 0x248f8: vstr s5, [r0, #12] */
    r3 = *(uint16_t *)(r2 + (0x2)); /* 0x248fc: ldrh r3, [r2, #0x2] */
    s1 = *(float *)(r1 + (0)); /* 0x248fe: vldr s1, [r1] */
    s0 = from_bits(r3); /* 0x24902: vmov s0, r3 */
    s2 = s1; /* 0x24906: vmov.f32 s2, s1 */
    s0 = (float)to_bits(s0); /* 0x2490a: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x2490e: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (0)) = s0; /* 0x24912: vstr s0, [r0] */
    r3 = *(uint16_t *)(r2 + (0x4)); /* 0x24916: ldrh r3, [r2, #0x4] */
    s0 = from_bits(r3); /* 0x24918: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x2491c: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x24920: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (16)) = s0; /* 0x24924: vstr s0, [r0, #16] */
    r2 = *(uint16_t *)(r2 + (0x6)); /* 0x24928: ldrh r2, [r2, #0x6] */
    s1 = from_bits(r2); /* 0x2492a: vmov s1, r2 */
    s1 = (float)to_bits(s1); /* 0x2492e: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s2); /* 0x24932: vmul.f32 s1, s1, s2 */
    *(float *)(r0 + (24)) = s1; /* 0x24936: vstr s1, [r0, #24] */
    *(ClassicWord *)(r0 + (0x4c)) = r4; /* 0x2493a: str r4, [r0, #0x4c] */
    s6 = 0x1.0624de0000000p-10f; /* 0x2493c: vldr s6, [pc, #920] */
    s4 = (float)to_bits(s4); /* 0x24940: vcvt.f32.u32 s4, s4 */
    *(ClassicWord *)(r0 + (0x50)) = r4; /* 0x24944: str r4, [r0, #0x50] */
    s2 = *(float *)(r0 + (28)); /* 0x24946: vldr s2, [r0, #28] */
    s4 = (s4 * s6); /* 0x2494a: vmul.f32 s4, s4, s6 */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x2494e: vcmp.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24952: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24980; } /* 0x24956: beq 0x24980 */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x24958: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2495c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24972; } /* 0x24960: ble 0x24972 */
    s2 = (s2 + s4); /* 0x24962: vadd.f32 s2, s2, s4 */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x24966: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2496a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24984; } /* 0x2496e: ble 0x24984 */
    goto L24980; /* 0x24970: b 0x24980 */
L24972: s2 = (s2 - s4); /* 0x24972: vsub.f32 s2, s2, s4 */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x24976: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2497a: vmrs APSR_nzcv, fpscr */
    if (c) { goto L24984; } /* 0x2497e: bhs 0x24984 */
L24980: s2 = s1; /* 0x24980: vmov.f32 s2, s1 */
L24984: *(float *)(r0 + (28)) = s2; /* 0x24984: vstr s2, [r0, #28] */
    s2 = from_bits(r5); /* 0x24988: vmov s2, r5 */
    s1 = *(float *)(r0 + (20)); /* 0x2498c: vldr s1, [r0, #20] */
    s2 = (float)to_bits(s2); /* 0x24990: vcvt.f32.u32 s2, s2 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24994: vcmp.f32 s1, s0 */
    s2 = (s2 * s6); /* 0x24998: vmul.f32 s2, s2, s6 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2499c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L249ca; } /* 0x249a0: beq 0x249ca */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x249a2: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x249a6: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L249bc; } /* 0x249aa: ble 0x249bc */
    s1 = (s1 + s2); /* 0x249ac: vadd.f32 s1, s1, s2 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x249b0: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x249b4: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L249ce; } /* 0x249b8: ble 0x249ce */
    goto L249ca; /* 0x249ba: b 0x249ca */
L249bc: s1 = (s1 - s2); /* 0x249bc: vsub.f32 s1, s1, s2 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x249c0: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x249c4: vmrs APSR_nzcv, fpscr */
    if (c) { goto L249ce; } /* 0x249c8: bhs 0x249ce */
L249ca: s1 = s0; /* 0x249ca: vmov.f32 s1, s0 */
L249ce: r6 = (uintptr_t)((uint8_t *)state + 0); /* 0x249ce: ldr r6, [pc, #0x2f8] */
    s0 = (s5 - s3); /* 0x249d0: vsub.f32 s0, s5, s3 */
    *(float *)(r6 + (20)) = s1; /* 0x249d4: vstr s1, [r6, #20] */
    s1 = *(float *)(r6 + (4)); /* 0x249d8: vldr s1, [r6, #4] */
    s3 = s3 + (s1 * s0); /* 0x249dc: vmla.f32 s3, s1, s0 */
    s0 = 1.200000e+01f; /* 0x249e0: vmov.f32 s0, #1.200000e+01 */
    s1 = (s3 / s0); /* 0x249e4: vdiv.f32 s1, s3, s0 */
    s0 = 2.000000e+00f; /* 0x249e8: vmov.f32 s0, #2.000000e+00 */
    s0 = stock_exp2_sixteenths(s1 * 16.0f, 0.0f); /* 0x249ec: bl 0x23c18 */
    s16 = s0; /* 0x249f0: vmov.f32 s16, s0 */
    s22 = 0x1.921fb60000000p+2f; /* 0x249f4: vldr s22, [pc, #740] */
    s0 = *(float *)(r6 + (40)); /* 0x249f8: vldr s0, [r6, #40] */
    s20 = 5.000000e-01f; /* 0x249fc: vmov.f32 s20, #5.000000e-01 */
    s18 = 1.000000e+00f; /* 0x24a00: vmov.f32 s18, #1.000000e+00 */
    fn = (s16 < s0); fz = (s16 == s0); fv = (s16 != s16 || s0 != s0); fc = !fn; /* 0x24a04: vcmp.f32 s16, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24a08: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24a98; } /* 0x24a0c: beq 0x24a98 */
    s2 = 0x1.0020c40000000p+1f; /* 0x24a0e: vldr s2, [pc, #720] */
    s0 = *(float *)(r6 + (36)); /* 0x24a12: vldr s0, [r6, #36] */
    r1 = 0x46abe000u; /* 0x24a16: ldr r1, [pc, #0x2cc] */
    s1 = (s0 / s2); /* 0x24a18: vdiv.f32 s1, s0, s2 */
    s0 = (s1 / s16); /* 0x24a1c: vdiv.f32 s0, s1, s16 */
    r0 = to_bits(s0); /* 0x24a20: vmov r0, s0 */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x24a24: cmp r0, r1 */
    if (!z && n == v) { goto L251a4; } /* 0x24a26: bgt.w 0x251a4 */
L24a2a: s1 = 0x1.7c6f8c0000000p-16f; /* 0x24a2a: vldr s1, [pc, #700] */
    s0 = (s0 * s1); /* 0x24a2e: vmul.f32 s0, s0, s1 */
    s21 = (s0 * s22); /* 0x24a32: vmul.f32 s21, s0, s22 */
    s0 = s21; /* 0x24a36: vmov.f32 s0, s21 */
    s0 = stock_lfo(s0, false); /* 0x24a3a: bl 0x2427c */
    s1 = 0x1.69fbe80000000p+0f; /* 0x24a3e: vldr s1, [pc, #684] */
    s17 = (s0 / s1); /* 0x24a42: vdiv.f32 s17, s0, s1 */
    s0 = (s17 + s18); /* 0x24a46: vadd.f32 s0, s17, s18 */
    s19 = (s18 / s0); /* 0x24a4a: vdiv.f32 s19, s18, s0 */
    s0 = s21; /* 0x24a4e: vmov.f32 s0, s21 */
    s0 = stock_lfo(s0, true); /* 0x24a52: bl 0x23ac8 */
    s1 = (s18 - s0); /* 0x24a56: vsub.f32 s1, s18, s0 */
    s2 = -2.000000e+00f; /* 0x24a5a: vmov.f32 s2, #-2.000000e+00 */
    r0 = (uintptr_t)((uint8_t *)state + 220); /* 0x24a5e: ldr r0, [pc, #0x290] */
    s0 = (s0 * s2); /* 0x24a60: vmul.f32 s0, s0, s2 */
    s2 = (s1 * s20); /* 0x24a64: vmul.f32 s2, s1, s20 */
    s3 = (s18 - s17); /* 0x24a68: vsub.f32 s3, s18, s17 */
    s1 = (s1 * s19); /* 0x24a6c: vmul.f32 s1, s1, s19 */
    s4 = (s0 * s19); /* 0x24a70: vmul.f32 s4, s0, s19 */
    s0 = (s2 * s19); /* 0x24a74: vmul.f32 s0, s2, s19 */
    s3 = (s3 * s19); /* 0x24a78: vmul.f32 s3, s3, s19 */
    r1 = r0 - (0xc); /* 0x24a7c: sub.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s0; /* 0x24a80: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x24a84: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x24a88: vstr s0, [r0, #8] */
    *(float *)(r1 + (0)) = s4; /* 0x24a8c: vstr s4, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x24a90: vstr s3, [r1, #4] */
    *(float *)(r6 + (40)) = s16; /* 0x24a94: vstr s16, [r6, #40] */
L24a98: flags_sub(r5, 0x0, &n, &z, &c, &v); /* 0x24a98: cmp r5, #0x0 */
    r7 = 0x0; /* 0x24a9a: mov.w r7, #0x0 */
    ; /* 0x24a9e: ittt le */
    ; /* 0x24aa0: vpople {d8, d9, d10, d11, d12, d13, d14} */
    if (z || n != v) { return; } /* 0x24aa6: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s0 = 0x1.0000000000000p+8f; /* 0x24aaa: vldr s0, [pc, #584] */
    r6 = (uintptr_t)((uint8_t *)state + 268); /* 0x24aae: ldr r6, [pc, #0x248] */
    s24 = 3.000000e+00f; /* 0x24ab0: vmov.f32 s24, #3.000000e+00 */
    s19 = (s16 * s0); /* 0x24ab4: vmul.f32 s19, s16, s0 */
    s23 = 0x1.a36e2e0000000p-14f; /* 0x24ab8: vldr s23, [pc, #576] */
    s25 = 0x1.9000000000000p+6f; /* 0x24abc: vldr s25, [pc, #576] */
    s21 = 4.000000e+00f; /* 0x24ac0: vmov.f32 s21, #4.000000e+00 */
L24ac4: r0 = *(uint8_t *)(r9 + (0)); /* 0x24ac4: ldrb.w r0, [r9] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x24ac8: cmp r0, #0x0 */
    if (z) { goto L25192; } /* 0x24aca: beq.w 0x25192 */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x24ace: ldr r4, [pc, #0x1f8] */
    s0 = *(float *)(r4 + (4)); /* 0x24ad0: vldr s0, [r4, #4] */
    s1 = *(float *)(r4 + (0)); /* 0x24ad4: vldr s1, [r4] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24ad8: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24adc: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24b0e; } /* 0x24ae0: beq 0x24b0e */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24ae2: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24ae6: vmrs APSR_nzcv, fpscr */
    s2 = 0x1.47ae140000000p-7f; /* 0x24aea: vldr s2, [pc, #536] */
    if (z || n != v) { goto L24b00; } /* 0x24aee: ble 0x24b00 */
    s0 = (s0 + s2); /* 0x24af0: vadd.f32 s0, s0, s2 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24af4: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24af8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24b12; } /* 0x24afc: ble 0x24b12 */
    goto L24b0e; /* 0x24afe: b 0x24b0e */
L24b00: s0 = (s0 - s2); /* 0x24b00: vsub.f32 s0, s0, s2 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24b04: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24b08: vmrs APSR_nzcv, fpscr */
    if (c) { goto L24b12; } /* 0x24b0c: bhs 0x24b12 */
L24b0e: s0 = s1; /* 0x24b0e: vmov.f32 s0, s1 */
L24b12: r1 = (uintptr_t)((uint8_t *)state + 328); /* 0x24b12: ldr r1, [pc, #0x1f4] */
    r0 = (uintptr_t)data;
    *(float *)(r4 + (4)) = s0; /* 0x24b16: vstr s0, [r4, #4] */
    r8 = r0 + (((intptr_t)(int32_t)((uint32_t)r7 << 2))); /* 0x24b1a: add.w r8, r0, r7, lsl #2 */
    r0 = r1 - (0x60); /* 0x24b1e: sub.w r0, r1, #0x60 */
    r12 = r1 - (0xc); /* 0x24b22: sub.w r12, r1, #0xc */
    r2 = r1 + (0xc); /* 0x24b26: add.w r2, r1, #0xc */
    r10 = r1 - (0x18); /* 0x24b2a: sub.w r10, r1, #0x18 */
    r3 = r0 - (0xc); /* 0x24b2e: sub.w r3, r0, #0xc */
    r11 = r0 - (0x18); /* 0x24b32: sub.w r11, r0, #0x18 */
    s26 = 0x0.0p+0f; /* 0x24b36: vldr s26, [pc, #468] */
    s17 = *(float *)(r8 + (0)); /* 0x24b3a: vldr s17, [r8] */
    *(float *)(r1 + (0)) = s17; /* 0x24b3e: vstr s17, [r1] */
    s0 = *(float *)(r12 + (0)); /* 0x24b42: vldr s0, [r12] */
    s4 = *(float *)(r12 + (4)); /* 0x24b46: vldr s4, [r12, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x24b4a: vldr s2, [r1, #4] */
    s0 = (s17 * s0); /* 0x24b4e: vmul.f32 s0, s17, s0 */
    s3 = *(float *)(r12 + (8)); /* 0x24b52: vldr s3, [r12, #8] */
    s8 = *(float *)(r1 + (8)); /* 0x24b56: vldr s8, [r1, #8] */
    s7 = *(float *)(r10 + (0)); /* 0x24b5a: vldr s7, [r10] */
    s0 = s0 + (s2 * s4); /* 0x24b5e: vmla.f32 s0, s2, s4 */
    s1 = *(float *)(r2 + (4)); /* 0x24b62: vldr s1, [r2, #4] */
    s6 = *(float *)(r10 + (4)); /* 0x24b66: vldr s6, [r10, #4] */
    s5 = *(float *)(r2 + (8)); /* 0x24b6a: vldr s5, [r2, #8] */
    s0 = s0 + (s8 * s3); /* 0x24b6e: vmla.f32 s0, s8, s3 */
    s0 = s0 - (s1 * s7); /* 0x24b72: vmls.f32 s0, s1, s7 */
    s0 = s0 - (s5 * s6); /* 0x24b76: vmls.f32 s0, s5, s6 */
    *(float *)(r2 + (0)) = s0; /* 0x24b7a: vstr s0, [r2] */
    *(float *)(r1 + (8)) = s2; /* 0x24b7e: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s17; /* 0x24b82: vstr s17, [r1, #4] */
    *(float *)(r2 + (8)) = s1; /* 0x24b86: vstr s1, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x24b8a: vstr s0, [r2, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x24b8e: vstr s0, [r0] */
    s2 = *(float *)(r3 + (0)); /* 0x24b92: vldr s2, [r3] */
    s4 = *(float *)(r3 + (4)); /* 0x24b96: vldr s4, [r3, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x24b9a: vldr s3, [r0, #4] */
    s2 = (s0 * s2); /* 0x24b9e: vmul.f32 s2, s0, s2 */
    s7 = *(float *)(r3 + (8)); /* 0x24ba2: vldr s7, [r3, #8] */
    s6 = *(float *)(r0 + (8)); /* 0x24ba6: vldr s6, [r0, #8] */
    s5 = *(float *)(r11 + (0)); /* 0x24baa: vldr s5, [r11] */
    s2 = s2 + (s3 * s4); /* 0x24bae: vmla.f32 s2, s3, s4 */
    s1 = *(float *)(r6 + (4)); /* 0x24bb2: vldr s1, [r6, #4] */
    s9 = *(float *)(r11 + (4)); /* 0x24bb6: vldr s9, [r11, #4] */
    s8 = *(float *)(r6 + (8)); /* 0x24bba: vldr s8, [r6, #8] */
    s2 = s2 + (s6 * s7); /* 0x24bbe: vmla.f32 s2, s6, s7 */
    s2 = s2 - (s1 * s5); /* 0x24bc2: vmls.f32 s2, s1, s5 */
    s2 = s2 - (s8 * s9); /* 0x24bc6: vmls.f32 s2, s8, s9 */
    *(float *)(r6 + (0)) = s2; /* 0x24bca: vstr s2, [r6] */
    *(float *)(r0 + (8)) = s3; /* 0x24bce: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x24bd2: vstr s0, [r0, #4] */
    *(float *)(r6 + (8)) = s1; /* 0x24bd6: vstr s1, [r6, #8] */
    *(float *)(r6 + (4)) = s2; /* 0x24bda: vstr s2, [r6, #4] */
    s0 = s2; /* 0x24bde: vmov.f32 s0, s2 */
    s1 = s16; /* 0x24be2: vmov.f32 s1, s16 */
    s0 = track_period(s0, s1); /* 0x24be6: bl 0x25230 */
    r0 = r10 + (0xf8); /* 0x24bea: add.w r0, r10, #0xf8 */
    s1 = *(float *)(r0 + (0)); /* 0x24bee: vldr s1, [r0] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24bf2: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24bf6: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24c4c; } /* 0x24bfa: beq 0x24c4c */
    s3 = (s0 - s1); /* 0x24bfc: vsub.f32 s3, s0, s1 */
    s2 = *(float *)(r0 + (4)); /* 0x24c00: vldr s2, [r0, #4] */
    r1 = 0x3cf5c28fu; /* 0x24c04: ldr r1, [pc, #0x108] */
    *(float *)(r0 + (8)) = s2; /* 0x24c06: vstr s2, [r0, #8] */
    s4 = __builtin_fabsf(s3); /* 0x24c0a: vabs.f32 s4, s3 */
    *(float *)(r0 + (4)) = s1; /* 0x24c0e: vstr s1, [r0, #4] */
    s3 = (s4 / s0); /* 0x24c12: vdiv.f32 s3, s4, s0 */
    *(float *)(r0 + (0)) = s0; /* 0x24c16: vstr s0, [r0] */
    r0 = to_bits(s3); /* 0x24c1a: vmov r0, s3 */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x24c1e: cmp r0, r1 */
    if (!z && n == v) { goto L24c48; } /* 0x24c20: bgt 0x24c48 */
    s3 = (s0 - s2); /* 0x24c22: vsub.f32 s3, s0, s2 */
    s4 = __builtin_fabsf(s3); /* 0x24c26: vabs.f32 s4, s3 */
    s3 = (s4 / s0); /* 0x24c2a: vdiv.f32 s3, s4, s0 */
    r0 = to_bits(s3); /* 0x24c2e: vmov r0, s3 */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x24c32: cmp r0, r1 */
    if (!z && n == v) { goto L24c48; } /* 0x24c34: bgt 0x24c48 */
    s0 = (s0 + s1); /* 0x24c36: vadd.f32 s0, s0, s1 */
    s0 = (s0 + s2); /* 0x24c3a: vadd.f32 s0, s0, s2 */
    s1 = (s0 / s24); /* 0x24c3e: vdiv.f32 s1, s0, s24 */
    *(float *)(r4 + (60)) = s1; /* 0x24c42: vstr s1, [r4, #60] */
    goto L24c4c; /* 0x24c46: b 0x24c4c */
L24c48: *(float *)(r4 + (60)) = s0; /* 0x24c48: vstr s0, [r4, #60] */
L24c4c: r0 = *(ClassicWord *)(r4 + (0x8c)); /* 0x24c4c: ldr.w r0, [r4, #0x8c] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x24c50: cmp r0, #0x0 */
    ; /* 0x24c52: itt gt */
    if (!z && n == v) { r0 = r0 - (0x1); } /* 0x24c54: subgt r0, r0, #0x1 */
    if (!z && n == v) { *(ClassicWord *)(r4 + (0x8c)) = r0; } /* 0x24c56: strgt.w r0, [r4, #0x8c] */
    s0 = s16; /* 0x24c5a: vmov.f32 s0, s16 */
    r0 = to_bits(s0); /* 0x24c5e: vmov r0, s0 */
    s0 = *(float *)(r4 + (52)); /* 0x24c62: vldr s0, [r4, #52] */
    s1 = s16; /* 0x24c66: vmov.f32 s1, s16 */
    flags_sub(r0, 0x3f800000, &n, &z, &c, &v); /* 0x24c6a: cmp.w r0, #0x3f800000 */
    s0 = (s0 + s1); /* 0x24c6e: vadd.f32 s0, s0, s1 */
    *(float *)(r4 + (52)) = s0; /* 0x24c72: vstr s0, [r4, #52] */
    if (!z) { goto L24c96; } /* 0x24c76: bne 0x24c96 */
    s1 = *(float *)(r4 + (48)); /* 0x24c78: vldr s1, [r4, #48] */
    r0 = 0x42c80000u; /* 0x24c7c: ldr r0, [pc, #0x94] */
    s1 = (float)(int32_t)to_bits(s1); /* 0x24c7e: vcvt.f32.s32 s1, s1 */
    s1 = (s1 - s0); /* 0x24c82: vsub.f32 s1, s1, s0 */
    r1 = to_bits(s1); /* 0x24c86: vmov r1, s1 */
    flags_sub(r1, r0, &n, &z, &c, &v); /* 0x24c8a: cmp r1, r0 */
    ; /* 0x24c8c: itt gt */
    if (!z && n == v) { s0 = (s0 + s23); } /* 0x24c8e: vaddgt.f32 s0, s0, s23 */
    if (!z && n == v) { *(float *)(r4 + (52)) = s0; } /* 0x24c92: vstrgt s0, [r4, #52] */
L24c96: s0 = s16; /* 0x24c96: vmov.f32 s0, s16 */
    r0 = to_bits(s0); /* 0x24c9a: vmov r0, s0 */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x24c9e: movs r1, #0x0 */
    flags_sub(r0, 0x3f800000, &n, &z, &c, &v); /* 0x24ca0: cmp.w r0, #0x3f800000 */
    if (z || n != v) { goto L24d96; } /* 0x24ca4: ble 0x24d96 */
    s1 = *(float *)(r4 + (48)); /* 0x24ca6: vldr s1, [r4, #48] */
    s2 = *(float *)(r4 + (68)); /* 0x24caa: vldr s2, [r4, #68] */
    s0 = *(float *)(r4 + (52)); /* 0x24cae: vldr s0, [r4, #52] */
    s3 = (float)(int32_t)to_bits(s1); /* 0x24cb2: vcvt.f32.s32 s3, s1 */
    s2 = (float)(int32_t)to_bits(s2); /* 0x24cb6: vcvt.f32.s32 s2, s2 */
    s3 = (s3 - s0); /* 0x24cba: vsub.f32 s3, s3, s0 */
    fn = (s3 < s2); fz = (s3 == s2); fv = (s3 != s3 || s2 != s2); fc = !fn; /* 0x24cbe: vcmpe.f32 s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24cc2: vmrs APSR_nzcv, fpscr */
    goto L24d18; /* 0x24cc6: b 0x24d18 */
L24d18: if (c) { goto L24e18; } /* 0x24d18: bhs 0x24e18 */
    *(float *)(r4 + (100)) = s0; /* 0x24d1a: vstr s0, [r4, #100] */
    *(float *)(r4 + (92)) = s26; /* 0x24d1e: vstr s26, [r4, #92] */
    s2 = *(float *)(r4 + (60)); /* 0x24d22: vldr s2, [r4, #60] */
    fn = (s2 < 0.0f); fz = (s2 == 0.0f); fv = (s2 != s2 || 0.0f != 0.0f); fc = !fn; /* 0x24d26: vcmpe.f32 s2, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24d2a: vmrs APSR_nzcv, fpscr */
    ; /* 0x24d2e: ittee ne */
    if (!z) { s3 = s0; } /* 0x24d30: vmovne.f32 s3, s0 */
    if (!z) { s2 = (s3 - s2); } /* 0x24d34: vsubne.f32 s2, s3, s2 */
    if (z) { s2 = s0; } /* 0x24d38: vmoveq.f32 s2, s0 */
    if (z) { s2 = (s2 - s25); } /* 0x24d3c: vsubeq.f32 s2, s2, s25 */
    *(float *)(r4 + (52)) = s2; /* 0x24d40: vstr s2, [r4, #52] */
    s2 = (float)(int32_t)to_bits(s1); /* 0x24d44: vcvt.f32.s32 s2, s1 */
    r0 = 0x1; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x24d48: movs r0, #0x1 */
    *(ClassicWord *)(r4 + (0x60)) = r0; /* 0x24d4a: str r0, [r4, #0x60] */
    *(float *)(r4 + (104)) = s19; /* 0x24d4c: vstr s19, [r4, #104] */
    s2 = (s2 - s0); /* 0x24d50: vsub.f32 s2, s2, s0 */
    fn = (s2 < s19); fz = (s2 == s19); fv = (s2 != s2 || s19 != s19); fc = !fn; /* 0x24d54: vcmpe.f32 s2, s19 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24d58: vmrs APSR_nzcv, fpscr */
    if (!c) { goto L251ac; } /* 0x24d5c: blo.w 0x251ac */
L24d60: s1 = *(float *)(r4 + (52)); /* 0x24d60: vldr s1, [r4, #52] */
    s2 = *(float *)(r4 + (104)); /* 0x24d64: vldr s2, [r4, #104] */
    s3 = (s0 - s1); /* 0x24d68: vsub.f32 s3, s0, s1 */
    fn = (s3 < s2); fz = (s3 == s2); fv = (s3 != s3 || s2 != s2); fc = !fn; /* 0x24d6c: vcmpe.f32 s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24d70: vmrs APSR_nzcv, fpscr */
    if (!c) { goto L251bc; } /* 0x24d74: blo.w 0x251bc */
L24d78: s0 = *(float *)(r4 + (148)); /* 0x24d78: vldr s0, [r4, #148] */
    s0 = (float)(int32_t)to_bits(s0); /* 0x24d7c: vcvt.f32.s32 s0, s0 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24d80: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24d84: vmrs APSR_nzcv, fpscr */
    ; /* 0x24d88: itt ge */
    if (n == v) { r0 = 0xffffffff; } /* 0x24d8a: movge.w r0, #0xffffffff */
    if (n == v) { *(ClassicWord *)(r4 + (0x94)) = r0; } /* 0x24d8e: strge.w r0, [r4, #0x94] */
    goto L24e30; /* 0x24d92: b 0x24e30 */
L24d96: s3 = *(float *)(r4 + (60)); /* 0x24d96: vldr s3, [r4, #60] */
    fn = (s3 < 0.0f); fz = (s3 == 0.0f); fv = (s3 != s3 || 0.0f != 0.0f); fc = !fn; /* 0x24d9a: vcmpe.f32 s3, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24d9e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24e30; } /* 0x24da2: ble 0x24e30 */
    s2 = *(float *)(r4 + (52)); /* 0x24da4: vldr s2, [r4, #52] */
    r0 = *(ClassicWord *)(r4 + (0x30)); /* 0x24da8: ldr r0, [r4, #0x30] */
    s4 = 2.000000e+01f; /* 0x24daa: vmov.f32 s4, #2.000000e+01 */
    s0 = from_bits((uint32_t)truncate_signed(s2)); /* 0x24dae: vcvt.s32.f32 s0, s2 */
    s1 = (s3 + s4); /* 0x24db2: vadd.f32 s1, s3, s4 */
    r2 = to_bits(s0); /* 0x24db6: vmov r2, s0 */
    flags_sub(r0, r2, &n, &z, &c, &v); r2 = r0 - (r2); /* 0x24dba: subs r2, r0, r2 */
    s5 = from_bits(r2); /* 0x24dbc: vmov s5, r2 */
    s5 = (float)(int32_t)to_bits(s5); /* 0x24dc0: vcvt.f32.s32 s5, s5 */
    fn = (s5 < s1); fz = (s5 == s1); fv = (s5 != s5 || s1 != s1); fc = !fn; /* 0x24dc4: vcmpe.f32 s5, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24dc8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24e30; } /* 0x24dcc: ble 0x24e30 */
    r2 = *(ClassicWord *)(r4 + (0x60)); /* 0x24dce: ldr r2, [r4, #0x60] */
    flags_sub(r2, 0x0, &n, &z, &c, &v); /* 0x24dd0: cmp r2, #0x0 */
    ; /* 0x24dd2: it eq */
    if (z) { r1 = 0x1; } /* 0x24dd4: moveq r1, #0x1 */
    if (r1 == 0) goto L24e18; /* 0x24dd6: cbz r1, 0x24e18 */
    r1 = to_bits(s0); /* 0x24dd8: vmov r1, s0 */
    r2 = 0x1; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x24ddc: movs r2, #0x1 */
    *(float *)(r4 + (100)) = s2; /* 0x24dde: vstr s2, [r4, #100] */
    flags_sub(r0, r1, &n, &z, &c, &v); r1 = r0 - (r1); /* 0x24de2: subs r1, r0, r1 */
    s0 = from_bits(r1); /* 0x24de4: vmov s0, r1 */
    *(float *)(r4 + (92)) = s26; /* 0x24de8: vstr s26, [r4, #92] */
    *(ClassicWord *)(r4 + (0x60)) = r2; /* 0x24dec: str r2, [r4, #0x60] */
    s0 = (float)(int32_t)to_bits(s0); /* 0x24dee: vcvt.f32.s32 s0, s0 */
    *(float *)(r4 + (104)) = s19; /* 0x24df2: vstr s19, [r4, #104] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24df6: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24dfa: vmrs APSR_nzcv, fpscr */
    ; /* 0x24dfe: it gt */
    if (!z && n == v) { s0 = (s3 + s4); } /* 0x24e00: vaddgt.f32 s0, s3, s4 */
    if (z || n != v) { goto L24e30; } /* 0x24e04: ble 0x24e30 */
    ; /* 0x24e06: nop  */
L24e08: s2 = (s2 + s3); /* 0x24e08: vadd.f32 s2, s2, s3 */
    s1 = from_bits((uint32_t)truncate_signed(s2)); /* 0x24e0c: vcvt.s32.f32 s1, s2 */
    r1 = to_bits(s1); /* 0x24e10: vmov r1, s1 */
    flags_sub(r0, r1, &n, &z, &c, &v); r1 = r0 - (r1); /* 0x24e14: subs r1, r0, r1 */
    goto L24e1a; /* 0x24e16: b 0x24e1a */
L24e18: goto L24e30; /* 0x24e18: b 0x24e30 */
L24e1a: s1 = from_bits(r1); /* 0x24e1a: vmov s1, r1 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x24e1e: vcvt.f32.s32 s1, s1 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24e22: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24e26: vmrs APSR_nzcv, fpscr */
    if (!z && n == v) { goto L24e08; } /* 0x24e2a: bgt 0x24e08 */
    *(float *)(r4 + (52)) = s2; /* 0x24e2c: vstr s2, [r4, #52] */
L24e30: s1 = *(float *)(r4 + (52)); /* 0x24e30: vldr s1, [r4, #52] */
    r0 = *(ClassicWord *)(r4 + (0x60)); /* 0x24e34: ldr r0, [r4, #0x60] */
    s0 = from_bits((uint32_t)truncate_signed(s1)); /* 0x24e36: vcvt.s32.f32 s0, s1 */
    r10 = to_bits(s0); /* 0x24e3a: vmov r10, s0 */
    s0 = from_bits(r10); /* 0x24e3e: vmov s0, r10 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x24e42: vcvt.f32.s32 s0, s0 */
    s28 = (s1 - s0); /* 0x24e46: vsub.f32 s28, s1, s0 */
    if (r0 == 0) goto L24ec8; /* 0x24e4a: cbz r0, 0x24ec8 */
    s1 = *(float *)(r4 + (92)); /* 0x24e4c: vldr s1, [r4, #92] */
    s0 = *(float *)(r4 + (104)); /* 0x24e50: vldr s0, [r4, #104] */
    s2 = (s1 * s22); /* 0x24e54: vmul.f32 s2, s1, s22 */
    s1 = (s2 / s0); /* 0x24e58: vdiv.f32 s1, s2, s0 */
    s0 = s1; /* 0x24e5c: vmov.f32 s0, s1 */
    s0 = stock_lfo(s0, true); /* 0x24e60: bl 0x23ac8 */
    r1 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x24e64: ldr r1, [pc, #0x360] */
    s2 = (s18 - s28); /* 0x24e66: vsub.f32 s2, s18, s28 */
    r0 = r1 + (((intptr_t)(int32_t)((uint32_t)r10 << 2))); /* 0x24e6a: add.w r0, r1, r10, lsl #2 */
    s3 = *(float *)(r4 + (100)); /* 0x24e6e: vldr s3, [r4, #100] */
    s1 = *(float *)(r4 + (92)); /* 0x24e72: vldr s1, [r4, #92] */
    s5 = *(float *)(r0 + (0)); /* 0x24e76: vldr s5, [r0] */
    s6 = *(float *)(r0 + (4)); /* 0x24e7a: vldr s6, [r0, #4] */
    s3 = (s3 + s1); /* 0x24e7e: vadd.f32 s3, s3, s1 */
    s5 = (s2 * s5); /* 0x24e82: vmul.f32 s5, s2, s5 */
    s2 = s16; /* 0x24e86: vmov.f32 s2, s16 */
    s0 = (s18 - s0); /* 0x24e8a: vsub.f32 s0, s18, s0 */
    s2 = (s1 + s2); /* 0x24e8e: vadd.f32 s2, s1, s2 */
    s1 = from_bits((uint32_t)truncate_signed(s3)); /* 0x24e92: vcvt.s32.f32 s1, s3 */
    s5 = s5 + (s28 * s6); /* 0x24e96: vmla.f32 s5, s28, s6 */
    s0 = (s0 * s20); /* 0x24e9a: vmul.f32 s0, s0, s20 */
    r0 = to_bits(s1); /* 0x24e9e: vmov r0, s1 */
    s1 = from_bits(r0); /* 0x24ea2: vmov s1, r0 */
    r0 = r1 + (((intptr_t)(int32_t)((uint32_t)r0 << 2))); /* 0x24ea6: add.w r0, r1, r0, lsl #2 */
    s4 = (s18 - s0); /* 0x24eaa: vsub.f32 s4, s18, s0 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x24eae: vcvt.f32.s32 s1, s1 */
    s6 = *(float *)(r0 + (4)); /* 0x24eb2: vldr s6, [r0, #4] */
    s1 = (s3 - s1); /* 0x24eb6: vsub.f32 s1, s3, s1 */
    s3 = *(float *)(r0 + (0)); /* 0x24eba: vldr s3, [r0] */
    *(float *)(r4 + (92)) = s2; /* 0x24ebe: vstr s2, [r4, #92] */
    s8 = (s18 - s1); /* 0x24ec2: vsub.f32 s8, s18, s1 */
    goto L24eca; /* 0x24ec6: b 0x24eca */
L24ec8: goto L24ef6; /* 0x24ec8: b 0x24ef6 */
L24eca: s3 = (s8 * s3); /* 0x24eca: vmul.f32 s3, s8, s3 */
    s7 = *(float *)(r4 + (104)); /* 0x24ece: vldr s7, [r4, #104] */
    s27 = (s5 * s0); /* 0x24ed2: vmul.f32 s27, s5, s0 */
    s3 = s3 + (s1 * s6); /* 0x24ed6: vmla.f32 s3, s1, s6 */
    s0 = (s7 * s20); /* 0x24eda: vmul.f32 s0, s7, s20 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x24ede: vcmpe.f32 s0, s2 */
    s27 = s27 + (s4 * s3); /* 0x24ee2: vmla.f32 s27, s4, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24ee6: vmrs APSR_nzcv, fpscr */
    if (c && !z) { goto L24f10; } /* 0x24eea: bhi 0x24f10 */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x24eec: movs r0, #0x0 */
    *(ClassicWord *)(r4 + (0x60)) = r0; /* 0x24eee: str r0, [r4, #0x60] */
    *(float *)(r4 + (92)) = s26; /* 0x24ef0: vstr s26, [r4, #92] */
    goto L24f10; /* 0x24ef4: b 0x24f10 */
L24ef6: r0 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x24ef6: ldr r0, [pc, #0x2d0] */
    s1 = (s18 - s28); /* 0x24ef8: vsub.f32 s1, s18, s28 */
    r0 = r0 + (((intptr_t)(int32_t)((uint32_t)r10 << 2))); /* 0x24efc: add.w r0, r0, r10, lsl #2 */
    s2 = *(float *)(r0 + (0)); /* 0x24f00: vldr s2, [r0] */
    s0 = *(float *)(r0 + (4)); /* 0x24f04: vldr s0, [r0, #4] */
    s27 = (s1 * s2); /* 0x24f08: vmul.f32 s27, s1, s2 */
    s27 = s27 + (s28 * s0); /* 0x24f0c: vmla.f32 s27, s28, s0 */
L24f10: r1 = *(ClassicWord *)(r4 + (0x90)); /* 0x24f10: ldr.w r1, [r4, #0x90] */
    r0 = (uintptr_t)((uint8_t *)state + 564); /* 0x24f14: ldr r0, [pc, #0x2b4] */
    r2 = r0 + (((intptr_t)(int32_t)((uint32_t)r1 << 2))); /* 0x24f16: add.w r2, r0, r1, lsl #2 */
    s0 = *(float *)(r2 + (0)); /* 0x24f1a: vldr s0, [r2] */
    s2 = __builtin_fabsf(s27); /* 0x24f1e: vabs.f32 s2, s27 */
    s3 = 0x1.fc7d160000000p-1f; /* 0x24f22: vldr s3, [pc, #684] */
    s1 = 0x1.461e000000000p-9f; /* 0x24f26: vldr s1, [pc, #684] */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x24f2a: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24f2e: vmrs APSR_nzcv, fpscr */
    ; /* 0x24f32: ittee gt */
    if (!z && n == v) { s1 = (s2 - s0); } /* 0x24f34: vsubgt.f32 s1, s2, s0 */
    if (!z && n == v) { s0 = s0 + (s1 * s3); } /* 0x24f38: vmlagt.f32 s0, s1, s3 */
    if (z || n != v) { s2 = (s2 - s0); } /* 0x24f3c: vsuble.f32 s2, s2, s0 */
    if (z || n != v) { s0 = s0 + (s2 * s1); } /* 0x24f40: vmlale.f32 s0, s2, s1 */
    flags_add(r1, 0x1, &n, &z, &c, &v); r1 = r1 + (0x1); /* 0x24f44: adds r1, r1, #0x1 */
    *(ClassicWord *)(r4 + (0x90)) = r1; /* 0x24f46: str.w r1, [r4, #0x90] */
    flags_sub(r1, 0x64, &n, &z, &c, &v); /* 0x24f4a: cmp r1, #0x64 */
    ; /* 0x24f4c: itt ge */
    if (n == v) { r1 = 0x0; } /* 0x24f4e: movge r1, #0x0 */
    if (n == v) { *(ClassicWord *)(r4 + (0x90)) = r1; } /* 0x24f50: strge.w r1, [r4, #0x90] */
    r2 = 0x404ccccdu; /* 0x24f54: ldr r2, [pc, #0x280] */
    r0 = r0 + (((intptr_t)(int32_t)((uint32_t)r1 << 2))); /* 0x24f56: add.w r0, r0, r1, lsl #2 */
    s2 = *(float *)(r0 + (0)); /* 0x24f5a: vldr s2, [r0] */
    s1 = (s0 / s2); /* 0x24f5e: vdiv.f32 s1, s0, s2 */
    r1 = to_bits(s1); /* 0x24f62: vmov r1, s1 */
    flags_sub(r1, r2, &n, &z, &c, &v); /* 0x24f66: cmp r1, r2 */
    if (n != v) { goto L24f78; } /* 0x24f68: blt 0x24f78 */
    r1 = to_bits(s0); /* 0x24f6a: vmov r1, s0 */
    r2 = 0x3c23d70au; /* 0x24f6e: ldr r2, [pc, #0x26c] */
    flags_sub(r2, r1, &n, &z, &c, &v); /* 0x24f70: cmp r2, r1 */
    ; /* 0x24f72: it lt */
    if (n != v) { r1 = 0x1; } /* 0x24f74: movlt r1, #0x1 */
    if (n != v) { goto L24f7a; } /* 0x24f76: blt 0x24f7a */
L24f78: r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x24f78: movs r1, #0x0 */
L24f7a: *(ClassicWord *)(r4 + (0x74)) = r1; /* 0x24f7a: str r1, [r4, #0x74] */
    r1 = *(ClassicWord *)(r4 + (0x7c)); /* 0x24f7c: ldr r1, [r4, #0x7c] */
    flags_sub(r1, 0x1, &n, &z, &c, &v); /* 0x24f7e: cmp r1, #0x1 */
    if (z) { goto L24f8e; } /* 0x24f80: beq 0x24f8e */
    r1 = *(ClassicWord *)(r4 + (0x74)); /* 0x24f82: ldr r1, [r4, #0x74] */
    *(ClassicWord *)(r4 + (0x7c)) = r1; /* 0x24f84: str r1, [r4, #0x7c] */
    flags_sub(r1, 0x1, &n, &z, &c, &v); /* 0x24f86: cmp r1, #0x1 */
    *(ClassicWord *)(r4 + (0x78)) = r1; /* 0x24f88: str r1, [r4, #0x78] */
    if (z) { goto L24f98; } /* 0x24f8a: beq 0x24f98 */
    goto L24fac; /* 0x24f8c: b 0x24fac */
L24f8e: r2 = *(ClassicWord *)(r4 + (0x74)); /* 0x24f8e: ldr r2, [r4, #0x74] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x24f90: movs r1, #0x0 */
    { const uintptr_t pair = r4 + (120); *(ClassicWord *)pair = r1; *(ClassicWord *)(pair + 4) = r2; } /* 0x24f92: strd r1, r2, [r4, #120] */
    goto L24fac; /* 0x24f96: b 0x24fac */
L24f98: r2 = *(ClassicWord *)(r4 + (0x38)); /* 0x24f98: ldr r2, [r4, #0x38] */
    r1 = (uintptr_t)((uint8_t *)state + 352); /* 0x24f9a: ldr r1, [pc, #0x244] */
    r1 = r1 + (((intptr_t)(int32_t)((uint32_t)r2 << 2))); /* 0x24f9c: add.w r1, r1, r2, lsl #2 */
    s2 = *(float *)(r1 + (-4)); /* 0x24fa0: vldr s2, [r1, #-4] */
    s2 = from_bits((uint32_t)truncate_signed(s2)); /* 0x24fa4: vcvt.s32.f32 s2, s2 */
    *(float *)(r4 + (148)) = s2; /* 0x24fa8: vstr s2, [r4, #148] */
L24fac: r1 = to_bits(s1); /* 0x24fac: vmov r1, s1 */
    r2 = 0x3fcccccdu; /* 0x24fb0: ldr r2, [pc, #0x230] */
    flags_sub(r1, r2, &n, &z, &c, &v); /* 0x24fb2: cmp r1, r2 */
    if (n != v) { goto L24fc4; } /* 0x24fb4: blt 0x24fc4 */
    r1 = to_bits(s0); /* 0x24fb6: vmov r1, s0 */
    r2 = 0x3a83126fu; /* 0x24fba: ldr r2, [pc, #0x22c] */
    flags_sub(r2, r1, &n, &z, &c, &v); /* 0x24fbc: cmp r2, r1 */
    ; /* 0x24fbe: it le */
    if (z || n != v) { r1 = 0x1; } /* 0x24fc0: movle r1, #0x1 */
    if (z || n != v) { goto L24fc6; } /* 0x24fc2: ble 0x24fc6 */
L24fc4: r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x24fc4: movs r1, #0x0 */
L24fc6: *(ClassicWord *)(r4 + (0x80)) = r1; /* 0x24fc6: str.w r1, [r4, #0x80] */
    r1 = *(ClassicWord *)(r4 + (0x88)); /* 0x24fca: ldr.w r1, [r4, #0x88] */
    flags_sub(r1, 0x1, &n, &z, &c, &v); /* 0x24fce: cmp r1, #0x1 */
    if (z) { goto L24fec; } /* 0x24fd0: beq 0x24fec */
    r1 = *(ClassicWord *)(r4 + (0x80)); /* 0x24fd2: ldr.w r1, [r4, #0x80] */
    *(ClassicWord *)(r4 + (0x88)) = r1; /* 0x24fd6: str.w r1, [r4, #0x88] */
    flags_sub(r1, 0x1, &n, &z, &c, &v); /* 0x24fda: cmp r1, #0x1 */
    *(ClassicWord *)(r4 + (0x84)) = r1; /* 0x24fdc: str.w r1, [r4, #0x84] */
    ; /* 0x24fe0: itt eq */
    if (z) { r1 = 0x113a; } /* 0x24fe2: movweq r1, #0x113a */
    if (z) { *(ClassicWord *)(r4 + (0x8c)) = r1; } /* 0x24fe6: streq.w r1, [r4, #0x8c] */
    goto L24ff6; /* 0x24fea: b 0x24ff6 */
L24fec: r2 = *(ClassicWord *)(r4 + (0x80)); /* 0x24fec: ldr.w r2, [r4, #0x80] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x24ff0: movs r1, #0x0 */
    { const uintptr_t pair = r4 + (132); *(ClassicWord *)pair = r1; *(ClassicWord *)(pair + 4) = r2; } /* 0x24ff2: strd r1, r2, [r4, #132] */
L24ff6: *(float *)(r0 + (0)) = s0; /* 0x24ff6: vstr s0, [r0] */
    r0 = *(ClassicWord *)(r4 + (0x30)); /* 0x24ffa: ldr r0, [r4, #0x30] */
    r10 = r4; /* 0x24ffc: mov r10, r4 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x24ffe: adds r0, r0, #0x1 */
    *(ClassicWord *)(r4 + (0x30)) = r0; /* 0x25000: str r0, [r4, #0x30] */
    flags_sub(r0, 0xfa0, &n, &z, &c, &v); /* 0x25002: cmp.w r0, #0xfa0 */
    if (n != v) { goto L25104; } /* 0x25006: blt 0x25104 */
    r0 = *(ClassicWord *)(r10 + (0x2c)); /* 0x25008: ldr.w r0, [r10, #0x2c] */
    r1 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x2500c: ldr r1, [pc, #0x1b8] */
    r2 = 0xfa0 - (r0); /* 0x2500e: rsb.w r2, r0, #0xfa0 */
    r1 = r1 + (((intptr_t)(int32_t)((uint32_t)r0 << 2))); /* 0x25012: add.w r1, r1, r0, lsl #2 */
    r0 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x25016: ldr r0, [pc, #0x1b0] */
    c = ((uint32_t)r2 >> 30) & 1; r2 = (uint32_t)r2 << 2; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x25018: lsls r2, r2, #0x2 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x2501a: bl 0x238b2 */
    { const uintptr_t pair = r10 + (44); r12 = *(const ClassicWord *)pair; r0 = *(const ClassicWord *)(pair + 4); } /* 0x2501e: ldrd r12, r0, [r10, #44] */
    r0 = r0 - (r12); /* 0x25022: sub.w r0, r0, r12 */
    *(ClassicWord *)(r10 + (0x30)) = r0; /* 0x25026: str.w r0, [r10, #0x30] */
    r2 = *(ClassicWord *)(r10 + (0x38)); /* 0x2502a: ldr.w r2, [r10, #0x38] */
    flags_sub(r2, 0x0, &n, &z, &c, &v); /* 0x2502e: cmp r2, #0x0 */
    if (z || n != v) { goto L25084; } /* 0x25030: ble 0x25084 */
    r0 = (uintptr_t)((uint8_t *)state + 348); /* 0x25032: ldr r0, [pc, #0x1b8] */
    z = ((r2 & (0x1)) == 0); n = ((int32_t)(r2 & (0x1)) < 0); /* 0x25034: tst.w r2, #0x1 */
    if (z) { goto L25050; } /* 0x25038: beq 0x25050 */
    s0 = from_bits(r12); /* 0x2503a: vmov s0, r12 */
    s1 = *(float *)(r0 + (4)); /* 0x2503e: vldr s1, [r0, #4] */
    s0 = (float)(int32_t)to_bits(s0); /* 0x25042: vcvt.f32.s32 s0, s0 */
    s0 = (s1 - s0); /* 0x25046: vsub.f32 s0, s1, s0 */
    *(float *)(r0 + (4)) = s0; /* 0x2504a: vstr s0, [r0, #4] */
    flags_add(r0, 0x4, &n, &z, &c, &v); r0 = r0 + (0x4); /* 0x2504e: adds r0, r0, #0x4 */
L25050: c = ((uint32_t)r2 >> 0) & 1; r3 = (int32_t)r2 >> 1; z = (r3 == 0); n = ((int32_t)r3 < 0); /* 0x25050: asrs r3, r2, #0x1 */
    ; /* 0x25052: it ne */
    if (!z) { r1 = r12; } /* 0x25054: movne r1, r12 */
    if (z) { goto L25084; } /* 0x25056: beq 0x25084 */
L25058: s1 = from_bits(r1); /* 0x25058: vmov s1, r1 */
    s0 = *(float *)(r0 + (4)); /* 0x2505c: vldr s0, [r0, #4] */
    s2 = *(float *)(r0 + (8)); /* 0x25060: vldr s2, [r0, #8] */
    s3 = (float)(int32_t)to_bits(s1); /* 0x25064: vcvt.f32.s32 s3, s1 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x25068: vcvt.f32.s32 s1, s1 */
    flags_sub(r3, 0x1, &n, &z, &c, &v); r3 = r3 - (0x1); /* 0x2506c: subs r3, r3, #0x1 */
    s0 = (s0 - s3); /* 0x2506e: vsub.f32 s0, s0, s3 */
    s1 = (s2 - s1); /* 0x25072: vsub.f32 s1, s2, s1 */
    *(float *)(r0 + (4)) = s0; /* 0x25076: vstr s0, [r0, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x2507a: vstr s1, [r0, #8] */
    r0 = r0 + (0x8); /* 0x2507e: add.w r0, r0, #0x8 */
    if (!z) { goto L25058; } /* 0x25082: bne 0x25058 */
L25084: r0 = *(ClassicWord *)(r10 + (0x94)); /* 0x25084: ldr.w r0, [r10, #0x94] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x25088: cmp r0, #0x0 */
    ; /* 0x2508a: itt gt */
    if (!z && n == v) { r0 = r0 - (r12); } /* 0x2508c: subgt.w r0, r0, r12 */
    if (!z && n == v) { *(ClassicWord *)(r10 + (0x94)) = r0; } /* 0x25090: strgt.w r0, [r10, #0x94] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x25094: movs r4, #0x0 */
    r11 = (uintptr_t)((uint8_t *)state + 352); /* 0x25096: ldr.w r11, [pc, #0x148] */
    s1 = *(float *)(r10 + (68)); /* 0x2509a: vldr s1, [r10, #68] */
    ; /* 0x2509e: nop  */
L250a0: r0 = r11 + (((intptr_t)(int32_t)((uint32_t)r4 << 2))); /* 0x250a0: add.w r0, r11, r4, lsl #2 */
    s2 = (float)(int32_t)to_bits(s1); /* 0x250a4: vcvt.f32.s32 s2, s1 */
    s0 = *(float *)(r0 + (0)); /* 0x250a8: vldr s0, [r0] */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x250ac: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x250b0: vmrs APSR_nzcv, fpscr */
    if (c) { goto L250be; } /* 0x250b4: bhs 0x250be */
    flags_sub(r4, r2, &n, &z, &c, &v); /* 0x250b6: cmp r4, r2 */
    ; /* 0x250b8: it lt */
    if (n != v) { r4 = r4 + (0x1); } /* 0x250ba: addlt r4, r4, #0x1 */
    if (n != v) { goto L250a0; } /* 0x250bc: blt 0x250a0 */
L250be: flags_sub(r2, r4, &n, &z, &c, &v); r0 = r2 - (r4); /* 0x250be: subs r0, r2, r4 */
    r1 = r11 + (((intptr_t)(int32_t)((uint32_t)r4 << 2))); /* 0x250c0: add.w r1, r11, r4, lsl #2 */
    c = ((uint32_t)r0 >> 30) & 1; r2 = (uint32_t)r0 << 2; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x250c4: lsls r2, r0, #0x2 */
    r0 = (uintptr_t)((uint8_t *)state + 352); /* 0x250c6: ldr r0, [pc, #0x118] */
    memmove((void*)r0, (const void*)r1, r2); /* 0x250c8: bl 0x238b2 */
    r0 = *(ClassicWord *)(r10 + (0x38)); /* 0x250cc: ldr.w r0, [r10, #0x38] */
    flags_sub(r0, r4, &n, &z, &c, &v); r1 = r0 - (r4); /* 0x250d0: subs r1, r0, r4 */
    r1 = 0x32 - (r1); /* 0x250d2: rsb.w r1, r1, #0x32 */
    r0 = r11 + (((intptr_t)(int32_t)((uint32_t)r0 << 2))); /* 0x250d6: add.w r0, r11, r0, lsl #2 */
    c = ((uint32_t)r1 >> 30) & 1; r1 = (uint32_t)r1 << 2; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x250da: lsls r1, r1, #0x2 */
    r0 = r0 - (((intptr_t)(int32_t)((uint32_t)r4 << 2))); /* 0x250dc: sub.w r0, r0, r4, lsl #2 */
    memset((void*)r0, 0, r1); /* 0x250e0: bl 0x2392c */
    r0 = (uintptr_t)((uint8_t *)state + 152); /* 0x250e4: ldr r0, [pc, #0x108] */
    r1 = *(ClassicWord *)(r10 + (0x38)); /* 0x250e6: ldr.w r1, [r10, #0x38] */
    flags_sub(r1, r4, &n, &z, &c, &v); r1 = r1 - (r4); /* 0x250ea: subs r1, r1, r4 */
    *(ClassicWord *)(r10 + (0x38)) = r1; /* 0x250ec: str.w r1, [r10, #0x38] */
    r2 = *(ClassicWord *)(r0 + (0)); /* 0x250f0: ldr r2, [r0] */
    flags_sub(r2, r4, &n, &z, &c, &v); r2 = r2 - (r4); /* 0x250f2: subs r2, r2, r4 */
    *(ClassicWord *)(r0 + (0)) = r2; /* 0x250f4: str r2, [r0] */
    flags_sub(r2, 0xa, &n, &z, &c, &v); /* 0x250f6: cmp r2, #0xa */
    r2 = *(ClassicWord *)(r0 + (0x4)); /* 0x250f8: ldr r2, [r0, #0x4] */
    r2 = r2 - (r4); /* 0x250fa: sub.w r2, r2, r4 */
    *(ClassicWord *)(r0 + (0x4)) = r2; /* 0x250fe: str r2, [r0, #0x4] */
    if (n == v) { goto L2510e; } /* 0x25100: bge 0x2510e */
    goto L25106; /* 0x25102: b 0x25106 */
L25104: goto L2514e; /* 0x25104: b 0x2514e */
L25106: flags_sub(r1, 0xa, &n, &z, &c, &v); /* 0x25106: cmp r1, #0xa */
    ; /* 0x25108: itt gt */
    if (!z && n == v) { r1 = r1 - (0x1); } /* 0x2510a: subgt r1, r1, #0x1 */
    if (!z && n == v) { *(ClassicWord *)(r0 + (0)) = r1; } /* 0x2510c: strgt r1, [r0] */
L2510e: s0 = *(float *)(r10 + (44)); /* 0x2510e: vldr s0, [r10, #44] */
    s1 = *(float *)(r10 + (52)); /* 0x25112: vldr s1, [r10, #52] */
    s2 = (float)(int32_t)to_bits(s0); /* 0x25116: vcvt.f32.s32 s2, s0 */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x2511a: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2511e: vmrs APSR_nzcv, fpscr */
    if (n != v) { goto L25130; } /* 0x25122: blt 0x25130 */
    s2 = (float)(int32_t)to_bits(s0); /* 0x25124: vcvt.f32.s32 s2, s0 */
    s1 = (s1 - s2); /* 0x25128: vsub.f32 s1, s1, s2 */
    *(float *)(r10 + (52)) = s1; /* 0x2512c: vstr s1, [r10, #52] */
L25130: s2 = (float)(int32_t)to_bits(s0); /* 0x25130: vcvt.f32.s32 s2, s0 */
    s1 = *(float *)(r10 + (100)); /* 0x25134: vldr s1, [r10, #100] */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x25138: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2513c: vmrs APSR_nzcv, fpscr */
    if (n != v) { goto L2514e; } /* 0x25140: blt 0x2514e */
    s0 = (float)(int32_t)to_bits(s0); /* 0x25142: vcvt.f32.s32 s0, s0 */
    s0 = (s1 - s0); /* 0x25146: vsub.f32 s0, s1, s0 */
    *(float *)(r10 + (100)) = s0; /* 0x2514a: vstr s0, [r10, #100] */
L2514e: s0 = *(float *)(r10 + (20)); /* 0x2514e: vldr s0, [r10, #20] */
    r0 = to_bits(s0); /* 0x25152: vmov r0, s0 */
    flags_sub(r0, 0x3f000000, &n, &z, &c, &v); /* 0x25156: cmp.w r0, #0x3f000000 */
    if (n == v) { goto L2516e; } /* 0x2515a: bge 0x2516e */
    s0 = (s0 * s0); /* 0x2515c: vmul.f32 s0, s0, s0 */
    s1 = (s0 * s21); /* 0x25160: vmul.f32 s1, s0, s21 */
    s0 = s17; /* 0x25164: vmov.f32 s0, s17 */
    s0 = s0 + (s27 * s1); /* 0x25168: vmla.f32 s0, s27, s1 */
    goto L25182; /* 0x2516c: b 0x25182 */
L2516e: s0 = (s18 - s0); /* 0x2516e: vsub.f32 s0, s18, s0 */
    s0 = (s0 * s0); /* 0x25172: vmul.f32 s0, s0, s0 */
    s1 = (s0 * s21); /* 0x25176: vmul.f32 s1, s0, s21 */
    s0 = s27; /* 0x2517a: vmov.f32 s0, s27 */
    s0 = s0 + (s17 * s1); /* 0x2517e: vmla.f32 s0, s17, s1 */
L25182: s1 = *(float *)(r10 + (28)); /* 0x25182: vldr s1, [r10, #28] */
    s0 = (s0 * s1); /* 0x25186: vmul.f32 s0, s0, s1 */
    *(float *)(r8 + (0)) = s0; /* 0x2518a: vstr s0, [r8] */
    *(float *)(r8 + (4)) = s0; /* 0x2518e: vstr s0, [r8, #4] */
L25192: flags_add(r7, 0x2, &n, &z, &c, &v); r7 = r7 + (0x2); /* 0x25192: adds r7, r7, #0x2 */
    flags_sub(r7, r5, &n, &z, &c, &v); /* 0x25194: cmp r7, r5 */
    if (n != v) { goto L24ac4; } /* 0x25196: blt.w 0x24ac4 */
    ; /* 0x2519a: vpop {d8, d9, d10, d11, d12, d13, d14} */
    return; /* 0x251a0: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
L251a4: s0 = 0x1.57c0000000000p+14f; /* 0x251a4: vldr s0, [pc, #76] */
    goto L24a2a; /* 0x251a8: b 0x24a2a */
L251ac: s1 = (float)(int32_t)to_bits(s1); /* 0x251ac: vcvt.f32.s32 s1, s1 */
    s1 = (s1 - s0); /* 0x251b0: vsub.f32 s1, s1, s0 */
    *(float *)(r4 + (104)) = s1; /* 0x251b4: vstr s1, [r4, #104] */
    goto L24d60; /* 0x251b8: b 0x24d60 */
L251bc: s0 = (s0 - s1); /* 0x251bc: vsub.f32 s0, s0, s1 */
    *(float *)(r4 + (104)) = s0; /* 0x251c0: vstr s0, [r4, #104] */
    goto L24d78; /* 0x251c4: b 0x24d78 */
}

AMPERO_EFFECT(init, process);
