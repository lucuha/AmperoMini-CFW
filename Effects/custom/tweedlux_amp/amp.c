/* C transcription of AMP/00_TweedLux.bin. SHA-256: 9e2616351739b79346812a1b197900f8c290373782d97e09a40de4426e1937a0. */
#include "ampero_effect.h"

#pragma clang fp contract(off)

typedef uint32_t ScalarWord __attribute__((may_alias));

static inline uint32_t to_bits(float value)
{
    union { float f; uint32_t u; } bits = {.f = value};
    return bits.u;
}

static inline float from_bits(uint32_t value)
{
    union { float f; uint32_t u; } bits = {.u = value};
    return bits.f;
}

static inline void flags_sub(uint32_t a, uint32_t b, int *n, int *z, int *c, int *v)
{
    uint32_t result = a - b;
    *n = (int32_t)result < 0;
    *z = result == 0;
    *c = a >= b;
    *v = ((a ^ b) & (a ^ result)) >> 31;
}

static inline void flags_add(uint32_t a, uint32_t b, int *n, int *z, int *c, int *v)
{
    uint32_t result = a + b;
    *n = (int32_t)result < 0;
    *z = result == 0;
    *c = result < a;
    *v = (~(a ^ b) & (a ^ result)) >> 31;
}

#include "../stock_drive_exp.h"

static float state[115];

