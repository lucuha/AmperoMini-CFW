/* C transcription of BendFuzz. Stock FX1 SHA-256: fe62ff9bfe35697ec3f48bde61aeec411060c0515f294aef3e312a8e87576bf7 */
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
    float s0 = 0, s1 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23958: push.w {r4, r5, r6, r7, r8} */
    r8 = *(uint16_t *)(r0 + (0)); /* 0x2395c: ldrh.w r8, [r0] */
    r2 = 0x0; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x23960: movs r2, #0x0 */
    r7 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23962: ldr r7, [pc, #0xdc] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23964: ldr r1, [pc, #0xdc] */
    r8 = r7 + (((uint32_t)r8 << 2)); /* 0x23966: add.w r8, r7, r8, lsl #2 */
    r12 = (uintptr_t)((uint8_t *)state + 112); /* 0x2396a: ldr.w r12, [pc, #0xdc] */
    s0 = 0x0.0p+0f; /* 0x2396e: vldr s0, [pc, #220] */
    s5 = *(float *)(r8 + (0)); /* 0x23972: vldr s5, [r8] */
    r4 = r1 + (0x40); /* 0x23976: add.w r4, r1, #0x40 */
    r3 = r12; /* 0x2397a: mov r3, r12 */
    *(float *)(r1 + (52)) = s5; /* 0x2397c: vstr s5, [r1, #52] */
    r0 = *(uint16_t *)(r0 + (0x2)); /* 0x23980: ldrh r0, [r0, #0x2] */
    r5 = r1 + (0x48); /* 0x23982: add.w r5, r1, #0x48 */
    s1 = 0x1.7d90000000000p+1f; /* 0x23986: vldr s1, [pc, #200] */
    r6 = r1 + (0x50); /* 0x2398a: add.w r6, r1, #0x50 */
    r0 = r7 + (((uint32_t)r0 << 2)); /* 0x2398e: add.w r0, r7, r0, lsl #2 */
    s2 = -0x1.7d80000000000p+1f; /* 0x23992: vldr s2, [pc, #192] */
    s5 = *(float *)(r0 + (0)); /* 0x23996: vldr s5, [r0] */
    r0 = r1 + (0x68); /* 0x2399a: add.w r0, r1, #0x68 */
    *(float *)(r1 + (60)) = s5; /* 0x2399e: vstr s5, [r1, #60] */
    *(AliasWord *)(r1 + (0x58)) = r2; /* 0x239a2: str r2, [r1, #0x58] */
    *(AliasWord *)(r1 + (0x5c)) = r2; /* 0x239a4: str r2, [r1, #0x5c] */
    *(AliasWord *)(r1 + (0x60)) = r2; /* 0x239a6: str r2, [r1, #0x60] */
    *(AliasWord *)(r1 + (0x64)) = r2; /* 0x239a8: str r2, [r1, #0x64] */
    *(AliasWord *)(r12 + (0xc)) = r2; /* 0x239aa: str.w r2, [r12, #0xc] */
    *(AliasWord *)(r12 + (0x10)) = r2; /* 0x239ae: str.w r2, [r12, #0x10] */
    *(AliasWord *)(r12 + (0x14)) = r2; /* 0x239b2: str.w r2, [r12, #0x14] */
    *(AliasWord *)(r12 + (0x18)) = r2; /* 0x239b6: str.w r2, [r12, #0x18] */
    *(AliasWord *)(r12 + (0x1c)) = r2; /* 0x239ba: str.w r2, [r12, #0x1c] */
    *(AliasWord *)(r12 + (0x20)) = r2; /* 0x239be: str.w r2, [r12, #0x20] */
    *(float *)(r1 + (0)) = s0; /* 0x239c2: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x239c6: vstr s0, [r1, #4] */
    *(float *)(r4 + (0)) = s0; /* 0x239ca: vstr s0, [r4] */
    *(float *)(r4 + (4)) = s0; /* 0x239ce: vstr s0, [r4, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x239d2: vstr s0, [r1, #8] */
    *(float *)(r1 + (12)) = s0; /* 0x239d6: vstr s0, [r1, #12] */
    *(float *)(r1 + (16)) = s0; /* 0x239da: vstr s0, [r1, #16] */
    *(float *)(r1 + (20)) = s0; /* 0x239de: vstr s0, [r1, #20] */
    *(float *)(r1 + (24)) = s0; /* 0x239e2: vstr s0, [r1, #24] */
    *(float *)(r1 + (28)) = s0; /* 0x239e6: vstr s0, [r1, #28] */
    *(float *)(r1 + (32)) = s0; /* 0x239ea: vstr s0, [r1, #32] */
    *(float *)(r1 + (36)) = s0; /* 0x239ee: vstr s0, [r1, #36] */
    *(float *)(r1 + (40)) = s0; /* 0x239f2: vstr s0, [r1, #40] */
    *(float *)(r5 + (0)) = s0; /* 0x239f6: vstr s0, [r5] */
    *(float *)(r5 + (4)) = s0; /* 0x239fa: vstr s0, [r5, #4] */
    s3 = -0x1.ffc0000000000p-1f; /* 0x239fe: vldr s3, [pc, #88] */
    *(float *)(r6 + (0)) = s1; /* 0x23a02: vstr s1, [r6] */
    r1 = r0 - (0x3c); /* 0x23a06: sub.w r1, r0, #0x3c */
    s4 = 0x1.bc00000000000p-2f; /* 0x23a0a: vldr s4, [pc, #80] */
    *(float *)(r6 + (4)) = s2; /* 0x23a0e: vstr s2, [r6, #4] */
    s5 = -0x1.8f80000000000p-1f; /* 0x23a12: vldr s5, [pc, #76] */
    *(float *)(r1 + (0)) = s3; /* 0x23a16: vstr s3, [r1] */
    s6 = 0x1.6b00000000000p-2f; /* 0x23a1a: vldr s6, [pc, #72] */
    *(float *)(r3 + (0)) = s4; /* 0x23a1e: vstr s4, [r3] */
    s7 = -0x1.bc80000000000p+0f; /* 0x23a22: vldr s7, [pc, #68] */
    *(float *)(r3 + (4)) = s5; /* 0x23a26: vstr s5, [r3, #4] */
    s8 = 0x1.8080000000000p-1f; /* 0x23a2a: vldr s8, [pc, #64] */
    *(float *)(r3 + (8)) = s6; /* 0x23a2e: vstr s6, [r3, #8] */
    *(float *)(r0 + (0)) = s7; /* 0x23a32: vstr s7, [r0] */
    *(float *)(r0 + (4)) = s8; /* 0x23a36: vstr s8, [r0, #4] */
    ; /* 0x23a3a: pop.w {r4, r5, r6, r7, r8} */
    return; /* 0x23a3e: bx lr */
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
    ; /* 0x23a70: push.w {r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r4 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23a74: ldr r4, [pc, #0x2d0] */
    r12 = (uintptr_t)((uint8_t *)state + 0); /* 0x23a76: ldr.w r12, [pc, #0x2d4] */
    ; /* 0x23a7a: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r3 = *(uint16_t *)(r2 + (0)); /* 0x23a7e: ldrh r3, [r2] */
    s29 = 0x1.3333340000000p-1f; /* 0x23a80: vldr s29, [pc, #716] */
    r9 = (uintptr_t)on;
    r5 = r4 + (((uint32_t)r3 << 2)); /* 0x23a88: add.w r5, r4, r3, lsl #2 */
    r3 = 0x0; z = (r3 == 0); n = ((int32_t)r3 < 0); /* 0x23a8c: movs r3, #0x0 */
    s0 = *(float *)(r5 + (0)); /* 0x23a8e: vldr s0, [r5] */
    *(float *)(r12 + (48)) = s0; /* 0x23a92: vstr s0, [r12, #48] */
    r2 = *(uint16_t *)(r2 + (0x2)); /* 0x23a96: ldrh r2, [r2, #0x2] */
    r2 = r4 + (((uint32_t)r2 << 2)); /* 0x23a98: add.w r2, r4, r2, lsl #2 */
    s2 = *(float *)(r2 + (0)); /* 0x23a9c: vldr s2, [r2] */
    *(float *)(r12 + (56)) = s2; /* 0x23aa0: vstr s2, [r12, #56] */
    s3 = 0x1.47ae140000000p-8f; /* 0x23aa4: vldr s3, [pc, #684] */
    s1 = *(float *)(r12 + (52)); /* 0x23aa8: vldr s1, [r12, #52] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23aac: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23ab0: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23ae2; } /* 0x23ab4: beq 0x23ae2 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23ab6: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23aba: vmrs APSR_nzcv, fpscr */
    s4 = s3; /* 0x23abe: vmov.f32 s4, s3 */
    if (z || n != v) { goto L23ad4; } /* 0x23ac2: ble 0x23ad4 */
    s1 = (s1 + s4); /* 0x23ac4: vadd.f32 s1, s1, s4 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23ac8: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23acc: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23ae6; } /* 0x23ad0: ble 0x23ae6 */
    goto L23ae2; /* 0x23ad2: b 0x23ae2 */
L23ad4: s1 = (s1 - s4); /* 0x23ad4: vsub.f32 s1, s1, s4 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23ad8: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23adc: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23ae6; } /* 0x23ae0: bhs 0x23ae6 */
L23ae2: s1 = s0; /* 0x23ae2: vmov.f32 s1, s0 */
L23ae6: *(float *)(r12 + (52)) = s1; /* 0x23ae6: vstr s1, [r12, #52] */
    s0 = *(float *)(r12 + (60)); /* 0x23aea: vldr s0, [r12, #60] */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x23aee: vcmp.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23af2: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23b20; } /* 0x23af6: beq 0x23b20 */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x23af8: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23afc: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23b12; } /* 0x23b00: ble 0x23b12 */
    s0 = (s0 + s3); /* 0x23b02: vadd.f32 s0, s0, s3 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x23b06: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23b0a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23b24; } /* 0x23b0e: ble 0x23b24 */
    goto L23b20; /* 0x23b10: b 0x23b20 */
