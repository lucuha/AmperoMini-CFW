/* C transcription of AMP/45_DizzleVHSPlus.bin. SHA-256: fb2d09c2cb34fffa95332af4371f686a1924130033b7a7e9a62c99f5f99deae1. */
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

static float state[189];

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
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x321c6: ldr r0, [pc, #0x118] */
    s0 = *(float *)(r0 + (20)); /* 0x321cc: vldr s0, [r0, #20] */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x321d0: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x321d4: vmrs APSR_nzcv, fpscr */
    if (z) { s0 = 0x1.47ae140000000p-7f; } /* 0x321da: vldreq s0, [pc, #264] */
    if (z) { *(float *)(r0 + (20)) = s0; } /* 0x321de: vstreq s0, [r0, #20] */
    s2 = -2.000000e+00f; /* 0x321e2: vmov.f32 s2, #-2.000000e+00 */
    s1 = 4.000000e+00f; /* 0x321e6: vmov.f32 s1, #4.000000e+00 */
    s16 = (s0 * s2); /* 0x321ea: vmul.f32 s16, s0, s2 */
    s0 = (s0 * s1); /* 0x321ee: vmul.f32 s0, s0, s1 */
    s18 = 2.000000e+01f; /* 0x321f2: vmov.f32 s18, #2.000000e+01 */
    s1 = (s0 / s18); /* 0x321f6: vdiv.f32 s1, s0, s18 */
    s0 = 1.000000e+01f; /* 0x321fa: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x321fe: bl 0x30418 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x418> */
    s1 = (s16 / s18); /* 0x32202: vdiv.f32 s1, s16, s18 */
    s17 = s0; /* 0x32206: vmov.f32 s17, s0 */
    s0 = 1.000000e+01f; /* 0x3220a: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x3220e: bl 0x30418 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x418> */
    s19 = 0x1.d2dd6a0000000p-7f; /* 0x32212: vldr s19, [pc, #212] */
    s16 = s0; /* 0x32216: vmov.f32 s16, s0 */
    s0 = s19; /* 0x3221a: vmov.f32 s0, s19 */
    s0 = stock_lfo_tan(s0); /* 0x3221e: bl 0x30c0c <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0xc0c> */
    s2 = s0; /* 0x32222: vmov.f32 s2, s0 */
    s0 = s19; /* 0x32226: vmov.f32 s0, s19 */
    s18 = s2; /* 0x3222a: vmov.f32 s18, s2 */
    s0 = stock_lfo_tan(s0); /* 0x3222e: bl 0x30c0c <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0xc0c> */
    s1 = 1.000000e+00f; /* 0x32232: vmov.f32 s1, #1.000000e+00 */
    s2 = 2.000000e+00f; /* 0x32236: vmov.f32 s2, #2.000000e+00 */
    s3 = (s1 / s16); /* 0x3223a: vdiv.f32 s3, s1, s16 */
    s7 = (s17 + s1); /* 0x3223e: vadd.f32 s7, s17, s1 */
    s5 = (s16 + s1); /* 0x32242: vadd.f32 s5, s16, s1 */
    r0 = (uintptr_t)((uint8_t *)state + 308); /* 0x32246: ldr r0, [pc, #0xa4] */
    r1 = (uintptr_t)((uint8_t *)state + 96); /* 0x32248: ldr r1, [pc, #0xa4] */
    s4 = (s1 / s17); /* 0x3224a: vdiv.f32 s4, s1, s17 */
    s10 = (s3 + s1); /* 0x3224e: vadd.f32 s10, s3, s1 */
    s6 = (s2 / s7); /* 0x32252: vdiv.f32 s6, s2, s7 */
    s3 = (s4 + s1); /* 0x32256: vadd.f32 s3, s4, s1 */
    s4 = s1; /* 0x3225a: vmov.f32 s4, s1 */
    s9 = (s2 / s5); /* 0x3225e: vdiv.f32 s9, s2, s5 */
    s5 = s1; /* 0x32262: vmov.f32 s5, s1 */
    s8 = (s2 / s10); /* 0x32266: vdiv.f32 s8, s2, s10 */
    s4 = s4 + (s0 * s9); /* 0x3226a: vmla.f32 s4, s0, s9 */
    s5 = -s5 + (s0 * s9); /* 0x3226e: vnmls.f32 s5, s0, s9 */
    s9 = (s18 + s6); /* 0x32272: vadd.f32 s9, s18, s6 */
    s6 = (s18 - s6); /* 0x32276: vsub.f32 s6, s18, s6 */
    s7 = (s2 / s3); /* 0x3227a: vdiv.f32 s7, s2, s3 */
    s3 = s1; /* 0x3227e: vmov.f32 s3, s1 */
    s3 = s3 + (s0 * s8); /* 0x32282: vmla.f32 s3, s0, s8 */
    s1 = -s1 + (s0 * s8); /* 0x32286: vnmls.f32 s1, s0, s8 */
    s0 = (s9 * s4); /* 0x3228a: vmul.f32 s0, s9, s4 */
    s10 = (s18 + s7); /* 0x3228e: vadd.f32 s10, s18, s7 */
    s2 = (s18 - s7); /* 0x32292: vsub.f32 s2, s18, s7 */
    s7 = (s9 * s5); /* 0x32296: vmul.f32 s7, s9, s5 */
    s5 = (s6 * s5); /* 0x3229a: vmul.f32 s5, s6, s5 */
    s8 = (s10 * s3); /* 0x3229e: vmul.f32 s8, s10, s3 */
    s3 = (s2 * s3); /* 0x322a2: vmul.f32 s3, s2, s3 */
    s7 = s7 + (s6 * s4); /* 0x322a6: vmla.f32 s7, s6, s4 */
    s9 = (s10 * s1); /* 0x322aa: vmul.f32 s9, s10, s1 */
    s8 = s8 + (s2 * s1); /* 0x322ae: vmla.f32 s8, s2, s1 */
    s2 = (s3 / s0); /* 0x322b2: vdiv.f32 s2, s3, s0 */
    s3 = (s5 / s0); /* 0x322b6: vdiv.f32 s3, s5, s0 */
    s1 = (s9 / s0); /* 0x322ba: vdiv.f32 s1, s9, s0 */
    s4 = (s8 / s0); /* 0x322be: vdiv.f32 s4, s8, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x322c2: vstr s1, [r0] */
    s5 = (s7 / s0); /* 0x322c6: vdiv.f32 s5, s7, s0 */
    *(float *)(r0 + (4)) = s4; /* 0x322ca: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x322ce: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s5; /* 0x322d2: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x322d6: vstr s3, [r1, #4] */
    return; /* 0x322de: pop {r4, pc} */
}

