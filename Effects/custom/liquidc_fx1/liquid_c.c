/* C transcription of LiquidC. Stock FX1 SHA-256: 4f26fe729cf5fe6483e81c63c69e62fffe001b26c0bd03cba6cd5901588c691a */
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
    ; /* 0x239a4: push.w {r4, r5, r6, r7, r8, lr} */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x239a8: ldr r5, [pc, #0x298] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x239aa: movs r4, #0x0 */
    s0 = 1.000000e+00f; /* 0x239ac: vmov.f32 s0, #1.000000e+00 */
    s2 = -1.000000e+00f; /* 0x239b0: vmov.f32 s2, #-1.000000e+00 */
    ; /* 0x239b4: vpush {d8, d9, d10, d11, d12} */
    r0 = *(uint16_t *)(r0 + (0)); /* 0x239b8: ldrh r0, [r0] */
    s3 = 0x0.0p+0f; /* 0x239ba: vldr s3, [pc, #652] */
    s1 = from_bits(r0); /* 0x239be: vmov s1, r0 */
    r0 = r5 + (0x34); /* 0x239c2: add.w r0, r5, #0x34 */
    r1 = 0xd70; /* 0x239c6: mov.w r1, #0xd70 */
    s1 = (float)to_bits(s1); /* 0x239ca: vcvt.f32.u32 s1, s1 */
    *(float *)(r5 + (48)) = s1; /* 0x239ce: vstr s1, [r5, #48] */
    *(float *)(r5 + (8)) = s0; /* 0x239d2: vstr s0, [r5, #8] */
    *(float *)(r5 + (12)) = s2; /* 0x239d6: vstr s2, [r5, #12] */
    *(float *)(r5 + (16)) = s3; /* 0x239da: vstr s3, [r5, #16] */
    *(float *)(r5 + (20)) = s0; /* 0x239de: vstr s0, [r5, #20] */
    *(float *)(r5 + (24)) = s0; /* 0x239e2: vstr s0, [r5, #24] */
    *(float *)(r5 + (28)) = s0; /* 0x239e6: vstr s0, [r5, #28] */
    *(AliasWord *)(r0 + (0)) = r4; /* 0x239ea: str r4, [r0] */
    *(AliasWord *)(r0 + (0x4)) = r4; /* 0x239ec: str r4, [r0, #0x4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x239ee: adds r0, #0x8 */
    *(AliasWord *)(r0 + (0)) = r4; /* 0x239f0: str r4, [r0] */
    *(AliasWord *)(r0 + (0x4)) = r4; /* 0x239f2: str r4, [r0, #0x4] */
    r0 = (uintptr_t)((uint8_t *)state + 172); /* 0x239f4: ldr r0, [pc, #0x254] */
    memset((void*)r0, 0, r1); /* 0x239f6: bl 0x238b2 */
    r0 = (uintptr_t)((uint8_t *)state + 3244); /* 0x239fa: ldr r0, [pc, #0x254] */
    *(AliasWord *)(r0 + (0x18c)) = r4; /* 0x239fc: str.w r4, [r0, #0x18c] */
    *(AliasWord *)(r0 + (0x190)) = r4; /* 0x23a00: str.w r4, [r0, #0x190] */
    *(AliasWord *)(r0 + (0x194)) = r4; /* 0x23a04: str.w r4, [r0, #0x194] */
    *(AliasWord *)(r0 + (0x198)) = r4; /* 0x23a08: str.w r4, [r0, #0x198] */
    *(AliasWord *)(r0 + (0x19c)) = r4; /* 0x23a0c: str.w r4, [r0, #0x19c] */
    *(AliasWord *)(r0 + (0x1a0)) = r4; /* 0x23a10: str.w r4, [r0, #0x1a0] */
    *(AliasWord *)(r0 + (0x1a4)) = r4; /* 0x23a14: str.w r4, [r0, #0x1a4] */
    *(AliasWord *)(r0 + (0x1a8)) = r4; /* 0x23a18: str.w r4, [r0, #0x1a8] */
    *(AliasWord *)(r5 + (0x4c)) = r4; /* 0x23a1c: str r4, [r5, #0x4c] */
    *(AliasWord *)(r5 + (0x50)) = r4; /* 0x23a1e: str r4, [r5, #0x50] */
    *(AliasWord *)(r5 + (0x54)) = r4; /* 0x23a20: str r4, [r5, #0x54] */
    *(AliasWord *)(r5 + (0x58)) = r4; /* 0x23a22: str r4, [r5, #0x58] */
    *(AliasWord *)(r0 + (0x1c8)) = r4; /* 0x23a24: str.w r4, [r0, #0x1c8] */
    *(AliasWord *)(r0 + (0x1cc)) = r4; /* 0x23a28: str.w r4, [r0, #0x1cc] */
    *(AliasWord *)(r0 + (0x1d0)) = r4; /* 0x23a2c: str.w r4, [r0, #0x1d0] */
    *(AliasWord *)(r0 + (0x1d4)) = r4; /* 0x23a30: str.w r4, [r0, #0x1d4] */
    *(AliasWord *)(r0 + (0x1d8)) = r4; /* 0x23a34: str.w r4, [r0, #0x1d8] */
    *(AliasWord *)(r0 + (0x1dc)) = r4; /* 0x23a38: str.w r4, [r0, #0x1dc] */
    *(AliasWord *)(r0 + (0x1e0)) = r4; /* 0x23a3c: str.w r4, [r0, #0x1e0] */
    *(AliasWord *)(r0 + (0x1e4)) = r4; /* 0x23a40: str.w r4, [r0, #0x1e4] */
    *(AliasWord *)(r0 + (0x1e8)) = r4; /* 0x23a44: str.w r4, [r0, #0x1e8] */
    *(AliasWord *)(r0 + (0x1ec)) = r4; /* 0x23a48: str.w r4, [r0, #0x1ec] */
    *(AliasWord *)(r0 + (0x1f0)) = r4; /* 0x23a4c: str.w r4, [r0, #0x1f0] */
    *(AliasWord *)(r0 + (0x1f4)) = r4; /* 0x23a50: str.w r4, [r0, #0x1f4] */
    *(AliasWord *)(r0 + (0x1f8)) = r4; /* 0x23a54: str.w r4, [r0, #0x1f8] */
    *(AliasWord *)(r0 + (0x1fc)) = r4; /* 0x23a58: str.w r4, [r0, #0x1fc] */
    *(AliasWord *)(r0 + (0x200)) = r4; /* 0x23a5c: str.w r4, [r0, #0x200] */
    *(AliasWord *)(r0 + (0x204)) = r4; /* 0x23a60: str.w r4, [r0, #0x204] */
    *(AliasWord *)(r0 + (0x208)) = r4; /* 0x23a64: str.w r4, [r0, #0x208] */
    *(AliasWord *)(r0 + (0x20c)) = r4; /* 0x23a68: str.w r4, [r0, #0x20c] */
    *(AliasWord *)(r0 + (0x210)) = r4; /* 0x23a6c: str.w r4, [r0, #0x210] */
    *(AliasWord *)(r0 + (0x214)) = r4; /* 0x23a70: str.w r4, [r0, #0x214] */
    *(AliasWord *)(r0 + (0x218)) = r4; /* 0x23a74: str.w r4, [r0, #0x218] */
    *(AliasWord *)(r0 + (0x21c)) = r4; /* 0x23a78: str.w r4, [r0, #0x21c] */
    *(AliasWord *)(r0 + (0x220)) = r4; /* 0x23a7c: str.w r4, [r0, #0x220] */
    *(AliasWord *)(r0 + (0x224)) = r4; /* 0x23a80: str.w r4, [r0, #0x224] */
    *(AliasWord *)(r5 + (0x64)) = r4; /* 0x23a84: str r4, [r5, #0x64] */
    *(AliasWord *)(r5 + (0x68)) = r4; /* 0x23a86: str r4, [r5, #0x68] */
    *(AliasWord *)(r5 + (0x6c)) = r4; /* 0x23a88: str r4, [r5, #0x6c] */
    *(AliasWord *)(r5 + (0x70)) = r4; /* 0x23a8a: str r4, [r5, #0x70] */
    *(AliasWord *)(r5 + (0x74)) = r4; /* 0x23a8c: str r4, [r5, #0x74] */
    *(AliasWord *)(r5 + (0x78)) = r4; /* 0x23a8e: str r4, [r5, #0x78] */
    *(AliasWord *)(r5 + (0x7c)) = r4; /* 0x23a90: str r4, [r5, #0x7c] */
    *(AliasWord *)(r5 + (0x80)) = r4; /* 0x23a92: str.w r4, [r5, #0x80] */
    *(AliasWord *)(r5 + (0x8c)) = r4; /* 0x23a96: str.w r4, [r5, #0x8c] */
    *(AliasWord *)(r5 + (0x90)) = r4; /* 0x23a9a: str.w r4, [r5, #0x90] */
    *(AliasWord *)(r5 + (0x94)) = r4; /* 0x23a9e: str.w r4, [r5, #0x94] */
    *(AliasWord *)(r5 + (0x98)) = r4; /* 0x23aa2: str.w r4, [r5, #0x98] */
    *(AliasWord *)(r0 + (0x234)) = r4; /* 0x23aa6: str.w r4, [r0, #0x234] */
    *(AliasWord *)(r0 + (0x238)) = r4; /* 0x23aaa: str.w r4, [r0, #0x238] */
    *(AliasWord *)(r0 + (0x23c)) = r4; /* 0x23aae: str.w r4, [r0, #0x23c] */
    *(AliasWord *)(r0 + (0x240)) = r4; /* 0x23ab2: str.w r4, [r0, #0x240] */
    *(AliasWord *)(r0 + (0x244)) = r4; /* 0x23ab6: str.w r4, [r0, #0x244] */
    *(AliasWord *)(r0 + (0x248)) = r4; /* 0x23aba: str.w r4, [r0, #0x248] */
    *(AliasWord *)(r0 + (0x24c)) = r4; /* 0x23abe: str.w r4, [r0, #0x24c] */
    *(AliasWord *)(r0 + (0x250)) = r4; /* 0x23ac2: str.w r4, [r0, #0x250] */
    *(AliasWord *)(r0 + (0x254)) = r4; /* 0x23ac6: str.w r4, [r0, #0x254] */
    *(AliasWord *)(r0 + (0x258)) = r4; /* 0x23aca: str.w r4, [r0, #0x258] */
    *(AliasWord *)(r0 + (0x25c)) = r4; /* 0x23ace: str.w r4, [r0, #0x25c] */
    *(AliasWord *)(r0 + (0x260)) = r4; /* 0x23ad2: str.w r4, [r0, #0x260] */
    *(AliasWord *)(r0 + (0x270)) = r4; /* 0x23ad6: str.w r4, [r0, #0x270] */
    *(AliasWord *)(r0 + (0x274)) = r4; /* 0x23ada: str.w r4, [r0, #0x274] */
    *(AliasWord *)(r0 + (0x278)) = r4; /* 0x23ade: str.w r4, [r0, #0x278] */
    *(AliasWord *)(r0 + (0x27c)) = r4; /* 0x23ae2: str.w r4, [r0, #0x27c] */
    *(AliasWord *)(r0 + (0x280)) = r4; /* 0x23ae6: str.w r4, [r0, #0x280] */
    *(AliasWord *)(r0 + (0x284)) = r4; /* 0x23aea: str.w r4, [r0, #0x284] */
    s1 = 0x1.60f0560000000p-2f; /* 0x23aee: vldr s1, [pc, #356] */
    s0 = 0x1.08b4400000000p+0f; /* 0x23af2: vldr s0, [pc, #356] */
    *(AliasWord *)(r0 + (0x288)) = r4; /* 0x23af6: str.w r4, [r0, #0x288] */
    r8 = r0; /* 0x23afa: mov r8, r0 */
    *(AliasWord *)(r0 + (0x28c)) = r4; /* 0x23afc: str.w r4, [r0, #0x28c] */
    *(AliasWord *)(r0 + (0x290)) = r4; /* 0x23b00: str.w r4, [r0, #0x290] */
    s2 = -0x1.09601e0000000p+1f; /* 0x23b04: vldr s2, [pc, #340] */
    r0 = r0 + (0x170); /* 0x23b08: add.w r0, r0, #0x170 */
    s3 = 0x1.e787d00000000p+0f; /* 0x23b0c: vldr s3, [pc, #336] */
    s7 = 0x1.095ede0000000p+1f; /* 0x23b10: vldr s7, [pc, #336] */
    s4 = -0x1.e78a500000000p+0f; /* 0x23b14: vldr s4, [pc, #336] */
    s5 = -0x1.f0c1e80000000p-1f; /* 0x23b18: vldr s5, [pc, #336] */
    r12 = r0 + (0x10); /* 0x23b1c: add.w r12, r0, #0x10 */
    s6 = -0x1.af7ea20000000p-2f; /* 0x23b20: vldr s6, [pc, #332] */
    s8 = 0x1.911ef20000000p-2f; /* 0x23b24: vldr s8, [pc, #332] */
    s9 = 0x1.ecf2940000000p-8f; /* 0x23b28: vldr s9, [pc, #332] */
    flags_add(r5, 0x44, &n, &z, &c, &v); r5 = r5 + (0x44); /* 0x23b2c: adds r5, #0x44 */
    s10 = 0x1.ecf2940000000p-8f; /* 0x23b2e: vldr s10, [pc, #328] */
    s11 = -0x1.f84c360000000p-1f; /* 0x23b32: vldr s11, [pc, #328] */
    *(AliasWord *)(r8 + (0x294)) = r4; /* 0x23b36: str.w r4, [r8, #0x294] */
    r6 = r5 + (0x18); /* 0x23b3a: add.w r6, r5, #0x18 */
    *(AliasWord *)(r8 + (0x298)) = r4; /* 0x23b3e: str.w r4, [r8, #0x298] */
    r7 = r5 + (0x40); /* 0x23b42: add.w r7, r5, #0x40 */
    *(AliasWord *)(r8 + (0x29c)) = r4; /* 0x23b46: str.w r4, [r8, #0x29c] */
    r4 = r5 + (0x58); /* 0x23b4a: add.w r4, r5, #0x58 */
    *(float *)(r0 + (0)) = s2; /* 0x23b4e: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x23b52: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x23b56: vstr s7, [r0, #8] */
    *(float *)(r0 + (12)) = s4; /* 0x23b5a: vstr s4, [r0, #12] */
    *(float *)(r12 + (0)) = s5; /* 0x23b5e: vstr s5, [r12] */
    *(float *)(r12 + (4)) = s6; /* 0x23b62: vstr s6, [r12, #4] */
    *(float *)(r12 + (8)) = s8; /* 0x23b66: vstr s8, [r12, #8] */
    *(float *)(r5 + (0)) = s9; /* 0x23b6a: vstr s9, [r5] */
    *(float *)(r5 + (4)) = s10; /* 0x23b6e: vstr s10, [r5, #4] */
    r5 = r4 - (0x7c); /* 0x23b72: sub.w r5, r4, #0x7c */
    r1 = r0 + (0x3c); /* 0x23b76: add.w r1, r0, #0x3c */
    *(float *)(r5 + (0)) = s11; /* 0x23b7a: vstr s11, [r5] */
    *(float *)(r1 + (0)) = s1; /* 0x23b7e: vstr s1, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x23b82: vstr s0, [r1, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x23b86: vstr s0, [r1, #8] */
    s12 = 0x1.f491060000000p-1f; /* 0x23b8a: vldr s12, [pc, #244] */
    *(float *)(r1 + (12)) = s1; /* 0x23b8e: vstr s1, [r1, #12] */
    r2 = r0 + (0x4c); /* 0x23b92: add.w r2, r0, #0x4c */
    s13 = 0x1.1c05140000000p-1f; /* 0x23b96: vldr s13, [pc, #236] */
    s14 = 0x1.ccacf40000000p-3f; /* 0x23b9a: vldr s14, [pc, #236] */
    *(float *)(r2 + (0)) = s12; /* 0x23b9e: vstr s12, [r2] */
    s15 = 0x1.f93aa40000000p-1f; /* 0x23ba2: vldr s15, [pc, #232] */
    *(float *)(r2 + (4)) = s13; /* 0x23ba6: vstr s13, [r2, #4] */
    s16 = -0x1.f93aa40000000p-1f; /* 0x23baa: vldr s16, [pc, #228] */
    *(float *)(r2 + (8)) = s14; /* 0x23bae: vstr s14, [r2, #8] */
    s17 = -0x1.f275460000000p-1f; /* 0x23bb2: vldr s17, [pc, #224] */
    *(float *)(r6 + (0)) = s15; /* 0x23bb6: vstr s15, [r6] */
    r1 = r4 - (0x78); /* 0x23bba: sub.w r1, r4, #0x78 */
    *(float *)(r6 + (4)) = s16; /* 0x23bbe: vstr s16, [r6, #4] */
    s18 = 0x1.f7dcba0000000p-1f; /* 0x23bc2: vldr s18, [pc, #212] */
    *(float *)(r1 + (0)) = s17; /* 0x23bc6: vstr s17, [r1] */
    r3 = r0 + (0xb8); /* 0x23bca: add.w r3, r0, #0xb8 */
    flags_add(r0, 0xf4, &n, &z, &c, &v); r0 = r0 + (0xf4); /* 0x23bce: adds r0, #0xf4 */
    s19 = -0x1.f7dcba0000000p-1f; /* 0x23bd0: vldr s19, [pc, #200] */
    flags_add(r1, 0x4, &n, &z, &c, &v); r1 = r1 + (0x4); /* 0x23bd4: adds r1, r1, #0x4 */
    s20 = -0x1.efb9740000000p-1f; /* 0x23bd6: vldr s20, [pc, #200] */
    *(float *)(r7 + (0)) = s18; /* 0x23bda: vstr s18, [r7] */
    s21 = -0x1.9b21340000000p-3f; /* 0x23bde: vldr s21, [pc, #196] */
    *(float *)(r7 + (4)) = s19; /* 0x23be2: vstr s19, [r7, #4] */
    s22 = -0x1.3f9c080000000p-4f; /* 0x23be6: vldr s22, [pc, #192] */
    *(float *)(r1 + (0)) = s20; /* 0x23bea: vstr s20, [r1] */
    s23 = 0x1.f6a65e0000000p-4f; /* 0x23bee: vldr s23, [pc, #188] */
    *(float *)(r3 + (0)) = s21; /* 0x23bf2: vstr s21, [r3] */
    s24 = 0x1.ebc77c0000000p-7f; /* 0x23bf6: vldr s24, [pc, #184] */
    *(float *)(r3 + (4)) = s22; /* 0x23bfa: vstr s22, [r3, #4] */
    s2 = -0x1.b7c81c0000000p-1f; /* 0x23bfe: vldr s2, [pc, #180] */
    *(float *)(r3 + (8)) = s23; /* 0x23c02: vstr s23, [r3, #8] */
    s3 = -0x1.3e71660000000p+0f; /* 0x23c06: vldr s3, [pc, #176] */
    *(float *)(r4 + (0)) = s24; /* 0x23c0a: vstr s24, [r4] */
    s4 = 0x1.30eae00000000p+1f; /* 0x23c0e: vldr s4, [pc, #172] */
    *(float *)(r4 + (4)) = s2; /* 0x23c12: vstr s2, [r4, #4] */
    s5 = -0x1.23645a0000000p+0f; /* 0x23c16: vldr s5, [pc, #168] */
    *(float *)(r0 + (0)) = s3; /* 0x23c1a: vstr s3, [r0] */
    s6 = -0x1.67ddd20000000p+0f; /* 0x23c1e: vldr s6, [pc, #164] */
    s7 = 0x1.af49140000000p-2f; /* 0x23c22: vldr s7, [pc, #164] */
    *(float *)(r0 + (4)) = s4; /* 0x23c26: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s5; /* 0x23c2a: vstr s5, [r0, #8] */
    r12 = r4 + (0x8); /* 0x23c2e: add.w r12, r4, #0x8 */
    *(float *)(r12 + (0)) = s6; /* 0x23c32: vstr s6, [r12] */
    *(float *)(r12 + (4)) = s7; /* 0x23c36: vstr s7, [r12, #4] */
    ; /* 0x23c3a: vpop {d8, d9, d10, d11, d12} */
    return; /* 0x23c3e: pop.w {r4, r5, r6, r7, r8, pc} */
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
    ; /* 0x23ccc: push.w {r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r3 = (uintptr_t)((uint8_t *)state + 0); /* 0x23cd0: ldr r3, [pc, #0x3fc] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); /* 0x23cd2: cmp r1, #0x0 */
    ; /* 0x23cd4: vpush {d8, d9, d10, d11, d12, d13, d14} */
    r2 = *(uint16_t *)(r2 + (0)); /* 0x23cd8: ldrh r2, [r2] */
    r9 = (uintptr_t)on;
    s0 = from_bits(r2); /* 0x23cde: vmov s0, r2 */
    r2 = 0x0; /* 0x23ce2: mov.w r2, #0x0 */
    s7 = (float)to_bits(s0); /* 0x23ce6: vcvt.f32.u32 s7, s0 */
    *(float *)(r3 + (44)) = s7; /* 0x23cea: vstr s7, [r3, #44] */
    *(float *)(r3 + (48)) = s7; /* 0x23cee: vstr s7, [r3, #48] */
    ; /* 0x23cf2: itt le */
    ; /* 0x23cf4: vpople {d8, d9, d10, d11, d12, d13, d14} */
    if (z || n != v) { return; } /* 0x23cf8: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    r10 = (uintptr_t)((uint8_t *)state + 3640); /* 0x23cfc: ldr.w r10, [pc, #0x3d4] */
    lr = r10 - (0x1c); /* 0x23d00: sub.w lr, r10, #0x1c */
    s25 = 0x1.6b851e0000000p+0f; /* 0x23d04: vldr s25, [pc, #976] */
    s26 = 0x1.b645a20000000p-3f; /* 0x23d08: vldr s26, [pc, #976] */
    s27 = 5.000000e-01f; /* 0x23d0c: vmov.f32 s27, #5.000000e-01 */
    s28 = 0x1.7777780000000p-1f; /* 0x23d10: vldr s28, [pc, #972] */
    s29 = 0x1.cccccc0000000p-1f; /* 0x23d14: vldr s29, [pc, #972] */
    r3 = (uintptr_t)((uint8_t *)state + 0); /* 0x23d18: ldr r3, [pc, #0x3b4] */
    r6 = r10 - (0x6d4); /* 0x23d1a: subw r6, r10, #0x6d4 */
    s24 = 1.000000e+00f; /* 0x23d1e: vmov.f32 s24, #1.000000e+00 */
    s2 = *(float *)(r3 + (20)); /* 0x23d22: vldr s2, [r3, #20] */
    s5 = *(float *)(r3 + (12)); /* 0x23d26: vldr s5, [r3, #12] */
    s1 = *(float *)(r3 + (16)); /* 0x23d2a: vldr s1, [r3, #16] */
    s4 = *(float *)(r3 + (8)); /* 0x23d2e: vldr s4, [r3, #8] */
    s8 = *(float *)(r3 + (4)); /* 0x23d32: vldr s8, [r3, #4] */
    s0 = *(float *)(r3 + (0)); /* 0x23d36: vldr s0, [r3] */
    ; /* 0x23d3a: nop  */
L23d3c: r3 = *(uint8_t *)(r9 + (0)); /* 0x23d3c: ldrb.w r3, [r9] */
    flags_sub(r3, 0x0, &n, &z, &c, &v); /* 0x23d40: cmp r3, #0x0 */
    if (z) { goto L24380; } /* 0x23d42: beq.w 0x24380 */
    r7 = r0 + (((uint32_t)r2 << 2)); /* 0x23d46: add.w r7, r0, r2, lsl #2 */
    r3 = (uintptr_t)((uint8_t *)state + 3656); /* 0x23d4a: ldr r3, [pc, #0x39c] */
    s9 = *(float *)(r7 + (0)); /* 0x23d4c: vldr s9, [r7] */
    r12 = r3 - (0x1c); /* 0x23d50: sub.w r12, r3, #0x1c */
    *(float *)(r10 + (0)) = s9; /* 0x23d54: vstr s9, [r10] */
    s3 = *(float *)(lr + (0)); /* 0x23d58: vldr s3, [lr] */
    s20 = *(float *)(lr + (4)); /* 0x23d5c: vldr s20, [lr, #4] */
    s12 = *(float *)(r10 + (4)); /* 0x23d60: vldr s12, [r10, #4] */
    s3 = (s9 * s3); /* 0x23d64: vmul.f32 s3, s9, s3 */
    s19 = *(float *)(lr + (8)); /* 0x23d68: vldr s19, [lr, #8] */
    s10 = *(float *)(r10 + (8)); /* 0x23d6c: vldr s10, [r10, #8] */
    s18 = *(float *)(lr + (12)); /* 0x23d70: vldr s18, [lr, #12] */
    s3 = s3 + (s12 * s20); /* 0x23d74: vmla.f32 s3, s12, s20 */
    s17 = *(float *)(r10 + (12)); /* 0x23d78: vldr s17, [r10, #12] */
    s14 = *(float *)(r12 + (0)); /* 0x23d7c: vldr s14, [r12] */
    s11 = *(float *)(r3 + (4)); /* 0x23d80: vldr s11, [r3, #4] */
    s15 = *(float *)(r12 + (4)); /* 0x23d84: vldr s15, [r12, #4] */
    s6 = *(float *)(r3 + (8)); /* 0x23d88: vldr s6, [r3, #8] */
    s3 = s3 + (s10 * s19); /* 0x23d8c: vmla.f32 s3, s10, s19 */
    s16 = *(float *)(r12 + (8)); /* 0x23d90: vldr s16, [r12, #8] */
    s13 = *(float *)(r3 + (12)); /* 0x23d94: vldr s13, [r3, #12] */
    r12 = (uintptr_t)((uint8_t *)state + 76); /* 0x23d98: ldr.w r12, [pc, #0x350] */
    r4 = r12 - (0x8); /* 0x23d9c: sub.w r4, r12, #0x8 */
    s3 = s3 + (s17 * s18); /* 0x23da0: vmla.f32 s3, s17, s18 */
    s3 = s3 - (s11 * s14); /* 0x23da4: vmls.f32 s3, s11, s14 */
    s3 = s3 - (s6 * s15); /* 0x23da8: vmls.f32 s3, s6, s15 */
    s3 = s3 - (s13 * s16); /* 0x23dac: vmls.f32 s3, s13, s16 */
    *(float *)(r3 + (0)) = s3; /* 0x23db0: vstr s3, [r3] */
    *(float *)(r10 + (12)) = s10; /* 0x23db4: vstr s10, [r10, #12] */
    *(float *)(r10 + (8)) = s12; /* 0x23db8: vstr s12, [r10, #8] */
    *(float *)(r10 + (4)) = s9; /* 0x23dbc: vstr s9, [r10, #4] */
    *(float *)(r3 + (12)) = s6; /* 0x23dc0: vstr s6, [r3, #12] */
    *(float *)(r3 + (8)) = s11; /* 0x23dc4: vstr s11, [r3, #8] */
    *(float *)(r3 + (4)) = s3; /* 0x23dc8: vstr s3, [r3, #4] */
    *(float *)(r12 + (0)) = s3; /* 0x23dcc: vstr s3, [r12] */
    s6 = *(float *)(r4 + (0)); /* 0x23dd0: vldr s6, [r4] */
    s12 = *(float *)(r4 + (4)); /* 0x23dd4: vldr s12, [r4, #4] */
    s11 = *(float *)(r12 + (4)); /* 0x23dd8: vldr s11, [r12, #4] */
    s6 = (s3 * s6); /* 0x23ddc: vmul.f32 s6, s3, s6 */
    r3 = r4 + (0x10); /* 0x23de0: add.w r3, r4, #0x10 */
    r4 = r3 - (0x34); /* 0x23de4: sub.w r4, r3, #0x34 */
    s9 = *(float *)(r3 + (4)); /* 0x23de8: vldr s9, [r3, #4] */
    s6 = s6 + (s11 * s12); /* 0x23dec: vmla.f32 s6, s11, s12 */
    s10 = *(float *)(r4 + (0)); /* 0x23df0: vldr s10, [r4] */
    s23 = (s3 * s25); /* 0x23df4: vmul.f32 s23, s3, s25 */
    s6 = s6 - (s9 * s10); /* 0x23df8: vmls.f32 s6, s9, s10 */
    *(float *)(r3 + (0)) = s6; /* 0x23dfc: vstr s6, [r3] */
    *(float *)(r12 + (4)) = s3; /* 0x23e00: vstr s3, [r12, #4] */
    *(float *)(r3 + (4)) = s6; /* 0x23e04: vstr s6, [r3, #4] */
    r3 = (uintptr_t)((uint8_t *)state + 3700); /* 0x23e08: ldr r3, [pc, #0x2e4] */
    s22 = (s6 * s26); /* 0x23e0a: vmul.f32 s22, s6, s26 */
    r4 = r3 - (0x1c); /* 0x23e0e: sub.w r4, r3, #0x1c */
    *(float *)(r3 + (0)) = s3; /* 0x23e12: vstr s3, [r3] */
    s15 = *(float *)(r4 + (0)); /* 0x23e16: vldr s15, [r4] */
    s14 = *(float *)(r4 + (4)); /* 0x23e1a: vldr s14, [r4, #4] */
    s16 = *(float *)(r3 + (4)); /* 0x23e1e: vldr s16, [r3, #4] */
    s6 = (s3 * s15); /* 0x23e22: vmul.f32 s6, s3, s15 */
    s13 = *(float *)(r4 + (8)); /* 0x23e26: vldr s13, [r4, #8] */
    s17 = *(float *)(r3 + (8)); /* 0x23e2a: vldr s17, [r3, #8] */
    s20 = *(float *)(r3 + (12)); /* 0x23e2e: vldr s20, [r3, #12] */
    s6 = s6 + (s16 * s14); /* 0x23e32: vmla.f32 s6, s16, s14 */
    s12 = *(float *)(r4 + (12)); /* 0x23e36: vldr s12, [r4, #12] */
    r12 = r3 + (0x10); /* 0x23e3a: add.w r12, r3, #0x10 */
    r5 = r3 - (0xc); /* 0x23e3e: sub.w r5, r3, #0xc */
    s18 = *(float *)(r12 + (4)); /* 0x23e42: vldr s18, [r12, #4] */
    s11 = *(float *)(r5 + (0)); /* 0x23e46: vldr s11, [r5] */
    s6 = s6 + (s17 * s13); /* 0x23e4a: vmla.f32 s6, s17, s13 */
    s10 = *(float *)(r5 + (4)); /* 0x23e4e: vldr s10, [r5, #4] */
    s19 = *(float *)(r12 + (8)); /* 0x23e52: vldr s19, [r12, #8] */
    s9 = *(float *)(r5 + (8)); /* 0x23e56: vldr s9, [r5, #8] */
    s21 = *(float *)(r12 + (12)); /* 0x23e5a: vldr s21, [r12, #12] */
    s6 = s6 + (s20 * s12); /* 0x23e5e: vmla.f32 s6, s20, s12 */
    s6 = s6 - (s18 * s11); /* 0x23e62: vmls.f32 s6, s18, s11 */
    s6 = s6 - (s19 * s10); /* 0x23e66: vmls.f32 s6, s19, s10 */
    s6 = s6 - (s21 * s9); /* 0x23e6a: vmls.f32 s6, s21, s9 */
    fn = (s7 < 0.0f); fz = (s7 == 0.0f); fv = (s7 != s7 || 0.0f != 0.0f); fc = !fn; /* 0x23e6e: vcmpe.f32 s7, #0 */
    *(float *)(r12 + (0)) = s6; /* 0x23e72: vstr s6, [r12] */
    *(float *)(r3 + (12)) = s17; /* 0x23e76: vstr s17, [r3, #12] */
    *(float *)(r3 + (8)) = s16; /* 0x23e7a: vstr s16, [r3, #8] */
    *(float *)(r3 + (4)) = s3; /* 0x23e7e: vstr s3, [r3, #4] */
    *(float *)(r12 + (12)) = s19; /* 0x23e82: vstr s19, [r12, #12] */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e86: vmrs APSR_nzcv, fpscr */
    *(float *)(r12 + (8)) = s18; /* 0x23e8a: vstr s18, [r12, #8] */
    *(float *)(r12 + (4)) = s6; /* 0x23e8e: vstr s6, [r12, #4] */
    ; /* 0x23e92: itt eq */
    if (z) { s8 = 0x1.2cf82c0000000p-16f; } /* 0x23e94: vldreq s8, [pc, #604] */
    if (z) { s0 = s27; } /* 0x23e98: vmoveq.f32 s0, s27 */
    if (z) { goto L23edc; } /* 0x23e9c: beq 0x23edc */
    r3 = to_bits(s7); /* 0x23e9e: vmov r3, s7 */
    flags_sub(r3, 0x3f800000, &n, &z, &c, &v); /* 0x23ea2: cmp.w r3, #0x3f800000 */
    ; /* 0x23ea6: itt eq */
    if (z) { s8 = 0x1.2cf82c0000000p-16f; } /* 0x23ea8: vldreq s8, [pc, #584] */
    if (z) { s0 = s28; } /* 0x23eac: vmoveq.f32 s0, s28 */
    if (z) { goto L23edc; } /* 0x23eb0: beq 0x23edc */
    r3 = to_bits(s7); /* 0x23eb2: vmov r3, s7 */
    flags_sub(r3, 0x40000000, &n, &z, &c, &v); /* 0x23eb6: cmp.w r3, #0x40000000 */
    ; /* 0x23eba: itt eq */
    if (z) { s8 = 0x1.8e025e0000000p-16f; } /* 0x23ebc: vldreq s8, [pc, #568] */
    if (z) { s0 = s29; } /* 0x23ec0: vmoveq.f32 s0, s29 */
    if (z) { goto L23edc; } /* 0x23ec4: beq 0x23edc */
    r3 = to_bits(s7); /* 0x23ec6: vmov r3, s7 */
    r12 = r3 - (0x40000000); /* 0x23eca: sub.w r12, r3, #0x40000000 */
    flags_sub(r12, 0x400000, &n, &z, &c, &v); r12 = r12 - (0x400000); /* 0x23ece: subs.w r12, r12, #0x400000 */
    ; /* 0x23ed2: itt eq */
    if (z) { s8 = 0x1.8e025e0000000p-16f; } /* 0x23ed4: vldreq s8, [pc, #544] */
    if (z) { s0 = s24; } /* 0x23ed8: vmoveq.f32 s0, s24 */
L23edc: s1 = s1 + (s4 * s8); /* 0x23edc: vmla.f32 s1, s4, s8 */
    r3 = to_bits(s1); /* 0x23ee0: vmov r3, s1 */
    flags_sub(r3, 0x3f800000, &n, &z, &c, &v); /* 0x23ee4: cmp.w r3, #0x3f800000 */
    ; /* 0x23ee8: itt ge */
    if (n == v) { s4 = -1.000000e+00f; } /* 0x23eea: vmovge.f32 s4, #-1.000000e+00 */
    if (n == v) { s1 = s24; } /* 0x23eee: vmovge.f32 s1, s24 */
    if (n == v) { goto L23f06; } /* 0x23ef2: bge 0x23f06 */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x23ef4: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23ef8: vmrs APSR_nzcv, fpscr */
    ; /* 0x23efc: itt lo */
    if (!c) { s4 = s24; } /* 0x23efe: vmovlo.f32 s4, s24 */
    if (!c) { s1 = 0x0.0p+0f; } /* 0x23f02: vldrlo s1, [pc, #504] */
L23f06: s2 = s2 + (s5 * s8); /* 0x23f06: vmla.f32 s2, s5, s8 */
    r3 = to_bits(s2); /* 0x23f0a: vmov r3, s2 */
    flags_sub(r3, 0x3f800000, &n, &z, &c, &v); /* 0x23f0e: cmp.w r3, #0x3f800000 */
    ; /* 0x23f12: itt ge */
    if (n == v) { s5 = -1.000000e+00f; } /* 0x23f14: vmovge.f32 s5, #-1.000000e+00 */
    if (n == v) { s2 = s24; } /* 0x23f18: vmovge.f32 s2, s24 */
    if (n == v) { goto L23f30; } /* 0x23f1c: bge 0x23f30 */
    fn = (s2 < 0.0f); fz = (s2 == 0.0f); fv = (s2 != s2 || 0.0f != 0.0f); fc = !fn; /* 0x23f1e: vcmpe.f32 s2, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f22: vmrs APSR_nzcv, fpscr */
    ; /* 0x23f26: itt lo */
    if (!c) { s5 = s24; } /* 0x23f28: vmovlo.f32 s5, s24 */
    if (!c) { s2 = 0x0.0p+0f; } /* 0x23f2c: vldrlo s2, [pc, #460] */
L23f30: s17 = 0x1.0700000000000p+8f; /* 0x23f30: vldr s17, [pc, #460] */
    s3 = 1.500000e+01f; /* 0x23f34: vmov.f32 s3, #1.500000e+01 */
    s16 = 0x1.2c00000000000p+7f; /* 0x23f38: vldr s16, [pc, #456] */
    s19 = (s17 * s1); /* 0x23f3c: vmul.f32 s19, s17, s1 */
    s18 = (s17 * s2); /* 0x23f40: vmul.f32 s18, s17, s2 */
    s17 = s3; /* 0x23f44: vmov.f32 s17, s3 */
    r3 = (uintptr_t)((uint8_t *)state + 52); /* 0x23f48: ldr r3, [pc, #0x1bc] */
    r5 = 0x0; z = (r5 == 0); n = ((int32_t)r5 < 0); /* 0x23f4a: movs r5, #0x0 */
    s17 = s17 + (s19 * s0); /* 0x23f4c: vmla.f32 s17, s19, s0 */
    s3 = s3 + (s18 * s0); /* 0x23f50: vmla.f32 s3, s18, s0 */
    r12 = (uintptr_t)((uint8_t *)state + 172); /* 0x23f54: ldr.w r12, [pc, #0x1b4] */
    r8 = *(AliasWord *)(r3 + (0)); /* 0x23f58: ldr.w r8, [r3] */
    s17 = (s16 + s17); /* 0x23f5c: vadd.f32 s17, s16, s17 */
    s16 = (s16 + s3); /* 0x23f60: vadd.f32 s16, s16, s3 */
    r11 = r12 + (((uint32_t)r8 << 2)); /* 0x23f64: add.w r11, r12, r8, lsl #2 */
    r8 = r8 + (0x1); /* 0x23f68: add.w r8, r8, #0x1 */
    s3 = from_bits((uint32_t)truncate_signed(s17)); /* 0x23f6c: vcvt.s32.f32 s3, s17 */
    *(float *)(r11 + (0)) = s6; /* 0x23f70: vstr s6, [r11] */
    flags_sub(r8, 0x1ae, &n, &z, &c, &v); /* 0x23f74: cmp.w r8, #0x1ae */
    *(AliasWord *)(r3 + (0)) = r8; /* 0x23f78: str.w r8, [r3] */
    r4 = to_bits(s3); /* 0x23f7c: vmov r4, s3 */
    s3 = from_bits(r4); /* 0x23f80: vmov s3, r4 */
    s3 = (float)(int32_t)to_bits(s3); /* 0x23f84: vcvt.f32.s32 s3, s3 */
    s3 = (s17 - s3); /* 0x23f88: vsub.f32 s3, s17, s3 */
    ; /* 0x23f8c: it ge */
    if (n == v) { *(AliasWord *)(r3 + (0)) = r5; } /* 0x23f8e: strge r5, [r3] */
    r8 = (uintptr_t)((uint8_t *)state + 60); /* 0x23f90: ldr.w r8, [pc, #0x17c] */
    r11 = *(AliasWord *)(r3 + (0)); /* 0x23f94: ldr.w r11, [r3] */
    flags_sub(r11, r4, &n, &z, &c, &v); r4 = r11 - (r4); /* 0x23f98: subs.w r4, r11, r4 */
    *(AliasWord *)(r8 + (0)) = r4; /* 0x23f9c: str.w r4, [r8] */
    ; /* 0x23fa0: itt mi */
    if (n) { r4 = r4 + (0x1ae); } /* 0x23fa2: addmi.w r4, r4, #0x1ae */
    if (n) { *(AliasWord *)(r8 + (0)) = r4; } /* 0x23fa6: strmi.w r4, [r8] */
    r11 = r12 + (((uint32_t)r4 << 2)); /* 0x23faa: add.w r11, r12, r4, lsl #2 */
    flags_sub(r4, 0x1, &n, &z, &c, &v); r4 = r4 - (0x1); /* 0x23fae: subs r4, r4, #0x1 */
    s17 = *(float *)(r11 + (0)); /* 0x23fb0: vldr s17, [r11] */
    *(AliasWord *)(r8 + (0)) = r4; /* 0x23fb4: str.w r4, [r8] */
    ; /* 0x23fb8: itt mi */
    if (n) { r4 = r4 + (0x1ae); } /* 0x23fba: addmi.w r4, r4, #0x1ae */
    if (n) { *(AliasWord *)(r8 + (0)) = r4; } /* 0x23fbe: strmi.w r4, [r8] */
    r12 = r12 + (((uint32_t)r4 << 2)); /* 0x23fc2: add.w r12, r12, r4, lsl #2 */
    r4 = *(AliasWord *)(r3 + (0x4)); /* 0x23fc6: ldr r4, [r3, #0x4] */
    s19 = (s24 - s3); /* 0x23fc8: vsub.f32 s19, s24, s3 */
    s18 = *(float *)(r12 + (0)); /* 0x23fcc: vldr s18, [r12] */
    r11 = r6 + (((uint32_t)r4 << 2)); /* 0x23fd0: add.w r11, r6, r4, lsl #2 */
    flags_add(r4, 0x1, &n, &z, &c, &v); r4 = r4 + (0x1); /* 0x23fd4: adds r4, r4, #0x1 */
    s3 = (s18 * s3); /* 0x23fd6: vmul.f32 s3, s18, s3 */
    *(float *)(r11 + (0)) = s6; /* 0x23fda: vstr s6, [r11] */
    flags_sub(r4, 0x1ae, &n, &z, &c, &v); /* 0x23fde: cmp.w r4, #0x1ae */
    *(AliasWord *)(r3 + (0x4)) = r4; /* 0x23fe2: str r4, [r3, #0x4] */
    s3 = s3 + (s17 * s19); /* 0x23fe4: vmla.f32 s3, s17, s19 */
    s17 = from_bits((uint32_t)truncate_signed(s16)); /* 0x23fe8: vcvt.s32.f32 s17, s16 */
    r12 = to_bits(s17); /* 0x23fec: vmov r12, s17 */
    s17 = from_bits(r12); /* 0x23ff0: vmov s17, r12 */
    s17 = (float)(int32_t)to_bits(s17); /* 0x23ff4: vcvt.f32.s32 s17, s17 */
    s16 = (s16 - s17); /* 0x23ff8: vsub.f32 s16, s16, s17 */
    ; /* 0x23ffc: it ge */
    if (n == v) { *(AliasWord *)(r3 + (0x4)) = r5; } /* 0x23ffe: strge r5, [r3, #0x4] */
    r3 = *(AliasWord *)(r3 + (0x4)); /* 0x24000: ldr r3, [r3, #0x4] */
    flags_sub(r3, r12, &n, &z, &c, &v); r3 = r3 - (r12); /* 0x24002: subs.w r3, r3, r12 */
    *(AliasWord *)(r8 + (0x4)) = r3; /* 0x24006: str.w r3, [r8, #0x4] */
    ; /* 0x2400a: itt mi */
    if (n) { r3 = r3 + (0x1ae); } /* 0x2400c: addmi.w r3, r3, #0x1ae */
    if (n) { *(AliasWord *)(r8 + (0x4)) = r3; } /* 0x24010: strmi.w r3, [r8, #0x4] */
    r12 = r6 + (((uint32_t)r3 << 2)); /* 0x24014: add.w r12, r6, r3, lsl #2 */
    flags_sub(r3, 0x1, &n, &z, &c, &v); r3 = r3 - (0x1); /* 0x24018: subs r3, r3, #0x1 */
    s6 = *(float *)(r12 + (0)); /* 0x2401a: vldr s6, [r12] */
    *(AliasWord *)(r8 + (0x4)) = r3; /* 0x2401e: str.w r3, [r8, #0x4] */
    ; /* 0x24022: itt mi */
    if (n) { r3 = r3 + (0x1ae); } /* 0x24024: addmi.w r3, r3, #0x1ae */
    if (n) { *(AliasWord *)(r8 + (0x4)) = r3; } /* 0x24028: strmi.w r3, [r8, #0x4] */
    r3 = r6 + (((uint32_t)r3 << 2)); /* 0x2402c: add.w r3, r6, r3, lsl #2 */
    s18 = (s24 - s16); /* 0x24030: vsub.f32 s18, s24, s16 */
    s17 = *(float *)(r3 + (0)); /* 0x24034: vldr s17, [r3] */
    r3 = (uintptr_t)((uint8_t *)state + 3732); /* 0x24038: ldr r3, [pc, #0xd8] */
    s16 = (s17 * s16); /* 0x2403a: vmul.f32 s16, s17, s16 */
    *(float *)(r3 + (0)) = s3; /* 0x2403e: vstr s3, [r3] */
    s20 = *(float *)(r3 + (4)); /* 0x24042: vldr s20, [r3, #4] */
    s19 = *(float *)(r3 + (8)); /* 0x24046: vldr s19, [r3, #8] */
    s16 = s16 + (s6 * s18); /* 0x2404a: vmla.f32 s16, s6, s18 */
    s6 = (s3 * s15); /* 0x2404e: vmul.f32 s6, s3, s15 */
    s17 = *(float *)(r3 + (12)); /* 0x24052: vldr s17, [r3, #12] */
    r12 = r3 + (0x10); /* 0x24056: add.w r12, r3, #0x10 */
    s6 = s6 + (s20 * s14); /* 0x2405a: vmla.f32 s6, s20, s14 */
    s18 = *(float *)(r12 + (4)); /* 0x2405e: vldr s18, [r12, #4] */
    s21 = *(float *)(r12 + (12)); /* 0x24062: vldr s21, [r12, #12] */
    s6 = s6 + (s19 * s13); /* 0x24066: vmla.f32 s6, s19, s13 */
    s6 = s6 + (s17 * s12); /* 0x2406a: vmla.f32 s6, s17, s12 */
    s17 = *(float *)(r12 + (8)); /* 0x2406e: vldr s17, [r12, #8] */
    s6 = s6 - (s18 * s11); /* 0x24072: vmls.f32 s6, s18, s11 */
    s6 = s6 - (s17 * s10); /* 0x24076: vmls.f32 s6, s17, s10 */
    s6 = s6 - (s21 * s9); /* 0x2407a: vmls.f32 s6, s21, s9 */
    *(float *)(r12 + (0)) = s6; /* 0x2407e: vstr s6, [r12] */
    *(float *)(r3 + (12)) = s19; /* 0x24082: vstr s19, [r3, #12] */
    *(float *)(r3 + (8)) = s20; /* 0x24086: vstr s20, [r3, #8] */
    *(float *)(r3 + (4)) = s3; /* 0x2408a: vstr s3, [r3, #4] */
    *(float *)(r12 + (12)) = s17; /* 0x2408e: vstr s17, [r12, #12] */
    flags_add(r3, 0x20, &n, &z, &c, &v); r3 = r3 + (0x20); /* 0x24092: adds r3, #0x20 */
    *(float *)(r12 + (8)) = s18; /* 0x24094: vstr s18, [r12, #8] */
    *(float *)(r12 + (4)) = s6; /* 0x24098: vstr s6, [r12, #4] */
    *(float *)(r3 + (0)) = s16; /* 0x2409c: vstr s16, [r3] */
    s3 = (s16 * s15); /* 0x240a0: vmul.f32 s3, s16, s15 */
    s15 = *(float *)(r3 + (4)); /* 0x240a4: vldr s15, [r3, #4] */
    s17 = *(float *)(r3 + (8)); /* 0x240a8: vldr s17, [r3, #8] */
    r12 = r3 + (0x10); /* 0x240ac: add.w r12, r3, #0x10 */
    s3 = s3 + (s15 * s14); /* 0x240b0: vmla.f32 s3, s15, s14 */
    s14 = *(float *)(r3 + (12)); /* 0x240b4: vldr s14, [r3, #12] */
    s3 = s3 + (s17 * s13); /* 0x240b8: vmla.f32 s3, s17, s13 */
    s13 = *(float *)(r12 + (4)); /* 0x240bc: vldr s13, [r12, #4] */
    s3 = s3 + (s14 * s12); /* 0x240c0: vmla.f32 s3, s14, s12 */
    s12 = *(float *)(r12 + (8)); /* 0x240c4: vldr s12, [r12, #8] */
    s3 = s3 - (s13 * s11); /* 0x240c8: vmls.f32 s3, s13, s11 */
    goto L24118; /* 0x240cc: b 0x24118 */
L24118: s3 = s3 - (s12 * s10); /* 0x24118: vmls.f32 s3, s12, s10 */
    s11 = *(float *)(r12 + (12)); /* 0x2411c: vldr s11, [r12, #12] */
    s3 = s3 - (s11 * s9); /* 0x24120: vmls.f32 s3, s11, s9 */
    *(float *)(r12 + (0)) = s3; /* 0x24124: vstr s3, [r12] */
    *(float *)(r3 + (12)) = s17; /* 0x24128: vstr s17, [r3, #12] */
    *(float *)(r3 + (8)) = s15; /* 0x2412c: vstr s15, [r3, #8] */
    *(float *)(r3 + (4)) = s16; /* 0x24130: vstr s16, [r3, #4] */
    r3 = (uintptr_t)((uint8_t *)state + 100); /* 0x24134: ldr r3, [pc, #0x274] */
    *(float *)(r12 + (12)) = s12; /* 0x24136: vstr s12, [r12, #12] */
    *(float *)(r12 + (8)) = s13; /* 0x2413a: vstr s13, [r12, #8] */
    *(float *)(r12 + (4)) = s3; /* 0x2413e: vstr s3, [r12, #4] */
    *(float *)(r3 + (0)) = s6; /* 0x24142: vstr s6, [r3] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x24146: subs r3, #0x8 */
    s11 = *(float *)(r3 + (0)); /* 0x24148: vldr s11, [r3] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x2414c: adds r3, #0x8 */
    s12 = *(float *)(r3 + (4)); /* 0x2414e: vldr s12, [r3, #4] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x24152: subs r3, #0x8 */
    s9 = (s6 * s11); /* 0x24154: vmul.f32 s9, s6, s11 */
    s10 = *(float *)(r3 + (4)); /* 0x24158: vldr s10, [r3, #4] */
    flags_add(r3, 0x10, &n, &z, &c, &v); r3 = r3 + (0x10); /* 0x2415c: adds r3, #0x10 */
    s9 = s9 + (s12 * s10); /* 0x2415e: vmla.f32 s9, s12, s10 */
    s13 = *(float *)(r3 + (4)); /* 0x24162: vldr s13, [r3, #4] */
    flags_sub(r3, 0x48, &n, &z, &c, &v); r3 = r3 - (0x48); /* 0x24166: subs r3, #0x48 */
    s12 = *(float *)(r3 + (0)); /* 0x24168: vldr s12, [r3] */
    flags_add(r3, 0x48, &n, &z, &c, &v); r3 = r3 + (0x48); /* 0x2416c: adds r3, #0x48 */
    s9 = s9 - (s13 * s12); /* 0x2416e: vmls.f32 s9, s13, s12 */
    *(float *)(r3 + (0)) = s9; /* 0x24172: vstr s9, [r3] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x24176: subs r3, #0x8 */
    *(float *)(r3 + (4)) = s6; /* 0x24178: vstr s6, [r3, #4] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x2417c: adds r3, #0x8 */
    s6 = (s3 * s11); /* 0x2417e: vmul.f32 s6, s3, s11 */
    *(float *)(r3 + (4)) = s9; /* 0x24182: vstr s9, [r3, #4] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x24186: adds r3, #0x8 */
    *(float *)(r3 + (0)) = s3; /* 0x24188: vstr s3, [r3] */
    s11 = *(float *)(r3 + (4)); /* 0x2418c: vldr s11, [r3, #4] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x24190: adds r3, #0x8 */
    s6 = s6 + (s11 * s10); /* 0x24192: vmla.f32 s6, s11, s10 */
    s10 = *(float *)(r3 + (4)); /* 0x24196: vldr s10, [r3, #4] */
    s6 = s6 - (s10 * s12); /* 0x2419a: vmls.f32 s6, s10, s12 */
    *(float *)(r3 + (0)) = s6; /* 0x2419e: vstr s6, [r3] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x241a2: subs r3, #0x8 */
    *(float *)(r3 + (4)) = s3; /* 0x241a4: vstr s3, [r3, #4] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x241a8: adds r3, #0x8 */
    *(float *)(r3 + (4)) = s6; /* 0x241aa: vstr s6, [r3, #4] */
    flags_add(r3, 0x10, &n, &z, &c, &v); r3 = r3 + (0x10); /* 0x241ae: adds r3, #0x10 */
    *(float *)(r3 + (0)) = s3; /* 0x241b0: vstr s3, [r3] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x241b4: subs r3, #0x8 */
    s10 = *(float *)(r3 + (0)); /* 0x241b6: vldr s10, [r3] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x241ba: adds r3, #0x8 */
    s11 = *(float *)(r3 + (4)); /* 0x241bc: vldr s11, [r3, #4] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x241c0: subs r3, #0x8 */
    s10 = (s3 * s10); /* 0x241c2: vmul.f32 s10, s3, s10 */
    s12 = *(float *)(r3 + (4)); /* 0x241c6: vldr s12, [r3, #4] */
    flags_add(r3, 0x10, &n, &z, &c, &v); r3 = r3 + (0x10); /* 0x241ca: adds r3, #0x10 */
    r12 = r3 - (0x6c); /* 0x241cc: sub.w r12, r3, #0x6c */
    s10 = s10 + (s11 * s12); /* 0x241d0: vmla.f32 s10, s11, s12 */
    s11 = *(float *)(r3 + (4)); /* 0x241d4: vldr s11, [r3, #4] */
    s12 = *(float *)(r12 + (0)); /* 0x241d8: vldr s12, [r12] */
    r12 = r3 - (0x8); /* 0x241dc: sub.w r12, r3, #0x8 */
    s10 = s10 - (s11 * s12); /* 0x241e0: vmls.f32 s10, s11, s12 */
    *(float *)(r3 + (0)) = s10; /* 0x241e4: vstr s10, [r3] */
    *(float *)(r12 + (4)) = s3; /* 0x241e8: vstr s3, [r12, #4] */
    *(float *)(r3 + (4)) = s10; /* 0x241ec: vstr s10, [r3, #4] */
    s3 = 0x1.3333340000000p+0f; /* 0x241f0: vldr s3, [pc, #444] */
    s9 = s9 + (s10 * s3); /* 0x241f4: vmla.f32 s9, s10, s3 */
    s11 = 0x1.3ae1480000000p+0f; /* 0x241f8: vldr s11, [pc, #440] */
    s10 = (s23 + s22); /* 0x241fc: vadd.f32 s10, s23, s22 */
    r3 = (uintptr_t)((uint8_t *)state + 3904); /* 0x24200: ldr r3, [pc, #0x1b4] */
    r12 = r3 - (0x60); /* 0x24202: sub.w r12, r3, #0x60 */
    s3 = s10; /* 0x24206: vmov.f32 s3, s10 */
    r4 = r3 - (0x6c); /* 0x2420a: sub.w r4, r3, #0x6c */
    s3 = s3 + (s9 * s11); /* 0x2420e: vmla.f32 s3, s9, s11 */
    s9 = *(float *)(r3 + (0)); /* 0x24212: vldr s9, [r3] */
    s9 = (s3 - s9); /* 0x24216: vsub.f32 s9, s3, s9 */
    *(float *)(r12 + (0)) = s9; /* 0x2421a: vstr s9, [r12] */
    s20 = *(float *)(r4 + (0)); /* 0x2421e: vldr s20, [r4] */
    s11 = *(float *)(r12 + (4)); /* 0x24222: vldr s11, [r12, #4] */
    s19 = *(float *)(r4 + (4)); /* 0x24226: vldr s19, [r4, #4] */
    s3 = (s9 * s20); /* 0x2422a: vmul.f32 s3, s9, s20 */
    s12 = *(float *)(r12 + (8)); /* 0x2422e: vldr s12, [r12, #8] */
    s18 = *(float *)(r4 + (8)); /* 0x24232: vldr s18, [r4, #8] */
    r4 = r3 - (0x54); /* 0x24236: sub.w r4, r3, #0x54 */
    r5 = (uintptr_t)((uint8_t *)state + 164); /* 0x2423a: ldr r5, [pc, #0x184] */
    s3 = s3 + (s11 * s19); /* 0x2423c: vmla.f32 s3, s11, s19 */
    s3 = s3 + (s12 * s18); /* 0x24240: vmla.f32 s3, s12, s18 */
    s12 = *(float *)(r4 + (4)); /* 0x24244: vldr s12, [r4, #4] */
    r4 = (uintptr_t)((uint8_t *)state + 156); /* 0x24248: ldr r4, [pc, #0x170] */
    s17 = *(float *)(r4 + (0)); /* 0x2424a: vldr s17, [r4] */
    r4 = r3 - (0x54); /* 0x2424e: sub.w r4, r3, #0x54 */
    s13 = *(float *)(r4 + (8)); /* 0x24252: vldr s13, [r4, #8] */
    r4 = (uintptr_t)((uint8_t *)state + 156); /* 0x24256: ldr r4, [pc, #0x164] */
    s3 = s3 - (s12 * s17); /* 0x24258: vmls.f32 s3, s12, s17 */
    s16 = *(float *)(r4 + (4)); /* 0x2425c: vldr s16, [r4, #4] */
    r4 = r3 - (0x54); /* 0x24260: sub.w r4, r3, #0x54 */
    s3 = s3 - (s13 * s16); /* 0x24264: vmls.f32 s3, s13, s16 */
    *(float *)(r4 + (0)) = s3; /* 0x24268: vstr s3, [r4] */
    *(float *)(r12 + (8)) = s11; /* 0x2426c: vstr s11, [r12, #8] */
    *(float *)(r12 + (4)) = s9; /* 0x24270: vstr s9, [r12, #4] */
    r12 = r3 - (0x54); /* 0x24274: sub.w r12, r3, #0x54 */
    r4 = r3 - (0x30); /* 0x24278: sub.w r4, r3, #0x30 */
    *(float *)(r12 + (8)) = s12; /* 0x2427c: vstr s12, [r12, #8] */
    *(float *)(r12 + (4)) = s3; /* 0x24280: vstr s3, [r12, #4] */
    r12 = r3 - (0x24); /* 0x24284: sub.w r12, r3, #0x24 */
    *(float *)(r12 + (0)) = s3; /* 0x24288: vstr s3, [r12] */
    s15 = *(float *)(r4 + (0)); /* 0x2428c: vldr s15, [r4] */
    s22 = *(float *)(r12 + (4)); /* 0x24290: vldr s22, [r12, #4] */
    s14 = *(float *)(r4 + (4)); /* 0x24294: vldr s14, [r4, #4] */
    s9 = (s3 * s15); /* 0x24298: vmul.f32 s9, s3, s15 */
    s11 = *(float *)(r12 + (8)); /* 0x2429c: vldr s11, [r12, #8] */
    s13 = *(float *)(r4 + (8)); /* 0x242a0: vldr s13, [r4, #8] */
    r4 = r3 - (0x18); /* 0x242a4: sub.w r4, r3, #0x18 */
    s9 = s9 + (s22 * s14); /* 0x242a8: vmla.f32 s9, s22, s14 */
    s21 = *(float *)(r4 + (4)); /* 0x242ac: vldr s21, [r4, #4] */
    s12 = *(float *)(r5 + (0)); /* 0x242b0: vldr s12, [r5] */
    s23 = *(float *)(r4 + (8)); /* 0x242b4: vldr s23, [r4, #8] */
    s9 = s9 + (s11 * s13); /* 0x242b8: vmla.f32 s9, s11, s13 */
    s11 = *(float *)(r5 + (4)); /* 0x242bc: vldr s11, [r5, #4] */
    s9 = s9 - (s21 * s12); /* 0x242c0: vmls.f32 s9, s21, s12 */
    s9 = s9 - (s23 * s11); /* 0x242c4: vmls.f32 s9, s23, s11 */
    *(float *)(r4 + (0)) = s9; /* 0x242c8: vstr s9, [r4] */
    *(float *)(r12 + (8)) = s22; /* 0x242cc: vstr s22, [r12, #8] */
    *(float *)(r12 + (4)) = s3; /* 0x242d0: vstr s3, [r12, #4] */
    *(float *)(r4 + (8)) = s21; /* 0x242d4: vstr s21, [r4, #8] */
    s21 = 0x1.3ae1480000000p+0f; /* 0x242d8: vldr s21, [pc, #216] */
    *(float *)(r4 + (4)) = s9; /* 0x242dc: vstr s9, [r4, #4] */
    r4 = r3 - (0x48); /* 0x242e0: sub.w r4, r3, #0x48 */
    s10 = s10 + (s6 * s21); /* 0x242e4: vmla.f32 s10, s6, s21 */
    r12 = r3 - (0x3c); /* 0x242e8: sub.w r12, r3, #0x3c */
    s9 = (s10 - s9); /* 0x242ec: vsub.f32 s9, s10, s9 */
    *(float *)(r4 + (0)) = s9; /* 0x242f0: vstr s9, [r4] */
    s6 = (s9 * s20); /* 0x242f4: vmul.f32 s6, s9, s20 */
    s20 = *(float *)(r4 + (4)); /* 0x242f8: vldr s20, [r4, #4] */
    s10 = *(float *)(r4 + (8)); /* 0x242fc: vldr s10, [r4, #8] */
    s6 = s6 + (s20 * s19); /* 0x24300: vmla.f32 s6, s20, s19 */
    s6 = s6 + (s10 * s18); /* 0x24304: vmla.f32 s6, s10, s18 */
    s10 = *(float *)(r12 + (4)); /* 0x24308: vldr s10, [r12, #4] */
    s6 = s6 - (s10 * s17); /* 0x2430c: vmls.f32 s6, s10, s17 */
    s17 = *(float *)(r12 + (8)); /* 0x24310: vldr s17, [r12, #8] */
    s6 = s6 - (s17 * s16); /* 0x24314: vmls.f32 s6, s17, s16 */
    *(float *)(r12 + (0)) = s6; /* 0x24318: vstr s6, [r12] */
    *(float *)(r4 + (8)) = s20; /* 0x2431c: vstr s20, [r4, #8] */
    *(float *)(r4 + (4)) = s9; /* 0x24320: vstr s9, [r4, #4] */
    *(float *)(r12 + (8)) = s10; /* 0x24324: vstr s10, [r12, #8] */
    r4 = r3 - (0xc); /* 0x24328: sub.w r4, r3, #0xc */
    *(float *)(r12 + (4)) = s6; /* 0x2432c: vstr s6, [r12, #4] */
    *(float *)(r4 + (0)) = s6; /* 0x24330: vstr s6, [r4] */
    s9 = (s6 * s15); /* 0x24334: vmul.f32 s9, s6, s15 */
    s15 = *(float *)(r4 + (4)); /* 0x24338: vldr s15, [r4, #4] */
    s10 = *(float *)(r4 + (8)); /* 0x2433c: vldr s10, [r4, #8] */
    s9 = s9 + (s15 * s14); /* 0x24340: vmla.f32 s9, s15, s14 */
    s9 = s9 + (s10 * s13); /* 0x24344: vmla.f32 s9, s10, s13 */
    s10 = *(float *)(r3 + (4)); /* 0x24348: vldr s10, [r3, #4] */
    s9 = s9 - (s10 * s12); /* 0x2434c: vmls.f32 s9, s10, s12 */
    s12 = *(float *)(r3 + (8)); /* 0x24350: vldr s12, [r3, #8] */
    s9 = s9 - (s12 * s11); /* 0x24354: vmls.f32 s9, s12, s11 */
    *(float *)(r3 + (0)) = s9; /* 0x24358: vstr s9, [r3] */
    *(float *)(r4 + (8)) = s15; /* 0x2435c: vstr s15, [r4, #8] */
    *(float *)(r4 + (4)) = s6; /* 0x24360: vstr s6, [r4, #4] */
    *(float *)(r3 + (8)) = s10; /* 0x24364: vstr s10, [r3, #8] */
    *(float *)(r3 + (4)) = s9; /* 0x24368: vstr s9, [r3, #4] */
    *(float *)(r7 + (0)) = s3; /* 0x2436c: vstr s3, [r7] */
    s3 = *(float *)(r12 + (0)); /* 0x24370: vldr s3, [r12] */
    s6 = 0x1.4ccccc0000000p+0f; /* 0x24374: vldr s6, [pc, #76] */
    s3 = (s3 * s6); /* 0x24378: vmul.f32 s3, s3, s6 */
    *(float *)(r7 + (4)) = s3; /* 0x2437c: vstr s3, [r7, #4] */
L24380: flags_add(r2, 0x2, &n, &z, &c, &v); r2 = r2 + (0x2); /* 0x24380: adds r2, r2, #0x2 */
    flags_sub(r2, r1, &n, &z, &c, &v); /* 0x24382: cmp r2, r1 */
    if (n != v) { goto L23d3c; } /* 0x24384: blt.w 0x23d3c */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x24388: ldr r0, [pc, #0x3c] */
    *(float *)(r0 + (12)) = s5; /* 0x2438a: vstr s5, [r0, #12] */
    *(float *)(r0 + (20)) = s2; /* 0x2438e: vstr s2, [r0, #20] */
    *(float *)(r0 + (8)) = s4; /* 0x24392: vstr s4, [r0, #8] */
    *(float *)(r0 + (16)) = s1; /* 0x24396: vstr s1, [r0, #16] */
    *(float *)(r0 + (4)) = s8; /* 0x2439a: vstr s8, [r0, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x2439e: vstr s0, [r0] */
    ; /* 0x243a2: vpop {d8, d9, d10, d11, d12, d13, d14} */
    return; /* 0x243a6: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