L23b12: s0 = (s0 - s3); /* 0x23b12: vsub.f32 s0, s0, s3 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x23b16: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23b1a: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23b24; } /* 0x23b1e: bhs 0x23b24 */
L23b20: s0 = s2; /* 0x23b20: vmov.f32 s0, s2 */
L23b24: flags_sub(r1, 0x0, &n, &z, &c, &v); /* 0x23b24: cmp r1, #0x0 */
    *(float *)(r12 + (60)) = s0; /* 0x23b26: vstr s0, [r12, #60] */
    ; /* 0x23b2a: itt le */
    ; /* 0x23b2c: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x23b30: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    r2 = (uintptr_t)((uint8_t *)state + 80); /* 0x23b34: ldr r2, [pc, #0x220] */
    r10 = (uintptr_t)((uint8_t *)state + 112); /* 0x23b36: ldr.w r10, [pc, #0x224] */
    r6 = r2 - (0x24); /* 0x23b3a: sub.w r6, r2, #0x24 */
    s31 = 0x1.9000000000000p+5f; /* 0x23b3e: vldr s31, [pc, #544] */
    r5 = r2 - (0x50); /* 0x23b42: sub.w r5, r2, #0x50 */
    r7 = 0x3f19999au; /* 0x23b46: ldr r7, [pc, #0x21c] */
    s23 = *(float *)(r6 + (0)); /* 0x23b48: vldr s23, [r6] */
    s25 = *(float *)(r2 + (0)); /* 0x23b4c: vldr s25, [r2] */
    s24 = *(float *)(r2 + (4)); /* 0x23b50: vldr s24, [r2, #4] */
    r12 = r2 + (0x8); /* 0x23b54: add.w r12, r2, #0x8 */
    r8 = 0xbf19999au; /* 0x23b58: ldr.w r8, [pc, #0x20c] */
    r4 = r2 - (0x10); /* 0x23b5c: sub.w r4, r2, #0x10 */
    flags_add(r2, 0x10, &n, &z, &c, &v); r2 = r2 + (0x10); /* 0x23b60: adds r2, #0x10 */
    s18 = *(float *)(r10 + (0)); /* 0x23b62: vldr s18, [r10] */
    s17 = *(float *)(r10 + (4)); /* 0x23b66: vldr s17, [r10, #4] */
    s16 = *(float *)(r10 + (8)); /* 0x23b6a: vldr s16, [r10, #8] */
    lr = r10 + (0xc); /* 0x23b6e: add.w lr, r10, #0xc */
    r6 = r10 + (0x18); /* 0x23b72: add.w r6, r10, #0x18 */
    r10 = r2 + (0x8); /* 0x23b76: add.w r10, r2, #0x8 */
    s2 = *(float *)(r5 + (4)); /* 0x23b7a: vldr s2, [r5, #4] */
    s15 = *(float *)(r10 + (0)); /* 0x23b7e: vldr s15, [r10] */
    s22 = *(float *)(r10 + (4)); /* 0x23b82: vldr s22, [r10, #4] */
    s13 = *(float *)(r5 + (0)); /* 0x23b86: vldr s13, [r5] */
    s5 = *(float *)(r5 + (12)); /* 0x23b8a: vldr s5, [r5, #12] */
    s9 = *(float *)(r5 + (8)); /* 0x23b8e: vldr s9, [r5, #8] */
    s6 = *(float *)(r5 + (16)); /* 0x23b92: vldr s6, [r5, #16] */
    s8 = *(float *)(r5 + (20)); /* 0x23b96: vldr s8, [r5, #20] */
    s14 = *(float *)(r5 + (40)); /* 0x23b9a: vldr s14, [r5, #40] */
    s7 = *(float *)(r5 + (28)); /* 0x23b9e: vldr s7, [r5, #28] */
    s10 = *(float *)(r5 + (24)); /* 0x23ba2: vldr s10, [r5, #24] */
    s3 = *(float *)(r5 + (32)); /* 0x23ba6: vldr s3, [r5, #32] */
    s4 = *(float *)(r5 + (36)); /* 0x23baa: vldr s4, [r5, #36] */
    s30 = 5.000000e-01f; /* 0x23bae: vmov.f32 s30, #5.000000e-01 */
    s21 = 2.500000e-01f; /* 0x23bb2: vmov.f32 s21, #2.500000e-01 */
    r11 = r2 - (0x18); /* 0x23bb6: sub.w r11, r2, #0x18 */
    ; /* 0x23bba: nop  */
