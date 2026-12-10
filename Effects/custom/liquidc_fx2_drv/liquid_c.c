/* C transcription of LiquidC. Stock FX2_DRV SHA-256: 749b5c9969f2219e3169e65f29f1f567e3803acc0967128aaea467f70e04b601 */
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
    ; /* 0x29da4: push.w {r4, r5, r6, r7, r8, lr} */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x29da8: ldr r5, [pc, #0x298] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x29daa: movs r4, #0x0 */
    s0 = 1.000000e+00f; /* 0x29dac: vmov.f32 s0, #1.000000e+00 */
    s2 = -1.000000e+00f; /* 0x29db0: vmov.f32 s2, #-1.000000e+00 */
    ; /* 0x29db4: vpush {d8, d9, d10, d11, d12} */
    r0 = *(uint16_t *)(r0 + (0)); /* 0x29db8: ldrh r0, [r0] */
    s3 = 0x0.0p+0f; /* 0x29dba: vldr s3, [pc, #652] */
    s1 = from_bits(r0); /* 0x29dbe: vmov s1, r0 */
    r0 = r5 + (0x34); /* 0x29dc2: add.w r0, r5, #0x34 */
    r1 = 0xd70; /* 0x29dc6: mov.w r1, #0xd70 */
    s1 = (float)to_bits(s1); /* 0x29dca: vcvt.f32.u32 s1, s1 */
    *(float *)(r5 + (48)) = s1; /* 0x29dce: vstr s1, [r5, #48] */
    *(float *)(r5 + (8)) = s0; /* 0x29dd2: vstr s0, [r5, #8] */
    *(float *)(r5 + (12)) = s2; /* 0x29dd6: vstr s2, [r5, #12] */
    *(float *)(r5 + (16)) = s3; /* 0x29dda: vstr s3, [r5, #16] */
    *(float *)(r5 + (20)) = s0; /* 0x29dde: vstr s0, [r5, #20] */
    *(float *)(r5 + (24)) = s0; /* 0x29de2: vstr s0, [r5, #24] */
    *(float *)(r5 + (28)) = s0; /* 0x29de6: vstr s0, [r5, #28] */
    *(AliasWord *)(r0 + (0)) = r4; /* 0x29dea: str r4, [r0] */
    *(AliasWord *)(r0 + (0x4)) = r4; /* 0x29dec: str r4, [r0, #0x4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x29dee: adds r0, #0x8 */
    *(AliasWord *)(r0 + (0)) = r4; /* 0x29df0: str r4, [r0] */
    *(AliasWord *)(r0 + (0x4)) = r4; /* 0x29df2: str r4, [r0, #0x4] */
    r0 = (uintptr_t)((uint8_t *)state + 172); /* 0x29df4: ldr r0, [pc, #0x254] */
    memset((void*)r0, 0, r1); /* 0x29df6: bl 0x29cb2 */
    r0 = (uintptr_t)((uint8_t *)state + 3244); /* 0x29dfa: ldr r0, [pc, #0x254] */
    *(AliasWord *)(r0 + (0x18c)) = r4; /* 0x29dfc: str.w r4, [r0, #0x18c] */
    *(AliasWord *)(r0 + (0x190)) = r4; /* 0x29e00: str.w r4, [r0, #0x190] */
    *(AliasWord *)(r0 + (0x194)) = r4; /* 0x29e04: str.w r4, [r0, #0x194] */
    *(AliasWord *)(r0 + (0x198)) = r4; /* 0x29e08: str.w r4, [r0, #0x198] */
    *(AliasWord *)(r0 + (0x19c)) = r4; /* 0x29e0c: str.w r4, [r0, #0x19c] */
    *(AliasWord *)(r0 + (0x1a0)) = r4; /* 0x29e10: str.w r4, [r0, #0x1a0] */
    *(AliasWord *)(r0 + (0x1a4)) = r4; /* 0x29e14: str.w r4, [r0, #0x1a4] */
    *(AliasWord *)(r0 + (0x1a8)) = r4; /* 0x29e18: str.w r4, [r0, #0x1a8] */
    *(AliasWord *)(r5 + (0x4c)) = r4; /* 0x29e1c: str r4, [r5, #0x4c] */
    *(AliasWord *)(r5 + (0x50)) = r4; /* 0x29e1e: str r4, [r5, #0x50] */
    *(AliasWord *)(r5 + (0x54)) = r4; /* 0x29e20: str r4, [r5, #0x54] */
    *(AliasWord *)(r5 + (0x58)) = r4; /* 0x29e22: str r4, [r5, #0x58] */
    *(AliasWord *)(r0 + (0x1c8)) = r4; /* 0x29e24: str.w r4, [r0, #0x1c8] */
    *(AliasWord *)(r0 + (0x1cc)) = r4; /* 0x29e28: str.w r4, [r0, #0x1cc] */
    *(AliasWord *)(r0 + (0x1d0)) = r4; /* 0x29e2c: str.w r4, [r0, #0x1d0] */
    *(AliasWord *)(r0 + (0x1d4)) = r4; /* 0x29e30: str.w r4, [r0, #0x1d4] */
    *(AliasWord *)(r0 + (0x1d8)) = r4; /* 0x29e34: str.w r4, [r0, #0x1d8] */
    *(AliasWord *)(r0 + (0x1dc)) = r4; /* 0x29e38: str.w r4, [r0, #0x1dc] */
    *(AliasWord *)(r0 + (0x1e0)) = r4; /* 0x29e3c: str.w r4, [r0, #0x1e0] */
    *(AliasWord *)(r0 + (0x1e4)) = r4; /* 0x29e40: str.w r4, [r0, #0x1e4] */
    *(AliasWord *)(r0 + (0x1e8)) = r4; /* 0x29e44: str.w r4, [r0, #0x1e8] */
    *(AliasWord *)(r0 + (0x1ec)) = r4; /* 0x29e48: str.w r4, [r0, #0x1ec] */
    *(AliasWord *)(r0 + (0x1f0)) = r4; /* 0x29e4c: str.w r4, [r0, #0x1f0] */
    *(AliasWord *)(r0 + (0x1f4)) = r4; /* 0x29e50: str.w r4, [r0, #0x1f4] */
    *(AliasWord *)(r0 + (0x1f8)) = r4; /* 0x29e54: str.w r4, [r0, #0x1f8] */
    *(AliasWord *)(r0 + (0x1fc)) = r4; /* 0x29e58: str.w r4, [r0, #0x1fc] */
    *(AliasWord *)(r0 + (0x200)) = r4; /* 0x29e5c: str.w r4, [r0, #0x200] */
    *(AliasWord *)(r0 + (0x204)) = r4; /* 0x29e60: str.w r4, [r0, #0x204] */
    *(AliasWord *)(r0 + (0x208)) = r4; /* 0x29e64: str.w r4, [r0, #0x208] */
    *(AliasWord *)(r0 + (0x20c)) = r4; /* 0x29e68: str.w r4, [r0, #0x20c] */
    *(AliasWord *)(r0 + (0x210)) = r4; /* 0x29e6c: str.w r4, [r0, #0x210] */
    *(AliasWord *)(r0 + (0x214)) = r4; /* 0x29e70: str.w r4, [r0, #0x214] */
    *(AliasWord *)(r0 + (0x218)) = r4; /* 0x29e74: str.w r4, [r0, #0x218] */
    *(AliasWord *)(r0 + (0x21c)) = r4; /* 0x29e78: str.w r4, [r0, #0x21c] */
    *(AliasWord *)(r0 + (0x220)) = r4; /* 0x29e7c: str.w r4, [r0, #0x220] */
    *(AliasWord *)(r0 + (0x224)) = r4; /* 0x29e80: str.w r4, [r0, #0x224] */
    *(AliasWord *)(r5 + (0x64)) = r4; /* 0x29e84: str r4, [r5, #0x64] */
    *(AliasWord *)(r5 + (0x68)) = r4; /* 0x29e86: str r4, [r5, #0x68] */
    *(AliasWord *)(r5 + (0x6c)) = r4; /* 0x29e88: str r4, [r5, #0x6c] */
    *(AliasWord *)(r5 + (0x70)) = r4; /* 0x29e8a: str r4, [r5, #0x70] */
    *(AliasWord *)(r5 + (0x74)) = r4; /* 0x29e8c: str r4, [r5, #0x74] */
    *(AliasWord *)(r5 + (0x78)) = r4; /* 0x29e8e: str r4, [r5, #0x78] */
    *(AliasWord *)(r5 + (0x7c)) = r4; /* 0x29e90: str r4, [r5, #0x7c] */
    *(AliasWord *)(r5 + (0x80)) = r4; /* 0x29e92: str.w r4, [r5, #0x80] */
    *(AliasWord *)(r5 + (0x8c)) = r4; /* 0x29e96: str.w r4, [r5, #0x8c] */
    *(AliasWord *)(r5 + (0x90)) = r4; /* 0x29e9a: str.w r4, [r5, #0x90] */
    *(AliasWord *)(r5 + (0x94)) = r4; /* 0x29e9e: str.w r4, [r5, #0x94] */
    *(AliasWord *)(r5 + (0x98)) = r4; /* 0x29ea2: str.w r4, [r5, #0x98] */
    *(AliasWord *)(r0 + (0x234)) = r4; /* 0x29ea6: str.w r4, [r0, #0x234] */
    *(AliasWord *)(r0 + (0x238)) = r4; /* 0x29eaa: str.w r4, [r0, #0x238] */
    *(AliasWord *)(r0 + (0x23c)) = r4; /* 0x29eae: str.w r4, [r0, #0x23c] */
    *(AliasWord *)(r0 + (0x240)) = r4; /* 0x29eb2: str.w r4, [r0, #0x240] */
    *(AliasWord *)(r0 + (0x244)) = r4; /* 0x29eb6: str.w r4, [r0, #0x244] */
    *(AliasWord *)(r0 + (0x248)) = r4; /* 0x29eba: str.w r4, [r0, #0x248] */
    *(AliasWord *)(r0 + (0x24c)) = r4; /* 0x29ebe: str.w r4, [r0, #0x24c] */
    *(AliasWord *)(r0 + (0x250)) = r4; /* 0x29ec2: str.w r4, [r0, #0x250] */
    *(AliasWord *)(r0 + (0x254)) = r4; /* 0x29ec6: str.w r4, [r0, #0x254] */
    *(AliasWord *)(r0 + (0x258)) = r4; /* 0x29eca: str.w r4, [r0, #0x258] */
    *(AliasWord *)(r0 + (0x25c)) = r4; /* 0x29ece: str.w r4, [r0, #0x25c] */
    *(AliasWord *)(r0 + (0x260)) = r4; /* 0x29ed2: str.w r4, [r0, #0x260] */
    *(AliasWord *)(r0 + (0x270)) = r4; /* 0x29ed6: str.w r4, [r0, #0x270] */
    *(AliasWord *)(r0 + (0x274)) = r4; /* 0x29eda: str.w r4, [r0, #0x274] */
    *(AliasWord *)(r0 + (0x278)) = r4; /* 0x29ede: str.w r4, [r0, #0x278] */
    *(AliasWord *)(r0 + (0x27c)) = r4; /* 0x29ee2: str.w r4, [r0, #0x27c] */
    *(AliasWord *)(r0 + (0x280)) = r4; /* 0x29ee6: str.w r4, [r0, #0x280] */
    *(AliasWord *)(r0 + (0x284)) = r4; /* 0x29eea: str.w r4, [r0, #0x284] */
    s1 = 0x1.60f0560000000p-2f; /* 0x29eee: vldr s1, [pc, #356] */
    s0 = 0x1.08b4400000000p+0f; /* 0x29ef2: vldr s0, [pc, #356] */
    *(AliasWord *)(r0 + (0x288)) = r4; /* 0x29ef6: str.w r4, [r0, #0x288] */
    r8 = r0; /* 0x29efa: mov r8, r0 */
    *(AliasWord *)(r0 + (0x28c)) = r4; /* 0x29efc: str.w r4, [r0, #0x28c] */
    *(AliasWord *)(r0 + (0x290)) = r4; /* 0x29f00: str.w r4, [r0, #0x290] */
    s2 = -0x1.09601e0000000p+1f; /* 0x29f04: vldr s2, [pc, #340] */
    r0 = r0 + (0x170); /* 0x29f08: add.w r0, r0, #0x170 */
    s3 = 0x1.e787d00000000p+0f; /* 0x29f0c: vldr s3, [pc, #336] */
    s7 = 0x1.095ede0000000p+1f; /* 0x29f10: vldr s7, [pc, #336] */
    s4 = -0x1.e78a500000000p+0f; /* 0x29f14: vldr s4, [pc, #336] */
    s5 = -0x1.f0c1e80000000p-1f; /* 0x29f18: vldr s5, [pc, #336] */
    r12 = r0 + (0x10); /* 0x29f1c: add.w r12, r0, #0x10 */
    s6 = -0x1.af7ea20000000p-2f; /* 0x29f20: vldr s6, [pc, #332] */
    s8 = 0x1.911ef20000000p-2f; /* 0x29f24: vldr s8, [pc, #332] */
    s9 = 0x1.ecf2940000000p-8f; /* 0x29f28: vldr s9, [pc, #332] */
    flags_add(r5, 0x44, &n, &z, &c, &v); r5 = r5 + (0x44); /* 0x29f2c: adds r5, #0x44 */
    s10 = 0x1.ecf2940000000p-8f; /* 0x29f2e: vldr s10, [pc, #328] */
    s11 = -0x1.f84c360000000p-1f; /* 0x29f32: vldr s11, [pc, #328] */
    *(AliasWord *)(r8 + (0x294)) = r4; /* 0x29f36: str.w r4, [r8, #0x294] */
    r6 = r5 + (0x18); /* 0x29f3a: add.w r6, r5, #0x18 */
    *(AliasWord *)(r8 + (0x298)) = r4; /* 0x29f3e: str.w r4, [r8, #0x298] */
    r7 = r5 + (0x40); /* 0x29f42: add.w r7, r5, #0x40 */
    *(AliasWord *)(r8 + (0x29c)) = r4; /* 0x29f46: str.w r4, [r8, #0x29c] */
    r4 = r5 + (0x58); /* 0x29f4a: add.w r4, r5, #0x58 */
    *(float *)(r0 + (0)) = s2; /* 0x29f4e: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x29f52: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x29f56: vstr s7, [r0, #8] */
    *(float *)(r0 + (12)) = s4; /* 0x29f5a: vstr s4, [r0, #12] */
    *(float *)(r12 + (0)) = s5; /* 0x29f5e: vstr s5, [r12] */
    *(float *)(r12 + (4)) = s6; /* 0x29f62: vstr s6, [r12, #4] */
    *(float *)(r12 + (8)) = s8; /* 0x29f66: vstr s8, [r12, #8] */
    *(float *)(r5 + (0)) = s9; /* 0x29f6a: vstr s9, [r5] */
    *(float *)(r5 + (4)) = s10; /* 0x29f6e: vstr s10, [r5, #4] */
    r5 = r4 - (0x7c); /* 0x29f72: sub.w r5, r4, #0x7c */
    r1 = r0 + (0x3c); /* 0x29f76: add.w r1, r0, #0x3c */
    *(float *)(r5 + (0)) = s11; /* 0x29f7a: vstr s11, [r5] */
    *(float *)(r1 + (0)) = s1; /* 0x29f7e: vstr s1, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x29f82: vstr s0, [r1, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x29f86: vstr s0, [r1, #8] */
    s12 = 0x1.f491060000000p-1f; /* 0x29f8a: vldr s12, [pc, #244] */
    *(float *)(r1 + (12)) = s1; /* 0x29f8e: vstr s1, [r1, #12] */
    r2 = r0 + (0x4c); /* 0x29f92: add.w r2, r0, #0x4c */
    s13 = 0x1.1c05140000000p-1f; /* 0x29f96: vldr s13, [pc, #236] */
    s14 = 0x1.ccacf40000000p-3f; /* 0x29f9a: vldr s14, [pc, #236] */
    *(float *)(r2 + (0)) = s12; /* 0x29f9e: vstr s12, [r2] */
    s15 = 0x1.f93aa40000000p-1f; /* 0x29fa2: vldr s15, [pc, #232] */
    *(float *)(r2 + (4)) = s13; /* 0x29fa6: vstr s13, [r2, #4] */
    s16 = -0x1.f93aa40000000p-1f; /* 0x29faa: vldr s16, [pc, #228] */
    *(float *)(r2 + (8)) = s14; /* 0x29fae: vstr s14, [r2, #8] */
    s17 = -0x1.f275460000000p-1f; /* 0x29fb2: vldr s17, [pc, #224] */
    *(float *)(r6 + (0)) = s15; /* 0x29fb6: vstr s15, [r6] */
    r1 = r4 - (0x78); /* 0x29fba: sub.w r1, r4, #0x78 */
    *(float *)(r6 + (4)) = s16; /* 0x29fbe: vstr s16, [r6, #4] */
    s18 = 0x1.f7dcba0000000p-1f; /* 0x29fc2: vldr s18, [pc, #212] */
    *(float *)(r1 + (0)) = s17; /* 0x29fc6: vstr s17, [r1] */
    r3 = r0 + (0xb8); /* 0x29fca: add.w r3, r0, #0xb8 */
    flags_add(r0, 0xf4, &n, &z, &c, &v); r0 = r0 + (0xf4); /* 0x29fce: adds r0, #0xf4 */
    s19 = -0x1.f7dcba0000000p-1f; /* 0x29fd0: vldr s19, [pc, #200] */
    flags_add(r1, 0x4, &n, &z, &c, &v); r1 = r1 + (0x4); /* 0x29fd4: adds r1, r1, #0x4 */
    s20 = -0x1.efb9740000000p-1f; /* 0x29fd6: vldr s20, [pc, #200] */
    *(float *)(r7 + (0)) = s18; /* 0x29fda: vstr s18, [r7] */
    s21 = -0x1.9b21340000000p-3f; /* 0x29fde: vldr s21, [pc, #196] */
    *(float *)(r7 + (4)) = s19; /* 0x29fe2: vstr s19, [r7, #4] */
    s22 = -0x1.3f9c080000000p-4f; /* 0x29fe6: vldr s22, [pc, #192] */
    *(float *)(r1 + (0)) = s20; /* 0x29fea: vstr s20, [r1] */
    s23 = 0x1.f6a65e0000000p-4f; /* 0x29fee: vldr s23, [pc, #188] */
    *(float *)(r3 + (0)) = s21; /* 0x29ff2: vstr s21, [r3] */
    s24 = 0x1.ebc77c0000000p-7f; /* 0x29ff6: vldr s24, [pc, #184] */
    *(float *)(r3 + (4)) = s22; /* 0x29ffa: vstr s22, [r3, #4] */
    s2 = -0x1.b7c81c0000000p-1f; /* 0x29ffe: vldr s2, [pc, #180] */
    *(float *)(r3 + (8)) = s23; /* 0x2a002: vstr s23, [r3, #8] */
    s3 = -0x1.3e71660000000p+0f; /* 0x2a006: vldr s3, [pc, #176] */
    *(float *)(r4 + (0)) = s24; /* 0x2a00a: vstr s24, [r4] */
    s4 = 0x1.30eae00000000p+1f; /* 0x2a00e: vldr s4, [pc, #172] */
    *(float *)(r4 + (4)) = s2; /* 0x2a012: vstr s2, [r4, #4] */
    s5 = -0x1.23645a0000000p+0f; /* 0x2a016: vldr s5, [pc, #168] */
    *(float *)(r0 + (0)) = s3; /* 0x2a01a: vstr s3, [r0] */
    s6 = -0x1.67ddd20000000p+0f; /* 0x2a01e: vldr s6, [pc, #164] */
    s7 = 0x1.af49140000000p-2f; /* 0x2a022: vldr s7, [pc, #164] */
    *(float *)(r0 + (4)) = s4; /* 0x2a026: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s5; /* 0x2a02a: vstr s5, [r0, #8] */
    r12 = r4 + (0x8); /* 0x2a02e: add.w r12, r4, #0x8 */
    *(float *)(r12 + (0)) = s6; /* 0x2a032: vstr s6, [r12] */
    *(float *)(r12 + (4)) = s7; /* 0x2a036: vstr s7, [r12, #4] */
    ; /* 0x2a03a: vpop {d8, d9, d10, d11, d12} */
    return; /* 0x2a03e: pop.w {r4, r5, r6, r7, r8, pc} */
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
    ; /* 0x2a0cc: push.w {r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r3 = (uintptr_t)((uint8_t *)state + 0); /* 0x2a0d0: ldr r3, [pc, #0x3fc] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); /* 0x2a0d2: cmp r1, #0x0 */
    ; /* 0x2a0d4: vpush {d8, d9, d10, d11, d12, d13, d14} */
    r2 = *(uint16_t *)(r2 + (0)); /* 0x2a0d8: ldrh r2, [r2] */
    r9 = (uintptr_t)on;
    s0 = from_bits(r2); /* 0x2a0de: vmov s0, r2 */
    r2 = 0x0; /* 0x2a0e2: mov.w r2, #0x0 */
    s7 = (float)to_bits(s0); /* 0x2a0e6: vcvt.f32.u32 s7, s0 */
    *(float *)(r3 + (44)) = s7; /* 0x2a0ea: vstr s7, [r3, #44] */
    *(float *)(r3 + (48)) = s7; /* 0x2a0ee: vstr s7, [r3, #48] */
    ; /* 0x2a0f2: itt le */
    ; /* 0x2a0f4: vpople {d8, d9, d10, d11, d12, d13, d14} */
    if (z || n != v) { return; } /* 0x2a0f8: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    r10 = (uintptr_t)((uint8_t *)state + 3640); /* 0x2a0fc: ldr.w r10, [pc, #0x3d4] */
    lr = r10 - (0x1c); /* 0x2a100: sub.w lr, r10, #0x1c */
    s25 = 0x1.6b851e0000000p+0f; /* 0x2a104: vldr s25, [pc, #976] */
    s26 = 0x1.b645a20000000p-3f; /* 0x2a108: vldr s26, [pc, #976] */
    s27 = 5.000000e-01f; /* 0x2a10c: vmov.f32 s27, #5.000000e-01 */
    s28 = 0x1.7777780000000p-1f; /* 0x2a110: vldr s28, [pc, #972] */
    s29 = 0x1.cccccc0000000p-1f; /* 0x2a114: vldr s29, [pc, #972] */
    r3 = (uintptr_t)((uint8_t *)state + 0); /* 0x2a118: ldr r3, [pc, #0x3b4] */
    r6 = r10 - (0x6d4); /* 0x2a11a: subw r6, r10, #0x6d4 */
    s24 = 1.000000e+00f; /* 0x2a11e: vmov.f32 s24, #1.000000e+00 */
    s2 = *(float *)(r3 + (20)); /* 0x2a122: vldr s2, [r3, #20] */
    s5 = *(float *)(r3 + (12)); /* 0x2a126: vldr s5, [r3, #12] */
    s1 = *(float *)(r3 + (16)); /* 0x2a12a: vldr s1, [r3, #16] */
    s4 = *(float *)(r3 + (8)); /* 0x2a12e: vldr s4, [r3, #8] */
    s8 = *(float *)(r3 + (4)); /* 0x2a132: vldr s8, [r3, #4] */
    s0 = *(float *)(r3 + (0)); /* 0x2a136: vldr s0, [r3] */
    ; /* 0x2a13a: nop  */
L2a13c: r3 = *(uint8_t *)(r9 + (0)); /* 0x2a13c: ldrb.w r3, [r9] */
    flags_sub(r3, 0x0, &n, &z, &c, &v); /* 0x2a140: cmp r3, #0x0 */
    if (z) { goto L2a780; } /* 0x2a142: beq.w 0x2a780 */
    r7 = r0 + (((uint32_t)r2 << 2)); /* 0x2a146: add.w r7, r0, r2, lsl #2 */
    r3 = (uintptr_t)((uint8_t *)state + 3656); /* 0x2a14a: ldr r3, [pc, #0x39c] */
    s9 = *(float *)(r7 + (0)); /* 0x2a14c: vldr s9, [r7] */
    r12 = r3 - (0x1c); /* 0x2a150: sub.w r12, r3, #0x1c */
    *(float *)(r10 + (0)) = s9; /* 0x2a154: vstr s9, [r10] */
    s3 = *(float *)(lr + (0)); /* 0x2a158: vldr s3, [lr] */
    s20 = *(float *)(lr + (4)); /* 0x2a15c: vldr s20, [lr, #4] */
    s12 = *(float *)(r10 + (4)); /* 0x2a160: vldr s12, [r10, #4] */
    s3 = (s9 * s3); /* 0x2a164: vmul.f32 s3, s9, s3 */
    s19 = *(float *)(lr + (8)); /* 0x2a168: vldr s19, [lr, #8] */
    s10 = *(float *)(r10 + (8)); /* 0x2a16c: vldr s10, [r10, #8] */
    s18 = *(float *)(lr + (12)); /* 0x2a170: vldr s18, [lr, #12] */
    s3 = s3 + (s12 * s20); /* 0x2a174: vmla.f32 s3, s12, s20 */
    s17 = *(float *)(r10 + (12)); /* 0x2a178: vldr s17, [r10, #12] */
    s14 = *(float *)(r12 + (0)); /* 0x2a17c: vldr s14, [r12] */
    s11 = *(float *)(r3 + (4)); /* 0x2a180: vldr s11, [r3, #4] */
    s15 = *(float *)(r12 + (4)); /* 0x2a184: vldr s15, [r12, #4] */
    s6 = *(float *)(r3 + (8)); /* 0x2a188: vldr s6, [r3, #8] */
    s3 = s3 + (s10 * s19); /* 0x2a18c: vmla.f32 s3, s10, s19 */
    s16 = *(float *)(r12 + (8)); /* 0x2a190: vldr s16, [r12, #8] */
    s13 = *(float *)(r3 + (12)); /* 0x2a194: vldr s13, [r3, #12] */
    r12 = (uintptr_t)((uint8_t *)state + 76); /* 0x2a198: ldr.w r12, [pc, #0x350] */
    r4 = r12 - (0x8); /* 0x2a19c: sub.w r4, r12, #0x8 */
    s3 = s3 + (s17 * s18); /* 0x2a1a0: vmla.f32 s3, s17, s18 */
    s3 = s3 - (s11 * s14); /* 0x2a1a4: vmls.f32 s3, s11, s14 */
    s3 = s3 - (s6 * s15); /* 0x2a1a8: vmls.f32 s3, s6, s15 */
    s3 = s3 - (s13 * s16); /* 0x2a1ac: vmls.f32 s3, s13, s16 */
    *(float *)(r3 + (0)) = s3; /* 0x2a1b0: vstr s3, [r3] */
    *(float *)(r10 + (12)) = s10; /* 0x2a1b4: vstr s10, [r10, #12] */
    *(float *)(r10 + (8)) = s12; /* 0x2a1b8: vstr s12, [r10, #8] */
    *(float *)(r10 + (4)) = s9; /* 0x2a1bc: vstr s9, [r10, #4] */
    *(float *)(r3 + (12)) = s6; /* 0x2a1c0: vstr s6, [r3, #12] */
    *(float *)(r3 + (8)) = s11; /* 0x2a1c4: vstr s11, [r3, #8] */
    *(float *)(r3 + (4)) = s3; /* 0x2a1c8: vstr s3, [r3, #4] */
    *(float *)(r12 + (0)) = s3; /* 0x2a1cc: vstr s3, [r12] */
    s6 = *(float *)(r4 + (0)); /* 0x2a1d0: vldr s6, [r4] */
    s12 = *(float *)(r4 + (4)); /* 0x2a1d4: vldr s12, [r4, #4] */
    s11 = *(float *)(r12 + (4)); /* 0x2a1d8: vldr s11, [r12, #4] */
    s6 = (s3 * s6); /* 0x2a1dc: vmul.f32 s6, s3, s6 */
    r3 = r4 + (0x10); /* 0x2a1e0: add.w r3, r4, #0x10 */
    r4 = r3 - (0x34); /* 0x2a1e4: sub.w r4, r3, #0x34 */
    s9 = *(float *)(r3 + (4)); /* 0x2a1e8: vldr s9, [r3, #4] */
    s6 = s6 + (s11 * s12); /* 0x2a1ec: vmla.f32 s6, s11, s12 */
    s10 = *(float *)(r4 + (0)); /* 0x2a1f0: vldr s10, [r4] */
    s23 = (s3 * s25); /* 0x2a1f4: vmul.f32 s23, s3, s25 */
    s6 = s6 - (s9 * s10); /* 0x2a1f8: vmls.f32 s6, s9, s10 */
    *(float *)(r3 + (0)) = s6; /* 0x2a1fc: vstr s6, [r3] */
    *(float *)(r12 + (4)) = s3; /* 0x2a200: vstr s3, [r12, #4] */
    *(float *)(r3 + (4)) = s6; /* 0x2a204: vstr s6, [r3, #4] */
    r3 = (uintptr_t)((uint8_t *)state + 3700); /* 0x2a208: ldr r3, [pc, #0x2e4] */
    s22 = (s6 * s26); /* 0x2a20a: vmul.f32 s22, s6, s26 */
    r4 = r3 - (0x1c); /* 0x2a20e: sub.w r4, r3, #0x1c */
    *(float *)(r3 + (0)) = s3; /* 0x2a212: vstr s3, [r3] */
    s15 = *(float *)(r4 + (0)); /* 0x2a216: vldr s15, [r4] */
    s14 = *(float *)(r4 + (4)); /* 0x2a21a: vldr s14, [r4, #4] */
    s16 = *(float *)(r3 + (4)); /* 0x2a21e: vldr s16, [r3, #4] */
    s6 = (s3 * s15); /* 0x2a222: vmul.f32 s6, s3, s15 */
    s13 = *(float *)(r4 + (8)); /* 0x2a226: vldr s13, [r4, #8] */
    s17 = *(float *)(r3 + (8)); /* 0x2a22a: vldr s17, [r3, #8] */
    s20 = *(float *)(r3 + (12)); /* 0x2a22e: vldr s20, [r3, #12] */
    s6 = s6 + (s16 * s14); /* 0x2a232: vmla.f32 s6, s16, s14 */
    s12 = *(float *)(r4 + (12)); /* 0x2a236: vldr s12, [r4, #12] */
    r12 = r3 + (0x10); /* 0x2a23a: add.w r12, r3, #0x10 */
    r5 = r3 - (0xc); /* 0x2a23e: sub.w r5, r3, #0xc */
    s18 = *(float *)(r12 + (4)); /* 0x2a242: vldr s18, [r12, #4] */
    s11 = *(float *)(r5 + (0)); /* 0x2a246: vldr s11, [r5] */
    s6 = s6 + (s17 * s13); /* 0x2a24a: vmla.f32 s6, s17, s13 */
    s10 = *(float *)(r5 + (4)); /* 0x2a24e: vldr s10, [r5, #4] */
    s19 = *(float *)(r12 + (8)); /* 0x2a252: vldr s19, [r12, #8] */
    s9 = *(float *)(r5 + (8)); /* 0x2a256: vldr s9, [r5, #8] */
    s21 = *(float *)(r12 + (12)); /* 0x2a25a: vldr s21, [r12, #12] */
    s6 = s6 + (s20 * s12); /* 0x2a25e: vmla.f32 s6, s20, s12 */
    s6 = s6 - (s18 * s11); /* 0x2a262: vmls.f32 s6, s18, s11 */
    s6 = s6 - (s19 * s10); /* 0x2a266: vmls.f32 s6, s19, s10 */
    s6 = s6 - (s21 * s9); /* 0x2a26a: vmls.f32 s6, s21, s9 */
    fn = (s7 < 0.0f); fz = (s7 == 0.0f); fv = (s7 != s7 || 0.0f != 0.0f); fc = !fn; /* 0x2a26e: vcmpe.f32 s7, #0 */
    *(float *)(r12 + (0)) = s6; /* 0x2a272: vstr s6, [r12] */
    *(float *)(r3 + (12)) = s17; /* 0x2a276: vstr s17, [r3, #12] */
    *(float *)(r3 + (8)) = s16; /* 0x2a27a: vstr s16, [r3, #8] */
    *(float *)(r3 + (4)) = s3; /* 0x2a27e: vstr s3, [r3, #4] */
    *(float *)(r12 + (12)) = s19; /* 0x2a282: vstr s19, [r12, #12] */
    n = fn; z = fz; c = fc; v = fv; /* 0x2a286: vmrs APSR_nzcv, fpscr */
    *(float *)(r12 + (8)) = s18; /* 0x2a28a: vstr s18, [r12, #8] */
    *(float *)(r12 + (4)) = s6; /* 0x2a28e: vstr s6, [r12, #4] */
    ; /* 0x2a292: itt eq */
    if (z) { s8 = 0x1.2cf82c0000000p-16f; } /* 0x2a294: vldreq s8, [pc, #604] */
    if (z) { s0 = s27; } /* 0x2a298: vmoveq.f32 s0, s27 */
    if (z) { goto L2a2dc; } /* 0x2a29c: beq 0x2a2dc */
    r3 = to_bits(s7); /* 0x2a29e: vmov r3, s7 */
    flags_sub(r3, 0x3f800000, &n, &z, &c, &v); /* 0x2a2a2: cmp.w r3, #0x3f800000 */
    ; /* 0x2a2a6: itt eq */
    if (z) { s8 = 0x1.2cf82c0000000p-16f; } /* 0x2a2a8: vldreq s8, [pc, #584] */
    if (z) { s0 = s28; } /* 0x2a2ac: vmoveq.f32 s0, s28 */
    if (z) { goto L2a2dc; } /* 0x2a2b0: beq 0x2a2dc */
    r3 = to_bits(s7); /* 0x2a2b2: vmov r3, s7 */
    flags_sub(r3, 0x40000000, &n, &z, &c, &v); /* 0x2a2b6: cmp.w r3, #0x40000000 */
    ; /* 0x2a2ba: itt eq */
    if (z) { s8 = 0x1.8e025e0000000p-16f; } /* 0x2a2bc: vldreq s8, [pc, #568] */
    if (z) { s0 = s29; } /* 0x2a2c0: vmoveq.f32 s0, s29 */
    if (z) { goto L2a2dc; } /* 0x2a2c4: beq 0x2a2dc */
    r3 = to_bits(s7); /* 0x2a2c6: vmov r3, s7 */
    r12 = r3 - (0x40000000); /* 0x2a2ca: sub.w r12, r3, #0x40000000 */
    flags_sub(r12, 0x400000, &n, &z, &c, &v); r12 = r12 - (0x400000); /* 0x2a2ce: subs.w r12, r12, #0x400000 */
    ; /* 0x2a2d2: itt eq */
    if (z) { s8 = 0x1.8e025e0000000p-16f; } /* 0x2a2d4: vldreq s8, [pc, #544] */
    if (z) { s0 = s24; } /* 0x2a2d8: vmoveq.f32 s0, s24 */
L2a2dc: s1 = s1 + (s4 * s8); /* 0x2a2dc: vmla.f32 s1, s4, s8 */
    r3 = to_bits(s1); /* 0x2a2e0: vmov r3, s1 */
    flags_sub(r3, 0x3f800000, &n, &z, &c, &v); /* 0x2a2e4: cmp.w r3, #0x3f800000 */
    ; /* 0x2a2e8: itt ge */
    if (n == v) { s4 = -1.000000e+00f; } /* 0x2a2ea: vmovge.f32 s4, #-1.000000e+00 */
    if (n == v) { s1 = s24; } /* 0x2a2ee: vmovge.f32 s1, s24 */
    if (n == v) { goto L2a306; } /* 0x2a2f2: bge 0x2a306 */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x2a2f4: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2a2f8: vmrs APSR_nzcv, fpscr */
    ; /* 0x2a2fc: itt lo */
    if (!c) { s4 = s24; } /* 0x2a2fe: vmovlo.f32 s4, s24 */
    if (!c) { s1 = 0x0.0p+0f; } /* 0x2a302: vldrlo s1, [pc, #504] */
L2a306: s2 = s2 + (s5 * s8); /* 0x2a306: vmla.f32 s2, s5, s8 */
    r3 = to_bits(s2); /* 0x2a30a: vmov r3, s2 */
    flags_sub(r3, 0x3f800000, &n, &z, &c, &v); /* 0x2a30e: cmp.w r3, #0x3f800000 */
    ; /* 0x2a312: itt ge */
    if (n == v) { s5 = -1.000000e+00f; } /* 0x2a314: vmovge.f32 s5, #-1.000000e+00 */
    if (n == v) { s2 = s24; } /* 0x2a318: vmovge.f32 s2, s24 */
    if (n == v) { goto L2a330; } /* 0x2a31c: bge 0x2a330 */
    fn = (s2 < 0.0f); fz = (s2 == 0.0f); fv = (s2 != s2 || 0.0f != 0.0f); fc = !fn; /* 0x2a31e: vcmpe.f32 s2, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2a322: vmrs APSR_nzcv, fpscr */
    ; /* 0x2a326: itt lo */
    if (!c) { s5 = s24; } /* 0x2a328: vmovlo.f32 s5, s24 */
    if (!c) { s2 = 0x0.0p+0f; } /* 0x2a32c: vldrlo s2, [pc, #460] */
L2a330: s17 = 0x1.0700000000000p+8f; /* 0x2a330: vldr s17, [pc, #460] */
    s3 = 1.500000e+01f; /* 0x2a334: vmov.f32 s3, #1.500000e+01 */
    s16 = 0x1.2c00000000000p+7f; /* 0x2a338: vldr s16, [pc, #456] */
    s19 = (s17 * s1); /* 0x2a33c: vmul.f32 s19, s17, s1 */
    s18 = (s17 * s2); /* 0x2a340: vmul.f32 s18, s17, s2 */
    s17 = s3; /* 0x2a344: vmov.f32 s17, s3 */
    r3 = (uintptr_t)((uint8_t *)state + 52); /* 0x2a348: ldr r3, [pc, #0x1bc] */
    r5 = 0x0; z = (r5 == 0); n = ((int32_t)r5 < 0); /* 0x2a34a: movs r5, #0x0 */
    s17 = s17 + (s19 * s0); /* 0x2a34c: vmla.f32 s17, s19, s0 */
    s3 = s3 + (s18 * s0); /* 0x2a350: vmla.f32 s3, s18, s0 */
    r12 = (uintptr_t)((uint8_t *)state + 172); /* 0x2a354: ldr.w r12, [pc, #0x1b4] */
    r8 = *(AliasWord *)(r3 + (0)); /* 0x2a358: ldr.w r8, [r3] */
    s17 = (s16 + s17); /* 0x2a35c: vadd.f32 s17, s16, s17 */
    s16 = (s16 + s3); /* 0x2a360: vadd.f32 s16, s16, s3 */
    r11 = r12 + (((uint32_t)r8 << 2)); /* 0x2a364: add.w r11, r12, r8, lsl #2 */
    r8 = r8 + (0x1); /* 0x2a368: add.w r8, r8, #0x1 */
    s3 = from_bits((uint32_t)truncate_signed(s17)); /* 0x2a36c: vcvt.s32.f32 s3, s17 */
    *(float *)(r11 + (0)) = s6; /* 0x2a370: vstr s6, [r11] */
    flags_sub(r8, 0x1ae, &n, &z, &c, &v); /* 0x2a374: cmp.w r8, #0x1ae */
    *(AliasWord *)(r3 + (0)) = r8; /* 0x2a378: str.w r8, [r3] */
    r4 = to_bits(s3); /* 0x2a37c: vmov r4, s3 */
    s3 = from_bits(r4); /* 0x2a380: vmov s3, r4 */
    s3 = (float)(int32_t)to_bits(s3); /* 0x2a384: vcvt.f32.s32 s3, s3 */
    s3 = (s17 - s3); /* 0x2a388: vsub.f32 s3, s17, s3 */
    ; /* 0x2a38c: it ge */
    if (n == v) { *(AliasWord *)(r3 + (0)) = r5; } /* 0x2a38e: strge r5, [r3] */
    r8 = (uintptr_t)((uint8_t *)state + 60); /* 0x2a390: ldr.w r8, [pc, #0x17c] */
    r11 = *(AliasWord *)(r3 + (0)); /* 0x2a394: ldr.w r11, [r3] */
    flags_sub(r11, r4, &n, &z, &c, &v); r4 = r11 - (r4); /* 0x2a398: subs.w r4, r11, r4 */
    *(AliasWord *)(r8 + (0)) = r4; /* 0x2a39c: str.w r4, [r8] */
    ; /* 0x2a3a0: itt mi */
    if (n) { r4 = r4 + (0x1ae); } /* 0x2a3a2: addmi.w r4, r4, #0x1ae */
    if (n) { *(AliasWord *)(r8 + (0)) = r4; } /* 0x2a3a6: strmi.w r4, [r8] */
    r11 = r12 + (((uint32_t)r4 << 2)); /* 0x2a3aa: add.w r11, r12, r4, lsl #2 */
    flags_sub(r4, 0x1, &n, &z, &c, &v); r4 = r4 - (0x1); /* 0x2a3ae: subs r4, r4, #0x1 */
    s17 = *(float *)(r11 + (0)); /* 0x2a3b0: vldr s17, [r11] */
    *(AliasWord *)(r8 + (0)) = r4; /* 0x2a3b4: str.w r4, [r8] */
    ; /* 0x2a3b8: itt mi */
    if (n) { r4 = r4 + (0x1ae); } /* 0x2a3ba: addmi.w r4, r4, #0x1ae */
    if (n) { *(AliasWord *)(r8 + (0)) = r4; } /* 0x2a3be: strmi.w r4, [r8] */
    r12 = r12 + (((uint32_t)r4 << 2)); /* 0x2a3c2: add.w r12, r12, r4, lsl #2 */
    r4 = *(AliasWord *)(r3 + (0x4)); /* 0x2a3c6: ldr r4, [r3, #0x4] */
    s19 = (s24 - s3); /* 0x2a3c8: vsub.f32 s19, s24, s3 */
    s18 = *(float *)(r12 + (0)); /* 0x2a3cc: vldr s18, [r12] */
    r11 = r6 + (((uint32_t)r4 << 2)); /* 0x2a3d0: add.w r11, r6, r4, lsl #2 */
    flags_add(r4, 0x1, &n, &z, &c, &v); r4 = r4 + (0x1); /* 0x2a3d4: adds r4, r4, #0x1 */
    s3 = (s18 * s3); /* 0x2a3d6: vmul.f32 s3, s18, s3 */
    *(float *)(r11 + (0)) = s6; /* 0x2a3da: vstr s6, [r11] */
    flags_sub(r4, 0x1ae, &n, &z, &c, &v); /* 0x2a3de: cmp.w r4, #0x1ae */
    *(AliasWord *)(r3 + (0x4)) = r4; /* 0x2a3e2: str r4, [r3, #0x4] */
    s3 = s3 + (s17 * s19); /* 0x2a3e4: vmla.f32 s3, s17, s19 */
    s17 = from_bits((uint32_t)truncate_signed(s16)); /* 0x2a3e8: vcvt.s32.f32 s17, s16 */
    r12 = to_bits(s17); /* 0x2a3ec: vmov r12, s17 */
    s17 = from_bits(r12); /* 0x2a3f0: vmov s17, r12 */
    s17 = (float)(int32_t)to_bits(s17); /* 0x2a3f4: vcvt.f32.s32 s17, s17 */
    s16 = (s16 - s17); /* 0x2a3f8: vsub.f32 s16, s16, s17 */
    ; /* 0x2a3fc: it ge */
    if (n == v) { *(AliasWord *)(r3 + (0x4)) = r5; } /* 0x2a3fe: strge r5, [r3, #0x4] */
    r3 = *(AliasWord *)(r3 + (0x4)); /* 0x2a400: ldr r3, [r3, #0x4] */
    flags_sub(r3, r12, &n, &z, &c, &v); r3 = r3 - (r12); /* 0x2a402: subs.w r3, r3, r12 */
    *(AliasWord *)(r8 + (0x4)) = r3; /* 0x2a406: str.w r3, [r8, #0x4] */
    ; /* 0x2a40a: itt mi */
    if (n) { r3 = r3 + (0x1ae); } /* 0x2a40c: addmi.w r3, r3, #0x1ae */
    if (n) { *(AliasWord *)(r8 + (0x4)) = r3; } /* 0x2a410: strmi.w r3, [r8, #0x4] */
    r12 = r6 + (((uint32_t)r3 << 2)); /* 0x2a414: add.w r12, r6, r3, lsl #2 */
    flags_sub(r3, 0x1, &n, &z, &c, &v); r3 = r3 - (0x1); /* 0x2a418: subs r3, r3, #0x1 */
    s6 = *(float *)(r12 + (0)); /* 0x2a41a: vldr s6, [r12] */
    *(AliasWord *)(r8 + (0x4)) = r3; /* 0x2a41e: str.w r3, [r8, #0x4] */
    ; /* 0x2a422: itt mi */
    if (n) { r3 = r3 + (0x1ae); } /* 0x2a424: addmi.w r3, r3, #0x1ae */
    if (n) { *(AliasWord *)(r8 + (0x4)) = r3; } /* 0x2a428: strmi.w r3, [r8, #0x4] */
    r3 = r6 + (((uint32_t)r3 << 2)); /* 0x2a42c: add.w r3, r6, r3, lsl #2 */
    s18 = (s24 - s16); /* 0x2a430: vsub.f32 s18, s24, s16 */
    s17 = *(float *)(r3 + (0)); /* 0x2a434: vldr s17, [r3] */
    r3 = (uintptr_t)((uint8_t *)state + 3732); /* 0x2a438: ldr r3, [pc, #0xd8] */
    s16 = (s17 * s16); /* 0x2a43a: vmul.f32 s16, s17, s16 */
    *(float *)(r3 + (0)) = s3; /* 0x2a43e: vstr s3, [r3] */
    s20 = *(float *)(r3 + (4)); /* 0x2a442: vldr s20, [r3, #4] */
    s19 = *(float *)(r3 + (8)); /* 0x2a446: vldr s19, [r3, #8] */
    s16 = s16 + (s6 * s18); /* 0x2a44a: vmla.f32 s16, s6, s18 */
    s6 = (s3 * s15); /* 0x2a44e: vmul.f32 s6, s3, s15 */
    s17 = *(float *)(r3 + (12)); /* 0x2a452: vldr s17, [r3, #12] */
    r12 = r3 + (0x10); /* 0x2a456: add.w r12, r3, #0x10 */
    s6 = s6 + (s20 * s14); /* 0x2a45a: vmla.f32 s6, s20, s14 */
    s18 = *(float *)(r12 + (4)); /* 0x2a45e: vldr s18, [r12, #4] */
    s21 = *(float *)(r12 + (12)); /* 0x2a462: vldr s21, [r12, #12] */
    s6 = s6 + (s19 * s13); /* 0x2a466: vmla.f32 s6, s19, s13 */
    s6 = s6 + (s17 * s12); /* 0x2a46a: vmla.f32 s6, s17, s12 */
    s17 = *(float *)(r12 + (8)); /* 0x2a46e: vldr s17, [r12, #8] */
    s6 = s6 - (s18 * s11); /* 0x2a472: vmls.f32 s6, s18, s11 */
    s6 = s6 - (s17 * s10); /* 0x2a476: vmls.f32 s6, s17, s10 */
    s6 = s6 - (s21 * s9); /* 0x2a47a: vmls.f32 s6, s21, s9 */
    *(float *)(r12 + (0)) = s6; /* 0x2a47e: vstr s6, [r12] */
    *(float *)(r3 + (12)) = s19; /* 0x2a482: vstr s19, [r3, #12] */
    *(float *)(r3 + (8)) = s20; /* 0x2a486: vstr s20, [r3, #8] */
    *(float *)(r3 + (4)) = s3; /* 0x2a48a: vstr s3, [r3, #4] */
    *(float *)(r12 + (12)) = s17; /* 0x2a48e: vstr s17, [r12, #12] */
    flags_add(r3, 0x20, &n, &z, &c, &v); r3 = r3 + (0x20); /* 0x2a492: adds r3, #0x20 */
    *(float *)(r12 + (8)) = s18; /* 0x2a494: vstr s18, [r12, #8] */
    *(float *)(r12 + (4)) = s6; /* 0x2a498: vstr s6, [r12, #4] */
    *(float *)(r3 + (0)) = s16; /* 0x2a49c: vstr s16, [r3] */
    s3 = (s16 * s15); /* 0x2a4a0: vmul.f32 s3, s16, s15 */
    s15 = *(float *)(r3 + (4)); /* 0x2a4a4: vldr s15, [r3, #4] */
    s17 = *(float *)(r3 + (8)); /* 0x2a4a8: vldr s17, [r3, #8] */
    r12 = r3 + (0x10); /* 0x2a4ac: add.w r12, r3, #0x10 */
    s3 = s3 + (s15 * s14); /* 0x2a4b0: vmla.f32 s3, s15, s14 */
    s14 = *(float *)(r3 + (12)); /* 0x2a4b4: vldr s14, [r3, #12] */
    s3 = s3 + (s17 * s13); /* 0x2a4b8: vmla.f32 s3, s17, s13 */
    s13 = *(float *)(r12 + (4)); /* 0x2a4bc: vldr s13, [r12, #4] */
    s3 = s3 + (s14 * s12); /* 0x2a4c0: vmla.f32 s3, s14, s12 */
    s12 = *(float *)(r12 + (8)); /* 0x2a4c4: vldr s12, [r12, #8] */
    s3 = s3 - (s13 * s11); /* 0x2a4c8: vmls.f32 s3, s13, s11 */
    goto L2a518; /* 0x2a4cc: b 0x2a518 */
L2a518: s3 = s3 - (s12 * s10); /* 0x2a518: vmls.f32 s3, s12, s10 */
    s11 = *(float *)(r12 + (12)); /* 0x2a51c: vldr s11, [r12, #12] */
    s3 = s3 - (s11 * s9); /* 0x2a520: vmls.f32 s3, s11, s9 */
    *(float *)(r12 + (0)) = s3; /* 0x2a524: vstr s3, [r12] */
    *(float *)(r3 + (12)) = s17; /* 0x2a528: vstr s17, [r3, #12] */
    *(float *)(r3 + (8)) = s15; /* 0x2a52c: vstr s15, [r3, #8] */
    *(float *)(r3 + (4)) = s16; /* 0x2a530: vstr s16, [r3, #4] */
    r3 = (uintptr_t)((uint8_t *)state + 100); /* 0x2a534: ldr r3, [pc, #0x274] */
    *(float *)(r12 + (12)) = s12; /* 0x2a536: vstr s12, [r12, #12] */
    *(float *)(r12 + (8)) = s13; /* 0x2a53a: vstr s13, [r12, #8] */
    *(float *)(r12 + (4)) = s3; /* 0x2a53e: vstr s3, [r12, #4] */
    *(float *)(r3 + (0)) = s6; /* 0x2a542: vstr s6, [r3] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x2a546: subs r3, #0x8 */
    s11 = *(float *)(r3 + (0)); /* 0x2a548: vldr s11, [r3] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x2a54c: adds r3, #0x8 */
    s12 = *(float *)(r3 + (4)); /* 0x2a54e: vldr s12, [r3, #4] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x2a552: subs r3, #0x8 */
    s9 = (s6 * s11); /* 0x2a554: vmul.f32 s9, s6, s11 */
    s10 = *(float *)(r3 + (4)); /* 0x2a558: vldr s10, [r3, #4] */
    flags_add(r3, 0x10, &n, &z, &c, &v); r3 = r3 + (0x10); /* 0x2a55c: adds r3, #0x10 */
    s9 = s9 + (s12 * s10); /* 0x2a55e: vmla.f32 s9, s12, s10 */
    s13 = *(float *)(r3 + (4)); /* 0x2a562: vldr s13, [r3, #4] */
    flags_sub(r3, 0x48, &n, &z, &c, &v); r3 = r3 - (0x48); /* 0x2a566: subs r3, #0x48 */
    s12 = *(float *)(r3 + (0)); /* 0x2a568: vldr s12, [r3] */
    flags_add(r3, 0x48, &n, &z, &c, &v); r3 = r3 + (0x48); /* 0x2a56c: adds r3, #0x48 */
    s9 = s9 - (s13 * s12); /* 0x2a56e: vmls.f32 s9, s13, s12 */
    *(float *)(r3 + (0)) = s9; /* 0x2a572: vstr s9, [r3] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x2a576: subs r3, #0x8 */
    *(float *)(r3 + (4)) = s6; /* 0x2a578: vstr s6, [r3, #4] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x2a57c: adds r3, #0x8 */
    s6 = (s3 * s11); /* 0x2a57e: vmul.f32 s6, s3, s11 */
    *(float *)(r3 + (4)) = s9; /* 0x2a582: vstr s9, [r3, #4] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x2a586: adds r3, #0x8 */
    *(float *)(r3 + (0)) = s3; /* 0x2a588: vstr s3, [r3] */
    s11 = *(float *)(r3 + (4)); /* 0x2a58c: vldr s11, [r3, #4] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x2a590: adds r3, #0x8 */
    s6 = s6 + (s11 * s10); /* 0x2a592: vmla.f32 s6, s11, s10 */
    s10 = *(float *)(r3 + (4)); /* 0x2a596: vldr s10, [r3, #4] */
    s6 = s6 - (s10 * s12); /* 0x2a59a: vmls.f32 s6, s10, s12 */
    *(float *)(r3 + (0)) = s6; /* 0x2a59e: vstr s6, [r3] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x2a5a2: subs r3, #0x8 */
    *(float *)(r3 + (4)) = s3; /* 0x2a5a4: vstr s3, [r3, #4] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x2a5a8: adds r3, #0x8 */
    *(float *)(r3 + (4)) = s6; /* 0x2a5aa: vstr s6, [r3, #4] */
    flags_add(r3, 0x10, &n, &z, &c, &v); r3 = r3 + (0x10); /* 0x2a5ae: adds r3, #0x10 */
    *(float *)(r3 + (0)) = s3; /* 0x2a5b0: vstr s3, [r3] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x2a5b4: subs r3, #0x8 */
    s10 = *(float *)(r3 + (0)); /* 0x2a5b6: vldr s10, [r3] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x2a5ba: adds r3, #0x8 */
    s11 = *(float *)(r3 + (4)); /* 0x2a5bc: vldr s11, [r3, #4] */
    flags_sub(r3, 0x8, &n, &z, &c, &v); r3 = r3 - (0x8); /* 0x2a5c0: subs r3, #0x8 */
    s10 = (s3 * s10); /* 0x2a5c2: vmul.f32 s10, s3, s10 */
    s12 = *(float *)(r3 + (4)); /* 0x2a5c6: vldr s12, [r3, #4] */
    flags_add(r3, 0x10, &n, &z, &c, &v); r3 = r3 + (0x10); /* 0x2a5ca: adds r3, #0x10 */
    r12 = r3 - (0x6c); /* 0x2a5cc: sub.w r12, r3, #0x6c */
    s10 = s10 + (s11 * s12); /* 0x2a5d0: vmla.f32 s10, s11, s12 */
    s11 = *(float *)(r3 + (4)); /* 0x2a5d4: vldr s11, [r3, #4] */
    s12 = *(float *)(r12 + (0)); /* 0x2a5d8: vldr s12, [r12] */
    r12 = r3 - (0x8); /* 0x2a5dc: sub.w r12, r3, #0x8 */
    s10 = s10 - (s11 * s12); /* 0x2a5e0: vmls.f32 s10, s11, s12 */
    *(float *)(r3 + (0)) = s10; /* 0x2a5e4: vstr s10, [r3] */
    *(float *)(r12 + (4)) = s3; /* 0x2a5e8: vstr s3, [r12, #4] */
    *(float *)(r3 + (4)) = s10; /* 0x2a5ec: vstr s10, [r3, #4] */
    s3 = 0x1.3333340000000p+0f; /* 0x2a5f0: vldr s3, [pc, #444] */
    s9 = s9 + (s10 * s3); /* 0x2a5f4: vmla.f32 s9, s10, s3 */
    s11 = 0x1.3ae1480000000p+0f; /* 0x2a5f8: vldr s11, [pc, #440] */
    s10 = (s23 + s22); /* 0x2a5fc: vadd.f32 s10, s23, s22 */
    r3 = (uintptr_t)((uint8_t *)state + 3904); /* 0x2a600: ldr r3, [pc, #0x1b4] */
    r12 = r3 - (0x60); /* 0x2a602: sub.w r12, r3, #0x60 */
    s3 = s10; /* 0x2a606: vmov.f32 s3, s10 */
    r4 = r3 - (0x6c); /* 0x2a60a: sub.w r4, r3, #0x6c */
    s3 = s3 + (s9 * s11); /* 0x2a60e: vmla.f32 s3, s9, s11 */
    s9 = *(float *)(r3 + (0)); /* 0x2a612: vldr s9, [r3] */
    s9 = (s3 - s9); /* 0x2a616: vsub.f32 s9, s3, s9 */
    *(float *)(r12 + (0)) = s9; /* 0x2a61a: vstr s9, [r12] */
    s20 = *(float *)(r4 + (0)); /* 0x2a61e: vldr s20, [r4] */
    s11 = *(float *)(r12 + (4)); /* 0x2a622: vldr s11, [r12, #4] */
    s19 = *(float *)(r4 + (4)); /* 0x2a626: vldr s19, [r4, #4] */
    s3 = (s9 * s20); /* 0x2a62a: vmul.f32 s3, s9, s20 */
    s12 = *(float *)(r12 + (8)); /* 0x2a62e: vldr s12, [r12, #8] */
    s18 = *(float *)(r4 + (8)); /* 0x2a632: vldr s18, [r4, #8] */
    r4 = r3 - (0x54); /* 0x2a636: sub.w r4, r3, #0x54 */
    r5 = (uintptr_t)((uint8_t *)state + 164); /* 0x2a63a: ldr r5, [pc, #0x184] */
    s3 = s3 + (s11 * s19); /* 0x2a63c: vmla.f32 s3, s11, s19 */
    s3 = s3 + (s12 * s18); /* 0x2a640: vmla.f32 s3, s12, s18 */
    s12 = *(float *)(r4 + (4)); /* 0x2a644: vldr s12, [r4, #4] */
    r4 = (uintptr_t)((uint8_t *)state + 156); /* 0x2a648: ldr r4, [pc, #0x170] */
    s17 = *(float *)(r4 + (0)); /* 0x2a64a: vldr s17, [r4] */
    r4 = r3 - (0x54); /* 0x2a64e: sub.w r4, r3, #0x54 */
    s13 = *(float *)(r4 + (8)); /* 0x2a652: vldr s13, [r4, #8] */
    r4 = (uintptr_t)((uint8_t *)state + 156); /* 0x2a656: ldr r4, [pc, #0x164] */
    s3 = s3 - (s12 * s17); /* 0x2a658: vmls.f32 s3, s12, s17 */
    s16 = *(float *)(r4 + (4)); /* 0x2a65c: vldr s16, [r4, #4] */
    r4 = r3 - (0x54); /* 0x2a660: sub.w r4, r3, #0x54 */
    s3 = s3 - (s13 * s16); /* 0x2a664: vmls.f32 s3, s13, s16 */
    *(float *)(r4 + (0)) = s3; /* 0x2a668: vstr s3, [r4] */
    *(float *)(r12 + (8)) = s11; /* 0x2a66c: vstr s11, [r12, #8] */
    *(float *)(r12 + (4)) = s9; /* 0x2a670: vstr s9, [r12, #4] */
    r12 = r3 - (0x54); /* 0x2a674: sub.w r12, r3, #0x54 */
    r4 = r3 - (0x30); /* 0x2a678: sub.w r4, r3, #0x30 */
    *(float *)(r12 + (8)) = s12; /* 0x2a67c: vstr s12, [r12, #8] */
    *(float *)(r12 + (4)) = s3; /* 0x2a680: vstr s3, [r12, #4] */
    r12 = r3 - (0x24); /* 0x2a684: sub.w r12, r3, #0x24 */
    *(float *)(r12 + (0)) = s3; /* 0x2a688: vstr s3, [r12] */
    s15 = *(float *)(r4 + (0)); /* 0x2a68c: vldr s15, [r4] */
    s22 = *(float *)(r12 + (4)); /* 0x2a690: vldr s22, [r12, #4] */
    s14 = *(float *)(r4 + (4)); /* 0x2a694: vldr s14, [r4, #4] */
    s9 = (s3 * s15); /* 0x2a698: vmul.f32 s9, s3, s15 */
    s11 = *(float *)(r12 + (8)); /* 0x2a69c: vldr s11, [r12, #8] */
    s13 = *(float *)(r4 + (8)); /* 0x2a6a0: vldr s13, [r4, #8] */
    r4 = r3 - (0x18); /* 0x2a6a4: sub.w r4, r3, #0x18 */
    s9 = s9 + (s22 * s14); /* 0x2a6a8: vmla.f32 s9, s22, s14 */
    s21 = *(float *)(r4 + (4)); /* 0x2a6ac: vldr s21, [r4, #4] */
    s12 = *(float *)(r5 + (0)); /* 0x2a6b0: vldr s12, [r5] */
    s23 = *(float *)(r4 + (8)); /* 0x2a6b4: vldr s23, [r4, #8] */
    s9 = s9 + (s11 * s13); /* 0x2a6b8: vmla.f32 s9, s11, s13 */
    s11 = *(float *)(r5 + (4)); /* 0x2a6bc: vldr s11, [r5, #4] */
    s9 = s9 - (s21 * s12); /* 0x2a6c0: vmls.f32 s9, s21, s12 */
    s9 = s9 - (s23 * s11); /* 0x2a6c4: vmls.f32 s9, s23, s11 */
    *(float *)(r4 + (0)) = s9; /* 0x2a6c8: vstr s9, [r4] */
    *(float *)(r12 + (8)) = s22; /* 0x2a6cc: vstr s22, [r12, #8] */
    *(float *)(r12 + (4)) = s3; /* 0x2a6d0: vstr s3, [r12, #4] */
    *(float *)(r4 + (8)) = s21; /* 0x2a6d4: vstr s21, [r4, #8] */
    s21 = 0x1.3ae1480000000p+0f; /* 0x2a6d8: vldr s21, [pc, #216] */
    *(float *)(r4 + (4)) = s9; /* 0x2a6dc: vstr s9, [r4, #4] */
    r4 = r3 - (0x48); /* 0x2a6e0: sub.w r4, r3, #0x48 */
    s10 = s10 + (s6 * s21); /* 0x2a6e4: vmla.f32 s10, s6, s21 */
    r12 = r3 - (0x3c); /* 0x2a6e8: sub.w r12, r3, #0x3c */
    s9 = (s10 - s9); /* 0x2a6ec: vsub.f32 s9, s10, s9 */
    *(float *)(r4 + (0)) = s9; /* 0x2a6f0: vstr s9, [r4] */
    s6 = (s9 * s20); /* 0x2a6f4: vmul.f32 s6, s9, s20 */
    s20 = *(float *)(r4 + (4)); /* 0x2a6f8: vldr s20, [r4, #4] */
    s10 = *(float *)(r4 + (8)); /* 0x2a6fc: vldr s10, [r4, #8] */
    s6 = s6 + (s20 * s19); /* 0x2a700: vmla.f32 s6, s20, s19 */
    s6 = s6 + (s10 * s18); /* 0x2a704: vmla.f32 s6, s10, s18 */
    s10 = *(float *)(r12 + (4)); /* 0x2a708: vldr s10, [r12, #4] */
    s6 = s6 - (s10 * s17); /* 0x2a70c: vmls.f32 s6, s10, s17 */
    s17 = *(float *)(r12 + (8)); /* 0x2a710: vldr s17, [r12, #8] */
    s6 = s6 - (s17 * s16); /* 0x2a714: vmls.f32 s6, s17, s16 */
    *(float *)(r12 + (0)) = s6; /* 0x2a718: vstr s6, [r12] */
    *(float *)(r4 + (8)) = s20; /* 0x2a71c: vstr s20, [r4, #8] */
    *(float *)(r4 + (4)) = s9; /* 0x2a720: vstr s9, [r4, #4] */
    *(float *)(r12 + (8)) = s10; /* 0x2a724: vstr s10, [r12, #8] */
    r4 = r3 - (0xc); /* 0x2a728: sub.w r4, r3, #0xc */
    *(float *)(r12 + (4)) = s6; /* 0x2a72c: vstr s6, [r12, #4] */
    *(float *)(r4 + (0)) = s6; /* 0x2a730: vstr s6, [r4] */
    s9 = (s6 * s15); /* 0x2a734: vmul.f32 s9, s6, s15 */
    s15 = *(float *)(r4 + (4)); /* 0x2a738: vldr s15, [r4, #4] */
    s10 = *(float *)(r4 + (8)); /* 0x2a73c: vldr s10, [r4, #8] */
    s9 = s9 + (s15 * s14); /* 0x2a740: vmla.f32 s9, s15, s14 */
    s9 = s9 + (s10 * s13); /* 0x2a744: vmla.f32 s9, s10, s13 */
    s10 = *(float *)(r3 + (4)); /* 0x2a748: vldr s10, [r3, #4] */
    s9 = s9 - (s10 * s12); /* 0x2a74c: vmls.f32 s9, s10, s12 */
    s12 = *(float *)(r3 + (8)); /* 0x2a750: vldr s12, [r3, #8] */
    s9 = s9 - (s12 * s11); /* 0x2a754: vmls.f32 s9, s12, s11 */
    *(float *)(r3 + (0)) = s9; /* 0x2a758: vstr s9, [r3] */
    *(float *)(r4 + (8)) = s15; /* 0x2a75c: vstr s15, [r4, #8] */
    *(float *)(r4 + (4)) = s6; /* 0x2a760: vstr s6, [r4, #4] */
    *(float *)(r3 + (8)) = s10; /* 0x2a764: vstr s10, [r3, #8] */
    *(float *)(r3 + (4)) = s9; /* 0x2a768: vstr s9, [r3, #4] */
    *(float *)(r7 + (0)) = s3; /* 0x2a76c: vstr s3, [r7] */
    s3 = *(float *)(r12 + (0)); /* 0x2a770: vldr s3, [r12] */
    s6 = 0x1.4ccccc0000000p+0f; /* 0x2a774: vldr s6, [pc, #76] */
    s3 = (s3 * s6); /* 0x2a778: vmul.f32 s3, s3, s6 */
    *(float *)(r7 + (4)) = s3; /* 0x2a77c: vstr s3, [r7, #4] */
L2a780: flags_add(r2, 0x2, &n, &z, &c, &v); r2 = r2 + (0x2); /* 0x2a780: adds r2, r2, #0x2 */
    flags_sub(r2, r1, &n, &z, &c, &v); /* 0x2a782: cmp r2, r1 */
    if (n != v) { goto L2a13c; } /* 0x2a784: blt.w 0x2a13c */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x2a788: ldr r0, [pc, #0x3c] */
    *(float *)(r0 + (12)) = s5; /* 0x2a78a: vstr s5, [r0, #12] */
    *(float *)(r0 + (20)) = s2; /* 0x2a78e: vstr s2, [r0, #20] */
    *(float *)(r0 + (8)) = s4; /* 0x2a792: vstr s4, [r0, #8] */
    *(float *)(r0 + (16)) = s1; /* 0x2a796: vstr s1, [r0, #16] */
    *(float *)(r0 + (4)) = s8; /* 0x2a79a: vstr s8, [r0, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x2a79e: vstr s0, [r0] */
    ; /* 0x2a7a2: vpop {d8, d9, d10, d11, d12, d13, d14} */
    return; /* 0x2a7a6: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
