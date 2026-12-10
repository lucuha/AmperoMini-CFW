/* C transcription of FaceFuzz. Stock FX1 SHA-256: 3d64e0489c5c98bdae0d85d8ca2be355a369cfdf6e50175eea9e499979cb0404 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[64];

static const float knob_curve[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.05186e0000000p-8f,
    0x1.05186e0000000p-7f, 0x1.87a4a40000000p-7f, 0x1.05186e0000000p-6f, 0x1.465e8a0000000p-6f,
    0x1.87a4a40000000p-6f, 0x1.c8eac00000000p-6f, 0x1.051a860000000p-5f, 0x1.25bd940000000p-5f,
    0x1.4660a20000000p-5f, 0x1.6703b00000000p-5f, 0x1.87a6be0000000p-5f, 0x1.a849cc0000000p-5f,
    0x1.c8ecd80000000p-5f, 0x1.e98fe60000000p-5f, 0x1.05197a0000000p-4f, 0x1.156b000000000p-4f,
    0x1.25bc880000000p-4f, 0x1.360e0e0000000p-4f, 0x1.465f960000000p-4f, 0x1.56b11c0000000p-4f,
    0x1.6702a40000000p-4f, 0x1.77542a0000000p-4f, 0x1.87a6be0000000p-4f, 0x1.97f8440000000p-4f,
    0x1.a849cc0000000p-4f, 0x1.b89b520000000p-4f, 0x1.c8ecd80000000p-4f, 0x1.d93e600000000p-4f,
    0x1.e98fe60000000p-4f, 0x1.f9e16e0000000p-4f, 0x1.05197a0000000p-3f, 0x1.0d423e0000000p-3f,
    0x1.156b000000000p-3f, 0x1.1d93c40000000p-3f, 0x1.25bc880000000p-3f, 0x1.2de54c0000000p-3f,
    0x1.360e0e0000000p-3f, 0x1.3e36d20000000p-3f, 0x1.46601c0000000p-3f, 0x1.4e88e00000000p-3f,
    0x1.56b1a20000000p-3f, 0x1.5eda660000000p-3f, 0x1.67032a0000000p-3f, 0x1.6f2bec0000000p-3f,
    0x1.7754b00000000p-3f, 0x1.7f7d740000000p-3f, 0x1.87a6380000000p-3f, 0x1.8fcefa0000000p-3f,
    0x1.97f7be0000000p-3f, 0x1.a020820000000p-3f, 0x1.a849440000000p-3f, 0x1.b072080000000p-3f,
    0x1.b89acc0000000p-3f, 0x1.c0c4160000000p-3f, 0x1.c8ecd80000000p-3f, 0x1.d1159c0000000p-3f,
    0x1.d93e600000000p-3f, 0x1.e167240000000p-3f, 0x1.e98fe60000000p-3f, 0x1.f1b8aa0000000p-3f,
    0x1.f9e16e0000000p-3f, 0x1.0105180000000p-2f, 0x1.05197a0000000p-2f, 0x1.092ddc0000000p-2f,
    0x1.0d423e0000000p-2f, 0x1.1156a00000000p-2f, 0x1.156b000000000p-2f, 0x1.197f620000000p-2f,
    0x1.1d93c40000000p-2f, 0x1.21a86a0000000p-2f, 0x1.25bcca0000000p-2f, 0x1.29d12c0000000p-2f,
    0x1.2de58e0000000p-2f, 0x1.31f9f00000000p-2f, 0x1.360e520000000p-2f, 0x1.3a22b40000000p-2f,
    0x1.3e37160000000p-2f, 0x1.424b760000000p-2f, 0x1.465fd80000000p-2f, 0x1.4a743a0000000p-2f,
    0x1.4e889c0000000p-2f, 0x1.529cfe0000000p-2f, 0x1.56b1600000000p-2f, 0x1.5ac5c20000000p-2f,
    0x1.5eda220000000p-2f, 0x1.62eec80000000p-2f, 0x1.67032a0000000p-2f, 0x1.6b178c0000000p-2f,
    0x1.6f2bec0000000p-2f, 0x1.73404e0000000p-2f, 0x1.7754b00000000p-2f, 0x1.7b69120000000p-2f,
    0x1.7f7d740000000p-2f, 0x1.8391d60000000p-2f, 0x1.87a6380000000p-2f, 0x1.8bba980000000p-2f,
    0x1.8fcefa0000000p-2f, 0x1.93e35c0000000p-2f, 0x1.97f7be0000000p-2f, 0x1.9c0c200000000p-2f,
    0x1.a020c40000000p-2f, 0x1.a435260000000p-2f, 0x1.a849880000000p-2f, 0x1.ac5dea0000000p-2f,
    0x1.b0724c0000000p-2f, 0x1.b486ae0000000p-2f, 0x1.b89b0e0000000p-2f, 0x1.bcaf700000000p-2f,
    0x1.c0c3d20000000p-2f, 0x1.c4d8340000000p-2f, 0x1.c8ec960000000p-2f, 0x1.cd00f80000000p-2f,
    0x1.d1155a0000000p-2f, 0x1.d529ba0000000p-2f, 0x1.d93e1c0000000p-2f, 0x1.dd527e0000000p-2f,
    0x1.e167240000000p-2f, 0x1.e57b840000000p-2f, 0x1.e98fe60000000p-2f, 0x1.eda4480000000p-2f,
    0x1.f1b8aa0000000p-2f, 0x1.f5cd0c0000000p-2f, 0x1.f9e16e0000000p-2f, 0x1.fdf5d00000000p-2f,
    0x1.0105180000000p-1f, 0x1.030f4a0000000p-1f, 0x1.05197a0000000p-1f, 0x1.0723aa0000000p-1f,
    0x1.092ddc0000000p-1f, 0x1.0b380c0000000p-1f, 0x1.0d423e0000000p-1f, 0x1.0f4c6e0000000p-1f,
    0x1.1156c00000000p-1f, 0x1.1360f20000000p-1f, 0x1.156b220000000p-1f, 0x1.1775540000000p-1f,
    0x1.197f840000000p-1f, 0x1.1b89b60000000p-1f, 0x1.1d93e60000000p-1f, 0x1.1f9e160000000p-1f,
    0x1.21a8480000000p-1f, 0x1.23b2780000000p-1f, 0x1.25bcaa0000000p-1f, 0x1.27c6da0000000p-1f,
    0x1.29d10c0000000p-1f, 0x1.2bdb3c0000000p-1f, 0x1.2de56c0000000p-1f, 0x1.2fef9e0000000p-1f,
    0x1.31f9f00000000p-1f, 0x1.3404200000000p-1f, 0x1.360e520000000p-1f, 0x1.3818820000000p-1f,
    0x1.3a22b40000000p-1f, 0x1.3c2ce40000000p-1f, 0x1.3e37160000000p-1f, 0x1.4041460000000p-1f,
    0x1.424b760000000p-1f, 0x1.4455a80000000p-1f, 0x1.465fd80000000p-1f, 0x1.486a0a0000000p-1f,
    0x1.4a743a0000000p-1f, 0x1.4c7e6c0000000p-1f, 0x1.4e889c0000000p-1f, 0x1.5092ee0000000p-1f,
    0x1.529d200000000p-1f, 0x1.54a7500000000p-1f, 0x1.56b1820000000p-1f, 0x1.58bbb20000000p-1f,
    0x1.5ac5e20000000p-1f, 0x1.5cd0140000000p-1f, 0x1.5eda440000000p-1f, 0x1.60e4760000000p-1f,
    0x1.62eea60000000p-1f, 0x1.64f8d80000000p-1f, 0x1.6703080000000p-1f, 0x1.690d380000000p-1f,
    0x1.6b176a0000000p-1f, 0x1.6d219a0000000p-1f, 0x1.6f2bcc0000000p-1f, 0x1.71361e0000000p-1f,
    0x1.73404e0000000p-1f, 0x1.754a800000000p-1f, 0x1.7754b00000000p-1f, 0x1.795ee20000000p-1f,
    0x1.7b69120000000p-1f, 0x1.7d73420000000p-1f, 0x1.7f7d740000000p-1f, 0x1.8187a40000000p-1f,
    0x1.8391d60000000p-1f, 0x1.859c060000000p-1f, 0x1.87a6380000000p-1f, 0x1.89b0680000000p-1f,
    0x1.8bba980000000p-1f, 0x1.8dc4ca0000000p-1f, 0x1.8fcefa0000000p-1f, 0x1.91d94e0000000p-1f,
    0x1.93e37e0000000p-1f, 0x1.95edae0000000p-1f, 0x1.97f7e00000000p-1f, 0x1.9a02100000000p-1f,
    0x1.9c0c420000000p-1f, 0x1.9e16720000000p-1f, 0x1.a020a40000000p-1f, 0x1.a22ad40000000p-1f,
    0x1.a435040000000p-1f, 0x1.a63f360000000p-1f, 0x1.a849660000000p-1f, 0x1.aa53980000000p-1f,
    0x1.ac5dc80000000p-1f, 0x1.ae67fa0000000p-1f, 0x1.b0724c0000000p-1f, 0x1.b27c7c0000000p-1f,
    0x1.b486ae0000000p-1f, 0x1.b690de0000000p-1f, 0x1.b89b0e0000000p-1f, 0x1.baa5400000000p-1f,
    0x1.bcaf700000000p-1f, 0x1.beb9a20000000p-1f, 0x1.c0c3d20000000p-1f, 0x1.c2ce040000000p-1f,
    0x1.c4d8340000000p-1f, 0x1.c6e2640000000p-1f, 0x1.c8ec960000000p-1f, 0x1.caf6c60000000p-1f,
    0x1.cd00f80000000p-1f, 0x1.cf0b280000000p-1f, 0x1.d1157a0000000p-1f, 0x1.d31fac0000000p-1f,
    0x1.d529dc0000000p-1f, 0x1.d7340e0000000p-1f, 0x1.d93e3e0000000p-1f, 0x1.db48700000000p-1f,
    0x1.dd52a00000000p-1f, 0x1.df5cd00000000p-1f, 0x1.e167020000000p-1f, 0x1.e371320000000p-1f,
    0x1.e57b640000000p-1f, 0x1.e785940000000p-1f, 0x1.e98fc60000000p-1f, 0x1.eb99f60000000p-1f,
    0x1.eda4260000000p-1f, 0x1.efae580000000p-1f, 0x1.f1b8aa0000000p-1f, 0x1.f3c2da0000000p-1f,
    0x1.f5cd0c0000000p-1f, 0x1.f7d73c0000000p-1f, 0x1.f9e16e0000000p-1f, 0x1.fbeb9e0000000p-1f,
    0x1.fdf5d00000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0;
    float s0 = 0, s1 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23958: push.w {r4, r5, r6, r7, r8} */
    r8 = *(uint16_t *)(r0 + (0)); /* 0x2395c: ldrh.w r8, [r0] */
    r2 = 0x0; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x23960: movs r2, #0x0 */
    r7 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23962: ldr r7, [pc, #0xf4] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23964: ldr r1, [pc, #0xf4] */
    r8 = r7 + (((uint32_t)r8 << 2)); /* 0x23966: add.w r8, r7, r8, lsl #2 */
    r6 = (uintptr_t)((uint8_t *)state + 140); /* 0x2396a: ldr r6, [pc, #0xf4] */
    s0 = 0x0.0p+0f; /* 0x2396c: vldr s0, [pc, #244] */
    s4 = *(float *)(r8 + (0)); /* 0x23970: vldr s4, [r8] */
    r12 = r1 + (0x44); /* 0x23974: add.w r12, r1, #0x44 */
    r3 = r6; /* 0x23978: mov r3, r6 */
    *(float *)(r1 + (56)) = s4; /* 0x2397a: vstr s4, [r1, #56] */
    r0 = *(uint16_t *)(r0 + (0x2)); /* 0x2397e: ldrh r0, [r0, #0x2] */
    r4 = r1 + (0x4c); /* 0x23980: add.w r4, r1, #0x4c */
    s2 = 0x1.1000000000000p-5f; /* 0x23984: vldr s2, [pc, #224] */
    r5 = r1 + (0x54); /* 0x23988: add.w r5, r1, #0x54 */
    r0 = r7 + (((uint32_t)r0 << 2)); /* 0x2398c: add.w r0, r7, r0, lsl #2 */
    s3 = -0x1.de00000000000p-1f; /* 0x23990: vldr s3, [pc, #220] */
    s4 = *(float *)(r0 + (0)); /* 0x23994: vldr s4, [r0] */
    r0 = r1 + (0x6c); /* 0x23998: add.w r0, r1, #0x6c */
    *(float *)(r1 + (64)) = s4; /* 0x2399c: vstr s4, [r1, #64] */
    *(AliasWord *)(r1 + (0x5c)) = r2; /* 0x239a0: str r2, [r1, #0x5c] */
    *(AliasWord *)(r1 + (0x60)) = r2; /* 0x239a2: str r2, [r1, #0x60] */
    *(AliasWord *)(r1 + (0x64)) = r2; /* 0x239a4: str r2, [r1, #0x64] */
    *(AliasWord *)(r1 + (0x68)) = r2; /* 0x239a6: str r2, [r1, #0x68] */
    *(AliasWord *)(r6 + (0xc)) = r2; /* 0x239a8: str r2, [r6, #0xc] */
    *(AliasWord *)(r6 + (0x10)) = r2; /* 0x239aa: str r2, [r6, #0x10] */
    *(AliasWord *)(r6 + (0x14)) = r2; /* 0x239ac: str r2, [r6, #0x14] */
    *(AliasWord *)(r6 + (0x18)) = r2; /* 0x239ae: str r2, [r6, #0x18] */
    *(AliasWord *)(r6 + (0x1c)) = r2; /* 0x239b0: str r2, [r6, #0x1c] */
    *(AliasWord *)(r6 + (0x20)) = r2; /* 0x239b2: str r2, [r6, #0x20] */
    r6 = r0 + (0x8); /* 0x239b4: add.w r6, r0, #0x8 */
    *(AliasWord *)(r1 + (0x7c)) = r2; /* 0x239b8: str r2, [r1, #0x7c] */
    *(AliasWord *)(r1 + (0x80)) = r2; /* 0x239ba: str.w r2, [r1, #0x80] */
    *(AliasWord *)(r1 + (0x84)) = r2; /* 0x239be: str.w r2, [r1, #0x84] */
    *(AliasWord *)(r1 + (0x88)) = r2; /* 0x239c2: str.w r2, [r1, #0x88] */
    *(float *)(r1 + (0)) = s0; /* 0x239c6: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x239ca: vstr s0, [r1, #4] */
    *(float *)(r12 + (0)) = s0; /* 0x239ce: vstr s0, [r12] */
    *(float *)(r12 + (4)) = s0; /* 0x239d2: vstr s0, [r12, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x239d6: vstr s0, [r1, #8] */
    *(float *)(r1 + (12)) = s0; /* 0x239da: vstr s0, [r1, #12] */
    *(float *)(r1 + (16)) = s0; /* 0x239de: vstr s0, [r1, #16] */
    *(float *)(r1 + (20)) = s0; /* 0x239e2: vstr s0, [r1, #20] */
    *(float *)(r1 + (24)) = s0; /* 0x239e6: vstr s0, [r1, #24] */
    *(float *)(r1 + (28)) = s0; /* 0x239ea: vstr s0, [r1, #28] */
    *(float *)(r1 + (32)) = s0; /* 0x239ee: vstr s0, [r1, #32] */
    *(float *)(r1 + (36)) = s0; /* 0x239f2: vstr s0, [r1, #36] */
    *(float *)(r1 + (40)) = s0; /* 0x239f6: vstr s0, [r1, #40] */
    *(float *)(r4 + (0)) = s0; /* 0x239fa: vstr s0, [r4] */
    *(float *)(r4 + (4)) = s0; /* 0x239fe: vstr s0, [r4, #4] */
    *(float *)(r5 + (0)) = s2; /* 0x23a02: vstr s2, [r5] */
    r1 = r0 - (0x40); /* 0x23a06: sub.w r1, r0, #0x40 */
    s1 = 0x1.cc00000000000p-2f; /* 0x23a0a: vldr s1, [pc, #96] */
    *(float *)(r5 + (4)) = s2; /* 0x23a0e: vstr s2, [r5, #4] */
    s4 = 0x1.cc80000000000p-1f; /* 0x23a12: vldr s4, [pc, #96] */
    *(float *)(r1 + (0)) = s3; /* 0x23a16: vstr s3, [r1] */
    *(float *)(r3 + (0)) = s1; /* 0x23a1a: vstr s1, [r3] */
    s5 = 0x1.2300000000000p-1f; /* 0x23a1e: vldr s5, [pc, #88] */
    *(float *)(r3 + (4)) = s4; /* 0x23a22: vstr s4, [r3, #4] */
    s6 = 0x1.d600000000000p-3f; /* 0x23a26: vldr s6, [pc, #84] */
    *(float *)(r3 + (8)) = s1; /* 0x23a2a: vstr s1, [r3, #8] */
    *(float *)(r0 + (0)) = s5; /* 0x23a2e: vstr s5, [r0] */
    s7 = 0x1.3900000000000p-4f; /* 0x23a32: vldr s7, [pc, #76] */
    *(float *)(r0 + (4)) = s6; /* 0x23a36: vstr s6, [r0, #4] */
    s8 = -0x1.3900000000000p-4f; /* 0x23a3a: vldr s8, [pc, #72] */
    flags_sub(r0, 0x3c, &n, &z, &c, &v); r0 = r0 - (0x3c); /* 0x23a3e: subs r0, #0x3c */
    s9 = -0x1.fea0000000000p-1f; /* 0x23a40: vldr s9, [pc, #68] */
    *(float *)(r6 + (0)) = s7; /* 0x23a44: vstr s7, [r6] */
    *(float *)(r6 + (4)) = s8; /* 0x23a48: vstr s8, [r6, #4] */
    *(float *)(r0 + (0)) = s9; /* 0x23a4c: vstr s9, [r0] */
    ; /* 0x23a50: pop.w {r4, r5, r6, r7, r8} */
    return; /* 0x23a54: bx lr */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23a8c: push.w {r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23a90: ldr r3, [pc, #0x31c] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x23a92: ldr r4, [pc, #0x320] */
    ; /* 0x23a94: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    s16 = 1.000000e+00f; /* 0x23a98: vmov.f32 s16, #1.000000e+00 */
    r12 = *(uint16_t *)(r2 + (0)); /* 0x23a9c: ldrh.w r12, [r2] */
    r10 = (uintptr_t)on;
    r5 = r3 + (((uint32_t)r12 << 2)); /* 0x23aa4: add.w r5, r3, r12, lsl #2 */
    r12 = 0x0; /* 0x23aa8: mov.w r12, #0x0 */
    s1 = *(float *)(r5 + (0)); /* 0x23aac: vldr s1, [r5] */
    *(float *)(r4 + (52)) = s1; /* 0x23ab0: vstr s1, [r4, #52] */
    r2 = *(uint16_t *)(r2 + (0x2)); /* 0x23ab4: ldrh r2, [r2, #0x2] */
    r2 = r3 + (((uint32_t)r2 << 2)); /* 0x23ab6: add.w r2, r3, r2, lsl #2 */
    s0 = *(float *)(r2 + (0)); /* 0x23aba: vldr s0, [r2] */
    *(float *)(r4 + (60)) = s0; /* 0x23abe: vstr s0, [r4, #60] */
    s3 = 0x1.47ae140000000p-8f; /* 0x23ac2: vldr s3, [pc, #756] */
    s2 = *(float *)(r4 + (56)); /* 0x23ac6: vldr s2, [r4, #56] */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x23aca: vcmp.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23ace: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23b00; } /* 0x23ad2: beq 0x23b00 */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x23ad4: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23ad8: vmrs APSR_nzcv, fpscr */
    s4 = s3; /* 0x23adc: vmov.f32 s4, s3 */
    if (z || n != v) { goto L23af2; } /* 0x23ae0: ble 0x23af2 */
    s2 = (s2 + s4); /* 0x23ae2: vadd.f32 s2, s2, s4 */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x23ae6: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23aea: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23b04; } /* 0x23aee: ble 0x23b04 */
    goto L23b00; /* 0x23af0: b 0x23b00 */
L23af2: s2 = (s2 - s4); /* 0x23af2: vsub.f32 s2, s2, s4 */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x23af6: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23afa: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23b04; } /* 0x23afe: bhs 0x23b04 */
L23b00: s2 = s1; /* 0x23b00: vmov.f32 s2, s1 */
L23b04: *(float *)(r4 + (56)) = s2; /* 0x23b04: vstr s2, [r4, #56] */
    s1 = *(float *)(r4 + (64)); /* 0x23b08: vldr s1, [r4, #64] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23b0c: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23b10: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23b3e; } /* 0x23b14: beq 0x23b3e */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23b16: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23b1a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23b30; } /* 0x23b1e: ble 0x23b30 */
    s1 = (s1 + s3); /* 0x23b20: vadd.f32 s1, s1, s3 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23b24: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23b28: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23b42; } /* 0x23b2c: ble 0x23b42 */
    goto L23b3e; /* 0x23b2e: b 0x23b3e */