static void update_tone(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31ce0: ldr r0, [pc, #0x3a0] */
    s5 = 0x1.1cc4f00000000p+1f; /* 0x31ce2: vldr s5, [pc, #932] */
    s6 = 0x1.5ab17c0000000p-5f; /* 0x31ce6: vldr s6, [pc, #932] */
    s3 = 0x1.719da20000000p+2f; /* 0x31cea: vldr s3, [pc, #932] */
    s0 = 0x1.9f6d6e0000000p-7f; /* 0x31cee: vldr s0, [pc, #932] */
    s2 = *(float *)(r0 + (36)); /* 0x31cf2: vldr s2, [r0, #36] */
    s1 = *(float *)(r0 + (44)); /* 0x31cf6: vldr s1, [r0, #44] */
    s17 = 0x1.e2158a0000000p-7f; /* 0x31cfa: vldr s17, [pc, #924] */
    s16 = 0x1.8e09920000000p+2f; /* 0x31cfe: vldr s16, [pc, #924] */
    s10 = 0x1.4a07760000000p-5f; /* 0x31d02: vldr s10, [pc, #924] */
    s4 = 0x1.c7d9660000000p+0f; /* 0x31d06: vldr s4, [pc, #924] */
    s5 = (s2 * s5); /* 0x31d0a: vmul.f32 s5, s2, s5 */
    s6 = (s1 * s6); /* 0x31d0e: vmul.f32 s6, s1, s6 */
    s7 = (s2 * s3); /* 0x31d12: vmul.f32 s7, s2, s3 */
    s8 = (s1 * s0); /* 0x31d16: vmul.f32 s8, s1, s0 */
    s18 = 0x1.8526b00000000p-7f; /* 0x31d1a: vldr s18, [pc, #908] */
    s14 = 0x1.7c890a0000000p+0f; /* 0x31d1e: vldr s14, [pc, #908] */
    s15 = 0x1.0904d20000000p-5f; /* 0x31d22: vldr s15, [pc, #908] */
    s13 = 0x1.0f20da0000000p+2f; /* 0x31d26: vldr s13, [pc, #908] */
    s11 = 0x1.e0533c0000000p-6f; /* 0x31d2a: vldr s11, [pc, #908] */
    s12 = 0x1.00dea00000000p+2f; /* 0x31d2e: vldr s12, [pc, #908] */
    s9 = 0x1.21a61c0000000p-7f; /* 0x31d32: vldr s9, [pc, #908] */
    s3 = 0x1.4380340000000p+0f; /* 0x31d36: vldr s3, [pc, #908] */
    s5 = s5 - (s1 * s17); /* 0x31d3a: vmls.f32 s5, s1, s17 */
    s6 = s6 - (s2 * s16); /* 0x31d3e: vmls.f32 s6, s2, s16 */
    s7 = s7 - (s1 * s10); /* 0x31d42: vmls.f32 s7, s1, s10 */
    s8 = s8 - (s2 * s4); /* 0x31d46: vmls.f32 s8, s2, s4 */
    s0 = *(float *)(r0 + (52)); /* 0x31d4a: vldr s0, [r0, #52] */
    s17 = 0x1.080b0c0000000p-1f; /* 0x31d4e: vldr s17, [pc, #888] */
    s16 = 0x1.7365aa0000000p+0f; /* 0x31d52: vldr s16, [pc, #888] */
    s10 = 0x1.5b4c2c0000000p+0f; /* 0x31d56: vldr s10, [pc, #888] */
    s4 = 0x1.afb0260000000p-2f; /* 0x31d5a: vldr s4, [pc, #888] */
    s5 = s5 + (s0 * s18); /* 0x31d5e: vmla.f32 s5, s0, s18 */
    s6 = s6 - (s0 * s15); /* 0x31d62: vmls.f32 s6, s0, s15 */
    s7 = s7 + (s0 * s11); /* 0x31d66: vmla.f32 s7, s0, s11 */
    s8 = s8 - (s0 * s9); /* 0x31d6a: vmls.f32 s8, s0, s9 */
    s14 = (s2 * s14); /* 0x31d6e: vmul.f32 s14, s2, s14 */
    s13 = (s2 * s13); /* 0x31d72: vmul.f32 s13, s2, s13 */
    s12 = (s2 * s12); /* 0x31d76: vmul.f32 s12, s2, s12 */
    s3 = (s2 * s3); /* 0x31d7a: vmul.f32 s3, s2, s3 */
    s15 = 0x1.7be4960000000p-8f; /* 0x31d7e: vldr s15, [pc, #856] */
    s11 = 0x1.14379a0000000p-6f; /* 0x31d82: vldr s11, [pc, #856] */
    s9 = 0x1.0ab1aa0000000p-6f; /* 0x31d86: vldr s9, [pc, #856] */
    s19 = 0x1.55cccc0000000p-8f; /* 0x31d8a: vldr s19, [pc, #856] */
    s5 = s5 + (s14 * s1); /* 0x31d8e: vmla.f32 s5, s14, s1 */
    s6 = s6 - (s13 * s1); /* 0x31d92: vmls.f32 s6, s13, s1 */
    s7 = s7 + (s12 * s1); /* 0x31d96: vmla.f32 s7, s12, s1 */
    s8 = s8 - (s3 * s1); /* 0x31d9a: vmls.f32 s8, s3, s1 */
    s21 = (s2 * s17); /* 0x31d9e: vmul.f32 s21, s2, s17 */
    s20 = (s2 * s16); /* 0x31da2: vmul.f32 s20, s2, s16 */
    s10 = (s2 * s10); /* 0x31da6: vmul.f32 s10, s2, s10 */
    s4 = (s2 * s4); /* 0x31daa: vmul.f32 s4, s2, s4 */
    s12 = 0x1.39b1de0000000p-6f; /* 0x31dae: vldr s12, [pc, #824] */
    s14 = 0x1.0e56040000000p-4f; /* 0x31db2: vldr s14, [pc, #824] */
    s13 = 0x1.10d4f00000000p-6f; /* 0x31db6: vldr s13, [pc, #824] */
    s18 = 0x1.e5a72a0000000p-2f; /* 0x31dba: vldr s18, [pc, #824] */
    s17 = 0x1.6912aa0000000p+0f; /* 0x31dbe: vldr s17, [pc, #824] */
    s16 = 0x1.65e7ea0000000p+0f; /* 0x31dc2: vldr s16, [pc, #824] */
    s3 = 0x1.d8fc3c0000000p-2f; /* 0x31dc6: vldr s3, [pc, #824] */
    s5 = s5 + (s21 * s0); /* 0x31dca: vmla.f32 s5, s21, s0 */
    s6 = s6 - (s20 * s0); /* 0x31dce: vmls.f32 s6, s20, s0 */
    s7 = s7 + (s10 * s0); /* 0x31dd2: vmla.f32 s7, s10, s0 */
    s8 = s8 - (s4 * s0); /* 0x31dd6: vmls.f32 s8, s4, s0 */
    s15 = (s1 * s15); /* 0x31dda: vmul.f32 s15, s1, s15 */
    s11 = (s1 * s11); /* 0x31dde: vmul.f32 s11, s1, s11 */
    s9 = (s1 * s9); /* 0x31de2: vmul.f32 s9, s1, s9 */
    s19 = (s1 * s19); /* 0x31de6: vmul.f32 s19, s1, s19 */
    s10 = 0x1.5adde80000000p-5f; /* 0x31dea: vldr s10, [pc, #792] */
    s21 = 0x1.1d42d00000000p-8f; /* 0x31dee: vldr s21, [pc, #792] */
    s23 = 0x1.b4cf400000000p-7f; /* 0x31df2: vldr s23, [pc, #792] */
    s25 = 0x1.bdba4a0000000p-7f; /* 0x31df6: vldr s25, [pc, #792] */
    s4 = 0x1.2f18dc0000000p-8f; /* 0x31dfa: vldr s4, [pc, #792] */
    s20 = (s2 * s18); /* 0x31dfe: vmul.f32 s20, s2, s18 */
    s18 = (s2 * s17); /* 0x31e02: vmul.f32 s18, s2, s17 */
    s17 = (s2 * s16); /* 0x31e06: vmul.f32 s17, s2, s16 */
    s5 = s5 - (s15 * s0); /* 0x31e0a: vmls.f32 s5, s15, s0 */
    s6 = s6 + (s11 * s0); /* 0x31e0e: vmla.f32 s6, s11, s0 */
    s7 = s7 - (s9 * s0); /* 0x31e12: vmls.f32 s7, s9, s0 */
    s8 = s8 + (s19 * s0); /* 0x31e16: vmla.f32 s8, s19, s0 */
    s16 = (s2 * s3); /* 0x31e1a: vmul.f32 s16, s2, s3 */
    s3 = (s0 * s0); /* 0x31e1e: vmul.f32 s3, s0, s0 */
    s15 = 0x1.07c3a40000000p-6f; /* 0x31e22: vldr s15, [pc, #756] */
    s19 = 0x1.afb9000000000p-7f; /* 0x31e26: vldr s19, [pc, #756] */
    s22 = 0x1.5b5b920000000p-8f; /* 0x31e2a: vldr s22, [pc, #756] */
    s24 = 0x1.e6e4a60000000p-7f; /* 0x31e2e: vldr s24, [pc, #756] */
    s26 = 0x1.c4bfe40000000p-7f; /* 0x31e32: vldr s26, [pc, #756] */
    s28 = 0x1.1712160000000p-8f; /* 0x31e36: vldr s28, [pc, #756] */
    s5 = s5 - (s20 * s3); /* 0x31e3a: vmls.f32 s5, s20, s3 */
    s6 = s6 + (s18 * s3); /* 0x31e3e: vmla.f32 s6, s18, s3 */
    s7 = s7 - (s17 * s3); /* 0x31e42: vmls.f32 s7, s17, s3 */
    s8 = s8 + (s16 * s3); /* 0x31e46: vmla.f32 s8, s16, s3 */
    s27 = (s1 * s4); /* 0x31e4a: vmul.f32 s27, s1, s4 */
    s9 = (s2 * s12); /* 0x31e4e: vmul.f32 s9, s2, s12 */
    s10 = (s1 * s10); /* 0x31e52: vmul.f32 s10, s1, s10 */
    s11 = (s2 * s13); /* 0x31e56: vmul.f32 s11, s2, s13 */
    s21 = (s1 * s21); /* 0x31e5a: vmul.f32 s21, s1, s21 */
    s23 = (s1 * s23); /* 0x31e5e: vmul.f32 s23, s1, s23 */
    s25 = (s1 * s25); /* 0x31e62: vmul.f32 s25, s1, s25 */
    s4 = (s1 * s1); /* 0x31e66: vmul.f32 s4, s1, s1 */
    s14 = (s1 * s14); /* 0x31e6a: vmul.f32 s14, s1, s14 */
    s16 = 0x1.7972680000000p-6f; /* 0x31e6e: vldr s16, [pc, #704] */
    s17 = 0x1.72d1740000000p-5f; /* 0x31e72: vldr s17, [pc, #704] */
    s18 = 0x1.0a16160000000p-4f; /* 0x31e76: vldr s18, [pc, #704] */
    s20 = 0x1.57ac1a0000000p-6f; /* 0x31e7a: vldr s20, [pc, #704] */
    s9 = s9 + (s1 * s15); /* 0x31e7e: vmla.f32 s9, s1, s15 */
    s10 = s10 - (s2 * s12); /* 0x31e82: vmls.f32 s10, s2, s12 */
    s11 = s11 - (s1 * s19); /* 0x31e86: vmls.f32 s11, s1, s19 */
    s5 = s5 + (s21 * s3); /* 0x31e8a: vmla.f32 s5, s21, s3 */
    s6 = s6 - (s23 * s3); /* 0x31e8e: vmls.f32 s6, s23, s3 */
    s7 = s7 + (s25 * s3); /* 0x31e92: vmla.f32 s7, s25, s3 */
    s8 = s8 - (s27 * s3); /* 0x31e96: vmls.f32 s8, s27, s3 */
    s15 = (s4 * s22); /* 0x31e9a: vmul.f32 s15, s4, s22 */
    s19 = (s4 * s24); /* 0x31e9e: vmul.f32 s19, s4, s24 */
    s12 = (s14 * s0); /* 0x31ea2: vmul.f32 s12, s14, s0 */
    s22 = (s4 * s26); /* 0x31ea6: vmul.f32 s22, s4, s26 */
    s24 = (s4 * s28); /* 0x31eaa: vmul.f32 s24, s4, s28 */
    s25 = 0x1.6f46d60000000p-1f; /* 0x31eae: vldr s25, [pc, #656] */
    s26 = 0x1.1287aa0000000p-4f; /* 0x31eb2: vldr s26, [pc, #656] */
    s27 = 0x1.05d4520000000p+1f; /* 0x31eb6: vldr s27, [pc, #656] */
    s28 = 0x1.f067160000000p+0f; /* 0x31eba: vldr s28, [pc, #656] */
    s29 = 0x1.38c3aa0000000p-1f; /* 0x31ebe: vldr s29, [pc, #656] */
    s21 = 0x1.0be59c0000000p-5f; /* 0x31ec2: vldr s21, [pc, #656] */
    s23 = 0x1.7dbfa60000000p-4f; /* 0x31ec6: vldr s23, [pc, #656] */
    s12 = s12 - (s1 * s17); /* 0x31eca: vmls.f32 s12, s1, s17 */
    s17 = 0x1.69ac260000000p-4f; /* 0x31ece: vldr s17, [pc, #652] */
    s9 = s9 + (s0 * s16); /* 0x31ed2: vmla.f32 s9, s0, s16 */
    s16 = 0x1.c77d380000000p-6f; /* 0x31ed6: vldr s16, [pc, #648] */
    s10 = s10 + (s0 * s18); /* 0x31eda: vmla.f32 s10, s0, s18 */
    s11 = s11 - (s0 * s20); /* 0x31ede: vmls.f32 s11, s0, s20 */
    s5 = s5 - (s15 * s0); /* 0x31ee2: vmls.f32 s5, s15, s0 */
    s6 = s6 + (s19 * s0); /* 0x31ee6: vmla.f32 s6, s19, s0 */
    s7 = s7 - (s22 * s0); /* 0x31eea: vmls.f32 s7, s22, s0 */
    s8 = s8 + (s24 * s0); /* 0x31eee: vmla.f32 s8, s24, s0 */
    s15 = 0x1.6872b00000000p-6f; /* 0x31ef2: vldr s15, [pc, #624] */
    s20 = 3.000000e+00f; /* 0x31ef6: vmov.f32 s20, #3.000000e+00 */
    s18 = 0x1.7cb3ca0000000p-8f; /* 0x31efa: vldr s18, [pc, #620] */
    s22 = 0x1.ed67e20000000p-3f; /* 0x31efe: vldr s22, [pc, #620] */
    s19 = 0x1.0e629a0000000p-2f; /* 0x31f02: vldr s19, [pc, #620] */
    s25 = (s2 * s25); /* 0x31f06: vmul.f32 s25, s2, s25 */
    s27 = (s2 * s27); /* 0x31f0a: vmul.f32 s27, s2, s27 */
    s28 = (s2 * s28); /* 0x31f0e: vmul.f32 s28, s2, s28 */
    s29 = (s2 * s29); /* 0x31f12: vmul.f32 s29, s2, s29 */
    s24 = 0x1.1d86da0000000p-6f; /* 0x31f16: vldr s24, [pc, #604] */
    s12 = s12 - (s0 * s26); /* 0x31f1a: vmls.f32 s12, s0, s26 */
    s26 = 0x1.59ce000000000p-1f; /* 0x31f1e: vldr s26, [pc, #600] */
    s5 = s5 - (s4 * s21); /* 0x31f22: vmls.f32 s5, s4, s21 */
    s21 = 0x1.9593e60000000p-1f; /* 0x31f26: vldr s21, [pc, #596] */
    s6 = s6 + (s4 * s23); /* 0x31f2a: vmla.f32 s6, s4, s23 */
    s23 = 0x1.418e180000000p-1f; /* 0x31f2e: vldr s23, [pc, #592] */
    s7 = s7 - (s4 * s17); /* 0x31f32: vmls.f32 s7, s4, s17 */
    s17 = 0x1.8c683e0000000p-3f; /* 0x31f36: vldr s17, [pc, #588] */
    s8 = s8 + (s4 * s16); /* 0x31f3a: vmla.f32 s8, s4, s16 */
    s16 = (s2 * s22); /* 0x31f3e: vmul.f32 s16, s2, s22 */
    s22 = (s2 * s26); /* 0x31f42: vmul.f32 s22, s2, s26 */
    s23 = (s2 * s23); /* 0x31f46: vmul.f32 s23, s2, s23 */
    s17 = (s2 * s17); /* 0x31f4a: vmul.f32 s17, s2, s17 */
    s26 = 0x1.65d03e0000000p-7f; /* 0x31f4e: vldr s26, [pc, #568] */
    s9 = s9 + (s25 * s1); /* 0x31f52: vmla.f32 s9, s25, s1 */
    s25 = 0x1.021f1a0000000p-5f; /* 0x31f56: vldr s25, [pc, #564] */
    s10 = s10 + (s28 * s1); /* 0x31f5a: vmla.f32 s10, s28, s1 */
    s28 = 0x1.eff9820000000p-6f; /* 0x31f5e: vldr s28, [pc, #560] */
    s11 = s11 - (s29 * s1); /* 0x31f62: vmls.f32 s11, s29, s1 */
    s29 = 0x1.3d46da0000000p-7f; /* 0x31f66: vldr s29, [pc, #556] */
    s12 = s12 - (s27 * s1); /* 0x31f6a: vmls.f32 s12, s27, s1 */
    s5 = s5 - (s3 * s26); /* 0x31f6e: vmls.f32 s5, s3, s26 */
    s6 = s6 + (s3 * s25); /* 0x31f72: vmla.f32 s6, s3, s25 */
    s7 = s7 - (s3 * s28); /* 0x31f76: vmls.f32 s7, s3, s28 */
    s8 = s8 + (s3 * s29); /* 0x31f7a: vmla.f32 s8, s3, s29 */
    s20 = (s2 * s20); /* 0x31f7e: vmul.f32 s20, s2, s20 */
    s18 = (s4 * s18); /* 0x31f82: vmul.f32 s18, s4, s18 */
    s24 = (s4 * s24); /* 0x31f86: vmul.f32 s24, s4, s24 */
    s9 = s9 + (s2 * s0); /* 0x31f8a: vmla.f32 s9, s2, s0 */
    s10 = s10 + (s20 * s0); /* 0x31f8e: vmla.f32 s10, s20, s0 */
    s11 = s11 - (s2 * s0); /* 0x31f92: vmls.f32 s11, s2, s0 */
    s12 = s12 - (s20 * s0); /* 0x31f96: vmls.f32 s12, s20, s0 */
    s5 = s5 + (s18 * s3); /* 0x31f9a: vmla.f32 s5, s18, s3 */
    s6 = s6 - (s24 * s3); /* 0x31f9e: vmls.f32 s6, s24, s3 */
    s7 = s7 + (s24 * s3); /* 0x31fa2: vmla.f32 s7, s24, s3 */
    s8 = s8 - (s18 * s3); /* 0x31fa6: vmls.f32 s8, s18, s3 */
    s19 = (s2 * s19); /* 0x31faa: vmul.f32 s19, s2, s19 */
    s21 = (s2 * s21); /* 0x31fae: vmul.f32 s21, s2, s21 */
    s15 = (s1 * s15); /* 0x31fb2: vmul.f32 s15, s1, s15 */
    s16 = (s16 * s1); /* 0x31fb6: vmul.f32 s16, s16, s1 */
    s22 = (s22 * s1); /* 0x31fba: vmul.f32 s22, s22, s1 */
    s23 = (s23 * s1); /* 0x31fbe: vmul.f32 s23, s23, s1 */
    s17 = (s17 * s1); /* 0x31fc2: vmul.f32 s17, s17, s1 */
    s18 = 0x1.b9aea60000000p-12f; /* 0x31fc6: vldr s18, [pc, #464] */
    s20 = 0x1.8025a60000000p-12f; /* 0x31fca: vldr s20, [pc, #464] */
    s9 = s9 - (s15 * s0); /* 0x31fce: vmls.f32 s9, s15, s0 */
    s10 = s10 - (s14 * s0); /* 0x31fd2: vmls.f32 s10, s14, s0 */
    s11 = s11 + (s15 * s0); /* 0x31fd6: vmla.f32 s11, s15, s0 */
    s12 = s12 - (s2 * s13); /* 0x31fda: vmls.f32 s12, s2, s13 */
    s5 = s5 + (s16 * s0); /* 0x31fde: vmla.f32 s5, s16, s0 */
    s6 = s6 - (s22 * s0); /* 0x31fe2: vmls.f32 s6, s22, s0 */
    s7 = s7 + (s23 * s0); /* 0x31fe6: vmla.f32 s7, s23, s0 */
    s8 = s8 - (s17 * s0); /* 0x31fea: vmls.f32 s8, s17, s0 */
    s15 = 0x1.0290120000000p-6f; /* 0x31fee: vldr s15, [pc, #432] */
    s2 = 0x1.70a7e40000000p-5f; /* 0x31ff2: vldr s2, [pc, #432] */
    s14 = 0x1.5d77aa0000000p-5f; /* 0x31ff6: vldr s14, [pc, #432] */
    s13 = 0x1.b85f420000000p-7f; /* 0x31ffa: vldr s13, [pc, #432] */
    s9 = s9 - (s4 * s15); /* 0x31ffe: vmls.f32 s9, s4, s15 */
    s0 = (s19 * s1); /* 0x32002: vmul.f32 s0, s19, s1 */
    s1 = (s21 * s1); /* 0x32006: vmul.f32 s1, s21, s1 */
    s15 = 0x1.a384b00000000p-5f; /* 0x3200a: vldr s15, [pc, #420] */
    s10 = s10 - (s4 * s14); /* 0x3200e: vmls.f32 s10, s4, s14 */
    s14 = 0x1.1c041a0000000p-3f; /* 0x32012: vldr s14, [pc, #416] */
    s11 = s11 + (s4 * s13); /* 0x32016: vmla.f32 s11, s4, s13 */
    s13 = 0x1.ff286a0000000p-4f; /* 0x3201a: vldr s13, [pc, #412] */
    s12 = s12 + (s4 * s2); /* 0x3201e: vmla.f32 s12, s4, s2 */
    s2 = 0x1.31afa00000000p-5f; /* 0x32022: vldr s2, [pc, #408] */
    s5 = s5 - (s0 * s3); /* 0x32026: vmls.f32 s5, s0, s3 */
    s6 = s6 + (s1 * s3); /* 0x3202a: vmla.f32 s6, s1, s3 */
    s7 = s7 - (s1 * s3); /* 0x3202e: vmls.f32 s7, s1, s3 */
    s8 = s8 + (s0 * s3); /* 0x32032: vmla.f32 s8, s0, s3 */
    r0 = (uintptr_t)((uint8_t *)state + 244); /* 0x32036: ldr r0, [pc, #0x188] */
    s0 = (s9 + s18); /* 0x32038: vadd.f32 s0, s9, s18 */
    s1 = (s10 - s18); /* 0x3203c: vsub.f32 s1, s10, s18 */
    s3 = (s11 + s20); /* 0x32040: vadd.f32 s3, s11, s20 */
    s4 = (s12 - s20); /* 0x32044: vsub.f32 s4, s12, s20 */
    s5 = (s5 + s15); /* 0x32048: vadd.f32 s5, s5, s15 */
    s6 = (s6 - s14); /* 0x3204c: vsub.f32 s6, s6, s14 */
    s7 = (s7 + s13); /* 0x32050: vadd.f32 s7, s7, s13 */
    s2 = (s8 - s2); /* 0x32054: vsub.f32 s2, s8, s2 */
    r1 = r0 + (0x10); /* 0x32058: add.w r1, r0, #0x10 */
    *(float *)(r0 + (0)) = s0; /* 0x3205c: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x32060: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x32064: vstr s1, [r0, #8] */
    *(float *)(r0 + (12)) = s3; /* 0x32068: vstr s3, [r0, #12] */
    *(float *)(r1 + (0)) = s5; /* 0x3206c: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s6; /* 0x32070: vstr s6, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x32074: vstr s7, [r1, #8] */
    *(float *)(r1 + (12)) = s2; /* 0x32078: vstr s2, [r1, #12] */
    return; /* 0x32080: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    uintptr_t r0 = (uintptr_t)knob, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30f2e: ldr r2, [pc, #0x3b0] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30f30: ldr r3, [pc, #0x3ac] */
    r12 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x30f32: ldr.w r12, [pc, #0x3b8] */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x30f3a: ldrh r1, [r0] */
    r1 = r2 + ((r1 << 2)); /* 0x30f3c: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x30f40: ldr r2, [pc, #0x3a0] */
    s16 = *(float *)(r1 + (0)); /* 0x30f42: vldr s16, [r1] */
    *(float *)(r2 + (12)) = s16; /* 0x30f46: vstr s16, [r2, #12] */
    r1 = *(uint16_t *)(r0 + (2)); /* 0x30f4a: ldrh r1, [r0, #0x2] */
    r1 = r3 + ((r1 << 2)); /* 0x30f4c: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30f50: vldr s0, [r1] */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 2048); /* 0x30f54: ldr r1, [pc, #0x390] */
    *(float *)(r2 + (20)) = s0; /* 0x30f56: vstr s0, [r2, #20] */
    r3 = *(uint16_t *)(r0 + (4)); /* 0x30f5a: ldrh r3, [r0, #0x4] */
    s1 = *(float *)(r1 + (0)); /* 0x30f5c: vldr s1, [r1] */
    s0 = from_bits(r3); /* 0x30f60: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30f64: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30f68: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (28)) = s0; /* 0x30f6c: vstr s0, [r2, #28] */
    r3 = *(uint16_t *)(r0 + (6)); /* 0x30f70: ldrh r3, [r0, #0x6] */
    r3 = r12 + ((r3 << 2)); /* 0x30f72: add.w r3, r12, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x30f76: vldr s0, [r3] */
    *(float *)(r2 + (36)) = s0; /* 0x30f7a: vstr s0, [r2, #36] */
    r3 = *(uint16_t *)(r0 + (8)); /* 0x30f7e: ldrh r3, [r0, #0x8] */
    s0 = from_bits(r3); /* 0x30f80: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30f84: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30f88: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (44)) = s0; /* 0x30f8c: vstr s0, [r2, #44] */
    r0 = *(uint16_t *)(r0 + (10)); /* 0x30f90: ldrh r0, [r0, #0xa] */
    s0 = from_bits(r0); /* 0x30f92: vmov s0, r0 */
    r0 = 0x0; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x30f96: movs r0, #0x0 */
    s2 = (float)to_bits(s0); /* 0x30f98: vcvt.f32.u32 s2, s0 */
    s3 = 0x0.0p+0f; /* 0x30f9c: vldr s3, [pc, #848] */
    s0 = 0x0.0p+0f; /* 0x30fa0: vldr s0, [pc, #844] */
    r1 = (uintptr_t)((uint8_t *)state + 160); /* 0x30fa4: ldr r1, [pc, #0x34c] */
    s1 = (s2 * s1); /* 0x30fa6: vmul.f32 s1, s2, s1 */
    *(float *)(r2 + (52)) = s1; /* 0x30faa: vstr s1, [r2, #52] */
    *(float *)(r2 + (0)) = s3; /* 0x30fae: vstr s3, [r2] */
    *(float *)(r2 + (4)) = s0; /* 0x30fb2: vstr s0, [r2, #4] */
    *(ScalarWord *)(r1 + (12)) = r0; /* 0x30fb6: str r0, [r1, #0xc] */
    *(ScalarWord *)(r1 + (16)) = r0; /* 0x30fb8: str r0, [r1, #0x10] */
    *(ScalarWord *)(r1 + (20)) = r0; /* 0x30fba: str r0, [r1, #0x14] */
    *(ScalarWord *)(r1 + (24)) = r0; /* 0x30fbc: str r0, [r1, #0x18] */
    *(ScalarWord *)(r1 + (28)) = r0; /* 0x30fbe: str r0, [r1, #0x1c] */
    *(ScalarWord *)(r1 + (32)) = r0; /* 0x30fc0: str r0, [r1, #0x20] */
    *(ScalarWord *)(r2 + (80)) = r0; /* 0x30fc2: str r0, [r2, #0x50] */
    *(ScalarWord *)(r2 + (84)) = r0; /* 0x30fc4: str r0, [r2, #0x54] */
    *(ScalarWord *)(r2 + (88)) = r0; /* 0x30fc6: str r0, [r2, #0x58] */
    *(ScalarWord *)(r2 + (92)) = r0; /* 0x30fc8: str r0, [r2, #0x5c] */
    *(ScalarWord *)(r1 + (60)) = r0; /* 0x30fca: str r0, [r1, #0x3c] */
    *(ScalarWord *)(r1 + (64)) = r0; /* 0x30fcc: str r0, [r1, #0x40] */
    *(ScalarWord *)(r1 + (68)) = r0; /* 0x30fce: str r0, [r1, #0x44] */
    *(ScalarWord *)(r1 + (72)) = r0; /* 0x30fd0: str r0, [r1, #0x48] */
    *(ScalarWord *)(r1 + (76)) = r0; /* 0x30fd2: str r0, [r1, #0x4c] */
    *(ScalarWord *)(r1 + (80)) = r0; /* 0x30fd4: str r0, [r1, #0x50] */
    *(ScalarWord *)(r1 + (116)) = r0; /* 0x30fd6: str r0, [r1, #0x74] */
    *(ScalarWord *)(r1 + (120)) = r0; /* 0x30fd8: str r0, [r1, #0x78] */
    *(ScalarWord *)(r1 + (124)) = r0; /* 0x30fda: str r0, [r1, #0x7c] */
    *(ScalarWord *)(r1 + (128)) = r0; /* 0x30fdc: str.w r0, [r1, #0x80] */
    *(ScalarWord *)(r1 + (132)) = r0; /* 0x30fe0: str.w r0, [r1, #0x84] */
    *(ScalarWord *)(r1 + (136)) = r0; /* 0x30fe4: str.w r0, [r1, #0x88] */
    *(ScalarWord *)(r1 + (140)) = r0; /* 0x30fe8: str.w r0, [r1, #0x8c] */
    *(ScalarWord *)(r1 + (144)) = r0; /* 0x30fec: str.w r0, [r1, #0x90] */
    *(ScalarWord *)(r1 + (160)) = r0; /* 0x30ff0: str.w r0, [r1, #0xa0] */
    *(ScalarWord *)(r1 + (164)) = r0; /* 0x30ff4: str.w r0, [r1, #0xa4] */
    *(ScalarWord *)(r1 + (168)) = r0; /* 0x30ff8: str.w r0, [r1, #0xa8] */
    *(ScalarWord *)(r1 + (172)) = r0; /* 0x30ffc: str.w r0, [r1, #0xac] */
    *(ScalarWord *)(r1 + (176)) = r0; /* 0x31000: str.w r0, [r1, #0xb0] */
    *(ScalarWord *)(r1 + (180)) = r0; /* 0x31004: str.w r0, [r1, #0xb4] */
    *(ScalarWord *)(r1 + (196)) = r0; /* 0x31008: str.w r0, [r1, #0xc4] */
    *(ScalarWord *)(r1 + (200)) = r0; /* 0x3100c: str.w r0, [r1, #0xc8] */
    *(ScalarWord *)(r1 + (204)) = r0; /* 0x31010: str.w r0, [r1, #0xcc] */
    *(ScalarWord *)(r1 + (208)) = r0; /* 0x31014: str.w r0, [r1, #0xd0] */
    *(ScalarWord *)(r1 + (212)) = r0; /* 0x31018: str.w r0, [r1, #0xd4] */
    *(ScalarWord *)(r1 + (216)) = r0; /* 0x3101c: str.w r0, [r1, #0xd8] */
    *(ScalarWord *)(r1 + (232)) = r0; /* 0x31020: str.w r0, [r1, #0xe8] */
    *(ScalarWord *)(r1 + (236)) = r0; /* 0x31024: str.w r0, [r1, #0xec] */
    *(ScalarWord *)(r1 + (240)) = r0; /* 0x31028: str.w r0, [r1, #0xf0] */
    *(ScalarWord *)(r1 + (244)) = r0; /* 0x3102c: str.w r0, [r1, #0xf4] */
    *(ScalarWord *)(r1 + (248)) = r0; /* 0x31030: str.w r0, [r1, #0xf8] */
    *(ScalarWord *)(r1 + (252)) = r0; /* 0x31034: str.w r0, [r1, #0xfc] */
    *(ScalarWord *)(r1 + (268)) = r0; /* 0x31038: str.w r0, [r1, #0x10c] */
    *(ScalarWord *)(r1 + (272)) = r0; /* 0x3103c: str.w r0, [r1, #0x110] */
    *(ScalarWord *)(r1 + (276)) = r0; /* 0x31040: str.w r0, [r1, #0x114] */
    *(ScalarWord *)(r1 + (280)) = r0; /* 0x31044: str.w r0, [r1, #0x118] */
    *(ScalarWord *)(r1 + (284)) = r0; /* 0x31048: str.w r0, [r1, #0x11c] */
    *(ScalarWord *)(r1 + (288)) = r0; /* 0x3104c: str.w r0, [r1, #0x120] */
    *(ScalarWord *)(r1 + (304)) = r0; /* 0x31050: str.w r0, [r1, #0x130] */
    *(ScalarWord *)(r1 + (308)) = r0; /* 0x31054: str.w r0, [r1, #0x134] */
    *(ScalarWord *)(r1 + (312)) = r0; /* 0x31058: str.w r0, [r1, #0x138] */
    *(ScalarWord *)(r1 + (316)) = r0; /* 0x3105c: str.w r0, [r1, #0x13c] */
    *(ScalarWord *)(r1 + (320)) = r0; /* 0x31060: str.w r0, [r1, #0x140] */
    *(ScalarWord *)(r1 + (324)) = r0; /* 0x31064: str.w r0, [r1, #0x144] */
    *(ScalarWord *)(r1 + (340)) = r0; /* 0x31068: str.w r0, [r1, #0x154] */
    *(ScalarWord *)(r1 + (344)) = r0; /* 0x3106c: str.w r0, [r1, #0x158] */
    *(ScalarWord *)(r1 + (348)) = r0; /* 0x31070: str.w r0, [r1, #0x15c] */
    *(ScalarWord *)(r1 + (352)) = r0; /* 0x31074: str.w r0, [r1, #0x160] */
    *(ScalarWord *)(r1 + (356)) = r0; /* 0x31078: str.w r0, [r1, #0x164] */
    *(ScalarWord *)(r1 + (360)) = r0; /* 0x3107c: str.w r0, [r1, #0x168] */
    *(ScalarWord *)(r1 + (376)) = r0; /* 0x31080: str.w r0, [r1, #0x178] */
    *(ScalarWord *)(r1 + (380)) = r0; /* 0x31084: str.w r0, [r1, #0x17c] */
    *(ScalarWord *)(r1 + (384)) = r0; /* 0x31088: str.w r0, [r1, #0x180] */
    *(ScalarWord *)(r1 + (388)) = r0; /* 0x3108c: str.w r0, [r1, #0x184] */
    *(ScalarWord *)(r1 + (392)) = r0; /* 0x31090: str.w r0, [r1, #0x188] */
    *(ScalarWord *)(r1 + (396)) = r0; /* 0x31094: str.w r0, [r1, #0x18c] */
    *(ScalarWord *)(r1 + (412)) = r0; /* 0x31098: str.w r0, [r1, #0x19c] */
    *(ScalarWord *)(r1 + (416)) = r0; /* 0x3109c: str.w r0, [r1, #0x1a0] */
    *(ScalarWord *)(r1 + (420)) = r0; /* 0x310a0: str.w r0, [r1, #0x1a4] */
    *(ScalarWord *)(r1 + (424)) = r0; /* 0x310a4: str.w r0, [r1, #0x1a8] */
    *(ScalarWord *)(r1 + (428)) = r0; /* 0x310a8: str.w r0, [r1, #0x1ac] */
    *(ScalarWord *)(r1 + (432)) = r0; /* 0x310ac: str.w r0, [r1, #0x1b0] */
    r1 = 0xa0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x310b0: movs r1, #0xa0 */
    r0 = (uintptr_t)((uint8_t *)state + 596); /* 0x310b2: ldr r0, [pc, #0x244] */
    memset((void *)r0, 0, r1); /* 0x310b4: bl 0x3012c <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x12c> */
    s0 = 0x1.8981200000000p+10f; /* 0x310b8: vldr s0, [pc, #576] */
    r0 = (uintptr_t)((uint8_t *)state + 160); /* 0x310bc: ldr r0, [pc, #0x234] */
    s1 = -0x1.8736260000000p+11f; /* 0x310be: vldr s1, [pc, #576] */
    s2 = 0x1.84eb380000000p+10f; /* 0x310c2: vldr s2, [pc, #576] */
    s3 = -0x1.fcb32c0000000p+0f; /* 0x310c6: vldr s3, [pc, #576] */
    s4 = 0x1.f9684a0000000p-1f; /* 0x310ca: vldr s4, [pc, #576] */
    *(float *)(r0 + (0)) = s0; /* 0x310ce: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x310d2: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x310d6: vstr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 56); /* 0x310da: ldr r0, [pc, #0x234] */
    *(float *)(r0 + (0)) = s3; /* 0x310dc: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x310e0: vstr s4, [r0, #4] */
    s3 = 0x1.f323640000000p-2f; /* 0x310e4: vldr s3, [pc, #556] */
    s4 = -0x1.f323640000000p-2f; /* 0x310e8: vldr s4, [pc, #556] */
    s1 = 0x1.cde0de0000000p-2f; /* 0x310ec: vldr s1, [pc, #556] */
    s2 = -0x1.e646ca0000000p-1f; /* 0x310f0: vldr s2, [pc, #556] */
    s0 = 0x1.a09ae00000000p-2f; /* 0x310f4: vldr s0, [pc, #556] */
    s3 = (s16 * s3); /* 0x310f8: vmul.f32 s3, s16, s3 */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x310fc: adds r0, #0x8 */
    s4 = (s16 * s4); /* 0x310fe: vmul.f32 s4, s16, s4 */
    s0 = -s0 + (s16 * s2); /* 0x31102: vnmls.f32 s0, s16, s2 */
    *(float *)(r0 + (0)) = s3; /* 0x31106: vstr s3, [r0] */
    s1 = (s16 + s1); /* 0x3110a: vadd.f32 s1, s16, s1 */
    *(float *)(r0 + (4)) = s4; /* 0x3110e: vstr s4, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x31112: adds r0, #0x8 */
    *(float *)(r0 + (0)) = s1; /* 0x31114: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x31118: vstr s0, [r0, #4] */
    s18 = 0x1.b5af940000000p-2f; /* 0x3111c: vldr s18, [pc, #520] */
    s0 = s18; /* 0x31120: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, false); /* 0x31124: bl 0x30a7c <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0xa7c> */
    s1 = 0x1.69fbe80000000p+0f; /* 0x31128: vldr s1, [pc, #512] */
    s16 = (s0 / s1); /* 0x3112c: vdiv.f32 s16, s0, s1 */
    s0 = s18; /* 0x31130: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x31134: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x2c8> */
    s17 = 1.000000e+00f; /* 0x31138: vmov.f32 s17, #1.000000e+00 */
    s1 = 5.000000e-01f; /* 0x3113c: vmov.f32 s1, #5.000000e-01 */
    s0 = (s17 - s0); /* 0x31140: vsub.f32 s0, s17, s0 */
    r4 = (uintptr_t)((uint8_t *)state + 196); /* 0x31144: ldr r4, [pc, #0x1e8] */
    s0 = (s0 * s1); /* 0x31146: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (0)) = s0; /* 0x3114a: vstr s0, [r4] */
    s0 = s18; /* 0x3114e: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x31152: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x31156: vsub.f32 s0, s17, s0 */
    s1 = (s16 + s17); /* 0x3115a: vadd.f32 s1, s16, s17 */
    r0 = r4 + (0xc); /* 0x3115e: add.w r0, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x31162: vstr s0, [r4, #4] */
    s0 = *(float *)(r4 + (0)); /* 0x31166: vldr s0, [r4] */
    *(float *)(r4 + (8)) = s0; /* 0x3116a: vstr s0, [r4, #8] */
    *(float *)(r0 + (0)) = s1; /* 0x3116e: vstr s1, [r0] */
    s0 = s18; /* 0x31172: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x31176: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x2c8> */
    s1 = -2.000000e+00f; /* 0x3117a: vmov.f32 s1, #-2.000000e+00 */
    r0 = r4 + (0xc); /* 0x3117e: add.w r0, r4, #0xc */
    s0 = (s0 * s1); /* 0x31182: vmul.f32 s0, s0, s1 */
    s1 = (s17 - s16); /* 0x31186: vsub.f32 s1, s17, s16 */
    *(float *)(r0 + (4)) = s0; /* 0x3118a: vstr s0, [r0, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x3118e: vstr s1, [r0, #8] */
    update_tone(); /* 0x31192: bl 0x31cdc <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x1cdc> */
    update_presence(); /* 0x31196: bl 0x321c4 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x21c4> */
    s17 = 0x1.b687820000000p-1f; /* 0x3119a: vldr s17, [pc, #408] */
    s18 = -0x1.b5c22a0000000p+0f; /* 0x3119e: vldr s18, [pc, #408] */
    s19 = 0x1.b4fdd80000000p-1f; /* 0x311a2: vldr s19, [pc, #408] */
    s20 = -0x1.fd074a0000000p+0f; /* 0x311a6: vldr s20, [pc, #408] */
    s21 = 0x1.fa7b160000000p-1f; /* 0x311aa: vldr s21, [pc, #408] */
    s22 = 0x1.a1f13c0000000p-4f; /* 0x311ae: vldr s22, [pc, #408] */
    r2 = r4 + (0xb8); /* 0x311b2: add.w r2, r4, #0xb8 */
    s23 = -0x1.a02a6a0000000p-3f; /* 0x311b6: vldr s23, [pc, #404] */
    s24 = 0x1.9ebbc80000000p-4f; /* 0x311ba: vldr s24, [pc, #404] */
    s25 = -0x1.ff46460000000p+0f; /* 0x311be: vldr s25, [pc, #404] */
    s0 = -0x1.bd68d80000000p+0f; /* 0x311c2: vldr s0, [pc, #404] */
    s1 = 0x1.fe8f0c0000000p-1f; /* 0x311c6: vldr s1, [pc, #404] */
    s2 = 0x1.c0f43e0000000p-1f; /* 0x311ca: vldr s2, [pc, #404] */
    r3 = r2 + (0x24); /* 0x311ce: add.w r3, r2, #0x24 */
    s3 = 0x1.b9efa00000000p-1f; /* 0x311d2: vldr s3, [pc, #400] */
    s4 = -0x1.fe8f320000000p+0f; /* 0x311d6: vldr s4, [pc, #400] */
    s5 = 0x1.fd28040000000p-1f; /* 0x311da: vldr s5, [pc, #400] */
    s6 = 0x1.c6f6180000000p-1f; /* 0x311de: vldr s6, [pc, #400] */
    r1 = r2 + (0x48); /* 0x311e2: add.w r1, r2, #0x48 */
    s7 = 0x1.b3f2260000000p-1f; /* 0x311e6: vldr s7, [pc, #396] */
    s8 = -0x1.f8409c0000000p+0f; /* 0x311ea: vldr s8, [pc, #396] */
    s9 = 0x1.f08bbc0000000p-1f; /* 0x311ee: vldr s9, [pc, #396] */
    s10 = 0x1.6b2ee40000000p+0f; /* 0x311f2: vldr s10, [pc, #396] */
    r12 = r1 + (0x24); /* 0x311f6: add.w r12, r1, #0x24 */
    s11 = 0x1.52fffa0000000p-2f; /* 0x311fa: vldr s11, [pc, #392] */
    s12 = 0x1.6d1a300000000p-4f; /* 0x311fe: vldr s12, [pc, #392] */
    s13 = 0x1.69212c0000000p-11f; /* 0x31202: vldr s13, [pc, #392] */
    s14 = 0x1.bd68d80000000p+0f; /* 0x31206: vldr s14, [pc, #392] */
    r4 = r1 + (0x48); /* 0x3120a: add.w r4, r1, #0x48 */
    s15 = 0x1.2a945e0000000p-5f; /* 0x3120e: vldr s15, [pc, #388] */
    s16 = 0x1.6bd10a0000000p-9f; /* 0x31212: vldr s16, [pc, #388] */
    r0 = r1 - (0x6c); /* 0x31216: sub.w r0, r1, #0x6c */
    *(float *)(r0 + (0)) = s17; /* 0x3121a: vstr s17, [r0] */
    s17 = 0x1.27759e0000000p-3f; /* 0x3121e: vldr s17, [pc, #380] */
    r5 = (uintptr_t)((uint8_t *)state + 144); /* 0x31222: ldr r5, [pc, #0x17c] */
    *(float *)(r0 + (4)) = s18; /* 0x31224: vstr s18, [r0, #4] */
    s18 = 0x1.1a8c740000000p-6f; /* 0x31228: vldr s18, [pc, #376] */
    *(float *)(r0 + (8)) = s19; /* 0x3122c: vstr s19, [r0, #8] */
    s19 = 0x1.bd68d80000000p+0f; /* 0x31230: vldr s19, [pc, #348] */
    r6 = r5 - (0x28); /* 0x31234: sub.w r6, r5, #0x28 */
    flags_add(r0, 0xd8, &n, &z, &c, &v); r0 = r0 + (0xd8); /* 0x31238: adds r0, #0xd8 */
    *(float *)(r6 + (0)) = s20; /* 0x3123a: vstr s20, [r6] */
    s20 = 0x1.4ff1c40000000p-2f; /* 0x3123e: vldr s20, [pc, #360] */
    *(float *)(r6 + (4)) = s21; /* 0x31242: vstr s21, [r6, #4] */
    s21 = 0x1.a2e7f60000000p-6f; /* 0x31246: vldr s21, [pc, #356] */
    *(float *)(r2 + (0)) = s22; /* 0x3124a: vstr s22, [r2] */
    s22 = -0x1.39976a0000000p+0f; /* 0x3124e: vldr s22, [pc, #352] */
    *(float *)(r2 + (4)) = s23; /* 0x31252: vstr s23, [r2, #4] */
    *(float *)(r2 + (8)) = s24; /* 0x31256: vstr s24, [r2, #8] */
    r2 = r5 - (0x20); /* 0x3125a: sub.w r2, r5, #0x20 */
    r6 = r5 + (0x8); /* 0x3125e: add.w r6, r5, #0x8 */
    *(float *)(r2 + (0)) = s25; /* 0x31262: vstr s25, [r2] */
    s23 = 0x1.efe3380000000p-3f; /* 0x31266: vldr s23, [pc, #332] */
    *(float *)(r2 + (4)) = s1; /* 0x3126a: vstr s1, [r2, #4] */
    *(float *)(r3 + (0)) = s2; /* 0x3126e: vstr s2, [r3] */
    flags_add(r2, 0x8, &n, &z, &c, &v); r2 = r2 + (0x8); /* 0x31272: adds r2, #0x8 */
    *(float *)(r3 + (4)) = s0; /* 0x31274: vstr s0, [r3, #4] */
    *(float *)(r3 + (8)) = s3; /* 0x31278: vstr s3, [r3, #8] */
    *(float *)(r2 + (0)) = s4; /* 0x3127c: vstr s4, [r2] */
    *(float *)(r2 + (4)) = s5; /* 0x31280: vstr s5, [r2, #4] */
    *(float *)(r1 + (0)) = s6; /* 0x31284: vstr s6, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x31288: vstr s0, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x3128c: vstr s7, [r1, #8] */
    r1 = r2 + (0x8); /* 0x31290: add.w r1, r2, #0x8 */
    *(float *)(r1 + (0)) = s8; /* 0x31294: vstr s8, [r1] */
    *(float *)(r1 + (4)) = s9; /* 0x31298: vstr s9, [r1, #4] */
    *(float *)(r12 + (0)) = s10; /* 0x3129c: vstr s10, [r12] */
    flags_add(r1, 0x8, &n, &z, &c, &v); r1 = r1 + (0x8); /* 0x312a0: adds r1, #0x8 */
    *(float *)(r12 + (4)) = s0; /* 0x312a2: vstr s0, [r12, #4] */
    *(float *)(r12 + (8)) = s11; /* 0x312a6: vstr s11, [r12, #8] */
    *(float *)(r1 + (0)) = s12; /* 0x312aa: vstr s12, [r1] */
    *(float *)(r1 + (4)) = s13; /* 0x312ae: vstr s13, [r1, #4] */
    *(float *)(r4 + (0)) = s14; /* 0x312b2: vstr s14, [r4] */
    *(float *)(r4 + (4)) = s15; /* 0x312b6: vstr s15, [r4, #4] */
    *(float *)(r4 + (8)) = s16; /* 0x312ba: vstr s16, [r4, #8] */
    *(float *)(r5 + (0)) = s17; /* 0x312be: vstr s17, [r5] */
    *(float *)(r5 + (4)) = s18; /* 0x312c2: vstr s18, [r5, #4] */
    *(float *)(r0 + (0)) = s19; /* 0x312c6: vstr s19, [r0] */
    *(float *)(r0 + (4)) = s20; /* 0x312ca: vstr s20, [r0, #4] */
    *(float *)(r0 + (8)) = s21; /* 0x312ce: vstr s21, [r0, #8] */
    *(float *)(r6 + (0)) = s22; /* 0x312d2: vstr s22, [r6] */
    *(float *)(r6 + (4)) = s23; /* 0x312d6: vstr s23, [r6, #4] */
    return; /* 0x312de: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    uintptr_t lr = 0, r0 = (uintptr_t)data, r1 = count, r10 = 0, r11 = 0, r12 = 0, r2 = (uintptr_t)knob, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    _Alignas(8) float scratch[9];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x313bc: ldr r0, [pc, #0x3fc] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r9 = r1 - (0x0); /* 0x313be: subs.w r9, r1, #0x0 */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x313c2: ldr r5, [pc, #0x3fc] */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 2048); /* 0x313c4: ldr r1, [pc, #0x3fc] */
    r3 = *(uint16_t *)(r2 + (0)); /* 0x313cc: ldrh r3, [r2] */
    s24 = 0x0.0p+0f; /* 0x313ce: vldr s24, [pc, #1016] */
    r10 = (uintptr_t)on; /* 0x313d2: ldr.w r10, [sp, #0x80] */
    r4 = 0x0; /* 0x313d6: mov.w r4, #0x0 */
    r3 = r0 + ((r3 << 2)); /* 0x313da: add.w r3, r0, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x313de: vldr s0, [r3] */
    *(float *)(r5 + (8)) = s0; /* 0x313e2: vstr s0, [r5, #8] */
    r3 = *(uint16_t *)(r2 + (2)); /* 0x313e6: ldrh r3, [r2, #0x2] */
    r0 = r0 + ((r3 << 2)); /* 0x313e8: add.w r0, r0, r3, lsl #2 */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x313ec: ldr r3, [pc, #0x3dc] */
    s0 = *(float *)(r0 + (0)); /* 0x313ee: vldr s0, [r0] */
    *(float *)(r5 + (16)) = s0; /* 0x313f2: vstr s0, [r5, #16] */
    r0 = *(uint16_t *)(r2 + (4)); /* 0x313f6: ldrh r0, [r2, #0x4] */
    s1 = *(float *)(r1 + (0)); /* 0x313f8: vldr s1, [r1] */
    s0 = from_bits(r0); /* 0x313fc: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x31400: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31404: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (24)) = s0; /* 0x31408: vstr s0, [r5, #24] */
    r0 = *(uint16_t *)(r2 + (6)); /* 0x3140c: ldrh r0, [r2, #0x6] */
    r0 = r3 + ((r0 << 2)); /* 0x3140e: add.w r0, r3, r0, lsl #2 */
    s0 = *(float *)(r0 + (0)); /* 0x31412: vldr s0, [r0] */
    *(float *)(r5 + (32)) = s0; /* 0x31416: vstr s0, [r5, #32] */
    r0 = *(uint16_t *)(r2 + (8)); /* 0x3141a: ldrh r0, [r2, #0x8] */
    s0 = from_bits(r0); /* 0x3141c: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x31420: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31424: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (40)) = s0; /* 0x31428: vstr s0, [r5, #40] */
    r0 = *(uint16_t *)(r2 + (10)); /* 0x3142c: ldrh r0, [r2, #0xa] */
    s0 = from_bits(r0); /* 0x3142e: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x31432: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31436: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (48)) = s0; /* 0x3143a: vstr s0, [r5, #48] */
    if (z || n != v) { return; } /* 0x31448: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s17 = 0x1.a36e2e0000000p-14f; /* 0x3144c: vldr s17, [pc, #896] */
    s20 = 0x1.f323640000000p-2f; /* 0x31450: vldr s20, [pc, #896] */
    s21 = -0x1.f323640000000p-2f; /* 0x31454: vldr s21, [pc, #896] */
    s22 = 0x1.cde0de0000000p-2f; /* 0x31458: vldr s22, [pc, #896] */
    s23 = -0x1.e646ca0000000p-1f; /* 0x3145c: vldr s23, [pc, #896] */
    s19 = 0x1.a09ae00000000p-2f; /* 0x31460: vldr s19, [pc, #896] */
    r7 = (uintptr_t)((uint8_t *)state + 64); /* 0x31464: ldr r7, [pc, #0x380] */
    r6 = (uintptr_t)((uint8_t *)state + 220); /* 0x31466: ldr r6, [pc, #0x384] */
L31468:
    s0 = *(float *)(r5 + (12)); /* 0x31468: vldr s0, [r5, #12] */
    s6 = *(float *)(r5 + (8)); /* 0x3146c: vldr s6, [r5, #8] */
    fn = s0 < s6; fz = s0 == s6; fv = (s0 != s0) || (s6 != s6); fc = s0 >= s6 || fv; /* 0x31470: vcmp.f32 s0, s6 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31474: vmrs APSR_nzcv, fpscr */
    if (z) { goto L314a2; } /* 0x31478: beq 0x314a2 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x14a2> */
    fn = s6 < s0; fz = s6 == s0; fv = (s6 != s6) || (s0 != s0); fc = s6 >= s0 || fv; /* 0x3147a: vcmpe.f32 s6, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3147e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31494; } /* 0x31482: ble 0x31494 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x1494> */
    s4 = (s0 + s17); /* 0x31484: vadd.f32 s4, s0, s17 */
    fn = s4 < s6; fz = s4 == s6; fv = (s4 != s4) || (s6 != s6); fc = s4 >= s6 || fv; /* 0x31488: vcmpe.f32 s4, s6 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3148c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314a6; } /* 0x31490: ble 0x314a6 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x14a6> */
    goto L314a2; /* 0x31492: b 0x314a2 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x14a2> */
L31494:
    s4 = (s0 - s17); /* 0x31494: vsub.f32 s4, s0, s17 */
    fn = s4 < s6; fz = s4 == s6; fv = (s4 != s4) || (s6 != s6); fc = s4 >= s6 || fv; /* 0x31498: vcmpe.f32 s4, s6 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3149c: vmrs APSR_nzcv, fpscr */
    if (c) { goto L314a6; } /* 0x314a0: bhs 0x314a6 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x14a6> */
L314a2:
    s4 = s6; /* 0x314a2: vmov.f32 s4, s6 */
L314a6:
    *(float *)(r5 + (12)) = s4; /* 0x314a6: vstr s4, [r5, #12] */
    s1 = *(float *)(r5 + (28)); /* 0x314aa: vldr s1, [r5, #28] */
    s2 = *(float *)(r5 + (24)); /* 0x314ae: vldr s2, [r5, #24] */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x314b2: vcmp.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314b6: vmrs APSR_nzcv, fpscr */
    if (z) { goto L314e4; } /* 0x314ba: beq 0x314e4 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x14e4> */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x314bc: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314c0: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314d6; } /* 0x314c4: ble 0x314d6 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x14d6> */
    s0 = (s1 + s17); /* 0x314c6: vadd.f32 s0, s1, s17 */
    fn = s0 < s2; fz = s0 == s2; fv = (s0 != s0) || (s2 != s2); fc = s0 >= s2 || fv; /* 0x314ca: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314ce: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314e8; } /* 0x314d2: ble 0x314e8 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x14e8> */
    goto L314e4; /* 0x314d4: b 0x314e4 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x14e4> */
L314d6:
    s0 = (s1 - s17); /* 0x314d6: vsub.f32 s0, s1, s17 */
    fn = s0 < s2; fz = s0 == s2; fv = (s0 != s0) || (s2 != s2); fc = s0 >= s2 || fv; /* 0x314da: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314de: vmrs APSR_nzcv, fpscr */
    if (c) { goto L314e8; } /* 0x314e2: bhs 0x314e8 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x14e8> */
L314e4:
    s0 = s2; /* 0x314e4: vmov.f32 s0, s2 */
L314e8:
    *(float *)(r5 + (28)) = s0; /* 0x314e8: vstr s0, [r5, #28] */
    s0 = *(float *)(r5 + (36)); /* 0x314ec: vldr s0, [r5, #36] */
    s7 = *(float *)(r5 + (32)); /* 0x314f0: vldr s7, [r5, #32] */
    fn = s0 < s7; fz = s0 == s7; fv = (s0 != s0) || (s7 != s7); fc = s0 >= s7 || fv; /* 0x314f4: vcmp.f32 s0, s7 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314f8: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31526; } /* 0x314fc: beq 0x31526 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x1526> */
    fn = s7 < s0; fz = s7 == s0; fv = (s7 != s7) || (s0 != s0); fc = s7 >= s0 || fv; /* 0x314fe: vcmpe.f32 s7, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31502: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31518; } /* 0x31506: ble 0x31518 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x1518> */
    s0 = (s0 + s17); /* 0x31508: vadd.f32 s0, s0, s17 */
    fn = s0 < s7; fz = s0 == s7; fv = (s0 != s0) || (s7 != s7); fc = s0 >= s7 || fv; /* 0x3150c: vcmpe.f32 s0, s7 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31510: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3152a; } /* 0x31514: ble 0x3152a <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x152a> */
    goto L31526; /* 0x31516: b 0x31526 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x1526> */
L31518:
    s0 = (s0 - s17); /* 0x31518: vsub.f32 s0, s0, s17 */
    fn = s0 < s7; fz = s0 == s7; fv = (s0 != s0) || (s7 != s7); fc = s0 >= s7 || fv; /* 0x3151c: vcmpe.f32 s0, s7 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31520: vmrs APSR_nzcv, fpscr */
    if (c) { goto L3152a; } /* 0x31524: bhs 0x3152a <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x152a> */
L31526:
    s0 = s7; /* 0x31526: vmov.f32 s0, s7 */
L3152a:
    *(float *)(r5 + (36)) = s0; /* 0x3152a: vstr s0, [r5, #36] */
    s1 = *(float *)(r5 + (44)); /* 0x3152e: vldr s1, [r5, #44] */
    s3 = *(float *)(r5 + (40)); /* 0x31532: vldr s3, [r5, #40] */
    fn = s1 < s3; fz = s1 == s3; fv = (s1 != s1) || (s3 != s3); fc = s1 >= s3 || fv; /* 0x31536: vcmp.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3153a: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31568; } /* 0x3153e: beq 0x31568 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x1568> */
    fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; /* 0x31540: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31544: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3155a; } /* 0x31548: ble 0x3155a <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x155a> */
    s2 = (s1 + s17); /* 0x3154a: vadd.f32 s2, s1, s17 */
    fn = s2 < s3; fz = s2 == s3; fv = (s2 != s2) || (s3 != s3); fc = s2 >= s3 || fv; /* 0x3154e: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31552: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3156c; } /* 0x31556: ble 0x3156c <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x156c> */
    goto L31568; /* 0x31558: b 0x31568 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x1568> */
L3155a:
    s2 = (s1 - s17); /* 0x3155a: vsub.f32 s2, s1, s17 */
    fn = s2 < s3; fz = s2 == s3; fv = (s2 != s2) || (s3 != s3); fc = s2 >= s3 || fv; /* 0x3155e: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31562: vmrs APSR_nzcv, fpscr */
    if (c) { goto L3156c; } /* 0x31566: bhs 0x3156c <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x156c> */
L31568:
    s2 = s3; /* 0x31568: vmov.f32 s2, s3 */
L3156c:
    *(float *)(r5 + (44)) = s2; /* 0x3156c: vstr s2, [r5, #44] */
    s1 = *(float *)(r5 + (52)); /* 0x31570: vldr s1, [r5, #52] */
    s5 = *(float *)(r5 + (48)); /* 0x31574: vldr s5, [r5, #48] */
    fn = s1 < s5; fz = s1 == s5; fv = (s1 != s1) || (s5 != s5); fc = s1 >= s5 || fv; /* 0x31578: vcmp.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3157c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L315aa; } /* 0x31580: beq 0x315aa <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x15aa> */
    fn = s5 < s1; fz = s5 == s1; fv = (s5 != s5) || (s1 != s1); fc = s5 >= s1 || fv; /* 0x31582: vcmpe.f32 s5, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31586: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3159c; } /* 0x3158a: ble 0x3159c <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x159c> */
    s1 = (s1 + s17); /* 0x3158c: vadd.f32 s1, s1, s17 */
    fn = s1 < s5; fz = s1 == s5; fv = (s1 != s1) || (s5 != s5); fc = s1 >= s5 || fv; /* 0x31590: vcmpe.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31594: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L315ae; } /* 0x31598: ble 0x315ae <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x15ae> */
    goto L315aa; /* 0x3159a: b 0x315aa <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x15aa> */
L3159c:
    s1 = (s1 - s17); /* 0x3159c: vsub.f32 s1, s1, s17 */
    fn = s1 < s5; fz = s1 == s5; fv = (s1 != s1) || (s5 != s5); fc = s1 >= s5 || fv; /* 0x315a0: vcmpe.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315a4: vmrs APSR_nzcv, fpscr */
    if (c) { goto L315ae; } /* 0x315a8: bhs 0x315ae <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x15ae> */
L315aa:
    s1 = s5; /* 0x315aa: vmov.f32 s1, s5 */
L315ae:
    *(float *)(r5 + (52)) = s1; /* 0x315ae: vstr s1, [r5, #52] */
    r0 = *(uint8_t *)(r10 + (0)); /* 0x315b2: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x315b6: cmp r0, #0x0 */
    if (z) { goto L31cc8; } /* 0x315b8: beq.w 0x31cc8 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x1cc8> */
    r0 = (uintptr_t)data; /* 0x315bc: ldr r0, [sp, #0x4c] */
    fn = s4 < s6; fz = s4 == s6; fv = (s4 != s4) || (s6 != s6); fc = s4 >= s6 || fv; /* 0x315be: vcmp.f32 s4, s6 */
    r8 = r0 + ((r4 << 2)); /* 0x315c2: add.w r8, r0, r4, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315c6: vmrs APSR_nzcv, fpscr */
    s16 = *(float *)(r8 + (0)); /* 0x315ca: vldr s16, [r8] */
    if (z) { goto L315f6; } /* 0x315ce: beq 0x315f6 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x15f6> */
    s6 = s19; /* 0x315d0: vmov.f32 s6, s19 */
    s8 = (s4 * s20); /* 0x315d4: vmul.f32 s8, s4, s20 */
    s9 = (s4 * s21); /* 0x315d8: vmul.f32 s9, s4, s21 */
    s6 = -s6 + (s4 * s23); /* 0x315dc: vnmls.f32 s6, s4, s23 */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x315e0: ldr r0, [pc, #0x20c] */
    s4 = (s4 + s22); /* 0x315e2: vadd.f32 s4, s4, s22 */
    *(float *)(r7 + (0)) = s8; /* 0x315e6: vstr s8, [r7] */
    *(float *)(r7 + (4)) = s9; /* 0x315ea: vstr s9, [r7, #4] */
    *(float *)(r0 + (0)) = s4; /* 0x315ee: vstr s4, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x315f2: vstr s6, [r0, #4] */
L315f6:
    fn = s1 < s5; fz = s1 == s5; fv = (s1 != s1) || (s5 != s5); fc = s1 >= s5 || fv; /* 0x315f6: vcmp.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315fa: vmrs APSR_nzcv, fpscr */
    if (z) { fn = s0 < s7; fz = s0 == s7; fv = (s0 != s0) || (s7 != s7); fc = s0 >= s7 || fv; } /* 0x31600: vcmpeq.f32 s0, s7 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x31604: vmrseq APSR_nzcv, fpscr */
    if (z) { fn = s2 < s3; fz = s2 == s3; fv = (s2 != s2) || (s3 != s3); fc = s2 >= s3 || fv; } /* 0x31608: vcmpeq.f32 s2, s3 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x3160c: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L31616; } /* 0x31610: beq 0x31616 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x1616> */
    update_tone(); /* 0x31612: bl 0x31cdc <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x1cdc> */
L31616:
    s1 = *(float *)(r5 + (20)); /* 0x31616: vldr s1, [r5, #20] */
    s0 = *(float *)(r5 + (16)); /* 0x3161a: vldr s0, [r5, #16] */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x3161e: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31622: vmrs APSR_nzcv, fpscr */
    if (!z) { *(float *)(r5 + (20)) = s0; } /* 0x31628: vstrne s0, [r5, #20] */
    if (!z) { update_presence(); } /* 0x3162c: blne 0x321c4 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x21c4> */
    r0 = (uintptr_t)((uint8_t *)state + 172); /* 0x31630: ldr r0, [pc, #0x1c0] */
    r2 = (uintptr_t)((uint8_t *)state + 80); /* 0x31632: ldr r2, [pc, #0x1c4] */
    *(float *)(r0 + (0)) = s16; /* 0x31634: vstr s16, [r0] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31638: adds r0, #0xc */
    lr = r0 - (0x18); /* 0x3163a: sub.w lr, r0, #0x18 */
    s1 = *(float *)(r0 + (4)); /* 0x3163e: vldr s1, [r0, #4] */
    s0 = *(float *)(lr + (0)); /* 0x31642: vldr s0, [lr] */
    s8 = *(float *)(lr + (4)); /* 0x31646: vldr s8, [lr, #4] */
    lr = r0 - (0xc); /* 0x3164a: sub.w lr, r0, #0xc */
    s0 = (s16 * s0); /* 0x3164e: vmul.f32 s0, s16, s0 */
    s6 = *(float *)(lr + (8)); /* 0x31652: vldr s6, [lr, #8] */
    lr = r0 - (0x18); /* 0x31656: sub.w lr, r0, #0x18 */
    s3 = *(float *)(r0 + (8)); /* 0x3165a: vldr s3, [r0, #8] */
    s7 = *(float *)(lr + (8)); /* 0x3165e: vldr s7, [lr, #8] */
    lr = r2 - (0x18); /* 0x31662: sub.w lr, r2, #0x18 */
    r12 = r0 + (0xc); /* 0x31666: add.w r12, r0, #0xc */
    s5 = *(float *)(lr + (0)); /* 0x3166a: vldr s5, [lr] */
    s4 = *(float *)(lr + (4)); /* 0x3166e: vldr s4, [lr, #4] */
    lr = r0 - (0xc); /* 0x31672: sub.w lr, r0, #0xc */
    r1 = r0 + (0x30); /* 0x31676: add.w r1, r0, #0x30 */
    s2 = *(float *)(lr + (4)); /* 0x3167a: vldr s2, [lr, #4] */
    r11 = r0 + (0x18); /* 0x3167e: add.w r11, r0, #0x18 */
    r3 = r2 + (0x8); /* 0x31682: add.w r3, r2, #0x8 */
    s0 = s0 + (s2 * s8); /* 0x31686: vmla.f32 s0, s2, s8 */
    s0 = s0 + (s6 * s7); /* 0x3168a: vmla.f32 s0, s6, s7 */
    s0 = s0 - (s1 * s5); /* 0x3168e: vmls.f32 s0, s1, s5 */
    s0 = s0 - (s3 * s4); /* 0x31692: vmls.f32 s0, s3, s4 */
    *(float *)(r0 + (0)) = s0; /* 0x31696: vstr s0, [r0] */
    *(float *)(lr + (8)) = s2; /* 0x3169a: vstr s2, [lr, #8] */
    *(float *)(lr + (4)) = s16; /* 0x3169e: vstr s16, [lr, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x316a2: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x316a6: vstr s0, [r0, #4] */
    *(float *)(r2 + (0)) = s0; /* 0x316aa: vstr s0, [r2] */
    s1 = *(float *)(r7 + (0)); /* 0x316ae: vldr s1, [r7] */
    s6 = *(float *)(r7 + (4)); /* 0x316b2: vldr s6, [r7, #4] */
    s5 = *(float *)(r2 + (4)); /* 0x316b6: vldr s5, [r2, #4] */
    s1 = (s0 * s1); /* 0x316ba: vmul.f32 s1, s0, s1 */
    r0 = r2 - (0x8); /* 0x316be: sub.w r0, r2, #0x8 */
    s2 = *(float *)(r3 + (4)); /* 0x316c2: vldr s2, [r3, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x316c6: vldr s4, [r0, #4] */
    s1 = s1 + (s5 * s6); /* 0x316ca: vmla.f32 s1, s5, s6 */
    s3 = *(float *)(r0 + (0)); /* 0x316ce: vldr s3, [r0] */
    s1 = s1 - (s2 * s4); /* 0x316d2: vmls.f32 s1, s2, s4 */
    s2 = (s1 / s3); /* 0x316d6: vdiv.f32 s2, s1, s3 */
    *(float *)(r3 + (0)) = s2; /* 0x316da: vstr s2, [r3] */
    *(float *)(r2 + (4)) = s0; /* 0x316de: vstr s0, [r2, #4] */
    *(float *)(r3 + (4)) = s2; /* 0x316e2: vstr s2, [r3, #4] */
    *(float *)(r6 + (0)) = s2; /* 0x316e6: vstr s2, [r6] */
    s1 = *(float *)(r12 + (0)); /* 0x316ea: vldr s1, [r12] */
    s10 = *(float *)(r12 + (4)); /* 0x316ee: vldr s10, [r12, #4] */
    s3 = *(float *)(r6 + (4)); /* 0x316f2: vldr s3, [r6, #4] */
    s1 = (s2 * s1); /* 0x316f6: vmul.f32 s1, s2, s1 */
    s9 = *(float *)(r12 + (8)); /* 0x316fa: vldr s9, [r12, #8] */
    s8 = *(float *)(r6 + (8)); /* 0x316fe: vldr s8, [r6, #8] */
    s7 = *(float *)(r11 + (4)); /* 0x31702: vldr s7, [r11, #4] */
    s1 = s1 + (s3 * s10); /* 0x31706: vmla.f32 s1, s3, s10 */
    s0 = *(float *)(r1 + (4)); /* 0x3170a: vldr s0, [r1, #4] */
    s5 = *(float *)(r1 + (8)); /* 0x3170e: vldr s5, [r1, #8] */
    s6 = *(float *)(r11 + (8)); /* 0x31712: vldr s6, [r11, #8] */
    s4 = *(float *)(r11 + (0)); /* 0x31716: vldr s4, [r11] */
    r12 = sp; /* 0x3171a: mov r12, sp */
    s1 = s1 + (s8 * s9); /* 0x3171c: vmla.f32 s1, s8, s9 */
    s9 = 3.000000e+00f; /* 0x31720: vmov.f32 s9, #3.000000e+00 */
    s8 = 2.000000e+00f; /* 0x31724: vmov.f32 s8, #2.000000e+00 */
    s1 = s1 - (s0 * s7); /* 0x31728: vmls.f32 s1, s0, s7 */
    s1 = s1 - (s5 * s6); /* 0x3172c: vmls.f32 s1, s5, s6 */
    s18 = (s1 / s4); /* 0x31730: vdiv.f32 s18, s1, s4 */
    s4 = -0x1.99999a0000000p-1f; /* 0x31734: vldr s4, [pc, #200] */
    *(float *)(r1 + (0)) = s18; /* 0x31738: vstr s18, [r1] */
    *(float *)(r6 + (8)) = s3; /* 0x3173c: vstr s3, [r6, #8] */
    *(float *)(r6 + (4)) = s2; /* 0x31740: vstr s2, [r6, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x31744: vstr s0, [r1, #8] */
    *(float *)(r1 + (4)) = s18; /* 0x31748: vstr s18, [r1, #4] */
    *(float *)(r5 + (0)) = s18; /* 0x3174c: vstr s18, [r5] */
    s1 = *(float *)(r5 + (4)); /* 0x31750: vldr s1, [r5, #4] */
    s3 = 0x1.99999a0000000p-1f; /* 0x31754: vldr s3, [pc, #164] */
    *(float *)(sp + (0)) = s1; /* 0x31758: vstr s1, [sp] */
    s7 = (s18 - s1); /* 0x3175c: vsub.f32 s7, s18, s1 */
    r2 = 0x3f4ccccdu; /* 0x31760: ldr r2, [pc, #0xa0] */
    r0 = 0x0; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x31762: movs r0, #0x0 */
    r11 = 0xbf4ccccdu; /* 0x31764: ldr.w r11, [pc, #0xa0] */
    r3 = sp + (0x10); /* 0x31768: add r3, sp, #0x10 */
    s6 = 0x1.0000000000000p-10f; /* 0x3176a: vldr s6, [pc, #160] */
    s0 = (s7 / s9); /* 0x3176e: vdiv.f32 s0, s7, s9 */
    s7 = s1; /* 0x31772: vmov.f32 s7, s1 */
    s5 = -8.500000e+00f; /* 0x31776: vmov.f32 s5, #-8.500000e+00 */
    s2 = 1.000000e+00f; /* 0x3177a: vmov.f32 s2, #1.000000e+00 */
    s16 = s24; /* 0x3177e: vmov.f32 s16, s24 */
    s7 = s7 + (s0 * s8); /* 0x31782: vmla.f32 s7, s0, s8 */
    s8 = s1; /* 0x31786: vmov.f32 s8, s1 */
    s8 = s8 + (s0 * s9); /* 0x3178a: vmla.f32 s8, s0, s9 */
    s0 = (s1 + s0); /* 0x3178e: vadd.f32 s0, s1, s0 */
    *(float *)(sp + (4)) = s0; /* 0x31792: vstr s0, [sp, #4] */
    *(float *)(sp + (8)) = s7; /* 0x31796: vstr s7, [sp, #8] */
    *(float *)(sp + (12)) = s8; /* 0x3179a: vstr s8, [sp, #12] */
L317a0:
    r1 = r12 + ((r0 << 2)); /* 0x317a0: add.w r1, r12, r0, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x317a4: vldr s0, [r1] */
    r1 = to_bits(s0); /* 0x317a8: vmov r1, s0 */
    fn = s16 < s0; fz = s16 == s0; fv = (s16 != s16) || (s0 != s0); fc = s16 >= s0 || fv; /* 0x317ac: vcmpe.f32 s16, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x317b0: vmrs APSR_nzcv, fpscr */
    s1 = -s0; /* 0x317b4: vneg.f32 s1, s0 */
    goto L31810; /* 0x317b8: b 0x31810 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x1810> */
L31810:
    s1 = (!z && n == v) ? s1 : s0; /* 0x31810: vselgt.f32 s1, s1, s0 */
    flags_sub(r1, r2, &n, &z, &c, &v); /* 0x31814: cmp r1, r2 */
    if (n == v) { r1 = r3 + ((r0 << 2)); } /* 0x31818: addge.w r1, r3, r0, lsl #2 */
    if (n == v) { *(float *)(r1 + (0)) = s3; } /* 0x3181c: vstrge s3, [r1] */
    if (n == v) { goto L31886; } /* 0x31820: bge 0x31886 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x1886> */
    r1 = to_bits(s0); /* 0x31822: vmov r1, s0 */
    flags_sub(r1, r11, &n, &z, &c, &v); /* 0x31826: cmp r1, r11 */
    if (c) { r1 = r3 + ((r0 << 2)); } /* 0x3182a: addhs.w r1, r3, r0, lsl #2 */
    if (c) { *(float *)(r1 + (0)) = s4; } /* 0x3182e: vstrhs s4, [r1] */
    if (c) { goto L31886; } /* 0x31832: bhs 0x31886 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x1886> */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x31834: vcmpe.f32 s0, #0 */
    r1 = r3 + ((r0 << 2)); /* 0x31838: add.w r1, r3, r0, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3183c: vmrs APSR_nzcv, fpscr */
    s0 = (s1 * s5); /* 0x31840: vmul.f32 s0, s1, s5 */
    s7 = s2; /* 0x31844: vmov.f32 s7, s2 */
    s7 = s7 + (s0 * s6); /* 0x31848: vmla.f32 s7, s0, s6 */
    s0 = (s7 * s7); /* 0x3184c: vmul.f32 s0, s7, s7 */
    s0 = (s0 * s0); /* 0x31850: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31854: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31858: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3185c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31860: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31864: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31868: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3186c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31870: vmul.f32 s0, s0, s0 */
    s0 = (s2 - s0); /* 0x31874: vsub.f32 s0, s2, s0 */
    if (!z && n == v) { s0 = (s0 * s3); } /* 0x3187a: vmulgt.f32 s0, s0, s3 */
    if (z || n != v) { s0 = (s0 * s4); } /* 0x3187e: vmulle.f32 s0, s0, s4 */
    *(float *)(r1 + (0)) = s0; /* 0x31882: vstr s0, [r1] */
L31886:
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x31886: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x31888: cmp r0, #0x4 */
    if (n != v) { goto L317a0; } /* 0x3188a: blt 0x317a0 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x17a0> */
    r1 = (uintptr_t)((uint8_t *)state + 596); /* 0x3188c: ldr r1, [pc, #0x3f8] */
    r2 = 0x90; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x3188e: movs r2, #0x90 */
    r11 = r1; /* 0x31890: mov r11, r1 */
    r0 = r11 + (0x10); /* 0x31892: add.w r0, r11, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x31896: bl 0x300b2 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0xb2> */
    s0 = *(float *)(sp + (16)); /* 0x3189a: vldr s0, [sp, #16] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 2052); /* 0x3189e: ldr r3, [pc, #0x3ec] */
    r0 = 0x27; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x318a0: movs r0, #0x27 */
    *(float *)(r11 + (12)) = s0; /* 0x318a2: vstr s0, [r11, #12] */
    s0 = *(float *)(sp + (20)); /* 0x318a6: vldr s0, [sp, #20] */
    *(float *)(r11 + (8)) = s0; /* 0x318aa: vstr s0, [r11, #8] */
    s0 = *(float *)(sp + (24)); /* 0x318ae: vldr s0, [sp, #24] */
    *(float *)(r11 + (4)) = s0; /* 0x318b2: vstr s0, [r11, #4] */
    s0 = *(float *)(sp + (28)); /* 0x318b6: vldr s0, [sp, #28] */
    *(float *)(r11 + (0)) = s0; /* 0x318ba: vstr s0, [r11] */
L318c0:
    r1 = r3 + ((r0 << 2)); /* 0x318c0: add.w r1, r3, r0, lsl #2 */
    r2 = r11 + ((r0 << 2)); /* 0x318c4: add.w r2, r11, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x318c8: vldr s2, [r1] */
    s3 = *(float *)(r2 + (0)); /* 0x318cc: vldr s3, [r2] */
    s0 = *(float *)(r1 + (-4)); /* 0x318d0: vldr s0, [r1, #-4] */
    s1 = *(float *)(r2 + (-4)); /* 0x318d4: vldr s1, [r2, #-4] */
    s16 = s16 + (s2 * s3); /* 0x318d8: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x318dc: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x318de: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x318e2: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L318c0; } /* 0x318e6: bgt 0x318c0 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x18c0> */
    r1 = (uintptr_t)((uint8_t *)state + 276); /* 0x318e8: ldr r1, [pc, #0x3a4] */
    *(float *)(r5 + (4)) = s18; /* 0x318ea: vstr s18, [r5, #4] */
    r2 = r1 - (0x20); /* 0x318ee: sub.w r2, r1, #0x20 */
    *(float *)(r1 + (0)) = s16; /* 0x318f2: vstr s16, [r1] */
    s1 = *(float *)(r2 + (0)); /* 0x318f6: vldr s1, [r2] */
    s3 = *(float *)(r2 + (4)); /* 0x318fa: vldr s3, [r2, #4] */
    s0 = *(float *)(r1 + (4)); /* 0x318fe: vldr s0, [r1, #4] */
    s2 = (s16 * s1); /* 0x31902: vmul.f32 s2, s16, s1 */
    s1 = *(float *)(r2 + (8)); /* 0x31906: vldr s1, [r2, #8] */
    s5 = *(float *)(r1 + (8)); /* 0x3190a: vldr s5, [r1, #8] */
    s6 = *(float *)(r2 + (12)); /* 0x3190e: vldr s6, [r2, #12] */
    s2 = s2 + (s0 * s3); /* 0x31912: vmla.f32 s2, s0, s3 */
    s3 = *(float *)(r1 + (12)); /* 0x31916: vldr s3, [r1, #12] */
    r0 = r1 + (0x10); /* 0x3191a: add.w r0, r1, #0x10 */
    r2 = r0 - (0x20); /* 0x3191e: sub.w r2, r0, #0x20 */
    s4 = *(float *)(r2 + (4)); /* 0x31922: vldr s4, [r2, #4] */
    s2 = s2 + (s5 * s1); /* 0x31926: vmla.f32 s2, s5, s1 */
    s1 = *(float *)(r0 + (4)); /* 0x3192a: vldr s1, [r0, #4] */
    s7 = *(float *)(r2 + (12)); /* 0x3192e: vldr s7, [r2, #12] */
    s2 = s2 + (s3 * s6); /* 0x31932: vmla.f32 s2, s3, s6 */
    s6 = *(float *)(r2 + (8)); /* 0x31936: vldr s6, [r2, #8] */
    s3 = *(float *)(r0 + (8)); /* 0x3193a: vldr s3, [r0, #8] */
    s2 = s2 - (s1 * s4); /* 0x3193e: vmls.f32 s2, s1, s4 */
    s4 = *(float *)(r0 + (12)); /* 0x31942: vldr s4, [r0, #12] */
    s2 = s2 - (s3 * s6); /* 0x31946: vmls.f32 s2, s3, s6 */
    s6 = *(float *)(r2 + (0)); /* 0x3194a: vldr s6, [r2] */
    s2 = s2 - (s4 * s7); /* 0x3194e: vmls.f32 s2, s4, s7 */
    s4 = (s2 / s6); /* 0x31952: vdiv.f32 s4, s2, s6 */
    *(float *)(r0 + (0)) = s4; /* 0x31956: vstr s4, [r0] */
    *(float *)(r1 + (12)) = s5; /* 0x3195a: vstr s5, [r1, #12] */
    *(float *)(r1 + (8)) = s0; /* 0x3195e: vstr s0, [r1, #8] */
    *(float *)(r1 + (4)) = s16; /* 0x31962: vstr s16, [r1, #4] */
    *(float *)(r0 + (12)) = s3; /* 0x31966: vstr s3, [r0, #12] */
    *(float *)(r0 + (8)) = s1; /* 0x3196a: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s4; /* 0x3196e: vstr s4, [r0, #4] */
    s0 = *(float *)(r5 + (28)); /* 0x31972: vldr s0, [r5, #28] */
    flags_add(r0, 0x1c, &n, &z, &c, &v); r0 = r0 + (0x1c); /* 0x31976: adds r0, #0x1c */
    s1 = (s4 * s0); /* 0x31978: vmul.f32 s1, s4, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x3197c: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31980: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x31982: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31986: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x3198a: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x3198c: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x31990: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31994: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31998: subs r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x3199a: vmla.f32 s0, s3, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x3199e: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x319a2: ldr r0, [pc, #0x2f0] */
    s6 = *(float *)(r0 + (0)); /* 0x319a4: vldr s6, [r0] */
    s0 = s0 + (s4 * s5); /* 0x319a8: vmla.f32 s0, s4, s5 */
    r0 = r1 + (0x38); /* 0x319ac: add.w r0, r1, #0x38 */
    s2 = *(float *)(r0 + (4)); /* 0x319b0: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x319b4: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x319b8: ldr r0, [pc, #0x2d8] */
    s0 = s0 - (s2 * s6); /* 0x319ba: vmls.f32 s0, s2, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x319be: vldr s5, [r0, #4] */
    r0 = r1 + (0x38); /* 0x319c2: add.w r0, r1, #0x38 */
    s0 = s0 - (s4 * s5); /* 0x319c6: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x319ca: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x319ce: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x319d0: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x319d4: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x319d8: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x319da: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x319de: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x319e2: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x319e4: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x319e8: subs r0, #0xc */
    s2 = *(float *)(r0 + (0)); /* 0x319ea: vldr s2, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x319ee: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x319f2: adds r0, #0xc */
    s2 = (s0 * s2); /* 0x319f4: vmul.f32 s2, s0, s2 */
    s1 = *(float *)(r0 + (4)); /* 0x319f8: vldr s1, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x319fc: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31a00: subs r0, #0xc */
    s2 = s2 + (s1 * s3); /* 0x31a02: vmla.f32 s2, s1, s3 */
    s5 = *(float *)(r0 + (8)); /* 0x31a06: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 104); /* 0x31a0a: ldr r0, [pc, #0x28c] */
    s6 = *(float *)(r0 + (0)); /* 0x31a0c: vldr s6, [r0] */
    s2 = s2 + (s4 * s5); /* 0x31a10: vmla.f32 s2, s4, s5 */
    r0 = r1 + (0x5c); /* 0x31a14: add.w r0, r1, #0x5c */
    s3 = *(float *)(r0 + (4)); /* 0x31a18: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31a1c: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 104); /* 0x31a20: ldr r0, [pc, #0x274] */
    s2 = s2 - (s3 * s6); /* 0x31a22: vmls.f32 s2, s3, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31a26: vldr s5, [r0, #4] */
    r0 = r1 + (0x5c); /* 0x31a2a: add.w r0, r1, #0x5c */
    s2 = s2 - (s4 * s5); /* 0x31a2e: vmls.f32 s2, s4, s5 */
    *(float *)(r0 + (0)) = s2; /* 0x31a32: vstr s2, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31a36: subs r0, #0xc */
    *(float *)(r0 + (8)) = s1; /* 0x31a38: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31a3c: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31a40: adds r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31a42: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31a46: vstr s2, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31a4a: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s2; /* 0x31a4c: vstr s2, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31a50: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x31a52: vldr s1, [r0] */
    s0 = *(float *)(r0 + (4)); /* 0x31a56: vldr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31a5a: adds r0, #0xc */
    s1 = (s2 * s1); /* 0x31a5c: vmul.f32 s1, s2, s1 */
    s3 = *(float *)(r0 + (4)); /* 0x31a60: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31a64: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31a68: subs r0, #0xc */
    s1 = s1 + (s3 * s0); /* 0x31a6a: vmla.f32 s1, s3, s0 */
    s5 = *(float *)(r0 + (8)); /* 0x31a6e: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 112); /* 0x31a72: ldr r0, [pc, #0x228] */
    s6 = *(float *)(r0 + (0)); /* 0x31a74: vldr s6, [r0] */
    s1 = s1 + (s4 * s5); /* 0x31a78: vmla.f32 s1, s4, s5 */
    r0 = r1 + (0x80); /* 0x31a7c: add.w r0, r1, #0x80 */
    s0 = *(float *)(r0 + (4)); /* 0x31a80: vldr s0, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31a84: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 112); /* 0x31a88: ldr r0, [pc, #0x210] */
    s1 = s1 - (s0 * s6); /* 0x31a8a: vmls.f32 s1, s0, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31a8e: vldr s5, [r0, #4] */
    r0 = r1 + (0x80); /* 0x31a92: add.w r0, r1, #0x80 */
    s1 = s1 - (s4 * s5); /* 0x31a96: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31a9a: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31a9e: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31aa0: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31aa4: vstr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31aa8: adds r0, #0xc */
    *(float *)(r0 + (8)) = s0; /* 0x31aaa: vstr s0, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31aae: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31ab2: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x31ab4: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31ab8: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x31aba: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31abe: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31ac2: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x31ac4: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x31ac8: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31acc: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31ad0: subs r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x31ad2: vmla.f32 s0, s3, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x31ad6: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 120); /* 0x31ada: ldr r0, [pc, #0x1c4] */
    s6 = *(float *)(r0 + (0)); /* 0x31adc: vldr s6, [r0] */
    s0 = s0 + (s4 * s5); /* 0x31ae0: vmla.f32 s0, s4, s5 */
    r0 = r1 + (0xa4); /* 0x31ae4: add.w r0, r1, #0xa4 */
    s2 = *(float *)(r0 + (4)); /* 0x31ae8: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31aec: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 120); /* 0x31af0: ldr r0, [pc, #0x1ac] */
    s0 = s0 - (s2 * s6); /* 0x31af2: vmls.f32 s0, s2, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31af6: vldr s5, [r0, #4] */
    r0 = r1 + (0xb0); /* 0x31afa: add.w r0, r1, #0xb0 */
    s0 = s0 - (s4 * s5); /* 0x31afe: vmls.f32 s0, s4, s5 */
    r1 = r0 - (0xc); /* 0x31b02: sub.w r1, r0, #0xc */
    r2 = (uintptr_t)((uint8_t *)state + 136); /* 0x31b06: ldr r2, [pc, #0x1a0] */
    *(float *)(r1 + (0)) = s0; /* 0x31b08: vstr s0, [r1] */
    r1 = r0 - (0x18); /* 0x31b0c: sub.w r1, r0, #0x18 */
    *(float *)(r1 + (8)) = s3; /* 0x31b10: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31b14: vstr s1, [r1, #4] */
    r1 = r0 - (0xc); /* 0x31b18: sub.w r1, r0, #0xc */
    *(float *)(r1 + (8)) = s2; /* 0x31b1c: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x31b20: vstr s0, [r1, #4] */
    r1 = r0 + (0xc); /* 0x31b24: add.w r1, r0, #0xc */
    *(float *)(r1 + (0)) = s0; /* 0x31b28: vstr s0, [r1] */
    s1 = *(float *)(r0 + (0)); /* 0x31b2c: vldr s1, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31b30: vldr s2, [r0, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x31b34: vldr s3, [r1, #4] */
    s1 = (s0 * s1); /* 0x31b38: vmul.f32 s1, s0, s1 */
    r1 = (uintptr_t)((uint8_t *)state + 128); /* 0x31b3c: ldr r1, [pc, #0x164] */
    s1 = s1 + (s3 * s2); /* 0x31b3e: vmla.f32 s1, s3, s2 */
    s2 = *(float *)(r0 + (8)); /* 0x31b42: vldr s2, [r0, #8] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31b46: adds r0, #0xc */
    s5 = *(float *)(r1 + (4)); /* 0x31b48: vldr s5, [r1, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31b4c: vldr s4, [r0, #8] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31b50: adds r0, #0xc */
    s1 = s1 + (s4 * s2); /* 0x31b52: vmla.f32 s1, s4, s2 */
    s4 = *(float *)(r1 + (0)); /* 0x31b56: vldr s4, [r1] */
    s2 = *(float *)(r0 + (4)); /* 0x31b5a: vldr s2, [r0, #4] */
    r1 = r0 - (0xc); /* 0x31b5e: sub.w r1, r0, #0xc */
    s1 = s1 - (s2 * s4); /* 0x31b62: vmls.f32 s1, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x31b66: vldr s4, [r0, #8] */
    s1 = s1 - (s4 * s5); /* 0x31b6a: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31b6e: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x31b72: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x31b76: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x31b7a: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31b7e: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31b82: adds r0, #0x18 */
    r1 = r0 - (0xc); /* 0x31b84: sub.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s1; /* 0x31b88: vstr s1, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x31b8c: vldr s0, [r1] */
    s3 = *(float *)(r1 + (4)); /* 0x31b90: vldr s3, [r1, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x31b94: vldr s2, [r0, #4] */
    s0 = (s1 * s0); /* 0x31b98: vmul.f32 s0, s1, s0 */
    s4 = *(float *)(r1 + (8)); /* 0x31b9c: vldr s4, [r1, #8] */
    r1 = r0 + (0xc); /* 0x31ba0: add.w r1, r0, #0xc */
    s5 = *(float *)(r2 + (4)); /* 0x31ba4: vldr s5, [r2, #4] */
    s0 = s0 + (s2 * s3); /* 0x31ba8: vmla.f32 s0, s2, s3 */
    s3 = *(float *)(r0 + (8)); /* 0x31bac: vldr s3, [r0, #8] */
    s0 = s0 + (s3 * s4); /* 0x31bb0: vmla.f32 s0, s3, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31bb4: vldr s4, [r2] */
    s3 = *(float *)(r1 + (4)); /* 0x31bb8: vldr s3, [r1, #4] */
    s0 = s0 - (s3 * s4); /* 0x31bbc: vmls.f32 s0, s3, s4 */
    s4 = *(float *)(r1 + (8)); /* 0x31bc0: vldr s4, [r1, #8] */
    s0 = s0 - (s4 * s5); /* 0x31bc4: vmls.f32 s0, s4, s5 */
    *(float *)(r1 + (0)) = s0; /* 0x31bc8: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s2; /* 0x31bcc: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31bd0: vstr s1, [r0, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x31bd4: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x31bd8: vstr s0, [r1, #4] */
    r1 = r0 + (0x24); /* 0x31bdc: add.w r1, r0, #0x24 */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31be0: adds r0, #0x18 */
    *(float *)(r1 + (0)) = s0; /* 0x31be2: vstr s0, [r1] */
    s1 = *(float *)(r0 + (0)); /* 0x31be6: vldr s1, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31bea: vldr s2, [r0, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x31bee: vldr s3, [r1, #4] */
    s1 = (s0 * s1); /* 0x31bf2: vmul.f32 s1, s0, s1 */
    s4 = *(float *)(r0 + (8)); /* 0x31bf6: vldr s4, [r0, #8] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31bfa: adds r0, #0x18 */
    flags_add(r2, 0x8, &n, &z, &c, &v); r2 = r2 + (0x8); /* 0x31bfc: adds r2, #0x8 */
    s1 = s1 + (s3 * s2); /* 0x31bfe: vmla.f32 s1, s3, s2 */
    s2 = *(float *)(r1 + (8)); /* 0x31c02: vldr s2, [r1, #8] */
    s5 = *(float *)(r2 + (4)); /* 0x31c06: vldr s5, [r2, #4] */
    s1 = s1 + (s2 * s4); /* 0x31c0a: vmla.f32 s1, s2, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31c0e: vldr s4, [r2] */
    s2 = *(float *)(r0 + (4)); /* 0x31c12: vldr s2, [r0, #4] */
    s1 = s1 - (s2 * s4); /* 0x31c16: vmls.f32 s1, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x31c1a: vldr s4, [r0, #8] */
    s1 = s1 - (s4 * s5); /* 0x31c1e: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31c22: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x31c26: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x31c2a: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x31c2e: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31c32: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31c36: adds r0, #0x18 */
    r1 = r0 - (0xc); /* 0x31c38: sub.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s1; /* 0x31c3c: vstr s1, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x31c40: vldr s0, [r1] */
    s3 = *(float *)(r0 + (4)); /* 0x31c44: vldr s3, [r0, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x31c48: vldr s4, [r1, #8] */
    s2 = (s1 * s0); /* 0x31c4c: vmul.f32 s2, s1, s0 */
    s0 = *(float *)(r1 + (4)); /* 0x31c50: vldr s0, [r1, #4] */
    flags_add(r2, 0x8, &n, &z, &c, &v); r2 = r2 + (0x8); /* 0x31c54: adds r2, #0x8 */
    r1 = r0 + (0xc); /* 0x31c56: add.w r1, r0, #0xc */
    s2 = s2 + (s3 * s0); /* 0x31c5a: vmla.f32 s2, s3, s0 */
    s0 = *(float *)(r0 + (8)); /* 0x31c5e: vldr s0, [r0, #8] */
    s5 = *(float *)(r2 + (4)); /* 0x31c62: vldr s5, [r2, #4] */
    s2 = s2 + (s0 * s4); /* 0x31c66: vmla.f32 s2, s0, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31c6a: vldr s4, [r2] */
    s0 = *(float *)(r1 + (4)); /* 0x31c6e: vldr s0, [r1, #4] */
    s2 = s2 - (s0 * s4); /* 0x31c72: vmls.f32 s2, s0, s4 */
    s4 = *(float *)(r1 + (8)); /* 0x31c76: vldr s4, [r1, #8] */
    s2 = s2 - (s4 * s5); /* 0x31c7a: vmls.f32 s2, s4, s5 */
    *(float *)(r1 + (0)) = s2; /* 0x31c7e: vstr s2, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x31c82: vstr s3, [r0, #8] */
    goto L31cac; /* 0x31c86: b 0x31cac <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x1cac> */
L31cac:
    *(float *)(r0 + (4)) = s1; /* 0x31cac: vstr s1, [r0, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x31cb0: vstr s0, [r1, #8] */
    s0 = 7.000000e+00f; /* 0x31cb4: vmov.f32 s0, #7.000000e+00 */
    *(float *)(r1 + (4)) = s2; /* 0x31cb8: vstr s2, [r1, #4] */
    s0 = (s2 * s0); /* 0x31cbc: vmul.f32 s0, s2, s0 */
    *(float *)(r8 + (0)) = s0; /* 0x31cc0: vstr s0, [r8] */
    *(float *)(r8 + (4)) = s0; /* 0x31cc4: vstr s0, [r8, #4] */
L31cc8:
    flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x31cc8: adds r4, r4, #0x2 */
    flags_sub(r4, r9, &n, &z, &c, &v); /* 0x31cca: cmp r4, r9 */
    if (n != v) { goto L31468; } /* 0x31ccc: blt.w 0x31468 <_binary__workspace_AmperoMini_Effects_stock_AMP_45_DizzleVHSPlus_bin_start+0x1468> */
    return; /* 0x31cd8: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
