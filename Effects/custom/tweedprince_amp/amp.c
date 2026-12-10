/* C transcription of AMP/08_TweedPrince.bin. SHA-256: 920ff848aec8663a4001535043c4cdc69ae9ec8f92fc887ff52a900f641be8f3. */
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

static float state[149];

static const float stock_constants[] = {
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


static float stock_exp(float x)
{
    static const float correction[4] = {0x1.0000000000000p+0f, 0x1.3060000000000p+0f, 0x1.6a00000000000p+0f, 0x1.ae80000000000p+0f};
    static const float base[4] = {0x0.0p+0f, 0x1.fc14640000000p-13f, 0x1.3cccfe0000000p-13f, 0x1.3f32b60000000p-13f};
    static const float slope[4] = {0x1.0000000000000p+0f, 0x1.306fe00000000p+0f, 0x1.6a09e60000000p+0f, 0x1.ae89fa0000000p+0f};
    const uint32_t bits = to_bits(x);
    if ((bits << 1) < 0x67000000u)
        return 1.0f;
    float y = x * 0x1.7154760000000p+2f;
    y = (bits & 0x80000000u ? -0.5f : 0.5f) + y;
    const int n = (int)y;
    const float multiple = (float)n;
    x = x - multiple * 0x1.62e0000000000p-3f;
    x = x - multiple * 0x1.0bfbe80000000p-17f;
    float p = 0x1.5576240000000p-3f + x * 0x1.5576240000000p-5f;
    p = 0x1.fffffe0000000p-2f + x * p;
    p = 0x1.fffffe0000000p-1f + x * p;
    p = p * x;
    unsigned index = (unsigned)n & 3u;
    float q = base[index] + slope[index] * p;
    q = q + correction[index];
    const float scale = from_bits((uint32_t)(0x1.fc00000000000p+29f + (float)(n >> 2) * 8388608.0f));
    return scale * q;
}

static void update_tone(void)
{
    uintptr_t r0 = 0, r1 = 0, r2 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x30fe0: ldr r2, [pc, #0xa0] */
    s2 = 0x1.0539760000000p+0f; /* 0x30fe2: vldr s2, [pc, #164] */
    s3 = 0x1.f58d0e0000000p-1f; /* 0x30fe6: vldr s3, [pc, #164] */
    s0 = *(float *)(r2 + (12)); /* 0x30fea: vldr s0, [r2, #12] */
    s4 = 2.000000e+00f; /* 0x30fee: vmov.f32 s4, #2.000000e+00 */
    s5 = 0x1.7384ee0000000p-9f; /* 0x30ff2: vldr s5, [pc, #156] */
    s2 = (s0 * s2); /* 0x30ff6: vmul.f32 s2, s0, s2 */
    s1 = *(float *)(r2 + (4)); /* 0x30ffa: vldr s1, [r2, #4] */
    s3 = (s0 * s3); /* 0x30ffe: vmul.f32 s3, s0, s3 */
    s7 = (s0 * s4); /* 0x31002: vmul.f32 s7, s0, s4 */
    s2 = s2 + (s1 * s5); /* 0x31006: vmla.f32 s2, s1, s5 */
    s6 = 0x1.2937280000000p-9f; /* 0x3100a: vldr s6, [pc, #136] */
    s3 = s3 - (s1 * s5); /* 0x3100e: vmls.f32 s3, s1, s5 */
    s5 = (s7 * s0); /* 0x31012: vmul.f32 s5, s7, s0 */
    s11 = (s1 * s6); /* 0x31016: vmul.f32 s11, s1, s6 */
    s13 = -2.000000e+00f; /* 0x3101a: vmov.f32 s13, #-2.000000e+00 */
    s2 = s2 + (s0 * s1); /* 0x3101e: vmla.f32 s2, s0, s1 */
    s5 = s5 - (s7 * s1); /* 0x31022: vmls.f32 s5, s7, s1 */
    s3 = s3 + (s0 * s1); /* 0x31026: vmla.f32 s3, s0, s1 */
    s12 = (s0 * s1); /* 0x3102a: vmul.f32 s12, s0, s1 */
    s13 = (s0 * s13); /* 0x3102e: vmul.f32 s13, s0, s13 */
    s11 = s11 + (s0 * s1); /* 0x31032: vmla.f32 s11, s0, s1 */
    s2 = s2 - (s0 * s0); /* 0x31036: vmls.f32 s2, s0, s0 */
    s5 = s5 - (s0 * s4); /* 0x3103a: vmls.f32 s5, s0, s4 */
    s3 = s3 - (s0 * s0); /* 0x3103e: vmls.f32 s3, s0, s0 */
    r0 = (uintptr_t)((uint8_t *)state + 172); /* 0x31042: ldr r0, [pc, #0x60] */
    s8 = 0x1.7c1cba0000000p-9f; /* 0x31044: vldr s8, [pc, #80] */
    s12 = s12 - (s1 * s6); /* 0x31048: vmls.f32 s12, s1, s6 */
    s9 = 0x1.12f98c0000000p-13f; /* 0x3104c: vldr s9, [pc, #76] */
    s6 = (s13 * s1); /* 0x31050: vmul.f32 s6, s13, s1 */
    s10 = 0x1.6aed220000000p-9f; /* 0x31054: vldr s10, [pc, #72] */
    *(float *)(r0 + (0)) = s11; /* 0x31058: vstr s11, [r0] */
    s0 = (s2 + s8); /* 0x3105c: vadd.f32 s0, s2, s8 */
    *(float *)(r0 + (4)) = s6; /* 0x31060: vstr s6, [r0, #4] */
    s1 = (s5 + s9); /* 0x31064: vadd.f32 s1, s5, s9 */
    r1 = r0 + (0xc); /* 0x31068: add.w r1, r0, #0xc */
    *(float *)(r0 + (8)) = s12; /* 0x3106c: vstr s12, [r0, #8] */
    s2 = (s3 - s10); /* 0x31070: vsub.f32 s2, s3, s10 */
    *(float *)(r1 + (0)) = s0; /* 0x31074: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x31078: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x3107c: vstr s2, [r1, #8] */
    return; /* 0x31080: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    uintptr_t r0 = (uintptr_t)knob, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x304dc: ldr r2, [pc, #0x29c] */
    s2 = 1.000000e+00f; /* 0x304de: vmov.f32 s2, #1.000000e+00 */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x304e6: ldrh r1, [r0] */
    s14 = *(float *)(r2 + (0)); /* 0x304e8: vldr s14, [r2] */
    s3 = 0x0.0p+0f; /* 0x304ec: vldr s3, [pc, #656] */
    s4 = 0x0.0p+0f; /* 0x304f0: vldr s4, [pc, #652] */
    s5 = 0x1.834e340000000p-1f; /* 0x304f4: vldr s5, [pc, #652] */
    s6 = -0x1.627aa00000000p+0f; /* 0x304f8: vldr s6, [pc, #652] */
    s7 = 0x1.41a9040000000p-1f; /* 0x304fc: vldr s7, [pc, #652] */
    s8 = -0x1.d451ac0000000p+0f; /* 0x30500: vldr s8, [pc, #652] */
    s9 = 0x1.a8a6660000000p-1f; /* 0x30504: vldr s9, [pc, #652] */
    s10 = 0x1.627aa00000000p+0f; /* 0x30508: vldr s10, [pc, #652] */
    s11 = 0x1.0a333c0000000p+0f; /* 0x3050c: vldr s11, [pc, #652] */
    s12 = 0x1.18cb080000000p-4f; /* 0x30510: vldr s12, [pc, #652] */
    s13 = 0x1.546d460000000p-1f; /* 0x30514: vldr s13, [pc, #652] */
    s1 = 0x1.b18f5a0000000p-9f; /* 0x30518: vldr s1, [pc, #652] */
    s0 = from_bits(r1); /* 0x3051c: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x30520: ldr r1, [pc, #0x288] */
    s0 = (float)to_bits(s0); /* 0x30522: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s14); /* 0x30526: vmul.f32 s0, s0, s14 */
    *(float *)(r1 + (4)) = s0; /* 0x3052a: vstr s0, [r1, #4] */
    r1 = *(uint16_t *)(r0 + (2)); /* 0x3052e: ldrh r1, [r0, #0x2] */
    s14 = *(float *)(r2 + (0)); /* 0x30530: vldr s14, [r2] */
    s0 = from_bits(r1); /* 0x30534: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x30538: ldr r1, [pc, #0x270] */
    s0 = (float)to_bits(s0); /* 0x3053a: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s14); /* 0x3053e: vmul.f32 s0, s0, s14 */
    *(float *)(r1 + (12)) = s0; /* 0x30542: vstr s0, [r1, #12] */
    r0 = *(uint16_t *)(r0 + (4)); /* 0x30546: ldrh r0, [r0, #0x4] */
    r1 = r2; /* 0x30548: mov r1, r2 */
    s0 = from_bits(r0); /* 0x3054a: vmov s0, r0 */
    s14 = *(float *)(r1 + (0)); /* 0x3054e: vldr s14, [r1] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x30552: ldr r0, [pc, #0x258] */
    s0 = (float)to_bits(s0); /* 0x30554: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s14); /* 0x30558: vmul.f32 s0, s0, s14 */
    *(float *)(r0 + (20)) = s0; /* 0x3055c: vstr s0, [r0, #20] */
    *(float *)(r0 + (24)) = s2; /* 0x30560: vstr s2, [r0, #24] */
    *(float *)(r0 + (28)) = s3; /* 0x30564: vstr s3, [r0, #28] */
    *(float *)(r0 + (32)) = s4; /* 0x30568: vstr s4, [r0, #32] */
    r0 = (uintptr_t)((uint8_t *)state + 100); /* 0x3056c: ldr r0, [pc, #0x240] */
    *(float *)(r0 + (0)) = s5; /* 0x3056e: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x30572: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x30576: vstr s7, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 36); /* 0x3057a: ldr r0, [pc, #0x238] */
    *(float *)(r0 + (0)) = s8; /* 0x3057c: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x30580: vstr s9, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 136); /* 0x30584: ldr r0, [pc, #0x230] */
    *(float *)(r0 + (0)) = s10; /* 0x30586: vstr s10, [r0] */
    *(float *)(r0 + (4)) = s11; /* 0x3058a: vstr s11, [r0, #4] */
    *(float *)(r0 + (8)) = s12; /* 0x3058e: vstr s12, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 44); /* 0x30592: ldr r0, [pc, #0x228] */
    *(float *)(r0 + (0)) = s13; /* 0x30594: vstr s13, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x30598: vstr s1, [r0, #4] */
    update_tone(); /* 0x3059c: bl 0x30fe0 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0xfe0> */
    s0 = -0x1.2d42300000000p+0f; /* 0x305a0: vldr s0, [pc, #540] */
    s1 = 0x1.2d42300000000p+0f; /* 0x305a4: vldr s1, [pc, #540] */
    r1 = 0x0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x305a8: movs r1, #0x0 */
    s16 = 0x1.2367e40000000p+1f; /* 0x305aa: vldr s16, [pc, #540] */
    r4 = (uintptr_t)((uint8_t *)state + 220); /* 0x305ae: ldr r4, [pc, #0x21c] */
    s17 = -0x1.09bebe0000000p+2f; /* 0x305b0: vldr s17, [pc, #540] */
    s18 = 0x1.e0305c0000000p+0f; /* 0x305b4: vldr s18, [pc, #540] */
    s2 = -0x1.d16dd60000000p+0f; /* 0x305b8: vldr s2, [pc, #540] */
    r9 = (uintptr_t)((uint8_t *)state + 52); /* 0x305bc: ldr.w r9, [pc, #0x21c] */
    s4 = 0x1.a364500000000p-1f; /* 0x305c0: vldr s4, [pc, #540] */
    s3 = 0x1.2ec6220000000p-1f; /* 0x305c4: vldr s3, [pc, #540] */
    r0 = r4 + (0x24); /* 0x305c8: add.w r0, r4, #0x24 */
    s11 = 0x1.2bcee40000000p-1f; /* 0x305cc: vldr s11, [pc, #536] */
    s5 = -0x1.feed9e0000000p+0f; /* 0x305d0: vldr s5, [pc, #536] */
    r7 = r9 + (0x8); /* 0x305d4: add.w r7, r9, #0x8 */
    s7 = 0x1.fdf7b60000000p-1f; /* 0x305d8: vldr s7, [pc, #532] */
    s6 = 0x1.35ff1e0000000p-1f; /* 0x305dc: vldr s6, [pc, #532] */
    r12 = r0 + (0x24); /* 0x305e0: add.w r12, r0, #0x24 */
    s8 = 0x1.2588500000000p-1f; /* 0x305e4: vldr s8, [pc, #528] */
    s9 = -0x1.bdb9760000000p+0f; /* 0x305e8: vldr s9, [pc, #528] */
    r5 = r7 + (0x8); /* 0x305ec: add.w r5, r7, #0x8 */
    s10 = 0x1.7f1b200000000p-1f; /* 0x305f0: vldr s10, [pc, #524] */
    s12 = 0x1.637d260000000p-1f; /* 0x305f4: vldr s12, [pc, #524] */
    r2 = r0 + (0x48); /* 0x305f8: add.w r2, r0, #0x48 */
    s13 = 0x1.ef64ae0000000p-2f; /* 0x305fc: vldr s13, [pc, #520] */
    s14 = -0x1.e4b0a20000000p+0f; /* 0x30600: vldr s14, [pc, #520] */
    r6 = r5 + (0x8); /* 0x30604: add.w r6, r5, #0x8 */
    s15 = 0x1.cb34760000000p-1f; /* 0x30608: vldr s15, [pc, #516] */
    *(float *)(r4 + (0)) = s16; /* 0x3060c: vstr s16, [r4] */
    *(float *)(r4 + (4)) = s17; /* 0x30610: vstr s17, [r4, #4] */
    *(float *)(r4 + (8)) = s18; /* 0x30614: vstr s18, [r4, #8] */
    r3 = r0 + (0x6c); /* 0x30618: add.w r3, r0, #0x6c */
    s16 = 0x1.97985a0000000p-1f; /* 0x3061c: vldr s16, [pc, #500] */
    s17 = 0x1.4fea580000000p-5f; /* 0x30620: vldr s17, [pc, #500] */
    s18 = 0x1.59c0b60000000p-1f; /* 0x30624: vldr s18, [pc, #500] */
    *(float *)(r9 + (0)) = s2; /* 0x30628: vstr s2, [r9] */
    *(float *)(r9 + (4)) = s4; /* 0x3062c: vstr s4, [r9, #4] */
    r8 = r5 + (0x10); /* 0x30630: add.w r8, r5, #0x10 */
    s2 = 0x1.c408380000000p-5f; /* 0x30634: vldr s2, [pc, #488] */
    *(float *)(r0 + (0)) = s3; /* 0x30638: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x3063c: vstr s0, [r0, #4] */
    *(float *)(r0 + (8)) = s11; /* 0x30640: vstr s11, [r0, #8] */
    r4 = r0 + (0x90); /* 0x30644: add.w r4, r0, #0x90 */
    s3 = 0x1.c6982c0000000p-1f; /* 0x30648: vldr s3, [pc, #472] */
    s4 = 0x1.de40c80000000p-3f; /* 0x3064c: vldr s4, [pc, #472] */
    s11 = 0x1.4452a40000000p+0f; /* 0x30650: vldr s11, [pc, #472] */
    *(float *)(r7 + (0)) = s5; /* 0x30654: vstr s5, [r7] */
    *(float *)(r7 + (4)) = s7; /* 0x30658: vstr s7, [r7, #4] */
    r9 = r5 + (0x18); /* 0x3065c: add.w r9, r5, #0x18 */
    s5 = 0x1.27ff660000000p-1f; /* 0x30660: vldr s5, [pc, #460] */
    *(float *)(r12 + (0)) = s6; /* 0x30664: vstr s6, [r12] */
    *(float *)(r12 + (4)) = s0; /* 0x30668: vstr s0, [r12, #4] */
    *(float *)(r12 + (8)) = s8; /* 0x3066c: vstr s8, [r12, #8] */
    *(float *)(r5 + (0)) = s9; /* 0x30670: vstr s9, [r5] */
    *(float *)(r5 + (4)) = s10; /* 0x30674: vstr s10, [r5, #4] */
    *(float *)(r2 + (0)) = s12; /* 0x30678: vstr s12, [r2] */
    *(float *)(r2 + (4)) = s0; /* 0x3067c: vstr s0, [r2, #4] */
    *(float *)(r2 + (8)) = s13; /* 0x30680: vstr s13, [r2, #8] */
    *(float *)(r6 + (0)) = s14; /* 0x30684: vstr s14, [r6] */
    *(float *)(r6 + (4)) = s15; /* 0x30688: vstr s15, [r6, #4] */
    *(float *)(r3 + (0)) = s1; /* 0x3068c: vstr s1, [r3] */
    *(float *)(r3 + (4)) = s16; /* 0x30690: vstr s16, [r3, #4] */
    *(float *)(r3 + (8)) = s17; /* 0x30694: vstr s17, [r3, #8] */
    *(float *)(r8 + (0)) = s18; /* 0x30698: vstr s18, [r8] */
    *(float *)(r8 + (4)) = s2; /* 0x3069c: vstr s2, [r8, #4] */
    *(float *)(r4 + (0)) = s1; /* 0x306a0: vstr s1, [r4] */
    *(float *)(r4 + (4)) = s3; /* 0x306a4: vstr s3, [r4, #4] */
    flags_sub(r0, 0x9c, &n, &z, &c, &v); r0 = r0 - (0x9c); /* 0x306a8: subs r0, #0x9c */
    *(float *)(r4 + (8)) = s4; /* 0x306aa: vstr s4, [r4, #8] */
    *(float *)(r9 + (0)) = s11; /* 0x306ae: vstr s11, [r9] */
    *(float *)(r9 + (4)) = s5; /* 0x306b2: vstr s5, [r9, #4] */
    *(ScalarWord *)(r0 + (12)) = r1; /* 0x306b6: str r1, [r0, #0xc] */
    *(ScalarWord *)(r0 + (16)) = r1; /* 0x306b8: str r1, [r0, #0x10] */
    *(ScalarWord *)(r0 + (20)) = r1; /* 0x306ba: str r1, [r0, #0x14] */
    *(ScalarWord *)(r0 + (24)) = r1; /* 0x306bc: str r1, [r0, #0x18] */
    *(ScalarWord *)(r0 + (28)) = r1; /* 0x306be: str r1, [r0, #0x1c] */
    *(ScalarWord *)(r0 + (32)) = r1; /* 0x306c0: str r1, [r0, #0x20] */
    *(ScalarWord *)(r0 + (48)) = r1; /* 0x306c2: str r1, [r0, #0x30] */
    *(ScalarWord *)(r0 + (52)) = r1; /* 0x306c4: str r1, [r0, #0x34] */
    *(ScalarWord *)(r0 + (56)) = r1; /* 0x306c6: str r1, [r0, #0x38] */
    *(ScalarWord *)(r0 + (60)) = r1; /* 0x306c8: str r1, [r0, #0x3c] */
    *(ScalarWord *)(r0 + (64)) = r1; /* 0x306ca: str r1, [r0, #0x40] */
    *(ScalarWord *)(r0 + (68)) = r1; /* 0x306cc: str r1, [r0, #0x44] */
    *(ScalarWord *)(r0 + (96)) = r1; /* 0x306ce: str r1, [r0, #0x60] */
    *(ScalarWord *)(r0 + (100)) = r1; /* 0x306d0: str r1, [r0, #0x64] */
    *(ScalarWord *)(r0 + (104)) = r1; /* 0x306d2: str r1, [r0, #0x68] */
    *(ScalarWord *)(r0 + (108)) = r1; /* 0x306d4: str r1, [r0, #0x6c] */
    *(ScalarWord *)(r0 + (112)) = r1; /* 0x306d6: str r1, [r0, #0x70] */
    *(ScalarWord *)(r0 + (116)) = r1; /* 0x306d8: str r1, [r0, #0x74] */
    *(ScalarWord *)(r0 + (132)) = r1; /* 0x306da: str.w r1, [r0, #0x84] */
    *(ScalarWord *)(r0 + (136)) = r1; /* 0x306de: str.w r1, [r0, #0x88] */
    *(ScalarWord *)(r0 + (140)) = r1; /* 0x306e2: str.w r1, [r0, #0x8c] */
    *(ScalarWord *)(r0 + (144)) = r1; /* 0x306e6: str.w r1, [r0, #0x90] */
    *(ScalarWord *)(r0 + (148)) = r1; /* 0x306ea: str.w r1, [r0, #0x94] */
    *(ScalarWord *)(r0 + (152)) = r1; /* 0x306ee: str.w r1, [r0, #0x98] */
    *(ScalarWord *)(r0 + (168)) = r1; /* 0x306f2: str.w r1, [r0, #0xa8] */
    *(ScalarWord *)(r0 + (172)) = r1; /* 0x306f6: str.w r1, [r0, #0xac] */
    *(ScalarWord *)(r0 + (176)) = r1; /* 0x306fa: str.w r1, [r0, #0xb0] */
    *(ScalarWord *)(r0 + (180)) = r1; /* 0x306fe: str.w r1, [r0, #0xb4] */
    *(ScalarWord *)(r0 + (184)) = r1; /* 0x30702: str.w r1, [r0, #0xb8] */
    *(ScalarWord *)(r0 + (188)) = r1; /* 0x30706: str.w r1, [r0, #0xbc] */
    *(ScalarWord *)(r0 + (204)) = r1; /* 0x3070a: str.w r1, [r0, #0xcc] */
    *(ScalarWord *)(r0 + (208)) = r1; /* 0x3070e: str.w r1, [r0, #0xd0] */
    *(ScalarWord *)(r0 + (212)) = r1; /* 0x30712: str.w r1, [r0, #0xd4] */
    *(ScalarWord *)(r0 + (216)) = r1; /* 0x30716: str.w r1, [r0, #0xd8] */
    *(ScalarWord *)(r0 + (220)) = r1; /* 0x3071a: str.w r1, [r0, #0xdc] */
    *(ScalarWord *)(r0 + (224)) = r1; /* 0x3071e: str.w r1, [r0, #0xe0] */
    *(ScalarWord *)(r0 + (240)) = r1; /* 0x30722: str.w r1, [r0, #0xf0] */
    *(ScalarWord *)(r0 + (244)) = r1; /* 0x30726: str.w r1, [r0, #0xf4] */
    *(ScalarWord *)(r0 + (248)) = r1; /* 0x3072a: str.w r1, [r0, #0xf8] */
    *(ScalarWord *)(r0 + (252)) = r1; /* 0x3072e: str.w r1, [r0, #0xfc] */
    *(ScalarWord *)(r0 + (256)) = r1; /* 0x30732: str.w r1, [r0, #0x100] */
    *(ScalarWord *)(r0 + (260)) = r1; /* 0x30736: str.w r1, [r0, #0x104] */
    *(ScalarWord *)(r0 + (276)) = r1; /* 0x3073a: str.w r1, [r0, #0x114] */
    *(ScalarWord *)(r0 + (280)) = r1; /* 0x3073e: str.w r1, [r0, #0x118] */
    *(ScalarWord *)(r0 + (284)) = r1; /* 0x30742: str.w r1, [r0, #0x11c] */
    *(ScalarWord *)(r0 + (288)) = r1; /* 0x30746: str.w r1, [r0, #0x120] */
    *(ScalarWord *)(r0 + (292)) = r1; /* 0x3074a: str.w r1, [r0, #0x124] */
    *(ScalarWord *)(r0 + (296)) = r1; /* 0x3074e: str.w r1, [r0, #0x128] */
    *(ScalarWord *)(r0 + (312)) = r1; /* 0x30752: str.w r1, [r0, #0x138] */
    *(ScalarWord *)(r0 + (316)) = r1; /* 0x30756: str.w r1, [r0, #0x13c] */
    *(ScalarWord *)(r0 + (320)) = r1; /* 0x3075a: str.w r1, [r0, #0x140] */
    *(ScalarWord *)(r0 + (324)) = r1; /* 0x3075e: str.w r1, [r0, #0x144] */
    *(ScalarWord *)(r0 + (328)) = r1; /* 0x30762: str.w r1, [r0, #0x148] */
    *(ScalarWord *)(r0 + (332)) = r1; /* 0x30766: str.w r1, [r0, #0x14c] */
    r1 = 0xa0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x3076a: movs r1, #0xa0 */
    r0 = r0 + (0x150); /* 0x3076c: add.w r0, r0, #0x150 */
    memset((void *)r0, 0, r1); return; /* 0x30778: b.w 0x3012c <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x12c> */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    uintptr_t lr = 0, r0 = (uintptr_t)data, r1 = count, r10 = 0, r11 = 0, r12 = 0, r2 = (uintptr_t)knob, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    flags_sub(r1, 0x0, &n, &z, &c, &v); r9 = r1 - (0x0); /* 0x30838: subs.w r9, r1, #0x0 */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x30840: ldrh r1, [r2] */
    r0 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30842: ldr r0, [pc, #0x3f8] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x30844: ldr r4, [pc, #0x3f8] */
    r7 = 0x0; /* 0x30846: mov.w r7, #0x0 */
    s0 = from_bits(r1); /* 0x3084a: vmov s0, r1 */
    s1 = *(float *)(r0 + (0)); /* 0x3084e: vldr s1, [r0] */
    r10 = (uintptr_t)on; /* 0x30852: ldr.w r10, [sp, #0x78] */
    s0 = (float)to_bits(s0); /* 0x30856: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x3085a: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (0)) = s0; /* 0x3085e: vstr s0, [r4] */
    r1 = *(uint16_t *)(r2 + (2)); /* 0x30862: ldrh r1, [r2, #0x2] */
    s0 = from_bits(r1); /* 0x30864: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x30868: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x3086c: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (8)) = s0; /* 0x30870: vstr s0, [r4, #8] */
    r1 = *(uint16_t *)(r2 + (4)); /* 0x30874: ldrh r1, [r2, #0x4] */
    s0 = from_bits(r1); /* 0x30876: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x3087a: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x3087e: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (16)) = s0; /* 0x30882: vstr s0, [r4, #16] */
    if (z || n != v) { return; } /* 0x3088e: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s22 = -2.000000e+00f; /* 0x30892: vmov.f32 s22, #-2.000000e+00 */
    s23 = 0x1.0539760000000p+0f; /* 0x30896: vldr s23, [pc, #940] */
    s20 = 0x1.7384ee0000000p-9f; /* 0x3089a: vldr s20, [pc, #940] */
    s24 = 0x1.7c1cba0000000p-9f; /* 0x3089e: vldr s24, [pc, #940] */
    s25 = 0x1.12f98c0000000p-13f; /* 0x308a2: vldr s25, [pc, #940] */
    r5 = (uintptr_t)((uint8_t *)state + 172); /* 0x308a6: ldr r5, [pc, #0x3ac] */
    s19 = 2.000000e+00f; /* 0x308a8: vmov.f32 s19, #2.000000e+00 */
    s21 = 2.500000e-01f; /* 0x308ac: vmov.f32 s21, #2.500000e-01 */
    s17 = 1.000000e+00f; /* 0x308b0: vmov.f32 s17, #1.000000e+00 */
    r6 = r5 + (0xc); /* 0x308b4: add.w r6, r5, #0xc */
    s18 = -0x1.99999a0000000p-5f; /* 0x308b8: vldr s18, [pc, #924] */
L308bc:
    r0 = *(uint8_t *)(r10 + (0)); /* 0x308bc: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x308c0: cmp r0, #0x0 */
    if (z) { goto L30f96; } /* 0x308c2: beq.w 0x30f96 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0xf96> */
    s0 = *(float *)(r4 + (12)); /* 0x308c6: vldr s0, [r4, #12] */
    s2 = *(float *)(r4 + (8)); /* 0x308ca: vldr s2, [r4, #8] */
    fn = s0 < s2; fz = s0 == s2; fv = (s0 != s0) || (s2 != s2); fc = s0 >= s2 || fv; /* 0x308ce: vcmp.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x308d2: vmrs APSR_nzcv, fpscr */
    if (z) { goto L30904; } /* 0x308d6: beq 0x30904 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x904> */
    fn = s2 < s0; fz = s2 == s0; fv = (s2 != s2) || (s0 != s0); fc = s2 >= s0 || fv; /* 0x308d8: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x308dc: vmrs APSR_nzcv, fpscr */
    s1 = 0x1.0624de0000000p-11f; /* 0x308e0: vldr s1, [pc, #888] */
    if (z || n != v) { goto L308f6; } /* 0x308e4: ble 0x308f6 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x8f6> */
    s0 = (s0 + s1); /* 0x308e6: vadd.f32 s0, s0, s1 */
    fn = s0 < s2; fz = s0 == s2; fv = (s0 != s0) || (s2 != s2); fc = s0 >= s2 || fv; /* 0x308ea: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x308ee: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30908; } /* 0x308f2: ble 0x30908 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x908> */
    goto L30904; /* 0x308f4: b 0x30904 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x904> */
L308f6:
    s0 = (s0 - s1); /* 0x308f6: vsub.f32 s0, s0, s1 */
    fn = s0 < s2; fz = s0 == s2; fv = (s0 != s0) || (s2 != s2); fc = s0 >= s2 || fv; /* 0x308fa: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x308fe: vmrs APSR_nzcv, fpscr */
    if (c) { goto L30908; } /* 0x30902: bhs 0x30908 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x908> */
L30904:
    s0 = s2; /* 0x30904: vmov.f32 s0, s2 */
L30908:
    *(float *)(r4 + (12)) = s0; /* 0x30908: vstr s0, [r4, #12] */
    s1 = *(float *)(r4 + (20)); /* 0x3090c: vldr s1, [r4, #20] */
    s3 = *(float *)(r4 + (16)); /* 0x30910: vldr s3, [r4, #16] */
    fn = s1 < s3; fz = s1 == s3; fv = (s1 != s1) || (s3 != s3); fc = s1 >= s3 || fv; /* 0x30914: vcmp.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30918: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3094a; } /* 0x3091c: beq 0x3094a <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x94a> */
    fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; /* 0x3091e: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30922: vmrs APSR_nzcv, fpscr */
    s4 = 0x1.0624de0000000p-11f; /* 0x30926: vldr s4, [pc, #820] */
    if (z || n != v) { goto L3093c; } /* 0x3092a: ble 0x3093c <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x93c> */
    s1 = (s1 + s4); /* 0x3092c: vadd.f32 s1, s1, s4 */
    fn = s1 < s3; fz = s1 == s3; fv = (s1 != s1) || (s3 != s3); fc = s1 >= s3 || fv; /* 0x30930: vcmpe.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30934: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3094e; } /* 0x30938: ble 0x3094e <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x94e> */
    goto L3094a; /* 0x3093a: b 0x3094a <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x94a> */
L3093c:
    s1 = (s1 - s4); /* 0x3093c: vsub.f32 s1, s1, s4 */
    fn = s1 < s3; fz = s1 == s3; fv = (s1 != s1) || (s3 != s3); fc = s1 >= s3 || fv; /* 0x30940: vcmpe.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30944: vmrs APSR_nzcv, fpscr */
    if (c) { goto L3094e; } /* 0x30948: bhs 0x3094e <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x94e> */
L3094a:
    s1 = s3; /* 0x3094a: vmov.f32 s1, s3 */
L3094e:
    *(float *)(r4 + (20)) = s1; /* 0x3094e: vstr s1, [r4, #20] */
    s1 = *(float *)(r4 + (4)); /* 0x30952: vldr s1, [r4, #4] */
    s3 = *(float *)(r4 + (0)); /* 0x30956: vldr s3, [r4] */
    fn = s1 < s3; fz = s1 == s3; fv = (s1 != s1) || (s3 != s3); fc = s1 >= s3 || fv; /* 0x3095a: vcmp.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3095e: vmrs APSR_nzcv, fpscr */
    if (z) { fn = s0 < s2; fz = s0 == s2; fv = (s0 != s0) || (s2 != s2); fc = s0 >= s2 || fv; } /* 0x30964: vcmpeq.f32 s0, s2 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x30968: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L30a24; } /* 0x3096c: beq 0x30a24 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0xa24> */
    fn = s1 < s3; fz = s1 == s3; fv = (s1 != s1) || (s3 != s3); fc = s1 >= s3 || fv; /* 0x3096e: vcmp.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30972: vmrs APSR_nzcv, fpscr */
    if (z) { goto L309a4; } /* 0x30976: beq 0x309a4 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x9a4> */
    fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; /* 0x30978: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3097c: vmrs APSR_nzcv, fpscr */
    s2 = 0x1.0624de0000000p-11f; /* 0x30980: vldr s2, [pc, #728] */
    if (z || n != v) { goto L30996; } /* 0x30984: ble 0x30996 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x996> */
    s1 = (s1 + s2); /* 0x30986: vadd.f32 s1, s1, s2 */
    fn = s1 < s3; fz = s1 == s3; fv = (s1 != s1) || (s3 != s3); fc = s1 >= s3 || fv; /* 0x3098a: vcmpe.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3098e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L309a8; } /* 0x30992: ble 0x309a8 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x9a8> */
    goto L309a4; /* 0x30994: b 0x309a4 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x9a4> */
L30996:
    s1 = (s1 - s2); /* 0x30996: vsub.f32 s1, s1, s2 */
    fn = s1 < s3; fz = s1 == s3; fv = (s1 != s1) || (s3 != s3); fc = s1 >= s3 || fv; /* 0x3099a: vcmpe.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3099e: vmrs APSR_nzcv, fpscr */
    if (c) { goto L309a8; } /* 0x309a2: bhs 0x309a8 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x9a8> */
L309a4:
    s1 = s3; /* 0x309a4: vmov.f32 s1, s3 */
L309a8:
    *(float *)(r4 + (4)) = s1; /* 0x309a8: vstr s1, [r4, #4] */
    s2 = 0x1.f58d0e0000000p-1f; /* 0x309ac: vldr s2, [pc, #688] */
    s9 = 0x1.2937280000000p-9f; /* 0x309b0: vldr s9, [pc, #688] */
    s5 = (s0 * s1); /* 0x309b4: vmul.f32 s5, s0, s1 */
    s4 = 0x1.6aed220000000p-9f; /* 0x309b8: vldr s4, [pc, #684] */
    s3 = (s0 * s23); /* 0x309bc: vmul.f32 s3, s0, s23 */
    s2 = (s0 * s2); /* 0x309c0: vmul.f32 s2, s0, s2 */
    s8 = (s0 * s22); /* 0x309c4: vmul.f32 s8, s0, s22 */
    s7 = (s0 * s19); /* 0x309c8: vmul.f32 s7, s0, s19 */
    s3 = s3 + (s1 * s20); /* 0x309cc: vmla.f32 s3, s1, s20 */
    s6 = (s1 * s9); /* 0x309d0: vmul.f32 s6, s1, s9 */
    s5 = s5 - (s1 * s9); /* 0x309d4: vmls.f32 s5, s1, s9 */
    s2 = s2 - (s1 * s20); /* 0x309d8: vmls.f32 s2, s1, s20 */
    s9 = (s8 * s1); /* 0x309dc: vmul.f32 s9, s8, s1 */
    s8 = (s7 * s0); /* 0x309e0: vmul.f32 s8, s7, s0 */
    s3 = s3 + (s0 * s1); /* 0x309e4: vmla.f32 s3, s0, s1 */
    s6 = s6 + (s0 * s1); /* 0x309e8: vmla.f32 s6, s0, s1 */
    s8 = s8 - (s7 * s1); /* 0x309ec: vmls.f32 s8, s7, s1 */
    s2 = s2 + (s0 * s1); /* 0x309f0: vmla.f32 s2, s0, s1 */
    s3 = s3 - (s0 * s0); /* 0x309f4: vmls.f32 s3, s0, s0 */
    *(float *)(r5 + (0)) = s6; /* 0x309f8: vstr s6, [r5] */
    *(float *)(r5 + (4)) = s9; /* 0x309fc: vstr s9, [r5, #4] */
    s8 = s8 - (s0 * s19); /* 0x30a00: vmls.f32 s8, s0, s19 */
    s2 = s2 - (s0 * s0); /* 0x30a04: vmls.f32 s2, s0, s0 */
    *(float *)(r5 + (8)) = s5; /* 0x30a08: vstr s5, [r5, #8] */
    s1 = (s3 + s24); /* 0x30a0c: vadd.f32 s1, s3, s24 */
    s0 = (s8 + s25); /* 0x30a10: vadd.f32 s0, s8, s25 */
    s2 = (s2 - s4); /* 0x30a14: vsub.f32 s2, s2, s4 */
    *(float *)(r6 + (0)) = s1; /* 0x30a18: vstr s1, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x30a1c: vstr s0, [r6, #4] */
    *(float *)(r6 + (8)) = s2; /* 0x30a20: vstr s2, [r6, #8] */
L30a24:
    r0 = (uintptr_t)data; /* 0x30a24: ldr r0, [sp, #0x40] */
    s3 = 5.000000e+00f; /* 0x30a26: vmov.f32 s3, #5.000000e+00 */
    r8 = r0 + ((r7 << 2)); /* 0x30a2a: add.w r8, r0, r7, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 160); /* 0x30a2e: ldr r0, [pc, #0x23c] */
    s0 = *(float *)(r8 + (0)); /* 0x30a30: vldr s0, [r8] */
    lr = r0 - (0x30); /* 0x30a34: sub.w lr, r0, #0x30 */
    r1 = r0 + (0x24); /* 0x30a38: add.w r1, r0, #0x24 */
    s1 = (s0 * s21); /* 0x30a3c: vmul.f32 s1, s0, s21 */
    r2 = r0 + (0x30); /* 0x30a40: add.w r2, r0, #0x30 */
    r3 = r0 + (0x48); /* 0x30a44: add.w r3, r0, #0x48 */
    *(float *)(lr + (0)) = s1; /* 0x30a48: vstr s1, [lr] */
    lr = r0 - (0x3c); /* 0x30a4c: sub.w lr, r0, #0x3c */
    r11 = r0 + (0x3c); /* 0x30a50: add.w r11, r0, #0x3c */
    s0 = *(float *)(lr + (0)); /* 0x30a54: vldr s0, [lr] */
    s10 = *(float *)(lr + (4)); /* 0x30a58: vldr s10, [lr, #4] */
    lr = r0 - (0x30); /* 0x30a5c: sub.w lr, r0, #0x30 */
    s0 = (s1 * s0); /* 0x30a60: vmul.f32 s0, s1, s0 */
    s5 = *(float *)(lr + (8)); /* 0x30a64: vldr s5, [lr, #8] */
    lr = r0 - (0x3c); /* 0x30a68: sub.w lr, r0, #0x3c */
    r12 = r0 + (0x54); /* 0x30a6c: add.w r12, r0, #0x54 */
    s9 = *(float *)(lr + (8)); /* 0x30a70: vldr s9, [lr, #8] */
    lr = (uintptr_t)((uint8_t *)state + 36); /* 0x30a74: ldr.w lr, [pc, #0x1f8] */
    s8 = *(float *)(lr + (0)); /* 0x30a78: vldr s8, [lr] */
    lr = r0 - (0x24); /* 0x30a7c: sub.w lr, r0, #0x24 */
    s6 = *(float *)(lr + (8)); /* 0x30a80: vldr s6, [lr, #8] */
    lr = (uintptr_t)((uint8_t *)state + 36); /* 0x30a84: ldr.w lr, [pc, #0x1e8] */
    s7 = *(float *)(lr + (4)); /* 0x30a88: vldr s7, [lr, #4] */
    s4 = 0x1.3333340000000p-1f; /* 0x30a8c: vldr s4, [pc, #484] */
    lr = r0 - (0x30); /* 0x30a90: sub.w lr, r0, #0x30 */
    s2 = *(float *)(lr + (4)); /* 0x30a94: vldr s2, [lr, #4] */
    lr = r0 - (0x24); /* 0x30a98: sub.w lr, r0, #0x24 */
    s0 = s0 + (s2 * s10); /* 0x30a9c: vmla.f32 s0, s2, s10 */
    s0 = s0 + (s5 * s9); /* 0x30aa0: vmla.f32 s0, s5, s9 */
    s5 = *(float *)(lr + (4)); /* 0x30aa4: vldr s5, [lr, #4] */
    s0 = s0 - (s5 * s8); /* 0x30aa8: vmls.f32 s0, s5, s8 */
    s0 = s0 - (s6 * s7); /* 0x30aac: vmls.f32 s0, s6, s7 */
    *(float *)(lr + (0)) = s0; /* 0x30ab0: vstr s0, [lr] */
    lr = r0 - (0x30); /* 0x30ab4: sub.w lr, r0, #0x30 */
    *(float *)(lr + (8)) = s2; /* 0x30ab8: vstr s2, [lr, #8] */
    *(float *)(lr + (4)) = s1; /* 0x30abc: vstr s1, [lr, #4] */
    lr = r0 - (0x24); /* 0x30ac0: sub.w lr, r0, #0x24 */
    *(float *)(lr + (8)) = s5; /* 0x30ac4: vstr s5, [lr, #8] */
    *(float *)(lr + (4)) = s0; /* 0x30ac8: vstr s0, [lr, #4] */
    lr = r0 - (0xc); /* 0x30acc: sub.w lr, r0, #0xc */
    *(float *)(lr + (0)) = s0; /* 0x30ad0: vstr s0, [lr] */
    lr = r0 - (0x18); /* 0x30ad4: sub.w lr, r0, #0x18 */
    s6 = *(float *)(r0 + (8)); /* 0x30ad8: vldr s6, [r0, #8] */
    s1 = *(float *)(lr + (0)); /* 0x30adc: vldr s1, [lr] */
    s10 = *(float *)(lr + (4)); /* 0x30ae0: vldr s10, [lr, #4] */
    lr = r0 - (0xc); /* 0x30ae4: sub.w lr, r0, #0xc */
    s1 = (s0 * s1); /* 0x30ae8: vmul.f32 s1, s0, s1 */
    s2 = *(float *)(lr + (8)); /* 0x30aec: vldr s2, [lr, #8] */
    lr = r0 - (0x18); /* 0x30af0: sub.w lr, r0, #0x18 */
    s9 = *(float *)(lr + (8)); /* 0x30af4: vldr s9, [lr, #8] */
    lr = (uintptr_t)((uint8_t *)state + 44); /* 0x30af8: ldr.w lr, [pc, #0x17c] */
    s8 = *(float *)(lr + (0)); /* 0x30afc: vldr s8, [lr] */
    s7 = *(float *)(lr + (4)); /* 0x30b00: vldr s7, [lr, #4] */
    lr = r0 - (0xc); /* 0x30b04: sub.w lr, r0, #0xc */
    s5 = *(float *)(lr + (4)); /* 0x30b08: vldr s5, [lr, #4] */
    s1 = s1 + (s5 * s10); /* 0x30b0c: vmla.f32 s1, s5, s10 */
    s1 = s1 + (s2 * s9); /* 0x30b10: vmla.f32 s1, s2, s9 */
    s2 = *(float *)(r0 + (4)); /* 0x30b14: vldr s2, [r0, #4] */
    s1 = s1 - (s2 * s8); /* 0x30b18: vmls.f32 s1, s2, s8 */
    s1 = s1 - (s6 * s7); /* 0x30b1c: vmls.f32 s1, s6, s7 */
    *(float *)(r0 + (0)) = s1; /* 0x30b20: vstr s1, [r0] */
    *(float *)(lr + (8)) = s5; /* 0x30b24: vstr s5, [lr, #8] */
    *(float *)(lr + (4)) = s0; /* 0x30b28: vstr s0, [lr, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x30b2c: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x30b30: vstr s1, [r0, #4] */
    *(float *)(r1 + (0)) = s1; /* 0x30b34: vstr s1, [r1] */
    s0 = *(float *)(r5 + (0)); /* 0x30b38: vldr s0, [r5] */
    s12 = *(float *)(r5 + (4)); /* 0x30b3c: vldr s12, [r5, #4] */
    s5 = *(float *)(r1 + (4)); /* 0x30b40: vldr s5, [r1, #4] */
    s11 = *(float *)(r5 + (8)); /* 0x30b44: vldr s11, [r5, #8] */
    s10 = *(float *)(r1 + (8)); /* 0x30b48: vldr s10, [r1, #8] */
    s0 = (s1 * s0); /* 0x30b4c: vmul.f32 s0, s1, s0 */
    s9 = *(float *)(r6 + (4)); /* 0x30b50: vldr s9, [r6, #4] */
    s6 = *(float *)(r2 + (4)); /* 0x30b54: vldr s6, [r2, #4] */
    s2 = *(float *)(r2 + (8)); /* 0x30b58: vldr s2, [r2, #8] */
    s0 = s0 + (s5 * s12); /* 0x30b5c: vmla.f32 s0, s5, s12 */
    s8 = *(float *)(r6 + (8)); /* 0x30b60: vldr s8, [r6, #8] */
    s7 = *(float *)(r6 + (0)); /* 0x30b64: vldr s7, [r6] */
    r0 = (uintptr_t)((uint8_t *)state + 52); /* 0x30b68: ldr r0, [pc, #0x110] */
    s0 = s0 + (s10 * s11); /* 0x30b6a: vmla.f32 s0, s10, s11 */
    s0 = s0 - (s6 * s9); /* 0x30b6e: vmls.f32 s0, s6, s9 */
    s0 = s0 - (s2 * s8); /* 0x30b72: vmls.f32 s0, s2, s8 */
    s2 = (s0 / s7); /* 0x30b76: vdiv.f32 s2, s0, s7 */
    *(float *)(r2 + (0)) = s2; /* 0x30b7a: vstr s2, [r2] */
    *(float *)(r1 + (8)) = s5; /* 0x30b7e: vstr s5, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x30b82: vstr s1, [r1, #4] */
    *(float *)(r2 + (8)) = s6; /* 0x30b86: vstr s6, [r2, #8] */
    *(float *)(r2 + (4)) = s2; /* 0x30b8a: vstr s2, [r2, #4] */
    *(float *)(r3 + (0)) = s2; /* 0x30b8e: vstr s2, [r3] */
    s0 = *(float *)(r11 + (0)); /* 0x30b92: vldr s0, [r11] */
    s11 = *(float *)(r11 + (4)); /* 0x30b96: vldr s11, [r11, #4] */
    s5 = *(float *)(r3 + (4)); /* 0x30b9a: vldr s5, [r3, #4] */
    s0 = (s2 * s0); /* 0x30b9e: vmul.f32 s0, s2, s0 */
    s10 = *(float *)(r11 + (8)); /* 0x30ba2: vldr s10, [r11, #8] */
    s9 = *(float *)(r3 + (8)); /* 0x30ba6: vldr s9, [r3, #8] */
    s8 = *(float *)(r0 + (0)); /* 0x30baa: vldr s8, [r0] */
    s0 = s0 + (s5 * s11); /* 0x30bae: vmla.f32 s0, s5, s11 */
    s1 = *(float *)(r12 + (4)); /* 0x30bb2: vldr s1, [r12, #4] */
    s7 = *(float *)(r0 + (4)); /* 0x30bb6: vldr s7, [r0, #4] */
    s6 = *(float *)(r12 + (8)); /* 0x30bba: vldr s6, [r12, #8] */
    s0 = s0 + (s9 * s10); /* 0x30bbe: vmla.f32 s0, s9, s10 */
    s0 = s0 - (s1 * s8); /* 0x30bc2: vmls.f32 s0, s1, s8 */
    s0 = s0 - (s6 * s7); /* 0x30bc6: vmls.f32 s0, s6, s7 */
    *(float *)(r12 + (0)) = s0; /* 0x30bca: vstr s0, [r12] */
    *(float *)(r3 + (8)) = s5; /* 0x30bce: vstr s5, [r3, #8] */
    *(float *)(r3 + (4)) = s2; /* 0x30bd2: vstr s2, [r3, #4] */
    *(float *)(r12 + (8)) = s1; /* 0x30bd6: vstr s1, [r12, #8] */
    *(float *)(r12 + (4)) = s0; /* 0x30bda: vstr s0, [r12, #4] */
    s1 = (s0 * s3); /* 0x30bde: vmul.f32 s1, s0, s3 */
    s0 = *(float *)(r4 + (4)); /* 0x30be2: vldr s0, [r4, #4] */
    s2 = 3.000000e+00f; /* 0x30be6: vmov.f32 s2, #3.000000e+00 */
    s1 = (s1 * s0); /* 0x30bea: vmul.f32 s1, s1, s0 */
    s0 = (s1 * s0); /* 0x30bee: vmul.f32 s0, s1, s0 */
    s1 = (s0 * s4); /* 0x30bf2: vmul.f32 s1, s0, s4 */
    *(float *)(r4 + (32)) = s1; /* 0x30bf6: vstr s1, [r4, #32] */
    s0 = *(float *)(r4 + (28)); /* 0x30bfa: vldr s0, [r4, #28] */
    s16 = 0x0.0p+0f; /* 0x30bfe: vldr s16, [pc, #128] */
    s30 = 0x1.99999a0000000p-5f; /* 0x30c02: vldr s30, [pc, #128] */
    s3 = (s1 - s0); /* 0x30c06: vsub.f32 s3, s1, s0 */
    s31 = 0x1.9000000000000p+5f; /* 0x30c0a: vldr s31, [pc, #124] */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x30c0e: vcmpe.f32 s0, #0 */
    s1 = (s3 / s2); /* 0x30c12: vdiv.f32 s1, s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30c16: vmrs APSR_nzcv, fpscr */
    s29 = s0; /* 0x30c1a: vmov.f32 s29, s0 */
    s26 = s0; /* 0x30c1e: vmov.f32 s26, s0 */
    s29 = s29 + (s1 * s19); /* 0x30c22: vmla.f32 s29, s1, s19 */
    s26 = s26 + (s1 * s2); /* 0x30c26: vmla.f32 s26, s1, s2 */
    s28 = (s0 + s1); /* 0x30c2a: vadd.f32 s28, s0, s1 */
    if (z || n != v) { goto L30c9e; } /* 0x30c2e: ble 0x30c9e <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0xc9e> */
    s1 = -0x1.9000000000000p+5f; /* 0x30c30: vldr s1, [pc, #88] */
    s0 = (s0 * s1); /* 0x30c34: vmul.f32 s0, s0, s1 */
    goto L30c90; /* 0x30c38: b 0x30c90 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0xc90> */
L30c90:
    s0 = stock_exp(s0); /* 0x30c90: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x30c94: vsub.f32 s0, s17, s0 */
    s27 = (s0 * s30); /* 0x30c98: vmul.f32 s27, s0, s30 */
    goto L30cae; /* 0x30c9c: b 0x30cae <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0xcae> */
L30c9e:
    s0 = (s0 * s31); /* 0x30c9e: vmul.f32 s0, s0, s31 */
    s0 = stock_exp(s0); /* 0x30ca2: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x30ca6: vsub.f32 s0, s17, s0 */
    s27 = (s0 * s18); /* 0x30caa: vmul.f32 s27, s0, s18 */
L30cae:
    fn = s28 < 0.0f; fz = s28 == 0.0f; fv = (s28 != s28) || (0.0f != 0.0f); fc = s28 >= 0.0f || fv; /* 0x30cae: vcmpe.f32 s28, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30cb2: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30cce; } /* 0x30cb6: ble 0x30cce <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0xcce> */
    s0 = -0x1.9000000000000p+5f; /* 0x30cb8: vldr s0, [pc, #-48] */
    s0 = (s28 * s0); /* 0x30cbc: vmul.f32 s0, s28, s0 */
    s0 = stock_exp(s0); /* 0x30cc0: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x30cc4: vsub.f32 s0, s17, s0 */
    s28 = (s0 * s30); /* 0x30cc8: vmul.f32 s28, s0, s30 */
    goto L30cde; /* 0x30ccc: b 0x30cde <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0xcde> */
L30cce:
    s0 = (s28 * s31); /* 0x30cce: vmul.f32 s0, s28, s31 */
    s0 = stock_exp(s0); /* 0x30cd2: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x30cd6: vsub.f32 s0, s17, s0 */
    s28 = (s0 * s18); /* 0x30cda: vmul.f32 s28, s0, s18 */
L30cde:
    fn = s29 < 0.0f; fz = s29 == 0.0f; fv = (s29 != s29) || (0.0f != 0.0f); fc = s29 >= 0.0f || fv; /* 0x30cde: vcmpe.f32 s29, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30ce2: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30cfe; } /* 0x30ce6: ble 0x30cfe <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0xcfe> */
    s0 = -0x1.9000000000000p+5f; /* 0x30ce8: vldr s0, [pc, #-96] */
    s0 = (s29 * s0); /* 0x30cec: vmul.f32 s0, s29, s0 */
    s0 = stock_exp(s0); /* 0x30cf0: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x30cf4: vsub.f32 s0, s17, s0 */
    s29 = (s0 * s30); /* 0x30cf8: vmul.f32 s29, s0, s30 */
    goto L30d0e; /* 0x30cfc: b 0x30d0e <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0xd0e> */
L30cfe:
    s0 = (s29 * s31); /* 0x30cfe: vmul.f32 s0, s29, s31 */
    s0 = stock_exp(s0); /* 0x30d02: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x30d06: vsub.f32 s0, s17, s0 */
    s29 = (s0 * s18); /* 0x30d0a: vmul.f32 s29, s0, s18 */
L30d0e:
    fn = s26 < 0.0f; fz = s26 == 0.0f; fv = (s26 != s26) || (0.0f != 0.0f); fc = s26 >= 0.0f || fv; /* 0x30d0e: vcmpe.f32 s26, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30d12: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30d2e; } /* 0x30d16: ble 0x30d2e <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0xd2e> */
    s0 = -0x1.9000000000000p+5f; /* 0x30d18: vldr s0, [pc, #-144] */
    s0 = (s26 * s0); /* 0x30d1c: vmul.f32 s0, s26, s0 */
    s0 = stock_exp(s0); /* 0x30d20: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x30d24: vsub.f32 s0, s17, s0 */
    s26 = (s0 * s30); /* 0x30d28: vmul.f32 s26, s0, s30 */
    goto L30d3e; /* 0x30d2c: b 0x30d3e <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0xd3e> */
L30d2e:
    s0 = (s26 * s31); /* 0x30d2e: vmul.f32 s0, s26, s31 */
    s0 = stock_exp(s0); /* 0x30d32: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x30d36: vsub.f32 s0, s17, s0 */
    s26 = (s0 * s18); /* 0x30d3a: vmul.f32 s26, s0, s18 */
L30d3e:
    r1 = (uintptr_t)((uint8_t *)state + 436); /* 0x30d3e: ldr r1, [pc, #0x268] */
    r2 = 0x90; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x30d40: movs r2, #0x90 */
    r11 = r1; /* 0x30d42: mov r11, r1 */
    r0 = r11 + (0x10); /* 0x30d44: add.w r0, r11, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x30d48: bl 0x300b2 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0xb2> */
    *(float *)(r11 + (12)) = s27; /* 0x30d4c: vstr s27, [r11, #12] */
    *(float *)(r11 + (8)) = s28; /* 0x30d50: vstr s28, [r11, #8] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 4); /* 0x30d54: ldr r3, [pc, #0x254] */
    r0 = 0x27; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x30d56: movs r0, #0x27 */
    *(float *)(r11 + (4)) = s29; /* 0x30d58: vstr s29, [r11, #4] */
    *(float *)(r11 + (0)) = s26; /* 0x30d5c: vstr s26, [r11] */
L30d60:
    r1 = r3 + ((r0 << 2)); /* 0x30d60: add.w r1, r3, r0, lsl #2 */
    r2 = r11 + ((r0 << 2)); /* 0x30d64: add.w r2, r11, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x30d68: vldr s2, [r1] */
    s3 = *(float *)(r2 + (0)); /* 0x30d6c: vldr s3, [r2] */
    s0 = *(float *)(r1 + (-4)); /* 0x30d70: vldr s0, [r1, #-4] */
    s1 = *(float *)(r2 + (-4)); /* 0x30d74: vldr s1, [r2, #-4] */
    s16 = s16 + (s2 * s3); /* 0x30d78: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x30d7c: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x30d7e: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x30d82: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L30d60; } /* 0x30d86: bgt 0x30d60 <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0xd60> */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x30d88: ldr r0, [pc, #0x224] */
    s0 = *(float *)(r4 + (32)); /* 0x30d8a: vldr s0, [r4, #32] */
    r3 = (uintptr_t)((uint8_t *)state + 304); /* 0x30d8e: ldr r3, [pc, #0x230] */
    *(float *)(r0 + (28)) = s0; /* 0x30d90: vstr s0, [r0, #28] */
    r0 = (uintptr_t)((uint8_t *)state + 268); /* 0x30d94: ldr r0, [pc, #0x21c] */
    r1 = r3 - (0xc); /* 0x30d96: sub.w r1, r3, #0xc */
    r2 = (uintptr_t)((uint8_t *)state + 68); /* 0x30d9a: ldr r2, [pc, #0x228] */
    *(float *)(r0 + (0)) = s16; /* 0x30d9c: vstr s16, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x30da0: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x30da2: vldr s0, [r0] */
    s1 = *(float *)(r0 + (4)); /* 0x30da6: vldr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x30daa: adds r0, #0xc */
    s0 = (s16 * s0); /* 0x30dac: vmul.f32 s0, s16, s0 */
    s2 = *(float *)(r0 + (4)); /* 0x30db0: vldr s2, [r0, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x30db4: vldr s3, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x30db8: subs r0, #0xc */
    s0 = s0 + (s2 * s1); /* 0x30dba: vmla.f32 s0, s2, s1 */
    s4 = *(float *)(r0 + (8)); /* 0x30dbe: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 60); /* 0x30dc2: ldr r0, [pc, #0x1f4] */
    s5 = *(float *)(r0 + (0)); /* 0x30dc4: vldr s5, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 280); /* 0x30dc8: ldr r0, [pc, #0x1f0] */
    s0 = s0 + (s3 * s4); /* 0x30dca: vmla.f32 s0, s3, s4 */
    s1 = *(float *)(r0 + (4)); /* 0x30dce: vldr s1, [r0, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x30dd2: vldr s3, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 60); /* 0x30dd6: ldr r0, [pc, #0x1e0] */
    s0 = s0 - (s1 * s5); /* 0x30dd8: vmls.f32 s0, s1, s5 */
    s4 = *(float *)(r0 + (4)); /* 0x30ddc: vldr s4, [r0, #4] */
    r0 = r1 - (0xc); /* 0x30de0: sub.w r0, r1, #0xc */
    s0 = s0 - (s3 * s4); /* 0x30de4: vmls.f32 s0, s3, s4 */
    *(float *)(r0 + (0)) = s0; /* 0x30de8: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x30dec: subs r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x30dee: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s16; /* 0x30df2: vstr s16, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x30df6: adds r0, #0xc */
    *(float *)(r0 + (8)) = s1; /* 0x30df8: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x30dfc: vstr s0, [r0, #4] */
    *(float *)(r3 + (0)) = s0; /* 0x30e00: vstr s0, [r3] */
    s1 = *(float *)(r1 + (0)); /* 0x30e04: vldr s1, [r1] */
    s2 = *(float *)(r1 + (4)); /* 0x30e08: vldr s2, [r1, #4] */
    s3 = *(float *)(r3 + (4)); /* 0x30e0c: vldr s3, [r3, #4] */
    s1 = (s0 * s1); /* 0x30e10: vmul.f32 s1, s0, s1 */
    s5 = *(float *)(r1 + (8)); /* 0x30e14: vldr s5, [r1, #8] */
    s4 = *(float *)(r3 + (8)); /* 0x30e18: vldr s4, [r3, #8] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x30e1c: adds r0, #0x24 */
    s1 = s1 + (s3 * s2); /* 0x30e1e: vmla.f32 s1, s3, s2 */
    s6 = *(float *)(r2 + (0)); /* 0x30e22: vldr s6, [r2] */
    s2 = *(float *)(r0 + (4)); /* 0x30e26: vldr s2, [r0, #4] */
    r1 = r0 + (0xc); /* 0x30e2a: add.w r1, r0, #0xc */
    s1 = s1 + (s4 * s5); /* 0x30e2e: vmla.f32 s1, s4, s5 */
    s5 = *(float *)(r2 + (4)); /* 0x30e32: vldr s5, [r2, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x30e36: vldr s4, [r0, #8] */
    r2 = r0 + (0x18); /* 0x30e3a: add.w r2, r0, #0x18 */
    s1 = s1 - (s2 * s6); /* 0x30e3e: vmls.f32 s1, s2, s6 */
    s1 = s1 - (s4 * s5); /* 0x30e42: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x30e46: vstr s1, [r0] */
    *(float *)(r3 + (8)) = s3; /* 0x30e4a: vstr s3, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x30e4e: vstr s0, [r3, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x30e52: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x30e56: vstr s1, [r0, #4] */
    *(float *)(r2 + (0)) = s1; /* 0x30e5a: vstr s1, [r2] */
    s0 = *(float *)(r1 + (0)); /* 0x30e5e: vldr s0, [r1] */
    s3 = *(float *)(r1 + (4)); /* 0x30e62: vldr s3, [r1, #4] */
    s2 = *(float *)(r2 + (4)); /* 0x30e66: vldr s2, [r2, #4] */
    s0 = (s1 * s0); /* 0x30e6a: vmul.f32 s0, s1, s0 */
    s5 = *(float *)(r1 + (8)); /* 0x30e6e: vldr s5, [r1, #8] */
    s4 = *(float *)(r2 + (8)); /* 0x30e72: vldr s4, [r2, #8] */
    r3 = r0 + (0x24); /* 0x30e76: add.w r3, r0, #0x24 */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x30e7a: ldr r0, [pc, #0x14c] */
    s0 = s0 + (s2 * s3); /* 0x30e7c: vmla.f32 s0, s2, s3 */
    s3 = *(float *)(r3 + (4)); /* 0x30e80: vldr s3, [r3, #4] */
    s6 = *(float *)(r0 + (0)); /* 0x30e84: vldr s6, [r0] */
    s0 = s0 + (s4 * s5); /* 0x30e88: vmla.f32 s0, s4, s5 */
    s5 = *(float *)(r0 + (4)); /* 0x30e8c: vldr s5, [r0, #4] */
    s4 = *(float *)(r3 + (8)); /* 0x30e90: vldr s4, [r3, #8] */
    s0 = s0 - (s3 * s6); /* 0x30e94: vmls.f32 s0, s3, s6 */
    r0 = r1 + (0x30); /* 0x30e98: add.w r0, r1, #0x30 */
    r1 = r0 - (0xc); /* 0x30e9c: sub.w r1, r0, #0xc */
    s0 = s0 - (s4 * s5); /* 0x30ea0: vmls.f32 s0, s4, s5 */
    *(float *)(r3 + (0)) = s0; /* 0x30ea4: vstr s0, [r3] */
    *(float *)(r2 + (8)) = s2; /* 0x30ea8: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x30eac: vstr s1, [r2, #4] */
    *(float *)(r3 + (8)) = s3; /* 0x30eb0: vstr s3, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x30eb4: vstr s0, [r3, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x30eb8: vstr s0, [r0] */
    s1 = *(float *)(r1 + (0)); /* 0x30ebc: vldr s1, [r1] */
    s2 = *(float *)(r1 + (4)); /* 0x30ec0: vldr s2, [r1, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x30ec4: vldr s3, [r0, #4] */
    s1 = (s0 * s1); /* 0x30ec8: vmul.f32 s1, s0, s1 */
    s5 = *(float *)(r1 + (8)); /* 0x30ecc: vldr s5, [r1, #8] */
    s4 = *(float *)(r0 + (8)); /* 0x30ed0: vldr s4, [r0, #8] */
    r3 = (uintptr_t)((uint8_t *)state + 84); /* 0x30ed4: ldr r3, [pc, #0xf4] */
    r2 = r0 + (0xc); /* 0x30ed6: add.w r2, r0, #0xc */
    s1 = s1 + (s3 * s2); /* 0x30eda: vmla.f32 s1, s3, s2 */
    s2 = *(float *)(r2 + (4)); /* 0x30ede: vldr s2, [r2, #4] */
    s6 = *(float *)(r3 + (0)); /* 0x30ee2: vldr s6, [r3] */
    r1 = r0 + (0x24); /* 0x30ee6: add.w r1, r0, #0x24 */
    s1 = s1 + (s4 * s5); /* 0x30eea: vmla.f32 s1, s4, s5 */
    s5 = *(float *)(r3 + (4)); /* 0x30eee: vldr s5, [r3, #4] */
    s4 = *(float *)(r2 + (8)); /* 0x30ef2: vldr s4, [r2, #8] */
    r3 = r0 + (0x18); /* 0x30ef6: add.w r3, r0, #0x18 */
    s1 = s1 - (s2 * s6); /* 0x30efa: vmls.f32 s1, s2, s6 */
    s1 = s1 - (s4 * s5); /* 0x30efe: vmls.f32 s1, s4, s5 */
    *(float *)(r2 + (0)) = s1; /* 0x30f02: vstr s1, [r2] */
    *(float *)(r0 + (8)) = s3; /* 0x30f06: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x30f0a: vstr s0, [r0, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x30f0e: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x30f12: vstr s1, [r2, #4] */
    *(float *)(r1 + (0)) = s1; /* 0x30f16: vstr s1, [r1] */
    s0 = *(float *)(r3 + (0)); /* 0x30f1a: vldr s0, [r3] */
    s2 = *(float *)(r3 + (4)); /* 0x30f1e: vldr s2, [r3, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x30f22: vldr s3, [r1, #4] */
    s0 = (s1 * s0); /* 0x30f26: vmul.f32 s0, s1, s0 */
    s5 = *(float *)(r3 + (8)); /* 0x30f2a: vldr s5, [r3, #8] */
    s4 = *(float *)(r1 + (8)); /* 0x30f2e: vldr s4, [r1, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 92); /* 0x30f32: ldr r2, [pc, #0x9c] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x30f34: adds r0, #0x30 */
    s0 = s0 + (s3 * s2); /* 0x30f36: vmla.f32 s0, s3, s2 */
    s2 = *(float *)(r0 + (4)); /* 0x30f3a: vldr s2, [r0, #4] */
    s6 = *(float *)(r2 + (0)); /* 0x30f3e: vldr s6, [r2] */
    s0 = s0 + (s4 * s5); /* 0x30f42: vmla.f32 s0, s4, s5 */
    s5 = *(float *)(r2 + (4)); /* 0x30f46: vldr s5, [r2, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x30f4a: vldr s4, [r0, #8] */
    s0 = s0 - (s2 * s6); /* 0x30f4e: vmls.f32 s0, s2, s6 */
    s0 = s0 - (s4 * s5); /* 0x30f52: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x30f56: vstr s0, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x30f5a: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x30f5e: vstr s1, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x30f62: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x30f66: vstr s0, [r0, #4] */
    r0 = r2 - (0x5c); /* 0x30f6a: sub.w r0, r2, #0x5c */
    s2 = 0x1.c000000000000p+8f; /* 0x30f6e: vldr s2, [pc, #100] */
    s1 = *(float *)(r0 + (20)); /* 0x30f72: vldr s1, [r0, #20] */
    s3 = 0x1.c28f5c0000000p-1f; /* 0x30f76: vldr s3, [pc, #96] */
    s0 = (s0 * s1); /* 0x30f7a: vmul.f32 s0, s0, s1 */
    s1 = 0x1.99999a0000000p-1f; /* 0x30f7e: vldr s1, [pc, #92] */
    s0 = (s0 * s2); /* 0x30f82: vmul.f32 s0, s0, s2 */
    s0 = (s0 * s3); /* 0x30f86: vmul.f32 s0, s0, s3 */
    s0 = (s0 * s1); /* 0x30f8a: vmul.f32 s0, s0, s1 */
    *(float *)(r8 + (0)) = s0; /* 0x30f8e: vstr s0, [r8] */
    *(float *)(r8 + (4)) = s0; /* 0x30f92: vstr s0, [r8, #4] */
L30f96:
    flags_add(r7, 0x2, &n, &z, &c, &v); r7 = r7 + (0x2); /* 0x30f96: adds r7, r7, #0x2 */
    flags_sub(r7, r9, &n, &z, &c, &v); /* 0x30f98: cmp r7, r9 */
    if (n != v) { goto L308bc; } /* 0x30f9a: blt.w 0x308bc <_binary__workspace_AmperoMini_Effects_stock_AMP_08_TweedPrince_bin_start+0x8bc> */
    return; /* 0x30fa4: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