L23b30: s1 = (s1 - s3); /* 0x23b30: vsub.f32 s1, s1, s3 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23b34: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23b38: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23b42; } /* 0x23b3c: bhs 0x23b42 */
L23b3e: s1 = s0; /* 0x23b3e: vmov.f32 s1, s0 */
L23b42: flags_sub(r1, 0x0, &n, &z, &c, &v); /* 0x23b42: cmp r1, #0x0 */
    *(float *)(r4 + (64)) = s1; /* 0x23b44: vstr s1, [r4, #64] */
    ; /* 0x23b48: itt le */
    ; /* 0x23b4a: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x23b4e: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    lr = (uintptr_t)((uint8_t *)state + 44); /* 0x23b52: ldr.w lr, [pc, #0x268] */
    r11 = (uintptr_t)((uint8_t *)state + 140); /* 0x23b56: ldr.w r11, [pc, #0x268] */
    r4 = lr + (0x30); /* 0x23b5a: add.w r4, lr, #0x30 */
    r9 = r4 - (0x2c); /* 0x23b5e: sub.w r9, r4, #0x2c */
    s24 = *(float *)(r11 + (0)); /* 0x23b62: vldr s24, [r11] */
    s17 = *(float *)(r9 + (0)); /* 0x23b66: vldr s17, [r9] */
    r9 = r4 - (0x5c); /* 0x23b6a: sub.w r9, r4, #0x5c */
    s23 = *(float *)(r11 + (4)); /* 0x23b6e: vldr s23, [r11, #4] */
    s22 = *(float *)(r11 + (8)); /* 0x23b72: vldr s22, [r11, #8] */
    r3 = r11 + (0xc); /* 0x23b76: add.w r3, r11, #0xc */
    r11 = r4 + (0x10); /* 0x23b7a: add.w r11, r4, #0x10 */
    s25 = *(float *)(lr + (0)); /* 0x23b7e: vldr s25, [lr] */
    s21 = *(float *)(r11 + (0)); /* 0x23b82: vldr s21, [r11] */
    s20 = *(float *)(r11 + (4)); /* 0x23b86: vldr s20, [r11, #4] */
    lr = r4 - (0x8); /* 0x23b8a: sub.w lr, r4, #0x8 */
    r11 = r4 + (0x18); /* 0x23b8e: add.w r11, r4, #0x18 */
    s27 = *(float *)(lr + (0)); /* 0x23b92: vldr s27, [lr] */
    s26 = *(float *)(lr + (4)); /* 0x23b96: vldr s26, [lr, #4] */
    s19 = *(float *)(r11 + (0)); /* 0x23b9a: vldr s19, [r11] */
    s18 = *(float *)(r11 + (4)); /* 0x23b9e: vldr s18, [r11, #4] */
    s0 = *(float *)(r9 + (4)); /* 0x23ba2: vldr s0, [r9, #4] */
    s13 = *(float *)(r9 + (0)); /* 0x23ba6: vldr s13, [r9] */
    s4 = *(float *)(r9 + (12)); /* 0x23baa: vldr s4, [r9, #12] */
    s9 = *(float *)(r9 + (8)); /* 0x23bae: vldr s9, [r9, #8] */
    s5 = *(float *)(r9 + (16)); /* 0x23bb2: vldr s5, [r9, #16] */
    s8 = *(float *)(r9 + (20)); /* 0x23bb6: vldr s8, [r9, #20] */
    s14 = *(float *)(r9 + (40)); /* 0x23bba: vldr s14, [r9, #40] */
    s7 = *(float *)(r9 + (28)); /* 0x23bbe: vldr s7, [r9, #28] */
    s10 = *(float *)(r9 + (24)); /* 0x23bc2: vldr s10, [r9, #24] */
    s3 = *(float *)(r9 + (32)); /* 0x23bc6: vldr s3, [r9, #32] */
    s6 = *(float *)(r9 + (36)); /* 0x23bca: vldr s6, [r9, #36] */
    s28 = 5.000000e-01f; /* 0x23bce: vmov.f32 s28, #5.000000e-01 */
    s15 = 2.500000e-01f; /* 0x23bd2: vmov.f32 s15, #2.500000e-01 */
    r5 = r4 + (0x8); /* 0x23bd6: add.w r5, r4, #0x8 */
    r7 = r4 - (0x18); /* 0x23bda: sub.w r7, r4, #0x18 */
    r2 = r3 + (0xc); /* 0x23bde: add.w r2, r3, #0xc */
    r8 = r4 - (0x10); /* 0x23be2: sub.w r8, r4, #0x10 */
    r6 = r4 + (0x20); /* 0x23be6: add.w r6, r4, #0x20 */
    ; /* 0x23bea: nop  */
