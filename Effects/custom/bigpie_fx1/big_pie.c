/* C transcription of BigPie. Stock FX1 SHA-256: 039ce73d2cf55fcc3c5aabc90dc6d9d83be82a385526f043b03da922cdb7efdc */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[136];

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
    -0x1.205bc00000000p-10f, 0x1.ced2840000000p+33f, 0x1.95a4000000000p-135f, -0x1.ffe2ce0000000p-1f,
    -0x1.9ae0900000000p+0f, 0x1.4607e60000000p-1f, 0x1.21ab4c0000000p-6f, 0x1.23b7960000000p-6f,
    0x1.2a0a960000000p-6f, 0x1.34d2700000000p-6f, 0x1.4449dc0000000p-6f, 0x1.58afc40000000p-6f,
    0x1.7243140000000p-6f, 0x1.9142b40000000p-6f, 0x1.b5fa220000000p-6f, 0x1.e0b0b00000000p-6f,
    0x1.08d6d40000000p-5f, 0x1.24a2760000000p-5f, 0x1.43e5320000000p-5f, 0x1.66c6de0000000p-5f,
    0x1.8d77b80000000p-5f, 0x1.b821b00000000p-5f, 0x1.e6f71a0000000p-5f, 0x1.0d130e0000000p-4f,
    0x1.28f29e0000000p-4f, 0x1.47325a0000000p-4f, 0x1.67ee920000000p-4f, 0x1.8b428a0000000p-4f,
    0x1.b14a900000000p-4f, 0x1.da22f60000000p-4f, 0x1.02f61e0000000p-3f, 0x1.1a60d40000000p-3f,
    0x1.3362ea0000000p-3f, 0x1.4e0c180000000p-3f, 0x1.6a6ca00000000p-3f, 0x1.8895d00000000p-3f,
    0x1.a898f60000000p-3f, 0x1.ca875e0000000p-3f, 0x1.ee73e60000000p-3f, 0x1.0a38760000000p-2f,
    0x1.1e48a60000000p-2f, 0x1.3373f40000000p-2f, 0x1.49c4540000000p-2f, 0x1.6144020000000p-2f,
    0x1.79fd360000000p-2f, 0x1.93fa2a0000000p-2f, 0x1.af459e0000000p-2f, 0x1.cbea920000000p-2f,
    0x1.e9f40a0000000p-2f, 0x1.04b6620000000p-1f, 0x1.15306a0000000p-1f, 0x1.266dbe0000000p-1f,
    0x1.3874640000000p-1f, 0x1.4b4a440000000p-1f, 0x1.5ef5660000000p-1f, 0x1.737c360000000p-1f,
    0x1.88e4b80000000p-1f, 0x1.9f35a00000000p-1f, 0x1.b675580000000p-1f, 0x1.ceaa4c0000000p-1f,
    0x1.e7db4c0000000p-1f, 0x1.0107960000000p+0f, 0x1.0ea66e0000000p+0f, 0x1.1ccd960000000p+0f,
    0x1.2b809a0000000p+0f, 0x1.3ac3220000000p+0f, 0x1.4a98dc0000000p+0f, 0x1.5b05540000000p+0f,
    0x1.6c0c620000000p+0f, 0x1.7db1da0000000p+0f, 0x1.0d434a0000000p-4f, -0x1.75d13e0000000p-9f,
    -0x1.2854480000000p-5f, 0x1.4112ba0000000p-4f, -0x1.d2e5140000000p-6f, -0x1.816ace0000000p-6f,
    0x1.74e22a0000000p-4f, -0x1.bb85e80000000p-5f, -0x1.645a1c0000000p-7f, 0x1.a8b08e0000000p-4f,
    -0x1.46cdb00000000p-4f, 0x1.d10b200000000p-10f, 0x1.dc7ffe0000000p-4f, -0x1.afd75e0000000p-4f,
    0x1.d894820000000p-7f, 0x1.0827b60000000p-3f, -0x1.0c710c0000000p-3f, 0x1.bb88000000000p-6f,
    0x1.220f700000000p-3f, -0x1.40f5e40000000p-3f, 0x1.4562e00000000p-5f, 0x1.3bf7280000000p-3f,
    -0x1.757b420000000p-3f, 0x1.ad01c00000000p-5f, 0x1.55de580000000p-3f, -0x1.aa001a0000000p-3f,
    0x1.0a4f440000000p-4f, 0x1.6fc6100000000p-3f, -0x1.de85760000000p-3f, 0x1.3e1eb40000000p-4f,
    0x1.89adc80000000p-3f, -0x1.0985280000000p-2f, 0x1.71ee240000000p-4f, 0x1.a395820000000p-3f,
    -0x1.23c7d60000000p-2f, 0x1.a5bd940000000p-4f, 0x1.bd7d3a0000000p-3f, -0x1.3e0a420000000p-2f,
    0x1.d98d040000000p-4f, 0x1.d7646a0000000p-3f, -0x1.584cf00000000p-2f, 0x1.06adb40000000p-3f,
    0x1.f14c220000000p-3f, -0x1.728f5c0000000p-2f, 0x1.20956c0000000p-3f, 0x1.0599ee0000000p-2f,
    -0x1.8cd20a0000000p-2f, 0x1.3a7d240000000p-3f, 0x1.128dca0000000p-2f, -0x1.a714760000000p-2f,
    0x1.5464dc0000000p-3f, 0x1.1f81620000000p-2f, -0x1.c157260000000p-2f, 0x1.6e4c940000000p-3f,
    0x1.2c753e0000000p-2f, -0x1.db99920000000p-2f, 0x1.8833c60000000p-3f, 0x1.39691a0000000p-2f,
    -0x1.f5dc400000000p-2f, 0x1.a21b7e0000000p-3f, 0x1.465cf60000000p-2f, -0x1.080f560000000p-1f,
    0x1.bc03360000000p-3f, 0x1.5350d20000000p-2f, -0x1.1530ae0000000p-1f, 0x1.d5eaee0000000p-3f,
    0x1.60446c0000000p-2f, -0x1.2251e40000000p-1f, 0x1.efd2a60000000p-3f, 0x1.6d38480000000p-2f,
    -0x1.2f733a0000000p-1f, 0x1.04dcec0000000p-2f, 0x1.7a2c240000000p-2f, -0x1.3c94700000000p-1f,
    0x1.11d0c80000000p-2f, 0x1.8720000000000p-2f, -0x1.49b5c80000000p-1f, 0x1.1ec4a40000000p-2f,
    0x1.9413dc0000000p-2f, -0x1.56d6fe0000000p-1f, 0x1.2bb8800000000p-2f, 0x1.a107740000000p-2f,
    -0x1.63f8560000000p-1f, 0x1.38ac180000000p-2f, 0x1.adfb500000000p-2f, -0x1.71198a0000000p-1f,
    0x1.459ff40000000p-2f, 0x1.baef2c0000000p-2f, -0x1.7e3ae20000000p-1f, 0x1.5293d20000000p-2f,
    0x1.c7e3080000000p-2f, -0x1.8b5c180000000p-1f, 0x1.5f87ae0000000p-2f, 0x1.d4d6a20000000p-2f,
    -0x1.987d700000000p-1f, 0x1.6c7b8a0000000p-2f, 0x1.e1ca7e0000000p-2f, -0x1.a59ea60000000p-1f,
    0x1.796f220000000p-2f, 0x1.eebe5a0000000p-2f, -0x1.b2bffc0000000p-1f, 0x1.8662fe0000000p-2f,
    0x1.fbb2360000000p-2f, -0x1.bfe1320000000p-1f, 0x1.9356da0000000p-2f, 0x1.0453080000000p-1f,
    -0x1.cd028a0000000p-1f, 0x1.a04ab60000000p-2f, 0x1.0accd60000000p-1f, -0x1.da23c00000000p-1f,
    0x1.ad3e920000000p-2f, 0x1.1146c40000000p-1f, -0x1.e745180000000p-1f, 0x1.ba322a0000000p-2f,
    0x1.17c0b20000000p-1f, -0x1.f4664e0000000p-1f, 0x1.c726060000000p-2f, 0x1.1e3aa00000000p-1f,
    -0x1.00c3d20000000p+0f, 0x1.d419e40000000p-2f, 0x1.24b48e0000000p-1f, -0x1.07546e0000000p+0f,
    0x1.e10dc00000000p-2f, 0x1.2b2e5a0000000p-1f, -0x1.0de5180000000p+0f, 0x1.ee01580000000p-2f,
    0x1.31a8480000000p-1f, -0x1.1475b40000000p+0f, 0x1.faf5340000000p-2f, 0x1.3822360000000p-1f,
    -0x1.1b06600000000p+0f, 0x1.03f4880000000p-1f, 0x1.3e9c240000000p-1f, -0x1.2196fa0000000p+0f,
    0x1.0a6e760000000p-1f, 0x1.4515f00000000p-1f, -0x1.2827a60000000p+0f, 0x1.10e8640000000p-1f,
    0x1.4b8fde0000000p-1f, -0x1.2eb8420000000p+0f, 0x1.1762300000000p-1f, 0x1.5209cc0000000p-1f,
    -0x1.3548ec0000000p+0f, 0x1.1ddc1e0000000p-1f, 0x1.5883ba0000000p-1f, -0x1.3bd9880000000p+0f,
    0x1.24560c0000000p-1f, 0x1.5efda80000000p-1f, -0x1.426a340000000p+0f, 0x1.2acffa0000000p-1f,
    0x1.6577740000000p-1f, -0x1.48face0000000p+0f, 0x1.3149e80000000p-1f, 0x1.6bf1620000000p-1f,
    -0x1.4f8b7a0000000p+0f, 0x1.37c3b40000000p-1f, 0x1.726b500000000p-1f, -0x1.561c160000000p+0f,
    0x1.3e3da20000000p-1f, 0x1.78e53e0000000p-1f, -0x1.5cacc00000000p+0f, 0x1.44b7900000000p-1f,
    0x1.7f5f2c0000000p-1f, -0x1.633d5c0000000p+0f, 0x1.4b317e0000000p-1f, 0x1.85d8fa0000000p-1f,
    -0x1.69ce080000000p+0f, 0x1.51ab4c0000000p-1f, 0x1.8c52e80000000p-1f, -0x1.705ea20000000p+0f,
    0x1.58253a0000000p-1f, 0x1.92ccd60000000p-1f, -0x1.76ef4e0000000p+0f, 0x1.5e9f280000000p-1f,
    0x1.9946c40000000p-1f, -0x1.7d7fe80000000p+0f, 0x1.6519160000000p-1f, 0x1.9fc0900000000p-1f,
    -0x1.8410940000000p+0f, 0x1.6b93040000000p-1f, 0x1.a63a7e0000000p-1f, -0x1.8aa1300000000p+0f,
    0x1.720cd00000000p-1f, 0x1.acb46c0000000p-1f, -0x1.9131dc0000000p+0f, 0x1.7886be0000000p-1f,
    0x1.b32e5a0000000p-1f, -0x1.97c2760000000p+0f, 0x1.7f00ac0000000p-1f, 0x1.b9a8480000000p-1f,
    -0x1.9e53220000000p+0f, 0x1.857a9a0000000p-1f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r3 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23a84: push {r4, lr} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x23a86: ldr r0, [pc, #0xe8] */
    r2 = 0x0; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x23a88: movs r2, #0x0 */
    r1 = (uintptr_t)((uint8_t *)state + 64); /* 0x23a8a: ldr r1, [pc, #0xe8] */
    ; /* 0x23a8c: vpush {d8} */
    s16 = 0x0.0p+0f; /* 0x23a90: vldr s16, [pc, #216] */
    *(float *)(r0 + (20)) = s16; /* 0x23a94: vstr s16, [r0, #20] */
    *(float *)(r0 + (16)) = s16; /* 0x23a98: vstr s16, [r0, #16] */
    *(float *)(r0 + (28)) = s16; /* 0x23a9c: vstr s16, [r0, #28] */
    *(float *)(r0 + (24)) = s16; /* 0x23aa0: vstr s16, [r0, #24] */
    *(float *)(r0 + (36)) = s16; /* 0x23aa4: vstr s16, [r0, #36] */
    *(float *)(r0 + (32)) = s16; /* 0x23aa8: vstr s16, [r0, #32] */
    *(float *)(r0 + (0)) = s16; /* 0x23aac: vstr s16, [r0] */
    *(float *)(r0 + (4)) = s16; /* 0x23ab0: vstr s16, [r0, #4] */
    *(float *)(r0 + (8)) = s16; /* 0x23ab4: vstr s16, [r0, #8] */
    *(float *)(r0 + (12)) = s16; /* 0x23ab8: vstr s16, [r0, #12] */
    *(AliasWord *)(r1 + (0x18)) = r2; /* 0x23abc: str r2, [r1, #0x18] */
    *(AliasWord *)(r1 + (0x1c)) = r2; /* 0x23abe: str r2, [r1, #0x1c] */
    *(AliasWord *)(r1 + (0x20)) = r2; /* 0x23ac0: str r2, [r1, #0x20] */
    *(AliasWord *)(r1 + (0xc)) = r2; /* 0x23ac2: str r2, [r1, #0xc] */
    *(AliasWord *)(r1 + (0x10)) = r2; /* 0x23ac4: str r2, [r1, #0x10] */
    *(AliasWord *)(r1 + (0x14)) = r2; /* 0x23ac6: str r2, [r1, #0x14] */
    *(AliasWord *)(r1 + (0x30)) = r2; /* 0x23ac8: str r2, [r1, #0x30] */
    *(AliasWord *)(r1 + (0x34)) = r2; /* 0x23aca: str r2, [r1, #0x34] */
    *(AliasWord *)(r1 + (0x38)) = r2; /* 0x23acc: str r2, [r1, #0x38] */
    *(AliasWord *)(r1 + (0x24)) = r2; /* 0x23ace: str r2, [r1, #0x24] */
    *(AliasWord *)(r1 + (0x28)) = r2; /* 0x23ad0: str r2, [r1, #0x28] */
    *(AliasWord *)(r1 + (0x2c)) = r2; /* 0x23ad2: str r2, [r1, #0x2c] */
    *(AliasWord *)(r1 + (0x48)) = r2; /* 0x23ad4: str r2, [r1, #0x48] */
    *(AliasWord *)(r1 + (0x4c)) = r2; /* 0x23ad6: str r2, [r1, #0x4c] */
    *(AliasWord *)(r1 + (0x50)) = r2; /* 0x23ad8: str r2, [r1, #0x50] */
    *(AliasWord *)(r1 + (0x54)) = r2; /* 0x23ada: str r2, [r1, #0x54] */
    *(AliasWord *)(r1 + (0x58)) = r2; /* 0x23adc: str r2, [r1, #0x58] */
    *(AliasWord *)(r1 + (0x5c)) = r2; /* 0x23ade: str r2, [r1, #0x5c] */
    *(AliasWord *)(r1 + (0x60)) = r2; /* 0x23ae0: str r2, [r1, #0x60] */
    *(AliasWord *)(r1 + (0x64)) = r2; /* 0x23ae2: str r2, [r1, #0x64] */
    *(AliasWord *)(r1 + (0x68)) = r2; /* 0x23ae4: str r2, [r1, #0x68] */
    *(AliasWord *)(r1 + (0x6c)) = r2; /* 0x23ae6: str r2, [r1, #0x6c] */
    *(AliasWord *)(r1 + (0x70)) = r2; /* 0x23ae8: str r2, [r1, #0x70] */
    *(AliasWord *)(r1 + (0x74)) = r2; /* 0x23aea: str r2, [r1, #0x74] */
    *(AliasWord *)(r1 + (0x84)) = r2; /* 0x23aec: str.w r2, [r1, #0x84] */
    *(AliasWord *)(r1 + (0x88)) = r2; /* 0x23af0: str.w r2, [r1, #0x88] */
    *(AliasWord *)(r1 + (0x8c)) = r2; /* 0x23af4: str.w r2, [r1, #0x8c] */
    *(AliasWord *)(r1 + (0x78)) = r2; /* 0x23af8: str r2, [r1, #0x78] */
    *(AliasWord *)(r1 + (0x7c)) = r2; /* 0x23afa: str r2, [r1, #0x7c] */
    r0 = (uintptr_t)((uint8_t *)state + 208); /* 0x23afc: ldr r0, [pc, #0x78] */
    *(AliasWord *)(r1 + (0x80)) = r2; /* 0x23afe: str.w r2, [r1, #0x80] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23b02: movs r1, #0xa0 */
    memset((void*)r0, 0, r1); /* 0x23b04: bl 0x2392c */
    r0 = (uintptr_t)((uint8_t *)state + 368); /* 0x23b08: ldr r0, [pc, #0x70] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23b0a: movs r1, #0xa0 */
    memset((void*)r0, 0, r1); /* 0x23b0c: bl 0x2392c */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x23b10: ldr r0, [pc, #0x60] */
    s0 = -0x1.165fd80000000p-1f; /* 0x23b12: vldr s0, [pc, #108] */
    r2 = (uintptr_t)((uint8_t *)state + 40); /* 0x23b16: ldr r2, [pc, #0x74] */
    r1 = r0 + (0x3c); /* 0x23b18: add.w r1, r0, #0x3c */
    s1 = 0x1.165fd80000000p-1f; /* 0x23b1c: vldr s1, [pc, #100] */
    *(float *)(r0 + (0)) = s0; /* 0x23b20: vstr s0, [r0] */
    s2 = -0x1.dded280000000p+0f; /* 0x23b24: vldr s2, [pc, #96] */
    *(float *)(r0 + (4)) = s16; /* 0x23b28: vstr s16, [r0, #4] */
    s3 = 0x1.bc01a40000000p-1f; /* 0x23b2c: vldr s3, [pc, #96] */
    *(float *)(r0 + (8)) = s1; /* 0x23b30: vstr s1, [r0, #8] */
    s4 = -0x1.de28240000000p+0f; /* 0x23b34: vldr s4, [pc, #92] */
    *(float *)(r2 + (0)) = s2; /* 0x23b38: vstr s2, [r2] */
    *(float *)(r2 + (4)) = s3; /* 0x23b3c: vstr s3, [r2, #4] */
    s5 = 0x1.de28240000000p+0f; /* 0x23b40: vldr s5, [pc, #84] */
    *(float *)(r1 + (0)) = s4; /* 0x23b44: vstr s4, [r1] */
    s6 = -0x1.b6f6940000000p+0f; /* 0x23b48: vldr s6, [pc, #80] */
    *(float *)(r1 + (4)) = s16; /* 0x23b4c: vstr s16, [r1, #4] */
    r3 = r2 + (0x10); /* 0x23b50: add.w r3, r2, #0x10 */
    s7 = 0x1.6e07600000000p-1f; /* 0x23b54: vldr s7, [pc, #72] */
    *(float *)(r1 + (8)) = s5; /* 0x23b58: vstr s5, [r1, #8] */
    *(float *)(r3 + (0)) = s6; /* 0x23b5c: vstr s6, [r3] */
    *(float *)(r3 + (4)) = s7; /* 0x23b60: vstr s7, [r3, #4] */
    ; /* 0x23b64: vpop {d8} */
    return; /* 0x23b68: pop {r4, pc} */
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
    float scratch[13];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23ba4: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r7 = r1; /* 0x23ba8: mov r7, r1 */
    ; /* 0x23baa: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r4 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23bb0: ldr r4, [pc, #0x3f8] */
    s18 = 1.000000e+00f; /* 0x23bb2: vmov.f32 s18, #1.000000e+00 */
    s5 = 1.000000e+01f; /* 0x23bb6: vmov.f32 s5, #1.000000e+01 */
    s9 = 0x1.1606b80000000p-1f; /* 0x23bba: vldr s9, [pc, #1012] */
    s3 = 0x1.60053e0000000p-2f; /* 0x23bbe: vldr s3, [pc, #1012] */
    s4 = 0x1.7d523c0000000p-3f; /* 0x23bc2: vldr s4, [pc, #1012] */
    s8 = 0x1.7a79780000000p-4f; /* 0x23bc6: vldr s8, [pc, #1012] */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 184); /* 0x23bca: ldr.w r12, [pc, #0x3f4] */
    r3 = *(uint16_t *)(r2 + (0x4)); /* 0x23bce: ldrh r3, [r2, #0x4] */
    s7 = 0x1.20ae540000000p-1f; /* 0x23bd0: vldr s7, [pc, #1008] */
    s19 = 0x0.0p+0f; /* 0x23bd4: vldr s19, [pc, #1008] */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x23bd8: ldrh r0, [r2] */
    r5 = 0x0; z = (r5 == 0); n = ((int32_t)r5 < 0); /* 0x23bda: movs r5, #0x0 */
    s1 = from_bits(r3); /* 0x23bdc: vmov s1, r3 */
    s0 = from_bits(r0); /* 0x23be0: vmov s0, r0 */
    s6 = *(float *)(r4 + (0)); /* 0x23be4: vldr s6, [r4] */
    s1 = (float)to_bits(s1); /* 0x23be8: vcvt.f32.u32 s1, s1 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x23bec: vcvt.f32.s32 s0, s0 */
    c = ((uint32_t)r0 >> 1) & 1; r0 = (uint32_t)r0 >> 2; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x23bf0: lsrs r0, r0, #0x2 */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x23bf2: ldrh r1, [r2, #0x2] */
    r2 = (uintptr_t)((uint8_t *)state + 48); /* 0x23bf4: ldr r2, [pc, #0x3d4] */
    s2 = (s1 * s6); /* 0x23bf6: vmul.f32 s2, s1, s6 */
    s0 = (s0 * s6); /* 0x23bfa: vmul.f32 s0, s0, s6 */
    s6 = s18; /* 0x23bfe: vmov.f32 s6, s18 */
    r0 = r12 + (((uint32_t)r0 << 2)); /* 0x23c02: add.w r0, r12, r0, lsl #2 */
    r10 = (uintptr_t)on;
    c = ((uint32_t)r1 >> 1) & 1; r1 = (uint32_t)r1 >> 2; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23c0a: lsrs r1, r1, #0x2 */
    s6 = s6 + (s0 * s5); /* 0x23c0c: vmla.f32 s6, s0, s5 */
    s3 = s3 - (s0 * s9); /* 0x23c10: vmls.f32 s3, s0, s9 */
    s9 = (s0 * s4); /* 0x23c14: vmul.f32 s9, s0, s4 */
    s4 = *(float *)(r0 + (0)); /* 0x23c18: vldr s4, [r0] */
    r0 = r2 - (0x30); /* 0x23c1c: sub.w r0, r2, #0x30 */
    *(float *)(r2 + (0)) = s4; /* 0x23c20: vstr s4, [r2] */
    s1 = (s18 / s6); /* 0x23c24: vdiv.f32 s1, s18, s6 */
    s3 = s3 + (s9 * s0); /* 0x23c28: vmla.f32 s3, s9, s0 */
    s0 = -(s4); /* 0x23c2c: vneg.f32 s0, s4 */
    *(float *)(r2 + (4)) = s0; /* 0x23c30: vstr s0, [r2, #4] */
    s3 = s3 + (s1 * s8); /* 0x23c34: vmla.f32 s3, s1, s8 */
    s4 = (s1 * s7); /* 0x23c38: vmul.f32 s4, s1, s7 */
    s3 = s3 + (s4 * s1); /* 0x23c3c: vmla.f32 s3, s4, s1 */
    *(float *)(sp + (0)) = s3; /* 0x23c40: vstr s3, [sp] */
    s1 = *(float *)(r0 + (36)); /* 0x23c44: vldr s1, [r0, #36] */
    s0 = 0x1.47ae140000000p-8f; /* 0x23c48: vldr s0, [pc, #900] */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x23c4c: vcmp.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23c50: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23c7e; } /* 0x23c54: beq 0x23c7e */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x23c56: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23c5a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23c70; } /* 0x23c5e: ble 0x23c70 */
    s0 = (s1 + s0); /* 0x23c60: vadd.f32 s0, s1, s0 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x23c64: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23c68: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23c82; } /* 0x23c6c: ble 0x23c82 */
    goto L23c7e; /* 0x23c6e: b 0x23c7e */
