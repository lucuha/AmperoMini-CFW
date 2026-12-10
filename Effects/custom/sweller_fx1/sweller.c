/* C transcription of Sweller. Stock FX1 SHA-256: 68d2f62b8d187b2ed3cc9f7ccdd7a79b99250671f18d16e742fcc4e7faffbe82 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[20];


static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0;
    float s0 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23a00: push {r4, lr} */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x23a02: ldrh r1, [r0] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x23a04: ldr r4, [pc, #0x64] */
    s0 = from_bits(r1); /* 0x23a06: vmov s0, r1 */
    r1 = 0x3e80; /* 0x23a0a: mov.w r1, #0x3e80 */
    s0 = (float)to_bits(s0); /* 0x23a0e: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (4)) = s0; /* 0x23a12: vstr s0, [r4, #4] */
    r0 = *(uint16_t *)(r0 + (0x2)); /* 0x23a16: ldrh r0, [r0, #0x2] */
    s0 = from_bits(r0); /* 0x23a18: vmov s0, r0 */
    r0 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x23a1c: ldr r0, [pc, #0x50] */
    s0 = (float)to_bits(s0); /* 0x23a1e: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (12)) = s0; /* 0x23a22: vstr s0, [r4, #12] */
    memset((void *)r0, 0, r1); /* 0x23a26: bl 0x238b2 */
    s0 = 0x0.0p+0f; /* 0x23a2a: vldr s0, [pc, #72] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x23a2e: movs r0, #0x0 */
    r3 = 0xce4; /* 0x23a30: movw r3, #0xce4 */
    *(float *)(r4 + (16)) = s0; /* 0x23a34: vstr s0, [r4, #16] */
    *(float *)(r4 + (20)) = s0; /* 0x23a38: vstr s0, [r4, #20] */
    *(float *)(r4 + (48)) = s0; /* 0x23a3c: vstr s0, [r4, #48] */
    *(AliasWord *)(r4 + (0x34)) = r0; /* 0x23a40: str r0, [r4, #0x34] */
    r1 = 0x320; /* 0x23a42: mov.w r1, #0x320 */
    *(float *)(r4 + (24)) = s0; /* 0x23a46: vstr s0, [r4, #24] */
    *(float *)(r4 + (28)) = s0; /* 0x23a4a: vstr s0, [r4, #28] */
    *(float *)(r4 + (32)) = s0; /* 0x23a4e: vstr s0, [r4, #32] */
    { const uintptr_t pair = r4 + (56); *(AliasWord *)pair = r1; *(AliasWord *)(pair + 4) = r0; } /* 0x23a52: strd r1, r0, [r4, #56] */
    *(float *)(r4 + (44)) = s0; /* 0x23a56: vstr s0, [r4, #44] */
    r2 = 0xfa0; /* 0x23a5a: mov.w r2, #0xfa0 */
    { const uintptr_t pair = r4 + (68); *(AliasWord *)pair = r2; *(AliasWord *)(pair + 4) = r0; } /* 0x23a5e: strd r2, r0, [r4, #68] */
    *(AliasWord *)(r4 + (0x24)) = r0; /* 0x23a62: str r0, [r4, #0x24] */
    *(AliasWord *)(r4 + (0x28)) = r0; /* 0x23a64: str r0, [r4, #0x28] */
    *(AliasWord *)(r4 + (0x4c)) = r3; /* 0x23a66: str r3, [r4, #0x4c] */
    *(AliasWord *)(r4 + (0x40)) = r0; /* 0x23a68: str r0, [r4, #0x40] */
    return; /* 0x23a6a: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s3 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23a78: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r10 = r0; /* 0x23a7c: mov r10, r0 */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x23a7e: ldr r4, [pc, #0x200] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r8 = r1 - (0x0); /* 0x23a80: subs.w r8, r1, #0x0 */
    r5 = 0x0; /* 0x23a84: mov.w r5, #0x0 */
    ; /* 0x23a88: vpush {d8, d9, d10} */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x23a8c: ldrh r0, [r2] */
    r11 = (uintptr_t)on;
    s0 = from_bits(r0); /* 0x23a92: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x23a96: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (0)) = s0; /* 0x23a9a: vstr s0, [r4] */
    r0 = *(uint16_t *)(r2 + (0x2)); /* 0x23a9e: ldrh r0, [r2, #0x2] */
    s1 = from_bits(r0); /* 0x23aa0: vmov s1, r0 */
    s1 = (float)to_bits(s1); /* 0x23aa4: vcvt.f32.u32 s1, s1 */
    *(float *)(r4 + (8)) = s1; /* 0x23aa8: vstr s1, [r4, #8] */
    *(float *)(r4 + (4)) = s0; /* 0x23aac: vstr s0, [r4, #4] */
    *(float *)(r4 + (12)) = s1; /* 0x23ab0: vstr s1, [r4, #12] */
    ; /* 0x23ab4: itt le */
    ; /* 0x23ab6: vpople {d8, d9, d10} */
    if (z || n != v) { return; } /* 0x23aba: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    r9 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x23abe: ldr.w r9, [pc, #0x1c4] */
    s19 = 0x1.60cccc0000000p+5f; /* 0x23ac2: vldr s19, [pc, #452] */
    r7 = 0x0; z = (r7 == 0); n = ((int32_t)r7 < 0); /* 0x23ac6: movs r7, #0x0 */
    s20 = 0x0.0p+0f; /* 0x23ac8: vldr s20, [pc, #448] */
    s17 = 0x1.0624de0000000p-11f; /* 0x23acc: vldr s17, [pc, #448] */
    s18 = 1.000000e+00f; /* 0x23ad0: vmov.f32 s18, #1.000000e+00 */
L23ad4: r0 = *(uint8_t *)(r11 + (0)); /* 0x23ad4: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23ad8: cmp r0, #0x0 */
    if (z) { goto L23bce; } /* 0x23ada: beq 0x23bce */
    r6 = r10 + (((uint32_t)r5 << 2)); /* 0x23adc: add.w r6, r10, r5, lsl #2 */
    s0 = *(float *)(r6 + (4)); /* 0x23ae0: vldr s0, [r6, #4] */
    s1 = *(float *)(r6 + (0)); /* 0x23ae4: vldr s1, [r6] */
    s0 = __builtin_fabsf(s0); /* 0x23ae8: vabs.f32 s0, s0 */
    *(float *)(r4 + (32)) = s0; /* 0x23aec: vstr s0, [r4, #32] */
    r1 = *(AliasWord *)(r4 + (0x28)); /* 0x23af0: ldr r1, [r4, #0x28] */
    flags_add(r1, 0x1, &n, &z, &c, &v); r2 = r1 + (0x1); /* 0x23af2: adds r2, r1, #0x1 */
    r0 = r9 + (((uint32_t)r1 << 2)); /* 0x23af4: add.w r0, r9, r1, lsl #2 */
    *(float *)(r0 + (0)) = s1; /* 0x23af8: vstr s1, [r0] */
    r0 = *(AliasWord *)(r4 + (0x4c)); /* 0x23afc: ldr r0, [r4, #0x4c] */
    flags_sub(r1, r0, &n, &z, &c, &v); r1 = r1 - (r0); /* 0x23afe: subs r1, r1, r0 */
    { const uintptr_t pair = r4 + (36); *(AliasWord *)pair = r1; *(AliasWord *)(pair + 4) = r2; } /* 0x23b00: strd r1, r2, [r4, #36] */
    r3 = *(AliasWord *)(r4 + (0x44)); /* 0x23b04: ldr r3, [r4, #0x44] */
    r12 = r3 - (0x1); /* 0x23b06: sub.w r12, r3, #0x1 */
    flags_sub(r2, r12, &n, &z, &c, &v); /* 0x23b0a: cmp r2, r12 */
    ; /* 0x23b0c: it gt */
    if (!z && n == v) { *(AliasWord *)(r4 + (0x28)) = r7; } /* 0x23b0e: strgt r7, [r4, #0x28] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); /* 0x23b10: cmp r1, #0x0 */
    ; /* 0x23b12: itt lt */
    if (n != v) { r1 = r1 + (r3); } /* 0x23b14: addlt r1, r3 */
    if (n != v) { *(AliasWord *)(r4 + (0x24)) = r1; } /* 0x23b16: strlt r1, [r4, #0x24] */
    r3 = r9 + (((uint32_t)r1 << 2)); /* 0x23b18: add.w r3, r9, r1, lsl #2 */
    { const uintptr_t pair = r4 + (56); r1 = *(const AliasWord *)pair; r2 = *(const AliasWord *)(pair + 4); } /* 0x23b1c: ldrd r1, r2, [r4, #56] */
    s16 = *(float *)(r3 + (0)); /* 0x23b20: vldr s16, [r3] */
    flags_sub(r2, r1, &n, &z, &c, &v); /* 0x23b24: cmp r2, r1 */
    if (n == v) { goto L23b3c; } /* 0x23b26: bge 0x23b3c */
    s1 = *(float *)(r4 + (24)); /* 0x23b28: vldr s1, [r4, #24] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23b2c: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23b30: vmrs APSR_nzcv, fpscr */
    if (!c) { goto L23c34; } /* 0x23b34: blo 0x23c34 */
L23b36: flags_add(r2, 0x1, &n, &z, &c, &v); r2 = r2 + (0x1); /* 0x23b36: adds r2, r2, #0x1 */
    *(AliasWord *)(r4 + (0x3c)) = r2; /* 0x23b38: str r2, [r4, #0x3c] */
    goto L23b5a; /* 0x23b3a: b 0x23b5a */
L23b3c: *(AliasWord *)(r4 + (0x3c)) = r7; /* 0x23b3c: str r7, [r4, #0x3c] */
    s1 = *(float *)(r4 + (28)); /* 0x23b3e: vldr s1, [r4, #28] */
    s0 = *(float *)(r4 + (24)); /* 0x23b42: vldr s0, [r4, #24] */
    *(float *)(r4 + (28)) = s0; /* 0x23b46: vstr s0, [r4, #28] */
    s1 = (s0 - s1); /* 0x23b4a: vsub.f32 s1, s0, s1 */
    s2 = (s1 / s0); /* 0x23b4e: vdiv.f32 s2, s1, s0 */
    *(float *)(r4 + (44)) = s2; /* 0x23b52: vstr s2, [r4, #44] */
    *(float *)(r4 + (24)) = s20; /* 0x23b56: vstr s20, [r4, #24] */
L23b5a: s1 = from_bits(r0); /* 0x23b5a: vmov s1, r0 */
    s0 = *(float *)(r4 + (4)); /* 0x23b5e: vldr s0, [r4, #4] */
    r2 = *(AliasWord *)(r4 + (0x48)); /* 0x23b62: ldr r2, [r4, #0x48] */
    s1 = (float)(int32_t)to_bits(s1); /* 0x23b64: vcvt.f32.s32 s1, s1 */
    flags_sub(r2, 0x0, &n, &z, &c, &v); /* 0x23b68: cmp r2, #0x0 */
    s1 = -s1 + (s0 * s19); /* 0x23b6a: vnmls.f32 s1, s0, s19 */
    s2 = (s18 / s1); /* 0x23b6e: vdiv.f32 s2, s18, s1 */
    ; /* 0x23b72: itt ne */
    if (!z) { r2 = r2 - (0x1); } /* 0x23b74: subne r2, r2, #0x1 */
    if (!z) { *(AliasWord *)(r4 + (0x48)) = r2; } /* 0x23b76: strne r2, [r4, #0x48] */
    r2 = *(AliasWord *)(r4 + (0x34)); /* 0x23b78: ldr r2, [r4, #0x34] */
    if (r2 == 0) goto L23b82; /* 0x23b7a: cbz r2, 0x23b82 */
    flags_sub(r2, 0x1, &n, &z, &c, &v); /* 0x23b7c: cmp r2, #0x1 */
    if (z) { goto L23b94; } /* 0x23b7e: beq 0x23b94 */
    goto L23b98; /* 0x23b80: b 0x23b98 */
L23b82: r2 = 0x3efae148u; /* 0x23b82: ldr r2, [pc, #0x110] */
    r3 = *(AliasWord *)(r4 + (0x2c)); /* 0x23b84: ldr r3, [r4, #0x2c] */
    flags_sub(r3, r2, &n, &z, &c, &v); /* 0x23b86: cmp r3, r2 */
    if (z || n != v) { goto L23b98; } /* 0x23b88: ble 0x23b98 */
    r2 = *(AliasWord *)(r4 + (0x48)); /* 0x23b8a: ldr r2, [r4, #0x48] */
    if (r2 != 0) goto L23b98; /* 0x23b8c: cbnz r2, 0x23b98 */
    r2 = 0x1; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x23b8e: movs r2, #0x1 */
    *(AliasWord *)(r4 + (0x34)) = r2; /* 0x23b90: str r2, [r4, #0x34] */
    *(AliasWord *)(r4 + (0x48)) = r1; /* 0x23b92: str r1, [r4, #0x48] */
L23b94: *(AliasWord *)(r4 + (0x40)) = r7; /* 0x23b94: str r7, [r4, #0x40] */
    *(AliasWord *)(r4 + (0x34)) = r7; /* 0x23b96: str r7, [r4, #0x34] */
L23b98: r1 = *(AliasWord *)(r4 + (0x40)); /* 0x23b98: ldr r1, [r4, #0x40] */
    flags_sub(r1, r0, &n, &z, &c, &v); /* 0x23b9a: cmp r1, r0 */
    if (n == v) { goto L23bea; } /* 0x23b9c: bge 0x23bea */
    s1 = *(float *)(r4 + (48)); /* 0x23b9e: vldr s1, [r4, #48] */
    s0 = s20; /* 0x23ba2: vmov.f32 s0, s20 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23ba6: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23baa: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23bde; } /* 0x23bae: beq 0x23bde */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23bb0: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23bb4: vmrs APSR_nzcv, fpscr */
    s3 = s17; /* 0x23bb8: vmov.f32 s3, s17 */
    if (z || n != v) { goto L23bd0; } /* 0x23bbc: ble 0x23bd0 */
    s1 = (s1 + s3); /* 0x23bbe: vadd.f32 s1, s1, s3 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23bc2: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23bc6: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23be2; } /* 0x23bca: ble 0x23be2 */
    goto L23bde; /* 0x23bcc: b 0x23bde */
L23bce: goto L23c42; /* 0x23bce: b 0x23c42 */
L23bd0: s1 = (s1 - s3); /* 0x23bd0: vsub.f32 s1, s1, s3 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23bd4: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23bd8: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23be2; } /* 0x23bdc: bhs 0x23be2 */
L23bde: s1 = s0; /* 0x23bde: vmov.f32 s1, s0 */
L23be2: *(float *)(r4 + (48)) = s1; /* 0x23be2: vstr s1, [r4, #48] */
    flags_add(r1, 0x1, &n, &z, &c, &v); r1 = r1 + (0x1); /* 0x23be6: adds r1, r1, #0x1 */
    *(AliasWord *)(r4 + (0x40)) = r1; /* 0x23be8: str r1, [r4, #0x40] */
L23bea: s0 = *(float *)(r4 + (48)); /* 0x23bea: vldr s0, [r4, #48] */
    r1 = to_bits(s0); /* 0x23bee: vmov r1, s0 */
    flags_sub(r1, 0x3f800000, &n, &z, &c, &v); /* 0x23bf2: cmp.w r1, #0x3f800000 */
    if (n == v) { goto L23c06; } /* 0x23bf6: bge 0x23c06 */
    r1 = *(AliasWord *)(r4 + (0x40)); /* 0x23bf8: ldr r1, [r4, #0x40] */
    flags_sub(r1, r0, &n, &z, &c, &v); /* 0x23bfa: cmp r1, r0 */
    ; /* 0x23bfc: itt ge */
    if (n == v) { s0 = (s0 + s2); } /* 0x23bfe: vaddge.f32 s0, s0, s2 */
    if (n == v) { *(float *)(r4 + (48)) = s0; } /* 0x23c02: vstrge s0, [r4, #48] */
L23c06: r0 = to_bits(s0); /* 0x23c06: vmov r0, s0 */
    *(AliasWord *)(r4 + (0x10)) = r0; /* 0x23c0a: str r0, [r4, #0x10] */
    flags_sub(r0, 0x3f800000, &n, &z, &c, &v); /* 0x23c0c: cmp.w r0, #0x3f800000 */
    if (!z && n == v) { goto L23c78; } /* 0x23c10: bgt 0x23c78 */
L23c12: r0 = *(AliasWord *)(r4 + (0xc)); /* 0x23c12: ldr r0, [r4, #0xc] */
    flags_sub(r0, 0x3f800000, &n, &z, &c, &v); /* 0x23c14: cmp.w r0, #0x3f800000 */
    if (!z) { goto L23c26; } /* 0x23c18: bne 0x23c26 */
    s0 = *(float *)(r4 + (16)); /* 0x23c1a: vldr s0, [r4, #16] */
    s0 = (s0 * s0); /* 0x23c1e: vmul.f32 s0, s0, s0 */
    *(float *)(r4 + (16)) = s0; /* 0x23c22: vstr s0, [r4, #16] */
L23c26: flags_sub(r0, 0x40000000, &n, &z, &c, &v); /* 0x23c26: cmp.w r0, #0x40000000 */
    ; /* 0x23c2a: it ne */
    if (!z) { s0 = *(float *)(r4 + (16)); } /* 0x23c2c: vldrne s0, [r4, #16] */
    if (z) { goto L23c52; } /* 0x23c30: beq 0x23c52 */
L23c32: goto L23c36; /* 0x23c32: b 0x23c36 */
L23c34: goto L23c72; /* 0x23c34: b 0x23c72 */
L23c36: s0 = (s16 * s0); /* 0x23c36: vmul.f32 s0, s16, s0 */
    *(float *)(r6 + (0)) = s0; /* 0x23c3a: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x23c3e: vstr s0, [r6, #4] */
L23c42: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x23c42: adds r5, r5, #0x2 */
    flags_sub(r5, r8, &n, &z, &c, &v); /* 0x23c44: cmp r5, r8 */
    if (n != v) { goto L23ad4; } /* 0x23c46: blt.w 0x23ad4 */
    ; /* 0x23c4a: vpop {d8, d9, d10} */
    return; /* 0x23c4e: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
L23c52: s1 = *(float *)(r4 + (16)); /* 0x23c52: vldr s1, [r4, #16] */
    s0 = __builtin_sqrtf(s1); /* 0x23c56: vsqrt.f32 s0, s1 */
    fn = (s0 < s0); fz = (s0 == s0); fv = (s0 != s0 || s0 != s0); fc = !fn; /* 0x23c5a: vcmp.f32 s0, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23c5e: vmrs APSR_nzcv, fpscr */
    ; /* 0x23c62: itt ne */
    if (!z) { s0 = s1; } /* 0x23c64: vmovne.f32 s0, s1 */
    if (!z) { s0 = __builtin_sqrtf(s0); } /* 0x23c68: blne 0x239c4 */
    *(float *)(r4 + (16)) = s0; /* 0x23c6c: vstr s0, [r4, #16] */
    goto L23c32; /* 0x23c70: b 0x23c32 */
L23c72: *(float *)(r4 + (24)) = s0; /* 0x23c72: vstr s0, [r4, #24] */
    goto L23b36; /* 0x23c76: b 0x23b36 */
L23c78: *(float *)(r4 + (16)) = s18; /* 0x23c78: vstr s18, [r4, #16] */
    goto L23c12; /* 0x23c7c: b 0x23c12 */
}

AMPERO_EFFECT(init, process);