L23bec: r9 = *(uint8_t *)(r10 + (0)); /* 0x23bec: ldrb.w r9, [r10] */
    flags_sub(r9, 0x0, &n, &z, &c, &v); /* 0x23bf0: cmp.w r9, #0x0 */
    if (z) { goto L23cf2; } /* 0x23bf4: beq 0x23cf2 */
    r9 = r0 + (((uint32_t)r12 << 2)); /* 0x23bf6: add.w r9, r0, r12, lsl #2 */
    s10 = 0x1.9000000000000p+8f; /* 0x23bfa: vldr s10, [pc, #456] */
    s9 = *(float *)(r9 + (0)); /* 0x23bfe: vldr s9, [r9] */
    s10 = (s9 * s10); /* 0x23c02: vmul.f32 s10, s9, s10 */
    *(float *)(r4 + (0)) = s10; /* 0x23c06: vstr s10, [r4] */
    s9 = (s10 * s27); /* 0x23c0a: vmul.f32 s9, s10, s27 */
    s12 = *(float *)(r4 + (4)); /* 0x23c0e: vldr s12, [r4, #4] */
    s11 = *(float *)(r5 + (4)); /* 0x23c12: vldr s11, [r5, #4] */
    *(float *)(r4 + (4)) = s10; /* 0x23c16: vstr s10, [r4, #4] */
    s9 = s9 + (s12 * s26); /* 0x23c1a: vmla.f32 s9, s12, s26 */
    s9 = s9 - (s11 * s25); /* 0x23c1e: vmls.f32 s9, s11, s25 */
    *(float *)(r5 + (4)) = s9; /* 0x23c22: vstr s9, [r5, #4] */
    s10 = (s9 * s2); /* 0x23c26: vmul.f32 s10, s9, s2 */
    *(float *)(r5 + (0)) = s10; /* 0x23c2a: vstr s10, [r5] */
    *(float *)(r3 + (0)) = s10; /* 0x23c2e: vstr s10, [r3] */
    s9 = (s10 * s24); /* 0x23c32: vmul.f32 s9, s10, s24 */
    s11 = *(float *)(r3 + (4)); /* 0x23c36: vldr s11, [r3, #4] */
    s13 = *(float *)(r3 + (8)); /* 0x23c3a: vldr s13, [r3, #8] */
    s12 = *(float *)(r2 + (4)); /* 0x23c3e: vldr s12, [r2, #4] */
    s9 = s9 + (s11 * s23); /* 0x23c42: vmla.f32 s9, s11, s23 */
    s14 = *(float *)(r2 + (8)); /* 0x23c46: vldr s14, [r2, #8] */
    *(float *)(r3 + (8)) = s11; /* 0x23c4a: vstr s11, [r3, #8] */
    *(float *)(r3 + (4)) = s10; /* 0x23c4e: vstr s10, [r3, #4] */
    *(float *)(r2 + (8)) = s12; /* 0x23c52: vstr s12, [r2, #8] */
    s10 = s0; /* 0x23c56: vmov.f32 s10, s0 */
    s9 = s9 + (s13 * s22); /* 0x23c5a: vmla.f32 s9, s13, s22 */
    r11 = to_bits(s10); /* 0x23c5e: vmov r11, s10 */
    flags_sub(r11, 0x3f800000, &n, &z, &c, &v); /* 0x23c62: cmp.w r11, #0x3f800000 */
    s9 = s9 - (s12 * s21); /* 0x23c66: vmls.f32 s9, s12, s21 */
    s9 = s9 - (s14 * s20); /* 0x23c6a: vmls.f32 s9, s14, s20 */
    *(float *)(r2 + (4)) = s9; /* 0x23c6e: vstr s9, [r2, #4] */
    s11 = (s9 - s0); /* 0x23c72: vsub.f32 s11, s9, s0 */
    *(float *)(r7 + (0)) = s0; /* 0x23c76: vstr s0, [r7] */
    s0 = s9; /* 0x23c7a: vmov.f32 s0, s9 */
    s13 = (s11 * s28); /* 0x23c7e: vmul.f32 s13, s11, s28 */
    s12 = (s10 + s13); /* 0x23c82: vadd.f32 s12, s10, s13 */
    *(float *)(r7 + (4)) = s12; /* 0x23c86: vstr s12, [r7, #4] */
    *(float *)(r2 + (0)) = s10; /* 0x23c8a: vstr s10, [r2] */
    ; /* 0x23c8e: it gt */
    if (!z && n == v) { *(float *)(r2 + (0)) = s16; } /* 0x23c90: vstrgt s16, [r2] */
    if (!z && n == v) { goto L23ca8; } /* 0x23c94: bgt 0x23ca8 */
    r11 = to_bits(s10); /* 0x23c96: vmov r11, s10 */
    flags_add(r11, 0x40800000, &n, &z, &c, &v); /* 0x23c9a: cmn.w r11, #0x40800000 */
    ; /* 0x23c9e: it hs */
    if (c) { s10 = -1.000000e+00f; } /* 0x23ca0: vmovhs.f32 s10, #-1.000000e+00 */
    *(float *)(r2 + (0)) = s10; /* 0x23ca4: vstr s10, [r2] */