L23c70: s0 = (s1 - s0); /* 0x23c70: vsub.f32 s0, s1, s0 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x23c74: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23c78: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23c82; } /* 0x23c7c: bhs 0x23c82 */
L23c7e: s0 = s2; /* 0x23c7e: vmov.f32 s0, s2 */
L23c82: r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x23c82: ldr r0, [pc, #0x350] */
    flags_sub(r7, 0x0, &n, &z, &c, &v); /* 0x23c84: cmp r7, #0x0 */
    *(float *)(sp + (4)) = s0; /* 0x23c86: vstr s0, [sp, #4] */
    *(float *)(r0 + (36)) = s0; /* 0x23c8a: vstr s0, [r0, #36] */
    ; /* 0x23c8e: itttt le */
    ; /* 0x23c92: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x23c98: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    r0 = r1 + (((uint32_t)r1 << 1)); /* 0x23c9c: add.w r0, r1, r1, lsl #1 */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 440); /* 0x23ca0: ldr r1, [pc, #0x334] */
    r8 = 0xc1199999u; /* 0x23ca2: ldr.w r8, [pc, #0x338] */
    r9 = 0x01b99999u; /* 0x23ca6: ldr.w r9, [pc, #0x338] */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x23caa: add.w r0, r1, r0, lsl #2 */
    s20 = 0x1.0000000000000p-4f; /* 0x23cae: vldr s20, [pc, #820] */
    *(AliasWord *)(sp + (0x28)) = r0; /* 0x23cb2: str r0, [sp, #0x28] */
