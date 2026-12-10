/* C transcription of GreenDrive. Stock FX1 SHA-256: fbf13f745c579e32145f6fa9108bdd28927da6ddb62bf59a0c776681c7771fa5 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[192];

#include "../stock_drive_exp.h"
static const float knob_curve[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x1.4f8b580000000p-17f, 0x1.4f8b580000000p-16f, 0x1.f751040000000p-16f, 0x1.f751040000000p-15f,
    0x1.797cc40000000p-14f, 0x1.10a1380000000p-13f, 0x1.797cc40000000p-13f, 0x1.f751040000000p-13f,
    0x1.4f8b580000000p-12f, 0x1.a36e2e0000000p-12f, 0x1.0624de0000000p-11f, 0x1.3fd0d00000000p-11f,
    0x1.7ebaf20000000p-11f, 0x1.c8216c0000000p-11f, 0x1.0e02220000000p-10f, 0x1.37f38c0000000p-10f,
    0x1.69c23c0000000p-10f, 0x1.9e30020000000p-10f, 0x1.d53cde0000000p-10f, 0x1.08c3f40000000p-9f,
    0x1.2988900000000p-9f, 0x1.4cec420000000p-9f, 0x1.72ef0a0000000p-9f, 0x1.9a41600000000p-9f,
    0x1.c432ca0000000p-9f, 0x1.f212d80000000p-9f, 0x1.10a1380000000p-8f, 0x1.2988900000000p-8f,
    0x1.43bf720000000p-8f, 0x1.5f45e00000000p-8f, 0x1.7c1bda0000000p-8f, 0x1.9ae9240000000p-8f,
    0x1.ba5e360000000p-8f, 0x1.dbca960000000p-8f, 0x1.fe86840000000p-8f, 0x1.1148fe0000000p-7f,
    0x1.244a620000000p-7f, 0x1.37f38c0000000p-7f, 0x1.4c447c0000000p-7f, 0x1.613d320000000p-7f,
    0x1.7731900000000p-7f, 0x1.8e21960000000p-7f, 0x1.a5b9620000000p-7f, 0x1.bdf8f40000000p-7f,
    0x1.d7342e0000000p-7f, 0x1.f1172e0000000p-7f, 0x1.05faec0000000p-6f, 0x1.13e8140000000p-6f,
    0x1.2229200000000p-6f, 0x1.30e8000000000p-6f, 0x1.4024b40000000p-6f, 0x1.4fb54a0000000p-6f,
    0x1.5fc3b40000000p-6f, 0x1.704ff40000000p-6f, 0x1.8130160000000p-6f, 0x1.92b7fe0000000p-6f,
    0x1.a493c80000000p-6f, 0x1.b6ed680000000p-6f, 0x1.c9c4da0000000p-6f, 0x1.dd1a220000000p-6f,
    0x1.f0c34c0000000p-6f, 0x1.028a1e0000000p-5f, 0x1.0cf1800000000p-5f, 0x1.1797cc0000000p-5f,
    0x1.22680a0000000p-5f, 0x1.2d8c2a0000000p-5f, 0x1.38ef340000000p-5f, 0x1.44912a0000000p-5f,
    0x1.5072080000000p-5f, 0x1.5ca6ca0000000p-5f, 0x1.69057e0000000p-5f, 0x1.75b8140000000p-5f,
    0x1.82949a0000000p-5f, 0x1.8fd9fe0000000p-5f, 0x1.9d49520000000p-5f, 0x1.aaf7900000000p-5f,
    0x1.b8f9b20000000p-5f, 0x1.c74fb60000000p-5f, 0x1.d5cfaa0000000p-5f, 0x1.e4a3840000000p-5f,
    0x1.f3b6460000000p-5f, 0x1.018e760000000p-4f, 0x1.09613e0000000p-4f, 0x1.115df60000000p-4f,
    0x1.197a240000000p-4f, 0x1.21b5c80000000p-4f, 0x1.2a1b5c0000000p-4f, 0x1.32aae20000000p-4f,
    0x1.3b59de0000000p-4f, 0x1.44284e0000000p-4f, 0x1.4d2b2c0000000p-4f, 0x1.5643020000000p-4f,
    0x1.5f8f480000000p-4f, 0x1.68fb000000000p-4f, 0x1.7290ac0000000p-4f, 0x1.7c45cc0000000p-4f,
    0x1.8624de0000000p-4f, 0x1.902de00000000p-4f, 0x1.9a60d40000000p-4f, 0x1.a4b33e0000000p-4f,
    0x1.af2f980000000p-4f, 0x1.b9d5e40000000p-4f, 0x1.c4a6220000000p-4f, 0x1.cfa0520000000p-4f,
    0x1.dab9f60000000p-4f, 0x1.e5fd8a0000000p-4f, 0x1.f16b120000000p-4f, 0x1.fd028a0000000p-4f,
    0x1.0461fa0000000p-3f, 0x1.0a57a80000000p-3f, 0x1.10624e0000000p-3f, 0x1.1681ec0000000p-3f,
    0x1.1cb6840000000p-3f, 0x1.2300140000000p-3f, 0x1.295e9e0000000p-3f, 0x1.2fd2200000000p-3f,
    0x1.365a9a0000000p-3f, 0x1.3cf80e0000000p-3f, 0x1.43aa7a0000000p-3f, 0x1.4a71de0000000p-3f,
    0x1.51537a0000000p-3f, 0x1.5844d00000000p-3f, 0x1.5f505e0000000p-3f, 0x1.6670e20000000p-3f,
    0x1.6da6620000000p-3f, 0x1.74f6160000000p-3f, 0x1.7c55860000000p-3f, 0x1.83cf2c0000000p-3f,
    0x1.8b5dcc0000000p-3f, 0x1.9306a20000000p-3f, 0x1.9abf340000000p-3f, 0x1.a291fc0000000p-3f,
    0x1.aa7efa0000000p-3f, 0x1.b27bb20000000p-3f, 0x1.ba92a40000000p-3f, 0x1.c2c3ca0000000p-3f,
    0x1.cb09ea0000000p-3f, 0x1.d365020000000p-3f, 0x1.dbda520000000p-3f, 0x1.e4649a0000000p-3f,
    0x1.ed03da0000000p-3f, 0x1.f5bd520000000p-3f, 0x1.fe91000000000p-3f, 0x1.03bcd40000000p-2f,
    0x1.083e420000000p-2f, 0x1.0cca2e0000000p-2f, 0x1.1160960000000p-2f, 0x1.1606b80000000p-2f,
    0x1.1ab7560000000p-2f, 0x1.1f72720000000p-2f, 0x1.243aa80000000p-2f, 0x1.290ffa0000000p-2f,
    0x1.2defc80000000p-2f, 0x1.32dcb20000000p-2f, 0x1.37d6b60000000p-2f, 0x1.3cdb380000000p-2f,
    0x1.41ecd40000000p-2f, 0x1.470b8c0000000p-2f, 0x1.4c37600000000p-2f, 0x1.516db00000000p-2f,
    0x1.56b11c0000000p-2f, 0x1.5c01a40000000p-2f, 0x1.615ca60000000p-2f, 0x1.66c7640000000p-2f,
    0x1.6c3c9e0000000p-2f, 0x1.71bef40000000p-2f, 0x1.774e660000000p-2f, 0x1.7ceaf20000000p-2f,
    0x1.82949a0000000p-2f, 0x1.8848be0000000p-2f, 0x1.8e0c9e0000000p-2f, 0x1.93daf80000000p-2f,
    0x1.99b90e0000000p-2f, 0x1.9fa1a00000000p-2f, 0x1.a599ee0000000p-2f, 0x1.ab9cb60000000p-2f,
    0x1.b1ac9a0000000p-2f, 0x1.b7cc3a0000000p-2f, 0x1.bdf6560000000p-2f, 0x1.c42d8c0000000p-2f,
    0x1.ca747e0000000p-2f, 0x1.d0c5ec0000000p-2f, 0x1.d727140000000p-2f, 0x1.dd95580000000p-2f,
    0x1.e40e180000000p-2f, 0x1.ea96920000000p-2f, 0x1.f12c280000000p-2f, 0x1.f7d1780000000p-2f,
    0x1.fe81460000000p-2f, 0x1.02a0660000000p-1f, 0x1.0605680000000p-1f, 0x1.0972480000000p-1f,
    0x1.0ce5b40000000p-1f, 0x1.1060fe0000000p-1f, 0x1.13e2d60000000p-1f, 0x1.1769ec0000000p-1f,
    0x1.1afa300000000p-1f, 0x1.1e8fb00000000p-1f, 0x1.222d0e0000000p-1f, 0x1.25d0fa0000000p-1f,
    0x1.297b740000000p-1f, 0x1.2d2dcc0000000p-1f, 0x1.30e6b00000000p-1f, 0x1.34a7720000000p-1f,
    0x1.386ec20000000p-1f, 0x1.3c3c9e0000000p-1f, 0x1.40125a0000000p-1f, 0x1.43eea20000000p-1f,
    0x1.47d1780000000p-1f, 0x1.4bbc2c0000000p-1f, 0x1.4fad6c0000000p-1f, 0x1.53a68c0000000p-1f,
    0x1.57a7860000000p-1f, 0x1.5baf100000000p-1f, 0x1.5fbd280000000p-1f, 0x1.63d31c0000000p-1f,
    0x1.67ef9e0000000p-1f, 0x1.6c13fe0000000p-1f, 0x1.70403a0000000p-1f, 0x1.7473040000000p-1f,
    0x1.78adac0000000p-1f, 0x1.7ceee00000000p-1f, 0x1.8137f40000000p-1f, 0x1.8587940000000p-1f,
    0x1.89df120000000p-1f, 0x1.8e3e6c0000000p-1f, 0x1.92a5a40000000p-1f, 0x1.97136a0000000p-1f,
    0x1.9b890e0000000p-1f, 0x1.a0053e0000000p-1f, 0x1.a4894c0000000p-1f, 0x1.a915380000000p-1f,
    0x1.ada9000000000p-1f, 0x1.b243560000000p-1f, 0x1.b6e6da0000000p-1f, 0x1.bb90ea0000000p-1f,
    0x1.c0418a0000000p-1f, 0x1.c4fb540000000p-1f, 0x1.c9bbae0000000p-1f, 0x1.ce83e40000000p-1f,
    0x1.d353f80000000p-1f, 0x1.d82be80000000p-1f, 0x1.dd0bb60000000p-1f, 0x1.e1f3620000000p-1f,
    0x1.e6e19c0000000p-1f, 0x1.ebd7b20000000p-1f, 0x1.f0d6f60000000p-1f, 0x1.f5dcc60000000p-1f,
    0x1.faea740000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
};
static const float level_scale_and_fir[] = {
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
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s16 = 0, s17 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x2411c: push {r4, r5, r6, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x2411e: ldr r2, [pc, #0x2e8] */
    r3 = (uintptr_t)((const uint8_t *)level_scale_and_fir + 0); /* 0x24120: ldr r3, [pc, #0x2ec] */
    ; /* 0x24122: vpush {d8} */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x24126: ldrh r1, [r0] */
    r1 = r2 + (((uint32_t)r1 << 2)); /* 0x24128: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x2412c: ldr r2, [pc, #0x2dc] */
    s17 = *(float *)(r1 + (0)); /* 0x2412e: vldr s17, [r1] */
    *(float *)(r2 + (16)) = s17; /* 0x24132: vstr s17, [r2, #16] */
    r1 = *(uint16_t *)(r0 + (0x2)); /* 0x24136: ldrh r1, [r0, #0x2] */
    s1 = *(float *)(r3 + (0)); /* 0x24138: vldr s1, [r3] */
    s0 = from_bits(r1); /* 0x2413c: vmov s0, r1 */
    r1 = r3; /* 0x24140: mov r1, r3 */
    s0 = (float)to_bits(s0); /* 0x24142: vcvt.f32.u32 s0, s0 */
    s16 = (s0 * s1); /* 0x24146: vmul.f32 s16, s0, s1 */
    *(float *)(r2 + (24)) = s16; /* 0x2414a: vstr s16, [r2, #24] */
    r0 = *(uint16_t *)(r0 + (0x4)); /* 0x2414e: ldrh r0, [r0, #0x4] */
    s1 = *(float *)(r1 + (0)); /* 0x24150: vldr s1, [r1] */
    s0 = from_bits(r0); /* 0x24154: vmov s0, r0 */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x24158: movs r0, #0x0 */
    s2 = (float)to_bits(s0); /* 0x2415a: vcvt.f32.u32 s2, s0 */
    s3 = 0x0.0p+0f; /* 0x2415e: vldr s3, [pc, #692] */
    s0 = 0x0.0p+0f; /* 0x24162: vldr s0, [pc, #688] */
    r1 = (uintptr_t)((uint8_t *)state + 84); /* 0x24166: ldr r1, [pc, #0x2b0] */
    s1 = (s2 * s1); /* 0x24168: vmul.f32 s1, s2, s1 */
    *(float *)(r2 + (32)) = s1; /* 0x2416c: vstr s1, [r2, #32] */
    *(float *)(r2 + (4)) = s3; /* 0x24170: vstr s3, [r2, #4] */
    *(float *)(r2 + (8)) = s0; /* 0x24174: vstr s0, [r2, #8] */
    *(AliasWord *)(r1 + (0xc)) = r0; /* 0x24178: str r0, [r1, #0xc] */
    *(AliasWord *)(r1 + (0x10)) = r0; /* 0x2417a: str r0, [r1, #0x10] */
    *(AliasWord *)(r1 + (0x14)) = r0; /* 0x2417c: str r0, [r1, #0x14] */
    *(AliasWord *)(r1 + (0x18)) = r0; /* 0x2417e: str r0, [r1, #0x18] */
    *(AliasWord *)(r1 + (0x1c)) = r0; /* 0x24180: str r0, [r1, #0x1c] */
    *(AliasWord *)(r1 + (0x20)) = r0; /* 0x24182: str r0, [r1, #0x20] */
    *(AliasWord *)(r2 + (0x34)) = r0; /* 0x24184: str r0, [r2, #0x34] */
    *(AliasWord *)(r2 + (0x38)) = r0; /* 0x24186: str r0, [r2, #0x38] */
    *(AliasWord *)(r2 + (0x3c)) = r0; /* 0x24188: str r0, [r2, #0x3c] */
    *(AliasWord *)(r2 + (0x40)) = r0; /* 0x2418a: str r0, [r2, #0x40] */
    *(AliasWord *)(r1 + (0x3c)) = r0; /* 0x2418c: str r0, [r1, #0x3c] */
    *(AliasWord *)(r1 + (0x40)) = r0; /* 0x2418e: str r0, [r1, #0x40] */
    *(AliasWord *)(r1 + (0x44)) = r0; /* 0x24190: str r0, [r1, #0x44] */
    *(AliasWord *)(r1 + (0x48)) = r0; /* 0x24192: str r0, [r1, #0x48] */
    *(AliasWord *)(r1 + (0x4c)) = r0; /* 0x24194: str r0, [r1, #0x4c] */
    *(AliasWord *)(r1 + (0x50)) = r0; /* 0x24196: str r0, [r1, #0x50] */
    *(AliasWord *)(r1 + (0x6c)) = r0; /* 0x24198: str r0, [r1, #0x6c] */
    *(AliasWord *)(r1 + (0x70)) = r0; /* 0x2419a: str r0, [r1, #0x70] */
    *(AliasWord *)(r1 + (0x74)) = r0; /* 0x2419c: str r0, [r1, #0x74] */
    *(AliasWord *)(r1 + (0x78)) = r0; /* 0x2419e: str r0, [r1, #0x78] */
    *(AliasWord *)(r1 + (0x7c)) = r0; /* 0x241a0: str r0, [r1, #0x7c] */
    *(AliasWord *)(r1 + (0x80)) = r0; /* 0x241a2: str.w r0, [r1, #0x80] */
    *(AliasWord *)(r1 + (0x90)) = r0; /* 0x241a6: str.w r0, [r1, #0x90] */
    *(AliasWord *)(r1 + (0x94)) = r0; /* 0x241aa: str.w r0, [r1, #0x94] */
    *(AliasWord *)(r1 + (0x98)) = r0; /* 0x241ae: str.w r0, [r1, #0x98] */
    *(AliasWord *)(r1 + (0x9c)) = r0; /* 0x241b2: str.w r0, [r1, #0x9c] */
    *(AliasWord *)(r1 + (0xa0)) = r0; /* 0x241b6: str.w r0, [r1, #0xa0] */
    *(AliasWord *)(r1 + (0xa4)) = r0; /* 0x241ba: str.w r0, [r1, #0xa4] */
    *(AliasWord *)(r1 + (0xb4)) = r0; /* 0x241be: str.w r0, [r1, #0xb4] */
    *(AliasWord *)(r1 + (0xb8)) = r0; /* 0x241c2: str.w r0, [r1, #0xb8] */
    *(AliasWord *)(r1 + (0xbc)) = r0; /* 0x241c6: str.w r0, [r1, #0xbc] */
    *(AliasWord *)(r1 + (0xc0)) = r0; /* 0x241ca: str.w r0, [r1, #0xc0] */
    *(AliasWord *)(r1 + (0xc4)) = r0; /* 0x241ce: str.w r0, [r1, #0xc4] */
    *(AliasWord *)(r1 + (0xc8)) = r0; /* 0x241d2: str.w r0, [r1, #0xc8] */
    *(AliasWord *)(r1 + (0xe4)) = r0; /* 0x241d6: str.w r0, [r1, #0xe4] */
    *(AliasWord *)(r1 + (0xe8)) = r0; /* 0x241da: str.w r0, [r1, #0xe8] */
    *(AliasWord *)(r1 + (0xec)) = r0; /* 0x241de: str.w r0, [r1, #0xec] */
    *(AliasWord *)(r1 + (0xf0)) = r0; /* 0x241e2: str.w r0, [r1, #0xf0] */
    *(AliasWord *)(r1 + (0xf4)) = r0; /* 0x241e6: str.w r0, [r1, #0xf4] */
    *(AliasWord *)(r1 + (0xf8)) = r0; /* 0x241ea: str.w r0, [r1, #0xf8] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x241ee: movs r1, #0xa0 */
    r0 = (uintptr_t)((uint8_t *)state + 336); /* 0x241f0: ldr r0, [pc, #0x228] */
    memset((void*)r0, 0, r1); /* 0x241f2: bl 0x2392c */
    s0 = 0x1.f818800000000p-1f; /* 0x241f6: vldr s0, [pc, #552] */
    s1 = -0x1.c154f20000000p+0f; /* 0x241fa: vldr s1, [pc, #552] */
    s2 = 0x1.8abed60000000p-1f; /* 0x241fe: vldr s2, [pc, #552] */
    s3 = -0x1.c7e9ee0000000p+0f; /* 0x24202: vldr s3, [pc, #552] */
    s4 = 0x1.90493a0000000p-1f; /* 0x24206: vldr s4, [pc, #552] */
    s5 = 0x1.ff6b900000000p-1f; /* 0x2420a: vldr s5, [pc, #552] */
    s6 = -0x1.ff6b900000000p-1f; /* 0x2420e: vldr s6, [pc, #552] */
    s7 = -0x1.fed7200000000p-1f; /* 0x24212: vldr s7, [pc, #552] */
    r0 = (uintptr_t)((uint8_t *)state + 84); /* 0x24216: ldr r0, [pc, #0x200] */
    *(float *)(r0 + (0)) = s0; /* 0x24218: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x2421c: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x24220: vstr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 36); /* 0x24224: ldr r0, [pc, #0x218] */
    *(float *)(r0 + (0)) = s3; /* 0x24226: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x2422a: vstr s4, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x2422e: adds r0, #0x8 */
    *(float *)(r0 + (0)) = s5; /* 0x24230: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x24234: vstr s6, [r0, #4] */
    flags_sub(r0, 0x2c, &n, &z, &c, &v); r0 = r0 - (0x2c); /* 0x24238: subs r0, #0x2c */
    *(float *)(r0 + (0)) = s7; /* 0x2423a: vstr s7, [r0] */
    s3 = 0x1.6feda60000000p+5f; /* 0x2423e: vldr s3, [pc, #516] */
    s1 = 0x1.48af740000000p+2f; /* 0x24242: vldr s1, [pc, #516] */
    s2 = -0x1.e701100000000p+0f; /* 0x24246: vldr s2, [pc, #516] */
    s0 = 0x1.347c4c0000000p-3f; /* 0x2424a: vldr s0, [pc, #516] */
    s1 = s1 + (s17 * s3); /* 0x2424e: vmla.f32 s1, s17, s3 */
    s7 = -0x1.60b59e0000000p+5f; /* 0x24252: vldr s7, [pc, #512] */
    s3 = 0x1.397d020000000p+2f; /* 0x24256: vldr s3, [pc, #512] */
    s5 = 0x1.17dee00000000p-1f; /* 0x2425a: vldr s5, [pc, #512] */
    s6 = 0x1.ce021e0000000p-1f; /* 0x2425e: vldr s6, [pc, #512] */
    s4 = 0x1.3c96b20000000p-2f; /* 0x24262: vldr s4, [pc, #512] */
    s0 = -s0 + (s17 * s2); /* 0x24266: vnmls.f32 s0, s17, s2 */
    r0 = (uintptr_t)((uint8_t *)state + 120); /* 0x2426a: ldr r0, [pc, #0x1fc] */
    s3 = -s3 + (s17 * s7); /* 0x2426c: vnmls.f32 s3, s17, s7 */
    s4 = -s4 + (s17 * s6); /* 0x24270: vnmls.f32 s4, s17, s6 */
    s5 = (s17 + s5); /* 0x24274: vadd.f32 s5, s17, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x24278: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x2427c: vstr s0, [r0, #4] */
    r1 = r0 + (0xc); /* 0x24280: add.w r1, r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x24284: vstr s3, [r0, #8] */
    *(float *)(r1 + (0)) = s5; /* 0x24288: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x2428c: vstr s0, [r1, #4] */
    *(float *)(r1 + (8)) = s4; /* 0x24290: vstr s4, [r1, #8] */
    s3 = 0x1.8f88240000000p-5f; /* 0x24294: vldr s3, [pc, #468] */
    s1 = 0x1.a382260000000p-5f; /* 0x24298: vldr s1, [pc, #468] */
    s2 = -0x1.8f88240000000p-5f; /* 0x2429c: vldr s2, [pc, #468] */
    s5 = -0x1.e488400000000p+0f; /* 0x242a0: vldr s5, [pc, #468] */
    s4 = 0x1.c9107c0000000p-1f; /* 0x242a4: vldr s4, [pc, #468] */
    s0 = (s16 * s16); /* 0x242a8: vmul.f32 s0, s16, s16 */
    s10 = 0x1.fec0620000000p-1f; /* 0x242ac: vldr s10, [pc, #464] */
    s7 = 0x1.e488400000000p+0f; /* 0x242b0: vldr s7, [pc, #464] */
    s6 = 0x1.ca501a0000000p-1f; /* 0x242b4: vldr s6, [pc, #464] */
    s3 = (s0 * s3); /* 0x242b8: vmul.f32 s3, s0, s3 */
    s2 = (s0 * s2); /* 0x242bc: vmul.f32 s2, s0, s2 */
    s5 = (s0 * s5); /* 0x242c0: vmul.f32 s5, s0, s5 */
    s4 = (s0 * s4); /* 0x242c4: vmul.f32 s4, s0, s4 */
    s8 = 0x1.5b28b20000000p-11f; /* 0x242c8: vldr s8, [pc, #448] */
    s9 = 0x1.aec37c0000000p-12f; /* 0x242cc: vldr s9, [pc, #448] */
    s11 = 0x1.0665340000000p-6f; /* 0x242d0: vldr s11, [pc, #448] */
    s12 = 0x1.5094ae0000000p-6f; /* 0x242d4: vldr s12, [pc, #448] */
    s13 = 0x1.4cfb1a0000000p-8f; /* 0x242d8: vldr s13, [pc, #448] */
    s0 = s0 - (s16 * s10); /* 0x242dc: vmls.f32 s0, s16, s10 */
    s3 = s3 - (s16 * s1); /* 0x242e0: vmls.f32 s3, s16, s1 */
    s2 = s2 + (s16 * s1); /* 0x242e4: vmla.f32 s2, s16, s1 */
    s5 = s5 + (s16 * s7); /* 0x242e8: vmla.f32 s5, s16, s7 */
    s4 = s4 - (s16 * s6); /* 0x242ec: vmls.f32 s4, s16, s6 */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x242f0: adds r0, #0x30 */
    s1 = -0x1.078de20000000p-12f; /* 0x242f2: vldr s1, [pc, #428] */
    s3 = (s3 - s8); /* 0x242f6: vsub.f32 s3, s3, s8 */
    s0 = (s0 - s11); /* 0x242fa: vsub.f32 s0, s0, s11 */
    s2 = (s2 + s9); /* 0x242fe: vadd.f32 s2, s2, s9 */
    s5 = (s5 + s12); /* 0x24302: vadd.f32 s5, s5, s12 */
    s4 = (s4 - s13); /* 0x24306: vsub.f32 s4, s4, s13 */
    *(float *)(r0 + (0)) = s3; /* 0x2430a: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x2430e: vstr s1, [r0, #4] */
    r1 = r0 + (0xc); /* 0x24312: add.w r1, r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x24316: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s0; /* 0x2431a: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x2431e: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s4; /* 0x24322: vstr s4, [r1, #8] */
    s0 = 0x1.1532280000000p-1f; /* 0x24326: vldr s0, [pc, #380] */
    r1 = r0 + (0x30); /* 0x2432a: add.w r1, r0, #0x30 */
    s1 = 0x1.d0872a0000000p-3f; /* 0x2432e: vldr s1, [pc, #376] */
    s2 = 0x1.7b9ae00000000p-5f; /* 0x24332: vldr s2, [pc, #376] */
    s3 = 0x1.9dfd9c0000000p-1f; /* 0x24336: vldr s3, [pc, #376] */
    r3 = (uintptr_t)((uint8_t *)state + 68); /* 0x2433a: ldr r3, [pc, #0x178] */
    s4 = 0x1.8e2cae0000000p-2f; /* 0x2433c: vldr s4, [pc, #376] */
    s5 = 0x1.d13ef60000000p+1f; /* 0x24340: vldr s5, [pc, #376] */
    flags_add(r0, 0x54, &n, &z, &c, &v); r0 = r0 + (0x54); /* 0x24344: adds r0, #0x54 */
    s6 = 0x1.dffec20000000p+0f; /* 0x24346: vldr s6, [pc, #376] */
    s7 = 0x1.b313520000000p-3f; /* 0x2434a: vldr s7, [pc, #376] */
    s8 = 0x1.edd6140000000p-1f; /* 0x2434e: vldr s8, [pc, #376] */
    r2 = r3 + (0x8); /* 0x24352: add.w r2, r3, #0x8 */
    s9 = 0x1.faf7ee0000000p-4f; /* 0x24356: vldr s9, [pc, #372] */
    *(float *)(r1 + (0)) = s0; /* 0x2435a: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x2435e: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x24362: vstr s2, [r1, #8] */
    *(float *)(r3 + (0)) = s3; /* 0x24366: vstr s3, [r3] */
    *(float *)(r3 + (4)) = s4; /* 0x2436a: vstr s4, [r3, #4] */
    *(float *)(r0 + (0)) = s5; /* 0x2436e: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x24372: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x24376: vstr s7, [r0, #8] */
    *(float *)(r2 + (0)) = s8; /* 0x2437a: vstr s8, [r2] */
    *(float *)(r2 + (4)) = s9; /* 0x2437e: vstr s9, [r2, #4] */
    s17 = 0x1.da28e00000000p+0f; /* 0x24382: vldr s17, [pc, #332] */
    s0 = s17; /* 0x24386: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, false); /* 0x2438a: bl 0x23e00 */
    s1 = 0x1.69fbe80000000p+0f; /* 0x2438e: vldr s1, [pc, #324] */
    s16 = (s0 / s1); /* 0x24392: vdiv.f32 s16, s0, s1 */
    s0 = s17; /* 0x24396: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x2439a: bl 0x23ac8 */
    s2 = 1.000000e+00f; /* 0x2439e: vmov.f32 s2, #1.000000e+00 */
    s1 = 5.000000e-01f; /* 0x243a2: vmov.f32 s1, #5.000000e-01 */
    s0 = (s2 - s0); /* 0x243a6: vsub.f32 s0, s2, s0 */
    r5 = (uintptr_t)((uint8_t *)state + 288); /* 0x243aa: ldr r5, [pc, #0x12c] */
    s0 = (s0 * s1); /* 0x243ac: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (0)) = s0; /* 0x243b0: vstr s0, [r5] */
    s0 = s17; /* 0x243b4: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x243b8: bl 0x23ac8 */
    s1 = 1.000000e+00f; /* 0x243bc: vmov.f32 s1, #1.000000e+00 */
    r4 = r5 + (0xc); /* 0x243c0: add.w r4, r5, #0xc */
    s0 = (s1 - s0); /* 0x243c4: vsub.f32 s0, s1, s0 */
    s1 = 1.000000e+00f; /* 0x243c8: vmov.f32 s1, #1.000000e+00 */
    *(float *)(r5 + (4)) = s0; /* 0x243cc: vstr s0, [r5, #4] */
    s0 = *(float *)(r5 + (0)); /* 0x243d0: vldr s0, [r5] */
    s1 = (s16 + s1); /* 0x243d4: vadd.f32 s1, s16, s1 */
    *(float *)(r5 + (8)) = s0; /* 0x243d8: vstr s0, [r5, #8] */
    s0 = s17; /* 0x243dc: vmov.f32 s0, s17 */
    *(float *)(r4 + (0)) = s1; /* 0x243e0: vstr s1, [r4] */
    s0 = stock_lfo(s0, true); /* 0x243e4: bl 0x23ac8 */
    s2 = -2.000000e+00f; /* 0x243e8: vmov.f32 s2, #-2.000000e+00 */
    s1 = 1.000000e+00f; /* 0x243ec: vmov.f32 s1, #1.000000e+00 */
    s0 = (s0 * s2); /* 0x243f0: vmul.f32 s0, s0, s2 */
    s1 = (s1 - s16); /* 0x243f4: vsub.f32 s1, s1, s16 */
    *(float *)(r4 + (4)) = s0; /* 0x243f8: vstr s0, [r4, #4] */
    *(float *)(r4 + (8)) = s1; /* 0x243fc: vstr s1, [r4, #8] */
    ; /* 0x24400: vpop {d8} */
    return; /* 0x24404: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x244dc: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x244e0: ldr r5, [pc, #0x3fc] */
    r9 = r1; /* 0x244e2: mov r9, r1 */
    r10 = r0; /* 0x244e4: mov r10, r0 */
    r0 = (uintptr_t)((const uint8_t *)level_scale_and_fir + 0); /* 0x244e6: ldr r0, [pc, #0x3fc] */
    ; /* 0x244e8: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x244ec: ldrh r1, [r2] */
    s20 = 0x0.0p+0f; /* 0x244ee: vldr s20, [pc, #1016] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x244f2: ldr r3, [pc, #0x3f8] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x244f4: movs r4, #0x0 */
    r11 = (uintptr_t)on;
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x244fa: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x244fe: vldr s0, [r1] */
    *(float *)(r5 + (12)) = s0; /* 0x24502: vstr s0, [r5, #12] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x24506: ldrh r1, [r2, #0x2] */
    s1 = *(float *)(r0 + (0)); /* 0x24508: vldr s1, [r0] */
    s0 = from_bits(r1); /* 0x2450c: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x24510: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x24514: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (20)) = s0; /* 0x24518: vstr s0, [r5, #20] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x2451c: ldrh r1, [r2, #0x4] */
    s0 = from_bits(r1); /* 0x2451e: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x24522: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x24526: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (28)) = s0; /* 0x2452a: vstr s0, [r5, #28] */
    s1 = *(float *)(r5 + (32)); /* 0x2452e: vldr s1, [r5, #32] */
    s2 = 0x1.47ae140000000p-8f; /* 0x24532: vldr s2, [pc, #956] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24536: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2453a: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24568; } /* 0x2453e: beq 0x24568 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24540: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24544: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L2455a; } /* 0x24548: ble 0x2455a */
    s1 = (s1 + s2); /* 0x2454a: vadd.f32 s1, s1, s2 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x2454e: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24552: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L2456c; } /* 0x24556: ble 0x2456c */
    goto L24568; /* 0x24558: b 0x24568 */