L23ca8: s9 = s5; /* 0x23ca8: vmov.f32 s9, s5 */
    s5 = (s4 + s5); /* 0x23cac: vadd.f32 s5, s4, s5 */
    s4 = s8; /* 0x23cb0: vmov.f32 s4, s8 */
    s10 = s3; /* 0x23cb4: vmov.f32 s10, s3 */
    r11 = to_bits(s12); /* 0x23cb8: vmov r11, s12 */
    s3 = (s5 + s4); /* 0x23cbc: vadd.f32 s3, s5, s4 */
    s5 = *(float *)(r2 + (0)); /* 0x23cc0: vldr s5, [r2] */
    s7 = (s7 + s10); /* 0x23cc4: vadd.f32 s7, s7, s10 */
    flags_sub(r11, 0x3f800000, &n, &z, &c, &v); /* 0x23cc8: cmp.w r11, #0x3f800000 */
    s3 = (s3 + s5); /* 0x23ccc: vadd.f32 s3, s3, s5 */
    s7 = (s7 + s6); /* 0x23cd0: vadd.f32 s7, s7, s6 */
    s3 = (s3 * s15); /* 0x23cd4: vmul.f32 s3, s3, s15 */
    s7 = (s7 + s3); /* 0x23cd8: vadd.f32 s7, s7, s3 */
    s11 = (s7 * s15); /* 0x23cdc: vmul.f32 s11, s7, s15 */
    *(float *)(r8 + (0)) = s11; /* 0x23ce0: vstr s11, [r8] */
    *(float *)(r2 + (0)) = s12; /* 0x23ce4: vstr s12, [r2] */
    ; /* 0x23ce8: it gt */
    if (!z && n == v) { *(float *)(r2 + (0)) = s16; } /* 0x23cea: vstrgt s16, [r2] */
    if (!z && n == v) { goto L23d06; } /* 0x23cee: bgt 0x23d06 */
    goto L23cf4; /* 0x23cf0: b 0x23cf4 */