L23bbc: r5 = *(uint8_t *)(r9 + (0)); /* 0x23bbc: ldrb.w r5, [r9] */
    flags_sub(r5, 0x0, &n, &z, &c, &v); /* 0x23bc0: cmp r5, #0x0 */
    if (z) { goto L23cbe; } /* 0x23bc2: beq 0x23cbe */
    r5 = r0 + (((uint32_t)r3 << 2)); /* 0x23bc4: add.w r5, r0, r3, lsl #2 */
    s9 = *(float *)(r5 + (0)); /* 0x23bc8: vldr s9, [r5] */
    s10 = (s9 * s31); /* 0x23bcc: vmul.f32 s10, s9, s31 */
    *(float *)(r12 + (0)) = s10; /* 0x23bd0: vstr s10, [r12] */
    s9 = (s10 * s25); /* 0x23bd4: vmul.f32 s9, s10, s25 */
    s12 = *(float *)(r12 + (4)); /* 0x23bd8: vldr s12, [r12, #4] */
    s11 = *(float *)(r2 + (4)); /* 0x23bdc: vldr s11, [r2, #4] */
    *(float *)(r12 + (4)) = s10; /* 0x23be0: vstr s10, [r12, #4] */
    s9 = s9 + (s12 * s24); /* 0x23be4: vmla.f32 s9, s12, s24 */
    s9 = s9 - (s11 * s23); /* 0x23be8: vmls.f32 s9, s11, s23 */
    *(float *)(r2 + (4)) = s9; /* 0x23bec: vstr s9, [r2, #4] */
    s10 = (s9 * s1); /* 0x23bf0: vmul.f32 s10, s9, s1 */
    s9 = s2; /* 0x23bf4: vmov.f32 s9, s2 */
    r10 = to_bits(s9); /* 0x23bf8: vmov r10, s9 */
    *(float *)(r4 + (0)) = s9; /* 0x23bfc: vstr s9, [r4] */
    s11 = (s10 - s2); /* 0x23c00: vsub.f32 s11, s10, s2 */
    flags_sub(r10, r7, &n, &z, &c, &v); /* 0x23c04: cmp r10, r7 */
    s2 = s10; /* 0x23c06: vmov.f32 s2, s10 */
    s13 = (s11 * s30); /* 0x23c0a: vmul.f32 s13, s11, s30 */
    s12 = (s9 + s13); /* 0x23c0e: vadd.f32 s12, s9, s13 */
    *(float *)(r4 + (4)) = s12; /* 0x23c12: vstr s12, [r4, #4] */
    *(float *)(r2 + (0)) = s9; /* 0x23c16: vstr s9, [r2] */
    ; /* 0x23c1a: it gt */
    if (!z && n == v) { *(float *)(r2 + (0)) = s29; } /* 0x23c1c: vstrgt s29, [r2] */
    if (!z && n == v) { goto L23c32; } /* 0x23c20: bgt 0x23c32 */
    r10 = to_bits(s9); /* 0x23c22: vmov r10, s9 */
    flags_sub(r10, r8, &n, &z, &c, &v); /* 0x23c26: cmp r10, r8 */
    ; /* 0x23c28: it hs */
    if (c) { s9 = -0x1.3333340000000p-1f; } /* 0x23c2a: vldrhs s9, [pc, #320] */
    *(float *)(r2 + (0)) = s9; /* 0x23c2e: vstr s9, [r2] */