L2455a: s1 = (s1 - s2); /* 0x2455a: vsub.f32 s1, s1, s2 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x2455e: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24562: vmrs APSR_nzcv, fpscr */
    if (c) { goto L2456c; } /* 0x24566: bhs 0x2456c */
L24568: s1 = s0; /* 0x24568: vmov.f32 s1, s0 */
L2456c: flags_sub(r9, 0x0, &n, &z, &c, &v); /* 0x2456c: cmp.w r9, #0x0 */
    *(float *)(r5 + (32)) = s1; /* 0x24570: vstr s1, [r5, #32] */
    ; /* 0x24574: itt le */
    ; /* 0x24576: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x2457a: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s21 = 0x1.397d020000000p+2f; /* 0x2457e: vldr s21, [pc, #884] */
    s23 = 0x1.17dee00000000p-1f; /* 0x24582: vldr s23, [pc, #884] */
    s24 = 0x1.ce021e0000000p-1f; /* 0x24586: vldr s24, [pc, #884] */
    s22 = 0x1.3c96b20000000p-2f; /* 0x2458a: vldr s22, [pc, #884] */
    s18 = 0x1.a382260000000p-5f; /* 0x2458e: vldr s18, [pc, #884] */
    s17 = 1.000000e+00f; /* 0x24592: vmov.f32 s17, #1.000000e+00 */
    ; /* 0x24596: nop  */
