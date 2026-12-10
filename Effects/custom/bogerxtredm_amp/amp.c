/* C transcription of AMP/46_BogerXTRedM.bin. SHA-256: d59caac51ee3bcf0abcd6e057f3751b95153cf59709313cb62e8bfd29f2decad. */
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

static float state[223];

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
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.4f8b580000000p-17f,
    0x1.4f8b580000000p-17f, 0x1.4f8b580000000p-16f, 0x1.f751040000000p-16f, 0x1.a36e2e0000000p-15f,
    0x1.f751040000000p-15f, 0x1.4f8b580000000p-14f, 0x1.cd5f9a0000000p-14f, 0x1.2599ee0000000p-13f,
    0x1.64840e0000000p-13f, 0x1.b866e40000000p-13f, 0x1.10a1380000000p-12f, 0x1.450efe0000000p-12f,
    0x1.83f91e0000000p-12f, 0x1.c2e33e0000000p-12f, 0x1.0b630a0000000p-11f, 0x1.3554760000000p-11f,
    0x1.5f45e00000000p-11f, 0x1.93b3a60000000p-11f, 0x1.c8216c0000000p-11f, 0x1.0385c60000000p-10f,
    0x1.22fad60000000p-10f, 0x1.450efe0000000p-10f, 0x1.6c61520000000p-10f, 0x1.93b3a60000000p-10f,
    0x1.c044280000000p-10f, 0x1.ecd4aa0000000p-10f, 0x1.0f51ac0000000p-9f, 0x1.2988900000000p-9f,
    0x1.465e8a0000000p-9f, 0x1.6334820000000p-9f, 0x1.82a9940000000p-9f, 0x1.a36e2e0000000p-9f,
    0x1.c6d1e20000000p-9f, 0x1.eb851e0000000p-9f, 0x1.096bba0000000p-8f, 0x1.1dbcaa0000000p-8f,
    0x1.335d240000000p-8f, 0x1.49a5660000000p-8f, 0x1.613d320000000p-8f, 0x1.797cc40000000p-8f,
    0x1.93b3a60000000p-8f, 0x1.ae92500000000p-8f, 0x1.ca18be0000000p-8f, 0x1.e7967c0000000p-8f,
    0x1.02de000000000p-7f, 0x1.12ec6c0000000p-7f, 0x1.234eba0000000p-7f, 0x1.3458ce0000000p-7f,
    0x1.465e8a0000000p-7f, 0x1.58b8280000000p-7f, 0x1.6c0d700000000p-7f, 0x1.7fb69a0000000p-7f,
    0x1.945b6c0000000p-7f, 0x1.a9a8040000000p-7f, 0x1.bf9c620000000p-7f, 0x1.d638860000000p-7f,
    0x1.edd0520000000p-7f, 0x1.0307f20000000p-6f, 0x1.0fa5900000000p-6f, 0x1.1c97100000000p-6f,
    0x1.29dc720000000p-6f, 0x1.379faa0000000p-6f, 0x1.45b6c40000000p-6f, 0x1.544bb20000000p-6f,
    0x1.635e740000000p-6f, 0x1.72c51a0000000p-6f, 0x1.82a9940000000p-6f, 0x1.930be00000000p-6f,
    0x1.a3ec020000000p-6f, 0x1.b520080000000p-6f, 0x1.c6d1e20000000p-6f, 0x1.d9018e0000000p-6f,
    0x1.ebaf100000000p-6f, 0x1.feda660000000p-6f, 0x1.0941c80000000p-5f, 0x1.1355480000000p-5f,
    0x1.1da7b00000000p-5f, 0x1.2839040000000p-5f, 0x1.3309420000000p-5f, 0x1.3e2d620000000p-5f,
    0x1.497b740000000p-5f, 0x1.551d680000000p-5f, 0x1.60fe480000000p-5f, 0x1.6d330a0000000p-5f,
    0x1.79a6b60000000p-5f, 0x1.86594a0000000p-5f, 0x1.935fc40000000p-5f, 0x1.a0ba200000000p-5f,
    0x1.ae3e6c0000000p-5f, 0x1.bc2b940000000p-5f, 0x1.ca57a80000000p-5f, 0x1.d8d79e0000000p-5f,
    0x1.e7967c0000000p-5f, 0x1.f6a9400000000p-5f, 0x1.0307f20000000p-4f, 0x1.0adaba0000000p-4f,
    0x1.12e1f00000000p-4f, 0x1.1b089a0000000p-4f, 0x1.2359360000000p-4f, 0x1.2bde400000000p-4f,
    0x1.3482be0000000p-4f, 0x1.3d512e0000000p-4f, 0x1.4649900000000p-4f, 0x1.4f76600000000p-4f,
    0x1.58c2a40000000p-4f, 0x1.6243560000000p-4f, 0x1.6be37e0000000p-4f, 0x1.75c2900000000p-4f,
    0x1.7fc1160000000p-4f, 0x1.89f40a0000000p-4f, 0x1.9450f00000000p-4f, 0x1.9ed7c60000000p-4f,
    0x1.a9930c0000000p-4f, 0x1.b482be0000000p-4f, 0x1.bf9c620000000p-4f, 0x1.cadff80000000p-4f,
    0x1.d657fc0000000p-4f, 0x1.e2046c0000000p-4f, 0x1.eddace0000000p-4f, 0x1.f9e5a00000000p-4f,
    0x1.03126e0000000p-3f, 0x1.094c440000000p-3f, 0x1.0f9b140000000p-3f, 0x1.1604180000000p-3f,
    0x1.1c87540000000p-3f, 0x1.232a060000000p-3f, 0x1.29e1b00000000p-3f, 0x1.30b3920000000p-3f,
    0x1.379faa0000000p-3f, 0x1.3ea5f80000000p-3f, 0x1.45c67e0000000p-3f, 0x1.4d06780000000p-3f,
    0x1.545b6c0000000p-3f, 0x1.5bcfd40000000p-3f, 0x1.6363b20000000p-3f, 0x1.6b0c880000000p-3f,
    0x1.72d4d40000000p-3f, 0x1.7ab7560000000p-3f, 0x1.82b94e0000000p-3f, 0x1.8ad57c0000000p-3f,
    0x1.9311200000000p-3f, 0x1.9b66fa0000000p-3f, 0x1.a3d70a0000000p-3f, 0x1.ac6bce0000000p-3f,
    0x1.b51aca0000000p-3f, 0x1.bde93a0000000p-3f, 0x1.c6d1e20000000p-3f, 0x1.cfd9fe0000000p-3f,
    0x1.d9018e0000000p-3f, 0x1.e248940000000p-3f, 0x1.ebaf100000000p-3f, 0x1.f52fc20000000p-3f,
    0x1.fed5280000000p-3f, 0x1.044d020000000p-2f, 0x1.093c8a0000000p-2f, 0x1.0e3e6c0000000p-2f,
    0x1.13500a0000000p-2f, 0x1.1871600000000p-2f, 0x1.1da2720000000p-2f, 0x1.22e33e0000000p-2f,
    0x1.2836660000000p-2f, 0x1.2d99460000000p-2f, 0x1.330be00000000p-2f, 0x1.3890d60000000p-2f,
    0x1.3e25840000000p-2f, 0x1.43c9ee0000000p-2f, 0x1.4980b20000000p-2f, 0x1.4f49d00000000p-2f,
    0x1.5522a60000000p-2f, 0x1.5b0dd80000000p-2f, 0x1.6108c40000000p-2f, 0x1.67160a0000000p-2f,
    0x1.6d35a80000000p-2f, 0x1.7365020000000p-2f, 0x1.79a6b60000000p-2f, 0x1.7ffd600000000p-2f,
    0x1.8663c80000000p-2f, 0x1.8cd9e80000000p-2f, 0x1.9365020000000p-2f, 0x1.9a02760000000p-2f,
    0x1.a0b2420000000p-2f, 0x1.a774680000000p-2f, 0x1.ae48e80000000p-2f, 0x1.b52fc20000000p-2f,
    0x1.bc28f60000000p-2f, 0x1.c334820000000p-2f, 0x1.ca55080000000p-2f, 0x1.d187e80000000p-2f,
    0x1.d8cfc00000000p-2f, 0x1.e027520000000p-2f, 0x1.e793de0000000p-2f, 0x1.ef15620000000p-2f,
    0x1.f6a9400000000p-2f, 0x1.fe4f760000000p-2f, 0x1.0305540000000p-1f, 0x1.06ed680000000p-1f,
    0x1.0adea80000000p-1f, 0x1.0eda660000000p-1f, 0x1.12e0a00000000p-1f, 0x1.16f0060000000p-1f,
    0x1.1b0b3a0000000p-1f, 0x1.1f2f980000000p-1f, 0x1.235d240000000p-1f, 0x1.27967c0000000p-1f,
    0x1.2bda520000000p-1f, 0x1.3027520000000p-1f, 0x1.3480200000000p-1f, 0x1.38e3680000000p-1f,
    0x1.3d512e0000000p-1f, 0x1.41c8220000000p-1f, 0x1.464ae00000000p-1f, 0x1.4ad96a0000000p-1f,
    0x1.4f71220000000p-1f, 0x1.5414a40000000p-1f, 0x1.58c2a40000000p-1f, 0x1.5d7b200000000p-1f,
    0x1.623f680000000p-1f, 0x1.670e2c0000000p-1f, 0x1.6be8bc0000000p-1f, 0x1.70cdc80000000p-1f,
    0x1.75bea00000000p-1f, 0x1.7ab9f60000000p-1f, 0x1.7fc1160000000p-1f, 0x1.84d4020000000p-1f,
    0x1.89f16c0000000p-1f, 0x1.8f1aa00000000p-1f, 0x1.944e500000000p-1f, 0x1.998f1e0000000p-1f,
    0x1.9eda660000000p-1f, 0x1.a432ca0000000p-1f, 0x1.a995aa0000000p-1f, 0x1.af04580000000p-1f,
    0x1.b47ed00000000p-1f, 0x1.ba05140000000p-1f, 0x1.bf97240000000p-1f, 0x1.c536500000000p-1f,
    0x1.cadff80000000p-1f, 0x1.d096bc0000000p-1f, 0x1.d6594a0000000p-1f, 0x1.dc27a60000000p-1f,
    0x1.e201ce0000000p-1f, 0x1.e7e9100000000p-1f, 0x1.eddc1e0000000p-1f, 0x1.f3dc480000000p-1f,
    0x1.f9e83e0000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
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
    float s0 = 0, s1 = 0, s10 = 0, s16 = 0, s17 = 0, s18 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x323aa: ldr r0, [pc, #0x114] */
    s0 = *(float *)(r0 + (24)); /* 0x323b0: vldr s0, [r0, #24] */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x323b4: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x323b8: vmrs APSR_nzcv, fpscr */
    if (z) { s0 = 0x1.47ae140000000p-7f; } /* 0x323be: vldreq s0, [pc, #260] */
    if (z) { *(float *)(r0 + (24)) = s0; } /* 0x323c2: vstreq s0, [r0, #24] */
    s2 = -3.000000e+00f; /* 0x323c6: vmov.f32 s2, #-3.000000e+00 */
    s1 = 5.000000e+00f; /* 0x323ca: vmov.f32 s1, #5.000000e+00 */
    s16 = (s0 * s2); /* 0x323ce: vmul.f32 s16, s0, s2 */
    s0 = (s0 * s1); /* 0x323d2: vmul.f32 s0, s0, s1 */
    s18 = 2.000000e+01f; /* 0x323d6: vmov.f32 s18, #2.000000e+01 */
    s1 = (s0 / s18); /* 0x323da: vdiv.f32 s1, s0, s18 */
    s0 = 1.000000e+01f; /* 0x323de: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x323e2: bl 0x30418 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x418> */
    s1 = (s16 / s18); /* 0x323e6: vdiv.f32 s1, s16, s18 */
    s17 = s0; /* 0x323ea: vmov.f32 s17, s0 */
    s0 = 1.000000e+01f; /* 0x323ee: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x323f2: bl 0x30418 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x418> */
    s16 = s0; /* 0x323f6: vmov.f32 s16, s0 */
    s0 = 0x1.069c8c0000000p-4f; /* 0x323fa: vldr s0, [pc, #204] */
    s0 = stock_lfo_tan(s0); /* 0x323fe: bl 0x30c0c <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0xc0c> */
    s2 = s0; /* 0x32402: vmov.f32 s2, s0 */
    s0 = 0x1.2f76520000000p-7f; /* 0x32406: vldr s0, [pc, #196] */
    s18 = s2; /* 0x3240a: vmov.f32 s18, s2 */
    s0 = stock_lfo_tan(s0); /* 0x3240e: bl 0x30c0c <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0xc0c> */
    s1 = 1.000000e+00f; /* 0x32412: vmov.f32 s1, #1.000000e+00 */
    s2 = 2.000000e+00f; /* 0x32416: vmov.f32 s2, #2.000000e+00 */
    s3 = (s1 / s16); /* 0x3241a: vdiv.f32 s3, s1, s16 */
    s7 = (s17 + s1); /* 0x3241e: vadd.f32 s7, s17, s1 */
    s5 = (s16 + s1); /* 0x32422: vadd.f32 s5, s16, s1 */
    r0 = (uintptr_t)((uint8_t *)state + 444); /* 0x32426: ldr r0, [pc, #0xa8] */
    r1 = (uintptr_t)((uint8_t *)state + 100); /* 0x32428: ldr r1, [pc, #0xa8] */
    s6 = (s2 / s7); /* 0x3242a: vdiv.f32 s6, s2, s7 */
    s8 = (s3 + s1); /* 0x3242e: vadd.f32 s8, s3, s1 */
    s4 = (s1 / s17); /* 0x32432: vdiv.f32 s4, s1, s17 */
    s10 = (s18 + s6); /* 0x32436: vadd.f32 s10, s18, s6 */
    s6 = (s18 - s6); /* 0x3243a: vsub.f32 s6, s18, s6 */
    s7 = (s2 / s8); /* 0x3243e: vdiv.f32 s7, s2, s8 */
    s3 = (s4 + s1); /* 0x32442: vadd.f32 s3, s4, s1 */
    s4 = s1; /* 0x32446: vmov.f32 s4, s1 */
    s9 = (s2 / s5); /* 0x3244a: vdiv.f32 s9, s2, s5 */
    s5 = s1; /* 0x3244e: vmov.f32 s5, s1 */
    s8 = (s2 / s3); /* 0x32452: vdiv.f32 s8, s2, s3 */
    s3 = s1; /* 0x32456: vmov.f32 s3, s1 */
    s1 = -s1 + (s0 * s7); /* 0x3245a: vnmls.f32 s1, s0, s7 */
    s3 = s3 + (s0 * s7); /* 0x3245e: vmla.f32 s3, s0, s7 */
    s4 = s4 + (s0 * s9); /* 0x32462: vmla.f32 s4, s0, s9 */
    s5 = -s5 + (s0 * s9); /* 0x32466: vnmls.f32 s5, s0, s9 */
    s0 = (s10 * s4); /* 0x3246a: vmul.f32 s0, s10, s4 */
    s7 = (s10 * s5); /* 0x3246e: vmul.f32 s7, s10, s5 */
    s5 = (s6 * s5); /* 0x32472: vmul.f32 s5, s6, s5 */
    s7 = s7 + (s6 * s4); /* 0x32476: vmla.f32 s7, s6, s4 */
    s9 = (s18 + s8); /* 0x3247a: vadd.f32 s9, s18, s8 */
    s2 = (s18 - s8); /* 0x3247e: vsub.f32 s2, s18, s8 */
    s8 = (s9 * s3); /* 0x32482: vmul.f32 s8, s9, s3 */
    s3 = (s2 * s3); /* 0x32486: vmul.f32 s3, s2, s3 */
    s9 = (s9 * s1); /* 0x3248a: vmul.f32 s9, s9, s1 */
    s8 = s8 + (s2 * s1); /* 0x3248e: vmla.f32 s8, s2, s1 */
    s2 = (s3 / s0); /* 0x32492: vdiv.f32 s2, s3, s0 */
    s3 = (s5 / s0); /* 0x32496: vdiv.f32 s3, s5, s0 */
    s1 = (s9 / s0); /* 0x3249a: vdiv.f32 s1, s9, s0 */
    s4 = (s8 / s0); /* 0x3249e: vdiv.f32 s4, s8, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x324a2: vstr s1, [r0] */
    s5 = (s7 / s0); /* 0x324a6: vdiv.f32 s5, s7, s0 */
    *(float *)(r0 + (4)) = s4; /* 0x324aa: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x324ae: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s5; /* 0x324b2: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x324b6: vstr s3, [r1, #4] */
    return; /* 0x324be: pop {r4, pc} */
}