static const float stock_constants[] = {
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

static void update_tone(void)
{
    uintptr_t r0 = 0, r1 = 0, r2 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x32140: ldr r2, [pc, #0x124] */
    r0 = (uintptr_t)((uint8_t *)state + 144); /* 0x32142: ldr r0, [pc, #0x120] */
    s3 = 0x1.f5baac0000000p-1f; /* 0x32144: vldr s3, [pc, #220] */
    s4 = 0x1.fadd560000000p-1f; /* 0x32148: vldr s4, [pc, #220] */
    s2 = 0x1.3903e00000000p-10f; /* 0x3214c: vldr s2, [pc, #220] */
    s6 = 0x1.fadd5a0000000p-2f; /* 0x32150: vldr s6, [pc, #220] */
    s19 = -0x1.fadd5a0000000p-2f; /* 0x32154: vldr s19, [pc, #220] */
    s17 = 0x1.fadd5a0000000p+0f; /* 0x32158: vldr s17, [pc, #220] */
    s18 = 0x1.0291540000000p-1f; /* 0x3215c: vldr s18, [pc, #220] */
    s14 = 0x1.f098040000000p-2f; /* 0x32160: vldr s14, [pc, #220] */
    s11 = 0x1.03ca5a0000000p-1f; /* 0x32164: vldr s11, [pc, #220] */
    s15 = 0x1.ee25f80000000p-2f; /* 0x32168: vldr s15, [pc, #220] */
    s8 = 0x1.3c906e0000000p-9f; /* 0x3216c: vldr s8, [pc, #220] */
    s9 = 0x1.c643340000000p-15f; /* 0x32170: vldr s9, [pc, #220] */
    s10 = 0x1.3577640000000p-9f; /* 0x32174: vldr s10, [pc, #220] */
    s12 = 0x1.046a680000000p-1f; /* 0x32178: vldr s12, [pc, #220] */
    s13 = 0x1.fad63e0000000p-1f; /* 0x3217c: vldr s13, [pc, #220] */
    s16 = 0x1.ecf4120000000p-2f; /* 0x32180: vldr s16, [pc, #220] */
    s0 = *(float *)(r2 + (20)); /* 0x32184: vldr s0, [r2, #20] */
    r1 = r0 + (0xc); /* 0x32188: add.w r1, r0, #0xc */
    s1 = 0x0.0p+0f; /* 0x3218c: vldr s1, [pc, #220] */
    s5 = (s0 * s3); /* 0x32190: vmul.f32 s5, s0, s3 */
    s7 = s0; /* 0x32194: vmov.f32 s7, s0 */
    s3 = (s0 * s0); /* 0x32198: vmul.f32 s3, s0, s0 */
    s20 = (s0 * s4); /* 0x3219c: vmul.f32 s20, s0, s4 */
    s7 = s7 - (s1 * s2); /* 0x321a0: vmls.f32 s7, s1, s2 */
    s21 = (s0 * s6); /* 0x321a4: vmul.f32 s21, s0, s6 */
    s5 = s5 + (s1 * s2); /* 0x321a8: vmla.f32 s5, s1, s2 */
    s20 = (s20 * s1); /* 0x321ac: vmul.f32 s20, s20, s1 */
    s2 = (s3 * s19); /* 0x321b0: vmul.f32 s2, s3, s19 */
    s22 = (s3 * s4); /* 0x321b4: vmul.f32 s22, s3, s4 */
    s7 = s7 - (s21 * s1); /* 0x321b8: vmls.f32 s7, s21, s1 */
    s20 = s20 - (s0 * s17); /* 0x321bc: vmls.f32 s20, s0, s17 */
    s17 = s2; /* 0x321c0: vmov.f32 s17, s2 */
    s5 = s5 - (s21 * s1); /* 0x321c4: vmls.f32 s5, s21, s1 */
    s17 = s17 + (s0 * s18); /* 0x321c8: vmla.f32 s17, s0, s18 */
    s22 = s22 - (s0 * s4); /* 0x321cc: vmls.f32 s22, s0, s4 */
    s7 = s7 - (s3 * s6); /* 0x321d0: vmls.f32 s7, s3, s6 */
    s2 = s2 + (s0 * s14); /* 0x321d4: vmla.f32 s2, s0, s14 */
    s20 = s20 + (s3 * s4); /* 0x321d8: vmla.f32 s20, s3, s4 */
    s5 = s5 - (s3 * s6); /* 0x321dc: vmls.f32 s5, s3, s6 */
    s17 = s17 - (s1 * s11); /* 0x321e0: vmls.f32 s17, s1, s11 */
    s22 = s22 + (s1 * s4); /* 0x321e4: vmla.f32 s22, s1, s4 */
    s0 = (s7 + s8); /* 0x321e8: vadd.f32 s0, s7, s8 */
    s2 = s2 - (s1 * s15); /* 0x321ec: vmls.f32 s2, s1, s15 */
    s1 = (s20 + s9); /* 0x321f0: vadd.f32 s1, s20, s9 */
    *(float *)(r0 + (0)) = s0; /* 0x321f4: vstr s0, [r0] */
    s0 = (s5 - s10); /* 0x321f8: vsub.f32 s0, s5, s10 */
    s3 = (s17 + s12); /* 0x321fc: vadd.f32 s3, s17, s12 */
    s4 = (s22 - s13); /* 0x32200: vsub.f32 s4, s22, s13 */
    *(float *)(r0 + (4)) = s1; /* 0x32204: vstr s1, [r0, #4] */
    s2 = (s2 + s16); /* 0x32208: vadd.f32 s2, s2, s16 */
    *(float *)(r0 + (8)) = s0; /* 0x3220c: vstr s0, [r0, #8] */
    *(float *)(r1 + (0)) = s3; /* 0x32210: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s4; /* 0x32214: vstr s4, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x32218: vstr s2, [r1, #8] */
    return; /* 0x32220: bx lr */
}


static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    state[0] = 0.0f;
    state[1] = 0.0f;
    state[3] = stock_constants[ampero_bound_knob8(knob[0])];
    state[5] = stock_constants[ampero_bound_knob8(knob[1])];
    state[7] = (float)ampero_bound_knob8(knob[2]) * stock_constants[256];

    /* Initialize fixed filter coefficients and clear the filter histories. */
    memset(&state[8], 0, sizeof state - 8 * sizeof(float));
    state[8] = from_bits(0xbf8a3b1cu);
    state[9] = from_bits(0x3da830f1u);
    state[10] = from_bits(0x3f0baa42u);
    state[11] = from_bits(0x3982c1e7u);
    state[12] = from_bits(0xbfe90fdfu);
    state[13] = from_bits(0x3f52a42eu);
    state[14] = from_bits(0xbf2856b4u);
    state[15] = from_bits(0x3d77f34bu);
    state[16] = from_bits(0xbfffbebau);
    state[17] = from_bits(0x3f7f7d85u);
    state[18] = from_bits(0x40ee4d35u);
    state[19] = from_bits(0xc0f2f4a0u);
    state[20] = from_bits(0x3e20d570u);
    state[27] = from_bits(0x40f2f4a0u);
    state[28] = from_bits(0x408d3c83u);
    state[29] = from_bits(0x3b472d51u);
    state[48] = from_bits(0x3f6ef388u);
    state[49] = from_bits(0xbfd9ddf3u);
    state[50] = from_bits(0x3f44e40fu);
    state[57] = from_bits(0xbfccc5e8u);
    state[58] = from_bits(0x40813d4cu);
    state[59] = from_bits(0xc0024d84u);
    state[66] = from_bits(0x358524f9u);
    update_tone();
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    uintptr_t r0 = (uintptr_t)data, r1 = count, r10 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    flags_sub(r1, 0x0, &n, &z, &c, &v); r8 = r1 - (0x0); /* 0x31a94: subs.w r8, r1, #0x0 */
    r9 = r0; /* 0x31a98: mov r9, r0 */
    r0 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x31a9a: ldr r0, [pc, #0x3fc] */
    r1 = ampero_bound_knob8(knob[0]); /* 0x31aa0: ldrh r1, [r2] */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x31aa2: ldr r5, [pc, #0x3f8] */
    s16 = 0x0.0p+0f; /* 0x31aa4: vldr s16, [pc, #1016] */
    r1 = r0 + ((r1 << 2)); /* 0x31aa8: add.w r1, r0, r1, lsl #2 */
    r10 = (uintptr_t)on; /* 0x31aac: ldr.w r10, [sp, #0x60] */
    r4 = 0x0; /* 0x31ab0: mov.w r4, #0x0 */
    s0 = *(float *)(r1 + (0)); /* 0x31ab4: vldr s0, [r1] */
    *(float *)(r5 + (8)) = s0; /* 0x31ab8: vstr s0, [r5, #8] */
    r1 = ampero_bound_knob8(knob[1]); /* 0x31abc: ldrh r1, [r2, #0x2] */
    r0 = r0 + ((r1 << 2)); /* 0x31abe: add.w r0, r0, r1, lsl #2 */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x31ac2: ldr r1, [pc, #0x3e0] */
    s0 = *(float *)(r0 + (0)); /* 0x31ac4: vldr s0, [r0] */
    *(float *)(r5 + (16)) = s0; /* 0x31ac8: vstr s0, [r5, #16] */
    r0 = ampero_bound_knob8(knob[2]); /* 0x31acc: ldrh r0, [r2, #0x4] */
    s1 = *(float *)(r1 + (0)); /* 0x31ace: vldr s1, [r1] */
    s0 = from_bits(r0); /* 0x31ad2: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x31ad6: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31ada: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (24)) = s0; /* 0x31ade: vstr s0, [r5, #24] */
    if (z || n != v) { return; } /* 0x31ae8: pople.w {r4, r5, r6, r7, r8, r9, r10, pc} */
    s17 = 0x1.a36e2e0000000p-14f; /* 0x31aec: vldr s17, [pc, #952] */
    s26 = 0x1.3903e00000000p-10f; /* 0x31af0: vldr s26, [pc, #952] */
    s19 = 0x1.fadd5a0000000p-2f; /* 0x31af4: vldr s19, [pc, #952] */
    s20 = 0x1.3c906e0000000p-9f; /* 0x31af8: vldr s20, [pc, #952] */
    s18 = 0x1.fadd560000000p-1f; /* 0x31afc: vldr s18, [pc, #952] */
    s21 = 0x1.fadd5a0000000p+0f; /* 0x31b00: vldr s21, [pc, #952] */
    s25 = -0x1.fadd5a0000000p-2f; /* 0x31b04: vldr s25, [pc, #952] */
L31b08:
    s1 = *(float *)(r5 + (12)); /* 0x31b08: vldr s1, [r5, #12] */
    s0 = *(float *)(r5 + (8)); /* 0x31b0c: vldr s0, [r5, #8] */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x31b10: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31b14: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31b42; } /* 0x31b18: beq 0x31b42 <_binary_00_TweedLux_bin_start+0x1b42> */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x31b1a: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31b1e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31b34; } /* 0x31b22: ble 0x31b34 <_binary_00_TweedLux_bin_start+0x1b34> */
    s1 = (s1 + s17); /* 0x31b24: vadd.f32 s1, s1, s17 */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x31b28: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31b2c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31b46; } /* 0x31b30: ble 0x31b46 <_binary_00_TweedLux_bin_start+0x1b46> */
    goto L31b42; /* 0x31b32: b 0x31b42 <_binary_00_TweedLux_bin_start+0x1b42> */
L31b34:
    s1 = (s1 - s17); /* 0x31b34: vsub.f32 s1, s1, s17 */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x31b38: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31b3c: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31b46; } /* 0x31b40: bhs 0x31b46 <_binary_00_TweedLux_bin_start+0x1b46> */
L31b42:
    s1 = s0; /* 0x31b42: vmov.f32 s1, s0 */
L31b46:
    *(float *)(r5 + (12)) = s1; /* 0x31b46: vstr s1, [r5, #12] */
    s0 = *(float *)(r5 + (20)); /* 0x31b4a: vldr s0, [r5, #20] */
    s4 = *(float *)(r5 + (16)); /* 0x31b4e: vldr s4, [r5, #16] */
    fn = s0 < s4; fz = s0 == s4; fv = (s0 != s0) || (s4 != s4); fc = s0 >= s4 || fv; /* 0x31b52: vcmp.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31b56: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31b84; } /* 0x31b5a: beq 0x31b84 <_binary_00_TweedLux_bin_start+0x1b84> */
    fn = s4 < s0; fz = s4 == s0; fv = (s4 != s4) || (s0 != s0); fc = s4 >= s0 || fv; /* 0x31b5c: vcmpe.f32 s4, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31b60: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31b76; } /* 0x31b64: ble 0x31b76 <_binary_00_TweedLux_bin_start+0x1b76> */
    s0 = (s0 + s17); /* 0x31b66: vadd.f32 s0, s0, s17 */
    fn = s0 < s4; fz = s0 == s4; fv = (s0 != s0) || (s4 != s4); fc = s0 >= s4 || fv; /* 0x31b6a: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31b6e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31b88; } /* 0x31b72: ble 0x31b88 <_binary_00_TweedLux_bin_start+0x1b88> */
    goto L31b84; /* 0x31b74: b 0x31b84 <_binary_00_TweedLux_bin_start+0x1b84> */
L31b76:
    s0 = (s0 - s17); /* 0x31b76: vsub.f32 s0, s0, s17 */
    fn = s0 < s4; fz = s0 == s4; fv = (s0 != s0) || (s4 != s4); fc = s0 >= s4 || fv; /* 0x31b7a: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31b7e: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31b88; } /* 0x31b82: bhs 0x31b88 <_binary_00_TweedLux_bin_start+0x1b88> */
L31b84:
    s0 = s4; /* 0x31b84: vmov.f32 s0, s4 */
L31b88:
    *(float *)(r5 + (20)) = s0; /* 0x31b88: vstr s0, [r5, #20] */
    s3 = *(float *)(r5 + (28)); /* 0x31b8c: vldr s3, [r5, #28] */
    s2 = *(float *)(r5 + (24)); /* 0x31b90: vldr s2, [r5, #24] */
    fn = s3 < s2; fz = s3 == s2; fv = (s3 != s3) || (s2 != s2); fc = s3 >= s2 || fv; /* 0x31b94: vcmp.f32 s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31b98: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31bc6; } /* 0x31b9c: beq 0x31bc6 <_binary_00_TweedLux_bin_start+0x1bc6> */
    fn = s2 < s3; fz = s2 == s3; fv = (s2 != s2) || (s3 != s3); fc = s2 >= s3 || fv; /* 0x31b9e: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31ba2: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31bb8; } /* 0x31ba6: ble 0x31bb8 <_binary_00_TweedLux_bin_start+0x1bb8> */
    s3 = (s3 + s17); /* 0x31ba8: vadd.f32 s3, s3, s17 */
    fn = s3 < s2; fz = s3 == s2; fv = (s3 != s3) || (s2 != s2); fc = s3 >= s2 || fv; /* 0x31bac: vcmpe.f32 s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31bb0: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31bca; } /* 0x31bb4: ble 0x31bca <_binary_00_TweedLux_bin_start+0x1bca> */
    goto L31bc6; /* 0x31bb6: b 0x31bc6 <_binary_00_TweedLux_bin_start+0x1bc6> */
L31bb8:
    s3 = (s3 - s17); /* 0x31bb8: vsub.f32 s3, s3, s17 */
    fn = s3 < s2; fz = s3 == s2; fv = (s3 != s3) || (s2 != s2); fc = s3 >= s2 || fv; /* 0x31bbc: vcmpe.f32 s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31bc0: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31bca; } /* 0x31bc4: bhs 0x31bca <_binary_00_TweedLux_bin_start+0x1bca> */
L31bc6:
    s3 = s2; /* 0x31bc6: vmov.f32 s3, s2 */
L31bca:
    *(float *)(r5 + (28)) = s3; /* 0x31bca: vstr s3, [r5, #28] */
    r0 = *(uint8_t *)(r10 + (0)); /* 0x31bce: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x31bd2: cmp r0, #0x0 */
    if (z) { goto L32110; } /* 0x31bd4: beq.w 0x32110 <_binary_00_TweedLux_bin_start+0x2110> */
    fn = s0 < s4; fz = s0 == s4; fv = (s0 != s0) || (s4 != s4); fc = s0 >= s4 || fv; /* 0x31bd8: vcmp.f32 s0, s4 */
    r7 = r9 + ((r4 << 2)); /* 0x31bdc: add.w r7, r9, r4, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31be0: vmrs APSR_nzcv, fpscr */
    s6 = *(float *)(r7 + (0)); /* 0x31be4: vldr s6, [r7] */
    if (z) { goto L31ca4; } /* 0x31be8: beq 0x31ca4 <_binary_00_TweedLux_bin_start+0x1ca4> */
    s2 = 0x1.f5baac0000000p-1f; /* 0x31bea: vldr s2, [pc, #728] */
    s12 = 0x1.0291540000000p-1f; /* 0x31bee: vldr s12, [pc, #728] */
    s22 = 0x1.f098040000000p-2f; /* 0x31bf2: vldr s22, [pc, #728] */
    s13 = 0x1.03ca5a0000000p-1f; /* 0x31bf6: vldr s13, [pc, #728] */
    s23 = 0x1.ee25f80000000p-2f; /* 0x31bfa: vldr s23, [pc, #728] */
    s10 = 0x1.c643340000000p-15f; /* 0x31bfe: vldr s10, [pc, #728] */
    s11 = 0x1.3577640000000p-9f; /* 0x31c02: vldr s11, [pc, #728] */
    s14 = 0x1.046a680000000p-1f; /* 0x31c06: vldr s14, [pc, #728] */
    s15 = 0x1.fad63e0000000p-1f; /* 0x31c0a: vldr s15, [pc, #728] */
    s24 = 0x1.ecf4120000000p-2f; /* 0x31c0e: vldr s24, [pc, #728] */
    s5 = (s0 * s2); /* 0x31c12: vmul.f32 s5, s0, s2 */
    s2 = s0; /* 0x31c16: vmov.f32 s2, s0 */
    s7 = (s0 * s19); /* 0x31c1a: vmul.f32 s7, s0, s19 */
    s2 = s2 - (s16 * s26); /* 0x31c1e: vmls.f32 s2, s16, s26 */
    s3 = (s0 * s0); /* 0x31c22: vmul.f32 s3, s0, s0 */
    s4 = (s0 * s18); /* 0x31c26: vmul.f32 s4, s0, s18 */
    s5 = s5 + (s16 * s26); /* 0x31c2a: vmla.f32 s5, s16, s26 */
    r0 = (uintptr_t)((uint8_t *)state + 144); /* 0x31c2e: ldr r0, [pc, #0x2bc] */
    s9 = (s3 * s18); /* 0x31c30: vmul.f32 s9, s3, s18 */
    s2 = s2 - (s7 * s16); /* 0x31c34: vmls.f32 s2, s7, s16 */
    s8 = (s4 * s16); /* 0x31c38: vmul.f32 s8, s4, s16 */
    s4 = (s3 * s25); /* 0x31c3c: vmul.f32 s4, s3, s25 */
    s5 = s5 - (s7 * s16); /* 0x31c40: vmls.f32 s5, s7, s16 */
    s9 = s9 - (s0 * s18); /* 0x31c44: vmls.f32 s9, s0, s18 */
    s8 = s8 - (s0 * s21); /* 0x31c48: vmls.f32 s8, s0, s21 */
    s7 = s4; /* 0x31c4c: vmov.f32 s7, s4 */
    s2 = s2 - (s3 * s19); /* 0x31c50: vmls.f32 s2, s3, s19 */
    s7 = s7 + (s0 * s12); /* 0x31c54: vmla.f32 s7, s0, s12 */
    s4 = s4 + (s0 * s22); /* 0x31c58: vmla.f32 s4, s0, s22 */
    s5 = s5 - (s3 * s19); /* 0x31c5c: vmls.f32 s5, s3, s19 */
    s8 = s8 + (s3 * s18); /* 0x31c60: vmla.f32 s8, s3, s18 */
    s9 = s9 + (s16 * s18); /* 0x31c64: vmla.f32 s9, s16, s18 */
    s0 = (s2 + s20); /* 0x31c68: vadd.f32 s0, s2, s20 */
    s7 = s7 - (s16 * s13); /* 0x31c6c: vmls.f32 s7, s16, s13 */
    s4 = s4 - (s16 * s23); /* 0x31c70: vmls.f32 s4, s16, s23 */
    *(float *)(r0 + (0)) = s0; /* 0x31c74: vstr s0, [r0] */
    s2 = (s8 + s10); /* 0x31c78: vadd.f32 s2, s8, s10 */
    s0 = (s5 - s11); /* 0x31c7c: vsub.f32 s0, s5, s11 */
    s5 = (s9 - s15); /* 0x31c80: vsub.f32 s5, s9, s15 */
    s3 = (s7 + s14); /* 0x31c84: vadd.f32 s3, s7, s14 */
    *(float *)(r0 + (4)) = s2; /* 0x31c88: vstr s2, [r0, #4] */
    r1 = r0 + (0xc); /* 0x31c8c: add.w r1, r0, #0xc */
    s4 = (s4 + s24); /* 0x31c90: vadd.f32 s4, s4, s24 */
    *(float *)(r0 + (8)) = s0; /* 0x31c94: vstr s0, [r0, #8] */
    *(float *)(r1 + (0)) = s3; /* 0x31c98: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x31c9c: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s4; /* 0x31ca0: vstr s4, [r1, #8] */
L31ca4:
    s0 = 0x1.19999a0000000p+0f; /* 0x31ca4: vldr s0, [pc, #584] */
    r1 = (uintptr_t)((uint8_t *)state + 84); /* 0x31ca8: ldr r1, [pc, #0x248] */
    s0 = (s6 * s0); /* 0x31caa: vmul.f32 s0, s6, s0 */
    r0 = r1 - (0xc); /* 0x31cae: sub.w r0, r1, #0xc */
    r2 = r0 + (0x18); /* 0x31cb2: add.w r2, r0, #0x18 */
    *(float *)(r1 + (0)) = s0; /* 0x31cb6: vstr s0, [r1] */
    s2 = *(float *)(r0 + (0)); /* 0x31cba: vldr s2, [r0] */
    s4 = *(float *)(r0 + (4)); /* 0x31cbe: vldr s4, [r0, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x31cc2: vldr s3, [r1, #4] */
    s2 = (s0 * s2); /* 0x31cc6: vmul.f32 s2, s0, s2 */
    s5 = *(float *)(r1 + (8)); /* 0x31cca: vldr s5, [r1, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x31cce: vldr s7, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 32); /* 0x31cd2: ldr r0, [pc, #0x224] */
    s2 = s2 + (s3 * s4); /* 0x31cd4: vmla.f32 s2, s3, s4 */
    s4 = *(float *)(r2 + (4)); /* 0x31cd8: vldr s4, [r2, #4] */
    s6 = *(float *)(r0 + (0)); /* 0x31cdc: vldr s6, [r0] */
    s2 = s2 + (s5 * s7); /* 0x31ce0: vmla.f32 s2, s5, s7 */
    s5 = *(float *)(r2 + (8)); /* 0x31ce4: vldr s5, [r2, #8] */
    s7 = *(float *)(r0 + (4)); /* 0x31ce8: vldr s7, [r0, #4] */
    r0 = r1 + (0x24); /* 0x31cec: add.w r0, r1, #0x24 */
    s2 = s2 - (s4 * s6); /* 0x31cf0: vmls.f32 s2, s4, s6 */
    s2 = s2 - (s5 * s7); /* 0x31cf4: vmls.f32 s2, s5, s7 */
    *(float *)(r2 + (0)) = s2; /* 0x31cf8: vstr s2, [r2] */
    *(float *)(r1 + (8)) = s3; /* 0x31cfc: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x31d00: vstr s0, [r1, #4] */
    *(float *)(r2 + (8)) = s4; /* 0x31d04: vstr s4, [r2, #8] */
    *(float *)(r2 + (4)) = s2; /* 0x31d08: vstr s2, [r2, #4] */
    r1 = r0 - (0xc); /* 0x31d0c: sub.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s2; /* 0x31d10: vstr s2, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x31d14: vldr s0, [r1] */
    s3 = *(float *)(r1 + (4)); /* 0x31d18: vldr s3, [r1, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x31d1c: vldr s4, [r0, #4] */
    s0 = (s2 * s0); /* 0x31d20: vmul.f32 s0, s2, s0 */
    s7 = *(float *)(r0 + (8)); /* 0x31d24: vldr s7, [r0, #8] */
    s5 = *(float *)(r1 + (8)); /* 0x31d28: vldr s5, [r1, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 40); /* 0x31d2c: ldr r1, [pc, #0x1cc] */
    r2 = r0 + (0xc); /* 0x31d2e: add.w r2, r0, #0xc */
    s0 = s0 + (s4 * s3); /* 0x31d32: vmla.f32 s0, s4, s3 */
    s3 = *(float *)(r2 + (4)); /* 0x31d36: vldr s3, [r2, #4] */
    s6 = *(float *)(r1 + (0)); /* 0x31d3a: vldr s6, [r1] */
    s0 = s0 + (s7 * s5); /* 0x31d3e: vmla.f32 s0, s7, s5 */
    s5 = *(float *)(r2 + (8)); /* 0x31d42: vldr s5, [r2, #8] */
    s7 = *(float *)(r1 + (4)); /* 0x31d46: vldr s7, [r1, #4] */
    r1 = r0 + (0x30); /* 0x31d4a: add.w r1, r0, #0x30 */
    s0 = s0 - (s3 * s6); /* 0x31d4e: vmls.f32 s0, s3, s6 */
    s0 = s0 - (s5 * s7); /* 0x31d52: vmls.f32 s0, s5, s7 */
    *(float *)(r2 + (0)) = s0; /* 0x31d56: vstr s0, [r2] */
    *(float *)(r0 + (8)) = s4; /* 0x31d5a: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31d5e: vstr s2, [r0, #4] */
    *(float *)(r2 + (8)) = s3; /* 0x31d62: vstr s3, [r2, #8] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31d66: adds r0, #0x18 */
    *(float *)(r2 + (4)) = s0; /* 0x31d68: vstr s0, [r2, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x31d6c: vstr s0, [r1] */
    s2 = *(float *)(r0 + (0)); /* 0x31d70: vldr s2, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x31d74: vldr s3, [r0, #4] */
    s5 = *(float *)(r1 + (4)); /* 0x31d78: vldr s5, [r1, #4] */
    s2 = (s0 * s2); /* 0x31d7c: vmul.f32 s2, s0, s2 */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x31d80: adds r0, #0x24 */
    r2 = r0 - (0x24); /* 0x31d82: sub.w r2, r0, #0x24 */
    s6 = *(float *)(r1 + (8)); /* 0x31d86: vldr s6, [r1, #8] */
    s2 = s2 + (s5 * s3); /* 0x31d8a: vmla.f32 s2, s5, s3 */
    s7 = *(float *)(r2 + (8)); /* 0x31d8e: vldr s7, [r2, #8] */
    r2 = r0 - (0x18); /* 0x31d92: sub.w r2, r0, #0x18 */
    s4 = *(float *)(r0 + (4)); /* 0x31d96: vldr s4, [r0, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x31d9a: vldr s3, [r2, #4] */
    s8 = *(float *)(r2 + (0)); /* 0x31d9e: vldr s8, [r2] */
    s2 = s2 + (s6 * s7); /* 0x31da2: vmla.f32 s2, s6, s7 */
    s6 = *(float *)(r0 + (8)); /* 0x31da6: vldr s6, [r0, #8] */
    s7 = *(float *)(r2 + (8)); /* 0x31daa: vldr s7, [r2, #8] */
    *(float *)(r1 + (8)) = s5; /* 0x31dae: vstr s5, [r1, #8] */
    r2 = r0 + (0xc); /* 0x31db2: add.w r2, r0, #0xc */
    s2 = s2 - (s4 * s3); /* 0x31db6: vmls.f32 s2, s4, s3 */
    s2 = s2 - (s6 * s7); /* 0x31dba: vmls.f32 s2, s6, s7 */
    s3 = (s2 / s8); /* 0x31dbe: vdiv.f32 s3, s2, s8 */
    s2 = (s3 * s1); /* 0x31dc2: vmul.f32 s2, s3, s1 */
    *(float *)(r1 + (4)) = s0; /* 0x31dc6: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s4; /* 0x31dca: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s3; /* 0x31dce: vstr s3, [r0, #4] */
    *(float *)(r0 + (0)) = s2; /* 0x31dd2: vstr s2, [r0] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31dd6: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s2; /* 0x31dd8: vstr s2, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x31ddc: vldr s0, [r2] */
    s4 = *(float *)(r2 + (4)); /* 0x31de0: vldr s4, [r2, #4] */
    s5 = *(float *)(r0 + (4)); /* 0x31de4: vldr s5, [r0, #4] */
    s0 = (s2 * s0); /* 0x31de8: vmul.f32 s0, s2, s0 */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31dec: adds r0, #0xc */
    r1 = r0 - (0xc); /* 0x31dee: sub.w r1, r0, #0xc */
    s3 = *(float *)(r2 + (8)); /* 0x31df2: vldr s3, [r2, #8] */
    s0 = s0 + (s5 * s4); /* 0x31df6: vmla.f32 s0, s5, s4 */
    s7 = *(float *)(r1 + (8)); /* 0x31dfa: vldr s7, [r1, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 48); /* 0x31dfe: ldr r1, [pc, #0x100] */
    r3 = r0 - (0xc); /* 0x31e00: sub.w r3, r0, #0xc */
    s4 = *(float *)(r0 + (4)); /* 0x31e04: vldr s4, [r0, #4] */
    r2 = r0 + (0xc); /* 0x31e08: add.w r2, r0, #0xc */
    s6 = *(float *)(r1 + (0)); /* 0x31e0c: vldr s6, [r1] */
    s0 = s0 + (s7 * s3); /* 0x31e10: vmla.f32 s0, s7, s3 */
    s3 = *(float *)(r0 + (8)); /* 0x31e14: vldr s3, [r0, #8] */
    s7 = *(float *)(r1 + (4)); /* 0x31e18: vldr s7, [r1, #4] */
    r1 = r0 + (0x18); /* 0x31e1c: add.w r1, r0, #0x18 */
    s0 = s0 - (s4 * s6); /* 0x31e20: vmls.f32 s0, s4, s6 */
    s6 = 5.000000e-01f; /* 0x31e24: vmov.f32 s6, #5.000000e-01 */
    s0 = s0 - (s3 * s7); /* 0x31e28: vmls.f32 s0, s3, s7 */
    *(float *)(r0 + (0)) = s0; /* 0x31e2c: vstr s0, [r0] */
    *(float *)(r3 + (8)) = s5; /* 0x31e30: vstr s5, [r3, #8] */
    s3 = (s0 * s6); /* 0x31e34: vmul.f32 s3, s0, s6 */
    *(float *)(r3 + (4)) = s2; /* 0x31e38: vstr s2, [r3, #4] */
    *(float *)(r0 + (8)) = s4; /* 0x31e3c: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31e40: vstr s0, [r0, #4] */
    *(float *)(r1 + (0)) = s3; /* 0x31e44: vstr s3, [r1] */
    s0 = *(float *)(r2 + (0)); /* 0x31e48: vldr s0, [r2] */
    s4 = *(float *)(r2 + (4)); /* 0x31e4c: vldr s4, [r2, #4] */
    s5 = *(float *)(r1 + (4)); /* 0x31e50: vldr s5, [r1, #4] */
    s2 = (s3 * s0); /* 0x31e54: vmul.f32 s2, s3, s0 */
    r0 = (uintptr_t)((uint8_t *)state + 56); /* 0x31e58: ldr r0, [pc, #0xa8] */
    s6 = *(float *)(r2 + (8)); /* 0x31e5a: vldr s6, [r2, #8] */
    s0 = *(float *)(r1 + (8)); /* 0x31e5e: vldr s0, [r1, #8] */
    s2 = s2 + (s5 * s4); /* 0x31e62: vmla.f32 s2, s5, s4 */
    s7 = *(float *)(r0 + (0)); /* 0x31e66: vldr s7, [r0] */
    r0 = r1 + (0xc); /* 0x31e6a: add.w r0, r1, #0xc */
    s4 = *(float *)(r0 + (4)); /* 0x31e6e: vldr s4, [r0, #4] */
    s2 = s2 + (s0 * s6); /* 0x31e72: vmla.f32 s2, s0, s6 */
    s0 = *(float *)(r0 + (8)); /* 0x31e76: vldr s0, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 56); /* 0x31e7a: ldr r0, [pc, #0x88] */
    s6 = *(float *)(r0 + (4)); /* 0x31e7c: vldr s6, [r0, #4] */
    s2 = s2 - (s4 * s7); /* 0x31e80: vmls.f32 s2, s4, s7 */
    r0 = r1 + (0x24); /* 0x31e84: add.w r0, r1, #0x24 */
    r2 = r0 - (0xc); /* 0x31e88: sub.w r2, r0, #0xc */
    s2 = s2 - (s0 * s6); /* 0x31e8c: vmls.f32 s2, s0, s6 */
    s0 = __builtin_fabsf(s2); /* 0x31e90: vabs.f32 s0, s2 */
    goto L31f08; /* 0x31e94: b 0x31f08 <_binary_00_TweedLux_bin_start+0x1f08> */
L31f08:
    r3 = r0 - (0x18); /* 0x31f08: sub.w r3, r0, #0x18 */
    *(float *)(r3 + (0)) = s2; /* 0x31f0c: vstr s2, [r3] */
    *(float *)(r1 + (8)) = s5; /* 0x31f10: vstr s5, [r1, #8] */
    *(float *)(r1 + (4)) = s3; /* 0x31f14: vstr s3, [r1, #4] */
    r1 = r0 - (0x18); /* 0x31f18: sub.w r1, r0, #0x18 */
    *(float *)(r1 + (8)) = s4; /* 0x31f1c: vstr s4, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x31f20: vstr s2, [r1, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x31f24: vstr s0, [r0] */
    s3 = *(float *)(r2 + (0)); /* 0x31f28: vldr s3, [r2] */
    s5 = *(float *)(r2 + (4)); /* 0x31f2c: vldr s5, [r2, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x31f30: vldr s4, [r0, #4] */
    s3 = (s0 * s3); /* 0x31f34: vmul.f32 s3, s0, s3 */
    s6 = *(float *)(r2 + (8)); /* 0x31f38: vldr s6, [r2, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 64); /* 0x31f3c: ldr r2, [pc, #0x1e0] */
    r1 = r0 + (0xc); /* 0x31f3e: add.w r1, r0, #0xc */
    s3 = s3 + (s4 * s5); /* 0x31f42: vmla.f32 s3, s4, s5 */
    s5 = *(float *)(r0 + (8)); /* 0x31f46: vldr s5, [r0, #8] */
    s7 = *(float *)(r1 + (8)); /* 0x31f4a: vldr s7, [r1, #8] */
    s3 = s3 + (s5 * s6); /* 0x31f4e: vmla.f32 s3, s5, s6 */
    s6 = *(float *)(r2 + (0)); /* 0x31f52: vldr s6, [r2] */
    s5 = *(float *)(r1 + (4)); /* 0x31f56: vldr s5, [r1, #4] */
    s3 = s3 - (s5 * s6); /* 0x31f5a: vmls.f32 s3, s5, s6 */
    s6 = *(float *)(r2 + (4)); /* 0x31f5e: vldr s6, [r2, #4] */
    s3 = s3 - (s7 * s6); /* 0x31f62: vmls.f32 s3, s7, s6 */
    *(float *)(r1 + (0)) = s3; /* 0x31f66: vstr s3, [r1] */
    *(float *)(r0 + (8)) = s4; /* 0x31f6a: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31f6e: vstr s0, [r0, #4] */
    *(float *)(r1 + (8)) = s5; /* 0x31f72: vstr s5, [r1, #8] */
    *(float *)(r1 + (4)) = s3; /* 0x31f76: vstr s3, [r1, #4] */
    *(float *)(r5 + (0)) = s2; /* 0x31f7a: vstr s2, [r5] */
    s0 = *(float *)(r5 + (4)); /* 0x31f7e: vldr s0, [r5, #4] */
    s4 = 0x1.99999a0000000p-4f; /* 0x31f82: vldr s4, [pc, #416] */
    s24 = 2.500000e-01f; /* 0x31f86: vmov.f32 s24, #2.500000e-01 */
    s23 = 5.000000e+00f; /* 0x31f8a: vmov.f32 s23, #5.000000e+00 */
    s24 = s24 - (s1 * s4); /* 0x31f8e: vmls.f32 s24, s1, s4 */
    s1 = 6.000000e+00f; /* 0x31f92: vmov.f32 s1, #6.000000e+00 */
    s27 = 1.000000e+00f; /* 0x31f96: vmov.f32 s27, #1.000000e+00 */
    s23 = s23 + (s3 * s1); /* 0x31f9a: vmla.f32 s23, s3, s1 */
    s3 = 3.000000e+00f; /* 0x31f9e: vmov.f32 s3, #3.000000e+00 */
    s1 = s27; /* 0x31fa2: vmov.f32 s1, s27 */
    s4 = 1.000000e+00f; /* 0x31fa6: vmov.f32 s4, #1.000000e+00 */
    s2 = (s2 - s0); /* 0x31faa: vsub.f32 s2, s2, s0 */
    s30 = s0; /* 0x31fae: vmov.f32 s30, s0 */
    s1 = s1 + (s23 * s3); /* 0x31fb2: vmla.f32 s1, s23, s3 */
    s22 = s0; /* 0x31fb6: vmov.f32 s22, s0 */
    r1 = 0x3d23d70au; /* 0x31fba: ldr r1, [pc, #0x16c] */
    s31 = (s4 / s1); /* 0x31fbc: vdiv.f32 s31, s4, s1 */
    s1 = (s2 / s3); /* 0x31fc0: vdiv.f32 s1, s2, s3 */
    s2 = 2.000000e+00f; /* 0x31fc4: vmov.f32 s2, #2.000000e+00 */
    r0 = to_bits(s31); /* 0x31fc8: vmov r0, s31 */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x31fcc: cmp r0, r1 */
    s30 = s30 + (s1 * s2); /* 0x31fce: vmla.f32 s30, s1, s2 */
    s22 = s22 + (s1 * s3); /* 0x31fd2: vmla.f32 s22, s1, s3 */
    s29 = (s0 + s1); /* 0x31fd6: vadd.f32 s29, s0, s1 */
    if (z || n != v) { s31 = 0x1.47ae140000000p-5f; } /* 0x31fdc: vldrle s31, [pc, #332] */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x31fe0: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31fe4: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31ffc; } /* 0x31fe8: ble 0x31ffc <_binary_00_TweedLux_bin_start+0x1ffc> */
    s0 = -(s23 * s0); /* 0x31fea: vnmul.f32 s0, s23, s0 */
    s0 = stock_drive_exp(s0); /* 0x31fee: bl 0x30650 <_binary_00_TweedLux_bin_start+0x650> */
    s0 = (s27 - s0); /* 0x31ff2: vsub.f32 s0, s27, s0 */
    s0 = (s0 * s24); /* 0x31ff6: vmul.f32 s0, s0, s24 */
    goto L3200c; /* 0x31ffa: b 0x3200c <_binary_00_TweedLux_bin_start+0x200c> */