L24598: r0 = *(uint8_t *)(r11 + (0)); /* 0x24598: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x2459c: cmp r0, #0x0 */
    if (z) { goto L24b6c; } /* 0x2459e: beq.w 0x24b6c */
    s1 = *(float *)(r5 + (16)); /* 0x245a2: vldr s1, [r5, #16] */
    s0 = *(float *)(r5 + (12)); /* 0x245a6: vldr s0, [r5, #12] */
    r8 = r10 + (((uint32_t)r4 << 2)); /* 0x245aa: add.w r8, r10, r4, lsl #2 */
    s3 = *(float *)(r8 + (0)); /* 0x245ae: vldr s3, [r8] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x245b2: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x245b6: vmrs APSR_nzcv, fpscr */
    if (z) { goto L2460e; } /* 0x245ba: beq 0x2460e */
    *(float *)(r5 + (16)) = s0; /* 0x245bc: vstr s0, [r5, #16] */
    s6 = 0x1.6feda60000000p+5f; /* 0x245c0: vldr s6, [pc, #836] */
    s4 = 0x1.48af740000000p+2f; /* 0x245c4: vldr s4, [pc, #836] */
    s5 = -0x1.e701100000000p+0f; /* 0x245c8: vldr s5, [pc, #836] */
    s1 = 0x1.347c4c0000000p-3f; /* 0x245cc: vldr s1, [pc, #836] */
    s2 = -0x1.60b59e0000000p+5f; /* 0x245d0: vldr s2, [pc, #836] */
    s4 = s4 + (s0 * s6); /* 0x245d4: vmla.f32 s4, s0, s6 */
    s6 = s21; /* 0x245d8: vmov.f32 s6, s21 */
    s1 = -s1 + (s0 * s5); /* 0x245dc: vnmls.f32 s1, s0, s5 */
    r1 = (uintptr_t)((uint8_t *)state + 120); /* 0x245e0: ldr r1, [pc, #0x338] */
    s6 = -s6 + (s0 * s2); /* 0x245e2: vnmls.f32 s6, s0, s2 */
    s2 = s22; /* 0x245e6: vmov.f32 s2, s22 */
    s7 = (s0 + s23); /* 0x245ea: vadd.f32 s7, s0, s23 */
    s2 = -s2 + (s0 * s24); /* 0x245ee: vnmls.f32 s2, s0, s24 */
    *(float *)(r1 + (0)) = s4; /* 0x245f2: vstr s4, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x245f6: vstr s1, [r1, #4] */
    r0 = r1 + (0xc); /* 0x245fa: add.w r0, r1, #0xc */
    *(float *)(r1 + (8)) = s6; /* 0x245fe: vstr s6, [r1, #8] */
    *(float *)(r0 + (0)) = s7; /* 0x24602: vstr s7, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x24606: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x2460a: vstr s2, [r0, #8] */
