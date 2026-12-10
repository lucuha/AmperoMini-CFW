/* C transcription of LiquidC. Stock FX3_MOD SHA-256: ef4b309f8671745c9541646639227987833ab5c5b09ced4d0f4b3d0034cc7c4f */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[1024];


static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x405a4: push.w {r4, r5, r6, r7, r8, lr} */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x405a8: ldr r5, [pc, #0x298] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x405aa: movs r4, #0x0 */
    s0 = 1.000000e+00f; /* 0x405ac: vmov.f32 s0, #1.000000e+00 */
    s2 = -1.000000e+00f; /* 0x405b0: vmov.f32 s2, #-1.000000e+00 */
    ; /* 0x405b4: vpush {d8, d9, d10, d11, d12} */
    r0 = *(uint16_t *)(r0 + (0)); /* 0x405b8: ldrh r0, [r0] */
    s3 = 0x0.0p+0f; /* 0x405ba: vldr s3, [pc, #652] */
    s1 = from_bits(r0); /* 0x405be: vmov s1, r0 */
    r0 = r5 + (0x34); /* 0x405c2: add.w r0, r5, #0x34 */
    r1 = 0xd70; /* 0x405c6: mov.w r1, #0xd70 */
    s1 = (float)to_bits(s1); /* 0x405ca: vcvt.f32.u32 s1, s1 */
    *(float *)(r5 + (48)) = s1; /* 0x405ce: vstr s1, [r5, #48] */
    *(float *)(r5 + (8)) = s0; /* 0x405d2: vstr s0, [r5, #8] */
    *(float *)(r5 + (12)) = s2; /* 0x405d6: vstr s2, [r5, #12] */
    *(float *)(r5 + (16)) = s3; /* 0x405da: vstr s3, [r5, #16] */
    *(float *)(r5 + (20)) = s0; /* 0x405de: vstr s0, [r5, #20] */
    *(float *)(r5 + (24)) = s0; /* 0x405e2: vstr s0, [r5, #24] */
    *(float *)(r5 + (28)) = s0; /* 0x405e6: vstr s0, [r5, #28] */
    *(AliasWord *)(r0 + (0)) = r4; /* 0x405ea: str r4, [r0] */
    *(AliasWord *)(r0 + (0x4)) = r4; /* 0x405ec: str r4, [r0, #0x4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x405ee: adds r0, #0x8 */
    *(AliasWord *)(r0 + (0)) = r4; /* 0x405f0: str r4, [r0] */
    *(AliasWord *)(r0 + (0x4)) = r4; /* 0x405f2: str r4, [r0, #0x4] */
    r0 = (uintptr_t)((uint8_t *)state + 172); /* 0x405f4: ldr r0, [pc, #0x254] */
    memset((void*)r0, 0, r1); /* 0x405f6: bl 0x404b2 */
    r0 = (uintptr_t)((uint8_t *)state + 3244); /* 0x405fa: ldr r0, [pc, #0x254] */
    *(AliasWord *)(r0 + (0x18c)) = r4; /* 0x405fc: str.w r4, [r0, #0x18c] */
    *(AliasWord *)(r0 + (0x190)) = r4; /* 0x40600: str.w r4, [r0, #0x190] */
    *(AliasWord *)(r0 + (0x194)) = r4; /* 0x40604: str.w r4, [r0, #0x194] */
    *(AliasWord *)(r0 + (0x198)) = r4; /* 0x40608: str.w r4, [r0, #0x198] */
    *(AliasWord *)(r0 + (0x19c)) = r4; /* 0x4060c: str.w r4, [r0, #0x19c] */
    *(AliasWord *)(r0 + (0x1a0)) = r4; /* 0x40610: str.w r4, [r0, #0x1a0] */
    *(AliasWord *)(r0 + (0x1a4)) = r4; /* 0x40614: str.w r4, [r0, #0x1a4] */
    *(AliasWord *)(r0 + (0x1a8)) = r4; /* 0x40618: str.w r4, [r0, #0x1a8] */
    *(AliasWord *)(r5 + (0x4c)) = r4; /* 0x4061c: str r4, [r5, #0x4c] */
    *(AliasWord *)(r5 + (0x50)) = r4; /* 0x4061e: str r4, [r5, #0x50] */
    *(AliasWord *)(r5 + (0x54)) = r4; /* 0x40620: str r4, [r5, #0x54] */
    *(AliasWord *)(r5 + (0x58)) = r4; /* 0x40622: str r4, [r5, #0x58] */
    *(AliasWord *)(r0 + (0x1c8)) = r4; /* 0x40624: str.w r4, [r0, #0x1c8] */
    *(AliasWord *)(r0 + (0x1cc)) = r4; /* 0x40628: str.w r4, [r0, #0x1cc] */
    *(AliasWord *)(r0 + (0x1d0)) = r4; /* 0x4062c: str.w r4, [r0, #0x1d0] */
    *(AliasWord *)(r0 + (0x1d4)) = r4; /* 0x40630: str.w r4, [r0, #0x1d4] */
    *(AliasWord *)(r0 + (0x1d8)) = r4; /* 0x40634: str.w r4, [r0, #0x1d8] */
    *(AliasWord *)(r0 + (0x1dc)) = r4; /* 0x40638: str.w r4, [r0, #0x1dc] */
    *(AliasWord *)(r0 + (0x1e0)) = r4; /* 0x4063c: str.w r4, [r0, #0x1e0] */
    *(AliasWord *)(r0 + (0x1e4)) = r4; /* 0x40640: str.w r4, [r0, #0x1e4] */
    *(AliasWord *)(r0 + (0x1e8)) = r4; /* 0x40644: str.w r4, [r0, #0x1e8] */
    *(AliasWord *)(r0 + (0x1ec)) = r4; /* 0x40648: str.w r4, [r0, #0x1ec] */
    *(AliasWord *)(r0 + (0x1f0)) = r4; /* 0x4064c: str.w r4, [r0, #0x1f0] */
    *(AliasWord *)(r0 + (0x1f4)) = r4; /* 0x40650: str.w r4, [r0, #0x1f4] */
    *(AliasWord *)(r0 + (0x1f8)) = r4; /* 0x40654: str.w r4, [r0, #0x1f8] */
    *(AliasWord *)(r0 + (0x1fc)) = r4; /* 0x40658: str.w r4, [r0, #0x1fc] */
    *(AliasWord *)(r0 + (0x200)) = r4; /* 0x4065c: str.w r4, [r0, #0x200] */
    *(AliasWord *)(r0 + (0x204)) = r4; /* 0x40660: str.w r4, [r0, #0x204] */
    *(AliasWord *)(r0 + (0x208)) = r4; /* 0x40664: str.w r4, [r0, #0x208] */
    *(AliasWord *)(r0 + (0x20c)) = r4; /* 0x40668: str.w r4, [r0, #0x20c] */
    *(AliasWord *)(r0 + (0x210)) = r4; /* 0x4066c: str.w r4, [r0, #0x210] */
    *(AliasWord *)(r0 + (0x214)) = r4; /* 0x40670: str.w r4, [r0, #0x214] */
    *(AliasWord *)(r0 + (0x218)) = r4; /* 0x40674: str.w r4, [r0, #0x218] */
    *(AliasWord *)(r0 + (0x21c)) = r4; /* 0x40678: str.w r4, [r0, #0x21c] */
    *(AliasWord *)(r0 + (0x220)) = r4; /* 0x4067c: str.w r4, [r0, #0x220] */
    *(AliasWord *)(r0 + (0x224)) = r4; /* 0x40680: str.w r4, [r0, #0x224] */
    *(AliasWord *)(r5 + (0x64)) = r4; /* 0x40684: str r4, [r5, #0x64] */
    *(AliasWord *)(r5 + (0x68)) = r4; /* 0x40686: str r4, [r5, #0x68] */
    *(AliasWord *)(r5 + (0x6c)) = r4; /* 0x40688: str r4, [r5, #0x6c] */
    *(AliasWord *)(r5 + (0x70)) = r4; /* 0x4068a: str r4, [r5, #0x70] */
    *(AliasWord *)(r5 + (0x74)) = r4; /* 0x4068c: str r4, [r5, #0x74] */
    *(AliasWord *)(r5 + (0x78)) = r4; /* 0x4068e: str r4, [r5, #0x78] */
    *(AliasWord *)(r5 + (0x7c)) = r4; /* 0x40690: str r4, [r5, #0x7c] */
    *(AliasWord *)(r5 + (0x80)) = r4; /* 0x40692: str.w r4, [r5, #0x80] */
    *(AliasWord *)(r5 + (0x8c)) = r4; /* 0x40696: str.w r4, [r5, #0x8c] */
    *(AliasWord *)(r5 + (0x90)) = r4; /* 0x4069a: str.w r4, [r5, #0x90] */
    *(AliasWord *)(r5 + (0x94)) = r4; /* 0x4069e: str.w r4, [r5, #0x94] */
    *(AliasWord *)(r5 + (0x98)) = r4; /* 0x406a2: str.w r4, [r5, #0x98] */
    *(AliasWord *)(r0 + (0x234)) = r4; /* 0x406a6: str.w r4, [r0, #0x234] */
    *(AliasWord *)(r0 + (0x238)) = r4; /* 0x406aa: str.w r4, [r0, #0x238] */
    *(AliasWord *)(r0 + (0x23c)) = r4; /* 0x406ae: str.w r4, [r0, #0x23c] */
    *(AliasWord *)(r0 + (0x240)) = r4; /* 0x406b2: str.w r4, [r0, #0x240] */
    *(AliasWord *)(r0 + (0x244)) = r4; /* 0x406b6: str.w r4, [r0, #0x244] */
    *(AliasWord *)(r0 + (0x248)) = r4; /* 0x406ba: str.w r4, [r0, #0x248] */
    *(AliasWord *)(r0 + (0x24c)) = r4; /* 0x406be: str.w r4, [r0, #0x24c] */
    *(AliasWord *)(r0 + (0x250)) = r4; /* 0x406c2: str.w r4, [r0, #0x250] */
    *(AliasWord *)(r0 + (0x254)) = r4; /* 0x406c6: str.w r4, [r0, #0x254] */
    *(AliasWord *)(r0 + (0x258)) = r4; /* 0x406ca: str.w r4, [r0, #0x258] */
    *(AliasWord *)(r0 + (0x25c)) = r4; /* 0x406ce: str.w r4, [r0, #0x25c] */
    *(AliasWord *)(r0 + (0x260)) = r4; /* 0x406d2: str.w r4, [r0, #0x260] */
    *(AliasWord *)(r0 + (0x270)) = r4; /* 0x406d6: str.w r4, [r0, #0x270] */
    *(AliasWord *)(r0 + (0x274)) = r4; /* 0x406da: str.w r4, [r0, #0x274] */
    *(AliasWord *)(r0 + (0x278)) = r4; /* 0x406de: str.w r4, [r0, #0x278] */
    *(AliasWord *)(r0 + (0x27c)) = r4; /* 0x406e2: str.w r4, [r0, #0x27c] */
    *(AliasWord *)(r0 + (0x280)) = r4; /* 0x406e6: str.w r4, [r0, #0x280] */
    *(AliasWord *)(r0 + (0x284)) = r4; /* 0x406ea: str.w r4, [r0, #0x284] */
    s1 = 0x1.60f0560000000p-2f; /* 0x406ee: vldr s1, [pc, #356] */
    s0 = 0x1.08b4400000000p+0f; /* 0x406f2: vldr s0, [pc, #356] */
    *(AliasWord *)(r0 + (0x288)) = r4; /* 0x406f6: str.w r4, [r0, #0x288] */
    r8 = r0; /* 0x406fa: mov r8, r0 */
    *(AliasWord *)(r0 + (0x28c)) = r4; /* 0x406fc: str.w r4, [r0, #0x28c] */
    *(AliasWord *)(r0 + (0x290)) = r4; /* 0x40700: str.w r4, [r0, #0x290] */
    s2 = -0x1.09601e0000000p+1f; /* 0x40704: vldr s2, [pc, #340] */
    r0 = r0 + (0x170); /* 0x40708: add.w r0, r0, #0x170 */
    s3 = 0x1.e787d00000000p+0f; /* 0x4070c: vldr s3, [pc, #336] */
    s7 = 0x1.095ede0000000p+1f; /* 0x40710: vldr s7, [pc, #336] */
    s4 = -0x1.e78a500000000p+0f; /* 0x40714: vldr s4, [pc, #336] */
    s5 = -0x1.f0c1e80000000p-1f; /* 0x40718: vldr s5, [pc, #336] */
    r12 = r0 + (0x10); /* 0x4071c: add.w r12, r0, #0x10 */
    s6 = -0x1.af7ea20000000p-2f; /* 0x40720: vldr s6, [pc, #332] */
    s8 = 0x1.911ef20000000p-2f; /* 0x40724: vldr s8, [pc, #332] */
    s9 = 0x1.ecf2940000000p-8f; /* 0x40728: vldr s9, [pc, #332] */
    flags_add(r5, 0x44, &n, &z, &c, &v); r5 = r5 + (0x44); /* 0x4072c: adds r5, #0x44 */
    s10 = 0x1.ecf2940000000p-8f; /* 0x4072e: vldr s10, [pc, #328] */
    s11 = -0x1.f84c360000000p-1f; /* 0x40732: vldr s11, [pc, #328] */
    *(AliasWord *)(r8 + (0x294)) = r4; /* 0x40736: str.w r4, [r8, #0x294] */
    r6 = r5 + (0x18); /* 0x4073a: add.w r6, r5, #0x18 */
    *(AliasWord *)(r8 + (0x298)) = r4; /* 0x4073e: str.w r4, [r8, #0x298] */
    r7 = r5 + (0x40); /* 0x40742: add.w r7, r5, #0x40 */
    *(AliasWord *)(r8 + (0x29c)) = r4; /* 0x40746: str.w r4, [r8, #0x29c] */
    r4 = r5 + (0x58); /* 0x4074a: add.w r4, r5, #0x58 */
    *(float *)(r0 + (0)) = s2; /* 0x4074e: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x40752: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x40756: vstr s7, [r0, #8] */
    *(float *)(r0 + (12)) = s4; /* 0x4075a: vstr s4, [r0, #12] */
    *(float *)(r12 + (0)) = s5; /* 0x4075e: vstr s5, [r12] */
    *(float *)(r12 + (4)) = s6; /* 0x40762: vstr s6, [r12, #4] */
    *(float *)(r12 + (8)) = s8; /* 0x40766: vstr s8, [r12, #8] */
    *(float *)(r5 + (0)) = s9; /* 0x4076a: vstr s9, [r5] */
    *(float *)(r5 + (4)) = s10; /* 0x4076e: vstr s10, [r5, #4] */
    r5 = r4 - (0x7c); /* 0x40772: sub.w r5, r4, #0x7c */
    r1 = r0 + (0x3c); /* 0x40776: add.w r1, r0, #0x3c */
    *(float *)(r5 + (0)) = s11; /* 0x4077a: vstr s11, [r5] */
    *(float *)(r1 + (0)) = s1; /* 0x4077e: vstr s1, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x40782: vstr s0, [r1, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x40786: vstr s0, [r1, #8] */
    s12 = 0x1.f491060000000p-1f; /* 0x4078a: vldr s12, [pc, #244] */
    *(float *)(r1 + (12)) = s1; /* 0x4078e: vstr s1, [r1, #12] */
    r2 = r0 + (0x4c); /* 0x40792: add.w r2, r0, #0x4c */
    s13 = 0x1.1c05140000000p-1f; /* 0x40796: vldr s13, [pc, #236] */
    s14 = 0x1.ccacf40000000p-3f; /* 0x4079a: vldr s14, [pc, #236] */
    *(float *)(r2 + (0)) = s12; /* 0x4079e: vstr s12, [r2] */
    s15 = 0x1.f93aa40000000p-1f; /* 0x407a2: vldr s15, [pc, #232] */
    *(float *)(r2 + (4)) = s13; /* 0x407a6: vstr s13, [r2, #4] */
    s16 = -0x1.f93aa40000000p-1f; /* 0x407aa: vldr s16, [pc, #228] */
    *(float *)(r2 + (8)) = s14; /* 0x407ae: vstr s14, [r2, #8] */
    s17 = -0x1.f275460000000p-1f; /* 0x407b2: vldr s17, [pc, #224] */
    *(float *)(r6 + (0)) = s15; /* 0x407b6: vstr s15, [r6] */
    r1 = r4 - (0x78); /* 0x407ba: sub.w r1, r4, #0x78 */
    *(float *)(r6 + (4)) = s16; /* 0x407be: vstr s16, [r6, #4] */
    s18 = 0x1.f7dcba0000000p-1f; /* 0x407c2: vldr s18, [pc, #212] */
    *(float *)(r1 + (0)) = s17; /* 0x407c6: vstr s17, [r1] */
    r3 = r0 + (0xb8); /* 0x407ca: add.w r3, r0, #0xb8 */
    flags_add(r0, 0xf4, &n, &z, &c, &v); r0 = r0 + (0xf4); /* 0x407ce: adds r0, #0xf4 */
    s19 = -0x1.f7dcba0000000p-1f; /* 0x407d0: vldr s19, [pc, #200] */
    flags_add(r1, 0x4, &n, &z, &c, &v); r1 = r1 + (0x4); /* 0x407d4: adds r1, r1, #0x4 */
    s20 = -0x1.efb9740000000p-1f; /* 0x407d6: vldr s20, [pc, #200] */
    *(float *)(r7 + (0)) = s18; /* 0x407da: vstr s18, [r7] */
    s21 = -0x1.9b21340000000p-3f; /* 0x407de: vldr s21, [pc, #196] */
    *(float *)(r7 + (4)) = s19; /* 0x407e2: vstr s19, [r7, #4] */
    s22 = -0x1.3f9c080000000p-4f; /* 0x407e6: vldr s22, [pc, #192] */
    *(float *)(r1 + (0)) = s20; /* 0x407ea: vstr s20, [r1] */
    s23 = 0x1.f6a65e0000000p-4f; /* 0x407ee: vldr s23, [pc, #188] */
    *(float *)(r3 + (0)) = s21; /* 0x407f2: vstr s21, [r3] */
    s24 = 0x1.ebc77c0000000p-7f; /* 0x407f6: vldr s24, [pc, #184] */
    *(float *)(r3 + (4)) = s22; /* 0x407fa: vstr s22, [r3, #4] */
    s2 = -0x1.b7c81c0000000p-1f; /* 0x407fe: vldr s2, [pc, #180] */
    *(float *)(r3 + (8)) = s23; /* 0x40802: vstr s23, [r3, #8] */
    s3 = -0x1.3e71660000000p+0f; /* 0x40806: vldr s3, [pc, #176] */
    *(float *)(r4 + (0)) = s24; /* 0x4080a: vstr s24, [r4] */
    s4 = 0x1.30eae00000000p+1f; /* 0x4080e: vldr s4, [pc, #172] */
    *(float *)(r4 + (4)) = s2; /* 0x40812: vstr s2, [r4, #4] */
    s5 = -0x1.23645a0000000p+0f; /* 0x40816: vldr s5, [pc, #168] */
    *(float *)(r0 + (0)) = s3; /* 0x4081a: vstr s3, [r0] */
    s6 = -0x1.67ddd20000000p+0f; /* 0x4081e: vldr s6, [pc, #164] */
    s7 = 0x1.af49140000000p-2f; /* 0x40822: vldr s7, [pc, #164] */
    *(float *)(r0 + (4)) = s4; /* 0x40826: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s5; /* 0x4082a: vstr s5, [r0, #8] */
    r12 = r4 + (0x8); /* 0x4082e: add.w r12, r4, #0x8 */
    *(float *)(r12 + (0)) = s6; /* 0x40832: vstr s6, [r12] */
    *(float *)(r12 + (4)) = s7; /* 0x40836: vstr s7, [r12, #4] */
    ; /* 0x4083a: vpop {d8, d9, d10, d11, d12} */
    return; /* 0x4083e: pop.w {r4, r5, r6, r7, r8, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x408cc: push.w {r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r3 = (uintptr_t)((uint8_t *)state + 0); /* 0x408d0: ldr r3, [pc, #0x3fc] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); /* 0x408d2: cmp r1, #0x0 */
    ; /* 0x408d4: vpush {d8, d9, d10, d11, d12, d13, d14} */
    r2 = *(uint16_t *)(r2 + (0)); /* 0x408d8: ldrh r2, [r2] */
    r9 = (uintptr_t)on;
    s0 = from_bits(r2); /* 0x408de: vmov s0, r2 */
    r2 = 0x0; /* 0x408e2: mov.w r2, #0x0 */
    s7 = (float)to_bits(s0); /* 0x408e6: vcvt.f32.u32 s7, s0 */
    *(float *)(r3 + (44)) = s7; /* 0x408ea: vstr s7, [r3, #44] */
    *(float *)(r3 + (48)) = s7; /* 0x408ee: vstr s7, [r3, #48] */
    ; /* 0x408f2: itt le */
    ; /* 0x408f4: vpople {d8, d9, d10, d11, d12, d13, d14} */
    if (z || n != v) { return; } /* 0x408f8: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    r10 = (uintptr_t)((uint8_t *)state + 3640); /* 0x408fc: ldr.w r10, [pc, #0x3d4] */
    lr = r10 - (0x1c); /* 0x40900: sub.w lr, r10, #0x1c */
    s25 = 0x1.6b851e0000000p+0f; /* 0x40904: vldr s25, [pc, #976] */
    s26 = 0x1.b645a20000000p-3f; /* 0x40908: vldr s26, [pc, #976] */
    s27 = 5.000000e-01f; /* 0x4090c: vmov.f32 s27, #5.000000e-01 */
    s28 = 0x1.7777780000000p-1f; /* 0x40910: vldr s28, [pc, #972] */
    s29 = 0x1.cccccc0000000p-1f; /* 0x40914: vldr s29, [pc, #972] */
    r3 = (uintptr_t)((uint8_t *)state + 0); /* 0x40918: ldr r3, [pc, #0x3b4] */
    r6 = r10 - (0x6d4); /* 0x4091a: subw r6, r10, #0x6d4 */
    s24 = 1.000000e+00f; /* 0x4091e: vmov.f32 s24, #1.000000e+00 */
    s2 = *(float *)(r3 + (20)); /* 0x40922: vldr s2, [r3, #20] */
    s5 = *(float *)(r3 + (12)); /* 0x40926: vldr s5, [r3, #12] */
    s1 = *(float *)(r3 + (16)); /* 0x4092a: vldr s1, [r3, #16] */
    s4 = *(float *)(r3 + (8)); /* 0x4092e: vldr s4, [r3, #8] */
    s8 = *(float *)(r3 + (4)); /* 0x40932: vldr s8, [r3, #4] */
    s0 = *(float *)(r3 + (0)); /* 0x40936: vldr s0, [r3] */
    ; /* 0x4093a: nop  */
L4093c: r3 = *(uint8_t *)(r9 + (0)); /* 0x4093c: ldrb.w r3, [r9] */
    flags_sub(r3, 0x0, &n, &z, &c, &v); /* 0x40940: cmp r3, #0x0 */
    if (z) { goto L40f80; } /* 0x40942: beq.w 0x40f80 */
    r7 = r0 + (((uint32_t)r2 << 2)); /* 0x40946: add.w r7, r0, r2, lsl #2 */
    r3 = (uintptr_t)((uint8_t *)state + 3656); /* 0x4094a: ldr r3, [pc, #0x39c] */
    s9 = *(float *)(r7 + (0)); /* 0x4094c: vldr s9, [r7] */
    r12 = r3 - (0x1c); /* 0x40950: sub.w r12, r3, #0x1c */
    *(float *)(r10 + (0)) = s9; /* 0x40954: vstr s9, [r10] */
    s3 = *(float *)(lr + (0)); /* 0x40958: vldr s3, [lr] */
    s20 = *(float *)(lr + (4)); /* 0x4095c: vldr s20, [lr, #4] */
    s12 = *(float *)(r10 + (4)); /* 0x40960: vldr s12, [r10, #4] */
    s3 = (s9 * s3); /* 0x40964: vmul.f32 s3, s9, s3 */
    s19 = *(float *)(lr + (8)); /* 0x40968: vldr s19, [lr, #8] */
    s10 = *(float *)(r10 + (8)); /* 0x4096c: vldr s10, [r10, #8] */
    s18 = *(float *)(lr + (12)); /* 0x40970: vldr s18, [lr, #12] */
    s3 = s3 + (s12 * s20); /* 0x40974: vmla.f32 s3, s12, s20 */
    s17 = *(float *)(r10 + (12)); /* 0x40978: vldr s17, [r10, #12] */
    s14 = *(float *)(r12 + (0)); /* 0x4097c: vldr s14, [r12] */
    s11 = *(float *)(r3 + (4)); /* 0x40980: vldr s11, [r3, #4] */
    s15 = *(float *)(r12 + (4)); /* 0x40984: vldr s15, [r12, #4] */
    s6 = *(float *)(r3 + (8)); /* 0x40988: vldr s6, [r3, #8] */
    s3 = s3 + (s10 * s19); /* 0x4098c: vmla.f32 s3, s10, s19 */
    s16 = *(float *)(r12 + (8)); /* 0x40990: vldr s16, [r12, #8] */
    s13 = *(float *)(r3 + (12)); /* 0x40994: vldr s13, [r3, #12] */
    r12 = (uintptr_t)((uint8_t *)state + 76); /* 0x40998: ldr.w r12, [pc, #0x350] */
    r4 = r12 - (0x8); /* 0x4099c: sub.w r4, r12, #0x8 */
    s3 = s3 + (s17 * s18); /* 0x409a0: vmla.f32 s3, s17, s18 */
    s3 = s3 - (s11 * s14); /* 0x409a4: vmls.f32 s3, s11, s14 */
    s3 = s3 - (s6 * s15); /* 0x409a8: vmls.f32 s3, s6, s15 */
    s3 = s3 - (s13 * s16); /* 0x409ac: vmls.f32 s3, s13, s16 */
    *(float *)(r3 + (0)) = s3; /* 0x409b0: vstr s3, [r3] */
    *(float *)(r10 + (12)) = s10; /* 0x409b4: vstr s10, [r10, #12] */
    *(float *)(r10 + (8)) = s12; /* 0x409b8: vstr s12, [r10, #8] */
    *(float *)(r10 + (4)) = s9; /* 0x409bc: vstr s9, [r10, #4] */
    *(float *)(r3 + (12)) = s6; /* 0x409c0: vstr s6, [r3, #12] */
    *(float *)(r3 + (8)) = s11; /* 0x409c4: vstr s11, [r3, #8] */
    *(float *)(r3 + (4)) = s3; /* 0x409c8: vstr s3, [r3, #4] */
    *(float *)(r12 + (0)) = s3; /* 0x409cc: vstr s3, [r12] */
    s6 = *(float *)(r4 + (0)); /* 0x409d0: vldr s6, [r4] */
    s12 = *(float *)(r4 + (4)); /* 0x409d4: vldr s12, [r4, #4] */
    s11 = *(float *)(r12 + (4)); /* 0x409d8: vldr s11, [r12, #4] */
    s6 = (s3 * s6); /* 0x409dc: vmul.f32 s6, s3, s6 */
    r3 = r4 + (0x10); /* 0x409e0: add.w r3, r4, #0x10 */
    r4 = r3 - (0x34); /* 0x409e4: sub.w r4, r3, #0x34 */
    s9 = *(float *)(r3 + (4)); /* 0x409e8: vldr s9, [r3, #4] */
    s6 = s6 + (s11 * s12); /* 0x409ec: vmla.f32 s6, s11, s12 */
    s10 = *(float *)(r4 + (0)); /* 0x409f0: vldr s10, [r4] */
    s23 = (s3 * s25); /* 0x409f4: vmul.f32 s23, s3, s25 */
    s6 = s6 - (s9 * s10); /* 0x409f8: vmls.f32 s6, s9, s10 */
    *(float *)(r3 + (0)) = s6; /* 0x409fc: vstr s6, [r3] */
    *(float *)(r12 + (4)) = s3; /* 0x40a00: vstr s3, [r12, #4] */
    *(float *)(r3 + (4)) = s6; /* 0x40a04: vstr s6, [r3, #4] */
    r3 = (uintptr_t)((uint8_t *)state + 3700); /* 0x40a08: ldr r3, [pc, #0x2e4] */
    s22 = (s6 * s26); /* 0x40a0a: vmul.f32 s22, s6, s26 */
    r4 = r3 - (0x1c); /* 0x40a0e: sub.w r4, r3, #0x1c */
    *(float *)(r3 + (0)) = s3; /* 0x40a12: vstr s3, [r3] */
    s15 = *(float *)(r4 + (0)); /* 0x40a16: vldr s15, [r4] */
    s14 = *(float *)(r4 + (4)); /* 0x40a1a: vldr s14, [r4, #4] */
    s16 = *(float *)(r3 + (4)); /* 0x40a1e: vldr s16, [r3, #4] */
    s6 = (s3 * s15); /* 0x40a22: vmul.f32 s6, s3, s15 */
    s13 = *(float *)(r4 + (8)); /* 0x40a26: vldr s13, [r4, #8] */
    s17 = *(float *)(r3 + (8)); /* 0x40a2a: vldr s17, [r3, #8] */
    s20 = *(float *)(r3 + (12)); /* 0x40a2e: vldr s20, [r3, #12] */
    s6 = s6 + (s16 * s14); /* 0x40a32: vmla.f32 s6, s16, s14 */
    s12 = *(float *)(r4 + (12)); /* 0x40a36: vldr s12, [r4, #12] */
    r12 = r3 + (0x10); /* 0x40a3a: add.w r12, r3, #0x10 */
    r5 = r3 - (0xc); /* 0x40a3e: sub.w r5, r3, #0xc */
    s18 = *(float *)(r12 + (4)); /* 0x40a42: vldr s18, [r12, #4] */
    s11 = *(float *)(r5 + (0)); /* 0x40a46: vldr s11, [r5] */
    s6 = s6 + (s17 * s13); /* 0x40a4a: vmla.f32 s6, s17, s13 */
    s10 = *(float *)(r5 + (4)); /* 0x40a4e: vldr s10, [r5, #4] */
    s19 = *(float *)(r12 + (8)); /* 0x40a52: vldr s19, [r12, #8] */
    s9 = *(float *)(r5 + (8)); /* 0x40a56: vldr s9, [r5, #8] */
    s21 = *(float *)(r12 + (12)); /* 0x40a5a: vldr s21, [r12, #12] */
    s6 = s6 + (s20 * s12); /* 0x40a5e: vmla.f32 s6, s20, s12 */
    s6 = s6 - (s18 * s11); /* 0x40a62: vmls.f32 s6, s18, s11 */
    s6 = s6 - (s19 * s10); /* 0x40a66: vmls.f32 s6, s19, s10 */
    s6 = s6 - (s21 * s9); /* 0x40a6a: vmls.f32 s6, s21, s9 */
    fn = (s7 < 0.0f); fz = (s7 == 0.0f); fv = (s7 != s7 || 0.0f != 0.0f); fc = !fn; /* 0x40a6e: vcmpe.f32 s7, #0 */
    *(float *)(r12 + (0)) = s6; /* 0x40a72: vstr s6, [r12] */
    *(float *)(r3 + (12)) = s17; /* 0x40a76: vstr s17, [r3, #12] */
    *(float *)(r3 + (8)) = s16; /* 0x40a7a: vstr s16, [r3, #8] */
    *(float *)(r3 + (4)) = s3; /* 0x40a7e: vstr s3, [r3, #4] */
    *(float *)(r12 + (12)) = s19; /* 0x40a82: vstr s19, [r12, #12] */
    n = fn; z = fz; c = fc; v = fv; /* 0x40a86: vmrs APSR_nzcv, fpscr */
    *(float *)(r12 + (8)) = s18; /* 0x40a8a: vstr s18, [r12, #8] */
    *(float *)(r12 + (4)) = s6; /* 0x40a8e: vstr s6, [r12, #4] */
    ; /* 0x40a92: itt eq */
    if (z) { s8 = 0x1.2cf82c0000000p-16f; } /* 0x40a94: vldreq s8, [pc, #604] */
    if (z) { s0 = s27; } /* 0x40a98: vmoveq.f32 s0, s27 */
    if (z) { goto L40adc; } /* 0x40a9c: beq 0x40adc */
    r3 = to_bits(s7); /* 0x40a9e: vmov r3, s7 */
    flags_sub(r3, 0x3f800000, &n, &z, &c, &v); /* 0x40aa2: cmp.w r3, #0x3f800000 */
    ; /* 0x40aa6: itt eq */
    if (z) { s8 = 0x1.2cf82c0000000p-16f; } /* 0x40aa8: vldreq s8, [pc, #584] */
    if (z) { s0 = s28; } /* 0x40aac: vmoveq.f32 s0, s28 */
    if (z) { goto L40adc; } /* 0x40ab0: beq 0x40adc */
    r3 = to_bits(s7); /* 0x40ab2: vmov r3, s7 */
    flags_sub(r3, 0x40000000, &n, &z, &c, &v); /* 0x40ab6: cmp.w r3, #0x40000000 */
    ; /* 0x40aba: itt eq */
    if (z) { s8 = 0x1.8e025e0000000p-16f; } /* 0x40abc: vldreq s8, [pc, #568] */
    if (z) { s0 = s29; } /* 0x40ac0: vmoveq.f32 s0, s29 */
    if (z) { goto L40adc; } /* 0x40ac4: beq 0x40adc */
    r3 = to_bits(s7); /* 0x40ac6: vmov r3, s7 */
    r12 = r3 - (0x40000000); /* 0x40aca: sub.w r12, r3, #0x40000000 */
    flags_sub(r12, 0x400000, &n, &z, &c, &v); r12 = r12 - (0x400000); /* 0x40ace: subs.w r12, r12, #0x400000 */
    ; /* 0x40ad2: itt eq */
    if (z) { s8 = 0x1.8e025e0000000p-16f; } /* 0x40ad4: vldreq s8, [pc, #544] */
    if (z) { s0 = s24; } /* 0x40ad8: vmoveq.f32 s0, s24 */
L40adc: s1 = s1 + (s4 * s8); /* 0x40adc: vmla.f32 s1, s4, s8 */
    r3 = to_bits(s1); /* 0x40ae0: vmov r3, s1 */
    flags_sub(r3, 0x3f800000, &n, &z, &c, &v); /* 0x40ae4: cmp.w r3, #0x3f800000 */
    ; /* 0x40ae8: itt ge */
    if (n == v) { s4 = -1.000000e+00f; } /* 0x40aea: vmovge.f32 s4, #-1.000000e+00 */
    if (n == v) { s1 = s24; } /* 0x40aee: vmovge.f32 s1, s24 */
    if (n == v) { goto L40b06; } /* 0x40af2: bge 0x40b06 */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x40af4: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40af8: vmrs APSR_nzcv, fpscr */
    ; /* 0x40afc: itt lo */
    if (!c) { s4 = s24; } /* 0x40afe: vmovlo.f32 s4, s24 */
    if (!c) { s1 = 0x0.0p+0f; } /* 0x40b02: vldrlo s1, [pc, #504] */
L40b06: s2 = s2 + (s5 * s8); /* 0x40b06: vmla.f32 s2, s5, s8 */
    r3 = to_bits(s2); /* 0x40b0a: vmov r3, s2 */
    flags_sub(r3, 0x3f800000, &n, &z, &c, &v); /* 0x40b0e: cmp.w r3, #0x3f800000 */
    ; /* 0x40b12: itt ge */
    if (n == v) { s5 = -1.000000e+00f; } /* 0x40b14: vmovge.f32 s5, #-1.000000e+00 */
    if (n == v) { s2 = s24; } /* 0x40b18: vmovge.f32 s2, s24 */
    if (n == v) { goto L40b30; } /* 0x40b1c: bge 0x40b30 */
    fn = (s2 < 0.0f); fz = (s2 == 0.0f); fv = (s2 != s2 || 0.0f != 0.0f); fc = !fn; /* 0x40b1e: vcmpe.f32 s2, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x40b22: vmrs APSR_nzcv, fpscr */
    ; /* 0x40b26: itt lo */
    if (!c) { s5 = s24; } /* 0x40b28: vmovlo.f32 s5, s24 */
    if (!c) { s2 = 0x0.0p+0f; } /* 0x40b2c: vldrlo s2, [pc, #460] */
L40b30: s17 = 0x1.0700000000000p+8f; /* 0x40b30: vldr s17, [pc, #460] */
    s3 = 1.500000e+01f; /* 0x40b34: vmov.f32 s3, #1.500000e+01 */
    s16 = 0x1.2c00000000000p+7f; /* 0x40b38: vldr s16, [pc, #456] */
    s19 = (s17 * s1); /* 0x40b3c: vmul.f32 s19, s17, s1 */
    s18 = (s17 * s2); /* 0x40b40: vmul.f32 s18, s17, s2 */
    s17 = s3; /* 0x40b44: vmov.f32 s17, s3 */
    r3 = (uintptr_t)((uint8_t *)state + 52); /* 0x40b48: ldr r3, [pc, #0x1bc] */
    r5 = 0x0; z = (r5 == 0); n = ((int32_t)r5 < 0); /* 0x40b4a: movs r5, #0x0 */
    s17 = s17 + (s19 * s0); /* 0x40b4c: vmla.f32 s17, s19, s0 */
    s3 = s3 + (s18 * s0); /* 0x40b50: vmla.f32 s3, s18, s0 */
    r12 = (uintptr_t)((uint8_t *)state + 172); /* 0x40b54: ldr.w r12, [pc, #0x1b4] */
    r8 = *(AliasWord *)(r3 + (0)); /* 0x40b58: ldr.w r8, [r3] */
    s17 = (s16 + s17); /* 0x40b5c: vadd.f32 s17, s16, s17 */
    s16 = (s16 + s3); /* 0x40b60: vadd.f32 s16, s16, s3 */
    r11 = r12 + (((uint32_t)r8 << 2)); /* 0x40b64: add.w r11, r12, r8, lsl #2 */
    r8 = r8 + (0x1); /* 0x40b68: add.w r8, r8, #0x1 */
    s3 = from_bits((uint32_t)truncate_signed(s17)); /* 0x40b6c: vcvt.s32.f32 s3, s17 */
    *(float *)(r11 + (0)) = s6; /* 0x40b70: vstr s6, [r11] */
    flags_sub(r8, 0x1ae, &n, &z, &c, &v); /* 0x40b74: cmp.w r8, #0x1ae */
    *(AliasWord *)(r3 + (0)) = r8; /* 0x40b78: str.w r8, [r3] */
    r4 = to_bits(s3); /* 0x40b7c: vmov r4, s3 */
    s3 = from_bits(r4); /* 0x40b80: vmov s3, r4 */
    s3 = (float)(int32_t)to_bits(s3); /* 0x40b84: vcvt.f32.s32 s3, s3 */
    s3 = (s17 - s3); /* 0x40b88: vsub.f32 s3, s17, s3 */
    ; /* 0x40b8c: it ge */
    if (n == v) { *(AliasWord *)(r3 + (0)) = r5; } /* 0x40b8e: strge r5, [r3] */
    r8 = (uintptr_t)((uint8_t *)state + 60); /* 0x40b90: ldr.w r8, [pc, #0x17c] */
    r11 = *(AliasWord *)(r3 + (0)); /* 0x40b94: ldr.w r11, [r3] */
    flags_sub(r11, r4, &n, &z, &c, &v); r4 = r11 - (r4); /* 0x40b98: subs.w r4, r11, r4 */
    *(AliasWord *)(r8 + (0)) = r4; /* 0x40b9c: str.w r4, [r8] */
    ; /* 0x40ba0: itt mi */
    if (n) { r4 = r4 + (0x1ae); } /* 0x40ba2: addmi.w r4, r4, #0x1ae */
    if (n) { *(AliasWord *)(r8 + (0)) = r4; } /* 0x40ba6: strmi.w r4, [r8] */
    r11 = r12 + (((uint32_t)r4 << 2)); /* 0x40baa: add.w r11, r12, r4, lsl #2 */
    flags_sub(r4, 0x1, &n, &z, &c, &v); r4 = r4 - (0x1); /* 0x40bae: subs r4, r4, #0x1 */
    s17 = *(float *)(r11 + (0)); /* 0x40bb0: vldr s17, [r11] */
    *(AliasWord *)(r8 + (0)) = r4; /* 0x40bb4: str.w r4, [r8] */
    ; /* 0x40bb8: itt mi */
    if (n) { r4 = r4 + (0x1ae); } /* 0x40bba: addmi.w r4, r4, #0x1ae */
    if (n) { *(AliasWord *)(r8 + (0)) = r4; } /* 0x40bbe: strmi.w r4, [r8] */
    r12 = r12 + (((uint32_t)r4 << 2)); /* 0x40bc2: add.w r12, r12, r4, lsl #2 */
    r4 = *(AliasWord *)(r3 + (0x4)); /* 0x40bc6: ldr r4, [r3, #0x4] */
    s19 = (s24 - s3); /* 0x40bc8: vsub.f32 s19, s24, s3 */
    s18 = *(float *)(r12 + (0)); /* 0x40bcc: vldr s18, [r12] */
    r11 = r6 + (((uint32_t)r4 << 2)); /* 0x40bd0: add.w r11, r6, r4, lsl #2 */
    flags_add(r4, 0x1, &n, &z, &c, &v); r4 = r4 + (0x1); /* 0x40bd4: adds r4, r4, #0x1 */
    s3 = (s18 * s3); /* 0x40bd6: vmul.f32 s3, s18, s3 */
    *(float *)(r11 + (0)) = s6; /* 0x40bda: vstr s6, [r11] */
    flags_sub(r4, 0x1ae, &n, &z, &c, &v); /* 0x40bde: cmp.w r4, #0x1ae */
    *(AliasWord *)(r3 + (0x4)) = r4; /* 0x40be2: str r4, [r3, #0x4] */
    s3 = s3 + (s17 * s19); /* 0x40be4: vmla.f32 s3, s17, s19 */
    s17 = from_bits((uint32_t)truncate_signed(s16)); /* 0x40be8: vcvt.s32.f32 s17, s16 */
    r12 = to_bits(s17); /* 0x40bec: vmov r12, s17 */
    s17 = from_bits(r12); /* 0x40bf0: vmov s17, r12 */
    s17 = (float)(int32_t)to_bits(s17); /* 0x40bf4: vcvt.f32.s32 s17, s17 */
    s16 = (s16 - s17); /* 0x40bf8: vsub.f32 s16, s16, s17 */
    ; /* 0x40bfc: it ge */
    if (n == v) { *(AliasWord *)(r3 + (0x4)) = r5; } /* 0x40bfe: strge r5, [r3, #0x4] */
    r3 = *(AliasWord *)(r3 + (0x4)); /* 0x40c00: ldr r3, [r3, #0x4] */
    flags_sub(r3, r12, &n, &z, &c, &v); r3 = r3 - (r12); /* 0x40c02: subs.w r3, r3, r12 */
    *(AliasWord *)(r8 + (0x4)) = r3; /* 0x40c06: str.w r3, [r8, #0x4] */
    ; /* 0x40c0a: itt mi */
    if (n) { r3 = r3 + (0x1ae); } /* 0x40c0c: addmi.w r3, r3, #0x1ae */
    if (n) { *(AliasWord *)(r8 + (0x4)) = r3; } /* 0x40c10: strmi.w r3, [r8, #0x4] */
    r12 = r6 + (((uint32_t)r3 << 2)); /* 0x40c14: add.w r12, r6, r3, lsl #2 */
    flags_sub(r3, 0x1, &n, &z, &c, &v); r3 = r3 - (0x1); /* 0x40c18: subs r3, r3, #0x1 */
    s6 = *(float *)(r12 + (0)); /* 0x40c1a: vldr s6, [r12] */
    *(AliasWord *)(r8 + (0x4)) = r3; /* 0x40c1e: str.w r3, [r8, #0x4] */
    ; /* 0x40c22: itt mi */
    if (n) { r3 = r3 + (0x1ae); } /* 0x40c24: addmi.w r3, r3, #0x1ae */
    if (n) { *(AliasWord *)(r8 + (0x4)) = r3; } /* 0x40c28: strmi.w r3, [r8, #0x4] */
    r3 = r6 + (((uint32_t)r3 << 2)); /* 0x40c2c: add.w r3, r6, r3, lsl #2 */
    s18 = (s24 - s16); /* 0x40c30: vsub.f32 s18, s24, s16 */
    s17 = *(float *)(r3 + (0)); /* 0x40c34: vldr s17, [r3] */
    r3 = (uintptr_t)((uint8_t *)state + 3732); /* 0x40c38: ldr r3, [pc, #0xd8] */
    s16 = (s17 * s16); /* 0x40c3a: vmul.f32 s16, s17, s16 */
    *(float *)(r3 + (0)) = s3; /* 0x40c3e: vstr s3, [r3] */
    s20 = *(float *)(r3 + (4)); /* 0x40c42: vldr s20, [r3, #4] */
    s19 = *(float *)(r3 + (8)); /* 0x40c46: vldr s19, [r3, #8] */
    s16 = s16 + (s6 * s18); /* 0x40c4a: vmla.f32 s16, s6, s18 */
    s6 = (s3 * s15); /* 0x40c4e: vmul.f32 s6, s3, s15 */
    s17 = *(float *)(r3 + (12)); /* 0x40c52: vldr s17, [r3, #12] */
    r12 = r3 + (0x10); /* 0x40c56: add.w r12, r3, #0x10 */
    s6 = s6 + (s20 * s14); /* 0x40c5a: vmla.f32 s6, s20, s14 */
    s18 = *(float *)(r12 + (4)); /* 0x40c5e: vldr s18, [r12, #4] */
    s21 = *(float *)(r12 + (12)); /* 0x40c62: vldr s21, [r12, #12] */
    s6 = s6 + (s19 * s13); /* 0x40c66: vmla.f32 s6, s19, s13 */
    s6 = s6 + (s17 * s12); /* 0x40c6a: vmla.f32 s6, s17, s12 */
    s17 = *(float *)(r12 + (8)); /* 0x40c6e: vldr s17, [r12, #8] */
    s6 = s6 - (s18 * s11); /* 0x40c72: vmls.f32 s6, s18, s11 */
    s6 = s6 - (s17 * s10); /* 0x40c76: vmls.f32 s6, s17, s10 */
    s6 = s6 - (s21 * s9); /* 0x40c7a: vmls.f32 s6, s21, s9 */
    *(float *)(r12 + (0)) = s6; /* 0x40c7e: vstr s6, [r12] */
    *(float *)(r3 + (12)) = s19; /* 0x40c82: vstr s19, [r3, #12] */
    *(float *)(r3 + (8)) = s20; /* 0x40c86: vstr s20, [r3, #8] */
    *(float *)(r3 + (4)) = s3; /* 0x40c8a: vstr s3, [r3, #4] */
    *(float *)(r12 + (12)) = s17; /* 0x40c8e: vstr s17, [r12, #12] */
    flags_add(r3, 0x20, &n, &z, &c, &v); r3 = r3 + (0x20); /* 0x40c92: adds r3, #0x20 */
    *(float *)(r12 + (8)) = s18; /* 0x40c94: vstr s18, [r12, #8] */
    *(float *)(r12 + (4)) = s6; /* 0x40c98: vstr s6, [r12, #4] */
    *(float *)(r3 + (0)) = s16; /* 0x40c9c: vstr s16, [r3] */
    s3 = (s16 * s15); /* 0x40ca0: vmul.f32 s3, s16, s15 */
    s15 = *(float *)(r3 + (4)); /* 0x40ca4: vldr s15, [r3, #4] */
    s17 = *(float *)(r3 + (8)); /* 0x40ca8: vldr s17, [r3, #8] */
    r12 = r3 + (0x10); /* 0x40cac: add.w r12, r3, #0x10 */
    s3 = s3 + (s15 * s14); /* 0x40cb0: vmla.f32 s3, s15, s14 */
    s14 = *(float *)(r3 + (12)); /* 0x40cb4: vldr s14, [r3, #12] */
    s3 = s3 + (s17 * s13); /* 0x40cb8: vmla.f32 s3, s17, s13 */
    s13 = *(float *)(r12 + (4)); /* 0x40cbc: vldr s13, [r12, #4] */
    s3 = s3 + (s14 * s12); /* 0x40cc0: vmla.f32 s3, s14, s12 */
    s12 = *(float *)(r12 + (8)); /* 0x40cc4: vldr s12, [r12, #8] */
    s3 = s3 - (s13 * s11); /* 0x40cc8: vmls.f32 s3, s13, s11 */
    goto L40d18; /* 0x40ccc: b 0x40d18 */
L40d18: s3 = s3 - (s12 * s10); /* 0x40d18: vmls.f32 s3, s12, s10 */
    s11 = *(float *)(r12 + (12)); /* 0x40d1c: vldr s11, [r12, #12] */
    s3 = s3 - (s11 * s9); /* 0x40d20: vmls.f32 s3, s11, s9 */
    *(float *)(r12 + (0)) = s3; /* 0x40d24: vstr s3, [r12] */
    *(float *)(r3 + (12)) = s17; /* 0x40d28: vstr s17, [r3, #12] */
    *(float *)(r3 + (8)) = s15; /* 0x40d2c: vstr s15, [r3, #8] */
    *(float *)(r3 + (4)) = s16; /* 0x40d30: vstr s16, [r3, #4] */
    r3 = (uintptr_t)((uint8_t *)state + 100); /* 0x40d34: ldr r3, [pc, #0x274] */
    *(float *)(r12 + (12)) = s12; /* 0x40d36: vstr s12, [r12, #12] */
    *(float *)(r12 + (8)) = s13; /* 0x40d3a: vstr s13, [r12, #8] */
    *(float *)(r12 + (4)) = s3; /* 0x40d3e: vstr s3, [r12, #4] */
    *(float *)(r3 + (0)) = s6; /* 0x40d42: vstr s6, [r3] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x40d46: subs r3, #0x8 */
    s11 = *(float *)(r3 + (0)); /* 0x40d48: vldr s11, [r3] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x40d4c: adds r3, #0x8 */
    s12 = *(float *)(r3 + (4)); /* 0x40d4e: vldr s12, [r3, #4] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x40d52: subs r3, #0x8 */
    s9 = (s6 * s11); /* 0x40d54: vmul.f32 s9, s6, s11 */
    s10 = *(float *)(r3 + (4)); /* 0x40d58: vldr s10, [r3, #4] */
    flags_add(r3, 0x10, &n, &z, &c, &v); r3 = r3 + (0x10); /* 0x40d5c: adds r3, #0x10 */
    s9 = s9 + (s12 * s10); /* 0x40d5e: vmla.f32 s9, s12, s10 */
    s13 = *(float *)(r3 + (4)); /* 0x40d62: vldr s13, [r3, #4] */
    flags_sub(r3, 0x48, &n, &z, &c, &v); r3 = r3 - (0x48); /* 0x40d66: subs r3, #0x48 */
    s12 = *(float *)(r3 + (0)); /* 0x40d68: vldr s12, [r3] */
    flags_add(r3, 0x48, &n, &z, &c, &v); r3 = r3 + (0x48); /* 0x40d6c: adds r3, #0x48 */
    s9 = s9 - (s13 * s12); /* 0x40d6e: vmls.f32 s9, s13, s12 */
    *(float *)(r3 + (0)) = s9; /* 0x40d72: vstr s9, [r3] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x40d76: subs r3, #0x8 */
    *(float *)(r3 + (4)) = s6; /* 0x40d78: vstr s6, [r3, #4] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x40d7c: adds r3, #0x8 */
    s6 = (s3 * s11); /* 0x40d7e: vmul.f32 s6, s3, s11 */
    *(float *)(r3 + (4)) = s9; /* 0x40d82: vstr s9, [r3, #4] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x40d86: adds r3, #0x8 */
    *(float *)(r3 + (0)) = s3; /* 0x40d88: vstr s3, [r3] */
    s11 = *(float *)(r3 + (4)); /* 0x40d8c: vldr s11, [r3, #4] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x40d90: adds r3, #0x8 */
    s6 = s6 + (s11 * s10); /* 0x40d92: vmla.f32 s6, s11, s10 */
    s10 = *(float *)(r3 + (4)); /* 0x40d96: vldr s10, [r3, #4] */
    s6 = s6 - (s10 * s12); /* 0x40d9a: vmls.f32 s6, s10, s12 */
    *(float *)(r3 + (0)) = s6; /* 0x40d9e: vstr s6, [r3] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x40da2: subs r3, #0x8 */
    *(float *)(r3 + (4)) = s3; /* 0x40da4: vstr s3, [r3, #4] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x40da8: adds r3, #0x8 */
    *(float *)(r3 + (4)) = s6; /* 0x40daa: vstr s6, [r3, #4] */
    flags_add(r3, 0x10, &n, &z, &c, &v); r3 = r3 + (0x10); /* 0x40dae: adds r3, #0x10 */
    *(float *)(r3 + (0)) = s3; /* 0x40db0: vstr s3, [r3] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x40db4: subs r3, #0x8 */
    s10 = *(float *)(r3 + (0)); /* 0x40db6: vldr s10, [r3] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x40dba: adds r3, #0x8 */
    s11 = *(float *)(r3 + (4)); /* 0x40dbc: vldr s11, [r3, #4] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x40dc0: subs r3, #0x8 */
    s10 = (s3 * s10); /* 0x40dc2: vmul.f32 s10, s3, s10 */
    s12 = *(float *)(r3 + (4)); /* 0x40dc6: vldr s12, [r3, #4] */
    flags_add(r3, 0x10, &n, &z, &c, &v); r3 = r3 + (0x10); /* 0x40dca: adds r3, #0x10 */
    r12 = r3 - (0x6c); /* 0x40dcc: sub.w r12, r3, #0x6c */
    s10 = s10 + (s11 * s12); /* 0x40dd0: vmla.f32 s10, s11, s12 */
    s11 = *(float *)(r3 + (4)); /* 0x40dd4: vldr s11, [r3, #4] */
    s12 = *(float *)(r12 + (0)); /* 0x40dd8: vldr s12, [r12] */
    r12 = r3 - (0x8); /* 0x40ddc: sub.w r12, r3, #0x8 */
    s10 = s10 - (s11 * s12); /* 0x40de0: vmls.f32 s10, s11, s12 */
    *(float *)(r3 + (0)) = s10; /* 0x40de4: vstr s10, [r3] */
    *(float *)(r12 + (4)) = s3; /* 0x40de8: vstr s3, [r12, #4] */
    *(float *)(r3 + (4)) = s10; /* 0x40dec: vstr s10, [r3, #4] */
    s3 = 0x1.3333340000000p+0f; /* 0x40df0: vldr s3, [pc, #444] */
    s9 = s9 + (s10 * s3); /* 0x40df4: vmla.f32 s9, s10, s3 */
    s11 = 0x1.3ae1480000000p+0f; /* 0x40df8: vldr s11, [pc, #440] */
    s10 = (s23 + s22); /* 0x40dfc: vadd.f32 s10, s23, s22 */
    r3 = (uintptr_t)((uint8_t *)state + 3904); /* 0x40e00: ldr r3, [pc, #0x1b4] */
    r12 = r3 - (0x60); /* 0x40e02: sub.w r12, r3, #0x60 */
    s3 = s10; /* 0x40e06: vmov.f32 s3, s10 */
    r4 = r3 - (0x6c); /* 0x40e0a: sub.w r4, r3, #0x6c */
    s3 = s3 + (s9 * s11); /* 0x40e0e: vmla.f32 s3, s9, s11 */
    s9 = *(float *)(r3 + (0)); /* 0x40e12: vldr s9, [r3] */
    s9 = (s3 - s9); /* 0x40e16: vsub.f32 s9, s3, s9 */
    *(float *)(r12 + (0)) = s9; /* 0x40e1a: vstr s9, [r12] */
    s20 = *(float *)(r4 + (0)); /* 0x40e1e: vldr s20, [r4] */
    s11 = *(float *)(r12 + (4)); /* 0x40e22: vldr s11, [r12, #4] */
    s19 = *(float *)(r4 + (4)); /* 0x40e26: vldr s19, [r4, #4] */
    s3 = (s9 * s20); /* 0x40e2a: vmul.f32 s3, s9, s20 */
    s12 = *(float *)(r12 + (8)); /* 0x40e2e: vldr s12, [r12, #8] */
    s18 = *(float *)(r4 + (8)); /* 0x40e32: vldr s18, [r4, #8] */
    r4 = r3 - (0x54); /* 0x40e36: sub.w r4, r3, #0x54 */
    r5 = (uintptr_t)((uint8_t *)state + 164); /* 0x40e3a: ldr r5, [pc, #0x184] */
    s3 = s3 + (s11 * s19); /* 0x40e3c: vmla.f32 s3, s11, s19 */
    s3 = s3 + (s12 * s18); /* 0x40e40: vmla.f32 s3, s12, s18 */
    s12 = *(float *)(r4 + (4)); /* 0x40e44: vldr s12, [r4, #4] */
    r4 = (uintptr_t)((uint8_t *)state + 156); /* 0x40e48: ldr r4, [pc, #0x170] */
    s17 = *(float *)(r4 + (0)); /* 0x40e4a: vldr s17, [r4] */
    r4 = r3 - (0x54); /* 0x40e4e: sub.w r4, r3, #0x54 */
    s13 = *(float *)(r4 + (8)); /* 0x40e52: vldr s13, [r4, #8] */
    r4 = (uintptr_t)((uint8_t *)state + 156); /* 0x40e56: ldr r4, [pc, #0x164] */
    s3 = s3 - (s12 * s17); /* 0x40e58: vmls.f32 s3, s12, s17 */
    s16 = *(float *)(r4 + (4)); /* 0x40e5c: vldr s16, [r4, #4] */
    r4 = r3 - (0x54); /* 0x40e60: sub.w r4, r3, #0x54 */
    s3 = s3 - (s13 * s16); /* 0x40e64: vmls.f32 s3, s13, s16 */
    *(float *)(r4 + (0)) = s3; /* 0x40e68: vstr s3, [r4] */
    *(float *)(r12 + (8)) = s11; /* 0x40e6c: vstr s11, [r12, #8] */
    *(float *)(r12 + (4)) = s9; /* 0x40e70: vstr s9, [r12, #4] */
    r12 = r3 - (0x54); /* 0x40e74: sub.w r12, r3, #0x54 */
    r4 = r3 - (0x30); /* 0x40e78: sub.w r4, r3, #0x30 */
    *(float *)(r12 + (8)) = s12; /* 0x40e7c: vstr s12, [r12, #8] */
    *(float *)(r12 + (4)) = s3; /* 0x40e80: vstr s3, [r12, #4] */
    r12 = r3 - (0x24); /* 0x40e84: sub.w r12, r3, #0x24 */
    *(float *)(r12 + (0)) = s3; /* 0x40e88: vstr s3, [r12] */
    s15 = *(float *)(r4 + (0)); /* 0x40e8c: vldr s15, [r4] */
    s22 = *(float *)(r12 + (4)); /* 0x40e90: vldr s22, [r12, #4] */
    s14 = *(float *)(r4 + (4)); /* 0x40e94: vldr s14, [r4, #4] */
    s9 = (s3 * s15); /* 0x40e98: vmul.f32 s9, s3, s15 */
    s11 = *(float *)(r12 + (8)); /* 0x40e9c: vldr s11, [r12, #8] */
    s13 = *(float *)(r4 + (8)); /* 0x40ea0: vldr s13, [r4, #8] */
    r4 = r3 - (0x18); /* 0x40ea4: sub.w r4, r3, #0x18 */
    s9 = s9 + (s22 * s14); /* 0x40ea8: vmla.f32 s9, s22, s14 */
    s21 = *(float *)(r4 + (4)); /* 0x40eac: vldr s21, [r4, #4] */
    s12 = *(float *)(r5 + (0)); /* 0x40eb0: vldr s12, [r5] */
    s23 = *(float *)(r4 + (8)); /* 0x40eb4: vldr s23, [r4, #8] */
    s9 = s9 + (s11 * s13); /* 0x40eb8: vmla.f32 s9, s11, s13 */
    s11 = *(float *)(r5 + (4)); /* 0x40ebc: vldr s11, [r5, #4] */
    s9 = s9 - (s21 * s12); /* 0x40ec0: vmls.f32 s9, s21, s12 */
    s9 = s9 - (s23 * s11); /* 0x40ec4: vmls.f32 s9, s23, s11 */
    *(float *)(r4 + (0)) = s9; /* 0x40ec8: vstr s9, [r4] */
    *(float *)(r12 + (8)) = s22; /* 0x40ecc: vstr s22, [r12, #8] */
    *(float *)(r12 + (4)) = s3; /* 0x40ed0: vstr s3, [r12, #4] */
    *(float *)(r4 + (8)) = s21; /* 0x40ed4: vstr s21, [r4, #8] */
    s21 = 0x1.3ae1480000000p+0f; /* 0x40ed8: vldr s21, [pc, #216] */
    *(float *)(r4 + (4)) = s9; /* 0x40edc: vstr s9, [r4, #4] */
    r4 = r3 - (0x48); /* 0x40ee0: sub.w r4, r3, #0x48 */
    s10 = s10 + (s6 * s21); /* 0x40ee4: vmla.f32 s10, s6, s21 */
    r12 = r3 - (0x3c); /* 0x40ee8: sub.w r12, r3, #0x3c */
    s9 = (s10 - s9); /* 0x40eec: vsub.f32 s9, s10, s9 */
    *(float *)(r4 + (0)) = s9; /* 0x40ef0: vstr s9, [r4] */
    s6 = (s9 * s20); /* 0x40ef4: vmul.f32 s6, s9, s20 */
    s20 = *(float *)(r4 + (4)); /* 0x40ef8: vldr s20, [r4, #4] */
    s10 = *(float *)(r4 + (8)); /* 0x40efc: vldr s10, [r4, #8] */
    s6 = s6 + (s20 * s19); /* 0x40f00: vmla.f32 s6, s20, s19 */
    s6 = s6 + (s10 * s18); /* 0x40f04: vmla.f32 s6, s10, s18 */
    s10 = *(float *)(r12 + (4)); /* 0x40f08: vldr s10, [r12, #4] */
    s6 = s6 - (s10 * s17); /* 0x40f0c: vmls.f32 s6, s10, s17 */
    s17 = *(float *)(r12 + (8)); /* 0x40f10: vldr s17, [r12, #8] */
    s6 = s6 - (s17 * s16); /* 0x40f14: vmls.f32 s6, s17, s16 */
    *(float *)(r12 + (0)) = s6; /* 0x40f18: vstr s6, [r12] */
    *(float *)(r4 + (8)) = s20; /* 0x40f1c: vstr s20, [r4, #8] */
    *(float *)(r4 + (4)) = s9; /* 0x40f20: vstr s9, [r4, #4] */
    *(float *)(r12 + (8)) = s10; /* 0x40f24: vstr s10, [r12, #8] */
    r4 = r3 - (0xc); /* 0x40f28: sub.w r4, r3, #0xc */
    *(float *)(r12 + (4)) = s6; /* 0x40f2c: vstr s6, [r12, #4] */
    *(float *)(r4 + (0)) = s6; /* 0x40f30: vstr s6, [r4] */
    s9 = (s6 * s15); /* 0x40f34: vmul.f32 s9, s6, s15 */
    s15 = *(float *)(r4 + (4)); /* 0x40f38: vldr s15, [r4, #4] */
    s10 = *(float *)(r4 + (8)); /* 0x40f3c: vldr s10, [r4, #8] */
    s9 = s9 + (s15 * s14); /* 0x40f40: vmla.f32 s9, s15, s14 */
    s9 = s9 + (s10 * s13); /* 0x40f44: vmla.f32 s9, s10, s13 */
    s10 = *(float *)(r3 + (4)); /* 0x40f48: vldr s10, [r3, #4] */
    s9 = s9 - (s10 * s12); /* 0x40f4c: vmls.f32 s9, s10, s12 */
    s12 = *(float *)(r3 + (8)); /* 0x40f50: vldr s12, [r3, #8] */
    s9 = s9 - (s12 * s11); /* 0x40f54: vmls.f32 s9, s12, s11 */
    *(float *)(r3 + (0)) = s9; /* 0x40f58: vstr s9, [r3] */
    *(float *)(r4 + (8)) = s15; /* 0x40f5c: vstr s15, [r4, #8] */
    *(float *)(r4 + (4)) = s6; /* 0x40f60: vstr s6, [r4, #4] */
    *(float *)(r3 + (8)) = s10; /* 0x40f64: vstr s10, [r3, #8] */
    *(float *)(r3 + (4)) = s9; /* 0x40f68: vstr s9, [r3, #4] */
    *(float *)(r7 + (0)) = s3; /* 0x40f6c: vstr s3, [r7] */
    s3 = *(float *)(r12 + (0)); /* 0x40f70: vldr s3, [r12] */
    s6 = 0x1.4ccccc0000000p+0f; /* 0x40f74: vldr s6, [pc, #76] */
    s3 = (s3 * s6); /* 0x40f78: vmul.f32 s3, s3, s6 */
    *(float *)(r7 + (4)) = s3; /* 0x40f7c: vstr s3, [r7, #4] */
L40f80: flags_add(r2, 0x2, &n, &z, &c, &v); r2 = r2 + (0x2); /* 0x40f80: adds r2, r2, #0x2 */
    flags_sub(r2, r1, &n, &z, &c, &v); /* 0x40f82: cmp r2, r1 */
    if (n != v) { goto L4093c; } /* 0x40f84: blt.w 0x4093c */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x40f88: ldr r0, [pc, #0x3c] */
    *(float *)(r0 + (12)) = s5; /* 0x40f8a: vstr s5, [r0, #12] */
    *(float *)(r0 + (20)) = s2; /* 0x40f8e: vstr s2, [r0, #20] */
    *(float *)(r0 + (8)) = s4; /* 0x40f92: vstr s4, [r0, #8] */
    *(float *)(r0 + (16)) = s1; /* 0x40f96: vstr s1, [r0, #16] */
    *(float *)(r0 + (4)) = s8; /* 0x40f9a: vstr s8, [r0, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x40f9e: vstr s0, [r0] */
    ; /* 0x40fa2: vpop {d8, d9, d10, d11, d12, d13, d14} */
    return; /* 0x40fa6: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