static void update_tone(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x32038: ldr r0, [pc, #0x29c] */
    s14 = 0x1.81ffb40000000p+0f; /* 0x3203a: vldr s14, [pc, #672] */
    s2 = 0x1.1ebb880000000p+0f; /* 0x3203e: vldr s2, [pc, #672] */
    s3 = 0x1.70a26e0000000p+1f; /* 0x32042: vldr s3, [pc, #672] */
    s25 = 0x1.bfb9480000000p-11f; /* 0x32046: vldr s25, [pc, #672] */
    s9 = 0x1.0a9adc0000000p-10f; /* 0x3204a: vldr s9, [pc, #672] */
    s15 = 0x1.bfa4700000000p-11f; /* 0x3204e: vldr s15, [pc, #672] */
    s20 = 0x1.0a90620000000p-10f; /* 0x32052: vldr s20, [pc, #672] */
    s26 = 0x1.c454ba0000000p-1f; /* 0x32056: vldr s26, [pc, #672] */
    s10 = 0x1.2a94c20000000p-11f; /* 0x3205a: vldr s10, [pc, #672] */
    s16 = 0x1.e2ce8e0000000p-12f; /* 0x3205e: vldr s16, [pc, #672] */
    s21 = 0x1.29c44e0000000p-11f; /* 0x32062: vldr s21, [pc, #672] */
    s27 = 0x1.e46f7e0000000p-12f; /* 0x32066: vldr s27, [pc, #672] */
    s11 = 0x1.f9d0780000000p-1f; /* 0x3206a: vldr s11, [pc, #672] */
    s17 = 0x1.66c60c0000000p+1f; /* 0x3206e: vldr s17, [pc, #672] */
    s22 = 0x1.5239a40000000p+1f; /* 0x32072: vldr s22, [pc, #672] */
    s28 = 0x1.a79ed20000000p-1f; /* 0x32076: vldr s28, [pc, #672] */
    s12 = 0x1.1c05a60000000p-1f; /* 0x3207a: vldr s12, [pc, #672] */
    s18 = 0x1.8da2300000000p+0f; /* 0x3207e: vldr s18, [pc, #672] */
    s23 = 0x1.71fd260000000p+0f; /* 0x32082: vldr s23, [pc, #672] */
    s29 = 0x1.c9774a0000000p-2f; /* 0x32086: vldr s29, [pc, #672] */
    s5 = 0x1.8a6de80000000p-12f; /* 0x3208a: vldr s5, [pc, #672] */
    s7 = 0x1.3c44820000000p-12f; /* 0x3208e: vldr s7, [pc, #672] */
    s13 = 0x1.03ff760000000p-1f; /* 0x32092: vldr s13, [pc, #672] */
    s24 = 0x1.7e004c0000000p+0f; /* 0x32096: vldr s24, [pc, #672] */
    s8 = 0x1.f801140000000p-2f; /* 0x3209a: vldr s8, [pc, #672] */
    s4 = 0x1.3fc0980000000p+1f; /* 0x3209e: vldr s4, [pc, #672] */
    s19 = 0x1.8eea9e0000000p+1f; /* 0x320a2: vldr s19, [pc, #672] */
    s6 = 0x1.99633e0000000p-12f; /* 0x320a6: vldr s6, [pc, #672] */
    s1 = -0x1.2a33100000000p-6f; /* 0x320aa: vldr s1, [pc, #672] */
    s0 = *(float *)(r0 + (40)); /* 0x320ae: vldr s0, [r0, #40] */
    s31 = *(float *)(r0 + (56)); /* 0x320b2: vldr s31, [r0, #56] */
    s30 = (s0 * s8); /* 0x320b6: vmul.f32 s30, s0, s8 */
    s8 = (s0 * s4); /* 0x320ba: vmul.f32 s8, s0, s4 */
    s2 = (s0 * s2); /* 0x320be: vmul.f32 s2, s0, s2 */
    s4 = (s0 * s1); /* 0x320c2: vmul.f32 s4, s0, s1 */
    s1 = *(float *)(r0 + (48)); /* 0x320c6: vldr s1, [r0, #48] */
    s3 = (s0 * s3); /* 0x320ca: vmul.f32 s3, s0, s3 */
    s11 = (s0 * s11); /* 0x320ce: vmul.f32 s11, s0, s11 */
    s2 = s2 + (s1 * s9); /* 0x320d2: vmla.f32 s2, s1, s9 */
    s14 = (s0 * s14); /* 0x320d6: vmul.f32 s14, s0, s14 */
    s3 = s3 - (s1 * s20); /* 0x320da: vmls.f32 s3, s1, s20 */
    s9 = (s31 * s31); /* 0x320de: vmul.f32 s9, s31, s31 */
    s22 = (s0 * s22); /* 0x320e2: vmul.f32 s22, s0, s22 */
    s17 = (s0 * s17); /* 0x320e6: vmul.f32 s17, s0, s17 */
    s2 = s2 + (s31 * s10); /* 0x320ea: vmla.f32 s2, s31, s10 */
    s10 = (s14 * s9); /* 0x320ee: vmul.f32 s10, s14, s9 */
    s3 = s3 - (s31 * s21); /* 0x320f2: vmls.f32 s3, s31, s21 */
    s28 = (s0 * s28); /* 0x320f6: vmul.f32 s28, s0, s28 */
    s12 = (s0 * s12); /* 0x320fa: vmul.f32 s12, s0, s12 */
    s10 = s10 - (s1 * s15); /* 0x320fe: vmls.f32 s10, s1, s15 */
    s2 = s2 + (s11 * s1); /* 0x32102: vmla.f32 s2, s11, s1 */
    s11 = (s1 * s25); /* 0x32106: vmul.f32 s11, s1, s25 */
    s3 = s3 + (s22 * s1); /* 0x3210a: vmla.f32 s3, s22, s1 */
    s18 = (s0 * s18); /* 0x3210e: vmul.f32 s18, s0, s18 */
    s23 = (s0 * s23); /* 0x32112: vmul.f32 s23, s0, s23 */
    s11 = s11 - (s0 * s26); /* 0x32116: vmls.f32 s11, s0, s26 */
    s29 = (s0 * s29); /* 0x3211a: vmul.f32 s29, s0, s29 */
    s13 = (s0 * s13); /* 0x3211e: vmul.f32 s13, s0, s13 */
    s24 = (s0 * s24); /* 0x32122: vmul.f32 s24, s0, s24 */
    s5 = (s1 * s5); /* 0x32126: vmul.f32 s5, s1, s5 */
    s7 = (s1 * s7); /* 0x3212a: vmul.f32 s7, s1, s7 */
    s14 = 0x1.5ca20c0000000p-6f; /* 0x3212e: vldr s14, [pc, #544] */
    s15 = 0x1.2a33100000000p-6f; /* 0x32132: vldr s15, [pc, #544] */
    s10 = s10 - (s31 * s16); /* 0x32136: vmls.f32 s10, s31, s16 */
    s11 = s11 + (s31 * s27); /* 0x3213a: vmla.f32 s11, s31, s27 */
    s2 = s2 + (s12 * s31); /* 0x3213e: vmla.f32 s2, s12, s31 */
    s3 = s3 + (s23 * s31); /* 0x32142: vmla.f32 s3, s23, s31 */
    s12 = (s0 * s14); /* 0x32146: vmul.f32 s12, s0, s14 */
    s6 = (s1 * s6); /* 0x3214a: vmul.f32 s6, s1, s6 */
    s8 = (s8 * s1); /* 0x3214e: vmul.f32 s8, s8, s1 */
    s14 = (s0 * s15); /* 0x32152: vmul.f32 s14, s0, s15 */
    s16 = 0x1.f75a020000000p-11f; /* 0x32156: vldr s16, [pc, #512] */
    s20 = 0x1.a780840000000p-11f; /* 0x3215a: vldr s20, [pc, #512] */
    s15 = 0x1.104e3e0000000p-11f; /* 0x3215e: vldr s15, [pc, #512] */
    s10 = s10 - (s17 * s1); /* 0x32162: vmls.f32 s10, s17, s1 */
    s11 = s11 - (s28 * s1); /* 0x32166: vmls.f32 s11, s28, s1 */
    s2 = s2 + (s5 * s31); /* 0x3216a: vmla.f32 s2, s5, s31 */
    s3 = s3 - (s5 * s31); /* 0x3216e: vmls.f32 s3, s5, s31 */
    s17 = 0x1.754e7c0000000p-2f; /* 0x32172: vldr s17, [pc, #496] */
    s5 = 0x1.0c16060000000p-11f; /* 0x32176: vldr s5, [pc, #496] */
    s10 = s10 - (s18 * s31); /* 0x3217a: vmls.f32 s10, s18, s31 */
    s11 = s11 - (s29 * s31); /* 0x3217e: vmls.f32 s11, s29, s31 */
    s2 = s2 - (s13 * s9); /* 0x32182: vmls.f32 s2, s13, s9 */
    s3 = s3 - (s24 * s9); /* 0x32186: vmls.f32 s3, s24, s9 */
    s12 = s12 + (s1 * s16); /* 0x3218a: vmla.f32 s12, s1, s16 */
    s4 = s4 - (s1 * s20); /* 0x3218e: vmls.f32 s4, s1, s20 */
    s8 = s8 - (s1 * s16); /* 0x32192: vmls.f32 s8, s1, s16 */
    s14 = s14 + (s1 * s20); /* 0x32196: vmla.f32 s14, s1, s20 */
    s18 = 0x1.05aa820000000p+0f; /* 0x3219a: vldr s18, [pc, #464] */
    s20 = 0x1.e6b44c0000000p-1f; /* 0x3219e: vldr s20, [pc, #464] */
    s21 = 0x1.2c0d0a0000000p-2f; /* 0x321a2: vldr s21, [pc, #464] */
    s17 = (s0 * s17); /* 0x321a6: vmul.f32 s17, s0, s17 */
    s13 = 0x1.104e460000000p-10f; /* 0x321aa: vldr s13, [pc, #460] */
    s16 = 0x1.0c16060000000p-10f; /* 0x321ae: vldr s16, [pc, #460] */
    s22 = 0x1.dd4e460000000p-1f; /* 0x321b2: vldr s22, [pc, #460] */
    s10 = s10 - (s7 * s31); /* 0x321b6: vmls.f32 s10, s7, s31 */
    s11 = s11 + (s7 * s31); /* 0x321ba: vmla.f32 s11, s7, s31 */
    s7 = (s0 * s18); /* 0x321be: vmul.f32 s7, s0, s18 */
    s2 = s2 - (s6 * s9); /* 0x321c2: vmls.f32 s2, s6, s9 */
    s3 = s3 + (s6 * s9); /* 0x321c6: vmla.f32 s3, s6, s9 */
    s18 = (s0 * s20); /* 0x321ca: vmul.f32 s18, s0, s20 */
    s20 = (s0 * s21); /* 0x321ce: vmul.f32 s20, s0, s21 */
    s21 = (s17 * s1); /* 0x321d2: vmul.f32 s21, s17, s1 */
    s17 = 0x1.52dda40000000p+1f; /* 0x321d6: vldr s17, [pc, #428] */
    s10 = s10 - (s0 * s19); /* 0x321da: vmls.f32 s10, s0, s19 */
    s11 = s11 + (s30 * s9); /* 0x321de: vmla.f32 s11, s30, s9 */
    s2 = s2 - (s9 * s15); /* 0x321e2: vmls.f32 s2, s9, s15 */
    s3 = s3 + (s9 * s15); /* 0x321e6: vmla.f32 s3, s9, s15 */
    s12 = s12 + (s31 * s13); /* 0x321ea: vmla.f32 s12, s31, s13 */
    s4 = s4 - (s31 * s16); /* 0x321ee: vmls.f32 s4, s31, s16 */
    s8 = s8 - (s31 * s13); /* 0x321f2: vmls.f32 s8, s31, s13 */
    s14 = s14 + (s31 * s16); /* 0x321f6: vmla.f32 s14, s31, s16 */
    s19 = (s7 * s1); /* 0x321fa: vmul.f32 s19, s7, s1 */
    s18 = (s18 * s1); /* 0x321fe: vmul.f32 s18, s18, s1 */
    s20 = (s20 * s1); /* 0x32202: vmul.f32 s20, s20, s1 */
    s23 = 0x1.90da100000000p-1f; /* 0x32206: vldr s23, [pc, #384] */
    s7 = 0x1.83e0fa0000000p-2f; /* 0x3220a: vldr s7, [pc, #384] */
    s13 = 0x1.22e8c00000000p+0f; /* 0x3220e: vldr s13, [pc, #384] */
    s22 = (s0 * s22); /* 0x32212: vmul.f32 s22, s0, s22 */
    s17 = (s0 * s17); /* 0x32216: vmul.f32 s17, s0, s17 */
    s15 = 0x1.5ca20c0000000p-6f; /* 0x3221a: vldr s15, [pc, #308] */
    s16 = 3.000000e+00f; /* 0x3221e: vmov.f32 s16, #3.000000e+00 */
    s24 = 0x1.2a94ba0000000p-10f; /* 0x32222: vldr s24, [pc, #368] */
    s25 = 0x1.e2ce8a0000000p-11f; /* 0x32226: vldr s25, [pc, #368] */
    s26 = 0x1.29c44a0000000p-10f; /* 0x3222a: vldr s26, [pc, #368] */
    s27 = 0x1.e46f7a0000000p-11f; /* 0x3222e: vldr s27, [pc, #368] */
    s10 = s10 + (s6 * s9); /* 0x32232: vmla.f32 s10, s6, s9 */
    s11 = s11 - (s6 * s9); /* 0x32236: vmls.f32 s11, s6, s9 */
    s12 = s12 + (s22 * s1); /* 0x3223a: vmla.f32 s12, s22, s1 */
    s4 = s4 - (s17 * s1); /* 0x3223e: vmls.f32 s4, s17, s1 */
    s6 = (s0 * s23); /* 0x32242: vmul.f32 s6, s0, s23 */
    s8 = s8 - (s0 * s15); /* 0x32246: vmls.f32 s8, s0, s15 */
    s10 = s10 + (s9 * s5); /* 0x3224a: vmla.f32 s10, s9, s5 */
    s11 = s11 - (s9 * s5); /* 0x3224e: vmls.f32 s11, s9, s5 */
    s5 = (s0 * s16); /* 0x32252: vmul.f32 s5, s0, s16 */
    s15 = (s0 * s7); /* 0x32256: vmul.f32 s15, s0, s7 */
    s7 = (s0 * s13); /* 0x3225a: vmul.f32 s7, s0, s13 */
    s2 = s2 + (s21 * s31); /* 0x3225e: vmla.f32 s2, s21, s31 */
    s3 = s3 + (s18 * s31); /* 0x32262: vmla.f32 s3, s18, s31 */
    s14 = s14 - (s6 * s1); /* 0x32266: vmls.f32 s14, s6, s1 */
    s12 = s12 + (s0 * s31); /* 0x3226a: vmla.f32 s12, s0, s31 */
    s10 = s10 - (s19 * s31); /* 0x3226e: vmls.f32 s10, s19, s31 */
    s11 = s11 - (s20 * s31); /* 0x32272: vmls.f32 s11, s20, s31 */
    s4 = s4 - (s5 * s31); /* 0x32276: vmls.f32 s4, s5, s31 */
    s6 = (s15 * s1); /* 0x3227a: vmul.f32 s6, s15, s1 */
    r0 = (uintptr_t)((uint8_t *)state + 380); /* 0x3227e: ldr r0, [pc, #0x124] */
    s1 = (s7 * s1); /* 0x32280: vmul.f32 s1, s7, s1 */
    r1 = r0 + (0x10); /* 0x32284: add.w r1, r0, #0x10 */
    s2 = s2 - (s6 * s9); /* 0x32288: vmls.f32 s2, s6, s9 */
    s8 = s8 + (s5 * s31); /* 0x3228c: vmla.f32 s8, s5, s31 */
    s10 = s10 + (s1 * s9); /* 0x32290: vmla.f32 s10, s1, s9 */
    s3 = s3 - (s1 * s9); /* 0x32294: vmls.f32 s3, s1, s9 */
    s14 = s14 - (s0 * s31); /* 0x32298: vmls.f32 s14, s0, s31 */
    s11 = s11 + (s6 * s9); /* 0x3229c: vmla.f32 s11, s6, s9 */
    *(float *)(r0 + (0)) = s12; /* 0x322a0: vstr s12, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x322a4: vstr s4, [r0, #4] */
    s0 = (s2 + s24); /* 0x322a8: vadd.f32 s0, s2, s24 */
    *(float *)(r0 + (8)) = s8; /* 0x322ac: vstr s8, [r0, #8] */
    s2 = (s10 - s25); /* 0x322b0: vsub.f32 s2, s10, s25 */
    *(float *)(r0 + (12)) = s14; /* 0x322b4: vstr s14, [r0, #12] */
    s1 = (s3 - s26); /* 0x322b8: vsub.f32 s1, s3, s26 */
    s3 = (s11 + s27); /* 0x322bc: vadd.f32 s3, s11, s27 */
    *(float *)(r1 + (0)) = s0; /* 0x322c0: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s2; /* 0x322c4: vstr s2, [r1, #4] */
    *(float *)(r1 + (8)) = s1; /* 0x322c8: vstr s1, [r1, #8] */
    *(float *)(r1 + (12)) = s3; /* 0x322cc: vstr s3, [r1, #12] */
    return; /* 0x322d4: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    uintptr_t r0 = (uintptr_t)knob, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30f30: ldr r2, [pc, #0x3fc] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30f32: ldr r3, [pc, #0x3fc] */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x30f38: ldrh r1, [r0] */
    r1 = r2 + ((r1 << 2)); /* 0x30f3a: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x30f3e: ldr r2, [pc, #0x3f4] */
    s16 = *(float *)(r1 + (0)); /* 0x30f40: vldr s16, [r1] */
    *(float *)(r2 + (16)) = s16; /* 0x30f44: vstr s16, [r2, #16] */
    r1 = *(uint16_t *)(r0 + (2)); /* 0x30f48: ldrh r1, [r0, #0x2] */
    r1 = r3 + ((r1 << 2)); /* 0x30f4a: add.w r1, r3, r1, lsl #2 */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 2048); /* 0x30f4e: ldr r3, [pc, #0x3e8] */
    s0 = *(float *)(r1 + (0)); /* 0x30f50: vldr s0, [r1] */
    *(float *)(r2 + (24)) = s0; /* 0x30f54: vstr s0, [r2, #24] */
    r1 = *(uint16_t *)(r0 + (4)); /* 0x30f58: ldrh r1, [r0, #0x4] */
    s1 = *(float *)(r3 + (0)); /* 0x30f5a: vldr s1, [r3] */
    s0 = from_bits(r1); /* 0x30f5e: vmov s0, r1 */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x30f62: ldr r3, [pc, #0x3d8] */
    s0 = (float)to_bits(s0); /* 0x30f64: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30f68: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (32)) = s0; /* 0x30f6c: vstr s0, [r2, #32] */
    r1 = *(uint16_t *)(r0 + (6)); /* 0x30f70: ldrh r1, [r0, #0x6] */
    r1 = r3 + ((r1 << 2)); /* 0x30f72: add.w r1, r3, r1, lsl #2 */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 2048); /* 0x30f76: ldr r3, [pc, #0x3c0] */
    s0 = *(float *)(r1 + (0)); /* 0x30f78: vldr s0, [r1] */
    *(float *)(r2 + (40)) = s0; /* 0x30f7c: vstr s0, [r2, #40] */
    r1 = *(uint16_t *)(r0 + (8)); /* 0x30f80: ldrh r1, [r0, #0x8] */
    s1 = *(float *)(r3 + (0)); /* 0x30f82: vldr s1, [r3] */
    s0 = from_bits(r1); /* 0x30f86: vmov s0, r1 */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x30f8a: ldr r3, [pc, #0x3b0] */
    s0 = (float)to_bits(s0); /* 0x30f8c: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30f90: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (48)) = s0; /* 0x30f94: vstr s0, [r2, #48] */
    r1 = *(uint16_t *)(r0 + (10)); /* 0x30f98: ldrh r1, [r0, #0xa] */
    r0 = 0x0; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x30f9a: movs r0, #0x0 */
    r3 = r3 + ((r1 << 2)); /* 0x30f9c: add.w r3, r3, r1, lsl #2 */
    s1 = 0x0.0p+0f; /* 0x30fa0: vldr s1, [pc, #924] */
    s2 = 0x0.0p+0f; /* 0x30fa4: vldr s2, [pc, #920] */
    s0 = *(float *)(r3 + (0)); /* 0x30fa8: vldr s0, [r3] */
    r1 = (uintptr_t)((uint8_t *)state + 164); /* 0x30fac: ldr r1, [pc, #0x394] */
    *(float *)(r2 + (56)) = s0; /* 0x30fae: vstr s0, [r2, #56] */
    *(float *)(r2 + (4)) = s1; /* 0x30fb2: vstr s1, [r2, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x30fb6: vstr s2, [r2, #8] */
    *(ScalarWord *)(r1 + (12)) = r0; /* 0x30fba: str r0, [r1, #0xc] */
    *(ScalarWord *)(r1 + (16)) = r0; /* 0x30fbc: str r0, [r1, #0x10] */
    *(ScalarWord *)(r1 + (20)) = r0; /* 0x30fbe: str r0, [r1, #0x14] */
    *(ScalarWord *)(r1 + (24)) = r0; /* 0x30fc0: str r0, [r1, #0x18] */
    *(ScalarWord *)(r1 + (28)) = r0; /* 0x30fc2: str r0, [r1, #0x1c] */
    *(ScalarWord *)(r1 + (32)) = r0; /* 0x30fc4: str r0, [r1, #0x20] */
    *(ScalarWord *)(r1 + (48)) = r0; /* 0x30fc6: str r0, [r1, #0x30] */
    *(ScalarWord *)(r1 + (52)) = r0; /* 0x30fc8: str r0, [r1, #0x34] */
    *(ScalarWord *)(r1 + (56)) = r0; /* 0x30fca: str r0, [r1, #0x38] */
    *(ScalarWord *)(r1 + (60)) = r0; /* 0x30fcc: str r0, [r1, #0x3c] */
    *(ScalarWord *)(r1 + (64)) = r0; /* 0x30fce: str r0, [r1, #0x40] */
    *(ScalarWord *)(r1 + (68)) = r0; /* 0x30fd0: str r0, [r1, #0x44] */
    *(ScalarWord *)(r1 + (96)) = r0; /* 0x30fd2: str r0, [r1, #0x60] */
    *(ScalarWord *)(r1 + (100)) = r0; /* 0x30fd4: str r0, [r1, #0x64] */
    *(ScalarWord *)(r1 + (104)) = r0; /* 0x30fd6: str r0, [r1, #0x68] */
    *(ScalarWord *)(r1 + (108)) = r0; /* 0x30fd8: str r0, [r1, #0x6c] */
    *(ScalarWord *)(r1 + (112)) = r0; /* 0x30fda: str r0, [r1, #0x70] */
    *(ScalarWord *)(r1 + (116)) = r0; /* 0x30fdc: str r0, [r1, #0x74] */
    *(ScalarWord *)(r2 + (84)) = r0; /* 0x30fde: str r0, [r2, #0x54] */
    *(ScalarWord *)(r2 + (88)) = r0; /* 0x30fe0: str r0, [r2, #0x58] */
    *(ScalarWord *)(r2 + (92)) = r0; /* 0x30fe2: str r0, [r2, #0x5c] */
    *(ScalarWord *)(r2 + (96)) = r0; /* 0x30fe4: str r0, [r2, #0x60] */
    *(ScalarWord *)(r1 + (144)) = r0; /* 0x30fe6: str.w r0, [r1, #0x90] */
    *(ScalarWord *)(r1 + (148)) = r0; /* 0x30fea: str.w r0, [r1, #0x94] */
    *(ScalarWord *)(r1 + (152)) = r0; /* 0x30fee: str.w r0, [r1, #0x98] */
    *(ScalarWord *)(r1 + (156)) = r0; /* 0x30ff2: str.w r0, [r1, #0x9c] */
    *(ScalarWord *)(r1 + (160)) = r0; /* 0x30ff6: str.w r0, [r1, #0xa0] */
    *(ScalarWord *)(r1 + (164)) = r0; /* 0x30ffa: str.w r0, [r1, #0xa4] */
    *(ScalarWord *)(r1 + (192)) = r0; /* 0x30ffe: str.w r0, [r1, #0xc0] */
    *(ScalarWord *)(r1 + (196)) = r0; /* 0x31002: str.w r0, [r1, #0xc4] */
    *(ScalarWord *)(r1 + (200)) = r0; /* 0x31006: str.w r0, [r1, #0xc8] */
    *(ScalarWord *)(r1 + (204)) = r0; /* 0x3100a: str.w r0, [r1, #0xcc] */
    *(ScalarWord *)(r1 + (208)) = r0; /* 0x3100e: str.w r0, [r1, #0xd0] */
    *(ScalarWord *)(r1 + (212)) = r0; /* 0x31012: str.w r0, [r1, #0xd4] */
    *(ScalarWord *)(r1 + (248)) = r0; /* 0x31016: str.w r0, [r1, #0xf8] */
    *(ScalarWord *)(r1 + (252)) = r0; /* 0x3101a: str.w r0, [r1, #0xfc] */
    *(ScalarWord *)(r1 + (256)) = r0; /* 0x3101e: str.w r0, [r1, #0x100] */
    *(ScalarWord *)(r1 + (260)) = r0; /* 0x31022: str.w r0, [r1, #0x104] */
    *(ScalarWord *)(r1 + (264)) = r0; /* 0x31026: str.w r0, [r1, #0x108] */
    *(ScalarWord *)(r1 + (268)) = r0; /* 0x3102a: str.w r0, [r1, #0x10c] */
    *(ScalarWord *)(r1 + (272)) = r0; /* 0x3102e: str.w r0, [r1, #0x110] */
    *(ScalarWord *)(r1 + (276)) = r0; /* 0x31032: str.w r0, [r1, #0x114] */
    *(ScalarWord *)(r1 + (292)) = r0; /* 0x31036: str.w r0, [r1, #0x124] */
    *(ScalarWord *)(r1 + (296)) = r0; /* 0x3103a: str.w r0, [r1, #0x128] */
    *(ScalarWord *)(r1 + (300)) = r0; /* 0x3103e: str.w r0, [r1, #0x12c] */
    *(ScalarWord *)(r1 + (304)) = r0; /* 0x31042: str.w r0, [r1, #0x130] */
    *(ScalarWord *)(r1 + (308)) = r0; /* 0x31046: str.w r0, [r1, #0x134] */
    *(ScalarWord *)(r1 + (312)) = r0; /* 0x3104a: str.w r0, [r1, #0x138] */
    *(ScalarWord *)(r1 + (328)) = r0; /* 0x3104e: str.w r0, [r1, #0x148] */
    *(ScalarWord *)(r1 + (332)) = r0; /* 0x31052: str.w r0, [r1, #0x14c] */
    *(ScalarWord *)(r1 + (336)) = r0; /* 0x31056: str.w r0, [r1, #0x150] */
    *(ScalarWord *)(r1 + (340)) = r0; /* 0x3105a: str.w r0, [r1, #0x154] */
    *(ScalarWord *)(r1 + (344)) = r0; /* 0x3105e: str.w r0, [r1, #0x158] */
    *(ScalarWord *)(r1 + (348)) = r0; /* 0x31062: str.w r0, [r1, #0x15c] */
    *(ScalarWord *)(r1 + (364)) = r0; /* 0x31066: str.w r0, [r1, #0x16c] */
    *(ScalarWord *)(r1 + (368)) = r0; /* 0x3106a: str.w r0, [r1, #0x170] */
    *(ScalarWord *)(r1 + (372)) = r0; /* 0x3106e: str.w r0, [r1, #0x174] */
    *(ScalarWord *)(r1 + (376)) = r0; /* 0x31072: str.w r0, [r1, #0x178] */
    *(ScalarWord *)(r1 + (380)) = r0; /* 0x31076: str.w r0, [r1, #0x17c] */
    *(ScalarWord *)(r1 + (384)) = r0; /* 0x3107a: str.w r0, [r1, #0x180] */
    *(ScalarWord *)(r1 + (400)) = r0; /* 0x3107e: str.w r0, [r1, #0x190] */
    *(ScalarWord *)(r1 + (404)) = r0; /* 0x31082: str.w r0, [r1, #0x194] */
    *(ScalarWord *)(r1 + (408)) = r0; /* 0x31086: str.w r0, [r1, #0x198] */
    *(ScalarWord *)(r1 + (412)) = r0; /* 0x3108a: str.w r0, [r1, #0x19c] */
    *(ScalarWord *)(r1 + (416)) = r0; /* 0x3108e: str.w r0, [r1, #0x1a0] */
    *(ScalarWord *)(r1 + (420)) = r0; /* 0x31092: str.w r0, [r1, #0x1a4] */
    *(ScalarWord *)(r1 + (436)) = r0; /* 0x31096: str.w r0, [r1, #0x1b4] */
    *(ScalarWord *)(r1 + (440)) = r0; /* 0x3109a: str.w r0, [r1, #0x1b8] */
    *(ScalarWord *)(r1 + (444)) = r0; /* 0x3109e: str.w r0, [r1, #0x1bc] */
    *(ScalarWord *)(r1 + (448)) = r0; /* 0x310a2: str.w r0, [r1, #0x1c0] */
    *(ScalarWord *)(r1 + (452)) = r0; /* 0x310a6: str.w r0, [r1, #0x1c4] */
    *(ScalarWord *)(r1 + (456)) = r0; /* 0x310aa: str.w r0, [r1, #0x1c8] */
    *(ScalarWord *)(r1 + (472)) = r0; /* 0x310ae: str.w r0, [r1, #0x1d8] */
    *(ScalarWord *)(r1 + (476)) = r0; /* 0x310b2: str.w r0, [r1, #0x1dc] */
    *(ScalarWord *)(r1 + (480)) = r0; /* 0x310b6: str.w r0, [r1, #0x1e0] */
    *(ScalarWord *)(r1 + (484)) = r0; /* 0x310ba: str.w r0, [r1, #0x1e4] */
    *(ScalarWord *)(r1 + (488)) = r0; /* 0x310be: str.w r0, [r1, #0x1e8] */
    *(ScalarWord *)(r1 + (492)) = r0; /* 0x310c2: str.w r0, [r1, #0x1ec] */
    *(ScalarWord *)(r1 + (508)) = r0; /* 0x310c6: str.w r0, [r1, #0x1fc] */
    *(ScalarWord *)(r1 + (512)) = r0; /* 0x310ca: str.w r0, [r1, #0x200] */
    *(ScalarWord *)(r1 + (516)) = r0; /* 0x310ce: str.w r0, [r1, #0x204] */
    *(ScalarWord *)(r1 + (520)) = r0; /* 0x310d2: str.w r0, [r1, #0x208] */
    *(ScalarWord *)(r1 + (524)) = r0; /* 0x310d6: str.w r0, [r1, #0x20c] */
    *(ScalarWord *)(r1 + (528)) = r0; /* 0x310da: str.w r0, [r1, #0x210] */
    *(ScalarWord *)(r1 + (544)) = r0; /* 0x310de: str.w r0, [r1, #0x220] */
    *(ScalarWord *)(r1 + (548)) = r0; /* 0x310e2: str.w r0, [r1, #0x224] */
    *(ScalarWord *)(r1 + (552)) = r0; /* 0x310e6: str.w r0, [r1, #0x228] */
    *(ScalarWord *)(r1 + (556)) = r0; /* 0x310ea: str.w r0, [r1, #0x22c] */
    *(ScalarWord *)(r1 + (560)) = r0; /* 0x310ee: str.w r0, [r1, #0x230] */
    *(ScalarWord *)(r1 + (564)) = r0; /* 0x310f2: str.w r0, [r1, #0x234] */
    r1 = 0xa0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x310f6: movs r1, #0xa0 */
    r0 = (uintptr_t)((uint8_t *)state + 732); /* 0x310f8: ldr r0, [pc, #0x24c] */
    memset((void *)r0, 0, r1); /* 0x310fa: bl 0x3012c <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x12c> */
    s0 = 0x1.220d0e0000000p+4f; /* 0x310fe: vldr s0, [pc, #588] */
    s1 = -0x1.1871bc0000000p+5f; /* 0x31102: vldr s1, [pc, #588] */
    s2 = 0x1.0f27da0000000p+4f; /* 0x31106: vldr s2, [pc, #588] */
    s3 = -0x1.c4583a0000000p+0f; /* 0x3110a: vldr s3, [pc, #588] */
    s4 = 0x1.8fa3840000000p-1f; /* 0x3110e: vldr s4, [pc, #588] */
    s5 = 0x1.1871bc0000000p+5f; /* 0x31112: vldr s5, [pc, #588] */
    s6 = 0x1.229f860000000p+4f; /* 0x31116: vldr s6, [pc, #588] */
    s7 = 0x1.a2e49c0000000p-8f; /* 0x3111a: vldr s7, [pc, #588] */
    s8 = -0x1.b14a760000000p-4f; /* 0x3111e: vldr s8, [pc, #588] */
    s9 = 0x1.1680760000000p-17f; /* 0x31122: vldr s9, [pc, #588] */
    r0 = (uintptr_t)((uint8_t *)state + 164); /* 0x31126: ldr r0, [pc, #0x21c] */
    *(float *)(r0 + (0)) = s0; /* 0x31128: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x3112c: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x31130: vstr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 60); /* 0x31134: ldr r0, [pc, #0x23c] */
    s0 = (s16 * s16); /* 0x31136: vmul.f32 s0, s16, s16 */
    s1 = -2.000000e+00f; /* 0x3113a: vmov.f32 s1, #-2.000000e+00 */
    *(float *)(r0 + (0)) = s3; /* 0x3113e: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x31142: vstr s4, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 200); /* 0x31146: ldr r0, [pc, #0x230] */
    *(float *)(r0 + (0)) = s5; /* 0x31148: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x3114c: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x31150: vstr s7, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x31154: ldr r0, [pc, #0x224] */
    *(float *)(r0 + (0)) = s8; /* 0x31156: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x3115a: vstr s9, [r0, #4] */
    s3 = 0x1.26b3360000000p+0f; /* 0x3115e: vldr s3, [pc, #544] */
    s6 = 2.000000e+00f; /* 0x31162: vmov.f32 s6, #2.000000e+00 */
    s4 = 0x1.b299a20000000p-1f; /* 0x31166: vldr s4, [pc, #540] */
    s10 = 0x1.fd87a20000000p-1f; /* 0x3116a: vldr s10, [pc, #540] */
    s9 = 0x1.013c360000000p+0f; /* 0x3116e: vldr s9, [pc, #540] */
    s1 = (s0 * s1); /* 0x31172: vmul.f32 s1, s0, s1 */
    s7 = 0x1.40f95a0000000p-3f; /* 0x31176: vldr s7, [pc, #536] */
    s5 = 0x1.7e632a0000000p-10f; /* 0x3117a: vldr s5, [pc, #536] */
    s8 = 0x1.3dfc920000000p-3f; /* 0x3117e: vldr s8, [pc, #536] */
    s2 = s0; /* 0x31182: vmov.f32 s2, s0 */
    s1 = s1 + (s16 * s6); /* 0x31186: vmla.f32 s1, s16, s6 */
    s2 = s2 - (s16 * s3); /* 0x3118a: vmls.f32 s2, s16, s3 */
    s3 = s0; /* 0x3118e: vmov.f32 s3, s0 */
    r0 = (uintptr_t)((uint8_t *)state + 236); /* 0x31192: ldr r0, [pc, #0x208] */
    s3 = s3 - (s16 * s4); /* 0x31194: vmls.f32 s3, s16, s4 */
    s4 = s0; /* 0x31198: vmov.f32 s4, s0 */
    s0 = s0 - (s16 * s9); /* 0x3119c: vmls.f32 s0, s16, s9 */
    s4 = s4 - (s16 * s10); /* 0x311a0: vmls.f32 s4, s16, s10 */
    *(float *)(r0 + (0)) = s2; /* 0x311a4: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x311a8: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x311ac: vstr s3, [r0, #8] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x311b0: adds r0, #0xc */
    s5 = (s1 - s5); /* 0x311b2: vsub.f32 s5, s1, s5 */
    s4 = (s4 - s7); /* 0x311b6: vsub.f32 s4, s4, s7 */
    s0 = (s0 + s8); /* 0x311ba: vadd.f32 s0, s0, s8 */
    *(float *)(r0 + (0)) = s4; /* 0x311be: vstr s4, [r0] */
    *(float *)(r0 + (4)) = s5; /* 0x311c2: vstr s5, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x311c6: vstr s0, [r0, #8] */
    s0 = 0x1.e978c40000000p-1f; /* 0x311ca: vldr s0, [pc, #468] */
    s1 = -0x1.bc6a4a0000000p-1f; /* 0x311ce: vldr s1, [pc, #468] */
    s2 = -0x1.a5e30e0000000p-1f; /* 0x311d2: vldr s2, [pc, #468] */
    s3 = 0x1.0ae7d60000000p+0f; /* 0x311d6: vldr s3, [pc, #468] */
    s4 = -0x1.fcac080000000p+0f; /* 0x311da: vldr s4, [pc, #468] */
    s5 = 0x1.ea30560000000p-1f; /* 0x311de: vldr s5, [pc, #468] */
    s6 = 0x1.1367a00000000p+0f; /* 0x311e2: vldr s6, [pc, #468] */
    s7 = -0x1.fcac080000000p+0f; /* 0x311e6: vldr s7, [pc, #456] */
    s8 = 0x1.d930be0000000p-1f; /* 0x311ea: vldr s8, [pc, #464] */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x311ee: ldr r0, [pc, #0x1d0] */
    *(float *)(r0 + (0)) = s0; /* 0x311f0: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x311f4: vstr s1, [r0, #4] */
    flags_sub(r0, 0x4c, &n, &z, &c, &v); r0 = r0 - (0x4c); /* 0x311f8: subs r0, #0x4c */
    *(float *)(r0 + (0)) = s2; /* 0x311fa: vstr s2, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 284); /* 0x311fe: ldr r0, [pc, #0x1c4] */
    *(float *)(r0 + (0)) = s3; /* 0x31200: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x31204: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s5; /* 0x31208: vstr s5, [r0, #8] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x3120c: adds r0, #0xc */
    *(float *)(r0 + (0)) = s6; /* 0x3120e: vstr s6, [r0] */
    *(float *)(r0 + (4)) = s7; /* 0x31212: vstr s7, [r0, #4] */
    *(float *)(r0 + (8)) = s8; /* 0x31216: vstr s8, [r0, #8] */
    s17 = 0x1.5e26100000000p-3f; /* 0x3121a: vldr s17, [pc, #428] */
    s0 = s17; /* 0x3121e: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, false); /* 0x31222: bl 0x30a7c <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0xa7c> */
    s1 = 0x1.69fbe80000000p+0f; /* 0x31226: vldr s1, [pc, #420] */
    s16 = (s0 / s1); /* 0x3122a: vdiv.f32 s16, s0, s1 */
    s0 = s17; /* 0x3122e: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x31232: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x2c8> */
    s2 = 1.000000e+00f; /* 0x31236: vmov.f32 s2, #1.000000e+00 */
    s1 = 5.000000e-01f; /* 0x3123a: vmov.f32 s1, #5.000000e-01 */
    s0 = (s2 - s0); /* 0x3123e: vsub.f32 s0, s2, s0 */
    r0 = (uintptr_t)((uint8_t *)state + 332); /* 0x31242: ldr r0, [pc, #0x18c] */
    s0 = (s0 * s1); /* 0x31244: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (0)) = s0; /* 0x31248: vstr s0, [r0] */
    s0 = s17; /* 0x3124c: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x31250: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x2c8> */
    s1 = 1.000000e+00f; /* 0x31254: vmov.f32 s1, #1.000000e+00 */
    r0 = (uintptr_t)((uint8_t *)state + 332); /* 0x31258: ldr r0, [pc, #0x174] */
    s0 = (s1 - s0); /* 0x3125a: vsub.f32 s0, s1, s0 */
    s1 = 1.000000e+00f; /* 0x3125e: vmov.f32 s1, #1.000000e+00 */
    *(float *)(r0 + (4)) = s0; /* 0x31262: vstr s0, [r0, #4] */
    s0 = *(float *)(r0 + (0)); /* 0x31266: vldr s0, [r0] */
    s1 = (s16 + s1); /* 0x3126a: vadd.f32 s1, s16, s1 */
    *(float *)(r0 + (8)) = s0; /* 0x3126e: vstr s0, [r0, #8] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31272: adds r0, #0xc */
    s0 = s17; /* 0x31274: vmov.f32 s0, s17 */
    *(float *)(r0 + (0)) = s1; /* 0x31278: vstr s1, [r0] */
    s0 = stock_lfo(s0, true); /* 0x3127c: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x2c8> */
    s2 = -2.000000e+00f; /* 0x31280: vmov.f32 s2, #-2.000000e+00 */
    s1 = 1.000000e+00f; /* 0x31284: vmov.f32 s1, #1.000000e+00 */
    r0 = (uintptr_t)((uint8_t *)state + 344); /* 0x31288: ldr r0, [pc, #0x148] */
    s0 = (s0 * s2); /* 0x3128a: vmul.f32 s0, s0, s2 */
    s1 = (s1 - s16); /* 0x3128e: vsub.f32 s1, s1, s16 */
    *(float *)(r0 + (4)) = s0; /* 0x31292: vstr s0, [r0, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x31296: vstr s1, [r0, #8] */
    update_tone(); /* 0x3129a: bl 0x32034 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x2034> */
    update_presence(); /* 0x3129e: bl 0x323a8 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x23a8> */
    s0 = -0x1.41551e0000000p+0f; /* 0x312a2: vldr s0, [pc, #308] */
    s21 = 0x1.423a2e0000000p-1f; /* 0x312a6: vldr s21, [pc, #308] */
    r1 = (uintptr_t)((uint8_t *)state + 480); /* 0x312aa: ldr r1, [pc, #0x134] */
    s8 = 0x1.4080b00000000p-1f; /* 0x312ac: vldr s8, [pc, #308] */
    s3 = -0x1.ff20d40000000p+0f; /* 0x312b0: vldr s3, [pc, #308] */
    s2 = 0x1.fe5de20000000p-1f; /* 0x312b4: vldr s2, [pc, #308] */
    s1 = 0x1.6240e00000000p-1f; /* 0x312b8: vldr s1, [pc, #308] */
    r4 = r1 + (0x24); /* 0x312bc: add.w r4, r1, #0x24 */
    s4 = 0x1.20bbae0000000p-1f; /* 0x312c0: vldr s4, [pc, #304] */
    s5 = -0x1.fd68720000000p+0f; /* 0x312c4: vldr s5, [pc, #304] */
    s6 = 0x1.fad84a0000000p-1f; /* 0x312c8: vldr s6, [pc, #304] */
    s7 = 0x1.51edca0000000p-1f; /* 0x312cc: vldr s7, [pc, #304] */
    r0 = r1 + (0x48); /* 0x312d0: add.w r0, r1, #0x48 */
    s9 = 0x1.30e4d40000000p-1f; /* 0x312d4: vldr s9, [pc, #300] */
    s10 = -0x1.6106360000000p+0f; /* 0x312d8: vldr s10, [pc, #300] */
    r5 = (uintptr_t)((uint8_t *)state + 124); /* 0x312dc: ldr r5, [pc, #0x12c] */
    s11 = 0x1.a6b1e60000000p-2f; /* 0x312de: vldr s11, [pc, #304] */
    s12 = 0x1.41551e0000000p+0f; /* 0x312e2: vldr s12, [pc, #304] */
    r2 = r0 + (0x24); /* 0x312e6: add.w r2, r0, #0x24 */
    s13 = 0x1.0b0af60000000p-4f; /* 0x312ea: vldr s13, [pc, #300] */
    s14 = 0x1.81fede0000000p-5f; /* 0x312ee: vldr s14, [pc, #300] */
    s15 = -0x1.866d600000000p-1f; /* 0x312f2: vldr s15, [pc, #300] */
    r6 = r5 + (0x8); /* 0x312f6: add.w r6, r5, #0x8 */
    s16 = 0x1.18c7e20000000p-1f; /* 0x312fa: vldr s16, [pc, #296] */
    s17 = 0x1.41551e0000000p+0f; /* 0x312fe: vldr s17, [pc, #276] */
    r3 = r0 + (0x48); /* 0x31302: add.w r3, r0, #0x48 */
    s18 = -0x1.31b1da0000000p+0f; /* 0x31306: vldr s18, [pc, #288] */
    s19 = 0x1.7d11be0000000p-1f; /* 0x3130a: vldr s19, [pc, #288] */
    s20 = -0x1.4323e40000000p-1f; /* 0x3130e: vldr s20, [pc, #288] */
    *(float *)(r1 + (0)) = s21; /* 0x31312: vstr s21, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x31316: vstr s0, [r1, #4] */
    s21 = 0x1.f17d1a0000000p-6f; /* 0x3131a: vldr s21, [pc, #280] */
    s22 = 0x1.41551e0000000p+0f; /* 0x3131e: vldr s22, [pc, #244] */
    *(float *)(r1 + (8)) = s8; /* 0x31322: vstr s8, [r1, #8] */
    r7 = r5 + (0x10); /* 0x31326: add.w r7, r5, #0x10 */
    r12 = r0 + (0x6c); /* 0x3132a: add.w r12, r0, #0x6c */
    goto L31438; /* 0x3132e: b 0x31438 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1438> */
L31438:
    r1 = r5 - (0x10); /* 0x31438: sub.w r1, r5, #0x10 */
    r8 = r1 + (0x28); /* 0x3143c: add.w r8, r1, #0x28 */
    *(float *)(r1 + (0)) = s3; /* 0x31440: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s2; /* 0x31444: vstr s2, [r1, #4] */
    *(float *)(r4 + (0)) = s1; /* 0x31448: vstr s1, [r4] */
    *(float *)(r4 + (4)) = s0; /* 0x3144c: vstr s0, [r4, #4] */
    flags_add(r1, 0x8, &n, &z, &c, &v); r1 = r1 + (0x8); /* 0x31450: adds r1, #0x8 */
    *(float *)(r4 + (8)) = s4; /* 0x31452: vstr s4, [r4, #8] */
    *(float *)(r1 + (0)) = s5; /* 0x31456: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s6; /* 0x3145a: vstr s6, [r1, #4] */
    *(float *)(r0 + (0)) = s7; /* 0x3145e: vstr s7, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x31462: vstr s0, [r0, #4] */
    *(float *)(r0 + (8)) = s9; /* 0x31466: vstr s9, [r0, #8] */
    *(float *)(r5 + (0)) = s10; /* 0x3146a: vstr s10, [r5] */
    *(float *)(r5 + (4)) = s11; /* 0x3146e: vstr s11, [r5, #4] */
    *(float *)(r2 + (0)) = s12; /* 0x31472: vstr s12, [r2] */
    *(float *)(r2 + (4)) = s13; /* 0x31476: vstr s13, [r2, #4] */
    *(float *)(r2 + (8)) = s14; /* 0x3147a: vstr s14, [r2, #8] */
    *(float *)(r6 + (0)) = s15; /* 0x3147e: vstr s15, [r6] */
    *(float *)(r6 + (4)) = s16; /* 0x31482: vstr s16, [r6, #4] */
    *(float *)(r3 + (0)) = s17; /* 0x31486: vstr s17, [r3] */
    *(float *)(r3 + (4)) = s18; /* 0x3148a: vstr s18, [r3, #4] */
    *(float *)(r3 + (8)) = s19; /* 0x3148e: vstr s19, [r3, #8] */
    *(float *)(r7 + (0)) = s20; /* 0x31492: vstr s20, [r7] */
    s8 = 0x1.21c7a80000000p-2f; /* 0x31496: vldr s8, [pc, #96] */
    *(float *)(r7 + (4)) = s21; /* 0x3149a: vstr s21, [r7, #4] */
    s3 = 0x1.4a62c40000000p-2f; /* 0x3149e: vldr s3, [pc, #92] */
    *(float *)(r12 + (0)) = s22; /* 0x314a2: vstr s22, [r12] */
    s2 = 0x1.23b8520000000p+0f; /* 0x314a6: vldr s2, [pc, #88] */
    *(float *)(r12 + (4)) = s8; /* 0x314aa: vstr s8, [r12, #4] */
    s1 = 0x1.e342e80000000p-2f; /* 0x314ae: vldr s1, [pc, #84] */
    *(float *)(r12 + (8)) = s3; /* 0x314b2: vstr s3, [r12, #8] */
    s23 = 0x1.2562900000000p+0f; /* 0x314b6: vldr s23, [pc, #80] */
    *(float *)(r8 + (0)) = s2; /* 0x314ba: vstr s2, [r8] */
    r1 = r0 + (0x90); /* 0x314be: add.w r1, r0, #0x90 */
    s0 = 0x1.41551e0000000p+0f; /* 0x314c2: vldr s0, [pc, #-176] */
    *(float *)(r8 + (4)) = s1; /* 0x314c6: vstr s1, [r8, #4] */
    s4 = 0x1.7bc3e80000000p-2f; /* 0x314ca: vldr s4, [pc, #64] */
    *(float *)(r1 + (0)) = s23; /* 0x314ce: vstr s23, [r1] */
    s5 = 0x1.22898e0000000p-1f; /* 0x314d2: vldr s5, [pc, #60] */
    *(float *)(r1 + (4)) = s0; /* 0x314d6: vstr s0, [r1, #4] */
    r0 = r5 + (0x20); /* 0x314da: add.w r0, r5, #0x20 */
    s6 = 0x1.3eb8de0000000p-2f; /* 0x314de: vldr s6, [pc, #52] */
    *(float *)(r1 + (8)) = s4; /* 0x314e2: vstr s4, [r1, #8] */
    *(float *)(r0 + (0)) = s5; /* 0x314e6: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x314ea: vstr s6, [r0, #4] */
    return; /* 0x314f2: pop.w {r4, r5, r6, r7, r8, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    uintptr_t lr = 0, r0 = (uintptr_t)data, r1 = count, r10 = 0, r11 = 0, r12 = 0, r2 = (uintptr_t)knob, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    _Alignas(8) float scratch[15];
    sp = (uintptr_t)scratch;
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x3151c: ldr r3, [pc, #0x3fc] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r6 = r1 - (0x0); /* 0x3151e: subs r6, r1, #0x0 */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 2048); /* 0x31520: ldr r1, [pc, #0x3fc] */
    r12 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x31522: ldr.w r12, [pc, #0x400] */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x3152c: ldrh r0, [r2] */
    s16 = 0x0.0p+0f; /* 0x3152e: vldr s16, [pc, #1016] */
    r7 = (uintptr_t)on; /* 0x31532: ldr r7, [sp, #0xa8] */
    r4 = 0x0; /* 0x31534: mov.w r4, #0x0 */
    r5 = r3 + ((r0 << 2)); /* 0x31538: add.w r5, r3, r0, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x3153c: ldr r0, [pc, #0x3ec] */
    s0 = *(float *)(r5 + (0)); /* 0x3153e: vldr s0, [r5] */
    *(float *)(r0 + (12)) = s0; /* 0x31542: vstr s0, [r0, #12] */
    r5 = *(uint16_t *)(r2 + (2)); /* 0x31546: ldrh r5, [r2, #0x2] */
    r3 = r3 + ((r5 << 2)); /* 0x31548: add.w r3, r3, r5, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x3154c: vldr s0, [r3] */
    *(float *)(r0 + (20)) = s0; /* 0x31550: vstr s0, [r0, #20] */
    r3 = *(uint16_t *)(r2 + (4)); /* 0x31554: ldrh r3, [r2, #0x4] */
    s1 = *(float *)(r1 + (0)); /* 0x31556: vldr s1, [r1] */
    s0 = from_bits(r3); /* 0x3155a: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x3155e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31562: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (28)) = s0; /* 0x31566: vstr s0, [r0, #28] */
    r3 = *(uint16_t *)(r2 + (6)); /* 0x3156a: ldrh r3, [r2, #0x6] */
    r3 = r12 + ((r3 << 2)); /* 0x3156c: add.w r3, r12, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x31570: vldr s0, [r3] */
    *(float *)(r0 + (36)) = s0; /* 0x31574: vstr s0, [r0, #36] */
    r3 = *(uint16_t *)(r2 + (8)); /* 0x31578: ldrh r3, [r2, #0x8] */
    s0 = from_bits(r3); /* 0x3157a: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x3157e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31582: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (44)) = s0; /* 0x31586: vstr s0, [r0, #44] */
    r1 = *(uint16_t *)(r2 + (10)); /* 0x3158a: ldrh r1, [r2, #0xa] */
    r1 = r12 + ((r1 << 2)); /* 0x3158c: add.w r1, r12, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x31590: vldr s0, [r1] */
    *(float *)(r0 + (52)) = s0; /* 0x31594: vstr s0, [r0, #52] */
    if (z || n != v) { return; } /* 0x315a2: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s17 = 0x1.a36e2e0000000p-14f; /* 0x315a6: vldr s17, [pc, #904] */
    s21 = 0x1.26b3360000000p+0f; /* 0x315aa: vldr s21, [pc, #904] */
    s20 = -2.000000e+00f; /* 0x315ae: vmov.f32 s20, #-2.000000e+00 */
    s22 = 0x1.b299a20000000p-1f; /* 0x315b2: vldr s22, [pc, #900] */
    s23 = 0x1.fd87a20000000p-1f; /* 0x315b6: vldr s23, [pc, #900] */
    s24 = 0x1.40f95a0000000p-3f; /* 0x315ba: vldr s24, [pc, #900] */
    s25 = 0x1.7e632a0000000p-10f; /* 0x315be: vldr s25, [pc, #900] */
    s26 = 0x1.013c360000000p+0f; /* 0x315c2: vldr s26, [pc, #900] */
    s27 = 0x1.3dfc920000000p-3f; /* 0x315c6: vldr s27, [pc, #900] */
    s19 = 2.000000e+00f; /* 0x315ca: vmov.f32 s19, #2.000000e+00 */
L315ce:
    r8 = (uintptr_t)((uint8_t *)state + 0); /* 0x315ce: ldr.w r8, [pc, #0x35c] */
    s0 = *(float *)(r8 + (16)); /* 0x315d2: vldr s0, [r8, #16] */
    s7 = *(float *)(r8 + (12)); /* 0x315d6: vldr s7, [r8, #12] */
    fn = s0 < s7; fz = s0 == s7; fv = (s0 != s0) || (s7 != s7); fc = s0 >= s7 || fv; /* 0x315da: vcmp.f32 s0, s7 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315de: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3160c; } /* 0x315e2: beq 0x3160c <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x160c> */
    fn = s7 < s0; fz = s7 == s0; fv = (s7 != s7) || (s0 != s0); fc = s7 >= s0 || fv; /* 0x315e4: vcmpe.f32 s7, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315e8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L315fe; } /* 0x315ec: ble 0x315fe <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x15fe> */
    s0 = (s0 + s17); /* 0x315ee: vadd.f32 s0, s0, s17 */
    fn = s0 < s7; fz = s0 == s7; fv = (s0 != s0) || (s7 != s7); fc = s0 >= s7 || fv; /* 0x315f2: vcmpe.f32 s0, s7 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315f6: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31610; } /* 0x315fa: ble 0x31610 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1610> */
    goto L3160c; /* 0x315fc: b 0x3160c <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x160c> */
L315fe:
    s0 = (s0 - s17); /* 0x315fe: vsub.f32 s0, s0, s17 */
    fn = s0 < s7; fz = s0 == s7; fv = (s0 != s0) || (s7 != s7); fc = s0 >= s7 || fv; /* 0x31602: vcmpe.f32 s0, s7 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31606: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31610; } /* 0x3160a: bhs 0x31610 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1610> */
L3160c:
    s0 = s7; /* 0x3160c: vmov.f32 s0, s7 */
L31610:
    *(float *)(r8 + (16)) = s0; /* 0x31610: vstr s0, [r8, #16] */
    s1 = *(float *)(r8 + (32)); /* 0x31614: vldr s1, [r8, #32] */
    s2 = *(float *)(r8 + (28)); /* 0x31618: vldr s2, [r8, #28] */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x3161c: vcmp.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31620: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3164e; } /* 0x31624: beq 0x3164e <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x164e> */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x31626: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3162a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31640; } /* 0x3162e: ble 0x31640 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1640> */
    s1 = (s1 + s17); /* 0x31630: vadd.f32 s1, s1, s17 */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x31634: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31638: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31652; } /* 0x3163c: ble 0x31652 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1652> */
    goto L3164e; /* 0x3163e: b 0x3164e <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x164e> */