L31ffc:
    s0 = (s0 * s23); /* 0x31ffc: vmul.f32 s0, s0, s23 */
    s0 = stock_drive_exp(s0); /* 0x32000: bl 0x30650 <_binary_00_TweedLux_bin_start+0x650> */
    s0 = (s27 - s0); /* 0x32004: vsub.f32 s0, s27, s0 */
    s0 = -(s24 * s0); /* 0x32008: vnmul.f32 s0, s24, s0 */
L3200c:
    fn = s29 < 0.0f; fz = s29 == 0.0f; fv = (s29 != s29) || (0.0f != 0.0f); fc = s29 >= 0.0f || fv; /* 0x3200c: vcmpe.f32 s29, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32010: vmrs APSR_nzcv, fpscr */
    s28 = (s0 * s31); /* 0x32014: vmul.f32 s28, s0, s31 */
    if (z || n != v) { goto L3202c; } /* 0x32018: ble 0x3202c <_binary_00_TweedLux_bin_start+0x202c> */
    s0 = -(s23 * s29); /* 0x3201a: vnmul.f32 s0, s23, s29 */
    s0 = stock_drive_exp(s0); /* 0x3201e: bl 0x30650 <_binary_00_TweedLux_bin_start+0x650> */
    s0 = (s27 - s0); /* 0x32022: vsub.f32 s0, s27, s0 */
    s0 = (s0 * s24); /* 0x32026: vmul.f32 s0, s0, s24 */
    goto L3203c; /* 0x3202a: b 0x3203c <_binary_00_TweedLux_bin_start+0x203c> */
