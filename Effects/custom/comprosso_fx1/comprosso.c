/* C transcription of Comprosso. Stock FX1 SHA-256: 83b826f4774d88978f38245946750ce86eefa115252a25c3e22c75e12a2bc3f5 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[32];

#include "log10.h"
static const float knob_curve[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.4f8b580000000p-17f,
    0x1.4f8b580000000p-17f, 0x1.4f8b580000000p-17f, 0x1.4f8b580000000p-16f, 0x1.f751040000000p-16f,
    0x1.f751040000000p-16f, 0x1.4f8b580000000p-15f, 0x1.a36e2e0000000p-15f, 0x1.f751040000000p-15f,
    0x1.2599ee0000000p-14f, 0x1.797cc40000000p-14f, 0x1.a36e2e0000000p-14f, 0x1.f751040000000p-14f,
    0x1.2599ee0000000p-13f, 0x1.4f8b580000000p-13f, 0x1.8e757a0000000p-13f, 0x1.b866e40000000p-13f,
    0x1.f751040000000p-13f, 0x1.2599ee0000000p-12f, 0x1.450efe0000000p-12f, 0x1.6f00680000000p-12f,
    0x1.98f1d40000000p-12f, 0x1.cd5f9a0000000p-12f, 0x1.00e6b00000000p-11f, 0x1.1b1d920000000p-11f,
    0x1.3a92a40000000p-11f, 0x1.5a07b40000000p-11f, 0x1.7ebaf20000000p-11f, 0x1.a36e2e0000000p-11f,
    0x1.cd5f9a0000000p-11f, 0x1.f751040000000p-11f, 0x1.13404e0000000p-10f, 0x1.2d77320000000p-10f,
    0x1.47ae140000000p-10f, 0x1.64840e0000000p-10f, 0x1.815a080000000p-10f, 0x1.a36e2e0000000p-10f,
    0x1.c2e33e0000000p-10f, 0x1.e7967c0000000p-10f, 0x1.0774680000000p-9f, 0x1.1b1d920000000p-9f,
    0x1.3016480000000p-9f, 0x1.465e8a0000000p-9f, 0x1.5df6560000000p-9f, 0x1.76ddac0000000p-9f,
    0x1.9114900000000p-9f, 0x1.ac9afe0000000p-9f, 0x1.c970f80000000p-9f, 0x1.e7967c0000000p-9f,
    0x1.0385c60000000p-8f, 0x1.148fda0000000p-8f, 0x1.2599ee0000000p-8f, 0x1.37f38c0000000p-8f,
    0x1.4af4f00000000p-8f, 0x1.5f45e00000000p-8f, 0x1.7396d00000000p-8f, 0x1.89374c0000000p-8f,
    0x1.a027520000000p-8f, 0x1.b7bf1e0000000p-8f, 0x1.d0a6760000000p-8f, 0x1.ea35940000000p-8f,
    0x1.028a1e0000000p-7f, 0x1.104d560000000p-7f, 0x1.1eb8520000000p-7f, 0x1.2dcb140000000p-7f,
    0x1.3d31ba0000000p-7f, 0x1.4d94080000000p-7f, 0x1.5e4a380000000p-7f, 0x1.6fa82e0000000p-7f,
    0x1.81adea0000000p-7f, 0x1.945b6c0000000p-7f, 0x1.a7b0b40000000p-7f, 0x1.bbadc00000000p-7f,
    0x1.d0a6760000000p-7f, 0x1.e5f30e0000000p-7f, 0x1.fc3b500000000p-7f, 0x1.0995aa0000000p-6f,
    0x1.158b820000000p-6f, 0x1.21d53c0000000p-6f, 0x1.2e72da0000000p-6f, 0x1.3b8e4c0000000p-6f,
    0x1.48fda00000000p-6f, 0x1.56eac80000000p-6f, 0x1.6555c60000000p-6f, 0x1.7414a40000000p-6f,
    0x1.837b4a0000000p-6f, 0x1.9335d20000000p-6f, 0x1.a36e2e0000000p-6f, 0x1.b3fa6e0000000p-6f,
    0x1.c52e720000000p-6f, 0x1.d6e04c0000000p-6f, 0x1.e90ffa0000000p-6f, 0x1.fbe76c0000000p-6f,
    0x1.0789620000000p-5f, 0x1.1172f00000000p-5f, 0x1.1b9b660000000p-5f, 0x1.2617c20000000p-5f,
    0x1.30d3060000000p-5f, 0x1.3be22e0000000p-5f, 0x1.4730400000000p-5f, 0x1.52d2340000000p-5f,
    0x1.5ec80c0000000p-5f, 0x1.6afcce0000000p-5f, 0x1.779a6c0000000p-5f, 0x1.8476f20000000p-5f,
    0x1.91bc560000000p-5f, 0x1.9f40a20000000p-5f, 0x1.ad2dcc0000000p-5f, 0x1.bb6ed60000000p-5f,
    0x1.ca03c40000000p-5f, 0x1.d9018e0000000p-5f, 0x1.e8533c0000000p-5f, 0x1.f7f8ca0000000p-5f,
    0x1.04039a0000000p-4f, 0x1.0c3f3e0000000p-4f, 0x1.14a4d20000000p-4f, 0x1.1d49520000000p-4f,
    0x1.2617c20000000p-4f, 0x1.2f1aa00000000p-4f, 0x1.3851ec0000000p-4f, 0x1.41bda60000000p-4f,
    0x1.4b5dcc0000000p-4f, 0x1.553cde0000000p-4f, 0x1.5f505e0000000p-4f, 0x1.69984a0000000p-4f,
    0x1.741f220000000p-4f, 0x1.7eda660000000p-4f, 0x1.89d4960000000p-4f, 0x1.950dae0000000p-4f,
    0x1.a085b20000000p-4f, 0x1.ac32220000000p-4f, 0x1.b827fa0000000p-4f, 0x1.c452400000000p-4f,
    0x1.d0c5ec0000000p-4f, 0x1.dd6e040000000p-4f, 0x1.ea6a020000000p-4f, 0x1.f79a6c0000000p-4f,
    0x1.028a1e0000000p-3f, 0x1.096bba0000000p-3f, 0x1.106cca0000000p-3f, 0x1.17928e0000000p-3f,
    0x1.1ed7c60000000p-3f, 0x1.2646f20000000p-3f, 0x1.2dd5900000000p-3f, 0x1.358e220000000p-3f,
    0x1.3d6b660000000p-3f, 0x1.456d5c0000000p-3f, 0x1.4d99460000000p-3f, 0x1.55e9e20000000p-3f,
    0x1.5e5f300000000p-3f, 0x1.66fe720000000p-3f, 0x1.6fc7a40000000p-3f, 0x1.78bac80000000p-3f,
    0x1.81d29e0000000p-3f, 0x1.8b19a40000000p-3f, 0x1.948a9c0000000p-3f, 0x1.9e20460000000p-3f,
    0x1.a7ea600000000p-3f, 0x1.b1d92c0000000p-3f, 0x1.bbf7280000000p-3f, 0x1.c644520000000p-3f,
    0x1.d0bb6e0000000p-3f, 0x1.db66fa0000000p-3f, 0x1.e63c740000000p-3f, 0x1.f141200000000p-3f,
    0x1.fc74fc0000000p-3f, 0x1.03ec020000000p-2f, 0x1.09b7c00000000p-2f, 0x1.0f9b140000000p-2f,
    0x1.1595fe0000000p-2f, 0x1.1bab220000000p-2f, 0x1.21da7c0000000p-2f, 0x1.28240c0000000p-2f,
    0x1.2e87d20000000p-2f, 0x1.3503320000000p-2f, 0x1.3b9b660000000p-2f, 0x1.424dd20000000p-2f,
    0x1.491a760000000p-2f, 0x1.5003ee0000000p-2f, 0x1.570a3e0000000p-2f, 0x1.5e2ac40000000p-2f,
    0x1.65681e0000000p-2f, 0x1.6cbfb20000000p-2f, 0x1.7436b80000000p-2f, 0x1.7bca960000000p-2f,
    0x1.837b4a0000000p-2f, 0x1.8b4b720000000p-2f, 0x1.9338720000000p-2f, 0x1.9b42460000000p-2f,
    0x1.a36e2e0000000p-2f, 0x1.abb6ee0000000p-2f, 0x1.b41f220000000p-2f, 0x1.bca6ca0000000p-2f,
    0x1.c54de80000000p-2f, 0x1.ce147a0000000p-2f, 0x1.d6fd220000000p-2f, 0x1.e007de0000000p-2f,
    0x1.e9320e0000000p-2f, 0x1.f27bb20000000p-2f, 0x1.fbea0c0000000p-2f, 0x1.02bd3c0000000p-1f,
    0x1.07952e0000000p-1f, 0x1.0c7f780000000p-1f, 0x1.117c1c0000000p-1f, 0x1.1689ca0000000p-1f,
    0x1.1ba8820000000p-1f, 0x1.20d9940000000p-1f, 0x1.261d000000000p-1f, 0x1.2b72c60000000p-1f,
    0x1.30dc340000000p-1f, 0x1.3656ac0000000p-1f, 0x1.3be4ce0000000p-1f, 0x1.4185480000000p-1f,
    0x1.47396e0000000p-1f, 0x1.4d013a0000000p-1f, 0x1.52db620000000p-1f, 0x1.58ca820000000p-1f,
    0x1.5ecbfc0000000p-1f, 0x1.64e26e0000000p-1f, 0x1.6b0dd80000000p-1f, 0x1.714cec0000000p-1f,
    0x1.779faa0000000p-1f, 0x1.7e08ae0000000p-1f, 0x1.84855e0000000p-1f, 0x1.8b17040000000p-1f,
    0x1.91bef40000000p-1f, 0x1.987bdc0000000p-1f, 0x1.9f4dbe0000000p-1f, 0x1.a635e80000000p-1f,
    0x1.ad34580000000p-1f, 0x1.b449120000000p-1f, 0x1.bb74140000000p-1f, 0x1.c2b55e0000000p-1f,
    0x1.ca0cf20000000p-1f, 0x1.d17c1c0000000p-1f, 0x1.d9018e0000000p-1f, 0x1.e09e980000000p-1f,
    0x1.e8533c0000000p-1f, 0x1.f01f760000000p-1f, 0x1.f803460000000p-1f, 0x1.0000000000000p+0f,
    0x1.0101020000000p-8f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s16 = 0, s17 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x243b8: push {r4, lr} */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x243ba: ldr.w r12, [pc, #0x104] */
    r2 = 0x0; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x243be: movs r2, #0x0 */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x243c0: ldr r4, [pc, #0xe8] */
    r1 = (uintptr_t)((uint8_t *)state + 52); /* 0x243c2: ldr r1, [pc, #0xf0] */
    s1 = 0x0.0p+0f; /* 0x243c4: vldr s1, [pc, #232] */
    s2 = 0x1.89374c0000000p-9f; /* 0x243c8: vldr s2, [pc, #236] */
    s3 = 0x1.eb851e0000000p-3f; /* 0x243cc: vldr s3, [pc, #236] */
    ; /* 0x243d0: vpush {d8} */
    r3 = *(uint16_t *)(r0 + (0)); /* 0x243d4: ldrh r3, [r0] */
    s17 = 0x1.5888000000000p+15f; /* 0x243d6: vldr s17, [pc, #240] */
    s16 = -0x1.193dda0000000p+1f; /* 0x243da: vldr s16, [pc, #240] */
    r3 = r12 + (((uint32_t)r3 << 2)); /* 0x243de: add.w r3, r12, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x243e2: vldr s0, [r3] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x243e6: ldr r3, [pc, #0xdc] */
    *(float *)(r4 + (24)) = s0; /* 0x243e8: vstr s0, [r4, #24] */
    r0 = *(uint16_t *)(r0 + (0x2)); /* 0x243ec: ldrh r0, [r0, #0x2] */
    s4 = *(float *)(r3 + (0)); /* 0x243ee: vldr s4, [r3] */
    s0 = from_bits(r0); /* 0x243f2: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x243f6: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s4); /* 0x243fa: vmul.f32 s0, s0, s4 */
    *(float *)(r4 + (32)) = s0; /* 0x243fe: vstr s0, [r4, #32] */
    *(float *)(r4 + (16)) = s1; /* 0x24402: vstr s1, [r4, #16] */
    *(AliasWord *)(r1 + (0xc)) = r2; /* 0x24406: str r2, [r1, #0xc] */
    *(AliasWord *)(r1 + (0x10)) = r2; /* 0x24408: str r2, [r1, #0x10] */
    *(AliasWord *)(r1 + (0x14)) = r2; /* 0x2440a: str r2, [r1, #0x14] */
    *(AliasWord *)(r1 + (0x18)) = r2; /* 0x2440c: str r2, [r1, #0x18] */
    *(AliasWord *)(r1 + (0x1c)) = r2; /* 0x2440e: str r2, [r1, #0x1c] */
    *(AliasWord *)(r1 + (0x20)) = r2; /* 0x24410: str r2, [r1, #0x20] */
    *(AliasWord *)(r1 + (0x30)) = r2; /* 0x24412: str r2, [r1, #0x30] */
    *(AliasWord *)(r1 + (0x34)) = r2; /* 0x24414: str r2, [r1, #0x34] */
    *(AliasWord *)(r1 + (0x38)) = r2; /* 0x24416: str r2, [r1, #0x38] */
    *(AliasWord *)(r1 + (0x3c)) = r2; /* 0x24418: str r2, [r1, #0x3c] */
    *(AliasWord *)(r1 + (0x40)) = r2; /* 0x2441a: str r2, [r1, #0x40] */
    *(AliasWord *)(r1 + (0x44)) = r2; /* 0x2441c: str r2, [r1, #0x44] */
    *(float *)(r4 + (0)) = s2; /* 0x2441e: vstr s2, [r4] */
    *(float *)(r4 + (8)) = s3; /* 0x24422: vstr s3, [r4, #8] */
    s0 = -0x1.1019c80000000p-6f; /* 0x24426: vldr s0, [pc, #168] */
    s0 = stock_drive_exp(s0); /* 0x2442a: bl 0x2399c */
    *(float *)(r4 + (4)) = s0; /* 0x2442e: vstr s0, [r4, #4] */
    s0 = *(float *)(r4 + (8)); /* 0x24432: vldr s0, [r4, #8] */
    s1 = (s0 * s17); /* 0x24436: vmul.f32 s1, s0, s17 */
    s0 = (s16 / s1); /* 0x2443a: vdiv.f32 s0, s16, s1 */
    s0 = stock_drive_exp(s0); /* 0x2443e: bl 0x2399c */
    r0 = (uintptr_t)((uint8_t *)state + 52); /* 0x24442: ldr r0, [pc, #0x70] */
    r2 = r4 + (0x24); /* 0x24444: add.w r2, r4, #0x24 */
    s1 = 0x1.3c6a0a0000000p-1f; /* 0x24448: vldr s1, [pc, #136] */
    s2 = -0x1.24d2000000000p+0f; /* 0x2444c: vldr s2, [pc, #136] */
    *(float *)(r4 + (12)) = s0; /* 0x24450: vstr s0, [r4, #12] */
    s3 = 0x1.0d3c360000000p-1f; /* 0x24454: vldr s3, [pc, #132] */
    *(float *)(r0 + (0)) = s1; /* 0x24458: vstr s1, [r0] */
    s4 = -0x1.d8259c0000000p+0f; /* 0x2445c: vldr s4, [pc, #128] */
    *(float *)(r0 + (4)) = s2; /* 0x24460: vstr s2, [r0, #4] */
    s5 = 0x1.b0723a0000000p-1f; /* 0x24464: vldr s5, [pc, #124] */
    *(float *)(r0 + (8)) = s3; /* 0x24468: vstr s3, [r0, #8] */
    s6 = 0x1.24d2000000000p+0f; /* 0x2446c: vldr s6, [pc, #120] */
    *(float *)(r2 + (0)) = s4; /* 0x24470: vstr s4, [r2] */
    r1 = r0 + (0x24); /* 0x24474: add.w r1, r0, #0x24 */
    s7 = 0x1.7a293a0000000p-2f; /* 0x24478: vldr s7, [pc, #112] */
    *(float *)(r2 + (4)) = s5; /* 0x2447c: vstr s5, [r2, #4] */
    s8 = 0x1.1fad440000000p-7f; /* 0x24480: vldr s8, [pc, #108] */
    *(float *)(r1 + (0)) = s6; /* 0x24484: vstr s6, [r1] */
    s9 = 0x1.10921e0000000p-7f; /* 0x24488: vldr s9, [pc, #104] */
    *(float *)(r1 + (4)) = s7; /* 0x2448c: vstr s7, [r1, #4] */
    r3 = r2 + (0x8); /* 0x24490: add.w r3, r2, #0x8 */
    s10 = 0x1.48d55c0000000p-17f; /* 0x24494: vldr s10, [pc, #96] */
    *(float *)(r1 + (8)) = s8; /* 0x24498: vstr s8, [r1, #8] */
    *(float *)(r3 + (0)) = s9; /* 0x2449c: vstr s9, [r3] */
    *(float *)(r3 + (4)) = s10; /* 0x244a0: vstr s10, [r3, #4] */
    ; /* 0x244a4: vpop {d8} */
    return; /* 0x244a8: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x244fc: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r10 = r0; /* 0x24500: mov r10, r0 */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x24502: ldr r4, [pc, #0x280] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r9 = r1 - (0x0); /* 0x24504: subs.w r9, r1, #0x0 */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x24508: ldr r1, [pc, #0x27c] */
    r7 = 0x0; /* 0x2450a: mov.w r7, #0x0 */
    ; /* 0x2450e: vpush {d8, d9, d10, d11, d12} */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x24512: ldrh r0, [r2] */
    r11 = (uintptr_t)on;
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x24518: add.w r0, r1, r0, lsl #2 */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x2451c: ldr r1, [pc, #0x26c] */
    s0 = *(float *)(r0 + (0)); /* 0x2451e: vldr s0, [r0] */
    *(float *)(r4 + (20)) = s0; /* 0x24522: vstr s0, [r4, #20] */
    r0 = *(uint16_t *)(r2 + (0x2)); /* 0x24526: ldrh r0, [r2, #0x2] */
    s1 = *(float *)(r1 + (0)); /* 0x24528: vldr s1, [r1] */
    s0 = from_bits(r0); /* 0x2452c: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x24530: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x24534: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (28)) = s0; /* 0x24538: vstr s0, [r4, #28] */
    ; /* 0x2453c: itt le */
    ; /* 0x2453e: vpople {d8, d9, d10, d11, d12} */
    if (z || n != v) { return; } /* 0x24542: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s18 = 0x1.a36e2e0000000p-14f; /* 0x24546: vldr s18, [pc, #584] */
    s23 = 0x1.8400000000000p+6f; /* 0x2454a: vldr s23, [pc, #584] */
    s22 = 3.000000e+00f; /* 0x2454e: vmov.f32 s22, #3.000000e+00 */
    s17 = -1.000000e+01f; /* 0x24552: vmov.f32 s17, #-1.000000e+01 */
    s20 = 0x1.9000000000000p+6f; /* 0x24556: vldr s20, [pc, #576] */
    r5 = (uintptr_t)((uint8_t *)state + 64); /* 0x2455a: ldr r5, [pc, #0x240] */
    s21 = 2.000000e+01f; /* 0x2455c: vmov.f32 s21, #2.000000e+01 */
    s19 = 1.000000e+00f; /* 0x24560: vmov.f32 s19, #1.000000e+00 */
    s24 = 1.000000e+01f; /* 0x24564: vmov.f32 s24, #1.000000e+01 */
    r6 = r5 + (0xc); /* 0x24568: add.w r6, r5, #0xc */
L2456c: s0 = *(float *)(r4 + (24)); /* 0x2456c: vldr s0, [r4, #24] */
    s1 = *(float *)(r4 + (20)); /* 0x24570: vldr s1, [r4, #20] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24574: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24578: vmrs APSR_nzcv, fpscr */
    if (z) { goto L245a6; } /* 0x2457c: beq 0x245a6 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x2457e: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24582: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24598; } /* 0x24586: ble 0x24598 */
    s0 = (s0 + s18); /* 0x24588: vadd.f32 s0, s0, s18 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x2458c: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24590: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L245aa; } /* 0x24594: ble 0x245aa */
    goto L245a6; /* 0x24596: b 0x245a6 */
L24598: s0 = (s0 - s18); /* 0x24598: vsub.f32 s0, s0, s18 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x2459c: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x245a0: vmrs APSR_nzcv, fpscr */
    if (c) { goto L245aa; } /* 0x245a4: bhs 0x245aa */
L245a6: s0 = s1; /* 0x245a6: vmov.f32 s0, s1 */
L245aa: *(float *)(r4 + (24)) = s0; /* 0x245aa: vstr s0, [r4, #24] */
    s1 = *(float *)(r4 + (32)); /* 0x245ae: vldr s1, [r4, #32] */
    s2 = *(float *)(r4 + (28)); /* 0x245b2: vldr s2, [r4, #28] */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x245b6: vcmp.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x245ba: vmrs APSR_nzcv, fpscr */
    if (z) { goto L245e8; } /* 0x245be: beq 0x245e8 */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x245c0: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x245c4: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L245da; } /* 0x245c8: ble 0x245da */
    s1 = (s1 + s18); /* 0x245ca: vadd.f32 s1, s1, s18 */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x245ce: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x245d2: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L245ec; } /* 0x245d6: ble 0x245ec */
    goto L245e8; /* 0x245d8: b 0x245e8 */