L23c32: s9 = s6; /* 0x23c32: vmov.f32 s9, s6 */
    s6 = (s5 + s6); /* 0x23c36: vadd.f32 s6, s5, s6 */
    s5 = s8; /* 0x23c3a: vmov.f32 s5, s8 */
    s10 = s3; /* 0x23c3e: vmov.f32 s10, s3 */
    s7 = (s7 + s3); /* 0x23c42: vadd.f32 s7, s7, s3 */
    s3 = (s6 + s5); /* 0x23c46: vadd.f32 s3, s6, s5 */
    s6 = *(float *)(r2 + (0)); /* 0x23c4a: vldr s6, [r2] */
    r10 = to_bits(s12); /* 0x23c4e: vmov r10, s12 */
    s7 = (s7 + s4); /* 0x23c52: vadd.f32 s7, s7, s4 */
    s3 = (s3 + s6); /* 0x23c56: vadd.f32 s3, s3, s6 */
    flags_sub(r10, r7, &n, &z, &c, &v); /* 0x23c5a: cmp r10, r7 */
    s3 = (s3 * s21); /* 0x23c5c: vmul.f32 s3, s3, s21 */
    s7 = (s7 + s3); /* 0x23c60: vadd.f32 s7, s7, s3 */
    s11 = (s7 * s21); /* 0x23c64: vmul.f32 s11, s7, s21 */
    *(float *)(r11 + (0)) = s11; /* 0x23c68: vstr s11, [r11] */
    *(float *)(r2 + (0)) = s12; /* 0x23c6c: vstr s12, [r2] */
    ; /* 0x23c70: it gt */
    if (!z && n == v) { *(float *)(r2 + (0)) = s29; } /* 0x23c72: vstrgt s29, [r2] */
    if (!z && n == v) { goto L23c88; } /* 0x23c76: bgt 0x23c88 */
    r10 = to_bits(s12); /* 0x23c78: vmov r10, s12 */
    flags_sub(r10, r8, &n, &z, &c, &v); /* 0x23c7c: cmp r10, r8 */
    ; /* 0x23c7e: it hs */
    if (c) { s12 = -0x1.3333340000000p-1f; } /* 0x23c80: vldrhs s12, [pc, #232] */
    *(float *)(r2 + (0)) = s12; /* 0x23c84: vstr s12, [r2] */
