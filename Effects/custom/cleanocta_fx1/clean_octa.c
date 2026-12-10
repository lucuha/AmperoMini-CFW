/* C transcription of CleanOcta. Stock FX1 SHA-256: e27dfbf4b3c04ec75429eb8a95bab20dfff74128b264762d363fb8a92af27059 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[40];

static const float knob_curve[] = {
    0x1.0101020000000p-8f,
};
static const uint32_t pitch_window[] = {
    0x00000000u, 0x00000193u, 0x00000326u, 0x000004b8u, 0x0000064bu, 0x000007ddu, 0x0000096fu, 0x00000b01u,
    0x00000c92u, 0x00000e23u, 0x00000fb3u, 0x00001143u, 0x000012d1u, 0x00001460u, 0x000015edu, 0x00001779u,
    0x00001905u, 0x00001a90u, 0x00001c19u, 0x00001da2u, 0x00001f29u, 0x000020afu, 0x00002234u, 0x000023b8u,
    0x0000253au, 0x000026bbu, 0x0000283au, 0x000029b8u, 0x00002b34u, 0x00002caeu, 0x00002e27u, 0x00002f9eu,
    0x00003113u, 0x00003286u, 0x000033f7u, 0x00003567u, 0x000036d4u, 0x0000383fu, 0x000039a8u, 0x00003b0eu,
    0x00003c72u, 0x00003dd4u, 0x00003f34u, 0x00004091u, 0x000041ecu, 0x00004344u, 0x00004499u, 0x000045ecu,
    0x0000473cu, 0x0000488au, 0x000049d4u, 0x00004b1cu, 0x00004c61u, 0x00004da3u, 0x00004ee1u, 0x0000501du,
    0x00005156u, 0x0000528bu, 0x000053beu, 0x000054edu, 0x00005619u, 0x00005741u, 0x00005866u, 0x00005988u,
    0x00005aa6u, 0x00005bc1u, 0x00005cd8u, 0x00005debu, 0x00005efbu, 0x00006008u, 0x00006110u, 0x00006215u,
    0x00006316u, 0x00006413u, 0x0000650cu, 0x00006602u, 0x000066f3u, 0x000067e1u, 0x000068cau, 0x000069afu,
    0x00006a91u, 0x00006b6eu, 0x00006c47u, 0x00006d1bu, 0x00006decu, 0x00006eb8u, 0x00006f80u, 0x00007044u,
    0x00007103u, 0x000071beu, 0x00007275u, 0x00007327u, 0x000073d5u, 0x0000747eu, 0x00007523u, 0x000075c3u,
    0x0000765fu, 0x000076f6u, 0x00007788u, 0x00007816u, 0x0000789fu, 0x00007923u, 0x000079a3u, 0x00007a1eu,
    0x00007a95u, 0x00007b06u, 0x00007b73u, 0x00007bdbu, 0x00007c3fu, 0x00007c9du, 0x00007cf7u, 0x00007d4bu,
    0x00007d9bu, 0x00007de7u, 0x00007e2du, 0x00007e6eu, 0x00007eabu, 0x00007ee2u, 0x00007f15u, 0x00007f43u,
    0x00007f6bu, 0x00007f8fu, 0x00007faeu, 0x00007fc8u, 0x00007fddu, 0x00007fedu, 0x00007ff8u, 0x00007fffu,
    0x00007fffu, 0x00007ffcu, 0x00007ff3u, 0x00007fe6u, 0x00007fd3u, 0x00007fbcu, 0x00007f9fu, 0x00007f7eu,
    0x00007f58u, 0x00007f2cu, 0x00007efcu, 0x00007ec7u, 0x00007e8du, 0x00007e4eu, 0x00007e0au, 0x00007dc2u,
    0x00007d74u, 0x00007d22u, 0x00007ccau, 0x00007c6eu, 0x00007c0du, 0x00007ba8u, 0x00007b3du, 0x00007aceu,
    0x00007a5au, 0x000079e1u, 0x00007964u, 0x000078e2u, 0x0000785bu, 0x000077cfu, 0x0000773fu, 0x000076abu,
    0x00007611u, 0x00007573u, 0x000074d1u, 0x0000742au, 0x0000737fu, 0x000072cfu, 0x0000721au, 0x00007161u,
    0x000070a4u, 0x00006fe3u, 0x00006f1du, 0x00006e53u, 0x00006d84u, 0x00006cb2u, 0x00006bdbu, 0x00006b00u,
    0x00006a20u, 0x0000693du, 0x00006856u, 0x0000676au, 0x0000667bu, 0x00006587u, 0x00006490u, 0x00006395u,
    0x00006296u, 0x00006193u, 0x0000608cu, 0x00005f82u, 0x00005e74u, 0x00005d62u, 0x00005c4du, 0x00005b34u,
    0x00005a17u, 0x000058f7u, 0x000057d4u, 0x000056adu, 0x00005583u, 0x00005456u, 0x00005325u, 0x000051f1u,
    0x000050bau, 0x00004f80u, 0x00004e42u, 0x00004d02u, 0x00004bbfu, 0x00004a78u, 0x0000492fu, 0x000047e3u,
    0x00004695u, 0x00004543u, 0x000043efu, 0x00004298u, 0x0000413fu, 0x00003fe3u, 0x00003e85u, 0x00003d24u,
    0x00003bc1u, 0x00003a5bu, 0x000038f3u, 0x0000378au, 0x0000361du, 0x000034afu, 0x0000333fu, 0x000031cdu,
    0x00003059u, 0x00002ee3u, 0x00002d6bu, 0x00002bf1u, 0x00002a76u, 0x000028f9u, 0x0000277bu, 0x000025fbu,
    0x00002479u, 0x000022f6u, 0x00002172u, 0x00001fecu, 0x00001e66u, 0x00001cdeu, 0x00001b55u, 0x000019cbu,
    0x0000183fu, 0x000016b3u, 0x00001526u, 0x00001399u, 0x0000120au, 0x0000107bu, 0x00000eebu, 0x00000d5bu,
    0x00000bcau, 0x00000a38u, 0x000008a6u, 0x00000714u, 0x00000582u, 0x000003efu, 0x0000025cu, 0x000000c9u,
    0x00000000u, 0xffffff37u,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s2 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x239a4: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r3 = *(uint16_t *)(r0 + (0)); /* 0x239a8: ldrh r3, [r0] */
    r5 = 0x0; z = (r5 == 0); n = ((int32_t)r5 < 0); /* 0x239aa: movs r5, #0x0 */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x239ac: ldr r2, [pc, #0xd4] */
    r12 = 0x1000; /* 0x239ae: mov.w r12, #0x1000 */
    s0 = from_bits(r3); /* 0x239b2: vmov s0, r3 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x239b6: ldr r1, [pc, #0xd0] */
    r10 = 0x80000; /* 0x239b8: mov.w r10, #0x80000 */
    s1 = *(float *)(r2 + (0)); /* 0x239bc: vldr s1, [r2] */
    s0 = (float)to_bits(s0); /* 0x239c0: vcvt.f32.u32 s0, s0 */
    s2 = 0x1.1cf4440000000p-4f; /* 0x239c4: vldr s2, [pc, #204] */
    r7 = 0x00055555u; /* 0x239c8: ldr r7, [pc, #0xd0] */
    r11 = r1 + (0x20); /* 0x239ca: add.w r11, r1, #0x20 */
    r4 = r5; /* 0x239ce: mov r4, r5 */
    s0 = (s0 * s1); /* 0x239d0: vmul.f32 s0, s0, s1 */
    r9 = (uint32_t)r7 << 1; /* 0x239d4: lsl.w r9, r7, #0x1 */
    *(float *)(r1 + (12)) = s0; /* 0x239d8: vstr s0, [r1, #12] */
    r3 = *(uint16_t *)(r0 + (0x2)); /* 0x239dc: ldrh r3, [r0, #0x2] */
    s0 = from_bits(r3); /* 0x239de: vmov s0, r3 */
    r3 = r1 + (0x38); /* 0x239e2: add.w r3, r1, #0x38 */
    s0 = (float)to_bits(s0); /* 0x239e6: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x239ea: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (20)) = s0; /* 0x239ee: vstr s0, [r1, #20] */
    r0 = *(uint16_t *)(r0 + (0x4)); /* 0x239f2: ldrh r0, [r0, #0x4] */
    s0 = from_bits(r0); /* 0x239f4: vmov s0, r0 */
    r0 = (uintptr_t)((uint8_t *)state + 104); /* 0x239f8: ldr r0, [pc, #0x9c] */
    s0 = (float)to_bits(s0); /* 0x239fa: vcvt.f32.u32 s0, s0 */
    r2 = r0 + (0x10); /* 0x239fe: add.w r2, r0, #0x10 */
    r6 = r0 - (0x28); /* 0x23a02: sub.w r6, r0, #0x28 */
    r8 = r0 - (0x10); /* 0x23a06: sub.w r8, r0, #0x10 */
    s0 = (s0 * s1); /* 0x23a0a: vmul.f32 s0, s0, s1 */
    s1 = 0x1.11cf440000000p-1f; /* 0x23a0e: vldr s1, [pc, #124] */
    *(float *)(r1 + (28)) = s0; /* 0x23a12: vstr s0, [r1, #28] */
    *(float *)(r3 + (0)) = s1; /* 0x23a16: vstr s1, [r3] */
    *(float *)(r3 + (4)) = s1; /* 0x23a1a: vstr s1, [r3, #4] */
    flags_add(r1, 0x4, &n, &z, &c, &v); r3 = r1 + (0x4); /* 0x23a1e: adds r3, r1, #0x4 */
    s0 = 0x0.0p+0f; /* 0x23a20: vldr s0, [pc, #108] */
    *(float *)(r3 + (0)) = s2; /* 0x23a24: vstr s2, [r3] */
    *(float *)(r0 + (4)) = s0; /* 0x23a28: vstr s0, [r0, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x23a2c: vstr s0, [r0] */
    *(float *)(r0 + (12)) = s0; /* 0x23a30: vstr s0, [r0, #12] */
    *(float *)(r0 + (8)) = s0; /* 0x23a34: vstr s0, [r0, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x23a38: vstr s0, [r2, #4] */
    *(float *)(r2 + (0)) = s0; /* 0x23a3c: vstr s0, [r2] */
    *(float *)(r2 + (12)) = s0; /* 0x23a40: vstr s0, [r2, #12] */
    *(float *)(r2 + (8)) = s0; /* 0x23a44: vstr s0, [r2, #8] */
    *(AliasWord *)(r1 + (0)) = r12; /* 0x23a48: str.w r12, [r1] */
L23a4c: r1 = 0x4000; /* 0x23a4c: mov.w r1, #0x4000 */
    r0 = (uintptr_t)((uint8_t *)state + 40); /* 0x23a50: ldr r0, [pc, #0x4c] */
    *(AliasWord *)(r11 + (((uint32_t)r4 << 2))) = r5; /* 0x23a52: str.w r5, [r11, r4, lsl #2] */
    *(AliasWord *)(r0 + (((uint32_t)r4 << 2))) = r5; /* 0x23a56: str.w r5, [r0, r4, lsl #2] */
    r0 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x23a5a: ldr r0, [pc, #0x48] */
    memset((void*)r0, 0, r1); /* 0x23a5c: bl 0x238b2 */
    r0 = r4 + (((uint32_t)r4 << 1)); /* 0x23a60: add.w r0, r4, r4, lsl #1 */
    r1 = r6 + (((uint32_t)r0 << 2)); /* 0x23a64: add.w r1, r6, r0, lsl #2 */
    *(AliasWord *)(r6 + (((uint32_t)r0 << 2))) = r5; /* 0x23a68: str.w r5, [r6, r0, lsl #2] */
    r0 = r8 + (((uint32_t)r4 << 3)); /* 0x23a6c: add.w r0, r8, r4, lsl #3 */
    flags_add(r4, 0x1, &n, &z, &c, &v); r4 = r4 + (0x1); /* 0x23a70: adds r4, r4, #0x1 */
    { const uintptr_t pair = r1 + (4); *(AliasWord *)pair = r7; *(AliasWord *)(pair + 4) = r9; } /* 0x23a72: strd r7, r9, [r1, #4] */
    flags_sub(r4, 0x2, &n, &z, &c, &v); /* 0x23a76: cmp r4, #0x2 */
    { const uintptr_t pair = r0 + (0); *(AliasWord *)pair = r5; *(AliasWord *)(pair + 4) = r10; } /* 0x23a78: strd r5, r10, [r0] */
    if (n != v) { goto L23a4c; } /* 0x23a7c: blt 0x23a4c */
    return; /* 0x23a7e: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23aa8: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23aac: ldr r1, [pc, #0x2fc] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x23aae: ldr r0, [pc, #0x300] */
    ; /* 0x23ab0: vpush {d8} */
    r3 = *(uint16_t *)(r2 + (0)); /* 0x23ab4: ldrh r3, [r2] */
    r12 = count;
    flags_sub(r12, 0x0, &n, &z, &c, &v); /* 0x23aba: cmp.w r12, #0x0 */
    s11 = 0x0.0p+0f; /* 0x23abe: vldr s11, [pc, #756] */
    s0 = from_bits(r3); /* 0x23ac2: vmov s0, r3 */
    s1 = *(float *)(r1 + (0)); /* 0x23ac6: vldr s1, [r1] */
    r9 = 0x0; /* 0x23aca: mov.w r9, #0x0 */
    s0 = (float)to_bits(s0); /* 0x23ace: vcvt.f32.u32 s0, s0 */
    s9 = (s0 * s1); /* 0x23ad2: vmul.f32 s9, s0, s1 */
    *(float *)(r0 + (8)) = s9; /* 0x23ad6: vstr s9, [r0, #8] */
    r3 = *(uint16_t *)(r2 + (0x2)); /* 0x23ada: ldrh r3, [r2, #0x2] */
    s0 = from_bits(r3); /* 0x23adc: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x23ae0: vcvt.f32.u32 s0, s0 */
    s8 = (s0 * s1); /* 0x23ae4: vmul.f32 s8, s0, s1 */
    *(float *)(r0 + (16)) = s8; /* 0x23ae8: vstr s8, [r0, #16] */
    r2 = *(uint16_t *)(r2 + (0x4)); /* 0x23aec: ldrh r2, [r2, #0x4] */
    s0 = from_bits(r2); /* 0x23aee: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x23af2: vcvt.f32.u32 s0, s0 */
    s7 = (s0 * s1); /* 0x23af6: vmul.f32 s7, s0, s1 */
    *(float *)(r0 + (24)) = s7; /* 0x23afa: vstr s7, [r0, #24] */
    *(float *)(r0 + (12)) = s9; /* 0x23afe: vstr s9, [r0, #12] */
    *(float *)(r0 + (20)) = s8; /* 0x23b02: vstr s8, [r0, #20] */
    *(float *)(r0 + (28)) = s7; /* 0x23b06: vstr s7, [r0, #28] */
    ; /* 0x23b0a: ittt le */
    ; /* 0x23b0c: vpople {d8} */
    if (z || n != v) { return; } /* 0x23b12: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s4 = 0x1.0000000000000p+7f; /* 0x23b16: vldr s4, [pc, #672] */
    s12 = 0x1.0000000000000p+8f; /* 0x23b1a: vldr s12, [pc, #672] */
    s5 = -0x1.0000000000000p+8f; /* 0x23b1e: vldr s5, [pc, #672] */
    r1 = (uintptr_t)((uint8_t *)state + 32); /* 0x23b22: ldr r1, [pc, #0x2a0] */
    r11 = (uintptr_t)((const uint8_t *)pitch_window + 0); /* 0x23b24: ldr.w r11, [pc, #0x2a0] */
    s13 = 0x1.0000000000000p-15f; /* 0x23b28: vldr s13, [pc, #672] */
    r12 = *(AliasWord *)(r0 + (0)); /* 0x23b2c: ldr.w r12, [r0] */
    s14 = 1.500000e+00f; /* 0x23b30: vmov.f32 s14, #1.500000e+00 */
L23b34: r0 = (uintptr_t)on;
    r0 = *(uint8_t *)(r0 + (0)); /* 0x23b36: ldrb r0, [r0] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23b38: cmp r0, #0x0 */
    if (z) { goto L23d94; } /* 0x23b3a: beq.w 0x23d94 */
    r4 = (uintptr_t)((uint8_t *)state + 40); /* 0x23b3e: ldr r4, [pc, #0x290] */
    r0 = (uintptr_t)data;
    r5 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x23b42: ldr r5, [pc, #0x290] */
    lr = r0 + (((uint32_t)r9 << 2)); /* 0x23b44: add.w lr, r0, r9, lsl #2 */
    r3 = *(AliasWord *)(r4 + (0)); /* 0x23b48: ldr r3, [r4] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x23b4a: movs r0, #0x0 */
    s10 = *(float *)(lr + (0)); /* 0x23b4c: vldr s10, [lr] */
    s0 = s11; /* 0x23b50: vmov.f32 s0, s11 */
    r6 = r5 + (((uint32_t)r3 << 2)); /* 0x23b54: add.w r6, r5, r3, lsl #2 */
    r2 = r0; /* 0x23b58: mov r2, r0 */
    flags_add(r3, 0x1, &n, &z, &c, &v); r3 = r3 + (0x1); /* 0x23b5a: adds r3, r3, #0x1 */
    *(float *)(r6 + (0)) = s10; /* 0x23b5c: vstr s10, [r6] */
    flags_sub(r3, r12, &n, &z, &c, &v); /* 0x23b60: cmp r3, r12 */
    *(AliasWord *)(r4 + (0)) = r3; /* 0x23b62: str r3, [r4] */
    s2 = s12; /* 0x23b64: vmov.f32 s2, s12 */
    s1 = s0; /* 0x23b68: vmov.f32 s1, s0 */
    ; /* 0x23b6c: itt ge */
    if (n == v) { r3 = 0x0; } /* 0x23b6e: movge r3, #0x0 */
    if (n == v) { *(AliasWord *)(r4 + (0)) = r3; } /* 0x23b70: strge r3, [r4] */
    r6 = (uintptr_t)((uint8_t *)state + 48); /* 0x23b72: ldr r6, [pc, #0x264] */
    r7 = r0 + (((uint32_t)r0 << 1)); /* 0x23b74: add.w r7, r0, r0, lsl #1 */
    r3 = (uintptr_t)((uint8_t *)state + 64); /* 0x23b78: ldr r3, [pc, #0x260] */
    *(float *)(r6 + (0)) = s4; /* 0x23b7a: vstr s4, [r6] */
    r8 = *(AliasWord *)(r4 + (((uint32_t)r0 << 2))); /* 0x23b7e: ldr.w r8, [r4, r0, lsl #2] */
    r3 = r3 + (((uint32_t)r7 << 2)); /* 0x23b82: add.w r3, r3, r7, lsl #2 */
    r4 = r5 + (((uint32_t)r0 << 14)); /* 0x23b86: add.w r4, r5, r0, lsl #14 */
    ; /* 0x23b8a: nop  */
L23b8c: r5 = *(AliasWord *)(r3 + (((uint32_t)r2 << 2))); /* 0x23b8c: ldr.w r5, [r3, r2, lsl #2] */
    s3 = from_bits(r5); /* 0x23b90: vmov s3, r5 */
    s6 = (float)(int32_t)to_bits(s3); /* 0x23b94: vcvt.f32.s32 s6, s3 */
    s3 = s4; /* 0x23b98: vmov.f32 s3, s4 */
    s3 = (s6 + s3); /* 0x23b9c: vadd.f32 s3, s6, s3 */
    s3 = from_bits((uint32_t)truncate_signed(s3)); /* 0x23ba0: vcvt.s32.f32 s3, s3 */
    r5 = to_bits(s3); /* 0x23ba4: vmov r5, s3 */
    *(AliasWord *)(r3 + (((uint32_t)r2 << 2))) = r5; /* 0x23ba8: str.w r5, [r3, r2, lsl #2] */
    flags_sub(r5, 0x100000, &n, &z, &c, &v); /* 0x23bac: cmp.w r5, #0x100000 */
    ; /* 0x23bb0: it gt */
    if (!z && n == v) { r5 = r5 - (0x100000); } /* 0x23bb2: subgt.w r5, r5, #0x100000 */
    if (!z && n == v) { goto L23bc2; } /* 0x23bb6: bgt 0x23bc2 */
    flags_sub(r5, 0x0, &n, &z, &c, &v); /* 0x23bb8: cmp r5, #0x0 */
    ; /* 0x23bba: it lt */
    if (n != v) { r5 = r5 + (0x100000); } /* 0x23bbc: addlt.w r5, r5, #0x100000 */
    if (n == v) { goto L23bc6; } /* 0x23bc0: bge 0x23bc6 */
L23bc2: *(AliasWord *)(r3 + (((uint32_t)r2 << 2))) = r5; /* 0x23bc2: str.w r5, [r3, r2, lsl #2] */
L23bc6: flags_sub(r8, ((uint32_t)((int32_t)r5 >> 8)), &n, &z, &c, &v); r7 = r8 - (((uint32_t)((int32_t)r5 >> 8))); /* 0x23bc6: subs.w r7, r8, r5, asr #8 */
    r6 = r5; /* 0x23bca: mov r6, r5 */
    *(AliasWord *)(r1 + (((uint32_t)r0 << 2))) = r7; /* 0x23bcc: str.w r7, [r1, r0, lsl #2] */
    r5 = (uint8_t)r5; /* 0x23bd0: uxtb r5, r5 */
    ; /* 0x23bd2: itt mi */
    if (n) { r7 = r7 + (r12); } /* 0x23bd4: addmi r7, r12 */
    if (n) { *(AliasWord *)(r1 + (((uint32_t)r0 << 2))) = r7; } /* 0x23bd6: strmi.w r7, [r1, r0, lsl #2] */
    r10 = r4 + (((uint32_t)r7 << 2)); /* 0x23bda: add.w r10, r4, r7, lsl #2 */
    flags_sub(r7, 0x1, &n, &z, &c, &v); r7 = r7 - (0x1); /* 0x23bde: subs r7, r7, #0x1 */
    s6 = *(float *)(r10 + (0)); /* 0x23be0: vldr s6, [r10] */
    *(AliasWord *)(r1 + (((uint32_t)r0 << 2))) = r7; /* 0x23be4: str.w r7, [r1, r0, lsl #2] */
    ; /* 0x23be8: itt mi */
    if (n) { r7 = r7 + (r12); } /* 0x23bea: addmi r7, r12 */
    if (n) { *(AliasWord *)(r1 + (((uint32_t)r0 << 2))) = r7; } /* 0x23bec: strmi.w r7, [r1, r0, lsl #2] */
    s3 = from_bits(r5); /* 0x23bf0: vmov s3, r5 */
    r5 = r4 + (((uint32_t)r7 << 2)); /* 0x23bf4: add.w r5, r4, r7, lsl #2 */
    flags_add(r2, 0x1, &n, &z, &c, &v); r2 = r2 + (0x1); /* 0x23bf8: adds r2, r2, #0x1 */
    s15 = (float)(int32_t)to_bits(s3); /* 0x23bfa: vcvt.f32.s32 s15, s3 */
    s16 = (float)(int32_t)to_bits(s3); /* 0x23bfe: vcvt.f32.s32 s16, s3 */
    s3 = s2; /* 0x23c02: vmov.f32 s3, s2 */
    s3 = (s3 - s15); /* 0x23c06: vsub.f32 s3, s3, s15 */
    s15 = (s3 * s6); /* 0x23c0a: vmul.f32 s15, s3, s6 */
    s3 = *(float *)(r5 + (0)); /* 0x23c0e: vldr s3, [r5] */
    c = ((uint32_t)r6 >> 4) & 1; r5 = (int32_t)r6 >> 5; z = (r5 == 0); n = ((int32_t)r5 < 0); /* 0x23c12: asrs r5, r6, #0x5 */
    s15 = s15 + (s3 * s16); /* 0x23c14: vmla.f32 s15, s3, s16 */
    c = ((uint32_t)r5 >> 6) & 1; r6 = (int32_t)r5 >> 7; z = (r6 == 0); n = ((int32_t)r6 < 0); /* 0x23c18: asrs r6, r5, #0x7 */
    s3 = s2; /* 0x23c1a: vmov.f32 s3, s2 */
    r5 = r5 & (0x7f); /* 0x23c1e: and r5, r5, #0x7f */
    r7 = *(AliasWord *)(r11 + (((uint32_t)r6 << 2))); /* 0x23c22: ldr.w r7, [r11, r6, lsl #2] */
    r6 = r11 + (((uint32_t)r6 << 2)); /* 0x23c26: add.w r6, r11, r6, lsl #2 */
    r10 = 0x80 - (r5); /* 0x23c2a: rsb.w r10, r5, #0x80 */
    s6 = (s15 / s3); /* 0x23c2e: vdiv.f32 s6, s15, s3 */
    r6 = *(AliasWord *)(r6 + (0x4)); /* 0x23c32: ldr r6, [r6, #0x4] */
    r7 = r10 * (r7); /* 0x23c34: mul r7, r10, r7 */
    r5 = r6 * (r5); /* 0x23c38: mul r5, r6, r5 */
    c = ((uint32_t)r7 >> 6) & 1; r6 = (int32_t)r7 >> 7; z = (r6 == 0); n = ((int32_t)r6 < 0); /* 0x23c3c: asrs r6, r7, #0x7 */
    flags_sub(r2, 0x3, &n, &z, &c, &v); /* 0x23c3e: cmp r2, #0x3 */
    r5 = r6 + (((uint32_t)((int32_t)r5 >> 7))); /* 0x23c40: add.w r5, r6, r5, asr #7 */
    s3 = from_bits(r5); /* 0x23c44: vmov s3, r5 */
    s3 = (float)(int32_t)to_bits(s3); /* 0x23c48: vcvt.f32.s32 s3, s3 */
    s3 = (s6 * s3); /* 0x23c4c: vmul.f32 s3, s6, s3 */
    s0 = (s0 + s3); /* 0x23c50: vadd.f32 s0, s0, s3 */
    if (n != v) { goto L23b8c; } /* 0x23c54: blt 0x23b8c */
    r3 = (uintptr_t)((uint8_t *)state + 48); /* 0x23c56: ldr r3, [pc, #0x180] */
    r2 = 0x0; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x23c58: movs r2, #0x0 */
    r5 = (uintptr_t)((uint8_t *)state + 88); /* 0x23c5a: ldr r5, [pc, #0x184] */
    *(float *)(r3 + (4)) = s5; /* 0x23c5c: vstr s5, [r3, #4] */
    r3 = r5 + (((uint32_t)r0 << 3)); /* 0x23c60: add.w r3, r5, r0, lsl #3 */
L23c64: r5 = *(AliasWord *)(r3 + (((uint32_t)r2 << 2))); /* 0x23c64: ldr.w r5, [r3, r2, lsl #2] */
    s3 = from_bits(r5); /* 0x23c68: vmov s3, r5 */
    s6 = (float)(int32_t)to_bits(s3); /* 0x23c6c: vcvt.f32.s32 s6, s3 */
    s3 = s5; /* 0x23c70: vmov.f32 s3, s5 */
    s3 = (s6 + s3); /* 0x23c74: vadd.f32 s3, s6, s3 */
    s3 = from_bits((uint32_t)truncate_signed(s3)); /* 0x23c78: vcvt.s32.f32 s3, s3 */
    r5 = to_bits(s3); /* 0x23c7c: vmov r5, s3 */
    *(AliasWord *)(r3 + (((uint32_t)r2 << 2))) = r5; /* 0x23c80: str.w r5, [r3, r2, lsl #2] */
    flags_sub(r5, 0x100000, &n, &z, &c, &v); /* 0x23c84: cmp.w r5, #0x100000 */
    ; /* 0x23c88: it gt */
    if (!z && n == v) { r5 = r5 - (0x100000); } /* 0x23c8a: subgt.w r5, r5, #0x100000 */
    if (!z && n == v) { goto L23c9a; } /* 0x23c8e: bgt 0x23c9a */
    flags_sub(r5, 0x0, &n, &z, &c, &v); /* 0x23c90: cmp r5, #0x0 */
    ; /* 0x23c92: it lt */
    if (n != v) { r5 = r5 + (0x100000); } /* 0x23c94: addlt.w r5, r5, #0x100000 */
    if (n == v) { goto L23c9e; } /* 0x23c98: bge 0x23c9e */
L23c9a: *(AliasWord *)(r3 + (((uint32_t)r2 << 2))) = r5; /* 0x23c9a: str.w r5, [r3, r2, lsl #2] */
L23c9e: flags_sub(r8, ((uint32_t)((int32_t)r5 >> 8)), &n, &z, &c, &v); r7 = r8 - (((uint32_t)((int32_t)r5 >> 8))); /* 0x23c9e: subs.w r7, r8, r5, asr #8 */
    r6 = r5; /* 0x23ca2: mov r6, r5 */
    *(AliasWord *)(r1 + (((uint32_t)r0 << 2))) = r7; /* 0x23ca4: str.w r7, [r1, r0, lsl #2] */
    r5 = (uint8_t)r5; /* 0x23ca8: uxtb r5, r5 */
    ; /* 0x23caa: itt mi */
    if (n) { r7 = r7 + (r12); } /* 0x23cac: addmi r7, r12 */
    if (n) { *(AliasWord *)(r1 + (((uint32_t)r0 << 2))) = r7; } /* 0x23cae: strmi.w r7, [r1, r0, lsl #2] */
    r10 = r4 + (((uint32_t)r7 << 2)); /* 0x23cb2: add.w r10, r4, r7, lsl #2 */
    flags_sub(r7, 0x1, &n, &z, &c, &v); r7 = r7 - (0x1); /* 0x23cb6: subs r7, r7, #0x1 */
    s6 = *(float *)(r10 + (0)); /* 0x23cb8: vldr s6, [r10] */
    *(AliasWord *)(r1 + (((uint32_t)r0 << 2))) = r7; /* 0x23cbc: str.w r7, [r1, r0, lsl #2] */
    ; /* 0x23cc0: itt mi */
    if (n) { r7 = r7 + (r12); } /* 0x23cc2: addmi r7, r12 */
    if (n) { *(AliasWord *)(r1 + (((uint32_t)r0 << 2))) = r7; } /* 0x23cc4: strmi.w r7, [r1, r0, lsl #2] */
    s3 = from_bits(r5); /* 0x23cc8: vmov s3, r5 */
    r5 = r4 + (((uint32_t)r7 << 2)); /* 0x23ccc: add.w r5, r4, r7, lsl #2 */
    flags_add(r2, 0x1, &n, &z, &c, &v); r2 = r2 + (0x1); /* 0x23cd0: adds r2, r2, #0x1 */
    s15 = (float)(int32_t)to_bits(s3); /* 0x23cd2: vcvt.f32.s32 s15, s3 */
    s16 = (float)(int32_t)to_bits(s3); /* 0x23cd6: vcvt.f32.s32 s16, s3 */
    s3 = (s2 - s15); /* 0x23cda: vsub.f32 s3, s2, s15 */
    s15 = (s3 * s6); /* 0x23cde: vmul.f32 s15, s3, s6 */
    s3 = *(float *)(r5 + (0)); /* 0x23ce2: vldr s3, [r5] */
    c = ((uint32_t)r6 >> 4) & 1; r5 = (int32_t)r6 >> 5; z = (r5 == 0); n = ((int32_t)r5 < 0); /* 0x23ce6: asrs r5, r6, #0x5 */
    s15 = s15 + (s3 * s16); /* 0x23ce8: vmla.f32 s15, s3, s16 */
    c = ((uint32_t)r5 >> 6) & 1; r6 = (int32_t)r5 >> 7; z = (r6 == 0); n = ((int32_t)r6 < 0); /* 0x23cec: asrs r6, r5, #0x7 */
    r5 = r5 & (0x7f); /* 0x23cee: and r5, r5, #0x7f */
    r10 = 0x80 - (r5); /* 0x23cf2: rsb.w r10, r5, #0x80 */
    r7 = *(AliasWord *)(r11 + (((uint32_t)r6 << 2))); /* 0x23cf6: ldr.w r7, [r11, r6, lsl #2] */
    r6 = r11 + (((uint32_t)r6 << 2)); /* 0x23cfa: add.w r6, r11, r6, lsl #2 */
    s6 = (s15 / s2); /* 0x23cfe: vdiv.f32 s6, s15, s2 */
    r6 = *(AliasWord *)(r6 + (0x4)); /* 0x23d02: ldr r6, [r6, #0x4] */
    r7 = r10 * (r7); /* 0x23d04: mul r7, r10, r7 */
    r5 = r6 * (r5); /* 0x23d08: mul r5, r6, r5 */
    c = ((uint32_t)r7 >> 6) & 1; r6 = (int32_t)r7 >> 7; z = (r6 == 0); n = ((int32_t)r6 < 0); /* 0x23d0c: asrs r6, r7, #0x7 */
    flags_sub(r2, 0x2, &n, &z, &c, &v); /* 0x23d0e: cmp r2, #0x2 */
    r5 = r6 + (((uint32_t)((int32_t)r5 >> 7))); /* 0x23d10: add.w r5, r6, r5, asr #7 */
    s3 = from_bits(r5); /* 0x23d14: vmov s3, r5 */
    s3 = (float)(int32_t)to_bits(s3); /* 0x23d18: vcvt.f32.s32 s3, s3 */
    s3 = (s6 * s3); /* 0x23d1c: vmul.f32 s3, s6, s3 */
    s1 = (s1 + s3); /* 0x23d20: vadd.f32 s1, s1, s3 */
    if (n != v) { goto L23c64; } /* 0x23d24: blt 0x23c64 */
    r2 = (uintptr_t)((uint8_t *)state + 104); /* 0x23d26: ldr r2, [pc, #0xbc] */
    s1 = (s1 * s14); /* 0x23d28: vmul.f32 s1, s1, s14 */
    r3 = (uintptr_t)((uint8_t *)state + 56); /* 0x23d2c: ldr r3, [pc, #0xb8] */
    r2 = r2 + (((uint32_t)r0 << 3)); /* 0x23d2e: add.w r2, r2, r0, lsl #3 */
    r4 = (uintptr_t)((uint8_t *)state + 120); /* 0x23d32: ldr r4, [pc, #0xb8] */
    s0 = (s0 * s13); /* 0x23d34: vmul.f32 s0, s0, s13 */
    s1 = (s1 * s13); /* 0x23d38: vmul.f32 s1, s1, s13 */
    r0 = r4 + (((uint32_t)r0 << 3)); /* 0x23d3c: add.w r0, r4, r0, lsl #3 */
    *(float *)(r2 + (0)) = s1; /* 0x23d40: vstr s1, [r2] */
    s15 = *(float *)(r3 + (0)); /* 0x23d44: vldr s15, [r3] */
    s6 = *(float *)(r3 + (4)); /* 0x23d48: vldr s6, [r3, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x23d4c: vldr s3, [r2, #4] */
    s1 = (s1 * s15); /* 0x23d50: vmul.f32 s1, s1, s15 */
    flags_sub(r3, 0x34, &n, &z, &c, &v); r3 = r3 - (0x34); /* 0x23d54: subs r3, #0x34 */
    s15 = *(float *)(r0 + (4)); /* 0x23d56: vldr s15, [r0, #4] */
    s2 = *(float *)(r3 + (0)); /* 0x23d5a: vldr s2, [r3] */
    s1 = s1 + (s3 * s6); /* 0x23d5e: vmla.f32 s1, s3, s6 */
    s0 = (s0 * s9); /* 0x23d62: vmul.f32 s0, s0, s9 */
    s1 = s1 - (s15 * s2); /* 0x23d66: vmls.f32 s1, s15, s2 */
    *(float *)(r0 + (0)) = s1; /* 0x23d6a: vstr s1, [r0] */
    s1 = *(float *)(r2 + (0)); /* 0x23d6e: vldr s1, [r2] */
    *(float *)(r2 + (4)) = s1; /* 0x23d72: vstr s1, [r2, #4] */
    s1 = *(float *)(r0 + (0)); /* 0x23d76: vldr s1, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23d7a: vstr s1, [r0, #4] */
    s1 = *(float *)(r0 + (0)); /* 0x23d7e: vldr s1, [r0] */
    s0 = s0 + (s1 * s8); /* 0x23d82: vmla.f32 s0, s1, s8 */
    s0 = s0 + (s7 * s10); /* 0x23d86: vmla.f32 s0, s7, s10 */
    *(float *)(lr + (0)) = s0; /* 0x23d8a: vstr s0, [lr] */
    *(float *)(lr + (4)) = s0; /* 0x23d8e: vstr s0, [lr, #4] */
    ; /* 0x23d92: nop  */
L23d94: r0 = count;
    r9 = r9 + (0x2); /* 0x23d96: add.w r9, r9, #0x2 */
    flags_sub(r9, r0, &n, &z, &c, &v); /* 0x23d9a: cmp r9, r0 */
    if (n != v) { goto L23b34; } /* 0x23d9c: blt.w 0x23b34 */
    ; /* 0x23da0: vpop {d8} */
    return; /* 0x23da6: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