L245da: s1 = (s1 - s18); /* 0x245da: vsub.f32 s1, s1, s18 */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x245de: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x245e2: vmrs APSR_nzcv, fpscr */
    if (c) { goto L245ec; } /* 0x245e6: bhs 0x245ec */
L245e8: s1 = s2; /* 0x245e8: vmov.f32 s1, s2 */
L245ec: *(float *)(r4 + (32)) = s1; /* 0x245ec: vstr s1, [r4, #32] */
    r0 = *(uint8_t *)(r11 + (0)); /* 0x245f0: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x245f4: cmp r0, #0x0 */
    if (z) { goto L246f2; } /* 0x245f6: beq 0x246f2 */
    s1 = s22; /* 0x245f8: vmov.f32 s1, s22 */
    r8 = r10 + (((uint32_t)r7 << 2)); /* 0x245fc: add.w r8, r10, r7, lsl #2 */
    s1 = s1 + (s0 * s23); /* 0x24600: vmla.f32 s1, s0, s23 */
    s25 = *(float *)(r8 + (0)); /* 0x24604: vldr s25, [r8] */
    s0 = (s1 * s25); /* 0x24608: vmul.f32 s0, s1, s25 */
    s0 = __builtin_fabsf(s0); /* 0x2460c: vabs.f32 s0, s0 */
    s0 = compressor_log10(s0); /* 0x24610: bl 0x23b84 */
    s0 = (s0 * s21); /* 0x24614: vmul.f32 s0, s0, s21 */
    fn = (s0 < s17); fz = (s0 == s17); fv = (s0 != s0 || s17 != s17); fc = !fn; /* 0x24618: vcmpe.f32 s0, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2461c: vmrs APSR_nzcv, fpscr */
    ; /* 0x24620: it lo */
    if (!c) { s1 = s0; } /* 0x24622: vmovlo.f32 s1, s0 */
    if (!c) { goto L24640; } /* 0x24626: blo 0x24640 */
    s1 = s17; /* 0x24628: vmov.f32 s1, s17 */
    s2 = (s0 - s1); /* 0x2462c: vsub.f32 s2, s0, s1 */
    s1 = s20; /* 0x24630: vmov.f32 s1, s20 */
    s3 = (s2 / s1); /* 0x24634: vdiv.f32 s3, s2, s1 */
    s1 = s17; /* 0x24638: vmov.f32 s1, s17 */
    s1 = (s3 + s1); /* 0x2463c: vadd.f32 s1, s3, s1 */