L23cb4: r0 = *(uint8_t *)(r10 + (0)); /* 0x23cb4: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23cb8: cmp r0, #0x0 */
    if (z) { goto L246d0; } /* 0x23cba: beq.w 0x246d0 */
    r0 = (uintptr_t)data;
    r1 = (uintptr_t)((uint8_t *)state + 40); /* 0x23cc0: ldr r1, [pc, #0x328] */
    r6 = r0 + (((uint32_t)r5 << 2)); /* 0x23cc2: add.w r6, r0, r5, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 88); /* 0x23cc6: ldr r0, [pc, #0x320] */
    r3 = (uintptr_t)((uint8_t *)state + 56); /* 0x23cc8: ldr r3, [pc, #0x328] */
    s1 = *(float *)(r6 + (0)); /* 0x23cca: vldr s1, [r6] */
    *(float *)(r0 + (0)) = s1; /* 0x23cce: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x23cd2: subs r0, #0xc */
    r2 = r0 - (0xc); /* 0x23cd4: sub.w r2, r0, #0xc */
    s4 = *(float *)(r1 + (0)); /* 0x23cd8: vldr s4, [r1] */
    s0 = *(float *)(r2 + (0)); /* 0x23cdc: vldr s0, [r2] */
    s6 = *(float *)(r1 + (4)); /* 0x23ce0: vldr s6, [r1, #4] */
    r1 = r0 + (0xc); /* 0x23ce4: add.w r1, r0, #0xc */
    s9 = *(float *)(r2 + (4)); /* 0x23ce8: vldr s9, [r2, #4] */
    s0 = (s1 * s0); /* 0x23cec: vmul.f32 s0, s1, s0 */
    s2 = *(float *)(r1 + (4)); /* 0x23cf0: vldr s2, [r1, #4] */
    r2 = r0 + (0xc); /* 0x23cf4: add.w r2, r0, #0xc */
    s3 = *(float *)(r0 + (4)); /* 0x23cf8: vldr s3, [r0, #4] */
    s7 = *(float *)(r2 + (8)); /* 0x23cfc: vldr s7, [r2, #8] */
    s0 = s0 + (s2 * s9); /* 0x23d00: vmla.f32 s0, s2, s9 */
    r2 = r0 - (0xc); /* 0x23d04: sub.w r2, r0, #0xc */
    s5 = *(float *)(r0 + (8)); /* 0x23d08: vldr s5, [r0, #8] */
    s8 = *(float *)(r2 + (8)); /* 0x23d0c: vldr s8, [r2, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 48); /* 0x23d10: ldr r2, [pc, #0x2b8] */
    s0 = s0 + (s7 * s8); /* 0x23d12: vmla.f32 s0, s7, s8 */
    s7 = 2.000000e+00f; /* 0x23d16: vmov.f32 s7, #2.000000e+00 */
    s0 = s0 - (s3 * s4); /* 0x23d1a: vmls.f32 s0, s3, s4 */
    s0 = s0 - (s5 * s6); /* 0x23d1e: vmls.f32 s0, s5, s6 */
    *(float *)(r0 + (0)) = s0; /* 0x23d22: vstr s0, [r0] */
    *(float *)(r1 + (8)) = s2; /* 0x23d26: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x23d2a: vstr s1, [r1, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x23d2e: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x23d32: vstr s0, [r0, #4] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x23d36: adds r0, #0x24 */
    r1 = r0 - (0xc); /* 0x23d38: sub.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s0; /* 0x23d3c: vstr s0, [r0] */
    s1 = *(float *)(r2 + (0)); /* 0x23d40: vldr s1, [r2] */
    s5 = *(float *)(r2 + (4)); /* 0x23d44: vldr s5, [r2, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x23d48: vldr s4, [r0, #4] */
    s1 = (s0 * s1); /* 0x23d4c: vmul.f32 s1, s0, s1 */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 172); /* 0x23d50: ldr r2, [pc, #0x29c] */
    s2 = *(float *)(r1 + (4)); /* 0x23d52: vldr s2, [r1, #4] */
    s1 = s1 + (s4 * s5); /* 0x23d56: vmla.f32 s1, s4, s5 */
    s3 = *(float *)(r2 + (0)); /* 0x23d5a: vldr s3, [r2] */
    s1 = s1 - (s2 * s3); /* 0x23d5e: vmls.f32 s1, s2, s3 */
    *(float *)(r1 + (0)) = s1; /* 0x23d62: vstr s1, [r1] */
    *(float *)(r0 + (4)) = s0; /* 0x23d66: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x23d6a: adds r0, #0x18 */
    *(float *)(r1 + (4)) = s1; /* 0x23d6c: vstr s1, [r1, #4] */
    r2 = r0 - (0xc); /* 0x23d70: sub.w r2, r0, #0xc */
    *(float *)(r0 + (0)) = s1; /* 0x23d74: vstr s1, [r0] */
    s31 = *(float *)(r2 + (0)); /* 0x23d78: vldr s31, [r2] */
    s30 = *(float *)(r2 + (4)); /* 0x23d7c: vldr s30, [r2, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x23d80: vldr s2, [r0, #4] */
    s26 = (s1 * s31); /* 0x23d84: vmul.f32 s26, s1, s31 */
    s4 = *(float *)(r0 + (8)); /* 0x23d88: vldr s4, [r0, #8] */
    s29 = *(float *)(r2 + (8)); /* 0x23d8c: vldr s29, [r2, #8] */
    r1 = r0 + (0xc); /* 0x23d90: add.w r1, r0, #0xc */
    s26 = s26 + (s2 * s30); /* 0x23d94: vmla.f32 s26, s2, s30 */
    s28 = *(float *)(r3 + (0)); /* 0x23d98: vldr s28, [r3] */
    s0 = *(float *)(r1 + (4)); /* 0x23d9c: vldr s0, [r1, #4] */
    s3 = *(float *)(r1 + (8)); /* 0x23da0: vldr s3, [r1, #8] */
    s27 = *(float *)(r3 + (4)); /* 0x23da4: vldr s27, [r3, #4] */
    s26 = s26 + (s4 * s29); /* 0x23da8: vmla.f32 s26, s4, s29 */
    s26 = s26 - (s0 * s28); /* 0x23dac: vmls.f32 s26, s0, s28 */
    s26 = s26 - (s3 * s27); /* 0x23db0: vmls.f32 s26, s3, s27 */
    *(float *)(r1 + (0)) = s26; /* 0x23db4: vstr s26, [r1] */
    *(float *)(r0 + (8)) = s2; /* 0x23db8: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x23dbc: vstr s1, [r0, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x23dc0: vstr s0, [r1, #8] */
    r0 = r3 - (0x38); /* 0x23dc4: sub.w r0, r3, #0x38 */
    *(float *)(r1 + (4)) = s26; /* 0x23dc8: vstr s26, [r1, #4] */
    *(float *)(r0 + (0)) = s26; /* 0x23dcc: vstr s26, [r0] */
    s2 = *(float *)(sp + (0)); /* 0x23dd0: vldr s2, [sp] */
    s3 = *(float *)(r0 + (4)); /* 0x23dd4: vldr s3, [r0, #4] */
    s21 = 0x1.dc67e00000000p-2f; /* 0x23dd8: vldr s21, [pc, #540] */
    s16 = 0x1.7ad42c0000000p-1f; /* 0x23ddc: vldr s16, [pc, #540] */
    s22 = 0x1.03cf2c0000000p-1f; /* 0x23de0: vldr s22, [pc, #540] */
    s23 = 0x1.100d1c0000000p+0f; /* 0x23de4: vldr s23, [pc, #540] */
    s24 = 0x1.44912a0000000p-4f; /* 0x23de8: vldr s24, [pc, #540] */
    s8 = (s26 - s3); /* 0x23dec: vsub.f32 s8, s26, s3 */
    s6 = 3.000000e+00f; /* 0x23df0: vmov.f32 s6, #3.000000e+00 */
    *(float *)(sp + (8)) = s3; /* 0x23df4: vstr s3, [sp, #8] */
    s5 = (s18 - s2); /* 0x23df8: vsub.f32 s5, s18, s2 */
    s4 = (s8 / s6); /* 0x23dfc: vdiv.f32 s4, s8, s6 */
    s8 = s3; /* 0x23e00: vmov.f32 s8, s3 */
    r11 = 0xbf19999au; /* 0x23e04: ldr.w r11, [pc, #0x204] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x23e08: movs r0, #0x0 */
    s8 = s8 + (s4 * s7); /* 0x23e0a: vmla.f32 s8, s4, s7 */
    s7 = s3; /* 0x23e0e: vmov.f32 s7, s3 */
    s3 = (s3 + s4); /* 0x23e12: vadd.f32 s3, s3, s4 */
    s7 = s7 + (s4 * s6); /* 0x23e16: vmla.f32 s7, s4, s6 */
    *(float *)(sp + (12)) = s3; /* 0x23e1a: vstr s3, [sp, #12] */
    *(float *)(sp + (16)) = s8; /* 0x23e1e: vstr s8, [sp, #16] */
    *(float *)(sp + (20)) = s7; /* 0x23e22: vstr s7, [sp, #20] */
