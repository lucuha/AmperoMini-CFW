/* C transcription of CustomTrem. Stock FX1 SHA-256: 6e07119fcc299292c8a365618034cfff9a322933e08731b1afadc08079c1fdb7 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[96];

#include "../stock_lfo.h"
static const float knob_curve[] = {
    0x1.0101020000000p-8f,
};
static const float rate_curve[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.0624de0000000p-12f,
    0x1.743e960000000p-11f, 0x1.57689c0000000p-10f, 0x1.0774680000000p-9f, 0x1.704ff40000000p-9f,
    0x1.e4f7660000000p-9f, 0x1.3165d40000000p-8f, 0x1.74e65c0000000p-8f, 0x1.bcfd4c0000000p-8f,
    0x1.0481700000000p-7f, 0x1.2c7b8a0000000p-7f, 0x1.566cf40000000p-7f, 0x1.8255b00000000p-7f,
    0x1.af8df80000000p-7f, 0x1.debd900000000p-7f, 0x1.079e5a0000000p-6f, 0x1.20d9940000000p-6f,
    0x1.3a92a40000000p-6f, 0x1.55475a0000000p-6f, 0x1.7079e60000000p-6f, 0x1.8c7e280000000p-6f,
    0x1.a92a300000000p-6f, 0x1.c67dfe0000000p-6f, 0x1.e479920000000p-6f, 0x1.01797c0000000p-5f,
    0x1.111f0c0000000p-5f, 0x1.2103860000000p-5f, 0x1.313be20000000p-5f, 0x1.41b3280000000p-5f,
    0x1.527e520000000p-5f, 0x1.6388660000000p-5f, 0x1.74e65c0000000p-5f, 0x1.86833c0000000p-5f,
    0x1.985f060000000p-5f, 0x1.aa8eb40000000p-5f, 0x1.bcfd4c0000000p-5f, 0x1.cfaace0000000p-5f,
    0x1.e2973a0000000p-5f, 0x1.f5c2900000000p-5f, 0x1.0496680000000p-4f, 0x1.0e6afc0000000p-4f,
    0x1.185f060000000p-4f, 0x1.2272860000000p-4f, 0x1.2ca57a0000000p-4f, 0x1.36ed680000000p-4f,
    0x1.415f460000000p-4f, 0x1.4be61c0000000p-4f, 0x1.568c6a0000000p-4f, 0x1.6147ae0000000p-4f,
    0x1.6c2ce40000000p-4f, 0x1.7727140000000p-4f, 0x1.8240b80000000p-4f, 0x1.8d6f540000000p-4f,
    0x1.98bd660000000p-4f, 0x1.a420700000000p-4f, 0x1.afa2f00000000p-4f, 0x1.bb44e60000000p-4f,
    0x1.c6fbd20000000p-4f, 0x1.d2c7b80000000p-4f, 0x1.deb3140000000p-4f, 0x1.eabde40000000p-4f,
    0x1.f6ddac0000000p-4f, 0x1.0189380000000p-3f, 0x1.07ae140000000p-3f, 0x1.0de2ac0000000p-3f,
    0x1.1426fe0000000p-3f, 0x1.1a708e0000000p-3f, 0x1.20c9da0000000p-3f, 0x1.272da20000000p-3f,
    0x1.2da1220000000p-3f, 0x1.3419e40000000p-3f, 0x1.3aa25e0000000p-3f, 0x1.413a920000000p-3f,
    0x1.47d8060000000p-3f, 0x1.4e85340000000p-3f, 0x1.5537a00000000p-3f, 0x1.5bf9c60000000p-3f,
    0x1.62c66a0000000p-3f, 0x1.69a2c60000000p-3f, 0x1.7084620000000p-3f, 0x1.77707a0000000p-3f,
    0x1.7e6c4c0000000p-3f, 0x1.856d5c0000000p-3f, 0x1.8c7e280000000p-3f, 0x1.9399700000000p-3f,
    0x1.9abf340000000p-3f, 0x1.a1ea360000000p-3f, 0x1.a924f20000000p-3f, 0x1.b06a2c0000000p-3f,
    0x1.b7b9e00000000p-3f, 0x1.bf14120000000p-3f, 0x1.c678c00000000p-3f, 0x1.cde2ac0000000p-3f,
    0x1.d55c520000000p-3f, 0x1.dce0760000000p-3f, 0x1.e46f160000000p-3f, 0x1.ec02f20000000p-3f,
    0x1.f3a68c0000000p-3f, 0x1.fb4f620000000p-3f, 0x1.01815a0000000p-2f, 0x1.0560420000000p-2f,
    0x1.0944680000000p-2f, 0x1.0d2dcc0000000p-2f, 0x1.111c6e0000000p-2f, 0x1.15104e0000000p-2f,
    0x1.1906cc0000000p-2f, 0x1.1d028a0000000p-2f, 0x1.2103860000000p-2f, 0x1.2509c00000000p-2f,
    0x1.2915380000000p-2f, 0x1.2d25ee0000000p-2f, 0x1.3139440000000p-2f, 0x1.3551d60000000p-2f,
    0x1.396fa80000000p-2f, 0x1.3d90180000000p-2f, 0x1.41b8660000000p-2f, 0x1.45e3540000000p-2f,
    0x1.4a13800000000p-2f, 0x1.4e464a0000000p-2f, 0x1.5280f20000000p-2f, 0x1.56be380000000p-2f,
    0x1.5b00bc0000000p-2f, 0x1.5f45e00000000p-2f, 0x1.6390420000000p-2f, 0x1.67dfe40000000p-2f,
    0x1.6c34c20000000p-2f, 0x1.708c400000000p-2f, 0x1.74e8fc0000000p-2f, 0x1.794af40000000p-2f,
    0x1.7daf8e0000000p-2f, 0x1.8219660000000p-2f, 0x1.8685dc0000000p-2f, 0x1.8afa300000000p-2f,
    0x1.8f6e820000000p-2f, 0x1.93eab40000000p-2f, 0x1.9869840000000p-2f, 0x1.9ced920000000p-2f,
    0x1.a1743e0000000p-2f, 0x1.a6002a0000000p-2f, 0x1.aa8eb40000000p-2f, 0x1.af227e0000000p-2f,
    0x1.b3bb840000000p-2f, 0x1.b8572a0000000p-2f, 0x1.bcf80e0000000p-2f, 0x1.c19e300000000p-2f,
    0x1.c646f20000000p-2f, 0x1.caf2520000000p-2f, 0x1.cfa2f00000000p-2f, 0x1.d458ce0000000p-2f,
    0x1.d911480000000p-2f, 0x1.ddcf040000000p-2f, 0x1.e28f5c0000000p-2f, 0x1.e754f40000000p-2f,
    0x1.ec1fc80000000p-2f, 0x1.f0ea9e0000000p-2f, 0x1.f5bd520000000p-2f, 0x1.fa92a40000000p-2f,
    0x1.ff6a940000000p-2f, 0x1.0223e20000000p-1f, 0x1.0493c80000000p-1f, 0x1.07064e0000000p-1f,
    0x1.097b740000000p-1f, 0x1.0bf09a0000000p-1f, 0x1.0e69ae0000000p-1f, 0x1.10e4100000000p-1f,
    0x1.135fc40000000p-1f, 0x1.15de160000000p-1f, 0x1.185db80000000p-1f, 0x1.1adea80000000p-1f,
    0x1.1d62380000000p-1f, 0x1.1fe8680000000p-1f, 0x1.226fe80000000p-1f, 0x1.24f8b60000000p-1f,
    0x1.2784240000000p-1f, 0x1.2a12300000000p-1f, 0x1.2ca03c0000000p-1f, 0x1.2f30e80000000p-1f,
    0x1.31c4320000000p-1f, 0x1.3458ce0000000p-1f, 0x1.36eeb80000000p-1f, 0x1.3987400000000p-1f,
    0x1.3c21180000000p-1f, 0x1.3ebd900000000p-1f, 0x1.415b580000000p-1f, 0x1.43fa6e0000000p-1f,
    0x1.469c240000000p-1f, 0x1.493f2a0000000p-1f, 0x1.4be4ce0000000p-1f, 0x1.4e8a720000000p-1f,
    0x1.5134040000000p-1f, 0x1.53dd980000000p-1f, 0x1.5689ca0000000p-1f, 0x1.59389c0000000p-1f,
    0x1.5be76c0000000p-1f, 0x1.5e98dc0000000p-1f, 0x1.614cec0000000p-1f, 0x1.64024c0000000p-1f,
    0x1.66b8fa0000000p-1f, 0x1.6970f80000000p-1f, 0x1.6c2b940000000p-1f, 0x1.6ee7820000000p-1f,
    0x1.71a60e0000000p-1f, 0x1.74649a0000000p-1f, 0x1.7725c40000000p-1f, 0x1.79e98e0000000p-1f,
    0x1.7caea80000000p-1f, 0x1.7f75100000000p-1f, 0x1.823cc80000000p-1f, 0x1.8507200000000p-1f,
    0x1.87d2c80000000p-1f, 0x1.8a9fbe0000000p-1f, 0x1.8d6e040000000p-1f, 0x1.903eea0000000p-1f,
    0x1.93126e0000000p-1f, 0x1.95e5f40000000p-1f, 0x1.98bc160000000p-1f, 0x1.9b938a0000000p-1f,
    0x1.9e6c4c0000000p-1f, 0x1.a147ae0000000p-1f, 0x1.a423100000000p-1f, 0x1.a702600000000p-1f,
    0x1.a9e1b00000000p-1f, 0x1.acc3a00000000p-1f, 0x1.afa6de0000000p-1f, 0x1.b28b6e0000000p-1f,
    0x1.b5714c0000000p-1f, 0x1.b859c80000000p-1f, 0x1.bb43960000000p-1f, 0x1.be2eb20000000p-1f,
    0x1.c11b1e0000000p-1f, 0x1.c40a280000000p-1f, 0x1.c6fa820000000p-1f, 0x1.c9ec2c0000000p-1f,
    0x1.cce0760000000p-1f, 0x1.cfd4c00000000p-1f, 0x1.d2cba80000000p-1f, 0x1.d5c3de0000000p-1f,
    0x1.d8beb60000000p-1f, 0x1.dbb98c0000000p-1f, 0x1.deb7020000000p-1f, 0x1.e1b5c80000000p-1f,
    0x1.e4b5dc0000000p-1f, 0x1.e7b7420000000p-1f, 0x1.eabb440000000p-1f, 0x1.edc0980000000p-1f,
    0x1.f0c73a0000000p-1f, 0x1.f3cf2c0000000p-1f, 0x1.f6d9be0000000p-1f, 0x1.f9e4500000000p-1f,
    0x1.fcf1800000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x24100: push {r4, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x24102: ldr r2, [pc, #0x13c] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x24104: ldr r1, [pc, #0x13c] */
    s1 = 1.000000e+00f; /* 0x24106: vmov.f32 s1, #1.000000e+00 */
    s4 = 7.500000e-01f; /* 0x2410a: vmov.f32 s4, #7.500000e-01 */
    ; /* 0x2410e: vpush {d8} */
    s2 = 2.500000e-01f; /* 0x24112: vmov.f32 s2, #2.500000e-01 */
    r3 = *(uint16_t *)(r0 + (0)); /* 0x24116: ldrh r3, [r0] */
    s0 = 0x0.0p+0f; /* 0x24118: vldr s0, [pc, #300] */
    s3 = from_bits(r3); /* 0x2411c: vmov s3, r3 */
    s5 = *(float *)(r2 + (0)); /* 0x24120: vldr s5, [r2] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x24124: movs r4, #0x0 */
    s3 = (float)to_bits(s3); /* 0x24126: vcvt.f32.u32 s3, s3 */
    s3 = (s3 * s5); /* 0x2412a: vmul.f32 s3, s3, s5 */
    *(float *)(r1 + (24)) = s3; /* 0x2412e: vstr s3, [r1, #24] */
    r3 = *(uint16_t *)(r0 + (0x2)); /* 0x24132: ldrh r3, [r0, #0x2] */
    s3 = from_bits(r3); /* 0x24134: vmov s3, r3 */
    s3 = (float)to_bits(s3); /* 0x24138: vcvt.f32.u32 s3, s3 */
    *(float *)(r1 + (32)) = s3; /* 0x2413c: vstr s3, [r1, #32] */
    r3 = *(uint16_t *)(r0 + (0x4)); /* 0x24140: ldrh r3, [r0, #0x4] */
    s3 = from_bits(r3); /* 0x24142: vmov s3, r3 */
    s3 = (float)to_bits(s3); /* 0x24146: vcvt.f32.u32 s3, s3 */
    s3 = (s3 * s5); /* 0x2414a: vmul.f32 s3, s3, s5 */
    *(float *)(r1 + (40)) = s3; /* 0x2414e: vstr s3, [r1, #40] */
    r3 = *(uint16_t *)(r0 + (0x6)); /* 0x24152: ldrh r3, [r0, #0x6] */
    s3 = from_bits(r3); /* 0x24154: vmov s3, r3 */
    s3 = (float)to_bits(s3); /* 0x24158: vcvt.f32.u32 s3, s3 */
    s16 = (s3 * s5); /* 0x2415c: vmul.f32 s16, s3, s5 */
    *(float *)(r1 + (48)) = s16; /* 0x24160: vstr s16, [r1, #48] */
    r3 = *(uint16_t *)(r0 + (0x8)); /* 0x24164: ldrh r3, [r0, #0x8] */
    s3 = from_bits(r3); /* 0x24166: vmov s3, r3 */
    s3 = (float)to_bits(s3); /* 0x2416a: vcvt.f32.u32 s3, s3 */
    *(float *)(r1 + (56)) = s3; /* 0x2416e: vstr s3, [r1, #56] */
    r3 = *(uint16_t *)(r0 + (0xa)); /* 0x24172: ldrh r3, [r0, #0xa] */
    s3 = from_bits(r3); /* 0x24174: vmov s3, r3 */
    s3 = (float)to_bits(s3); /* 0x24178: vcvt.f32.u32 s3, s3 */
    s1 = s1 - (s3 * s5); /* 0x2417c: vmls.f32 s1, s3, s5 */
    s2 = s2 + (s1 * s4); /* 0x24180: vmla.f32 s2, s1, s4 */
    *(float *)(r1 + (64)) = s2; /* 0x24184: vstr s2, [r1, #64] */
    r0 = *(uint16_t *)(r0 + (0xc)); /* 0x24188: ldrh r0, [r0, #0xc] */
    s1 = from_bits(r0); /* 0x2418a: vmov s1, r0 */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x2418e: ldr r0, [pc, #0xbc] */
    s1 = (float)to_bits(s1); /* 0x24190: vcvt.f32.u32 s1, s1 */
    *(float *)(r1 + (72)) = s1; /* 0x24194: vstr s1, [r1, #72] */
    *(float *)(r1 + (0)) = s0; /* 0x24198: vstr s0, [r1] */
    *(float *)(r1 + (8)) = s0; /* 0x2419c: vstr s0, [r1, #8] */
    *(AliasWord *)(r1 + (0xc)) = r4; /* 0x241a0: str r4, [r1, #0xc] */
    *(float *)(r1 + (16)) = s0; /* 0x241a2: vstr s0, [r1, #16] */
    r1 = 0xc8; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x241a6: movs r1, #0xc8 */
    memset((void*)r0, 0, r1); /* 0x241a8: bl 0x238b2 */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x241ac: ldr r0, [pc, #0x9c] */
    s7 = -0x1.093c0e0000000p+1f; /* 0x241ae: vldr s7, [pc, #180] */
    s4 = 0x1.55b1480000000p+1f; /* 0x241b2: vldr s4, [pc, #180] */
    s0 = 0x1.1062620000000p+0f; /* 0x241b6: vldr s0, [pc, #152] */
    *(AliasWord *)(r0 + (0xe0)) = r4; /* 0x241ba: str.w r4, [r0, #0xe0] */
    *(AliasWord *)(r0 + (0xe4)) = r4; /* 0x241be: str.w r4, [r0, #0xe4] */
    *(AliasWord *)(r0 + (0xe8)) = r4; /* 0x241c2: str.w r4, [r0, #0xe8] */
    *(AliasWord *)(r0 + (0xec)) = r4; /* 0x241c6: str.w r4, [r0, #0xec] */
    *(AliasWord *)(r0 + (0xf0)) = r4; /* 0x241ca: str.w r4, [r0, #0xf0] */
    *(AliasWord *)(r0 + (0xf4)) = r4; /* 0x241ce: str.w r4, [r0, #0xf4] */
    *(AliasWord *)(r0 + (0xf8)) = r4; /* 0x241d2: str.w r4, [r0, #0xf8] */
    s1 = 0x1.21f9d20000000p+0f; /* 0x241d6: vldr s1, [pc, #124] */
    s6 = 0x1.8ee9ca0000000p+0f; /* 0x241da: vldr s6, [pc, #132] */
    *(AliasWord *)(r0 + (0xfc)) = r4; /* 0x241de: str.w r4, [r0, #0xfc] */
    *(AliasWord *)(r0 + (0x100)) = r4; /* 0x241e2: str.w r4, [r0, #0x100] */
    s8 = 0x1.093c0e0000000p+1f; /* 0x241e6: vldr s8, [pc, #112] */
    s2 = 0x1.2f76ac0000000p+2f; /* 0x241ea: vldr s2, [pc, #112] */
    s4 = -s4 + (s16 * s7); /* 0x241ee: vnmls.f32 s4, s16, s7 */
    *(AliasWord *)(r0 + (0x104)) = r4; /* 0x241f2: str.w r4, [r0, #0x104] */
    s5 = 0x1.4774e60000000p+1f; /* 0x241f6: vldr s5, [pc, #116] */
    s3 = 0x1.192e1a0000000p+1f; /* 0x241fa: vldr s3, [pc, #116] */
    s6 = (s16 + s6); /* 0x241fe: vadd.f32 s6, s16, s6 */
    s1 = s1 + (s16 * s0); /* 0x24202: vmla.f32 s1, s16, s0 */
    *(AliasWord *)(r0 + (0x108)) = r4; /* 0x24206: str.w r4, [r0, #0x108] */
    *(AliasWord *)(r0 + (0x10c)) = r4; /* 0x2420a: str.w r4, [r0, #0x10c] */
    flags_add(r0, 0xc8, &n, &z, &c, &v); r0 = r0 + (0xc8); /* 0x2420e: adds r0, #0xc8 */
    s2 = s2 - (s16 * s8); /* 0x24210: vmls.f32 s2, s16, s8 */
    s5 = (s16 - s5); /* 0x24214: vsub.f32 s5, s16, s5 */
    s3 = -s3 + (s16 * s0); /* 0x24218: vnmls.f32 s3, s16, s0 */
    *(float *)(r0 + (0)) = s6; /* 0x2421c: vstr s6, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x24220: vstr s4, [r0, #4] */
    r1 = r0 + (0xc); /* 0x24224: add.w r1, r0, #0xc */
    *(float *)(r0 + (8)) = s1; /* 0x24228: vstr s1, [r0, #8] */
    *(float *)(r1 + (0)) = s5; /* 0x2422c: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s2; /* 0x24230: vstr s2, [r1, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x24234: vstr s3, [r1, #8] */
    ; /* 0x24238: vpop {d8} */
    return; /* 0x2423c: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x24274: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r7 = r1; /* 0x24278: mov r7, r1 */
    r8 = r0; /* 0x2427a: mov r8, r0 */
    ; /* 0x2427c: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r9 = (uintptr_t)on; r3 = (uintptr_t)tap;
    r1 = *(uint16_t *)(r2 + (0)); /* 0x24284: ldrh r1, [r2] */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x24286: ldr r0, [pc, #0x3f8] */
    r5 = 0x0; z = (r5 == 0); n = ((int32_t)r5 < 0); /* 0x24288: movs r5, #0x0 */
    s2 = from_bits(r1); /* 0x2428a: vmov s2, r1 */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x2428e: ldr r4, [pc, #0x3f4] */
    s3 = *(float *)(r0 + (0)); /* 0x24290: vldr s3, [r0] */
    s2 = (float)to_bits(s2); /* 0x24294: vcvt.f32.u32 s2, s2 */
    s16 = 1.000000e+00f; /* 0x24298: vmov.f32 s16, #1.000000e+00 */
    s1 = 2.500000e-01f; /* 0x2429c: vmov.f32 s1, #2.500000e-01 */
    s8 = s16; /* 0x242a0: vmov.f32 s8, s16 */
    s2 = (s2 * s3); /* 0x242a4: vmul.f32 s2, s2, s3 */
    s7 = 7.500000e-01f; /* 0x242a8: vmov.f32 s7, #7.500000e-01 */
    s18 = 2.000000e+00f; /* 0x242ac: vmov.f32 s18, #2.000000e+00 */
    *(float *)(r4 + (20)) = s2; /* 0x242b0: vstr s2, [r4, #20] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x242b4: ldrh r1, [r2, #0x2] */
    s17 = 5.000000e-01f; /* 0x242b6: vmov.f32 s17, #5.000000e-01 */
    s3 = from_bits(r1); /* 0x242ba: vmov s3, r1 */
    s4 = (float)to_bits(s3); /* 0x242be: vcvt.f32.u32 s4, s3 */
    *(float *)(r4 + (28)) = s4; /* 0x242c2: vstr s4, [r4, #28] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x242c6: ldrh r1, [r2, #0x4] */
    s5 = *(float *)(r0 + (0)); /* 0x242c8: vldr s5, [r0] */
    s3 = from_bits(r1); /* 0x242cc: vmov s3, r1 */
    s4 = from_bits((uint32_t)truncate_signed(s4)); /* 0x242d0: vcvt.s32.f32 s4, s4 */
    s3 = (float)to_bits(s3); /* 0x242d4: vcvt.f32.u32 s3, s3 */
    s5 = (s3 * s5); /* 0x242d8: vmul.f32 s5, s3, s5 */
    *(float *)(r4 + (36)) = s5; /* 0x242dc: vstr s5, [r4, #36] */
    r1 = *(uint16_t *)(r2 + (0x6)); /* 0x242e0: ldrh r1, [r2, #0x6] */
    s6 = *(float *)(r0 + (0)); /* 0x242e2: vldr s6, [r0] */
    s3 = from_bits(r1); /* 0x242e6: vmov s3, r1 */
    s9 = s6; /* 0x242ea: vmov.f32 s9, s6 */
    s3 = (float)to_bits(s3); /* 0x242ee: vcvt.f32.u32 s3, s3 */
    s3 = (s3 * s6); /* 0x242f2: vmul.f32 s3, s3, s6 */
    *(float *)(r4 + (44)) = s3; /* 0x242f6: vstr s3, [r4, #44] */
    r1 = *(uint16_t *)(r2 + (0x8)); /* 0x242fa: ldrh r1, [r2, #0x8] */
    s3 = from_bits(r1); /* 0x242fc: vmov s3, r1 */
    s3 = (float)to_bits(s3); /* 0x24300: vcvt.f32.u32 s3, s3 */
    *(float *)(r4 + (52)) = s3; /* 0x24304: vstr s3, [r4, #52] */
    r1 = *(uint16_t *)(r2 + (0xa)); /* 0x24308: ldrh r1, [r2, #0xa] */
    s6 = from_bits(r1); /* 0x2430a: vmov s6, r1 */
    s6 = (float)to_bits(s6); /* 0x2430e: vcvt.f32.u32 s6, s6 */
    s8 = s8 - (s6 * s9); /* 0x24312: vmls.f32 s8, s6, s9 */
    s6 = s1; /* 0x24316: vmov.f32 s6, s1 */
    s6 = s6 + (s8 * s7); /* 0x2431a: vmla.f32 s6, s8, s7 */
    *(float *)(r4 + (60)) = s6; /* 0x2431e: vstr s6, [r4, #60] */
    r0 = *(uint16_t *)(r2 + (0xc)); /* 0x24322: ldrh r0, [r2, #0xc] */
    s8 = from_bits(r0); /* 0x24324: vmov s8, r0 */
    r0 = to_bits(s4); /* 0x24328: vmov r0, s4 */
    s8 = (float)to_bits(s8); /* 0x2432c: vcvt.f32.u32 s8, s8 */
    *(float *)(r4 + (68)) = s8; /* 0x24330: vstr s8, [r4, #68] */
    s8 = from_bits((uint32_t)truncate_signed(s8)); /* 0x24334: vcvt.s32.f32 s8, s8 */
    r2 = *(uint16_t *)(r3 + (0)); /* 0x24338: ldrh r2, [r3] */
    r1 = to_bits(s8); /* 0x2433a: vmov r1, s8 */
    flags_sub(r1, 0x1, &n, &z, &c, &v); /* 0x2433e: cmp r1, #0x1 */
    if (z) { goto L24440; } /* 0x24340: beq 0x24440 */
    r1 = (uintptr_t)((const uint8_t *)rate_curve + 0); /* 0x24342: ldr r1, [pc, #0x344] */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x24344: add.w r0, r1, r0, lsl #2 */
    s7 = 0x1.d6cb720000000p-13f; /* 0x24348: vldr s7, [pc, #832] */
    s4 = 0x1.305a240000000p-19f; /* 0x2434c: vldr s4, [pc, #832] */
    s1 = *(float *)(r0 + (0)); /* 0x24350: vldr s1, [r0] */
    s4 = s4 + (s1 * s7); /* 0x24354: vmla.f32 s4, s1, s7 */
L24358: flags_sub(r7, 0x0, &n, &z, &c, &v); /* 0x24358: cmp r7, #0x0 */
    s1 = 0x1.db8cda0000000p-13f; /* 0x2435a: vldr s1, [pc, #824] */
    *(float *)(r4 + (4)) = s4; /* 0x2435e: vstr s4, [r4, #4] */
    s8 = *(float *)(r4 + (8)); /* 0x24362: vldr s8, [r4, #8] */
    s9 = *(float *)(r4 + (24)); /* 0x24366: vldr s9, [r4, #24] */
    s7 = *(float *)(r4 + (40)); /* 0x2436a: vldr s7, [r4, #40] */
    *(float *)(r4 + (56)) = s3; /* 0x2436e: vstr s3, [r4, #56] */
    s3 = (s4 - s8); /* 0x24372: vsub.f32 s3, s4, s8 */
    s2 = (s2 - s9); /* 0x24376: vsub.f32 s2, s2, s9 */
    s4 = (s5 - s7); /* 0x2437a: vsub.f32 s4, s5, s7 */
    *(float *)(r4 + (64)) = s6; /* 0x2437e: vstr s6, [r4, #64] */
    s22 = (s3 * s1); /* 0x24382: vmul.f32 s22, s3, s1 */
    s23 = (s2 * s1); /* 0x24386: vmul.f32 s23, s2, s1 */
    s21 = (s4 * s1); /* 0x2438a: vmul.f32 s21, s4, s1 */
    ; /* 0x2438e: itt le */
    ; /* 0x24390: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x24394: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s27 = 0x1.8ee9ca0000000p+0f; /* 0x24398: vldr s27, [pc, #764] */
    s25 = -0x1.093c0e0000000p+1f; /* 0x2439c: vldr s25, [pc, #764] */
    s24 = 0x1.55b1480000000p+1f; /* 0x243a0: vldr s24, [pc, #764] */
    s20 = 0x1.1062620000000p+0f; /* 0x243a4: vldr s20, [pc, #764] */
    s26 = 0x1.21f9d20000000p+0f; /* 0x243a8: vldr s26, [pc, #764] */
    s29 = 0x1.4774e60000000p+1f; /* 0x243ac: vldr s29, [pc, #764] */
    s31 = 0x1.093c0e0000000p+1f; /* 0x243b0: vldr s31, [pc, #764] */
    s19 = 0x1.921fb60000000p+2f; /* 0x243b4: vldr s19, [pc, #764] */
    r11 = 0x40400000u; /* 0x243b8: ldr.w r11, [pc, #0x2fc] */
    r10 = (uintptr_t)((uint8_t *)state + 76); /* 0x243bc: ldr.w r10, [pc, #0x2fc] */
L243c0: r0 = *(uint8_t *)(r9 + (0)); /* 0x243c0: ldrb.w r0, [r9] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x243c4: cmp r0, #0x0 */
    if (z) { goto L247a6; } /* 0x243c6: beq.w 0x247a6 */
    s2 = *(float *)(r4 + (48)); /* 0x243ca: vldr s2, [r4, #48] */
    s1 = *(float *)(r4 + (44)); /* 0x243ce: vldr s1, [r4, #44] */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x243d2: vcmp.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x243d6: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24426; } /* 0x243da: beq 0x24426 */
    *(float *)(r4 + (48)) = s1; /* 0x243dc: vstr s1, [r4, #48] */
    s3 = s26; /* 0x243e0: vmov.f32 s3, s26 */
    s2 = 0x1.2f76ac0000000p+2f; /* 0x243e4: vldr s2, [pc, #728] */
    s4 = 0x1.192e1a0000000p+1f; /* 0x243e8: vldr s4, [pc, #728] */
    s5 = s24; /* 0x243ec: vmov.f32 s5, s24 */
    r0 = (uintptr_t)((uint8_t *)state + 276); /* 0x243f0: ldr r0, [pc, #0x2d4] */
    s5 = -s5 + (s1 * s25); /* 0x243f2: vnmls.f32 s5, s1, s25 */
    s7 = (s1 + s27); /* 0x243f6: vadd.f32 s7, s1, s27 */
    s3 = s3 + (s1 * s20); /* 0x243fa: vmla.f32 s3, s1, s20 */
    s2 = s2 - (s1 * s31); /* 0x243fe: vmls.f32 s2, s1, s31 */
    s6 = (s1 - s29); /* 0x24402: vsub.f32 s6, s1, s29 */
    s4 = -s4 + (s1 * s20); /* 0x24406: vnmls.f32 s4, s1, s20 */
    *(float *)(r0 + (0)) = s7; /* 0x2440a: vstr s7, [r0] */
    *(float *)(r0 + (4)) = s5; /* 0x2440e: vstr s5, [r0, #4] */
    r1 = r0 + (0xc); /* 0x24412: add.w r1, r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x24416: vstr s3, [r0, #8] */
    *(float *)(r1 + (0)) = s6; /* 0x2441a: vstr s6, [r1] */
    *(float *)(r1 + (4)) = s2; /* 0x2441e: vstr s2, [r1, #4] */
    *(float *)(r1 + (8)) = s4; /* 0x24422: vstr s4, [r1, #8] */
L24426: s1 = *(float *)(r4 + (24)); /* 0x24426: vldr s1, [r4, #24] */
    r6 = r8 + (((uint32_t)r5 << 2)); /* 0x2442a: add.w r6, r8, r5, lsl #2 */
    s1 = (s1 + s23); /* 0x2442e: vadd.f32 s1, s1, s23 */
    *(float *)(r4 + (24)) = s1; /* 0x24432: vstr s1, [r4, #24] */
    s1 = *(float *)(r4 + (8)); /* 0x24436: vldr s1, [r4, #8] */
    s1 = (s1 + s22); /* 0x2443a: vadd.f32 s1, s1, s22 */
    goto L24442; /* 0x2443e: b 0x24442 */
L24440: goto L2447a; /* 0x24440: b 0x2447a */
L24442: s30 = (s16 / s1); /* 0x24442: vdiv.f32 s30, s16, s1 */
    *(float *)(r4 + (8)) = s1; /* 0x24446: vstr s1, [r4, #8] */
    s2 = *(float *)(r4 + (40)); /* 0x2444a: vldr s2, [r4, #40] */
    s2 = (s2 + s21); /* 0x2444e: vadd.f32 s2, s2, s21 */
    *(float *)(r4 + (40)) = s2; /* 0x24452: vstr s2, [r4, #40] */
    s2 = *(float *)(r4 + (56)); /* 0x24456: vldr s2, [r4, #56] */
    s28 = *(float *)(r6 + (0)); /* 0x2445a: vldr s28, [r6] */
    fn = (s2 < 0.0f); fz = (s2 == 0.0f); fv = (s2 != s2 || 0.0f != 0.0f); fc = !fn; /* 0x2445e: vcmpe.f32 s2, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24462: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L244f8; } /* 0x24466: bne 0x244f8 */
    s0 = (s1 * s19); /* 0x24468: vmul.f32 s0, s1, s19 */
    s1 = *(float *)(r4 + (0)); /* 0x2446c: vldr s1, [r4] */
    s0 = (s0 * s1); /* 0x24470: vmul.f32 s0, s0, s1 */
    s0 = stock_lfo(s0, false); /* 0x24474: bl 0x23c78 */
    goto L24606; /* 0x24478: b 0x24606 */
L2447a: flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x2447a: cmp r0, #0x0 */
    ; /* 0x2447c: it eq */
    if (z) { s1 = 4.000000e+00f; } /* 0x2447e: vmoveq.f32 s1, #4.000000e+00 */
    if (z) { goto L244de; } /* 0x24482: beq 0x244de */
    flags_sub(r0, 0x1, &n, &z, &c, &v); /* 0x24484: cmp r0, #0x1 */
    ; /* 0x24486: it eq */
    if (z) { s1 = s18; } /* 0x24488: vmoveq.f32 s1, s18 */
    if (z) { goto L244de; } /* 0x2448c: beq 0x244de */
    flags_sub(r0, 0x2, &n, &z, &c, &v); /* 0x2448e: cmp r0, #0x2 */
    ; /* 0x24490: it eq */
    if (z) { s1 = 3.000000e+00f; } /* 0x24492: vmoveq.f32 s1, #3.000000e+00 */
    if (z) { goto L244de; } /* 0x24496: beq 0x244de */
    flags_sub(r0, 0x3, &n, &z, &c, &v); /* 0x24498: cmp r0, #0x3 */
    ; /* 0x2449a: it eq */
    if (z) { s1 = 0x1.5555540000000p+0f; } /* 0x2449c: vldreq s1, [pc, #556] */
    if (z) { goto L244de; } /* 0x244a0: beq 0x244de */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x244a2: cmp r0, #0x4 */
    if (z) { goto L244da; } /* 0x244a4: beq 0x244da */
    flags_sub(r0, 0x5, &n, &z, &c, &v); /* 0x244a6: cmp r0, #0x5 */
    ; /* 0x244a8: it eq */
    if (z) { s1 = 1.500000e+00f; } /* 0x244aa: vmoveq.f32 s1, #1.500000e+00 */
    if (z) { goto L244de; } /* 0x244ae: beq 0x244de */
    flags_sub(r0, 0x6, &n, &z, &c, &v); /* 0x244b0: cmp r0, #0x6 */
    ; /* 0x244b2: it eq */
    if (z) { s1 = 0x1.5555560000000p-1f; } /* 0x244b4: vldreq s1, [pc, #536] */
    if (z) { goto L244de; } /* 0x244b8: beq 0x244de */
    flags_sub(r0, 0x7, &n, &z, &c, &v); /* 0x244ba: cmp r0, #0x7 */
    ; /* 0x244bc: it eq */
    if (z) { s1 = s17; } /* 0x244be: vmoveq.f32 s1, s17 */
    if (z) { goto L244de; } /* 0x244c2: beq 0x244de */
    flags_sub(r0, 0x8, &n, &z, &c, &v); /* 0x244c4: cmp r0, #0x8 */
    ; /* 0x244c6: it eq */
    if (z) { s1 = s7; } /* 0x244c8: vmoveq.f32 s1, s7 */
    if (z) { goto L244de; } /* 0x244cc: beq 0x244de */
    flags_sub(r0, 0x9, &n, &z, &c, &v); /* 0x244ce: cmp r0, #0x9 */
    ; /* 0x244d0: ite eq */
    if (z) { s1 = 0x1.5555540000000p-2f; } /* 0x244d2: vldreq s1, [pc, #512] */
    if (!z) { flags_sub(r0, 0xa, &n, &z, &c, &v); } /* 0x244d6: cmpne r0, #0xa */
    if (z) { goto L244de; } /* 0x244d8: beq 0x244de */
L244da: s1 = s16; /* 0x244da: vmov.f32 s1, s16 */
L244de: s4 = from_bits(r2); /* 0x244de: vmov s4, r2 */
    s7 = 0x1.60cccc0000000p+5f; /* 0x244e2: vldr s7, [pc, #500] */
    s4 = (float)to_bits(s4); /* 0x244e6: vcvt.f32.u32 s4, s4 */
    s4 = (s4 * s7); /* 0x244ea: vmul.f32 s4, s4, s7 */
    s1 = (s4 * s1); /* 0x244ee: vmul.f32 s1, s4, s1 */
    s4 = (s16 / s1); /* 0x244f2: vdiv.f32 s4, s16, s1 */
    goto L24358; /* 0x244f6: b 0x24358 */
L244f8: r0 = to_bits(s2); /* 0x244f8: vmov r0, s2 */
    flags_sub(r0, 0x3f800000, &n, &z, &c, &v); /* 0x244fc: cmp.w r0, #0x3f800000 */
    if (z) { goto L2455e; } /* 0x24500: beq 0x2455e */
    r0 = to_bits(s2); /* 0x24502: vmov r0, s2 */
    flags_sub(r0, 0x40000000, &n, &z, &c, &v); /* 0x24506: cmp.w r0, #0x40000000 */
    if (z) { goto L2459e; } /* 0x2450a: beq 0x2459e */
    r0 = to_bits(s2); /* 0x2450c: vmov r0, s2 */
    flags_sub(r0, r11, &n, &z, &c, &v); /* 0x24510: cmp r0, r11 */
    if (!z) { goto L24606; } /* 0x24512: bne 0x24606 */
    s0 = 0x1.921fb60000000p+1f; /* 0x24514: vldr s0, [pc, #452] */
    s0 = (s1 * s0); /* 0x24518: vmul.f32 s0, s1, s0 */
    s1 = *(float *)(r4 + (0)); /* 0x2451c: vldr s1, [r4] */
    s0 = (s0 * s1); /* 0x24520: vmul.f32 s0, s0, s1 */
    s0 = stock_lfo_tan(s0); /* 0x24524: bl 0x23e08 */
    s0 = stock_lfo_atan(s0); /* 0x24528: bl 0x23b18 */
    s1 = 0x1.45f3060000000p-1f; /* 0x2452c: vldr s1, [pc, #432] */
    s0 = (s0 * s1); /* 0x24530: vmul.f32 s0, s0, s1 */
    s1 = 0x1.9000000000000p+5f; /* 0x24534: vldr s1, [pc, #428] */
    r1 = *(AliasWord *)(r4 + (0xc)); /* 0x24538: ldr r1, [r4, #0xc] */
    flags_add(r1, 0x1, &n, &z, &c, &v); r0 = r1 + (0x1); /* 0x2453a: adds r0, r1, #0x1 */
    s2 = from_bits(r0); /* 0x2453c: vmov s2, r0 */
    r1 = r10 + (((uint32_t)r1 << 2)); /* 0x24540: add.w r1, r10, r1, lsl #2 */
    s3 = (float)(int32_t)to_bits(s2); /* 0x24544: vcvt.f32.s32 s3, s2 */
    s2 = *(float *)(r1 + (0)); /* 0x24548: vldr s2, [r1] */
    *(float *)(r1 + (0)) = s0; /* 0x2454c: vstr s0, [r1] */
    *(AliasWord *)(r4 + (0xc)) = r0; /* 0x24550: str r0, [r4, #0xc] */
    fn = (s3 < s1); fz = (s3 == s1); fv = (s3 != s3 || s1 != s1); fc = !fn; /* 0x24552: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24556: vmrs APSR_nzcv, fpscr */
    if (n != v) { goto L245f2; } /* 0x2455a: blt 0x245f2 */
    goto L245ee; /* 0x2455c: b 0x245ee */
L2455e: s0 = (s1 * s19); /* 0x2455e: vmul.f32 s0, s1, s19 */
    s1 = *(float *)(r4 + (0)); /* 0x24562: vldr s1, [r4] */
    s0 = (s0 * s1); /* 0x24566: vmul.f32 s0, s0, s1 */
    s0 = stock_lfo(s0, false); /* 0x2456a: bl 0x23c78 */
    s0 = stock_lfo_asin(s0); /* 0x2456e: bl 0x239ec */
    s1 = 0x1.45f3060000000p-1f; /* 0x24572: vldr s1, [pc, #364] */
    s0 = (s0 * s1); /* 0x24576: vmul.f32 s0, s0, s1 */
    r0 = to_bits(s0); /* 0x2457a: vmov r0, s0 */
    flags_sub(r0, 0x3f000000, &n, &z, &c, &v); /* 0x2457e: cmp.w r0, #0x3f000000 */
    ; /* 0x24582: it gt */
    if (!z && n == v) { s0 = s17; } /* 0x24584: vmovgt.f32 s0, s17 */
    if (!z && n == v) { goto L24598; } /* 0x24588: bgt 0x24598 */
    r0 = to_bits(s0); /* 0x2458a: vmov r0, s0 */
    flags_sub(r0, 0xbf000000, &n, &z, &c, &v); /* 0x2458e: cmp.w r0, #0xbf000000 */
    ; /* 0x24592: it hi */
    if (c && !z) { s0 = -5.000000e-01f; } /* 0x24594: vmovhi.f32 s0, #-5.000000e-01 */
L24598: s0 = (s0 * s18); /* 0x24598: vmul.f32 s0, s0, s18 */
    goto L24606; /* 0x2459c: b 0x24606 */
L2459e: s0 = (s1 * s19); /* 0x2459e: vmul.f32 s0, s1, s19 */
    s1 = *(float *)(r4 + (0)); /* 0x245a2: vldr s1, [r4] */
    s0 = (s0 * s1); /* 0x245a6: vmul.f32 s0, s0, s1 */
    s0 = stock_lfo(s0, false); /* 0x245aa: bl 0x23c78 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x245ae: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x245b2: vmrs APSR_nzcv, fpscr */
    ; /* 0x245b6: ite gt */
    if (!z && n == v) { r0 = 0x1; } /* 0x245b8: movgt r0, #0x1 */
    if (z || n != v) { r0 = 0xffffffff; } /* 0x245ba: movle.w r0, #0xffffffff */
    s0 = from_bits(r0); /* 0x245be: vmov s0, r0 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x245c2: vcvt.f32.s32 s0, s0 */
    s1 = 0x1.9000000000000p+5f; /* 0x245c6: vldr s1, [pc, #284] */
    r1 = *(AliasWord *)(r4 + (0xc)); /* 0x245ca: ldr r1, [r4, #0xc] */
    flags_add(r1, 0x1, &n, &z, &c, &v); r0 = r1 + (0x1); /* 0x245cc: adds r0, r1, #0x1 */
    s2 = from_bits(r0); /* 0x245ce: vmov s2, r0 */
    r1 = r10 + (((uint32_t)r1 << 2)); /* 0x245d2: add.w r1, r10, r1, lsl #2 */
    s3 = (float)(int32_t)to_bits(s2); /* 0x245d6: vcvt.f32.s32 s3, s2 */
    s2 = *(float *)(r1 + (0)); /* 0x245da: vldr s2, [r1] */
    *(float *)(r1 + (0)) = s0; /* 0x245de: vstr s0, [r1] */
    *(AliasWord *)(r4 + (0xc)) = r0; /* 0x245e2: str r0, [r4, #0xc] */
    fn = (s3 < s1); fz = (s3 == s1); fv = (s3 != s3 || s1 != s1); fc = !fn; /* 0x245e4: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x245e8: vmrs APSR_nzcv, fpscr */
    if (n != v) { goto L245f2; } /* 0x245ec: blt 0x245f2 */
L245ee: r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x245ee: movs r0, #0x0 */
    *(AliasWord *)(r4 + (0xc)) = r0; /* 0x245f0: str r0, [r4, #0xc] */
L245f2: s3 = *(float *)(r4 + (16)); /* 0x245f2: vldr s3, [r4, #16] */
    s2 = (s3 - s2); /* 0x245f6: vsub.f32 s2, s3, s2 */
    s2 = (s2 + s0); /* 0x245fa: vadd.f32 s2, s2, s0 */
    *(float *)(r4 + (16)) = s2; /* 0x245fe: vstr s2, [r4, #16] */
    s0 = (s2 / s1); /* 0x24602: vdiv.f32 s0, s2, s1 */
L24606: s1 = *(float *)(r4 + (0)); /* 0x24606: vldr s1, [r4] */
    s1 = (s1 + s16); /* 0x2460a: vadd.f32 s1, s1, s16 */
    *(float *)(r4 + (0)) = s1; /* 0x2460e: vstr s1, [r4] */
    fn = (s1 < s30); fz = (s1 == s30); fv = (s1 != s1 || s30 != s30); fc = !fn; /* 0x24612: vcmpe.f32 s1, s30 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24616: vmrs APSR_nzcv, fpscr */
    ; /* 0x2461a: itt ge */
    if (n == v) { s1 = 0x0.0p+0f; } /* 0x2461c: vldrge s1, [pc, #200] */
    if (n == v) { *(float *)(r4 + (0)) = s1; } /* 0x24620: vstrge s1, [r4] */
    s1 = *(float *)(r4 + (64)); /* 0x24624: vldr s1, [r4, #64] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24628: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2462c: vmrs APSR_nzcv, fpscr */
    if (!z && n == v) { goto L2472e; } /* 0x24630: bgt 0x2472e */
    ; /* 0x24632: nop  */
L24634: s2 = -(s1); /* 0x24634: vneg.f32 s2, s1 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x24638: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2463c: vmrs APSR_nzcv, fpscr */
    if (!c) { goto L24730; } /* 0x24640: blo 0x24730 */
L24642: s4 = (s16 / s1); /* 0x24642: vdiv.f32 s4, s16, s1 */
    s2 = *(float *)(r4 + (24)); /* 0x24646: vldr s2, [r4, #24] */
    r0 = (uintptr_t)((uint8_t *)state + 300); /* 0x2464a: ldr r0, [pc, #0xa0] */
    s3 = *(float *)(r4 + (40)); /* 0x2464c: vldr s3, [r4, #40] */
    s1 = (s16 - s2); /* 0x24650: vsub.f32 s1, s16, s2 */
    r12 = r0 - (0x18); /* 0x24654: sub.w r12, r0, #0x18 */
    r1 = r0 + (0xc); /* 0x24658: add.w r1, r0, #0xc */
    lr = r0 - (0xc); /* 0x2465c: sub.w lr, r0, #0xc */
    r2 = r0 + (0x18); /* 0x24660: add.w r2, r0, #0x18 */
    r3 = r0 + (0x24); /* 0x24664: add.w r3, r0, #0x24 */
    s0 = (s4 * s0); /* 0x24668: vmul.f32 s0, s4, s0 */
    s4 = (s1 * s28); /* 0x2466c: vmul.f32 s4, s1, s28 */
    s5 = (s0 + s16); /* 0x24670: vadd.f32 s5, s0, s16 */
    s1 = (s5 * s17); /* 0x24674: vmul.f32 s1, s5, s17 */
    s1 = (s28 * s1); /* 0x24678: vmul.f32 s1, s28, s1 */
    goto L246f0; /* 0x2467c: b 0x246f0 */
L246f0: s4 = s4 + (s1 * s2); /* 0x246f0: vmla.f32 s4, s1, s2 */
    s2 = (s4 * s3); /* 0x246f4: vmul.f32 s2, s4, s3 */
    *(float *)(r0 + (0)) = s2; /* 0x246f8: vstr s2, [r0] */
    s1 = *(float *)(r12 + (0)); /* 0x246fc: vldr s1, [r12] */
    s4 = *(float *)(r0 + (4)); /* 0x24700: vldr s4, [r0, #4] */
    s5 = *(float *)(r12 + (4)); /* 0x24704: vldr s5, [r12, #4] */
    s1 = (s2 * s1); /* 0x24708: vmul.f32 s1, s2, s1 */
    s11 = *(float *)(r0 + (8)); /* 0x2470c: vldr s11, [r0, #8] */
    s6 = *(float *)(r12 + (8)); /* 0x24710: vldr s6, [r12, #8] */
    s7 = *(float *)(r1 + (4)); /* 0x24714: vldr s7, [r1, #4] */
    s8 = *(float *)(lr + (4)); /* 0x24718: vldr s8, [lr, #4] */
    s12 = *(float *)(r1 + (8)); /* 0x2471c: vldr s12, [r1, #8] */
    s9 = *(float *)(lr + (8)); /* 0x24720: vldr s9, [lr, #8] */
    s10 = *(float *)(lr + (0)); /* 0x24724: vldr s10, [lr] */
    s3 = s1; /* 0x24728: vmov.f32 s3, s1 */
    goto L24732; /* 0x2472c: b 0x24732 */
L2472e: goto L247b6; /* 0x2472e: b 0x247b6 */
L24730: goto L247bc; /* 0x24730: b 0x247bc */
L24732: s3 = s3 + (s4 * s5); /* 0x24732: vmla.f32 s3, s4, s5 */
    s3 = s3 + (s11 * s6); /* 0x24736: vmla.f32 s3, s11, s6 */
    s3 = s3 - (s7 * s8); /* 0x2473a: vmls.f32 s3, s7, s8 */
    s3 = s3 - (s12 * s9); /* 0x2473e: vmls.f32 s3, s12, s9 */
    s11 = (s3 / s10); /* 0x24742: vdiv.f32 s11, s3, s10 */
    *(float *)(r1 + (0)) = s11; /* 0x24746: vstr s11, [r1] */
    *(float *)(r0 + (8)) = s4; /* 0x2474a: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x2474e: vstr s2, [r0, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x24752: vstr s7, [r1, #8] */
    *(float *)(r1 + (4)) = s11; /* 0x24756: vstr s11, [r1, #4] */
    *(float *)(r2 + (0)) = s2; /* 0x2475a: vstr s2, [r2] */
    s7 = *(float *)(r2 + (4)); /* 0x2475e: vldr s7, [r2, #4] */
    s12 = *(float *)(r2 + (8)); /* 0x24762: vldr s12, [r2, #8] */
    s3 = *(float *)(r3 + (4)); /* 0x24766: vldr s3, [r3, #4] */
    s1 = s1 + (s7 * s5); /* 0x2476a: vmla.f32 s1, s7, s5 */
    s4 = (s11 * s18); /* 0x2476e: vmul.f32 s4, s11, s18 */
    s11 = *(float *)(r3 + (8)); /* 0x24772: vldr s11, [r3, #8] */
    s1 = s1 + (s12 * s6); /* 0x24776: vmla.f32 s1, s12, s6 */
    s1 = s1 - (s3 * s8); /* 0x2477a: vmls.f32 s1, s3, s8 */
    s1 = s1 - (s11 * s9); /* 0x2477e: vmls.f32 s1, s11, s9 */
    s5 = (s1 / s10); /* 0x24782: vdiv.f32 s5, s1, s10 */
    *(float *)(r3 + (0)) = s5; /* 0x24786: vstr s5, [r3] */
    *(float *)(r2 + (8)) = s7; /* 0x2478a: vstr s7, [r2, #8] */
    *(float *)(r2 + (4)) = s2; /* 0x2478e: vstr s2, [r2, #4] */
    s1 = (s5 * s18); /* 0x24792: vmul.f32 s1, s5, s18 */
    *(float *)(r3 + (8)) = s3; /* 0x24796: vstr s3, [r3, #8] */
    *(float *)(r3 + (4)) = s5; /* 0x2479a: vstr s5, [r3, #4] */
    *(float *)(r6 + (0)) = s4; /* 0x2479e: vstr s4, [r6] */
    *(float *)(r6 + (4)) = s1; /* 0x247a2: vstr s1, [r6, #4] */
L247a6: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x247a6: adds r5, r5, #0x2 */
    flags_sub(r5, r7, &n, &z, &c, &v); /* 0x247a8: cmp r5, r7 */
    if (n != v) { goto L243c0; } /* 0x247aa: blt.w 0x243c0 */
    ; /* 0x247ae: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x247b2: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
L247b6: s0 = s1; /* 0x247b6: vmov.f32 s0, s1 */
    goto L24634; /* 0x247ba: b 0x24634 */
L247bc: s0 = s2; /* 0x247bc: vmov.f32 s0, s2 */
    goto L24642; /* 0x247c0: b 0x24642 */
}

AMPERO_EFFECT(init, process);
