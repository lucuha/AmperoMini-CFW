typedef uint32_t ClassicWord __attribute__((__may_alias__));
#include "../stock_soft_double.h"
#include "../stock_exp2.h"
#include "../stock_lfo.h"

static float track_period(float sample, float ratio)
{
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s28 = 0, s29 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    s0 = sample;
    s1 = ratio;
    ; /* 0x25230: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x25234: ldr r4, [pc, #0x3f8] */
    r7 = 0x0; z = (r7 == 0); n = ((int32_t)r7 < 0); /* 0x25236: movs r7, #0x0 */
    r6 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x25238: ldr r6, [pc, #0x3f8] */
    ; /* 0x2523a: vpush {d8, d9, d10, d11, d12, d13, d14} */
    s16 = s1; /* 0x2523e: vmov.f32 s16, s1 */
    s18 = 0x0.0p+0f; /* 0x25242: vldr s18, [pc, #1012] */
    r12 = *(ClassicWord *)(r4 + (0x30)); /* 0x25246: ldr.w r12, [r4, #0x30] */
    r5 = r4 + (0x98); /* 0x2524a: add.w r5, r4, #0x98 */
    r0 = r6 + (((intptr_t)(int32_t)((uint32_t)r12 << 2))); /* 0x2524e: add.w r0, r6, r12, lsl #2 */
    *(float *)(r0 + (0)) = s0; /* 0x25252: vstr s0, [r0] */
    { const uintptr_t pair = r4 + (68); r10 = *(const ClassicWord *)pair; r1 = *(const ClassicWord *)(pair + 4); } /* 0x25256: ldrd r10, r1, [r4, #68] */
    r0 = r4; /* 0x2525a: mov r0, r4 */
    r2 = r12 - (r10); /* 0x2525c: sub.w r2, r12, r10 */
    flags_sub(r1, 0x0, &n, &z, &c, &v); /* 0x25260: cmp r1, #0x0 */
    r8 = *(ClassicWord *)(r0 + (0x94)); /* 0x25262: ldr.w r8, [r0, #0x94] */
    r0 = r6 + (((intptr_t)(int32_t)((uint32_t)r2 << 2))); /* 0x25266: add.w r0, r6, r2, lsl #2 */
    s3 = *(float *)(r0 + (8)); /* 0x2526a: vldr s3, [r0, #8] */
    s2 = *(float *)(r0 + (4)); /* 0x2526e: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (0)); /* 0x25272: vldr s4, [r0] */
    s0 = *(float *)(r0 + (-4)); /* 0x25276: vldr s0, [r0, #-4] */
    s6 = *(float *)(r0 + (-8)); /* 0x2527a: vldr s6, [r0, #-8] */
    s1 = *(float *)(r0 + (-12)); /* 0x2527e: vldr s1, [r0, #-12] */
    s5 = *(float *)(r0 + (-16)); /* 0x25282: vldr s5, [r0, #-16] */
    if (!z) { goto L25382; } /* 0x25286: bne 0x25382 */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x25288: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2528c: vmrs APSR_nzcv, fpscr */
    ; /* 0x25290: itt gt */
    if (!z && n == v) { fn = (s0 < s6); fz = (s0 == s6); fv = (s0 != s0 || s6 != s6); fc = !fn; } /* 0x25292: vcmpegt.f32 s0, s6 */
    if (!z && n == v) { n = fn; z = fz; c = fc; v = fv; } /* 0x25296: vmrsgt APSR_nzcv, fpscr */
    if (z || n != v) { goto L252cc; } /* 0x2529a: ble 0x252cc */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x2529c: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x252a0: vmrs APSR_nzcv, fpscr */
    ; /* 0x252a4: itt gt */
    if (!z && n == v) { fn = (s0 < s5); fz = (s0 == s5); fv = (s0 != s0 || s5 != s5); fc = !fn; } /* 0x252a6: vcmpegt.f32 s0, s5 */
    if (!z && n == v) { n = fn; z = fz; c = fc; v = fv; } /* 0x252aa: vmrsgt APSR_nzcv, fpscr */
    if (z || n != v) { goto L252cc; } /* 0x252ae: ble 0x252cc */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x252b0: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x252b4: vmrs APSR_nzcv, fpscr */
    ; /* 0x252b8: itttt gt */
    if (!z && n == v) { fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; } /* 0x252ba: vcmpegt.f32 s0, s3 */
    if (!z && n == v) { n = fn; z = fz; c = fc; v = fv; } /* 0x252be: vmrsgt APSR_nzcv, fpscr */
    if (!z && n == v) { fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; } /* 0x252c2: vcmpegt.f32 s0, #0 */
    if (!z && n == v) { n = fn; z = fz; c = fc; v = fv; } /* 0x252c6: vmrsgt APSR_nzcv, fpscr */
    if (!z && n == v) { goto L25310; } /* 0x252ca: bgt 0x25310 */
L252cc: fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x252cc: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x252d0: vmrs APSR_nzcv, fpscr */
    ; /* 0x252d4: itt lo */
    if (!c) { fn = (s0 < s6); fz = (s0 == s6); fv = (s0 != s0 || s6 != s6); fc = !fn; } /* 0x252d6: vcmpelo.f32 s0, s6 */
    if (!c) { n = fn; z = fz; c = fc; v = fv; } /* 0x252da: vmrslo APSR_nzcv, fpscr */
    if (c) { goto L25382; } /* 0x252de: bhs 0x25382 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x252e0: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x252e4: vmrs APSR_nzcv, fpscr */
    ; /* 0x252e8: itt lo */
    if (!c) { fn = (s0 < s5); fz = (s0 == s5); fv = (s0 != s0 || s5 != s5); fc = !fn; } /* 0x252ea: vcmpelo.f32 s0, s5 */
    if (!c) { n = fn; z = fz; c = fc; v = fv; } /* 0x252ee: vmrslo APSR_nzcv, fpscr */
    if (c) { goto L25382; } /* 0x252f2: bhs 0x25382 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x252f4: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x252f8: vmrs APSR_nzcv, fpscr */
    ; /* 0x252fc: itttt lo */
    if (!c) { fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; } /* 0x252fe: vcmpelo.f32 s0, s3 */
    if (!c) { n = fn; z = fz; c = fc; v = fv; } /* 0x25302: vmrslo APSR_nzcv, fpscr */
    if (!c) { fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; } /* 0x25306: vcmpelo.f32 s0, #0 */
    if (!c) { n = fn; z = fz; c = fc; v = fv; } /* 0x2530a: vmrslo APSR_nzcv, fpscr */
    if (c) { goto L25382; } /* 0x2530e: bhs 0x25382 */
L25310: r0 = *(ClassicWord *)(r4 + (0x50)); /* 0x25310: ldr r0, [r4, #0x50] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x25312: cmp r0, #0x0 */
    if (z) { goto L253ee; } /* 0x25314: beq 0x253ee */
    r11 = r2 + (0x1); /* 0x25316: add.w r11, r2, #0x1 */
    r9 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x2531a: ldr.w r9, [pc, #0x318] */
    r0 = r12 + (0x1); /* 0x2531e: add.w r0, r12, #0x1 */
    r1 = r11; /* 0x25322: mov r1, r11 */
    r3 = r0 - (r11); /* 0x25324: sub.w r3, r0, r11 */
    r0 = 0x55555556u; /* 0x25328: ldr r0, [pc, #0x310] */
    flags_add(r3, 0x2, &n, &z, &c, &v); r3 = r3 + (0x2); /* 0x2532a: adds r3, r3, #0x2 */
    s3 = s18; /* 0x2532c: vmov.f32 s3, s18 */
    r3 = (int32_t)r3 / 3; goto L25338;
L25338: flags_sub(r3, 0x0, &n, &z, &c, &v); /* 0x25338: cmp r3, #0x0 */
    ; /* 0x2533a: itt gt */
    if (!z && n == v) { r9 = r9 + (((intptr_t)(int32_t)((uint32_t)r11 << 2))); } /* 0x2533c: addgt.w r9, r9, r11, lsl #2 */
    if (!z && n == v) { lr = 0x0; } /* 0x25340: movgt.w lr, #0x0 */
    if (z || n != v) { goto L25370; } /* 0x25344: ble 0x25370 */
    ; /* 0x25346: nop  */
L25348: s1 = *(float *)(r9 + (0)); /* 0x25348: vldr s1, [r9] */
    s5 = __builtin_fabsf(s1); /* 0x2534c: vabs.f32 s5, s1 */
    fn = (s5 < s3); fz = (s5 == s3); fv = (s5 != s5 || s3 != s3); fc = !fn; /* 0x25350: vcmpe.f32 s5, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25354: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L25364; } /* 0x25358: ble 0x25364 */
    r1 = lr + (((intptr_t)(int32_t)((uint32_t)lr << 1))); /* 0x2535a: add.w r1, lr, lr, lsl #1 */
    s3 = s5; /* 0x2535e: vmov.f32 s3, s5 */
    r1 = r1 + (r11); /* 0x25362: add r1, r11 */
L25364: flags_sub(r3, 0x1, &n, &z, &c, &v); r3 = r3 - (0x1); /* 0x25364: subs r3, r3, #0x1 */
    r9 = r9 + (0xc); /* 0x25366: add.w r9, r9, #0xc */
    lr = lr + (0x1); /* 0x2536a: add.w lr, lr, #0x1 */
    if (!z) { goto L25348; } /* 0x2536e: bne 0x25348 */
L25370: r1 = r6 + (((intptr_t)(int32_t)((uint32_t)r1 << 2))); /* 0x25370: add.w r1, r6, r1, lsl #2 */
    s1 = *(float *)(r1 + (0)); /* 0x25374: vldr s1, [r1] */
    s1 = __builtin_fabsf(s1); /* 0x25378: vabs.f32 s1, s1 */
    *(float *)(r4 + (84)) = s1; /* 0x2537c: vstr s1, [r4, #84] */
    goto L25384; /* 0x25380: b 0x25384 */
L25382: goto L2543a; /* 0x25382: b 0x2543a */
L25384: r3 = 0x0 - (r10); /* 0x25384: rsb.w r3, r10, #0x0 */
    r1 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x25388: ldr r1, [pc, #0x2a8] */
    s2 = s18; /* 0x2538a: vmov.f32 s2, s18 */
    r3 = r12 + (((intptr_t)(int32_t)((uint32_t)r3 << 1))); /* 0x2538e: add.w r3, r12, r3, lsl #1 */
    flags_add(r3, 0x1, &n, &z, &c, &v); r2 = r3 + (0x1); /* 0x25392: adds r2, r3, #0x1 */
    r9 = r11 - (r2); /* 0x25394: sub.w r9, r11, r2 */
    r3 = r2; /* 0x25398: mov r3, r2 */
    r9 = r9 + (0x2); /* 0x2539a: add.w r9, r9, #0x2 */
    r0 = (int32_t)r9 / 3; goto L253a6;
L253a6: flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x253a6: cmp r0, #0x0 */
    ; /* 0x253a8: itt gt */
    if (!z && n == v) { r9 = r1 + (((intptr_t)(int32_t)((uint32_t)r2 << 2))); } /* 0x253aa: addgt.w r9, r1, r2, lsl #2 */
    if (!z && n == v) { r1 = 0x0; } /* 0x253ae: movgt r1, #0x0 */
    if (z || n != v) { goto L253dc; } /* 0x253b0: ble 0x253dc */
    ; /* 0x253b2: nop  */
L253b4: s3 = *(float *)(r9 + (0)); /* 0x253b4: vldr s3, [r9] */
    s3 = __builtin_fabsf(s3); /* 0x253b8: vabs.f32 s3, s3 */
    fn = (s3 < s2); fz = (s3 == s2); fv = (s3 != s3 || s2 != s2); fc = !fn; /* 0x253bc: vcmpe.f32 s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x253c0: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L253d0; } /* 0x253c4: ble 0x253d0 */
    r3 = r1 + (((intptr_t)(int32_t)((uint32_t)r1 << 1))); /* 0x253c6: add.w r3, r1, r1, lsl #1 */
    s2 = s3; /* 0x253ca: vmov.f32 s2, s3 */
    r3 = r3 + (r2); /* 0x253ce: add r3, r2 */
L253d0: flags_sub(r0, 0x1, &n, &z, &c, &v); r0 = r0 - (0x1); /* 0x253d0: subs r0, r0, #0x1 */
    r1 = r1 + (0x1); /* 0x253d2: add.w r1, r1, #0x1 */
    r9 = r9 + (0xc); /* 0x253d6: add.w r9, r9, #0xc */
    if (!z) { goto L253b4; } /* 0x253da: bne 0x253b4 */
L253dc: r0 = r6 + (((intptr_t)(int32_t)((uint32_t)r3 << 2))); /* 0x253dc: add.w r0, r6, r3, lsl #2 */
    s1 = *(float *)(r0 + (0)); /* 0x253e0: vldr s1, [r0] */
    s1 = __builtin_fabsf(s1); /* 0x253e4: vabs.f32 s1, s1 */
    *(float *)(r4 + (88)) = s1; /* 0x253e8: vstr s1, [r4, #88] */
    *(ClassicWord *)(r4 + (0x50)) = r7; /* 0x253ec: str r7, [r4, #0x50] */
L253ee: flags_sub(r8, 0x0, &n, &z, &c, &v); /* 0x253ee: cmp.w r8, #0x0 */
    ; /* 0x253f2: ite gt */
    if (!z && n == v) { s1 = 0x1.99999a0000000p-5f; } /* 0x253f4: vldrgt s1, [pc, #584] */
    if (z || n != v) { s1 = 0x1.3333340000000p-2f; } /* 0x253f8: vldrle s1, [pc, #584] */
    s2 = __builtin_fabsf(s0); /* 0x253fc: vabs.f32 s2, s0 */
    s3 = *(float *)(r4 + (88)); /* 0x25400: vldr s3, [r4, #88] */
    r0 = 0x1; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x25404: movs r0, #0x1 */
    s3 = (s1 * s3); /* 0x25406: vmul.f32 s3, s1, s3 */
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x2540a: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2540e: vmrs APSR_nzcv, fpscr */
    if (!z && n == v) { goto L2542a; } /* 0x25412: bgt 0x2542a */
    s3 = *(float *)(r4 + (84)); /* 0x25414: vldr s3, [r4, #84] */
    s1 = (s1 * s3); /* 0x25418: vmul.f32 s1, s1, s3 */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x2541c: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25420: vmrs APSR_nzcv, fpscr */
    ; /* 0x25424: it hs */
    if (c) { *(ClassicWord *)(r4 + (0x48)) = r7; } /* 0x25426: strhs r7, [r4, #0x48] */
    if (c) { goto L25434; } /* 0x25428: bhs 0x25434 */
L2542a: *(ClassicWord *)(r4 + (0x48)) = r0; /* 0x2542a: str r0, [r4, #0x48] */
    r0 = *(ClassicWord *)(r5 + (0x4)); /* 0x2542c: ldr r0, [r5, #0x4] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x2542e: cmp r0, #0x0 */
    ; /* 0x25430: it gt */
    if (!z && n == v) { *(ClassicWord *)(r5 + (0)) = r0; } /* 0x25432: strgt r0, [r5] */
L25434: r0 = 0xffffffff; /* 0x25434: mov.w r0, #0xffffffff */
    *(ClassicWord *)(r5 + (0x4)) = r0; /* 0x25438: str r0, [r5, #0x4] */
L2543a: r0 = *(ClassicWord *)(r4 + (0x6c)); /* 0x2543a: ldr r0, [r4, #0x6c] */
    flags_sub(r0, 0x40, &n, &z, &c, &v); /* 0x2543c: cmp r0, #0x40 */
    ; /* 0x2543e: itt lt */
    if (n != v) { r0 = r0 + (0x1); } /* 0x25440: addlt r0, r0, #0x1 */
    if (n != v) { *(ClassicWord *)(r4 + (0x6c)) = r0; } /* 0x25442: strlt r0, [r4, #0x6c] */
    s1 = (s4 * s0); /* 0x25444: vmul.f32 s1, s4, s0 */
    s29 = 1.000000e+00f; /* 0x25448: vmov.f32 s29, #1.000000e+00 */
    r9 = (uintptr_t)((uint8_t *)state + 352); /* 0x2544c: ldr.w r9, [pc, #0x1f8] */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x25450: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25454: vmrs APSR_nzcv, fpscr */
    if (c) { goto L254d6; } /* 0x25458: bhs 0x254d6 */
    s1 = (s0 - s4); /* 0x2545a: vsub.f32 s1, s0, s4 */
    r0 = *(ClassicWord *)(r4 + (0x38)); /* 0x2545e: ldr r0, [r4, #0x38] */
    s2 = (s0 / s1); /* 0x25460: vdiv.f32 s2, s0, s1 */
    s0 = from_bits(r12); /* 0x25464: vmov s0, r12 */
    s1 = from_bits(r10); /* 0x25468: vmov s1, r10 */
    r1 = r9 + (((intptr_t)(int32_t)((uint32_t)r0 << 2))); /* 0x2546c: add.w r1, r9, r0, lsl #2 */
    s3 = (float)(int32_t)to_bits(s0); /* 0x25470: vcvt.f32.s32 s3, s0 */
    s0 = (float)(int32_t)to_bits(s1); /* 0x25474: vcvt.f32.s32 s0, s1 */
    r10 = r0 + (0x1); /* 0x25478: add.w r10, r0, #0x1 */
    s1 = (s2 + s3); /* 0x2547c: vadd.f32 s1, s2, s3 */
    s0 = (s1 - s0); /* 0x25480: vsub.f32 s0, s1, s0 */
    s0 = (s0 - s29); /* 0x25484: vsub.f32 s0, s0, s29 */
    *(float *)(r1 + (0)) = s0; /* 0x25488: vstr s0, [r1] */
    *(ClassicWord *)(r4 + (0x38)) = r10; /* 0x2548c: str.w r10, [r4, #0x38] */
    r0 = *(ClassicWord *)(r4 + (0x48)); /* 0x25490: ldr r0, [r4, #0x48] */
    if (r0 == 0) goto L2549c; /* 0x25492: cbz r0, 0x2549c */
    r0 = r10 - (0x1); /* 0x25494: sub.w r0, r10, #0x1 */
    *(ClassicWord *)(r5 + (0x4)) = r0; /* 0x25498: str r0, [r5, #0x4] */
    *(ClassicWord *)(r4 + (0x48)) = r7; /* 0x2549a: str r7, [r4, #0x48] */
L2549c: flags_sub(r10, 0x32, &n, &z, &c, &v); /* 0x2549c: cmp.w r10, #0x32 */
    if (n != v) { goto L254d6; } /* 0x254a0: blt 0x254d6 */
    r0 = (uintptr_t)((uint8_t *)state + 352); /* 0x254a2: ldr r0, [pc, #0x1a4] */
    r2 = 0xc4; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x254a4: movs r2, #0xc4 */
    r1 = r9 + (0x4); /* 0x254a6: add.w r1, r9, #0x4 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x254aa: bl 0x238b2 */
    *(float *)(r9 + (196)) = s18; /* 0x254ae: vstr s18, [r9, #196] */
    r0 = r10 - (0x1); /* 0x254b2: sub.w r0, r10, #0x1 */
    *(ClassicWord *)(r4 + (0x38)) = r0; /* 0x254b6: str r0, [r4, #0x38] */
    r1 = *(ClassicWord *)(r5 + (0)); /* 0x254b8: ldr r1, [r5] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); /* 0x254ba: cmp r1, #0x0 */
    ; /* 0x254bc: itt gt */
    if (!z && n == v) { r1 = r1 - (0x1); } /* 0x254be: subgt r1, r1, #0x1 */
    if (!z && n == v) { *(ClassicWord *)(r5 + (0)) = r1; } /* 0x254c0: strgt r1, [r5] */
    r1 = *(ClassicWord *)(r5 + (0x4)); /* 0x254c2: ldr r1, [r5, #0x4] */
    flags_sub(r1, 0x1, &n, &z, &c, &v); r1 = r1 - (0x1); /* 0x254c4: subs r1, r1, #0x1 */
    *(ClassicWord *)(r5 + (0x4)) = r1; /* 0x254c6: str r1, [r5, #0x4] */
    r1 = *(ClassicWord *)(r5 + (0)); /* 0x254c8: ldr r1, [r5] */
    flags_sub(r1, 0xa, &n, &z, &c, &v); /* 0x254ca: cmp r1, #0xa */
    if (n == v) { goto L254d6; } /* 0x254cc: bge 0x254d6 */
    flags_sub(r0, 0xa, &n, &z, &c, &v); /* 0x254ce: cmp r0, #0xa */
    ; /* 0x254d0: itt gt */
    if (!z && n == v) { r0 = r0 - (0x1); } /* 0x254d2: subgt r0, r0, #0x1 */
    if (!z && n == v) { *(ClassicWord *)(r5 + (0)) = r0; } /* 0x254d4: strgt r0, [r5] */
L254d6: r0 = *(ClassicWord *)(r4 + (0x6c)); /* 0x254d6: ldr r0, [r4, #0x6c] */
    flags_sub(r0, 0x40, &n, &z, &c, &v); /* 0x254d8: cmp r0, #0x40 */
    if (n != v) { goto L2576c; } /* 0x254da: blt.w 0x2576c */
    flags_sub(r8, 0x0, &n, &z, &c, &v); /* 0x254de: cmp.w r8, #0x0 */
    s28 = 0x1.3880000000000p+13f; /* 0x254e2: vldr s28, [pc, #360] */
    r0 = 0x2; /* 0x254e6: mov.w r0, #0x2 */
    r1 = 0x28; /* 0x254ea: mov.w r1, #0x28 */
    *(ClassicWord *)(r4 + (0x6c)) = r7; /* 0x254ee: str r7, [r4, #0x6c] */
    ; /* 0x254f0: itttt gt */
    if (!z && n == v) { r2 = to_bits(s16); } /* 0x254f2: vmovgt r2, s16 */
    if (!z && n == v) { flags_sub(r2, 0x3f800000, &n, &z, &c, &v); } /* 0x254f6: cmpgt.w r2, #0x3f800000 */
    if (!z && n == v) { r0 = 0x4; } /* 0x254fa: movgt r0, #0x4 */
    if (!z && n == v) { r1 = 0x14; } /* 0x254fc: movgt r1, #0x14 */
    r2 = *(ClassicWord *)(r4 + (0x38)); /* 0x254fe: ldr r2, [r4, #0x38] */
    flags_sub(r2, r0, &n, &z, &c, &v); r2 = r2 - (r0); /* 0x25500: subs r2, r2, r0 */
    flags_sub(r2, r1, &n, &z, &c, &v); r1 = r2 - (r1); /* 0x25502: subs r1, r2, r1 */
    flags_sub(r1, 0x1, &n, &z, &c, &v); /* 0x25504: cmp r1, #0x1 */
    ; /* 0x25506: ite mi */
    if (n) { r1 = 0x0; } /* 0x25508: movmi r1, #0x0 */
    if (!n) { r1 = r1 - (0x1); } /* 0x2550a: subpl r1, r1, #0x1 */
    r8 = r1 - (0x1); /* 0x2550c: sub.w r8, r1, #0x1 */
    r2 = *(ClassicWord *)(r5 + (0)); /* 0x25510: ldr r2, [r5] */
    flags_sub(r2, r0, &n, &z, &c, &v); r7 = r2 - (r0); /* 0x25512: subs r7, r2, r0 */
    flags_sub(r7, r8, &n, &z, &c, &v); /* 0x25514: cmp r7, r8 */
    if (z || n != v) { goto L2560e; } /* 0x25516: ble 0x2560e */
    ; goto L25520;
L25520: r11 = 0x3ca3d70au; /* 0x25520: ldr.w r11, [pc, #0x13c] */
    s19 = s18; /* 0x25524: vmov.f32 s19, s18 */
    ; goto L2552c;
L2552c: r0 = *(ClassicWord *)(r5 + (0)); /* 0x2552c: ldr r0, [r5] */
    r10 = r9 + (((intptr_t)(int32_t)((uint32_t)r7 << 2))); /* 0x2552e: add.w r10, r9, r7, lsl #2 */
    s0 = *(float *)(r4 + (64)); /* 0x25532: vldr s0, [r4, #64] */
    s1 = *(float *)(r10 + (0)); /* 0x25536: vldr s1, [r10] */
    r0 = r9 + (((intptr_t)(int32_t)((uint32_t)r0 << 2))); /* 0x2553a: add.w r0, r9, r0, lsl #2 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x2553e: vcvt.f32.s32 s0, s0 */
    s2 = *(float *)(r0 + (0)); /* 0x25542: vldr s2, [r0] */
    s17 = (s2 - s1); /* 0x25546: vsub.f32 s17, s2, s1 */
    fn = (s17 < s0); fz = (s17 == s0); fv = (s17 != s17 || s0 != s0); fc = !fn; /* 0x2554a: vcmpe.f32 s17, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2554e: vmrs APSR_nzcv, fpscr */
    if (!c) { goto L25628; } /* 0x25552: blo 0x25628 */
    s0 = *(float *)(r4 + (68)); /* 0x25554: vldr s0, [r4, #68] */
    s0 = (float)(int32_t)to_bits(s0); /* 0x25558: vcvt.f32.s32 s0, s0 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x2555c: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25560: vmrs APSR_nzcv, fpscr */
    if (!z && n == v) { goto L2560e; } /* 0x25564: bgt 0x2560e */
    c = (double)*(float *)(r4 + 112) * 4.5 >= (double)s17; goto L25588;
L25588: if (c) { goto L2559a; } /* 0x25588: bhs 0x2559a */
    r1 = 0x41f00000u; /* 0x2558a: ldr r1, [pc, #0xe4] */
    r0 = *(ClassicWord *)(r4 + (0x70)); /* 0x2558c: ldr r0, [r4, #0x70] */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x2558e: cmp r0, r1 */
    if (z || n != v) { goto L2559a; } /* 0x25590: ble 0x2559a */
    r0 = *(ClassicWord *)(r4 + (0x94)); /* 0x25592: ldr.w r0, [r4, #0x94] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x25596: cmp r0, #0x0 */
    if (z || n != v) { goto L2560e; } /* 0x25598: ble 0x2560e */
L2559a: c = (double)s17 * 2.5 >= (double)*(float *)(r4 + 112); goto L255bc;
L255bc: if (c) { goto L255ce; } /* 0x255bc: bhs 0x255ce */
    r1 = 0x43fa0000u; /* 0x255be: ldr r1, [pc, #0xb4] */
    r0 = *(ClassicWord *)(r4 + (0x70)); /* 0x255c0: ldr r0, [r4, #0x70] */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x255c2: cmp r0, r1 */
    if (z || n != v) { goto L255ce; } /* 0x255c4: ble 0x255ce */
    r0 = *(ClassicWord *)(r4 + (0x94)); /* 0x255c6: ldr.w r0, [r4, #0x94] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x255ca: cmp r0, #0x0 */
    if (z || n != v) { goto L25628; } /* 0x255cc: ble 0x25628 */
L255ce: r1 = *(ClassicWord *)(r4 + (0x44)); /* 0x255ce: ldr r1, [r4, #0x44] */
    r0 = 0x3; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x255d0: movs r0, #0x3 */
    s16 = s19; /* 0x255d2: vmov.f32 s16, s19 */
    r0 = r0 + (((intptr_t)(int32_t)((uint32_t)r1 << 1))); /* 0x255d6: add.w r0, r0, r1, lsl #1 */
    c = ((uint32_t)r0 >> 30) & 1; r2 = (int32_t)r0 >> 31; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x255da: asrs r2, r0, #0x1f */
    r0 = r0 + (((uint32_t)r2 >> 30)); /* 0x255dc: add.w r0, r0, r2, lsr #30 */
    c = ((uint32_t)r0 >> 1) & 1; r0 = (int32_t)r0 >> 2; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x255e0: asrs r0, r0, #0x2 */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x255e2: cmp r0, #0x0 */
    if (z || n != v) { goto L256c8; } /* 0x255e4: ble 0x256c8 */
    r2 = *(ClassicWord *)(r5 + (0)); /* 0x255e6: ldr r2, [r5] */
    z = ((r0 & (0x1)) == 0); n = ((int32_t)(r0 & (0x1)) < 0); /* 0x255e8: tst.w r0, #0x1 */
    s0 = *(float *)(r10 + (0)); /* 0x255ec: vldr s0, [r10] */
    r2 = r9 + (((intptr_t)(int32_t)((uint32_t)r2 << 2))); /* 0x255f0: add.w r2, r9, r2, lsl #2 */
    s0 = from_bits((uint32_t)truncate_signed(s0)); /* 0x255f4: vcvt.s32.f32 s0, s0 */
    s1 = *(float *)(r2 + (0)); /* 0x255f8: vldr s1, [r2] */
    r2 = to_bits(s0); /* 0x255fc: vmov r2, s0 */
    s0 = from_bits((uint32_t)truncate_signed(s1)); /* 0x25600: vcvt.s32.f32 s0, s1 */
    r3 = r2 - (r1); /* 0x25604: sub.w r3, r2, r1 */
    r2 = to_bits(s0); /* 0x25608: vmov r2, s0 */
    goto L25610; /* 0x2560c: b 0x25610 */
L2560e: goto L25712; /* 0x2560e: b 0x25712 */
L25610: r1 = r2 - (r1); /* 0x25610: sub.w r1, r2, r1 */
    r2 = r6 + (((intptr_t)(int32_t)((uint32_t)r3 << 2))); /* 0x25614: add.w r2, r6, r3, lsl #2 */
    r1 = r6 + (((intptr_t)(int32_t)((uint32_t)r1 << 2))); /* 0x25618: add.w r1, r6, r1, lsl #2 */
    r1 = r1 - (0x10); /* 0x2561c: sub.w r1, r1, #0x10 */
    r2 = r2 - (0x10); /* 0x25620: sub.w r2, r2, #0x10 */
    if (z) { goto L25690; } /* 0x25624: beq 0x25690 */
    goto L25678; /* 0x25626: b 0x25678 */
L25628: goto L2570a; /* 0x25628: b 0x2570a */
L25678: s0 = *(float *)(r1 + (16)); /* 0x25678: vldr s0, [r1, #16] */
    s1 = *(float *)(r2 + (16)); /* 0x2567c: vldr s1, [r2, #16] */
    flags_add(r1, 0x10, &n, &z, &c, &v); r1 = r1 + (0x10); /* 0x25680: adds r1, #0x10 */
    flags_add(r2, 0x10, &n, &z, &c, &v); r2 = r2 + (0x10); /* 0x25682: adds r2, #0x10 */
    s0 = (s0 - s1); /* 0x25684: vsub.f32 s0, s0, s1 */
    s0 = __builtin_fabsf(s0); /* 0x25688: vabs.f32 s0, s0 */
    s16 = (s0 + s16); /* 0x2568c: vadd.f32 s16, s0, s16 */
L25690: c = ((uint32_t)r0 >> 0) & 1; r0 = (int32_t)r0 >> 1; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x25690: asrs r0, r0, #0x1 */
    if (z) { goto L256c8; } /* 0x25692: beq 0x256c8 */
L25694: s0 = *(float *)(r1 + (16)); /* 0x25694: vldr s0, [r1, #16] */
    s3 = *(float *)(r2 + (16)); /* 0x25698: vldr s3, [r2, #16] */
    s1 = *(float *)(r1 + (32)); /* 0x2569c: vldr s1, [r1, #32] */
    s2 = *(float *)(r2 + (32)); /* 0x256a0: vldr s2, [r2, #32] */
    s0 = (s0 - s3); /* 0x256a4: vsub.f32 s0, s0, s3 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); r0 = r0 - (0x1); /* 0x256a8: subs r0, r0, #0x1 */
    s1 = (s1 - s2); /* 0x256aa: vsub.f32 s1, s1, s2 */
    r1 = r1 + (0x20); /* 0x256ae: add.w r1, r1, #0x20 */
    s0 = __builtin_fabsf(s0); /* 0x256b2: vabs.f32 s0, s0 */
    r2 = r2 + (0x20); /* 0x256b6: add.w r2, r2, #0x20 */
    s0 = (s0 + s16); /* 0x256ba: vadd.f32 s0, s0, s16 */
    s1 = __builtin_fabsf(s1); /* 0x256be: vabs.f32 s1, s1 */
    s16 = (s1 + s0); /* 0x256c2: vadd.f32 s16, s1, s0 */
    if (!z) { goto L25694; } /* 0x256c6: bne 0x25694 */
L256c8: s0 = *(float *)(r4 + (112)); /* 0x256c8: vldr s0, [r4, #112] */
    s1 = (s17 / s0); /* 0x256cc: vdiv.f32 s1, s17, s0 */
    s0 = (s1 - s29); /* 0x256d0: vsub.f32 s0, s1, s29 */
    s0 = __builtin_fabsf(s0); /* 0x256d4: vabs.f32 s0, s0 */
    r0 = to_bits(s0); /* 0x256d8: vmov r0, s0 */
    flags_sub(r0, r11, &n, &z, &c, &v); /* 0x256dc: cmp r0, r11 */
    if (!z && n == v) { goto L256f8; } /* 0x256de: bgt 0x256f8 */
    s16 = stock_demote_sample(stock_promote_sample(s16) * 0.8); goto L256f8;
L256f8: fn = (s16 < s28); fz = (s16 == s28); fv = (s16 != s16 || s28 != s28); fc = !fn; /* 0x256f8: vcmpe.f32 s16, s28 */
    n = fn; z = fz; c = fc; v = fv; /* 0x256fc: vmrs APSR_nzcv, fpscr */
    ; /* 0x25700: itt lo */
    if (!c) { s28 = s16; } /* 0x25702: vmovlo.f32 s28, s16 */
    if (!c) { s18 = s17; } /* 0x25706: vmovlo.f32 s18, s17 */
L2570a: flags_sub(r7, 0x2, &n, &z, &c, &v); r7 = r7 - (0x2); /* 0x2570a: subs r7, r7, #0x2 */
    flags_sub(r7, r8, &n, &z, &c, &v); /* 0x2570c: cmp r7, r8 */
    if (!z && n == v) { goto L2552c; } /* 0x2570e: bgt.w 0x2552c */
L25712: fn = (s18 < 0.0f); fz = (s18 == 0.0f); fv = (s18 != s18 || 0.0f != 0.0f); fc = !fn; /* 0x25712: vcmpe.f32 s18, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25716: vmrs APSR_nzcv, fpscr */
    if (z) { goto L2576c; } /* 0x2571a: beq 0x2576c */
    s1 = *(float *)(r4 + (112)); /* 0x2571c: vldr s1, [r4, #112] */
    r0 = *(ClassicWord *)(r4 + (0x8c)); /* 0x25720: ldr.w r0, [r4, #0x8c] */
    s0 = (s18 / s1); /* 0x25724: vdiv.f32 s0, s18, s1 */
    if (r0 != 0) goto L25768; /* 0x25728: cbnz r0, 0x25768 */
    s1 = 2.000000e+00f; /* 0x2572a: vmov.f32 s1, #2.000000e+00 */
    r0 = 0x3cf5c28fu; /* 0x2572e: ldr r0, [pc, #0x48] */
    s1 = (s0 - s1); /* 0x25730: vsub.f32 s1, s0, s1 */
    s1 = __builtin_fabsf(s1); /* 0x25734: vabs.f32 s1, s1 */
    r1 = to_bits(s1); /* 0x25738: vmov r1, s1 */
    flags_sub(r1, r0, &n, &z, &c, &v); /* 0x2573c: cmp r1, r0 */
    if (z || n != v) { goto L2576c; } /* 0x2573e: ble 0x2576c */
    s1 = 3.000000e+00f; /* 0x25740: vmov.f32 s1, #3.000000e+00 */
    s1 = (s0 - s1); /* 0x25744: vsub.f32 s1, s0, s1 */
    s1 = __builtin_fabsf(s1); /* 0x25748: vabs.f32 s1, s1 */
    r1 = to_bits(s1); /* 0x2574c: vmov r1, s1 */
    flags_sub(r1, r0, &n, &z, &c, &v); /* 0x25750: cmp r1, r0 */
    if (z || n != v) { goto L2576c; } /* 0x25752: ble 0x2576c */
    s1 = 4.000000e+00f; /* 0x25754: vmov.f32 s1, #4.000000e+00 */
    s0 = (s0 - s1); /* 0x25758: vsub.f32 s0, s0, s1 */
    s0 = __builtin_fabsf(s0); /* 0x2575c: vabs.f32 s0, s0 */
    r1 = to_bits(s0); /* 0x25760: vmov r1, s0 */
    flags_sub(r1, r0, &n, &z, &c, &v); /* 0x25764: cmp r1, r0 */
    if (z || n != v) { goto L2576c; } /* 0x25766: ble 0x2576c */
L25768: *(float *)(r4 + (112)) = s18; /* 0x25768: vstr s18, [r4, #112] */
L2576c: s0 = *(float *)(r4 + (112)); /* 0x2576c: vldr s0, [r4, #112] */
    ; /* 0x25770: vpop {d8, d9, d10, d11, d12, d13, d14} */
    return s0; /* 0x25774: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}