L23c88: s12 = (s9 + s5); /* 0x23c88: vadd.f32 s12, s9, s5 */
    s7 = s4; /* 0x23c8c: vmov.f32 s7, s4 */
    s4 = (s10 + s4); /* 0x23c90: vadd.f32 s4, s10, s4 */
    s8 = *(float *)(r2 + (0)); /* 0x23c94: vldr s8, [r2] */
    s14 = (s12 + s6); /* 0x23c98: vadd.f32 s14, s12, s6 */
    s28 = 3.000000e+00f; /* 0x23c9c: vmov.f32 s28, #3.000000e+00 */
    s12 = (s4 + s3); /* 0x23ca0: vadd.f32 s12, s4, s3 */
    s4 = (s14 + s8); /* 0x23ca4: vadd.f32 s4, s14, s8 */
    s4 = (s4 * s21); /* 0x23ca8: vmul.f32 s4, s4, s21 */
    s12 = (s12 + s4); /* 0x23cac: vadd.f32 s12, s12, s4 */
    s14 = (s12 * s21); /* 0x23cb0: vmul.f32 s14, s12, s21 */
    *(float *)(r11 + (4)) = s14; /* 0x23cb4: vstr s14, [r11, #4] */
    *(float *)(lr + (0)) = s11; /* 0x23cb8: vstr s11, [lr] */
    goto L23cc0; /* 0x23cbc: b 0x23cc0 */
