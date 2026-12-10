/* C transcription of AMP/51_MesseBass400.bin. SHA-256: 7c5df10e64bf97990ab945d652e96a07da2867258e76a8e0f7ffac73941daf15. */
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

static float state[165];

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
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x310dc: ldr r0, [pc, #0x12c] */
    s2 = 0x1.674d7a0000000p-2f; /* 0x310de: vldr s2, [pc, #304] */
    s9 = 0x1.fe3c280000000p-10f; /* 0x310e2: vldr s9, [pc, #304] */
    s1 = *(float *)(r0 + (28)); /* 0x310e6: vldr s1, [r0, #28] */
    s3 = 0x1.7ffd3a0000000p-13f; /* 0x310ea: vldr s3, [pc, #300] */
    s4 = -0x1.c8080e0000000p-10f; /* 0x310ee: vldr s4, [pc, #300] */
    s6 = 0x1.49ef520000000p-13f; /* 0x310f2: vldr s6, [pc, #300] */
    s5 = 0x1.c8080e0000000p-10f; /* 0x310f6: vldr s5, [pc, #300] */
    s10 = (s1 * s2); /* 0x310fa: vmul.f32 s10, s1, s2 */
    s0 = *(float *)(r0 + (36)); /* 0x310fe: vldr s0, [r0, #36] */
    s11 = 0x1.741f500000000p-10f; /* 0x31102: vldr s11, [pc, #292] */
    s17 = 0x1.086f480000000p-3f; /* 0x31106: vldr s17, [pc, #292] */
    s15 = 0x1.738c7a0000000p-10f; /* 0x3110a: vldr s15, [pc, #292] */
    s18 = 0x1.79fa340000000p-2f; /* 0x3110e: vldr s18, [pc, #292] */
    s19 = 0x1.c62bae0000000p-4f; /* 0x31112: vldr s19, [pc, #292] */
    s12 = 0x1.17b7d80000000p+0f; /* 0x31116: vldr s12, [pc, #292] */
    s13 = -0x1.8bd52c0000000p+1f; /* 0x3111a: vldr s13, [pc, #292] */
    s14 = 0x1.7424140000000p+1f; /* 0x3111e: vldr s14, [pc, #292] */
    s8 = (s1 * s9); /* 0x31122: vmul.f32 s8, s1, s9 */
    s4 = (s1 * s4); /* 0x31126: vmul.f32 s4, s1, s4 */
    s7 = (s10 * s0); /* 0x3112a: vmul.f32 s7, s10, s0 */
    s5 = (s1 * s5); /* 0x3112e: vmul.f32 s5, s1, s5 */
    s8 = s8 + (s0 * s3); /* 0x31132: vmla.f32 s8, s0, s3 */
    s4 = s4 - (s0 * s6); /* 0x31136: vmls.f32 s4, s0, s6 */
    s2 = *(float *)(r0 + (44)); /* 0x3113a: vldr s2, [r0, #44] */
    s7 = s7 - (s0 * s3); /* 0x3113e: vmls.f32 s7, s0, s3 */
    s5 = s5 + (s0 * s6); /* 0x31142: vmla.f32 s5, s0, s6 */
    s12 = (s1 * s12); /* 0x31146: vmul.f32 s12, s1, s12 */
    s8 = s8 + (s2 * s11); /* 0x3114a: vmla.f32 s8, s2, s11 */
    s4 = s4 - (s2 * s15); /* 0x3114e: vmls.f32 s4, s2, s15 */
    s14 = (s1 * s14); /* 0x31152: vmul.f32 s14, s1, s14 */
    s17 = (s1 * s17); /* 0x31156: vmul.f32 s17, s1, s17 */
    s7 = s7 - (s2 * s11); /* 0x3115a: vmls.f32 s7, s2, s11 */
    s13 = (s1 * s13); /* 0x3115e: vmul.f32 s13, s1, s13 */
    s18 = (s1 * s18); /* 0x31162: vmul.f32 s18, s1, s18 */
    s5 = s5 + (s2 * s15); /* 0x31166: vmla.f32 s5, s2, s15 */
    s16 = (s0 * s6); /* 0x3116a: vmul.f32 s16, s0, s6 */
    s19 = (s1 * s19); /* 0x3116e: vmul.f32 s19, s1, s19 */
    s12 = s12 + (s0 * s3); /* 0x31172: vmla.f32 s12, s0, s3 */
    s21 = 0x1.d0ab5e0000000p-1f; /* 0x31176: vldr s21, [pc, #208] */
    s14 = s14 - (s0 * s3); /* 0x3117a: vmls.f32 s14, s0, s3 */
    s8 = s8 + (s17 * s0); /* 0x3117e: vmla.f32 s8, s17, s0 */
    s20 = 3.000000e+00f; /* 0x31182: vmov.f32 s20, #3.000000e+00 */
    s13 = s13 - (s0 * s6); /* 0x31186: vmls.f32 s13, s0, s6 */
    s4 = s4 - (s18 * s0); /* 0x3118a: vmls.f32 s4, s18, s0 */
    s7 = s7 - (s1 * s9); /* 0x3118e: vmls.f32 s7, s1, s9 */
    s16 = s16 - (s1 * s21); /* 0x31192: vmls.f32 s16, s1, s21 */
    s3 = (s1 * s20); /* 0x31196: vmul.f32 s3, s1, s20 */
    s5 = s5 - (s19 * s0); /* 0x3119a: vmls.f32 s5, s19, s0 */
    s12 = s12 + (s17 * s0); /* 0x3119e: vmla.f32 s12, s17, s0 */
    s8 = s8 + (s1 * s2); /* 0x311a2: vmla.f32 s8, s1, s2 */
    s13 = s13 - (s18 * s0); /* 0x311a6: vmls.f32 s13, s18, s0 */
    s4 = s4 - (s3 * s2); /* 0x311aa: vmls.f32 s4, s3, s2 */
    r0 = (uintptr_t)((uint8_t *)state + 220); /* 0x311ae: ldr r0, [pc, #0xac] */
    s14 = s14 + (s10 * s0); /* 0x311b0: vmla.f32 s14, s10, s0 */
    s7 = s7 + (s3 * s2); /* 0x311b4: vmla.f32 s7, s3, s2 */
    s6 = 0x1.95dffc0000000p-10f; /* 0x311b8: vldr s6, [pc, #144] */
    s16 = s16 - (s19 * s0); /* 0x311bc: vmls.f32 s16, s19, s0 */
    s5 = s5 - (s1 * s2); /* 0x311c0: vmls.f32 s5, s1, s2 */
    s11 = 0x1.51be740000000p-10f; /* 0x311c4: vldr s11, [pc, #136] */
    s15 = 0x1.95c5580000000p-10f; /* 0x311c8: vldr s15, [pc, #136] */
    *(float *)(r0 + (0)) = s8; /* 0x311cc: vstr s8, [r0] */
    s21 = 0x1.51d91a0000000p-10f; /* 0x311d0: vldr s21, [pc, #132] */
    s0 = (s12 + s6); /* 0x311d4: vadd.f32 s0, s12, s6 */
    *(float *)(r0 + (4)) = s4; /* 0x311d8: vstr s4, [r0, #4] */
    s6 = (s13 - s11); /* 0x311dc: vsub.f32 s6, s13, s11 */
    *(float *)(r0 + (8)) = s7; /* 0x311e0: vstr s7, [r0, #8] */
    r1 = r0 + (0x10); /* 0x311e4: add.w r1, r0, #0x10 */
    s9 = (s14 - s15); /* 0x311e8: vsub.f32 s9, s14, s15 */
    *(float *)(r0 + (12)) = s5; /* 0x311ec: vstr s5, [r0, #12] */
    s10 = (s16 + s21); /* 0x311f0: vadd.f32 s10, s16, s21 */
    *(float *)(r1 + (0)) = s0; /* 0x311f4: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s6; /* 0x311f8: vstr s6, [r1, #4] */
    *(float *)(r1 + (8)) = s9; /* 0x311fc: vstr s9, [r1, #8] */
    *(float *)(r1 + (12)) = s10; /* 0x31200: vstr s10, [r1, #12] */
    return; /* 0x31208: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    uintptr_t r0 = (uintptr_t)knob, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x304dc: ldr r2, [pc, #0x318] */
    r12 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x304de: ldr.w r12, [pc, #0x324] */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x304e6: ldrh r1, [r0] */
    r1 = r2 + ((r1 << 2)); /* 0x304e8: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x304ec: ldr r2, [pc, #0x30c] */
    s16 = *(float *)(r1 + (0)); /* 0x304ee: vldr s16, [r1] */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 2048); /* 0x304f2: ldr r1, [pc, #0x30c] */
    *(float *)(r2 + (12)) = s16; /* 0x304f4: vstr s16, [r2, #12] */
    r3 = *(uint16_t *)(r0 + (2)); /* 0x304f8: ldrh r3, [r0, #0x2] */
    s1 = *(float *)(r1 + (0)); /* 0x304fa: vldr s1, [r1] */
    s0 = from_bits(r3); /* 0x304fe: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30502: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30506: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (20)) = s0; /* 0x3050a: vstr s0, [r2, #20] */
    r3 = *(uint16_t *)(r0 + (4)); /* 0x3050e: ldrh r3, [r0, #0x4] */
    r3 = r12 + ((r3 << 2)); /* 0x30510: add.w r3, r12, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x30514: vldr s0, [r3] */
    *(float *)(r2 + (28)) = s0; /* 0x30518: vstr s0, [r2, #28] */
    r3 = *(uint16_t *)(r0 + (6)); /* 0x3051c: ldrh r3, [r0, #0x6] */
    s0 = from_bits(r3); /* 0x3051e: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30522: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30526: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (36)) = s0; /* 0x3052a: vstr s0, [r2, #36] */
    r0 = *(uint16_t *)(r0 + (8)); /* 0x3052e: ldrh r0, [r0, #0x8] */
    s0 = from_bits(r0); /* 0x30530: vmov s0, r0 */
    r0 = 0x0; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x30534: movs r0, #0x0 */
    s3 = (float)to_bits(s0); /* 0x30536: vcvt.f32.u32 s3, s0 */
    s0 = 0x0.0p+0f; /* 0x3053a: vldr s0, [pc, #716] */
    s2 = 0x0.0p+0f; /* 0x3053e: vldr s2, [pc, #712] */
    r1 = (uintptr_t)((uint8_t *)state + 136); /* 0x30542: ldr r1, [pc, #0x2c8] */
    s1 = (s3 * s1); /* 0x30544: vmul.f32 s1, s3, s1 */
    *(float *)(r2 + (44)) = s1; /* 0x30548: vstr s1, [r2, #44] */
    *(float *)(r2 + (0)) = s0; /* 0x3054c: vstr s0, [r2] */
    *(float *)(r2 + (4)) = s2; /* 0x30550: vstr s2, [r2, #4] */
    *(ScalarWord *)(r1 + (12)) = r0; /* 0x30554: str r0, [r1, #0xc] */
    *(ScalarWord *)(r1 + (16)) = r0; /* 0x30556: str r0, [r1, #0x10] */
    *(ScalarWord *)(r1 + (20)) = r0; /* 0x30558: str r0, [r1, #0x14] */
    *(ScalarWord *)(r1 + (24)) = r0; /* 0x3055a: str r0, [r1, #0x18] */
    *(ScalarWord *)(r1 + (28)) = r0; /* 0x3055c: str r0, [r1, #0x1c] */
    *(ScalarWord *)(r1 + (32)) = r0; /* 0x3055e: str r0, [r1, #0x20] */
    *(ScalarWord *)(r2 + (72)) = r0; /* 0x30560: str r0, [r2, #0x48] */
    *(ScalarWord *)(r2 + (76)) = r0; /* 0x30562: str r0, [r2, #0x4c] */
    *(ScalarWord *)(r2 + (80)) = r0; /* 0x30564: str r0, [r2, #0x50] */
    *(ScalarWord *)(r2 + (84)) = r0; /* 0x30566: str r0, [r2, #0x54] */
    *(ScalarWord *)(r1 + (60)) = r0; /* 0x30568: str r0, [r1, #0x3c] */
    *(ScalarWord *)(r1 + (64)) = r0; /* 0x3056a: str r0, [r1, #0x40] */
    *(ScalarWord *)(r1 + (68)) = r0; /* 0x3056c: str r0, [r1, #0x44] */
    *(ScalarWord *)(r1 + (72)) = r0; /* 0x3056e: str r0, [r1, #0x48] */
    *(ScalarWord *)(r1 + (76)) = r0; /* 0x30570: str r0, [r1, #0x4c] */
    *(ScalarWord *)(r1 + (80)) = r0; /* 0x30572: str r0, [r1, #0x50] */
    *(ScalarWord *)(r1 + (116)) = r0; /* 0x30574: str r0, [r1, #0x74] */
    *(ScalarWord *)(r1 + (120)) = r0; /* 0x30576: str r0, [r1, #0x78] */
    *(ScalarWord *)(r1 + (124)) = r0; /* 0x30578: str r0, [r1, #0x7c] */
    *(ScalarWord *)(r1 + (128)) = r0; /* 0x3057a: str.w r0, [r1, #0x80] */
    *(ScalarWord *)(r1 + (132)) = r0; /* 0x3057e: str.w r0, [r1, #0x84] */
    *(ScalarWord *)(r1 + (136)) = r0; /* 0x30582: str.w r0, [r1, #0x88] */
    *(ScalarWord *)(r1 + (140)) = r0; /* 0x30586: str.w r0, [r1, #0x8c] */
    *(ScalarWord *)(r1 + (144)) = r0; /* 0x3058a: str.w r0, [r1, #0x90] */
    *(ScalarWord *)(r1 + (160)) = r0; /* 0x3058e: str.w r0, [r1, #0xa0] */
    *(ScalarWord *)(r1 + (164)) = r0; /* 0x30592: str.w r0, [r1, #0xa4] */
    *(ScalarWord *)(r1 + (168)) = r0; /* 0x30596: str.w r0, [r1, #0xa8] */
    *(ScalarWord *)(r1 + (172)) = r0; /* 0x3059a: str.w r0, [r1, #0xac] */
    *(ScalarWord *)(r1 + (176)) = r0; /* 0x3059e: str.w r0, [r1, #0xb0] */
    *(ScalarWord *)(r1 + (180)) = r0; /* 0x305a2: str.w r0, [r1, #0xb4] */
    *(ScalarWord *)(r1 + (196)) = r0; /* 0x305a6: str.w r0, [r1, #0xc4] */
    *(ScalarWord *)(r1 + (200)) = r0; /* 0x305aa: str.w r0, [r1, #0xc8] */
    *(ScalarWord *)(r1 + (204)) = r0; /* 0x305ae: str.w r0, [r1, #0xcc] */
    *(ScalarWord *)(r1 + (208)) = r0; /* 0x305b2: str.w r0, [r1, #0xd0] */
    *(ScalarWord *)(r1 + (212)) = r0; /* 0x305b6: str.w r0, [r1, #0xd4] */
    *(ScalarWord *)(r1 + (216)) = r0; /* 0x305ba: str.w r0, [r1, #0xd8] */
    *(ScalarWord *)(r1 + (232)) = r0; /* 0x305be: str.w r0, [r1, #0xe8] */
    *(ScalarWord *)(r1 + (236)) = r0; /* 0x305c2: str.w r0, [r1, #0xec] */
    *(ScalarWord *)(r1 + (240)) = r0; /* 0x305c6: str.w r0, [r1, #0xf0] */
    *(ScalarWord *)(r1 + (244)) = r0; /* 0x305ca: str.w r0, [r1, #0xf4] */
    *(ScalarWord *)(r1 + (248)) = r0; /* 0x305ce: str.w r0, [r1, #0xf8] */
    *(ScalarWord *)(r1 + (252)) = r0; /* 0x305d2: str.w r0, [r1, #0xfc] */
    *(ScalarWord *)(r1 + (268)) = r0; /* 0x305d6: str.w r0, [r1, #0x10c] */
    *(ScalarWord *)(r1 + (272)) = r0; /* 0x305da: str.w r0, [r1, #0x110] */
    *(ScalarWord *)(r1 + (276)) = r0; /* 0x305de: str.w r0, [r1, #0x114] */
    *(ScalarWord *)(r1 + (280)) = r0; /* 0x305e2: str.w r0, [r1, #0x118] */
    *(ScalarWord *)(r1 + (284)) = r0; /* 0x305e6: str.w r0, [r1, #0x11c] */
    *(ScalarWord *)(r1 + (288)) = r0; /* 0x305ea: str.w r0, [r1, #0x120] */
    *(ScalarWord *)(r1 + (304)) = r0; /* 0x305ee: str.w r0, [r1, #0x130] */
    *(ScalarWord *)(r1 + (308)) = r0; /* 0x305f2: str.w r0, [r1, #0x134] */
    *(ScalarWord *)(r1 + (312)) = r0; /* 0x305f6: str.w r0, [r1, #0x138] */
    *(ScalarWord *)(r1 + (316)) = r0; /* 0x305fa: str.w r0, [r1, #0x13c] */
    *(ScalarWord *)(r1 + (320)) = r0; /* 0x305fe: str.w r0, [r1, #0x140] */
    *(ScalarWord *)(r1 + (324)) = r0; /* 0x30602: str.w r0, [r1, #0x144] */
    *(ScalarWord *)(r1 + (340)) = r0; /* 0x30606: str.w r0, [r1, #0x154] */
    *(ScalarWord *)(r1 + (344)) = r0; /* 0x3060a: str.w r0, [r1, #0x158] */
    *(ScalarWord *)(r1 + (348)) = r0; /* 0x3060e: str.w r0, [r1, #0x15c] */
    *(ScalarWord *)(r1 + (352)) = r0; /* 0x30612: str.w r0, [r1, #0x160] */
    *(ScalarWord *)(r1 + (356)) = r0; /* 0x30616: str.w r0, [r1, #0x164] */
    *(ScalarWord *)(r1 + (360)) = r0; /* 0x3061a: str.w r0, [r1, #0x168] */
    r1 = 0xa0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x3061e: movs r1, #0xa0 */
    r0 = (uintptr_t)((uint8_t *)state + 500); /* 0x30620: ldr r0, [pc, #0x1ec] */
    memset((void *)r0, 0, r1); /* 0x30622: bl 0x3012c <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x12c> */
    s0 = 0x1.e568040000000p+10f; /* 0x30626: vldr s0, [pc, #492] */
    s1 = -0x1.e51b860000000p+11f; /* 0x3062a: vldr s1, [pc, #492] */
    s2 = 0x1.e4cf1e0000000p+10f; /* 0x3062e: vldr s2, [pc, #492] */
    s3 = -0x1.fd78480000000p+0f; /* 0x30632: vldr s3, [pc, #492] */
    s4 = 0x1.faf43c0000000p-1f; /* 0x30636: vldr s4, [pc, #492] */
    r0 = (uintptr_t)((uint8_t *)state + 136); /* 0x3063a: ldr r0, [pc, #0x1d0] */
    *(float *)(r0 + (0)) = s0; /* 0x3063c: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x30640: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x30644: vstr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 48); /* 0x30648: ldr r0, [pc, #0x1dc] */
    *(float *)(r0 + (0)) = s3; /* 0x3064a: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x3064e: vstr s4, [r0, #4] */
    s3 = -0x1.e147ae0000000p-2f; /* 0x30652: vldr s3, [pc, #472] */
    s1 = 0x1.e147ae0000000p-2f; /* 0x30656: vldr s1, [pc, #472] */
    s5 = 0x1.000fcc0000000p+0f; /* 0x3065a: vldr s5, [pc, #472] */
    s0 = (s16 * s16); /* 0x3065e: vmul.f32 s0, s16, s16 */
    s2 = 0x1.ffe0620000000p-1f; /* 0x30662: vldr s2, [pc, #468] */
    s4 = (s16 * s1); /* 0x30666: vmul.f32 s4, s16, s1 */
    s3 = (s16 * s3); /* 0x3066a: vmul.f32 s3, s16, s3 */
    s1 = s0; /* 0x3066e: vmov.f32 s1, s0 */
    s1 = s1 - (s16 * s5); /* 0x30672: vmls.f32 s1, s16, s5 */
    s5 = 0x1.f8710c0000000p+0f; /* 0x30676: vldr s5, [pc, #452] */
    s6 = 0x1.f832ca0000000p+0f; /* 0x3067a: vldr s6, [pc, #452] */
    s0 = -s0 + (s16 * s2); /* 0x3067e: vnmls.f32 s0, s16, s2 */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x30682: adds r0, #0x8 */
    *(float *)(r0 + (0)) = s3; /* 0x30684: vstr s3, [r0] */
    s1 = (s1 - s5); /* 0x30688: vsub.f32 s1, s1, s5 */
    *(float *)(r0 + (4)) = s4; /* 0x3068c: vstr s4, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x30690: adds r0, #0x8 */
    s0 = (s0 + s6); /* 0x30692: vadd.f32 s0, s0, s6 */
    *(float *)(r0 + (0)) = s1; /* 0x30696: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x3069a: vstr s0, [r0, #4] */
    s0 = 0x1.019ce00000000p+0f; /* 0x3069e: vldr s0, [pc, #420] */
    s1 = -2.000000e+00f; /* 0x306a2: vmov.f32 s1, #-2.000000e+00 */
    s2 = 0x1.fcc6400000000p-1f; /* 0x306a6: vldr s2, [pc, #416] */
    s3 = 0x1.0126ea0000000p+0f; /* 0x306aa: vldr s3, [pc, #416] */
    r0 = (uintptr_t)((uint8_t *)state + 184); /* 0x306ae: ldr r0, [pc, #0x1a0] */
    s4 = -2.000000e+00f; /* 0x306b0: vmov.f32 s4, #-2.000000e+00 */
    s5 = 0x1.fdb22e0000000p-1f; /* 0x306b4: vldr s5, [pc, #412] */
    r1 = r0 - (0xc); /* 0x306b8: sub.w r1, r0, #0xc */
    *(float *)(r1 + (0)) = s0; /* 0x306bc: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x306c0: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x306c4: vstr s2, [r1, #8] */
    *(float *)(r0 + (0)) = s3; /* 0x306c8: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x306cc: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s5; /* 0x306d0: vstr s5, [r0, #8] */
    update_tone(); /* 0x306d4: bl 0x310d8 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x10d8> */
    s18 = 0x1.49e6180000000p-1f; /* 0x306d8: vldr s18, [pc, #380] */
    r1 = (uintptr_t)((uint8_t *)state + 284); /* 0x306dc: ldr r1, [pc, #0x17c] */
    s19 = -0x1.49048e0000000p+0f; /* 0x306de: vldr s19, [pc, #384] */
    s20 = 0x1.4829820000000p-1f; /* 0x306e2: vldr s20, [pc, #384] */
    s21 = -0x1.ff68420000000p+0f; /* 0x306e6: vldr s21, [pc, #384] */
    s22 = 0x1.fedb7c0000000p-1f; /* 0x306ea: vldr s22, [pc, #384] */
    s23 = 0x1.6bc1fe0000000p-1f; /* 0x306ee: vldr s23, [pc, #384] */
    r2 = r1 + (0x24); /* 0x306f2: add.w r2, r1, #0x24 */
    s24 = -0x1.49048e0000000p+0f; /* 0x306f6: vldr s24, [pc, #360] */
    s0 = 0x1.49048e0000000p+0f; /* 0x306fa: vldr s0, [pc, #376] */
    s1 = 0x1.264f440000000p-1f; /* 0x306fe: vldr s1, [pc, #376] */
    s2 = -0x1.798fde0000000p+0f; /* 0x30702: vldr s2, [pc, #376] */
    s3 = 0x1.ea3dc20000000p-2f; /* 0x30706: vldr s3, [pc, #376] */
    s4 = 0x1.5050c80000000p-1f; /* 0x3070a: vldr s4, [pc, #376] */
    r3 = r1 + (0x48); /* 0x3070e: add.w r3, r1, #0x48 */
    s5 = -0x1.49048e0000000p+0f; /* 0x30712: vldr s5, [pc, #332] */
    s6 = 0x1.42017c0000000p-1f; /* 0x30716: vldr s6, [pc, #368] */
    s7 = -0x1.c3bdda0000000p+0f; /* 0x3071a: vldr s7, [pc, #368] */
    r5 = (uintptr_t)((uint8_t *)state + 104); /* 0x3071e: ldr r5, [pc, #0x170] */
    s8 = 0x1.8792d40000000p-1f; /* 0x30720: vldr s8, [pc, #368] */
    r12 = r1 + (0x6c); /* 0x30724: add.w r12, r1, #0x6c */
    s9 = -0x1.a0773c0000000p-1f; /* 0x30728: vldr s9, [pc, #364] */
    s10 = 0x1.888c2c0000000p-4f; /* 0x3072c: vldr s10, [pc, #364] */
    s11 = -0x1.00fee60000000p+0f; /* 0x30730: vldr s11, [pc, #364] */
    r6 = r5 + (0x8); /* 0x30734: add.w r6, r5, #0x8 */
    s12 = 0x1.0211880000000p-4f; /* 0x30738: vldr s12, [pc, #360] */
    s13 = 0x1.f4f4520000000p-1f; /* 0x3073c: vldr s13, [pc, #360] */
    r4 = r1 + (0x90); /* 0x30740: add.w r4, r1, #0x90 */
    s14 = -0x1.49048e0000000p+0f; /* 0x30744: vldr s14, [pc, #280] */
    s15 = 0x1.f920980000000p-2f; /* 0x30748: vldr s15, [pc, #352] */
    s16 = -0x1.55418e0000000p+0f; /* 0x3074c: vldr s16, [pc, #352] */
    r7 = r5 + (0x10); /* 0x30750: add.w r7, r5, #0x10 */
    s17 = 0x1.24fa1a0000000p-1f; /* 0x30754: vldr s17, [pc, #348] */
    *(float *)(r1 + (0)) = s18; /* 0x30758: vstr s18, [r1] */
    *(float *)(r1 + (4)) = s19; /* 0x3075c: vstr s19, [r1, #4] */
    r0 = r1 + (0xb4); /* 0x30760: add.w r0, r1, #0xb4 */
    s18 = 0x1.e3b5f60000000p-2f; /* 0x30764: vldr s18, [pc, #336] */
    s19 = 0x1.750ea00000000p-9f; /* 0x30768: vldr s19, [pc, #336] */
    s25 = 0x1.016c7c0000000p-4f; /* 0x3076c: vldr s25, [pc, #336] */
    *(float *)(r1 + (8)) = s20; /* 0x30770: vstr s20, [r1, #8] */
    r1 = r5 - (0x10); /* 0x30774: sub.w r1, r5, #0x10 */
    *(float *)(r1 + (0)) = s21; /* 0x30778: vstr s21, [r1] */
    *(float *)(r1 + (4)) = s22; /* 0x3077c: vstr s22, [r1, #4] */
    *(float *)(r2 + (0)) = s23; /* 0x30780: vstr s23, [r2] */
    flags_add(r1, 0x28, &n, &z, &c, &v); r1 = r1 + (0x28); /* 0x30784: adds r1, #0x28 */
    *(float *)(r2 + (4)) = s24; /* 0x30786: vstr s24, [r2, #4] */
    s20 = 0x1.67df0c0000000p-15f; /* 0x3078a: vldr s20, [pc, #312] */
    *(float *)(r2 + (8)) = s1; /* 0x3078e: vstr s1, [r2, #8] */
    r2 = r1 - (0x20); /* 0x30792: sub.w r2, r1, #0x20 */
    *(float *)(r2 + (0)) = s2; /* 0x30796: vstr s2, [r2] */
    *(float *)(r2 + (4)) = s3; /* 0x3079a: vstr s3, [r2, #4] */
    *(float *)(r3 + (0)) = s4; /* 0x3079e: vstr s4, [r3] */
    *(float *)(r3 + (4)) = s5; /* 0x307a2: vstr s5, [r3, #4] */
    *(float *)(r3 + (8)) = s6; /* 0x307a6: vstr s6, [r3, #8] */
    *(float *)(r5 + (0)) = s7; /* 0x307aa: vstr s7, [r5] */
    *(float *)(r5 + (4)) = s8; /* 0x307ae: vstr s8, [r5, #4] */
    *(float *)(r12 + (0)) = s0; /* 0x307b2: vstr s0, [r12] */
    *(float *)(r12 + (4)) = s9; /* 0x307b6: vstr s9, [r12, #4] */
    *(float *)(r12 + (8)) = s10; /* 0x307ba: vstr s10, [r12, #8] */
    *(float *)(r6 + (0)) = s11; /* 0x307be: vstr s11, [r6] */
    *(float *)(r6 + (4)) = s12; /* 0x307c2: vstr s12, [r6, #4] */
    *(float *)(r4 + (0)) = s13; /* 0x307c6: vstr s13, [r4] */
    *(float *)(r4 + (4)) = s14; /* 0x307ca: vstr s14, [r4, #4] */
    *(float *)(r4 + (8)) = s15; /* 0x307ce: vstr s15, [r4, #8] */
    *(float *)(r7 + (0)) = s16; /* 0x307d2: vstr s16, [r7] */
    *(float *)(r7 + (4)) = s17; /* 0x307d6: vstr s17, [r7, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x307da: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s18; /* 0x307de: vstr s18, [r0, #4] */
    *(float *)(r0 + (8)) = s19; /* 0x307e2: vstr s19, [r0, #8] */
    *(float *)(r1 + (0)) = s25; /* 0x307e6: vstr s25, [r1] */
    *(float *)(r1 + (4)) = s20; /* 0x307ea: vstr s20, [r1, #4] */
    return; /* 0x307f2: pop.w {r4, r5, r6, r7, r8, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    uintptr_t lr = 0, r0 = (uintptr_t)data, r1 = count, r10 = 0, r11 = 0, r12 = 0, r2 = (uintptr_t)knob, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x308cc: ldr r4, [pc, #0x3f4] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r9 = r1 - (0x0); /* 0x308ce: subs.w r9, r1, #0x0 */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 2048); /* 0x308d2: ldr r1, [pc, #0x3f4] */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x308d8: ldrh r0, [r2] */
    s24 = 0x0.0p+0f; /* 0x308da: vldr s24, [pc, #1008] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x308de: ldr r3, [pc, #0x3f0] */
    r5 = 0x0; /* 0x308e0: mov.w r5, #0x0 */
    r10 = (uintptr_t)on; /* 0x308e4: ldr.w r10, [sp, #0x78] */
    r0 = r3 + ((r0 << 2)); /* 0x308e8: add.w r0, r3, r0, lsl #2 */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x308ec: ldr r3, [pc, #0x3e4] */
    s0 = *(float *)(r0 + (0)); /* 0x308ee: vldr s0, [r0] */
    *(float *)(r4 + (8)) = s0; /* 0x308f2: vstr s0, [r4, #8] */
    r0 = *(uint16_t *)(r2 + (2)); /* 0x308f6: ldrh r0, [r2, #0x2] */
    s1 = *(float *)(r1 + (0)); /* 0x308f8: vldr s1, [r1] */
    s0 = from_bits(r0); /* 0x308fc: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x30900: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30904: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (16)) = s0; /* 0x30908: vstr s0, [r4, #16] */
    r0 = *(uint16_t *)(r2 + (4)); /* 0x3090c: ldrh r0, [r2, #0x4] */
    r0 = r3 + ((r0 << 2)); /* 0x3090e: add.w r0, r3, r0, lsl #2 */
    s0 = *(float *)(r0 + (0)); /* 0x30912: vldr s0, [r0] */
    *(float *)(r4 + (24)) = s0; /* 0x30916: vstr s0, [r4, #24] */
    r0 = *(uint16_t *)(r2 + (6)); /* 0x3091a: ldrh r0, [r2, #0x6] */
    s0 = from_bits(r0); /* 0x3091c: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x30920: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30924: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (32)) = s0; /* 0x30928: vstr s0, [r4, #32] */
    r0 = *(uint16_t *)(r2 + (8)); /* 0x3092c: ldrh r0, [r2, #0x8] */
    s0 = from_bits(r0); /* 0x3092e: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x30932: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30936: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (40)) = s0; /* 0x3093a: vstr s0, [r4, #40] */
    if (z || n != v) { return; } /* 0x30946: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s26 = -0x1.e147ae0000000p-2f; /* 0x3094a: vldr s26, [pc, #908] */
    s27 = 0x1.e147ae0000000p-2f; /* 0x3094e: vldr s27, [pc, #908] */
    s28 = 0x1.000fcc0000000p+0f; /* 0x30952: vldr s28, [pc, #908] */
    s29 = 0x1.f8710c0000000p+0f; /* 0x30956: vldr s29, [pc, #908] */
    s30 = 0x1.ffe0620000000p-1f; /* 0x3095a: vldr s30, [pc, #908] */
    s31 = 0x1.f832ca0000000p+0f; /* 0x3095e: vldr s31, [pc, #908] */
    r7 = (uintptr_t)((uint8_t *)state + 56); /* 0x30962: ldr r7, [pc, #0x38c] */
    r6 = (uintptr_t)((uint8_t *)state + 196); /* 0x30964: ldr r6, [pc, #0x38c] */
    s19 = 1.000000e+00f; /* 0x30966: vmov.f32 s19, #1.000000e+00 */
L3096c:
    s0 = *(float *)(r4 + (12)); /* 0x3096c: vldr s0, [r4, #12] */
    s3 = *(float *)(r4 + (8)); /* 0x30970: vldr s3, [r4, #8] */
    fn = s0 < s3; fz = s0 == s3; fv = (s0 != s0) || (s3 != s3); fc = s0 >= s3 || fv; /* 0x30974: vcmp.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30978: vmrs APSR_nzcv, fpscr */
    if (z) { goto L309aa; } /* 0x3097c: beq 0x309aa <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x9aa> */
    fn = s3 < s0; fz = s3 == s0; fv = (s3 != s3) || (s0 != s0); fc = s3 >= s0 || fv; /* 0x3097e: vcmpe.f32 s3, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30982: vmrs APSR_nzcv, fpscr */
    s1 = 0x1.a36e2e0000000p-14f; /* 0x30986: vldr s1, [pc, #880] */
    if (z || n != v) { goto L3099c; } /* 0x3098a: ble 0x3099c <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x99c> */
    s0 = (s0 + s1); /* 0x3098c: vadd.f32 s0, s0, s1 */
    fn = s0 < s3; fz = s0 == s3; fv = (s0 != s0) || (s3 != s3); fc = s0 >= s3 || fv; /* 0x30990: vcmpe.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30994: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L309ae; } /* 0x30998: ble 0x309ae <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x9ae> */
    goto L309aa; /* 0x3099a: b 0x309aa <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x9aa> */
L3099c:
    s0 = (s0 - s1); /* 0x3099c: vsub.f32 s0, s0, s1 */
    fn = s0 < s3; fz = s0 == s3; fv = (s0 != s0) || (s3 != s3); fc = s0 >= s3 || fv; /* 0x309a0: vcmpe.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x309a4: vmrs APSR_nzcv, fpscr */
    if (c) { goto L309ae; } /* 0x309a8: bhs 0x309ae <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x9ae> */
L309aa:
    s0 = s3; /* 0x309aa: vmov.f32 s0, s3 */
L309ae:
    *(float *)(r4 + (12)) = s0; /* 0x309ae: vstr s0, [r4, #12] */
    s1 = *(float *)(r4 + (20)); /* 0x309b2: vldr s1, [r4, #20] */
    s2 = *(float *)(r4 + (16)); /* 0x309b6: vldr s2, [r4, #16] */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x309ba: vcmp.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x309be: vmrs APSR_nzcv, fpscr */
    if (z) { goto L309f0; } /* 0x309c2: beq 0x309f0 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x9f0> */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x309c4: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x309c8: vmrs APSR_nzcv, fpscr */
    s4 = 0x1.a36e2e0000000p-14f; /* 0x309cc: vldr s4, [pc, #808] */
    if (z || n != v) { goto L309e2; } /* 0x309d0: ble 0x309e2 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x9e2> */
    s1 = (s1 + s4); /* 0x309d2: vadd.f32 s1, s1, s4 */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x309d6: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x309da: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L309f4; } /* 0x309de: ble 0x309f4 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x9f4> */
    goto L309f0; /* 0x309e0: b 0x309f0 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x9f0> */