L31640:
    s1 = (s1 - s17); /* 0x31640: vsub.f32 s1, s1, s17 */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x31644: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31648: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31652; } /* 0x3164c: bhs 0x31652 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1652> */
L3164e:
    s1 = s2; /* 0x3164e: vmov.f32 s1, s2 */
L31652:
    *(float *)(r8 + (32)) = s1; /* 0x31652: vstr s1, [r8, #32] */
    s1 = *(float *)(r8 + (40)); /* 0x31656: vldr s1, [r8, #40] */
    s2 = *(float *)(r8 + (36)); /* 0x3165a: vldr s2, [r8, #36] */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x3165e: vcmp.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31662: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31690; } /* 0x31666: beq 0x31690 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1690> */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x31668: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3166c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31682; } /* 0x31670: ble 0x31682 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1682> */
    s5 = (s1 + s17); /* 0x31672: vadd.f32 s5, s1, s17 */
    fn = s5 < s2; fz = s5 == s2; fv = (s5 != s5) || (s2 != s2); fc = s5 >= s2 || fv; /* 0x31676: vcmpe.f32 s5, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3167a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31694; } /* 0x3167e: ble 0x31694 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1694> */
    goto L31690; /* 0x31680: b 0x31690 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1690> */
L31682:
    s5 = (s1 - s17); /* 0x31682: vsub.f32 s5, s1, s17 */
    fn = s5 < s2; fz = s5 == s2; fv = (s5 != s5) || (s2 != s2); fc = s5 >= s2 || fv; /* 0x31686: vcmpe.f32 s5, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3168a: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31694; } /* 0x3168e: bhs 0x31694 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1694> */