L23e26: r1 = sp + (0x8); /* 0x23e26: add r1, sp, #0x8 */
    r1 = r1 + (((uint32_t)r0 << 2)); /* 0x23e28: add.w r1, r1, r0, lsl #2 */
    s4 = *(float *)(r1 + (0)); /* 0x23e2c: vldr s4, [r1] */
    r1 = to_bits(s4); /* 0x23e30: vmov r1, s4 */
    fn = (s19 < s4); fz = (s19 == s4); fv = (s19 != s19 || s4 != s4); fc = !fn; /* 0x23e34: vcmpe.f32 s19, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e38: vmrs APSR_nzcv, fpscr */
    s3 = -(s4); /* 0x23e3c: vneg.f32 s3, s4 */
    s3 = (!z && n == v) ? s3 : s4; /* 0x23e40: vselgt.f32 s3, s3, s4 */
    flags_add(r1, 0x3f800000, &n, &z, &c, &v); /* 0x23e44: cmn.w r1, #0x3f800000 */
    if (!c || z) { goto L23eb0; } /* 0x23e48: bls 0x23eb0 */
    s6 = 2.000000e+01f; /* 0x23e4a: vmov.f32 s6, #2.000000e+01 */
    s4 = 0x1.47ae140000000p-7f; /* 0x23e4e: vldr s4, [pc, #448] */
    s14 = 0x1.fe32a00000000p-3f; /* 0x23e52: vldr s14, [pc, #448] */
    s1 = 0x1.db79520000000p-1f; /* 0x23e56: vldr s1, [pc, #448] */
    s13 = 0x1.8ddd6e0000000p-3f; /* 0x23e5a: vldr s13, [pc, #448] */
    s0 = 0x1.3c01a40000000p-1f; /* 0x23e5e: vldr s0, [pc, #448] */
    s12 = 0x1.123c420000000p-4f; /* 0x23e62: vldr s12, [pc, #448] */
    s11 = 0x1.fdaa500000000p-5f; /* 0x23e66: vldr s11, [pc, #448] */
    s9 = 0x1.0481700000000p-1f; /* 0x23e6a: vldr s9, [pc, #448] */
    s10 = 0x1.ea30560000000p-2f; /* 0x23e6e: vldr s10, [pc, #448] */
    s8 = 0x1.66bf880000000p-2f; /* 0x23e72: vldr s8, [pc, #448] */
    s7 = 0x1.4536500000000p-2f; /* 0x23e76: vldr s7, [pc, #448] */
    s15 = (s3 + s6); /* 0x23e7a: vadd.f32 s15, s3, s6 */
    s6 = (s3 * s4); /* 0x23e7e: vmul.f32 s6, s3, s4 */
    s4 = (s3 / s15); /* 0x23e82: vdiv.f32 s4, s3, s15 */
    s1 = s1 + (s6 * s14); /* 0x23e86: vmla.f32 s1, s6, s14 */
    s0 = s0 + (s6 * s13); /* 0x23e8a: vmla.f32 s0, s6, s13 */
    s3 = (s6 * s6); /* 0x23e8e: vmul.f32 s3, s6, s6 */
    s1 = s1 - (s3 * s12); /* 0x23e92: vmls.f32 s1, s3, s12 */
    s0 = s0 - (s3 * s11); /* 0x23e96: vmls.f32 s0, s3, s11 */
    s1 = s1 + (s4 * s9); /* 0x23e9a: vmla.f32 s1, s4, s9 */
    s0 = s0 + (s4 * s10); /* 0x23e9e: vmla.f32 s0, s4, s10 */
    s3 = (s4 * s4); /* 0x23ea2: vmul.f32 s3, s4, s4 */
    s1 = -s1 + (s3 * s8); /* 0x23ea6: vnmls.f32 s1, s3, s8 */
    s0 = -s0 + (s3 * s7); /* 0x23eaa: vnmls.f32 s0, s3, s7 */
    goto L241a8; /* 0x23eae: b 0x241a8 */
L23eb0: r2 = to_bits(s4); /* 0x23eb0: vmov r2, s4 */
    r1 = 0x40e66665u; /* 0x23eb4: ldr r1, [pc, #0x184] */
    r3 = 0x01666665u; /* 0x23eb6: ldr r3, [pc, #0x188] */
    r1 = r1 + (r2); /* 0x23eb8: add r1, r2 */
    flags_sub(r3, r1, &n, &z, &c, &v); /* 0x23eba: cmp r3, r1 */
    if (!c) { goto L23f14; } /* 0x23ebc: blo 0x23f14 */
    s4 = 1.000000e+01f; /* 0x23ebe: vmov.f32 s4, #1.000000e+01 */
    s0 = 0x1.b049660000000p-1f; /* 0x23ec2: vldr s0, [pc, #384] */
    s1 = 0x1.7521580000000p-1f; /* 0x23ec6: vldr s1, [pc, #384] */
    s6 = 0x1.1467380000000p+0f; /* 0x23eca: vldr s6, [pc, #384] */
    s7 = 0x1.49f55a0000000p+1f; /* 0x23ece: vldr s7, [pc, #384] */
    s8 = 0x1.80703a0000000p+3f; /* 0x23ed2: vldr s8, [pc, #384] */
    s10 = (s3 * s4); /* 0x23ed6: vmul.f32 s10, s3, s4 */
    s9 = (s3 + s18); /* 0x23eda: vadd.f32 s9, s3, s18 */
    s4 = (s3 * s20); /* 0x23ede: vmul.f32 s4, s3, s20 */
    s3 = (s9 / s10); /* 0x23ee2: vdiv.f32 s3, s9, s10 */
    s1 = s1 + (s4 * s0); /* 0x23ee6: vmla.f32 s1, s4, s0 */
    s0 = s16; /* 0x23eea: vmov.f32 s0, s16 */
    s0 = s0 + (s4 * s21); /* 0x23eee: vmla.f32 s0, s4, s21 */
    s4 = (s4 * s4); /* 0x23ef2: vmul.f32 s4, s4, s4 */
    s1 = s1 - (s4 * s6); /* 0x23ef6: vmls.f32 s1, s4, s6 */
    s0 = s0 - (s4 * s22); /* 0x23efa: vmls.f32 s0, s4, s22 */
    s1 = s1 + (s3 * s7); /* 0x23efe: vmla.f32 s1, s3, s7 */
    s0 = s0 - (s3 * s23); /* 0x23f02: vmls.f32 s0, s3, s23 */
    s3 = (s3 * s3); /* 0x23f06: vmul.f32 s3, s3, s3 */
    s1 = -s1 + (s3 * s8); /* 0x23f0a: vnmls.f32 s1, s3, s8 */
    s0 = -s0 + (s3 * s24); /* 0x23f0e: vnmls.f32 s0, s3, s24 */
    goto L241a8; /* 0x23f12: b 0x241a8 */
