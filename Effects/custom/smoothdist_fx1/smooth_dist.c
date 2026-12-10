/* C transcription of SmoothDist. Stock FX1 SHA-256: b3a859ef37051a9c94a51d4bcdfac7db31b8b8c418a00d5c4455e6c3bb463ca1 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[184];

static const float knob_curve[] = {
    0x1.0101020000000p-8f, -0x1.205bc00000000p-10f, -0x1.6f00680000000p-11f, 0x1.a36e2e0000000p-14f,
    0x1.89374c0000000p-10f, 0x1.a36e2e0000000p-9f, 0x1.3a92a40000000p-8f, 0x1.5b573e0000000p-8f,
    0x1.bda5120000000p-9f, -0x1.a36e2e0000000p-10f, -0x1.2d77320000000p-7f, -0x1.1eb8520000000p-6f,
    -0x1.7dbf480000000p-6f, -0x1.73eab40000000p-6f, -0x1.930be00000000p-7f, 0x1.3dd9800000000p-7f,
    0x1.58e21a0000000p-5f, 0x1.4a8c160000000p-4f, 0x1.e8a71e0000000p-4f, 0x1.3404ea0000000p-3f,
    0x1.57a7860000000p-3f, 0x1.57a7860000000p-3f, 0x1.3404ea0000000p-3f, 0x1.e8a71e0000000p-4f,
    0x1.4a8c160000000p-4f, 0x1.58e21a0000000p-5f, 0x1.3dd9800000000p-7f, -0x1.930be00000000p-7f,
    -0x1.73eab40000000p-6f, -0x1.7dbf480000000p-6f, -0x1.1eb8520000000p-6f, -0x1.2d77320000000p-7f,
    -0x1.a36e2e0000000p-10f, 0x1.bda5120000000p-9f, 0x1.5b573e0000000p-8f, 0x1.3a92a40000000p-8f,
    0x1.a36e2e0000000p-9f, 0x1.89374c0000000p-10f, 0x1.a36e2e0000000p-14f, -0x1.6f00680000000p-11f,
    -0x1.205bc00000000p-10f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s16 = 0, s17 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23a84: push {r4, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23a86: ldr r2, [pc, #0x220] */
    ; /* 0x23a88: vpush {d8} */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x23a8c: ldrh r1, [r0] */
    s1 = *(float *)(r2 + (0)); /* 0x23a8e: vldr s1, [r2] */
    s0 = from_bits(r1); /* 0x23a92: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23a96: ldr r1, [pc, #0x214] */
    s0 = (float)to_bits(s0); /* 0x23a98: vcvt.f32.u32 s0, s0 */
    s16 = (s0 * s1); /* 0x23a9c: vmul.f32 s16, s0, s1 */
    *(float *)(r1 + (36)) = s16; /* 0x23aa0: vstr s16, [r1, #36] */
    r3 = *(uint16_t *)(r0 + (0x2)); /* 0x23aa4: ldrh r3, [r0, #0x2] */
    s0 = from_bits(r3); /* 0x23aa6: vmov s0, r3 */
    s2 = (float)to_bits(s0); /* 0x23aaa: vcvt.f32.u32 s2, s0 */
    s0 = 7.500000e-01f; /* 0x23aae: vmov.f32 s0, #7.500000e-01 */
    s1 = (s2 * s1); /* 0x23ab2: vmul.f32 s1, s2, s1 */
    s17 = (s1 * s0); /* 0x23ab6: vmul.f32 s17, s1, s0 */
    *(float *)(r1 + (44)) = s17; /* 0x23aba: vstr s17, [r1, #44] */
    r0 = *(uint16_t *)(r0 + (0x4)); /* 0x23abe: ldrh r0, [r0, #0x4] */
    s7 = *(float *)(r2 + (0)); /* 0x23ac0: vldr s7, [r2] */
    s0 = from_bits(r0); /* 0x23ac4: vmov s0, r0 */
    s1 = 0x0.0p+0f; /* 0x23ac8: vldr s1, [pc, #484] */
    s5 = 0x0.0p+0f; /* 0x23acc: vldr s5, [pc, #480] */
    s6 = 0x0.0p+0f; /* 0x23ad0: vldr s6, [pc, #476] */
    s2 = 0x0.0p+0f; /* 0x23ad4: vldr s2, [pc, #472] */
    s3 = 0x0.0p+0f; /* 0x23ad8: vldr s3, [pc, #468] */
    s4 = 0x0.0p+0f; /* 0x23adc: vldr s4, [pc, #464] */
    s0 = (float)to_bits(s0); /* 0x23ae0: vcvt.f32.u32 s0, s0 */
    r3 = 0x0; z = (r3 == 0); n = ((int32_t)r3 < 0); /* 0x23ae4: movs r3, #0x0 */
    r0 = (uintptr_t)((uint8_t *)state + 120); /* 0x23ae6: ldr r0, [pc, #0x1cc] */
    r12 = r3; /* 0x23ae8: mov r12, r3 */
    s0 = (s0 * s7); /* 0x23aea: vmul.f32 s0, s0, s7 */
    *(float *)(r1 + (52)) = s0; /* 0x23aee: vstr s0, [r1, #52] */
    *(float *)(r1 + (8)) = s1; /* 0x23af2: vstr s1, [r1, #8] */
    *(float *)(r1 + (12)) = s5; /* 0x23af6: vstr s5, [r1, #12] */
    *(float *)(r1 + (16)) = s6; /* 0x23afa: vstr s6, [r1, #16] */
    *(float *)(r1 + (20)) = s2; /* 0x23afe: vstr s2, [r1, #20] */
    *(float *)(r1 + (24)) = s3; /* 0x23b02: vstr s3, [r1, #24] */
    *(float *)(r1 + (28)) = s4; /* 0x23b06: vstr s4, [r1, #28] */
    *(AliasWord *)(r1 + (0x40)) = r3; /* 0x23b0a: str r3, [r1, #0x40] */
    { const uintptr_t pair = r1 + (68); *(AliasWord *)pair = r3; *(AliasWord *)(pair + 4) = r3; } /* 0x23b0c: strd r3, r3, [r1, #68] */
    *(AliasWord *)(r1 + (0x4c)) = r3; /* 0x23b10: str r3, [r1, #0x4c] */
    *(AliasWord *)(r0 + (0x18)) = r3; /* 0x23b12: str r3, [r0, #0x18] */
    *(AliasWord *)(r0 + (0x1c)) = r3; /* 0x23b14: str r3, [r0, #0x1c] */
    { const uintptr_t pair = r0 + (32); *(AliasWord *)pair = r3; *(AliasWord *)(pair + 4) = r3; } /* 0x23b16: strd r3, r3, [r0, #32] */
    *(AliasWord *)(r0 + (0x28)) = r3; /* 0x23b1a: str r3, [r0, #0x28] */
    *(AliasWord *)(r0 + (0x2c)) = r3; /* 0x23b1c: str r3, [r0, #0x2c] */
    *(AliasWord *)(r1 + (0x58)) = r12; /* 0x23b1e: str.w r12, [r1, #0x58] */
    { const uintptr_t pair = r1 + (92); *(AliasWord *)pair = r12; *(AliasWord *)(pair + 4) = r12; } /* 0x23b22: strd r12, r12, [r1, #92] */
    *(AliasWord *)(r1 + (0x64)) = r12; /* 0x23b26: str.w r12, [r1, #0x64] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23b2a: movs r1, #0xa0 */
    *(AliasWord *)(r0 + (0x3c)) = r12; /* 0x23b2c: str.w r12, [r0, #0x3c] */
    *(AliasWord *)(r0 + (0x40)) = r12; /* 0x23b30: str.w r12, [r0, #0x40] */
    { const uintptr_t pair = r0 + (68); *(AliasWord *)pair = r12; *(AliasWord *)(pair + 4) = r12; } /* 0x23b34: strd r12, r12, [r0, #68] */
    *(AliasWord *)(r0 + (0x4c)) = r12; /* 0x23b38: str.w r12, [r0, #0x4c] */
    *(AliasWord *)(r0 + (0x50)) = r12; /* 0x23b3c: str.w r12, [r0, #0x50] */
    *(AliasWord *)(r0 + (0x60)) = r12; /* 0x23b40: str.w r12, [r0, #0x60] */
    *(AliasWord *)(r0 + (0x64)) = r12; /* 0x23b44: str.w r12, [r0, #0x64] */
    { const uintptr_t pair = r0 + (104); *(AliasWord *)pair = r12; *(AliasWord *)(pair + 4) = r12; } /* 0x23b48: strd r12, r12, [r0, #104] */
    *(AliasWord *)(r0 + (0x70)) = r12; /* 0x23b4c: str.w r12, [r0, #0x70] */
    *(AliasWord *)(r0 + (0x74)) = r12; /* 0x23b50: str.w r12, [r0, #0x74] */
    flags_add(r0, 0x78, &n, &z, &c, &v); r0 = r0 + (0x78); /* 0x23b54: adds r0, #0x78 */
    memset((void*)r0, 0, r1); /* 0x23b56: bl 0x2392c */
    r0 = (uintptr_t)((uint8_t *)state + 400); /* 0x23b5a: ldr r0, [pc, #0x15c] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23b5c: movs r1, #0xa0 */
    memset((void*)r0, 0, r1); /* 0x23b5e: bl 0x2392c */
    r0 = (uintptr_t)((uint8_t *)state + 560); /* 0x23b62: ldr r0, [pc, #0x158] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23b64: movs r1, #0xa0 */
    memset((void*)r0, 0, r1); /* 0x23b66: bl 0x2392c */
    s0 = -0x1.d364f80000000p+5f; /* 0x23b6a: vldr s0, [pc, #340] */
    s1 = 0x1.d364f80000000p+5f; /* 0x23b6e: vldr s1, [pc, #340] */
    s2 = -0x1.cfdf3c0000000p-1f; /* 0x23b72: vldr s2, [pc, #340] */
    r0 = (uintptr_t)((uint8_t *)state + 56); /* 0x23b76: ldr r0, [pc, #0x154] */
    *(float *)(r0 + (0)) = s0; /* 0x23b78: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23b7c: vstr s1, [r0, #4] */
    flags_sub(r0, 0x38, &n, &z, &c, &v); r0 = r0 - (0x38); /* 0x23b80: subs r0, #0x38 */
    s1 = -2.000000e+00f; /* 0x23b82: vmov.f32 s1, #-2.000000e+00 */
    *(float *)(r0 + (0)) = s2; /* 0x23b86: vstr s2, [r0] */
    s8 = 0x1.0c08320000000p+1f; /* 0x23b8a: vldr s8, [pc, #324] */
    s0 = (s16 * s16); /* 0x23b8e: vmul.f32 s0, s16, s16 */
    s5 = 0x1.0c18000000000p+0f; /* 0x23b92: vldr s5, [pc, #320] */
    s3 = 0x1.2ff6100000000p+0f; /* 0x23b96: vldr s3, [pc, #320] */
    s4 = 0x1.1eca620000000p-11f; /* 0x23b9a: vldr s4, [pc, #320] */
    s9 = 0x1.0bf8620000000p+0f; /* 0x23b9e: vldr s9, [pc, #320] */
    s2 = 0x1.2fd2360000000p+0f; /* 0x23ba2: vldr s2, [pc, #320] */
    s11 = 0x1.627da80000000p-4f; /* 0x23ba6: vldr s11, [pc, #320] */
    s10 = 0x1.171c1e0000000p+1f; /* 0x23baa: vldr s10, [pc, #320] */
    s7 = s0; /* 0x23bae: vmov.f32 s7, s0 */
    s6 = (s0 * s1); /* 0x23bb2: vmul.f32 s6, s0, s1 */
    s7 = s7 - (s16 * s5); /* 0x23bb6: vmls.f32 s7, s16, s5 */
    s5 = s0; /* 0x23bba: vmov.f32 s5, s0 */
    s1 = 1.500000e+00f; /* 0x23bbe: vmov.f32 s1, #1.500000e+00 */
    s5 = s5 - (s16 * s9); /* 0x23bc2: vmls.f32 s5, s16, s9 */
    s9 = s0; /* 0x23bc6: vmov.f32 s9, s0 */
    s6 = s6 + (s16 * s8); /* 0x23bca: vmla.f32 s6, s16, s8 */
    s0 = s0 - (s16 * s10); /* 0x23bce: vmls.f32 s0, s16, s10 */
    s7 = (s7 - s3); /* 0x23bd2: vsub.f32 s7, s7, s3 */
    r0 = (uintptr_t)((uint8_t *)state + 120); /* 0x23bd6: ldr r0, [pc, #0xdc] */
    s5 = (s5 + s2); /* 0x23bd8: vadd.f32 s5, s5, s2 */
    s9 = s9 + (s16 * s11); /* 0x23bdc: vmla.f32 s9, s16, s11 */
    s4 = (s6 - s4); /* 0x23be0: vsub.f32 s4, s6, s4 */
    s0 = (s0 + s2); /* 0x23be4: vadd.f32 s0, s0, s2 */
    s2 = (s7 * s1); /* 0x23be8: vmul.f32 s2, s7, s1 */
    s5 = (s5 * s1); /* 0x23bec: vmul.f32 s5, s5, s1 */
    s1 = (s4 * s1); /* 0x23bf0: vmul.f32 s1, s4, s1 */
    *(float *)(r0 + (0)) = s2; /* 0x23bf4: vstr s2, [r0] */
    s3 = (s9 - s3); /* 0x23bf8: vsub.f32 s3, s9, s3 */
    *(float *)(r0 + (4)) = s1; /* 0x23bfc: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s5; /* 0x23c00: vstr s5, [r0, #8] */
    r1 = r0 + (0xc); /* 0x23c04: add.w r1, r0, #0xc */
    s1 = -0x1.ff212e0000000p-1f; /* 0x23c08: vldr s1, [pc, #236] */
    *(float *)(r1 + (0)) = s3; /* 0x23c0c: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s4; /* 0x23c10: vstr s4, [r1, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x23c14: vstr s0, [r1, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 80); /* 0x23c18: ldr r1, [pc, #0xd8] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x23c1a: adds r0, #0x30 */
    s0 = 0x1.ff212e0000000p-1f; /* 0x23c1c: vldr s0, [pc, #208] */
    r2 = r1 + (0x18); /* 0x23c20: add.w r2, r1, #0x18 */
    *(float *)(r1 + (0)) = s0; /* 0x23c24: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x23c28: vstr s1, [r1, #4] */
    flags_sub(r1, 0x4c, &n, &z, &c, &v); r1 = r1 - (0x4c); /* 0x23c2c: subs r1, #0x4c */
    s2 = -0x1.fe4f760000000p-1f; /* 0x23c2e: vldr s2, [pc, #204] */
    s3 = 0x1.20f90a0000000p-2f; /* 0x23c32: vldr s3, [pc, #204] */
    *(float *)(r1 + (0)) = s2; /* 0x23c36: vstr s2, [r1] */
    *(float *)(r0 + (0)) = s3; /* 0x23c3a: vstr s3, [r0] */
    s4 = 0x1.32617c0000000p-5f; /* 0x23c3e: vldr s4, [pc, #196] */
    s5 = -0x1.f58e220000000p-3f; /* 0x23c42: vldr s5, [pc, #196] */
    *(float *)(r0 + (4)) = s4; /* 0x23c46: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s5; /* 0x23c4a: vstr s5, [r0, #8] */
    s5 = 0x1.443ad80000000p-1f; /* 0x23c4e: vldr s5, [pc, #196] */
    s2 = 0x1.468c6a0000000p-6f; /* 0x23c52: vldr s2, [pc, #196] */
    s3 = 0x1.46d0c40000000p+0f; /* 0x23c56: vldr s3, [pc, #196] */
    s0 = 0x1.1afa220000000p-9f; /* 0x23c5a: vldr s0, [pc, #196] */
    s2 = s2 + (s17 * s5); /* 0x23c5e: vmla.f32 s2, s17, s5 */
    s6 = -0x1.f22d0e0000000p-1f; /* 0x23c62: vldr s6, [pc, #168] */
    s0 = s0 - (s17 * s3); /* 0x23c66: vmls.f32 s0, s17, s3 */
    s7 = 0x1.2617c20000000p-4f; /* 0x23c6a: vldr s7, [pc, #164] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x23c6e: adds r0, #0x24 */
    *(float *)(r2 + (0)) = s6; /* 0x23c70: vstr s6, [r2] */
    s4 = 0x1.47c0560000000p-1f; /* 0x23c74: vldr s4, [pc, #172] */
    s1 = 0x1.232d260000000p-6f; /* 0x23c78: vldr s1, [pc, #172] */
    s3 = -0x1.d337280000000p+0f; /* 0x23c7c: vldr s3, [pc, #172] */
    flags_add(r1, 0x6c, &n, &z, &c, &v); r1 = r1 + (0x6c); /* 0x23c80: adds r1, #0x6c */
    *(float *)(r2 + (4)) = s7; /* 0x23c82: vstr s7, [r2, #4] */
    s1 = -s1 + (s17 * s4); /* 0x23c86: vnmls.f32 s1, s17, s4 */
    *(float *)(r0 + (0)) = s2; /* 0x23c8a: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x23c8e: vstr s0, [r0, #4] */
    s5 = 0x1.a933dc0000000p-1f; /* 0x23c92: vldr s5, [pc, #156] */
    *(float *)(r0 + (8)) = s1; /* 0x23c96: vstr s1, [r0, #8] */
    *(float *)(r1 + (0)) = s3; /* 0x23c9a: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x23c9e: vstr s5, [r1, #4] */
    ; /* 0x23ca2: vpop {d8} */
    return; /* 0x23ca6: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    float scratch[45];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23d34: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r9 = r1; /* 0x23d38: mov r9, r1 */
    ; /* 0x23d3a: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x23d40: ldrh r1, [r2] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23d42: ldr r3, [pc, #0x3f8] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x23d44: ldr r0, [pc, #0x3f8] */
    s1 = 7.500000e-01f; /* 0x23d46: vmov.f32 s1, #7.500000e-01 */
    s23 = 0x0.0p+0f; /* 0x23d4a: vldr s23, [pc, #1016] */
    s0 = from_bits(r1); /* 0x23d4e: vmov s0, r1 */
    s2 = *(float *)(r3 + (0)); /* 0x23d52: vldr s2, [r3] */
    r10 = (uintptr_t)on;
    r6 = 0x0; z = (r6 == 0); n = ((int32_t)r6 < 0); /* 0x23d5a: movs r6, #0x0 */
    s0 = (float)to_bits(s0); /* 0x23d5c: vcvt.f32.u32 s0, s0 */
    s27 = (s0 * s2); /* 0x23d60: vmul.f32 s27, s0, s2 */
    *(float *)(r0 + (32)) = s27; /* 0x23d64: vstr s27, [r0, #32] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x23d68: ldrh r1, [r2, #0x2] */
    s0 = from_bits(r1); /* 0x23d6a: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x23d6e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s2); /* 0x23d72: vmul.f32 s0, s0, s2 */
    s30 = (s0 * s1); /* 0x23d76: vmul.f32 s30, s0, s1 */
    *(float *)(r0 + (40)) = s30; /* 0x23d7a: vstr s30, [r0, #40] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x23d7e: ldrh r1, [r2, #0x4] */
    s0 = from_bits(r1); /* 0x23d80: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x23d84: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s2); /* 0x23d88: vmul.f32 s0, s0, s2 */
    *(float *)(r0 + (48)) = s0; /* 0x23d8c: vstr s0, [r0, #48] */
    s1 = *(float *)(r0 + (52)); /* 0x23d90: vldr s1, [r0, #52] */
    s2 = 0x1.47ae140000000p-8f; /* 0x23d94: vldr s2, [pc, #944] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23d98: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23d9c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23dca; } /* 0x23da0: beq 0x23dca */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23da2: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23da6: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23dbc; } /* 0x23daa: ble 0x23dbc */
    s24 = (s1 + s2); /* 0x23dac: vadd.f32 s24, s1, s2 */
    fn = (s24 < s0); fz = (s24 == s0); fv = (s24 != s24 || s0 != s0); fc = !fn; /* 0x23db0: vcmpe.f32 s24, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23db4: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23dce; } /* 0x23db8: ble 0x23dce */
    goto L23dca; /* 0x23dba: b 0x23dca */