L31690:
    s5 = s2; /* 0x31690: vmov.f32 s5, s2 */
L31694:
    *(float *)(r8 + (40)) = s5; /* 0x31694: vstr s5, [r8, #40] */
    s1 = *(float *)(r8 + (48)); /* 0x31698: vldr s1, [r8, #48] */
    s3 = *(float *)(r8 + (44)); /* 0x3169c: vldr s3, [r8, #44] */
    fn = s1 < s3; fz = s1 == s3; fv = (s1 != s1) || (s3 != s3); fc = s1 >= s3 || fv; /* 0x316a0: vcmp.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x316a4: vmrs APSR_nzcv, fpscr */
    if (z) { goto L316d2; } /* 0x316a8: beq 0x316d2 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x16d2> */
    fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; /* 0x316aa: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x316ae: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L316c4; } /* 0x316b2: ble 0x316c4 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x16c4> */
    s6 = (s1 + s17); /* 0x316b4: vadd.f32 s6, s1, s17 */
    fn = s6 < s3; fz = s6 == s3; fv = (s6 != s6) || (s3 != s3); fc = s6 >= s3 || fv; /* 0x316b8: vcmpe.f32 s6, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x316bc: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L316d6; } /* 0x316c0: ble 0x316d6 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x16d6> */
    goto L316d2; /* 0x316c2: b 0x316d2 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x16d2> */