L23f14: r1 = to_bits(s4); /* 0x23f14: vmov r1, s4 */
    flags_sub(r1, r11, &n, &z, &c, &v); /* 0x23f18: cmp r1, r11 */
    ; /* 0x23f1a: itt ls */
    if (!c || z) { fn = (s4 < 0.0f); fz = (s4 == 0.0f); fv = (s4 != s4 || 0.0f != 0.0f); fc = !fn; } /* 0x23f1c: vcmpels.f32 s4, #0 */
    if (!c || z) { n = fn; z = fz; c = fc; v = fv; } /* 0x23f20: vmrsls APSR_nzcv, fpscr */
    if (c) { goto L23f80; } /* 0x23f24: bhs 0x23f80 */
    s6 = 2.000000e+00f; /* 0x23f26: vmov.f32 s6, #2.000000e+00 */
    s13 = s18; /* 0x23f2a: vmov.f32 s13, s18 */
    s1 = 0x1.c21ff20000000p+0f; /* 0x23f2e: vldr s1, [pc, #296] */
    s0 = 0x1.4a511a0000000p+1f; /* 0x23f32: vldr s0, [pc, #296] */
    s4 = (s3 * s3); /* 0x23f36: vmul.f32 s4, s3, s3 */
    s12 = 0x1.b3c3620000000p-2f; /* 0x23f3a: vldr s12, [pc, #292] */
    s11 = 0x1.8e69ae0000000p+0f; /* 0x23f3e: vldr s11, [pc, #292] */
    s10 = 0x1.76d86e0000000p-1f; /* 0x23f42: vldr s10, [pc, #292] */
    s9 = 0x1.a52bd40000000p+0f; /* 0x23f46: vldr s9, [pc, #292] */
    s8 = 0x1.7b22d00000000p+0f; /* 0x23f4a: vldr s8, [pc, #292] */
    s7 = 0x1.ee81460000000p-1f; /* 0x23f4e: vldr s7, [pc, #292] */
    s13 = s13 + (s3 * s6); /* 0x23f52: vmla.f32 s13, s3, s6 */
    s1 = (s3 * s1); /* 0x23f56: vmul.f32 s1, s3, s1 */
    s0 = (s3 * s0); /* 0x23f5a: vmul.f32 s0, s3, s0 */
    s1 = s1 - (s4 * s12); /* 0x23f5e: vmls.f32 s1, s4, s12 */
    s6 = (s3 / s13); /* 0x23f62: vdiv.f32 s6, s3, s13 */
    s0 = s0 - (s4 * s11); /* 0x23f66: vmls.f32 s0, s4, s11 */
    s1 = s1 - (s6 * s10); /* 0x23f6a: vmls.f32 s1, s6, s10 */
    s0 = s0 - (s6 * s9); /* 0x23f6e: vmls.f32 s0, s6, s9 */
    s3 = (s6 * s6); /* 0x23f72: vmul.f32 s3, s6, s6 */
    s1 = -s1 + (s3 * s8); /* 0x23f76: vnmls.f32 s1, s3, s8 */
    s0 = -s0 + (s3 * s7); /* 0x23f7a: vnmls.f32 s0, s3, s7 */
    goto L241a8; /* 0x23f7e: b 0x241a8 */
L23f80: fn = (s4 < 0.0f); fz = (s4 == 0.0f); fv = (s4 != s4 || 0.0f != 0.0f); fc = !fn; /* 0x23f80: vcmpe.f32 s4, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f84: vmrs APSR_nzcv, fpscr */
    if (n != v) { goto L23faa; } /* 0x23f88: blt 0x23faa */
    r1 = to_bits(s4); /* 0x23f8a: vmov r1, s4 */
    r2 = 0x3ee66666u; /* 0x23f8e: ldr r2, [pc, #0xe8] */
    flags_sub(r2, r1, &n, &z, &c, &v); /* 0x23f90: cmp r2, r1 */
    if (n != v) { goto L23faa; } /* 0x23f92: blt 0x23faa */
    s1 = 2.000000e+00f; /* 0x23f94: vmov.f32 s1, #2.000000e+00 */
    s12 = s18; /* 0x23f98: vmov.f32 s12, s18 */
    s3 = 0x1.f8ef340000000p+0f; /* 0x23f9c: vldr s3, [pc, #220] */
    s0 = 0x1.ce29c80000000p+2f; /* 0x23fa0: vldr s0, [pc, #220] */
    s6 = (s4 * s4); /* 0x23fa4: vmul.f32 s6, s4, s4 */
    goto L24084; /* 0x23fa8: b 0x24084 */
L23faa: goto L240ca; /* 0x23faa: b 0x240ca */
L24084: s13 = 0x1.2f51ac0000000p-1f; /* 0x24084: vldr s13, [pc, #1016] */
    s11 = 0x1.1fd5660000000p+2f; /* 0x24088: vldr s11, [pc, #1016] */
    s9 = 0x1.e84cae0000000p-1f; /* 0x2408c: vldr s9, [pc, #1016] */
    s10 = 0x1.8c8b440000000p+2f; /* 0x24090: vldr s10, [pc, #1016] */
    s8 = 0x1.b2f8380000000p+0f; /* 0x24094: vldr s8, [pc, #1016] */
    s7 = 0x1.1aa4a80000000p+3f; /* 0x24098: vldr s7, [pc, #1016] */
    s12 = s12 + (s4 * s1); /* 0x2409c: vmla.f32 s12, s4, s1 */
    s1 = (s4 * s3); /* 0x240a0: vmul.f32 s1, s4, s3 */
    s0 = (s4 * s0); /* 0x240a4: vmul.f32 s0, s4, s0 */
    s1 = s1 - (s6 * s13); /* 0x240a8: vmls.f32 s1, s6, s13 */
    s3 = (s4 / s12); /* 0x240ac: vdiv.f32 s3, s4, s12 */
    s0 = s0 - (s6 * s11); /* 0x240b0: vmls.f32 s0, s6, s11 */
    s1 = s1 - (s3 * s9); /* 0x240b4: vmls.f32 s1, s3, s9 */
    s0 = s0 - (s3 * s10); /* 0x240b8: vmls.f32 s0, s3, s10 */
    s3 = (s3 * s3); /* 0x240bc: vmul.f32 s3, s3, s3 */
    s1 = s1 - (s3 * s8); /* 0x240c0: vmls.f32 s1, s3, s8 */
    s0 = s0 - (s3 * s7); /* 0x240c4: vmls.f32 s0, s3, s7 */
    goto L241a8; /* 0x240c8: b 0x241a8 */
L240ca: r1 = to_bits(s4); /* 0x240ca: vmov r1, s4 */
    r1 = r1 + (r8); /* 0x240ce: add r1, r8 */
    flags_sub(r1, r9, &n, &z, &c, &v); /* 0x240d0: cmp r1, r9 */
    if (c) { goto L2413a; } /* 0x240d2: bhs 0x2413a */
    s14 = 1.000000e+01f; /* 0x240d4: vmov.f32 s14, #1.000000e+01 */
    s7 = 0x1.2535000000000p-1f; /* 0x240d8: vldr s7, [pc, #956] */
    s1 = 0x1.1fa1a00000000p-1f; /* 0x240dc: vldr s1, [pc, #956] */
    s11 = 0x1.232a060000000p-2f; /* 0x240e0: vldr s11, [pc, #956] */
    s0 = 0x1.1ee6320000000p-1f; /* 0x240e4: vldr s0, [pc, #956] */
    s6 = 0x1.6298880000000p-1f; /* 0x240e8: vldr s6, [pc, #956] */
    s12 = 0x1.1c6d1e0000000p-2f; /* 0x240ec: vldr s12, [pc, #956] */
    s9 = 0x1.6055320000000p+0f; /* 0x240f0: vldr s9, [pc, #956] */
    s13 = 0x1.0c55860000000p-1f; /* 0x240f4: vldr s13, [pc, #956] */
    s10 = 0x1.6219660000000p+2f; /* 0x240f8: vldr s10, [pc, #956] */
    s8 = 0x1.cc4ef80000000p-3f; /* 0x240fc: vldr s8, [pc, #956] */
    s15 = (s4 * s14); /* 0x24100: vmul.f32 s15, s4, s14 */
    s14 = (s4 + s18); /* 0x24104: vadd.f32 s14, s4, s18 */
    s3 = (s3 * s20); /* 0x24108: vmul.f32 s3, s3, s20 */
    s4 = (s14 / s15); /* 0x2410c: vdiv.f32 s4, s14, s15 */
    s1 = s1 + (s3 * s7); /* 0x24110: vmla.f32 s1, s3, s7 */
    s0 = s0 + (s3 * s11); /* 0x24114: vmla.f32 s0, s3, s11 */
    s3 = (s3 * s3); /* 0x24118: vmul.f32 s3, s3, s3 */
    s1 = s1 - (s3 * s6); /* 0x2411c: vmls.f32 s1, s3, s6 */
    s0 = s0 - (s3 * s12); /* 0x24120: vmls.f32 s0, s3, s12 */
    s1 = s1 + (s4 * s9); /* 0x24124: vmla.f32 s1, s4, s9 */
    s0 = s0 - (s4 * s13); /* 0x24128: vmls.f32 s0, s4, s13 */
    s3 = (s4 * s4); /* 0x2412c: vmul.f32 s3, s4, s4 */
    s1 = s1 - (s3 * s10); /* 0x24130: vmls.f32 s1, s3, s10 */
    s0 = s0 - (s3 * s8); /* 0x24134: vmls.f32 s0, s3, s8 */
    goto L241a8; /* 0x24138: b 0x241a8 */
L2413a: r2 = to_bits(s4); /* 0x2413a: vmov r2, s4 */
    r1 = 0x40a00000u; /* 0x2413e: ldr r1, [pc, #0x380] */
    flags_sub(r2, r1, &n, &z, &c, &v); /* 0x24140: cmp r2, r1 */
    if (n != v) { goto L241a8; } /* 0x24142: blt 0x241a8 */
    s6 = 2.000000e+01f; /* 0x24144: vmov.f32 s6, #2.000000e+01 */
    s3 = 0x1.47ae140000000p-7f; /* 0x24148: vldr s3, [pc, #-316] */
    s14 = 0x1.3102360000000p-3f; /* 0x2414c: vldr s14, [pc, #884] */
    s1 = 0x1.6819900000000p-1f; /* 0x24150: vldr s1, [pc, #884] */
    s13 = 0x1.a877ee0000000p-4f; /* 0x24154: vldr s13, [pc, #884] */
    s0 = 0x1.022e5e0000000p-1f; /* 0x24158: vldr s0, [pc, #884] */
    s12 = 0x1.0e06540000000p-5f; /* 0x2415c: vldr s12, [pc, #884] */
    s11 = 0x1.0242d00000000p-5f; /* 0x24160: vldr s11, [pc, #884] */
    s9 = 0x1.2504820000000p-2f; /* 0x24164: vldr s9, [pc, #884] */
    s10 = 0x1.1aee640000000p-2f; /* 0x24168: vldr s10, [pc, #884] */
    s8 = 0x1.64ecea0000000p-3f; /* 0x2416c: vldr s8, [pc, #884] */
    s7 = 0x1.4fd4c00000000p-3f; /* 0x24170: vldr s7, [pc, #884] */
    s15 = (s4 + s6); /* 0x24174: vadd.f32 s15, s4, s6 */
    s3 = (s4 * s3); /* 0x24178: vmul.f32 s3, s4, s3 */
    s6 = (s4 / s15); /* 0x2417c: vdiv.f32 s6, s4, s15 */
    s1 = s1 + (s3 * s14); /* 0x24180: vmla.f32 s1, s3, s14 */
    s0 = s0 + (s3 * s13); /* 0x24184: vmla.f32 s0, s3, s13 */
    s3 = (s3 * s3); /* 0x24188: vmul.f32 s3, s3, s3 */
    s1 = s1 - (s3 * s12); /* 0x2418c: vmls.f32 s1, s3, s12 */
    s0 = s0 - (s3 * s11); /* 0x24190: vmls.f32 s0, s3, s11 */
    s1 = s1 + (s6 * s9); /* 0x24194: vmla.f32 s1, s6, s9 */
    s0 = s0 + (s6 * s10); /* 0x24198: vmla.f32 s0, s6, s10 */
    s3 = (s6 * s6); /* 0x2419c: vmul.f32 s3, s6, s6 */
    s1 = s1 - (s3 * s8); /* 0x241a0: vmls.f32 s1, s3, s8 */
    s0 = s0 - (s3 * s7); /* 0x241a4: vmls.f32 s0, s3, s7 */
