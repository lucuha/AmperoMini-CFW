/* C transcription of Crunchist. Stock FX1 SHA-256: d3b86c88a359ab58dd419c2eddb3b27ebd48f8339e87ec3540dd68f6d742650e */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[128];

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
    -0x1.205bc00000000p-10f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x1.05186e0000000p-9f, 0x1.05186e0000000p-8f, 0x1.87a4a40000000p-8f, 0x1.05186e0000000p-7f,
    0x1.465e8a0000000p-7f, 0x1.87a4a40000000p-7f, 0x1.c8eac00000000p-7f, 0x1.05186e0000000p-6f,
    0x1.25bb7c0000000p-6f, 0x1.465e8a0000000p-6f, 0x1.6701960000000p-6f, 0x1.87a4a40000000p-6f,
    0x1.a847b20000000p-6f, 0x1.c8eac00000000p-6f, 0x1.e98dce0000000p-6f, 0x1.051a860000000p-5f,
    0x1.156c0e0000000p-5f, 0x1.25bd940000000p-5f, 0x1.360f1c0000000p-5f, 0x1.4660a20000000p-5f,
    0x1.56b2280000000p-5f, 0x1.6703b00000000p-5f, 0x1.7755360000000p-5f, 0x1.87a6be0000000p-5f,
    0x1.97f8440000000p-5f, 0x1.a849cc0000000p-5f, 0x1.b89b520000000p-5f, 0x1.c8ecd80000000p-5f,
    0x1.d93e600000000p-5f, 0x1.e98fe60000000p-5f, 0x1.f9e16e0000000p-5f, 0x1.05197a0000000p-4f,
    0x1.0d423e0000000p-4f, 0x1.156c0e0000000p-4f, 0x1.1d94d00000000p-4f, 0x1.25bd940000000p-4f,
    0x1.2de6580000000p-4f, 0x1.360f1c0000000p-4f, 0x1.3e37de0000000p-4f, 0x1.4661ae0000000p-4f,
    0x1.4e8a720000000p-4f, 0x1.56b3360000000p-4f, 0x1.5edd060000000p-4f, 0x1.6705c80000000p-4f,
    0x1.6f2e8c0000000p-4f, 0x1.77585c0000000p-4f, 0x1.7f822c0000000p-4f, 0x1.87aaf00000000p-4f,
    0x1.8fd4c00000000p-4f, 0x1.97fe8e0000000p-4f, 0x1.a0285e0000000p-4f, 0x1.a8522e0000000p-4f,
    0x1.b07bfe0000000p-4f, 0x1.b8a5ce0000000p-4f, 0x1.c0d0aa0000000p-4f, 0x1.c8fb860000000p-4f,
    0x1.d125560000000p-4f, 0x1.d950340000000p-4f, 0x1.e17c1c0000000p-4f, 0x1.e9a6f80000000p-4f,
    0x1.f1d2e00000000p-4f, 0x1.f9feca0000000p-4f, 0x1.01155a0000000p-3f, 0x1.052bd40000000p-3f,
    0x1.09424e0000000p-3f, 0x1.0d59500000000p-3f, 0x1.116fca0000000p-3f, 0x1.1587500000000p-3f,
    0x1.199ed80000000p-3f, 0x1.1db65e0000000p-3f, 0x1.21ce6c0000000p-3f, 0x1.25e67a0000000p-3f,
    0x1.29ff0c0000000p-3f, 0x1.2e18260000000p-3f, 0x1.3231c60000000p-3f, 0x1.364b660000000p-3f,
    0x1.3a658c0000000p-3f, 0x1.3e80380000000p-3f, 0x1.429bf20000000p-3f, 0x1.46b7aa0000000p-3f,
    0x1.4ad3ea0000000p-3f, 0x1.4ef0ae0000000p-3f, 0x1.530e800000000p-3f, 0x1.572cd80000000p-3f,
    0x1.5b4bb60000000p-3f, 0x1.5f6ba00000000p-3f, 0x1.638c120000000p-3f, 0x1.67ad8e0000000p-3f,
    0x1.6bd0180000000p-3f, 0x1.6ff3ae0000000p-3f, 0x1.7418500000000p-3f, 0x1.783d7a0000000p-3f,
    0x1.7c64340000000p-3f, 0x1.808c820000000p-3f, 0x1.84b5560000000p-3f, 0x1.88e0440000000p-3f,
    0x1.8d0c3e0000000p-3f, 0x1.9139ca0000000p-3f, 0x1.9568e80000000p-3f, 0x1.99999a0000000p-3f,
    0x1.9dcbde0000000p-3f, 0x1.a2003a0000000p-3f, 0x1.a636b00000000p-3f, 0x1.aa6f400000000p-3f,
    0x1.aea9600000000p-3f, 0x1.b2e6220000000p-3f, 0x1.b725800000000p-3f, 0x1.bb66fa0000000p-3f,
    0x1.bfab100000000p-3f, 0x1.c3f1c80000000p-3f, 0x1.c83b1e0000000p-3f, 0x1.cc881e0000000p-3f,
    0x1.d0d7be0000000p-3f, 0x1.d52a840000000p-3f, 0x1.d980f60000000p-3f, 0x1.ddda8c0000000p-3f,
    0x1.e238540000000p-3f, 0x1.e699420000000p-3f, 0x1.eafee60000000p-3f, 0x1.ef68380000000p-3f,
    0x1.f3d6400000000p-3f, 0x1.f8487c0000000p-3f, 0x1.fcbff40000000p-3f, 0x1.009e120000000p-2f,
    0x1.02deca0000000p-2f, 0x1.0522200000000p-2f, 0x1.0768160000000p-2f, 0x1.09b1320000000p-2f,
    0x1.0bfd2e0000000p-2f, 0x1.0e4c520000000p-2f, 0x1.109e980000000p-2f, 0x1.12f48c0000000p-2f,
    0x1.154de80000000p-2f, 0x1.17aaac0000000p-2f, 0x1.1a0b5e0000000p-2f, 0x1.1c70440000000p-2f,
    0x1.1ed8d40000000p-2f, 0x1.2145d80000000p-2f, 0x1.23b7520000000p-2f, 0x1.262d400000000p-2f,
    0x1.28a7e80000000p-2f, 0x1.2b27880000000p-2f, 0x1.2dac260000000p-2f, 0x1.3036000000000p-2f,
    0x1.32c51a0000000p-2f, 0x1.3559f60000000p-2f, 0x1.37f4dc0000000p-2f, 0x1.3a95860000000p-2f,
    0x1.3d3c7a0000000p-2f, 0x1.3fe9fa0000000p-2f, 0x1.429e0a0000000p-2f, 0x1.4558ea0000000p-2f,
    0x1.481b220000000p-2f, 0x1.4ae46c0000000p-2f, 0x1.4db5960000000p-2f, 0x1.508e580000000p-2f,
    0x1.536f7e0000000p-2f, 0x1.5658c40000000p-2f, 0x1.594ab20000000p-2f, 0x1.5c45880000000p-2f,
    0x1.5f49d00000000p-2f, 0x1.6257420000000p-2f, 0x1.656eac0000000p-2f, 0x1.68900c0000000p-2f,
    0x1.6bbbe80000000p-2f, 0x1.6ef2840000000p-2f, 0x1.7234660000000p-2f, 0x1.75814a0000000p-2f,
    0x1.78da3c0000000p-2f, 0x1.7c3efa0000000p-2f, 0x1.7fb04e0000000p-2f, 0x1.832e7c0000000p-2f,
    0x1.86b9c40000000p-2f, 0x1.8a52ac0000000p-2f, 0x1.8df9be0000000p-2f, 0x1.91aef60000000p-2f,
    0x1.9573220000000p-2f, 0x1.9946800000000p-2f, 0x1.9d299a0000000p-2f, 0x1.a11cf40000000p-2f,
    0x1.a5208e0000000p-2f, 0x1.a935760000000p-2f, 0x1.ad5bac0000000p-2f, 0x1.b193f60000000p-2f,
    0x1.b5dee00000000p-2f, 0x1.ba3ca80000000p-2f, 0x1.beae180000000p-2f, 0x1.c333760000000p-2f,
    0x1.c7cd8a0000000p-2f, 0x1.cc7c960000000p-2f, 0x1.d141640000000p-2f, 0x1.d61cbc0000000p-2f,
    0x1.db0ea20000000p-2f, 0x1.e018620000000p-2f, 0x1.e539fc0000000p-2f, 0x1.ea743a0000000p-2f,
    0x1.efc82a0000000p-2f, 0x1.f535ca0000000p-2f, 0x1.fabe6a0000000p-2f, 0x1.0031060000000p-1f,
    0x1.0310fe0000000p-1f, 0x1.05ff600000000p-1f, 0x1.08fc720000000p-1f, 0x1.0c08b80000000p-1f,
    0x1.0f24520000000p-1f, 0x1.124fec0000000p-1f, 0x1.158bc60000000p-1f, 0x1.18d8660000000p-1f,
    0x1.1c35f00000000p-1f, 0x1.1fa50a0000000p-1f, 0x1.2325f60000000p-1f, 0x1.26b95e0000000p-1f,
    0x1.2a5f840000000p-1f, 0x1.2e18ce0000000p-1f, 0x1.31e5e20000000p-1f, 0x1.35c7040000000p-1f,
    0x1.39bcdc0000000p-1f, 0x1.3dc7ac0000000p-1f, 0x1.41e83e0000000p-1f, 0x1.461ed60000000p-1f,
    0x1.4a6bf80000000p-1f, 0x1.4ed04e0000000p-1f, 0x1.534c3c0000000p-1f, 0x1.57e06a0000000p-1f,
    0x1.5c8d3a0000000p-1f, 0x1.61537a0000000p-1f, 0x1.66336a0000000p-1f, 0x1.6b2df60000000p-1f,
    0x1.70435e0000000p-1f, 0x1.7574700000000p-1f, 0x1.7ac1d20000000p-1f, 0x1.802be80000000p-1f,
    0x1.85b39e0000000p-1f, 0x1.8b59580000000p-1f, 0x1.911dde0000000p-1f, 0x1.9701da0000000p-1f,
    0x1.9d05f20000000p-1f, 0x1.a32ad00000000p-1f, 0x1.a9711a0000000p-1f, 0x1.afd9980000000p-1f,
    0x1.b665160000000p-1f, 0x1.bd143c0000000p-1f, 0x1.c3e7d20000000p-1f, 0x1.cae07e0000000p-1f,
    0x1.d1ff0c0000000p-1f, 0x1.d944680000000p-1f, 0x1.e0b1360000000p-1f, 0x1.e846620000000p-1f,
    0x1.f004960000000p-1f, 0x1.f7ecde0000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
    0x1.0000000000000p+0f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s16 = 0, s17 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23a84: push {r4, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23a86: ldr r2, [pc, #0x24c] */
    ; /* 0x23a88: vpush {d8} */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x23a8c: ldrh r1, [r0] */
    s1 = *(float *)(r2 + (0)); /* 0x23a8e: vldr s1, [r2] */
    s0 = from_bits(r1); /* 0x23a92: vmov s0, r1 */
    s2 = (float)to_bits(s0); /* 0x23a96: vcvt.f32.u32 s2, s0 */
    s0 = 0x1.99999a0000000p-1f; /* 0x23a9a: vldr s0, [pc, #572] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x23a9e: ldr r4, [pc, #0x23c] */
    s17 = 1.000000e+00f; /* 0x23aa0: vmov.f32 s17, #1.000000e+00 */
    s1 = (s2 * s1); /* 0x23aa4: vmul.f32 s1, s2, s1 */
    s16 = (s1 * s0); /* 0x23aa8: vmul.f32 s16, s1, s0 */
    *(float *)(r4 + (12)) = s16; /* 0x23aac: vstr s16, [r4, #12] */
    r1 = *(uint16_t *)(r0 + (0x2)); /* 0x23ab0: ldrh r1, [r0, #0x2] */
    s1 = *(float *)(r2 + (0)); /* 0x23ab2: vldr s1, [r2] */
    s0 = from_bits(r1); /* 0x23ab6: vmov s0, r1 */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 164); /* 0x23aba: ldr r2, [pc, #0x224] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23abc: movs r1, #0x0 */
    s0 = (float)to_bits(s0); /* 0x23abe: vcvt.f32.u32 s0, s0 */
    s17 = s17 - (s0 * s1); /* 0x23ac2: vmls.f32 s17, s0, s1 */
    *(float *)(r4 + (20)) = s17; /* 0x23ac6: vstr s17, [r4, #20] */
    r0 = *(uint16_t *)(r0 + (0x4)); /* 0x23aca: ldrh r0, [r0, #0x4] */
    r2 = r2 + (((uint32_t)r0 << 2)); /* 0x23acc: add.w r2, r2, r0, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 56); /* 0x23ad0: ldr r0, [pc, #0x210] */
    s0 = *(float *)(r2 + (0)); /* 0x23ad2: vldr s0, [r2] */
    *(float *)(r4 + (28)) = s0; /* 0x23ad6: vstr s0, [r4, #28] */
    *(AliasWord *)(r0 + (0x18)) = r1; /* 0x23ada: str r1, [r0, #0x18] */
    *(AliasWord *)(r0 + (0x1c)) = r1; /* 0x23adc: str r1, [r0, #0x1c] */
    *(AliasWord *)(r0 + (0x20)) = r1; /* 0x23ade: str r1, [r0, #0x20] */
    *(AliasWord *)(r0 + (0x24)) = r1; /* 0x23ae0: str r1, [r0, #0x24] */
    *(AliasWord *)(r0 + (0x28)) = r1; /* 0x23ae2: str r1, [r0, #0x28] */
    *(AliasWord *)(r0 + (0x2c)) = r1; /* 0x23ae4: str r1, [r0, #0x2c] */
    *(AliasWord *)(r0 + (0x48)) = r1; /* 0x23ae6: str r1, [r0, #0x48] */
    *(AliasWord *)(r0 + (0x4c)) = r1; /* 0x23ae8: str r1, [r0, #0x4c] */
    *(AliasWord *)(r0 + (0x50)) = r1; /* 0x23aea: str r1, [r0, #0x50] */
    *(AliasWord *)(r0 + (0x54)) = r1; /* 0x23aec: str r1, [r0, #0x54] */
    *(AliasWord *)(r0 + (0x58)) = r1; /* 0x23aee: str r1, [r0, #0x58] */
    *(AliasWord *)(r0 + (0x5c)) = r1; /* 0x23af0: str r1, [r0, #0x5c] */
    *(AliasWord *)(r0 + (0x6c)) = r1; /* 0x23af2: str r1, [r0, #0x6c] */
    *(AliasWord *)(r0 + (0x70)) = r1; /* 0x23af4: str r1, [r0, #0x70] */
    *(AliasWord *)(r0 + (0x74)) = r1; /* 0x23af6: str r1, [r0, #0x74] */
    *(AliasWord *)(r0 + (0x78)) = r1; /* 0x23af8: str r1, [r0, #0x78] */
    *(AliasWord *)(r0 + (0x7c)) = r1; /* 0x23afa: str r1, [r0, #0x7c] */
    *(AliasWord *)(r0 + (0x80)) = r1; /* 0x23afc: str.w r1, [r0, #0x80] */
    *(AliasWord *)(r0 + (0x90)) = r1; /* 0x23b00: str.w r1, [r0, #0x90] */
    *(AliasWord *)(r0 + (0x94)) = r1; /* 0x23b04: str.w r1, [r0, #0x94] */
    *(AliasWord *)(r0 + (0x98)) = r1; /* 0x23b08: str.w r1, [r0, #0x98] */
    *(AliasWord *)(r0 + (0x9c)) = r1; /* 0x23b0c: str.w r1, [r0, #0x9c] */
    *(AliasWord *)(r0 + (0xa0)) = r1; /* 0x23b10: str.w r1, [r0, #0xa0] */
    *(AliasWord *)(r0 + (0xa4)) = r1; /* 0x23b14: str.w r1, [r0, #0xa4] */
    *(AliasWord *)(r0 + (0xb4)) = r1; /* 0x23b18: str.w r1, [r0, #0xb4] */
    *(AliasWord *)(r0 + (0xb8)) = r1; /* 0x23b1c: str.w r1, [r0, #0xb8] */
    *(AliasWord *)(r0 + (0xbc)) = r1; /* 0x23b20: str.w r1, [r0, #0xbc] */
    *(AliasWord *)(r0 + (0xc0)) = r1; /* 0x23b24: str.w r1, [r0, #0xc0] */
    *(AliasWord *)(r0 + (0xc4)) = r1; /* 0x23b28: str.w r1, [r0, #0xc4] */
    *(AliasWord *)(r0 + (0xc8)) = r1; /* 0x23b2c: str.w r1, [r0, #0xc8] */
    *(AliasWord *)(r0 + (0xe4)) = r1; /* 0x23b30: str.w r1, [r0, #0xe4] */
    *(AliasWord *)(r0 + (0xe8)) = r1; /* 0x23b34: str.w r1, [r0, #0xe8] */
    *(AliasWord *)(r0 + (0xec)) = r1; /* 0x23b38: str.w r1, [r0, #0xec] */
    *(AliasWord *)(r0 + (0xf0)) = r1; /* 0x23b3c: str.w r1, [r0, #0xf0] */
    *(AliasWord *)(r0 + (0xf4)) = r1; /* 0x23b40: str.w r1, [r0, #0xf4] */
    *(AliasWord *)(r0 + (0xf8)) = r1; /* 0x23b44: str.w r1, [r0, #0xf8] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23b48: movs r1, #0xa0 */
    flags_add(r0, 0xfc, &n, &z, &c, &v); r0 = r0 + (0xfc); /* 0x23b4a: adds r0, #0xfc */
    memset((void*)r0, 0, r1); /* 0x23b4c: bl 0x2392c */
    s0 = 0x0.0p+0f; /* 0x23b50: vldr s0, [pc, #404] */
    s1 = 0x0.0p+0f; /* 0x23b54: vldr s1, [pc, #400] */
    *(float *)(r4 + (0)) = s0; /* 0x23b58: vstr s0, [r4] */
    *(float *)(r4 + (4)) = s1; /* 0x23b5c: vstr s1, [r4, #4] */
    s0 = 0x1.05cc980000000p+0f; /* 0x23b60: vldr s0, [pc, #392] */
    s7 = 0x1.b349ba0000000p+6f; /* 0x23b64: vldr s7, [pc, #392] */
    s2 = 0x1.223fda0000000p+0f; /* 0x23b68: vldr s2, [pc, #392] */
    s4 = 0x1.e6e82a0000000p+0f; /* 0x23b6c: vldr s4, [pc, #392] */
    s1 = 0x1.c734380000000p-4f; /* 0x23b70: vldr s1, [pc, #392] */
    s6 = -0x1.abae180000000p+6f; /* 0x23b74: vldr s6, [pc, #392] */
    s3 = 0x1.223fda0000000p+0f; /* 0x23b78: vldr s3, [pc, #376] */
    s5 = 0x1.cdd0520000000p-1f; /* 0x23b7c: vldr s5, [pc, #388] */
    s2 = s2 + (s16 * s7); /* 0x23b80: vmla.f32 s2, s16, s7 */
    s7 = (s16 + s3); /* 0x23b84: vadd.f32 s7, s16, s3 */
    s3 = s0; /* 0x23b88: vmov.f32 s3, s0 */
    s1 = s1 - (s16 * s4); /* 0x23b8c: vmls.f32 s1, s16, s4 */
    r0 = (uintptr_t)((uint8_t *)state + 56); /* 0x23b90: ldr r0, [pc, #0x150] */
    s3 = -s3 + (s16 * s6); /* 0x23b92: vnmls.f32 s3, s16, s6 */
    s0 = -s0 + (s16 * s5); /* 0x23b96: vnmls.f32 s0, s16, s5 */
    *(float *)(r0 + (0)) = s2; /* 0x23b9a: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23b9e: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x23ba2: vstr s3, [r0, #8] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x23ba6: adds r0, #0xc */
    *(float *)(r0 + (0)) = s7; /* 0x23ba8: vstr s7, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23bac: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x23bb0: vstr s0, [r0, #8] */
    s4 = 0x1.cbdc8c0000000p+0f; /* 0x23bb4: vldr s4, [pc, #336] */
    s1 = 0x1.f9c9de0000000p+0f; /* 0x23bb8: vldr s1, [pc, #336] */
    s2 = 0x1.19e3e80000000p+0f; /* 0x23bbc: vldr s2, [pc, #336] */
    s3 = 0x1.97b9180000000p-1f; /* 0x23bc0: vldr s3, [pc, #336] */
    s0 = 0x1.c008760000000p-1f; /* 0x23bc4: vldr s0, [pc, #336] */
    s1 = s1 - (s16 * s4); /* 0x23bc8: vmls.f32 s1, s16, s4 */
    s4 = 0x1.04b1460000000p+0f; /* 0x23bcc: vldr s4, [pc, #332] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x23bd0: adds r0, #0x24 */
    s5 = 0x0.0p+0f; /* 0x23bd2: vldr s5, [pc, #276] */
    s6 = -0x1.04b1460000000p+0f; /* 0x23bd6: vldr s6, [pc, #328] */
    s2 = (s16 - s2); /* 0x23bda: vsub.f32 s2, s16, s2 */
    *(float *)(r0 + (0)) = s4; /* 0x23bde: vstr s4, [r0] */
    s0 = -s0 + (s16 * s3); /* 0x23be2: vnmls.f32 s0, s16, s3 */
    *(float *)(r0 + (4)) = s5; /* 0x23be6: vstr s5, [r0, #4] */
    r1 = r0 + (0xc); /* 0x23bea: add.w r1, r0, #0xc */
    *(float *)(r0 + (8)) = s6; /* 0x23bee: vstr s6, [r0, #8] */
    *(float *)(r1 + (0)) = s2; /* 0x23bf2: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x23bf6: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x23bfa: vstr s0, [r1, #8] */
    s0 = -0x1.e916880000000p+0f; /* 0x23bfe: vldr s0, [pc, #292] */
    s1 = -0x1.dab3680000000p+0f; /* 0x23c02: vldr s1, [pc, #292] */
    s2 = 0x1.f7dbf40000000p-1f; /* 0x23c06: vldr s2, [pc, #292] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x23c0a: adds r0, #0x30 */
    s3 = 0x1.dbf4880000000p-1f; /* 0x23c0c: vldr s3, [pc, #288] */
    r3 = r4 + (0x20); /* 0x23c10: add.w r3, r4, #0x20 */
    s4 = 0x1.d3c3620000000p-1f; /* 0x23c14: vldr s4, [pc, #284] */
    s5 = 0x1.f8fc500000000p-1f; /* 0x23c18: vldr s5, [pc, #284] */
    r2 = r0 + (0x24); /* 0x23c1c: add.w r2, r0, #0x24 */
    s6 = 0x1.c29c780000000p-1f; /* 0x23c20: vldr s6, [pc, #280] */
    *(float *)(r0 + (0)) = s2; /* 0x23c24: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x23c28: vstr s0, [r0, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x23c2c: vstr s3, [r0, #8] */
    *(float *)(r3 + (0)) = s0; /* 0x23c30: vstr s0, [r3] */
    *(float *)(r3 + (4)) = s4; /* 0x23c34: vstr s4, [r3, #4] */
    *(float *)(r2 + (0)) = s5; /* 0x23c38: vstr s5, [r2] */
    *(float *)(r2 + (4)) = s1; /* 0x23c3c: vstr s1, [r2, #4] */
    r12 = r3 + (0x8); /* 0x23c40: add.w r12, r3, #0x8 */
    s7 = 0x1.bb98c80000000p-1f; /* 0x23c44: vldr s7, [pc, #248] */
    *(float *)(r2 + (8)) = s6; /* 0x23c48: vstr s6, [r2, #8] */
    s8 = 0x1.6d7dc00000000p+0f; /* 0x23c4c: vldr s8, [pc, #244] */
    *(float *)(r12 + (0)) = s1; /* 0x23c50: vstr s1, [r12] */
    r1 = r0 + (0x48); /* 0x23c54: add.w r1, r0, #0x48 */
    s9 = -0x1.afe5ca0000000p+0f; /* 0x23c58: vldr s9, [pc, #236] */
    s10 = 0x1.3a85880000000p-1f; /* 0x23c5c: vldr s10, [pc, #236] */
    s11 = -0x1.ff7cee0000000p-1f; /* 0x23c60: vldr s11, [pc, #236] */
    s12 = 0x1.6a64c20000000p-2f; /* 0x23c64: vldr s12, [pc, #236] */
    *(float *)(r12 + (4)) = s7; /* 0x23c68: vstr s7, [r12, #4] */
    *(float *)(r1 + (0)) = s8; /* 0x23c6c: vstr s8, [r1] */
    r4 = r3 + (0x10); /* 0x23c70: add.w r4, r3, #0x10 */
    *(float *)(r1 + (4)) = s9; /* 0x23c74: vstr s9, [r1, #4] */
    *(float *)(r1 + (8)) = s10; /* 0x23c78: vstr s10, [r1, #8] */
    s7 = -0x1.e562500000000p+0f; /* 0x23c7c: vldr s7, [pc, #220] */
    s1 = 0x1.16fc200000000p-6f; /* 0x23c80: vldr s1, [pc, #220] */
    s2 = 0x1.3b9bbe0000000p-5f; /* 0x23c84: vldr s2, [pc, #208] */
    s3 = 0x1.cac4a20000000p-1f; /* 0x23c88: vldr s3, [pc, #216] */
    s0 = 0x1.20e8f80000000p-6f; /* 0x23c8c: vldr s0, [pc, #216] */
    flags_add(r0, 0x6c, &n, &z, &c, &v); r0 = r0 + (0x6c); /* 0x23c90: adds r0, #0x6c */
    *(float *)(r4 + (0)) = s11; /* 0x23c92: vstr s11, [r4] */
    s4 = 0x1.4067a20000000p-7f; /* 0x23c96: vldr s4, [pc, #212] */
    *(float *)(r4 + (4)) = s12; /* 0x23c9a: vstr s12, [r4, #4] */
    s5 = 0x1.fa932c0000000p-10f; /* 0x23c9e: vldr s5, [pc, #208] */
    s1 = -s1 + (s17 * s7); /* 0x23ca2: vnmls.f32 s1, s17, s7 */
    s6 = -0x1.01153c0000000p-7f; /* 0x23ca6: vldr s6, [pc, #204] */
    s0 = -s0 + (s17 * s3); /* 0x23caa: vnmls.f32 s0, s17, s3 */
    s2 = (s17 + s2); /* 0x23cae: vadd.f32 s2, s17, s2 */
    *(float *)(r0 + (0)) = s4; /* 0x23cb2: vstr s4, [r0] */
    *(float *)(r0 + (4)) = s5; /* 0x23cb6: vstr s5, [r0, #4] */
    r1 = r0 + (0xc); /* 0x23cba: add.w r1, r0, #0xc */
    *(float *)(r0 + (8)) = s6; /* 0x23cbe: vstr s6, [r0, #8] */
    *(float *)(r1 + (0)) = s2; /* 0x23cc2: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x23cc6: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x23cca: vstr s0, [r1, #8] */
    ; /* 0x23cce: vpop {d8} */
    return; /* 0x23cd2: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    float scratch[19];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23d78: push.w {r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r8 = r1; /* 0x23d7c: mov r8, r1 */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23d7e: ldr r1, [pc, #0x3fc] */
    r9 = r0; /* 0x23d80: mov r9, r0 */
    ; /* 0x23d82: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r3 = *(uint16_t *)(r2 + (0)); /* 0x23d88: ldrh r3, [r2] */
    s1 = 0x1.99999a0000000p-1f; /* 0x23d8a: vldr s1, [pc, #1012] */
    s0 = from_bits(r3); /* 0x23d8e: vmov s0, r3 */
    s2 = *(float *)(r1 + (0)); /* 0x23d92: vldr s2, [r1] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x23d96: ldr r0, [pc, #0x3ec] */
    r6 = 0x0; z = (r6 == 0); n = ((int32_t)r6 < 0); /* 0x23d98: movs r6, #0x0 */
    s0 = (float)to_bits(s0); /* 0x23d9a: vcvt.f32.u32 s0, s0 */
    r10 = (uintptr_t)on;
    s19 = 1.000000e+00f; /* 0x23da2: vmov.f32 s19, #1.000000e+00 */
    s0 = (s0 * s2); /* 0x23da6: vmul.f32 s0, s0, s2 */
    s18 = (s0 * s1); /* 0x23daa: vmul.f32 s18, s0, s1 */
    *(float *)(r0 + (8)) = s18; /* 0x23dae: vstr s18, [r0, #8] */
    r3 = *(uint16_t *)(r2 + (0x2)); /* 0x23db2: ldrh r3, [r2, #0x2] */
    s0 = from_bits(r3); /* 0x23db4: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x23db8: vcvt.f32.u32 s0, s0 */
    s19 = s19 - (s0 * s2); /* 0x23dbc: vmls.f32 s19, s0, s2 */
    *(float *)(r0 + (16)) = s19; /* 0x23dc0: vstr s19, [r0, #16] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x23dc4: ldrh r1, [r2, #0x4] */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 164); /* 0x23dc6: ldr r2, [pc, #0x3c0] */
    r1 = r2 + (((uint32_t)r1 << 2)); /* 0x23dc8: add.w r1, r2, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x23dcc: vldr s0, [r1] */
    *(float *)(r0 + (24)) = s0; /* 0x23dd0: vstr s0, [r0, #24] */
    s1 = *(float *)(r0 + (28)); /* 0x23dd4: vldr s1, [r0, #28] */
    s2 = 0x1.47ae140000000p-8f; /* 0x23dd8: vldr s2, [pc, #944] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23ddc: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23de0: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23e0e; } /* 0x23de4: beq 0x23e0e */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23de6: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23dea: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23e00; } /* 0x23dee: ble 0x23e00 */
    s17 = (s1 + s2); /* 0x23df0: vadd.f32 s17, s1, s2 */
    fn = (s17 < s0); fz = (s17 == s0); fv = (s17 != s17 || s0 != s0); fc = !fn; /* 0x23df4: vcmpe.f32 s17, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23df8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23e12; } /* 0x23dfc: ble 0x23e12 */
    goto L23e0e; /* 0x23dfe: b 0x23e0e */