L316c4:
    s6 = (s1 - s17); /* 0x316c4: vsub.f32 s6, s1, s17 */
    fn = s6 < s3; fz = s6 == s3; fv = (s6 != s6) || (s3 != s3); fc = s6 >= s3 || fv; /* 0x316c8: vcmpe.f32 s6, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x316cc: vmrs APSR_nzcv, fpscr */
    if (c) { goto L316d6; } /* 0x316d0: bhs 0x316d6 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x16d6> */
L316d2:
    s6 = s3; /* 0x316d2: vmov.f32 s6, s3 */
L316d6:
    *(float *)(r8 + (48)) = s6; /* 0x316d6: vstr s6, [r8, #48] */
    s4 = *(float *)(r8 + (56)); /* 0x316da: vldr s4, [r8, #56] */
    s1 = *(float *)(r8 + (52)); /* 0x316de: vldr s1, [r8, #52] */
    fn = s4 < s1; fz = s4 == s1; fv = (s4 != s4) || (s1 != s1); fc = s4 >= s1 || fv; /* 0x316e2: vcmp.f32 s4, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x316e6: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31714; } /* 0x316ea: beq 0x31714 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1714> */
    fn = s1 < s4; fz = s1 == s4; fv = (s1 != s1) || (s4 != s4); fc = s1 >= s4 || fv; /* 0x316ec: vcmpe.f32 s1, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x316f0: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31706; } /* 0x316f4: ble 0x31706 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1706> */
    s4 = (s4 + s17); /* 0x316f6: vadd.f32 s4, s4, s17 */
    fn = s4 < s1; fz = s4 == s1; fv = (s4 != s4) || (s1 != s1); fc = s4 >= s1 || fv; /* 0x316fa: vcmpe.f32 s4, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x316fe: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31718; } /* 0x31702: ble 0x31718 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1718> */
    goto L31714; /* 0x31704: b 0x31714 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1714> */
L31706:
    s4 = (s4 - s17); /* 0x31706: vsub.f32 s4, s4, s17 */
    fn = s4 < s1; fz = s4 == s1; fv = (s4 != s4) || (s1 != s1); fc = s4 >= s1 || fv; /* 0x3170a: vcmpe.f32 s4, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3170e: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31718; } /* 0x31712: bhs 0x31718 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1718> */
L31714:
    s4 = s1; /* 0x31714: vmov.f32 s4, s1 */