L23cf2: goto L23d6e; /* 0x23cf2: b 0x23d6e */
L23cf4: r11 = to_bits(s12); /* 0x23cf4: vmov r11, s12 */
    flags_add(r11, 0x40800000, &n, &z, &c, &v); /* 0x23cf8: cmn.w r11, #0x40800000 */
    ; /* 0x23cfc: it hs */
    if (c) { s12 = -1.000000e+00f; } /* 0x23cfe: vmovhs.f32 s12, #-1.000000e+00 */
    *(float *)(r2 + (0)) = s12; /* 0x23d02: vstr s12, [r2] */
L23d06: s12 = (s9 + s4); /* 0x23d06: vadd.f32 s12, s9, s4 */
    s7 = s6; /* 0x23d0a: vmov.f32 s7, s6 */
    s8 = *(float *)(r2 + (0)); /* 0x23d0e: vldr s8, [r2] */
    s6 = (s10 + s7); /* 0x23d12: vadd.f32 s6, s10, s7 */
    s14 = (s12 + s5); /* 0x23d16: vadd.f32 s14, s12, s5 */
    r11 = (uintptr_t)((uint8_t *)state + 132); /* 0x23d1a: ldr.w r11, [pc, #0xac] */
    s31 = 4.000000e+00f; /* 0x23d1e: vmov.f32 s31, #4.000000e+00 */
    s12 = (s6 + s3); /* 0x23d22: vadd.f32 s12, s6, s3 */
    s6 = (s14 + s8); /* 0x23d26: vadd.f32 s6, s14, s8 */
    s6 = (s6 * s15); /* 0x23d2a: vmul.f32 s6, s6, s15 */
    s12 = (s12 + s6); /* 0x23d2e: vadd.f32 s12, s12, s6 */
    s14 = (s12 * s15); /* 0x23d32: vmul.f32 s14, s12, s15 */
    s12 = (s11 * s19); /* 0x23d36: vmul.f32 s12, s11, s19 */
    *(float *)(r8 + (4)) = s14; /* 0x23d3a: vstr s14, [r8, #4] */
    *(float *)(r6 + (0)) = s11; /* 0x23d3e: vstr s11, [r6] */
    s29 = *(float *)(r6 + (4)); /* 0x23d42: vldr s29, [r6, #4] */
    s30 = *(float *)(r11 + (4)); /* 0x23d46: vldr s30, [r11, #4] */
    s12 = s12 + (s29 * s18); /* 0x23d4a: vmla.f32 s12, s29, s18 */
    s12 = s12 - (s30 * s17); /* 0x23d4e: vmls.f32 s12, s30, s17 */
    *(float *)(r11 + (0)) = s12; /* 0x23d52: vstr s12, [r11] */
    s29 = (s12 * s31); /* 0x23d56: vmul.f32 s29, s12, s31 */
    *(float *)(r6 + (4)) = s11; /* 0x23d5a: vstr s11, [r6, #4] */
    *(float *)(r11 + (4)) = s12; /* 0x23d5e: vstr s12, [r11, #4] */
    s11 = (s29 * s1); /* 0x23d62: vmul.f32 s11, s29, s1 */
    *(float *)(r9 + (0)) = s11; /* 0x23d66: vstr s11, [r9] */
    *(float *)(r9 + (4)) = s11; /* 0x23d6a: vstr s11, [r9, #4] */
