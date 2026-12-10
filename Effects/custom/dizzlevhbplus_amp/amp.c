/* C transcription of AMP/44_DizzleVHBPlus.bin. SHA-256: 661acc3e45dffaf4a81fa4cbc3503331a9dc513b38785a81132d590f43279fd9. */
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

static float state[220];

static const float stock_constants[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.4f8b580000000p-16f,
    0x1.f751040000000p-15f, 0x1.2599ee0000000p-13f, 0x1.0624de0000000p-12f, 0x1.a36e2e0000000p-12f,
    0x1.2ad81a0000000p-11f, 0x1.98f1d40000000p-11f, 0x1.0b630a0000000p-10f, 0x1.522a700000000p-10f,
    0x1.a0cf180000000p-10f, 0x1.f751040000000p-10f, 0x1.2c27a60000000p-9f, 0x1.5f45e00000000p-9f,
    0x1.97a2480000000p-9f, 0x1.d3ed520000000p-9f, 0x1.0a13800000000p-8f, 0x1.2ccf6c0000000p-8f,
    0x1.50dae40000000p-8f, 0x1.7785720000000p-8f, 0x1.a027520000000p-8f, 0x1.cac0840000000p-8f,
    0x1.f751040000000p-8f, 0x1.13404e0000000p-7f, 0x1.2b7fe00000000p-7f, 0x1.450efe0000000p-7f,
    0x1.5f99c40000000p-7f, 0x1.7b20320000000p-7f, 0x1.97a2480000000p-7f, 0x1.b573ea0000000p-7f,
    0x1.d441360000000p-7f, 0x1.f3b6460000000p-7f, 0x1.0a3d700000000p-6f, 0x1.1b47840000000p-6f,
    0x1.2ca57a0000000p-6f, 0x1.3e81460000000p-6f, 0x1.5104d60000000p-6f, 0x1.64063a0000000p-6f,
    0x1.7785720000000p-6f, 0x1.8b82800000000p-6f, 0x1.a027520000000p-6f, 0x1.b520080000000p-6f,
    0x1.cac0840000000p-6f, 0x1.e0ded20000000p-6f, 0x1.f77af60000000p-6f, 0x1.074a780000000p-5f,
    0x1.132b560000000p-5f, 0x1.1f36260000000p-5f, 0x1.2b94da0000000p-5f, 0x1.3832760000000p-5f,
    0x1.450efe0000000p-5f, 0x1.523f680000000p-5f, 0x1.5f99c40000000p-5f, 0x1.6d48020000000p-5f,
    0x1.7b20320000000p-5f, 0x1.89613e0000000p-5f, 0x1.97cc3a0000000p-5f, 0x1.a676200000000p-5f,
    0x1.b573ea0000000p-5f, 0x1.c49ba60000000p-5f, 0x1.d417440000000p-5f, 0x1.e3d1cc0000000p-5f,
    0x1.f3cb3e0000000p-5f, 0x1.020c4a0000000p-4f, 0x1.0a47ec0000000p-4f, 0x1.12ad820000000p-4f,
    0x1.1b328c0000000p-4f, 0x1.23d70a0000000p-4f, 0x1.2ca57a0000000p-4f, 0x1.3588e40000000p-4f,
    0x1.3e963e0000000p-4f, 0x1.47b8900000000p-4f, 0x1.5104d60000000p-4f, 0x1.5a7b0c0000000p-4f,
    0x1.64063a0000000p-4f, 0x1.6db0de0000000p-4f, 0x1.7785720000000p-4f, 0x1.81797c0000000p-4f,
    0x1.8b8cfc0000000p-4f, 0x1.95bff00000000p-4f, 0x1.a01cd60000000p-4f, 0x1.aa8eb40000000p-4f,
    0x1.b52a840000000p-4f, 0x1.bfe5ca0000000p-4f, 0x1.cac0840000000p-4f, 0x1.d5bab20000000p-4f,
    0x1.e0d4560000000p-4f, 0x1.ec17ec0000000p-4f, 0x1.f77af60000000p-4f, 0x1.017eba0000000p-3f,
    0x1.074fb60000000p-3f, 0x1.0d306a0000000p-3f, 0x1.1326180000000p-3f, 0x1.1926420000000p-3f,
    0x1.1f3b640000000p-3f, 0x1.2560420000000p-3f, 0x1.2b94da0000000p-3f, 0x1.31de6a0000000p-3f,
    0x1.3832760000000p-3f, 0x1.3e9b7c0000000p-3f, 0x1.45143c0000000p-3f, 0x1.4b9cb60000000p-3f,
    0x1.5234ec0000000p-3f, 0x1.58dcdc0000000p-3f, 0x1.5f99c40000000p-3f, 0x1.6666660000000p-3f,
    0x1.6d42c40000000p-3f, 0x1.742edc0000000p-3f, 0x1.7b2aae0000000p-3f, 0x1.82363c0000000p-3f,
    0x1.8956c00000000p-3f, 0x1.9087020000000p-3f, 0x1.97c6fc0000000p-3f, 0x1.9f16b20000000p-3f,
    0x1.a676200000000p-3f, 0x1.adea8a0000000p-3f, 0x1.b5696e0000000p-3f, 0x1.bcfd4c0000000p-3f,
    0x1.c4a0e40000000p-3f, 0x1.cc54360000000p-3f, 0x1.d41c820000000p-3f, 0x1.dbef4a0000000p-3f,
    0x1.e3d70a0000000p-3f, 0x1.ebce860000000p-3f, 0x1.f3d5ba0000000p-3f, 0x1.fbecaa0000000p-3f,
    0x1.020c4a0000000p-2f, 0x1.06277c0000000p-2f, 0x1.0a4d2c0000000p-2f, 0x1.0e7ab80000000p-2f,
    0x1.12b0200000000p-2f, 0x1.16ed680000000p-2f, 0x1.1b352a0000000p-2f, 0x1.1f822c0000000p-2f,
    0x1.23d9aa0000000p-2f, 0x1.2839040000000p-2f, 0x1.2ca03c0000000p-2f, 0x1.3111f00000000p-2f,
    0x1.3588e40000000p-2f, 0x1.3a0a520000000p-2f, 0x1.3e939e0000000p-2f, 0x1.4324c80000000p-2f,
    0x1.47bdd00000000p-2f, 0x1.4c5eb40000000p-2f, 0x1.510a140000000p-2f, 0x1.55bab20000000p-2f,
    0x1.5a75ce0000000p-2f, 0x1.5f38c60000000p-2f, 0x1.64063a0000000p-2f, 0x1.68d8ec0000000p-2f,
    0x1.6db61c0000000p-2f, 0x1.7298880000000p-2f, 0x1.7785720000000p-2f, 0x1.7c7cd80000000p-2f,
    0x1.81797c0000000p-2f, 0x1.867dfe0000000p-2f, 0x1.8b8cfc0000000p-2f, 0x1.90a3d80000000p-2f,
    0x1.95c2900000000p-2f, 0x1.9ae9240000000p-2f, 0x1.a017980000000p-2f, 0x1.a550880000000p-2f,
    0x1.aa8eb40000000p-2f, 0x1.afd75e0000000p-2f, 0x1.b527e60000000p-2f, 0x1.ba82e80000000p-2f,
    0x1.bfe32a0000000p-2f, 0x1.c54de80000000p-2f, 0x1.cabde40000000p-2f, 0x1.d0385c0000000p-2f,
    0x1.d5bab20000000p-2f, 0x1.db47840000000p-2f, 0x1.e0d9940000000p-2f, 0x1.e676200000000p-2f,
    0x1.ec17ec0000000p-2f, 0x1.f1c4320000000p-2f, 0x1.f778580000000p-2f, 0x1.fd36f80000000p-2f,
    0x1.017d6c0000000p-1f, 0x1.04649a0000000p-1f, 0x1.074fb60000000p-1f, 0x1.0a3ec00000000p-1f,
    0x1.0d31ba0000000p-1f, 0x1.1028a20000000p-1f, 0x1.1324c80000000p-1f, 0x1.1624de0000000p-1f,
    0x1.1927920000000p-1f, 0x1.1c2f840000000p-1f, 0x1.1f3cb40000000p-1f, 0x1.224c840000000p-1f,
    0x1.2561920000000p-1f, 0x1.28793e0000000p-1f, 0x1.2b96280000000p-1f, 0x1.2eb7020000000p-1f,
    0x1.31dd1a0000000p-1f, 0x1.3505d00000000p-1f, 0x1.3833c60000000p-1f, 0x1.3b65aa0000000p-1f,
    0x1.3e9b7c0000000p-1f, 0x1.41d53c0000000p-1f, 0x1.4512ec0000000p-1f, 0x1.4855da0000000p-1f,
    0x1.4b9b660000000p-1f, 0x1.4ee6320000000p-1f, 0x1.5234ec0000000p-1f, 0x1.5587940000000p-1f,
    0x1.58df7a0000000p-1f, 0x1.5c3a000000000p-1f, 0x1.5f99c40000000p-1f, 0x1.62fd760000000p-1f,
    0x1.6665160000000p-1f, 0x1.69d0a60000000p-1f, 0x1.6d41740000000p-1f, 0x1.70b4e20000000p-1f,
    0x1.742d8c0000000p-1f, 0x1.77aa260000000p-1f, 0x1.7b2aae0000000p-1f, 0x1.7eaf260000000p-1f,
    0x1.8238da0000000p-1f, 0x1.85c52e0000000p-1f, 0x1.8956c00000000p-1f, 0x1.8cec420000000p-1f,
    0x1.9085b20000000p-1f, 0x1.9424600000000p-1f, 0x1.97c5ac0000000p-1f, 0x1.9b6c380000000p-1f,
    0x1.9f16b20000000p-1f, 0x1.a2c51a0000000p-1f, 0x1.a677700000000p-1f, 0x1.aa2db60000000p-1f,
    0x1.ade93a0000000p-1f, 0x1.b1a8ac0000000p-1f, 0x1.b56c0e0000000p-1f, 0x1.b9335e0000000p-1f,
    0x1.bcfe9c0000000p-1f, 0x1.c0cdc80000000p-1f, 0x1.c4a2340000000p-1f, 0x1.c87a8e0000000p-1f,
    0x1.cc56d60000000p-1f, 0x1.d0370c0000000p-1f, 0x1.d41b320000000p-1f, 0x1.d804960000000p-1f,
    0x1.dbf09a0000000p-1f, 0x1.dfe1da0000000p-1f, 0x1.e3d70a0000000p-1f, 0x1.e7d0280000000p-1f,
    0x1.ebce860000000p-1f, 0x1.efcf800000000p-1f, 0x1.f3d5ba0000000p-1f, 0x1.f7dfe40000000p-1f,
    0x1.fbedfa0000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x1.4f8b580000000p-17f, 0x1.4f8b580000000p-16f, 0x1.f751040000000p-16f, 0x1.f751040000000p-15f,
    0x1.797cc40000000p-14f, 0x1.10a1380000000p-13f, 0x1.797cc40000000p-13f, 0x1.f751040000000p-13f,
    0x1.4f8b580000000p-12f, 0x1.a36e2e0000000p-12f, 0x1.0624de0000000p-11f, 0x1.3fd0d00000000p-11f,
    0x1.7ebaf20000000p-11f, 0x1.c8216c0000000p-11f, 0x1.0e02220000000p-10f, 0x1.37f38c0000000p-10f,
    0x1.69c23c0000000p-10f, 0x1.9e30020000000p-10f, 0x1.d53cde0000000p-10f, 0x1.08c3f40000000p-9f,
    0x1.2988900000000p-9f, 0x1.4cec420000000p-9f, 0x1.72ef0a0000000p-9f, 0x1.9a41600000000p-9f,
    0x1.c432ca0000000p-9f, 0x1.f212d80000000p-9f, 0x1.10a1380000000p-8f, 0x1.2988900000000p-8f,
    0x1.43bf720000000p-8f, 0x1.5f45e00000000p-8f, 0x1.7c1bda0000000p-8f, 0x1.9ae9240000000p-8f,
    0x1.ba5e360000000p-8f, 0x1.dbca960000000p-8f, 0x1.fe86840000000p-8f, 0x1.1148fe0000000p-7f,
    0x1.244a620000000p-7f, 0x1.37f38c0000000p-7f, 0x1.4c447c0000000p-7f, 0x1.613d320000000p-7f,
    0x1.7731900000000p-7f, 0x1.8e21960000000p-7f, 0x1.a5b9620000000p-7f, 0x1.bdf8f40000000p-7f,
    0x1.d7342e0000000p-7f, 0x1.f1172e0000000p-7f, 0x1.05faec0000000p-6f, 0x1.13e8140000000p-6f,
    0x1.2229200000000p-6f, 0x1.30e8000000000p-6f, 0x1.4024b40000000p-6f, 0x1.4fb54a0000000p-6f,
    0x1.5fc3b40000000p-6f, 0x1.704ff40000000p-6f, 0x1.8130160000000p-6f, 0x1.92b7fe0000000p-6f,
    0x1.a493c80000000p-6f, 0x1.b6ed680000000p-6f, 0x1.c9c4da0000000p-6f, 0x1.dd1a220000000p-6f,
    0x1.f0c34c0000000p-6f, 0x1.028a1e0000000p-5f, 0x1.0cf1800000000p-5f, 0x1.1797cc0000000p-5f,
    0x1.22680a0000000p-5f, 0x1.2d8c2a0000000p-5f, 0x1.38ef340000000p-5f, 0x1.44912a0000000p-5f,
    0x1.5072080000000p-5f, 0x1.5ca6ca0000000p-5f, 0x1.69057e0000000p-5f, 0x1.75b8140000000p-5f,
    0x1.82949a0000000p-5f, 0x1.8fd9fe0000000p-5f, 0x1.9d49520000000p-5f, 0x1.aaf7900000000p-5f,
    0x1.b8f9b20000000p-5f, 0x1.c74fb60000000p-5f, 0x1.d5cfaa0000000p-5f, 0x1.e4a3840000000p-5f,
    0x1.f3b6460000000p-5f, 0x1.018e760000000p-4f, 0x1.09613e0000000p-4f, 0x1.115df60000000p-4f,
    0x1.197a240000000p-4f, 0x1.21b5c80000000p-4f, 0x1.2a1b5c0000000p-4f, 0x1.32aae20000000p-4f,
    0x1.3b59de0000000p-4f, 0x1.44284e0000000p-4f, 0x1.4d2b2c0000000p-4f, 0x1.5643020000000p-4f,
    0x1.5f8f480000000p-4f, 0x1.68fb000000000p-4f, 0x1.7290ac0000000p-4f, 0x1.7c45cc0000000p-4f,
    0x1.8624de0000000p-4f, 0x1.902de00000000p-4f, 0x1.9a60d40000000p-4f, 0x1.a4b33e0000000p-4f,
    0x1.af2f980000000p-4f, 0x1.b9d5e40000000p-4f, 0x1.c4a6220000000p-4f, 0x1.cfa0520000000p-4f,
    0x1.dab9f60000000p-4f, 0x1.e5fd8a0000000p-4f, 0x1.f16b120000000p-4f, 0x1.fd028a0000000p-4f,
    0x1.0461fa0000000p-3f, 0x1.0a57a80000000p-3f, 0x1.10624e0000000p-3f, 0x1.1681ec0000000p-3f,
    0x1.1cb6840000000p-3f, 0x1.2300140000000p-3f, 0x1.295e9e0000000p-3f, 0x1.2fd2200000000p-3f,
    0x1.365a9a0000000p-3f, 0x1.3cf80e0000000p-3f, 0x1.43aa7a0000000p-3f, 0x1.4a71de0000000p-3f,
    0x1.51537a0000000p-3f, 0x1.5844d00000000p-3f, 0x1.5f505e0000000p-3f, 0x1.6670e20000000p-3f,
    0x1.6da6620000000p-3f, 0x1.74f6160000000p-3f, 0x1.7c55860000000p-3f, 0x1.83cf2c0000000p-3f,
    0x1.8b5dcc0000000p-3f, 0x1.9306a20000000p-3f, 0x1.9abf340000000p-3f, 0x1.a291fc0000000p-3f,
    0x1.aa7efa0000000p-3f, 0x1.b27bb20000000p-3f, 0x1.ba92a40000000p-3f, 0x1.c2c3ca0000000p-3f,
    0x1.cb09ea0000000p-3f, 0x1.d365020000000p-3f, 0x1.dbda520000000p-3f, 0x1.e4649a0000000p-3f,
    0x1.ed03da0000000p-3f, 0x1.f5bd520000000p-3f, 0x1.fe91000000000p-3f, 0x1.03bcd40000000p-2f,
    0x1.083e420000000p-2f, 0x1.0cca2e0000000p-2f, 0x1.1160960000000p-2f, 0x1.1606b80000000p-2f,
    0x1.1ab7560000000p-2f, 0x1.1f72720000000p-2f, 0x1.243aa80000000p-2f, 0x1.290ffa0000000p-2f,
    0x1.2defc80000000p-2f, 0x1.32dcb20000000p-2f, 0x1.37d6b60000000p-2f, 0x1.3cdb380000000p-2f,
    0x1.41ecd40000000p-2f, 0x1.470b8c0000000p-2f, 0x1.4c37600000000p-2f, 0x1.516db00000000p-2f,
    0x1.56b11c0000000p-2f, 0x1.5c01a40000000p-2f, 0x1.615ca60000000p-2f, 0x1.66c7640000000p-2f,
    0x1.6c3c9e0000000p-2f, 0x1.71bef40000000p-2f, 0x1.774e660000000p-2f, 0x1.7ceaf20000000p-2f,
    0x1.82949a0000000p-2f, 0x1.8848be0000000p-2f, 0x1.8e0c9e0000000p-2f, 0x1.93daf80000000p-2f,
    0x1.99b90e0000000p-2f, 0x1.9fa1a00000000p-2f, 0x1.a599ee0000000p-2f, 0x1.ab9cb60000000p-2f,
    0x1.b1ac9a0000000p-2f, 0x1.b7cc3a0000000p-2f, 0x1.bdf6560000000p-2f, 0x1.c42d8c0000000p-2f,
    0x1.ca747e0000000p-2f, 0x1.d0c5ec0000000p-2f, 0x1.d727140000000p-2f, 0x1.dd95580000000p-2f,
    0x1.e40e180000000p-2f, 0x1.ea96920000000p-2f, 0x1.f12c280000000p-2f, 0x1.f7d1780000000p-2f,
    0x1.fe81460000000p-2f, 0x1.02a0660000000p-1f, 0x1.0605680000000p-1f, 0x1.0972480000000p-1f,
    0x1.0ce5b40000000p-1f, 0x1.1060fe0000000p-1f, 0x1.13e2d60000000p-1f, 0x1.1769ec0000000p-1f,
    0x1.1afa300000000p-1f, 0x1.1e8fb00000000p-1f, 0x1.222d0e0000000p-1f, 0x1.25d0fa0000000p-1f,
    0x1.297b740000000p-1f, 0x1.2d2dcc0000000p-1f, 0x1.30e6b00000000p-1f, 0x1.34a7720000000p-1f,
    0x1.386ec20000000p-1f, 0x1.3c3c9e0000000p-1f, 0x1.40125a0000000p-1f, 0x1.43eea20000000p-1f,
    0x1.47d1780000000p-1f, 0x1.4bbc2c0000000p-1f, 0x1.4fad6c0000000p-1f, 0x1.53a68c0000000p-1f,
    0x1.57a7860000000p-1f, 0x1.5baf100000000p-1f, 0x1.5fbd280000000p-1f, 0x1.63d31c0000000p-1f,
    0x1.67ef9e0000000p-1f, 0x1.6c13fe0000000p-1f, 0x1.70403a0000000p-1f, 0x1.7473040000000p-1f,
    0x1.78adac0000000p-1f, 0x1.7ceee00000000p-1f, 0x1.8137f40000000p-1f, 0x1.8587940000000p-1f,
    0x1.89df120000000p-1f, 0x1.8e3e6c0000000p-1f, 0x1.92a5a40000000p-1f, 0x1.97136a0000000p-1f,
    0x1.9b890e0000000p-1f, 0x1.a0053e0000000p-1f, 0x1.a4894c0000000p-1f, 0x1.a915380000000p-1f,
    0x1.ada9000000000p-1f, 0x1.b243560000000p-1f, 0x1.b6e6da0000000p-1f, 0x1.bb90ea0000000p-1f,
    0x1.c0418a0000000p-1f, 0x1.c4fb540000000p-1f, 0x1.c9bbae0000000p-1f, 0x1.ce83e40000000p-1f,
    0x1.d353f80000000p-1f, 0x1.d82be80000000p-1f, 0x1.dd0bb60000000p-1f, 0x1.e1f3620000000p-1f,
    0x1.e6e19c0000000p-1f, 0x1.ebd7b20000000p-1f, 0x1.f0d6f60000000p-1f, 0x1.f5dcc60000000p-1f,
    0x1.faea740000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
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

#include "../stock_lfo.h"
#include "../gatedboost_fx1/gated_boost_math.h"
static void update_presence(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x32286: ldr r0, [pc, #0x118] */
    s0 = *(float *)(r0 + (28)); /* 0x3228c: vldr s0, [r0, #28] */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x32290: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32294: vmrs APSR_nzcv, fpscr */
    if (z) { s0 = 0x1.47ae140000000p-7f; } /* 0x3229a: vldreq s0, [pc, #264] */
    if (z) { *(float *)(r0 + (28)) = s0; } /* 0x3229e: vstreq s0, [r0, #28] */
    s2 = -2.000000e+00f; /* 0x322a2: vmov.f32 s2, #-2.000000e+00 */
    s1 = 4.000000e+00f; /* 0x322a6: vmov.f32 s1, #4.000000e+00 */
    s16 = (s0 * s2); /* 0x322aa: vmul.f32 s16, s0, s2 */
    s0 = (s0 * s1); /* 0x322ae: vmul.f32 s0, s0, s1 */
    s18 = 2.000000e+01f; /* 0x322b2: vmov.f32 s18, #2.000000e+01 */
    s1 = (s0 / s18); /* 0x322b6: vdiv.f32 s1, s0, s18 */
    s0 = 1.000000e+01f; /* 0x322ba: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x322be: bl 0x30418 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x418> */
    s1 = (s16 / s18); /* 0x322c2: vdiv.f32 s1, s16, s18 */
    s17 = s0; /* 0x322c6: vmov.f32 s17, s0 */
    s0 = 1.000000e+01f; /* 0x322ca: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x322ce: bl 0x30418 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x418> */
    s19 = 0x1.d2dd6a0000000p-7f; /* 0x322d2: vldr s19, [pc, #212] */
    s16 = s0; /* 0x322d6: vmov.f32 s16, s0 */
    s0 = s19; /* 0x322da: vmov.f32 s0, s19 */
    s0 = stock_lfo_tan(s0); /* 0x322de: bl 0x30c0c <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0xc0c> */
    s2 = s0; /* 0x322e2: vmov.f32 s2, s0 */
    s0 = s19; /* 0x322e6: vmov.f32 s0, s19 */
    s18 = s2; /* 0x322ea: vmov.f32 s18, s2 */
    s0 = stock_lfo_tan(s0); /* 0x322ee: bl 0x30c0c <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0xc0c> */
    s1 = 1.000000e+00f; /* 0x322f2: vmov.f32 s1, #1.000000e+00 */
    s2 = 2.000000e+00f; /* 0x322f6: vmov.f32 s2, #2.000000e+00 */
    s3 = (s1 / s16); /* 0x322fa: vdiv.f32 s3, s1, s16 */
    s7 = (s17 + s1); /* 0x322fe: vadd.f32 s7, s17, s1 */
    s5 = (s16 + s1); /* 0x32302: vadd.f32 s5, s16, s1 */
    r0 = (uintptr_t)((uint8_t *)state + 308); /* 0x32306: ldr r0, [pc, #0xa4] */
    r1 = (uintptr_t)((uint8_t *)state + 104); /* 0x32308: ldr r1, [pc, #0xa4] */
    s4 = (s1 / s17); /* 0x3230a: vdiv.f32 s4, s1, s17 */
    s10 = (s3 + s1); /* 0x3230e: vadd.f32 s10, s3, s1 */
    s6 = (s2 / s7); /* 0x32312: vdiv.f32 s6, s2, s7 */
    s3 = (s4 + s1); /* 0x32316: vadd.f32 s3, s4, s1 */
    s4 = s1; /* 0x3231a: vmov.f32 s4, s1 */
    s9 = (s2 / s5); /* 0x3231e: vdiv.f32 s9, s2, s5 */
    s5 = s1; /* 0x32322: vmov.f32 s5, s1 */
    s8 = (s2 / s10); /* 0x32326: vdiv.f32 s8, s2, s10 */
    s4 = s4 + (s0 * s9); /* 0x3232a: vmla.f32 s4, s0, s9 */
    s5 = -s5 + (s0 * s9); /* 0x3232e: vnmls.f32 s5, s0, s9 */
    s9 = (s18 + s6); /* 0x32332: vadd.f32 s9, s18, s6 */
    s6 = (s18 - s6); /* 0x32336: vsub.f32 s6, s18, s6 */
    s7 = (s2 / s3); /* 0x3233a: vdiv.f32 s7, s2, s3 */
    s3 = s1; /* 0x3233e: vmov.f32 s3, s1 */
    s3 = s3 + (s0 * s8); /* 0x32342: vmla.f32 s3, s0, s8 */
    s1 = -s1 + (s0 * s8); /* 0x32346: vnmls.f32 s1, s0, s8 */
    s0 = (s9 * s4); /* 0x3234a: vmul.f32 s0, s9, s4 */
    s10 = (s18 + s7); /* 0x3234e: vadd.f32 s10, s18, s7 */
    s2 = (s18 - s7); /* 0x32352: vsub.f32 s2, s18, s7 */
    s7 = (s9 * s5); /* 0x32356: vmul.f32 s7, s9, s5 */
    s5 = (s6 * s5); /* 0x3235a: vmul.f32 s5, s6, s5 */
    s8 = (s10 * s3); /* 0x3235e: vmul.f32 s8, s10, s3 */
    s3 = (s2 * s3); /* 0x32362: vmul.f32 s3, s2, s3 */
    s7 = s7 + (s6 * s4); /* 0x32366: vmla.f32 s7, s6, s4 */
    s9 = (s10 * s1); /* 0x3236a: vmul.f32 s9, s10, s1 */
    s8 = s8 + (s2 * s1); /* 0x3236e: vmla.f32 s8, s2, s1 */
    s2 = (s3 / s0); /* 0x32372: vdiv.f32 s2, s3, s0 */
    s3 = (s5 / s0); /* 0x32376: vdiv.f32 s3, s5, s0 */
    s1 = (s9 / s0); /* 0x3237a: vdiv.f32 s1, s9, s0 */
    s4 = (s8 / s0); /* 0x3237e: vdiv.f32 s4, s8, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x32382: vstr s1, [r0] */
    s5 = (s7 / s0); /* 0x32386: vdiv.f32 s5, s7, s0 */
    *(float *)(r0 + (4)) = s4; /* 0x3238a: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x3238e: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s5; /* 0x32392: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x32396: vstr s3, [r1, #4] */
    return; /* 0x3239e: pop {r4, pc} */
}

static void update_tone(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31da0: ldr r0, [pc, #0x3a0] */
    s5 = 0x1.1cc4f00000000p+1f; /* 0x31da2: vldr s5, [pc, #932] */
    s6 = 0x1.5ab17c0000000p-5f; /* 0x31da6: vldr s6, [pc, #932] */
    s3 = 0x1.719da20000000p+2f; /* 0x31daa: vldr s3, [pc, #932] */
    s0 = 0x1.9f6d6e0000000p-7f; /* 0x31dae: vldr s0, [pc, #932] */
    s2 = *(float *)(r0 + (44)); /* 0x31db2: vldr s2, [r0, #44] */
    s1 = *(float *)(r0 + (52)); /* 0x31db6: vldr s1, [r0, #52] */
    s17 = 0x1.e2158a0000000p-7f; /* 0x31dba: vldr s17, [pc, #924] */
    s16 = 0x1.8e09920000000p+2f; /* 0x31dbe: vldr s16, [pc, #924] */
    s10 = 0x1.4a07760000000p-5f; /* 0x31dc2: vldr s10, [pc, #924] */
    s4 = 0x1.c7d9660000000p+0f; /* 0x31dc6: vldr s4, [pc, #924] */
    s5 = (s2 * s5); /* 0x31dca: vmul.f32 s5, s2, s5 */
    s6 = (s1 * s6); /* 0x31dce: vmul.f32 s6, s1, s6 */
    s7 = (s2 * s3); /* 0x31dd2: vmul.f32 s7, s2, s3 */
    s8 = (s1 * s0); /* 0x31dd6: vmul.f32 s8, s1, s0 */
    s18 = 0x1.8526b00000000p-7f; /* 0x31dda: vldr s18, [pc, #908] */
    s14 = 0x1.7c890a0000000p+0f; /* 0x31dde: vldr s14, [pc, #908] */
    s15 = 0x1.0904d20000000p-5f; /* 0x31de2: vldr s15, [pc, #908] */
    s13 = 0x1.0f20da0000000p+2f; /* 0x31de6: vldr s13, [pc, #908] */
    s11 = 0x1.e0533c0000000p-6f; /* 0x31dea: vldr s11, [pc, #908] */
    s12 = 0x1.00dea00000000p+2f; /* 0x31dee: vldr s12, [pc, #908] */
    s9 = 0x1.21a61c0000000p-7f; /* 0x31df2: vldr s9, [pc, #908] */
    s3 = 0x1.4380340000000p+0f; /* 0x31df6: vldr s3, [pc, #908] */
    s5 = s5 - (s1 * s17); /* 0x31dfa: vmls.f32 s5, s1, s17 */
    s6 = s6 - (s2 * s16); /* 0x31dfe: vmls.f32 s6, s2, s16 */
    s7 = s7 - (s1 * s10); /* 0x31e02: vmls.f32 s7, s1, s10 */
    s8 = s8 - (s2 * s4); /* 0x31e06: vmls.f32 s8, s2, s4 */
    s0 = *(float *)(r0 + (60)); /* 0x31e0a: vldr s0, [r0, #60] */
    s17 = 0x1.080b0c0000000p-1f; /* 0x31e0e: vldr s17, [pc, #888] */
    s16 = 0x1.7365aa0000000p+0f; /* 0x31e12: vldr s16, [pc, #888] */
    s10 = 0x1.5b4c2c0000000p+0f; /* 0x31e16: vldr s10, [pc, #888] */
    s4 = 0x1.afb0260000000p-2f; /* 0x31e1a: vldr s4, [pc, #888] */
    s5 = s5 + (s0 * s18); /* 0x31e1e: vmla.f32 s5, s0, s18 */
    s6 = s6 - (s0 * s15); /* 0x31e22: vmls.f32 s6, s0, s15 */
    s7 = s7 + (s0 * s11); /* 0x31e26: vmla.f32 s7, s0, s11 */
    s8 = s8 - (s0 * s9); /* 0x31e2a: vmls.f32 s8, s0, s9 */
    s14 = (s2 * s14); /* 0x31e2e: vmul.f32 s14, s2, s14 */
    s13 = (s2 * s13); /* 0x31e32: vmul.f32 s13, s2, s13 */
    s12 = (s2 * s12); /* 0x31e36: vmul.f32 s12, s2, s12 */
    s3 = (s2 * s3); /* 0x31e3a: vmul.f32 s3, s2, s3 */
    s15 = 0x1.7be4960000000p-8f; /* 0x31e3e: vldr s15, [pc, #856] */
    s11 = 0x1.14379a0000000p-6f; /* 0x31e42: vldr s11, [pc, #856] */
    s9 = 0x1.0ab1aa0000000p-6f; /* 0x31e46: vldr s9, [pc, #856] */
    s19 = 0x1.55cccc0000000p-8f; /* 0x31e4a: vldr s19, [pc, #856] */
    s5 = s5 + (s14 * s1); /* 0x31e4e: vmla.f32 s5, s14, s1 */
    s6 = s6 - (s13 * s1); /* 0x31e52: vmls.f32 s6, s13, s1 */
    s7 = s7 + (s12 * s1); /* 0x31e56: vmla.f32 s7, s12, s1 */
    s8 = s8 - (s3 * s1); /* 0x31e5a: vmls.f32 s8, s3, s1 */
    s21 = (s2 * s17); /* 0x31e5e: vmul.f32 s21, s2, s17 */
    s20 = (s2 * s16); /* 0x31e62: vmul.f32 s20, s2, s16 */
    s10 = (s2 * s10); /* 0x31e66: vmul.f32 s10, s2, s10 */
    s4 = (s2 * s4); /* 0x31e6a: vmul.f32 s4, s2, s4 */
    s12 = 0x1.39b1de0000000p-6f; /* 0x31e6e: vldr s12, [pc, #824] */
    s14 = 0x1.0e56040000000p-4f; /* 0x31e72: vldr s14, [pc, #824] */
    s13 = 0x1.10d4f00000000p-6f; /* 0x31e76: vldr s13, [pc, #824] */
    s18 = 0x1.e5a72a0000000p-2f; /* 0x31e7a: vldr s18, [pc, #824] */
    s17 = 0x1.6912aa0000000p+0f; /* 0x31e7e: vldr s17, [pc, #824] */
    s16 = 0x1.65e7ea0000000p+0f; /* 0x31e82: vldr s16, [pc, #824] */
    s3 = 0x1.d8fc3c0000000p-2f; /* 0x31e86: vldr s3, [pc, #824] */
    s5 = s5 + (s21 * s0); /* 0x31e8a: vmla.f32 s5, s21, s0 */
    s6 = s6 - (s20 * s0); /* 0x31e8e: vmls.f32 s6, s20, s0 */
    s7 = s7 + (s10 * s0); /* 0x31e92: vmla.f32 s7, s10, s0 */
    s8 = s8 - (s4 * s0); /* 0x31e96: vmls.f32 s8, s4, s0 */
    s15 = (s1 * s15); /* 0x31e9a: vmul.f32 s15, s1, s15 */
    s11 = (s1 * s11); /* 0x31e9e: vmul.f32 s11, s1, s11 */
    s9 = (s1 * s9); /* 0x31ea2: vmul.f32 s9, s1, s9 */
    s19 = (s1 * s19); /* 0x31ea6: vmul.f32 s19, s1, s19 */
    s10 = 0x1.5adde80000000p-5f; /* 0x31eaa: vldr s10, [pc, #792] */
    s21 = 0x1.1d42d00000000p-8f; /* 0x31eae: vldr s21, [pc, #792] */
    s23 = 0x1.b4cf400000000p-7f; /* 0x31eb2: vldr s23, [pc, #792] */
    s25 = 0x1.bdba4a0000000p-7f; /* 0x31eb6: vldr s25, [pc, #792] */
    s4 = 0x1.2f18dc0000000p-8f; /* 0x31eba: vldr s4, [pc, #792] */
    s20 = (s2 * s18); /* 0x31ebe: vmul.f32 s20, s2, s18 */
    s18 = (s2 * s17); /* 0x31ec2: vmul.f32 s18, s2, s17 */
    s17 = (s2 * s16); /* 0x31ec6: vmul.f32 s17, s2, s16 */
    s5 = s5 - (s15 * s0); /* 0x31eca: vmls.f32 s5, s15, s0 */
    s6 = s6 + (s11 * s0); /* 0x31ece: vmla.f32 s6, s11, s0 */
    s7 = s7 - (s9 * s0); /* 0x31ed2: vmls.f32 s7, s9, s0 */
    s8 = s8 + (s19 * s0); /* 0x31ed6: vmla.f32 s8, s19, s0 */
    s16 = (s2 * s3); /* 0x31eda: vmul.f32 s16, s2, s3 */
    s3 = (s0 * s0); /* 0x31ede: vmul.f32 s3, s0, s0 */
    s15 = 0x1.07c3a40000000p-6f; /* 0x31ee2: vldr s15, [pc, #756] */
    s19 = 0x1.afb9000000000p-7f; /* 0x31ee6: vldr s19, [pc, #756] */
    s22 = 0x1.5b5b920000000p-8f; /* 0x31eea: vldr s22, [pc, #756] */
    s24 = 0x1.e6e4a60000000p-7f; /* 0x31eee: vldr s24, [pc, #756] */
    s26 = 0x1.c4bfe40000000p-7f; /* 0x31ef2: vldr s26, [pc, #756] */
    s28 = 0x1.1712160000000p-8f; /* 0x31ef6: vldr s28, [pc, #756] */
    s5 = s5 - (s20 * s3); /* 0x31efa: vmls.f32 s5, s20, s3 */
    s6 = s6 + (s18 * s3); /* 0x31efe: vmla.f32 s6, s18, s3 */
    s7 = s7 - (s17 * s3); /* 0x31f02: vmls.f32 s7, s17, s3 */
    s8 = s8 + (s16 * s3); /* 0x31f06: vmla.f32 s8, s16, s3 */
    s27 = (s1 * s4); /* 0x31f0a: vmul.f32 s27, s1, s4 */
    s9 = (s2 * s12); /* 0x31f0e: vmul.f32 s9, s2, s12 */
    s10 = (s1 * s10); /* 0x31f12: vmul.f32 s10, s1, s10 */
    s11 = (s2 * s13); /* 0x31f16: vmul.f32 s11, s2, s13 */
    s21 = (s1 * s21); /* 0x31f1a: vmul.f32 s21, s1, s21 */
    s23 = (s1 * s23); /* 0x31f1e: vmul.f32 s23, s1, s23 */
    s25 = (s1 * s25); /* 0x31f22: vmul.f32 s25, s1, s25 */
    s4 = (s1 * s1); /* 0x31f26: vmul.f32 s4, s1, s1 */
    s14 = (s1 * s14); /* 0x31f2a: vmul.f32 s14, s1, s14 */
    s16 = 0x1.7972680000000p-6f; /* 0x31f2e: vldr s16, [pc, #704] */
    s17 = 0x1.72d1740000000p-5f; /* 0x31f32: vldr s17, [pc, #704] */
    s18 = 0x1.0a16160000000p-4f; /* 0x31f36: vldr s18, [pc, #704] */
    s20 = 0x1.57ac1a0000000p-6f; /* 0x31f3a: vldr s20, [pc, #704] */
    s9 = s9 + (s1 * s15); /* 0x31f3e: vmla.f32 s9, s1, s15 */
    s10 = s10 - (s2 * s12); /* 0x31f42: vmls.f32 s10, s2, s12 */
    s11 = s11 - (s1 * s19); /* 0x31f46: vmls.f32 s11, s1, s19 */
    s5 = s5 + (s21 * s3); /* 0x31f4a: vmla.f32 s5, s21, s3 */
    s6 = s6 - (s23 * s3); /* 0x31f4e: vmls.f32 s6, s23, s3 */
    s7 = s7 + (s25 * s3); /* 0x31f52: vmla.f32 s7, s25, s3 */
    s8 = s8 - (s27 * s3); /* 0x31f56: vmls.f32 s8, s27, s3 */
    s15 = (s4 * s22); /* 0x31f5a: vmul.f32 s15, s4, s22 */
    s19 = (s4 * s24); /* 0x31f5e: vmul.f32 s19, s4, s24 */
    s12 = (s14 * s0); /* 0x31f62: vmul.f32 s12, s14, s0 */
    s22 = (s4 * s26); /* 0x31f66: vmul.f32 s22, s4, s26 */
    s24 = (s4 * s28); /* 0x31f6a: vmul.f32 s24, s4, s28 */
    s25 = 0x1.6f46d60000000p-1f; /* 0x31f6e: vldr s25, [pc, #656] */
    s26 = 0x1.1287aa0000000p-4f; /* 0x31f72: vldr s26, [pc, #656] */
    s27 = 0x1.05d4520000000p+1f; /* 0x31f76: vldr s27, [pc, #656] */
    s28 = 0x1.f067160000000p+0f; /* 0x31f7a: vldr s28, [pc, #656] */
    s29 = 0x1.38c3aa0000000p-1f; /* 0x31f7e: vldr s29, [pc, #656] */
    s21 = 0x1.0be59c0000000p-5f; /* 0x31f82: vldr s21, [pc, #656] */
    s23 = 0x1.7dbfa60000000p-4f; /* 0x31f86: vldr s23, [pc, #656] */
    s12 = s12 - (s1 * s17); /* 0x31f8a: vmls.f32 s12, s1, s17 */
    s17 = 0x1.69ac260000000p-4f; /* 0x31f8e: vldr s17, [pc, #652] */
    s9 = s9 + (s0 * s16); /* 0x31f92: vmla.f32 s9, s0, s16 */
    s16 = 0x1.c77d380000000p-6f; /* 0x31f96: vldr s16, [pc, #648] */
    s10 = s10 + (s0 * s18); /* 0x31f9a: vmla.f32 s10, s0, s18 */
    s11 = s11 - (s0 * s20); /* 0x31f9e: vmls.f32 s11, s0, s20 */
    s5 = s5 - (s15 * s0); /* 0x31fa2: vmls.f32 s5, s15, s0 */
    s6 = s6 + (s19 * s0); /* 0x31fa6: vmla.f32 s6, s19, s0 */
    s7 = s7 - (s22 * s0); /* 0x31faa: vmls.f32 s7, s22, s0 */
    s8 = s8 + (s24 * s0); /* 0x31fae: vmla.f32 s8, s24, s0 */
    s15 = 0x1.6872b00000000p-6f; /* 0x31fb2: vldr s15, [pc, #624] */
    s20 = 3.000000e+00f; /* 0x31fb6: vmov.f32 s20, #3.000000e+00 */
    s18 = 0x1.7cb3ca0000000p-8f; /* 0x31fba: vldr s18, [pc, #620] */
    s22 = 0x1.ed67e20000000p-3f; /* 0x31fbe: vldr s22, [pc, #620] */
    s19 = 0x1.0e629a0000000p-2f; /* 0x31fc2: vldr s19, [pc, #620] */
    s25 = (s2 * s25); /* 0x31fc6: vmul.f32 s25, s2, s25 */
    s27 = (s2 * s27); /* 0x31fca: vmul.f32 s27, s2, s27 */
    s28 = (s2 * s28); /* 0x31fce: vmul.f32 s28, s2, s28 */
    s29 = (s2 * s29); /* 0x31fd2: vmul.f32 s29, s2, s29 */
    s24 = 0x1.1d86da0000000p-6f; /* 0x31fd6: vldr s24, [pc, #604] */
    s12 = s12 - (s0 * s26); /* 0x31fda: vmls.f32 s12, s0, s26 */
    s26 = 0x1.59ce000000000p-1f; /* 0x31fde: vldr s26, [pc, #600] */
    s5 = s5 - (s4 * s21); /* 0x31fe2: vmls.f32 s5, s4, s21 */
    s21 = 0x1.9593e60000000p-1f; /* 0x31fe6: vldr s21, [pc, #596] */
    s6 = s6 + (s4 * s23); /* 0x31fea: vmla.f32 s6, s4, s23 */
    s23 = 0x1.418e180000000p-1f; /* 0x31fee: vldr s23, [pc, #592] */
    s7 = s7 - (s4 * s17); /* 0x31ff2: vmls.f32 s7, s4, s17 */
    s17 = 0x1.8c683e0000000p-3f; /* 0x31ff6: vldr s17, [pc, #588] */
    s8 = s8 + (s4 * s16); /* 0x31ffa: vmla.f32 s8, s4, s16 */
    s16 = (s2 * s22); /* 0x31ffe: vmul.f32 s16, s2, s22 */
    s22 = (s2 * s26); /* 0x32002: vmul.f32 s22, s2, s26 */
    s23 = (s2 * s23); /* 0x32006: vmul.f32 s23, s2, s23 */
    s17 = (s2 * s17); /* 0x3200a: vmul.f32 s17, s2, s17 */
    s26 = 0x1.65d03e0000000p-7f; /* 0x3200e: vldr s26, [pc, #568] */
    s9 = s9 + (s25 * s1); /* 0x32012: vmla.f32 s9, s25, s1 */
    s25 = 0x1.021f1a0000000p-5f; /* 0x32016: vldr s25, [pc, #564] */
    s10 = s10 + (s28 * s1); /* 0x3201a: vmla.f32 s10, s28, s1 */
    s28 = 0x1.eff9820000000p-6f; /* 0x3201e: vldr s28, [pc, #560] */
    s11 = s11 - (s29 * s1); /* 0x32022: vmls.f32 s11, s29, s1 */
    s29 = 0x1.3d46da0000000p-7f; /* 0x32026: vldr s29, [pc, #556] */
    s12 = s12 - (s27 * s1); /* 0x3202a: vmls.f32 s12, s27, s1 */
    s5 = s5 - (s3 * s26); /* 0x3202e: vmls.f32 s5, s3, s26 */
    s6 = s6 + (s3 * s25); /* 0x32032: vmla.f32 s6, s3, s25 */
    s7 = s7 - (s3 * s28); /* 0x32036: vmls.f32 s7, s3, s28 */
    s8 = s8 + (s3 * s29); /* 0x3203a: vmla.f32 s8, s3, s29 */
    s20 = (s2 * s20); /* 0x3203e: vmul.f32 s20, s2, s20 */
    s18 = (s4 * s18); /* 0x32042: vmul.f32 s18, s4, s18 */
    s24 = (s4 * s24); /* 0x32046: vmul.f32 s24, s4, s24 */
    s9 = s9 + (s2 * s0); /* 0x3204a: vmla.f32 s9, s2, s0 */
    s10 = s10 + (s20 * s0); /* 0x3204e: vmla.f32 s10, s20, s0 */
    s11 = s11 - (s2 * s0); /* 0x32052: vmls.f32 s11, s2, s0 */
    s12 = s12 - (s20 * s0); /* 0x32056: vmls.f32 s12, s20, s0 */
    s5 = s5 + (s18 * s3); /* 0x3205a: vmla.f32 s5, s18, s3 */
    s6 = s6 - (s24 * s3); /* 0x3205e: vmls.f32 s6, s24, s3 */
    s7 = s7 + (s24 * s3); /* 0x32062: vmla.f32 s7, s24, s3 */
    s8 = s8 - (s18 * s3); /* 0x32066: vmls.f32 s8, s18, s3 */
    s19 = (s2 * s19); /* 0x3206a: vmul.f32 s19, s2, s19 */
    s21 = (s2 * s21); /* 0x3206e: vmul.f32 s21, s2, s21 */
    s15 = (s1 * s15); /* 0x32072: vmul.f32 s15, s1, s15 */
    s16 = (s16 * s1); /* 0x32076: vmul.f32 s16, s16, s1 */
    s22 = (s22 * s1); /* 0x3207a: vmul.f32 s22, s22, s1 */
    s23 = (s23 * s1); /* 0x3207e: vmul.f32 s23, s23, s1 */
    s17 = (s17 * s1); /* 0x32082: vmul.f32 s17, s17, s1 */
    s18 = 0x1.b9aea60000000p-12f; /* 0x32086: vldr s18, [pc, #464] */
    s20 = 0x1.8025a60000000p-12f; /* 0x3208a: vldr s20, [pc, #464] */
    s9 = s9 - (s15 * s0); /* 0x3208e: vmls.f32 s9, s15, s0 */
    s10 = s10 - (s14 * s0); /* 0x32092: vmls.f32 s10, s14, s0 */
    s11 = s11 + (s15 * s0); /* 0x32096: vmla.f32 s11, s15, s0 */
    s12 = s12 - (s2 * s13); /* 0x3209a: vmls.f32 s12, s2, s13 */
    s5 = s5 + (s16 * s0); /* 0x3209e: vmla.f32 s5, s16, s0 */
    s6 = s6 - (s22 * s0); /* 0x320a2: vmls.f32 s6, s22, s0 */
    s7 = s7 + (s23 * s0); /* 0x320a6: vmla.f32 s7, s23, s0 */
    s8 = s8 - (s17 * s0); /* 0x320aa: vmls.f32 s8, s17, s0 */
    s15 = 0x1.0290120000000p-6f; /* 0x320ae: vldr s15, [pc, #432] */
    s2 = 0x1.70a7e40000000p-5f; /* 0x320b2: vldr s2, [pc, #432] */
    s14 = 0x1.5d77aa0000000p-5f; /* 0x320b6: vldr s14, [pc, #432] */
    s13 = 0x1.b85f420000000p-7f; /* 0x320ba: vldr s13, [pc, #432] */
    s9 = s9 - (s4 * s15); /* 0x320be: vmls.f32 s9, s4, s15 */
    s0 = (s19 * s1); /* 0x320c2: vmul.f32 s0, s19, s1 */
    s1 = (s21 * s1); /* 0x320c6: vmul.f32 s1, s21, s1 */
    s15 = 0x1.a384b00000000p-5f; /* 0x320ca: vldr s15, [pc, #420] */
    s10 = s10 - (s4 * s14); /* 0x320ce: vmls.f32 s10, s4, s14 */
    s14 = 0x1.1c041a0000000p-3f; /* 0x320d2: vldr s14, [pc, #416] */
    s11 = s11 + (s4 * s13); /* 0x320d6: vmla.f32 s11, s4, s13 */
    s13 = 0x1.ff286a0000000p-4f; /* 0x320da: vldr s13, [pc, #412] */
    s12 = s12 + (s4 * s2); /* 0x320de: vmla.f32 s12, s4, s2 */
    s2 = 0x1.31afa00000000p-5f; /* 0x320e2: vldr s2, [pc, #408] */
    s5 = s5 - (s0 * s3); /* 0x320e6: vmls.f32 s5, s0, s3 */
    s6 = s6 + (s1 * s3); /* 0x320ea: vmla.f32 s6, s1, s3 */
    s7 = s7 - (s1 * s3); /* 0x320ee: vmls.f32 s7, s1, s3 */
    s8 = s8 + (s0 * s3); /* 0x320f2: vmla.f32 s8, s0, s3 */
    r0 = (uintptr_t)((uint8_t *)state + 244); /* 0x320f6: ldr r0, [pc, #0x188] */
    s0 = (s9 + s18); /* 0x320f8: vadd.f32 s0, s9, s18 */
    s1 = (s10 - s18); /* 0x320fc: vsub.f32 s1, s10, s18 */
    s3 = (s11 + s20); /* 0x32100: vadd.f32 s3, s11, s20 */
    s4 = (s12 - s20); /* 0x32104: vsub.f32 s4, s12, s20 */
    s5 = (s5 + s15); /* 0x32108: vadd.f32 s5, s5, s15 */
    s6 = (s6 - s14); /* 0x3210c: vsub.f32 s6, s6, s14 */
    s7 = (s7 + s13); /* 0x32110: vadd.f32 s7, s7, s13 */
    s2 = (s8 - s2); /* 0x32114: vsub.f32 s2, s8, s2 */
    r1 = r0 + (0x10); /* 0x32118: add.w r1, r0, #0x10 */
    *(float *)(r0 + (0)) = s0; /* 0x3211c: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x32120: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x32124: vstr s1, [r0, #8] */
    *(float *)(r0 + (12)) = s3; /* 0x32128: vstr s3, [r0, #12] */
    *(float *)(r1 + (0)) = s5; /* 0x3212c: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s6; /* 0x32130: vstr s6, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x32134: vstr s7, [r1, #8] */
    *(float *)(r1 + (12)) = s2; /* 0x32138: vstr s2, [r1, #12] */
    return; /* 0x32140: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    uintptr_t r0 = (uintptr_t)knob, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30f2e: ldr r2, [pc, #0x37c] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30f30: ldr r3, [pc, #0x378] */
    r12 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x30f32: ldr.w r12, [pc, #0x384] */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x30f3a: ldrh r1, [r0] */
    r1 = r2 + ((r1 << 2)); /* 0x30f3c: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x30f40: ldr r2, [pc, #0x36c] */
    s16 = *(float *)(r1 + (0)); /* 0x30f42: vldr s16, [r1] */
    *(float *)(r2 + (20)) = s16; /* 0x30f46: vstr s16, [r2, #20] */
    r1 = *(uint16_t *)(r0 + (2)); /* 0x30f4a: ldrh r1, [r0, #0x2] */
    r1 = r3 + ((r1 << 2)); /* 0x30f4c: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30f50: vldr s0, [r1] */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 2048); /* 0x30f54: ldr r1, [pc, #0x35c] */
    *(float *)(r2 + (28)) = s0; /* 0x30f56: vstr s0, [r2, #28] */
    r3 = *(uint16_t *)(r0 + (4)); /* 0x30f5a: ldrh r3, [r0, #0x4] */
    s1 = *(float *)(r1 + (0)); /* 0x30f5c: vldr s1, [r1] */
    s0 = from_bits(r3); /* 0x30f60: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30f64: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30f68: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (36)) = s0; /* 0x30f6c: vstr s0, [r2, #36] */
    r3 = *(uint16_t *)(r0 + (6)); /* 0x30f70: ldrh r3, [r0, #0x6] */
    r3 = r12 + ((r3 << 2)); /* 0x30f72: add.w r3, r12, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x30f76: vldr s0, [r3] */
    *(float *)(r2 + (44)) = s0; /* 0x30f7a: vstr s0, [r2, #44] */
    r3 = *(uint16_t *)(r0 + (8)); /* 0x30f7e: ldrh r3, [r0, #0x8] */
    s0 = from_bits(r3); /* 0x30f80: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30f84: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30f88: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (52)) = s0; /* 0x30f8c: vstr s0, [r2, #52] */
    r0 = *(uint16_t *)(r0 + (10)); /* 0x30f90: ldrh r0, [r0, #0xa] */
    s0 = 0x0.0p+0f; /* 0x30f92: vldr s0, [pc, #808] */
    s2 = s1; /* 0x30f96: vmov.f32 s2, s1 */
    s1 = from_bits(r0); /* 0x30f9a: vmov s1, r0 */
    r1 = (uintptr_t)((uint8_t *)state + 160); /* 0x30f9e: ldr r1, [pc, #0x320] */
    r0 = 0x0; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x30fa0: movs r0, #0x0 */
    s1 = (float)to_bits(s1); /* 0x30fa2: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s2); /* 0x30fa6: vmul.f32 s1, s1, s2 */
    *(float *)(r2 + (60)) = s1; /* 0x30faa: vstr s1, [r2, #60] */
    *(float *)(r2 + (0)) = s0; /* 0x30fae: vstr s0, [r2] */
    *(float *)(r2 + (4)) = s0; /* 0x30fb2: vstr s0, [r2, #4] */
    *(float *)(r2 + (8)) = s0; /* 0x30fb6: vstr s0, [r2, #8] */
    *(float *)(r2 + (12)) = s0; /* 0x30fba: vstr s0, [r2, #12] */
    *(ScalarWord *)(r1 + (12)) = r0; /* 0x30fbe: str r0, [r1, #0xc] */
    *(ScalarWord *)(r1 + (16)) = r0; /* 0x30fc0: str r0, [r1, #0x10] */
    *(ScalarWord *)(r1 + (20)) = r0; /* 0x30fc2: str r0, [r1, #0x14] */
    *(ScalarWord *)(r1 + (24)) = r0; /* 0x30fc4: str r0, [r1, #0x18] */
    *(ScalarWord *)(r1 + (28)) = r0; /* 0x30fc6: str r0, [r1, #0x1c] */
    *(ScalarWord *)(r1 + (32)) = r0; /* 0x30fc8: str r0, [r1, #0x20] */
    *(ScalarWord *)(r2 + (88)) = r0; /* 0x30fca: str r0, [r2, #0x58] */
    *(ScalarWord *)(r2 + (92)) = r0; /* 0x30fcc: str r0, [r2, #0x5c] */
    *(ScalarWord *)(r2 + (96)) = r0; /* 0x30fce: str r0, [r2, #0x60] */
    *(ScalarWord *)(r2 + (100)) = r0; /* 0x30fd0: str r0, [r2, #0x64] */
    *(ScalarWord *)(r1 + (60)) = r0; /* 0x30fd2: str r0, [r1, #0x3c] */
    *(ScalarWord *)(r1 + (64)) = r0; /* 0x30fd4: str r0, [r1, #0x40] */
    *(ScalarWord *)(r1 + (68)) = r0; /* 0x30fd6: str r0, [r1, #0x44] */
    *(ScalarWord *)(r1 + (72)) = r0; /* 0x30fd8: str r0, [r1, #0x48] */
    *(ScalarWord *)(r1 + (76)) = r0; /* 0x30fda: str r0, [r1, #0x4c] */
    *(ScalarWord *)(r1 + (80)) = r0; /* 0x30fdc: str r0, [r1, #0x50] */
    *(ScalarWord *)(r1 + (116)) = r0; /* 0x30fde: str r0, [r1, #0x74] */
    *(ScalarWord *)(r1 + (120)) = r0; /* 0x30fe0: str r0, [r1, #0x78] */
    *(ScalarWord *)(r1 + (124)) = r0; /* 0x30fe2: str r0, [r1, #0x7c] */
    *(ScalarWord *)(r1 + (128)) = r0; /* 0x30fe4: str.w r0, [r1, #0x80] */
    *(ScalarWord *)(r1 + (132)) = r0; /* 0x30fe8: str.w r0, [r1, #0x84] */
    *(ScalarWord *)(r1 + (136)) = r0; /* 0x30fec: str.w r0, [r1, #0x88] */
    *(ScalarWord *)(r1 + (140)) = r0; /* 0x30ff0: str.w r0, [r1, #0x8c] */
    *(ScalarWord *)(r1 + (144)) = r0; /* 0x30ff4: str.w r0, [r1, #0x90] */
    *(ScalarWord *)(r1 + (160)) = r0; /* 0x30ff8: str.w r0, [r1, #0xa0] */
    *(ScalarWord *)(r1 + (164)) = r0; /* 0x30ffc: str.w r0, [r1, #0xa4] */
    *(ScalarWord *)(r1 + (168)) = r0; /* 0x31000: str.w r0, [r1, #0xa8] */
    *(ScalarWord *)(r1 + (172)) = r0; /* 0x31004: str.w r0, [r1, #0xac] */
    *(ScalarWord *)(r1 + (176)) = r0; /* 0x31008: str.w r0, [r1, #0xb0] */
    *(ScalarWord *)(r1 + (180)) = r0; /* 0x3100c: str.w r0, [r1, #0xb4] */
    *(ScalarWord *)(r1 + (196)) = r0; /* 0x31010: str.w r0, [r1, #0xc4] */
    *(ScalarWord *)(r1 + (200)) = r0; /* 0x31014: str.w r0, [r1, #0xc8] */
    *(ScalarWord *)(r1 + (204)) = r0; /* 0x31018: str.w r0, [r1, #0xcc] */
    *(ScalarWord *)(r1 + (208)) = r0; /* 0x3101c: str.w r0, [r1, #0xd0] */
    *(ScalarWord *)(r1 + (212)) = r0; /* 0x31020: str.w r0, [r1, #0xd4] */
    *(ScalarWord *)(r1 + (216)) = r0; /* 0x31024: str.w r0, [r1, #0xd8] */
    *(ScalarWord *)(r1 + (232)) = r0; /* 0x31028: str.w r0, [r1, #0xe8] */
    *(ScalarWord *)(r1 + (236)) = r0; /* 0x3102c: str.w r0, [r1, #0xec] */
    *(ScalarWord *)(r1 + (240)) = r0; /* 0x31030: str.w r0, [r1, #0xf0] */
    *(ScalarWord *)(r1 + (244)) = r0; /* 0x31034: str.w r0, [r1, #0xf4] */
    *(ScalarWord *)(r1 + (248)) = r0; /* 0x31038: str.w r0, [r1, #0xf8] */
    *(ScalarWord *)(r1 + (252)) = r0; /* 0x3103c: str.w r0, [r1, #0xfc] */
    *(ScalarWord *)(r1 + (268)) = r0; /* 0x31040: str.w r0, [r1, #0x10c] */
    *(ScalarWord *)(r1 + (272)) = r0; /* 0x31044: str.w r0, [r1, #0x110] */
    *(ScalarWord *)(r1 + (276)) = r0; /* 0x31048: str.w r0, [r1, #0x114] */
    *(ScalarWord *)(r1 + (280)) = r0; /* 0x3104c: str.w r0, [r1, #0x118] */
    *(ScalarWord *)(r1 + (284)) = r0; /* 0x31050: str.w r0, [r1, #0x11c] */
    *(ScalarWord *)(r1 + (288)) = r0; /* 0x31054: str.w r0, [r1, #0x120] */
    *(ScalarWord *)(r1 + (304)) = r0; /* 0x31058: str.w r0, [r1, #0x130] */
    *(ScalarWord *)(r1 + (308)) = r0; /* 0x3105c: str.w r0, [r1, #0x134] */
    *(ScalarWord *)(r1 + (312)) = r0; /* 0x31060: str.w r0, [r1, #0x138] */
    *(ScalarWord *)(r1 + (316)) = r0; /* 0x31064: str.w r0, [r1, #0x13c] */
    *(ScalarWord *)(r1 + (320)) = r0; /* 0x31068: str.w r0, [r1, #0x140] */
    *(ScalarWord *)(r1 + (324)) = r0; /* 0x3106c: str.w r0, [r1, #0x144] */
    *(ScalarWord *)(r1 + (340)) = r0; /* 0x31070: str.w r0, [r1, #0x154] */
    *(ScalarWord *)(r1 + (344)) = r0; /* 0x31074: str.w r0, [r1, #0x158] */
    *(ScalarWord *)(r1 + (348)) = r0; /* 0x31078: str.w r0, [r1, #0x15c] */
    *(ScalarWord *)(r1 + (352)) = r0; /* 0x3107c: str.w r0, [r1, #0x160] */
    *(ScalarWord *)(r1 + (356)) = r0; /* 0x31080: str.w r0, [r1, #0x164] */
    *(ScalarWord *)(r1 + (360)) = r0; /* 0x31084: str.w r0, [r1, #0x168] */
    *(ScalarWord *)(r1 + (376)) = r0; /* 0x31088: str.w r0, [r1, #0x178] */
    *(ScalarWord *)(r1 + (380)) = r0; /* 0x3108c: str.w r0, [r1, #0x17c] */
    *(ScalarWord *)(r1 + (384)) = r0; /* 0x31090: str.w r0, [r1, #0x180] */
    *(ScalarWord *)(r1 + (388)) = r0; /* 0x31094: str.w r0, [r1, #0x184] */
    *(ScalarWord *)(r1 + (392)) = r0; /* 0x31098: str.w r0, [r1, #0x188] */
    *(ScalarWord *)(r1 + (396)) = r0; /* 0x3109c: str.w r0, [r1, #0x18c] */
    r1 = 0xa0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x310a0: movs r1, #0xa0 */
    r0 = (uintptr_t)((uint8_t *)state + 560); /* 0x310a2: ldr r0, [pc, #0x220] */
    memset((void *)r0, 0, r1); /* 0x310a4: bl 0x3012c <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x12c> */
    r0 = (uintptr_t)((uint8_t *)state + 720); /* 0x310a8: ldr r0, [pc, #0x21c] */
    r1 = 0xa0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x310aa: movs r1, #0xa0 */
    memset((void *)r0, 0, r1); /* 0x310ac: bl 0x3012c <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x12c> */
    s0 = 0x1.8981200000000p+10f; /* 0x310b0: vldr s0, [pc, #536] */
    s1 = -0x1.8736260000000p+11f; /* 0x310b4: vldr s1, [pc, #536] */
    s2 = 0x1.84eb380000000p+10f; /* 0x310b8: vldr s2, [pc, #536] */
    s3 = -0x1.fcb32c0000000p+0f; /* 0x310bc: vldr s3, [pc, #536] */
    s4 = 0x1.f9684a0000000p-1f; /* 0x310c0: vldr s4, [pc, #536] */
    r0 = (uintptr_t)((uint8_t *)state + 160); /* 0x310c4: ldr r0, [pc, #0x1f8] */
    *(float *)(r0 + (0)) = s0; /* 0x310c6: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x310ca: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x310ce: vstr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x310d2: ldr r0, [pc, #0x20c] */
    *(float *)(r0 + (0)) = s3; /* 0x310d4: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x310d8: vstr s4, [r0, #4] */
    s2 = 0x1.f323640000000p-2f; /* 0x310dc: vldr s2, [pc, #516] */
    s3 = -0x1.f323640000000p-2f; /* 0x310e0: vldr s3, [pc, #516] */
    s1 = 0x1.cde0de0000000p-2f; /* 0x310e4: vldr s1, [pc, #516] */
    s4 = -0x1.e646ca0000000p-1f; /* 0x310e8: vldr s4, [pc, #516] */
    s0 = 0x1.a09ae00000000p-2f; /* 0x310ec: vldr s0, [pc, #516] */
    s2 = (s16 * s2); /* 0x310f0: vmul.f32 s2, s16, s2 */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x310f4: adds r0, #0x8 */
    s3 = (s16 * s3); /* 0x310f6: vmul.f32 s3, s16, s3 */
    s0 = -s0 + (s16 * s4); /* 0x310fa: vnmls.f32 s0, s16, s4 */
    *(float *)(r0 + (0)) = s2; /* 0x310fe: vstr s2, [r0] */
    s1 = (s16 + s1); /* 0x31102: vadd.f32 s1, s16, s1 */
    *(float *)(r0 + (4)) = s3; /* 0x31106: vstr s3, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x3110a: adds r0, #0x8 */
    *(float *)(r0 + (0)) = s1; /* 0x3110c: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x31110: vstr s0, [r0, #4] */
    s17 = 0x1.b5af940000000p-3f; /* 0x31114: vldr s17, [pc, #480] */
    s0 = s17; /* 0x31118: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, false); /* 0x3111c: bl 0x30a7c <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0xa7c> */
    s1 = 0x1.69fbe80000000p+0f; /* 0x31120: vldr s1, [pc, #472] */
    s16 = (s0 / s1); /* 0x31124: vdiv.f32 s16, s0, s1 */
    s0 = s17; /* 0x31128: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x3112c: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x2c8> */
    s2 = 1.000000e+00f; /* 0x31130: vmov.f32 s2, #1.000000e+00 */
    s1 = 5.000000e-01f; /* 0x31134: vmov.f32 s1, #5.000000e-01 */
    s0 = (s2 - s0); /* 0x31138: vsub.f32 s0, s2, s0 */
    r0 = (uintptr_t)((uint8_t *)state + 196); /* 0x3113c: ldr r0, [pc, #0x1c0] */
    s0 = (s0 * s1); /* 0x3113e: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (0)) = s0; /* 0x31142: vstr s0, [r0] */
    s0 = s17; /* 0x31146: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x3114a: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x2c8> */
    s1 = 1.000000e+00f; /* 0x3114e: vmov.f32 s1, #1.000000e+00 */
    r0 = (uintptr_t)((uint8_t *)state + 196); /* 0x31152: ldr r0, [pc, #0x1ac] */
    s0 = (s1 - s0); /* 0x31154: vsub.f32 s0, s1, s0 */
    s1 = 1.000000e+00f; /* 0x31158: vmov.f32 s1, #1.000000e+00 */
    r4 = r0 + (0xc); /* 0x3115c: add.w r4, r0, #0xc */
    *(float *)(r0 + (4)) = s0; /* 0x31160: vstr s0, [r0, #4] */
    s0 = *(float *)(r0 + (0)); /* 0x31164: vldr s0, [r0] */
    s1 = (s16 + s1); /* 0x31168: vadd.f32 s1, s16, s1 */
    *(float *)(r0 + (8)) = s0; /* 0x3116c: vstr s0, [r0, #8] */
    s0 = s17; /* 0x31170: vmov.f32 s0, s17 */
    *(float *)(r4 + (0)) = s1; /* 0x31174: vstr s1, [r4] */
    s0 = stock_lfo(s0, true); /* 0x31178: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x2c8> */
    s2 = -2.000000e+00f; /* 0x3117c: vmov.f32 s2, #-2.000000e+00 */
    s1 = 1.000000e+00f; /* 0x31180: vmov.f32 s1, #1.000000e+00 */
    s0 = (s0 * s2); /* 0x31184: vmul.f32 s0, s0, s2 */
    s1 = (s1 - s16); /* 0x31188: vsub.f32 s1, s1, s16 */
    *(float *)(r4 + (4)) = s0; /* 0x3118c: vstr s0, [r4, #4] */
    *(float *)(r4 + (8)) = s1; /* 0x31190: vstr s1, [r4, #8] */
    update_tone(); /* 0x31194: bl 0x31d9c <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1d9c> */
    update_presence(); /* 0x31198: bl 0x32284 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x2284> */
    s1 = -0x1.1480d20000000p+0f; /* 0x3119c: vldr s1, [pc, #356] */
    s21 = 0x1.1639a00000000p-1f; /* 0x311a0: vldr s21, [pc, #356] */
    r3 = r4 + (0x88); /* 0x311a4: add.w r3, r4, #0x88 */
    s16 = 0x1.12ce4c0000000p-1f; /* 0x311a8: vldr s16, [pc, #352] */
    s3 = -0x1.fe4b580000000p+0f; /* 0x311ac: vldr s3, [pc, #352] */
    s0 = 0x1.1480d20000000p+0f; /* 0x311b0: vldr s0, [pc, #352] */
    s4 = 0x1.fc9eaa0000000p-1f; /* 0x311b4: vldr s4, [pc, #352] */
    s5 = 0x1.2f7fe80000000p-1f; /* 0x311b8: vldr s5, [pc, #352] */
    r0 = r3 + (0x24); /* 0x311bc: add.w r0, r3, #0x24 */
    s6 = 0x1.f62abc0000000p-2f; /* 0x311c0: vldr s6, [pc, #348] */
    s7 = -0x1.c9e9220000000p+0f; /* 0x311c4: vldr s7, [pc, #348] */
    s8 = 0x1.9a8dd00000000p-1f; /* 0x311c8: vldr s8, [pc, #348] */
    s9 = 0x1.000c8c0000000p+0f; /* 0x311cc: vldr s9, [pc, #348] */
    r2 = r0 + (0x24); /* 0x311d0: add.w r2, r0, #0x24 */
    s2 = 0x1.f7c79c0000000p-4f; /* 0x311d4: vldr s2, [pc, #344] */
    s10 = 0x1.25a0a40000000p-3f; /* 0x311d8: vldr s10, [pc, #344] */
    s11 = 0x1.ba7fc40000000p-11f; /* 0x311dc: vldr s11, [pc, #344] */
    r1 = r0 + (0x48); /* 0x311e0: add.w r1, r0, #0x48 */
    s12 = 0x1.ba12ec0000000p-3f; /* 0x311e4: vldr s12, [pc, #340] */
    s13 = 0x1.46ad6a0000000p-2f; /* 0x311e8: vldr s13, [pc, #340] */
    s14 = 0x1.a5fe680000000p-2f; /* 0x311ec: vldr s14, [pc, #340] */
    s15 = 0x1.a0c4020000000p-2f; /* 0x311f0: vldr s15, [pc, #340] */
    r12 = r0 + (0x6c); /* 0x311f4: add.w r12, r0, #0x6c */
    s17 = 0x1.5567f00000000p-1f; /* 0x311f8: vldr s17, [pc, #336] */
    s18 = 0x1.d13d1e0000000p-1f; /* 0x311fc: vldr s18, [pc, #336] */
    s19 = 0x1.3fef040000000p-1f; /* 0x31200: vldr s19, [pc, #336] */
    r5 = (uintptr_t)((uint8_t *)state + 144); /* 0x31204: ldr r5, [pc, #0x150] */
    s20 = 0x1.b56d960000000p-1f; /* 0x31206: vldr s20, [pc, #340] */
    *(float *)(r3 + (0)) = s21; /* 0x3120a: vstr s21, [r3] */
    r4 = r0 + (0x90); /* 0x3120e: add.w r4, r0, #0x90 */
    s21 = -0x1.c7c6a40000000p-2f; /* 0x31212: vldr s21, [pc, #332] */
    *(float *)(r3 + (4)) = s1; /* 0x31216: vstr s1, [r3, #4] */
    s22 = 0x1.f5ef060000000p-8f; /* 0x3121a: vldr s22, [pc, #328] */
    *(float *)(r3 + (8)) = s16; /* 0x3121e: vstr s16, [r3, #8] */
    s16 = -0x1.4b656c0000000p+0f; /* 0x31222: vldr s16, [pc, #324] */
    r3 = r5 + (0x8); /* 0x31226: add.w r3, r5, #0x8 */
    r6 = r3 - (0x28); /* 0x3122a: sub.w r6, r3, #0x28 */
    *(float *)(r6 + (0)) = s3; /* 0x3122e: vstr s3, [r6] */
    s3 = 0x1.37f8e60000000p-2f; /* 0x31232: vldr s3, [pc, #312] */
    *(float *)(r6 + (4)) = s4; /* 0x31236: vstr s4, [r6, #4] */
    *(float *)(r0 + (0)) = s5; /* 0x3123a: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x3123e: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s6; /* 0x31242: vstr s6, [r0, #8] */
    r0 = r3 - (0x20); /* 0x31246: sub.w r0, r3, #0x20 */
    *(float *)(r0 + (0)) = s7; /* 0x3124a: vstr s7, [r0] */
    *(float *)(r0 + (4)) = s8; /* 0x3124e: vstr s8, [r0, #4] */
    *(float *)(r2 + (0)) = s9; /* 0x31252: vstr s9, [r2] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x31256: adds r0, #0x8 */
    *(float *)(r2 + (4)) = s1; /* 0x31258: vstr s1, [r2, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x3125c: vstr s2, [r2, #8] */
    *(float *)(r0 + (0)) = s10; /* 0x31260: vstr s10, [r0] */
    *(float *)(r0 + (4)) = s11; /* 0x31264: vstr s11, [r0, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x31268: vstr s0, [r1] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x3126c: adds r0, #0x8 */
    *(float *)(r1 + (4)) = s12; /* 0x3126e: vstr s12, [r1, #4] */
    *(float *)(r1 + (8)) = s13; /* 0x31272: vstr s13, [r1, #8] */
    *(float *)(r0 + (0)) = s14; /* 0x31276: vstr s14, [r0] */
    *(float *)(r0 + (4)) = s15; /* 0x3127a: vstr s15, [r0, #4] */
    *(float *)(r12 + (0)) = s0; /* 0x3127e: vstr s0, [r12] */
    *(float *)(r12 + (4)) = s17; /* 0x31282: vstr s17, [r12, #4] */
    *(float *)(r12 + (8)) = s18; /* 0x31286: vstr s18, [r12, #8] */
    *(float *)(r5 + (0)) = s19; /* 0x3128a: vstr s19, [r5] */
    *(float *)(r5 + (4)) = s20; /* 0x3128e: vstr s20, [r5, #4] */
    *(float *)(r4 + (0)) = s0; /* 0x31292: vstr s0, [r4] */
    *(float *)(r4 + (4)) = s21; /* 0x31296: vstr s21, [r4, #4] */
    *(float *)(r4 + (8)) = s22; /* 0x3129a: vstr s22, [r4, #8] */
    *(float *)(r3 + (0)) = s16; /* 0x3129e: vstr s16, [r3] */
    *(float *)(r3 + (4)) = s3; /* 0x312a2: vstr s3, [r3, #4] */
    return; /* 0x312aa: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    uintptr_t lr = 0, r0 = (uintptr_t)data, r1 = count, r10 = 0, r11 = 0, r12 = 0, r2 = (uintptr_t)knob, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    _Alignas(8) float scratch[9];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x31374: ldr r0, [pc, #0x3fc] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x31376: subs r7, r1, #0x0 */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x31378: ldr r5, [pc, #0x3fc] */
    r3 = *(uint16_t *)(r2 + (0)); /* 0x31380: ldrh r3, [r2] */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 2048); /* 0x31382: ldr r1, [pc, #0x3f8] */
    s27 = 0x0.0p+0f; /* 0x31384: vldr s27, [pc, #1016] */
    r3 = r0 + ((r3 << 2)); /* 0x31388: add.w r3, r0, r3, lsl #2 */
    r8 = (uintptr_t)on; /* 0x3138c: ldr.w r8, [sp, #0x90] */
    r4 = 0x0; /* 0x31390: mov.w r4, #0x0 */
    s0 = *(float *)(r3 + (0)); /* 0x31394: vldr s0, [r3] */
    *(float *)(r5 + (16)) = s0; /* 0x31398: vstr s0, [r5, #16] */
    r3 = *(uint16_t *)(r2 + (2)); /* 0x3139c: ldrh r3, [r2, #0x2] */
    r0 = r0 + ((r3 << 2)); /* 0x3139e: add.w r0, r0, r3, lsl #2 */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x313a2: ldr r3, [pc, #0x3e0] */
    s0 = *(float *)(r0 + (0)); /* 0x313a4: vldr s0, [r0] */
    *(float *)(r5 + (24)) = s0; /* 0x313a8: vstr s0, [r5, #24] */
    r0 = *(uint16_t *)(r2 + (4)); /* 0x313ac: ldrh r0, [r2, #0x4] */
    s1 = *(float *)(r1 + (0)); /* 0x313ae: vldr s1, [r1] */
    s0 = from_bits(r0); /* 0x313b2: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x313b6: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x313ba: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (32)) = s0; /* 0x313be: vstr s0, [r5, #32] */
    r0 = *(uint16_t *)(r2 + (6)); /* 0x313c2: ldrh r0, [r2, #0x6] */
    r0 = r3 + ((r0 << 2)); /* 0x313c4: add.w r0, r3, r0, lsl #2 */
    s0 = *(float *)(r0 + (0)); /* 0x313c8: vldr s0, [r0] */
    *(float *)(r5 + (40)) = s0; /* 0x313cc: vstr s0, [r5, #40] */
    r0 = *(uint16_t *)(r2 + (8)); /* 0x313d0: ldrh r0, [r2, #0x8] */
    s0 = from_bits(r0); /* 0x313d2: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x313d6: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x313da: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (48)) = s0; /* 0x313de: vstr s0, [r5, #48] */
    r0 = *(uint16_t *)(r2 + (10)); /* 0x313e2: ldrh r0, [r2, #0xa] */
    s0 = from_bits(r0); /* 0x313e4: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x313e8: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x313ec: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (56)) = s0; /* 0x313f0: vstr s0, [r5, #56] */
    if (z || n != v) { return; } /* 0x313fe: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s19 = 0x1.a36e2e0000000p-14f; /* 0x31402: vldr s19, [pc, #900] */
    s23 = 0x1.f323640000000p-2f; /* 0x31406: vldr s23, [pc, #900] */
    s24 = -0x1.f323640000000p-2f; /* 0x3140a: vldr s24, [pc, #900] */
    s25 = 0x1.cde0de0000000p-2f; /* 0x3140e: vldr s25, [pc, #900] */
    s26 = -0x1.e646ca0000000p-1f; /* 0x31412: vldr s26, [pc, #900] */
    s22 = 0x1.a09ae00000000p-2f; /* 0x31416: vldr s22, [pc, #900] */
L3141c:
    s0 = *(float *)(r5 + (36)); /* 0x3141c: vldr s0, [r5, #36] */
    s1 = *(float *)(r5 + (32)); /* 0x31420: vldr s1, [r5, #32] */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x31424: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31428: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31456; } /* 0x3142c: beq 0x31456 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1456> */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x3142e: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31432: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31448; } /* 0x31436: ble 0x31448 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1448> */
    s0 = (s0 + s19); /* 0x31438: vadd.f32 s0, s0, s19 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x3143c: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31440: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3145a; } /* 0x31444: ble 0x3145a <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x145a> */
    goto L31456; /* 0x31446: b 0x31456 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1456> */
L31448:
    s0 = (s0 - s19); /* 0x31448: vsub.f32 s0, s0, s19 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x3144c: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31450: vmrs APSR_nzcv, fpscr */
    if (c) { goto L3145a; } /* 0x31454: bhs 0x3145a <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x145a> */
L31456:
    s0 = s1; /* 0x31456: vmov.f32 s0, s1 */
L3145a:
    *(float *)(r5 + (36)) = s0; /* 0x3145a: vstr s0, [r5, #36] */
    s0 = *(float *)(r5 + (52)); /* 0x3145e: vldr s0, [r5, #52] */
    s4 = *(float *)(r5 + (48)); /* 0x31462: vldr s4, [r5, #48] */
    fn = s0 < s4; fz = s0 == s4; fv = (s0 != s0) || (s4 != s4); fc = s0 >= s4 || fv; /* 0x31466: vcmp.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3146a: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31498; } /* 0x3146e: beq 0x31498 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1498> */
    fn = s4 < s0; fz = s4 == s0; fv = (s4 != s4) || (s0 != s0); fc = s4 >= s0 || fv; /* 0x31470: vcmpe.f32 s4, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31474: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3148a; } /* 0x31478: ble 0x3148a <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x148a> */
    s0 = (s0 + s19); /* 0x3147a: vadd.f32 s0, s0, s19 */
    fn = s0 < s4; fz = s0 == s4; fv = (s0 != s0) || (s4 != s4); fc = s0 >= s4 || fv; /* 0x3147e: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31482: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3149c; } /* 0x31486: ble 0x3149c <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x149c> */
    goto L31498; /* 0x31488: b 0x31498 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1498> */
L3148a:
    s0 = (s0 - s19); /* 0x3148a: vsub.f32 s0, s0, s19 */
    fn = s0 < s4; fz = s0 == s4; fv = (s0 != s0) || (s4 != s4); fc = s0 >= s4 || fv; /* 0x3148e: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31492: vmrs APSR_nzcv, fpscr */
    if (c) { goto L3149c; } /* 0x31496: bhs 0x3149c <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x149c> */
L31498:
    s0 = s4; /* 0x31498: vmov.f32 s0, s4 */
L3149c:
    *(float *)(r5 + (52)) = s0; /* 0x3149c: vstr s0, [r5, #52] */
    s1 = *(float *)(r5 + (60)); /* 0x314a0: vldr s1, [r5, #60] */
    s3 = *(float *)(r5 + (56)); /* 0x314a4: vldr s3, [r5, #56] */
    fn = s1 < s3; fz = s1 == s3; fv = (s1 != s1) || (s3 != s3); fc = s1 >= s3 || fv; /* 0x314a8: vcmp.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314ac: vmrs APSR_nzcv, fpscr */
    if (z) { goto L314da; } /* 0x314b0: beq 0x314da <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x14da> */
    fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; /* 0x314b2: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314b6: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314cc; } /* 0x314ba: ble 0x314cc <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x14cc> */
    s2 = (s1 + s19); /* 0x314bc: vadd.f32 s2, s1, s19 */
    fn = s2 < s3; fz = s2 == s3; fv = (s2 != s2) || (s3 != s3); fc = s2 >= s3 || fv; /* 0x314c0: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314c4: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314de; } /* 0x314c8: ble 0x314de <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x14de> */
    goto L314da; /* 0x314ca: b 0x314da <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x14da> */
L314cc:
    s2 = (s1 - s19); /* 0x314cc: vsub.f32 s2, s1, s19 */
    fn = s2 < s3; fz = s2 == s3; fv = (s2 != s2) || (s3 != s3); fc = s2 >= s3 || fv; /* 0x314d0: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314d4: vmrs APSR_nzcv, fpscr */
    if (c) { goto L314de; } /* 0x314d8: bhs 0x314de <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x14de> */
L314da:
    s2 = s3; /* 0x314da: vmov.f32 s2, s3 */
L314de:
    *(float *)(r5 + (60)) = s2; /* 0x314de: vstr s2, [r5, #60] */
    r0 = *(uint8_t *)(r8 + (0)); /* 0x314e2: ldrb.w r0, [r8] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x314e6: cmp r0, #0x0 */
    if (z) { goto L31d7c; } /* 0x314e8: beq.w 0x31d7c <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1d7c> */
    r0 = (uintptr_t)data; /* 0x314ec: ldr r0, [sp, #0x5c] */
    s5 = *(float *)(r5 + (20)); /* 0x314ee: vldr s5, [r5, #20] */
    s1 = *(float *)(r5 + (16)); /* 0x314f2: vldr s1, [r5, #16] */
    r6 = r0 + ((r4 << 2)); /* 0x314f6: add.w r6, r0, r4, lsl #2 */
    s16 = *(float *)(r6 + (0)); /* 0x314fa: vldr s16, [r6] */
    fn = s5 < s1; fz = s5 == s1; fv = (s5 != s5) || (s1 != s1); fc = s5 >= s1 || fv; /* 0x314fe: vcmp.f32 s5, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31502: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31536; } /* 0x31506: beq 0x31536 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1536> */
    s5 = s22; /* 0x31508: vmov.f32 s5, s22 */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x3150c: ldr r0, [pc, #0x290] */
    s6 = (s1 * s23); /* 0x3150e: vmul.f32 s6, s1, s23 */
    *(float *)(r5 + (20)) = s1; /* 0x31512: vstr s1, [r5, #20] */
    s7 = (s1 * s24); /* 0x31516: vmul.f32 s7, s1, s24 */
    s5 = -s5 + (s1 * s26); /* 0x3151a: vnmls.f32 s5, s1, s26 */
    s1 = (s1 + s25); /* 0x3151e: vadd.f32 s1, s1, s25 */
    *(float *)(r0 + (0)) = s6; /* 0x31522: vstr s6, [r0] */
    r1 = r0 + (0x8); /* 0x31526: add.w r1, r0, #0x8 */
    *(float *)(r0 + (4)) = s7; /* 0x3152a: vstr s7, [r0, #4] */
    *(float *)(r1 + (0)) = s1; /* 0x3152e: vstr s1, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x31532: vstr s5, [r1, #4] */
L31536:
    fn = s2 < s3; fz = s2 == s3; fv = (s2 != s2) || (s3 != s3); fc = s2 >= s3 || fv; /* 0x31536: vcmp.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3153a: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L3155c; } /* 0x3153e: bne 0x3155c <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x155c> */
    s2 = *(float *)(r5 + (44)); /* 0x31540: vldr s2, [r5, #44] */
    s1 = *(float *)(r5 + (40)); /* 0x31544: vldr s1, [r5, #40] */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x31548: vcmp.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3154c: vmrs APSR_nzcv, fpscr */
    if (z) { fn = s0 < s4; fz = s0 == s4; fv = (s0 != s0) || (s4 != s4); fc = s0 >= s4 || fv; } /* 0x31552: vcmpeq.f32 s0, s4 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x31556: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L31568; } /* 0x3155a: beq 0x31568 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1568> */
L3155c:
    s0 = *(float *)(r5 + (40)); /* 0x3155c: vldr s0, [r5, #40] */
    *(float *)(r5 + (44)) = s0; /* 0x31560: vstr s0, [r5, #44] */
    update_tone(); /* 0x31564: bl 0x31d9c <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1d9c> */
L31568:
    s1 = *(float *)(r5 + (28)); /* 0x31568: vldr s1, [r5, #28] */
    s0 = *(float *)(r5 + (24)); /* 0x3156c: vldr s0, [r5, #24] */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x31570: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31574: vmrs APSR_nzcv, fpscr */
    if (!z) { *(float *)(r5 + (28)) = s0; } /* 0x3157a: vstrne s0, [r5, #28] */
    if (!z) { update_presence(); } /* 0x3157e: blne 0x32284 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x2284> */
    r0 = (uintptr_t)((uint8_t *)state + 172); /* 0x31582: ldr r0, [pc, #0x220] */
    r1 = (uintptr_t)((uint8_t *)state + 88); /* 0x31584: ldr r1, [pc, #0x220] */
    *(float *)(r0 + (0)) = s16; /* 0x31586: vstr s16, [r0] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x3158a: adds r0, #0x30 */
    r10 = r1 - (0x10); /* 0x3158c: sub.w r10, r1, #0x10 */
    r3 = r1 + (0x8); /* 0x31590: add.w r3, r1, #0x8 */
    lr = r1 - (0x8); /* 0x31594: sub.w lr, r1, #0x8 */
    r12 = r0 - (0x18); /* 0x31598: sub.w r12, r0, #0x18 */
    r2 = r0 + (0xc); /* 0x3159c: add.w r2, r0, #0xc */
    r9 = r0 - (0xc); /* 0x315a0: sub.w r9, r0, #0xc */
    s3 = 0x1.3333340000000p-1f; /* 0x315a4: vldr s3, [pc, #516] */
    r11 = r0 - (0x3c); /* 0x315a8: sub.w r11, r0, #0x3c */
    s0 = *(float *)(r11 + (0)); /* 0x315ac: vldr s0, [r11] */
    s9 = *(float *)(r11 + (4)); /* 0x315b0: vldr s9, [r11, #4] */
    r11 = r0 - (0x30); /* 0x315b4: sub.w r11, r0, #0x30 */
    s0 = (s16 * s0); /* 0x315b8: vmul.f32 s0, s16, s0 */
    s7 = *(float *)(r11 + (8)); /* 0x315bc: vldr s7, [r11, #8] */
    r11 = r0 - (0x3c); /* 0x315c0: sub.w r11, r0, #0x3c */
    s8 = *(float *)(r11 + (8)); /* 0x315c4: vldr s8, [r11, #8] */
    r11 = r1 - (0x18); /* 0x315c8: sub.w r11, r1, #0x18 */
    s6 = *(float *)(r11 + (0)); /* 0x315cc: vldr s6, [r11] */
    s5 = *(float *)(r11 + (4)); /* 0x315d0: vldr s5, [r11, #4] */
    r11 = r0 - (0x30); /* 0x315d4: sub.w r11, r0, #0x30 */
    s2 = *(float *)(r11 + (4)); /* 0x315d8: vldr s2, [r11, #4] */
    r11 = r0 - (0x24); /* 0x315dc: sub.w r11, r0, #0x24 */
    s0 = s0 + (s2 * s9); /* 0x315e0: vmla.f32 s0, s2, s9 */
    s1 = *(float *)(r11 + (4)); /* 0x315e4: vldr s1, [r11, #4] */
    s4 = *(float *)(r11 + (8)); /* 0x315e8: vldr s4, [r11, #8] */
    s0 = s0 + (s7 * s8); /* 0x315ec: vmla.f32 s0, s7, s8 */
    s0 = s0 - (s1 * s6); /* 0x315f0: vmls.f32 s0, s1, s6 */
    s0 = s0 - (s4 * s5); /* 0x315f4: vmls.f32 s0, s4, s5 */
    *(float *)(r11 + (0)) = s0; /* 0x315f8: vstr s0, [r11] */
    r11 = r0 - (0x30); /* 0x315fc: sub.w r11, r0, #0x30 */
    *(float *)(r11 + (8)) = s2; /* 0x31600: vstr s2, [r11, #8] */
    *(float *)(r11 + (4)) = s16; /* 0x31604: vstr s16, [r11, #4] */
    r11 = r0 - (0x24); /* 0x31608: sub.w r11, r0, #0x24 */
    *(float *)(r11 + (8)) = s1; /* 0x3160c: vstr s1, [r11, #8] */
    *(float *)(r11 + (4)) = s0; /* 0x31610: vstr s0, [r11, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x31614: vstr s0, [r1] */
    s2 = *(float *)(r10 + (0)); /* 0x31618: vldr s2, [r10] */
    s7 = *(float *)(r10 + (4)); /* 0x3161c: vldr s7, [r10, #4] */
    s6 = *(float *)(r1 + (4)); /* 0x31620: vldr s6, [r1, #4] */
    s2 = (s0 * s2); /* 0x31624: vmul.f32 s2, s0, s2 */
    s1 = *(float *)(r3 + (4)); /* 0x31628: vldr s1, [r3, #4] */
    s5 = *(float *)(lr + (4)); /* 0x3162c: vldr s5, [lr, #4] */
    s4 = *(float *)(lr + (0)); /* 0x31630: vldr s4, [lr] */
    s2 = s2 + (s6 * s7); /* 0x31634: vmla.f32 s2, s6, s7 */
    s2 = s2 - (s1 * s5); /* 0x31638: vmls.f32 s2, s1, s5 */
    s1 = (s2 / s4); /* 0x3163c: vdiv.f32 s1, s2, s4 */
    *(float *)(r3 + (0)) = s1; /* 0x31640: vstr s1, [r3] */
    *(float *)(r1 + (4)) = s0; /* 0x31644: vstr s0, [r1, #4] */
    *(float *)(r3 + (4)) = s1; /* 0x31648: vstr s1, [r3, #4] */
    *(float *)(r0 + (0)) = s1; /* 0x3164c: vstr s1, [r0] */
    s0 = *(float *)(r12 + (0)); /* 0x31650: vldr s0, [r12] */
    s11 = *(float *)(r12 + (4)); /* 0x31654: vldr s11, [r12, #4] */
    s5 = *(float *)(r0 + (4)); /* 0x31658: vldr s5, [r0, #4] */
    s0 = (s1 * s0); /* 0x3165c: vmul.f32 s0, s1, s0 */
    s10 = *(float *)(r12 + (8)); /* 0x31660: vldr s10, [r12, #8] */
    s9 = *(float *)(r0 + (8)); /* 0x31664: vldr s9, [r0, #8] */
    s8 = *(float *)(r9 + (4)); /* 0x31668: vldr s8, [r9, #4] */
    s0 = s0 + (s5 * s11); /* 0x3166c: vmla.f32 s0, s5, s11 */
    s4 = *(float *)(r2 + (4)); /* 0x31670: vldr s4, [r2, #4] */
    s2 = *(float *)(r2 + (8)); /* 0x31674: vldr s2, [r2, #8] */
    s7 = *(float *)(r9 + (8)); /* 0x31678: vldr s7, [r9, #8] */
    s6 = *(float *)(r9 + (0)); /* 0x3167c: vldr s6, [r9] */
    s0 = s0 + (s9 * s10); /* 0x31680: vmla.f32 s0, s9, s10 */
    s0 = s0 - (s4 * s8); /* 0x31684: vmls.f32 s0, s4, s8 */
    s0 = s0 - (s2 * s7); /* 0x31688: vmls.f32 s0, s2, s7 */
    s2 = (s0 / s6); /* 0x3168c: vdiv.f32 s2, s0, s6 */
    *(float *)(r2 + (0)) = s2; /* 0x31690: vstr s2, [r2] */
    *(float *)(r0 + (8)) = s5; /* 0x31694: vstr s5, [r0, #8] */
    s29 = (s2 * s3); /* 0x31698: vmul.f32 s29, s2, s3 */
    *(float *)(r0 + (4)) = s1; /* 0x3169c: vstr s1, [r0, #4] */
    *(float *)(r2 + (8)) = s4; /* 0x316a0: vstr s4, [r2, #8] */
    *(float *)(r2 + (4)) = s2; /* 0x316a4: vstr s2, [r2, #4] */
    *(float *)(r5 + (0)) = s29; /* 0x316a8: vstr s29, [r5] */
    s0 = *(float *)(r5 + (4)); /* 0x316ac: vldr s0, [r5, #4] */
    s20 = 3.000000e+00f; /* 0x316b0: vmov.f32 s20, #3.000000e+00 */
    s28 = 2.000000e+00f; /* 0x316b4: vmov.f32 s28, #2.000000e+00 */
    s5 = (s29 - s0); /* 0x316b8: vsub.f32 s5, s29, s0 */
    s6 = s0; /* 0x316bc: vmov.f32 s6, s0 */
    *(float *)(sp + (0)) = s0; /* 0x316c0: vstr s0, [sp] */
    s21 = 0x1.0000000000000p-10f; /* 0x316c4: vldr s21, [pc, #232] */
    s1 = (s5 / s20); /* 0x316c8: vdiv.f32 s1, s5, s20 */
    s5 = s0; /* 0x316cc: vmov.f32 s5, s0 */
    r0 = 0x0; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x316d0: movs r0, #0x0 */
    r3 = sp; /* 0x316d2: mov r3, sp */
    s18 = 1.000000e+00f; /* 0x316d4: vmov.f32 s18, #1.000000e+00 */
    s2 = -1.000000e+00f; /* 0x316d8: vmov.f32 s2, #-1.000000e+00 */
    s3 = -6.000000e+00f; /* 0x316dc: vmov.f32 s3, #-6.000000e+00 */
    s4 = -7.000000e+00f; /* 0x316e0: vmov.f32 s4, #-7.000000e+00 */
    s17 = s27; /* 0x316e4: vmov.f32 s17, s27 */
    r2 = sp + (0x10); /* 0x316e8: add r2, sp, #0x10 */
    s5 = s5 + (s1 * s28); /* 0x316ea: vmla.f32 s5, s1, s28 */
    s6 = s6 + (s1 * s20); /* 0x316ee: vmla.f32 s6, s1, s20 */
    s0 = (s0 + s1); /* 0x316f2: vadd.f32 s0, s0, s1 */
    *(float *)(sp + (4)) = s0; /* 0x316f6: vstr s0, [sp, #4] */
    *(float *)(sp + (8)) = s5; /* 0x316fa: vstr s5, [sp, #8] */
    *(float *)(sp + (12)) = s6; /* 0x316fe: vstr s6, [sp, #12] */
L31704:
    r1 = r3 + ((r0 << 2)); /* 0x31704: add.w r1, r3, r0, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x31708: vldr s0, [r1] */
    r1 = to_bits(s0); /* 0x3170c: vmov r1, s0 */
    fn = s17 < s0; fz = s17 == s0; fv = (s17 != s17) || (s0 != s0); fc = s17 >= s0 || fv; /* 0x31710: vcmpe.f32 s17, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31714: vmrs APSR_nzcv, fpscr */
    s1 = -s0; /* 0x31718: vneg.f32 s1, s0 */
    s1 = (!z && n == v) ? s1 : s0; /* 0x3171c: vselgt.f32 s1, s1, s0 */
    flags_sub(r1, 0x3f800000, &n, &z, &c, &v); /* 0x31720: cmp.w r1, #0x3f800000 */
    if (n == v) { r1 = r2 + ((r0 << 2)); } /* 0x31726: addge.w r1, r2, r0, lsl #2 */
    if (n == v) { *(float *)(r1 + (0)) = s18; } /* 0x3172a: vstrge s18, [r1] */
    if (n == v) { goto L3180a; } /* 0x3172e: bge 0x3180a <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x180a> */
    r1 = to_bits(s0); /* 0x31730: vmov r1, s0 */
    flags_add(r1, 0x40800000, &n, &z, &c, &v); /* 0x31734: cmn.w r1, #0x40800000 */
    if (c) { r1 = r2 + ((r0 << 2)); } /* 0x3173a: addhs.w r1, r2, r0, lsl #2 */
    if (c) { *(float *)(r1 + (0)) = s2; } /* 0x3173e: vstrhs s2, [r1] */
    if (c) { goto L3180a; } /* 0x31742: bhs 0x3180a <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x180a> */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x31744: vcmpe.f32 s0, #0 */
    r1 = r2 + ((r0 << 2)); /* 0x31748: add.w r1, r2, r0, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3174c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L317ce; } /* 0x31750: ble 0x317ce <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x17ce> */
    s1 = (s1 * s3); /* 0x31752: vmul.f32 s1, s1, s3 */
    s0 = s18; /* 0x31756: vmov.f32 s0, s18 */
    s0 = s0 + (s1 * s21); /* 0x3175a: vmla.f32 s0, s1, s21 */
    s0 = (s0 * s0); /* 0x3175e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31762: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31766: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3176a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3176e: vmul.f32 s0, s0, s0 */
    goto L317b4; /* 0x31772: b 0x317b4 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x17b4> */
L317b4:
    s0 = (s0 * s0); /* 0x317b4: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x317b8: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x317bc: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x317c0: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x317c4: vmul.f32 s0, s0, s0 */
    s0 = (s18 - s0); /* 0x317c8: vsub.f32 s0, s18, s0 */
    goto L31806; /* 0x317cc: b 0x31806 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1806> */
L317ce:
    s1 = (s1 * s4); /* 0x317ce: vmul.f32 s1, s1, s4 */
    s0 = s18; /* 0x317d2: vmov.f32 s0, s18 */
    s0 = s0 + (s1 * s21); /* 0x317d6: vmla.f32 s0, s1, s21 */
    s0 = (s0 * s0); /* 0x317da: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x317de: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x317e2: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x317e6: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x317ea: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x317ee: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x317f2: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x317f6: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x317fa: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x317fe: vmul.f32 s0, s0, s0 */
    s0 = (s0 - s18); /* 0x31802: vsub.f32 s0, s0, s18 */
L31806:
    *(float *)(r1 + (0)) = s0; /* 0x31806: vstr s0, [r1] */
L3180a:
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x3180a: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x3180c: cmp r0, #0x4 */
    if (n != v) { goto L31704; } /* 0x3180e: blt.w 0x31704 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1704> */
    r2 = 0x90; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x31812: movs r2, #0x90 */
    s16 = s17; /* 0x31814: vmov.f32 s16, s17 */
    r1 = (uintptr_t)((uint8_t *)state + 560); /* 0x31818: ldr r1, [pc, #0x3f8] */
    r10 = r1; /* 0x3181a: mov r10, r1 */
    r0 = r10 + (0x10); /* 0x3181c: add.w r0, r10, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x31820: bl 0x300b2 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0xb2> */
    s0 = *(float *)(sp + (16)); /* 0x31824: vldr s0, [sp, #16] */
    r9 = (uintptr_t)((const uint8_t *)stock_constants + 2052); /* 0x31828: ldr.w r9, [pc, #0x3ec] */
    r0 = 0x27; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x3182c: movs r0, #0x27 */
    *(float *)(r10 + (12)) = s0; /* 0x3182e: vstr s0, [r10, #12] */
    s0 = *(float *)(sp + (20)); /* 0x31832: vldr s0, [sp, #20] */
    *(float *)(r10 + (8)) = s0; /* 0x31836: vstr s0, [r10, #8] */
    s0 = *(float *)(sp + (24)); /* 0x3183a: vldr s0, [sp, #24] */
    *(float *)(r10 + (4)) = s0; /* 0x3183e: vstr s0, [r10, #4] */
    s0 = *(float *)(sp + (28)); /* 0x31842: vldr s0, [sp, #28] */
    *(float *)(r10 + (0)) = s0; /* 0x31846: vstr s0, [r10] */
L3184c:
    r2 = r10 + ((r0 << 2)); /* 0x3184c: add.w r2, r10, r0, lsl #2 */
    r1 = r9 + ((r0 << 2)); /* 0x31850: add.w r1, r9, r0, lsl #2 */
    s3 = *(float *)(r2 + (0)); /* 0x31854: vldr s3, [r2] */
    s2 = *(float *)(r1 + (0)); /* 0x31858: vldr s2, [r1] */
    s1 = *(float *)(r2 + (-4)); /* 0x3185c: vldr s1, [r2, #-4] */
    s0 = *(float *)(r1 + (-4)); /* 0x31860: vldr s0, [r1, #-4] */
    s16 = s16 + (s2 * s3); /* 0x31864: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x31868: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x3186a: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x3186e: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L3184c; } /* 0x31872: bgt 0x3184c <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x184c> */
    r1 = (uintptr_t)((uint8_t *)state + 276); /* 0x31874: ldr r1, [pc, #0x3a4] */
    *(float *)(r5 + (4)) = s29; /* 0x31876: vstr s29, [r5, #4] */
    r2 = r1 - (0x20); /* 0x3187a: sub.w r2, r1, #0x20 */
    *(float *)(r1 + (0)) = s16; /* 0x3187e: vstr s16, [r1] */
    s0 = *(float *)(r2 + (0)); /* 0x31882: vldr s0, [r2] */
    s13 = *(float *)(r2 + (4)); /* 0x31886: vldr s13, [r2, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x3188a: vldr s2, [r1, #4] */
    s0 = (s16 * s0); /* 0x3188e: vmul.f32 s0, s16, s0 */
    s12 = *(float *)(r2 + (8)); /* 0x31892: vldr s12, [r2, #8] */
    s1 = *(float *)(r1 + (8)); /* 0x31896: vldr s1, [r1, #8] */
    s11 = *(float *)(r2 + (12)); /* 0x3189a: vldr s11, [r2, #12] */
    s0 = s0 + (s2 * s13); /* 0x3189e: vmla.f32 s0, s2, s13 */
    s10 = *(float *)(r1 + (12)); /* 0x318a2: vldr s10, [r1, #12] */
    r0 = r1 + (0x10); /* 0x318a6: add.w r0, r1, #0x10 */
    r3 = r0 - (0x20); /* 0x318aa: sub.w r3, r0, #0x20 */
    s4 = *(float *)(r0 + (4)); /* 0x318ae: vldr s4, [r0, #4] */
    s9 = *(float *)(r3 + (4)); /* 0x318b2: vldr s9, [r3, #4] */
    s0 = s0 + (s1 * s12); /* 0x318b6: vmla.f32 s0, s1, s12 */
    s8 = *(float *)(r3 + (8)); /* 0x318ba: vldr s8, [r3, #8] */
    s5 = *(float *)(r0 + (8)); /* 0x318be: vldr s5, [r0, #8] */
    s3 = *(float *)(r0 + (12)); /* 0x318c2: vldr s3, [r0, #12] */
    s7 = *(float *)(r3 + (12)); /* 0x318c6: vldr s7, [r3, #12] */
    s6 = *(float *)(r3 + (0)); /* 0x318ca: vldr s6, [r3] */
    s0 = s0 + (s10 * s11); /* 0x318ce: vmla.f32 s0, s10, s11 */
    s0 = s0 - (s4 * s9); /* 0x318d2: vmls.f32 s0, s4, s9 */
    s0 = s0 - (s5 * s8); /* 0x318d6: vmls.f32 s0, s5, s8 */
    s0 = s0 - (s3 * s7); /* 0x318da: vmls.f32 s0, s3, s7 */
    s3 = (s0 / s6); /* 0x318de: vdiv.f32 s3, s0, s6 */
    *(float *)(r0 + (0)) = s3; /* 0x318e2: vstr s3, [r0] */
    *(float *)(r1 + (12)) = s1; /* 0x318e6: vstr s1, [r1, #12] */
    *(float *)(r1 + (8)) = s2; /* 0x318ea: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s16; /* 0x318ee: vstr s16, [r1, #4] */
    *(float *)(r0 + (12)) = s5; /* 0x318f2: vstr s5, [r0, #12] */
    *(float *)(r0 + (8)) = s4; /* 0x318f6: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s3; /* 0x318fa: vstr s3, [r0, #4] */
    s0 = *(float *)(r5 + (36)); /* 0x318fe: vldr s0, [r5, #36] */
    s16 = (s3 * s0); /* 0x31902: vmul.f32 s16, s3, s0 */
    *(float *)(r5 + (8)) = s16; /* 0x31906: vstr s16, [r5, #8] */
    s0 = *(float *)(r5 + (12)); /* 0x3190a: vldr s0, [r5, #12] */
    s3 = 0x1.99999a0000000p-1f; /* 0x3190e: vldr s3, [pc, #784] */
    s2 = -0x1.99999a0000000p-1f; /* 0x31912: vldr s2, [pc, #784] */
    s4 = (s16 - s0); /* 0x31916: vsub.f32 s4, s16, s0 */
    s5 = s0; /* 0x3191a: vmov.f32 s5, s0 */
    *(float *)(sp + (0)) = s0; /* 0x3191e: vstr s0, [sp] */
    r12 = 0x3f4ccccdu; /* 0x31922: ldr.w r12, [pc, #0x304] */
    r0 = 0x0; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x31926: movs r0, #0x0 */
    s1 = (s4 / s20); /* 0x31928: vdiv.f32 s1, s4, s20 */
    s4 = s0; /* 0x3192c: vmov.f32 s4, s0 */
    r10 = 0xbf4ccccdu; /* 0x31930: ldr.w r10, [pc, #0x2f8] */
    r2 = sp + (0x10); /* 0x31934: add r2, sp, #0x10 */
    r3 = sp; /* 0x31936: mov r3, sp */
    s4 = s4 + (s1 * s28); /* 0x31938: vmla.f32 s4, s1, s28 */
    s5 = s5 + (s1 * s20); /* 0x3193c: vmla.f32 s5, s1, s20 */
    s0 = (s0 + s1); /* 0x31940: vadd.f32 s0, s0, s1 */
    *(float *)(sp + (4)) = s0; /* 0x31944: vstr s0, [sp, #4] */
    *(float *)(sp + (8)) = s4; /* 0x31948: vstr s4, [sp, #8] */
    *(float *)(sp + (12)) = s5; /* 0x3194c: vstr s5, [sp, #12] */
L31950:
    r1 = r3 + ((r0 << 2)); /* 0x31950: add.w r1, r3, r0, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x31954: vldr s0, [r1] */
    r1 = to_bits(s0); /* 0x31958: vmov r1, s0 */
    fn = s17 < s0; fz = s17 == s0; fv = (s17 != s17) || (s0 != s0); fc = s17 >= s0 || fv; /* 0x3195c: vcmpe.f32 s17, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31960: vmrs APSR_nzcv, fpscr */
    s1 = -s0; /* 0x31964: vneg.f32 s1, s0 */
    s1 = (!z && n == v) ? s1 : s0; /* 0x31968: vselgt.f32 s1, s1, s0 */
    flags_sub(r1, r12, &n, &z, &c, &v); /* 0x3196c: cmp r1, r12 */
    if (n == v) { r1 = r2 + ((r0 << 2)); } /* 0x31970: addge.w r1, r2, r0, lsl #2 */
    if (n == v) { *(float *)(r1 + (0)) = s3; } /* 0x31974: vstrge s3, [r1] */
    if (n == v) { goto L31a1c; } /* 0x31978: bge 0x31a1c <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1a1c> */
    r1 = to_bits(s0); /* 0x3197a: vmov r1, s0 */
    flags_sub(r1, r10, &n, &z, &c, &v); /* 0x3197e: cmp r1, r10 */
    if (c) { r1 = r2 + ((r0 << 2)); } /* 0x31982: addhs.w r1, r2, r0, lsl #2 */
    if (c) { *(float *)(r1 + (0)) = s2; } /* 0x31986: vstrhs s2, [r1] */
    if (c) { goto L31a1c; } /* 0x3198a: bhs 0x31a1c <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1a1c> */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x3198c: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31990: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L319d8; } /* 0x31994: ble 0x319d8 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x19d8> */
    s1 = -s1; /* 0x31996: vneg.f32 s1, s1 */
    s0 = s18; /* 0x3199a: vmov.f32 s0, s18 */
    r1 = r2 + ((r0 << 2)); /* 0x3199e: add.w r1, r2, r0, lsl #2 */
    s0 = s0 + (s1 * s21); /* 0x319a2: vmla.f32 s0, s1, s21 */
    s0 = (s0 * s0); /* 0x319a6: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x319aa: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x319ae: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x319b2: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x319b6: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x319ba: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x319be: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x319c2: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x319c6: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x319ca: vmul.f32 s0, s0, s0 */
    s0 = (s18 - s0); /* 0x319ce: vsub.f32 s0, s18, s0 */
    s0 = (s0 * s3); /* 0x319d2: vmul.f32 s0, s0, s3 */
    goto L31a18; /* 0x319d6: b 0x31a18 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1a18> */
L319d8:
    s1 = (s1 * s2); /* 0x319d8: vmul.f32 s1, s1, s2 */
    s0 = s18; /* 0x319dc: vmov.f32 s0, s18 */
    r1 = r2 + ((r0 << 2)); /* 0x319e0: add.w r1, r2, r0, lsl #2 */
    s0 = s0 + (s1 * s21); /* 0x319e4: vmla.f32 s0, s1, s21 */
    s0 = (s0 * s0); /* 0x319e8: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x319ec: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x319f0: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x319f4: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x319f8: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x319fc: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31a00: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31a04: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31a08: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31a0c: vmul.f32 s0, s0, s0 */
    s0 = (s18 - s0); /* 0x31a10: vsub.f32 s0, s18, s0 */
    s0 = (s0 * s2); /* 0x31a14: vmul.f32 s0, s0, s2 */
L31a18:
    *(float *)(r1 + (0)) = s0; /* 0x31a18: vstr s0, [r1] */
L31a1c:
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x31a1c: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x31a1e: cmp r0, #0x4 */
    if (n != v) { goto L31950; } /* 0x31a20: blt 0x31950 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1950> */
    r1 = (uintptr_t)((uint8_t *)state + 720); /* 0x31a22: ldr r1, [pc, #0x20c] */
    r2 = 0x90; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x31a24: movs r2, #0x90 */
    r10 = r1; /* 0x31a26: mov r10, r1 */
    r0 = r10 + (0x10); /* 0x31a28: add.w r0, r10, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x31a2c: bl 0x300b2 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0xb2> */
    s0 = *(float *)(sp + (16)); /* 0x31a30: vldr s0, [sp, #16] */
    r0 = 0x27; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x31a34: movs r0, #0x27 */
    *(float *)(r10 + (12)) = s0; /* 0x31a36: vstr s0, [r10, #12] */
    s0 = *(float *)(sp + (20)); /* 0x31a3a: vldr s0, [sp, #20] */
    *(float *)(r10 + (8)) = s0; /* 0x31a3e: vstr s0, [r10, #8] */
    s0 = *(float *)(sp + (24)); /* 0x31a42: vldr s0, [sp, #24] */
    *(float *)(r10 + (4)) = s0; /* 0x31a46: vstr s0, [r10, #4] */
    s0 = *(float *)(sp + (28)); /* 0x31a4a: vldr s0, [sp, #28] */
    *(float *)(r10 + (0)) = s0; /* 0x31a4e: vstr s0, [r10] */
L31a54:
    r1 = r9 + ((r0 << 2)); /* 0x31a54: add.w r1, r9, r0, lsl #2 */
    r2 = r10 + ((r0 << 2)); /* 0x31a58: add.w r2, r10, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x31a5c: vldr s2, [r1] */
    s3 = *(float *)(r2 + (0)); /* 0x31a60: vldr s3, [r2] */
    s1 = *(float *)(r1 + (-4)); /* 0x31a64: vldr s1, [r1, #-4] */
    s0 = *(float *)(r2 + (-4)); /* 0x31a68: vldr s0, [r2, #-4] */
    s17 = s17 + (s2 * s3); /* 0x31a6c: vmla.f32 s17, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x31a70: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x31a72: cmp.w r0, #0xffffffff */
    s17 = s17 + (s1 * s0); /* 0x31a76: vmla.f32 s17, s1, s0 */
    if (!z && n == v) { goto L31a54; } /* 0x31a7a: bgt 0x31a54 <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1a54> */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31a7c: ldr r0, [pc, #0x1b4] */
    *(float *)(r0 + (12)) = s16; /* 0x31a7e: vstr s16, [r0, #12] */
    r0 = (uintptr_t)((uint8_t *)state + 320); /* 0x31a82: ldr r0, [pc, #0x1b4] */
    *(float *)(r0 + (0)) = s17; /* 0x31a84: vstr s17, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31a88: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x31a8a: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31a8e: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31a92: adds r0, #0xc */
    s0 = (s17 * s0); /* 0x31a94: vmul.f32 s0, s17, s0 */
    s1 = *(float *)(r0 + (4)); /* 0x31a98: vldr s1, [r0, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x31a9c: vldr s3, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31aa0: subs r0, #0xc */
    s0 = s0 + (s1 * s2); /* 0x31aa2: vmla.f32 s0, s1, s2 */
    s4 = *(float *)(r0 + (8)); /* 0x31aa6: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 104); /* 0x31aaa: ldr r0, [pc, #0x190] */
    s5 = *(float *)(r0 + (0)); /* 0x31aac: vldr s5, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 332); /* 0x31ab0: ldr r0, [pc, #0x18c] */
    s0 = s0 + (s3 * s4); /* 0x31ab2: vmla.f32 s0, s3, s4 */
    s2 = *(float *)(r0 + (4)); /* 0x31ab6: vldr s2, [r0, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x31aba: vldr s3, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 104); /* 0x31abe: ldr r0, [pc, #0x17c] */
    s0 = s0 - (s2 * s5); /* 0x31ac0: vmls.f32 s0, s2, s5 */
    s4 = *(float *)(r0 + (4)); /* 0x31ac4: vldr s4, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 332); /* 0x31ac8: ldr r0, [pc, #0x174] */
    s0 = s0 - (s3 * s4); /* 0x31aca: vmls.f32 s0, s3, s4 */
    *(float *)(r0 + (0)) = s0; /* 0x31ace: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31ad2: subs r0, #0xc */
    *(float *)(r0 + (8)) = s1; /* 0x31ad4: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s17; /* 0x31ad8: vstr s17, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31adc: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31ade: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31ae2: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31ae6: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x31ae8: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31aec: subs r0, #0xc */
    s2 = *(float *)(r0 + (0)); /* 0x31aee: vldr s2, [r0] */
    s1 = *(float *)(r0 + (4)); /* 0x31af2: vldr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31af6: adds r0, #0xc */
    s2 = (s0 * s2); /* 0x31af8: vmul.f32 s2, s0, s2 */
    s3 = *(float *)(r0 + (4)); /* 0x31afc: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31b00: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31b04: subs r0, #0xc */
    s2 = s2 + (s3 * s1); /* 0x31b06: vmla.f32 s2, s3, s1 */
    s5 = *(float *)(r0 + (8)); /* 0x31b0a: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 112); /* 0x31b0e: ldr r0, [pc, #0x134] */
    s6 = *(float *)(r0 + (0)); /* 0x31b10: vldr s6, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 368); /* 0x31b14: ldr r0, [pc, #0x130] */
    s2 = s2 + (s4 * s5); /* 0x31b16: vmla.f32 s2, s4, s5 */
    s1 = *(float *)(r0 + (4)); /* 0x31b1a: vldr s1, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31b1e: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 112); /* 0x31b22: ldr r0, [pc, #0x120] */
    s2 = s2 - (s1 * s6); /* 0x31b24: vmls.f32 s2, s1, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31b28: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 368); /* 0x31b2c: ldr r0, [pc, #0x118] */
    s2 = s2 - (s4 * s5); /* 0x31b2e: vmls.f32 s2, s4, s5 */
    *(float *)(r0 + (0)) = s2; /* 0x31b32: vstr s2, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31b36: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31b38: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31b3c: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31b40: adds r0, #0xc */
    *(float *)(r0 + (8)) = s1; /* 0x31b42: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31b46: vstr s2, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31b4a: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s2; /* 0x31b4c: vstr s2, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31b50: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x31b52: vldr s0, [r0] */
    s1 = *(float *)(r0 + (4)); /* 0x31b56: vldr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31b5a: adds r0, #0xc */
    s0 = (s2 * s0); /* 0x31b5c: vmul.f32 s0, s2, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x31b60: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31b64: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31b68: subs r0, #0xc */
    s0 = s0 + (s3 * s1); /* 0x31b6a: vmla.f32 s0, s3, s1 */
    s5 = *(float *)(r0 + (8)); /* 0x31b6e: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 120); /* 0x31b72: ldr r0, [pc, #0xd8] */
    r3 = (uintptr_t)((uint8_t *)state + 428); /* 0x31b74: ldr r3, [pc, #0xdc] */
    r2 = (uintptr_t)((uint8_t *)state + 128); /* 0x31b76: ldr r2, [pc, #0xe0] */
    s6 = *(float *)(r0 + (0)); /* 0x31b78: vldr s6, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 404); /* 0x31b7c: ldr r0, [pc, #0xd0] */
    r1 = r3 - (0xc); /* 0x31b7e: sub.w r1, r3, #0xc */
    s0 = s0 + (s4 * s5); /* 0x31b82: vmla.f32 s0, s4, s5 */
    s1 = *(float *)(r0 + (4)); /* 0x31b86: vldr s1, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31b8a: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 120); /* 0x31b8e: ldr r0, [pc, #0xbc] */
    s0 = s0 - (s1 * s6); /* 0x31b90: vmls.f32 s0, s1, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31b94: vldr s5, [r0, #4] */
    r0 = r1 - (0xc); /* 0x31b98: sub.w r0, r1, #0xc */
    s0 = s0 - (s4 * s5); /* 0x31b9c: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x31ba0: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31ba4: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31ba6: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31baa: vstr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31bae: adds r0, #0xc */
    *(float *)(r0 + (8)) = s1; /* 0x31bb0: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31bb4: vstr s0, [r0, #4] */
    *(float *)(r3 + (0)) = s0; /* 0x31bb8: vstr s0, [r3] */
    s2 = *(float *)(r1 + (0)); /* 0x31bbc: vldr s2, [r1] */
    s1 = *(float *)(r1 + (4)); /* 0x31bc0: vldr s1, [r1, #4] */
    s3 = *(float *)(r3 + (4)); /* 0x31bc4: vldr s3, [r3, #4] */
    s2 = (s0 * s2); /* 0x31bc8: vmul.f32 s2, s0, s2 */
    s5 = *(float *)(r1 + (8)); /* 0x31bcc: vldr s5, [r1, #8] */
    s4 = *(float *)(r3 + (8)); /* 0x31bd0: vldr s4, [r3, #8] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x31bd4: adds r0, #0x24 */
    s2 = s2 + (s3 * s1); /* 0x31bd6: vmla.f32 s2, s3, s1 */
    s6 = *(float *)(r2 + (0)); /* 0x31bda: vldr s6, [r2] */
    s1 = *(float *)(r0 + (4)); /* 0x31bde: vldr s1, [r0, #4] */
    r1 = r0 + (0x18); /* 0x31be2: add.w r1, r0, #0x18 */
    s2 = s2 + (s4 * s5); /* 0x31be6: vmla.f32 s2, s4, s5 */
    s5 = *(float *)(r2 + (4)); /* 0x31bea: vldr s5, [r2, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31bee: vldr s4, [r0, #8] */
    r2 = r0 + (0xc); /* 0x31bf2: add.w r2, r0, #0xc */
    s2 = s2 - (s1 * s6); /* 0x31bf6: vmls.f32 s2, s1, s6 */
    s2 = s2 - (s4 * s5); /* 0x31bfa: vmls.f32 s2, s4, s5 */
    *(float *)(r0 + (0)) = s2; /* 0x31bfe: vstr s2, [r0] */
    *(float *)(r3 + (8)) = s3; /* 0x31c02: vstr s3, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x31c06: vstr s0, [r3, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x31c0a: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31c0e: vstr s2, [r0, #4] */
    goto L31c5c; /* 0x31c12: b 0x31c5c <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x1c5c> */
L31c5c:
    *(float *)(r1 + (0)) = s2; /* 0x31c5c: vstr s2, [r1] */
    s1 = *(float *)(r2 + (0)); /* 0x31c60: vldr s1, [r2] */
    s0 = *(float *)(r2 + (4)); /* 0x31c64: vldr s0, [r2, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x31c68: vldr s3, [r1, #4] */
    s1 = (s2 * s1); /* 0x31c6c: vmul.f32 s1, s2, s1 */
    s5 = *(float *)(r2 + (8)); /* 0x31c70: vldr s5, [r2, #8] */
    s4 = *(float *)(r1 + (8)); /* 0x31c74: vldr s4, [r1, #8] */
    r3 = r0 + (0x24); /* 0x31c78: add.w r3, r0, #0x24 */
    r0 = (uintptr_t)((uint8_t *)state + 136); /* 0x31c7c: ldr r0, [pc, #0x110] */
    s1 = s1 + (s3 * s0); /* 0x31c7e: vmla.f32 s1, s3, s0 */
    s0 = *(float *)(r3 + (4)); /* 0x31c82: vldr s0, [r3, #4] */
    s6 = *(float *)(r0 + (0)); /* 0x31c86: vldr s6, [r0] */
    s1 = s1 + (s4 * s5); /* 0x31c8a: vmla.f32 s1, s4, s5 */
    s5 = *(float *)(r0 + (4)); /* 0x31c8e: vldr s5, [r0, #4] */
    s4 = *(float *)(r3 + (8)); /* 0x31c92: vldr s4, [r3, #8] */
    r0 = r1 + (0x24); /* 0x31c96: add.w r0, r1, #0x24 */
    r2 = r0 - (0xc); /* 0x31c9a: sub.w r2, r0, #0xc */
    s1 = s1 - (s0 * s6); /* 0x31c9e: vmls.f32 s1, s0, s6 */
    s1 = s1 - (s4 * s5); /* 0x31ca2: vmls.f32 s1, s4, s5 */
    *(float *)(r3 + (0)) = s1; /* 0x31ca6: vstr s1, [r3] */
    *(float *)(r1 + (8)) = s3; /* 0x31caa: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x31cae: vstr s2, [r1, #4] */
    *(float *)(r3 + (8)) = s0; /* 0x31cb2: vstr s0, [r3, #8] */
    *(float *)(r3 + (4)) = s1; /* 0x31cb6: vstr s1, [r3, #4] */
    *(float *)(r0 + (0)) = s1; /* 0x31cba: vstr s1, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x31cbe: vldr s0, [r2] */
    s2 = *(float *)(r2 + (4)); /* 0x31cc2: vldr s2, [r2, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x31cc6: vldr s3, [r0, #4] */
    s0 = (s1 * s0); /* 0x31cca: vmul.f32 s0, s1, s0 */
    s5 = *(float *)(r2 + (8)); /* 0x31cce: vldr s5, [r2, #8] */
    s4 = *(float *)(r0 + (8)); /* 0x31cd2: vldr s4, [r0, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 144); /* 0x31cd6: ldr r1, [pc, #0xbc] */
    r2 = r0 + (0xc); /* 0x31cd8: add.w r2, r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x31cdc: vmla.f32 s0, s3, s2 */
    s2 = *(float *)(r2 + (4)); /* 0x31ce0: vldr s2, [r2, #4] */
    s6 = *(float *)(r1 + (4)); /* 0x31ce4: vldr s6, [r1, #4] */
    r3 = r0 + (0x18); /* 0x31ce8: add.w r3, r0, #0x18 */
    s0 = s0 + (s4 * s5); /* 0x31cec: vmla.f32 s0, s4, s5 */
    s5 = *(float *)(r1 + (0)); /* 0x31cf0: vldr s5, [r1] */
    s4 = *(float *)(r2 + (8)); /* 0x31cf4: vldr s4, [r2, #8] */
    r1 = r0 + (0x24); /* 0x31cf8: add.w r1, r0, #0x24 */
    s0 = s0 - (s2 * s5); /* 0x31cfc: vmls.f32 s0, s2, s5 */
    s0 = s0 - (s4 * s6); /* 0x31d00: vmls.f32 s0, s4, s6 */
    *(float *)(r2 + (0)) = s0; /* 0x31d04: vstr s0, [r2] */
    *(float *)(r0 + (8)) = s3; /* 0x31d08: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31d0c: vstr s1, [r0, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x31d10: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x31d14: vstr s0, [r2, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x31d18: vstr s0, [r1] */
    s1 = *(float *)(r3 + (0)); /* 0x31d1c: vldr s1, [r3] */
    s2 = *(float *)(r3 + (4)); /* 0x31d20: vldr s2, [r3, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x31d24: vldr s3, [r1, #4] */
    s1 = (s0 * s1); /* 0x31d28: vmul.f32 s1, s0, s1 */
    s4 = *(float *)(r3 + (8)); /* 0x31d2c: vldr s4, [r3, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 152); /* 0x31d30: ldr r2, [pc, #0x64] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x31d32: adds r0, #0x30 */
    s1 = s1 + (s3 * s2); /* 0x31d34: vmla.f32 s1, s3, s2 */
    s2 = *(float *)(r1 + (8)); /* 0x31d38: vldr s2, [r1, #8] */
    s5 = *(float *)(r2 + (4)); /* 0x31d3c: vldr s5, [r2, #4] */
    s1 = s1 + (s2 * s4); /* 0x31d40: vmla.f32 s1, s2, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31d44: vldr s4, [r2] */
    s2 = *(float *)(r0 + (4)); /* 0x31d48: vldr s2, [r0, #4] */
    s1 = s1 - (s2 * s4); /* 0x31d4c: vmls.f32 s1, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x31d50: vldr s4, [r0, #8] */
    s1 = s1 - (s4 * s5); /* 0x31d54: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31d58: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x31d5c: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x31d60: vstr s0, [r1, #4] */
    s0 = 1.500000e+01f; /* 0x31d64: vmov.f32 s0, #1.500000e+01 */
    *(float *)(r0 + (8)) = s2; /* 0x31d68: vstr s2, [r0, #8] */
    s0 = (s1 * s0); /* 0x31d6c: vmul.f32 s0, s1, s0 */
    *(float *)(r0 + (4)) = s1; /* 0x31d70: vstr s1, [r0, #4] */
    *(float *)(r6 + (0)) = s0; /* 0x31d74: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x31d78: vstr s0, [r6, #4] */
L31d7c:
    flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x31d7c: adds r4, r4, #0x2 */
    flags_sub(r4, r7, &n, &z, &c, &v); /* 0x31d7e: cmp r4, r7 */
    if (n != v) { goto L3141c; } /* 0x31d80: blt.w 0x3141c <_binary__workspace_AmperoMini_Effects_stock_AMP_44_DizzleVHBPlus_bin_start+0x141c> */
    return; /* 0x31d8c: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
