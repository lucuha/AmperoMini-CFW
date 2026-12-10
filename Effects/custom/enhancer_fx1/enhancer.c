/* C transcription of Enhancer. Stock FX1 SHA-256: 3caeda4d4a176e4502c5fe736f34dc08ef894390a24c97d36eee3ca3add35d0c */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[76];

static const float knob_curve[] = {
    0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.f7ecde0000000p-1f,
    0x1.f004960000000p-1f, 0x1.e846620000000p-1f, 0x1.e0b1360000000p-1f, 0x1.d944680000000p-1f,
    0x1.d1ff0c0000000p-1f, 0x1.cae07e0000000p-1f, 0x1.c3e7d20000000p-1f, 0x1.bd143c0000000p-1f,
    0x1.b665160000000p-1f, 0x1.afd9980000000p-1f, 0x1.a9711a0000000p-1f, 0x1.a32ad00000000p-1f,
    0x1.9d05f20000000p-1f, 0x1.9701da0000000p-1f, 0x1.911dde0000000p-1f, 0x1.8b59580000000p-1f,
    0x1.85b39e0000000p-1f, 0x1.802be80000000p-1f, 0x1.7ac1d20000000p-1f, 0x1.7574700000000p-1f,
    0x1.70435e0000000p-1f, 0x1.6b2df60000000p-1f, 0x1.66336a0000000p-1f, 0x1.61537a0000000p-1f,
    0x1.5c8d3a0000000p-1f, 0x1.57e06a0000000p-1f, 0x1.534c3c0000000p-1f, 0x1.4ed04e0000000p-1f,
    0x1.4a6bf80000000p-1f, 0x1.461ed60000000p-1f, 0x1.41e83e0000000p-1f, 0x1.3dc7ac0000000p-1f,
    0x1.39bcdc0000000p-1f, 0x1.35c7040000000p-1f, 0x1.31e5e20000000p-1f, 0x1.2e18ce0000000p-1f,
    0x1.2a5f840000000p-1f, 0x1.26b95e0000000p-1f, 0x1.2325f60000000p-1f, 0x1.1fa50a0000000p-1f,
    0x1.1c35f00000000p-1f, 0x1.18d8660000000p-1f, 0x1.158bc60000000p-1f, 0x1.124fec0000000p-1f,
    0x1.0f24520000000p-1f, 0x1.0c08b80000000p-1f, 0x1.08fc720000000p-1f, 0x1.05ff600000000p-1f,
    0x1.0310fe0000000p-1f, 0x1.0031060000000p-1f, 0x1.fabe6a0000000p-2f, 0x1.f535ca0000000p-2f,
    0x1.efc82a0000000p-2f, 0x1.ea743a0000000p-2f, 0x1.e539fc0000000p-2f, 0x1.e018620000000p-2f,
    0x1.db0ea20000000p-2f, 0x1.d61cbc0000000p-2f, 0x1.d141640000000p-2f, 0x1.cc7c960000000p-2f,
    0x1.c7cd8a0000000p-2f, 0x1.c333760000000p-2f, 0x1.beae180000000p-2f, 0x1.ba3ca80000000p-2f,
    0x1.b5dee00000000p-2f, 0x1.b193f60000000p-2f, 0x1.ad5bac0000000p-2f, 0x1.a935760000000p-2f,
    0x1.a5208e0000000p-2f, 0x1.a11cf40000000p-2f, 0x1.9d299a0000000p-2f, 0x1.9946800000000p-2f,
    0x1.9573220000000p-2f, 0x1.91aef60000000p-2f, 0x1.8df9be0000000p-2f, 0x1.8a52ac0000000p-2f,
    0x1.86b9c40000000p-2f, 0x1.832e7c0000000p-2f, 0x1.7fb04e0000000p-2f, 0x1.7c3efa0000000p-2f,
    0x1.78da3c0000000p-2f, 0x1.75814a0000000p-2f, 0x1.7234660000000p-2f, 0x1.6ef2840000000p-2f,
    0x1.6bbbe80000000p-2f, 0x1.68900c0000000p-2f, 0x1.656eac0000000p-2f, 0x1.6257420000000p-2f,
    0x1.5f49d00000000p-2f, 0x1.5c45880000000p-2f, 0x1.594ab20000000p-2f, 0x1.5658c40000000p-2f,
    0x1.536f7e0000000p-2f, 0x1.508e580000000p-2f, 0x1.4db5960000000p-2f, 0x1.4ae46c0000000p-2f,
    0x1.481b220000000p-2f, 0x1.4558ea0000000p-2f, 0x1.429e0a0000000p-2f, 0x1.3fe9fa0000000p-2f,
    0x1.3d3c7a0000000p-2f, 0x1.3a95860000000p-2f, 0x1.37f4dc0000000p-2f, 0x1.3559f60000000p-2f,
    0x1.32c51a0000000p-2f, 0x1.3036000000000p-2f, 0x1.2dac260000000p-2f, 0x1.2b27880000000p-2f,
    0x1.28a7e80000000p-2f, 0x1.262d400000000p-2f, 0x1.23b7520000000p-2f, 0x1.2145d80000000p-2f,
    0x1.1ed8d40000000p-2f, 0x1.1c70440000000p-2f, 0x1.1a0b5e0000000p-2f, 0x1.17aaac0000000p-2f,
    0x1.154de80000000p-2f, 0x1.12f48c0000000p-2f, 0x1.109e980000000p-2f, 0x1.0e4c520000000p-2f,
    0x1.0bfd2e0000000p-2f, 0x1.09b1320000000p-2f, 0x1.0768160000000p-2f, 0x1.0522200000000p-2f,
    0x1.02deca0000000p-2f, 0x1.009e120000000p-2f, 0x1.fcbff40000000p-3f, 0x1.f8487c0000000p-3f,
    0x1.f3d6400000000p-3f, 0x1.ef68380000000p-3f, 0x1.eafee60000000p-3f, 0x1.e699420000000p-3f,
    0x1.e238540000000p-3f, 0x1.ddda8c0000000p-3f, 0x1.d980f60000000p-3f, 0x1.d52a840000000p-3f,
    0x1.d0d7be0000000p-3f, 0x1.cc881e0000000p-3f, 0x1.c83b1e0000000p-3f, 0x1.c3f1c80000000p-3f,
    0x1.bfab100000000p-3f, 0x1.bb66fa0000000p-3f, 0x1.b725800000000p-3f, 0x1.b2e6220000000p-3f,
    0x1.aea9600000000p-3f, 0x1.aa6f400000000p-3f, 0x1.a636b00000000p-3f, 0x1.a2003a0000000p-3f,
    0x1.9dcbde0000000p-3f, 0x1.99999a0000000p-3f, 0x1.9568e80000000p-3f, 0x1.9139ca0000000p-3f,
    0x1.8d0c3e0000000p-3f, 0x1.88e0440000000p-3f, 0x1.84b5560000000p-3f, 0x1.808c820000000p-3f,
    0x1.7c64340000000p-3f, 0x1.783d7a0000000p-3f, 0x1.7418500000000p-3f, 0x1.6ff3ae0000000p-3f,
    0x1.6bd0180000000p-3f, 0x1.67ad8e0000000p-3f, 0x1.638c120000000p-3f, 0x1.5f6ba00000000p-3f,
    0x1.5b4bb60000000p-3f, 0x1.572cd80000000p-3f, 0x1.530e800000000p-3f, 0x1.4ef0ae0000000p-3f,
    0x1.4ad3ea0000000p-3f, 0x1.46b7aa0000000p-3f, 0x1.429bf20000000p-3f, 0x1.3e80380000000p-3f,
    0x1.3a658c0000000p-3f, 0x1.364b660000000p-3f, 0x1.3231c60000000p-3f, 0x1.2e18260000000p-3f,
    0x1.29ff0c0000000p-3f, 0x1.25e67a0000000p-3f, 0x1.21ce6c0000000p-3f, 0x1.1db65e0000000p-3f,
    0x1.199ed80000000p-3f, 0x1.1587500000000p-3f, 0x1.116fca0000000p-3f, 0x1.0d59500000000p-3f,
    0x1.09424e0000000p-3f, 0x1.052bd40000000p-3f, 0x1.01155a0000000p-3f, 0x1.f9feca0000000p-4f,
    0x1.f1d2e00000000p-4f, 0x1.e9a6f80000000p-4f, 0x1.e17c1c0000000p-4f, 0x1.d950340000000p-4f,
    0x1.d125560000000p-4f, 0x1.c8fb860000000p-4f, 0x1.c0d0aa0000000p-4f, 0x1.b8a5ce0000000p-4f,
    0x1.b07bfe0000000p-4f, 0x1.a8522e0000000p-4f, 0x1.a0285e0000000p-4f, 0x1.97fe8e0000000p-4f,
    0x1.8fd4c00000000p-4f, 0x1.87aaf00000000p-4f, 0x1.7f822c0000000p-4f, 0x1.77585c0000000p-4f,
    0x1.6f2e8c0000000p-4f, 0x1.6705c80000000p-4f, 0x1.5edd060000000p-4f, 0x1.56b3360000000p-4f,
    0x1.4e8a720000000p-4f, 0x1.4661ae0000000p-4f, 0x1.3e37de0000000p-4f, 0x1.360f1c0000000p-4f,
    0x1.2de6580000000p-4f, 0x1.25bd940000000p-4f, 0x1.1d94d00000000p-4f, 0x1.156c0e0000000p-4f,
    0x1.0d423e0000000p-4f, 0x1.05197a0000000p-4f, 0x1.f9e16e0000000p-5f, 0x1.e98fe60000000p-5f,
    0x1.d93e600000000p-5f, 0x1.c8ecd80000000p-5f, 0x1.b89b520000000p-5f, 0x1.a849cc0000000p-5f,
    0x1.97f8440000000p-5f, 0x1.87a6be0000000p-5f, 0x1.7755360000000p-5f, 0x1.6703b00000000p-5f,
    0x1.56b2280000000p-5f, 0x1.4660a20000000p-5f, 0x1.360f1c0000000p-5f, 0x1.25bd940000000p-5f,
    0x1.156c0e0000000p-5f, 0x1.051a860000000p-5f, 0x1.e98dce0000000p-6f, 0x1.c8eac00000000p-6f,
    0x1.a847b20000000p-6f, 0x1.87a4a40000000p-6f, 0x1.6701960000000p-6f, 0x1.465e8a0000000p-6f,
    0x1.25bb7c0000000p-6f, 0x1.05186e0000000p-6f, 0x1.c8eac00000000p-7f, 0x1.87a4a40000000p-7f,
    0x1.465e8a0000000p-7f, 0x1.05186e0000000p-7f, 0x1.87a4a40000000p-8f, 0x1.05186e0000000p-8f,
    0x1.05186e0000000p-9f, -0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
};
static const float fir_coefficients[] = {
    -0x1.205bc00000000p-10f, -0x1.6f00680000000p-11f, 0x1.a36e2e0000000p-14f, 0x1.89374c0000000p-10f,
    0x1.a36e2e0000000p-9f, 0x1.3a92a40000000p-8f, 0x1.5b573e0000000p-8f, 0x1.bda5120000000p-9f,
    -0x1.a36e2e0000000p-10f, -0x1.2d77320000000p-7f, -0x1.1eb8520000000p-6f, -0x1.7dbf480000000p-6f,
    -0x1.73eab40000000p-6f, -0x1.930be00000000p-7f, 0x1.3dd9800000000p-7f, 0x1.58e21a0000000p-5f,
    0x1.4a8c160000000p-4f, 0x1.e8a71e0000000p-4f, 0x1.3404ea0000000p-3f, 0x1.57a7860000000p-3f,
    0x1.57a7860000000p-3f, 0x1.3404ea0000000p-3f, 0x1.e8a71e0000000p-4f, 0x1.4a8c160000000p-4f,
    0x1.58e21a0000000p-5f, 0x1.3dd9800000000p-7f, -0x1.930be00000000p-7f, -0x1.73eab40000000p-6f,
    -0x1.7dbf480000000p-6f, -0x1.1eb8520000000p-6f, -0x1.2d77320000000p-7f, -0x1.a36e2e0000000p-10f,
    0x1.bda5120000000p-9f, 0x1.5b573e0000000p-8f, 0x1.3a92a40000000p-8f, 0x1.a36e2e0000000p-9f,
    0x1.89374c0000000p-10f, 0x1.a36e2e0000000p-14f, -0x1.6f00680000000p-11f, -0x1.205bc00000000p-10f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r3 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s2 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23a88: push {r4, lr} */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23a8a: ldr r1, [pc, #0x16c] */
    ; /* 0x23a8c: vpush {d8, d9} */
    r3 = *(uint16_t *)(r0 + (0)); /* 0x23a90: ldrh r3, [r0] */
    s2 = 0x1.c51eb80000000p-1f; /* 0x23a92: vldr s2, [pc, #360] */
    s16 = 0x1.d70a3e0000000p-4f; /* 0x23a96: vldr s16, [pc, #360] */
    s0 = 0x0.0p+0f; /* 0x23a9a: vldr s0, [pc, #360] */
    s1 = from_bits(r3); /* 0x23a9e: vmov s1, r3 */
    r2 = 0x0; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x23aa2: movs r2, #0x0 */
    s18 = (float)to_bits(s1); /* 0x23aa4: vcvt.f32.u32 s18, s1 */
    *(float *)(r1 + (20)) = s18; /* 0x23aa8: vstr s18, [r1, #20] */
    r3 = *(uint16_t *)(r0 + (0x2)); /* 0x23aac: ldrh r3, [r0, #0x2] */
    s1 = from_bits(r3); /* 0x23aae: vmov s1, r3 */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23ab2: ldr r3, [pc, #0x154] */
    s17 = (float)to_bits(s1); /* 0x23ab4: vcvt.f32.u32 s17, s1 */
    *(float *)(r1 + (28)) = s17; /* 0x23ab8: vstr s17, [r1, #28] */
    r0 = *(uint16_t *)(r0 + (0x4)); /* 0x23abc: ldrh r0, [r0, #0x4] */
    r0 = r3 + (((uint32_t)r0 << 2)); /* 0x23abe: add.w r0, r3, r0, lsl #2 */
    s1 = *(float *)(r0 + (0)); /* 0x23ac2: vldr s1, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 128); /* 0x23ac6: ldr r0, [pc, #0x144] */
    s16 = s16 + (s1 * s2); /* 0x23ac8: vmla.f32 s16, s1, s2 */
    *(float *)(r1 + (12)) = s16; /* 0x23acc: vstr s16, [r1, #12] */
    *(float *)(r1 + (0)) = s0; /* 0x23ad0: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x23ad4: vstr s0, [r1, #4] */
    *(AliasWord *)(r1 + (0x30)) = r2; /* 0x23ad8: str r2, [r1, #0x30] */
    *(AliasWord *)(r1 + (0x34)) = r2; /* 0x23ada: str r2, [r1, #0x34] */
    *(AliasWord *)(r1 + (0x38)) = r2; /* 0x23adc: str r2, [r1, #0x38] */
    *(AliasWord *)(r1 + (0x3c)) = r2; /* 0x23ade: str r2, [r1, #0x3c] */
    *(AliasWord *)(r1 + (0x50)) = r2; /* 0x23ae0: str r2, [r1, #0x50] */
    *(AliasWord *)(r1 + (0x54)) = r2; /* 0x23ae2: str r2, [r1, #0x54] */
    *(AliasWord *)(r1 + (0x58)) = r2; /* 0x23ae4: str r2, [r1, #0x58] */
    *(AliasWord *)(r1 + (0x5c)) = r2; /* 0x23ae6: str r2, [r1, #0x5c] */
    *(AliasWord *)(r1 + (0x70)) = r2; /* 0x23ae8: str r2, [r1, #0x70] */
    *(AliasWord *)(r1 + (0x74)) = r2; /* 0x23aea: str r2, [r1, #0x74] */
    *(AliasWord *)(r1 + (0x78)) = r2; /* 0x23aec: str r2, [r1, #0x78] */
    *(AliasWord *)(r1 + (0x7c)) = r2; /* 0x23aee: str r2, [r1, #0x7c] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23af0: movs r1, #0xa0 */
    memset((void*)r0, 0, r1); /* 0x23af2: bl 0x2392c */
    s0 = 0x1.7c00000000000p-1f; /* 0x23af6: vldr s0, [pc, #280] */
    s0 = (s16 * s0); /* 0x23afa: vmul.f32 s0, s16, s0 */
    r0 = to_bits(s0); /* 0x23afe: vmov r0, s0 */
    ; /* 0x23b02: bl 0x2455c */
    r0 = to_bits((float)((double)from_bits(r0) + 0x1.7c13b33b2b4f4p-1));
    ;
    ; /* 0x23b0e: bl 0x24190 */
    ; /* 0x23b12: bl 0x2412c */
    s1 = -0x1.7c00000000000p-1f; /* 0x23b16: vldr s1, [pc, #264] */
    s0 = 0x1.7bec4c0000000p-1f; /* 0x23b1a: vldr s0, [pc, #264] */
    r1 = (uintptr_t)((uint8_t *)state + 32); /* 0x23b1e: ldr r1, [pc, #0x108] */
    s0 = -s0 + (s16 * s1); /* 0x23b20: vnmls.f32 s0, s16, s1 */
    *(AliasWord *)(r1 + (0)) = r0; /* 0x23b24: str r0, [r1] */
    r0 = to_bits(s16); /* 0x23b26: vmov r0, s16 */
    *(float *)(r1 + (4)) = s0; /* 0x23b2a: vstr s0, [r1, #4] */
    ; /* 0x23b2e: bl 0x2455c */
    r0 = to_bits((float)((double)from_bits(r0) + 0x1.a897e7a769720p-13));
    ;
    ; /* 0x23b3a: bl 0x24190 */
    ; /* 0x23b3e: bl 0x2412c */
    s0 = 0x1.a897e80000000p-13f; /* 0x23b42: vldr s0, [pc, #244] */
    fn = (s17 < 0.0f); fz = (s17 == 0.0f); fv = (s17 != s17 || 0.0f != 0.0f); fc = !fn; /* 0x23b46: vcmpe.f32 s17, #0 */
    r3 = (uintptr_t)((uint8_t *)state + 40); /* 0x23b4a: ldr r3, [pc, #0xf0] */
    n = fn; z = fz; c = fc; v = fv; /* 0x23b4c: vmrs APSR_nzcv, fpscr */
    s0 = (s0 - s16); /* 0x23b50: vsub.f32 s0, s0, s16 */
    r1 = r3 + (0x38); /* 0x23b54: add.w r1, r3, #0x38 */
    *(AliasWord *)(r3 + (0)) = r0; /* 0x23b58: str r0, [r3] */
    r2 = r1 + (0x8); /* 0x23b5a: add.w r2, r1, #0x8 */
    *(float *)(r3 + (4)) = s0; /* 0x23b5e: vstr s0, [r3, #4] */
    if (!z) { goto L23b7a; } /* 0x23b62: bne 0x23b7a */
    s0 = 0x1.6a082c0000000p-3f; /* 0x23b64: vldr s0, [pc, #216] */
    s1 = -0x1.4afbea0000000p-1f; /* 0x23b68: vldr s1, [pc, #216] */
    *(float *)(r1 + (0)) = s0; /* 0x23b6c: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x23b70: vstr s0, [r1, #4] */
    *(float *)(r2 + (0)) = s1; /* 0x23b74: vstr s1, [r2] */
    goto L23b98; /* 0x23b78: b 0x23b98 */
L23b7a: r0 = to_bits(s17); /* 0x23b7a: vmov r0, s17 */
    flags_sub(r0, 0x3f800000, &n, &z, &c, &v); /* 0x23b7e: cmp.w r0, #0x3f800000 */
    if (!z) { goto L23b98; } /* 0x23b82: bne 0x23b98 */
    s0 = 0x1.8c92c60000000p-1f; /* 0x23b84: vldr s0, [pc, #192] */
    s1 = 0x1.1925900000000p-1f; /* 0x23b88: vldr s1, [pc, #192] */
    *(float *)(r1 + (0)) = s0; /* 0x23b8c: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x23b90: vstr s0, [r1, #4] */
    *(float *)(r2 + (0)) = s1; /* 0x23b94: vstr s1, [r2] */
L23b98: fn = (s18 < 0.0f); fz = (s18 == 0.0f); fv = (s18 != s18 || 0.0f != 0.0f); fc = !fn; /* 0x23b98: vcmpe.f32 s18, #0 */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x23b9c: ldr r0, [pc, #0xb0] */
    n = fn; z = fz; c = fc; v = fv; /* 0x23b9e: vmrs APSR_nzcv, fpscr */
    r1 = r0 + (0x8); /* 0x23ba2: add.w r1, r0, #0x8 */
    if (!z) { goto L23bc6; } /* 0x23ba6: bne 0x23bc6 */
    s0 = 0x1.72c7820000000p-1f; /* 0x23ba8: vldr s0, [pc, #168] */
    s1 = -0x1.72c7820000000p-1f; /* 0x23bac: vldr s1, [pc, #168] */
    s2 = -0x1.fffb6c0000000p-1f; /* 0x23bb0: vldr s2, [pc, #168] */
    *(float *)(r0 + (0)) = s0; /* 0x23bb4: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23bb8: vstr s1, [r0, #4] */
    *(float *)(r1 + (0)) = s2; /* 0x23bbc: vstr s2, [r1] */
    ; /* 0x23bc0: vpop {d8, d9} */
    return; /* 0x23bc4: pop {r4, pc} */
L23bc6: r2 = to_bits(s18); /* 0x23bc6: vmov r2, s18 */
    flags_sub(r2, 0x3f800000, &n, &z, &c, &v); /* 0x23bca: cmp.w r2, #0x3f800000 */
    ; /* 0x23bce: itt ne */
    ; /* 0x23bd0: vpopne {d8, d9} */
    if (!z) { return; } /* 0x23bd4: popne {r4, pc} */
    s0 = 0x1.fee6900000000p-1f; /* 0x23bd6: vldr s0, [pc, #136] */
    s1 = -0x1.fee6900000000p-1f; /* 0x23bda: vldr s1, [pc, #136] */
    s2 = -0x1.fff9b20000000p-1f; /* 0x23bde: vldr s2, [pc, #136] */
    *(float *)(r0 + (0)) = s0; /* 0x23be2: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23be6: vstr s1, [r0, #4] */
    *(float *)(r1 + (0)) = s2; /* 0x23bea: vstr s2, [r1] */
    ; /* 0x23bee: vpop {d8, d9} */
    return; /* 0x23bf2: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    float scratch[9];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23c70: push.w {r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x23c74: ldr r5, [pc, #0x3d0] */
    r9 = r0; /* 0x23c76: mov r9, r0 */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r8 = r1 - (0x0); /* 0x23c78: subs.w r8, r1, #0x0 */
    ; /* 0x23c7c: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x23c82: ldrh r0, [r2] */
    s1 = 0x1.c51eb80000000p-1f; /* 0x23c84: vldr s1, [pc, #964] */
    s17 = 0x1.d70a3e0000000p-4f; /* 0x23c88: vldr s17, [pc, #964] */
    s16 = 0x0.0p+0f; /* 0x23c8c: vldr s16, [pc, #964] */
    s0 = from_bits(r0); /* 0x23c90: vmov s0, r0 */
    r10 = (uintptr_t)on;
    r4 = 0x0; /* 0x23c98: mov.w r4, #0x0 */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23c9c: ldr r1, [pc, #0x3b8] */
    s19 = (float)to_bits(s0); /* 0x23c9e: vcvt.f32.u32 s19, s0 */
    *(float *)(r5 + (16)) = s19; /* 0x23ca2: vstr s19, [r5, #16] */
    r0 = *(uint16_t *)(r2 + (0x2)); /* 0x23ca6: ldrh r0, [r2, #0x2] */
    s0 = from_bits(r0); /* 0x23ca8: vmov s0, r0 */
    s18 = (float)to_bits(s0); /* 0x23cac: vcvt.f32.u32 s18, s0 */
    *(float *)(r5 + (24)) = s18; /* 0x23cb0: vstr s18, [r5, #24] */
    r0 = *(uint16_t *)(r2 + (0x4)); /* 0x23cb4: ldrh r0, [r2, #0x4] */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x23cb6: add.w r0, r1, r0, lsl #2 */
    s0 = *(float *)(r0 + (0)); /* 0x23cba: vldr s0, [r0] */
    s17 = s17 + (s0 * s1); /* 0x23cbe: vmla.f32 s17, s0, s1 */
    *(float *)(r5 + (8)) = s17; /* 0x23cc2: vstr s17, [r5, #8] */
    ; /* 0x23cc6: ittt le */
    ; /* 0x23cca: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x23cce: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s1 = 0x1.7c00000000000p-1f; /* 0x23cd2: vldr s1, [pc, #904] */
    s23 = 0x1.7bec4c0000000p-1f; /* 0x23cd6: vldr s23, [pc, #904] */
    s2 = -0x1.7c00000000000p-1f; /* 0x23cda: vldr s2, [pc, #904] */
    s0 = 0x1.a897e80000000p-13f; /* 0x23cde: vldr s0, [pc, #904] */
    s26 = 0x1.72c7820000000p-1f; /* 0x23ce2: vldr s26, [pc, #904] */
    s30 = -0x1.72c7820000000p-1f; /* 0x23ce6: vldr s30, [pc, #904] */
    s31 = -0x1.fffb6c0000000p-1f; /* 0x23cea: vldr s31, [pc, #904] */
    s24 = 0x1.6a082c0000000p-3f; /* 0x23cee: vldr s24, [pc, #904] */
    s23 = -s23 + (s17 * s2); /* 0x23cf2: vnmls.f32 s23, s17, s2 */
    s21 = (s17 * s1); /* 0x23cf6: vmul.f32 s21, s17, s1 */
    s25 = (s0 - s17); /* 0x23cfa: vsub.f32 s25, s0, s17 */
    r6 = (uintptr_t)((uint8_t *)state + 32); /* 0x23cfe: ldr r6, [pc, #0x37c] */
L23d00: r0 = *(uint8_t *)(r10 + (0)); /* 0x23d00: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23d04: cmp r0, #0x0 */
    if (z) { goto L24030; } /* 0x23d06: beq.w 0x24030 */
    s0 = *(float *)(r5 + (12)); /* 0x23d0a: vldr s0, [r5, #12] */
    r7 = r9 + (((uint32_t)r4 << 2)); /* 0x23d0e: add.w r7, r9, r4, lsl #2 */
    s22 = *(float *)(r7 + (0)); /* 0x23d12: vldr s22, [r7] */
    fn = (s0 < s17); fz = (s0 == s17); fv = (s0 != s0 || s17 != s17); fc = !fn; /* 0x23d16: vcmp.f32 s0, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23d1a: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23d64; } /* 0x23d1e: beq 0x23d64 */
    *(float *)(r5 + (12)) = s17; /* 0x23d20: vstr s17, [r5, #12] */
    r0 = to_bits(s21); /* 0x23d24: vmov r0, s21 */
    ; /* 0x23d28: bl 0x2455c */
    r0 = to_bits((float)((double)from_bits(r0) + 0x1.7c13b33b2b4f4p-1));
    ;
    ; /* 0x23d34: bl 0x24190 */
    ; /* 0x23d38: bl 0x2412c */
    *(AliasWord *)(r6 + (0)) = r0; /* 0x23d3c: str r0, [r6] */
    *(float *)(r6 + (4)) = s23; /* 0x23d3e: vstr s23, [r6, #4] */
    r0 = to_bits(s17); /* 0x23d42: vmov r0, s17 */
    ; /* 0x23d46: bl 0x2455c */
    r0 = to_bits((float)((double)from_bits(r0) + 0x1.a897e7a769720p-13));
    ;
    ; /* 0x23d52: bl 0x24190 */
    ; /* 0x23d56: bl 0x2412c */
    r1 = r0; /* 0x23d5a: mov r1, r0 */
    r0 = (uintptr_t)((uint8_t *)state + 40); /* 0x23d5c: ldr r0, [pc, #0x330] */
    *(AliasWord *)(r0 + (0)) = r1; /* 0x23d5e: str r1, [r0] */
    *(float *)(r0 + (4)) = s25; /* 0x23d60: vstr s25, [r0, #4] */
L23d64: s0 = *(float *)(r5 + (20)); /* 0x23d64: vldr s0, [r5, #20] */
    fn = (s0 < s19); fz = (s0 == s19); fv = (s0 != s0 || s19 != s19); fc = !fn; /* 0x23d68: vcmp.f32 s0, s19 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23d6c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23dbc; } /* 0x23d70: beq 0x23dbc */
    fn = (s19 < 0.0f); fz = (s19 == 0.0f); fv = (s19 != s19 || 0.0f != 0.0f); fc = !fn; /* 0x23d72: vcmpe.f32 s19, #0 */
    *(float *)(r5 + (20)) = s19; /* 0x23d76: vstr s19, [r5, #20] */
    n = fn; z = fz; c = fc; v = fv; /* 0x23d7a: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L23d92; } /* 0x23d7e: bne 0x23d92 */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x23d80: ldr r0, [pc, #0x310] */
    *(float *)(r0 + (0)) = s26; /* 0x23d82: vstr s26, [r0] */
    *(float *)(r0 + (4)) = s30; /* 0x23d86: vstr s30, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x23d8a: adds r0, #0x8 */
    *(float *)(r0 + (0)) = s31; /* 0x23d8c: vstr s31, [r0] */
    goto L23dbc; /* 0x23d90: b 0x23dbc */
L23d92: s0 = s19; /* 0x23d92: vmov.f32 s0, s19 */
    r0 = to_bits(s0); /* 0x23d96: vmov r0, s0 */
    flags_sub(r0, 0x3f800000, &n, &z, &c, &v); /* 0x23d9a: cmp.w r0, #0x3f800000 */
    if (!z) { goto L23dbc; } /* 0x23d9e: bne 0x23dbc */
    s0 = 0x1.fee6900000000p-1f; /* 0x23da0: vldr s0, [pc, #756] */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x23da4: ldr r0, [pc, #0x2ec] */
    s1 = -0x1.fee6900000000p-1f; /* 0x23da6: vldr s1, [pc, #756] */
    s2 = -0x1.fff9b20000000p-1f; /* 0x23daa: vldr s2, [pc, #756] */
    *(float *)(r0 + (0)) = s0; /* 0x23dae: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23db2: vstr s1, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x23db6: adds r0, #0x8 */
    *(float *)(r0 + (0)) = s2; /* 0x23db8: vstr s2, [r0] */
L23dbc: s0 = *(float *)(r5 + (28)); /* 0x23dbc: vldr s0, [r5, #28] */
    fn = (s0 < s18); fz = (s0 == s18); fv = (s0 != s0 || s18 != s18); fc = !fn; /* 0x23dc0: vcmp.f32 s0, s18 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23dc4: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23e14; } /* 0x23dc8: beq 0x23e14 */
    fn = (s18 < 0.0f); fz = (s18 == 0.0f); fv = (s18 != s18 || 0.0f != 0.0f); fc = !fn; /* 0x23dca: vcmpe.f32 s18, #0 */
    *(float *)(r5 + (28)) = s18; /* 0x23dce: vstr s18, [r5, #28] */
    n = fn; z = fz; c = fc; v = fv; /* 0x23dd2: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L23dee; } /* 0x23dd6: bne 0x23dee */
    r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x23dd8: ldr r0, [pc, #0x2c8] */
    s0 = -0x1.4afbea0000000p-1f; /* 0x23dda: vldr s0, [pc, #716] */
    *(float *)(r0 + (0)) = s24; /* 0x23dde: vstr s24, [r0] */
    *(float *)(r0 + (4)) = s24; /* 0x23de2: vstr s24, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x23de6: adds r0, #0x8 */
    *(float *)(r0 + (0)) = s0; /* 0x23de8: vstr s0, [r0] */
    goto L23e14; /* 0x23dec: b 0x23e14 */
L23dee: s0 = s18; /* 0x23dee: vmov.f32 s0, s18 */
    r0 = to_bits(s0); /* 0x23df2: vmov r0, s0 */
    flags_sub(r0, 0x3f800000, &n, &z, &c, &v); /* 0x23df6: cmp.w r0, #0x3f800000 */
    if (!z) { goto L23e14; } /* 0x23dfa: bne 0x23e14 */
    s0 = 0x1.8c92c60000000p-1f; /* 0x23dfc: vldr s0, [pc, #684] */
    r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x23e00: ldr r0, [pc, #0x2a0] */
    s1 = 0x1.1925900000000p-1f; /* 0x23e02: vldr s1, [pc, #684] */
    *(float *)(r0 + (0)) = s0; /* 0x23e06: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x23e0a: vstr s0, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x23e0e: adds r0, #0x8 */
    *(float *)(r0 + (0)) = s1; /* 0x23e10: vstr s1, [r0] */
L23e14: r3 = (uintptr_t)((uint8_t *)state + 48); /* 0x23e14: ldr r3, [pc, #0x29c] */
    r2 = sp + (0x10); /* 0x23e16: add r2, sp, #0x10 */
    s12 = 3.000000e+00f; /* 0x23e18: vmov.f32 s12, #3.000000e+00 */
    s13 = 2.000000e+00f; /* 0x23e1c: vmov.f32 s13, #2.000000e+00 */
    r12 = r3 + (0x8); /* 0x23e20: add.w r12, r3, #0x8 */
    r0 = sp; /* 0x23e24: mov r0, sp */
    r11 = r3 - (0x8); /* 0x23e26: sub.w r11, r3, #0x8 */
    s5 = 0x1.548b440000000p+2f; /* 0x23e2a: vldr s5, [pc, #652] */
    s4 = -0x1.1051ec0000000p+4f; /* 0x23e2e: vldr s4, [pc, #652] */
    s3 = 0x1.b933340000000p+5f; /* 0x23e32: vldr s3, [pc, #652] */
    s2 = 0x1.185f060000000p-2f; /* 0x23e36: vldr s2, [pc, #652] */
    s1 = -0x1.2168720000000p+3f; /* 0x23e3a: vldr s1, [pc, #652] */
    s0 = 0x1.9b47ae0000000p+5f; /* 0x23e3e: vldr s0, [pc, #652] */
    s11 = 0x1.17df3c0000000p+2f; /* 0x23e42: vldr s11, [pc, #652] */
    s10 = -0x1.5666660000000p+3f; /* 0x23e46: vldr s10, [pc, #652] */
    s9 = 0x1.ce66660000000p+4f; /* 0x23e4a: vldr s9, [pc, #652] */
    s8 = 0x1.85e5f40000000p-4f; /* 0x23e4e: vldr s8, [pc, #652] */
    s7 = -0x1.3ea7f00000000p+2f; /* 0x23e52: vldr s7, [pc, #652] */
    s6 = 0x1.aa147a0000000p+4f; /* 0x23e56: vldr s6, [pc, #652] */
    *(float *)(r3 + (0)) = s22; /* 0x23e5a: vstr s22, [r3] */
    s15 = *(float *)(r6 + (0)); /* 0x23e5e: vldr s15, [r6] */
    s27 = *(float *)(r6 + (4)); /* 0x23e62: vldr s27, [r6, #4] */
    s20 = *(float *)(r3 + (4)); /* 0x23e66: vldr s20, [r3, #4] */
    s15 = (s22 * s15); /* 0x23e6a: vmul.f32 s15, s22, s15 */
    s28 = *(float *)(r12 + (4)); /* 0x23e6e: vldr s28, [r12, #4] */
    s29 = *(float *)(r11 + (4)); /* 0x23e72: vldr s29, [r11, #4] */
    s14 = *(float *)(r11 + (0)); /* 0x23e76: vldr s14, [r11] */
    s15 = s15 + (s20 * s27); /* 0x23e7a: vmla.f32 s15, s20, s27 */
    r1 = 0x4; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23e7e: movs r1, #0x4 */
    s15 = s15 - (s28 * s29); /* 0x23e80: vmls.f32 s15, s28, s29 */
    s20 = (s15 / s14); /* 0x23e84: vdiv.f32 s20, s15, s14 */
    *(float *)(r12 + (0)) = s20; /* 0x23e88: vstr s20, [r12] */
    *(float *)(r3 + (4)) = s22; /* 0x23e8c: vstr s22, [r3, #4] */
    *(float *)(r12 + (4)) = s20; /* 0x23e90: vstr s20, [r12, #4] */
    *(float *)(r5 + (0)) = s20; /* 0x23e94: vstr s20, [r5] */
    s15 = *(float *)(r5 + (4)); /* 0x23e98: vldr s15, [r5, #4] */
    *(float *)(sp + (0)) = s15; /* 0x23e9c: vstr s15, [sp] */
    s22 = (s20 - s15); /* 0x23ea0: vsub.f32 s22, s20, s15 */
    s14 = (s22 / s12); /* 0x23ea4: vdiv.f32 s14, s22, s12 */
    s22 = s15; /* 0x23ea8: vmov.f32 s22, s15 */
    s22 = s22 + (s14 * s13); /* 0x23eac: vmla.f32 s22, s14, s13 */
    s13 = s15; /* 0x23eb0: vmov.f32 s13, s15 */
    s13 = s13 + (s14 * s12); /* 0x23eb4: vmla.f32 s13, s14, s12 */
    s12 = (s15 + s14); /* 0x23eb8: vadd.f32 s12, s15, s14 */
    *(float *)(sp + (4)) = s12; /* 0x23ebc: vstr s12, [sp, #4] */
    *(float *)(sp + (8)) = s22; /* 0x23ec0: vstr s22, [sp, #8] */
    *(float *)(sp + (12)) = s13; /* 0x23ec4: vstr s13, [sp, #12] */
L23ec8: s14 = *(float *)r0; r0 += sizeof(float);
    fn = (s16 < s14); fz = (s16 == s14); fv = (s16 != s16 || s14 != s14); fc = !fn; /* 0x23ecc: vcmpe.f32 s16, s14 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23ed0: vmrs APSR_nzcv, fpscr */
    s12 = -(s14); /* 0x23ed4: vneg.f32 s12, s14 */
    fn = (s14 < 0.0f); fz = (s14 == 0.0f); fv = (s14 != s14 || 0.0f != 0.0f); fc = !fn; /* 0x23ed8: vcmpe.f32 s14, #0 */
    s13 = (!z && n == v) ? s12 : s14; /* 0x23edc: vselgt.f32 s13, s12, s14 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23ee0: vmrs APSR_nzcv, fpscr */
    s15 = (s13 * s13); /* 0x23ee4: vmul.f32 s15, s13, s13 */
    s12 = (s13 * s15); /* 0x23ee8: vmul.f32 s12, s13, s15 */
    if (n != v) { goto L23f10; } /* 0x23eec: blt 0x23f10 */
    s14 = (s5 * s12); /* 0x23eee: vmul.f32 s14, s5, s12 */
    s12 = s12 + (s2 * s15); /* 0x23ef2: vmla.f32 s12, s2, s15 */
    s14 = s14 + (s4 * s15); /* 0x23ef6: vmla.f32 s14, s4, s15 */
    s12 = s12 + (s1 * s13); /* 0x23efa: vmla.f32 s12, s1, s13 */
    s14 = s14 + (s3 * s13); /* 0x23efe: vmla.f32 s14, s3, s13 */
    s12 = (s12 + s0); /* 0x23f02: vadd.f32 s12, s12, s0 */
    s13 = (s14 / s12); /* 0x23f06: vdiv.f32 s13, s14, s12 */
    *(float *)(r2 + (0)) = s13; /* 0x23f0a: vstr s13, [r2] */
    goto L23f3e; /* 0x23f0e: b 0x23f3e */
L23f10: fn = (s14 < 0.0f); fz = (s14 == 0.0f); fv = (s14 != s14 || 0.0f != 0.0f); fc = !fn; /* 0x23f10: vcmpe.f32 s14, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f14: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23f3e; } /* 0x23f18: bhs 0x23f3e */
    s14 = (s11 * s12); /* 0x23f1a: vmul.f32 s14, s11, s12 */
    s12 = s12 + (s8 * s15); /* 0x23f1e: vmla.f32 s12, s8, s15 */
    s14 = s14 + (s10 * s15); /* 0x23f22: vmla.f32 s14, s10, s15 */
    s12 = s12 + (s7 * s13); /* 0x23f26: vmla.f32 s12, s7, s13 */
    s14 = s14 + (s9 * s13); /* 0x23f2a: vmla.f32 s14, s9, s13 */
    s12 = (s12 + s6); /* 0x23f2e: vadd.f32 s12, s12, s6 */
    s13 = -(s14); /* 0x23f32: vneg.f32 s13, s14 */
    s14 = (s13 / s12); /* 0x23f36: vdiv.f32 s14, s13, s12 */
    *(float *)(r2 + (0)) = s14; /* 0x23f3a: vstr s14, [r2] */
L23f3e: flags_sub(r1, 0x1, &n, &z, &c, &v); r1 = r1 - (0x1); /* 0x23f3e: subs r1, r1, #0x1 */
    r2 = r2 + (0x4); /* 0x23f40: add.w r2, r2, #0x4 */
    if (!z) { goto L23ec8; } /* 0x23f44: bne 0x23ec8 */
    r1 = (uintptr_t)((uint8_t *)state + 128); /* 0x23f46: ldr r1, [pc, #0x1a0] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x23f48: movs r2, #0x90 */
    s22 = s16; /* 0x23f4a: vmov.f32 s22, s16 */
    r11 = r1; /* 0x23f4e: mov r11, r1 */
    r0 = r11 + (0x10); /* 0x23f50: add.w r0, r11, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x23f54: bl 0x238b2 */
    s0 = *(float *)(sp + (16)); /* 0x23f58: vldr s0, [sp, #16] */
    r3 = (uintptr_t)((const uint8_t *)fir_coefficients + 0); /* 0x23f5c: ldr r3, [pc, #0x18c] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x23f5e: movs r0, #0x27 */
    *(float *)(r11 + (12)) = s0; /* 0x23f60: vstr s0, [r11, #12] */
    s0 = *(float *)(sp + (20)); /* 0x23f64: vldr s0, [sp, #20] */
    *(float *)(r11 + (8)) = s0; /* 0x23f68: vstr s0, [r11, #8] */
    s0 = *(float *)(sp + (24)); /* 0x23f6c: vldr s0, [sp, #24] */
    *(float *)(r11 + (4)) = s0; /* 0x23f70: vstr s0, [r11, #4] */
    s0 = *(float *)(sp + (28)); /* 0x23f74: vldr s0, [sp, #28] */
    *(float *)(r11 + (0)) = s0; /* 0x23f78: vstr s0, [r11] */
L23f7c: r1 = r3 + (((uint32_t)r0 << 2)); /* 0x23f7c: add.w r1, r3, r0, lsl #2 */
    r2 = r11 + (((uint32_t)r0 << 2)); /* 0x23f80: add.w r2, r11, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x23f84: vldr s2, [r1] */
    s3 = *(float *)(r2 + (0)); /* 0x23f88: vldr s3, [r2] */
    s0 = *(float *)(r1 + (-4)); /* 0x23f8c: vldr s0, [r1, #-4] */
    s1 = *(float *)(r2 + (-4)); /* 0x23f90: vldr s1, [r2, #-4] */
    s22 = s22 + (s2 * s3); /* 0x23f94: vmla.f32 s22, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x23f98: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x23f9a: cmp.w r0, #0xffffffff */
    s22 = s22 + (s0 * s1); /* 0x23f9e: vmla.f32 s22, s0, s1 */
    if (!z && n == v) { goto L23f7c; } /* 0x23fa2: bgt 0x23f7c */
    r0 = (uintptr_t)((uint8_t *)state + 112); /* 0x23fa4: ldr r0, [pc, #0x148] */
    *(float *)(r5 + (4)) = s20; /* 0x23fa6: vstr s20, [r5, #4] */
    r3 = r0 - (0x10); /* 0x23faa: sub.w r3, r0, #0x10 */
    s0 = -(s22); /* 0x23fae: vneg.f32 s0, s22 */
    *(float *)(r0 + (0)) = s0; /* 0x23fb2: vstr s0, [r0] */
    s1 = *(float *)(r3 + (0)); /* 0x23fb6: vldr s1, [r3] */
    s5 = *(float *)(r3 + (4)); /* 0x23fba: vldr s5, [r3, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x23fbe: vldr s4, [r0, #4] */
    s1 = (s0 * s1); /* 0x23fc2: vmul.f32 s1, s0, s1 */
    r11 = r0 + (0x8); /* 0x23fc6: add.w r11, r0, #0x8 */
    r3 = r0 - (0x8); /* 0x23fca: sub.w r3, r0, #0x8 */
    s2 = *(float *)(r11 + (4)); /* 0x23fce: vldr s2, [r11, #4] */
    s1 = s1 + (s4 * s5); /* 0x23fd2: vmla.f32 s1, s4, s5 */
    s3 = *(float *)(r3 + (0)); /* 0x23fd6: vldr s3, [r3] */
    r1 = r0 - (0x20); /* 0x23fda: sub.w r1, r0, #0x20 */
    r12 = r0 - (0x30); /* 0x23fde: sub.w r12, r0, #0x30 */
    r2 = r0 - (0x18); /* 0x23fe2: sub.w r2, r0, #0x18 */
    s1 = s1 - (s2 * s3); /* 0x23fe6: vmls.f32 s1, s2, s3 */
    *(float *)(r11 + (0)) = s1; /* 0x23fea: vstr s1, [r11] */
    *(float *)(r0 + (4)) = s0; /* 0x23fee: vstr s0, [r0, #4] */
    *(float *)(r11 + (4)) = s1; /* 0x23ff2: vstr s1, [r11, #4] */
    *(float *)(r1 + (0)) = s1; /* 0x23ff6: vstr s1, [r1] */
    s0 = *(float *)(r12 + (0)); /* 0x23ffa: vldr s0, [r12] */
    s5 = *(float *)(r12 + (4)); /* 0x23ffe: vldr s5, [r12, #4] */
    s4 = *(float *)(r1 + (4)); /* 0x24002: vldr s4, [r1, #4] */
    s0 = (s1 * s0); /* 0x24006: vmul.f32 s0, s1, s0 */
    flags_sub(r0, 0x28, &n, &z, &c, &v); r0 = r0 - (0x28); /* 0x2400a: subs r0, #0x28 */
    s2 = *(float *)(r2 + (4)); /* 0x2400c: vldr s2, [r2, #4] */
    s3 = *(float *)(r0 + (0)); /* 0x24010: vldr s3, [r0] */
    s0 = s0 + (s4 * s5); /* 0x24014: vmla.f32 s0, s4, s5 */
    s0 = s0 - (s2 * s3); /* 0x24018: vmls.f32 s0, s2, s3 */
    *(float *)(r2 + (0)) = s0; /* 0x2401c: vstr s0, [r2] */
    *(float *)(r1 + (4)) = s1; /* 0x24020: vstr s1, [r1, #4] */
    *(float *)(r2 + (4)) = s0; /* 0x24024: vstr s0, [r2, #4] */
    *(float *)(r7 + (0)) = s0; /* 0x24028: vstr s0, [r7] */
    *(float *)(r7 + (4)) = s0; /* 0x2402c: vstr s0, [r7, #4] */
L24030: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x24030: adds r4, r4, #0x2 */
    flags_sub(r4, r8, &n, &z, &c, &v); /* 0x24032: cmp r4, r8 */
    if (n != v) { goto L23d00; } /* 0x24034: blt.w 0x23d00 */
    ; /* 0x2403a: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x2403e: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
