/* C transcription of PitchShift. Stock FX1 SHA-256: fc2fbd04b7a83c11d12b5386c40cb49c1343399843c3bdc0e2ce2ca46a8d4fcb */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[32];

static const float knob_curve[] = {
    0x1.0101020000000p-8f,
};
static const float pitch_curve[] = {
    0x1.8000000000000p-1f, 0x1.7863820000000p-1f, 0x1.7053260000000p-1f, 0x1.67c80e0000000p-1f,
    0x1.5ebae60000000p-1f, 0x1.5523f60000000p-1f, 0x1.4afb0c0000000p-1f, 0x1.4037780000000p-1f,
    0x1.34d00a0000000p-1f, 0x1.28bb000000000p-1f, 0x1.1bee0e0000000p-1f, 0x1.0e5e400000000p-1f,
    0x1.0000000000000p-1f, 0x1.e18e0a0000000p-2f, 0x1.c14ca20000000p-2f, 0x1.9f203c0000000p-2f,
    0x1.7aeb9c0000000p-2f, 0x1.548fda0000000p-2f, 0x1.2bec320000000p-2f, 0x1.00dde00000000p-2f,
    0x1.a6804c0000000p-3f, 0x1.45d80e0000000p-3f, 0x1.bee0e60000000p-4f, 0x1.cbc7ea0000000p-5f,
    0x0.0p+0f, -0x1.e71f280000000p-5f, -0x1.f59ab60000000p-4f, -0x1.837f040000000p-3f,
    -0x1.0a28bc0000000p-2f, -0x1.56e0460000000p-2f, -0x1.a8279c0000000p-2f, -0x1.fe44380000000p-2f,
    -0x1.2cbfd60000000p-1f, -0x1.5d13f20000000p-1f, -0x1.9047c00000000p-1f, -0x1.c686fc0000000p-1f,
    -0x1.0000000000000p+0f, -0x1.1e71f20000000p+0f, -0x1.3eb3580000000p+0f, -0x1.60dfc00000000p+0f,
    -0x1.8514600000000p+0f, -0x1.ab70200000000p+0f, -0x1.d413cc0000000p+0f, -0x1.ff221c0000000p+0f,
    -0x1.165fea0000000p+1f, -0x1.2e89fa0000000p+1f, -0x1.4823e00000000p+1f, -0x1.63437e0000000p+1f,
    -0x1.8000000000000p+1f,
};
static const uint32_t crossfade_curve[] = {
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
    0x00000000u, 0xffffff37u, 0xfffffda4u, 0xfffffc11u, 0xfffffa7eu, 0xfffff8ecu, 0xfffff75au, 0xfffff5c8u,
    0xfffff436u, 0xfffff2a5u, 0xfffff115u, 0xffffef85u, 0xffffedf6u, 0xffffec67u, 0xffffeadau, 0xffffe94du,
    0xffffe7c1u, 0xffffe635u, 0xffffe4abu, 0xffffe322u, 0xffffe19au, 0xffffe014u, 0xffffde8eu, 0xffffdd0au,
    0xffffdb87u, 0xffffda05u, 0xffffd885u, 0xffffd707u, 0xffffd58au, 0xffffd40fu, 0xffffd295u, 0xffffd11du,
    0xffffcfa7u, 0xffffce33u, 0xffffccc1u, 0xffffcb51u, 0xffffc9e3u, 0xffffc876u, 0xffffc70du, 0xffffc5a5u,
    0xffffc43fu, 0xffffc2dcu, 0xffffc17bu, 0xffffc01du, 0xffffbec1u, 0xffffbd68u, 0xffffbc11u, 0xffffbabdu,
    0xffffb96bu, 0xffffb81du, 0xffffb6d1u, 0xffffb588u, 0xffffb441u, 0xffffb2feu, 0xffffb1beu, 0xffffb080u,
    0xffffaf46u, 0xffffae0fu, 0xffffacdbu, 0xffffabaau, 0xffffaa7du, 0xffffa953u, 0xffffa82cu, 0xffffa709u,
    0xffffa5e9u, 0xffffa4ccu, 0xffffa3b3u, 0xffffa29eu, 0xffffa18cu, 0xffffa07eu, 0xffff9f74u, 0xffff9e6du,
    0xffff9d6au, 0xffff9c6bu, 0xffff9b70u, 0xffff9a79u, 0xffff9985u, 0xffff9896u, 0xffff97aau, 0xffff96c3u,
    0xffff95e0u, 0xffff9500u, 0xffff9425u, 0xffff934eu, 0xffff927cu, 0xffff91adu, 0xffff90e3u, 0xffff901du,
    0xffff8f5cu, 0xffff8e9fu, 0xffff8de6u, 0xffff8d31u, 0xffff8c81u, 0xffff8bd6u, 0xffff8b2fu, 0xffff8a8du,
    0xffff89efu, 0xffff8955u, 0xffff88c1u, 0xffff8831u, 0xffff87a5u, 0xffff871eu, 0xffff869cu, 0xffff861fu,
    0xffff85a6u, 0xffff8532u, 0xffff84c3u, 0xffff8458u, 0xffff83f3u, 0xffff8392u, 0xffff8336u, 0xffff82deu,
    0xffff828cu, 0xffff823eu, 0xffff81f6u, 0xffff81b2u, 0xffff8173u, 0xffff8139u, 0xffff8104u, 0xffff80d4u,
    0xffff80a8u, 0xffff8082u, 0xffff8061u, 0xffff8044u, 0xffff802du, 0xffff801au, 0xffff800du, 0xffff8004u,
    0xffff8001u, 0xffff8001u, 0xffff8008u, 0xffff8013u, 0xffff8023u, 0xffff8038u, 0xffff8052u, 0xffff8071u,
    0xffff8095u, 0xffff80bdu, 0xffff80ebu, 0xffff811eu, 0xffff8155u, 0xffff8192u, 0xffff81d3u, 0xffff8219u,
    0xffff8265u, 0xffff82b5u, 0xffff8309u, 0xffff8363u, 0xffff83c1u, 0xffff8425u, 0xffff848du, 0xffff84fau,
    0xffff856bu, 0xffff85e2u, 0xffff865du, 0xffff86ddu, 0xffff8761u, 0xffff87eau, 0xffff8878u, 0xffff890au,
    0xffff89a1u, 0xffff8a3du, 0xffff8addu, 0xffff8b82u, 0xffff8c2bu, 0xffff8cd9u, 0xffff8d8bu, 0xffff8e42u,
    0xffff8efdu, 0xffff8fbcu, 0xffff9080u, 0xffff9148u, 0xffff9214u, 0xffff92e5u, 0xffff93b9u, 0xffff9492u,
    0xffff956fu, 0xffff9651u, 0xffff9736u, 0xffff981fu, 0xffff990du, 0xffff99feu, 0xffff9af4u, 0xffff9bedu,
    0xffff9ceau, 0xffff9debu, 0xffff9ef0u, 0xffff9ff8u, 0xffffa105u, 0xffffa215u, 0xffffa328u, 0xffffa43fu,
    0xffffa55au, 0xffffa678u, 0xffffa79au, 0xffffa8bfu, 0xffffa9e7u, 0xffffab13u, 0xffffac42u, 0xffffad75u,
    0xffffaeaau, 0xffffafe3u, 0xffffb11fu, 0xffffb25du, 0xffffb39fu, 0xffffb4e4u, 0xffffb62cu, 0xffffb776u,
    0xffffb8c4u, 0xffffba14u, 0xffffbb67u, 0xffffbcbcu, 0xffffbe14u, 0xffffbf6fu, 0xffffc0ccu, 0xffffc22cu,
    0xffffc38eu, 0xffffc4f2u, 0xffffc658u, 0xffffc7c1u, 0xffffc92cu, 0xffffca99u, 0xffffcc09u, 0xffffcd7au,
    0xffffceedu, 0xffffd062u, 0xffffd1d9u, 0xffffd352u, 0xffffd4ccu, 0xffffd648u, 0xffffd7c6u, 0xffffd945u,
    0xffffdac6u, 0xffffdc48u, 0xffffddccu, 0xffffdf51u, 0xffffe0d7u, 0xffffe25eu, 0xffffe3e7u, 0xffffe570u,
    0xffffe6fbu, 0xffffe887u, 0xffffea13u, 0xffffeba0u, 0xffffed2fu, 0xffffeebdu, 0xfffff04du, 0xfffff1ddu,
    0xfffff36eu, 0xfffff4ffu, 0xfffff691u, 0xfffff823u, 0xfffff9b5u, 0xfffffb48u, 0xfffffcdau, 0xfffffe6du,
    0x00000000u,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0;
    float s0 = 0, s1 = 0, s2 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x239a4: push.w {r4, r5, r6, r7, r8, lr} */
    r3 = *(uint16_t *)(r0 + (0)); /* 0x239a8: ldrh r3, [r0] */
    r12 = 0x8000; /* 0x239aa: mov.w r12, #0x8000 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x239ae: ldr r1, [pc, #0xe0] */
    r5 = 0x1000000; /* 0x239b0: mov.w r5, #0x1000000 */
    s0 = from_bits(r3); /* 0x239b4: vmov s0, r3 */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x239b8: ldr r2, [pc, #0xd8] */
    r4 = 0x3; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x239ba: movs r4, #0x3 */
    c = ((uint32_t)r5 >> 3) & 1; r6 = (int32_t)r5 >> 4; z = (r6 == 0); n = ((int32_t)r6 < 0); /* 0x239bc: asrs r6, r5, #0x4 */
    r8 = 0x0; /* 0x239be: mov.w r8, #0x0 */
    s0 = (float)to_bits(s0); /* 0x239c2: vcvt.f32.u32 s0, s0 */
    s2 = 0x1.1cf4440000000p-4f; /* 0x239c6: vldr s2, [pc, #216] */
    r7 = 0x0; z = (r7 == 0); n = ((int32_t)r7 < 0); /* 0x239ca: movs r7, #0x0 */
    *(float *)(r1 + (36)) = s0; /* 0x239cc: vstr s0, [r1, #36] */
    r3 = *(uint16_t *)(r0 + (0x2)); /* 0x239d0: ldrh r3, [r0, #0x2] */
    s1 = *(float *)(r2 + (0)); /* 0x239d2: vldr s1, [r2] */
    s0 = from_bits(r3); /* 0x239d6: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x239da: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x239de: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (52)) = s0; /* 0x239e2: vstr s0, [r1, #52] */
    r3 = *(uint16_t *)(r0 + (0x4)); /* 0x239e6: ldrh r3, [r0, #0x4] */
    s0 = from_bits(r3); /* 0x239e8: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x239ec: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x239f0: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (60)) = s0; /* 0x239f4: vstr s0, [r1, #60] */
    r0 = *(uint16_t *)(r0 + (0x6)); /* 0x239f8: ldrh r0, [r0, #0x6] */
    s0 = from_bits(r0); /* 0x239fa: vmov s0, r0 */
    r0 = r1 + (0x50); /* 0x239fe: add.w r0, r1, #0x50 */
    r2 = r0 + (0x8); /* 0x23a02: add.w r2, r0, #0x8 */
    s0 = (float)to_bits(s0); /* 0x23a06: vcvt.f32.u32 s0, s0 */
    r3 = r0 + (0x10); /* 0x23a0a: add.w r3, r0, #0x10 */
    s0 = (s0 * s1); /* 0x23a0e: vmul.f32 s0, s0, s1 */
    s1 = 0x1.11cf440000000p-1f; /* 0x23a12: vldr s1, [pc, #132] */
    *(float *)(r1 + (44)) = s0; /* 0x23a16: vstr s0, [r1, #44] */
    { const uintptr_t pair = r1 + (0); *(AliasWord *)pair = r4; *(AliasWord *)(pair + 4) = r12; } /* 0x23a1a: strd r4, r12, [r1] */
    { const uintptr_t pair = r1 + (8); *(AliasWord *)pair = r6; *(AliasWord *)(pair + 4) = r5; } /* 0x23a1e: strd r6, r5, [r1, #8] */
    *(float *)(r0 + (0)) = s1; /* 0x23a22: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23a26: vstr s1, [r0, #4] */
    flags_sub(r0, 0x34, &n, &z, &c, &v); r0 = r0 - (0x34); /* 0x23a2a: subs r0, #0x34 */
    r5 = r7; /* 0x23a2c: mov r5, r7 */
    s0 = 0x0.0p+0f; /* 0x23a2e: vldr s0, [pc, #108] */
    *(float *)(r0 + (0)) = s2; /* 0x23a32: vstr s2, [r0] */
    r12 = 0x1000; /* 0x23a36: mov.w r12, #0x1000 */
    *(AliasWord *)(r1 + (0x18)) = r12; /* 0x23a3a: str.w r12, [r1, #0x18] */
    *(float *)(r2 + (4)) = s0; /* 0x23a3e: vstr s0, [r2, #4] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x23a42: subs r0, #0xc */
    *(float *)(r2 + (0)) = s0; /* 0x23a44: vstr s0, [r2] */
    *(float *)(r3 + (4)) = s0; /* 0x23a48: vstr s0, [r3, #4] */
    *(float *)(r3 + (0)) = s0; /* 0x23a4c: vstr s0, [r3] */
    *(AliasWord *)(r0 + (0)) = r7; /* 0x23a50: str r7, [r0] */
    flags_add(r0, 0x4, &n, &z, &c, &v); r0 = r0 + (0x4); /* 0x23a52: adds r0, r0, #0x4 */
    c = ((uint32_t)r6 >> 5) & 1; r1 = (int32_t)r6 >> 6; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23a54: asrs r1, r6, #0x6 */
    *(AliasWord *)(r0 + (0)) = r7; /* 0x23a56: str r7, [r0] */
    r0 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x23a58: ldr r0, [pc, #0x48] */
    memset((void*)r0, 0, r1); /* 0x23a5a: bl 0x238b2 */
    r1 = (uintptr_t)((uint8_t *)state + 104); /* 0x23a5e: ldr r1, [pc, #0x48] */
    r0 = r8 + (((uint32_t)r8 << 1)); /* 0x23a60: add.w r0, r8, r8, lsl #1 */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x23a64: add.w r0, r1, r0, lsl #2 */
L23a68: r1 = r5 * (r6); /* 0x23a68: mul r1, r5, r6 */
    r1 = (uint32_t)((int32_t)r1 / (int32_t)r4);
    *(AliasWord *)(r0 + (((uint32_t)r5 << 2))) = r1; /* 0x23a70: str.w r1, [r0, r5, lsl #2] */
    flags_add(r5, 0x1, &n, &z, &c, &v); r5 = r5 + (0x1); /* 0x23a74: adds r5, r5, #0x1 */
    flags_sub(r5, r4, &n, &z, &c, &v); /* 0x23a76: cmp r5, r4 */
    if (n != v) { goto L23a68; } /* 0x23a78: blt 0x23a68 */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x23a7a: ldr r0, [pc, #0x30] */
    r1 = r6 + (((uint32_t)r6 >> 31)); /* 0x23a7c: add.w r1, r6, r6, lsr #31 */
    c = ((uint32_t)r1 >> 0) & 1; r1 = (int32_t)r1 >> 1; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23a80: asrs r1, r1, #0x1 */
    r0 = r0 + (((uint32_t)r8 << 3)); /* 0x23a82: add.w r0, r0, r8, lsl #3 */
    { const uintptr_t pair = r0 + (0); *(AliasWord *)pair = r7; *(AliasWord *)(pair + 4) = r1; } /* 0x23a86: strd r7, r1, [r0] */
    return; /* 0x23a8a: pop.w {r4, r5, r6, r7, r8, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    uintptr_t scratch[1];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23ab0: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x23ab4: ldr r0, [pc, #0x290] */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23ab6: ldr r1, [pc, #0x294] */
    ; /* 0x23ab8: vpush {d8} */
    r3 = *(uint16_t *)(r2 + (0)); /* 0x23abe: ldrh r3, [r2] */
    r12 = count;
    flags_sub(r12, 0x0, &n, &z, &c, &v); /* 0x23ac4: cmp.w r12, #0x0 */
    s11 = 0x0.0p+0f; /* 0x23ac8: vldr s11, [pc, #644] */
    s0 = from_bits(r3); /* 0x23acc: vmov s0, r3 */
    r9 = 0x0; /* 0x23ad0: mov.w r9, #0x0 */
    s1 = (float)to_bits(s0); /* 0x23ad4: vcvt.f32.u32 s1, s0 */
    *(float *)(r0 + (32)) = s1; /* 0x23ad8: vstr s1, [r0, #32] */
    r3 = *(uint16_t *)(r2 + (0x2)); /* 0x23adc: ldrh r3, [r2, #0x2] */
    s2 = *(float *)(r1 + (0)); /* 0x23ade: vldr s2, [r1] */
    s0 = from_bits(r3); /* 0x23ae2: vmov s0, r3 */
    s3 = s2; /* 0x23ae6: vmov.f32 s3, s2 */
    s0 = (float)to_bits(s0); /* 0x23aea: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s2); /* 0x23aee: vmul.f32 s0, s0, s2 */
    *(float *)(r0 + (48)) = s0; /* 0x23af2: vstr s0, [r0, #48] */
    r3 = *(uint16_t *)(r2 + (0x4)); /* 0x23af6: ldrh r3, [r2, #0x4] */
    s2 = from_bits(r3); /* 0x23af8: vmov s2, r3 */
    s2 = (float)to_bits(s2); /* 0x23afc: vcvt.f32.u32 s2, s2 */
    s7 = (s2 * s3); /* 0x23b00: vmul.f32 s7, s2, s3 */
    *(float *)(r0 + (56)) = s7; /* 0x23b04: vstr s7, [r0, #56] */
    r2 = *(uint16_t *)(r2 + (0x6)); /* 0x23b08: ldrh r2, [r2, #0x6] */
    s2 = from_bits(r2); /* 0x23b0a: vmov s2, r2 */
    s2 = (float)to_bits(s2); /* 0x23b0e: vcvt.f32.u32 s2, s2 */
    s9 = (s2 * s3); /* 0x23b12: vmul.f32 s9, s2, s3 */
    *(float *)(r0 + (40)) = s9; /* 0x23b16: vstr s9, [r0, #40] */
    *(float *)(r0 + (36)) = s1; /* 0x23b1a: vstr s1, [r0, #36] */
    *(float *)(r0 + (44)) = s9; /* 0x23b1e: vstr s9, [r0, #44] */
    *(float *)(r0 + (52)) = s0; /* 0x23b22: vstr s0, [r0, #52] */
    *(float *)(r0 + (60)) = s7; /* 0x23b26: vstr s7, [r0, #60] */
    ; /* 0x23b2a: itttt le */
    ; /* 0x23b2e: vpople {d8} */
    if (z || n != v) { return; } /* 0x23b34: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s2 = 0x1.0000000000000p+8f; /* 0x23b38: vldr s2, [pc, #536] */
    s6 = from_bits((uint32_t)truncate_signed(s1)); /* 0x23b3c: vcvt.s32.f32 s6, s1 */
    lr = (uintptr_t)((const uint8_t *)crossfade_curve + 0); /* 0x23b40: ldr.w lr, [pc, #0x214] */
    s3 = 2.000000e+00f; /* 0x23b44: vmov.f32 s3, #2.000000e+00 */
    s14 = 1.500000e+00f; /* 0x23b48: vmov.f32 s14, #1.500000e+00 */
    s15 = 0x1.6666660000000p-1f; /* 0x23b4c: vldr s15, [pc, #524] */
    r1 = lr + (0x804); /* 0x23b50: addw r1, lr, #0x804 */
    r6 = *(AliasWord *)(r0 + (0x18)); /* 0x23b54: ldr r6, [r0, #0x18] */
    s13 = (s0 * s3); /* 0x23b56: vmul.f32 s13, s0, s3 */
    s1 = *(float *)(r1 + (96)); /* 0x23b5a: vldr s1, [r1, #96] */
    r5 = *(AliasWord *)(r0 + (0x8)); /* 0x23b5e: ldr r5, [r0, #0x8] */
    s12 = *(float *)(r0 + (4)); /* 0x23b60: vldr s12, [r0, #4] */
    s8 = (s1 * s2); /* 0x23b64: vmul.f32 s8, s1, s2 */
L23b68: r0 = (uintptr_t)on;
    r0 = *(uint8_t *)(r0 + (0)); /* 0x23b6a: ldrb r0, [r0] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23b6c: cmp r0, #0x0 */
    if (z) { goto L23c6a; } /* 0x23b6e: beq 0x23c6a */
    r0 = (uintptr_t)data;
    r12 = (uintptr_t)((uint8_t *)state + 20); /* 0x23b72: ldr.w r12, [pc, #0x1ec] */
    r0 = r0 + (((uint32_t)r9 << 2)); /* 0x23b76: add.w r0, r0, r9, lsl #2 */
    *(AliasWord *)(sp + (0)) = r0; /* 0x23b7a: str r0, [sp] */
    r3 = ((uintptr_t)AMPERO_SDRAM + 0); /* 0x23b7c: ldr r3, [pc, #0x1e4] */
    s10 = *(float *)(r0 + (0)); /* 0x23b7e: vldr s10, [r0] */
    r1 = *(AliasWord *)(r12 + (0)); /* 0x23b82: ldr.w r1, [r12] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x23b86: movs r0, #0x0 */
    r2 = to_bits(s6); /* 0x23b88: vmov r2, s6 */
    flags_add(r1, 0x1, &n, &z, &c, &v); r4 = r1 + (0x1); /* 0x23b8c: adds r4, r1, #0x1 */
    r7 = r3 + (((uint32_t)r1 << 2)); /* 0x23b8e: add.w r7, r3, r1, lsl #2 */
    r1 = r0; /* 0x23b92: mov r1, r0 */
    flags_sub(r4, r6, &n, &z, &c, &v); /* 0x23b94: cmp r4, r6 */
    *(float *)(r7 + (0)) = s10; /* 0x23b96: vstr s10, [r7] */
    s1 = s11; /* 0x23b9a: vmov.f32 s1, s11 */
    *(AliasWord *)(r12 + (0)) = r4; /* 0x23b9e: str.w r4, [r12] */
    ; /* 0x23ba2: itt ge */
    if (n == v) { r4 = 0x0; } /* 0x23ba4: movge r4, #0x0 */
    if (n == v) { *(AliasWord *)(r12 + (0)) = r4; } /* 0x23ba6: strge.w r4, [r12] */
    r4 = (uintptr_t)((uint8_t *)state + 72); /* 0x23baa: ldr r4, [pc, #0x1bc] */
    r8 = r3 + (((uint32_t)r0 << 14)); /* 0x23bac: add.w r8, r3, r0, lsl #14 */
    r7 = (uintptr_t)((const uint8_t *)pitch_curve + 0); /* 0x23bb0: ldr r7, [pc, #0x1b8] */
    s0 = s8; /* 0x23bb2: vmov.f32 s0, s8 */
    r7 = r7 + (((uint32_t)r2 << 2)); /* 0x23bb6: add.w r7, r7, r2, lsl #2 */
    *(float *)(r4 + (0)) = s0; /* 0x23bba: vstr s0, [r4] */
    s3 = *(float *)(r7 + (0)); /* 0x23bbe: vldr s3, [r7] */
    s4 = s2; /* 0x23bc2: vmov.f32 s4, s2 */
    r10 = r4 - (0x8); /* 0x23bc6: sub.w r10, r4, #0x8 */
    s3 = (s3 * s4); /* 0x23bca: vmul.f32 s3, s3, s4 */
    r3 = r10 + (((uint32_t)r0 << 3)); /* 0x23bce: add.w r3, r10, r0, lsl #3 */
    r2 = r4 - (0x38); /* 0x23bd2: sub.w r2, r4, #0x38 */
    s4 = (s3 - s0); /* 0x23bd6: vsub.f32 s4, s3, s0 */
    s3 = s7; /* 0x23bda: vmov.f32 s3, s7 */
    s0 = s0 + (s3 * s4); /* 0x23bde: vmla.f32 s0, s3, s4 */
    *(float *)(r4 + (4)) = s0; /* 0x23be2: vstr s0, [r4, #4] */
    r10 = *(AliasWord *)(r12 + (((uint32_t)r0 << 2))); /* 0x23be6: ldr.w r10, [r12, r0, lsl #2] */
    ; /* 0x23bea: nop  */
L23bec: r12 = *(AliasWord *)(r3 + (((uint32_t)r1 << 2))); /* 0x23bec: ldr.w r12, [r3, r1, lsl #2] */
    s3 = from_bits(r12); /* 0x23bf0: vmov s3, r12 */
    s3 = (float)(int32_t)to_bits(s3); /* 0x23bf4: vcvt.f32.s32 s3, s3 */
    s3 = (s3 + s0); /* 0x23bf8: vadd.f32 s3, s3, s0 */
    s3 = from_bits((uint32_t)truncate_signed(s3)); /* 0x23bfc: vcvt.s32.f32 s3, s3 */
    r12 = to_bits(s3); /* 0x23c00: vmov r12, s3 */
    *(AliasWord *)(r3 + (((uint32_t)r1 << 2))) = r12; /* 0x23c04: str.w r12, [r3, r1, lsl #2] */
    flags_sub(r12, r5, &n, &z, &c, &v); /* 0x23c08: cmp r12, r5 */
    ; /* 0x23c0a: it gt */
    if (!z && n == v) { r12 = r12 - (r5); } /* 0x23c0c: subgt.w r12, r12, r5 */
    if (!z && n == v) { goto L23c1c; } /* 0x23c10: bgt 0x23c1c */
    flags_sub(r12, 0x0, &n, &z, &c, &v); /* 0x23c12: cmp.w r12, #0x0 */
    ; /* 0x23c16: it lt */
    if (n != v) { r12 = r12 + (r5); } /* 0x23c18: addlt r12, r5 */
    if (n == v) { goto L23c20; } /* 0x23c1a: bge 0x23c20 */
L23c1c: *(AliasWord *)(r3 + (((uint32_t)r1 << 2))) = r12; /* 0x23c1c: str.w r12, [r3, r1, lsl #2] */
L23c20: flags_sub(r10, ((uint32_t)((int32_t)r12 >> 8)), &n, &z, &c, &v); r7 = r10 - (((uint32_t)((int32_t)r12 >> 8))); /* 0x23c20: subs.w r7, r10, r12, asr #8 */
    r4 = r12; /* 0x23c24: mov r4, r12 */
    r12 = r12 & (0xff); /* 0x23c26: and r12, r12, #0xff */
    *(AliasWord *)(r2 + (((uint32_t)r0 << 2))) = r7; /* 0x23c2a: str.w r7, [r2, r0, lsl #2] */
    ; /* 0x23c2e: itt mi */
    if (n) { r7 = r7 + (r6); } /* 0x23c30: addmi r7, r6 */
    if (n) { *(AliasWord *)(r2 + (((uint32_t)r0 << 2))) = r7; } /* 0x23c32: strmi.w r7, [r2, r0, lsl #2] */
    r11 = r8 + (((uint32_t)r7 << 2)); /* 0x23c36: add.w r11, r8, r7, lsl #2 */
    flags_sub(r7, 0x1, &n, &z, &c, &v); r7 = r7 - (0x1); /* 0x23c3a: subs r7, r7, #0x1 */
    s4 = *(float *)(r11 + (0)); /* 0x23c3c: vldr s4, [r11] */
    *(AliasWord *)(r2 + (((uint32_t)r0 << 2))) = r7; /* 0x23c40: str.w r7, [r2, r0, lsl #2] */
    ; /* 0x23c44: itt mi */
    if (n) { r7 = r7 + (r6); } /* 0x23c46: addmi r7, r6 */
    if (n) { *(AliasWord *)(r2 + (((uint32_t)r0 << 2))) = r7; } /* 0x23c48: strmi.w r7, [r2, r0, lsl #2] */
    s3 = from_bits(r12); /* 0x23c4c: vmov s3, r12 */
    r12 = r8 + (((uint32_t)r7 << 2)); /* 0x23c50: add.w r12, r8, r7, lsl #2 */
    s5 = (float)(int32_t)to_bits(s3); /* 0x23c54: vcvt.f32.s32 s5, s3 */
    s16 = (float)(int32_t)to_bits(s3); /* 0x23c58: vcvt.f32.s32 s16, s3 */
    s3 = s2; /* 0x23c5c: vmov.f32 s3, s2 */
    s3 = (s3 - s5); /* 0x23c60: vsub.f32 s3, s3, s5 */
    s5 = (s3 * s4); /* 0x23c64: vmul.f32 s5, s3, s4 */
    goto L23c6c; /* 0x23c68: b 0x23c6c */
L23c6a: goto L23d30; /* 0x23c6a: b 0x23d30 */
L23c6c: s3 = *(float *)(r12 + (0)); /* 0x23c6c: vldr s3, [r12] */
    r12 = (int32_t)r4 >> 5; /* 0x23c70: asr.w r12, r4, #0x5 */
    flags_add(r1, 0x1, &n, &z, &c, &v); r1 = r1 + (0x1); /* 0x23c74: adds r1, r1, #0x1 */
    s5 = s5 + (s3 * s16); /* 0x23c76: vmla.f32 s5, s3, s16 */
    r4 = (int32_t)r12 >> 7; /* 0x23c7a: asr.w r4, r12, #0x7 */
    s3 = s2; /* 0x23c7e: vmov.f32 s3, s2 */
    r12 = r12 & (0x7f); /* 0x23c82: and r12, r12, #0x7f */
    r7 = *(AliasWord *)(lr + (((uint32_t)r4 << 2))); /* 0x23c86: ldr.w r7, [lr, r4, lsl #2] */
    r4 = lr + (((uint32_t)r4 << 2)); /* 0x23c8a: add.w r4, lr, r4, lsl #2 */
    r11 = 0x80 - (r12); /* 0x23c8e: rsb.w r11, r12, #0x80 */
    s4 = (s5 / s3); /* 0x23c92: vdiv.f32 s4, s5, s3 */
    r4 = *(AliasWord *)(r4 + (0x4)); /* 0x23c96: ldr r4, [r4, #0x4] */
    r7 = r11 * (r7); /* 0x23c98: mul r7, r11, r7 */
    r12 = r4 * (r12); /* 0x23c9c: mul r12, r4, r12 */
    c = ((uint32_t)r7 >> 6) & 1; r4 = (int32_t)r7 >> 7; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23ca0: asrs r4, r7, #0x7 */
    flags_sub(r1, 0x2, &n, &z, &c, &v); /* 0x23ca2: cmp r1, #0x2 */
    r12 = r4 + (((uint32_t)((int32_t)r12 >> 7))); /* 0x23ca4: add.w r12, r4, r12, asr #7 */
    s3 = from_bits(r12); /* 0x23ca8: vmov s3, r12 */
    s3 = (float)(int32_t)to_bits(s3); /* 0x23cac: vcvt.f32.s32 s3, s3 */
    s3 = (s4 * s3); /* 0x23cb0: vmul.f32 s3, s4, s3 */
    s1 = (s1 + s3); /* 0x23cb4: vadd.f32 s1, s1, s3 */
    if (n != v) { goto L23bec; } /* 0x23cb8: blt 0x23bec */
    s3 = (float)(int32_t)to_bits(s12); /* 0x23cba: vcvt.f32.s32 s3, s12 */
    s0 = (s1 * s14); /* 0x23cbe: vmul.f32 s0, s1, s14 */
    r1 = (uintptr_t)((uint8_t *)state + 88); /* 0x23cc2: ldr r1, [pc, #0xac] */
    r2 = (uintptr_t)((uint8_t *)state + 80); /* 0x23cc4: ldr r2, [pc, #0xac] */
    r1 = r1 + (((uint32_t)r0 << 3)); /* 0x23cc6: add.w r1, r1, r0, lsl #3 */
    s1 = (s0 / s3); /* 0x23cca: vdiv.f32 s1, s0, s3 */
    r3 = r2 + (0x10); /* 0x23cce: add.w r3, r2, #0x10 */
    r0 = r3 + (((uint32_t)r0 << 3)); /* 0x23cd2: add.w r0, r3, r0, lsl #3 */
    *(float *)(r1 + (0)) = s1; /* 0x23cd6: vstr s1, [r1] */
    s5 = *(float *)(r2 + (0)); /* 0x23cda: vldr s5, [r2] */
    s0 = s1; /* 0x23cde: vmov.f32 s0, s1 */
    s4 = *(float *)(r2 + (4)); /* 0x23ce2: vldr s4, [r2, #4] */
    s0 = (s0 * s5); /* 0x23ce6: vmul.f32 s0, s0, s5 */
    s3 = *(float *)(r1 + (4)); /* 0x23cea: vldr s3, [r1, #4] */
    flags_sub(r2, 0x34, &n, &z, &c, &v); r2 = r2 - (0x34); /* 0x23cee: subs r2, #0x34 */
    s5 = *(float *)(r0 + (4)); /* 0x23cf0: vldr s5, [r0, #4] */
    s0 = s0 + (s3 * s4); /* 0x23cf4: vmla.f32 s0, s3, s4 */
    s1 = *(float *)(r2 + (0)); /* 0x23cf8: vldr s1, [r2] */
    s0 = s0 - (s5 * s1); /* 0x23cfc: vmls.f32 s0, s5, s1 */
    *(float *)(r0 + (0)) = s0; /* 0x23d00: vstr s0, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x23d04: vldr s0, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x23d08: vstr s0, [r1, #4] */
    s0 = *(float *)(r0 + (0)); /* 0x23d0c: vldr s0, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x23d10: vstr s0, [r0, #4] */
    s0 = *(float *)(r0 + (0)); /* 0x23d14: vldr s0, [r0] */
    r0 = *(AliasWord *)(sp + (0)); /* 0x23d18: ldr r0, [sp] */
    s0 = (s0 * s15); /* 0x23d1a: vmul.f32 s0, s0, s15 */
    s0 = s0 + (s10 * s9); /* 0x23d1e: vmla.f32 s0, s10, s9 */
    s0 = (s13 * s0); /* 0x23d22: vmul.f32 s0, s13, s0 */
    *(float *)(r0 + (0)) = s0; /* 0x23d26: vstr s0, [r0] */
    r0 = *(AliasWord *)(sp + (0)); /* 0x23d2a: ldr r0, [sp] */
    *(float *)(r0 + (4)) = s0; /* 0x23d2c: vstr s0, [r0, #4] */
L23d30: r0 = count;
    r9 = r9 + (0x2); /* 0x23d32: add.w r9, r9, #0x2 */
    flags_sub(r9, r0, &n, &z, &c, &v); /* 0x23d36: cmp r9, r0 */
    if (n != v) { goto L23b68; } /* 0x23d38: blt.w 0x23b68 */
    ; /* 0x23d3e: vpop {d8} */
    return; /* 0x23d44: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
