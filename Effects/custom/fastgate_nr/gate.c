/* C transcription of FastGate. Stock NR SHA-256: 1f5ba919ab95ebb9826bb489f30cf7df90c3ec24c3bf53d030e914a14351ffa9 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[28];

#include "../stock_gate_threshold.h"
static const float knob_curve[] = {
    0x1.0101020000000p-8f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s3 = 0, s4 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x38c84: push {r4, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x38c86: ldr r2, [pc, #0x118] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x38c88: ldr r4, [pc, #0x118] */
    ; /* 0x38c8a: vpush {d8, d9} */
    s16 = 1.000000e+00f; /* 0x38c8e: vmov.f32 s16, #1.000000e+00 */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x38c92: ldrh r1, [r0] */
    s2 = *(float *)(r2 + (0)); /* 0x38c94: vldr s2, [r2] */
    s1 = -0x1.9000000000000p+6f; /* 0x38c98: vldr s1, [pc, #268] */
    s17 = 0x0.0p+0f; /* 0x38c9c: vldr s17, [pc, #268] */
    s0 = from_bits(r1); /* 0x38ca0: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x38ca4: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s2); /* 0x38ca8: vmul.f32 s0, s0, s2 */
    s2 = 2.000000e+01f; /* 0x38cac: vmov.f32 s2, #2.000000e+01 */
    *(float *)(r4 + (48)) = s0; /* 0x38cb0: vstr s0, [r4, #48] */
    s0 = (s16 - s0); /* 0x38cb4: vsub.f32 s0, s16, s0 */
    r0 = *(uint16_t *)(r0 + (0x2)); /* 0x38cb8: ldrh r0, [r0, #0x2] */
    s0 = (s0 * s1); /* 0x38cba: vmul.f32 s0, s0, s1 */
    s1 = from_bits(r0); /* 0x38cbe: vmov s1, r0 */
    s1 = (float)to_bits(s1); /* 0x38cc2: vcvt.f32.u32 s1, s1 */
    *(float *)(r4 + (56)) = s1; /* 0x38cc6: vstr s1, [r4, #56] */
    s1 = (s0 / s2); /* 0x38cca: vdiv.f32 s1, s0, s2 */
    *(float *)(r4 + (32)) = s17; /* 0x38cce: vstr s17, [r4, #32] */
    *(float *)(r4 + (36)) = s17; /* 0x38cd2: vstr s17, [r4, #36] */
    *(float *)(r4 + (40)) = s17; /* 0x38cd6: vstr s17, [r4, #40] */
    *(float *)(r4 + (28)) = s17; /* 0x38cda: vstr s17, [r4, #28] */
    *(float *)(r4 + (4)) = s0; /* 0x38cde: vstr s0, [r4, #4] */
    s0 = 1.000000e+01f; /* 0x38ce2: vmov.f32 s0, #1.000000e+01 */
    s0 = gate_threshold(state[12]); /* 0x38ce6: bl 0x382ec */
    s1 = 0x1.0624de0000000p-10f; /* 0x38cea: vldr s1, [pc, #196] */
    s2 = 0x1.e71de60000000p-1f; /* 0x38cee: vldr s2, [pc, #196] */
    *(float *)(r4 + (0)) = s0; /* 0x38cf2: vstr s0, [r4] */
    *(float *)(r4 + (8)) = s1; /* 0x38cf6: vstr s1, [r4, #8] */
    *(float *)(r4 + (12)) = s2; /* 0x38cfa: vstr s2, [r4, #12] */
    s0 = *(float *)(r4 + (56)); /* 0x38cfe: vldr s0, [r4, #56] */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x38d02: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x38d06: vmrs APSR_nzcv, fpscr */
    ; /* 0x38d0a: ittee eq */
    if (z) { s0 = 0x1.47ae140000000p-6f; } /* 0x38d0c: vldreq s0, [pc, #168] */
    if (z) { s1 = 0x1.feb8520000000p-1f; } /* 0x38d10: vldreq s1, [pc, #168] */
    if (!z) { s0 = 0x1.99999a0000000p-3f; } /* 0x38d14: vldrne s0, [pc, #168] */
    if (!z) { s1 = 0x1.ffe5ca0000000p-1f; } /* 0x38d18: vldrne s1, [pc, #168] */
    *(float *)(r4 + (16)) = s0; /* 0x38d1c: vstr s0, [r4, #16] */
    s19 = 0x1.757dee0000000p-9f; /* 0x38d20: vldr s19, [pc, #164] */
    *(float *)(r4 + (20)) = s1; /* 0x38d24: vstr s1, [r4, #20] */
    *(float *)(r4 + (24)) = s17; /* 0x38d28: vstr s17, [r4, #24] */
    s0 = s19; /* 0x38d2c: vmov.f32 s0, s19 */
    s0 = from_bits(0x3b3abee6u); /* 0x38d30: bl 0x38950 */
    s1 = 0x1.69fbe80000000p+0f; /* 0x38d34: vldr s1, [pc, #148] */
    s18 = (s0 / s1); /* 0x38d38: vdiv.f32 s18, s0, s1 */
    s0 = (s18 + s16); /* 0x38d3c: vadd.f32 s0, s18, s16 */
    s17 = (s16 / s0); /* 0x38d40: vdiv.f32 s17, s16, s0 */
    s0 = s19; /* 0x38d44: vmov.f32 s0, s19 */
    s0 = from_bits(0x3f7fffbcu); /* 0x38d48: bl 0x3819c */
    s1 = (s16 - s0); /* 0x38d4c: vsub.f32 s1, s16, s0 */
    s3 = -2.000000e+00f; /* 0x38d50: vmov.f32 s3, #-2.000000e+00 */
    s2 = 5.000000e-01f; /* 0x38d54: vmov.f32 s2, #5.000000e-01 */
    s0 = (s0 * s3); /* 0x38d58: vmul.f32 s0, s0, s3 */
    s2 = (s1 * s2); /* 0x38d5c: vmul.f32 s2, s1, s2 */
    r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x38d60: ldr r0, [pc, #0x6c] */
    s3 = (s16 - s18); /* 0x38d62: vsub.f32 s3, s16, s18 */
    s4 = (s0 * s17); /* 0x38d66: vmul.f32 s4, s0, s17 */
    s0 = (s2 * s17); /* 0x38d6a: vmul.f32 s0, s2, s17 */
    s1 = (s1 * s17); /* 0x38d6e: vmul.f32 s1, s1, s17 */
    r1 = (uintptr_t)((uint8_t *)state + 60); /* 0x38d72: ldr r1, [pc, #0x60] */
    *(float *)(r0 + (0)) = s0; /* 0x38d74: vstr s0, [r0] */
    s3 = (s3 * s17); /* 0x38d78: vmul.f32 s3, s3, s17 */
    *(float *)(r0 + (4)) = s1; /* 0x38d7c: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x38d80: vstr s0, [r0, #8] */
    *(float *)(r1 + (0)) = s4; /* 0x38d84: vstr s4, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x38d88: vstr s3, [r1, #4] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x38d8c: movs r1, #0x0 */
    *(AliasWord *)(r0 + (0xc)) = r1; /* 0x38d8e: str r1, [r0, #0xc] */
    *(AliasWord *)(r0 + (0x10)) = r1; /* 0x38d90: str r1, [r0, #0x10] */
    *(AliasWord *)(r0 + (0x14)) = r1; /* 0x38d92: str r1, [r0, #0x14] */
    *(AliasWord *)(r0 + (0x18)) = r1; /* 0x38d94: str r1, [r0, #0x18] */
    *(AliasWord *)(r0 + (0x1c)) = r1; /* 0x38d96: str r1, [r0, #0x1c] */
    *(AliasWord *)(r0 + (0x20)) = r1; /* 0x38d98: str r1, [r0, #0x20] */
    ; /* 0x38d9a: vpop {d8, d9} */
    return; /* 0x38d9e: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r2 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x38dd8: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x38ddc: ldr r4, [pc, #0x210] */
    r10 = r0; /* 0x38dde: mov r10, r0 */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x38de0: subs r7, r1, #0x0 */
    ; /* 0x38de2: vpush {d8, d9, d10, d11, d12, d13} */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x38de6: ldrh r0, [r2] */
    s17 = 0x0.0p+0f; /* 0x38de8: vldr s17, [pc, #520] */
    s0 = from_bits(r0); /* 0x38dec: vmov s0, r0 */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x38df0: ldr r0, [pc, #0x204] */
    r5 = 0x0; /* 0x38df2: mov.w r5, #0x0 */
    r11 = (uintptr_t)on;
    s0 = (float)to_bits(s0); /* 0x38dfa: vcvt.f32.u32 s0, s0 */
    s1 = *(float *)(r0 + (0)); /* 0x38dfe: vldr s1, [r0] */
    s0 = (s0 * s1); /* 0x38e02: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (44)) = s0; /* 0x38e06: vstr s0, [r4, #44] */
    r0 = *(uint16_t *)(r2 + (0x2)); /* 0x38e0a: ldrh r0, [r2, #0x2] */
    s0 = from_bits(r0); /* 0x38e0c: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x38e10: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (52)) = s0; /* 0x38e14: vstr s0, [r4, #52] */
    ; /* 0x38e18: itt le */
    ; /* 0x38e1a: vpople {d8, d9, d10, d11, d12, d13} */
    if (z || n != v) { return; } /* 0x38e1e: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s20 = -0x1.9000000000000p+6f; /* 0x38e22: vldr s20, [pc, #472] */
    s21 = 2.000000e+01f; /* 0x38e26: vmov.f32 s21, #2.000000e+01 */
    s22 = 0x1.47ae140000000p-6f; /* 0x38e2a: vldr s22, [pc, #468] */
    s23 = 0x1.feb8520000000p-1f; /* 0x38e2e: vldr s23, [pc, #468] */
    s24 = 0x1.99999a0000000p-3f; /* 0x38e32: vldr s24, [pc, #468] */
    s25 = 0x1.ffe5ca0000000p-1f; /* 0x38e36: vldr s25, [pc, #468] */
    r8 = (uintptr_t)((uint8_t *)state + 80); /* 0x38e3a: ldr.w r8, [pc, #0x1d4] */
    r9 = 0x0; /* 0x38e3e: mov.w r9, #0x0 */
    s19 = 2.000000e+00f; /* 0x38e42: vmov.f32 s19, #2.000000e+00 */
    s16 = 1.000000e+00f; /* 0x38e46: vmov.f32 s16, #1.000000e+00 */
    ; /* 0x38e4a: nop  */
L38e4c: r0 = *(uint8_t *)(r11 + (0)); /* 0x38e4c: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x38e50: cmp r0, #0x0 */
    if (z) { goto L38f50; } /* 0x38e52: beq 0x38f50 */
    s1 = *(float *)(r4 + (48)); /* 0x38e54: vldr s1, [r4, #48] */
    s0 = *(float *)(r4 + (44)); /* 0x38e58: vldr s0, [r4, #44] */
    r6 = r10 + (((uint32_t)r5 << 2)); /* 0x38e5c: add.w r6, r10, r5, lsl #2 */
    s18 = *(float *)(r6 + (0)); /* 0x38e60: vldr s18, [r6] */
    s26 = *(float *)(r6 + (4)); /* 0x38e64: vldr s26, [r6, #4] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x38e68: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x38e6c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L38e92; } /* 0x38e70: beq 0x38e92 */
    *(float *)(r4 + (48)) = s0; /* 0x38e72: vstr s0, [r4, #48] */
    s0 = (s16 - s0); /* 0x38e76: vsub.f32 s0, s16, s0 */
    s0 = (s0 * s20); /* 0x38e7a: vmul.f32 s0, s0, s20 */
    *(float *)(r4 + (4)) = s0; /* 0x38e7e: vstr s0, [r4, #4] */
    s1 = (s0 / s21); /* 0x38e82: vdiv.f32 s1, s0, s21 */
    s0 = 1.000000e+01f; /* 0x38e86: vmov.f32 s0, #1.000000e+01 */
    s0 = gate_threshold(state[12]); /* 0x38e8a: bl 0x382ec */
    *(float *)(r4 + (0)) = s0; /* 0x38e8e: vstr s0, [r4] */
L38e92: s1 = *(float *)(r4 + (56)); /* 0x38e92: vldr s1, [r4, #56] */
    s0 = *(float *)(r4 + (52)); /* 0x38e96: vldr s0, [r4, #52] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x38e9a: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x38e9e: vmrs APSR_nzcv, fpscr */
    if (z) { goto L38ec2; } /* 0x38ea2: beq 0x38ec2 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x38ea4: vcmpe.f32 s0, #0 */
    *(float *)(r4 + (56)) = s0; /* 0x38ea8: vstr s0, [r4, #56] */
    n = fn; z = fz; c = fc; v = fv; /* 0x38eac: vmrs APSR_nzcv, fpscr */
    ; /* 0x38eb0: ittee eq */
    if (z) { *(float *)(r4 + (16)) = s22; } /* 0x38eb2: vstreq s22, [r4, #16] */
    if (z) { *(float *)(r4 + (20)) = s23; } /* 0x38eb6: vstreq s23, [r4, #20] */
    if (!z) { *(float *)(r4 + (16)) = s24; } /* 0x38eba: vstrne s24, [r4, #16] */
    if (!z) { *(float *)(r4 + (20)) = s25; } /* 0x38ebe: vstrne s25, [r4, #20] */
L38ec2: s1 = __builtin_fabsf(s26); /* 0x38ec2: vabs.f32 s1, s26 */
    r1 = (uintptr_t)((uint8_t *)state + 68); /* 0x38ec6: ldr r1, [pc, #0x14c] */
    *(float *)(r8 + (0)) = s1; /* 0x38ec8: vstr s1, [r8] */
    s3 = *(float *)(r8 + (4)); /* 0x38ecc: vldr s3, [r8, #4] */
    s0 = *(float *)(r1 + (0)); /* 0x38ed0: vldr s0, [r1] */
    s9 = *(float *)(r1 + (4)); /* 0x38ed4: vldr s9, [r1, #4] */
    s8 = *(float *)(r1 + (8)); /* 0x38ed8: vldr s8, [r1, #8] */
    s0 = (s1 * s0); /* 0x38edc: vmul.f32 s0, s1, s0 */
    s7 = *(float *)(r8 + (8)); /* 0x38ee0: vldr s7, [r8, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 60); /* 0x38ee4: ldr r2, [pc, #0x130] */
    r0 = r1 + (0x18); /* 0x38ee6: add.w r0, r1, #0x18 */
    s0 = s0 + (s3 * s9); /* 0x38eea: vmla.f32 s0, s3, s9 */
    s5 = *(float *)(r2 + (0)); /* 0x38eee: vldr s5, [r2] */
    s2 = *(float *)(r0 + (4)); /* 0x38ef2: vldr s2, [r0, #4] */
    s6 = *(float *)(r2 + (4)); /* 0x38ef6: vldr s6, [r2, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x38efa: vldr s4, [r0, #8] */
    s0 = s0 + (s7 * s8); /* 0x38efe: vmla.f32 s0, s7, s8 */
    s0 = s0 - (s2 * s5); /* 0x38f02: vmls.f32 s0, s2, s5 */
    s0 = s0 - (s4 * s6); /* 0x38f06: vmls.f32 s0, s4, s6 */
    *(float *)(r0 + (0)) = s0; /* 0x38f0a: vstr s0, [r0] */
    *(float *)(r8 + (8)) = s3; /* 0x38f0e: vstr s3, [r8, #8] */
    *(float *)(r8 + (4)) = s1; /* 0x38f12: vstr s1, [r8, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x38f16: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x38f1a: vstr s0, [r0, #4] */
    s0 = (s0 * s19); /* 0x38f1e: vmul.f32 s0, s0, s19 */
    s1 = *(float *)(r4 + (0)); /* 0x38f22: vldr s1, [r4] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x38f26: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x38f2a: vmrs APSR_nzcv, fpscr */
    ; /* 0x38f2e: ite lo */
    if (!c) { *(float *)(r4 + (32)) = s17; } /* 0x38f30: vstrlo s17, [r4, #32] */
    if (c) { *(float *)(r4 + (32)) = s16; } /* 0x38f34: vstrhs s16, [r4, #32] */
    s1 = *(float *)(r4 + (32)); /* 0x38f38: vldr s1, [r4, #32] */
    s0 = *(float *)(r4 + (40)); /* 0x38f3c: vldr s0, [r4, #40] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x38f40: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x38f44: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L38f68; } /* 0x38f48: ble 0x38f68 */
    s2 = *(float *)(r4 + (12)); /* 0x38f4a: vldr s2, [r4, #12] */
    goto L38f52; /* 0x38f4e: b 0x38f52 */
L38f50: goto L38fc6; /* 0x38f50: b 0x38fc6 */
L38f52: s0 = (s2 * s0); /* 0x38f52: vmul.f32 s0, s2, s0 */
    s2 = (s16 - s2); /* 0x38f56: vsub.f32 s2, s16, s2 */
    s0 = s0 + (s2 * s1); /* 0x38f5a: vmla.f32 s0, s2, s1 */
    *(float *)(r4 + (36)) = s0; /* 0x38f5e: vstr s0, [r4, #36] */
    *(float *)(r4 + (28)) = s17; /* 0x38f62: vstr s17, [r4, #28] */
    goto L38fb0; /* 0x38f66: b 0x38fb0 */
L38f68: s2 = *(float *)(r4 + (28)); /* 0x38f68: vldr s2, [r4, #28] */
    s3 = *(float *)(r4 + (24)); /* 0x38f6c: vldr s3, [r4, #24] */
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x38f70: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x38f74: vmrs APSR_nzcv, fpscr */
    if (c && !z) { goto L38f88; } /* 0x38f78: bhi 0x38f88 */
    s1 = (s2 + s16); /* 0x38f7a: vadd.f32 s1, s2, s16 */
    *(float *)(r4 + (36)) = s0; /* 0x38f7e: vstr s0, [r4, #36] */
    *(float *)(r4 + (28)) = s1; /* 0x38f82: vstr s1, [r4, #28] */
    goto L38fb0; /* 0x38f86: b 0x38fb0 */
L38f88: fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x38f88: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x38f8c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L38fb0; } /* 0x38f90: ble 0x38fb0 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x38f92: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x38f96: vmrs APSR_nzcv, fpscr */
    if (c && !z) { goto L38fb0; } /* 0x38f9a: bhi 0x38fb0 */
    s2 = *(float *)(r4 + (20)); /* 0x38f9c: vldr s2, [r4, #20] */
    s0 = (s2 * s0); /* 0x38fa0: vmul.f32 s0, s2, s0 */
    s2 = (s16 - s2); /* 0x38fa4: vsub.f32 s2, s16, s2 */
    s0 = s0 + (s2 * s1); /* 0x38fa8: vmla.f32 s0, s2, s1 */
    *(float *)(r4 + (36)) = s0; /* 0x38fac: vstr s0, [r4, #36] */
L38fb0: s1 = *(float *)(r4 + (36)); /* 0x38fb0: vldr s1, [r4, #36] */
    *(float *)(r4 + (40)) = s1; /* 0x38fb4: vstr s1, [r4, #40] */
    s0 = (s18 * s1); /* 0x38fb8: vmul.f32 s0, s18, s1 */
    *(float *)(r6 + (0)) = s0; /* 0x38fbc: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x38fc0: vstr s0, [r6, #4] */
    goto L38fe0; /* 0x38fc4: b 0x38fe0 */
L38fc6: r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x38fc6: ldr r0, [pc, #0x4c] */
    *(AliasWord *)(r0 + (0xc)) = r9; /* 0x38fc8: str.w r9, [r0, #0xc] */
    *(AliasWord *)(r0 + (0x10)) = r9; /* 0x38fcc: str.w r9, [r0, #0x10] */
    *(AliasWord *)(r0 + (0x14)) = r9; /* 0x38fd0: str.w r9, [r0, #0x14] */
    *(AliasWord *)(r0 + (0x18)) = r9; /* 0x38fd4: str.w r9, [r0, #0x18] */
    *(AliasWord *)(r0 + (0x1c)) = r9; /* 0x38fd8: str.w r9, [r0, #0x1c] */
    *(AliasWord *)(r0 + (0x20)) = r9; /* 0x38fdc: str.w r9, [r0, #0x20] */
L38fe0: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x38fe0: adds r5, r5, #0x2 */
    flags_sub(r5, r7, &n, &z, &c, &v); /* 0x38fe2: cmp r5, r7 */
    if (n != v) { goto L38e4c; } /* 0x38fe4: blt.w 0x38e4c */
    ; /* 0x38fe8: vpop {d8, d9, d10, d11, d12, d13} */
    return; /* 0x38fec: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