L31718:
    *(float *)(r8 + (56)) = s4; /* 0x31718: vstr s4, [r8, #56] */
    r0 = *(uint8_t *)(r7 + (0)); /* 0x3171c: ldrb r0, [r7] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x3171e: cmp r0, #0x0 */
    if (z) { goto L3201a; } /* 0x31720: beq.w 0x3201a <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x201a> */
    r0 = (uintptr_t)data; /* 0x31724: ldr r0, [sp, #0x74] */
    fn = s0 < s7; fz = s0 == s7; fv = (s0 != s0) || (s7 != s7); fc = s0 >= s7 || fv; /* 0x31726: vcmp.f32 s0, s7 */
    r5 = r0 + ((r4 << 2)); /* 0x3172a: add.w r5, r0, r4, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3172e: vmrs APSR_nzcv, fpscr */
    s18 = *(float *)(r5 + (0)); /* 0x31732: vldr s18, [r5] */
    if (z) { goto L3178a; } /* 0x31736: beq 0x3178a <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x178a> */
    s10 = (s0 * s0); /* 0x31738: vmul.f32 s10, s0, s0 */
    r0 = (uintptr_t)((uint8_t *)state + 236); /* 0x3173c: ldr r0, [pc, #0x210] */
    r1 = r0 + (0xc); /* 0x3173e: add.w r1, r0, #0xc */
    s11 = (s10 * s20); /* 0x31742: vmul.f32 s11, s10, s20 */
    s8 = s10; /* 0x31746: vmov.f32 s8, s10 */
    s7 = s10; /* 0x3174a: vmov.f32 s7, s10 */
    s8 = s8 - (s0 * s23); /* 0x3174e: vmls.f32 s8, s0, s23 */
    s9 = s10; /* 0x31752: vmov.f32 s9, s10 */
    s7 = s7 - (s0 * s21); /* 0x31756: vmls.f32 s7, s0, s21 */
    s11 = s11 + (s0 * s19); /* 0x3175a: vmla.f32 s11, s0, s19 */
    s9 = s9 - (s0 * s26); /* 0x3175e: vmls.f32 s9, s0, s26 */
    s10 = s10 - (s0 * s22); /* 0x31762: vmls.f32 s10, s0, s22 */
    s0 = (s8 - s24); /* 0x31766: vsub.f32 s0, s8, s24 */
    *(float *)(r0 + (0)) = s7; /* 0x3176a: vstr s7, [r0] */
    *(float *)(r0 + (4)) = s11; /* 0x3176e: vstr s11, [r0, #4] */
    s7 = (s11 - s25); /* 0x31772: vsub.f32 s7, s11, s25 */
    s8 = (s9 + s27); /* 0x31776: vadd.f32 s8, s9, s27 */
    *(float *)(r0 + (8)) = s10; /* 0x3177a: vstr s10, [r0, #8] */
    *(float *)(r1 + (0)) = s0; /* 0x3177e: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s7; /* 0x31782: vstr s7, [r1, #4] */
    *(float *)(r1 + (8)) = s8; /* 0x31786: vstr s8, [r1, #8] */
L3178a:
    fn = s4 < s1; fz = s4 == s1; fv = (s4 != s4) || (s1 != s1); fc = s4 >= s1 || fv; /* 0x3178a: vcmp.f32 s4, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3178e: vmrs APSR_nzcv, fpscr */
    if (z) { fn = s5 < s2; fz = s5 == s2; fv = (s5 != s5) || (s2 != s2); fc = s5 >= s2 || fv; } /* 0x31794: vcmpeq.f32 s5, s2 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x31798: vmrseq APSR_nzcv, fpscr */
    if (z) { fn = s6 < s3; fz = s6 == s3; fv = (s6 != s6) || (s3 != s3); fc = s6 >= s3 || fv; } /* 0x3179c: vcmpeq.f32 s6, s3 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x317a0: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L317aa; } /* 0x317a4: beq 0x317aa <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x17aa> */
    update_tone(); /* 0x317a6: bl 0x32034 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x2034> */
L317aa:
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x317aa: ldr r0, [pc, #0x180] */
    s1 = *(float *)(r0 + (24)); /* 0x317ac: vldr s1, [r0, #24] */
    s0 = *(float *)(r0 + (20)); /* 0x317b0: vldr s0, [r0, #20] */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x317b4: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x317b8: vmrs APSR_nzcv, fpscr */
    if (z) { goto L317c6; } /* 0x317bc: beq 0x317c6 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x17c6> */
    *(float *)(r0 + (24)) = s0; /* 0x317be: vstr s0, [r0, #24] */
    update_presence(); /* 0x317c2: bl 0x323a8 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x23a8> */
L317c6:
    r0 = (uintptr_t)((uint8_t *)state + 176); /* 0x317c6: ldr r0, [pc, #0x18c] */
    r9 = (uintptr_t)((uint8_t *)state + 92); /* 0x317c8: ldr.w r9, [pc, #0x18c] */
    r8 = r0 + (0x84); /* 0x317cc: add.w r8, r0, #0x84 */
    *(float *)(r0 + (0)) = s18; /* 0x317d0: vstr s18, [r0] */
    r1 = r0 + (0x6c); /* 0x317d4: add.w r1, r0, #0x6c */
    flags_add(r0, 0x90, &n, &z, &c, &v); r0 = r0 + (0x90); /* 0x317d8: adds r0, #0x90 */
    lr = r0 - (0x9c); /* 0x317da: sub.w lr, r0, #0x9c */
    r11 = r0 - (0x18); /* 0x317de: sub.w r11, r0, #0x18 */
    s0 = *(float *)(lr + (0)); /* 0x317e2: vldr s0, [lr] */
    s7 = *(float *)(lr + (4)); /* 0x317e6: vldr s7, [lr, #4] */
    lr = r0 - (0x90); /* 0x317ea: sub.w lr, r0, #0x90 */
    s1 = (s18 * s0); /* 0x317ee: vmul.f32 s1, s18, s0 */
    s0 = *(float *)(lr + (8)); /* 0x317f2: vldr s0, [lr, #8] */
    lr = r0 - (0x9c); /* 0x317f6: sub.w lr, r0, #0x9c */
    r2 = r0 + (0x24); /* 0x317fa: add.w r2, r0, #0x24 */
    s6 = *(float *)(lr + (8)); /* 0x317fe: vldr s6, [lr, #8] */
    lr = r9 - (0x20); /* 0x31802: sub.w lr, r9, #0x20 */
    r10 = r0 + (0xc); /* 0x31806: add.w r10, r0, #0xc */
    s3 = *(float *)(lr + (0)); /* 0x3180a: vldr s3, [lr] */
    lr = r0 - (0x84); /* 0x3180e: sub.w lr, r0, #0x84 */
    r3 = r0 + (0x30); /* 0x31812: add.w r3, r0, #0x30 */
    s4 = *(float *)(lr + (8)); /* 0x31816: vldr s4, [lr, #8] */
    lr = r9 - (0x20); /* 0x3181a: sub.w lr, r9, #0x20 */
    r12 = r0 + (0x18); /* 0x3181e: add.w r12, r0, #0x18 */
    s5 = *(float *)(lr + (4)); /* 0x31822: vldr s5, [lr, #4] */
    lr = r0 - (0x90); /* 0x31826: sub.w lr, r0, #0x90 */
    s2 = *(float *)(lr + (4)); /* 0x3182a: vldr s2, [lr, #4] */
    lr = r0 - (0x84); /* 0x3182e: sub.w lr, r0, #0x84 */
    s1 = s1 + (s2 * s7); /* 0x31832: vmla.f32 s1, s2, s7 */
    s1 = s1 + (s0 * s6); /* 0x31836: vmla.f32 s1, s0, s6 */
    s0 = *(float *)(lr + (4)); /* 0x3183a: vldr s0, [lr, #4] */
    s1 = s1 - (s0 * s3); /* 0x3183e: vmls.f32 s1, s0, s3 */
    s1 = s1 - (s4 * s5); /* 0x31842: vmls.f32 s1, s4, s5 */
    *(float *)(lr + (0)) = s1; /* 0x31846: vstr s1, [lr] */
    lr = r0 - (0x90); /* 0x3184a: sub.w lr, r0, #0x90 */
    *(float *)(lr + (8)) = s2; /* 0x3184e: vstr s2, [lr, #8] */
    *(float *)(lr + (4)) = s18; /* 0x31852: vstr s18, [lr, #4] */
    lr = r0 - (0x84); /* 0x31856: sub.w lr, r0, #0x84 */
    *(float *)(lr + (8)) = s0; /* 0x3185a: vstr s0, [lr, #8] */
    *(float *)(lr + (4)) = s1; /* 0x3185e: vstr s1, [lr, #4] */
    lr = r0 - (0x6c); /* 0x31862: sub.w lr, r0, #0x6c */
    *(float *)(lr + (0)) = s1; /* 0x31866: vstr s1, [lr] */
    lr = r0 - (0x78); /* 0x3186a: sub.w lr, r0, #0x78 */
    s0 = *(float *)(lr + (0)); /* 0x3186e: vldr s0, [lr] */
    s8 = *(float *)(lr + (4)); /* 0x31872: vldr s8, [lr, #4] */
    lr = r0 - (0x6c); /* 0x31876: sub.w lr, r0, #0x6c */
    s0 = (s1 * s0); /* 0x3187a: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(lr + (8)); /* 0x3187e: vldr s3, [lr, #8] */
    lr = r0 - (0x78); /* 0x31882: sub.w lr, r0, #0x78 */
    s7 = *(float *)(lr + (8)); /* 0x31886: vldr s7, [lr, #8] */
    lr = r9 - (0x18); /* 0x3188a: sub.w lr, r9, #0x18 */
    s6 = *(float *)(lr + (0)); /* 0x3188e: vldr s6, [lr] */
    lr = r0 - (0x60); /* 0x31892: sub.w lr, r0, #0x60 */
    s4 = *(float *)(lr + (8)); /* 0x31896: vldr s4, [lr, #8] */
    lr = r9 - (0x18); /* 0x3189a: sub.w lr, r9, #0x18 */
    s5 = *(float *)(lr + (4)); /* 0x3189e: vldr s5, [lr, #4] */
    lr = r0 - (0x6c); /* 0x318a2: sub.w lr, r0, #0x6c */
    s2 = *(float *)(lr + (4)); /* 0x318a6: vldr s2, [lr, #4] */
    lr = r0 - (0x60); /* 0x318aa: sub.w lr, r0, #0x60 */
    s0 = s0 + (s2 * s8); /* 0x318ae: vmla.f32 s0, s2, s8 */
    s0 = s0 + (s3 * s7); /* 0x318b2: vmla.f32 s0, s3, s7 */
    s3 = *(float *)(lr + (4)); /* 0x318b6: vldr s3, [lr, #4] */
    s0 = s0 - (s3 * s6); /* 0x318ba: vmls.f32 s0, s3, s6 */
    s0 = s0 - (s4 * s5); /* 0x318be: vmls.f32 s0, s4, s5 */
    *(float *)(lr + (0)) = s0; /* 0x318c2: vstr s0, [lr] */
    lr = r0 - (0x6c); /* 0x318c6: sub.w lr, r0, #0x6c */
    *(float *)(lr + (8)) = s2; /* 0x318ca: vstr s2, [lr, #8] */
    *(float *)(lr + (4)) = s1; /* 0x318ce: vstr s1, [lr, #4] */
    lr = r0 - (0x60); /* 0x318d2: sub.w lr, r0, #0x60 */
    *(float *)(lr + (8)) = s3; /* 0x318d6: vstr s3, [lr, #8] */
    *(float *)(lr + (4)) = s0; /* 0x318da: vstr s0, [lr, #4] */
    lr = r0 - (0x3c); /* 0x318de: sub.w lr, r0, #0x3c */
    *(float *)(lr + (0)) = s0; /* 0x318e2: vstr s0, [lr] */
    lr = r0 - (0x54); /* 0x318e6: sub.w lr, r0, #0x54 */
    s1 = *(float *)(lr + (0)); /* 0x318ea: vldr s1, [lr] */
    s5 = *(float *)(lr + (4)); /* 0x318ee: vldr s5, [lr, #4] */
    lr = r0 - (0x3c); /* 0x318f2: sub.w lr, r0, #0x3c */
    s2 = (s0 * s1); /* 0x318f6: vmul.f32 s2, s0, s1 */
    s4 = *(float *)(lr + (8)); /* 0x318fa: vldr s4, [lr, #8] */
    lr = r0 - (0x54); /* 0x318fe: sub.w lr, r0, #0x54 */
    s6 = *(float *)(lr + (8)); /* 0x31902: vldr s6, [lr, #8] */
    lr = r0 - (0x48); /* 0x31906: sub.w lr, r0, #0x48 */
    s1 = *(float *)(lr + (4)); /* 0x3190a: vldr s1, [lr, #4] */
    lr = r0 - (0x30); /* 0x3190e: sub.w lr, r0, #0x30 */
    s8 = *(float *)(lr + (8)); /* 0x31912: vldr s8, [lr, #8] */
    lr = r0 - (0x48); /* 0x31916: sub.w lr, r0, #0x48 */
    goto L3195c; /* 0x3191a: b 0x3195c <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x195c> */
L3195c:
    s9 = *(float *)(lr + (8)); /* 0x3195c: vldr s9, [lr, #8] */
    s7 = *(float *)(lr + (0)); /* 0x31960: vldr s7, [lr] */
    lr = r0 - (0x3c); /* 0x31964: sub.w lr, r0, #0x3c */
    s3 = *(float *)(lr + (4)); /* 0x31968: vldr s3, [lr, #4] */
    lr = r0 - (0x30); /* 0x3196c: sub.w lr, r0, #0x30 */
    s2 = s2 + (s3 * s5); /* 0x31970: vmla.f32 s2, s3, s5 */
    s2 = s2 + (s4 * s6); /* 0x31974: vmla.f32 s2, s4, s6 */
    s4 = *(float *)(lr + (4)); /* 0x31978: vldr s4, [lr, #4] */
    s2 = s2 - (s4 * s1); /* 0x3197c: vmls.f32 s2, s4, s1 */
    s2 = s2 - (s8 * s9); /* 0x31980: vmls.f32 s2, s8, s9 */
    s1 = (s2 / s7); /* 0x31984: vdiv.f32 s1, s2, s7 */
    *(float *)(lr + (0)) = s1; /* 0x31988: vstr s1, [lr] */
    lr = r0 - (0x3c); /* 0x3198c: sub.w lr, r0, #0x3c */
    *(float *)(lr + (8)) = s3; /* 0x31990: vstr s3, [lr, #8] */
    *(float *)(lr + (4)) = s0; /* 0x31994: vstr s0, [lr, #4] */
    lr = r0 - (0x30); /* 0x31998: sub.w lr, r0, #0x30 */
    *(float *)(lr + (8)) = s4; /* 0x3199c: vstr s4, [lr, #8] */
    *(float *)(lr + (4)) = s1; /* 0x319a0: vstr s1, [lr, #4] */
    lr = r9 - (0x8); /* 0x319a4: sub.w lr, r9, #0x8 */
    *(float *)(lr + (0)) = s1; /* 0x319a8: vstr s1, [lr] */
    lr = r9 - (0x10); /* 0x319ac: sub.w lr, r9, #0x10 */
    s0 = *(float *)(lr + (0)); /* 0x319b0: vldr s0, [lr] */
    s3 = *(float *)(lr + (4)); /* 0x319b4: vldr s3, [lr, #4] */
    lr = r9 - (0x8); /* 0x319b8: sub.w lr, r9, #0x8 */
    s0 = (s1 * s0); /* 0x319bc: vmul.f32 s0, s1, s0 */
    s2 = *(float *)(lr + (4)); /* 0x319c0: vldr s2, [lr, #4] */
    lr = r9 - (0x5c); /* 0x319c4: sub.w lr, r9, #0x5c */
    s0 = s0 + (s2 * s3); /* 0x319c8: vmla.f32 s0, s2, s3 */
    s2 = *(float *)(r9 + (4)); /* 0x319cc: vldr s2, [r9, #4] */
    s3 = *(float *)(lr + (0)); /* 0x319d0: vldr s3, [lr] */
    lr = r9 - (0x8); /* 0x319d4: sub.w lr, r9, #0x8 */
    s0 = s0 - (s2 * s3); /* 0x319d8: vmls.f32 s0, s2, s3 */
    *(float *)(r9 + (0)) = s0; /* 0x319dc: vstr s0, [r9] */
    *(float *)(lr + (4)) = s1; /* 0x319e0: vstr s1, [lr, #4] */
    *(float *)(r9 + (4)) = s0; /* 0x319e4: vstr s0, [r9, #4] */
    *(float *)(r8 + (0)) = s0; /* 0x319e8: vstr s0, [r8] */
    s2 = *(float *)(r1 + (0)); /* 0x319ec: vldr s2, [r1] */
    s10 = *(float *)(r1 + (4)); /* 0x319f0: vldr s10, [r1, #4] */
    s4 = *(float *)(r8 + (4)); /* 0x319f4: vldr s4, [r8, #4] */
    s2 = (s0 * s2); /* 0x319f8: vmul.f32 s2, s0, s2 */
    s9 = *(float *)(r1 + (8)); /* 0x319fc: vldr s9, [r1, #8] */
    s8 = *(float *)(r8 + (8)); /* 0x31a00: vldr s8, [r8, #8] */
    s7 = *(float *)(r11 + (4)); /* 0x31a04: vldr s7, [r11, #4] */
    s2 = s2 + (s4 * s10); /* 0x31a08: vmla.f32 s2, s4, s10 */
    s3 = *(float *)(r0 + (4)); /* 0x31a0c: vldr s3, [r0, #4] */
    s1 = *(float *)(r0 + (8)); /* 0x31a10: vldr s1, [r0, #8] */
    s6 = *(float *)(r11 + (8)); /* 0x31a14: vldr s6, [r11, #8] */
    s5 = *(float *)(r11 + (0)); /* 0x31a18: vldr s5, [r11] */
    s2 = s2 + (s8 * s9); /* 0x31a1c: vmla.f32 s2, s8, s9 */
    s2 = s2 - (s3 * s7); /* 0x31a20: vmls.f32 s2, s3, s7 */
    s2 = s2 - (s1 * s6); /* 0x31a24: vmls.f32 s2, s1, s6 */
    s1 = (s2 / s5); /* 0x31a28: vdiv.f32 s1, s2, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31a2c: vstr s1, [r0] */
    *(float *)(r8 + (8)) = s4; /* 0x31a30: vstr s4, [r8, #8] */
    *(float *)(r8 + (4)) = s0; /* 0x31a34: vstr s0, [r8, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x31a38: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31a3c: vstr s1, [r0, #4] */
    *(float *)(r2 + (0)) = s1; /* 0x31a40: vstr s1, [r2] */
    s0 = *(float *)(r10 + (0)); /* 0x31a44: vldr s0, [r10] */
    s10 = *(float *)(r10 + (4)); /* 0x31a48: vldr s10, [r10, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x31a4c: vldr s3, [r2, #4] */
    s0 = (s1 * s0); /* 0x31a50: vmul.f32 s0, s1, s0 */
    s9 = *(float *)(r10 + (8)); /* 0x31a54: vldr s9, [r10, #8] */
    s8 = *(float *)(r2 + (8)); /* 0x31a58: vldr s8, [r2, #8] */
    s7 = *(float *)(r12 + (4)); /* 0x31a5c: vldr s7, [r12, #4] */
    s0 = s0 + (s3 * s10); /* 0x31a60: vmla.f32 s0, s3, s10 */
    s2 = *(float *)(r3 + (4)); /* 0x31a64: vldr s2, [r3, #4] */
    s5 = *(float *)(r3 + (8)); /* 0x31a68: vldr s5, [r3, #8] */
    s6 = *(float *)(r12 + (8)); /* 0x31a6c: vldr s6, [r12, #8] */
    s4 = *(float *)(r12 + (0)); /* 0x31a70: vldr s4, [r12] */
    s0 = s0 + (s8 * s9); /* 0x31a74: vmla.f32 s0, s8, s9 */
    s0 = s0 - (s2 * s7); /* 0x31a78: vmls.f32 s0, s2, s7 */
    s0 = s0 - (s5 * s6); /* 0x31a7c: vmls.f32 s0, s5, s6 */
    s28 = (s0 / s4); /* 0x31a80: vdiv.f32 s28, s0, s4 */
    *(float *)(r3 + (0)) = s28; /* 0x31a84: vstr s28, [r3] */
    *(float *)(r2 + (8)) = s3; /* 0x31a88: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x31a8c: vstr s1, [r2, #4] */
    *(float *)(r3 + (8)) = s2; /* 0x31a90: vstr s2, [r3, #8] */
    r0 = r9 - (0x5c); /* 0x31a94: sub.w r0, r9, #0x5c */
    *(float *)(r3 + (4)) = s28; /* 0x31a98: vstr s28, [r3, #4] */
    *(float *)(r0 + (4)) = s28; /* 0x31a9c: vstr s28, [r0, #4] */
    s0 = *(float *)(r0 + (8)); /* 0x31aa0: vldr s0, [r0, #8] */
    s29 = 3.000000e+00f; /* 0x31aa4: vmov.f32 s29, #3.000000e+00 */
    s2 = 0x1.3333340000000p-1f; /* 0x31aa8: vldr s2, [pc, #1016] */
    s4 = -0x1.3333340000000p-1f; /* 0x31aac: vldr s4, [pc, #1016] */
    r3 = 0x3f19999au; /* 0x31ab0: ldr r3, [pc, #0x3f8] */
    r0 = 0x0; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x31ab2: movs r0, #0x0 */
    r9 = 0xbf19999au; /* 0x31ab4: ldr.w r9, [pc, #0x3f8] */
    r12 = sp + (0x28); /* 0x31ab8: add.w r12, sp, #0x28 */
    s6 = -2.000000e+01f; /* 0x31abc: vmov.f32 s6, #-2.000000e+01 */
    r8 = sp + (0x8); /* 0x31ac0: add.w r8, sp, #0x8 */
    s5 = 0x1.0000000000000p-10f; /* 0x31ac4: vldr s5, [pc, #1004] */
    s8 = (s28 - s0); /* 0x31ac8: vsub.f32 s8, s28, s0 */
    s9 = s0; /* 0x31acc: vmov.f32 s9, s0 */
    *(float *)(sp + (40)) = s0; /* 0x31ad0: vstr s0, [sp, #40] */
    s3 = 1.000000e+00f; /* 0x31ad4: vmov.f32 s3, #1.000000e+00 */
    s1 = (s8 / s29); /* 0x31ad8: vdiv.f32 s1, s8, s29 */
    s8 = s0; /* 0x31adc: vmov.f32 s8, s0 */
    s7 = -2.400000e+01f; /* 0x31ae0: vmov.f32 s7, #-2.400000e+01 */
    s8 = s8 + (s1 * s19); /* 0x31ae4: vmla.f32 s8, s1, s19 */
    s9 = s9 + (s1 * s29); /* 0x31ae8: vmla.f32 s9, s1, s29 */
    s0 = (s0 + s1); /* 0x31aec: vadd.f32 s0, s0, s1 */
    *(float *)(sp + (44)) = s0; /* 0x31af0: vstr s0, [sp, #44] */
    *(float *)(sp + (48)) = s8; /* 0x31af4: vstr s8, [sp, #48] */
    *(float *)(sp + (52)) = s9; /* 0x31af8: vstr s9, [sp, #52] */
L31afc:
    r1 = r12 + ((r0 << 2)); /* 0x31afc: add.w r1, r12, r0, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x31b00: vldr s0, [r1] */
    r2 = to_bits(s0); /* 0x31b04: vmov r2, s0 */
    fn = s16 < s0; fz = s16 == s0; fv = (s16 != s16) || (s0 != s0); fc = s16 >= s0 || fv; /* 0x31b08: vcmpe.f32 s16, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31b0c: vmrs APSR_nzcv, fpscr */
    s1 = -s0; /* 0x31b10: vneg.f32 s1, s0 */
    s1 = (!z && n == v) ? s1 : s0; /* 0x31b14: vselgt.f32 s1, s1, s0 */
    flags_sub(r2, r3, &n, &z, &c, &v); /* 0x31b18: cmp r2, r3 */
    if (n == v) { r1 = r8 + ((r0 << 2)); } /* 0x31b1c: addge.w r1, r8, r0, lsl #2 */
    if (n == v) { *(float *)(r1 + (0)) = s2; } /* 0x31b20: vstrge s2, [r1] */
    if (n == v) { goto L31bc4; } /* 0x31b24: bge 0x31bc4 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1bc4> */
    r1 = to_bits(s0); /* 0x31b26: vmov r1, s0 */
    flags_sub(r1, r9, &n, &z, &c, &v); /* 0x31b2a: cmp r1, r9 */
    if (c) { r1 = r8 + ((r0 << 2)); } /* 0x31b2e: addhs.w r1, r8, r0, lsl #2 */
    if (c) { *(float *)(r1 + (0)) = s4; } /* 0x31b32: vstrhs s4, [r1] */
    if (c) { goto L31bc4; } /* 0x31b36: bhs 0x31bc4 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1bc4> */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x31b38: vcmpe.f32 s0, #0 */
    r1 = r8 + ((r0 << 2)); /* 0x31b3c: add.w r1, r8, r0, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31b40: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31b84; } /* 0x31b44: ble 0x31b84 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1b84> */
    s0 = (s1 * s6); /* 0x31b46: vmul.f32 s0, s1, s6 */
    s1 = s3; /* 0x31b4a: vmov.f32 s1, s3 */
    s1 = s1 + (s0 * s5); /* 0x31b4e: vmla.f32 s1, s0, s5 */
    s0 = (s1 * s1); /* 0x31b52: vmul.f32 s0, s1, s1 */
    s0 = (s0 * s0); /* 0x31b56: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b5a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b5e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b62: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b66: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b6a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b6e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b72: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b76: vmul.f32 s0, s0, s0 */
    s0 = (s3 - s0); /* 0x31b7a: vsub.f32 s0, s3, s0 */
    s0 = (s0 * s2); /* 0x31b7e: vmul.f32 s0, s0, s2 */
    goto L31bc0; /* 0x31b82: b 0x31bc0 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1bc0> */
L31b84:
    s0 = (s1 * s7); /* 0x31b84: vmul.f32 s0, s1, s7 */
    s8 = s3; /* 0x31b88: vmov.f32 s8, s3 */
    s8 = s8 + (s0 * s5); /* 0x31b8c: vmla.f32 s8, s0, s5 */
    s0 = (s8 * s8); /* 0x31b90: vmul.f32 s0, s8, s8 */
    s0 = (s0 * s0); /* 0x31b94: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b98: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b9c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31ba0: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31ba4: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31ba8: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31bac: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31bb0: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31bb4: vmul.f32 s0, s0, s0 */
    s0 = (s3 - s0); /* 0x31bb8: vsub.f32 s0, s3, s0 */
    s0 = (s0 * s4); /* 0x31bbc: vmul.f32 s0, s0, s4 */
L31bc0:
    *(float *)(r1 + (0)) = s0; /* 0x31bc0: vstr s0, [r1] */
L31bc4:
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x31bc4: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x31bc6: cmp r0, #0x4 */
    if (n != v) { goto L31afc; } /* 0x31bc8: blt 0x31afc <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1afc> */
    r1 = (uintptr_t)((uint8_t *)state + 732); /* 0x31bca: ldr r1, [pc, #0x2ec] */
    r2 = 0x90; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x31bcc: movs r2, #0x90 */
    s18 = s16; /* 0x31bce: vmov.f32 s18, s16 */
    r8 = r1; /* 0x31bd2: mov r8, r1 */
    r0 = r8 + (0x10); /* 0x31bd4: add.w r0, r8, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x31bd8: bl 0x300b2 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0xb2> */
    s0 = *(float *)(sp + (8)); /* 0x31bdc: vldr s0, [sp, #8] */
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 2052); /* 0x31be0: ldr r2, [pc, #0x2d8] */
    r0 = 0x27; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x31be2: movs r0, #0x27 */
    *(float *)(r8 + (12)) = s0; /* 0x31be4: vstr s0, [r8, #12] */
    s0 = *(float *)(sp + (12)); /* 0x31be8: vldr s0, [sp, #12] */
    *(float *)(r8 + (8)) = s0; /* 0x31bec: vstr s0, [r8, #8] */
    s0 = *(float *)(sp + (16)); /* 0x31bf0: vldr s0, [sp, #16] */
    *(float *)(r8 + (4)) = s0; /* 0x31bf4: vstr s0, [r8, #4] */
    s0 = *(float *)(sp + (20)); /* 0x31bf8: vldr s0, [sp, #20] */
    *(float *)(r8 + (0)) = s0; /* 0x31bfc: vstr s0, [r8] */