L3202c:
    s0 = (s29 * s23); /* 0x3202c: vmul.f32 s0, s29, s23 */
    s0 = stock_drive_exp(s0); /* 0x32030: bl 0x30650 <_binary_00_TweedLux_bin_start+0x650> */
    s0 = (s27 - s0); /* 0x32034: vsub.f32 s0, s27, s0 */
    s0 = -(s24 * s0); /* 0x32038: vnmul.f32 s0, s24, s0 */
L3203c:
    fn = s30 < 0.0f; fz = s30 == 0.0f; fv = (s30 != s30) || (0.0f != 0.0f); fc = s30 >= 0.0f || fv; /* 0x3203c: vcmpe.f32 s30, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32040: vmrs APSR_nzcv, fpscr */
    s29 = (s0 * s31); /* 0x32044: vmul.f32 s29, s0, s31 */
    if (z || n != v) { goto L3205c; } /* 0x32048: ble 0x3205c <_binary_00_TweedLux_bin_start+0x205c> */
    s0 = -(s23 * s30); /* 0x3204a: vnmul.f32 s0, s23, s30 */
    s0 = stock_drive_exp(s0); /* 0x3204e: bl 0x30650 <_binary_00_TweedLux_bin_start+0x650> */
    s0 = (s27 - s0); /* 0x32052: vsub.f32 s0, s27, s0 */
    s0 = (s0 * s24); /* 0x32056: vmul.f32 s0, s0, s24 */
    goto L3206c; /* 0x3205a: b 0x3206c <_binary_00_TweedLux_bin_start+0x206c> */
