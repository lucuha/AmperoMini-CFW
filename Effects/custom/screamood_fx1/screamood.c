/* C transcription of Screamood. Stock FX1 SHA-256: 0b7daf55a54c79b28f58cbe2320f737e0053c5702d8d861ad7c0610934999134 */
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

static void init_switch_filters(void)
{
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r3 = 0;
    float s0 = 0, s1 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x24b74: ldr r2, [pc, #0xb8] */
    s0 = 0x1.17dee00000000p-1f; /* 0x24b76: vldr s0, [pc, #188] */
    r3 = r2; /* 0x24b7a: mov r3, r2 */
    r1 = (uintptr_t)((uint8_t *)state + 72); /* 0x24b7c: ldr r1, [pc, #0xb8] */
    s1 = *(float *)(r2 + (36)); /* 0x24b7e: vldr s1, [r2, #36] */
    s2 = *(float *)(r3 + (12)); /* 0x24b82: vldr s2, [r3, #12] */
    r0 = r1 + (0xc); /* 0x24b86: add.w r0, r1, #0xc */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x24b8a: vcmpe.f32 s1, #0 */
    s2 = (s2 + s0); /* 0x24b8e: vadd.f32 s2, s2, s0 */
    s0 = *(float *)(r2 + (12)); /* 0x24b92: vldr s0, [r2, #12] */
    n = fn; z = fz; c = fc; v = fv; /* 0x24b96: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L24be6; } /* 0x24b9a: bne 0x24be6 */
    s9 = 0x1.6feda60000000p+5f; /* 0x24b9c: vldr s9, [pc, #156] */
    s3 = 0x1.48af740000000p+2f; /* 0x24ba0: vldr s3, [pc, #156] */
    s6 = -0x1.e701100000000p+0f; /* 0x24ba4: vldr s6, [pc, #156] */
    s1 = 0x1.347c4c0000000p-3f; /* 0x24ba8: vldr s1, [pc, #156] */
    s8 = -0x1.60b59e0000000p+5f; /* 0x24bac: vldr s8, [pc, #156] */
    s4 = 0x1.397d020000000p+2f; /* 0x24bb0: vldr s4, [pc, #156] */
    s3 = s3 + (s0 * s9); /* 0x24bb4: vmla.f32 s3, s0, s9 */
    s1 = -s1 + (s0 * s6); /* 0x24bb8: vnmls.f32 s1, s0, s6 */
    s7 = 0x1.ce021e0000000p-1f; /* 0x24bbc: vldr s7, [pc, #148] */
    s5 = 0x1.3c96b20000000p-2f; /* 0x24bc0: vldr s5, [pc, #148] */
    s4 = -s4 + (s0 * s8); /* 0x24bc4: vnmls.f32 s4, s0, s8 */
    *(float *)(r1 + (0)) = s3; /* 0x24bc8: vstr s3, [r1] */
    s5 = -s5 + (s0 * s7); /* 0x24bcc: vnmls.f32 s5, s0, s7 */
    *(float *)(r1 + (4)) = s1; /* 0x24bd0: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s4; /* 0x24bd4: vstr s4, [r1, #8] */
    *(float *)(r0 + (0)) = s2; /* 0x24bd8: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x24bdc: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s5; /* 0x24be0: vstr s5, [r0, #8] */
    return; /* 0x24be4: bx lr */
L24be6: s9 = 0x1.797d1c0000000p+5f; /* 0x24be6: vldr s9, [pc, #116] */
    s3 = 0x1.507c960000000p+2f; /* 0x24bea: vldr s3, [pc, #116] */
    s4 = -0x1.f3f09a0000000p+0f; /* 0x24bee: vldr s4, [pc, #116] */
    s1 = 0x1.6d0da80000000p-3f; /* 0x24bf2: vldr s1, [pc, #116] */
    s8 = -0x1.69dd980000000p+5f; /* 0x24bf6: vldr s8, [pc, #116] */
    s5 = 0x1.4265cc0000000p+2f; /* 0x24bfa: vldr s5, [pc, #116] */
    s3 = s3 + (s0 * s9); /* 0x24bfe: vmla.f32 s3, s0, s9 */
    s1 = -s1 + (s0 * s4); /* 0x24c02: vnmls.f32 s1, s0, s4 */
    s7 = 0x1.e7e13a0000000p-1f; /* 0x24c06: vldr s7, [pc, #108] */
    s6 = 0x1.4e51240000000p-2f; /* 0x24c0a: vldr s6, [pc, #108] */
    s5 = -s5 + (s0 * s8); /* 0x24c0e: vnmls.f32 s5, s0, s8 */
    *(float *)(r1 + (0)) = s3; /* 0x24c12: vstr s3, [r1] */
    s6 = -s6 + (s0 * s7); /* 0x24c16: vnmls.f32 s6, s0, s7 */
    *(float *)(r1 + (4)) = s1; /* 0x24c1a: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s5; /* 0x24c1e: vstr s5, [r1, #8] */
    *(float *)(r0 + (0)) = s2; /* 0x24c22: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x24c26: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s6; /* 0x24c2a: vstr s6, [r0, #8] */
    return; /* 0x24c2e: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s16 = 0, s17 = 0, s18 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x2411c: push {r4, r5, r6, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x2411e: ldr r2, [pc, #0x288] */
    ; /* 0x24120: vpush {d8, d9} */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x24124: ldrh r1, [r0] */
    r1 = r2 + (((uint32_t)r1 << 2)); /* 0x24126: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((const uint8_t *)level_scale_and_fir + 0); /* 0x2412a: ldr r2, [pc, #0x284] */
    s0 = *(float *)(r1 + (0)); /* 0x2412c: vldr s0, [r1] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x24130: ldr r1, [pc, #0x278] */
    *(float *)(r1 + (12)) = s0; /* 0x24132: vstr s0, [r1, #12] */
    r1 = *(uint16_t *)(r0 + (0x2)); /* 0x24136: ldrh r1, [r0, #0x2] */
    s1 = *(float *)(r2 + (0)); /* 0x24138: vldr s1, [r2] */
    s0 = from_bits(r1); /* 0x2413c: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x24140: ldr r1, [pc, #0x268] */
    s0 = (float)to_bits(s0); /* 0x24142: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x24146: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (20)) = s0; /* 0x2414a: vstr s0, [r1, #20] */
    r1 = *(uint16_t *)(r0 + (0x4)); /* 0x2414e: ldrh r1, [r0, #0x4] */
    s1 = *(float *)(r2 + (0)); /* 0x24150: vldr s1, [r2] */
    s0 = from_bits(r1); /* 0x24154: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x24158: ldr r1, [pc, #0x250] */
    s0 = (float)to_bits(s0); /* 0x2415a: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x2415e: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (28)) = s0; /* 0x24162: vstr s0, [r1, #28] */
    r1 = *(uint16_t *)(r0 + (0x6)); /* 0x24166: ldrh r1, [r0, #0x6] */
    s0 = from_bits(r1); /* 0x24168: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x2416c: ldr r1, [pc, #0x23c] */
    s0 = (float)to_bits(s0); /* 0x2416e: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (36)) = s0; /* 0x24172: vstr s0, [r1, #36] */
    r0 = *(uint16_t *)(r0 + (0x8)); /* 0x24176: ldrh r0, [r0, #0x8] */
    s0 = 0x0.0p+0f; /* 0x24178: vldr s0, [pc, #568] */
    s1 = from_bits(r0); /* 0x2417c: vmov s1, r0 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x24180: ldr r2, [pc, #0x228] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x24182: movs r1, #0x0 */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x24184: ldr r0, [pc, #0x230] */
    s1 = (float)to_bits(s1); /* 0x24186: vcvt.f32.u32 s1, s1 */
    *(float *)(r2 + (44)) = s1; /* 0x2418a: vstr s1, [r2, #44] */
    *(float *)(r2 + (0)) = s0; /* 0x2418e: vstr s0, [r2] */
    *(float *)(r2 + (4)) = s0; /* 0x24192: vstr s0, [r2, #4] */
    *(AliasWord *)(r0 + (0x18)) = r1; /* 0x24196: str r1, [r0, #0x18] */
    *(AliasWord *)(r0 + (0x1c)) = r1; /* 0x24198: str r1, [r0, #0x1c] */
    *(AliasWord *)(r0 + (0x20)) = r1; /* 0x2419a: str r1, [r0, #0x20] */
    *(AliasWord *)(r0 + (0x24)) = r1; /* 0x2419c: str r1, [r0, #0x24] */
    *(AliasWord *)(r0 + (0x28)) = r1; /* 0x2419e: str r1, [r0, #0x28] */
    *(AliasWord *)(r0 + (0x2c)) = r1; /* 0x241a0: str r1, [r0, #0x2c] */
    *(AliasWord *)(r0 + (0x48)) = r1; /* 0x241a2: str r1, [r0, #0x48] */
    *(AliasWord *)(r0 + (0x4c)) = r1; /* 0x241a4: str r1, [r0, #0x4c] */
    *(AliasWord *)(r0 + (0x50)) = r1; /* 0x241a6: str r1, [r0, #0x50] */
    *(AliasWord *)(r0 + (0x54)) = r1; /* 0x241a8: str r1, [r0, #0x54] */
    *(AliasWord *)(r0 + (0x58)) = r1; /* 0x241aa: str r1, [r0, #0x58] */
    *(AliasWord *)(r0 + (0x5c)) = r1; /* 0x241ac: str r1, [r0, #0x5c] */
    *(AliasWord *)(r0 + (0x6c)) = r1; /* 0x241ae: str r1, [r0, #0x6c] */
    *(AliasWord *)(r0 + (0x70)) = r1; /* 0x241b0: str r1, [r0, #0x70] */
    *(AliasWord *)(r0 + (0x74)) = r1; /* 0x241b2: str r1, [r0, #0x74] */
    *(AliasWord *)(r0 + (0x78)) = r1; /* 0x241b4: str r1, [r0, #0x78] */
    *(AliasWord *)(r0 + (0x7c)) = r1; /* 0x241b6: str r1, [r0, #0x7c] */
    *(AliasWord *)(r0 + (0x80)) = r1; /* 0x241b8: str.w r1, [r0, #0x80] */
    *(AliasWord *)(r0 + (0x90)) = r1; /* 0x241bc: str.w r1, [r0, #0x90] */
    *(AliasWord *)(r0 + (0x94)) = r1; /* 0x241c0: str.w r1, [r0, #0x94] */
    *(AliasWord *)(r0 + (0x98)) = r1; /* 0x241c4: str.w r1, [r0, #0x98] */
    *(AliasWord *)(r0 + (0x9c)) = r1; /* 0x241c8: str.w r1, [r0, #0x9c] */
    *(AliasWord *)(r0 + (0xa0)) = r1; /* 0x241cc: str.w r1, [r0, #0xa0] */
    *(AliasWord *)(r0 + (0xa4)) = r1; /* 0x241d0: str.w r1, [r0, #0xa4] */
    *(AliasWord *)(r0 + (0xb4)) = r1; /* 0x241d4: str.w r1, [r0, #0xb4] */
    *(AliasWord *)(r0 + (0xb8)) = r1; /* 0x241d8: str.w r1, [r0, #0xb8] */
    *(AliasWord *)(r0 + (0xbc)) = r1; /* 0x241dc: str.w r1, [r0, #0xbc] */
    *(AliasWord *)(r0 + (0xc0)) = r1; /* 0x241e0: str.w r1, [r0, #0xc0] */
    *(AliasWord *)(r0 + (0xc4)) = r1; /* 0x241e4: str.w r1, [r0, #0xc4] */
    *(AliasWord *)(r0 + (0xc8)) = r1; /* 0x241e8: str.w r1, [r0, #0xc8] */
    *(AliasWord *)(r0 + (0xe4)) = r1; /* 0x241ec: str.w r1, [r0, #0xe4] */
    *(AliasWord *)(r0 + (0xe8)) = r1; /* 0x241f0: str.w r1, [r0, #0xe8] */
    *(AliasWord *)(r0 + (0xec)) = r1; /* 0x241f4: str.w r1, [r0, #0xec] */
    *(AliasWord *)(r0 + (0xf0)) = r1; /* 0x241f8: str.w r1, [r0, #0xf0] */
    *(AliasWord *)(r0 + (0xf4)) = r1; /* 0x241fc: str.w r1, [r0, #0xf4] */
    *(AliasWord *)(r0 + (0xf8)) = r1; /* 0x24200: str.w r1, [r0, #0xf8] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x24204: movs r1, #0xa0 */
    flags_add(r0, 0xfc, &n, &z, &c, &v); r0 = r0 + (0xfc); /* 0x24206: adds r0, #0xfc */
    memset((void*)r0, 0, r1); /* 0x24208: bl 0x2392c */
    init_switch_filters(); /* 0x2420c: bl 0x24b74 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x24210: ldr r0, [pc, #0x198] */
    s0 = *(float *)(r0 + (20)); /* 0x24212: vldr s0, [r0, #20] */
    s3 = 0x1.8f88240000000p-5f; /* 0x24216: vldr s3, [pc, #420] */
    s2 = 0x1.a382260000000p-5f; /* 0x2421a: vldr s2, [pc, #420] */
    s5 = -0x1.8f88240000000p-5f; /* 0x2421e: vldr s5, [pc, #420] */
    s4 = -0x1.e488400000000p+0f; /* 0x24222: vldr s4, [pc, #420] */
    s6 = 0x1.c9107c0000000p-1f; /* 0x24226: vldr s6, [pc, #420] */
    s1 = (s0 * s0); /* 0x2422a: vmul.f32 s1, s0, s0 */
    s11 = 0x1.fec0620000000p-1f; /* 0x2422e: vldr s11, [pc, #416] */
    s8 = 0x1.e488400000000p+0f; /* 0x24232: vldr s8, [pc, #416] */
    s7 = 0x1.ca501a0000000p-1f; /* 0x24236: vldr s7, [pc, #416] */
    s3 = (s1 * s3); /* 0x2423a: vmul.f32 s3, s1, s3 */
    s5 = (s1 * s5); /* 0x2423e: vmul.f32 s5, s1, s5 */
    s4 = (s1 * s4); /* 0x24242: vmul.f32 s4, s1, s4 */
    s6 = (s1 * s6); /* 0x24246: vmul.f32 s6, s1, s6 */
    s9 = 0x1.5b28b20000000p-11f; /* 0x2424a: vldr s9, [pc, #400] */
    s10 = 0x1.aec37c0000000p-12f; /* 0x2424e: vldr s10, [pc, #400] */
    s12 = 0x1.0665340000000p-6f; /* 0x24252: vldr s12, [pc, #400] */
    s13 = 0x1.5094ae0000000p-6f; /* 0x24256: vldr s13, [pc, #400] */
    s14 = 0x1.4cfb1a0000000p-8f; /* 0x2425a: vldr s14, [pc, #400] */
    s1 = s1 - (s0 * s11); /* 0x2425e: vmls.f32 s1, s0, s11 */
    s3 = s3 - (s0 * s2); /* 0x24262: vmls.f32 s3, s0, s2 */
    s5 = s5 + (s0 * s2); /* 0x24266: vmla.f32 s5, s0, s2 */
    s4 = s4 + (s0 * s8); /* 0x2426a: vmla.f32 s4, s0, s8 */
    s6 = s6 - (s0 * s7); /* 0x2426e: vmls.f32 s6, s0, s7 */
    r0 = (uintptr_t)((uint8_t *)state + 120); /* 0x24272: ldr r0, [pc, #0x17c] */
    s0 = -0x1.078de20000000p-12f; /* 0x24274: vldr s0, [pc, #380] */
    s2 = (s3 - s9); /* 0x24278: vsub.f32 s2, s3, s9 */
    s3 = (s5 + s10); /* 0x2427c: vadd.f32 s3, s5, s10 */
    s1 = (s1 - s12); /* 0x24280: vsub.f32 s1, s1, s12 */
    *(float *)(r0 + (0)) = s2; /* 0x24284: vstr s2, [r0] */
    s4 = (s4 + s13); /* 0x24288: vadd.f32 s4, s4, s13 */
    *(float *)(r0 + (4)) = s0; /* 0x2428c: vstr s0, [r0, #4] */
    r1 = r0 + (0xc); /* 0x24290: add.w r1, r0, #0xc */
    s5 = (s6 - s14); /* 0x24294: vsub.f32 s5, s6, s14 */
    *(float *)(r0 + (8)) = s3; /* 0x24298: vstr s3, [r0, #8] */
    *(float *)(r1 + (0)) = s1; /* 0x2429c: vstr s1, [r1] */
    *(float *)(r1 + (4)) = s4; /* 0x242a0: vstr s4, [r1, #4] */
    *(float *)(r1 + (8)) = s5; /* 0x242a4: vstr s5, [r1, #8] */
    s0 = -0x1.1318fc0000000p+0f; /* 0x242a8: vldr s0, [pc, #332] */
    s1 = 0x1.1ea4a80000000p+0f; /* 0x242ac: vldr s1, [pc, #332] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x242b0: adds r0, #0x30 */
    s2 = 0x1.3381d80000000p-2f; /* 0x242b2: vldr s2, [pc, #332] */
    r3 = (uintptr_t)((uint8_t *)state + 48); /* 0x242b6: ldr r3, [pc, #0x14c] */
    s3 = 0x1.adfa440000000p-2f; /* 0x242b8: vldr s3, [pc, #332] */
    s4 = 0x1.1532280000000p-1f; /* 0x242bc: vldr s4, [pc, #332] */
    r1 = r0 + (0x24); /* 0x242c0: add.w r1, r0, #0x24 */
    s5 = 0x1.d0872a0000000p-3f; /* 0x242c4: vldr s5, [pc, #328] */
    s6 = 0x1.7b9ae00000000p-5f; /* 0x242c8: vldr s6, [pc, #328] */
    s7 = 0x1.9dfd9c0000000p-1f; /* 0x242cc: vldr s7, [pc, #328] */
    r12 = r3 + (0x8); /* 0x242d0: add.w r12, r3, #0x8 */
    s8 = 0x1.8e2cae0000000p-2f; /* 0x242d4: vldr s8, [pc, #324] */
    s9 = 0x1.d13ef60000000p+1f; /* 0x242d8: vldr s9, [pc, #324] */
    r2 = r0 + (0x48); /* 0x242dc: add.w r2, r0, #0x48 */
    s10 = 0x1.dffec20000000p+0f; /* 0x242e0: vldr s10, [pc, #320] */
    s11 = 0x1.b313520000000p-3f; /* 0x242e4: vldr s11, [pc, #320] */
    s12 = 0x1.edd6140000000p-1f; /* 0x242e8: vldr s12, [pc, #320] */
    r4 = r3 + (0x10); /* 0x242ec: add.w r4, r3, #0x10 */
    s13 = 0x1.faf7ee0000000p-4f; /* 0x242f0: vldr s13, [pc, #316] */
    *(float *)(r0 + (0)) = s1; /* 0x242f4: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x242f8: vstr s0, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x242fc: vstr s2, [r0, #8] */
    *(float *)(r3 + (0)) = s0; /* 0x24300: vstr s0, [r3] */
    *(float *)(r3 + (4)) = s3; /* 0x24304: vstr s3, [r3, #4] */
    *(float *)(r1 + (0)) = s4; /* 0x24308: vstr s4, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x2430c: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s6; /* 0x24310: vstr s6, [r1, #8] */
    *(float *)(r12 + (0)) = s7; /* 0x24314: vstr s7, [r12] */
    *(float *)(r12 + (4)) = s8; /* 0x24318: vstr s8, [r12, #4] */
    *(float *)(r2 + (0)) = s9; /* 0x2431c: vstr s9, [r2] */
    *(float *)(r2 + (4)) = s10; /* 0x24320: vstr s10, [r2, #4] */
    *(float *)(r2 + (8)) = s11; /* 0x24324: vstr s11, [r2, #8] */
    *(float *)(r4 + (0)) = s12; /* 0x24328: vstr s12, [r4] */
    *(float *)(r4 + (4)) = s13; /* 0x2432c: vstr s13, [r4, #4] */
    s18 = 0x1.da28e00000000p+0f; /* 0x24330: vldr s18, [pc, #256] */
    s0 = s18; /* 0x24334: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, false); /* 0x24338: bl 0x23e00 */
    s1 = 0x1.69fbe80000000p+0f; /* 0x2433c: vldr s1, [pc, #248] */
    s17 = (s0 / s1); /* 0x24340: vdiv.f32 s17, s0, s1 */
    s0 = s18; /* 0x24344: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x24348: bl 0x23ac8 */
    s16 = 1.000000e+00f; /* 0x2434c: vmov.f32 s16, #1.000000e+00 */
    s1 = 5.000000e-01f; /* 0x24350: vmov.f32 s1, #5.000000e-01 */
    s0 = (s16 - s0); /* 0x24354: vsub.f32 s0, s16, s0 */
    r4 = (uintptr_t)((uint8_t *)state + 276); /* 0x24358: ldr r4, [pc, #0xe0] */
    s0 = (s0 * s1); /* 0x2435a: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (0)) = s0; /* 0x2435e: vstr s0, [r4] */
    s0 = s18; /* 0x24362: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x24366: bl 0x23ac8 */
    s0 = (s16 - s0); /* 0x2436a: vsub.f32 s0, s16, s0 */
    s1 = (s17 + s16); /* 0x2436e: vadd.f32 s1, s17, s16 */
    r5 = r4 + (0xc); /* 0x24372: add.w r5, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x24376: vstr s0, [r4, #4] */
    s0 = *(float *)(r4 + (0)); /* 0x2437a: vldr s0, [r4] */
    *(float *)(r4 + (8)) = s0; /* 0x2437e: vstr s0, [r4, #8] */
    *(float *)(r5 + (0)) = s1; /* 0x24382: vstr s1, [r5] */
    s0 = s18; /* 0x24386: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x2438a: bl 0x23ac8 */
    s1 = -2.000000e+00f; /* 0x2438e: vmov.f32 s1, #-2.000000e+00 */
    s0 = (s0 * s1); /* 0x24392: vmul.f32 s0, s0, s1 */
    s1 = (s16 - s17); /* 0x24396: vsub.f32 s1, s16, s17 */
    *(float *)(r5 + (4)) = s0; /* 0x2439a: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x2439e: vstr s1, [r5, #8] */
    ; /* 0x243a2: vpop {d8, d9} */
    return; /* 0x243a6: pop {r4, r5, r6, pc} */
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
    ; /* 0x24440: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x24444: ldr r5, [pc, #0x3fc] */
    r9 = r1; /* 0x24446: mov r9, r1 */
    r10 = r0; /* 0x24448: mov r10, r0 */
    r0 = (uintptr_t)((const uint8_t *)level_scale_and_fir + 0); /* 0x2444a: ldr r0, [pc, #0x3fc] */
    ; /* 0x2444c: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x24450: ldrh r1, [r2] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x24452: ldr r3, [pc, #0x3f8] */
    r11 = (uintptr_t)on;
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x24458: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x2445c: vldr s0, [r1] */
    *(float *)(r5 + (8)) = s0; /* 0x24460: vstr s0, [r5, #8] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x24464: ldrh r1, [r2, #0x2] */
    s1 = *(float *)(r0 + (0)); /* 0x24466: vldr s1, [r0] */
    s0 = from_bits(r1); /* 0x2446a: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x2446e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x24472: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (16)) = s0; /* 0x24476: vstr s0, [r5, #16] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x2447a: ldrh r1, [r2, #0x4] */
    s0 = from_bits(r1); /* 0x2447c: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x24480: vcvt.f32.u32 s0, s0 */
    s1 = (s0 * s1); /* 0x24484: vmul.f32 s1, s0, s1 */
    *(float *)(r5 + (24)) = s1; /* 0x24488: vstr s1, [r5, #24] */
    r0 = *(uint16_t *)(r2 + (0x6)); /* 0x2448c: ldrh r0, [r2, #0x6] */
    s0 = from_bits(r0); /* 0x2448e: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x24492: vcvt.f32.u32 s0, s0 */
    *(float *)(r5 + (32)) = s0; /* 0x24496: vstr s0, [r5, #32] */
    r0 = *(uint16_t *)(r2 + (0x8)); /* 0x2449a: ldrh r0, [r2, #0x8] */
    s0 = from_bits(r0); /* 0x2449c: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x244a0: vcvt.f32.u32 s0, s0 */
    *(float *)(r5 + (40)) = s0; /* 0x244a4: vstr s0, [r5, #40] */
    s0 = *(float *)(r5 + (28)); /* 0x244a8: vldr s0, [r5, #28] */
    s2 = 0x1.47ae140000000p-8f; /* 0x244ac: vldr s2, [pc, #928] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x244b0: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x244b4: vmrs APSR_nzcv, fpscr */
    if (z) { goto L244e2; } /* 0x244b8: beq 0x244e2 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x244ba: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x244be: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L244d4; } /* 0x244c2: ble 0x244d4 */
    s0 = (s0 + s2); /* 0x244c4: vadd.f32 s0, s0, s2 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x244c8: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x244cc: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L244e6; } /* 0x244d0: ble 0x244e6 */
    goto L244e2; /* 0x244d2: b 0x244e2 */
L244d4: s0 = (s0 - s2); /* 0x244d4: vsub.f32 s0, s0, s2 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x244d8: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x244dc: vmrs APSR_nzcv, fpscr */
    if (c) { goto L244e6; } /* 0x244e0: bhs 0x244e6 */
L244e2: s0 = s1; /* 0x244e2: vmov.f32 s0, s1 */
L244e6: flags_sub(r9, 0x0, &n, &z, &c, &v); /* 0x244e6: cmp.w r9, #0x0 */
    r4 = 0x0; /* 0x244ea: mov.w r4, #0x0 */
    *(float *)(r5 + (28)) = s0; /* 0x244ee: vstr s0, [r5, #28] */
    ; /* 0x244f2: itt le */
    ; /* 0x244f4: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x244f8: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s21 = 0x1.397d020000000p+2f; /* 0x244fc: vldr s21, [pc, #852] */
    s22 = 0x1.3c96b20000000p-2f; /* 0x24500: vldr s22, [pc, #852] */
    s23 = 0x1.507c960000000p+2f; /* 0x24504: vldr s23, [pc, #852] */
    s24 = -0x1.f3f09a0000000p+0f; /* 0x24508: vldr s24, [pc, #852] */
    s20 = 0x1.6d0da80000000p-3f; /* 0x2450c: vldr s20, [pc, #852] */
    r7 = (uintptr_t)((uint8_t *)state + 72); /* 0x24510: ldr r7, [pc, #0x354] */
    s17 = 1.000000e+00f; /* 0x24512: vmov.f32 s17, #1.000000e+00 */
    ; /* 0x24516: nop  */
L24518: r0 = *(uint8_t *)(r11 + (0)); /* 0x24518: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x2451c: cmp r0, #0x0 */
    if (z) { goto L24b4a; } /* 0x2451e: beq.w 0x24b4a */
    s1 = *(float *)(r5 + (12)); /* 0x24522: vldr s1, [r5, #12] */
    s0 = *(float *)(r5 + (8)); /* 0x24526: vldr s0, [r5, #8] */
    r8 = r10 + (((uint32_t)r4 << 2)); /* 0x2452a: add.w r8, r10, r4, lsl #2 */
    s18 = *(float *)(r8 + (0)); /* 0x2452e: vldr s18, [r8] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24532: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24536: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L2454e; } /* 0x2453a: bne 0x2454e */
    s2 = *(float *)(r5 + (36)); /* 0x2453c: vldr s2, [r5, #36] */
    s1 = *(float *)(r5 + (32)); /* 0x24540: vldr s1, [r5, #32] */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x24544: vcmp.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24548: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24606; } /* 0x2454c: beq 0x24606 */
L2454e: *(float *)(r5 + (12)) = s0; /* 0x2454e: vstr s0, [r5, #12] */
    s1 = *(float *)(r5 + (32)); /* 0x24552: vldr s1, [r5, #32] */
    *(float *)(r5 + (36)) = s1; /* 0x24556: vstr s1, [r5, #36] */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x2455a: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2455e: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L245b8; } /* 0x24562: bne 0x245b8 */
    s6 = 0x1.6feda60000000p+5f; /* 0x24564: vldr s6, [pc, #772] */
    s2 = 0x1.48af740000000p+2f; /* 0x24568: vldr s2, [pc, #772] */
    s5 = -0x1.e701100000000p+0f; /* 0x2456c: vldr s5, [pc, #772] */
    s1 = 0x1.347c4c0000000p-3f; /* 0x24570: vldr s1, [pc, #772] */
    s3 = -0x1.60b59e0000000p+5f; /* 0x24574: vldr s3, [pc, #772] */
    s7 = 0x1.17dee00000000p-1f; /* 0x24578: vldr s7, [pc, #772] */
    s4 = 0x1.ce021e0000000p-1f; /* 0x2457c: vldr s4, [pc, #772] */
    s2 = s2 + (s0 * s6); /* 0x24580: vmla.f32 s2, s0, s6 */
    s6 = s21; /* 0x24584: vmov.f32 s6, s21 */
    s1 = -s1 + (s0 * s5); /* 0x24588: vnmls.f32 s1, s0, s5 */
    s6 = -s6 + (s0 * s3); /* 0x2458c: vnmls.f32 s6, s0, s3 */
    s3 = s22; /* 0x24590: vmov.f32 s3, s22 */
    r0 = (uintptr_t)((uint8_t *)state + 84); /* 0x24594: ldr r0, [pc, #0x2f0] */
    s3 = -s3 + (s0 * s4); /* 0x24596: vnmls.f32 s3, s0, s4 */
    s4 = (s0 + s7); /* 0x2459a: vadd.f32 s4, s0, s7 */
    *(float *)(r7 + (0)) = s2; /* 0x2459e: vstr s2, [r7] */
    *(float *)(r7 + (4)) = s1; /* 0x245a2: vstr s1, [r7, #4] */
    *(float *)(r7 + (8)) = s6; /* 0x245a6: vstr s6, [r7, #8] */
    *(float *)(r0 + (0)) = s4; /* 0x245aa: vstr s4, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x245ae: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x245b2: vstr s3, [r0, #8] */
    goto L24606; /* 0x245b6: b 0x24606 */
L245b8: s5 = 0x1.797d1c0000000p+5f; /* 0x245b8: vldr s5, [pc, #720] */
    s1 = s20; /* 0x245bc: vmov.f32 s1, s20 */
    s4 = -0x1.69dd980000000p+5f; /* 0x245c0: vldr s4, [pc, #716] */
    s2 = 0x1.4265cc0000000p+2f; /* 0x245c4: vldr s2, [pc, #716] */
    s8 = 0x1.17dee00000000p-1f; /* 0x245c8: vldr s8, [pc, #692] */
    s7 = 0x1.e7e13a0000000p-1f; /* 0x245cc: vldr s7, [pc, #712] */
    s3 = 0x1.4e51240000000p-2f; /* 0x245d0: vldr s3, [pc, #712] */
    s6 = s23; /* 0x245d4: vmov.f32 s6, s23 */
    s1 = -s1 + (s0 * s24); /* 0x245d8: vnmls.f32 s1, s0, s24 */
    s6 = s6 + (s0 * s5); /* 0x245dc: vmla.f32 s6, s0, s5 */
    s2 = -s2 + (s0 * s4); /* 0x245e0: vnmls.f32 s2, s0, s4 */
    r0 = (uintptr_t)((uint8_t *)state + 84); /* 0x245e4: ldr r0, [pc, #0x2a0] */
    s3 = -s3 + (s0 * s7); /* 0x245e6: vnmls.f32 s3, s0, s7 */
    s4 = (s0 + s8); /* 0x245ea: vadd.f32 s4, s0, s8 */
    *(float *)(r7 + (0)) = s6; /* 0x245ee: vstr s6, [r7] */
    *(float *)(r7 + (4)) = s1; /* 0x245f2: vstr s1, [r7, #4] */
    *(float *)(r7 + (8)) = s2; /* 0x245f6: vstr s2, [r7, #8] */
    *(float *)(r0 + (0)) = s4; /* 0x245fa: vstr s4, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x245fe: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x24602: vstr s3, [r0, #8] */
L24606: s1 = *(float *)(r5 + (20)); /* 0x24606: vldr s1, [r5, #20] */
    s0 = *(float *)(r5 + (16)); /* 0x2460a: vldr s0, [r5, #16] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x2460e: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24612: vmrs APSR_nzcv, fpscr */
    if (z) { goto L246ae; } /* 0x24616: beq 0x246ae */
    *(float *)(r5 + (20)) = s0; /* 0x24618: vstr s0, [r5, #20] */
    s3 = 0x1.8f88240000000p-5f; /* 0x2461c: vldr s3, [pc, #640] */
    s12 = -0x1.8f88240000000p-5f; /* 0x24620: vldr s12, [pc, #640] */
    s15 = -0x1.e488400000000p+0f; /* 0x24624: vldr s15, [pc, #640] */
    s13 = 0x1.c9107c0000000p-1f; /* 0x24628: vldr s13, [pc, #640] */
    s2 = 0x1.a382260000000p-5f; /* 0x2462c: vldr s2, [pc, #640] */
    s14 = 0x1.fec0620000000p-1f; /* 0x24630: vldr s14, [pc, #640] */
    s11 = 0x1.e488400000000p+0f; /* 0x24634: vldr s11, [pc, #640] */
    s9 = 0x1.ca501a0000000p-1f; /* 0x24638: vldr s9, [pc, #640] */
    s4 = 0x1.5b28b20000000p-11f; /* 0x2463c: vldr s4, [pc, #640] */
    s6 = 0x1.aec37c0000000p-12f; /* 0x24640: vldr s6, [pc, #640] */
    s7 = 0x1.0665340000000p-6f; /* 0x24644: vldr s7, [pc, #640] */
    s8 = 0x1.5094ae0000000p-6f; /* 0x24648: vldr s8, [pc, #640] */
    s10 = 0x1.4cfb1a0000000p-8f; /* 0x2464c: vldr s10, [pc, #640] */
    r1 = (uintptr_t)((uint8_t *)state + 120); /* 0x24650: ldr r1, [pc, #0x280] */
    s5 = -0x1.078de20000000p-12f; /* 0x24652: vldr s5, [pc, #644] */
    s1 = (s0 * s0); /* 0x24656: vmul.f32 s1, s0, s0 */
    r0 = r1 + (0xc); /* 0x2465a: add.w r0, r1, #0xc */
    s3 = (s1 * s3); /* 0x2465e: vmul.f32 s3, s1, s3 */
    s12 = (s1 * s12); /* 0x24662: vmul.f32 s12, s1, s12 */
    s15 = (s1 * s15); /* 0x24666: vmul.f32 s15, s1, s15 */
    s13 = (s1 * s13); /* 0x2466a: vmul.f32 s13, s1, s13 */
    s3 = s3 - (s0 * s2); /* 0x2466e: vmls.f32 s3, s0, s2 */
    s12 = s12 + (s0 * s2); /* 0x24672: vmla.f32 s12, s0, s2 */
    s1 = s1 - (s0 * s14); /* 0x24676: vmls.f32 s1, s0, s14 */
    s15 = s15 + (s0 * s11); /* 0x2467a: vmla.f32 s15, s0, s11 */
    s13 = s13 - (s0 * s9); /* 0x2467e: vmls.f32 s13, s0, s9 */
    s0 = (s3 - s4); /* 0x24682: vsub.f32 s0, s3, s4 */
    s2 = (s12 + s6); /* 0x24686: vadd.f32 s2, s12, s6 */
    s1 = (s1 - s7); /* 0x2468a: vsub.f32 s1, s1, s7 */
    *(float *)(r1 + (0)) = s0; /* 0x2468e: vstr s0, [r1] */
    s3 = (s15 + s8); /* 0x24692: vadd.f32 s3, s15, s8 */
    *(float *)(r1 + (4)) = s5; /* 0x24696: vstr s5, [r1, #4] */
    s4 = (s13 - s10); /* 0x2469a: vsub.f32 s4, s13, s10 */
    *(float *)(r1 + (8)) = s2; /* 0x2469e: vstr s2, [r1, #8] */
    *(float *)(r0 + (0)) = s1; /* 0x246a2: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x246a6: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s4; /* 0x246aa: vstr s4, [r0, #8] */
L246ae: r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x246ae: ldr r0, [pc, #0x22c] */
    s19 = 5.000000e-01f; /* 0x246b0: vmov.f32 s19, #5.000000e-01 */
    r1 = r0 + (0xc); /* 0x246b4: add.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s18; /* 0x246b8: vstr s18, [r0] */
    s1 = *(float *)(r7 + (0)); /* 0x246bc: vldr s1, [r7] */
    s9 = *(float *)(r7 + (4)); /* 0x246c0: vldr s9, [r7, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x246c4: vldr s3, [r0, #4] */
    s1 = (s18 * s1); /* 0x246c8: vmul.f32 s1, s18, s1 */
    s8 = *(float *)(r7 + (8)); /* 0x246cc: vldr s8, [r7, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x246d0: vldr s7, [r0, #8] */
    r2 = r0 - (0xc); /* 0x246d4: sub.w r2, r0, #0xc */
    s1 = s1 + (s3 * s9); /* 0x246d8: vmla.f32 s1, s3, s9 */
    s6 = *(float *)(r2 + (4)); /* 0x246dc: vldr s6, [r2, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x246e0: vldr s2, [r1, #4] */
    s5 = *(float *)(r1 + (8)); /* 0x246e4: vldr s5, [r1, #8] */
    s0 = *(float *)(r2 + (8)); /* 0x246e8: vldr s0, [r2, #8] */
    s4 = *(float *)(r2 + (0)); /* 0x246ec: vldr s4, [r2] */
    s1 = s1 + (s7 * s8); /* 0x246f0: vmla.f32 s1, s7, s8 */
    s1 = s1 - (s2 * s6); /* 0x246f4: vmls.f32 s1, s2, s6 */
    s1 = s1 - (s5 * s0); /* 0x246f8: vmls.f32 s1, s5, s0 */
    s0 = (s1 / s4); /* 0x246fc: vdiv.f32 s0, s1, s4 */
    *(float *)(r1 + (0)) = s0; /* 0x24700: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x24704: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s18; /* 0x24708: vstr s18, [r0, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x2470c: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x24710: vstr s0, [r1, #4] */
    *(float *)(r5 + (0)) = s0; /* 0x24714: vstr s0, [r5] */
    s28 = *(float *)(r5 + (4)); /* 0x24718: vldr s28, [r5, #4] */
    s2 = 3.000000e+00f; /* 0x2471c: vmov.f32 s2, #3.000000e+00 */
    s4 = 0x1.0a3d700000000p-3f; /* 0x24720: vldr s4, [pc, #444] */
    s31 = 0x1.ae147a0000000p-2f; /* 0x24724: vldr s31, [pc, #444] */
    s16 = 2.500000e+00f; /* 0x24728: vmov.f32 s16, #2.500000e+00 */
    s3 = 2.000000e+00f; /* 0x2472c: vmov.f32 s3, #2.000000e+00 */
    s26 = 0x1.f9db220000000p-1f; /* 0x24730: vldr s26, [pc, #436] */
    s5 = (s0 - s28); /* 0x24734: vsub.f32 s5, s0, s28 */
    s1 = *(float *)(r5 + (12)); /* 0x24738: vldr s1, [r5, #12] */
    fn = (s28 < 0.0f); fz = (s28 == 0.0f); fv = (s28 != s28 || 0.0f != 0.0f); fc = !fn; /* 0x2473c: vcmpe.f32 s28, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24740: vmrs APSR_nzcv, fpscr */
    s0 = (s5 / s2); /* 0x24744: vdiv.f32 s0, s5, s2 */
    s30 = s28; /* 0x24748: vmov.f32 s30, s28 */
    s25 = s28; /* 0x2474c: vmov.f32 s25, s28 */
    s31 = s31 - (s1 * s4); /* 0x24750: vmls.f32 s31, s1, s4 */
    s16 = s16 + (s1 * s19); /* 0x24754: vmla.f32 s16, s1, s19 */
    s30 = s30 + (s0 * s3); /* 0x24758: vmla.f32 s30, s0, s3 */
    s25 = s25 + (s0 * s2); /* 0x2475c: vmla.f32 s25, s0, s2 */
    s29 = (s28 + s0); /* 0x24760: vadd.f32 s29, s28, s0 */
    if (z || n != v) { goto L24778; } /* 0x24764: ble 0x24778 */
    s0 = -(s16 * s28); /* 0x24766: vnmul.f32 s0, s16, s28 */
    s0 = stock_drive_exp(s0); /* 0x2476a: bl 0x23c18 */
    s0 = (s17 - s0); /* 0x2476e: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s31); /* 0x24772: vmul.f32 s0, s0, s31 */
    goto L24788; /* 0x24776: b 0x24788 */
L24778: s0 = (s28 * s16); /* 0x24778: vmul.f32 s0, s28, s16 */
    s0 = stock_drive_exp(s0); /* 0x2477c: bl 0x23c18 */
    s0 = (s17 - s0); /* 0x24780: vsub.f32 s0, s17, s0 */
    s0 = -(s31 * s0); /* 0x24784: vnmul.f32 s0, s31, s0 */
L24788: s27 = 0x1.8937800000000p-7f; /* 0x24788: vldr s27, [pc, #352] */
    fn = (s29 < 0.0f); fz = (s29 == 0.0f); fv = (s29 != s29 || 0.0f != 0.0f); fc = !fn; /* 0x2478c: vcmpe.f32 s29, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24790: vmrs APSR_nzcv, fpscr */
    s28 = (s28 * s27); /* 0x24794: vmul.f32 s28, s28, s27 */
    s28 = s28 + (s0 * s26); /* 0x24798: vmla.f32 s28, s0, s26 */
    if (z || n != v) { goto L247b0; } /* 0x2479c: ble 0x247b0 */
    s0 = -(s16 * s29); /* 0x2479e: vnmul.f32 s0, s16, s29 */
    s0 = stock_drive_exp(s0); /* 0x247a2: bl 0x23c18 */
    s0 = (s17 - s0); /* 0x247a6: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s31); /* 0x247aa: vmul.f32 s0, s0, s31 */
    goto L247c0; /* 0x247ae: b 0x247c0 */
L247b0: s0 = (s29 * s16); /* 0x247b0: vmul.f32 s0, s29, s16 */
    s0 = stock_drive_exp(s0); /* 0x247b4: bl 0x23c18 */
    s0 = (s17 - s0); /* 0x247b8: vsub.f32 s0, s17, s0 */
    s0 = -(s31 * s0); /* 0x247bc: vnmul.f32 s0, s31, s0 */
L247c0: fn = (s30 < 0.0f); fz = (s30 == 0.0f); fv = (s30 != s30 || 0.0f != 0.0f); fc = !fn; /* 0x247c0: vcmpe.f32 s30, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x247c4: vmrs APSR_nzcv, fpscr */
    s29 = (s29 * s27); /* 0x247c8: vmul.f32 s29, s29, s27 */
    s29 = s29 + (s0 * s26); /* 0x247cc: vmla.f32 s29, s0, s26 */
    if (z || n != v) { goto L247e4; } /* 0x247d0: ble 0x247e4 */
    s0 = -(s16 * s30); /* 0x247d2: vnmul.f32 s0, s16, s30 */
    s0 = stock_drive_exp(s0); /* 0x247d6: bl 0x23c18 */
    s0 = (s17 - s0); /* 0x247da: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s31); /* 0x247de: vmul.f32 s0, s0, s31 */
    goto L247f4; /* 0x247e2: b 0x247f4 */
L247e4: s0 = (s30 * s16); /* 0x247e4: vmul.f32 s0, s30, s16 */
    s0 = stock_drive_exp(s0); /* 0x247e8: bl 0x23c18 */
    s0 = (s17 - s0); /* 0x247ec: vsub.f32 s0, s17, s0 */
    s0 = -(s31 * s0); /* 0x247f0: vnmul.f32 s0, s31, s0 */
L247f4: fn = (s25 < 0.0f); fz = (s25 == 0.0f); fv = (s25 != s25 || 0.0f != 0.0f); fc = !fn; /* 0x247f4: vcmpe.f32 s25, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x247f8: vmrs APSR_nzcv, fpscr */
    s30 = (s30 * s27); /* 0x247fc: vmul.f32 s30, s30, s27 */
    s30 = s30 + (s0 * s26); /* 0x24800: vmla.f32 s30, s0, s26 */
    if (z || n != v) { goto L24818; } /* 0x24804: ble 0x24818 */
    s0 = -(s16 * s25); /* 0x24806: vnmul.f32 s0, s16, s25 */
    s0 = stock_drive_exp(s0); /* 0x2480a: bl 0x23c18 */
    s0 = (s17 - s0); /* 0x2480e: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s31); /* 0x24812: vmul.f32 s0, s0, s31 */
    goto L24828; /* 0x24816: b 0x24828 */
L24818: s0 = (s25 * s16); /* 0x24818: vmul.f32 s0, s25, s16 */
    s0 = stock_drive_exp(s0); /* 0x2481c: bl 0x23c18 */
    s0 = (s17 - s0); /* 0x24820: vsub.f32 s0, s17, s0 */
    s0 = -(s31 * s0); /* 0x24824: vnmul.f32 s0, s31, s0 */
L24828: s25 = (s25 * s27); /* 0x24828: vmul.f32 s25, s25, s27 */
    r1 = (uintptr_t)((uint8_t *)state + 324); /* 0x2482c: ldr r1, [pc, #0xc4] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x2482e: movs r2, #0x90 */
    s16 = 0x0.0p+0f; /* 0x24830: vldr s16, [pc, #188] */
    r6 = r1; /* 0x24834: mov r6, r1 */
    s25 = s25 + (s0 * s26); /* 0x24836: vmla.f32 s25, s0, s26 */
    r0 = r6 + (0x10); /* 0x2483a: add.w r0, r6, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x2483e: bl 0x238b2 */
    goto L248f8; /* 0x24842: b 0x248f8 */
L248f8: *(float *)(r6 + (12)) = s28; /* 0x248f8: vstr s28, [r6, #12] */
    *(float *)(r6 + (8)) = s29; /* 0x248fc: vstr s29, [r6, #8] */
    r3 = (uintptr_t)((const uint8_t *)level_scale_and_fir + 4); /* 0x24900: ldr r3, [pc, #0x258] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x24902: movs r0, #0x27 */
    *(float *)(r6 + (4)) = s30; /* 0x24904: vstr s30, [r6, #4] */
    *(float *)(r6 + (0)) = s25; /* 0x24908: vstr s25, [r6] */
L2490c: r1 = r3 + (((uint32_t)r0 << 2)); /* 0x2490c: add.w r1, r3, r0, lsl #2 */
    r2 = r6 + (((uint32_t)r0 << 2)); /* 0x24910: add.w r2, r6, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x24914: vldr s2, [r1] */
    s3 = *(float *)(r2 + (0)); /* 0x24918: vldr s3, [r2] */
    s0 = *(float *)(r1 + (-4)); /* 0x2491c: vldr s0, [r1, #-4] */
    s1 = *(float *)(r2 + (-4)); /* 0x24920: vldr s1, [r2, #-4] */
    s16 = s16 + (s2 * s3); /* 0x24924: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x24928: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x2492a: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x2492e: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L2490c; } /* 0x24932: bgt 0x2490c */
    r1 = (uintptr_t)((uint8_t *)state + 144); /* 0x24934: ldr r1, [pc, #0x228] */
    s0 = *(float *)(r5 + (0)); /* 0x24936: vldr s0, [r5] */
    r3 = r1 - (0x18); /* 0x2493a: sub.w r3, r1, #0x18 */
    s16 = s16 + (s18 * s19); /* 0x2493e: vmla.f32 s16, s18, s19 */
    *(float *)(r5 + (4)) = s0; /* 0x24942: vstr s0, [r5, #4] */
    r0 = r1 + (0xc); /* 0x24946: add.w r0, r1, #0xc */
    r2 = r0 - (0x18); /* 0x2494a: sub.w r2, r0, #0x18 */
    *(float *)(r1 + (0)) = s16; /* 0x2494e: vstr s16, [r1] */
    s1 = *(float *)(r3 + (0)); /* 0x24952: vldr s1, [r3] */
    s9 = *(float *)(r3 + (4)); /* 0x24956: vldr s9, [r3, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x2495a: vldr s3, [r1, #4] */
    s1 = (s16 * s1); /* 0x2495e: vmul.f32 s1, s16, s1 */
    s7 = *(float *)(r3 + (8)); /* 0x24962: vldr s7, [r3, #8] */
    s6 = *(float *)(r1 + (8)); /* 0x24966: vldr s6, [r1, #8] */
    s5 = *(float *)(r2 + (4)); /* 0x2496a: vldr s5, [r2, #4] */
    s1 = s1 + (s3 * s9); /* 0x2496e: vmla.f32 s1, s3, s9 */
    s2 = *(float *)(r0 + (4)); /* 0x24972: vldr s2, [r0, #4] */
    s0 = *(float *)(r2 + (8)); /* 0x24976: vldr s0, [r2, #8] */
    s8 = *(float *)(r0 + (8)); /* 0x2497a: vldr s8, [r0, #8] */
    s4 = *(float *)(r2 + (0)); /* 0x2497e: vldr s4, [r2] */
    s1 = s1 + (s6 * s7); /* 0x24982: vmla.f32 s1, s6, s7 */
    s1 = s1 - (s2 * s5); /* 0x24986: vmls.f32 s1, s2, s5 */
    s1 = s1 - (s8 * s0); /* 0x2498a: vmls.f32 s1, s8, s0 */
    s0 = (s1 / s4); /* 0x2498e: vdiv.f32 s0, s1, s4 */
    *(float *)(r0 + (0)) = s0; /* 0x24992: vstr s0, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x24996: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s16; /* 0x2499a: vstr s16, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x2499e: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x249a2: vstr s0, [r0, #4] */
    s1 = *(float *)(r5 + (40)); /* 0x249a6: vldr s1, [r5, #40] */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x249aa: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x249ae: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24a14; } /* 0x249b2: beq 0x24a14 */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x249b4: adds r0, #0x18 */
    r3 = (uintptr_t)((uint8_t *)state + 48); /* 0x249b6: ldr r3, [pc, #0x1ac] */
    r2 = r0 - (0xc); /* 0x249b8: sub.w r2, r0, #0xc */
    *(float *)(r0 + (0)) = s0; /* 0x249bc: vstr s0, [r0] */
    s1 = *(float *)(r2 + (0)); /* 0x249c0: vldr s1, [r2] */
    s9 = *(float *)(r2 + (4)); /* 0x249c4: vldr s9, [r2, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x249c8: vldr s3, [r0, #4] */
    s1 = (s0 * s1); /* 0x249cc: vmul.f32 s1, s0, s1 */
    s8 = *(float *)(r2 + (8)); /* 0x249d0: vldr s8, [r2, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x249d4: vldr s7, [r0, #8] */
    r1 = r0 + (0xc); /* 0x249d8: add.w r1, r0, #0xc */
    s1 = s1 + (s3 * s9); /* 0x249dc: vmla.f32 s1, s3, s9 */
    s5 = *(float *)(r3 + (0)); /* 0x249e0: vldr s5, [r3] */
    s2 = *(float *)(r1 + (4)); /* 0x249e4: vldr s2, [r1, #4] */
    s6 = *(float *)(r3 + (4)); /* 0x249e8: vldr s6, [r3, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x249ec: vldr s4, [r1, #8] */
    s1 = s1 + (s7 * s8); /* 0x249f0: vmla.f32 s1, s7, s8 */
    s1 = s1 - (s2 * s5); /* 0x249f4: vmls.f32 s1, s2, s5 */
    s1 = s1 - (s4 * s6); /* 0x249f8: vmls.f32 s1, s4, s6 */
    *(float *)(r1 + (0)) = s1; /* 0x249fc: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x24a00: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x24a04: vstr s0, [r0, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x24a08: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x24a0c: vstr s1, [r1, #4] */
    s0 = s1; /* 0x24a10: vmov.f32 s0, s1 */
L24a14: s2 = 0x1.a666660000000p+0f; /* 0x24a14: vldr s2, [pc, #336] */
    s1 = *(float *)(r5 + (28)); /* 0x24a18: vldr s1, [r5, #28] */
    r0 = (uintptr_t)((uint8_t *)state + 216); /* 0x24a1c: ldr r0, [pc, #0x14c] */
    s0 = (s0 * s2); /* 0x24a1e: vmul.f32 s0, s0, s2 */
    r2 = r0 - (0xc); /* 0x24a22: sub.w r2, r0, #0xc */
    r3 = (uintptr_t)((uint8_t *)state + 56); /* 0x24a26: ldr r3, [pc, #0x148] */
    r1 = r0 + (0xc); /* 0x24a28: add.w r1, r0, #0xc */
    s0 = (s0 * s1); /* 0x24a2c: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (0)) = s0; /* 0x24a30: vstr s0, [r0] */
    s1 = *(float *)(r2 + (0)); /* 0x24a34: vldr s1, [r2] */
    s9 = *(float *)(r2 + (4)); /* 0x24a38: vldr s9, [r2, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x24a3c: vldr s3, [r0, #4] */
    s1 = (s0 * s1); /* 0x24a40: vmul.f32 s1, s0, s1 */
    s8 = *(float *)(r2 + (8)); /* 0x24a44: vldr s8, [r2, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x24a48: vldr s7, [r0, #8] */
    s5 = *(float *)(r3 + (0)); /* 0x24a4c: vldr s5, [r3] */
    s1 = s1 + (s3 * s9); /* 0x24a50: vmla.f32 s1, s3, s9 */
    s2 = *(float *)(r1 + (4)); /* 0x24a54: vldr s2, [r1, #4] */
    s6 = *(float *)(r3 + (4)); /* 0x24a58: vldr s6, [r3, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x24a5c: vldr s4, [r1, #8] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x24a60: adds r3, #0x8 */
    s1 = s1 + (s7 * s8); /* 0x24a62: vmla.f32 s1, s7, s8 */
    s1 = s1 - (s2 * s5); /* 0x24a66: vmls.f32 s1, s2, s5 */
    s1 = s1 - (s4 * s6); /* 0x24a6a: vmls.f32 s1, s4, s6 */
    *(float *)(r1 + (0)) = s1; /* 0x24a6e: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x24a72: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x24a76: vstr s0, [r0, #4] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x24a7a: adds r0, #0x24 */
    *(float *)(r1 + (8)) = s2; /* 0x24a7c: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x24a80: vstr s1, [r1, #4] */
    r2 = r0 - (0xc); /* 0x24a84: sub.w r2, r0, #0xc */
    *(float *)(r0 + (0)) = s1; /* 0x24a88: vstr s1, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x24a8c: vldr s0, [r2] */
    s9 = *(float *)(r2 + (4)); /* 0x24a90: vldr s9, [r2, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x24a94: vldr s3, [r0, #4] */
    s0 = (s1 * s0); /* 0x24a98: vmul.f32 s0, s1, s0 */
    s8 = *(float *)(r2 + (8)); /* 0x24a9c: vldr s8, [r2, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x24aa0: vldr s7, [r0, #8] */
    r1 = r0 + (0xc); /* 0x24aa4: add.w r1, r0, #0xc */
    s0 = s0 + (s3 * s9); /* 0x24aa8: vmla.f32 s0, s3, s9 */
    s5 = *(float *)(r3 + (0)); /* 0x24aac: vldr s5, [r3] */
    s2 = *(float *)(r1 + (4)); /* 0x24ab0: vldr s2, [r1, #4] */
    s6 = *(float *)(r3 + (4)); /* 0x24ab4: vldr s6, [r3, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x24ab8: vldr s4, [r1, #8] */
    s0 = s0 + (s7 * s8); /* 0x24abc: vmla.f32 s0, s7, s8 */
    s0 = s0 - (s2 * s5); /* 0x24ac0: vmls.f32 s0, s2, s5 */
    s0 = s0 - (s4 * s6); /* 0x24ac4: vmls.f32 s0, s4, s6 */
    *(float *)(r1 + (0)) = s0; /* 0x24ac8: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x24acc: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x24ad0: vstr s1, [r0, #4] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x24ad4: adds r0, #0x30 */
    *(float *)(r1 + (8)) = s2; /* 0x24ad6: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x24ada: vstr s0, [r1, #4] */
    r2 = r0 - (0x18); /* 0x24ade: sub.w r2, r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x24ae2: vstr s0, [r0] */
    s2 = *(float *)(r2 + (0)); /* 0x24ae6: vldr s2, [r2] */
    s10 = *(float *)(r2 + (4)); /* 0x24aea: vldr s10, [r2, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x24aee: vldr s4, [r0, #4] */
    s2 = (s0 * s2); /* 0x24af2: vmul.f32 s2, s0, s2 */
    s9 = *(float *)(r2 + (8)); /* 0x24af6: vldr s9, [r2, #8] */
    s8 = *(float *)(r0 + (8)); /* 0x24afa: vldr s8, [r0, #8] */
    r1 = r0 + (0xc); /* 0x24afe: add.w r1, r0, #0xc */
    s2 = s2 + (s4 * s10); /* 0x24b02: vmla.f32 s2, s4, s10 */
    r3 = r0 - (0xc); /* 0x24b06: sub.w r3, r0, #0xc */
    s3 = *(float *)(r1 + (4)); /* 0x24b0a: vldr s3, [r1, #4] */
    s7 = *(float *)(r3 + (4)); /* 0x24b0e: vldr s7, [r3, #4] */
    s1 = *(float *)(r1 + (8)); /* 0x24b12: vldr s1, [r1, #8] */
    s6 = *(float *)(r3 + (8)); /* 0x24b16: vldr s6, [r3, #8] */
    s2 = s2 + (s8 * s9); /* 0x24b1a: vmla.f32 s2, s8, s9 */
    s5 = *(float *)(r3 + (0)); /* 0x24b1e: vldr s5, [r3] */
    s2 = s2 - (s3 * s7); /* 0x24b22: vmls.f32 s2, s3, s7 */
    s2 = s2 - (s1 * s6); /* 0x24b26: vmls.f32 s2, s1, s6 */
    s1 = (s2 / s5); /* 0x24b2a: vdiv.f32 s1, s2, s5 */
    *(float *)(r1 + (0)) = s1; /* 0x24b2e: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s4; /* 0x24b32: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x24b36: vstr s0, [r0, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x24b3a: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x24b3e: vstr s1, [r1, #4] */
    *(float *)(r8 + (0)) = s1; /* 0x24b42: vstr s1, [r8] */
    *(float *)(r8 + (4)) = s1; /* 0x24b46: vstr s1, [r8, #4] */
L24b4a: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x24b4a: adds r4, r4, #0x2 */
    flags_sub(r4, r9, &n, &z, &c, &v); /* 0x24b4c: cmp r4, r9 */
    if (n != v) { goto L24518; } /* 0x24b4e: blt.w 0x24518 */
    ; /* 0x24b52: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x24b56: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
