/* C transcription of SmartGate. Stock FX1 SHA-256: e08828f040b08d73dd54688abad477321cf946a2c8a9b72052dd3d0417aa6265 */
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
    uintptr_t r0 = 0, r1 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s2 = 0, s3 = 0, s4 = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x2404c: push {r4, lr} */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x2404e: ldr r1, [pc, #0x84] */
    s2 = 1.000000e+00f; /* 0x24050: vmov.f32 s2, #1.000000e+00 */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x24054: ldr r4, [pc, #0x88] */
    s1 = -0x1.9000000000000p+6f; /* 0x24056: vldr s1, [pc, #128] */
    ; /* 0x2405a: vpush {d8} */
    r0 = *(uint16_t *)(r0 + (0)); /* 0x2405e: ldrh r0, [r0] */
    s3 = *(float *)(r1 + (0)); /* 0x24060: vldr s3, [r1] */
    s0 = from_bits(r0); /* 0x24064: vmov s0, r0 */
    s16 = 0x0.0p+0f; /* 0x24068: vldr s16, [pc, #112] */
    s0 = (float)to_bits(s0); /* 0x2406c: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s3); /* 0x24070: vmul.f32 s0, s0, s3 */
    *(float *)(r4 + (48)) = s0; /* 0x24074: vstr s0, [r4, #48] */
    s2 = (s2 - s0); /* 0x24078: vsub.f32 s2, s2, s0 */
    *(float *)(r4 + (32)) = s16; /* 0x2407c: vstr s16, [r4, #32] */
    *(float *)(r4 + (36)) = s16; /* 0x24080: vstr s16, [r4, #36] */
    *(float *)(r4 + (40)) = s16; /* 0x24084: vstr s16, [r4, #40] */
    s0 = (s2 * s1); /* 0x24088: vmul.f32 s0, s2, s1 */
    s2 = 2.000000e+01f; /* 0x2408c: vmov.f32 s2, #2.000000e+01 */
    *(float *)(r4 + (28)) = s16; /* 0x24090: vstr s16, [r4, #28] */
    *(float *)(r4 + (4)) = s0; /* 0x24094: vstr s0, [r4, #4] */
    s1 = (s0 / s2); /* 0x24098: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x2409c: vmov.f32 s0, #1.000000e+01 */
    s0 = gate_threshold(state[12]); /* 0x240a0: bl 0x2399c */
    s1 = 0x1.89374c0000000p-9f; /* 0x240a4: vldr s1, [pc, #60] */
    s2 = 0x1.f78d500000000p-1f; /* 0x240a8: vldr s2, [pc, #60] */
    *(float *)(r4 + (0)) = s0; /* 0x240ac: vstr s0, [r4] */
    s3 = 0x1.99999a0000000p-4f; /* 0x240b0: vldr s3, [pc, #56] */
    *(float *)(r4 + (8)) = s1; /* 0x240b4: vstr s1, [r4, #8] */
    s4 = 0x1.ffbe760000000p-1f; /* 0x240b8: vldr s4, [pc, #52] */
    *(float *)(r4 + (12)) = s2; /* 0x240bc: vstr s2, [r4, #12] */
    *(float *)(r4 + (16)) = s3; /* 0x240c0: vstr s3, [r4, #16] */
    *(float *)(r4 + (20)) = s4; /* 0x240c4: vstr s4, [r4, #20] */
    *(float *)(r4 + (24)) = s16; /* 0x240c8: vstr s16, [r4, #24] */
    ; /* 0x240cc: vpop {d8} */
    return; /* 0x240d0: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s3 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x240f4: push.w {r4, r5, r6, r7, r8, r9, r10, lr} */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x240f8: ldr r4, [pc, #0x138] */
    r8 = r0; /* 0x240fa: mov r8, r0 */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x240fc: subs r7, r1, #0x0 */
    ; /* 0x240fe: vpush {d8, d9, d10} */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x24102: ldrh r0, [r2] */
    s17 = 0x0.0p+0f; /* 0x24104: vldr s17, [pc, #304] */
    s0 = from_bits(r0); /* 0x24108: vmov s0, r0 */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x2410c: ldr r0, [pc, #0x12c] */
    r5 = 0x0; /* 0x2410e: mov.w r5, #0x0 */
    r9 = (uintptr_t)on;
    s0 = (float)to_bits(s0); /* 0x24116: vcvt.f32.u32 s0, s0 */
    s1 = *(float *)(r0 + (0)); /* 0x2411a: vldr s1, [r0] */
    s0 = (s0 * s1); /* 0x2411e: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (44)) = s0; /* 0x24122: vstr s0, [r4, #44] */
    ; /* 0x24126: itt le */
    ; /* 0x24128: vpople {d8, d9, d10} */
    if (z || n != v) { return; } /* 0x2412c: pople.w {r4, r5, r6, r7, r8, r9, r10, pc} */
    s20 = -0x1.9000000000000p+6f; /* 0x24130: vldr s20, [pc, #268] */
    s21 = 2.000000e+01f; /* 0x24134: vmov.f32 s21, #2.000000e+01 */
    s16 = 1.000000e+00f; /* 0x24138: vmov.f32 s16, #1.000000e+00 */
L2413c: r0 = *(uint8_t *)(r9 + (0)); /* 0x2413c: ldrb.w r0, [r9] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x24140: cmp r0, #0x0 */
    if (z) { goto L24224; } /* 0x24142: beq 0x24224 */
    s1 = *(float *)(r4 + (48)); /* 0x24144: vldr s1, [r4, #48] */
    s0 = *(float *)(r4 + (44)); /* 0x24148: vldr s0, [r4, #44] */
    r6 = r8 + (((uint32_t)r5 << 2)); /* 0x2414c: add.w r6, r8, r5, lsl #2 */
    s18 = *(float *)(r6 + (0)); /* 0x24150: vldr s18, [r6] */
    s19 = *(float *)(r6 + (4)); /* 0x24154: vldr s19, [r6, #4] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24158: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2415c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24182; } /* 0x24160: beq 0x24182 */
    *(float *)(r4 + (48)) = s0; /* 0x24162: vstr s0, [r4, #48] */
    s0 = (s16 - s0); /* 0x24166: vsub.f32 s0, s16, s0 */
    s0 = (s0 * s20); /* 0x2416a: vmul.f32 s0, s0, s20 */
    *(float *)(r4 + (4)) = s0; /* 0x2416e: vstr s0, [r4, #4] */
    s1 = (s0 / s21); /* 0x24172: vdiv.f32 s1, s0, s21 */
    s0 = 1.000000e+01f; /* 0x24176: vmov.f32 s0, #1.000000e+01 */
    s0 = gate_threshold(state[12]); /* 0x2417a: bl 0x2399c */
    *(float *)(r4 + (0)) = s0; /* 0x2417e: vstr s0, [r4] */
L24182: s1 = *(float *)(r4 + (0)); /* 0x24182: vldr s1, [r4] */
    s0 = __builtin_fabsf(s19); /* 0x24186: vabs.f32 s0, s19 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x2418a: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2418e: vmrs APSR_nzcv, fpscr */
    ; /* 0x24192: ite lo */
    if (!c) { *(float *)(r4 + (32)) = s17; } /* 0x24194: vstrlo s17, [r4, #32] */
    if (c) { *(float *)(r4 + (32)) = s16; } /* 0x24198: vstrhs s16, [r4, #32] */
    s1 = *(float *)(r4 + (32)); /* 0x2419c: vldr s1, [r4, #32] */
    s0 = *(float *)(r4 + (40)); /* 0x241a0: vldr s0, [r4, #40] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x241a4: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x241a8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L241c8; } /* 0x241ac: ble 0x241c8 */
    s2 = *(float *)(r4 + (12)); /* 0x241ae: vldr s2, [r4, #12] */
    s0 = (s2 * s0); /* 0x241b2: vmul.f32 s0, s2, s0 */
    s2 = (s16 - s2); /* 0x241b6: vsub.f32 s2, s16, s2 */
    s0 = s0 + (s2 * s1); /* 0x241ba: vmla.f32 s0, s2, s1 */
    *(float *)(r4 + (36)) = s0; /* 0x241be: vstr s0, [r4, #36] */
    *(float *)(r4 + (28)) = s17; /* 0x241c2: vstr s17, [r4, #28] */
    goto L24210; /* 0x241c6: b 0x24210 */
L241c8: s2 = *(float *)(r4 + (28)); /* 0x241c8: vldr s2, [r4, #28] */
    s3 = *(float *)(r4 + (24)); /* 0x241cc: vldr s3, [r4, #24] */
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x241d0: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x241d4: vmrs APSR_nzcv, fpscr */
    if (c && !z) { goto L241e8; } /* 0x241d8: bhi 0x241e8 */
    s1 = (s2 + s16); /* 0x241da: vadd.f32 s1, s2, s16 */
    *(float *)(r4 + (36)) = s0; /* 0x241de: vstr s0, [r4, #36] */
    *(float *)(r4 + (28)) = s1; /* 0x241e2: vstr s1, [r4, #28] */
    goto L24210; /* 0x241e6: b 0x24210 */
L241e8: fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x241e8: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x241ec: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24210; } /* 0x241f0: ble 0x24210 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x241f2: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x241f6: vmrs APSR_nzcv, fpscr */
    if (c && !z) { goto L24210; } /* 0x241fa: bhi 0x24210 */
    s2 = *(float *)(r4 + (20)); /* 0x241fc: vldr s2, [r4, #20] */
    s0 = (s2 * s0); /* 0x24200: vmul.f32 s0, s2, s0 */
    s2 = (s16 - s2); /* 0x24204: vsub.f32 s2, s16, s2 */
    s0 = s0 + (s2 * s1); /* 0x24208: vmla.f32 s0, s2, s1 */
    *(float *)(r4 + (36)) = s0; /* 0x2420c: vstr s0, [r4, #36] */
L24210: s1 = *(float *)(r4 + (36)); /* 0x24210: vldr s1, [r4, #36] */
    *(float *)(r4 + (40)) = s1; /* 0x24214: vstr s1, [r4, #40] */
    s0 = (s18 * s1); /* 0x24218: vmul.f32 s0, s18, s1 */
    *(float *)(r6 + (0)) = s0; /* 0x2421c: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x24220: vstr s0, [r6, #4] */
L24224: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x24224: adds r5, r5, #0x2 */
    flags_sub(r5, r7, &n, &z, &c, &v); /* 0x24226: cmp r5, r7 */
    if (n != v) { goto L2413c; } /* 0x24228: blt 0x2413c */
    ; /* 0x2422a: vpop {d8, d9, d10} */
    return; /* 0x2422e: pop.w {r4, r5, r6, r7, r8, r9, r10, pc} */
}

AMPERO_EFFECT(init, process);