L241a8: r1 = sp + (0x18); /* 0x241a8: add r1, sp, #0x18 */
    r1 = r1 + (((uint32_t)r0 << 2)); /* 0x241aa: add.w r1, r1, r0, lsl #2 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x241ae: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x241b0: cmp r0, #0x4 */
    s3 = (s5 * s0); /* 0x241b2: vmul.f32 s3, s5, s0 */
    s3 = s3 + (s2 * s1); /* 0x241b6: vmla.f32 s3, s2, s1 */
    *(float *)(r1 + (0)) = s3; /* 0x241ba: vstr s3, [r1] */
    if (n != v) { goto L23e26; } /* 0x241be: blt.w 0x23e26 */
    r1 = (uintptr_t)((uint8_t *)state + 208); /* 0x241c2: ldr r1, [pc, #0x328] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x241c4: movs r2, #0x90 */
    s17 = s19; /* 0x241c6: vmov.f32 s17, s19 */
    r4 = r1; /* 0x241ca: mov r4, r1 */
    s25 = s17; /* 0x241cc: vmov.f32 s25, s17 */
    r0 = r4 + (0x10); /* 0x241d0: add.w r0, r4, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x241d4: bl 0x238b2 */
    s0 = *(float *)(sp + (24)); /* 0x241d8: vldr s0, [sp, #24] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 4); /* 0x241dc: ldr r3, [pc, #0x310] */
    r1 = 0x27; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x241de: movs r1, #0x27 */
    *(float *)(r4 + (12)) = s0; /* 0x241e0: vstr s0, [r4, #12] */
    s0 = *(float *)(sp + (28)); /* 0x241e4: vldr s0, [sp, #28] */
    r0 = r4; /* 0x241e8: mov r0, r4 */
    *(float *)(r4 + (8)) = s0; /* 0x241ea: vstr s0, [r4, #8] */
    s0 = *(float *)(sp + (32)); /* 0x241ee: vldr s0, [sp, #32] */
    *(float *)(r4 + (4)) = s0; /* 0x241f2: vstr s0, [r4, #4] */
    s0 = *(float *)(sp + (36)); /* 0x241f6: vldr s0, [sp, #36] */
    *(float *)(r4 + (0)) = s0; /* 0x241fa: vstr s0, [r4] */