L23cbe: goto L23d08; /* 0x23cbe: b 0x23d08 */
L23cc0: s12 = (s11 * s18); /* 0x23cc0: vmul.f32 s12, s11, s18 */
    s19 = *(float *)(lr + (4)); /* 0x23cc4: vldr s19, [lr, #4] */
    s26 = *(float *)(lr + (8)); /* 0x23cc8: vldr s26, [lr, #8] */
    s20 = *(float *)(r6 + (4)); /* 0x23ccc: vldr s20, [r6, #4] */
    s12 = s12 + (s19 * s17); /* 0x23cd0: vmla.f32 s12, s19, s17 */
    s27 = *(float *)(r6 + (8)); /* 0x23cd4: vldr s27, [r6, #8] */
    s12 = s12 + (s26 * s16); /* 0x23cd8: vmla.f32 s12, s26, s16 */
    s12 = s12 - (s20 * s15); /* 0x23cdc: vmls.f32 s12, s20, s15 */
    s12 = s12 - (s27 * s22); /* 0x23ce0: vmls.f32 s12, s27, s22 */
    *(float *)(r6 + (0)) = s12; /* 0x23ce4: vstr s12, [r6] */
    s26 = (s12 * s28); /* 0x23ce8: vmul.f32 s26, s12, s28 */
    *(float *)(lr + (8)) = s19; /* 0x23cec: vstr s19, [lr, #8] */
    *(float *)(lr + (4)) = s11; /* 0x23cf0: vstr s11, [lr, #4] */
    *(float *)(r6 + (8)) = s20; /* 0x23cf4: vstr s20, [r6, #8] */
    s11 = (s26 * s0); /* 0x23cf8: vmul.f32 s11, s26, s0 */
    *(float *)(r6 + (4)) = s12; /* 0x23cfc: vstr s12, [r6, #4] */
    *(float *)(r5 + (0)) = s11; /* 0x23d00: vstr s11, [r5] */
    *(float *)(r5 + (4)) = s11; /* 0x23d04: vstr s11, [r5, #4] */
L23d08: flags_add(r3, 0x2, &n, &z, &c, &v); r3 = r3 + (0x2); /* 0x23d08: adds r3, r3, #0x2 */
    flags_sub(r3, r1, &n, &z, &c, &v); /* 0x23d0a: cmp r3, r1 */
    if (n != v) { goto L23bbc; } /* 0x23d0c: blt.w 0x23bbc */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x23d10: ldr r0, [pc, #0x38] */
    *(float *)(r0 + (0)) = s13; /* 0x23d12: vstr s13, [r0] */
    *(float *)(r0 + (4)) = s2; /* 0x23d16: vstr s2, [r0, #4] */
    *(float *)(r0 + (8)) = s9; /* 0x23d1a: vstr s9, [r0, #8] */
    *(float *)(r0 + (12)) = s5; /* 0x23d1e: vstr s5, [r0, #12] */
    *(float *)(r0 + (16)) = s6; /* 0x23d22: vstr s6, [r0, #16] */
    *(float *)(r0 + (20)) = s8; /* 0x23d26: vstr s8, [r0, #20] */
    *(float *)(r0 + (40)) = s14; /* 0x23d2a: vstr s14, [r0, #40] */
    *(float *)(r0 + (24)) = s10; /* 0x23d2e: vstr s10, [r0, #24] */
    *(float *)(r0 + (28)) = s7; /* 0x23d32: vstr s7, [r0, #28] */
    *(float *)(r0 + (32)) = s3; /* 0x23d36: vstr s3, [r0, #32] */
    *(float *)(r0 + (36)) = s4; /* 0x23d3a: vstr s4, [r0, #36] */
    ; /* 0x23d3e: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x23d42: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