L2460e: s1 = *(float *)(r5 + (24)); /* 0x2460e: vldr s1, [r5, #24] */
    s0 = *(float *)(r5 + (20)); /* 0x24612: vldr s0, [r5, #20] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24616: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2461a: vmrs APSR_nzcv, fpscr */
    if (z) { goto L246b2; } /* 0x2461e: beq 0x246b2 */
    *(float *)(r5 + (24)) = s0; /* 0x24620: vstr s0, [r5, #24] */
    s12 = 0x1.8f88240000000p-5f; /* 0x24624: vldr s12, [pc, #760] */
    s13 = -0x1.8f88240000000p-5f; /* 0x24628: vldr s13, [pc, #760] */
    s14 = -0x1.e488400000000p+0f; /* 0x2462c: vldr s14, [pc, #760] */
    s15 = 0x1.c9107c0000000p-1f; /* 0x24630: vldr s15, [pc, #760] */
    s11 = 0x1.fec0620000000p-1f; /* 0x24634: vldr s11, [pc, #760] */
    s10 = 0x1.e488400000000p+0f; /* 0x24638: vldr s10, [pc, #760] */
    s8 = 0x1.ca501a0000000p-1f; /* 0x2463c: vldr s8, [pc, #760] */
    s2 = 0x1.5b28b20000000p-11f; /* 0x24640: vldr s2, [pc, #760] */
    s5 = 0x1.aec37c0000000p-12f; /* 0x24644: vldr s5, [pc, #760] */
    s6 = 0x1.0665340000000p-6f; /* 0x24648: vldr s6, [pc, #760] */
    s7 = 0x1.5094ae0000000p-6f; /* 0x2464c: vldr s7, [pc, #760] */
    s9 = 0x1.4cfb1a0000000p-8f; /* 0x24650: vldr s9, [pc, #760] */
    r0 = (uintptr_t)((uint8_t *)state + 168); /* 0x24654: ldr r0, [pc, #0x2f8] */
    s4 = -0x1.078de20000000p-12f; /* 0x24656: vldr s4, [pc, #764] */
    s1 = (s0 * s0); /* 0x2465a: vmul.f32 s1, s0, s0 */
    r1 = r0 + (0xc); /* 0x2465e: add.w r1, r0, #0xc */
    s12 = (s1 * s12); /* 0x24662: vmul.f32 s12, s1, s12 */
    s13 = (s1 * s13); /* 0x24666: vmul.f32 s13, s1, s13 */
    s14 = (s1 * s14); /* 0x2466a: vmul.f32 s14, s1, s14 */
    s15 = (s1 * s15); /* 0x2466e: vmul.f32 s15, s1, s15 */
    s12 = s12 - (s0 * s18); /* 0x24672: vmls.f32 s12, s0, s18 */
    s13 = s13 + (s0 * s18); /* 0x24676: vmla.f32 s13, s0, s18 */
    s1 = s1 - (s0 * s11); /* 0x2467a: vmls.f32 s1, s0, s11 */
    s14 = s14 + (s0 * s10); /* 0x2467e: vmla.f32 s14, s0, s10 */
    s15 = s15 - (s0 * s8); /* 0x24682: vmls.f32 s15, s0, s8 */
    s0 = (s12 - s2); /* 0x24686: vsub.f32 s0, s12, s2 */
    s2 = (s13 + s5); /* 0x2468a: vadd.f32 s2, s13, s5 */
    s1 = (s1 - s6); /* 0x2468e: vsub.f32 s1, s1, s6 */
    *(float *)(r0 + (0)) = s0; /* 0x24692: vstr s0, [r0] */
    s5 = (s14 + s7); /* 0x24696: vadd.f32 s5, s14, s7 */
    *(float *)(r0 + (4)) = s4; /* 0x2469a: vstr s4, [r0, #4] */
    s6 = (s15 - s9); /* 0x2469e: vsub.f32 s6, s15, s9 */
    *(float *)(r0 + (8)) = s2; /* 0x246a2: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s1; /* 0x246a6: vstr s1, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x246aa: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s6; /* 0x246ae: vstr s6, [r1, #8] */
