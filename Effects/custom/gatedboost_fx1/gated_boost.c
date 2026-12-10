/* C transcription of GatedBoost. Stock FX1 SHA-256: c5d5e87cde701fee2d79a34a7aeb4e72dad145841a4e302b70c5224bd3092acf */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[64];

#include "gated_boost_math.h"
static const float knob_curve[] = {
    0x1.0101020000000p-8f,
};

static void update_low_cut(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    ; /* 0x24a00: push {r4, lr} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x24a02: ldr r0, [pc, #0xe8] */
    s1 = 4.000000e+00f; /* 0x24a04: vmov.f32 s1, #4.000000e+00 */
    ; /* 0x24a08: vpush {d8, d9} */
    s0 = *(float *)(r0 + (44)); /* 0x24a0c: vldr s0, [r0, #44] */
    s0 = (s0 * s1); /* 0x24a10: vmul.f32 s0, s0, s1 */
    s1 = 0x1.99999a0000000p-6f; /* 0x24a14: vldr s1, [pc, #216] */
    s1 = (s0 * s1); /* 0x24a18: vmul.f32 s1, s0, s1 */
    s0 = 1.000000e+01f; /* 0x24a1c: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x24a20: bl 0x23aec */
    s19 = 0x1.23ca620000000p-2f; /* 0x24a24: vldr s19, [pc, #204] */
    s16 = s0; /* 0x24a28: vmov.f32 s16, s0 */
    s0 = s19; /* 0x24a2c: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, false); /* 0x24a30: bl 0x24150 */
    s1 = 0x1.69fbe80000000p+0f; /* 0x24a34: vldr s1, [pc, #192] */
    s18 = 2.000000e+00f; /* 0x24a38: vmov.f32 s18, #2.000000e+00 */
    s17 = (s0 / s1); /* 0x24a3c: vdiv.f32 s17, s0, s1 */
    s0 = __builtin_sqrtf(s16); /* 0x24a40: vsqrt.f32 s0, s16 */
    fn = (s0 < s0); fz = (s0 == s0); fv = (s0 != s0 || s0 != s0); fc = !fn; /* 0x24a44: vcmp.f32 s0, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24a48: vmrs APSR_nzcv, fpscr */
    ; /* 0x24a4c: itt ne */
    if (!z) { s0 = s16; } /* 0x24a4e: vmovne.f32 s0, s16 */
    if (!z) { s0 = __builtin_sqrtf(s0); } /* 0x24a52: blne 0x242e0 */
    s0 = (s0 * s18); /* 0x24a56: vmul.f32 s0, s0, s18 */
    s17 = (s0 * s17); /* 0x24a5a: vmul.f32 s17, s0, s17 */
    s0 = s19; /* 0x24a5e: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, true); /* 0x24a62: bl 0x2399c */
    s1 = -2.000000e+00f; /* 0x24a66: vmov.f32 s1, #-2.000000e+00 */
    s5 = 1.000000e+00f; /* 0x24a6a: vmov.f32 s5, #1.000000e+00 */
    s7 = (s16 * s1); /* 0x24a6e: vmul.f32 s7, s16, s1 */
    s1 = (s16 + s5); /* 0x24a72: vadd.f32 s1, s16, s5 */
    s2 = (s16 - s5); /* 0x24a76: vsub.f32 s2, s16, s5 */
    r0 = (uintptr_t)((uint8_t *)state + 116); /* 0x24a7a: ldr r0, [pc, #0x80] */
    r1 = (uintptr_t)((uint8_t *)state + 72); /* 0x24a7c: ldr r1, [pc, #0x80] */
    s4 = s1; /* 0x24a7e: vmov.f32 s4, s1 */
    s3 = s1; /* 0x24a82: vmov.f32 s3, s1 */
    s4 = s4 - (s2 * s0); /* 0x24a86: vmls.f32 s4, s2, s0 */
    s6 = s2; /* 0x24a8a: vmov.f32 s6, s2 */
    s1 = s1 + (s2 * s0); /* 0x24a8e: vmla.f32 s1, s2, s0 */
    s6 = s6 + (s3 * s0); /* 0x24a92: vmla.f32 s6, s3, s0 */
    s2 = s2 - (s3 * s0); /* 0x24a96: vmls.f32 s2, s3, s0 */
    s3 = (s4 + s17); /* 0x24a9a: vadd.f32 s3, s4, s17 */
    s8 = (s1 + s17); /* 0x24a9e: vadd.f32 s8, s1, s17 */
    s9 = (s1 - s17); /* 0x24aa2: vsub.f32 s9, s1, s17 */
    s0 = (s5 / s3); /* 0x24aa6: vdiv.f32 s0, s5, s3 */
    s3 = (s8 * s16); /* 0x24aaa: vmul.f32 s3, s8, s16 */
    s6 = (s6 * s7); /* 0x24aae: vmul.f32 s6, s6, s7 */
    s1 = (s2 * s18); /* 0x24ab2: vmul.f32 s1, s2, s18 */
    s5 = (s9 * s16); /* 0x24ab6: vmul.f32 s5, s9, s16 */
    s2 = (s4 - s17); /* 0x24aba: vsub.f32 s2, s4, s17 */
    s3 = (s3 * s0); /* 0x24abe: vmul.f32 s3, s3, s0 */
    s4 = (s6 * s0); /* 0x24ac2: vmul.f32 s4, s6, s0 */
    s5 = (s5 * s0); /* 0x24ac6: vmul.f32 s5, s5, s0 */
    s1 = (s1 * s0); /* 0x24aca: vmul.f32 s1, s1, s0 */
    *(float *)(r0 + (0)) = s3; /* 0x24ace: vstr s3, [r0] */
    s0 = (s2 * s0); /* 0x24ad2: vmul.f32 s0, s2, s0 */
    *(float *)(r0 + (4)) = s4; /* 0x24ad6: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s5; /* 0x24ada: vstr s5, [r0, #8] */
    *(float *)(r1 + (0)) = s1; /* 0x24ade: vstr s1, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x24ae2: vstr s0, [r1, #4] */
    ; /* 0x24ae6: vpop {d8, d9} */
    return; /* 0x24aea: pop {r4, pc} */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x244c0: push {r4, lr} */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x244c2: ldr r3, [pc, #0x158] */
    r2 = 0x0; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x244c4: movs r2, #0x0 */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x244c6: ldr r4, [pc, #0x158] */
    r1 = (uintptr_t)((uint8_t *)state + 80); /* 0x244c8: ldr r1, [pc, #0x158] */
    ; /* 0x244ca: vpush {d8, d9} */
    r12 = *(uint16_t *)(r0 + (0)); /* 0x244ce: ldrh.w r12, [r0] */
    s1 = *(float *)(r3 + (0)); /* 0x244d2: vldr s1, [r3] */
    s0 = from_bits(r12); /* 0x244d6: vmov s0, r12 */
    s0 = (float)to_bits(s0); /* 0x244da: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x244de: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (44)) = s0; /* 0x244e2: vstr s0, [r4, #44] */
    r12 = *(uint16_t *)(r0 + (0x2)); /* 0x244e6: ldrh.w r12, [r0, #0x2] */
    s0 = from_bits(r12); /* 0x244ea: vmov s0, r12 */
    s0 = (float)to_bits(s0); /* 0x244ee: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x244f2: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (60)) = s0; /* 0x244f6: vstr s0, [r4, #60] */
    r0 = *(uint16_t *)(r0 + (0x4)); /* 0x244fa: ldrh r0, [r0, #0x4] */
    s0 = from_bits(r0); /* 0x244fc: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x24500: vcvt.f32.u32 s0, s0 */
    s1 = (s0 * s1); /* 0x24504: vmul.f32 s1, s0, s1 */
    *(float *)(r4 + (52)) = s1; /* 0x24508: vstr s1, [r4, #52] */
    *(AliasWord *)(r1 + (0xc)) = r2; /* 0x2450c: str r2, [r1, #0xc] */
    *(AliasWord *)(r1 + (0x10)) = r2; /* 0x2450e: str r2, [r1, #0x10] */
    *(AliasWord *)(r1 + (0x14)) = r2; /* 0x24510: str r2, [r1, #0x14] */
    *(AliasWord *)(r1 + (0x18)) = r2; /* 0x24512: str r2, [r1, #0x18] */
    *(AliasWord *)(r1 + (0x1c)) = r2; /* 0x24514: str r2, [r1, #0x1c] */
    *(AliasWord *)(r1 + (0x20)) = r2; /* 0x24516: str r2, [r1, #0x20] */
    *(AliasWord *)(r1 + (0x30)) = r2; /* 0x24518: str r2, [r1, #0x30] */
    *(AliasWord *)(r1 + (0x34)) = r2; /* 0x2451a: str r2, [r1, #0x34] */
    *(AliasWord *)(r1 + (0x38)) = r2; /* 0x2451c: str r2, [r1, #0x38] */
    *(AliasWord *)(r1 + (0x3c)) = r2; /* 0x2451e: str r2, [r1, #0x3c] */
    *(AliasWord *)(r1 + (0x40)) = r2; /* 0x24520: str r2, [r1, #0x40] */
    s2 = 0x1.9000000000000p+7f; /* 0x24522: vldr s2, [pc, #260] */
    s0 = 0x1.9000000000000p+6f; /* 0x24526: vldr s0, [pc, #260] */
    *(AliasWord *)(r1 + (0x44)) = r2; /* 0x2452a: str r2, [r1, #0x44] */
    s0 = s0 + (s1 * s2); /* 0x2452c: vmla.f32 s0, s1, s2 */
    s2 = 0x1.7c6f8c0000000p-16f; /* 0x24530: vldr s2, [pc, #252] */
    s1 = 0x1.921fb60000000p+2f; /* 0x24534: vldr s1, [pc, #252] */
    s0 = (s0 * s2); /* 0x24538: vmul.f32 s0, s0, s2 */
    s19 = (s0 * s1); /* 0x2453c: vmul.f32 s19, s0, s1 */
    s0 = s19; /* 0x24540: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, false); /* 0x24544: bl 0x24150 */
    s1 = 0x1.69fbe80000000p+0f; /* 0x24548: vldr s1, [pc, #236] */
    s17 = 1.000000e+00f; /* 0x2454c: vmov.f32 s17, #1.000000e+00 */
    s18 = (s0 / s1); /* 0x24550: vdiv.f32 s18, s0, s1 */
    s0 = (s18 + s17); /* 0x24554: vadd.f32 s0, s18, s17 */
    s16 = (s17 / s0); /* 0x24558: vdiv.f32 s16, s17, s0 */
    s0 = s19; /* 0x2455c: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, true); /* 0x24560: bl 0x2399c */
    s4 = (s0 + s17); /* 0x24564: vadd.f32 s4, s0, s17 */
    s3 = -2.000000e+00f; /* 0x24568: vmov.f32 s3, #-2.000000e+00 */
    s2 = -1.000000e+00f; /* 0x2456c: vmov.f32 s2, #-1.000000e+00 */
    s1 = 5.000000e-01f; /* 0x24570: vmov.f32 s1, #5.000000e-01 */
    s3 = (s0 * s3); /* 0x24574: vmul.f32 s3, s0, s3 */
    s2 = (s2 - s0); /* 0x24578: vsub.f32 s2, s2, s0 */
    s0 = (s4 * s1); /* 0x2457c: vmul.f32 s0, s4, s1 */
    r0 = (uintptr_t)((uint8_t *)state + 80); /* 0x24580: ldr r0, [pc, #0xa0] */
    r1 = r4 + (0x40); /* 0x24582: add.w r1, r4, #0x40 */
    s5 = (s17 - s18); /* 0x24586: vsub.f32 s5, s17, s18 */
    s1 = (s2 * s16); /* 0x2458a: vmul.f32 s1, s2, s16 */
    s0 = (s0 * s16); /* 0x2458e: vmul.f32 s0, s0, s16 */
    s2 = (s3 * s16); /* 0x24592: vmul.f32 s2, s3, s16 */
    s3 = (s5 * s16); /* 0x24596: vmul.f32 s3, s5, s16 */
    *(float *)(r0 + (0)) = s0; /* 0x2459a: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x2459e: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x245a2: vstr s0, [r0, #8] */
    *(float *)(r1 + (0)) = s2; /* 0x245a6: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x245aa: vstr s3, [r1, #4] */
    update_low_cut(); /* 0x245ae: bl 0x24a00 */
    s0 = 0x0.0p+0f; /* 0x245b2: vldr s0, [pc, #136] */
    s2 = 0x1.fd70a40000000p-1f; /* 0x245b6: vldr s2, [pc, #136] */
    *(float *)(r4 + (28)) = s0; /* 0x245ba: vstr s0, [r4, #28] */
    *(float *)(r4 + (32)) = s0; /* 0x245be: vstr s0, [r4, #32] */
    *(float *)(r4 + (24)) = s0; /* 0x245c2: vstr s0, [r4, #24] */
    s3 = 0x1.ff7cee0000000p-1f; /* 0x245c6: vldr s3, [pc, #124] */
    *(float *)(r4 + (20)) = s0; /* 0x245ca: vstr s0, [r4, #20] */
    *(float *)(r4 + (8)) = s2; /* 0x245ce: vstr s2, [r4, #8] */
    *(float *)(r4 + (12)) = s3; /* 0x245d2: vstr s3, [r4, #12] */
    *(float *)(r4 + (16)) = s0; /* 0x245d6: vstr s0, [r4, #16] */
    s0 = *(float *)(r4 + (60)); /* 0x245da: vldr s0, [r4, #60] */
    s4 = -0x1.9000000000000p+6f; /* 0x245de: vldr s4, [pc, #104] */
    s1 = 0x1.4eccc40000000p+2f; /* 0x245e2: vldr s1, [pc, #104] */
    s0 = (s17 - s0); /* 0x245e6: vsub.f32 s0, s17, s0 */
    s1 = -s1 + (s0 * s4); /* 0x245ea: vnmls.f32 s1, s0, s4 */
    s0 = 0x1.99999a0000000p-5f; /* 0x245ee: vldr s0, [pc, #96] */
    *(float *)(r4 + (4)) = s1; /* 0x245f2: vstr s1, [r4, #4] */
    s1 = (s1 * s0); /* 0x245f6: vmul.f32 s1, s1, s0 */
    s0 = 1.000000e+01f; /* 0x245fa: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x245fe: bl 0x23aec */
    *(float *)(r4 + (0)) = s0; /* 0x24602: vstr s0, [r4] */
    s1 = *(float *)(r4 + (44)); /* 0x24606: vldr s1, [r4, #44] */
    s0 = 1.000000e+01f; /* 0x2460a: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x2460e: bl 0x23aec */
    *(float *)(r4 + (36)) = s0; /* 0x24612: vstr s0, [r4, #36] */
    ; /* 0x24616: vpop {d8, d9} */
    return; /* 0x2461a: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x24654: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r7 = r1; /* 0x24658: mov r7, r1 */
    r10 = r0; /* 0x2465a: mov r10, r0 */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x2465c: ldr r0, [pc, #0x360] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x2465e: ldr r4, [pc, #0x364] */
    ; /* 0x24660: vpush {d8, d9, d10, d11} */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x24664: ldrh r1, [r2] */
    s1 = *(float *)(r0 + (0)); /* 0x24666: vldr s1, [r0] */
    s0 = from_bits(r1); /* 0x2466a: vmov s0, r1 */
    r11 = (uintptr_t)on;
    s2 = s1; /* 0x24672: vmov.f32 s2, s1 */
    s0 = (float)to_bits(s0); /* 0x24676: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x2467a: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (40)) = s0; /* 0x2467e: vstr s0, [r4, #40] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x24682: ldrh r1, [r2, #0x2] */
    s1 = from_bits(r1); /* 0x24684: vmov s1, r1 */
    s1 = (float)to_bits(s1); /* 0x24688: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s2); /* 0x2468c: vmul.f32 s1, s1, s2 */
    *(float *)(r4 + (56)) = s1; /* 0x24690: vstr s1, [r4, #56] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x24694: ldrh r1, [r2, #0x4] */
    s1 = from_bits(r1); /* 0x24696: vmov s1, r1 */
    s1 = (float)to_bits(s1); /* 0x2469a: vcvt.f32.u32 s1, s1 */
    s3 = (s1 * s2); /* 0x2469e: vmul.f32 s3, s1, s2 */
    *(float *)(r4 + (48)) = s3; /* 0x246a2: vstr s3, [r4, #48] */
    s2 = 0x1.89374c0000000p-9f; /* 0x246a6: vldr s2, [pc, #800] */
    s1 = *(float *)(r4 + (44)); /* 0x246aa: vldr s1, [r4, #44] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x246ae: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x246b2: vmrs APSR_nzcv, fpscr */
    if (z) { goto L246e4; } /* 0x246b6: beq 0x246e4 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x246b8: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x246bc: vmrs APSR_nzcv, fpscr */
    s4 = s2; /* 0x246c0: vmov.f32 s4, s2 */
    if (z || n != v) { goto L246d6; } /* 0x246c4: ble 0x246d6 */
    s1 = (s1 + s4); /* 0x246c6: vadd.f32 s1, s1, s4 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x246ca: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x246ce: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L246e8; } /* 0x246d2: ble 0x246e8 */
    goto L246e4; /* 0x246d4: b 0x246e4 */
L246d6: s1 = (s1 - s4); /* 0x246d6: vsub.f32 s1, s1, s4 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x246da: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x246de: vmrs APSR_nzcv, fpscr */
    if (c) { goto L246e8; } /* 0x246e2: bhs 0x246e8 */
L246e4: s1 = s0; /* 0x246e4: vmov.f32 s1, s0 */
L246e8: *(float *)(r4 + (44)) = s1; /* 0x246e8: vstr s1, [r4, #44] */
    s0 = *(float *)(r4 + (52)); /* 0x246ec: vldr s0, [r4, #52] */
    s1 = s3; /* 0x246f0: vmov.f32 s1, s3 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x246f4: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x246f8: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24726; } /* 0x246fc: beq 0x24726 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x246fe: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24702: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24718; } /* 0x24706: ble 0x24718 */
    s0 = (s0 + s2); /* 0x24708: vadd.f32 s0, s0, s2 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x2470c: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24710: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L2472a; } /* 0x24714: ble 0x2472a */
    goto L24726; /* 0x24716: b 0x24726 */
L24718: s0 = (s0 - s2); /* 0x24718: vsub.f32 s0, s0, s2 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x2471c: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24720: vmrs APSR_nzcv, fpscr */
    if (c) { goto L2472a; } /* 0x24724: bhs 0x2472a */
L24726: s0 = s1; /* 0x24726: vmov.f32 s0, s1 */
L2472a: s16 = 1.000000e+00f; /* 0x2472a: vmov.f32 s16, #1.000000e+00 */
    fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x2472e: vcmp.f32 s0, s3 */
    r8 = (uintptr_t)((uint8_t *)state + 80); /* 0x24732: ldr.w r8, [pc, #0x298] */
    n = fn; z = fz; c = fc; v = fv; /* 0x24736: vmrs APSR_nzcv, fpscr */
    r9 = (uintptr_t)((uint8_t *)state + 64); /* 0x2473a: ldr.w r9, [pc, #0x294] */
    *(float *)(r4 + (52)) = s0; /* 0x2473e: vstr s0, [r4, #52] */
    if (z) { goto L247c4; } /* 0x24742: beq 0x247c4 */
    s2 = 0x1.9000000000000p+7f; /* 0x24744: vldr s2, [pc, #652] */
    s1 = 0x1.9000000000000p+6f; /* 0x24748: vldr s1, [pc, #652] */
    s1 = s1 + (s0 * s2); /* 0x2474c: vmla.f32 s1, s0, s2 */
    s2 = 0x1.7c6f8c0000000p-16f; /* 0x24750: vldr s2, [pc, #648] */
    s0 = 0x1.921fb60000000p+2f; /* 0x24754: vldr s0, [pc, #648] */
    s1 = (s1 * s2); /* 0x24758: vmul.f32 s1, s1, s2 */
    s19 = (s1 * s0); /* 0x2475c: vmul.f32 s19, s1, s0 */
    s0 = s19; /* 0x24760: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, false); /* 0x24764: bl 0x24150 */
    s1 = 0x1.69fbe80000000p+0f; /* 0x24768: vldr s1, [pc, #632] */
    s18 = (s0 / s1); /* 0x2476c: vdiv.f32 s18, s0, s1 */
    s0 = (s18 + s16); /* 0x24770: vadd.f32 s0, s18, s16 */
    s17 = (s16 / s0); /* 0x24774: vdiv.f32 s17, s16, s0 */
    s0 = s19; /* 0x24778: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, true); /* 0x2477c: bl 0x2399c */
    s4 = (s0 + s16); /* 0x24780: vadd.f32 s4, s0, s16 */
    s2 = -2.000000e+00f; /* 0x24784: vmov.f32 s2, #-2.000000e+00 */
    s3 = -1.000000e+00f; /* 0x24788: vmov.f32 s3, #-1.000000e+00 */
    s1 = 5.000000e-01f; /* 0x2478c: vmov.f32 s1, #5.000000e-01 */
    s2 = (s0 * s2); /* 0x24790: vmul.f32 s2, s0, s2 */
    s5 = (s3 - s0); /* 0x24794: vsub.f32 s5, s3, s0 */
    s0 = (s4 * s1); /* 0x24798: vmul.f32 s0, s4, s1 */
    s3 = (s16 - s18); /* 0x2479c: vsub.f32 s3, s16, s18 */
    s2 = (s2 * s17); /* 0x247a0: vmul.f32 s2, s2, s17 */
    s1 = (s5 * s17); /* 0x247a4: vmul.f32 s1, s5, s17 */
    s0 = (s0 * s17); /* 0x247a8: vmul.f32 s0, s0, s17 */
    s3 = (s3 * s17); /* 0x247ac: vmul.f32 s3, s3, s17 */
    *(float *)(r8 + (0)) = s0; /* 0x247b0: vstr s0, [r8] */
    *(float *)(r8 + (4)) = s1; /* 0x247b4: vstr s1, [r8, #4] */
    *(float *)(r8 + (8)) = s0; /* 0x247b8: vstr s0, [r8, #8] */
    *(float *)(r9 + (0)) = s2; /* 0x247bc: vstr s2, [r9] */
    *(float *)(r9 + (4)) = s3; /* 0x247c0: vstr s3, [r9, #4] */
L247c4: s1 = *(float *)(r4 + (44)); /* 0x247c4: vldr s1, [r4, #44] */
    s0 = *(float *)(r4 + (40)); /* 0x247c8: vldr s0, [r4, #40] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x247cc: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x247d0: vmrs APSR_nzcv, fpscr */
    if (z) { goto L247e6; } /* 0x247d4: beq 0x247e6 */
    s0 = 1.000000e+01f; /* 0x247d6: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x247da: bl 0x23aec */
    *(float *)(r4 + (36)) = s0; /* 0x247de: vstr s0, [r4, #36] */
    update_low_cut(); /* 0x247e2: bl 0x24a00 */
L247e6: flags_sub(r7, 0x0, &n, &z, &c, &v); /* 0x247e6: cmp r7, #0x0 */
    r5 = 0x0; /* 0x247e8: mov.w r5, #0x0 */
    ; /* 0x247ec: itt le */
    ; /* 0x247ee: vpople {d8, d9, d10, d11} */
    if (z || n != v) { return; } /* 0x247f2: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s19 = -0x1.9000000000000p+6f; /* 0x247f6: vldr s19, [pc, #496] */
    s17 = 0x1.4eccc40000000p+2f; /* 0x247fa: vldr s17, [pc, #496] */
    s20 = 0x1.99999a0000000p-5f; /* 0x247fe: vldr s20, [pc, #496] */
    s18 = 0x0.0p+0f; /* 0x24802: vldr s18, [pc, #496] */
    ; /* 0x24806: nop  */
L24808: r0 = *(uint8_t *)(r11 + (0)); /* 0x24808: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x2480c: cmp r0, #0x0 */
    if (z) { goto L2490a; } /* 0x2480e: beq 0x2490a */
    s1 = *(float *)(r4 + (60)); /* 0x24810: vldr s1, [r4, #60] */
    s0 = *(float *)(r4 + (56)); /* 0x24814: vldr s0, [r4, #56] */
    r6 = r10 + (((uint32_t)r5 << 2)); /* 0x24818: add.w r6, r10, r5, lsl #2 */
    s21 = *(float *)(r6 + (0)); /* 0x2481c: vldr s21, [r6] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24820: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24824: vmrs APSR_nzcv, fpscr */
    s22 = __builtin_fabsf(s21); /* 0x24828: vabs.f32 s22, s21 */
    ; /* 0x2482c: it eq */
    if (z) { s0 = *(float *)(r4 + (0)); } /* 0x2482e: vldreq s0, [r4] */
    if (z) { goto L24858; } /* 0x24832: beq 0x24858 */
    *(float *)(r4 + (60)) = s0; /* 0x24834: vstr s0, [r4, #60] */
    s0 = (s16 - s0); /* 0x24838: vsub.f32 s0, s16, s0 */
    s1 = s17; /* 0x2483c: vmov.f32 s1, s17 */
    s1 = -s1 + (s0 * s19); /* 0x24840: vnmls.f32 s1, s0, s19 */
    s0 = 1.000000e+01f; /* 0x24844: vmov.f32 s0, #1.000000e+01 */
    *(float *)(r4 + (4)) = s1; /* 0x24848: vstr s1, [r4, #4] */
    s1 = (s1 * s20); /* 0x2484c: vmul.f32 s1, s1, s20 */
    s0 = stock_gain_pow10(s1); /* 0x24850: bl 0x23aec */
    *(float *)(r4 + (0)) = s0; /* 0x24854: vstr s0, [r4] */
L24858: fn = (s22 < s0); fz = (s22 == s0); fv = (s22 != s22 || s0 != s0); fc = !fn; /* 0x24858: vcmpe.f32 s22, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2485c: vmrs APSR_nzcv, fpscr */
    ; /* 0x24860: ite lo */
    if (!c) { *(float *)(r4 + (28)) = s18; } /* 0x24862: vstrlo s18, [r4, #28] */
    if (c) { *(float *)(r4 + (28)) = s16; } /* 0x24866: vstrhs s16, [r4, #28] */
    s0 = *(float *)(r4 + (28)); /* 0x2486a: vldr s0, [r4, #28] */
    s1 = *(float *)(r4 + (24)); /* 0x2486e: vldr s1, [r4, #24] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24872: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24876: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24896; } /* 0x2487a: ble 0x24896 */
    s2 = *(float *)(r4 + (8)); /* 0x2487c: vldr s2, [r4, #8] */
    s1 = (s2 * s1); /* 0x24880: vmul.f32 s1, s2, s1 */
    s2 = (s16 - s2); /* 0x24884: vsub.f32 s2, s16, s2 */
    s1 = s1 + (s2 * s0); /* 0x24888: vmla.f32 s1, s2, s0 */
    *(float *)(r4 + (32)) = s1; /* 0x2488c: vstr s1, [r4, #32] */
    *(float *)(r4 + (20)) = s18; /* 0x24890: vstr s18, [r4, #20] */
    goto L248de; /* 0x24894: b 0x248de */
L24896: s2 = *(float *)(r4 + (20)); /* 0x24896: vldr s2, [r4, #20] */
    s3 = *(float *)(r4 + (16)); /* 0x2489a: vldr s3, [r4, #16] */
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x2489e: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x248a2: vmrs APSR_nzcv, fpscr */
    if (c && !z) { goto L248b6; } /* 0x248a6: bhi 0x248b6 */
    s0 = (s2 + s16); /* 0x248a8: vadd.f32 s0, s2, s16 */
    *(float *)(r4 + (32)) = s1; /* 0x248ac: vstr s1, [r4, #32] */
    *(float *)(r4 + (20)) = s0; /* 0x248b0: vstr s0, [r4, #20] */
    goto L248de; /* 0x248b4: b 0x248de */
L248b6: fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x248b6: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x248ba: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L248de; } /* 0x248be: ble 0x248de */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x248c0: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x248c4: vmrs APSR_nzcv, fpscr */
    if (c && !z) { goto L248de; } /* 0x248c8: bhi 0x248de */
    s2 = *(float *)(r4 + (12)); /* 0x248ca: vldr s2, [r4, #12] */
    s1 = (s2 * s1); /* 0x248ce: vmul.f32 s1, s2, s1 */
    s2 = (s16 - s2); /* 0x248d2: vsub.f32 s2, s16, s2 */
    s1 = s1 + (s2 * s0); /* 0x248d6: vmla.f32 s1, s2, s0 */
    *(float *)(r4 + (32)) = s1; /* 0x248da: vstr s1, [r4, #32] */
L248de: s0 = *(float *)(r4 + (32)); /* 0x248de: vldr s0, [r4, #32] */
    r1 = (uintptr_t)((uint8_t *)state + 92); /* 0x248e2: ldr r1, [pc, #0x114] */
    *(float *)(r4 + (24)) = s0; /* 0x248e4: vstr s0, [r4, #24] */
    s1 = (s21 * s0); /* 0x248e8: vmul.f32 s1, s21, s0 */
    r0 = r1 + (0xc); /* 0x248ec: add.w r0, r1, #0xc */
    *(float *)(r1 + (0)) = s1; /* 0x248f0: vstr s1, [r1] */
    s0 = *(float *)(r8 + (0)); /* 0x248f4: vldr s0, [r8] */
    s9 = *(float *)(r8 + (4)); /* 0x248f8: vldr s9, [r8, #4] */
    s8 = *(float *)(r8 + (8)); /* 0x248fc: vldr s8, [r8, #8] */
    s7 = *(float *)(r1 + (8)); /* 0x24900: vldr s7, [r1, #8] */
    s5 = *(float *)(r9 + (0)); /* 0x24904: vldr s5, [r9] */
    goto L2490c; /* 0x24908: b 0x2490c */
L2490a: goto L249b0; /* 0x2490a: b 0x249b0 */
L2490c: s0 = (s1 * s0); /* 0x2490c: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r1 + (4)); /* 0x24910: vldr s3, [r1, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x24914: vldr s2, [r0, #4] */
    s6 = *(float *)(r9 + (4)); /* 0x24918: vldr s6, [r9, #4] */
    s0 = s0 + (s3 * s9); /* 0x2491c: vmla.f32 s0, s3, s9 */
    s4 = *(float *)(r0 + (8)); /* 0x24920: vldr s4, [r0, #8] */
    r3 = (uintptr_t)((uint8_t *)state + 72); /* 0x24924: ldr r3, [pc, #0xd4] */
    s0 = s0 + (s7 * s8); /* 0x24926: vmla.f32 s0, s7, s8 */
    s0 = s0 - (s2 * s5); /* 0x2492a: vmls.f32 s0, s2, s5 */
    s0 = s0 - (s4 * s6); /* 0x2492e: vmls.f32 s0, s4, s6 */
    *(float *)(r0 + (0)) = s0; /* 0x24932: vstr s0, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x24936: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x2493a: vstr s1, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x2493e: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x24942: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x24946: adds r0, #0x18 */
    r2 = r0 - (0xc); /* 0x24948: sub.w r2, r0, #0xc */
    *(float *)(r0 + (0)) = s0; /* 0x2494c: vstr s0, [r0] */
    s1 = *(float *)(r2 + (0)); /* 0x24950: vldr s1, [r2] */
    s9 = *(float *)(r2 + (4)); /* 0x24954: vldr s9, [r2, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x24958: vldr s3, [r0, #4] */
    s1 = (s0 * s1); /* 0x2495c: vmul.f32 s1, s0, s1 */
    s8 = *(float *)(r2 + (8)); /* 0x24960: vldr s8, [r2, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x24964: vldr s7, [r0, #8] */
    r1 = r0 + (0xc); /* 0x24968: add.w r1, r0, #0xc */
    s1 = s1 + (s3 * s9); /* 0x2496c: vmla.f32 s1, s3, s9 */
    s5 = *(float *)(r3 + (0)); /* 0x24970: vldr s5, [r3] */
    s2 = *(float *)(r1 + (4)); /* 0x24974: vldr s2, [r1, #4] */
    s6 = *(float *)(r3 + (4)); /* 0x24978: vldr s6, [r3, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x2497c: vldr s4, [r1, #8] */
    s1 = s1 + (s7 * s8); /* 0x24980: vmla.f32 s1, s7, s8 */
    s1 = s1 - (s2 * s5); /* 0x24984: vmls.f32 s1, s2, s5 */
    s1 = s1 - (s4 * s6); /* 0x24988: vmls.f32 s1, s4, s6 */
    *(float *)(r1 + (0)) = s1; /* 0x2498c: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x24990: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x24994: vstr s0, [r0, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x24998: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x2499c: vstr s1, [r1, #4] */
    s0 = *(float *)(r4 + (36)); /* 0x249a0: vldr s0, [r4, #36] */
    s0 = (s1 * s0); /* 0x249a4: vmul.f32 s0, s1, s0 */
    *(float *)(r6 + (0)) = s0; /* 0x249a8: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x249ac: vstr s0, [r6, #4] */
L249b0: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x249b0: adds r5, r5, #0x2 */
    flags_sub(r5, r7, &n, &z, &c, &v); /* 0x249b2: cmp r5, r7 */
    if (n != v) { goto L24808; } /* 0x249b4: blt.w 0x24808 */
    ; /* 0x249b8: vpop {d8, d9, d10, d11} */
    return; /* 0x249bc: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