L3205c:
    s0 = (s30 * s23); /* 0x3205c: vmul.f32 s0, s30, s23 */
    s0 = stock_drive_exp(s0); /* 0x32060: bl 0x30650 <_binary_00_TweedLux_bin_start+0x650> */
    s0 = (s27 - s0); /* 0x32064: vsub.f32 s0, s27, s0 */
    s0 = -(s24 * s0); /* 0x32068: vnmul.f32 s0, s24, s0 */
L3206c:
    fn = s22 < 0.0f; fz = s22 == 0.0f; fv = (s22 != s22) || (0.0f != 0.0f); fc = s22 >= 0.0f || fv; /* 0x3206c: vcmpe.f32 s22, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32070: vmrs APSR_nzcv, fpscr */
    s30 = (s0 * s31); /* 0x32074: vmul.f32 s30, s0, s31 */
    if (z || n != v) { goto L3208c; } /* 0x32078: ble 0x3208c <_binary_00_TweedLux_bin_start+0x208c> */
    s0 = -(s23 * s22); /* 0x3207a: vnmul.f32 s0, s23, s22 */
    s0 = stock_drive_exp(s0); /* 0x3207e: bl 0x30650 <_binary_00_TweedLux_bin_start+0x650> */
    s0 = (s27 - s0); /* 0x32082: vsub.f32 s0, s27, s0 */
    s0 = (s0 * s24); /* 0x32086: vmul.f32 s0, s0, s24 */
    goto L3209c; /* 0x3208a: b 0x3209c <_binary_00_TweedLux_bin_start+0x209c> */