L23d6e: r12 = r12 + (0x2); /* 0x23d6e: add.w r12, r12, #0x2 */
    flags_sub(r12, r1, &n, &z, &c, &v); /* 0x23d72: cmp r12, r1 */
    if (n != v) { goto L23bec; } /* 0x23d74: blt.w 0x23bec */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x23d78: ldr r0, [pc, #0x38] */
    *(float *)(r0 + (0)) = s13; /* 0x23d7a: vstr s13, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x23d7e: vstr s0, [r0, #4] */
    *(float *)(r0 + (8)) = s9; /* 0x23d82: vstr s9, [r0, #8] */
    *(float *)(r0 + (12)) = s4; /* 0x23d86: vstr s4, [r0, #12] */
    *(float *)(r0 + (16)) = s5; /* 0x23d8a: vstr s5, [r0, #16] */
    *(float *)(r0 + (20)) = s8; /* 0x23d8e: vstr s8, [r0, #20] */
    *(float *)(r0 + (40)) = s14; /* 0x23d92: vstr s14, [r0, #40] */
    *(float *)(r0 + (24)) = s10; /* 0x23d96: vstr s10, [r0, #24] */
    *(float *)(r0 + (28)) = s7; /* 0x23d9a: vstr s7, [r0, #28] */
    *(float *)(r0 + (32)) = s3; /* 0x23d9e: vstr s3, [r0, #32] */
    *(float *)(r0 + (36)) = s6; /* 0x23da2: vstr s6, [r0, #36] */
    ; /* 0x23da6: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x23daa: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