L241fe: r2 = r0 + (((uint32_t)r1 << 2)); /* 0x241fe: add.w r2, r0, r1, lsl #2 */
    r4 = r3; /* 0x24202: mov r4, r3 */
    r12 = r3 + (((uint32_t)r1 << 2)); /* 0x24204: add.w r12, r3, r1, lsl #2 */
    s3 = *(float *)(r2 + (0)); /* 0x24208: vldr s3, [r2] */
    s1 = *(float *)(r12 + (0)); /* 0x2420c: vldr s1, [r12] */
    s2 = *(float *)(r2 + (-4)); /* 0x24210: vldr s2, [r2, #-4] */
    s0 = *(float *)(r12 + (-4)); /* 0x24214: vldr s0, [r12, #-4] */
    s25 = s25 + (s1 * s3); /* 0x24218: vmla.f32 s25, s1, s3 */
    flags_sub(r1, 0x2, &n, &z, &c, &v); r1 = r1 - (0x2); /* 0x2421c: subs r1, r1, #0x2 */
    flags_sub(r1, 0xffffffff, &n, &z, &c, &v); /* 0x2421e: cmp.w r1, #0xffffffff */
    s25 = s25 + (s0 * s2); /* 0x24222: vmla.f32 s25, s0, s2 */
    if (!z && n == v) { goto L241fe; } /* 0x24226: bgt 0x241fe */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x24228: ldr r1, [pc, #0x2cc] */
    r2 = (uintptr_t)((uint8_t *)state + 160); /* 0x2422a: ldr r2, [pc, #0x2c8] */
    s14 = 3.000000e+00f; /* 0x2422c: vmov.f32 s14, #3.000000e+00 */
    *(float *)(r1 + (4)) = s26; /* 0x24230: vstr s26, [r1, #4] */
    *(float *)(r2 + (0)) = s25; /* 0x24234: vstr s25, [r2] */
    s0 = (s25 * s31); /* 0x24238: vmul.f32 s0, s25, s31 */
    s2 = *(float *)(r2 + (4)); /* 0x2423c: vldr s2, [r2, #4] */
    s4 = *(float *)(r2 + (8)); /* 0x24240: vldr s4, [r2, #8] */
    r0 = r2 + (0xc); /* 0x24244: add.w r0, r2, #0xc */
    s0 = s0 + (s2 * s30); /* 0x24248: vmla.f32 s0, s2, s30 */
    s1 = *(float *)(r0 + (4)); /* 0x2424c: vldr s1, [r0, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x24250: vldr s3, [r0, #8] */
    s15 = 2.000000e+00f; /* 0x24254: vmov.f32 s15, #2.000000e+00 */
    s0 = s0 + (s4 * s29); /* 0x24258: vmla.f32 s0, s4, s29 */
    s0 = s0 - (s1 * s28); /* 0x2425c: vmls.f32 s0, s1, s28 */
    s0 = s0 - (s3 * s27); /* 0x24260: vmls.f32 s0, s3, s27 */
    *(float *)(r0 + (0)) = s0; /* 0x24264: vstr s0, [r0] */
    *(float *)(r2 + (8)) = s2; /* 0x24268: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s25; /* 0x2426c: vstr s25, [r2, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x24270: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x24274: vstr s0, [r0, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x24278: vstr s0, [r1, #8] */
    *(float *)(sp + (44)) = s0; /* 0x2427c: vstr s0, [sp, #44] */
    s2 = *(float *)(sp + (0)); /* 0x24280: vldr s2, [sp] */
    s13 = *(float *)(r1 + (12)); /* 0x24284: vldr s13, [r1, #12] */
    s4 = 0x1.3c01a40000000p-1f; /* 0x24288: vldr s4, [pc, #-620] */
    s10 = 0x1.fdaa500000000p-5f; /* 0x2428c: vldr s10, [pc, #-616] */
    s11 = 0x1.ea30560000000p-2f; /* 0x24290: vldr s11, [pc, #-612] */
    s12 = 0x1.4536500000000p-2f; /* 0x24294: vldr s12, [pc, #-608] */
    r2 = 0x40e66665u; /* 0x24298: ldr r2, [pc, #0x260] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x2429a: movs r0, #0x0 */
    r3 = 0x01666665u; /* 0x2429c: ldr r3, [pc, #0x260] */
    s7 = 1.000000e+01f; /* 0x2429e: vmov.f32 s7, #1.000000e+01 */
    s8 = 0x1.47ae140000000p-7f; /* 0x242a2: vldr s8, [pc, #-660] */
    s1 = (s0 - s13); /* 0x242a6: vsub.f32 s1, s0, s13 */
    *(float *)(sp + (8)) = s13; /* 0x242aa: vstr s13, [sp, #8] */
    s3 = (s18 - s2); /* 0x242ae: vsub.f32 s3, s18, s2 */
    s9 = 2.000000e+01f; /* 0x242b2: vmov.f32 s9, #2.000000e+01 */
    s0 = (s1 / s14); /* 0x242b6: vdiv.f32 s0, s1, s14 */
    s1 = s13; /* 0x242ba: vmov.f32 s1, s13 */
    s1 = s1 + (s0 * s15); /* 0x242be: vmla.f32 s1, s0, s15 */
    s15 = s13; /* 0x242c2: vmov.f32 s15, s13 */
    s15 = s15 + (s0 * s14); /* 0x242c6: vmla.f32 s15, s0, s14 */
    s0 = (s13 + s0); /* 0x242ca: vadd.f32 s0, s13, s0 */
    *(float *)(sp + (12)) = s0; /* 0x242ce: vstr s0, [sp, #12] */
    *(float *)(sp + (16)) = s1; /* 0x242d2: vstr s1, [sp, #16] */
    *(float *)(sp + (20)) = s15; /* 0x242d6: vstr s15, [sp, #20] */
L242da: r1 = sp + (0x8); /* 0x242da: add r1, sp, #0x8 */
    r1 = r1 + (((uint32_t)r0 << 2)); /* 0x242dc: add.w r1, r1, r0, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x242e0: vldr s0, [r1] */
    r1 = to_bits(s0); /* 0x242e4: vmov r1, s0 */
    fn = (s17 < s0); fz = (s17 == s0); fv = (s17 != s17 || s0 != s0); fc = !fn; /* 0x242e8: vcmpe.f32 s17, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x242ec: vmrs APSR_nzcv, fpscr */
    s1 = -(s0); /* 0x242f0: vneg.f32 s1, s0 */
    s1 = (!z && n == v) ? s1 : s0; /* 0x242f4: vselgt.f32 s1, s1, s0 */
    flags_add(r1, 0x3f800000, &n, &z, &c, &v); /* 0x242f8: cmn.w r1, #0x3f800000 */
    if (!c || z) { goto L24350; } /* 0x242fc: bls 0x24350 */
    s14 = 0x1.fe32a00000000p-3f; /* 0x242fe: vldr s14, [pc, #-748] */
    s5 = 0x1.db79520000000p-1f; /* 0x24302: vldr s5, [pc, #-748] */
    s27 = 0x1.8ddd6e0000000p-3f; /* 0x24306: vldr s27, [pc, #-748] */
    s15 = 0x1.123c420000000p-4f; /* 0x2430a: vldr s15, [pc, #-744] */
    s25 = 0x1.0481700000000p-1f; /* 0x2430e: vldr s25, [pc, #-740] */
    s26 = 0x1.66bf880000000p-2f; /* 0x24312: vldr s26, [pc, #-736] */
    s6 = (s1 + s9); /* 0x24316: vadd.f32 s6, s1, s9 */
    s0 = (s1 * s8); /* 0x2431a: vmul.f32 s0, s1, s8 */
    s13 = (s1 / s6); /* 0x2431e: vdiv.f32 s13, s1, s6 */
    s6 = s4; /* 0x24322: vmov.f32 s6, s4 */
    s5 = s5 + (s0 * s14); /* 0x24326: vmla.f32 s5, s0, s14 */
    s6 = s6 + (s0 * s27); /* 0x2432a: vmla.f32 s6, s0, s27 */
    s0 = (s0 * s0); /* 0x2432e: vmul.f32 s0, s0, s0 */
    s5 = s5 - (s0 * s15); /* 0x24332: vmls.f32 s5, s0, s15 */
    s6 = s6 - (s0 * s10); /* 0x24336: vmls.f32 s6, s0, s10 */
    s5 = s5 + (s13 * s25); /* 0x2433a: vmla.f32 s5, s13, s25 */
    s6 = s6 + (s13 * s11); /* 0x2433e: vmla.f32 s6, s13, s11 */
    s0 = (s13 * s13); /* 0x24342: vmul.f32 s0, s13, s13 */
    s5 = -s5 + (s0 * s26); /* 0x24346: vnmls.f32 s5, s0, s26 */
    s6 = -s6 + (s0 * s12); /* 0x2434a: vnmls.f32 s6, s0, s12 */
    goto L245e8; /* 0x2434e: b 0x245e8 */
L24350: r1 = to_bits(s0); /* 0x24350: vmov r1, s0 */
    r1 = r1 + (r2); /* 0x24354: add r1, r2 */
    flags_sub(r3, r1, &n, &z, &c, &v); /* 0x24356: cmp r3, r1 */
    if (!c) { goto L243ac; } /* 0x24358: blo 0x243ac */
    s6 = 0x1.b049660000000p-1f; /* 0x2435a: vldr s6, [pc, #-792] */
    s5 = 0x1.7521580000000p-1f; /* 0x2435e: vldr s5, [pc, #-792] */
    s13 = 0x1.1467380000000p+0f; /* 0x24362: vldr s13, [pc, #-792] */
    s14 = 0x1.49f55a0000000p+1f; /* 0x24366: vldr s14, [pc, #-792] */
    s15 = 0x1.80703a0000000p+3f; /* 0x2436a: vldr s15, [pc, #-792] */
    s26 = (s1 * s7); /* 0x2436e: vmul.f32 s26, s1, s7 */
    s25 = (s1 + s18); /* 0x24372: vadd.f32 s25, s1, s18 */
    s0 = (s1 * s20); /* 0x24376: vmul.f32 s0, s1, s20 */
    s1 = (s25 / s26); /* 0x2437a: vdiv.f32 s1, s25, s26 */
    s5 = s5 + (s0 * s6); /* 0x2437e: vmla.f32 s5, s0, s6 */
    s6 = s16; /* 0x24382: vmov.f32 s6, s16 */
    s6 = s6 + (s0 * s21); /* 0x24386: vmla.f32 s6, s0, s21 */
    s0 = (s0 * s0); /* 0x2438a: vmul.f32 s0, s0, s0 */
    s5 = s5 - (s0 * s13); /* 0x2438e: vmls.f32 s5, s0, s13 */
    s6 = s6 - (s0 * s22); /* 0x24392: vmls.f32 s6, s0, s22 */
    s5 = s5 + (s1 * s14); /* 0x24396: vmla.f32 s5, s1, s14 */
    s6 = s6 - (s1 * s23); /* 0x2439a: vmls.f32 s6, s1, s23 */
    s0 = (s1 * s1); /* 0x2439e: vmul.f32 s0, s1, s1 */
    s5 = -s5 + (s0 * s15); /* 0x243a2: vnmls.f32 s5, s0, s15 */
    s6 = -s6 + (s0 * s24); /* 0x243a6: vnmls.f32 s6, s0, s24 */
    goto L245e8; /* 0x243aa: b 0x245e8 */
L243ac: r1 = to_bits(s0); /* 0x243ac: vmov r1, s0 */
    flags_sub(r1, r11, &n, &z, &c, &v); /* 0x243b0: cmp r1, r11 */
    ; /* 0x243b2: itt ls */
    if (!c || z) { fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; } /* 0x243b4: vcmpels.f32 s0, #0 */
    if (!c || z) { n = fn; z = fz; c = fc; v = fv; } /* 0x243b8: vmrsls APSR_nzcv, fpscr */
    if (c) { goto L24418; } /* 0x243bc: bhs 0x24418 */
    s5 = 2.000000e+00f; /* 0x243be: vmov.f32 s5, #2.000000e+00 */
    s13 = s18; /* 0x243c2: vmov.f32 s13, s18 */
    s29 = 0x1.c21ff20000000p+0f; /* 0x243c6: vldr s29, [pc, #-880] */
    s6 = 0x1.4a511a0000000p+1f; /* 0x243ca: vldr s6, [pc, #-880] */
    s0 = (s1 * s1); /* 0x243ce: vmul.f32 s0, s1, s1 */
    s15 = 0x1.b3c3620000000p-2f; /* 0x243d2: vldr s15, [pc, #-884] */
    s27 = 0x1.8e69ae0000000p+0f; /* 0x243d6: vldr s27, [pc, #-884] */
    s25 = 0x1.76d86e0000000p-1f; /* 0x243da: vldr s25, [pc, #-884] */
    s28 = 0x1.a52bd40000000p+0f; /* 0x243de: vldr s28, [pc, #-884] */
    s26 = 0x1.7b22d00000000p+0f; /* 0x243e2: vldr s26, [pc, #-884] */
    s14 = 0x1.ee81460000000p-1f; /* 0x243e6: vldr s14, [pc, #-884] */
    s13 = s13 + (s1 * s5); /* 0x243ea: vmla.f32 s13, s1, s5 */
    s5 = (s1 * s29); /* 0x243ee: vmul.f32 s5, s1, s29 */
    s6 = (s1 * s6); /* 0x243f2: vmul.f32 s6, s1, s6 */
    s5 = s5 - (s0 * s15); /* 0x243f6: vmls.f32 s5, s0, s15 */
    s29 = (s1 / s13); /* 0x243fa: vdiv.f32 s29, s1, s13 */
    s6 = s6 - (s0 * s27); /* 0x243fe: vmls.f32 s6, s0, s27 */
    s5 = s5 - (s29 * s25); /* 0x24402: vmls.f32 s5, s29, s25 */
    s6 = s6 - (s29 * s28); /* 0x24406: vmls.f32 s6, s29, s28 */
    s0 = (s29 * s29); /* 0x2440a: vmul.f32 s0, s29, s29 */
    s5 = -s5 + (s0 * s26); /* 0x2440e: vnmls.f32 s5, s0, s26 */
    s6 = -s6 + (s0 * s14); /* 0x24412: vnmls.f32 s6, s0, s14 */
    goto L245e8; /* 0x24416: b 0x245e8 */
L24418: fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x24418: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2441c: vmrs APSR_nzcv, fpscr */
    if (n != v) { goto L24514; } /* 0x24420: blt 0x24514 */
    r1 = to_bits(s0); /* 0x24422: vmov r1, s0 */
    r12 = 0x3ee66666u; /* 0x24426: ldr.w r12, [pc, #0xdc] */
    flags_sub(r12, r1, &n, &z, &c, &v); /* 0x2442a: cmp r12, r1 */
    if (n != v) { goto L24514; } /* 0x2442c: blt 0x24514 */
    s5 = 2.000000e+00f; /* 0x2442e: vmov.f32 s5, #2.000000e+00 */
    s13 = s18; /* 0x24432: vmov.f32 s13, s18 */
    s29 = 0x1.f8ef340000000p+0f; /* 0x24436: vldr s29, [pc, #-956] */
    s6 = 0x1.ce29c80000000p+2f; /* 0x2443a: vldr s6, [pc, #-956] */
    s13 = s13 + (s0 * s5); /* 0x2443e: vmla.f32 s13, s0, s5 */
    s5 = (s0 * s29); /* 0x24442: vmul.f32 s5, s0, s29 */
    s1 = (s0 * s0); /* 0x24446: vmul.f32 s1, s0, s0 */
    s6 = (s0 * s6); /* 0x2444a: vmul.f32 s6, s0, s6 */
    s15 = 0x1.2f51ac0000000p-1f; /* 0x2444e: vldr s15, [pc, #48] */
    s27 = 0x1.1fd5660000000p+2f; /* 0x24452: vldr s27, [pc, #48] */
    s29 = (s0 / s13); /* 0x24456: vdiv.f32 s29, s0, s13 */
    s5 = s5 - (s1 * s15); /* 0x2445a: vmls.f32 s5, s1, s15 */
    s6 = s6 - (s1 * s27); /* 0x2445e: vmls.f32 s6, s1, s27 */
    s25 = 0x1.e84cae0000000p-1f; /* 0x24462: vldr s25, [pc, #36] */
    s28 = 0x1.8c8b440000000p+2f; /* 0x24466: vldr s28, [pc, #36] */
    s26 = 0x1.b2f8380000000p+0f; /* 0x2446a: vldr s26, [pc, #36] */
    s14 = 0x1.1aa4a80000000p+3f; /* 0x2446e: vldr s14, [pc, #36] */
    s5 = s5 - (s29 * s25); /* 0x24472: vmls.f32 s5, s29, s25 */
    s6 = s6 - (s29 * s28); /* 0x24476: vmls.f32 s6, s29, s28 */
    s0 = (s29 * s29); /* 0x2447a: vmul.f32 s0, s29, s29 */
    goto L2450a; /* 0x2447e: b 0x2450a */
L2450a: s5 = s5 - (s0 * s26); /* 0x2450a: vmls.f32 s5, s0, s26 */
    s6 = s6 - (s0 * s14); /* 0x2450e: vmls.f32 s6, s0, s14 */
    goto L245e8; /* 0x24512: b 0x245e8 */
L24514: r1 = to_bits(s0); /* 0x24514: vmov r1, s0 */
    r1 = r1 + (r8); /* 0x24518: add r1, r8 */
    flags_sub(r1, r9, &n, &z, &c, &v); /* 0x2451a: cmp r1, r9 */
    if (c) { goto L24580; } /* 0x2451c: bhs 0x24580 */
    s30 = (s0 * s7); /* 0x2451e: vmul.f32 s30, s0, s7 */
    s0 = (s0 + s18); /* 0x24522: vadd.f32 s0, s0, s18 */
    s1 = (s1 * s20); /* 0x24526: vmul.f32 s1, s1, s20 */
    s13 = 0x1.2535000000000p-1f; /* 0x2452a: vldr s13, [pc, #-148] */
    s5 = 0x1.1fa1a00000000p-1f; /* 0x2452e: vldr s5, [pc, #-148] */
    s31 = (s0 / s30); /* 0x24532: vdiv.f32 s31, s0, s30 */
    s26 = 0x1.232a060000000p-2f; /* 0x24536: vldr s26, [pc, #-152] */
    s6 = 0x1.1ee6320000000p-1f; /* 0x2453a: vldr s6, [pc, #-152] */
    s5 = s5 + (s1 * s13); /* 0x2453e: vmla.f32 s5, s1, s13 */
    s0 = (s1 * s1); /* 0x24542: vmul.f32 s0, s1, s1 */
    s6 = s6 + (s1 * s26); /* 0x24546: vmla.f32 s6, s1, s26 */
    s14 = 0x1.6298880000000p-1f; /* 0x2454a: vldr s14, [pc, #-164] */
    s27 = 0x1.1c6d1e0000000p-2f; /* 0x2454e: vldr s27, [pc, #-164] */
    s15 = 0x1.6055320000000p+0f; /* 0x24552: vldr s15, [pc, #-164] */
    s5 = s5 - (s0 * s14); /* 0x24556: vmls.f32 s5, s0, s14 */
    s28 = 0x1.0c55860000000p-1f; /* 0x2455a: vldr s28, [pc, #-168] */
    s6 = s6 - (s0 * s27); /* 0x2455e: vmls.f32 s6, s0, s27 */
    s25 = 0x1.6219660000000p+2f; /* 0x24562: vldr s25, [pc, #-172] */
    s29 = 0x1.cc4ef80000000p-3f; /* 0x24566: vldr s29, [pc, #-172] */
    s5 = s5 + (s31 * s15); /* 0x2456a: vmla.f32 s5, s31, s15 */
    s6 = s6 - (s31 * s28); /* 0x2456e: vmls.f32 s6, s31, s28 */
    s0 = (s31 * s31); /* 0x24572: vmul.f32 s0, s31, s31 */
    s5 = s5 - (s0 * s25); /* 0x24576: vmls.f32 s5, s0, s25 */
    s6 = s6 - (s0 * s29); /* 0x2457a: vmls.f32 s6, s0, s29 */
    goto L245e8; /* 0x2457e: b 0x245e8 */
L24580: r1 = to_bits(s0); /* 0x24580: vmov r1, s0 */
    r12 = 0x40a00000u; /* 0x24584: ldr.w r12, [pc, #0x15c] */
    flags_sub(r1, r12, &n, &z, &c, &v); /* 0x24588: cmp r1, r12 */
    if (n != v) { goto L245e8; } /* 0x2458a: blt 0x245e8 */
    s31 = (s0 + s9); /* 0x2458c: vadd.f32 s31, s0, s9 */
    s1 = (s0 * s8); /* 0x24590: vmul.f32 s1, s0, s8 */
    s30 = 0x1.3102360000000p-3f; /* 0x24594: vldr s30, [pc, #-212] */
    s5 = 0x1.6819900000000p-1f; /* 0x24598: vldr s5, [pc, #-212] */
    s13 = (s0 / s31); /* 0x2459c: vdiv.f32 s13, s0, s31 */
    s26 = 0x1.a877ee0000000p-4f; /* 0x245a0: vldr s26, [pc, #-216] */
    s6 = 0x1.022e5e0000000p-1f; /* 0x245a4: vldr s6, [pc, #-216] */
    s5 = s5 + (s1 * s30); /* 0x245a8: vmla.f32 s5, s1, s30 */
    s0 = (s1 * s1); /* 0x245ac: vmul.f32 s0, s1, s1 */
    s6 = s6 + (s1 * s26); /* 0x245b0: vmla.f32 s6, s1, s26 */
    s14 = 0x1.0e06540000000p-5f; /* 0x245b4: vldr s14, [pc, #-228] */
    s27 = 0x1.0242d00000000p-5f; /* 0x245b8: vldr s27, [pc, #-228] */
    s15 = 0x1.2504820000000p-2f; /* 0x245bc: vldr s15, [pc, #-228] */
    s5 = s5 - (s0 * s14); /* 0x245c0: vmls.f32 s5, s0, s14 */
    s28 = 0x1.1aee640000000p-2f; /* 0x245c4: vldr s28, [pc, #-232] */
    s6 = s6 - (s0 * s27); /* 0x245c8: vmls.f32 s6, s0, s27 */
    s25 = 0x1.64ecea0000000p-3f; /* 0x245cc: vldr s25, [pc, #-236] */
    s29 = 0x1.4fd4c00000000p-3f; /* 0x245d0: vldr s29, [pc, #-236] */
    s5 = s5 + (s13 * s15); /* 0x245d4: vmla.f32 s5, s13, s15 */
    s6 = s6 + (s13 * s28); /* 0x245d8: vmla.f32 s6, s13, s28 */
    s0 = (s13 * s13); /* 0x245dc: vmul.f32 s0, s13, s13 */
    s5 = s5 - (s0 * s25); /* 0x245e0: vmls.f32 s5, s0, s25 */
    s6 = s6 - (s0 * s29); /* 0x245e4: vmls.f32 s6, s0, s29 */
L245e8: r1 = sp + (0x18); /* 0x245e8: add r1, sp, #0x18 */
    r1 = r1 + (((uint32_t)r0 << 2)); /* 0x245ea: add.w r1, r1, r0, lsl #2 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x245ee: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x245f0: cmp r0, #0x4 */
    s0 = (s3 * s6); /* 0x245f2: vmul.f32 s0, s3, s6 */
    s0 = s0 + (s2 * s5); /* 0x245f6: vmla.f32 s0, s2, s5 */
    *(float *)(r1 + (0)) = s0; /* 0x245fa: vstr s0, [r1] */
    if (n != v) { goto L242da; } /* 0x245fe: blt.w 0x242da */
    r1 = (uintptr_t)((uint8_t *)state + 368); /* 0x24602: ldr r1, [pc, #0xe4] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x24604: movs r2, #0x90 */
    r11 = r1; /* 0x24606: mov r11, r1 */
    r0 = r11 + (0x10); /* 0x24608: add.w r0, r11, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x2460c: bl 0x238b2 */
    s0 = *(float *)(sp + (24)); /* 0x24610: vldr s0, [sp, #24] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x24614: movs r0, #0x27 */
    *(float *)(r11 + (12)) = s0; /* 0x24616: vstr s0, [r11, #12] */
    s0 = *(float *)(sp + (28)); /* 0x2461a: vldr s0, [sp, #28] */
    *(float *)(r11 + (8)) = s0; /* 0x2461e: vstr s0, [r11, #8] */
    s0 = *(float *)(sp + (32)); /* 0x24622: vldr s0, [sp, #32] */
    *(float *)(r11 + (4)) = s0; /* 0x24626: vstr s0, [r11, #4] */
    s0 = *(float *)(sp + (36)); /* 0x2462a: vldr s0, [sp, #36] */
    *(float *)(r11 + (0)) = s0; /* 0x2462e: vstr s0, [r11] */
    ; /* 0x24632: nop  */
L24634: r1 = r4 + (((uint32_t)r0 << 2)); /* 0x24634: add.w r1, r4, r0, lsl #2 */
    r2 = r11 + (((uint32_t)r0 << 2)); /* 0x24638: add.w r2, r11, r0, lsl #2 */
    s3 = *(float *)(r1 + (0)); /* 0x2463c: vldr s3, [r1] */
    s0 = *(float *)(r2 + (0)); /* 0x24640: vldr s0, [r2] */
    s1 = *(float *)(r1 + (-4)); /* 0x24644: vldr s1, [r1, #-4] */
    s2 = *(float *)(r2 + (-4)); /* 0x24648: vldr s2, [r2, #-4] */
    s17 = s17 + (s3 * s0); /* 0x2464c: vmla.f32 s17, s3, s0 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x24650: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x24652: cmp.w r0, #0xffffffff */
    s17 = s17 + (s1 * s2); /* 0x24656: vmla.f32 s17, s1, s2 */
    if (!z && n == v) { goto L24634; } /* 0x2465a: bgt 0x24634 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x2465c: ldr r0, [pc, #0x8c] */
    r2 = (uintptr_t)((uint8_t *)state + 196); /* 0x2465e: ldr r2, [pc, #0x90] */
    s0 = *(float *)(sp + (44)); /* 0x24660: vldr s0, [sp, #44] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 176); /* 0x24664: ldr r3, [pc, #0x8c] */
    r1 = r2 - (0xc); /* 0x24666: sub.w r1, r2, #0xc */
    *(float *)(r0 + (12)) = s0; /* 0x2466a: vstr s0, [r0, #12] */
    *(float *)(r2 + (0)) = s17; /* 0x2466e: vstr s17, [r2] */
    r0 = *(AliasWord *)(sp + (0x28)); /* 0x24672: ldr r0, [sp, #0x28] */
    s1 = *(float *)(r2 + (4)); /* 0x24674: vldr s1, [r2, #4] */
    s6 = *(float *)(r2 + (8)); /* 0x24678: vldr s6, [r2, #8] */
    s0 = *(float *)(r0 + (0)); /* 0x2467c: vldr s0, [r0] */
    s8 = *(float *)(r0 + (4)); /* 0x24680: vldr s8, [r0, #4] */
    s7 = *(float *)(r0 + (8)); /* 0x24684: vldr s7, [r0, #8] */
    s0 = (s17 * s0); /* 0x24688: vmul.f32 s0, s17, s0 */
    s4 = *(float *)(r3 + (0)); /* 0x2468c: vldr s4, [r3] */
    s2 = *(float *)(r1 + (4)); /* 0x24690: vldr s2, [r1, #4] */
    s5 = *(float *)(r3 + (4)); /* 0x24694: vldr s5, [r3, #4] */
    s0 = s0 + (s1 * s8); /* 0x24698: vmla.f32 s0, s1, s8 */
    s3 = *(float *)(r1 + (8)); /* 0x2469c: vldr s3, [r1, #8] */
    s0 = s0 + (s6 * s7); /* 0x246a0: vmla.f32 s0, s6, s7 */
    s0 = s0 - (s2 * s4); /* 0x246a4: vmls.f32 s0, s2, s4 */
    s0 = s0 - (s3 * s5); /* 0x246a8: vmls.f32 s0, s3, s5 */
    *(float *)(r1 + (0)) = s0; /* 0x246ac: vstr s0, [r1] */
    *(float *)(r2 + (8)) = s1; /* 0x246b0: vstr s1, [r2, #8] */
    *(float *)(r2 + (4)) = s17; /* 0x246b4: vstr s17, [r2, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x246b8: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x246bc: vstr s0, [r1, #4] */
    s1 = *(float *)(sp + (4)); /* 0x246c0: vldr s1, [sp, #4] */
    s0 = (s0 * s1); /* 0x246c4: vmul.f32 s0, s0, s1 */
    *(float *)(r6 + (0)) = s0; /* 0x246c8: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x246cc: vstr s0, [r6, #4] */
L246d0: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x246d0: adds r5, r5, #0x2 */
    flags_sub(r5, r7, &n, &z, &c, &v); /* 0x246d2: cmp r5, r7 */
    if (n != v) { goto L23cb4; } /* 0x246d4: blt.w 0x23cb4 */
    ; /* 0x246da: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x246e0: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