L24640: s0 = (s1 - s0); /* 0x24640: vsub.f32 s0, s1, s0 */
    s1 = *(float *)(r4 + (16)); /* 0x24644: vldr s1, [r4, #16] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24648: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2464c: vmrs APSR_nzcv, fpscr */
    if (c && !z) { goto L24664; } /* 0x24650: bhi 0x24664 */
    s2 = *(float *)(r4 + (4)); /* 0x24652: vldr s2, [r4, #4] */
    s16 = (s2 * s1); /* 0x24656: vmul.f32 s16, s2, s1 */
    s1 = (s19 - s2); /* 0x2465a: vsub.f32 s1, s19, s2 */
    s16 = s16 + (s1 * s0); /* 0x2465e: vmla.f32 s16, s1, s0 */
    goto L2467e; /* 0x24662: b 0x2467e */
L24664: fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24664: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24668: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L2467e; } /* 0x2466c: ble 0x2467e */
    s2 = *(float *)(r4 + (12)); /* 0x2466e: vldr s2, [r4, #12] */
    s16 = (s2 * s1); /* 0x24672: vmul.f32 s16, s2, s1 */
    s1 = (s19 - s2); /* 0x24676: vsub.f32 s1, s19, s2 */
    s16 = s16 + (s1 * s0); /* 0x2467a: vmla.f32 s16, s1, s0 */