L246b2: r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x246b2: ldr r0, [pc, #0x2a4] */
    r2 = (uintptr_t)((uint8_t *)state + 36); /* 0x246b4: ldr r2, [pc, #0x2a4] */
    s19 = 5.000000e-01f; /* 0x246b6: vmov.f32 s19, #5.000000e-01 */
    *(float *)(r0 + (0)) = s3; /* 0x246ba: vstr s3, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x246be: subs r0, #0xc */
    r1 = r0 + (0x18); /* 0x246c0: add.w r1, r0, #0x18 */
    s0 = *(float *)(r0 + (0)); /* 0x246c4: vldr s0, [r0] */
    s9 = *(float *)(r0 + (4)); /* 0x246c8: vldr s9, [r0, #4] */
    s8 = *(float *)(r0 + (8)); /* 0x246cc: vldr s8, [r0, #8] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x246d0: adds r0, #0xc */
    s0 = (s3 * s0); /* 0x246d2: vmul.f32 s0, s3, s0 */
    s2 = *(float *)(r0 + (4)); /* 0x246d6: vldr s2, [r0, #4] */
    s7 = *(float *)(r0 + (8)); /* 0x246da: vldr s7, [r0, #8] */
    s5 = *(float *)(r2 + (0)); /* 0x246de: vldr s5, [r2] */
    s0 = s0 + (s2 * s9); /* 0x246e2: vmla.f32 s0, s2, s9 */
    s1 = *(float *)(r1 + (4)); /* 0x246e6: vldr s1, [r1, #4] */
    s6 = *(float *)(r2 + (4)); /* 0x246ea: vldr s6, [r2, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x246ee: vldr s4, [r1, #8] */
    s0 = s0 + (s7 * s8); /* 0x246f2: vmla.f32 s0, s7, s8 */
    s0 = s0 - (s1 * s5); /* 0x246f6: vmls.f32 s0, s1, s5 */
    s0 = s0 - (s4 * s6); /* 0x246fa: vmls.f32 s0, s4, s6 */
    *(float *)(r1 + (0)) = s0; /* 0x246fe: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s2; /* 0x24702: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s3; /* 0x24706: vstr s3, [r0, #4] */
    *(float *)(r1 + (8)) = s1; /* 0x2470a: vstr s1, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x2470e: vstr s0, [r1, #4] */
    r1 = r2 + (0x10); /* 0x24712: add.w r1, r2, #0x10 */
    r2 = (uintptr_t)((uint8_t *)state + 144); /* 0x24716: ldr r2, [pc, #0x248] */
    r0 = r1 - (0x8); /* 0x24718: sub.w r0, r1, #0x8 */
    *(float *)(r1 + (0)) = s0; /* 0x2471c: vstr s0, [r1] */
    s1 = *(float *)(r0 + (0)); /* 0x24720: vldr s1, [r0] */
    s4 = *(float *)(r0 + (4)); /* 0x24724: vldr s4, [r0, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x24728: vldr s3, [r1, #4] */
    s1 = (s0 * s1); /* 0x2472c: vmul.f32 s1, s0, s1 */
    r7 = r0 + (0x10); /* 0x24730: add.w r7, r0, #0x10 */
    flags_sub(r0, 0x2c, &n, &z, &c, &v); r0 = r0 - (0x2c); /* 0x24734: subs r0, #0x2c */
    s5 = *(float *)(r7 + (4)); /* 0x24736: vldr s5, [r7, #4] */
    s1 = s1 + (s3 * s4); /* 0x2473a: vmla.f32 s1, s3, s4 */
    s2 = *(float *)(r0 + (0)); /* 0x2473e: vldr s2, [r0] */
    s1 = s1 - (s5 * s2); /* 0x24742: vmls.f32 s1, s5, s2 */
    *(float *)(r7 + (0)) = s1; /* 0x24746: vstr s1, [r7] */
    *(float *)(r1 + (4)) = s0; /* 0x2474a: vstr s0, [r1, #4] */
    *(float *)(r7 + (4)) = s1; /* 0x2474e: vstr s1, [r7, #4] */
    r1 = r2 - (0x18); /* 0x24752: sub.w r1, r2, #0x18 */
    *(float *)(r2 + (0)) = s1; /* 0x24756: vstr s1, [r2] */
    s0 = *(float *)(r1 + (0)); /* 0x2475a: vldr s0, [r1] */
    s10 = *(float *)(r1 + (4)); /* 0x2475e: vldr s10, [r1, #4] */
    s4 = *(float *)(r2 + (4)); /* 0x24762: vldr s4, [r2, #4] */
    s3 = (s1 * s0); /* 0x24766: vmul.f32 s3, s1, s0 */
    s9 = *(float *)(r1 + (8)); /* 0x2476a: vldr s9, [r1, #8] */
    s8 = *(float *)(r2 + (8)); /* 0x2476e: vldr s8, [r2, #8] */
    r3 = r1 + (0x24); /* 0x24772: add.w r3, r1, #0x24 */
    s3 = s3 + (s4 * s10); /* 0x24776: vmla.f32 s3, s4, s10 */
    r0 = r1 + (0xc); /* 0x2477a: add.w r0, r1, #0xc */
    s0 = *(float *)(r3 + (4)); /* 0x2477e: vldr s0, [r3, #4] */
    s7 = *(float *)(r0 + (4)); /* 0x24782: vldr s7, [r0, #4] */
    s2 = *(float *)(r3 + (8)); /* 0x24786: vldr s2, [r3, #8] */
    s6 = *(float *)(r0 + (8)); /* 0x2478a: vldr s6, [r0, #8] */
    s3 = s3 + (s8 * s9); /* 0x2478e: vmla.f32 s3, s8, s9 */
    s5 = *(float *)(r0 + (0)); /* 0x24792: vldr s5, [r0] */
    s3 = s3 - (s0 * s7); /* 0x24796: vmls.f32 s3, s0, s7 */
    s3 = s3 - (s2 * s6); /* 0x2479a: vmls.f32 s3, s2, s6 */
    s2 = (s3 / s5); /* 0x2479e: vdiv.f32 s2, s3, s5 */
    *(float *)(r3 + (0)) = s2; /* 0x247a2: vstr s2, [r3] */
    *(float *)(r2 + (8)) = s4; /* 0x247a6: vstr s4, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x247aa: vstr s1, [r2, #4] */
    *(float *)(r3 + (8)) = s0; /* 0x247ae: vstr s0, [r3, #8] */
    *(float *)(r3 + (4)) = s2; /* 0x247b2: vstr s2, [r3, #4] */
    *(float *)(r5 + (4)) = s2; /* 0x247b6: vstr s2, [r5, #4] */
    s28 = *(float *)(r5 + (8)); /* 0x247ba: vldr s28, [r5, #8] */
    s1 = 3.000000e+00f; /* 0x247be: vmov.f32 s1, #3.000000e+00 */
    s4 = 0x1.0a3d700000000p-3f; /* 0x247c2: vldr s4, [pc, #416] */
    s31 = 0x1.ae147a0000000p-2f; /* 0x247c6: vldr s31, [pc, #416] */
    s16 = 2.500000e+00f; /* 0x247ca: vmov.f32 s16, #2.500000e+00 */
    s3 = 2.000000e+00f; /* 0x247ce: vmov.f32 s3, #2.000000e+00 */
    s26 = 0x1.f9db220000000p-1f; /* 0x247d2: vldr s26, [pc, #408] */
    s5 = (s2 - s28); /* 0x247d6: vsub.f32 s5, s2, s28 */
    s2 = *(float *)(r5 + (16)); /* 0x247da: vldr s2, [r5, #16] */
    fn = (s28 < 0.0f); fz = (s28 == 0.0f); fv = (s28 != s28 || 0.0f != 0.0f); fc = !fn; /* 0x247de: vcmpe.f32 s28, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x247e2: vmrs APSR_nzcv, fpscr */
    s0 = (s5 / s1); /* 0x247e6: vdiv.f32 s0, s5, s1 */
    s30 = s28; /* 0x247ea: vmov.f32 s30, s28 */
    s25 = s28; /* 0x247ee: vmov.f32 s25, s28 */
    s31 = s31 - (s2 * s4); /* 0x247f2: vmls.f32 s31, s2, s4 */
    s16 = s16 + (s2 * s19); /* 0x247f6: vmla.f32 s16, s2, s19 */
    s30 = s30 + (s0 * s3); /* 0x247fa: vmla.f32 s30, s0, s3 */
    s25 = s25 + (s0 * s1); /* 0x247fe: vmla.f32 s25, s0, s1 */
    s29 = (s28 + s0); /* 0x24802: vadd.f32 s29, s28, s0 */
    if (z || n != v) { goto L2481a; } /* 0x24806: ble 0x2481a */
    s0 = -(s16 * s28); /* 0x24808: vnmul.f32 s0, s16, s28 */
    s0 = stock_drive_exp(s0); /* 0x2480c: bl 0x23c18 */
    s0 = (s17 - s0); /* 0x24810: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s31); /* 0x24814: vmul.f32 s0, s0, s31 */
    goto L2482a; /* 0x24818: b 0x2482a */
L2481a: s0 = (s28 * s16); /* 0x2481a: vmul.f32 s0, s28, s16 */
    s0 = stock_drive_exp(s0); /* 0x2481e: bl 0x23c18 */
    s0 = (s17 - s0); /* 0x24822: vsub.f32 s0, s17, s0 */
    s0 = -(s31 * s0); /* 0x24826: vnmul.f32 s0, s31, s0 */
L2482a: s27 = 0x1.8937800000000p-7f; /* 0x2482a: vldr s27, [pc, #324] */
    fn = (s29 < 0.0f); fz = (s29 == 0.0f); fv = (s29 != s29 || 0.0f != 0.0f); fc = !fn; /* 0x2482e: vcmpe.f32 s29, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24832: vmrs APSR_nzcv, fpscr */
    s28 = (s28 * s27); /* 0x24836: vmul.f32 s28, s28, s27 */
    s28 = s28 + (s0 * s26); /* 0x2483a: vmla.f32 s28, s0, s26 */
    if (z || n != v) { goto L24852; } /* 0x2483e: ble 0x24852 */
    s0 = -(s16 * s29); /* 0x24840: vnmul.f32 s0, s16, s29 */
    s0 = stock_drive_exp(s0); /* 0x24844: bl 0x23c18 */
    s0 = (s17 - s0); /* 0x24848: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s31); /* 0x2484c: vmul.f32 s0, s0, s31 */
    goto L24862; /* 0x24850: b 0x24862 */
L24852: s0 = (s29 * s16); /* 0x24852: vmul.f32 s0, s29, s16 */
    s0 = stock_drive_exp(s0); /* 0x24856: bl 0x23c18 */
    s0 = (s17 - s0); /* 0x2485a: vsub.f32 s0, s17, s0 */
    s0 = -(s31 * s0); /* 0x2485e: vnmul.f32 s0, s31, s0 */
L24862: fn = (s30 < 0.0f); fz = (s30 == 0.0f); fv = (s30 != s30 || 0.0f != 0.0f); fc = !fn; /* 0x24862: vcmpe.f32 s30, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24866: vmrs APSR_nzcv, fpscr */
    s29 = (s29 * s27); /* 0x2486a: vmul.f32 s29, s29, s27 */
    s29 = s29 + (s0 * s26); /* 0x2486e: vmla.f32 s29, s0, s26 */
    if (z || n != v) { goto L24886; } /* 0x24872: ble 0x24886 */
    s0 = -(s16 * s30); /* 0x24874: vnmul.f32 s0, s16, s30 */
    s0 = stock_drive_exp(s0); /* 0x24878: bl 0x23c18 */
    s0 = (s17 - s0); /* 0x2487c: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s31); /* 0x24880: vmul.f32 s0, s0, s31 */
    goto L24896; /* 0x24884: b 0x24896 */
L24886: s0 = (s30 * s16); /* 0x24886: vmul.f32 s0, s30, s16 */
    s0 = stock_drive_exp(s0); /* 0x2488a: bl 0x23c18 */
    s0 = (s17 - s0); /* 0x2488e: vsub.f32 s0, s17, s0 */
    s0 = -(s31 * s0); /* 0x24892: vnmul.f32 s0, s31, s0 */
L24896: fn = (s25 < 0.0f); fz = (s25 == 0.0f); fv = (s25 != s25 || 0.0f != 0.0f); fc = !fn; /* 0x24896: vcmpe.f32 s25, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2489a: vmrs APSR_nzcv, fpscr */
    s30 = (s30 * s27); /* 0x2489e: vmul.f32 s30, s30, s27 */
    s30 = s30 + (s0 * s26); /* 0x248a2: vmla.f32 s30, s0, s26 */
    if (z || n != v) { goto L248ba; } /* 0x248a6: ble 0x248ba */
    s0 = -(s16 * s25); /* 0x248a8: vnmul.f32 s0, s16, s25 */
    s0 = stock_drive_exp(s0); /* 0x248ac: bl 0x23c18 */
    s0 = (s17 - s0); /* 0x248b0: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s31); /* 0x248b4: vmul.f32 s0, s0, s31 */
    goto L248ca; /* 0x248b8: b 0x248ca */
L248ba: s0 = (s25 * s16); /* 0x248ba: vmul.f32 s0, s25, s16 */
    s0 = stock_drive_exp(s0); /* 0x248be: bl 0x23c18 */
    s0 = (s17 - s0); /* 0x248c2: vsub.f32 s0, s17, s0 */
    s0 = -(s31 * s0); /* 0x248c6: vnmul.f32 s0, s31, s0 */
L248ca: s25 = (s25 * s27); /* 0x248ca: vmul.f32 s25, s25, s27 */
    r1 = (uintptr_t)((uint8_t *)state + 336); /* 0x248ce: ldr r1, [pc, #0xa4] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x248d0: movs r2, #0x90 */
    s16 = s20; /* 0x248d2: vmov.f32 s16, s20 */
    r6 = r1; /* 0x248d6: mov r6, r1 */
    s25 = s25 + (s0 * s26); /* 0x248d8: vmla.f32 s25, s0, s26 */
    goto L24978; /* 0x248dc: b 0x24978 */
L24978: r0 = r6 + (0x10); /* 0x24978: add.w r0, r6, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x2497c: bl 0x238b2 */
    *(float *)(r6 + (12)) = s28; /* 0x24980: vstr s28, [r6, #12] */
    *(float *)(r6 + (8)) = s29; /* 0x24984: vstr s29, [r6, #8] */
    r3 = (uintptr_t)((const uint8_t *)level_scale_and_fir + 4); /* 0x24988: ldr r3, [pc, #0x1f0] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x2498a: movs r0, #0x27 */
    *(float *)(r6 + (4)) = s30; /* 0x2498c: vstr s30, [r6, #4] */
    *(float *)(r6 + (0)) = s25; /* 0x24990: vstr s25, [r6] */
L24994: r1 = r3 + (((uint32_t)r0 << 2)); /* 0x24994: add.w r1, r3, r0, lsl #2 */
    r2 = r6 + (((uint32_t)r0 << 2)); /* 0x24998: add.w r2, r6, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x2499c: vldr s2, [r1] */
    s3 = *(float *)(r2 + (0)); /* 0x249a0: vldr s3, [r2] */
    s0 = *(float *)(r1 + (-4)); /* 0x249a4: vldr s0, [r1, #-4] */
    s1 = *(float *)(r2 + (-4)); /* 0x249a8: vldr s1, [r2, #-4] */
    s16 = s16 + (s2 * s3); /* 0x249ac: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x249b0: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x249b2: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x249b6: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L24994; } /* 0x249ba: bgt 0x24994 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x249bc: ldr r0, [pc, #0x1c4] */
    s0 = *(float *)(r5 + (4)); /* 0x249be: vldr s0, [r5, #4] */
    r1 = (uintptr_t)((uint8_t *)state + 192); /* 0x249c2: ldr r1, [pc, #0x1bc] */
    *(float *)(r0 + (8)) = s0; /* 0x249c4: vstr s0, [r0, #8] */
    s0 = *(float *)(r7 + (0)); /* 0x249c8: vldr s0, [r7] */
    r3 = r1 - (0x18); /* 0x249cc: sub.w r3, r1, #0x18 */
    r0 = r1 + (0xc); /* 0x249d0: add.w r0, r1, #0xc */
    s16 = s16 + (s0 * s19); /* 0x249d4: vmla.f32 s16, s0, s19 */
    r2 = r0 - (0x18); /* 0x249d8: sub.w r2, r0, #0x18 */
    *(float *)(r1 + (0)) = s16; /* 0x249dc: vstr s16, [r1] */
    s0 = *(float *)(r3 + (0)); /* 0x249e0: vldr s0, [r3] */
    s9 = *(float *)(r3 + (4)); /* 0x249e4: vldr s9, [r3, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x249e8: vldr s3, [r1, #4] */
    s0 = (s16 * s0); /* 0x249ec: vmul.f32 s0, s16, s0 */
    s8 = *(float *)(r3 + (8)); /* 0x249f0: vldr s8, [r3, #8] */
    s7 = *(float *)(r1 + (8)); /* 0x249f4: vldr s7, [r1, #8] */
    s6 = *(float *)(r2 + (4)); /* 0x249f8: vldr s6, [r2, #4] */
    s0 = s0 + (s3 * s9); /* 0x249fc: vmla.f32 s0, s3, s9 */
    s2 = *(float *)(r0 + (4)); /* 0x24a00: vldr s2, [r0, #4] */
    s1 = *(float *)(r0 + (8)); /* 0x24a04: vldr s1, [r0, #8] */
    s5 = *(float *)(r2 + (8)); /* 0x24a08: vldr s5, [r2, #8] */
    s4 = *(float *)(r2 + (0)); /* 0x24a0c: vldr s4, [r2] */
    s0 = s0 + (s7 * s8); /* 0x24a10: vmla.f32 s0, s7, s8 */
    s0 = s0 - (s2 * s6); /* 0x24a14: vmls.f32 s0, s2, s6 */
    s0 = s0 - (s1 * s5); /* 0x24a18: vmls.f32 s0, s1, s5 */
    s1 = (s0 / s4); /* 0x24a1c: vdiv.f32 s1, s0, s4 */
    *(float *)(r0 + (0)) = s1; /* 0x24a20: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x24a24: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s16; /* 0x24a28: vstr s16, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x24a2c: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x24a30: vstr s1, [r0, #4] */
    s0 = 0x1.a666660000000p+0f; /* 0x24a34: vldr s0, [pc, #336] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x24a38: ldr r1, [pc, #0x148] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x24a3a: adds r0, #0x18 */
    r3 = (uintptr_t)((uint8_t *)state + 68); /* 0x24a3c: ldr r3, [pc, #0x14c] */
    r2 = r0 + (0xc); /* 0x24a3e: add.w r2, r0, #0xc */
    s1 = (s1 * s0); /* 0x24a42: vmul.f32 s1, s1, s0 */
    s0 = *(float *)(r1 + (32)); /* 0x24a46: vldr s0, [r1, #32] */
    r1 = r0 - (0xc); /* 0x24a4a: sub.w r1, r0, #0xc */
    s3 = (s1 * s0); /* 0x24a4e: vmul.f32 s3, s1, s0 */
    *(float *)(r0 + (0)) = s3; /* 0x24a52: vstr s3, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x24a56: vldr s0, [r1] */
    s9 = *(float *)(r1 + (4)); /* 0x24a5a: vldr s9, [r1, #4] */
    s1 = *(float *)(r0 + (4)); /* 0x24a5e: vldr s1, [r0, #4] */
    s0 = (s3 * s0); /* 0x24a62: vmul.f32 s0, s3, s0 */
    s8 = *(float *)(r1 + (8)); /* 0x24a66: vldr s8, [r1, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x24a6a: vldr s7, [r0, #8] */
    s5 = *(float *)(r3 + (0)); /* 0x24a6e: vldr s5, [r3] */
    s0 = s0 + (s1 * s9); /* 0x24a72: vmla.f32 s0, s1, s9 */
    s2 = *(float *)(r2 + (4)); /* 0x24a76: vldr s2, [r2, #4] */
    s6 = *(float *)(r3 + (4)); /* 0x24a7a: vldr s6, [r3, #4] */
    s4 = *(float *)(r2 + (8)); /* 0x24a7e: vldr s4, [r2, #8] */
    r1 = r0 + (0x24); /* 0x24a82: add.w r1, r0, #0x24 */
    s0 = s0 + (s7 * s8); /* 0x24a86: vmla.f32 s0, s7, s8 */
    s0 = s0 - (s2 * s5); /* 0x24a8a: vmls.f32 s0, s2, s5 */
    s0 = s0 - (s4 * s6); /* 0x24a8e: vmls.f32 s0, s4, s6 */
    *(float *)(r2 + (0)) = s0; /* 0x24a92: vstr s0, [r2] */
    *(float *)(r0 + (8)) = s1; /* 0x24a96: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s3; /* 0x24a9a: vstr s3, [r0, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x24a9e: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x24aa2: vstr s0, [r2, #4] */
    r2 = r0 + (0x18); /* 0x24aa6: add.w r2, r0, #0x18 */
    *(float *)(r1 + (0)) = s0; /* 0x24aaa: vstr s0, [r1] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x24aae: adds r0, #0x30 */
    s1 = *(float *)(r2 + (0)); /* 0x24ab0: vldr s1, [r2] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x24ab4: adds r3, #0x8 */
    s9 = *(float *)(r2 + (4)); /* 0x24ab6: vldr s9, [r2, #4] */
    s1 = (s0 * s1); /* 0x24aba: vmul.f32 s1, s0, s1 */
    s8 = *(float *)(r2 + (8)); /* 0x24abe: vldr s8, [r2, #8] */
    s7 = *(float *)(r1 + (8)); /* 0x24ac2: vldr s7, [r1, #8] */
    s5 = *(float *)(r3 + (0)); /* 0x24ac6: vldr s5, [r3] */
    s6 = *(float *)(r3 + (4)); /* 0x24aca: vldr s6, [r3, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x24ace: vldr s4, [r0, #8] */
    s3 = *(float *)(r1 + (4)); /* 0x24ad2: vldr s3, [r1, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x24ad6: vldr s2, [r0, #4] */
    s1 = s1 + (s3 * s9); /* 0x24ada: vmla.f32 s1, s3, s9 */
    s1 = s1 + (s7 * s8); /* 0x24ade: vmla.f32 s1, s7, s8 */
    s1 = s1 - (s2 * s5); /* 0x24ae2: vmls.f32 s1, s2, s5 */
    s1 = s1 - (s4 * s6); /* 0x24ae6: vmls.f32 s1, s4, s6 */
    *(float *)(r0 + (0)) = s1; /* 0x24aea: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x24aee: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x24af2: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x24af6: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x24afa: vstr s1, [r0, #4] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x24afe: adds r0, #0x24 */
    r3 = r0 - (0x18); /* 0x24b00: sub.w r3, r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x24b04: vstr s1, [r0] */
    s0 = *(float *)(r3 + (0)); /* 0x24b08: vldr s0, [r3] */
    s10 = *(float *)(r3 + (4)); /* 0x24b0c: vldr s10, [r3, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x24b10: vldr s3, [r0, #4] */
    s0 = (s1 * s0); /* 0x24b14: vmul.f32 s0, s1, s0 */
    s9 = *(float *)(r3 + (8)); /* 0x24b18: vldr s9, [r3, #8] */
    s8 = *(float *)(r0 + (8)); /* 0x24b1c: vldr s8, [r0, #8] */
    r1 = r0 + (0xc); /* 0x24b20: add.w r1, r0, #0xc */
    s0 = s0 + (s3 * s10); /* 0x24b24: vmla.f32 s0, s3, s10 */
    r2 = r0 - (0xc); /* 0x24b28: sub.w r2, r0, #0xc */
    s2 = *(float *)(r1 + (4)); /* 0x24b2c: vldr s2, [r1, #4] */
    s7 = *(float *)(r2 + (4)); /* 0x24b30: vldr s7, [r2, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x24b34: vldr s4, [r1, #8] */
    s6 = *(float *)(r2 + (8)); /* 0x24b38: vldr s6, [r2, #8] */
    s0 = s0 + (s8 * s9); /* 0x24b3c: vmla.f32 s0, s8, s9 */
    s5 = *(float *)(r2 + (0)); /* 0x24b40: vldr s5, [r2] */
    s0 = s0 - (s2 * s7); /* 0x24b44: vmls.f32 s0, s2, s7 */
    s0 = s0 - (s4 * s6); /* 0x24b48: vmls.f32 s0, s4, s6 */
    s4 = (s0 / s5); /* 0x24b4c: vdiv.f32 s4, s0, s5 */
    *(float *)(r1 + (0)) = s4; /* 0x24b50: vstr s4, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x24b54: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x24b58: vstr s1, [r0, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x24b5c: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s4; /* 0x24b60: vstr s4, [r1, #4] */
    *(float *)(r8 + (0)) = s4; /* 0x24b64: vstr s4, [r8] */
    *(float *)(r8 + (4)) = s4; /* 0x24b68: vstr s4, [r8, #4] */
L24b6c: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x24b6c: adds r4, r4, #0x2 */
    flags_sub(r4, r9, &n, &z, &c, &v); /* 0x24b6e: cmp r4, r9 */
    if (n != v) { goto L24598; } /* 0x24b70: blt.w 0x24598 */
    ; /* 0x24b74: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x24b78: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