L3208c:
    s0 = (s22 * s23); /* 0x3208c: vmul.f32 s0, s22, s23 */
    s0 = stock_drive_exp(s0); /* 0x32090: bl 0x30650 <_binary_00_TweedLux_bin_start+0x650> */
    s0 = (s27 - s0); /* 0x32094: vsub.f32 s0, s27, s0 */
    s0 = -(s24 * s0); /* 0x32098: vnmul.f32 s0, s24, s0 */
L3209c:
    r1 = (uintptr_t)((uint8_t *)state + 300); /* 0x3209c: ldr r1, [pc, #0x90] */
    r2 = 0x90; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x3209e: movs r2, #0x90 */
    s22 = s16; /* 0x320a0: vmov.f32 s22, s16 */
    r6 = r1; /* 0x320a4: mov r6, r1 */
    s23 = (s0 * s31); /* 0x320a6: vmul.f32 s23, s0, s31 */
    r0 = r6 + (0x10); /* 0x320aa: add.w r0, r6, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x320ae: bl 0x300b2 <_binary_00_TweedLux_bin_start+0xb2> */
    *(float *)(r6 + (12)) = s28; /* 0x320b2: vstr s28, [r6, #12] */
    *(float *)(r6 + (8)) = s29; /* 0x320b6: vstr s29, [r6, #8] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 1028); /* 0x320ba: ldr r3, [pc, #0x78] */
    r2 = 0x27; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x320bc: movs r2, #0x27 */
    *(float *)(r6 + (4)) = s30; /* 0x320be: vstr s30, [r6, #4] */
    *(float *)(r6 + (0)) = s23; /* 0x320c2: vstr s23, [r6] */