L23dbc: s24 = (s1 - s2); /* 0x23dbc: vsub.f32 s24, s1, s2 */
    fn = (s24 < s0); fz = (s24 == s0); fv = (s24 != s24 || s0 != s0); fc = !fn; /* 0x23dc0: vcmpe.f32 s24, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23dc4: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23dce; } /* 0x23dc8: bhs 0x23dce */
L23dca: s24 = s0; /* 0x23dca: vmov.f32 s24, s0 */
L23dce: r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x23dce: ldr r0, [pc, #0x370] */
    flags_sub(r9, 0x0, &n, &z, &c, &v); /* 0x23dd0: cmp.w r9, #0x0 */
    *(float *)(r0 + (52)) = s24; /* 0x23dd4: vstr s24, [r0, #52] */
    ; /* 0x23dd8: itttt le */
    ; /* 0x23ddc: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x23de2: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s0 = (s27 * s27); /* 0x23de6: vmul.f32 s0, s27, s27 */
    *(float *)(sp + (120)) = s0; /* 0x23dea: vstr s0, [sp, #120] */
    s6 = 0x1.443ad80000000p-1f; /* 0x23dee: vldr s6, [pc, #860] */
    s3 = 0x1.468c6a0000000p-6f; /* 0x23df2: vldr s3, [pc, #860] */
    s5 = 0x1.46d0c40000000p+0f; /* 0x23df6: vldr s5, [pc, #860] */
    s2 = 0x1.1afa220000000p-9f; /* 0x23dfa: vldr s2, [pc, #860] */
    s1 = 0x1.232d260000000p-6f; /* 0x23dfe: vldr s1, [pc, #860] */
    s4 = 0x1.47c0560000000p-1f; /* 0x23e02: vldr s4, [pc, #860] */
    r3 = (uintptr_t)((uint8_t *)state + 56); /* 0x23e06: ldr r3, [pc, #0x35c] */
    r0 = (uintptr_t)((uint8_t *)state + 168); /* 0x23e08: ldr r0, [pc, #0x35c] */
    r2 = r3 + (0x18); /* 0x23e0a: add.w r2, r3, #0x18 */
    r1 = r2 + (0x18); /* 0x23e0e: add.w r1, r2, #0x18 */
    r12 = r1 - (0x68); /* 0x23e12: sub.w r12, r1, #0x68 */
    s7 = -2.000000e+00f; /* 0x23e16: vmov.f32 s7, #-2.000000e+00 */
    s0 = *(float *)(r12 + (0)); /* 0x23e1a: vldr s0, [r12] */
    r12 = r1 - (0x64); /* 0x23e1e: sub.w r12, r1, #0x64 */
    *(float *)(sp + (148)) = s0; /* 0x23e22: vstr s0, [sp, #148] */
    s0 = *(float *)(r12 + (0)); /* 0x23e26: vldr s0, [r12] */
    s3 = s3 + (s30 * s6); /* 0x23e2a: vmla.f32 s3, s30, s6 */
    *(float *)(sp + (140)) = s0; /* 0x23e2e: vstr s0, [sp, #140] */
    s0 = *(float *)(r3 + (0)); /* 0x23e32: vldr s0, [r3] */
    s2 = s2 - (s30 * s5); /* 0x23e36: vmls.f32 s2, s30, s5 */
    *(float *)(sp + (16)) = s0; /* 0x23e3a: vstr s0, [sp, #16] */
    s0 = *(float *)(r3 + (4)); /* 0x23e3e: vldr s0, [r3, #4] */
    s1 = -s1 + (s30 * s4); /* 0x23e42: vnmls.f32 s1, s30, s4 */
    *(float *)(sp + (152)) = s0; /* 0x23e46: vstr s0, [sp, #152] */
    s0 = *(float *)(r2 + (0)); /* 0x23e4a: vldr s0, [r2] */
    *(float *)(sp + (32)) = s0; /* 0x23e4e: vstr s0, [sp, #32] */
    s0 = *(float *)(r2 + (4)); /* 0x23e52: vldr s0, [r2, #4] */
    *(float *)(sp + (144)) = s0; /* 0x23e56: vstr s0, [sp, #144] */
    s0 = *(float *)(r0 + (0)); /* 0x23e5a: vldr s0, [r0] */
    *(float *)(sp + (28)) = s0; /* 0x23e5e: vstr s0, [sp, #28] */
    s0 = *(float *)(r0 + (4)); /* 0x23e62: vldr s0, [r0, #4] */
    *(float *)(sp + (136)) = s0; /* 0x23e66: vstr s0, [sp, #136] */
    s0 = *(float *)(r0 + (8)); /* 0x23e6a: vldr s0, [r0, #8] */
    *(float *)(sp + (132)) = s0; /* 0x23e6e: vstr s0, [sp, #132] */
    s0 = *(float *)(r1 + (0)); /* 0x23e72: vldr s0, [r1] */
    *(float *)(sp + (128)) = s0; /* 0x23e76: vstr s0, [sp, #128] */
    s0 = *(float *)(r1 + (4)); /* 0x23e7a: vldr s0, [r1, #4] */
    *(float *)(sp + (124)) = s0; /* 0x23e7e: vstr s0, [sp, #124] */
    s0 = *(float *)(sp + (120)); /* 0x23e82: vldr s0, [sp, #120] */
    s0 = (s0 * s7); /* 0x23e86: vmul.f32 s0, s0, s7 */
    *(float *)(sp + (36)) = s0; /* 0x23e8a: vstr s0, [sp, #36] */
    *(float *)(sp + (164)) = s3; /* 0x23e8e: vstr s3, [sp, #164] */
    *(float *)(sp + (160)) = s2; /* 0x23e92: vstr s2, [sp, #160] */
    *(float *)(sp + (156)) = s1; /* 0x23e96: vstr s1, [sp, #156] */
    ; /* 0x23e9a: nop  */
L23e9c: r0 = *(uint8_t *)(r10 + (0)); /* 0x23e9c: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23ea0: cmp r0, #0x0 */
    if (z) { goto L24634; } /* 0x23ea2: beq.w 0x24634 */
    r7 = (uintptr_t)((uint8_t *)state + 0); /* 0x23ea6: ldr r7, [pc, #0x298] */
    r0 = (uintptr_t)data;
    s0 = *(float *)(r7 + (36)); /* 0x23eaa: vldr s0, [r7, #36] */
    r8 = r0 + (((uint32_t)r6 << 2)); /* 0x23eae: add.w r8, r0, r6, lsl #2 */
    s1 = *(float *)(r8 + (0)); /* 0x23eb2: vldr s1, [r8] */
    fn = (s0 < s27); fz = (s0 == s27); fv = (s0 != s0 || s27 != s27); fc = !fn; /* 0x23eb6: vcmp.f32 s0, s27 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23eba: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23f4e; } /* 0x23ebe: beq 0x23f4e */
    *(float *)(r7 + (36)) = s27; /* 0x23ec0: vstr s27, [r7, #36] */
    s5 = 0x1.0c08320000000p+1f; /* 0x23ec4: vldr s5, [pc, #676] */
    s9 = 0x1.0c18000000000p+0f; /* 0x23ec8: vldr s9, [pc, #676] */
    s10 = 0x1.0bf8620000000p+0f; /* 0x23ecc: vldr s10, [pc, #676] */
    s0 = *(float *)(sp + (120)); /* 0x23ed0: vldr s0, [sp, #120] */
    s11 = 0x1.627da80000000p-4f; /* 0x23ed4: vldr s11, [pc, #672] */
    s6 = 0x1.171c1e0000000p+1f; /* 0x23ed8: vldr s6, [pc, #672] */
    s3 = 0x1.2ff6100000000p+0f; /* 0x23edc: vldr s3, [pc, #672] */
    s7 = 0x1.1eca620000000p-11f; /* 0x23ee0: vldr s7, [pc, #672] */
    s4 = 0x1.2fd2360000000p+0f; /* 0x23ee4: vldr s4, [pc, #672] */
    s8 = s0; /* 0x23ee8: vmov.f32 s8, s0 */
    s2 = 1.500000e+00f; /* 0x23eec: vmov.f32 s2, #1.500000e+00 */
    s8 = s8 - (s27 * s9); /* 0x23ef0: vmls.f32 s8, s27, s9 */
    s9 = s0; /* 0x23ef4: vmov.f32 s9, s0 */
    r0 = (uintptr_t)((uint8_t *)state + 120); /* 0x23ef8: ldr r0, [pc, #0x290] */
    s9 = s9 - (s27 * s10); /* 0x23efa: vmls.f32 s9, s27, s10 */
    s10 = s0; /* 0x23efe: vmov.f32 s10, s0 */
    s0 = s0 - (s27 * s6); /* 0x23f02: vmls.f32 s0, s27, s6 */
    s6 = *(float *)(sp + (36)); /* 0x23f06: vldr s6, [sp, #36] */
    s10 = s10 + (s27 * s11); /* 0x23f0a: vmla.f32 s10, s27, s11 */
    r1 = r0 + (0xc); /* 0x23f0e: add.w r1, r0, #0xc */
    s6 = s6 + (s27 * s5); /* 0x23f12: vmla.f32 s6, s27, s5 */
    s5 = (s8 - s3); /* 0x23f16: vsub.f32 s5, s8, s3 */
    s8 = (s9 + s4); /* 0x23f1a: vadd.f32 s8, s9, s4 */
    s4 = (s0 + s4); /* 0x23f1e: vadd.f32 s4, s0, s4 */
    s3 = (s10 - s3); /* 0x23f22: vsub.f32 s3, s10, s3 */
    s5 = (s5 * s2); /* 0x23f26: vmul.f32 s5, s5, s2 */
    s0 = (s6 - s7); /* 0x23f2a: vsub.f32 s0, s6, s7 */
    s6 = (s8 * s2); /* 0x23f2e: vmul.f32 s6, s8, s2 */
    *(float *)(r0 + (0)) = s5; /* 0x23f32: vstr s5, [r0] */
    s2 = (s0 * s2); /* 0x23f36: vmul.f32 s2, s0, s2 */
    *(float *)(r0 + (4)) = s2; /* 0x23f3a: vstr s2, [r0, #4] */
    *(float *)(r0 + (8)) = s6; /* 0x23f3e: vstr s6, [r0, #8] */
    *(float *)(r1 + (0)) = s3; /* 0x23f42: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x23f46: vstr s0, [r1, #4] */
    *(float *)(r1 + (8)) = s4; /* 0x23f4a: vstr s4, [r1, #8] */
L23f4e: s0 = *(float *)(r7 + (44)); /* 0x23f4e: vldr s0, [r7, #44] */
    fn = (s0 < s30); fz = (s0 == s30); fv = (s0 != s0 || s30 != s30); fc = !fn; /* 0x23f52: vcmp.f32 s0, s30 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f56: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23f8c; } /* 0x23f5a: beq 0x23f8c */
    r0 = (uintptr_t)((uint8_t *)state + 204); /* 0x23f5c: ldr r0, [pc, #0x230] */
    *(float *)(r7 + (44)) = s30; /* 0x23f5e: vstr s30, [r7, #44] */
    s0 = -0x1.d337280000000p+0f; /* 0x23f62: vldr s0, [pc, #560] */
    r1 = (uintptr_t)((uint8_t *)state + 112); /* 0x23f66: ldr r1, [pc, #0x230] */
    s3 = 0x1.a933dc0000000p-1f; /* 0x23f68: vldr s3, [pc, #560] */
    s2 = *(float *)(sp + (164)); /* 0x23f6c: vldr s2, [sp, #164] */
    *(float *)(r0 + (0)) = s2; /* 0x23f70: vstr s2, [r0] */
    s2 = *(float *)(sp + (160)); /* 0x23f74: vldr s2, [sp, #160] */
    *(float *)(r0 + (4)) = s2; /* 0x23f78: vstr s2, [r0, #4] */
    s2 = *(float *)(sp + (156)); /* 0x23f7c: vldr s2, [sp, #156] */
    *(float *)(r0 + (8)) = s2; /* 0x23f80: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s0; /* 0x23f84: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x23f88: vstr s3, [r1, #4] */
L23f8c: r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x23f8c: ldr r0, [pc, #0x210] */
    s28 = 3.000000e+00f; /* 0x23f8e: vmov.f32 s28, #3.000000e+00 */
    r1 = r0 + (0x8); /* 0x23f92: add.w r1, r0, #0x8 */
    *(float *)(r0 + (0)) = s1; /* 0x23f96: vstr s1, [r0] */
    s0 = *(float *)(sp + (16)); /* 0x23f9a: vldr s0, [sp, #16] */
    s2 = *(float *)(r0 + (4)); /* 0x23f9e: vldr s2, [r0, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x23fa2: vldr s3, [r1, #4] */
    s29 = (s1 * s0); /* 0x23fa6: vmul.f32 s29, s1, s0 */
    s0 = *(float *)(sp + (152)); /* 0x23faa: vldr s0, [sp, #152] */
    s31 = 2.000000e+00f; /* 0x23fae: vmov.f32 s31, #2.000000e+00 */
    s29 = s29 + (s2 * s0); /* 0x23fb2: vmla.f32 s29, s2, s0 */
    s0 = *(float *)(sp + (148)); /* 0x23fb6: vldr s0, [sp, #148] */
    s29 = s29 - (s3 * s0); /* 0x23fba: vmls.f32 s29, s3, s0 */
    *(float *)(r1 + (0)) = s29; /* 0x23fbe: vstr s29, [r1] */
    *(float *)(r0 + (4)) = s1; /* 0x23fc2: vstr s1, [r0, #4] */
    *(float *)(r1 + (4)) = s29; /* 0x23fc6: vstr s29, [r1, #4] */
    *(float *)(r7 + (16)) = s29; /* 0x23fca: vstr s29, [r7, #16] */
    s0 = *(float *)(r7 + (20)); /* 0x23fce: vldr s0, [r7, #20] */
    s1 = (s29 - s0); /* 0x23fd2: vsub.f32 s1, s29, s0 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x23fd6: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fda: vmrs APSR_nzcv, fpscr */
    s3 = (s1 / s28); /* 0x23fde: vdiv.f32 s3, s1, s28 */
    s1 = s0; /* 0x23fe2: vmov.f32 s1, s0 */
    s2 = s0; /* 0x23fe6: vmov.f32 s2, s0 */
    s1 = s1 + (s3 * s31); /* 0x23fea: vmla.f32 s1, s3, s31 */
    s2 = s2 + (s3 * s28); /* 0x23fee: vmla.f32 s2, s3, s28 */
    s3 = (s0 + s3); /* 0x23ff2: vadd.f32 s3, s0, s3 */
    ; /* 0x23ff6: ite lo */
    if (!c) { s4 = -(s0); } /* 0x23ff8: vneglo.f32 s4, s0 */
    if (c) { s4 = s0; } /* 0x23ffc: vmovhs.f32 s4, s0 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x24000: vcmpe.f32 s0, #0 */
    r0 = to_bits(s4); /* 0x24004: vmov r0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24008: vmrs APSR_nzcv, fpscr */
    ; /* 0x2400c: ite lo */
    if (!c) { r2 = 0xffffffff; } /* 0x2400e: movlo.w r2, #0xffffffff */
    if (c) { r2 = 0x1; } /* 0x24012: movhs r2, #0x1 */
    r1 = 0x40880000u; /* 0x24014: ldr r1, [pc, #0x18c] */
    s4 = from_bits(r2); /* 0x24016: vmov s4, r2 */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x2401a: cmp r0, r1 */
    s4 = (float)(int32_t)to_bits(s4); /* 0x2401c: vcvt.f32.s32 s4, s4 */
    ; /* 0x24020: itte gt */
    if (!z && n == v) { s0 = 4.250000e+00f; } /* 0x24022: vmovgt.f32 s0, #4.250000e+00 */
    if (!z && n == v) { s20 = (s4 * s0); } /* 0x24026: vmulgt.f32 s20, s4, s0 */
    if (z || n != v) { s20 = s0; } /* 0x2402a: vmovle.f32 s20, s0 */
    fn = (s3 < 0.0f); fz = (s3 == 0.0f); fv = (s3 != s3 || 0.0f != 0.0f); fc = !fn; /* 0x2402e: vcmpe.f32 s3, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24032: vmrs APSR_nzcv, fpscr */
    ; /* 0x24036: ite lo */
    if (!c) { s0 = -(s3); } /* 0x24038: vneglo.f32 s0, s3 */
    if (c) { s0 = s3; } /* 0x2403c: vmovhs.f32 s0, s3 */
    fn = (s3 < 0.0f); fz = (s3 == 0.0f); fv = (s3 != s3 || 0.0f != 0.0f); fc = !fn; /* 0x24040: vcmpe.f32 s3, #0 */
    r0 = to_bits(s0); /* 0x24044: vmov r0, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24048: vmrs APSR_nzcv, fpscr */
    ; /* 0x2404c: ite lo */
    if (!c) { r2 = 0xffffffff; } /* 0x2404e: movlo.w r2, #0xffffffff */
    if (c) { r2 = 0x1; } /* 0x24052: movhs r2, #0x1 */
    s0 = from_bits(r2); /* 0x24054: vmov s0, r2 */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x24058: cmp r0, r1 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x2405a: vcvt.f32.s32 s0, s0 */
    ; /* 0x2405e: itte gt */
    if (!z && n == v) { s3 = 4.250000e+00f; } /* 0x24060: vmovgt.f32 s3, #4.250000e+00 */
    if (!z && n == v) { s26 = (s0 * s3); } /* 0x24064: vmulgt.f32 s26, s0, s3 */
    if (z || n != v) { s26 = s3; } /* 0x24068: vmovle.f32 s26, s3 */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x2406c: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24070: vmrs APSR_nzcv, fpscr */
    ; /* 0x24074: ite lo */
    if (!c) { s0 = -(s1); } /* 0x24076: vneglo.f32 s0, s1 */
    if (c) { s0 = s1; } /* 0x2407a: vmovhs.f32 s0, s1 */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x2407e: vcmpe.f32 s1, #0 */
    r0 = to_bits(s0); /* 0x24082: vmov r0, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24086: vmrs APSR_nzcv, fpscr */
    ; /* 0x2408a: ite lo */
    if (!c) { r2 = 0xffffffff; } /* 0x2408c: movlo.w r2, #0xffffffff */
    if (c) { r2 = 0x1; } /* 0x24090: movhs r2, #0x1 */
    s0 = from_bits(r2); /* 0x24092: vmov s0, r2 */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x24096: cmp r0, r1 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x24098: vcvt.f32.s32 s0, s0 */
    ; /* 0x2409c: itte gt */
    if (!z && n == v) { s1 = 4.250000e+00f; } /* 0x2409e: vmovgt.f32 s1, #4.250000e+00 */
    if (!z && n == v) { s21 = (s0 * s1); } /* 0x240a2: vmulgt.f32 s21, s0, s1 */
    if (z || n != v) { s21 = s1; } /* 0x240a6: vmovle.f32 s21, s1 */
    fn = (s2 < 0.0f); fz = (s2 == 0.0f); fv = (s2 != s2 || 0.0f != 0.0f); fc = !fn; /* 0x240aa: vcmpe.f32 s2, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240ae: vmrs APSR_nzcv, fpscr */
    ; /* 0x240b2: ite lo */
    if (!c) { s0 = -(s2); } /* 0x240b4: vneglo.f32 s0, s2 */
    if (c) { s0 = s2; } /* 0x240b8: vmovhs.f32 s0, s2 */
    fn = (s2 < 0.0f); fz = (s2 == 0.0f); fv = (s2 != s2 || 0.0f != 0.0f); fc = !fn; /* 0x240bc: vcmpe.f32 s2, #0 */
    r0 = to_bits(s0); /* 0x240c0: vmov r0, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240c4: vmrs APSR_nzcv, fpscr */
    ; /* 0x240c8: ite lo */
    if (!c) { r2 = 0xffffffff; } /* 0x240ca: movlo.w r2, #0xffffffff */
    if (c) { r2 = 0x1; } /* 0x240ce: movhs r2, #0x1 */
    s0 = from_bits(r2); /* 0x240d0: vmov s0, r2 */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x240d4: cmp r0, r1 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x240d6: vcvt.f32.s32 s0, s0 */
    ; /* 0x240da: itte gt */
    if (!z && n == v) { s1 = 4.250000e+00f; } /* 0x240dc: vmovgt.f32 s1, #4.250000e+00 */
    if (!z && n == v) { s22 = (s0 * s1); } /* 0x240e0: vmulgt.f32 s22, s0, s1 */
    if (z || n != v) { s22 = s2; } /* 0x240e4: vmovle.f32 s22, s2 */
    s16 = s23; /* 0x240e8: vmov.f32 s16, s23 */
    r1 = (uintptr_t)((uint8_t *)state + 400); /* 0x240ec: ldr r1, [pc, #0xb8] */
    r2 = 0x90; /* 0x240ee: mov.w r2, #0x90 */
    r5 = r1; /* 0x240f2: mov r5, r1 */
    r0 = r5 + (0x10); /* 0x240f4: add.w r0, r5, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x240f8: bl 0x238b2 */
    *(float *)(r5 + (12)) = s20; /* 0x240fc: vstr s20, [r5, #12] */
    *(float *)(r5 + (8)) = s26; /* 0x24100: vstr s26, [r5, #8] */
    r4 = (uintptr_t)((const uint8_t *)knob_curve + 4); /* 0x24104: ldr r4, [pc, #0xa4] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x24106: movs r0, #0x27 */
    *(float *)(r5 + (4)) = s21; /* 0x24108: vstr s21, [r5, #4] */
    *(float *)(r5 + (0)) = s22; /* 0x2410c: vstr s22, [r5] */
L24110: r1 = r5 + (((uint32_t)r0 << 2)); /* 0x24110: add.w r1, r5, r0, lsl #2 */
    r2 = r4 + (((uint32_t)r0 << 2)); /* 0x24114: add.w r2, r4, r0, lsl #2 */
    s3 = *(float *)(r1 + (0)); /* 0x24118: vldr s3, [r1] */
    s2 = *(float *)(r2 + (0)); /* 0x2411c: vldr s2, [r2] */
    s1 = *(float *)(r1 + (-4)); /* 0x24120: vldr s1, [r1, #-4] */
    s0 = *(float *)(r2 + (-4)); /* 0x24124: vldr s0, [r2, #-4] */
    s16 = s16 + (s2 * s3); /* 0x24128: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x2412c: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x2412e: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x24132: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L24110; } /* 0x24136: bgt 0x24110 */
    goto L241b0; /* 0x24138: b 0x241b0 */
L241b0: r12 = (uintptr_t)((uint8_t *)state + 88); /* 0x241b0: ldr.w r12, [pc, #0x3fc] */
    *(float *)(r7 + (20)) = s29; /* 0x241b4: vstr s29, [r7, #20] */
    r5 = r12 + (0x8); /* 0x241b8: add.w r5, r12, #0x8 */
    r1 = (uintptr_t)((uint8_t *)state + 144); /* 0x241bc: ldr r1, [pc, #0x3f4] */
    *(float *)(r12 + (0)) = s16; /* 0x241be: vstr s16, [r12] */
    s0 = *(float *)(sp + (32)); /* 0x241c2: vldr s0, [sp, #32] */
    s2 = *(float *)(r12 + (4)); /* 0x241c6: vldr s2, [r12, #4] */
    s1 = *(float *)(sp + (144)); /* 0x241ca: vldr s1, [sp, #144] */
    s0 = (s16 * s0); /* 0x241ce: vmul.f32 s0, s16, s0 */
    s3 = *(float *)(r5 + (4)); /* 0x241d2: vldr s3, [r5, #4] */
    r2 = r1 - (0x18); /* 0x241d6: sub.w r2, r1, #0x18 */
    r0 = r1 + (0xc); /* 0x241da: add.w r0, r1, #0xc */
    s0 = s0 + (s2 * s1); /* 0x241de: vmla.f32 s0, s2, s1 */
    s1 = *(float *)(sp + (140)); /* 0x241e2: vldr s1, [sp, #140] */
    r3 = r0 - (0x18); /* 0x241e6: sub.w r3, r0, #0x18 */
    s0 = s0 - (s3 * s1); /* 0x241ea: vmls.f32 s0, s3, s1 */
    *(float *)(r5 + (0)) = s0; /* 0x241ee: vstr s0, [r5] */
    *(float *)(r12 + (4)) = s16; /* 0x241f2: vstr s16, [r12, #4] */
    *(float *)(r5 + (4)) = s0; /* 0x241f6: vstr s0, [r5, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x241fa: vstr s0, [r1] */
    s1 = *(float *)(r2 + (0)); /* 0x241fe: vldr s1, [r2] */
    s10 = *(float *)(r2 + (4)); /* 0x24202: vldr s10, [r2, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x24206: vldr s2, [r1, #4] */
    s1 = (s0 * s1); /* 0x2420a: vmul.f32 s1, s0, s1 */
    s9 = *(float *)(r2 + (8)); /* 0x2420e: vldr s9, [r2, #8] */
    s8 = *(float *)(r1 + (8)); /* 0x24212: vldr s8, [r1, #8] */
    s7 = *(float *)(r3 + (4)); /* 0x24216: vldr s7, [r3, #4] */
    s1 = s1 + (s2 * s10); /* 0x2421a: vmla.f32 s1, s2, s10 */
    s3 = *(float *)(r0 + (4)); /* 0x2421e: vldr s3, [r0, #4] */
    s5 = *(float *)(r0 + (8)); /* 0x24222: vldr s5, [r0, #8] */
    s6 = *(float *)(r3 + (8)); /* 0x24226: vldr s6, [r3, #8] */
    s4 = *(float *)(r3 + (0)); /* 0x2422a: vldr s4, [r3] */
    s1 = s1 + (s8 * s9); /* 0x2422e: vmla.f32 s1, s8, s9 */
    s1 = s1 - (s3 * s7); /* 0x24232: vmls.f32 s1, s3, s7 */
    s1 = s1 - (s5 * s6); /* 0x24236: vmls.f32 s1, s5, s6 */
    s16 = (s1 / s4); /* 0x2423a: vdiv.f32 s16, s1, s4 */
    *(float *)(r0 + (0)) = s16; /* 0x2423e: vstr s16, [r0] */
    *(float *)(r1 + (8)) = s2; /* 0x24242: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x24246: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x2424a: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s16; /* 0x2424e: vstr s16, [r0, #4] */
    *(float *)(r7 + (24)) = s16; /* 0x24252: vstr s16, [r7, #24] */
    s1 = *(float *)(r7 + (28)); /* 0x24256: vldr s1, [r7, #28] */
    s0 = (s16 - s1); /* 0x2425a: vsub.f32 s0, s16, s1 */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x2425e: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24262: vmrs APSR_nzcv, fpscr */
    s3 = (s0 / s28); /* 0x24266: vdiv.f32 s3, s0, s28 */
    s0 = s1; /* 0x2426a: vmov.f32 s0, s1 */
    s2 = s1; /* 0x2426e: vmov.f32 s2, s1 */
    s0 = s0 + (s3 * s31); /* 0x24272: vmla.f32 s0, s3, s31 */
    s2 = s2 + (s3 * s28); /* 0x24276: vmla.f32 s2, s3, s28 */
    s3 = (s1 + s3); /* 0x2427a: vadd.f32 s3, s1, s3 */
    ; /* 0x2427e: ite lo */
    if (!c) { s4 = -(s1); } /* 0x24280: vneglo.f32 s4, s1 */
    if (c) { s4 = s1; } /* 0x24284: vmovhs.f32 s4, s1 */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x24288: vcmpe.f32 s1, #0 */
    r1 = to_bits(s4); /* 0x2428c: vmov r1, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24290: vmrs APSR_nzcv, fpscr */
    ; /* 0x24294: ite lo */
    if (!c) { r2 = 0xffffffff; } /* 0x24296: movlo.w r2, #0xffffffff */
    if (c) { r2 = 0x1; } /* 0x2429a: movhs r2, #0x1 */
    r0 = 0x40200000u; /* 0x2429c: ldr r0, [pc, #0x318] */
    s4 = from_bits(r2); /* 0x2429e: vmov s4, r2 */
    flags_sub(r1, r0, &n, &z, &c, &v); /* 0x242a2: cmp r1, r0 */
    s4 = (float)(int32_t)to_bits(s4); /* 0x242a4: vcvt.f32.s32 s4, s4 */
    ; /* 0x242a8: itte gt */
    if (!z && n == v) { s1 = 2.500000e+00f; } /* 0x242aa: vmovgt.f32 s1, #2.500000e+00 */
    if (!z && n == v) { s17 = (s4 * s1); } /* 0x242ae: vmulgt.f32 s17, s4, s1 */
    if (z || n != v) { s17 = s1; } /* 0x242b2: vmovle.f32 s17, s1 */
    fn = (s3 < 0.0f); fz = (s3 == 0.0f); fv = (s3 != s3 || 0.0f != 0.0f); fc = !fn; /* 0x242b6: vcmpe.f32 s3, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x242ba: vmrs APSR_nzcv, fpscr */
    ; /* 0x242be: ite lo */
    if (!c) { s1 = -(s3); } /* 0x242c0: vneglo.f32 s1, s3 */
    if (c) { s1 = s3; } /* 0x242c4: vmovhs.f32 s1, s3 */
    fn = (s3 < 0.0f); fz = (s3 == 0.0f); fv = (s3 != s3 || 0.0f != 0.0f); fc = !fn; /* 0x242c8: vcmpe.f32 s3, #0 */
    r1 = to_bits(s1); /* 0x242cc: vmov r1, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x242d0: vmrs APSR_nzcv, fpscr */
    ; /* 0x242d4: ite lo */
    if (!c) { r2 = 0xffffffff; } /* 0x242d6: movlo.w r2, #0xffffffff */
    if (c) { r2 = 0x1; } /* 0x242da: movhs r2, #0x1 */
    s1 = from_bits(r2); /* 0x242dc: vmov s1, r2 */
    flags_sub(r1, r0, &n, &z, &c, &v); /* 0x242e0: cmp r1, r0 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x242e2: vcvt.f32.s32 s1, s1 */
    ; /* 0x242e6: itte gt */
    if (!z && n == v) { s3 = 2.500000e+00f; } /* 0x242e8: vmovgt.f32 s3, #2.500000e+00 */
    if (!z && n == v) { s25 = (s1 * s3); } /* 0x242ec: vmulgt.f32 s25, s1, s3 */
    if (z || n != v) { s25 = s3; } /* 0x242f0: vmovle.f32 s25, s3 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x242f4: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x242f8: vmrs APSR_nzcv, fpscr */
    ; /* 0x242fc: ite lo */
    if (!c) { s1 = -(s0); } /* 0x242fe: vneglo.f32 s1, s0 */
    if (c) { s1 = s0; } /* 0x24302: vmovhs.f32 s1, s0 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x24306: vcmpe.f32 s0, #0 */
    r1 = to_bits(s1); /* 0x2430a: vmov r1, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2430e: vmrs APSR_nzcv, fpscr */
    ; /* 0x24312: ite lo */
    if (!c) { r2 = 0xffffffff; } /* 0x24314: movlo.w r2, #0xffffffff */
    if (c) { r2 = 0x1; } /* 0x24318: movhs r2, #0x1 */
    s1 = from_bits(r2); /* 0x2431a: vmov s1, r2 */
    flags_sub(r1, r0, &n, &z, &c, &v); /* 0x2431e: cmp r1, r0 */
    s1 = (float)(int32_t)to_bits(s1); /* 0x24320: vcvt.f32.s32 s1, s1 */
    ; /* 0x24324: itte gt */
    if (!z && n == v) { s0 = 2.500000e+00f; } /* 0x24326: vmovgt.f32 s0, #2.500000e+00 */
    if (!z && n == v) { s18 = (s1 * s0); } /* 0x2432a: vmulgt.f32 s18, s1, s0 */
    if (z || n != v) { s18 = s0; } /* 0x2432e: vmovle.f32 s18, s0 */
    fn = (s2 < 0.0f); fz = (s2 == 0.0f); fv = (s2 != s2 || 0.0f != 0.0f); fc = !fn; /* 0x24332: vcmpe.f32 s2, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24336: vmrs APSR_nzcv, fpscr */
    ; /* 0x2433a: ite lo */
    if (!c) { s0 = -(s2); } /* 0x2433c: vneglo.f32 s0, s2 */
    if (c) { s0 = s2; } /* 0x24340: vmovhs.f32 s0, s2 */
    fn = (s2 < 0.0f); fz = (s2 == 0.0f); fv = (s2 != s2 || 0.0f != 0.0f); fc = !fn; /* 0x24344: vcmpe.f32 s2, #0 */
    r1 = to_bits(s0); /* 0x24348: vmov r1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2434c: vmrs APSR_nzcv, fpscr */
    ; /* 0x24350: ite lo */
    if (!c) { r2 = 0xffffffff; } /* 0x24352: movlo.w r2, #0xffffffff */
    if (c) { r2 = 0x1; } /* 0x24356: movhs r2, #0x1 */
    s0 = from_bits(r2); /* 0x24358: vmov s0, r2 */
    flags_sub(r1, r0, &n, &z, &c, &v); /* 0x2435c: cmp r1, r0 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x2435e: vcvt.f32.s32 s0, s0 */
    ; /* 0x24362: itte gt */
    if (!z && n == v) { s1 = 2.500000e+00f; } /* 0x24364: vmovgt.f32 s1, #2.500000e+00 */
    if (!z && n == v) { s19 = (s0 * s1); } /* 0x24368: vmulgt.f32 s19, s0, s1 */
    if (z || n != v) { s19 = s2; } /* 0x2436c: vmovle.f32 s19, s2 */
    s29 = s23; /* 0x24370: vmov.f32 s29, s23 */
    r1 = (uintptr_t)((uint8_t *)state + 560); /* 0x24374: ldr r1, [pc, #0x244] */
    r2 = 0x90; /* 0x24376: mov.w r2, #0x90 */
    r5 = r1; /* 0x2437a: mov r5, r1 */
    r0 = r5 + (0x10); /* 0x2437c: add.w r0, r5, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x24380: bl 0x238b2 */
    *(float *)(r5 + (12)) = s17; /* 0x24384: vstr s17, [r5, #12] */
    *(float *)(r5 + (8)) = s25; /* 0x24388: vstr s25, [r5, #8] */
    *(float *)(r5 + (4)) = s18; /* 0x2438c: vstr s18, [r5, #4] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x24390: movs.w r0, #0x27 */
    *(float *)(r5 + (0)) = s19; /* 0x24394: vstr s19, [r5] */
L24398: r1 = r5 + (((uint32_t)r0 << 2)); /* 0x24398: add.w r1, r5, r0, lsl #2 */
    r2 = r4 + (((uint32_t)r0 << 2)); /* 0x2439c: add.w r2, r4, r0, lsl #2 */
    s3 = *(float *)(r1 + (0)); /* 0x243a0: vldr s3, [r1] */
    s2 = *(float *)(r2 + (0)); /* 0x243a4: vldr s2, [r2] */
    s1 = *(float *)(r1 + (-4)); /* 0x243a8: vldr s1, [r1, #-4] */
    s0 = *(float *)(r2 + (-4)); /* 0x243ac: vldr s0, [r2, #-4] */
    s29 = s29 + (s2 * s3); /* 0x243b0: vmla.f32 s29, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x243b4: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x243b6: cmp.w r0, #0xffffffff */
    s29 = s29 + (s0 * s1); /* 0x243ba: vmla.f32 s29, s0, s1 */
    if (!z && n == v) { goto L24398; } /* 0x243be: bgt 0x24398 */
    r3 = (uintptr_t)((uint8_t *)state + 180); /* 0x243c0: ldr r3, [pc, #0x1fc] */
    r2 = 0x4; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x243c2: movs r2, #0x4 */
    r12 = 0x3f1346dcu; /* 0x243c4: ldr.w r12, [pc, #0x1fc] */
    r1 = sp + (0x40); /* 0x243c8: add r1, sp, #0x40 */
    lr = r3 + (0xc); /* 0x243ca: add.w lr, r3, #0xc */
    r0 = sp + (0x30); /* 0x243ce: add r0, sp, #0x30 */
    s5 = 0x1.f958100000000p-1f; /* 0x243d0: vldr s5, [pc, #500] */
    r11 = (uintptr_t)((uint8_t *)state + 0); /* 0x243d4: ldr.w r11, [pc, #0x1f8] */
    r5 = ~(uint32_t)(r12); /* 0x243d8: mvn.w r5, r12 */
    r7 = 0x00b1a6b4u; /* 0x243dc: ldr r7, [pc, #0x1ec] */
    *(float *)(r11 + (28)) = s16; /* 0x243de: vstr s16, [r11, #28] */
    *(float *)(r3 + (0)) = s29; /* 0x243e2: vstr s29, [r3] */
    s0 = *(float *)(sp + (28)); /* 0x243e6: vldr s0, [sp, #28] */
    s16 = (s29 * s0); /* 0x243ea: vmul.f32 s16, s29, s0 */
    s6 = 0x1.f87fcc0000000p+0f; /* 0x243ee: vldr s6, [pc, #484] */
    s3 = -0x1.1a02760000000p-3f; /* 0x243f2: vldr s3, [pc, #484] */
    s7 = 0x1.8758e20000000p+0f; /* 0x243f6: vldr s7, [pc, #484] */
    s8 = 0x1.9ff2e40000000p-2f; /* 0x243fa: vldr s8, [pc, #484] */
    r11 = 0x3fc4ed91u; /* 0x243fe: ldr.w r11, [pc, #0x1e4] */
    s9 = 0x1.089a020000000p-5f; /* 0x24402: vldr s9, [pc, #484] */
    s4 = 0x1.6902de0000000p-1f; /* 0x24406: vldr s4, [pc, #484] */
    s1 = *(float *)(r3 + (4)); /* 0x2440a: vldr s1, [r3, #4] */
    s11 = *(float *)(sp + (136)); /* 0x2440e: vldr s11, [sp, #136] */
    s10 = *(float *)(r3 + (8)); /* 0x24412: vldr s10, [r3, #8] */
    s0 = *(float *)(lr + (4)); /* 0x24416: vldr s0, [lr, #4] */
    s16 = s16 + (s1 * s11); /* 0x2441a: vmla.f32 s16, s1, s11 */
    s11 = *(float *)(sp + (132)); /* 0x2441e: vldr s11, [sp, #132] */
    s2 = *(float *)(lr + (8)); /* 0x24422: vldr s2, [lr, #8] */
    s16 = s16 + (s10 * s11); /* 0x24426: vmla.f32 s16, s10, s11 */
    s10 = *(float *)(sp + (128)); /* 0x2442a: vldr s10, [sp, #128] */
    s16 = s16 - (s0 * s10); /* 0x2442e: vmls.f32 s16, s0, s10 */
    s10 = *(float *)(sp + (124)); /* 0x24432: vldr s10, [sp, #124] */
    s16 = s16 - (s2 * s10); /* 0x24436: vmls.f32 s16, s2, s10 */
    *(float *)(lr + (0)) = s16; /* 0x2443a: vstr s16, [lr] */
    *(float *)(r3 + (8)) = s1; /* 0x2443e: vstr s1, [r3, #8] */
    *(float *)(r3 + (4)) = s29; /* 0x24442: vstr s29, [r3, #4] */
    r3 = (uintptr_t)((uint8_t *)state + 0); /* 0x24446: ldr r3, [pc, #0x188] */
    *(float *)(lr + (8)) = s0; /* 0x24448: vstr s0, [lr, #8] */
    *(float *)(lr + (4)) = s16; /* 0x2444c: vstr s16, [lr, #4] */
    *(float *)(r3 + (8)) = s16; /* 0x24450: vstr s16, [r3, #8] */
    s0 = *(float *)(r3 + (12)); /* 0x24454: vldr s0, [r3, #12] */
    *(float *)(sp + (64)) = s0; /* 0x24458: vstr s0, [sp, #64] */
    s2 = (s16 - s0); /* 0x2445c: vsub.f32 s2, s16, s0 */
    s10 = s0; /* 0x24460: vmov.f32 s10, s0 */
    s1 = (s2 / s28); /* 0x24464: vdiv.f32 s1, s2, s28 */
    s2 = s0; /* 0x24468: vmov.f32 s2, s0 */
    s2 = s2 + (s1 * s31); /* 0x2446c: vmla.f32 s2, s1, s31 */
    s10 = s10 + (s1 * s28); /* 0x24470: vmla.f32 s10, s1, s28 */
    s0 = (s0 + s1); /* 0x24474: vadd.f32 s0, s0, s1 */
    *(float *)(sp + (68)) = s0; /* 0x24478: vstr s0, [sp, #68] */
    *(float *)(sp + (72)) = s2; /* 0x2447c: vstr s2, [sp, #72] */
    *(float *)(sp + (76)) = s10; /* 0x24480: vstr s10, [sp, #76] */
L24484: s1 = *(float *)(r1 + (0)); /* 0x24484: vldr s1, [r1] */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x24488: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2448c: vmrs APSR_nzcv, fpscr */
    ; /* 0x24490: ite lo */
    if (!c) { s0 = -(s1); } /* 0x24492: vneglo.f32 s0, s1 */
    if (c) { s0 = s1; } /* 0x24496: vmovhs.f32 s0, s1 */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x2449a: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2449e: vmrs APSR_nzcv, fpscr */
    ; /* 0x244a2: ite lo */
    if (!c) { lr = 0xffffffff; } /* 0x244a4: movlo.w lr, #0xffffffff */
    if (c) { lr = 0x1; } /* 0x244a8: movhs.w lr, #0x1 */
    r3 = to_bits(s0); /* 0x244ac: vmov r3, s0 */
    s2 = from_bits(lr); /* 0x244b0: vmov s2, lr */
    s1 = *(float *)(r0 + (0)); /* 0x244b4: vldr s1, [r0] */
    flags_sub(r3, r12, &n, &z, &c, &v); /* 0x244b8: cmp r3, r12 */
    s2 = (float)(int32_t)to_bits(s2); /* 0x244ba: vcvt.f32.s32 s2, s2 */
    ; /* 0x244be: itt le */
    if (z || n != v) { s1 = (s2 * s5); } /* 0x244c0: vmulle.f32 s1, s2, s5 */
    if (z || n != v) { s1 = (s1 * s0); } /* 0x244c4: vmulle.f32 s1, s1, s0 */
    if (z || n != v) { goto L2450a; } /* 0x244c8: ble 0x2450a */
    r3 = to_bits(s0); /* 0x244ca: vmov r3, s0 */
    r3 = r3 + (r5); /* 0x244ce: add r3, r5 */
    flags_sub(r3, r7, &n, &z, &c, &v); /* 0x244d0: cmp r3, r7 */
    if (c && !z) { goto L244f6; } /* 0x244d2: bhi 0x244f6 */
    s10 = s3; /* 0x244d4: vmov.f32 s10, s3 */
    s11 = (s0 * s7); /* 0x244d8: vmul.f32 s11, s0, s7 */
    s10 = s10 + (s0 * s6); /* 0x244dc: vmla.f32 s10, s0, s6 */
    s1 = (s0 * s8); /* 0x244e0: vmul.f32 s1, s0, s8 */
    s1 = (s1 * s0); /* 0x244e4: vmul.f32 s1, s1, s0 */
    s10 = s10 - (s11 * s0); /* 0x244e8: vmls.f32 s10, s11, s0 */
    s10 = s10 + (s1 * s0); /* 0x244ec: vmla.f32 s10, s1, s0 */
    s1 = (s10 * s2); /* 0x244f0: vmul.f32 s1, s10, s2 */
    goto L2450a; /* 0x244f4: b 0x2450a */
L244f6: r3 = to_bits(s0); /* 0x244f6: vmov r3, s0 */
    flags_sub(r3, r11, &n, &z, &c, &v); /* 0x244fa: cmp r3, r11 */
    if (z || n != v) { goto L2450a; } /* 0x244fc: ble 0x2450a */
    s1 = s4; /* 0x244fe: vmov.f32 s1, s4 */
    s1 = s1 + (s0 * s9); /* 0x24502: vmla.f32 s1, s0, s9 */
    s1 = (s1 * s2); /* 0x24506: vmul.f32 s1, s1, s2 */
L2450a: flags_add(r1, 0x4, &n, &z, &c, &v); r1 = r1 + (0x4); /* 0x2450a: adds r1, r1, #0x4 */
    flags_sub(r2, 0x1, &n, &z, &c, &v); r2 = r2 - (0x1); /* 0x2450c: subs r2, r2, #0x1 */
    *(float *)r0 = s1; r0 += 4; /* 0x2450e: vstmia r0!, {s1} */
    if (!z) { goto L24484; } /* 0x24512: bne 0x24484 */
    r1 = (uintptr_t)((uint8_t *)state + 240); /* 0x24514: ldr r1, [pc, #0xd8] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x24516: movs r2, #0x90 */
    s28 = s23; /* 0x24518: vmov.f32 s28, s23 */
    r5 = r1; /* 0x2451c: mov r5, r1 */
    r0 = r5 + (0x10); /* 0x2451e: add.w r0, r5, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x24522: bl 0x238b2 */
    s0 = *(float *)(sp + (48)); /* 0x24526: vldr s0, [sp, #48] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x2452a: movs r0, #0x27 */
    *(float *)(r5 + (12)) = s0; /* 0x2452c: vstr s0, [r5, #12] */
    s0 = *(float *)(sp + (52)); /* 0x24530: vldr s0, [sp, #52] */
    *(float *)(r5 + (8)) = s0; /* 0x24534: vstr s0, [r5, #8] */
    s0 = *(float *)(sp + (56)); /* 0x24538: vldr s0, [sp, #56] */
    *(float *)(r5 + (4)) = s0; /* 0x2453c: vstr s0, [r5, #4] */
    s0 = *(float *)(sp + (60)); /* 0x24540: vldr s0, [sp, #60] */
    *(float *)(r5 + (0)) = s0; /* 0x24544: vstr s0, [r5] */
L24548: r1 = r4 + (((uint32_t)r0 << 2)); /* 0x24548: add.w r1, r4, r0, lsl #2 */
    r2 = r5 + (((uint32_t)r0 << 2)); /* 0x2454c: add.w r2, r5, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x24550: vldr s2, [r1] */
    s3 = *(float *)(r2 + (0)); /* 0x24554: vldr s3, [r2] */
    s0 = *(float *)(r1 + (-4)); /* 0x24558: vldr s0, [r1, #-4] */
    s1 = *(float *)(r2 + (-4)); /* 0x2455c: vldr s1, [r2, #-4] */
    s28 = s28 + (s2 * s3); /* 0x24560: vmla.f32 s28, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x24564: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x24566: cmp.w r0, #0xffffffff */
    s28 = s28 + (s0 * s1); /* 0x2456a: vmla.f32 s28, s0, s1 */
    if (!z && n == v) { goto L24548; } /* 0x2456e: bgt 0x24548 */
    r12 = (uintptr_t)((uint8_t *)state + 0); /* 0x24570: ldr.w r12, [pc, #0x5c] */
    r0 = (uintptr_t)((uint8_t *)state + 216); /* 0x24574: ldr r0, [pc, #0x7c] */
    r3 = r12 + (0x70); /* 0x24576: add.w r3, r12, #0x70 */
    *(float *)(r12 + (12)) = s16; /* 0x2457a: vstr s16, [r12, #12] */
    *(float *)(r0 + (0)) = s28; /* 0x2457e: vstr s28, [r0] */
    r2 = r0 - (0xc); /* 0x24582: sub.w r2, r0, #0xc */
    r1 = r0 + (0xc); /* 0x24586: add.w r1, r0, #0xc */
    s3 = 1.500000e+00f; /* 0x2458a: vmov.f32 s3, #1.500000e+00 */
    s0 = *(float *)(r2 + (0)); /* 0x2458e: vldr s0, [r2] */
    s9 = *(float *)(r2 + (4)); /* 0x24592: vldr s9, [r2, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x24596: vldr s2, [r0, #4] */
    s8 = *(float *)(r2 + (8)); /* 0x2459a: vldr s8, [r2, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x2459e: vldr s7, [r0, #8] */
    s6 = *(float *)(r3 + (0)); /* 0x245a2: vldr s6, [r3] */
    s1 = *(float *)(r1 + (4)); /* 0x245a6: vldr s1, [r1, #4] */
    s5 = *(float *)(r3 + (4)); /* 0x245aa: vldr s5, [r3, #4] */
    goto L245f8; /* 0x245ae: b 0x245f8 */
L245f8: s0 = (s28 * s0); /* 0x245f8: vmul.f32 s0, s28, s0 */
    s4 = *(float *)(r1 + (8)); /* 0x245fc: vldr s4, [r1, #8] */
    s0 = s0 + (s2 * s9); /* 0x24600: vmla.f32 s0, s2, s9 */
    s0 = s0 + (s7 * s8); /* 0x24604: vmla.f32 s0, s7, s8 */
    s0 = s0 - (s1 * s6); /* 0x24608: vmls.f32 s0, s1, s6 */
    s0 = s0 - (s4 * s5); /* 0x2460c: vmls.f32 s0, s4, s5 */
    *(float *)(r1 + (0)) = s0; /* 0x24610: vstr s0, [r1] */
    s3 = (s0 * s3); /* 0x24614: vmul.f32 s3, s0, s3 */
    *(float *)(r0 + (8)) = s2; /* 0x24618: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s28; /* 0x2461c: vstr s28, [r0, #4] */
    *(float *)(r1 + (8)) = s1; /* 0x24620: vstr s1, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x24624: vstr s0, [r1, #4] */
    s0 = (s3 * s24); /* 0x24628: vmul.f32 s0, s3, s24 */
    *(float *)(r8 + (0)) = s0; /* 0x2462c: vstr s0, [r8] */
    *(float *)(r8 + (4)) = s0; /* 0x24630: vstr s0, [r8, #4] */
L24634: flags_add(r6, 0x2, &n, &z, &c, &v); r6 = r6 + (0x2); /* 0x24634: adds r6, r6, #0x2 */
    flags_sub(r6, r9, &n, &z, &c, &v); /* 0x24636: cmp r6, r9 */
    if (n != v) { goto L23e9c; } /* 0x24638: blt.w 0x23e9c */
    ; /* 0x2463e: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x24644: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