L309e2:
    s1 = (s1 - s4); /* 0x309e2: vsub.f32 s1, s1, s4 */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x309e6: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x309ea: vmrs APSR_nzcv, fpscr */
    if (c) { goto L309f4; } /* 0x309ee: bhs 0x309f4 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x9f4> */
L309f0:
    s1 = s2; /* 0x309f0: vmov.f32 s1, s2 */
L309f4:
    *(float *)(r4 + (20)) = s1; /* 0x309f4: vstr s1, [r4, #20] */
    s1 = *(float *)(r4 + (44)); /* 0x309f8: vldr s1, [r4, #44] */
    s2 = *(float *)(r4 + (40)); /* 0x309fc: vldr s2, [r4, #40] */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x30a00: vcmp.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30a04: vmrs APSR_nzcv, fpscr */
    if (z) { goto L30a36; } /* 0x30a08: beq 0x30a36 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xa36> */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x30a0a: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30a0e: vmrs APSR_nzcv, fpscr */
    s4 = 0x1.a36e2e0000000p-14f; /* 0x30a12: vldr s4, [pc, #740] */
    if (z || n != v) { goto L30a28; } /* 0x30a16: ble 0x30a28 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xa28> */
    s1 = (s1 + s4); /* 0x30a18: vadd.f32 s1, s1, s4 */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x30a1c: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30a20: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30a3a; } /* 0x30a24: ble 0x30a3a <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xa3a> */
    goto L30a36; /* 0x30a26: b 0x30a36 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xa36> */
