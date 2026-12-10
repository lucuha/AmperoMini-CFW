/* C transcription of SmartGate. Stock NR SHA-256: 8ff41ea5774308e8c9d3d188ba82175786e604b524cea93e577414d516840ed0 */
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
    uintptr_t r0 = 0, r1 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s3 = 0, s4 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x38c84: push {r4, lr} */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x38c86: ldr r1, [pc, #0xf8] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x38c88: ldr r4, [pc, #0x100] */
    s1 = -0x1.9000000000000p+6f; /* 0x38c8a: vldr s1, [pc, #248] */
    ; /* 0x38c8e: vpush {d8, d9} */
    s16 = 1.000000e+00f; /* 0x38c92: vmov.f32 s16, #1.000000e+00 */
    r0 = *(uint16_t *)(r0 + (0)); /* 0x38c96: ldrh r0, [r0] */
    s2 = *(float *)(r1 + (0)); /* 0x38c98: vldr s2, [r1] */
    s0 = from_bits(r0); /* 0x38c9c: vmov s0, r0 */
    s17 = 0x0.0p+0f; /* 0x38ca0: vldr s17, [pc, #228] */
    s0 = (float)to_bits(s0); /* 0x38ca4: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s2); /* 0x38ca8: vmul.f32 s0, s0, s2 */
    *(float *)(r4 + (48)) = s0; /* 0x38cac: vstr s0, [r4, #48] */
    s2 = (s16 - s0); /* 0x38cb0: vsub.f32 s2, s16, s0 */
    *(float *)(r4 + (32)) = s17; /* 0x38cb4: vstr s17, [r4, #32] */
    *(float *)(r4 + (36)) = s17; /* 0x38cb8: vstr s17, [r4, #36] */
    *(float *)(r4 + (40)) = s17; /* 0x38cbc: vstr s17, [r4, #40] */
    s0 = (s2 * s1); /* 0x38cc0: vmul.f32 s0, s2, s1 */
    s2 = 2.000000e+01f; /* 0x38cc4: vmov.f32 s2, #2.000000e+01 */
    *(float *)(r4 + (28)) = s17; /* 0x38cc8: vstr s17, [r4, #28] */
    *(float *)(r4 + (4)) = s0; /* 0x38ccc: vstr s0, [r4, #4] */
    s1 = (s0 / s2); /* 0x38cd0: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x38cd4: vmov.f32 s0, #1.000000e+01 */
    s0 = gate_threshold(state[12]); /* 0x38cd8: bl 0x382ec */
    s1 = 0x1.89374c0000000p-9f; /* 0x38cdc: vldr s1, [pc, #176] */
    *(float *)(r4 + (0)) = s0; /* 0x38ce0: vstr s0, [r4] */
    s2 = 0x1.f78d500000000p-1f; /* 0x38ce4: vldr s2, [pc, #172] */
    s3 = 0x1.99999a0000000p-4f; /* 0x38ce8: vldr s3, [pc, #172] */
    *(float *)(r4 + (8)) = s1; /* 0x38cec: vstr s1, [r4, #8] */
    s4 = 0x1.ffbe760000000p-1f; /* 0x38cf0: vldr s4, [pc, #168] */
    *(float *)(r4 + (12)) = s2; /* 0x38cf4: vstr s2, [r4, #12] */
    s19 = 0x1.757dee0000000p-9f; /* 0x38cf8: vldr s19, [pc, #164] */
    *(float *)(r4 + (16)) = s3; /* 0x38cfc: vstr s3, [r4, #16] */
    *(float *)(r4 + (20)) = s4; /* 0x38d00: vstr s4, [r4, #20] */
    *(float *)(r4 + (24)) = s17; /* 0x38d04: vstr s17, [r4, #24] */
    s0 = s19; /* 0x38d08: vmov.f32 s0, s19 */
    s0 = from_bits(0x3b3abee6u); /* 0x38d0c: bl 0x38950 */
    s1 = 0x1.69fbe80000000p+0f; /* 0x38d10: vldr s1, [pc, #144] */
    s18 = (s0 / s1); /* 0x38d14: vdiv.f32 s18, s0, s1 */
    s0 = (s18 + s16); /* 0x38d18: vadd.f32 s0, s18, s16 */
    s17 = (s16 / s0); /* 0x38d1c: vdiv.f32 s17, s16, s0 */
    s0 = s19; /* 0x38d20: vmov.f32 s0, s19 */
    s0 = from_bits(0x3f7fffbcu); /* 0x38d24: bl 0x3819c */
    s1 = (s16 - s0); /* 0x38d28: vsub.f32 s1, s16, s0 */
    s3 = -2.000000e+00f; /* 0x38d2c: vmov.f32 s3, #-2.000000e+00 */
    s2 = 5.000000e-01f; /* 0x38d30: vmov.f32 s2, #5.000000e-01 */
    s0 = (s0 * s3); /* 0x38d34: vmul.f32 s0, s0, s3 */
    s2 = (s1 * s2); /* 0x38d38: vmul.f32 s2, s1, s2 */
    r0 = (uintptr_t)((uint8_t *)state + 60); /* 0x38d3c: ldr r0, [pc, #0x68] */
    r1 = r4 + (0x34); /* 0x38d3e: add.w r1, r4, #0x34 */
    s3 = (s16 - s18); /* 0x38d42: vsub.f32 s3, s16, s18 */
    s4 = (s0 * s17); /* 0x38d46: vmul.f32 s4, s0, s17 */
    s0 = (s2 * s17); /* 0x38d4a: vmul.f32 s0, s2, s17 */
    s1 = (s1 * s17); /* 0x38d4e: vmul.f32 s1, s1, s17 */
    s3 = (s3 * s17); /* 0x38d52: vmul.f32 s3, s3, s17 */
    *(float *)(r0 + (0)) = s0; /* 0x38d56: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x38d5a: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x38d5e: vstr s0, [r0, #8] */
    *(float *)(r1 + (0)) = s4; /* 0x38d62: vstr s4, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x38d66: vstr s3, [r1, #4] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x38d6a: movs r1, #0x0 */
    *(AliasWord *)(r0 + (0xc)) = r1; /* 0x38d6c: str r1, [r0, #0xc] */
    *(AliasWord *)(r0 + (0x10)) = r1; /* 0x38d6e: str r1, [r0, #0x10] */
    *(AliasWord *)(r0 + (0x14)) = r1; /* 0x38d70: str r1, [r0, #0x14] */
    *(AliasWord *)(r0 + (0x18)) = r1; /* 0x38d72: str r1, [r0, #0x18] */
    *(AliasWord *)(r0 + (0x1c)) = r1; /* 0x38d74: str r1, [r0, #0x1c] */
    *(AliasWord *)(r0 + (0x20)) = r1; /* 0x38d76: str r1, [r0, #0x20] */
    ; /* 0x38d78: vpop {d8, d9} */
    return; /* 0x38d7c: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r2 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x38dac: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x38db0: ldr r4, [pc, #0x1c0] */
    r10 = r0; /* 0x38db2: mov r10, r0 */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x38db4: subs r7, r1, #0x0 */
    ; /* 0x38db6: vpush {d8, d9, d10, d11} */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x38dba: ldrh r0, [r2] */
    s17 = 0x0.0p+0f; /* 0x38dbc: vldr s17, [pc, #440] */
    s0 = from_bits(r0); /* 0x38dc0: vmov s0, r0 */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x38dc4: ldr r0, [pc, #0x1b4] */
    r5 = 0x0; /* 0x38dc6: mov.w r5, #0x0 */
    r11 = (uintptr_t)on;
    s0 = (float)to_bits(s0); /* 0x38dce: vcvt.f32.u32 s0, s0 */
    s1 = *(float *)(r0 + (0)); /* 0x38dd2: vldr s1, [r0] */
    s0 = (s0 * s1); /* 0x38dd6: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (44)) = s0; /* 0x38dda: vstr s0, [r4, #44] */
    ; /* 0x38dde: itt le */
    ; /* 0x38de0: vpople {d8, d9, d10, d11} */
    if (z || n != v) { return; } /* 0x38de4: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s20 = -0x1.9000000000000p+6f; /* 0x38de8: vldr s20, [pc, #404] */
    r8 = (uintptr_t)((uint8_t *)state + 84); /* 0x38dec: ldr.w r8, [pc, #0x194] */
    r9 = 0x0; /* 0x38df0: mov.w r9, #0x0 */
    s21 = 2.000000e+01f; /* 0x38df4: vmov.f32 s21, #2.000000e+01 */
    s19 = 2.000000e+00f; /* 0x38df8: vmov.f32 s19, #2.000000e+00 */
    s16 = 1.000000e+00f; /* 0x38dfc: vmov.f32 s16, #1.000000e+00 */
L38e00: r0 = *(uint8_t *)(r11 + (0)); /* 0x38e00: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x38e04: cmp r0, #0x0 */
    if (z) { goto L38ee8; } /* 0x38e06: beq 0x38ee8 */
    s1 = *(float *)(r4 + (48)); /* 0x38e08: vldr s1, [r4, #48] */
    s0 = *(float *)(r4 + (44)); /* 0x38e0c: vldr s0, [r4, #44] */
    r6 = r10 + (((uint32_t)r5 << 2)); /* 0x38e10: add.w r6, r10, r5, lsl #2 */
    s18 = *(float *)(r6 + (0)); /* 0x38e14: vldr s18, [r6] */
    s22 = *(float *)(r6 + (4)); /* 0x38e18: vldr s22, [r6, #4] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x38e1c: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x38e20: vmrs APSR_nzcv, fpscr */
    if (z) { goto L38e46; } /* 0x38e24: beq 0x38e46 */
    *(float *)(r4 + (48)) = s0; /* 0x38e26: vstr s0, [r4, #48] */
    s0 = (s16 - s0); /* 0x38e2a: vsub.f32 s0, s16, s0 */
    s0 = (s0 * s20); /* 0x38e2e: vmul.f32 s0, s0, s20 */
    *(float *)(r4 + (4)) = s0; /* 0x38e32: vstr s0, [r4, #4] */
    s1 = (s0 / s21); /* 0x38e36: vdiv.f32 s1, s0, s21 */
    s0 = 1.000000e+01f; /* 0x38e3a: vmov.f32 s0, #1.000000e+01 */
    s0 = gate_threshold(state[12]); /* 0x38e3e: bl 0x382ec */
    *(float *)(r4 + (0)) = s0; /* 0x38e42: vstr s0, [r4] */
L38e46: r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x38e46: ldr r0, [pc, #0x140] */
    s1 = __builtin_fabsf(s22); /* 0x38e48: vabs.f32 s1, s22 */
    r1 = r0 - (0xc); /* 0x38e4c: sub.w r1, r0, #0xc */
    r2 = (uintptr_t)((uint8_t *)state + 52); /* 0x38e50: ldr r2, [pc, #0x138] */
    *(float *)(r0 + (0)) = s1; /* 0x38e52: vstr s1, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x38e56: vldr s0, [r1] */
    s9 = *(float *)(r1 + (4)); /* 0x38e5a: vldr s9, [r1, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x38e5e: vldr s3, [r0, #4] */
    s0 = (s1 * s0); /* 0x38e62: vmul.f32 s0, s1, s0 */
    s8 = *(float *)(r1 + (8)); /* 0x38e66: vldr s8, [r1, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x38e6a: vldr s7, [r0, #8] */
    s5 = *(float *)(r2 + (0)); /* 0x38e6e: vldr s5, [r2] */
    s0 = s0 + (s3 * s9); /* 0x38e72: vmla.f32 s0, s3, s9 */
    s2 = *(float *)(r8 + (4)); /* 0x38e76: vldr s2, [r8, #4] */
    s6 = *(float *)(r2 + (4)); /* 0x38e7a: vldr s6, [r2, #4] */
    s4 = *(float *)(r8 + (8)); /* 0x38e7e: vldr s4, [r8, #8] */
    s0 = s0 + (s7 * s8); /* 0x38e82: vmla.f32 s0, s7, s8 */
    s0 = s0 - (s2 * s5); /* 0x38e86: vmls.f32 s0, s2, s5 */
    s0 = s0 - (s4 * s6); /* 0x38e8a: vmls.f32 s0, s4, s6 */
    *(float *)(r8 + (0)) = s0; /* 0x38e8e: vstr s0, [r8] */
    *(float *)(r0 + (8)) = s3; /* 0x38e92: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x38e96: vstr s1, [r0, #4] */
    *(float *)(r8 + (8)) = s2; /* 0x38e9a: vstr s2, [r8, #8] */
    *(float *)(r8 + (4)) = s0; /* 0x38e9e: vstr s0, [r8, #4] */
    s0 = (s0 * s19); /* 0x38ea2: vmul.f32 s0, s0, s19 */
    s1 = *(float *)(r4 + (0)); /* 0x38ea6: vldr s1, [r4] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x38eaa: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x38eae: vmrs APSR_nzcv, fpscr */
    ; /* 0x38eb2: ite lo */
    if (!c) { *(float *)(r4 + (32)) = s17; } /* 0x38eb4: vstrlo s17, [r4, #32] */
    if (c) { *(float *)(r4 + (32)) = s16; } /* 0x38eb8: vstrhs s16, [r4, #32] */
    s1 = *(float *)(r4 + (32)); /* 0x38ebc: vldr s1, [r4, #32] */
    s0 = *(float *)(r4 + (40)); /* 0x38ec0: vldr s0, [r4, #40] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x38ec4: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x38ec8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L38eea; } /* 0x38ecc: ble 0x38eea */
    s2 = *(float *)(r4 + (12)); /* 0x38ece: vldr s2, [r4, #12] */
    s0 = (s2 * s0); /* 0x38ed2: vmul.f32 s0, s2, s0 */
    s2 = (s16 - s2); /* 0x38ed6: vsub.f32 s2, s16, s2 */
    s0 = s0 + (s2 * s1); /* 0x38eda: vmla.f32 s0, s2, s1 */
    *(float *)(r4 + (36)) = s0; /* 0x38ede: vstr s0, [r4, #36] */
    *(float *)(r4 + (28)) = s17; /* 0x38ee2: vstr s17, [r4, #28] */
    goto L38f32; /* 0x38ee6: b 0x38f32 */
L38ee8: goto L38f48; /* 0x38ee8: b 0x38f48 */
L38eea: s2 = *(float *)(r4 + (28)); /* 0x38eea: vldr s2, [r4, #28] */
    s3 = *(float *)(r4 + (24)); /* 0x38eee: vldr s3, [r4, #24] */
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x38ef2: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x38ef6: vmrs APSR_nzcv, fpscr */
    if (c && !z) { goto L38f0a; } /* 0x38efa: bhi 0x38f0a */
    s1 = (s2 + s16); /* 0x38efc: vadd.f32 s1, s2, s16 */
    *(float *)(r4 + (36)) = s0; /* 0x38f00: vstr s0, [r4, #36] */
    *(float *)(r4 + (28)) = s1; /* 0x38f04: vstr s1, [r4, #28] */
    goto L38f32; /* 0x38f08: b 0x38f32 */
L38f0a: fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x38f0a: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x38f0e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L38f32; } /* 0x38f12: ble 0x38f32 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x38f14: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x38f18: vmrs APSR_nzcv, fpscr */
    if (c && !z) { goto L38f32; } /* 0x38f1c: bhi 0x38f32 */
    s2 = *(float *)(r4 + (20)); /* 0x38f1e: vldr s2, [r4, #20] */
    s0 = (s2 * s0); /* 0x38f22: vmul.f32 s0, s2, s0 */
    s2 = (s16 - s2); /* 0x38f26: vsub.f32 s2, s16, s2 */
    s0 = s0 + (s2 * s1); /* 0x38f2a: vmla.f32 s0, s2, s1 */
    *(float *)(r4 + (36)) = s0; /* 0x38f2e: vstr s0, [r4, #36] */
L38f32: s1 = *(float *)(r4 + (36)); /* 0x38f32: vldr s1, [r4, #36] */
    *(float *)(r4 + (40)) = s1; /* 0x38f36: vstr s1, [r4, #40] */
    s0 = (s18 * s1); /* 0x38f3a: vmul.f32 s0, s18, s1 */
    *(float *)(r6 + (0)) = s0; /* 0x38f3e: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x38f42: vstr s0, [r6, #4] */
    goto L38f62; /* 0x38f46: b 0x38f62 */
L38f48: r0 = (uintptr_t)((uint8_t *)state + 60); /* 0x38f48: ldr r0, [pc, #0x44] */
    *(AliasWord *)(r0 + (0xc)) = r9; /* 0x38f4a: str.w r9, [r0, #0xc] */
    *(AliasWord *)(r0 + (0x10)) = r9; /* 0x38f4e: str.w r9, [r0, #0x10] */
    *(AliasWord *)(r0 + (0x14)) = r9; /* 0x38f52: str.w r9, [r0, #0x14] */
    *(AliasWord *)(r0 + (0x18)) = r9; /* 0x38f56: str.w r9, [r0, #0x18] */
    *(AliasWord *)(r0 + (0x1c)) = r9; /* 0x38f5a: str.w r9, [r0, #0x1c] */
    *(AliasWord *)(r0 + (0x20)) = r9; /* 0x38f5e: str.w r9, [r0, #0x20] */
L38f62: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x38f62: adds r5, r5, #0x2 */
    flags_sub(r5, r7, &n, &z, &c, &v); /* 0x38f64: cmp r5, r7 */
    if (n != v) { goto L38e00; } /* 0x38f66: blt.w 0x38e00 */
    ; /* 0x38f6a: vpop {d8, d9, d10, d11} */
    return; /* 0x38f6e: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