L320c8:
    r0 = r3 + ((r2 << 2)); /* 0x320c8: add.w r0, r3, r2, lsl #2 */
    r1 = r6 + ((r2 << 2)); /* 0x320cc: add.w r1, r6, r2, lsl #2 */
    s3 = *(float *)(r0 + (0)); /* 0x320d0: vldr s3, [r0] */
    s1 = *(float *)(r1 + (0)); /* 0x320d4: vldr s1, [r1] */
    s2 = *(float *)(r0 + (-4)); /* 0x320d8: vldr s2, [r0, #-4] */
    s0 = *(float *)(r1 + (-4)); /* 0x320dc: vldr s0, [r1, #-4] */
    s22 = s22 + (s3 * s1); /* 0x320e0: vmla.f32 s22, s3, s1 */
    flags_sub(r2, 0x2, &n, &z, &c, &v); r2 = r2 - (0x2); /* 0x320e4: subs r2, r2, #0x2 */
    flags_sub(r2, 0xffffffff, &n, &z, &c, &v); /* 0x320e6: cmp.w r2, #0xffffffff */
    s22 = s22 + (s2 * s0); /* 0x320ea: vmla.f32 s22, s2, s0 */
    if (!z && n == v) { goto L320c8; } /* 0x320ee: bgt 0x320c8 <_binary_00_TweedLux_bin_start+0x20c8> */
    s0 = *(float *)(r5 + (0)); /* 0x320f0: vldr s0, [r5] */
    s1 = 0x1.b800000000000p+7f; /* 0x320f4: vldr s1, [pc, #64] */
    *(float *)(r5 + (4)) = s0; /* 0x320f8: vstr s0, [r5, #4] */
    s0 = *(float *)(r5 + (28)); /* 0x320fc: vldr s0, [r5, #28] */
    s1 = (s22 * s1); /* 0x32100: vmul.f32 s1, s22, s1 */
    s0 = (s1 * s0); /* 0x32104: vmul.f32 s0, s1, s0 */
    *(float *)(r7 + (0)) = s0; /* 0x32108: vstr s0, [r7] */
    *(float *)(r7 + (4)) = s0; /* 0x3210c: vstr s0, [r7, #4] */
L32110:
    flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x32110: adds r4, r4, #0x2 */
    flags_sub(r4, r8, &n, &z, &c, &v); /* 0x32112: cmp r4, r8 */
    if (n != v) { goto L31b08; } /* 0x32114: blt.w 0x31b08 <_binary_00_TweedLux_bin_start+0x1b08> */
    return; /* 0x3211c: pop.w {r4, r5, r6, r7, r8, r9, r10, pc} */
}

AMPERO_EFFECT(init, process);
