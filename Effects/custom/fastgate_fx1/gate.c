/* C transcription of FastGate. Stock FX1 SHA-256: 91bda7778346a9604ecf0f28be577ce83e555cd71e60eaa69810050189dcab12 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[16];

#include "../stock_gate_threshold.h"
static const float knob_curve[] = {
    0x1.0101020000000p-8f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s2 = 0, s3 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x2404c: push {r4, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x2404e: ldr r2, [pc, #0xa8] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x24050: ldr r4, [pc, #0xa8] */
    s1 = 1.000000e+00f; /* 0x24052: vmov.f32 s1, #1.000000e+00 */
    s2 = -0x1.9000000000000p+6f; /* 0x24056: vldr s2, [pc, #168] */
    ; /* 0x2405a: vpush {d8} */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x2405e: ldrh r1, [r0] */
    s3 = *(float *)(r2 + (0)); /* 0x24060: vldr s3, [r2] */
    s0 = from_bits(r1); /* 0x24064: vmov s0, r1 */
    s16 = 0x0.0p+0f; /* 0x24068: vldr s16, [pc, #152] */
    s0 = (float)to_bits(s0); /* 0x2406c: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s3); /* 0x24070: vmul.f32 s0, s0, s3 */
    *(float *)(r4 + (48)) = s0; /* 0x24074: vstr s0, [r4, #48] */
    r0 = *(uint16_t *)(r0 + (0x2)); /* 0x24078: ldrh r0, [r0, #0x2] */
    s0 = (s1 - s0); /* 0x2407a: vsub.f32 s0, s1, s0 */
    s1 = from_bits(r0); /* 0x2407e: vmov s1, r0 */
    s0 = (s0 * s2); /* 0x24082: vmul.f32 s0, s0, s2 */
    s1 = (float)to_bits(s1); /* 0x24086: vcvt.f32.u32 s1, s1 */
    s2 = 2.000000e+01f; /* 0x2408a: vmov.f32 s2, #2.000000e+01 */
    *(float *)(r4 + (56)) = s1; /* 0x2408e: vstr s1, [r4, #56] */
    s1 = (s0 / s2); /* 0x24092: vdiv.f32 s1, s0, s2 */
    *(float *)(r4 + (32)) = s16; /* 0x24096: vstr s16, [r4, #32] */
    *(float *)(r4 + (36)) = s16; /* 0x2409a: vstr s16, [r4, #36] */
    *(float *)(r4 + (40)) = s16; /* 0x2409e: vstr s16, [r4, #40] */
    *(float *)(r4 + (28)) = s16; /* 0x240a2: vstr s16, [r4, #28] */
    *(float *)(r4 + (4)) = s0; /* 0x240a6: vstr s0, [r4, #4] */
    s0 = 1.000000e+01f; /* 0x240aa: vmov.f32 s0, #1.000000e+01 */
    s0 = gate_threshold(state[12]); /* 0x240ae: bl 0x2399c */
    s1 = 0x1.0624de0000000p-10f; /* 0x240b2: vldr s1, [pc, #84] */
    s2 = 0x1.e71de60000000p-1f; /* 0x240b6: vldr s2, [pc, #84] */
    *(float *)(r4 + (0)) = s0; /* 0x240ba: vstr s0, [r4] */
    *(float *)(r4 + (8)) = s1; /* 0x240be: vstr s1, [r4, #8] */
    *(float *)(r4 + (12)) = s2; /* 0x240c2: vstr s2, [r4, #12] */
    s0 = *(float *)(r4 + (56)); /* 0x240c6: vldr s0, [r4, #56] */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x240ca: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240ce: vmrs APSR_nzcv, fpscr */
    ; /* 0x240d2: ittee eq */
    if (z) { s0 = 0x1.47ae140000000p-6f; } /* 0x240d4: vldreq s0, [pc, #56] */
    if (z) { s1 = 0x1.feb8520000000p-1f; } /* 0x240d8: vldreq s1, [pc, #56] */
    if (!z) { s0 = 0x1.99999a0000000p-3f; } /* 0x240dc: vldrne s0, [pc, #56] */
    if (!z) { s1 = 0x1.ffe5ca0000000p-1f; } /* 0x240e0: vldrne s1, [pc, #56] */
    *(float *)(r4 + (16)) = s0; /* 0x240e4: vstr s0, [r4, #16] */
    *(float *)(r4 + (20)) = s1; /* 0x240e8: vstr s1, [r4, #20] */
    *(float *)(r4 + (24)) = s16; /* 0x240ec: vstr s16, [r4, #24] */
    ; /* 0x240f0: vpop {d8} */
    return; /* 0x240f4: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s3 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x24120: push.w {r4, r5, r6, r7, r8, r9, r10, lr} */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x24124: ldr r5, [pc, #0x18c] */
    r8 = r0; /* 0x24126: mov r8, r0 */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x24128: subs r7, r1, #0x0 */
    ; /* 0x2412a: vpush {d8, d9, d10, d11, d12} */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x2412e: ldrh r0, [r2] */
    s17 = 0x0.0p+0f; /* 0x24130: vldr s17, [pc, #388] */
    s0 = from_bits(r0); /* 0x24134: vmov s0, r0 */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x24138: ldr r0, [pc, #0x180] */
    r4 = 0x0; /* 0x2413a: mov.w r4, #0x0 */
    r9 = (uintptr_t)on;
    s0 = (float)to_bits(s0); /* 0x24142: vcvt.f32.u32 s0, s0 */
    s1 = *(float *)(r0 + (0)); /* 0x24146: vldr s1, [r0] */
    s0 = (s0 * s1); /* 0x2414a: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (44)) = s0; /* 0x2414e: vstr s0, [r5, #44] */
    r0 = *(uint16_t *)(r2 + (0x2)); /* 0x24152: ldrh r0, [r2, #0x2] */
    s0 = from_bits(r0); /* 0x24154: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x24158: vcvt.f32.u32 s0, s0 */
    *(float *)(r5 + (52)) = s0; /* 0x2415c: vstr s0, [r5, #52] */
    ; /* 0x24160: itt le */
    ; /* 0x24162: vpople {d8, d9, d10, d11, d12} */
    if (z || n != v) { return; } /* 0x24166: pople.w {r4, r5, r6, r7, r8, r9, r10, pc} */
    s19 = -0x1.9000000000000p+6f; /* 0x2416a: vldr s19, [pc, #340] */
    s20 = 2.000000e+01f; /* 0x2416e: vmov.f32 s20, #2.000000e+01 */
    s21 = 0x1.47ae140000000p-6f; /* 0x24172: vldr s21, [pc, #336] */
    s22 = 0x1.feb8520000000p-1f; /* 0x24176: vldr s22, [pc, #336] */
    s23 = 0x1.99999a0000000p-3f; /* 0x2417a: vldr s23, [pc, #336] */
    s24 = 0x1.ffe5ca0000000p-1f; /* 0x2417e: vldr s24, [pc, #336] */
    s16 = 1.000000e+00f; /* 0x24182: vmov.f32 s16, #1.000000e+00 */
    ; /* 0x24186: nop  */
L24188: r0 = *(uint8_t *)(r9 + (0)); /* 0x24188: ldrb.w r0, [r9] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x2418c: cmp r0, #0x0 */
    if (z) { goto L2428a; } /* 0x2418e: beq 0x2428a */
    s1 = *(float *)(r5 + (48)); /* 0x24190: vldr s1, [r5, #48] */
    s0 = *(float *)(r5 + (44)); /* 0x24194: vldr s0, [r5, #44] */
    r6 = r8 + (((uint32_t)r4 << 2)); /* 0x24198: add.w r6, r8, r4, lsl #2 */
    s18 = *(float *)(r6 + (0)); /* 0x2419c: vldr s18, [r6] */
    s25 = *(float *)(r6 + (4)); /* 0x241a0: vldr s25, [r6, #4] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x241a4: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x241a8: vmrs APSR_nzcv, fpscr */
    if (z) { goto L241ce; } /* 0x241ac: beq 0x241ce */
    *(float *)(r5 + (48)) = s0; /* 0x241ae: vstr s0, [r5, #48] */
    s0 = (s16 - s0); /* 0x241b2: vsub.f32 s0, s16, s0 */
    s0 = (s0 * s19); /* 0x241b6: vmul.f32 s0, s0, s19 */
    *(float *)(r5 + (4)) = s0; /* 0x241ba: vstr s0, [r5, #4] */
    s1 = (s0 / s20); /* 0x241be: vdiv.f32 s1, s0, s20 */
    s0 = 1.000000e+01f; /* 0x241c2: vmov.f32 s0, #1.000000e+01 */
    s0 = gate_threshold(state[12]); /* 0x241c6: bl 0x2399c */
    *(float *)(r5 + (0)) = s0; /* 0x241ca: vstr s0, [r5] */
L241ce: s1 = *(float *)(r5 + (56)); /* 0x241ce: vldr s1, [r5, #56] */
    s0 = *(float *)(r5 + (52)); /* 0x241d2: vldr s0, [r5, #52] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x241d6: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x241da: vmrs APSR_nzcv, fpscr */
    if (z) { goto L241fe; } /* 0x241de: beq 0x241fe */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x241e0: vcmpe.f32 s0, #0 */
    *(float *)(r5 + (56)) = s0; /* 0x241e4: vstr s0, [r5, #56] */
    n = fn; z = fz; c = fc; v = fv; /* 0x241e8: vmrs APSR_nzcv, fpscr */
    ; /* 0x241ec: ittee eq */
    if (z) { *(float *)(r5 + (16)) = s21; } /* 0x241ee: vstreq s21, [r5, #16] */
    if (z) { *(float *)(r5 + (20)) = s22; } /* 0x241f2: vstreq s22, [r5, #20] */
    if (!z) { *(float *)(r5 + (16)) = s23; } /* 0x241f6: vstrne s23, [r5, #16] */
    if (!z) { *(float *)(r5 + (20)) = s24; } /* 0x241fa: vstrne s24, [r5, #20] */
L241fe: s0 = __builtin_fabsf(s25); /* 0x241fe: vabs.f32 s0, s25 */
    s1 = *(float *)(r5 + (0)); /* 0x24202: vldr s1, [r5] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24206: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2420a: vmrs APSR_nzcv, fpscr */
    ; /* 0x2420e: ite lo */
    if (!c) { *(float *)(r5 + (32)) = s17; } /* 0x24210: vstrlo s17, [r5, #32] */
    if (c) { *(float *)(r5 + (32)) = s16; } /* 0x24214: vstrhs s16, [r5, #32] */
    s0 = *(float *)(r5 + (32)); /* 0x24218: vldr s0, [r5, #32] */
    s1 = *(float *)(r5 + (40)); /* 0x2421c: vldr s1, [r5, #40] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24220: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24224: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24244; } /* 0x24228: ble 0x24244 */
    s2 = *(float *)(r5 + (12)); /* 0x2422a: vldr s2, [r5, #12] */
    s1 = (s2 * s1); /* 0x2422e: vmul.f32 s1, s2, s1 */
    s2 = (s16 - s2); /* 0x24232: vsub.f32 s2, s16, s2 */
    s1 = s1 + (s2 * s0); /* 0x24236: vmla.f32 s1, s2, s0 */
    *(float *)(r5 + (36)) = s1; /* 0x2423a: vstr s1, [r5, #36] */
    *(float *)(r5 + (28)) = s17; /* 0x2423e: vstr s17, [r5, #28] */
    goto L24290; /* 0x24242: b 0x24290 */
L24244: s2 = *(float *)(r5 + (28)); /* 0x24244: vldr s2, [r5, #28] */
    s3 = *(float *)(r5 + (24)); /* 0x24248: vldr s3, [r5, #24] */
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x2424c: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24250: vmrs APSR_nzcv, fpscr */
    if (c && !z) { goto L24264; } /* 0x24254: bhi 0x24264 */
    s0 = (s2 + s16); /* 0x24256: vadd.f32 s0, s2, s16 */
    *(float *)(r5 + (36)) = s1; /* 0x2425a: vstr s1, [r5, #36] */
    *(float *)(r5 + (28)) = s0; /* 0x2425e: vstr s0, [r5, #28] */
    goto L24290; /* 0x24262: b 0x24290 */
L24264: fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x24264: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24268: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24290; } /* 0x2426c: ble 0x24290 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x2426e: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24272: vmrs APSR_nzcv, fpscr */
    if (c && !z) { goto L24290; } /* 0x24276: bhi 0x24290 */
    s2 = *(float *)(r5 + (20)); /* 0x24278: vldr s2, [r5, #20] */
    s1 = (s2 * s1); /* 0x2427c: vmul.f32 s1, s2, s1 */
    s2 = (s16 - s2); /* 0x24280: vsub.f32 s2, s16, s2 */
    s1 = s1 + (s2 * s0); /* 0x24284: vmla.f32 s1, s2, s0 */
    goto L2428c; /* 0x24288: b 0x2428c */
L2428a: goto L242a4; /* 0x2428a: b 0x242a4 */
L2428c: *(float *)(r5 + (36)) = s1; /* 0x2428c: vstr s1, [r5, #36] */
L24290: s1 = *(float *)(r5 + (36)); /* 0x24290: vldr s1, [r5, #36] */
    *(float *)(r5 + (40)) = s1; /* 0x24294: vstr s1, [r5, #40] */
    s0 = (s18 * s1); /* 0x24298: vmul.f32 s0, s18, s1 */
    *(float *)(r6 + (0)) = s0; /* 0x2429c: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x242a0: vstr s0, [r6, #4] */
L242a4: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x242a4: adds r4, r4, #0x2 */
    flags_sub(r4, r7, &n, &z, &c, &v); /* 0x242a6: cmp r4, r7 */
    if (n != v) { goto L24188; } /* 0x242a8: blt.w 0x24188 */
    ; /* 0x242ac: vpop {d8, d9, d10, d11, d12} */
    return; /* 0x242b0: pop.w {r4, r5, r6, r7, r8, r9, r10, pc} */
}

AMPERO_EFFECT(init, process);