L23e00: s17 = (s1 - s2); /* 0x23e00: vsub.f32 s17, s1, s2 */
    fn = (s17 < s0); fz = (s17 == s0); fv = (s17 != s17 || s0 != s0); fc = !fn; /* 0x23e04: vcmpe.f32 s17, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e08: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23e12; } /* 0x23e0c: bhs 0x23e12 */
L23e0e: s17 = s0; /* 0x23e0e: vmov.f32 s17, s0 */
L23e12: r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x23e12: ldr r0, [pc, #0x370] */
    flags_sub(r8, 0x0, &n, &z, &c, &v); /* 0x23e14: cmp.w r8, #0x0 */
    *(float *)(r0 + (28)) = s17; /* 0x23e18: vstr s17, [r0, #28] */
    ; /* 0x23e1c: ittt le */
    ; /* 0x23e20: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x23e24: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s8 = 0x1.19e3e80000000p+0f; /* 0x23e28: vldr s8, [pc, #868] */
    s10 = 0x1.cbdc8c0000000p+0f; /* 0x23e2c: vldr s10, [pc, #868] */
    s2 = 0x1.f9c9de0000000p+0f; /* 0x23e30: vldr s2, [pc, #868] */
    s9 = 0x1.97b9180000000p-1f; /* 0x23e34: vldr s9, [pc, #868] */
    s3 = 0x1.c008760000000p-1f; /* 0x23e38: vldr s3, [pc, #868] */
    s0 = 0x1.223fda0000000p+0f; /* 0x23e3c: vldr s0, [pc, #868] */
    s1 = 0x1.05cc980000000p+0f; /* 0x23e40: vldr s1, [pc, #868] */
    s13 = 0x1.b349ba0000000p+6f; /* 0x23e44: vldr s13, [pc, #868] */
    s4 = 0x1.c734380000000p-4f; /* 0x23e48: vldr s4, [pc, #868] */
    s20 = 0x1.e6e82a0000000p+0f; /* 0x23e4c: vldr s20, [pc, #868] */
    s12 = -0x1.abae180000000p+6f; /* 0x23e50: vldr s12, [pc, #868] */
    s11 = 0x1.cdd0520000000p-1f; /* 0x23e54: vldr s11, [pc, #868] */
    s14 = 0x1.3b9bbe0000000p-5f; /* 0x23e58: vldr s14, [pc, #868] */
    s5 = 0x1.16fc200000000p-6f; /* 0x23e5c: vldr s5, [pc, #868] */
    s16 = -0x1.e562500000000p+0f; /* 0x23e60: vldr s16, [pc, #868] */
    s6 = 0x1.20e8f80000000p-6f; /* 0x23e64: vldr s6, [pc, #868] */
    s15 = 0x1.cac4a20000000p-1f; /* 0x23e68: vldr s15, [pc, #868] */
    s4 = s4 - (s18 * s20); /* 0x23e6c: vmls.f32 s4, s18, s20 */
    s5 = -s5 + (s19 * s16); /* 0x23e70: vnmls.f32 s5, s19, s16 */
    s6 = -s6 + (s19 * s15); /* 0x23e74: vnmls.f32 s6, s19, s15 */
    r0 = (uintptr_t)((uint8_t *)state + 152); /* 0x23e78: ldr r0, [pc, #0x358] */
    r7 = (uintptr_t)((uint8_t *)state + 32); /* 0x23e7a: ldr r7, [pc, #0x35c] */
    *(float *)(sp + (0)) = s4; /* 0x23e7c: vstr s4, [sp] */
    s4 = (s19 + s14); /* 0x23e80: vadd.f32 s4, s19, s14 */
    *(float *)(sp + (44)) = s5; /* 0x23e84: vstr s5, [sp, #44] */
    *(float *)(sp + (40)) = s6; /* 0x23e88: vstr s6, [sp, #40] */
    *(float *)(sp + (48)) = s4; /* 0x23e8c: vstr s4, [sp, #48] */
    s4 = *(float *)(r0 + (0)); /* 0x23e90: vldr s4, [r0] */
    r2 = r0 + (0x24); /* 0x23e94: add.w r2, r0, #0x24 */
    *(float *)(sp + (36)) = s4; /* 0x23e98: vstr s4, [sp, #36] */
    s4 = *(float *)(r0 + (4)); /* 0x23e9c: vldr s4, [r0, #4] */
    r1 = r0 + (0x48); /* 0x23ea0: add.w r1, r0, #0x48 */
    *(float *)(sp + (32)) = s4; /* 0x23ea4: vstr s4, [sp, #32] */
    s4 = *(float *)(r0 + (8)); /* 0x23ea8: vldr s4, [r0, #8] */
    r12 = r7 + (0x8); /* 0x23eac: add.w r12, r7, #0x8 */
    *(float *)(sp + (28)) = s4; /* 0x23eb0: vstr s4, [sp, #28] */
    s4 = *(float *)(r7 + (0)); /* 0x23eb4: vldr s4, [r7] */
    r3 = r7 + (0x10); /* 0x23eb8: add.w r3, r7, #0x10 */
    *(float *)(sp + (24)) = s4; /* 0x23ebc: vstr s4, [sp, #24] */
    s4 = *(float *)(r7 + (4)); /* 0x23ec0: vldr s4, [r7, #4] */
    s2 = s2 - (s18 * s10); /* 0x23ec4: vmls.f32 s2, s18, s10 */
    *(float *)(sp + (20)) = s4; /* 0x23ec8: vstr s4, [sp, #20] */
    s4 = *(float *)(r2 + (0)); /* 0x23ecc: vldr s4, [r2] */
    s3 = -s3 + (s18 * s9); /* 0x23ed0: vnmls.f32 s3, s18, s9 */
    *(float *)(sp + (16)) = s4; /* 0x23ed4: vstr s4, [sp, #16] */
    s4 = *(float *)(r2 + (4)); /* 0x23ed8: vldr s4, [r2, #4] */
    r4 = r0 - (0x60); /* 0x23edc: sub.w r4, r0, #0x60 */
    *(float *)(sp + (12)) = s4; /* 0x23ee0: vstr s4, [sp, #12] */
    s4 = *(float *)(r2 + (8)); /* 0x23ee4: vldr s4, [r2, #8] */
    r5 = r0 - (0x30); /* 0x23ee8: sub.w r5, r0, #0x30 */
    *(float *)(sp + (8)) = s4; /* 0x23eec: vstr s4, [sp, #8] */
    s4 = s0; /* 0x23ef0: vmov.f32 s4, s0 */
    s30 = *(float *)(r12 + (0)); /* 0x23ef4: vldr s30, [r12] */
    s4 = s4 + (s18 * s13); /* 0x23ef8: vmla.f32 s4, s18, s13 */
    s29 = *(float *)(r12 + (4)); /* 0x23efc: vldr s29, [r12, #4] */
    s28 = *(float *)(r1 + (0)); /* 0x23f00: vldr s28, [r1] */
    s27 = *(float *)(r1 + (4)); /* 0x23f04: vldr s27, [r1, #4] */
    s23 = *(float *)(r1 + (8)); /* 0x23f08: vldr s23, [r1, #8] */
    s22 = *(float *)(r3 + (0)); /* 0x23f0c: vldr s22, [r3] */
    s21 = *(float *)(r3 + (4)); /* 0x23f10: vldr s21, [r3, #4] */
    *(float *)(sp + (4)) = s4; /* 0x23f14: vstr s4, [sp, #4] */
    s4 = s1; /* 0x23f18: vmov.f32 s4, s1 */
    s1 = -s1 + (s18 * s11); /* 0x23f1c: vnmls.f32 s1, s18, s11 */
    s4 = -s4 + (s18 * s12); /* 0x23f20: vnmls.f32 s4, s18, s12 */
    s0 = (s18 + s0); /* 0x23f24: vadd.f32 s0, s18, s0 */
    *(float *)(sp + (72)) = s4; /* 0x23f28: vstr s4, [sp, #72] */
    *(float *)(sp + (64)) = s1; /* 0x23f2c: vstr s1, [sp, #64] */
    *(float *)(sp + (56)) = s2; /* 0x23f30: vstr s2, [sp, #56] */
    *(float *)(sp + (52)) = s3; /* 0x23f34: vstr s3, [sp, #52] */
    *(float *)(sp + (68)) = s0; /* 0x23f38: vstr s0, [sp, #68] */
    s0 = (s18 - s8); /* 0x23f3c: vsub.f32 s0, s18, s8 */
    *(float *)(sp + (60)) = s0; /* 0x23f40: vstr s0, [sp, #60] */
L23f44: r0 = *(uint8_t *)(r10 + (0)); /* 0x23f44: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23f48: cmp r0, #0x0 */
    if (z) { goto L24498; } /* 0x23f4a: beq.w 0x24498 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x23f4e: ldr r2, [pc, #0x234] */
    r7 = r9 + (((uint32_t)r6 << 2)); /* 0x23f50: add.w r7, r9, r6, lsl #2 */
    s2 = *(float *)(r7 + (0)); /* 0x23f54: vldr s2, [r7] */
    s0 = *(float *)(r2 + (12)); /* 0x23f58: vldr s0, [r2, #12] */
    fn = (s0 < s18); fz = (s0 == s18); fv = (s0 != s0 || s18 != s18); fc = !fn; /* 0x23f5c: vcmp.f32 s0, s18 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f60: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23fca; } /* 0x23f64: beq 0x23fca */
    *(float *)(r2 + (12)) = s18; /* 0x23f66: vstr s18, [r2, #12] */
    s1 = *(float *)(sp + (4)); /* 0x23f6a: vldr s1, [sp, #4] */
    s0 = *(float *)(sp + (0)); /* 0x23f6e: vldr s0, [sp] */
    *(float *)(r4 + (0)) = s1; /* 0x23f72: vstr s1, [r4] */
    *(float *)(r4 + (4)) = s0; /* 0x23f76: vstr s0, [r4, #4] */
    s1 = *(float *)(sp + (72)); /* 0x23f7a: vldr s1, [sp, #72] */
    r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x23f7e: ldr r0, [pc, #0x25c] */
    *(float *)(r4 + (8)) = s1; /* 0x23f80: vstr s1, [r4, #8] */
    s1 = *(float *)(sp + (68)); /* 0x23f84: vldr s1, [sp, #68] */
    *(float *)(r0 + (0)) = s1; /* 0x23f88: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x23f8c: vstr s0, [r0, #4] */
    s0 = *(float *)(sp + (64)); /* 0x23f90: vldr s0, [sp, #64] */
    *(float *)(r0 + (8)) = s0; /* 0x23f94: vstr s0, [r0, #8] */
    s1 = 0x1.04b1460000000p+0f; /* 0x23f98: vldr s1, [pc, #580] */
    s3 = 0x0.0p+0f; /* 0x23f9c: vldr s3, [pc, #580] */
    s0 = -0x1.04b1460000000p+0f; /* 0x23fa0: vldr s0, [pc, #580] */
    *(float *)(r5 + (0)) = s1; /* 0x23fa4: vstr s1, [r5] */
    *(float *)(r5 + (4)) = s3; /* 0x23fa8: vstr s3, [r5, #4] */
    *(float *)(r5 + (8)) = s0; /* 0x23fac: vstr s0, [r5, #8] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x23fb0: adds r0, #0x30 */
    s0 = *(float *)(sp + (60)); /* 0x23fb2: vldr s0, [sp, #60] */
    *(float *)(r0 + (0)) = s0; /* 0x23fb6: vstr s0, [r0] */
    s0 = *(float *)(sp + (56)); /* 0x23fba: vldr s0, [sp, #56] */
    *(float *)(r0 + (4)) = s0; /* 0x23fbe: vstr s0, [r0, #4] */
    s0 = *(float *)(sp + (52)); /* 0x23fc2: vldr s0, [sp, #52] */
    *(float *)(r0 + (8)) = s0; /* 0x23fc6: vstr s0, [r0, #8] */
L23fca: s0 = *(float *)(r2 + (20)); /* 0x23fca: vldr s0, [r2, #20] */
    fn = (s0 < s19); fz = (s0 == s19); fv = (s0 != s0 || s19 != s19); fc = !fn; /* 0x23fce: vcmp.f32 s0, s19 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fd2: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24012; } /* 0x23fd6: beq 0x24012 */
    *(float *)(r2 + (20)) = s19; /* 0x23fd8: vstr s19, [r2, #20] */
    s0 = 0x1.4067a20000000p-7f; /* 0x23fdc: vldr s0, [pc, #524] */
    r0 = (uintptr_t)((uint8_t *)state + 260); /* 0x23fe0: ldr r0, [pc, #0x20c] */
    s1 = 0x1.fa932c0000000p-10f; /* 0x23fe2: vldr s1, [pc, #528] */
    s3 = -0x1.01153c0000000p-7f; /* 0x23fe6: vldr s3, [pc, #528] */
    *(float *)(r0 + (0)) = s0; /* 0x23fea: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23fee: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x23ff2: vstr s3, [r0, #8] */
    s0 = *(float *)(sp + (48)); /* 0x23ff6: vldr s0, [sp, #48] */
    r1 = r0 + (0xc); /* 0x23ffa: add.w r1, r0, #0xc */
    *(float *)(r1 + (0)) = s0; /* 0x23ffe: vstr s0, [r1] */
    s0 = *(float *)(sp + (44)); /* 0x24002: vldr s0, [sp, #44] */
    *(float *)(r1 + (4)) = s0; /* 0x24006: vstr s0, [r1, #4] */
    s0 = *(float *)(sp + (40)); /* 0x2400a: vldr s0, [sp, #40] */
    *(float *)(r1 + (8)) = s0; /* 0x2400e: vstr s0, [r1, #8] */
L24012: r0 = (uintptr_t)((uint8_t *)state + 80); /* 0x24012: ldr r0, [pc, #0x1e8] */
    s3 = 3.000000e+00f; /* 0x24014: vmov.f32 s3, #3.000000e+00 */
    s5 = 2.000000e+00f; /* 0x24018: vmov.f32 s5, #2.000000e+00 */
    r1 = r0 + (0xc); /* 0x2401c: add.w r1, r0, #0xc */
    r11 = r0 - (0xc); /* 0x24020: sub.w r11, r0, #0xc */
    r3 = r0 + (0x30); /* 0x24024: add.w r3, r0, #0x30 */
    r12 = r0 + (0x3c); /* 0x24028: add.w r12, r0, #0x3c */
    lr = r0 + (0x24); /* 0x2402c: add.w lr, r0, #0x24 */
    s12 = 0x1.0ac0840000000p+1f; /* 0x24030: vldr s12, [pc, #460] */
    s11 = 0x1.6d1eb80000000p+2f; /* 0x24034: vldr s11, [pc, #460] */
    s10 = 0x1.7d60420000000p+2f; /* 0x24038: vldr s10, [pc, #460] */
    s9 = 0x1.3b126e0000000p+2f; /* 0x2403c: vldr s9, [pc, #460] */
    s8 = -0x1.03f7ce0000000p+1f; /* 0x24040: vldr s8, [pc, #460] */
    s7 = 0x1.3851ec0000000p+3f; /* 0x24044: vldr s7, [pc, #460] */
    *(float *)(r0 + (0)) = s2; /* 0x24048: vstr s2, [r0] */
    s1 = *(float *)(r4 + (0)); /* 0x2404c: vldr s1, [r4] */
    s16 = *(float *)(r4 + (4)); /* 0x24050: vldr s16, [r4, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x24054: vldr s4, [r0, #4] */
    s1 = (s2 * s1); /* 0x24058: vmul.f32 s1, s2, s1 */
    s24 = *(float *)(r4 + (8)); /* 0x2405c: vldr s24, [r4, #8] */
    s20 = *(float *)(r0 + (8)); /* 0x24060: vldr s20, [r0, #8] */
    s0 = *(float *)(r11 + (4)); /* 0x24064: vldr s0, [r11, #4] */
    s1 = s1 + (s4 * s16); /* 0x24068: vmla.f32 s1, s4, s16 */
    s6 = *(float *)(r1 + (4)); /* 0x2406c: vldr s6, [r1, #4] */
    s14 = *(float *)(r1 + (8)); /* 0x24070: vldr s14, [r1, #8] */
    s15 = *(float *)(r11 + (8)); /* 0x24074: vldr s15, [r11, #8] */
    s13 = *(float *)(r11 + (0)); /* 0x24078: vldr s13, [r11] */
    s1 = s1 + (s20 * s24); /* 0x2407c: vmla.f32 s1, s20, s24 */
    s1 = s1 - (s6 * s0); /* 0x24080: vmls.f32 s1, s6, s0 */
    s1 = s1 - (s14 * s15); /* 0x24084: vmls.f32 s1, s14, s15 */
    s0 = (s1 / s13); /* 0x24088: vdiv.f32 s0, s1, s13 */
    *(float *)(r1 + (0)) = s0; /* 0x2408c: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s4; /* 0x24090: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x24094: vstr s2, [r0, #4] */
    *(float *)(r1 + (8)) = s6; /* 0x24098: vstr s6, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x2409c: vstr s0, [r1, #4] */
    *(float *)(r3 + (0)) = s0; /* 0x240a0: vstr s0, [r3] */
    s1 = *(float *)(r5 + (0)); /* 0x240a4: vldr s1, [r5] */
    s16 = *(float *)(r5 + (4)); /* 0x240a8: vldr s16, [r5, #4] */
    s4 = *(float *)(r3 + (4)); /* 0x240ac: vldr s4, [r3, #4] */
    s1 = (s0 * s1); /* 0x240b0: vmul.f32 s1, s0, s1 */
    s24 = *(float *)(r5 + (8)); /* 0x240b4: vldr s24, [r5, #8] */
    s20 = *(float *)(r3 + (8)); /* 0x240b8: vldr s20, [r3, #8] */
    s13 = *(float *)(lr + (4)); /* 0x240bc: vldr s13, [lr, #4] */
    s1 = s1 + (s4 * s16); /* 0x240c0: vmla.f32 s1, s4, s16 */
    s2 = *(float *)(r12 + (4)); /* 0x240c4: vldr s2, [r12, #4] */
    s14 = *(float *)(r12 + (8)); /* 0x240c8: vldr s14, [r12, #8] */
    s15 = *(float *)(lr + (8)); /* 0x240cc: vldr s15, [lr, #8] */
    s6 = *(float *)(lr + (0)); /* 0x240d0: vldr s6, [lr] */
    s1 = s1 + (s20 * s24); /* 0x240d4: vmla.f32 s1, s20, s24 */
    s1 = s1 - (s2 * s13); /* 0x240d8: vmls.f32 s1, s2, s13 */
    s1 = s1 - (s14 * s15); /* 0x240dc: vmls.f32 s1, s14, s15 */
    s20 = (s1 / s6); /* 0x240e0: vdiv.f32 s20, s1, s6 */
    *(float *)(r12 + (0)) = s20; /* 0x240e4: vstr s20, [r12] */
    *(float *)(r3 + (8)) = s4; /* 0x240e8: vstr s4, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x240ec: vstr s0, [r3, #4] */
    *(float *)(r12 + (8)) = s2; /* 0x240f0: vstr s2, [r12, #8] */
    *(float *)(r12 + (4)) = s20; /* 0x240f4: vstr s20, [r12, #4] */
    *(float *)(r2 + (0)) = s20; /* 0x240f8: vstr s20, [r2] */
    s2 = *(float *)(r2 + (4)); /* 0x240fc: vldr s2, [r2, #4] */
    s0 = (s20 - s2); /* 0x24100: vsub.f32 s0, s20, s2 */
    fn = (s2 < 0.0f); fz = (s2 == 0.0f); fv = (s2 != s2 || 0.0f != 0.0f); fc = !fn; /* 0x24104: vcmpe.f32 s2, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24108: vmrs APSR_nzcv, fpscr */
    s4 = (s0 / s3); /* 0x2410c: vdiv.f32 s4, s0, s3 */
    s1 = s2; /* 0x24110: vmov.f32 s1, s2 */
    s0 = s2; /* 0x24114: vmov.f32 s0, s2 */
    s1 = s1 + (s4 * s5); /* 0x24118: vmla.f32 s1, s4, s5 */
    s0 = s0 + (s4 * s3); /* 0x2411c: vmla.f32 s0, s4, s3 */
    s3 = (s2 + s4); /* 0x24120: vadd.f32 s3, s2, s4 */
    ; /* 0x24124: ite lo */
    if (!c) { s4 = -(s2); } /* 0x24126: vneglo.f32 s4, s2 */
    if (c) { s4 = s2; } /* 0x2412a: vmovhs.f32 s4, s2 */
    s14 = (s4 * s4); /* 0x2412e: vmul.f32 s14, s4, s4 */
    s16 = 0x0.0p+0f; /* 0x24132: vldr s16, [pc, #176] */
    s6 = -1.000000e+00f; /* 0x24136: vmov.f32 s6, #-1.000000e+00 */
    s5 = 1.000000e+00f; /* 0x2413a: vmov.f32 s5, #1.000000e+00 */
    s13 = (s14 * s4); /* 0x2413e: vmul.f32 s13, s14, s4 */
    fn = (s16 < s2); fz = (s16 == s2); fv = (s16 != s16 || s2 != s2); fc = !fn; /* 0x24142: vcmpe.f32 s16, s2 */
    s15 = (s12 * s13); /* 0x24146: vmul.f32 s15, s12, s13 */
    s13 = s13 + (s9 * s14); /* 0x2414a: vmla.f32 s13, s9, s14 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2414e: vmrs APSR_nzcv, fpscr */
    s15 = s15 + (s11 * s14); /* 0x24152: vmla.f32 s15, s11, s14 */
    s14 = s3; /* 0x24156: vmov.f32 s14, s3 */
    s2 = (!z && n == v) ? s6 : s5; /* 0x2415a: vselgt.f32 s2, s6, s5 */
    fn = (s14 < 0.0f); fz = (s14 == 0.0f); fv = (s14 != s14 || 0.0f != 0.0f); fc = !fn; /* 0x2415e: vcmpe.f32 s14, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24162: vmrs APSR_nzcv, fpscr */
    s15 = s15 + (s10 * s4); /* 0x24166: vmla.f32 s15, s10, s4 */
    s13 = s13 + (s8 * s4); /* 0x2416a: vmla.f32 s13, s8, s4 */
    s2 = (s15 * s2); /* 0x2416e: vmul.f32 s2, s15, s2 */
    s4 = (s13 + s7); /* 0x24172: vadd.f32 s4, s13, s7 */
    s24 = (s2 / s4); /* 0x24176: vdiv.f32 s24, s2, s4 */
    goto L24218; /* 0x2417a: b 0x24218 */
L24218: ; /* 0x24218: ite lo */
    if (!c) { s2 = -(s3); } /* 0x2421a: vneglo.f32 s2, s3 */
    if (c) { s2 = s3; } /* 0x2421e: vmovhs.f32 s2, s3 */
    s13 = (s2 * s2); /* 0x24222: vmul.f32 s13, s2, s2 */
    fn = (s16 < s3); fz = (s16 == s3); fv = (s16 != s16 || s3 != s3); fc = !fn; /* 0x24226: vcmpe.f32 s16, s3 */
    s4 = (s13 * s2); /* 0x2422a: vmul.f32 s4, s13, s2 */
    s14 = (s12 * s4); /* 0x2422e: vmul.f32 s14, s12, s4 */
    s4 = s4 + (s9 * s13); /* 0x24232: vmla.f32 s4, s9, s13 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24236: vmrs APSR_nzcv, fpscr */
    s14 = s14 + (s11 * s13); /* 0x2423a: vmla.f32 s14, s11, s13 */
    s13 = s1; /* 0x2423e: vmov.f32 s13, s1 */
    s3 = (!z && n == v) ? s6 : s5; /* 0x24242: vselgt.f32 s3, s6, s5 */
    fn = (s13 < 0.0f); fz = (s13 == 0.0f); fv = (s13 != s13 || 0.0f != 0.0f); fc = !fn; /* 0x24246: vcmpe.f32 s13, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2424a: vmrs APSR_nzcv, fpscr */
    s14 = s14 + (s10 * s2); /* 0x2424e: vmla.f32 s14, s10, s2 */
    s4 = s4 + (s8 * s2); /* 0x24252: vmla.f32 s4, s8, s2 */
    s2 = (s14 * s3); /* 0x24256: vmul.f32 s2, s14, s3 */
    s3 = (s4 + s7); /* 0x2425a: vadd.f32 s3, s4, s7 */
    s25 = (s2 / s3); /* 0x2425e: vdiv.f32 s25, s2, s3 */
    ; /* 0x24262: ite lo */
    if (!c) { s2 = -(s1); } /* 0x24264: vneglo.f32 s2, s1 */
    if (c) { s2 = s1; } /* 0x24268: vmovhs.f32 s2, s1 */
    s4 = (s2 * s2); /* 0x2426c: vmul.f32 s4, s2, s2 */
    fn = (s16 < s1); fz = (s16 == s1); fv = (s16 != s16 || s1 != s1); fc = !fn; /* 0x24270: vcmpe.f32 s16, s1 */
    s3 = (s4 * s2); /* 0x24274: vmul.f32 s3, s4, s2 */
    s13 = (s12 * s3); /* 0x24278: vmul.f32 s13, s12, s3 */
    s3 = s3 + (s9 * s4); /* 0x2427c: vmla.f32 s3, s9, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24280: vmrs APSR_nzcv, fpscr */
    s13 = s13 + (s11 * s4); /* 0x24284: vmla.f32 s13, s11, s4 */
    s4 = s0; /* 0x24288: vmov.f32 s4, s0 */
    s1 = (!z && n == v) ? s6 : s5; /* 0x2428c: vselgt.f32 s1, s6, s5 */
    fn = (s4 < 0.0f); fz = (s4 == 0.0f); fv = (s4 != s4 || 0.0f != 0.0f); fc = !fn; /* 0x24290: vcmpe.f32 s4, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24294: vmrs APSR_nzcv, fpscr */
    s13 = s13 + (s10 * s2); /* 0x24298: vmla.f32 s13, s10, s2 */
    s3 = s3 + (s8 * s2); /* 0x2429c: vmla.f32 s3, s8, s2 */
    s1 = (s13 * s1); /* 0x242a0: vmul.f32 s1, s13, s1 */
    s2 = (s3 + s7); /* 0x242a4: vadd.f32 s2, s3, s7 */
    s26 = (s1 / s2); /* 0x242a8: vdiv.f32 s26, s1, s2 */
    ; /* 0x242ac: ite lo */
    if (!c) { s1 = -(s0); } /* 0x242ae: vneglo.f32 s1, s0 */
    if (c) { s1 = s0; } /* 0x242b2: vmovhs.f32 s1, s0 */
    s3 = (s1 * s1); /* 0x242b6: vmul.f32 s3, s1, s1 */
    fn = (s16 < s0); fz = (s16 == s0); fv = (s16 != s16 || s0 != s0); fc = !fn; /* 0x242ba: vcmpe.f32 s16, s0 */
    r1 = (uintptr_t)((uint8_t *)state + 308); /* 0x242be: ldr r1, [pc, #0x1ec] */
    r2 = 0x90; /* 0x242c0: mov.w r2, #0x90 */
    s2 = (s3 * s1); /* 0x242c4: vmul.f32 s2, s3, s1 */
    r11 = r1; /* 0x242c8: mov r11, r1 */
    r0 = r11 + (0x10); /* 0x242ca: add.w r0, r11, #0x10 */
    s4 = (s12 * s2); /* 0x242ce: vmul.f32 s4, s12, s2 */
    s2 = s2 + (s9 * s3); /* 0x242d2: vmla.f32 s2, s9, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x242d6: vmrs APSR_nzcv, fpscr */
    s4 = s4 + (s11 * s3); /* 0x242da: vmla.f32 s4, s11, s3 */
    s2 = s2 + (s8 * s1); /* 0x242de: vmla.f32 s2, s8, s1 */
    s0 = (!z && n == v) ? s6 : s5; /* 0x242e2: vselgt.f32 s0, s6, s5 */
    s4 = s4 + (s10 * s1); /* 0x242e6: vmla.f32 s4, s10, s1 */
    s1 = (s2 + s7); /* 0x242ea: vadd.f32 s1, s2, s7 */
    s0 = (s4 * s0); /* 0x242ee: vmul.f32 s0, s4, s0 */
    s31 = (s0 / s1); /* 0x242f2: vdiv.f32 s31, s0, s1 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x242f6: bl 0x238b2 */
    *(float *)(r11 + (12)) = s24; /* 0x242fa: vstr s24, [r11, #12] */
    *(float *)(r11 + (8)) = s25; /* 0x242fe: vstr s25, [r11, #8] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 4); /* 0x24302: ldr r3, [pc, #0x1ac] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x24304: movs r0, #0x27 */
    *(float *)(r11 + (4)) = s26; /* 0x24306: vstr s26, [r11, #4] */
    *(float *)(r11 + (0)) = s31; /* 0x2430a: vstr s31, [r11] */
    ; /* 0x2430e: nop  */
L24310: r2 = r3 + (((uint32_t)r0 << 2)); /* 0x24310: add.w r2, r3, r0, lsl #2 */
    r1 = r11 + (((uint32_t)r0 << 2)); /* 0x24314: add.w r1, r11, r0, lsl #2 */
    s2 = *(float *)(r2 + (0)); /* 0x24318: vldr s2, [r2] */
    s3 = *(float *)(r1 + (0)); /* 0x2431c: vldr s3, [r1] */
    s0 = *(float *)(r2 + (-4)); /* 0x24320: vldr s0, [r2, #-4] */
    s1 = *(float *)(r1 + (-4)); /* 0x24324: vldr s1, [r1, #-4] */
    s16 = s16 + (s2 * s3); /* 0x24328: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x2432c: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x2432e: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x24332: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L24310; } /* 0x24336: bgt 0x24310 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x24338: ldr r0, [pc, #0x17c] */
    r1 = (uintptr_t)((uint8_t *)state + 164); /* 0x2433a: ldr r1, [pc, #0x178] */
    *(float *)(r0 + (4)) = s20; /* 0x2433c: vstr s20, [r0, #4] */
    *(float *)(r1 + (0)) = s16; /* 0x24340: vstr s16, [r1] */
    s0 = *(float *)(sp + (36)); /* 0x24344: vldr s0, [sp, #36] */
    s2 = *(float *)(r1 + (4)); /* 0x24348: vldr s2, [r1, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x2434c: vldr s4, [r1, #8] */
    s1 = (s16 * s0); /* 0x24350: vmul.f32 s1, s16, s0 */
    s0 = *(float *)(sp + (32)); /* 0x24354: vldr s0, [sp, #32] */
    s3 = *(float *)(sp + (28)); /* 0x24358: vldr s3, [sp, #28] */
    r2 = r1 + (0xc); /* 0x2435c: add.w r2, r1, #0xc */
    s1 = s1 + (s2 * s0); /* 0x24360: vmla.f32 s1, s2, s0 */
    s0 = *(float *)(r2 + (4)); /* 0x24364: vldr s0, [r2, #4] */
    r0 = r1 + (0x24); /* 0x24368: add.w r0, r1, #0x24 */
    s1 = s1 + (s4 * s3); /* 0x2436c: vmla.f32 s1, s4, s3 */
    s3 = *(float *)(sp + (24)); /* 0x24370: vldr s3, [sp, #24] */
    s4 = *(float *)(r2 + (8)); /* 0x24374: vldr s4, [r2, #8] */
    s1 = s1 - (s0 * s3); /* 0x24378: vmls.f32 s1, s0, s3 */
    s3 = *(float *)(sp + (20)); /* 0x2437c: vldr s3, [sp, #20] */
    s1 = s1 - (s4 * s3); /* 0x24380: vmls.f32 s1, s4, s3 */
    *(float *)(r2 + (0)) = s1; /* 0x24384: vstr s1, [r2] */
    *(float *)(r1 + (8)) = s2; /* 0x24388: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s16; /* 0x2438c: vstr s16, [r1, #4] */
    *(float *)(r2 + (8)) = s0; /* 0x24390: vstr s0, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x24394: vstr s1, [r2, #4] */
    *(float *)(r0 + (0)) = s1; /* 0x24398: vstr s1, [r0] */
    s0 = *(float *)(sp + (16)); /* 0x2439c: vldr s0, [sp, #16] */
    s3 = *(float *)(r0 + (4)); /* 0x243a0: vldr s3, [r0, #4] */
    s2 = *(float *)(sp + (12)); /* 0x243a4: vldr s2, [sp, #12] */
    s0 = (s1 * s0); /* 0x243a8: vmul.f32 s0, s1, s0 */
    s5 = *(float *)(r0 + (8)); /* 0x243ac: vldr s5, [r0, #8] */
    s4 = *(float *)(sp + (8)); /* 0x243b0: vldr s4, [sp, #8] */
    r2 = r0 + (0xc); /* 0x243b4: add.w r2, r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x243b8: vmla.f32 s0, s3, s2 */
    s2 = *(float *)(r2 + (4)); /* 0x243bc: vldr s2, [r2, #4] */
    r1 = r0 + (0x24); /* 0x243c0: add.w r1, r0, #0x24 */
    s0 = s0 + (s5 * s4); /* 0x243c4: vmla.f32 s0, s5, s4 */
    s4 = *(float *)(r2 + (8)); /* 0x243c8: vldr s4, [r2, #8] */
    s0 = s0 - (s2 * s30); /* 0x243cc: vmls.f32 s0, s2, s30 */
    s0 = s0 - (s4 * s29); /* 0x243d0: vmls.f32 s0, s4, s29 */
    *(float *)(r2 + (0)) = s0; /* 0x243d4: vstr s0, [r2] */
    *(float *)(r0 + (8)) = s3; /* 0x243d8: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x243dc: vstr s1, [r0, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x243e0: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x243e4: vstr s0, [r2, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x243e8: vstr s0, [r1] */
    s1 = (s0 * s28); /* 0x243ec: vmul.f32 s1, s0, s28 */
    s3 = *(float *)(r1 + (4)); /* 0x243f0: vldr s3, [r1, #4] */
    s2 = *(float *)(r1 + (8)); /* 0x243f4: vldr s2, [r1, #8] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x243f8: adds r0, #0x30 */
    s1 = s1 + (s3 * s27); /* 0x243fa: vmla.f32 s1, s3, s27 */
    s4 = *(float *)(r0 + (8)); /* 0x243fe: vldr s4, [r0, #8] */
    s1 = s1 + (s2 * s23); /* 0x24402: vmla.f32 s1, s2, s23 */
    s2 = *(float *)(r0 + (4)); /* 0x24406: vldr s2, [r0, #4] */
    s1 = s1 - (s2 * s22); /* 0x2440a: vmls.f32 s1, s2, s22 */
    s1 = s1 - (s4 * s21); /* 0x2440e: vmls.f32 s1, s4, s21 */
    *(float *)(r0 + (0)) = s1; /* 0x24412: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x24416: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x2441a: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x2441e: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x24422: vstr s1, [r0, #4] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x24426: adds r0, #0x24 */
    r1 = r0 - (0x18); /* 0x24428: sub.w r1, r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x2442c: vstr s1, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x24430: vldr s0, [r1] */
    s2 = *(float *)(r1 + (4)); /* 0x24434: vldr s2, [r1, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x24438: vldr s4, [r0, #4] */
    s0 = (s1 * s0); /* 0x2443c: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r1 + (8)); /* 0x24440: vldr s3, [r1, #8] */
    r2 = r0 - (0xc); /* 0x24444: sub.w r2, r0, #0xc */
    r1 = r0 + (0xc); /* 0x24448: add.w r1, r0, #0xc */
    s0 = s0 + (s4 * s2); /* 0x2444c: vmla.f32 s0, s4, s2 */
    s2 = *(float *)(r0 + (8)); /* 0x24450: vldr s2, [r0, #8] */
    s0 = s0 + (s2 * s3); /* 0x24454: vmla.f32 s0, s2, s3 */
    s2 = *(float *)(r2 + (4)); /* 0x24458: vldr s2, [r2, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x2445c: vldr s3, [r1, #4] */
    s5 = *(float *)(r2 + (8)); /* 0x24460: vldr s5, [r2, #8] */
    s0 = s0 - (s3 * s2); /* 0x24464: vmls.f32 s0, s3, s2 */
    s2 = *(float *)(r1 + (8)); /* 0x24468: vldr s2, [r1, #8] */
    s0 = s0 - (s2 * s5); /* 0x2446c: vmls.f32 s0, s2, s5 */
    s5 = *(float *)(r2 + (0)); /* 0x24470: vldr s5, [r2] */
    s2 = (s0 / s5); /* 0x24474: vdiv.f32 s2, s0, s5 */
    *(float *)(r1 + (0)) = s2; /* 0x24478: vstr s2, [r1] */
    *(float *)(r0 + (8)) = s4; /* 0x2447c: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x24480: vstr s1, [r0, #4] */
    s0 = (s2 * s17); /* 0x24484: vmul.f32 s0, s2, s17 */
    *(float *)(r1 + (8)) = s3; /* 0x24488: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x2448c: vstr s2, [r1, #4] */
    *(float *)(r7 + (0)) = s0; /* 0x24490: vstr s0, [r7] */
    *(float *)(r7 + (4)) = s0; /* 0x24494: vstr s0, [r7, #4] */
L24498: flags_add(r6, 0x2, &n, &z, &c, &v); r6 = r6 + (0x2); /* 0x24498: adds r6, r6, #0x2 */
    flags_sub(r6, r8, &n, &z, &c, &v); /* 0x2449a: cmp r6, r8 */
    if (n != v) { goto L23f44; } /* 0x2449c: blt.w 0x23f44 */
    ; /* 0x244a2: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x244a6: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