L30a28:
    s1 = (s1 - s4); /* 0x30a28: vsub.f32 s1, s1, s4 */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x30a2c: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30a30: vmrs APSR_nzcv, fpscr */
    if (c) { goto L30a3a; } /* 0x30a34: bhs 0x30a3a <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xa3a> */
L30a36:
    s1 = s2; /* 0x30a36: vmov.f32 s1, s2 */
L30a3a:
    *(float *)(r4 + (44)) = s1; /* 0x30a3a: vstr s1, [r4, #44] */
    r0 = *(uint8_t *)(r10 + (0)); /* 0x30a3e: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x30a42: cmp r0, #0x0 */
    if (z) { goto L310a0; } /* 0x30a44: beq.w 0x310a0 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x10a0> */
    r0 = (uintptr_t)data; /* 0x30a48: ldr r0, [sp, #0x40] */
    fn = s0 < s3; fz = s0 == s3; fv = (s0 != s0) || (s3 != s3); fc = s0 >= s3 || fv; /* 0x30a4a: vcmp.f32 s0, s3 */
    r8 = r0 + ((r5 << 2)); /* 0x30a4e: add.w r8, r0, r5, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30a52: vmrs APSR_nzcv, fpscr */
    s16 = *(float *)(r8 + (0)); /* 0x30a56: vldr s16, [r8] */
    if (z) { goto L30a8e; } /* 0x30a5a: beq 0x30a8e <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xa8e> */
    s3 = (s0 * s0); /* 0x30a5c: vmul.f32 s3, s0, s0 */
    s5 = (s0 * s26); /* 0x30a60: vmul.f32 s5, s0, s26 */
    s6 = (s0 * s27); /* 0x30a64: vmul.f32 s6, s0, s27 */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x30a68: ldr r0, [pc, #0x290] */
    s4 = s3; /* 0x30a6a: vmov.f32 s4, s3 */
    s3 = -s3 + (s0 * s30); /* 0x30a6e: vnmls.f32 s3, s0, s30 */
    s4 = s4 - (s0 * s28); /* 0x30a72: vmls.f32 s4, s0, s28 */
    *(float *)(r7 + (0)) = s5; /* 0x30a76: vstr s5, [r7] */
    *(float *)(r7 + (4)) = s6; /* 0x30a7a: vstr s6, [r7, #4] */
    s3 = (s3 + s31); /* 0x30a7e: vadd.f32 s3, s3, s31 */
    s0 = (s4 - s29); /* 0x30a82: vsub.f32 s0, s4, s29 */
    *(float *)(r0 + (0)) = s0; /* 0x30a86: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x30a8a: vstr s3, [r0, #4] */
L30a8e:
    s3 = *(float *)(r4 + (28)); /* 0x30a8e: vldr s3, [r4, #28] */
    s0 = *(float *)(r4 + (24)); /* 0x30a92: vldr s0, [r4, #24] */
    fn = s3 < s0; fz = s3 == s0; fv = (s3 != s3) || (s0 != s0); fc = s3 >= s0 || fv; /* 0x30a96: vcmp.f32 s3, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30a9a: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L30abc; } /* 0x30a9e: bne 0x30abc <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xabc> */
    s4 = *(float *)(r4 + (36)); /* 0x30aa0: vldr s4, [r4, #36] */
    s3 = *(float *)(r4 + (32)); /* 0x30aa4: vldr s3, [r4, #32] */
    fn = s4 < s3; fz = s4 == s3; fv = (s4 != s4) || (s3 != s3); fc = s4 >= s3 || fv; /* 0x30aa8: vcmp.f32 s4, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30aac: vmrs APSR_nzcv, fpscr */
    if (z) { fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; } /* 0x30ab2: vcmpeq.f32 s1, s2 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x30ab6: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L30acc; } /* 0x30aba: beq 0x30acc <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xacc> */
L30abc:
    *(float *)(r4 + (28)) = s0; /* 0x30abc: vstr s0, [r4, #28] */
    s0 = *(float *)(r4 + (32)); /* 0x30ac0: vldr s0, [r4, #32] */
    *(float *)(r4 + (36)) = s0; /* 0x30ac4: vstr s0, [r4, #36] */
    update_tone(); /* 0x30ac8: bl 0x310d8 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x10d8> */
L30acc:
    r0 = (uintptr_t)((uint8_t *)state + 148); /* 0x30acc: ldr r0, [pc, #0x230] */
    lr = (uintptr_t)((uint8_t *)state + 48); /* 0x30ace: ldr.w lr, [pc, #0x234] */
    r11 = r0 - (0xc); /* 0x30ad2: sub.w r11, r0, #0xc */
    *(float *)(r0 + (0)) = s16; /* 0x30ad6: vstr s16, [r0] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x30ada: adds r0, #0xc */
    r2 = lr + (0x18); /* 0x30adc: add.w r2, lr, #0x18 */
    r3 = r2 + (0x8); /* 0x30ae0: add.w r3, r2, #0x8 */
    r12 = r0 + (0xc); /* 0x30ae4: add.w r12, r0, #0xc */
    r1 = r0 + (0x30); /* 0x30ae8: add.w r1, r0, #0x30 */
    s23 = 0x1.4000000000000p+5f; /* 0x30aec: vldr s23, [pc, #536] */
    s22 = -0x1.4000000000000p+5f; /* 0x30af0: vldr s22, [pc, #536] */
    s0 = *(float *)(r11 + (0)); /* 0x30af4: vldr s0, [r11] */
    s9 = *(float *)(r11 + (4)); /* 0x30af8: vldr s9, [r11, #4] */
    s3 = *(float *)(r11 + (8)); /* 0x30afc: vldr s3, [r11, #8] */
    r11 = r0 - (0xc); /* 0x30b00: sub.w r11, r0, #0xc */
    s0 = (s16 * s0); /* 0x30b04: vmul.f32 s0, s16, s0 */
    s2 = *(float *)(r11 + (4)); /* 0x30b08: vldr s2, [r11, #4] */
    s8 = *(float *)(r11 + (8)); /* 0x30b0c: vldr s8, [r11, #8] */
    s4 = *(float *)(lr + (0)); /* 0x30b10: vldr s4, [lr] */
    s1 = *(float *)(r0 + (4)); /* 0x30b14: vldr s1, [r0, #4] */
    s7 = *(float *)(lr + (4)); /* 0x30b18: vldr s7, [lr, #4] */
    s6 = *(float *)(r0 + (8)); /* 0x30b1c: vldr s6, [r0, #8] */
    r11 = r0 + (0x18); /* 0x30b20: add.w r11, r0, #0x18 */
    s5 = 0x1.99999a0000000p-4f; /* 0x30b24: vldr s5, [pc, #488] */
    s0 = s0 + (s2 * s9); /* 0x30b28: vmla.f32 s0, s2, s9 */
    lr = r0 - (0xc); /* 0x30b2c: sub.w lr, r0, #0xc */
    s20 = 2.500000e-01f; /* 0x30b30: vmov.f32 s20, #2.500000e-01 */
    s0 = s0 + (s8 * s3); /* 0x30b34: vmla.f32 s0, s8, s3 */
    s3 = 2.000000e+00f; /* 0x30b38: vmov.f32 s3, #2.000000e+00 */
    s0 = s0 - (s1 * s4); /* 0x30b3c: vmls.f32 s0, s1, s4 */
    s0 = s0 - (s6 * s7); /* 0x30b40: vmls.f32 s0, s6, s7 */
    *(float *)(r0 + (0)) = s0; /* 0x30b44: vstr s0, [r0] */
    *(float *)(lr + (8)) = s2; /* 0x30b48: vstr s2, [lr, #8] */
    *(float *)(lr + (4)) = s16; /* 0x30b4c: vstr s16, [lr, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x30b50: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x30b54: vstr s0, [r0, #4] */
    *(float *)(r2 + (0)) = s0; /* 0x30b58: vstr s0, [r2] */
    s4 = *(float *)(r7 + (0)); /* 0x30b5c: vldr s4, [r7] */
    s9 = *(float *)(r7 + (4)); /* 0x30b60: vldr s9, [r7, #4] */
    s8 = *(float *)(r2 + (4)); /* 0x30b64: vldr s8, [r2, #4] */
    s4 = (s0 * s4); /* 0x30b68: vmul.f32 s4, s0, s4 */
    r0 = r2 - (0x8); /* 0x30b6c: sub.w r0, r2, #0x8 */
    s1 = *(float *)(r3 + (4)); /* 0x30b70: vldr s1, [r3, #4] */
    s7 = *(float *)(r0 + (4)); /* 0x30b74: vldr s7, [r0, #4] */
    s4 = s4 + (s8 * s9); /* 0x30b78: vmla.f32 s4, s8, s9 */
    s6 = *(float *)(r0 + (0)); /* 0x30b7c: vldr s6, [r0] */
    s2 = 3.000000e+00f; /* 0x30b80: vmov.f32 s2, #3.000000e+00 */
    s16 = s24; /* 0x30b84: vmov.f32 s16, s24 */
    s4 = s4 - (s1 * s7); /* 0x30b88: vmls.f32 s4, s1, s7 */
    s1 = (s4 / s6); /* 0x30b8c: vdiv.f32 s1, s4, s6 */
    *(float *)(r3 + (0)) = s1; /* 0x30b90: vstr s1, [r3] */
    *(float *)(r2 + (4)) = s0; /* 0x30b94: vstr s0, [r2, #4] */
    *(float *)(r3 + (4)) = s1; /* 0x30b98: vstr s1, [r3, #4] */
    *(float *)(r6 + (0)) = s1; /* 0x30b9c: vstr s1, [r6] */
    s0 = *(float *)(r12 + (0)); /* 0x30ba0: vldr s0, [r12] */
    s13 = *(float *)(r12 + (4)); /* 0x30ba4: vldr s13, [r12, #4] */
    s7 = *(float *)(r6 + (4)); /* 0x30ba8: vldr s7, [r6, #4] */
    s0 = (s1 * s0); /* 0x30bac: vmul.f32 s0, s1, s0 */
    s12 = *(float *)(r12 + (8)); /* 0x30bb0: vldr s12, [r12, #8] */
    s11 = *(float *)(r6 + (8)); /* 0x30bb4: vldr s11, [r6, #8] */
    s10 = *(float *)(r11 + (4)); /* 0x30bb8: vldr s10, [r11, #4] */
    s0 = s0 + (s7 * s13); /* 0x30bbc: vmla.f32 s0, s7, s13 */
    s6 = *(float *)(r1 + (4)); /* 0x30bc0: vldr s6, [r1, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x30bc4: vldr s4, [r1, #8] */
    s9 = *(float *)(r11 + (8)); /* 0x30bc8: vldr s9, [r11, #8] */
    s8 = *(float *)(r11 + (0)); /* 0x30bcc: vldr s8, [r11] */
    s0 = s0 + (s11 * s12); /* 0x30bd0: vmla.f32 s0, s11, s12 */
    s0 = s0 - (s6 * s10); /* 0x30bd4: vmls.f32 s0, s6, s10 */
    s0 = s0 - (s4 * s9); /* 0x30bd8: vmls.f32 s0, s4, s9 */
    s4 = (s0 / s8); /* 0x30bdc: vdiv.f32 s4, s0, s8 */
    *(float *)(r1 + (0)) = s4; /* 0x30be0: vstr s4, [r1] */
    s5 = (s4 * s5); /* 0x30be4: vmul.f32 s5, s4, s5 */
    *(float *)(r6 + (8)) = s7; /* 0x30be8: vstr s7, [r6, #8] */
    *(float *)(r6 + (4)) = s1; /* 0x30bec: vstr s1, [r6, #4] */
    *(float *)(r1 + (8)) = s6; /* 0x30bf0: vstr s6, [r1, #8] */
    *(float *)(r1 + (4)) = s4; /* 0x30bf4: vstr s4, [r1, #4] */
    *(float *)(r4 + (0)) = s5; /* 0x30bf8: vstr s5, [r4] */
    s0 = *(float *)(r4 + (4)); /* 0x30bfc: vldr s0, [r4, #4] */
    s4 = (s5 - s0); /* 0x30c00: vsub.f32 s4, s5, s0 */
    fn = s16 < s0; fz = s16 == s0; fv = (s16 != s16) || (s0 != s0); fc = s16 >= s0 || fv; /* 0x30c04: vcmpe.f32 s16, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30c08: vmrs APSR_nzcv, fpscr */
    s1 = (s4 / s2); /* 0x30c0c: vdiv.f32 s1, s4, s2 */
    s5 = -s0; /* 0x30c10: vneg.f32 s5, s0 */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x30c14: vcmpe.f32 s0, #0 */
    s4 = (!z && n == v) ? s5 : s0; /* 0x30c18: vselgt.f32 s4, s5, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30c1c: vmrs APSR_nzcv, fpscr */
    s18 = s0; /* 0x30c20: vmov.f32 s18, s0 */
    s17 = s0; /* 0x30c24: vmov.f32 s17, s0 */
    s21 = (s0 + s1); /* 0x30c28: vadd.f32 s21, s0, s1 */
    s18 = s18 + (s1 * s3); /* 0x30c2c: vmla.f32 s18, s1, s3 */
    s17 = s17 + (s1 * s2); /* 0x30c30: vmla.f32 s17, s1, s2 */
    s0 = s20; /* 0x30c34: vmov.f32 s0, s20 */
    s0 = -(s0 * s4); /* 0x30c38: vnmul.f32 s0, s0, s4 */
    if (z || n != v) { goto L30c4c; } /* 0x30c3c: ble 0x30c4c <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xc4c> */
    s0 = stock_exp(s0); /* 0x30c3e: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x2c8> */
    s0 = (s19 - s0); /* 0x30c42: vsub.f32 s0, s19, s0 */
    s25 = (s0 * s23); /* 0x30c46: vmul.f32 s25, s0, s23 */
    goto L30c58; /* 0x30c4a: b 0x30c58 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xc58> */
L30c4c:
    s0 = stock_exp(s0); /* 0x30c4c: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x2c8> */
    s0 = (s19 - s0); /* 0x30c50: vsub.f32 s0, s19, s0 */
    s25 = (s0 * s22); /* 0x30c54: vmul.f32 s25, s0, s22 */
L30c58:
    fn = s16 < s21; fz = s16 == s21; fv = (s16 != s16) || (s21 != s21); fc = s16 >= s21 || fv; /* 0x30c58: vcmpe.f32 s16, s21 */
    s0 = -s21; /* 0x30c5c: vneg.f32 s0, s21 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30c60: vmrs APSR_nzcv, fpscr */
    fn = s21 < 0.0f; fz = s21 == 0.0f; fv = (s21 != s21) || (0.0f != 0.0f); fc = s21 >= 0.0f || fv; /* 0x30c64: vcmpe.f32 s21, #0 */
    s0 = (!z && n == v) ? s0 : s21; /* 0x30c68: vselgt.f32 s0, s0, s21 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30c6c: vmrs APSR_nzcv, fpscr */
    s1 = s20; /* 0x30c70: vmov.f32 s1, s20 */
    s0 = -(s1 * s0); /* 0x30c74: vnmul.f32 s0, s1, s0 */
    if (z || n != v) { goto L30c88; } /* 0x30c78: ble 0x30c88 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xc88> */
    s0 = stock_exp(s0); /* 0x30c7a: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x2c8> */
    s0 = (s19 - s0); /* 0x30c7e: vsub.f32 s0, s19, s0 */
    s21 = (s0 * s23); /* 0x30c82: vmul.f32 s21, s0, s23 */
    goto L30c94; /* 0x30c86: b 0x30c94 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xc94> */
L30c88:
    s0 = stock_exp(s0); /* 0x30c88: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x2c8> */
    s0 = (s19 - s0); /* 0x30c8c: vsub.f32 s0, s19, s0 */
    s21 = (s0 * s22); /* 0x30c90: vmul.f32 s21, s0, s22 */
L30c94:
    fn = s16 < s18; fz = s16 == s18; fv = (s16 != s16) || (s18 != s18); fc = s16 >= s18 || fv; /* 0x30c94: vcmpe.f32 s16, s18 */
    s0 = -s18; /* 0x30c98: vneg.f32 s0, s18 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30c9c: vmrs APSR_nzcv, fpscr */
    fn = s18 < 0.0f; fz = s18 == 0.0f; fv = (s18 != s18) || (0.0f != 0.0f); fc = s18 >= 0.0f || fv; /* 0x30ca0: vcmpe.f32 s18, #0 */
    s0 = (!z && n == v) ? s0 : s18; /* 0x30ca4: vselgt.f32 s0, s0, s18 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30ca8: vmrs APSR_nzcv, fpscr */
    s1 = s20; /* 0x30cac: vmov.f32 s1, s20 */
    s0 = -(s1 * s0); /* 0x30cb0: vnmul.f32 s0, s1, s0 */
    if (z || n != v) { goto L30d14; } /* 0x30cb4: ble 0x30d14 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xd14> */
    s0 = stock_exp(s0); /* 0x30cb6: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x2c8> */
    s0 = (s19 - s0); /* 0x30cba: vsub.f32 s0, s19, s0 */
    s18 = (s0 * s23); /* 0x30cbe: vmul.f32 s18, s0, s23 */
    goto L30d20; /* 0x30cc2: b 0x30d20 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xd20> */
L30d14:
    s0 = stock_exp(s0); /* 0x30d14: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x2c8> */
    s0 = (s19 - s0); /* 0x30d18: vsub.f32 s0, s19, s0 */
    s18 = (s0 * s22); /* 0x30d1c: vmul.f32 s18, s0, s22 */
L30d20:
    fn = s16 < s17; fz = s16 == s17; fv = (s16 != s16) || (s17 != s17); fc = s16 >= s17 || fv; /* 0x30d20: vcmpe.f32 s16, s17 */
    s0 = -s17; /* 0x30d24: vneg.f32 s0, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30d28: vmrs APSR_nzcv, fpscr */
    fn = s17 < 0.0f; fz = s17 == 0.0f; fv = (s17 != s17) || (0.0f != 0.0f); fc = s17 >= 0.0f || fv; /* 0x30d2c: vcmpe.f32 s17, #0 */
    s0 = (!z && n == v) ? s0 : s17; /* 0x30d30: vselgt.f32 s0, s0, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30d34: vmrs APSR_nzcv, fpscr */
    s0 = -(s20 * s0); /* 0x30d38: vnmul.f32 s0, s20, s0 */
    if (z || n != v) { goto L30d4c; } /* 0x30d3c: ble 0x30d4c <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xd4c> */
    s0 = stock_exp(s0); /* 0x30d3e: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x2c8> */
    s0 = (s19 - s0); /* 0x30d42: vsub.f32 s0, s19, s0 */
    s17 = (s0 * s23); /* 0x30d46: vmul.f32 s17, s0, s23 */
    goto L30d58; /* 0x30d4a: b 0x30d58 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xd58> */
L30d4c:
    s0 = stock_exp(s0); /* 0x30d4c: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x2c8> */
    s0 = (s19 - s0); /* 0x30d50: vsub.f32 s0, s19, s0 */
    s17 = (s0 * s22); /* 0x30d54: vmul.f32 s17, s0, s22 */
L30d58:
    r1 = (uintptr_t)((uint8_t *)state + 500); /* 0x30d58: ldr r1, [pc, #0x358] */
    r2 = 0x90; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x30d5a: movs r2, #0x90 */
    r11 = r1; /* 0x30d5c: mov r11, r1 */
    r0 = r11 + (0x10); /* 0x30d5e: add.w r0, r11, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x30d62: bl 0x300b2 <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xb2> */
    *(float *)(r11 + (12)) = s25; /* 0x30d66: vstr s25, [r11, #12] */
    *(float *)(r11 + (8)) = s21; /* 0x30d6a: vstr s21, [r11, #8] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 2052); /* 0x30d6e: ldr r3, [pc, #0x348] */
    r0 = 0x27; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x30d70: movs r0, #0x27 */
    *(float *)(r11 + (4)) = s18; /* 0x30d72: vstr s18, [r11, #4] */
    *(float *)(r11 + (0)) = s17; /* 0x30d76: vstr s17, [r11] */
L30d7c:
    r1 = r3 + ((r0 << 2)); /* 0x30d7c: add.w r1, r3, r0, lsl #2 */
    r2 = r11 + ((r0 << 2)); /* 0x30d80: add.w r2, r11, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x30d84: vldr s2, [r1] */
    s3 = *(float *)(r2 + (0)); /* 0x30d88: vldr s3, [r2] */
    s0 = *(float *)(r1 + (-4)); /* 0x30d8c: vldr s0, [r1, #-4] */
    s1 = *(float *)(r2 + (-4)); /* 0x30d90: vldr s1, [r2, #-4] */
    s16 = s16 + (s2 * s3); /* 0x30d94: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x30d98: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x30d9a: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x30d9e: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L30d7c; } /* 0x30da2: bgt 0x30d7c <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0xd7c> */
    r0 = (uintptr_t)((uint8_t *)state + 252); /* 0x30da4: ldr r0, [pc, #0x314] */
    s0 = *(float *)(r4 + (0)); /* 0x30da6: vldr s0, [r4] */
    r2 = r0 - (0x20); /* 0x30daa: sub.w r2, r0, #0x20 */
    *(float *)(r4 + (4)) = s0; /* 0x30dae: vstr s0, [r4, #4] */
    *(float *)(r0 + (0)) = s16; /* 0x30db2: vstr s16, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x30db6: vldr s0, [r2] */
    s3 = *(float *)(r2 + (4)); /* 0x30dba: vldr s3, [r2, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x30dbe: vldr s2, [r0, #4] */
    s0 = (s16 * s0); /* 0x30dc2: vmul.f32 s0, s16, s0 */
    s1 = *(float *)(r2 + (8)); /* 0x30dc6: vldr s1, [r2, #8] */
    s4 = *(float *)(r0 + (8)); /* 0x30dca: vldr s4, [r0, #8] */
    s6 = *(float *)(r2 + (12)); /* 0x30dce: vldr s6, [r2, #12] */
    s0 = s0 + (s2 * s3); /* 0x30dd2: vmla.f32 s0, s2, s3 */
    s3 = *(float *)(r0 + (12)); /* 0x30dd6: vldr s3, [r0, #12] */
    r1 = r0 + (0x10); /* 0x30dda: add.w r1, r0, #0x10 */
    r2 = r0 - (0x10); /* 0x30dde: sub.w r2, r0, #0x10 */
    s5 = *(float *)(r1 + (4)); /* 0x30de2: vldr s5, [r1, #4] */
    s8 = *(float *)(r2 + (12)); /* 0x30de6: vldr s8, [r2, #12] */
    s0 = s0 + (s4 * s1); /* 0x30dea: vmla.f32 s0, s4, s1 */
    s1 = *(float *)(r2 + (4)); /* 0x30dee: vldr s1, [r2, #4] */
    s7 = *(float *)(r2 + (0)); /* 0x30df2: vldr s7, [r2] */
    s0 = s0 + (s3 * s6); /* 0x30df6: vmla.f32 s0, s3, s6 */
    s6 = *(float *)(r2 + (8)); /* 0x30dfa: vldr s6, [r2, #8] */
    s3 = *(float *)(r1 + (8)); /* 0x30dfe: vldr s3, [r1, #8] */
    s0 = s0 - (s5 * s1); /* 0x30e02: vmls.f32 s0, s5, s1 */
    s1 = *(float *)(r1 + (12)); /* 0x30e06: vldr s1, [r1, #12] */
    s0 = s0 - (s3 * s6); /* 0x30e0a: vmls.f32 s0, s3, s6 */
    s0 = s0 - (s1 * s8); /* 0x30e0e: vmls.f32 s0, s1, s8 */
    s6 = 0x1.99999a0000000p-2f; /* 0x30e12: vldr s6, [pc, #684] */
    s1 = (s0 / s7); /* 0x30e16: vdiv.f32 s1, s0, s7 */
    *(float *)(r1 + (0)) = s1; /* 0x30e1a: vstr s1, [r1] */
    *(float *)(r0 + (12)) = s4; /* 0x30e1e: vstr s4, [r0, #12] */
    *(float *)(r0 + (8)) = s2; /* 0x30e22: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s16; /* 0x30e26: vstr s16, [r0, #4] */
    *(float *)(r1 + (12)) = s3; /* 0x30e2a: vstr s3, [r1, #12] */
    *(float *)(r1 + (8)) = s5; /* 0x30e2e: vstr s5, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x30e32: vstr s1, [r1, #4] */
    s0 = (s1 * s6); /* 0x30e36: vmul.f32 s0, s1, s6 */
    s1 = *(float *)(r4 + (20)); /* 0x30e3a: vldr s1, [r4, #20] */
    flags_add(r0, 0x2c, &n, &z, &c, &v); r0 = r0 + (0x2c); /* 0x30e3e: adds r0, #0x2c */
    s0 = (s0 * s1); /* 0x30e40: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (0)) = s0; /* 0x30e44: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x30e48: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x30e4a: vldr s1, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x30e4e: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x30e52: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x30e54: vmul.f32 s1, s0, s1 */
    s3 = *(float *)(r0 + (4)); /* 0x30e58: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x30e5c: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x30e60: subs r0, #0xc */
    s1 = s1 + (s3 * s2); /* 0x30e62: vmla.f32 s1, s3, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x30e66: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 88); /* 0x30e6a: ldr r0, [pc, #0x258] */
    s6 = *(float *)(r0 + (0)); /* 0x30e6c: vldr s6, [r0] */
    s1 = s1 + (s4 * s5); /* 0x30e70: vmla.f32 s1, s4, s5 */
    r0 = r1 + (0x28); /* 0x30e74: add.w r0, r1, #0x28 */
    s2 = *(float *)(r0 + (4)); /* 0x30e78: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x30e7c: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 88); /* 0x30e80: ldr r0, [pc, #0x240] */
    s1 = s1 - (s2 * s6); /* 0x30e82: vmls.f32 s1, s2, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x30e86: vldr s5, [r0, #4] */
    r0 = r1 + (0x28); /* 0x30e8a: add.w r0, r1, #0x28 */
    s1 = s1 - (s4 * s5); /* 0x30e8e: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x30e92: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x30e96: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x30e98: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x30e9c: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x30ea0: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x30ea2: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x30ea6: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x30eaa: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x30eac: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x30eb0: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x30eb2: vldr s0, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x30eb6: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x30eba: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x30ebc: vmul.f32 s0, s1, s0 */
    s2 = *(float *)(r0 + (4)); /* 0x30ec0: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x30ec4: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x30ec8: subs r0, #0xc */
    s0 = s0 + (s2 * s3); /* 0x30eca: vmla.f32 s0, s2, s3 */
    s5 = *(float *)(r0 + (8)); /* 0x30ece: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x30ed2: ldr r0, [pc, #0x1f4] */
    s6 = *(float *)(r0 + (0)); /* 0x30ed4: vldr s6, [r0] */
    s0 = s0 + (s4 * s5); /* 0x30ed8: vmla.f32 s0, s4, s5 */
    r0 = r1 + (0x4c); /* 0x30edc: add.w r0, r1, #0x4c */
    s3 = *(float *)(r0 + (4)); /* 0x30ee0: vldr s3, [r0, #4] */
    s5 = *(float *)(r0 + (8)); /* 0x30ee4: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x30ee8: ldr r0, [pc, #0x1dc] */
    s0 = s0 - (s3 * s6); /* 0x30eea: vmls.f32 s0, s3, s6 */
    s4 = *(float *)(r0 + (4)); /* 0x30eee: vldr s4, [r0, #4] */
    r0 = r1 + (0x64); /* 0x30ef2: add.w r0, r1, #0x64 */
    r2 = r0 - (0x18); /* 0x30ef6: sub.w r2, r0, #0x18 */
    r1 = r0 - (0xc); /* 0x30efa: sub.w r1, r0, #0xc */
    s0 = s0 - (s5 * s4); /* 0x30efe: vmls.f32 s0, s5, s4 */
    r3 = r0 + (0x18); /* 0x30f02: add.w r3, r0, #0x18 */
    *(float *)(r2 + (0)) = s0; /* 0x30f06: vstr s0, [r2] */
    r2 = r0 - (0x24); /* 0x30f0a: sub.w r2, r0, #0x24 */
    *(float *)(r2 + (8)) = s2; /* 0x30f0e: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x30f12: vstr s1, [r2, #4] */
    r2 = r0 - (0x18); /* 0x30f16: sub.w r2, r0, #0x18 */
    *(float *)(r2 + (8)) = s3; /* 0x30f1a: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x30f1e: vstr s0, [r2, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x30f22: vstr s0, [r0] */
    s1 = *(float *)(r1 + (0)); /* 0x30f26: vldr s1, [r1] */
    s2 = *(float *)(r1 + (4)); /* 0x30f2a: vldr s2, [r1, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x30f2e: vldr s3, [r0, #4] */
    s1 = (s0 * s1); /* 0x30f32: vmul.f32 s1, s0, s1 */
    s5 = *(float *)(r1 + (8)); /* 0x30f36: vldr s5, [r1, #8] */
    s4 = *(float *)(r0 + (8)); /* 0x30f3a: vldr s4, [r0, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 104); /* 0x30f3e: ldr r1, [pc, #0x18c] */
    r2 = r0 + (0xc); /* 0x30f40: add.w r2, r0, #0xc */
    s1 = s1 + (s3 * s2); /* 0x30f44: vmla.f32 s1, s3, s2 */
    s2 = *(float *)(r2 + (4)); /* 0x30f48: vldr s2, [r2, #4] */
    s6 = *(float *)(r1 + (0)); /* 0x30f4c: vldr s6, [r1] */
    s1 = s1 + (s4 * s5); /* 0x30f50: vmla.f32 s1, s4, s5 */
    s5 = *(float *)(r2 + (8)); /* 0x30f54: vldr s5, [r2, #8] */
    s4 = *(float *)(r1 + (4)); /* 0x30f58: vldr s4, [r1, #4] */
    r1 = r0 + (0x24); /* 0x30f5c: add.w r1, r0, #0x24 */
    s1 = s1 - (s2 * s6); /* 0x30f60: vmls.f32 s1, s2, s6 */
    s1 = s1 - (s5 * s4); /* 0x30f64: vmls.f32 s1, s5, s4 */
    *(float *)(r2 + (0)) = s1; /* 0x30f68: vstr s1, [r2] */
    *(float *)(r0 + (8)) = s3; /* 0x30f6c: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x30f70: vstr s0, [r0, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x30f74: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x30f78: vstr s1, [r2, #4] */
    *(float *)(r1 + (0)) = s1; /* 0x30f7c: vstr s1, [r1] */
    s2 = *(float *)(r3 + (0)); /* 0x30f80: vldr s2, [r3] */
    s0 = *(float *)(r3 + (4)); /* 0x30f84: vldr s0, [r3, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x30f88: vldr s3, [r1, #4] */
    s2 = (s1 * s2); /* 0x30f8c: vmul.f32 s2, s1, s2 */
    s5 = *(float *)(r3 + (8)); /* 0x30f90: vldr s5, [r3, #8] */
    s4 = *(float *)(r1 + (8)); /* 0x30f94: vldr s4, [r1, #8] */
    r2 = r0 + (0x30); /* 0x30f98: add.w r2, r0, #0x30 */
    r0 = (uintptr_t)((uint8_t *)state + 112); /* 0x30f9c: ldr r0, [pc, #0x130] */
    s2 = s2 + (s3 * s0); /* 0x30f9e: vmla.f32 s2, s3, s0 */
    s0 = *(float *)(r2 + (4)); /* 0x30fa2: vldr s0, [r2, #4] */
    s6 = *(float *)(r0 + (0)); /* 0x30fa6: vldr s6, [r0] */
    s2 = s2 + (s4 * s5); /* 0x30faa: vmla.f32 s2, s4, s5 */
    s4 = *(float *)(r2 + (8)); /* 0x30fae: vldr s4, [r2, #8] */
    s5 = *(float *)(r0 + (4)); /* 0x30fb2: vldr s5, [r0, #4] */
    r0 = r1 + (0x24); /* 0x30fb6: add.w r0, r1, #0x24 */
    r3 = r0 - (0xc); /* 0x30fba: sub.w r3, r0, #0xc */
    s2 = s2 - (s0 * s6); /* 0x30fbe: vmls.f32 s2, s0, s6 */
    s2 = s2 - (s4 * s5); /* 0x30fc2: vmls.f32 s2, s4, s5 */
    *(float *)(r2 + (0)) = s2; /* 0x30fc6: vstr s2, [r2] */
    *(float *)(r1 + (8)) = s3; /* 0x30fca: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x30fce: vstr s1, [r1, #4] */
    *(float *)(r2 + (8)) = s0; /* 0x30fd2: vstr s0, [r2, #8] */
    *(float *)(r2 + (4)) = s2; /* 0x30fd6: vstr s2, [r2, #4] */
    *(float *)(r0 + (0)) = s2; /* 0x30fda: vstr s2, [r0] */
    s0 = *(float *)(r3 + (0)); /* 0x30fde: vldr s0, [r3] */
    s3 = *(float *)(r3 + (4)); /* 0x30fe2: vldr s3, [r3, #4] */
    s1 = *(float *)(r0 + (4)); /* 0x30fe6: vldr s1, [r0, #4] */
    s0 = (s2 * s0); /* 0x30fea: vmul.f32 s0, s2, s0 */
    s4 = *(float *)(r3 + (8)); /* 0x30fee: vldr s4, [r3, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 120); /* 0x30ff2: ldr r2, [pc, #0xe0] */
    r1 = r0 + (0xc); /* 0x30ff4: add.w r1, r0, #0xc */
    s0 = s0 + (s1 * s3); /* 0x30ff8: vmla.f32 s0, s1, s3 */
    s3 = *(float *)(r0 + (8)); /* 0x30ffc: vldr s3, [r0, #8] */
    s5 = *(float *)(r1 + (8)); /* 0x31000: vldr s5, [r1, #8] */
    s0 = s0 + (s3 * s4); /* 0x31004: vmla.f32 s0, s3, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31008: vldr s4, [r2] */
    s3 = *(float *)(r1 + (4)); /* 0x3100c: vldr s3, [r1, #4] */
    s0 = s0 - (s3 * s4); /* 0x31010: vmls.f32 s0, s3, s4 */
    s4 = *(float *)(r2 + (4)); /* 0x31014: vldr s4, [r2, #4] */
    s0 = s0 - (s5 * s4); /* 0x31018: vmls.f32 s0, s5, s4 */
    *(float *)(r1 + (0)) = s0; /* 0x3101c: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s1; /* 0x31020: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31024: vstr s2, [r0, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x31028: vstr s3, [r1, #8] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x3102c: adds r0, #0x24 */
    *(float *)(r1 + (4)) = s0; /* 0x3102e: vstr s0, [r1, #4] */
    r1 = r0 - (0xc); /* 0x31032: sub.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s0; /* 0x31036: vstr s0, [r0] */
    s1 = *(float *)(r1 + (0)); /* 0x3103a: vldr s1, [r1] */
    s2 = *(float *)(r1 + (4)); /* 0x3103e: vldr s2, [r1, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x31042: vldr s3, [r0, #4] */
    s1 = (s0 * s1); /* 0x31046: vmul.f32 s1, s0, s1 */
    s4 = *(float *)(r1 + (8)); /* 0x3104a: vldr s4, [r1, #8] */
    r1 = r2 + (0x8); /* 0x3104e: add.w r1, r2, #0x8 */
    r2 = r0 + (0xc); /* 0x31052: add.w r2, r0, #0xc */
    s1 = s1 + (s3 * s2); /* 0x31056: vmla.f32 s1, s3, s2 */
    s2 = *(float *)(r0 + (8)); /* 0x3105a: vldr s2, [r0, #8] */
    s5 = *(float *)(r1 + (4)); /* 0x3105e: vldr s5, [r1, #4] */
    s1 = s1 + (s2 * s4); /* 0x31062: vmla.f32 s1, s2, s4 */
    s4 = *(float *)(r1 + (0)); /* 0x31066: vldr s4, [r1] */
    s2 = *(float *)(r2 + (4)); /* 0x3106a: vldr s2, [r2, #4] */
    r1 = r0 + (0xc); /* 0x3106e: add.w r1, r0, #0xc */
    s1 = s1 - (s2 * s4); /* 0x31072: vmls.f32 s1, s2, s4 */
    s4 = *(float *)(r1 + (8)); /* 0x31076: vldr s4, [r1, #8] */
    s1 = s1 - (s4 * s5); /* 0x3107a: vmls.f32 s1, s4, s5 */
    *(float *)(r1 + (0)) = s1; /* 0x3107e: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x31082: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31086: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x3108a: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x3108c: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31090: vstr s1, [r0, #4] */
    *(float *)(r8 + (0)) = s1; /* 0x31094: vstr s1, [r8] */
    s0 = *(float *)(r0 + (0)); /* 0x31098: vldr s0, [r0] */
    *(float *)(r8 + (4)) = s0; /* 0x3109c: vstr s0, [r8, #4] */
L310a0:
    flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x310a0: adds r5, r5, #0x2 */
    flags_sub(r5, r9, &n, &z, &c, &v); /* 0x310a2: cmp r5, r9 */
    if (n != v) { goto L3096c; } /* 0x310a4: blt.w 0x3096c <_binary__workspace_AmperoMini_Effects_stock_AMP_51_MesseBass400_bin_start+0x96c> */
    return; /* 0x310ae: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