L31c00:
    r1 = r2 + ((r0 << 2)); /* 0x31c00: add.w r1, r2, r0, lsl #2 */
    r3 = r8 + ((r0 << 2)); /* 0x31c04: add.w r3, r8, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x31c08: vldr s2, [r1] */
    s3 = *(float *)(r3 + (0)); /* 0x31c0c: vldr s3, [r3] */
    s0 = *(float *)(r1 + (-4)); /* 0x31c10: vldr s0, [r1, #-4] */
    s1 = *(float *)(r3 + (-4)); /* 0x31c14: vldr s1, [r3, #-4] */
    s18 = s18 + (s2 * s3); /* 0x31c18: vmla.f32 s18, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x31c1c: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x31c1e: cmp.w r0, #0xffffffff */
    s18 = s18 + (s0 * s1); /* 0x31c22: vmla.f32 s18, s0, s1 */
    if (!z && n == v) { goto L31c00; } /* 0x31c26: bgt 0x31c00 <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1c00> */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31c28: ldr r0, [pc, #0x294] */
    r2 = (uintptr_t)((uint8_t *)state + 412); /* 0x31c2a: ldr r2, [pc, #0x298] */
    *(float *)(r0 + (8)) = s28; /* 0x31c2c: vstr s28, [r0, #8] */
    r1 = r2 - (0x20); /* 0x31c30: sub.w r1, r2, #0x20 */
    *(float *)(r2 + (0)) = s18; /* 0x31c34: vstr s18, [r2] */
    s1 = *(float *)(r1 + (0)); /* 0x31c38: vldr s1, [r1] */
    s3 = *(float *)(r1 + (4)); /* 0x31c3c: vldr s3, [r1, #4] */
    s0 = *(float *)(r2 + (4)); /* 0x31c40: vldr s0, [r2, #4] */
    s2 = (s18 * s1); /* 0x31c44: vmul.f32 s2, s18, s1 */
    s1 = *(float *)(r1 + (8)); /* 0x31c48: vldr s1, [r1, #8] */
    s5 = *(float *)(r2 + (8)); /* 0x31c4c: vldr s5, [r2, #8] */
    s4 = *(float *)(r2 + (12)); /* 0x31c50: vldr s4, [r2, #12] */
    s2 = s2 + (s0 * s3); /* 0x31c54: vmla.f32 s2, s0, s3 */
    s3 = *(float *)(r1 + (12)); /* 0x31c58: vldr s3, [r1, #12] */
    r3 = r1 + (0x30); /* 0x31c5c: add.w r3, r1, #0x30 */
    flags_add(r1, 0x10, &n, &z, &c, &v); r1 = r1 + (0x10); /* 0x31c60: adds r1, #0x10 */
    s6 = *(float *)(r1 + (4)); /* 0x31c62: vldr s6, [r1, #4] */
    s2 = s2 + (s5 * s1); /* 0x31c66: vmla.f32 s2, s5, s1 */
    s1 = *(float *)(r3 + (4)); /* 0x31c6a: vldr s1, [r3, #4] */
    s7 = *(float *)(r1 + (12)); /* 0x31c6e: vldr s7, [r1, #12] */
    s8 = *(float *)(r1 + (0)); /* 0x31c72: vldr s8, [r1] */
    s2 = s2 + (s4 * s3); /* 0x31c76: vmla.f32 s2, s4, s3 */
    s3 = *(float *)(r1 + (8)); /* 0x31c7a: vldr s3, [r1, #8] */
    s4 = *(float *)(r3 + (8)); /* 0x31c7e: vldr s4, [r3, #8] */
    s2 = s2 - (s1 * s6); /* 0x31c82: vmls.f32 s2, s1, s6 */
    s6 = *(float *)(r3 + (12)); /* 0x31c86: vldr s6, [r3, #12] */
    s2 = s2 - (s4 * s3); /* 0x31c8a: vmls.f32 s2, s4, s3 */
    s2 = s2 - (s6 * s7); /* 0x31c8e: vmls.f32 s2, s6, s7 */
    s3 = (s2 / s8); /* 0x31c92: vdiv.f32 s3, s2, s8 */
    *(float *)(r3 + (0)) = s3; /* 0x31c96: vstr s3, [r3] */
    *(float *)(r2 + (12)) = s5; /* 0x31c9a: vstr s5, [r2, #12] */
    *(float *)(r2 + (8)) = s0; /* 0x31c9e: vstr s0, [r2, #8] */
    *(float *)(r2 + (4)) = s18; /* 0x31ca2: vstr s18, [r2, #4] */
    *(float *)(r3 + (12)) = s4; /* 0x31ca6: vstr s4, [r3, #12] */
    *(float *)(r3 + (8)) = s1; /* 0x31caa: vstr s1, [r3, #8] */
    *(float *)(r3 + (4)) = s3; /* 0x31cae: vstr s3, [r3, #4] */
    s0 = *(float *)(r0 + (32)); /* 0x31cb2: vldr s0, [r0, #32] */
    r0 = r1 + (0x3c); /* 0x31cb6: add.w r0, r1, #0x3c */
    s1 = (s3 * s0); /* 0x31cba: vmul.f32 s1, s3, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x31cbe: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31cc2: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x31cc4: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31cc8: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31ccc: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x31cce: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x31cd2: vldr s3, [r0, #4] */
    s5 = *(float *)(r0 + (8)); /* 0x31cd6: vldr s5, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31cda: subs r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x31cdc: vmla.f32 s0, s3, s2 */
    s6 = *(float *)(r0 + (8)); /* 0x31ce0: vldr s6, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 100); /* 0x31ce4: ldr r0, [pc, #0x1e0] */
    s4 = *(float *)(r0 + (0)); /* 0x31ce6: vldr s4, [r0] */
    s0 = s0 + (s5 * s6); /* 0x31cea: vmla.f32 s0, s5, s6 */
    r0 = r1 + (0x48); /* 0x31cee: add.w r0, r1, #0x48 */
    s2 = *(float *)(r0 + (4)); /* 0x31cf2: vldr s2, [r0, #4] */
    s5 = *(float *)(r0 + (8)); /* 0x31cf6: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 100); /* 0x31cfa: ldr r0, [pc, #0x1cc] */
    s0 = s0 - (s2 * s4); /* 0x31cfc: vmls.f32 s0, s2, s4 */
    s6 = *(float *)(r0 + (4)); /* 0x31d00: vldr s6, [r0, #4] */
    r0 = r1 + (0x48); /* 0x31d04: add.w r0, r1, #0x48 */
    s0 = s0 - (s5 * s6); /* 0x31d08: vmls.f32 s0, s5, s6 */
    *(float *)(r0 + (0)) = s0; /* 0x31d0c: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31d10: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31d12: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31d16: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31d1a: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31d1c: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31d20: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31d24: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x31d26: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31d2a: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x31d2c: vldr s1, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31d30: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31d34: adds r0, #0xc */
    s3 = *(float *)(r0 + (4)); /* 0x31d36: vldr s3, [r0, #4] */
    s1 = (s0 * s1); /* 0x31d3a: vmul.f32 s1, s0, s1 */
    s4 = *(float *)(r0 + (8)); /* 0x31d3e: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31d42: subs r0, #0xc */
    s1 = s1 + (s3 * s2); /* 0x31d44: vmla.f32 s1, s3, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x31d48: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 108); /* 0x31d4c: ldr r0, [pc, #0x17c] */
    s6 = *(float *)(r0 + (0)); /* 0x31d4e: vldr s6, [r0] */
    s1 = s1 + (s4 * s5); /* 0x31d52: vmla.f32 s1, s4, s5 */
    r0 = r1 + (0x6c); /* 0x31d56: add.w r0, r1, #0x6c */
    s2 = *(float *)(r0 + (4)); /* 0x31d5a: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31d5e: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 108); /* 0x31d62: ldr r0, [pc, #0x168] */
    s1 = s1 - (s2 * s6); /* 0x31d64: vmls.f32 s1, s2, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31d68: vldr s5, [r0, #4] */
    r0 = r1 + (0x6c); /* 0x31d6c: add.w r0, r1, #0x6c */
    s1 = s1 - (s4 * s5); /* 0x31d70: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31d74: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31d78: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31d7a: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31d7e: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31d82: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31d84: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31d88: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31d8c: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x31d8e: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31d92: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x31d94: vldr s0, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x31d98: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31d9c: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x31d9e: vmul.f32 s0, s1, s0 */
    s2 = *(float *)(r0 + (4)); /* 0x31da2: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31da6: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31daa: subs r0, #0xc */
    s0 = s0 + (s2 * s3); /* 0x31dac: vmla.f32 s0, s2, s3 */
    s5 = *(float *)(r0 + (8)); /* 0x31db0: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 116); /* 0x31db4: ldr r0, [pc, #0x118] */
    s6 = *(float *)(r0 + (0)); /* 0x31db6: vldr s6, [r0] */
    s0 = s0 + (s4 * s5); /* 0x31dba: vmla.f32 s0, s4, s5 */
    r0 = r1 + (0x90); /* 0x31dbe: add.w r0, r1, #0x90 */
    s3 = *(float *)(r0 + (4)); /* 0x31dc2: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31dc6: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 116); /* 0x31dca: ldr r0, [pc, #0x104] */
    s0 = s0 - (s3 * s6); /* 0x31dcc: vmls.f32 s0, s3, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31dd0: vldr s5, [r0, #4] */
    r0 = r1 + (0x90); /* 0x31dd4: add.w r0, r1, #0x90 */
    s0 = s0 - (s4 * s5); /* 0x31dd8: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x31ddc: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31de0: subs r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31de2: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31de6: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31dea: adds r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31dec: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31df0: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31df4: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x31df6: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31dfa: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x31dfc: vldr s1, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31e00: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31e04: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x31e06: vmul.f32 s1, s0, s1 */
    s3 = *(float *)(r0 + (4)); /* 0x31e0a: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31e0e: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31e12: subs r0, #0xc */
    s1 = s1 + (s3 * s2); /* 0x31e14: vmla.f32 s1, s3, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x31e18: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 124); /* 0x31e1c: ldr r0, [pc, #0xb4] */
    s6 = *(float *)(r0 + (0)); /* 0x31e1e: vldr s6, [r0] */
    s1 = s1 + (s4 * s5); /* 0x31e22: vmla.f32 s1, s4, s5 */
    r0 = r1 + (0xb4); /* 0x31e26: add.w r0, r1, #0xb4 */
    s2 = *(float *)(r0 + (4)); /* 0x31e2a: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31e2e: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 124); /* 0x31e32: ldr r0, [pc, #0xa0] */
    s1 = s1 - (s2 * s6); /* 0x31e34: vmls.f32 s1, s2, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31e38: vldr s5, [r0, #4] */
    s1 = s1 - (s4 * s5); /* 0x31e3c: vmls.f32 s1, s4, s5 */
    r0 = r1 + (0xc0); /* 0x31e40: add.w r0, r1, #0xc0 */
    r1 = r0 - (0xc); /* 0x31e44: sub.w r1, r0, #0xc */
    *(float *)(r1 + (0)) = s1; /* 0x31e48: vstr s1, [r1] */
    r1 = r0 - (0x18); /* 0x31e4c: sub.w r1, r0, #0x18 */
    *(float *)(r1 + (8)) = s3; /* 0x31e50: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x31e54: vstr s0, [r1, #4] */
    r1 = r0 - (0xc); /* 0x31e58: sub.w r1, r0, #0xc */
    *(float *)(r1 + (8)) = s2; /* 0x31e5c: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31e60: vstr s1, [r1, #4] */
    r1 = r0 + (0xc); /* 0x31e64: add.w r1, r0, #0xc */
    *(float *)(r1 + (0)) = s1; /* 0x31e68: vstr s1, [r1] */
    s0 = *(float *)(r0 + (0)); /* 0x31e6c: vldr s0, [r0] */
    s3 = *(float *)(r1 + (4)); /* 0x31e70: vldr s3, [r1, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31e74: vldr s4, [r0, #8] */
    s2 = (s1 * s0); /* 0x31e78: vmul.f32 s2, s1, s0 */
    s0 = *(float *)(r0 + (4)); /* 0x31e7c: vldr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31e80: adds r0, #0xc */
    r1 = (uintptr_t)((uint8_t *)state + 132); /* 0x31e82: ldr r1, [pc, #0x54] */
    s2 = s2 + (s3 * s0); /* 0x31e84: vmla.f32 s2, s3, s0 */
    s0 = *(float *)(r0 + (8)); /* 0x31e88: vldr s0, [r0, #8] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31e8c: adds r0, #0xc */
    s5 = *(float *)(r0 + (8)); /* 0x31e8e: vldr s5, [r0, #8] */
    s2 = s2 + (s0 * s4); /* 0x31e92: vmla.f32 s2, s0, s4 */
    s4 = *(float *)(r1 + (0)); /* 0x31e96: vldr s4, [r1] */
    s0 = *(float *)(r0 + (4)); /* 0x31e9a: vldr s0, [r0, #4] */
    s2 = s2 - (s0 * s4); /* 0x31e9e: vmls.f32 s2, s0, s4 */
    goto L31edc; /* 0x31ea2: b 0x31edc <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x1edc> */
L31edc:
    s4 = *(float *)(r1 + (4)); /* 0x31edc: vldr s4, [r1, #4] */
    r1 = r0 - (0xc); /* 0x31ee0: sub.w r1, r0, #0xc */
    r2 = (uintptr_t)((uint8_t *)state + 140); /* 0x31ee4: ldr r2, [pc, #0x148] */
    s2 = s2 - (s5 * s4); /* 0x31ee6: vmls.f32 s2, s5, s4 */
    *(float *)(r0 + (0)) = s2; /* 0x31eea: vstr s2, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x31eee: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31ef2: vstr s1, [r1, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x31ef6: vstr s0, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31efa: vstr s2, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31efe: adds r0, #0x18 */
    r1 = r0 - (0xc); /* 0x31f00: sub.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s2; /* 0x31f04: vstr s2, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x31f08: vldr s0, [r1] */
    s3 = *(float *)(r0 + (4)); /* 0x31f0c: vldr s3, [r0, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x31f10: vldr s4, [r1, #8] */
    s1 = (s2 * s0); /* 0x31f14: vmul.f32 s1, s2, s0 */
    s0 = *(float *)(r1 + (4)); /* 0x31f18: vldr s0, [r1, #4] */
    r1 = r0 + (0xc); /* 0x31f1c: add.w r1, r0, #0xc */
    s5 = *(float *)(r2 + (4)); /* 0x31f20: vldr s5, [r2, #4] */
    s1 = s1 + (s3 * s0); /* 0x31f24: vmla.f32 s1, s3, s0 */
    s0 = *(float *)(r0 + (8)); /* 0x31f28: vldr s0, [r0, #8] */
    s1 = s1 + (s0 * s4); /* 0x31f2c: vmla.f32 s1, s0, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31f30: vldr s4, [r2] */
    s0 = *(float *)(r1 + (4)); /* 0x31f34: vldr s0, [r1, #4] */
    flags_add(r2, 0x8, &n, &z, &c, &v); r2 = r2 + (0x8); /* 0x31f38: adds r2, #0x8 */
    s1 = s1 - (s0 * s4); /* 0x31f3a: vmls.f32 s1, s0, s4 */
    s4 = *(float *)(r1 + (8)); /* 0x31f3e: vldr s4, [r1, #8] */
    s1 = s1 - (s4 * s5); /* 0x31f42: vmls.f32 s1, s4, s5 */
    *(float *)(r1 + (0)) = s1; /* 0x31f46: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x31f4a: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31f4e: vstr s2, [r0, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x31f52: vstr s0, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31f56: vstr s1, [r1, #4] */
    r1 = r0 + (0x24); /* 0x31f5a: add.w r1, r0, #0x24 */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31f5e: adds r0, #0x18 */
    *(float *)(r1 + (0)) = s1; /* 0x31f60: vstr s1, [r1] */
    s0 = *(float *)(r0 + (0)); /* 0x31f64: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31f68: vldr s2, [r0, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x31f6c: vldr s3, [r1, #4] */
    s0 = (s1 * s0); /* 0x31f70: vmul.f32 s0, s1, s0 */
    s4 = *(float *)(r0 + (8)); /* 0x31f74: vldr s4, [r0, #8] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31f78: adds r0, #0x18 */
    s5 = *(float *)(r2 + (4)); /* 0x31f7a: vldr s5, [r2, #4] */
    s0 = s0 + (s3 * s2); /* 0x31f7e: vmla.f32 s0, s3, s2 */
    s2 = *(float *)(r1 + (8)); /* 0x31f82: vldr s2, [r1, #8] */
    s0 = s0 + (s2 * s4); /* 0x31f86: vmla.f32 s0, s2, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31f8a: vldr s4, [r2] */
    s2 = *(float *)(r0 + (4)); /* 0x31f8e: vldr s2, [r0, #4] */
    s0 = s0 - (s2 * s4); /* 0x31f92: vmls.f32 s0, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x31f96: vldr s4, [r0, #8] */
    s0 = s0 - (s4 * s5); /* 0x31f9a: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x31f9e: vstr s0, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x31fa2: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31fa6: vstr s1, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x31faa: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31fae: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31fb2: adds r0, #0x18 */
    r1 = r0 - (0xc); /* 0x31fb4: sub.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s0; /* 0x31fb8: vstr s0, [r0] */
    s1 = *(float *)(r1 + (0)); /* 0x31fbc: vldr s1, [r1] */
    s2 = *(float *)(r1 + (4)); /* 0x31fc0: vldr s2, [r1, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x31fc4: vldr s3, [r0, #4] */
    s1 = (s0 * s1); /* 0x31fc8: vmul.f32 s1, s0, s1 */
    s4 = *(float *)(r1 + (8)); /* 0x31fcc: vldr s4, [r1, #8] */
    flags_add(r2, 0x8, &n, &z, &c, &v); r2 = r2 + (0x8); /* 0x31fd0: adds r2, #0x8 */
    r1 = r0 + (0xc); /* 0x31fd2: add.w r1, r0, #0xc */
    s1 = s1 + (s3 * s2); /* 0x31fd6: vmla.f32 s1, s3, s2 */
    s2 = *(float *)(r0 + (8)); /* 0x31fda: vldr s2, [r0, #8] */
    s5 = *(float *)(r2 + (4)); /* 0x31fde: vldr s5, [r2, #4] */
    s1 = s1 + (s2 * s4); /* 0x31fe2: vmla.f32 s1, s2, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31fe6: vldr s4, [r2] */
    s2 = *(float *)(r1 + (4)); /* 0x31fea: vldr s2, [r1, #4] */
    s1 = s1 - (s2 * s4); /* 0x31fee: vmls.f32 s1, s2, s4 */
    s4 = *(float *)(r1 + (8)); /* 0x31ff2: vldr s4, [r1, #8] */
    s1 = s1 - (s4 * s5); /* 0x31ff6: vmls.f32 s1, s4, s5 */
    *(float *)(r1 + (0)) = s1; /* 0x31ffa: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x31ffe: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x32002: vstr s0, [r0, #4] */
    s0 = (s1 * s29); /* 0x32006: vmul.f32 s0, s1, s29 */
    *(float *)(r1 + (8)) = s2; /* 0x3200a: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x3200e: vstr s1, [r1, #4] */
    *(float *)(r5 + (0)) = s0; /* 0x32012: vstr s0, [r5] */
    *(float *)(r5 + (4)) = s0; /* 0x32016: vstr s0, [r5, #4] */
L3201a:
    flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x3201a: adds r4, r4, #0x2 */
    flags_sub(r4, r6, &n, &z, &c, &v); /* 0x3201c: cmp r4, r6 */
    if (n != v) { goto L315ce; } /* 0x3201e: blt.w 0x315ce <_binary__workspace_AmperoMini_Effects_stock_AMP_46_BogerXTRedM_bin_start+0x15ce> */
    return; /* 0x3202a: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