L2467e: s0 = 1.000000e+01f; /* 0x2467e: vmov.f32 s0, #1.000000e+01 */
    *(float *)(r4 + (16)) = s16; /* 0x24682: vstr s16, [r4, #16] */
    s1 = (s16 / s21); /* 0x24686: vdiv.f32 s1, s16, s21 */
    s0 = stock_gain_pow10(s1); /* 0x2468a: bl 0x23d04 */
    s1 = (s25 * s0); /* 0x2468e: vmul.f32 s1, s25, s0 */
    r2 = (uintptr_t)((uint8_t *)state + 52); /* 0x24692: ldr r2, [pc, #0x10c] */
    r12 = (uintptr_t)((uint8_t *)state + 36); /* 0x24694: ldr.w r12, [pc, #0x10c] */
    *(float *)(r5 + (0)) = s1; /* 0x24698: vstr s1, [r5] */
    s0 = *(float *)(r2 + (0)); /* 0x2469c: vldr s0, [r2] */
    s9 = *(float *)(r2 + (4)); /* 0x246a0: vldr s9, [r2, #4] */
    s2 = *(float *)(r5 + (4)); /* 0x246a4: vldr s2, [r5, #4] */
    s0 = (s1 * s0); /* 0x246a8: vmul.f32 s0, s1, s0 */
    s10 = *(float *)(r2 + (8)); /* 0x246ac: vldr s10, [r2, #8] */
    s8 = *(float *)(r5 + (8)); /* 0x246b0: vldr s8, [r5, #8] */
    s7 = *(float *)(r12 + (0)); /* 0x246b4: vldr s7, [r12] */
    s0 = s0 + (s2 * s9); /* 0x246b8: vmla.f32 s0, s2, s9 */
    s3 = *(float *)(r6 + (4)); /* 0x246bc: vldr s3, [r6, #4] */
    s6 = *(float *)(r12 + (4)); /* 0x246c0: vldr s6, [r12, #4] */
    s5 = *(float *)(r6 + (8)); /* 0x246c4: vldr s5, [r6, #8] */
    r0 = r2 + (0x30); /* 0x246c8: add.w r0, r2, #0x30 */
    s4 = 5.000000e+00f; /* 0x246cc: vmov.f32 s4, #5.000000e+00 */
    s0 = s0 + (s8 * s10); /* 0x246d0: vmla.f32 s0, s8, s10 */
    r3 = r0 - (0xc); /* 0x246d4: sub.w r3, r0, #0xc */
    r1 = r0 + (0xc); /* 0x246d8: add.w r1, r0, #0xc */
    lr = r12 + (0x8); /* 0x246dc: add.w lr, r12, #0x8 */
    s0 = s0 - (s3 * s7); /* 0x246e0: vmls.f32 s0, s3, s7 */
    s0 = s0 - (s5 * s6); /* 0x246e4: vmls.f32 s0, s5, s6 */
    *(float *)(r6 + (0)) = s0; /* 0x246e8: vstr s0, [r6] */
    *(float *)(r5 + (8)) = s2; /* 0x246ec: vstr s2, [r5, #8] */
    goto L246f4; /* 0x246f0: b 0x246f4 */
L246f2: goto L24774; /* 0x246f2: b 0x24774 */
L246f4: *(float *)(r5 + (4)) = s1; /* 0x246f4: vstr s1, [r5, #4] */
    *(float *)(r6 + (8)) = s3; /* 0x246f8: vstr s3, [r6, #8] */
    *(float *)(r6 + (4)) = s0; /* 0x246fc: vstr s0, [r6, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x24700: vstr s0, [r0] */
    s1 = *(float *)(r3 + (0)); /* 0x24704: vldr s1, [r3] */
    s10 = *(float *)(r3 + (4)); /* 0x24708: vldr s10, [r3, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x2470c: vldr s2, [r0, #4] */
    s1 = (s0 * s1); /* 0x24710: vmul.f32 s1, s0, s1 */
    s9 = *(float *)(r3 + (8)); /* 0x24714: vldr s9, [r3, #8] */
    s8 = *(float *)(r0 + (8)); /* 0x24718: vldr s8, [r0, #8] */
    s7 = *(float *)(lr + (0)); /* 0x2471c: vldr s7, [lr] */
    s1 = s1 + (s2 * s10); /* 0x24720: vmla.f32 s1, s2, s10 */
    s3 = *(float *)(r1 + (4)); /* 0x24724: vldr s3, [r1, #4] */
    s6 = *(float *)(lr + (4)); /* 0x24728: vldr s6, [lr, #4] */
    s5 = *(float *)(r1 + (8)); /* 0x2472c: vldr s5, [r1, #8] */
    s1 = s1 + (s8 * s9); /* 0x24730: vmla.f32 s1, s8, s9 */
    s1 = s1 - (s3 * s7); /* 0x24734: vmls.f32 s1, s3, s7 */
    s1 = s1 - (s5 * s6); /* 0x24738: vmls.f32 s1, s5, s6 */
    *(float *)(r1 + (0)) = s1; /* 0x2473c: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s2; /* 0x24740: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x24744: vstr s0, [r0, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x24748: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x2474c: vstr s1, [r1, #4] */
    s3 = *(float *)(r4 + (24)); /* 0x24750: vldr s3, [r4, #24] */
    s1 = (s1 * s4); /* 0x24754: vmul.f32 s1, s1, s4 */
    s0 = s19; /* 0x24758: vmov.f32 s0, s19 */
    s2 = *(float *)(r4 + (32)); /* 0x2475c: vldr s2, [r4, #32] */
    s0 = s0 + (s3 * s24); /* 0x24760: vmla.f32 s0, s3, s24 */
    s1 = (s1 * s2); /* 0x24764: vmul.f32 s1, s1, s2 */
    s0 = (s0 * s1); /* 0x24768: vmul.f32 s0, s0, s1 */
    *(float *)(r8 + (0)) = s0; /* 0x2476c: vstr s0, [r8] */
    *(float *)(r8 + (4)) = s0; /* 0x24770: vstr s0, [r8, #4] */
L24774: flags_add(r7, 0x2, &n, &z, &c, &v); r7 = r7 + (0x2); /* 0x24774: adds r7, r7, #0x2 */
    flags_sub(r7, r9, &n, &z, &c, &v); /* 0x24776: cmp r7, r9 */
    if (n != v) { goto L2456c; } /* 0x24778: blt.w 0x2456c */
    ; /* 0x2477c: vpop {d8, d9, d10, d11, d12} */
    return; /* 0x24780: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
