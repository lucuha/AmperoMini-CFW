/* C transcription of AMP/38_MesseIVLead1.bin. SHA-256: 5045549a387f8e80eb15b70ab053946b93c012148fb302f3e2b3ce7e671057f7. */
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

static float state[167];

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
    float s0 = 0, s1 = 0, s10 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x32156: ldr r0, [pc, #0x108] */
    s1 = 1.000000e+01f; /* 0x32158: vmov.f32 s1, #1.000000e+01 */
    s2 = 2.000000e+01f; /* 0x3215c: vmov.f32 s2, #2.000000e+01 */
    s0 = *(float *)(r0 + (20)); /* 0x32164: vldr s0, [r0, #20] */
    s16 = 0x0.0p+0f; /* 0x32168: vldr s16, [pc, #240] */
    s0 = (s0 * s1); /* 0x3216c: vmul.f32 s0, s0, s1 */
    s1 = (s0 / s2); /* 0x32170: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x32174: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x32178: bl 0x30418 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x418> */
    s17 = s0; /* 0x3217c: vmov.f32 s17, s0 */
    s1 = s16; /* 0x32180: vmov.f32 s1, s16 */
    s0 = 1.000000e+01f; /* 0x32184: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x32188: bl 0x30418 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x418> */
    s19 = 0x1.23ca620000000p-1f; /* 0x3218c: vldr s19, [pc, #212] */
    s16 = s0; /* 0x32190: vmov.f32 s16, s0 */
    s0 = s19; /* 0x32194: vmov.f32 s0, s19 */
    s0 = stock_lfo_tan(s0); /* 0x32198: bl 0x30c0c <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0xc0c> */
    s2 = s0; /* 0x3219c: vmov.f32 s2, s0 */
    s0 = s19; /* 0x321a0: vmov.f32 s0, s19 */
    s18 = s2; /* 0x321a4: vmov.f32 s18, s2 */
    s0 = stock_lfo_tan(s0); /* 0x321a8: bl 0x30c0c <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0xc0c> */
    s1 = 1.000000e+00f; /* 0x321ac: vmov.f32 s1, #1.000000e+00 */
    s2 = 2.000000e+00f; /* 0x321b0: vmov.f32 s2, #2.000000e+00 */
    s3 = (s1 / s16); /* 0x321b4: vdiv.f32 s3, s1, s16 */
    s7 = (s17 + s1); /* 0x321b8: vadd.f32 s7, s17, s1 */
    s5 = (s16 + s1); /* 0x321bc: vadd.f32 s5, s16, s1 */
    r0 = (uintptr_t)((uint8_t *)state + 292); /* 0x321c0: ldr r0, [pc, #0xa4] */
    r1 = (uintptr_t)((uint8_t *)state + 64); /* 0x321c2: ldr r1, [pc, #0xa8] */
    s4 = (s1 / s17); /* 0x321c4: vdiv.f32 s4, s1, s17 */
    s10 = (s3 + s1); /* 0x321c8: vadd.f32 s10, s3, s1 */
    s6 = (s2 / s7); /* 0x321cc: vdiv.f32 s6, s2, s7 */
    s3 = (s4 + s1); /* 0x321d0: vadd.f32 s3, s4, s1 */
    s4 = s1; /* 0x321d4: vmov.f32 s4, s1 */
    s8 = (s2 / s5); /* 0x321d8: vdiv.f32 s8, s2, s5 */
    s5 = s1; /* 0x321dc: vmov.f32 s5, s1 */
    s7 = (s2 / s3); /* 0x321e0: vdiv.f32 s7, s2, s3 */
    s3 = s1; /* 0x321e4: vmov.f32 s3, s1 */
    s3 = s3 + (s0 * s8); /* 0x321e8: vmla.f32 s3, s0, s8 */
    s4 = -s4 + (s0 * s8); /* 0x321ec: vnmls.f32 s4, s0, s8 */
    s9 = (s2 / s10); /* 0x321f0: vdiv.f32 s9, s2, s10 */
    s10 = (s18 + s6); /* 0x321f4: vadd.f32 s10, s18, s6 */
    s6 = (s18 - s6); /* 0x321f8: vsub.f32 s6, s18, s6 */
    s8 = (s18 + s7); /* 0x321fc: vadd.f32 s8, s18, s7 */
    s2 = (s18 - s7); /* 0x32200: vsub.f32 s2, s18, s7 */
    s7 = (s10 * s4); /* 0x32204: vmul.f32 s7, s10, s4 */
    s4 = (s6 * s4); /* 0x32208: vmul.f32 s4, s6, s4 */
    s7 = s7 + (s6 * s3); /* 0x3220c: vmla.f32 s7, s6, s3 */
    s5 = s5 + (s0 * s9); /* 0x32210: vmla.f32 s5, s0, s9 */
    s1 = -s1 + (s0 * s9); /* 0x32214: vnmls.f32 s1, s0, s9 */
    s0 = (s10 * s3); /* 0x32218: vmul.f32 s0, s10, s3 */
    s9 = (s8 * s5); /* 0x3221c: vmul.f32 s9, s8, s5 */
    s5 = (s2 * s5); /* 0x32220: vmul.f32 s5, s2, s5 */
    s3 = (s4 / s0); /* 0x32224: vdiv.f32 s3, s4, s0 */
    s9 = s9 + (s2 * s1); /* 0x32228: vmla.f32 s9, s2, s1 */
    s8 = (s8 * s1); /* 0x3222c: vmul.f32 s8, s8, s1 */
    s2 = (s5 / s0); /* 0x32230: vdiv.f32 s2, s5, s0 */
    s1 = (s8 / s0); /* 0x32234: vdiv.f32 s1, s8, s0 */
    s4 = (s9 / s0); /* 0x32238: vdiv.f32 s4, s9, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x3223c: vstr s1, [r0] */
    s5 = (s7 / s0); /* 0x32240: vdiv.f32 s5, s7, s0 */
    *(float *)(r0 + (4)) = s4; /* 0x32244: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x32248: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s5; /* 0x3224c: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x32250: vstr s3, [r1, #4] */
    return; /* 0x32258: pop {r4, pc} */
}

static void update_tone(void)
{
    uintptr_t r0 = 0, r1 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    _Alignas(8) float scratch[1];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31dca: ldr r0, [pc, #0x2b8] */
    s1 = 0x1.804f0c0000000p-1f; /* 0x31dcc: vldr s1, [pc, #696] */
    s8 = 0x1.2fa3ec0000000p+0f; /* 0x31dd0: vldr s8, [pc, #696] */
    s19 = 0x1.682e120000000p+1f; /* 0x31dd4: vldr s19, [pc, #696] */
    s25 = 0x1.82bbb80000000p-13f; /* 0x31dd8: vldr s25, [pc, #696] */
    s9 = 0x1.f9ae200000000p-13f; /* 0x31ddc: vldr s9, [pc, #696] */
    s14 = 0x1.82b76c0000000p-13f; /* 0x31de0: vldr s14, [pc, #696] */
    s20 = 0x1.f9a9e20000000p-13f; /* 0x31de4: vldr s20, [pc, #696] */
    s26 = 0x1.a13c260000000p-1f; /* 0x31de8: vldr s26, [pc, #696] */
    s10 = 0x1.b7a0a00000000p-12f; /* 0x31dec: vldr s10, [pc, #696] */
    s15 = 0x1.2ff07c0000000p-12f; /* 0x31df0: vldr s15, [pc, #696] */
    s21 = 0x1.b76b580000000p-12f; /* 0x31df4: vldr s21, [pc, #696] */
    s27 = 0x1.3025c60000000p-12f; /* 0x31df8: vldr s27, [pc, #696] */
    s11 = 0x1.5c2ffc0000000p-3f; /* 0x31dfc: vldr s11, [pc, #696] */
    s16 = 0x1.e14a1e0000000p-2f; /* 0x31e00: vldr s16, [pc, #696] */
    s22 = 0x1.b84e680000000p-2f; /* 0x31e04: vldr s22, [pc, #696] */
    s28 = 0x1.0a38900000000p-3f; /* 0x31e08: vldr s28, [pc, #696] */
    s12 = 0x1.2ece5e0000000p-2f; /* 0x31e0c: vldr s12, [pc, #696] */
    s17 = 0x1.974a920000000p-1f; /* 0x31e10: vldr s17, [pc, #696] */
    s23 = 0x1.6898d20000000p-1f; /* 0x31e14: vldr s23, [pc, #696] */
    s29 = 0x1.a2d5b80000000p-3f; /* 0x31e18: vldr s29, [pc, #696] */
    s3 = 0x1.d0b41c0000000p-16f; /* 0x31e1c: vldr s3, [pc, #696] */
    s5 = 0x1.f270e60000000p-17f; /* 0x31e20: vldr s5, [pc, #696] */
    s13 = 0x1.009e1a0000000p-2f; /* 0x31e24: vldr s13, [pc, #696] */
    s24 = 0x1.7fb0f40000000p-1f; /* 0x31e28: vldr s24, [pc, #696] */
    s30 = 0x1.fec3ce0000000p-3f; /* 0x31e2c: vldr s30, [pc, #696] */
    s7 = 0x1.9b75280000000p-2f; /* 0x31e30: vldr s7, [pc, #696] */
    s18 = 0x1.97b0f60000000p+1f; /* 0x31e34: vldr s18, [pc, #696] */
    s4 = 0x1.2977e60000000p-15f; /* 0x31e38: vldr s4, [pc, #696] */
    s6 = -0x1.bc9a500000000p-9f; /* 0x31e3c: vldr s6, [pc, #696] */
    s31 = *(float *)(r0 + (52)); /* 0x31e40: vldr s31, [r0, #52] */
    s0 = (s31 * s31); /* 0x31e44: vmul.f32 s0, s31, s31 */
    *(float *)(sp + (0)) = s0; /* 0x31e48: vstr s0, [sp] */
    s0 = *(float *)(r0 + (36)); /* 0x31e4c: vldr s0, [r0, #36] */
    s2 = (s0 * s1); /* 0x31e50: vmul.f32 s2, s0, s1 */
    s1 = *(float *)(sp + (0)); /* 0x31e54: vldr s1, [sp] */
    s8 = (s0 * s8); /* 0x31e58: vmul.f32 s8, s0, s8 */
    s11 = (s0 * s11); /* 0x31e5c: vmul.f32 s11, s0, s11 */
    s2 = (s2 * s1); /* 0x31e60: vmul.f32 s2, s2, s1 */
    s1 = *(float *)(r0 + (44)); /* 0x31e64: vldr s1, [r0, #44] */
    s12 = (s0 * s12); /* 0x31e68: vmul.f32 s12, s0, s12 */
    s17 = (s0 * s17); /* 0x31e6c: vmul.f32 s17, s0, s17 */
    s2 = s2 - (s1 * s14); /* 0x31e70: vmls.f32 s2, s1, s14 */
    s8 = s8 + (s1 * s9); /* 0x31e74: vmla.f32 s8, s1, s9 */
    s9 = (s0 * s19); /* 0x31e78: vmul.f32 s9, s0, s19 */
    s14 = (s0 * s16); /* 0x31e7c: vmul.f32 s14, s0, s16 */
    s16 = (s0 * s28); /* 0x31e80: vmul.f32 s16, s0, s28 */
    s19 = (s0 * s23); /* 0x31e84: vmul.f32 s19, s0, s23 */
    s2 = s2 - (s31 * s15); /* 0x31e88: vmls.f32 s2, s31, s15 */
    s8 = s8 + (s31 * s10); /* 0x31e8c: vmla.f32 s8, s31, s10 */
    s10 = (s1 * s25); /* 0x31e90: vmul.f32 s10, s1, s25 */
    s9 = s9 - (s1 * s20); /* 0x31e94: vmls.f32 s9, s1, s20 */
    s15 = (s0 * s22); /* 0x31e98: vmul.f32 s15, s0, s22 */
    s20 = (s0 * s29); /* 0x31e9c: vmul.f32 s20, s0, s29 */
    s10 = s10 - (s0 * s26); /* 0x31ea0: vmls.f32 s10, s0, s26 */
    s8 = s8 + (s11 * s1); /* 0x31ea4: vmla.f32 s8, s11, s1 */
    s2 = s2 - (s14 * s1); /* 0x31ea8: vmls.f32 s2, s14, s1 */
    s11 = (s0 * s13); /* 0x31eac: vmul.f32 s11, s0, s13 */
    s3 = (s1 * s3); /* 0x31eb0: vmul.f32 s3, s1, s3 */
    s5 = (s1 * s5); /* 0x31eb4: vmul.f32 s5, s1, s5 */
    s13 = (s0 * s24); /* 0x31eb8: vmul.f32 s13, s0, s24 */
    s14 = (s0 * s30); /* 0x31ebc: vmul.f32 s14, s0, s30 */
    s22 = (s0 * s7); /* 0x31ec0: vmul.f32 s22, s0, s7 */
    s7 = 0x1.17cd8e0000000p-8f; /* 0x31ec4: vldr s7, [pc, #564] */
    s23 = 0x1.bc9a500000000p-9f; /* 0x31ec8: vldr s23, [pc, #564] */
    s9 = s9 - (s31 * s21); /* 0x31ecc: vmls.f32 s9, s31, s21 */
    s10 = s10 + (s31 * s27); /* 0x31ed0: vmla.f32 s10, s31, s27 */
    s8 = s8 + (s12 * s31); /* 0x31ed4: vmla.f32 s8, s12, s31 */
    s2 = s2 - (s17 * s31); /* 0x31ed8: vmls.f32 s2, s17, s31 */
    s4 = (s1 * s4); /* 0x31edc: vmul.f32 s4, s1, s4 */
    s7 = (s0 * s7); /* 0x31ee0: vmul.f32 s7, s0, s7 */
    s6 = (s0 * s6); /* 0x31ee4: vmul.f32 s6, s0, s6 */
    s12 = (s22 * s1); /* 0x31ee8: vmul.f32 s12, s22, s1 */
    s17 = (s0 * s23); /* 0x31eec: vmul.f32 s17, s0, s23 */
    s22 = 0x1.d682960000000p-13f; /* 0x31ef0: vldr s22, [pc, #528] */
    s23 = 0x1.6a66c80000000p-13f; /* 0x31ef4: vldr s23, [pc, #528] */
    s21 = 0x1.741f4a0000000p-12f; /* 0x31ef8: vldr s21, [pc, #528] */
    s9 = s9 + (s15 * s1); /* 0x31efc: vmla.f32 s9, s15, s1 */
    s10 = s10 - (s16 * s1); /* 0x31f00: vmls.f32 s10, s16, s1 */
    s8 = s8 + (s3 * s31); /* 0x31f04: vmla.f32 s8, s3, s31 */
    s2 = s2 - (s5 * s31); /* 0x31f08: vmls.f32 s2, s5, s31 */
    s7 = s7 + (s1 * s22); /* 0x31f0c: vmla.f32 s7, s1, s22 */
    s16 = 0x1.3fe0cc0000000p-6f; /* 0x31f10: vldr s16, [pc, #508] */
    s15 = 0x1.738c740000000p-12f; /* 0x31f14: vldr s15, [pc, #508] */
    s24 = 0x1.95b2f60000000p-5f; /* 0x31f18: vldr s24, [pc, #508] */
    s9 = s9 + (s19 * s31); /* 0x31f1c: vmla.f32 s9, s19, s31 */
    s6 = s6 - (s1 * s23); /* 0x31f20: vmls.f32 s6, s1, s23 */
    s12 = s12 - (s1 * s22); /* 0x31f24: vmls.f32 s12, s1, s22 */
    s17 = s17 + (s1 * s23); /* 0x31f28: vmla.f32 s17, s1, s23 */
    s23 = 0x1.4b94ba0000000p-5f; /* 0x31f2c: vldr s23, [pc, #492] */
    s25 = 0x1.5748a60000000p-7f; /* 0x31f30: vldr s25, [pc, #492] */
    s22 = (s0 * s16); /* 0x31f34: vmul.f32 s22, s0, s16 */
    s24 = (s0 * s24); /* 0x31f38: vmul.f32 s24, s0, s24 */
    s16 = 0x1.741f500000000p-10f; /* 0x31f3c: vldr s16, [pc, #484] */
    s19 = 0x1.738c7a0000000p-10f; /* 0x31f40: vldr s19, [pc, #484] */
    s10 = s10 - (s20 * s31); /* 0x31f44: vmls.f32 s10, s20, s31 */
    s20 = *(float *)(sp + (0)); /* 0x31f48: vldr s20, [sp] */
    s2 = s2 - (s0 * s18); /* 0x31f4c: vmls.f32 s2, s0, s18 */
    s9 = s9 - (s3 * s31); /* 0x31f50: vmls.f32 s9, s3, s31 */
    s8 = s8 - (s11 * s20); /* 0x31f54: vmls.f32 s8, s11, s20 */
    s7 = s7 + (s31 * s16); /* 0x31f58: vmla.f32 s7, s31, s16 */
    s11 = (s0 * s23); /* 0x31f5c: vmul.f32 s11, s0, s23 */
    s18 = (s0 * s25); /* 0x31f60: vmul.f32 s18, s0, s25 */
    s3 = (s22 * s1); /* 0x31f64: vmul.f32 s3, s22, s1 */
    s20 = (s24 * s1); /* 0x31f68: vmul.f32 s20, s24, s1 */
    s22 = 0x1.43f6f80000000p-3f; /* 0x31f6c: vldr s22, [pc, #444] */
    s10 = s10 + (s5 * s31); /* 0x31f70: vmla.f32 s10, s5, s31 */
    s5 = *(float *)(sp + (0)); /* 0x31f74: vldr s5, [sp] */
    s6 = s6 - (s31 * s19); /* 0x31f78: vmls.f32 s6, s31, s19 */
    s12 = s12 - (s31 * s16); /* 0x31f7c: vmls.f32 s12, s31, s16 */
    s8 = s8 - (s4 * s5); /* 0x31f80: vmls.f32 s8, s4, s5 */
    s2 = s2 + (s4 * s5); /* 0x31f84: vmla.f32 s2, s4, s5 */
    s17 = s17 + (s31 * s19); /* 0x31f88: vmla.f32 s17, s31, s19 */
    s16 = (s11 * s1); /* 0x31f8c: vmul.f32 s16, s11, s1 */
    s18 = (s18 * s1); /* 0x31f90: vmul.f32 s18, s18, s1 */
    s25 = 0x1.c0b3ce0000000p-2f; /* 0x31f94: vldr s25, [pc, #408] */
    s24 = 0x1.f2f3580000000p-4f; /* 0x31f98: vldr s24, [pc, #408] */
    s11 = 0x1.99999a0000000p-6f; /* 0x31f9c: vldr s11, [pc, #408] */
    s19 = 0x1.3333340000000p-4f; /* 0x31fa0: vldr s19, [pc, #408] */
    s23 = (s0 * s22); /* 0x31fa4: vmul.f32 s23, s0, s22 */
    s5 = 0x1.17cd8e0000000p-8f; /* 0x31fa8: vldr s5, [pc, #336] */
    s26 = *(float *)(sp + (0)); /* 0x31fac: vldr s26, [sp] */
    s24 = (s0 * s24); /* 0x31fb0: vmul.f32 s24, s0, s24 */
    s22 = 3.000000e+00f; /* 0x31fb4: vmov.f32 s22, #3.000000e+00 */
    s9 = s9 - (s13 * s26); /* 0x31fb8: vmls.f32 s9, s13, s26 */
    s13 = (s0 * s25); /* 0x31fbc: vmul.f32 s13, s0, s25 */
    s25 = 0x1.b7a0a60000000p-10f; /* 0x31fc0: vldr s25, [pc, #380] */
    s10 = s10 + (s14 * s26); /* 0x31fc4: vmla.f32 s10, s14, s26 */
    s8 = s8 - (s26 * s21); /* 0x31fc8: vmls.f32 s8, s26, s21 */
    s2 = s2 + (s26 * s15); /* 0x31fcc: vmla.f32 s2, s26, s15 */
    s7 = s7 + (s23 * s1); /* 0x31fd0: vmla.f32 s7, s23, s1 */
    s6 = s6 - (s13 * s1); /* 0x31fd4: vmls.f32 s6, s13, s1 */
    s12 = s12 - (s0 * s5); /* 0x31fd8: vmls.f32 s12, s0, s5 */
    s17 = s17 - (s24 * s1); /* 0x31fdc: vmls.f32 s17, s24, s1 */
    s11 = (s0 * s11); /* 0x31fe0: vmul.f32 s11, s0, s11 */
    s14 = (s0 * s19); /* 0x31fe4: vmul.f32 s14, s0, s19 */
    s22 = (s0 * s22); /* 0x31fe8: vmul.f32 s22, s0, s22 */
    s5 = 0x1.2ff0800000000p-10f; /* 0x31fec: vldr s5, [pc, #340] */
    s13 = 0x1.b76b5e0000000p-10f; /* 0x31ff0: vldr s13, [pc, #340] */
    s19 = 0x1.3025c80000000p-10f; /* 0x31ff4: vldr s19, [pc, #340] */
    s9 = s9 + (s4 * s26); /* 0x31ff8: vmla.f32 s9, s4, s26 */
    s10 = s10 - (s4 * s26); /* 0x31ffc: vmls.f32 s10, s4, s26 */
    s8 = s8 + (s3 * s31); /* 0x32000: vmla.f32 s8, s3, s31 */
    s2 = s2 - (s20 * s31); /* 0x32004: vmls.f32 s2, s20, s31 */
    r0 = (uintptr_t)((uint8_t *)state + 228); /* 0x32008: ldr r0, [pc, #0x144] */
    s3 = (s11 * s1); /* 0x3200a: vmul.f32 s3, s11, s1 */
    s23 = s26; /* 0x3200e: vmov.f32 s23, s26 */
    r1 = r0 + (0x10); /* 0x32012: add.w r1, r0, #0x10 */
    s9 = s9 + (s23 * s21); /* 0x32016: vmla.f32 s9, s23, s21 */
    s10 = s10 - (s23 * s15); /* 0x3201a: vmls.f32 s10, s23, s15 */
    s1 = (s14 * s1); /* 0x3201e: vmul.f32 s1, s14, s1 */
    s7 = s7 + (s0 * s31); /* 0x32022: vmla.f32 s7, s0, s31 */
    s8 = s8 - (s3 * s23); /* 0x32026: vmls.f32 s8, s3, s23 */
    s6 = s6 - (s22 * s31); /* 0x3202a: vmls.f32 s6, s22, s31 */
    s9 = s9 + (s16 * s31); /* 0x3202e: vmla.f32 s9, s16, s31 */
    s10 = s10 - (s18 * s31); /* 0x32032: vmls.f32 s10, s18, s31 */
    s2 = s2 + (s1 * s23); /* 0x32036: vmla.f32 s2, s1, s23 */
    s12 = s12 + (s22 * s31); /* 0x3203a: vmla.f32 s12, s22, s31 */
    s17 = s17 - (s0 * s31); /* 0x3203e: vmls.f32 s17, s0, s31 */
    *(float *)(r0 + (0)) = s7; /* 0x32042: vstr s7, [r0] */
    s9 = s9 - (s1 * s23); /* 0x32046: vmls.f32 s9, s1, s23 */
    s10 = s10 + (s3 * s23); /* 0x3204a: vmla.f32 s10, s3, s23 */
    *(float *)(r0 + (4)) = s6; /* 0x3204e: vstr s6, [r0, #4] */
    s4 = (s8 + s25); /* 0x32052: vadd.f32 s4, s8, s25 */
    *(float *)(r0 + (8)) = s12; /* 0x32056: vstr s12, [r0, #8] */
    s2 = (s2 - s5); /* 0x3205a: vsub.f32 s2, s2, s5 */
    *(float *)(r0 + (12)) = s17; /* 0x3205e: vstr s17, [r0, #12] */
    s0 = (s9 - s13); /* 0x32062: vsub.f32 s0, s9, s13 */
    *(float *)(r1 + (0)) = s4; /* 0x32066: vstr s4, [r1] */
    s1 = (s10 + s19); /* 0x3206a: vadd.f32 s1, s10, s19 */
    *(float *)(r1 + (4)) = s2; /* 0x3206e: vstr s2, [r1, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x32072: vstr s0, [r1, #8] */
    *(float *)(r1 + (12)) = s1; /* 0x32076: vstr s1, [r1, #12] */
    return; /* 0x32080: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    uintptr_t r0 = (uintptr_t)knob, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30f2e: ldr r2, [pc, #0x3f8] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 2048); /* 0x30f30: ldr r3, [pc, #0x3fc] */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x30f36: ldrh r1, [r0] */
    r1 = r2 + ((r1 << 2)); /* 0x30f38: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x30f3c: ldr r2, [pc, #0x3ec] */
    s0 = *(float *)(r1 + (0)); /* 0x30f3e: vldr s0, [r1] */
    *(float *)(r2 + (12)) = s0; /* 0x30f42: vstr s0, [r2, #12] */
    r1 = *(uint16_t *)(r0 + (2)); /* 0x30f46: ldrh r1, [r0, #0x2] */
    s1 = *(float *)(r3 + (0)); /* 0x30f48: vldr s1, [r3] */
    s0 = from_bits(r1); /* 0x30f4c: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x30f50: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30f54: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (20)) = s0; /* 0x30f58: vstr s0, [r2, #20] */
    r1 = *(uint16_t *)(r0 + (4)); /* 0x30f5c: ldrh r1, [r0, #0x4] */
    s1 = *(float *)(r3 + (0)); /* 0x30f5e: vldr s1, [r3] */
    s0 = from_bits(r1); /* 0x30f62: vmov s0, r1 */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x30f66: ldr r3, [pc, #0x3cc] */
    s0 = (float)to_bits(s0); /* 0x30f68: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30f6c: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (28)) = s0; /* 0x30f70: vstr s0, [r2, #28] */
    r1 = *(uint16_t *)(r0 + (6)); /* 0x30f74: ldrh r1, [r0, #0x6] */
    r1 = r3 + ((r1 << 2)); /* 0x30f76: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30f7a: vldr s0, [r1] */
    *(float *)(r2 + (36)) = s0; /* 0x30f7e: vstr s0, [r2, #36] */
    r1 = *(uint16_t *)(r0 + (8)); /* 0x30f82: ldrh r1, [r0, #0x8] */
    r1 = r3 + ((r1 << 2)); /* 0x30f84: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30f88: vldr s0, [r1] */
    *(float *)(r2 + (44)) = s0; /* 0x30f8c: vstr s0, [r2, #44] */
    r0 = *(uint16_t *)(r0 + (10)); /* 0x30f90: ldrh r0, [r0, #0xa] */
    s2 = 0x1.e666660000000p-1f; /* 0x30f92: vldr s2, [pc, #932] */
    s0 = 0x1.99999a0000000p-5f; /* 0x30f96: vldr s0, [pc, #932] */
    r1 = r3; /* 0x30f9a: mov r1, r3 */
    r0 = r1 + ((r0 << 2)); /* 0x30f9c: add.w r0, r1, r0, lsl #2 */
    r1 = 0x0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x30fa0: movs r1, #0x0 */
    s1 = *(float *)(r0 + (0)); /* 0x30fa2: vldr s1, [r0] */
    s3 = 0x0.0p+0f; /* 0x30fa6: vldr s3, [pc, #920] */
    s4 = 0x0.0p+0f; /* 0x30faa: vldr s4, [pc, #916] */
    s0 = s0 + (s1 * s2); /* 0x30fae: vmla.f32 s0, s1, s2 */
    r0 = (uintptr_t)((uint8_t *)state + 144); /* 0x30fb2: ldr r0, [pc, #0x390] */
    *(float *)(r2 + (52)) = s0; /* 0x30fb4: vstr s0, [r2, #52] */
    *(float *)(r2 + (0)) = s3; /* 0x30fb8: vstr s3, [r2] */
    *(float *)(r2 + (4)) = s4; /* 0x30fbc: vstr s4, [r2, #4] */
    *(ScalarWord *)(r0 + (12)) = r1; /* 0x30fc0: str r1, [r0, #0xc] */
    *(ScalarWord *)(r0 + (16)) = r1; /* 0x30fc2: str r1, [r0, #0x10] */
    *(ScalarWord *)(r0 + (20)) = r1; /* 0x30fc4: str r1, [r0, #0x14] */
    *(ScalarWord *)(r0 + (24)) = r1; /* 0x30fc6: str r1, [r0, #0x18] */
    *(ScalarWord *)(r0 + (28)) = r1; /* 0x30fc8: str r1, [r0, #0x1c] */
    *(ScalarWord *)(r0 + (32)) = r1; /* 0x30fca: str r1, [r0, #0x20] */
    *(ScalarWord *)(r0 + (60)) = r1; /* 0x30fcc: str r1, [r0, #0x3c] */
    *(ScalarWord *)(r0 + (64)) = r1; /* 0x30fce: str r1, [r0, #0x40] */
    *(ScalarWord *)(r0 + (68)) = r1; /* 0x30fd0: str r1, [r0, #0x44] */
    *(ScalarWord *)(r0 + (72)) = r1; /* 0x30fd2: str r1, [r0, #0x48] */
    *(ScalarWord *)(r0 + (76)) = r1; /* 0x30fd4: str r1, [r0, #0x4c] */
    *(ScalarWord *)(r0 + (80)) = r1; /* 0x30fd6: str r1, [r0, #0x50] */
    *(ScalarWord *)(r0 + (116)) = r1; /* 0x30fd8: str r1, [r0, #0x74] */
    *(ScalarWord *)(r0 + (120)) = r1; /* 0x30fda: str r1, [r0, #0x78] */
    *(ScalarWord *)(r0 + (124)) = r1; /* 0x30fdc: str r1, [r0, #0x7c] */
    *(ScalarWord *)(r0 + (128)) = r1; /* 0x30fde: str.w r1, [r0, #0x80] */
    *(ScalarWord *)(r0 + (132)) = r1; /* 0x30fe2: str.w r1, [r0, #0x84] */
    *(ScalarWord *)(r0 + (136)) = r1; /* 0x30fe6: str.w r1, [r0, #0x88] */
    *(ScalarWord *)(r0 + (140)) = r1; /* 0x30fea: str.w r1, [r0, #0x8c] */
    *(ScalarWord *)(r0 + (144)) = r1; /* 0x30fee: str.w r1, [r0, #0x90] */
    *(ScalarWord *)(r0 + (160)) = r1; /* 0x30ff2: str.w r1, [r0, #0xa0] */
    *(ScalarWord *)(r0 + (164)) = r1; /* 0x30ff6: str.w r1, [r0, #0xa4] */
    *(ScalarWord *)(r0 + (168)) = r1; /* 0x30ffa: str.w r1, [r0, #0xa8] */
    *(ScalarWord *)(r0 + (172)) = r1; /* 0x30ffe: str.w r1, [r0, #0xac] */
    *(ScalarWord *)(r0 + (176)) = r1; /* 0x31002: str.w r1, [r0, #0xb0] */
    *(ScalarWord *)(r0 + (180)) = r1; /* 0x31006: str.w r1, [r0, #0xb4] */
    *(ScalarWord *)(r0 + (196)) = r1; /* 0x3100a: str.w r1, [r0, #0xc4] */
    *(ScalarWord *)(r0 + (200)) = r1; /* 0x3100e: str.w r1, [r0, #0xc8] */
    *(ScalarWord *)(r0 + (204)) = r1; /* 0x31012: str.w r1, [r0, #0xcc] */
    *(ScalarWord *)(r0 + (208)) = r1; /* 0x31016: str.w r1, [r0, #0xd0] */
    *(ScalarWord *)(r0 + (212)) = r1; /* 0x3101a: str.w r1, [r0, #0xd4] */
    *(ScalarWord *)(r0 + (216)) = r1; /* 0x3101e: str.w r1, [r0, #0xd8] */
    *(ScalarWord *)(r0 + (232)) = r1; /* 0x31022: str.w r1, [r0, #0xe8] */
    *(ScalarWord *)(r0 + (236)) = r1; /* 0x31026: str.w r1, [r0, #0xec] */
    *(ScalarWord *)(r0 + (240)) = r1; /* 0x3102a: str.w r1, [r0, #0xf0] */
    *(ScalarWord *)(r0 + (244)) = r1; /* 0x3102e: str.w r1, [r0, #0xf4] */
    *(ScalarWord *)(r0 + (248)) = r1; /* 0x31032: str.w r1, [r0, #0xf8] */
    *(ScalarWord *)(r0 + (252)) = r1; /* 0x31036: str.w r1, [r0, #0xfc] */
    *(ScalarWord *)(r0 + (268)) = r1; /* 0x3103a: str.w r1, [r0, #0x10c] */
    *(ScalarWord *)(r0 + (272)) = r1; /* 0x3103e: str.w r1, [r0, #0x110] */
    *(ScalarWord *)(r0 + (276)) = r1; /* 0x31042: str.w r1, [r0, #0x114] */
    *(ScalarWord *)(r0 + (280)) = r1; /* 0x31046: str.w r1, [r0, #0x118] */
    *(ScalarWord *)(r0 + (284)) = r1; /* 0x3104a: str.w r1, [r0, #0x11c] */
    *(ScalarWord *)(r0 + (288)) = r1; /* 0x3104e: str.w r1, [r0, #0x120] */
    *(ScalarWord *)(r0 + (304)) = r1; /* 0x31052: str.w r1, [r0, #0x130] */
    *(ScalarWord *)(r0 + (308)) = r1; /* 0x31056: str.w r1, [r0, #0x134] */
    *(ScalarWord *)(r0 + (312)) = r1; /* 0x3105a: str.w r1, [r0, #0x138] */
    *(ScalarWord *)(r0 + (316)) = r1; /* 0x3105e: str.w r1, [r0, #0x13c] */
    *(ScalarWord *)(r0 + (320)) = r1; /* 0x31062: str.w r1, [r0, #0x140] */
    *(ScalarWord *)(r0 + (324)) = r1; /* 0x31066: str.w r1, [r0, #0x144] */
    *(ScalarWord *)(r0 + (340)) = r1; /* 0x3106a: str.w r1, [r0, #0x154] */
    *(ScalarWord *)(r0 + (344)) = r1; /* 0x3106e: str.w r1, [r0, #0x158] */
    *(ScalarWord *)(r0 + (348)) = r1; /* 0x31072: str.w r1, [r0, #0x15c] */
    *(ScalarWord *)(r0 + (352)) = r1; /* 0x31076: str.w r1, [r0, #0x160] */
    *(ScalarWord *)(r0 + (356)) = r1; /* 0x3107a: str.w r1, [r0, #0x164] */
    *(ScalarWord *)(r0 + (360)) = r1; /* 0x3107e: str.w r1, [r0, #0x168] */
    *(ScalarWord *)(r0 + (376)) = r1; /* 0x31082: str.w r1, [r0, #0x178] */
    *(ScalarWord *)(r0 + (380)) = r1; /* 0x31086: str.w r1, [r0, #0x17c] */
    *(ScalarWord *)(r0 + (384)) = r1; /* 0x3108a: str.w r1, [r0, #0x180] */
    *(ScalarWord *)(r0 + (388)) = r1; /* 0x3108e: str.w r1, [r0, #0x184] */
    *(ScalarWord *)(r0 + (392)) = r1; /* 0x31092: str.w r1, [r0, #0x188] */
    *(ScalarWord *)(r0 + (396)) = r1; /* 0x31096: str.w r1, [r0, #0x18c] */
    *(ScalarWord *)(r0 + (412)) = r1; /* 0x3109a: str.w r1, [r0, #0x19c] */
    *(ScalarWord *)(r0 + (416)) = r1; /* 0x3109e: str.w r1, [r0, #0x1a0] */
    *(ScalarWord *)(r0 + (420)) = r1; /* 0x310a2: str.w r1, [r0, #0x1a4] */
    *(ScalarWord *)(r0 + (424)) = r1; /* 0x310a6: str.w r1, [r0, #0x1a8] */
    *(ScalarWord *)(r0 + (428)) = r1; /* 0x310aa: str.w r1, [r0, #0x1ac] */
    *(ScalarWord *)(r0 + (432)) = r1; /* 0x310ae: str.w r1, [r0, #0x1b0] */
    *(ScalarWord *)(r0 + (448)) = r1; /* 0x310b2: str.w r1, [r0, #0x1c0] */
    *(ScalarWord *)(r0 + (452)) = r1; /* 0x310b6: str.w r1, [r0, #0x1c4] */
    *(ScalarWord *)(r0 + (456)) = r1; /* 0x310ba: str.w r1, [r0, #0x1c8] */
    *(ScalarWord *)(r0 + (460)) = r1; /* 0x310be: str.w r1, [r0, #0x1cc] */
    *(ScalarWord *)(r0 + (464)) = r1; /* 0x310c2: str.w r1, [r0, #0x1d0] */
    *(ScalarWord *)(r0 + (468)) = r1; /* 0x310c6: str.w r1, [r0, #0x1d4] */
    *(ScalarWord *)(r0 + (484)) = r1; /* 0x310ca: str.w r1, [r0, #0x1e4] */
    *(ScalarWord *)(r0 + (488)) = r1; /* 0x310ce: str.w r1, [r0, #0x1e8] */
    *(ScalarWord *)(r0 + (492)) = r1; /* 0x310d2: str.w r1, [r0, #0x1ec] */
    *(ScalarWord *)(r0 + (496)) = r1; /* 0x310d6: str.w r1, [r0, #0x1f0] */
    *(ScalarWord *)(r0 + (500)) = r1; /* 0x310da: str.w r1, [r0, #0x1f4] */
    *(ScalarWord *)(r0 + (504)) = r1; /* 0x310de: str.w r1, [r0, #0x1f8] */
    r1 = 0xa0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x310e2: movs r1, #0xa0 */
    r0 = r0 + (0x1fc); /* 0x310e4: add.w r0, r0, #0x1fc */
    memset((void *)r0, 0, r1); /* 0x310e8: bl 0x3012c <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x12c> */
    s0 = 0x1.3437760000000p+11f; /* 0x310ec: vldr s0, [pc, #600] */
    r0 = (uintptr_t)((uint8_t *)state + 144); /* 0x310f0: ldr r0, [pc, #0x250] */
    s1 = -0x1.33039a0000000p+12f; /* 0x310f2: vldr s1, [pc, #600] */
    s2 = 0x1.31d1a80000000p+11f; /* 0x310f6: vldr s2, [pc, #600] */
    s3 = -0x1.f4d4960000000p+0f; /* 0x310fa: vldr s3, [pc, #600] */
    s4 = 0x1.e9f0980000000p-1f; /* 0x310fe: vldr s4, [pc, #600] */
    *(float *)(r0 + (0)) = s0; /* 0x31102: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x31106: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x3110a: vstr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 56); /* 0x3110e: ldr r0, [pc, #0x24c] */
    *(float *)(r0 + (0)) = s3; /* 0x31110: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x31114: vstr s4, [r0, #4] */
    s18 = 0x1.b5af940000000p-3f; /* 0x31118: vldr s18, [pc, #580] */
    s0 = s18; /* 0x3111c: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, false); /* 0x31120: bl 0x30a7c <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0xa7c> */
    s1 = 0x1.69fbe80000000p+0f; /* 0x31124: vldr s1, [pc, #572] */
    s16 = (s0 / s1); /* 0x31128: vdiv.f32 s16, s0, s1 */
    s0 = s18; /* 0x3112c: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x31130: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x2c8> */
    s17 = 1.000000e+00f; /* 0x31134: vmov.f32 s17, #1.000000e+00 */
    s1 = 5.000000e-01f; /* 0x31138: vmov.f32 s1, #5.000000e-01 */
    s0 = (s17 - s0); /* 0x3113c: vsub.f32 s0, s17, s0 */
    r4 = (uintptr_t)((uint8_t *)state + 180); /* 0x31140: ldr r4, [pc, #0x224] */
    s0 = (s0 * s1); /* 0x31142: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (0)) = s0; /* 0x31146: vstr s0, [r4] */
    s0 = s18; /* 0x3114a: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x3114e: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x31152: vsub.f32 s0, s17, s0 */
    s1 = (s16 + s17); /* 0x31156: vadd.f32 s1, s16, s17 */
    r5 = r4 + (0xc); /* 0x3115a: add.w r5, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x3115e: vstr s0, [r4, #4] */
    s0 = *(float *)(r4 + (0)); /* 0x31162: vldr s0, [r4] */
    *(float *)(r4 + (8)) = s0; /* 0x31166: vstr s0, [r4, #8] */
    *(float *)(r5 + (0)) = s1; /* 0x3116a: vstr s1, [r5] */
    s0 = s18; /* 0x3116e: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x31172: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x2c8> */
    s1 = -2.000000e+00f; /* 0x31176: vmov.f32 s1, #-2.000000e+00 */
    s0 = (s0 * s1); /* 0x3117a: vmul.f32 s0, s0, s1 */
    s1 = (s17 - s16); /* 0x3117e: vsub.f32 s1, s17, s16 */
    *(float *)(r5 + (4)) = s0; /* 0x31182: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x31186: vstr s1, [r5, #8] */
    update_tone(); /* 0x3118a: bl 0x31dc4 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x1dc4> */
    update_presence(); /* 0x3118e: bl 0x32154 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x2154> */
    s0 = -0x1.cb81340000000p-1f; /* 0x31192: vldr s0, [pc, #472] */
    s22 = 0x1.cd3c500000000p-2f; /* 0x31196: vldr s22, [pc, #472] */
    r0 = r4 + (0x94); /* 0x3119a: add.w r0, r4, #0x94 */
    s1 = 0x1.c9ca560000000p-2f; /* 0x3119e: vldr s1, [pc, #468] */
    s2 = -0x1.fe15dc0000000p+0f; /* 0x311a2: vldr s2, [pc, #468] */
    s24 = 0x1.fc3e020000000p-1f; /* 0x311a6: vldr s24, [pc, #468] */
    s3 = 0x1.cd2fc20000000p-2f; /* 0x311aa: vldr s3, [pc, #468] */
    s4 = 0x1.ca05d00000000p-2f; /* 0x311ae: vldr s4, [pc, #468] */
    s5 = -0x1.fe3fae0000000p+0f; /* 0x311b2: vldr s5, [pc, #468] */
    s6 = 0x1.fcb0e60000000p-1f; /* 0x311b6: vldr s6, [pc, #468] */
    s7 = 0x1.f3b26c0000000p-2f; /* 0x311ba: vldr s7, [pc, #468] */
    r2 = r0 + (0x48); /* 0x311be: add.w r2, r0, #0x48 */
    s8 = 0x1.a84b9a0000000p-2f; /* 0x311c2: vldr s8, [pc, #464] */
    s9 = -0x1.c1d9640000000p+0f; /* 0x311c6: vldr s9, [pc, #464] */
    s10 = 0x1.8e15040000000p-1f; /* 0x311ca: vldr s10, [pc, #464] */
    s11 = 0x1.2994880000000p-1f; /* 0x311ce: vldr s11, [pc, #464] */
    r3 = r0 + (0x6c); /* 0x311d2: add.w r3, r0, #0x6c */
    s12 = 0x1.5673600000000p-2f; /* 0x311d6: vldr s12, [pc, #460] */
    s13 = -0x1.9618080000000p+0f; /* 0x311da: vldr s13, [pc, #460] */
    s14 = 0x1.34fd020000000p-1f; /* 0x311de: vldr s14, [pc, #460] */
    s15 = 0x1.840b5a0000000p-1f; /* 0x311e2: vldr s15, [pc, #460] */
    r12 = r0 + (0x90); /* 0x311e6: add.w r12, r0, #0x90 */
    s16 = 0x1.564ab00000000p-2f; /* 0x311ea: vldr s16, [pc, #456] */
    s17 = -0x1.4a43360000000p+0f; /* 0x311ee: vldr s17, [pc, #456] */
    s18 = 0x1.0a489c0000000p-1f; /* 0x311f2: vldr s18, [pc, #456] */
    s19 = 0x1.cb81340000000p-1f; /* 0x311f6: vldr s19, [pc, #456] */
    r4 = r0 + (0xb4); /* 0x311fa: add.w r4, r0, #0xb4 */
    s20 = -0x1.900a3a0000000p-2f; /* 0x311fe: vldr s20, [pc, #452] */
    s21 = 0x1.3433f20000000p-3f; /* 0x31202: vldr s21, [pc, #452] */
    *(float *)(r0 + (0)) = s22; /* 0x31206: vstr s22, [r0] */
    s22 = -0x1.7fbc940000000p-3f; /* 0x3120a: vldr s22, [pc, #448] */
    *(float *)(r0 + (4)) = s0; /* 0x3120e: vstr s0, [r0, #4] */
    s23 = 0x1.0cd34e0000000p-4f; /* 0x31212: vldr s23, [pc, #444] */
    *(float *)(r0 + (8)) = s1; /* 0x31216: vstr s1, [r0, #8] */
    s1 = 0x1.cb81340000000p-1f; /* 0x3121a: vldr s1, [pc, #420] */
    r1 = (uintptr_t)((uint8_t *)state + 72); /* 0x3121e: ldr r1, [pc, #0x1b4] */
    flags_add(r0, 0xd8, &n, &z, &c, &v); r0 = r0 + (0xd8); /* 0x31220: adds r0, #0xd8 */
    *(float *)(r1 + (0)) = s2; /* 0x31222: vstr s2, [r1] */
    s2 = 0x1.f3b18e0000000p-4f; /* 0x31226: vldr s2, [pc, #432] */
    *(float *)(r1 + (4)) = s24; /* 0x3122a: vstr s24, [r1, #4] */
    s24 = 0x1.266fb40000000p-1f; /* 0x3122e: vldr s24, [pc, #428] */
    r1 = r0 - (0xb4); /* 0x31232: sub.w r1, r0, #0xb4 */
    *(float *)(r1 + (0)) = s3; /* 0x31236: vstr s3, [r1] */
    s3 = 0x1.1e11200000000p-3f; /* 0x3123a: vldr s3, [pc, #420] */
    *(float *)(r1 + (4)) = s0; /* 0x3123e: vstr s0, [r1, #4] */
    s25 = 0x1.5bfef00000000p-1f; /* 0x31242: vldr s25, [pc, #416] */
    *(float *)(r1 + (8)) = s4; /* 0x31246: vstr s4, [r1, #8] */
    s4 = 0x1.cb81340000000p-1f; /* 0x3124a: vldr s4, [pc, #372] */
    r5 = (uintptr_t)((uint8_t *)state + 80); /* 0x3124e: ldr r5, [pc, #0x198] */
    r1 = r0 + (0x24); /* 0x31250: add.w r1, r0, #0x24 */
    *(float *)(r5 + (0)) = s5; /* 0x31254: vstr s5, [r5] */
    s5 = -0x1.2797380000000p-4f; /* 0x31258: vldr s5, [pc, #400] */
    *(float *)(r5 + (4)) = s6; /* 0x3125c: vstr s6, [r5, #4] */
    s6 = 0x1.e0ddd40000000p-2f; /* 0x31260: vldr s6, [pc, #396] */
    *(float *)(r2 + (0)) = s7; /* 0x31264: vstr s7, [r2] */
    s7 = 0x1.02ba5a0000000p-5f; /* 0x31268: vldr s7, [pc, #392] */
    *(float *)(r2 + (4)) = s0; /* 0x3126c: vstr s0, [r2, #4] */
    s26 = 0x1.9227b60000000p-8f; /* 0x31270: vldr s26, [pc, #388] */
    *(float *)(r2 + (8)) = s8; /* 0x31274: vstr s8, [r2, #8] */
    s8 = 0x1.cb81340000000p-1f; /* 0x31278: vldr s8, [pc, #324] */
    flags_add(r5, 0x8, &n, &z, &c, &v); r5 = r5 + (0x8); /* 0x3127c: adds r5, #0x8 */
    r2 = r0 + (0x48); /* 0x3127e: add.w r2, r0, #0x48 */
    *(float *)(r5 + (0)) = s9; /* 0x31282: vstr s9, [r5] */
    s9 = 0x1.37ddb60000000p-1f; /* 0x31286: vldr s9, [pc, #372] */
    *(float *)(r5 + (4)) = s10; /* 0x3128a: vstr s10, [r5, #4] */
    s10 = 0x1.be01580000000p-5f; /* 0x3128e: vldr s10, [pc, #368] */
    *(float *)(r3 + (0)) = s11; /* 0x31292: vstr s11, [r3] */
    s11 = -0x1.c491600000000p-5f; /* 0x31296: vldr s11, [pc, #364] */
    *(float *)(r3 + (4)) = s0; /* 0x3129a: vstr s0, [r3, #4] */
    s27 = 0x1.b8bf0c0000000p-2f; /* 0x3129e: vldr s27, [pc, #360] */
    *(float *)(r3 + (8)) = s12; /* 0x312a2: vstr s12, [r3, #8] */
    r3 = r5 + (0x8); /* 0x312a6: add.w r3, r5, #0x8 */
    *(float *)(r3 + (0)) = s13; /* 0x312aa: vstr s13, [r3] */
    *(float *)(r3 + (4)) = s14; /* 0x312ae: vstr s14, [r3, #4] */
    *(float *)(r12 + (0)) = s15; /* 0x312b2: vstr s15, [r12] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x312b6: adds r3, #0x8 */
    *(float *)(r12 + (4)) = s0; /* 0x312b8: vstr s0, [r12, #4] */
    *(float *)(r12 + (8)) = s16; /* 0x312bc: vstr s16, [r12, #8] */
    *(float *)(r3 + (0)) = s17; /* 0x312c0: vstr s17, [r3] */
    *(float *)(r3 + (4)) = s18; /* 0x312c4: vstr s18, [r3, #4] */
    *(float *)(r4 + (0)) = s19; /* 0x312c8: vstr s19, [r4] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x312cc: adds r3, #0x8 */
    *(float *)(r4 + (4)) = s20; /* 0x312ce: vstr s20, [r4, #4] */
    *(float *)(r4 + (8)) = s21; /* 0x312d2: vstr s21, [r4, #8] */
    *(float *)(r3 + (0)) = s22; /* 0x312d6: vstr s22, [r3] */
    *(float *)(r3 + (4)) = s23; /* 0x312da: vstr s23, [r3, #4] */
    *(float *)(r0 + (0)) = s1; /* 0x312de: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s2; /* 0x312e2: vstr s2, [r0, #4] */
    *(float *)(r0 + (8)) = s24; /* 0x312e6: vstr s24, [r0, #8] */
    r0 = r3 + (0x8); /* 0x312ea: add.w r0, r3, #0x8 */
    *(float *)(r0 + (0)) = s3; /* 0x312ee: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s25; /* 0x312f2: vstr s25, [r0, #4] */
    *(float *)(r1 + (0)) = s4; /* 0x312f6: vstr s4, [r1] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x312fa: adds r0, #0x8 */
    *(float *)(r1 + (4)) = s5; /* 0x312fc: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s6; /* 0x31300: vstr s6, [r1, #8] */
    *(float *)(r0 + (0)) = s7; /* 0x31304: vstr s7, [r0] */
    *(float *)(r0 + (4)) = s26; /* 0x31308: vstr s26, [r0, #4] */
    *(float *)(r2 + (0)) = s8; /* 0x3130c: vstr s8, [r2] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x31310: adds r0, #0x8 */
    *(float *)(r2 + (4)) = s9; /* 0x31312: vstr s9, [r2, #4] */
    *(float *)(r2 + (8)) = s10; /* 0x31316: vstr s10, [r2, #8] */
    *(float *)(r0 + (0)) = s11; /* 0x3131a: vstr s11, [r0] */
    *(float *)(r0 + (4)) = s27; /* 0x3131e: vstr s27, [r0, #4] */
    return; /* 0x31326: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    uintptr_t lr = 0, r0 = (uintptr_t)data, r1 = count, r10 = 0, r11 = 0, r12 = 0, r2 = (uintptr_t)knob, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    _Alignas(8) float scratch[15];
    sp = (uintptr_t)scratch;
    r12 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x31410: ldr.w r12, [pc, #0x404] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r10 = r1 - (0x0); /* 0x31414: subs.w r10, r1, #0x0 */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 2048); /* 0x31418: ldr r1, [pc, #0x3f8] */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x31420: ldrh r0, [r2] */
    s2 = 0x1.e666660000000p-1f; /* 0x31422: vldr s2, [pc, #1016] */
    s0 = 0x1.99999a0000000p-5f; /* 0x31426: vldr s0, [pc, #1016] */
    s19 = 0x0.0p+0f; /* 0x3142a: vldr s19, [pc, #1016] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x3142e: ldr r3, [pc, #0x3f8] */
    r7 = 0x0; /* 0x31430: mov.w r7, #0x0 */
    r11 = (uintptr_t)on; /* 0x31434: ldr.w r11, [sp, #0x88] */
    r3 = r3 + ((r0 << 2)); /* 0x31438: add.w r3, r3, r0, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x3143c: ldr r0, [pc, #0x3ec] */
    s1 = *(float *)(r3 + (0)); /* 0x3143e: vldr s1, [r3] */
    *(float *)(r0 + (8)) = s1; /* 0x31442: vstr s1, [r0, #8] */
    r3 = *(uint16_t *)(r2 + (2)); /* 0x31446: ldrh r3, [r2, #0x2] */
    s3 = *(float *)(r1 + (0)); /* 0x31448: vldr s3, [r1] */
    s1 = from_bits(r3); /* 0x3144c: vmov s1, r3 */
    s1 = (float)to_bits(s1); /* 0x31450: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s3); /* 0x31454: vmul.f32 s1, s1, s3 */
    *(float *)(r0 + (16)) = s1; /* 0x31458: vstr s1, [r0, #16] */
    r3 = *(uint16_t *)(r2 + (4)); /* 0x3145c: ldrh r3, [r2, #0x4] */
    s1 = from_bits(r3); /* 0x3145e: vmov s1, r3 */
    s1 = (float)to_bits(s1); /* 0x31462: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s3); /* 0x31466: vmul.f32 s1, s1, s3 */
    *(float *)(r0 + (24)) = s1; /* 0x3146a: vstr s1, [r0, #24] */
    r1 = *(uint16_t *)(r2 + (6)); /* 0x3146e: ldrh r1, [r2, #0x6] */
    r1 = r12 + ((r1 << 2)); /* 0x31470: add.w r1, r12, r1, lsl #2 */
    s1 = *(float *)(r1 + (0)); /* 0x31474: vldr s1, [r1] */
    *(float *)(r0 + (32)) = s1; /* 0x31478: vstr s1, [r0, #32] */
    r1 = *(uint16_t *)(r2 + (8)); /* 0x3147c: ldrh r1, [r2, #0x8] */
    r1 = r12 + ((r1 << 2)); /* 0x3147e: add.w r1, r12, r1, lsl #2 */
    s1 = *(float *)(r1 + (0)); /* 0x31482: vldr s1, [r1] */
    *(float *)(r0 + (40)) = s1; /* 0x31486: vstr s1, [r0, #40] */
    r1 = *(uint16_t *)(r2 + (10)); /* 0x3148a: ldrh r1, [r2, #0xa] */
    r1 = r12 + ((r1 << 2)); /* 0x3148c: add.w r1, r12, r1, lsl #2 */
    s1 = *(float *)(r1 + (0)); /* 0x31490: vldr s1, [r1] */
    s0 = s0 + (s1 * s2); /* 0x31494: vmla.f32 s0, s1, s2 */
    *(float *)(r0 + (48)) = s0; /* 0x31498: vstr s0, [r0, #48] */
    if (z || n != v) { return; } /* 0x314a6: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s17 = 0x1.a36e2e0000000p-14f; /* 0x314aa: vldr s17, [pc, #900] */
    r6 = (uintptr_t)((uint8_t *)state + 168); /* 0x314ae: ldr r6, [pc, #0x384] */
    s18 = 3.000000e+00f; /* 0x314b0: vmov.f32 s18, #3.000000e+00 */
    r4 = r6 + (0x5c); /* 0x314b4: add.w r4, r6, #0x5c */
    r5 = r4 + (0x10); /* 0x314b8: add.w r5, r4, #0x10 */
L314bc:
    r8 = (uintptr_t)((uint8_t *)state + 0); /* 0x314bc: ldr.w r8, [pc, #0x36c] */
    s0 = *(float *)(r8 + (12)); /* 0x314c0: vldr s0, [r8, #12] */
    s1 = *(float *)(r8 + (8)); /* 0x314c4: vldr s1, [r8, #8] */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x314c8: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314cc: vmrs APSR_nzcv, fpscr */
    if (z) { goto L314fa; } /* 0x314d0: beq 0x314fa <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x14fa> */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x314d2: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314d6: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314ec; } /* 0x314da: ble 0x314ec <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x14ec> */
    s0 = (s0 + s17); /* 0x314dc: vadd.f32 s0, s0, s17 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x314e0: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314e4: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314fe; } /* 0x314e8: ble 0x314fe <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x14fe> */
    goto L314fa; /* 0x314ea: b 0x314fa <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x14fa> */
L314ec:
    s0 = (s0 - s17); /* 0x314ec: vsub.f32 s0, s0, s17 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x314f0: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314f4: vmrs APSR_nzcv, fpscr */
    if (c) { goto L314fe; } /* 0x314f8: bhs 0x314fe <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x14fe> */
L314fa:
    s0 = s1; /* 0x314fa: vmov.f32 s0, s1 */
L314fe:
    *(float *)(r8 + (12)) = s0; /* 0x314fe: vstr s0, [r8, #12] */
    s0 = *(float *)(r8 + (28)); /* 0x31502: vldr s0, [r8, #28] */
    s1 = *(float *)(r8 + (24)); /* 0x31506: vldr s1, [r8, #24] */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x3150a: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3150e: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3153c; } /* 0x31512: beq 0x3153c <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x153c> */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x31514: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31518: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3152e; } /* 0x3151c: ble 0x3152e <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x152e> */
    s0 = (s0 + s17); /* 0x3151e: vadd.f32 s0, s0, s17 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x31522: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31526: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31540; } /* 0x3152a: ble 0x31540 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x1540> */
    goto L3153c; /* 0x3152c: b 0x3153c <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x153c> */
L3152e:
    s0 = (s0 - s17); /* 0x3152e: vsub.f32 s0, s0, s17 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x31532: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31536: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31540; } /* 0x3153a: bhs 0x31540 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x1540> */
L3153c:
    s0 = s1; /* 0x3153c: vmov.f32 s0, s1 */
L31540:
    *(float *)(r8 + (28)) = s0; /* 0x31540: vstr s0, [r8, #28] */
    s0 = *(float *)(r8 + (36)); /* 0x31544: vldr s0, [r8, #36] */
    s3 = *(float *)(r8 + (32)); /* 0x31548: vldr s3, [r8, #32] */
    fn = s0 < s3; fz = s0 == s3; fv = (s0 != s0) || (s3 != s3); fc = s0 >= s3 || fv; /* 0x3154c: vcmp.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31550: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3157e; } /* 0x31554: beq 0x3157e <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x157e> */
    fn = s3 < s0; fz = s3 == s0; fv = (s3 != s3) || (s0 != s0); fc = s3 >= s0 || fv; /* 0x31556: vcmpe.f32 s3, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3155a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31570; } /* 0x3155e: ble 0x31570 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x1570> */
    s1 = (s0 + s17); /* 0x31560: vadd.f32 s1, s0, s17 */
    fn = s1 < s3; fz = s1 == s3; fv = (s1 != s1) || (s3 != s3); fc = s1 >= s3 || fv; /* 0x31564: vcmpe.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31568: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31582; } /* 0x3156c: ble 0x31582 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x1582> */
    goto L3157e; /* 0x3156e: b 0x3157e <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x157e> */
L31570:
    s1 = (s0 - s17); /* 0x31570: vsub.f32 s1, s0, s17 */
    fn = s1 < s3; fz = s1 == s3; fv = (s1 != s1) || (s3 != s3); fc = s1 >= s3 || fv; /* 0x31574: vcmpe.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31578: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31582; } /* 0x3157c: bhs 0x31582 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x1582> */
L3157e:
    s1 = s3; /* 0x3157e: vmov.f32 s1, s3 */
L31582:
    s5 = s1; /* 0x31582: vmov.f32 s5, s1 */
    *(float *)(r8 + (36)) = s5; /* 0x31586: vstr s5, [r8, #36] */
    s1 = *(float *)(r8 + (44)); /* 0x3158a: vldr s1, [r8, #44] */
    s0 = *(float *)(r8 + (40)); /* 0x3158e: vldr s0, [r8, #40] */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x31592: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31596: vmrs APSR_nzcv, fpscr */
    if (z) { goto L315c4; } /* 0x3159a: beq 0x315c4 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x15c4> */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x3159c: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315a0: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L315b6; } /* 0x315a4: ble 0x315b6 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x15b6> */
    s2 = (s1 + s17); /* 0x315a6: vadd.f32 s2, s1, s17 */
    fn = s2 < s0; fz = s2 == s0; fv = (s2 != s2) || (s0 != s0); fc = s2 >= s0 || fv; /* 0x315aa: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315ae: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L315c8; } /* 0x315b2: ble 0x315c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x15c8> */
    goto L315c4; /* 0x315b4: b 0x315c4 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x15c4> */
L315b6:
    s2 = (s1 - s17); /* 0x315b6: vsub.f32 s2, s1, s17 */
    fn = s2 < s0; fz = s2 == s0; fv = (s2 != s2) || (s0 != s0); fc = s2 >= s0 || fv; /* 0x315ba: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315be: vmrs APSR_nzcv, fpscr */
    if (c) { goto L315c8; } /* 0x315c2: bhs 0x315c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x15c8> */
L315c4:
    s2 = s0; /* 0x315c4: vmov.f32 s2, s0 */
L315c8:
    s4 = s2; /* 0x315c8: vmov.f32 s4, s2 */
    *(float *)(r8 + (44)) = s4; /* 0x315cc: vstr s4, [r8, #44] */
    s2 = *(float *)(r8 + (52)); /* 0x315d0: vldr s2, [r8, #52] */
    s1 = *(float *)(r8 + (48)); /* 0x315d4: vldr s1, [r8, #48] */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x315d8: vcmp.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315dc: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3160a; } /* 0x315e0: beq 0x3160a <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x160a> */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x315e2: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315e6: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L315fc; } /* 0x315ea: ble 0x315fc <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x15fc> */
    s2 = (s2 + s17); /* 0x315ec: vadd.f32 s2, s2, s17 */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x315f0: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315f4: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3160e; } /* 0x315f8: ble 0x3160e <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x160e> */
    goto L3160a; /* 0x315fa: b 0x3160a <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x160a> */
L315fc:
    s2 = (s2 - s17); /* 0x315fc: vsub.f32 s2, s2, s17 */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x31600: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31604: vmrs APSR_nzcv, fpscr */
    if (c) { goto L3160e; } /* 0x31608: bhs 0x3160e <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x160e> */
L3160a:
    s2 = s1; /* 0x3160a: vmov.f32 s2, s1 */
L3160e:
    *(float *)(r8 + (52)) = s2; /* 0x3160e: vstr s2, [r8, #52] */
    r0 = *(uint8_t *)(r11 + (0)); /* 0x31612: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x31616: cmp r0, #0x0 */
    if (z) { goto L31dae; } /* 0x31618: beq.w 0x31dae <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x1dae> */
    r0 = (uintptr_t)data; /* 0x3161c: ldr r0, [sp, #0x54] */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x3161e: vcmp.f32 s2, s1 */
    r9 = r0 + ((r7 << 2)); /* 0x31622: add.w r9, r0, r7, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31626: vmrs APSR_nzcv, fpscr */
    s16 = *(float *)(r9 + (0)); /* 0x3162a: vldr s16, [r9] */
    if (z) { fn = s5 < s3; fz = s5 == s3; fv = (s5 != s5) || (s3 != s3); fc = s5 >= s3 || fv; } /* 0x31630: vcmpeq.f32 s5, s3 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x31634: vmrseq APSR_nzcv, fpscr */
    if (z) { fn = s4 < s0; fz = s4 == s0; fv = (s4 != s4) || (s0 != s0); fc = s4 >= s0 || fv; } /* 0x31638: vcmpeq.f32 s4, s0 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x3163c: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L31646; } /* 0x31640: beq 0x31646 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x1646> */
    update_tone(); /* 0x31642: bl 0x31dc4 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x1dc4> */
L31646:
    s1 = *(float *)(r8 + (20)); /* 0x31646: vldr s1, [r8, #20] */
    s0 = *(float *)(r8 + (16)); /* 0x3164a: vldr s0, [r8, #16] */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x3164e: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31652: vmrs APSR_nzcv, fpscr */
    if (!z) { *(float *)(r8 + (20)) = s0; } /* 0x31658: vstrne s0, [r8, #20] */
    if (!z) { update_presence(); } /* 0x3165c: blne 0x32154 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x2154> */
    r0 = (uintptr_t)((uint8_t *)state + 156); /* 0x31660: ldr r0, [pc, #0x1d4] */
    r3 = r0 - (0xc); /* 0x31662: sub.w r3, r0, #0xc */
    *(float *)(r0 + (0)) = s16; /* 0x31666: vstr s16, [r0] */
    s0 = *(float *)(r3 + (0)); /* 0x3166a: vldr s0, [r3] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x3166e: adds r0, #0x30 */
    s7 = *(float *)(r3 + (4)); /* 0x31670: vldr s7, [r3, #4] */
    s8 = *(float *)(r3 + (8)); /* 0x31674: vldr s8, [r3, #8] */
    r3 = r0 - (0x30); /* 0x31678: sub.w r3, r0, #0x30 */
    s0 = (s16 * s0); /* 0x3167c: vmul.f32 s0, s16, s0 */
    s1 = *(float *)(r3 + (4)); /* 0x31680: vldr s1, [r3, #4] */
    s6 = *(float *)(r3 + (8)); /* 0x31684: vldr s6, [r3, #8] */
    r3 = (uintptr_t)((uint8_t *)state + 56); /* 0x31688: ldr r3, [pc, #0x1b0] */
    r8 = r0 - (0x30); /* 0x3168a: sub.w r8, r0, #0x30 */
    s0 = s0 + (s1 * s7); /* 0x3168e: vmla.f32 s0, s1, s7 */
    s2 = *(float *)(r6 + (4)); /* 0x31692: vldr s2, [r6, #4] */
    s5 = *(float *)(r3 + (0)); /* 0x31696: vldr s5, [r3] */
    s4 = *(float *)(r3 + (4)); /* 0x3169a: vldr s4, [r3, #4] */
    s3 = *(float *)(r6 + (8)); /* 0x3169e: vldr s3, [r6, #8] */
    r12 = r0 - (0x18); /* 0x316a2: sub.w r12, r0, #0x18 */
    s0 = s0 + (s6 * s8); /* 0x316a6: vmla.f32 s0, s6, s8 */
    r1 = r0 + (0xc); /* 0x316aa: add.w r1, r0, #0xc */
    lr = r0 - (0xc); /* 0x316ae: sub.w lr, r0, #0xc */
    r2 = r0 + (0x18); /* 0x316b2: add.w r2, r0, #0x18 */
    r3 = r0 + (0x28); /* 0x316b6: add.w r3, r0, #0x28 */
    s0 = s0 - (s2 * s5); /* 0x316ba: vmls.f32 s0, s2, s5 */
    s0 = s0 - (s3 * s4); /* 0x316be: vmls.f32 s0, s3, s4 */
    *(float *)(r6 + (0)) = s0; /* 0x316c2: vstr s0, [r6] */
    *(float *)(r8 + (8)) = s1; /* 0x316c6: vstr s1, [r8, #8] */
    *(float *)(r8 + (4)) = s16; /* 0x316ca: vstr s16, [r8, #4] */
    *(float *)(r6 + (8)) = s2; /* 0x316ce: vstr s2, [r6, #8] */
    *(float *)(r6 + (4)) = s0; /* 0x316d2: vstr s0, [r6, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x316d6: vstr s0, [r0] */
    s2 = *(float *)(r12 + (0)); /* 0x316da: vldr s2, [r12] */
    s10 = *(float *)(r12 + (4)); /* 0x316de: vldr s10, [r12, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x316e2: vldr s4, [r0, #4] */
    s2 = (s0 * s2); /* 0x316e6: vmul.f32 s2, s0, s2 */
    s9 = *(float *)(r12 + (8)); /* 0x316ea: vldr s9, [r12, #8] */
    s8 = *(float *)(r0 + (8)); /* 0x316ee: vldr s8, [r0, #8] */
    s7 = *(float *)(lr + (4)); /* 0x316f2: vldr s7, [lr, #4] */
    s2 = s2 + (s4 * s10); /* 0x316f6: vmla.f32 s2, s4, s10 */
    s3 = *(float *)(r1 + (4)); /* 0x316fa: vldr s3, [r1, #4] */
    s1 = *(float *)(r1 + (8)); /* 0x316fe: vldr s1, [r1, #8] */
    s6 = *(float *)(lr + (8)); /* 0x31702: vldr s6, [lr, #8] */
    s5 = *(float *)(lr + (0)); /* 0x31706: vldr s5, [lr] */
    r8 = (uintptr_t)((uint8_t *)state + 0); /* 0x3170a: ldr.w r8, [pc, #0x120] */
    s2 = s2 + (s8 * s9); /* 0x3170e: vmla.f32 s2, s8, s9 */
    s2 = s2 - (s3 * s7); /* 0x31712: vmls.f32 s2, s3, s7 */
    s2 = s2 - (s1 * s6); /* 0x31716: vmls.f32 s2, s1, s6 */
    s1 = (s2 / s5); /* 0x3171a: vdiv.f32 s1, s2, s5 */
    *(float *)(r1 + (0)) = s1; /* 0x3171e: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s4; /* 0x31722: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31726: vstr s0, [r0, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x3172a: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x3172e: vstr s1, [r1, #4] */
    *(float *)(r4 + (0)) = s1; /* 0x31732: vstr s1, [r4] */
    s0 = *(float *)(r2 + (0)); /* 0x31736: vldr s0, [r2] */
    s14 = *(float *)(r2 + (4)); /* 0x3173a: vldr s14, [r2, #4] */
    s6 = *(float *)(r4 + (4)); /* 0x3173e: vldr s6, [r4, #4] */
    s0 = (s1 * s0); /* 0x31742: vmul.f32 s0, s1, s0 */
    s13 = *(float *)(r2 + (8)); /* 0x31746: vldr s13, [r2, #8] */
    s2 = *(float *)(r4 + (8)); /* 0x3174a: vldr s2, [r4, #8] */
    s12 = *(float *)(r2 + (12)); /* 0x3174e: vldr s12, [r2, #12] */
    s0 = s0 + (s6 * s14); /* 0x31752: vmla.f32 s0, s6, s14 */
    s11 = *(float *)(r4 + (12)); /* 0x31756: vldr s11, [r4, #12] */
    s10 = *(float *)(r3 + (4)); /* 0x3175a: vldr s10, [r3, #4] */
    s5 = *(float *)(r5 + (4)); /* 0x3175e: vldr s5, [r5, #4] */
    s9 = *(float *)(r3 + (8)); /* 0x31762: vldr s9, [r3, #8] */
    s3 = *(float *)(r5 + (8)); /* 0x31766: vldr s3, [r5, #8] */
    s0 = s0 + (s2 * s13); /* 0x3176a: vmla.f32 s0, s2, s13 */
    s8 = *(float *)(r5 + (12)); /* 0x3176e: vldr s8, [r5, #12] */
    s4 = *(float *)(r3 + (12)); /* 0x31772: vldr s4, [r3, #12] */
    s7 = *(float *)(r3 + (0)); /* 0x31776: vldr s7, [r3] */
    s0 = s0 + (s11 * s12); /* 0x3177a: vmla.f32 s0, s11, s12 */
    s0 = s0 - (s5 * s10); /* 0x3177e: vmls.f32 s0, s5, s10 */
    s0 = s0 - (s3 * s9); /* 0x31782: vmls.f32 s0, s3, s9 */
    s0 = s0 - (s8 * s4); /* 0x31786: vmls.f32 s0, s8, s4 */
    s8 = 2.000000e+00f; /* 0x3178a: vmov.f32 s8, #2.000000e+00 */
    r12 = 0xbfc00000u; /* 0x3178e: ldr.w r12, [pc, #0xb0] */
    r0 = 0x0; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x31792: movs r0, #0x0 */
    s20 = 1.500000e+00f; /* 0x31794: vmov.f32 s20, #1.500000e+00 */
    s16 = s19; /* 0x31798: vmov.f32 s16, s19 */
    r2 = sp + (0x18); /* 0x3179c: add r2, sp, #0x18 */
    r3 = sp; /* 0x3179e: mov r3, sp */
    s4 = (s0 / s7); /* 0x317a0: vdiv.f32 s4, s0, s7 */
    *(float *)(r5 + (0)) = s4; /* 0x317a4: vstr s4, [r5] */
    *(float *)(r4 + (12)) = s2; /* 0x317a8: vstr s2, [r4, #12] */
    *(float *)(r4 + (8)) = s6; /* 0x317ac: vstr s6, [r4, #8] */
    *(float *)(r4 + (4)) = s1; /* 0x317b0: vstr s1, [r4, #4] */
    *(float *)(r5 + (12)) = s3; /* 0x317b4: vstr s3, [r5, #12] */
    *(float *)(r5 + (8)) = s5; /* 0x317b8: vstr s5, [r5, #8] */
    *(float *)(r5 + (4)) = s4; /* 0x317bc: vstr s4, [r5, #4] */
    s0 = *(float *)(r8 + (12)); /* 0x317c0: vldr s0, [r8, #12] */
    s3 = -1.500000e+00f; /* 0x317c4: vmov.f32 s3, #-1.500000e+00 */
    s5 = -8.000000e+00f; /* 0x317c8: vmov.f32 s5, #-8.000000e+00 */
    s21 = (s4 * s0); /* 0x317cc: vmul.f32 s21, s4, s0 */
    s4 = 0x1.0000000000000p-10f; /* 0x317d0: vldr s4, [pc, #112] */
    s2 = 1.000000e+00f; /* 0x317d4: vmov.f32 s2, #1.000000e+00 */
    *(float *)(r8 + (0)) = s21; /* 0x317d8: vstr s21, [r8] */
    s0 = *(float *)(r8 + (4)); /* 0x317dc: vldr s0, [r8, #4] */
    s6 = -6.500000e+00f; /* 0x317e0: vmov.f32 s6, #-6.500000e+00 */
    *(float *)(sp + (24)) = s0; /* 0x317e4: vstr s0, [sp, #24] */
    s7 = (s21 - s0); /* 0x317e8: vsub.f32 s7, s21, s0 */
    s1 = (s7 / s18); /* 0x317ec: vdiv.f32 s1, s7, s18 */
    s7 = s0; /* 0x317f0: vmov.f32 s7, s0 */
    s7 = s7 + (s1 * s8); /* 0x317f4: vmla.f32 s7, s1, s8 */
    s8 = s0; /* 0x317f8: vmov.f32 s8, s0 */
    s0 = (s0 + s1); /* 0x317fc: vadd.f32 s0, s0, s1 */
    s8 = s8 + (s1 * s18); /* 0x31800: vmla.f32 s8, s1, s18 */
    *(float *)(sp + (28)) = s0; /* 0x31804: vstr s0, [sp, #28] */
    *(float *)(sp + (32)) = s7; /* 0x31808: vstr s7, [sp, #32] */
    *(float *)(sp + (36)) = s8; /* 0x3180c: vstr s8, [sp, #36] */
L31810:
    goto L31848; /* 0x31810: b 0x31848 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x1848> */
L31848:
    r1 = r2 + ((r0 << 2)); /* 0x31848: add.w r1, r2, r0, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x3184c: vldr s0, [r1] */
    r1 = to_bits(s0); /* 0x31850: vmov r1, s0 */
    fn = s16 < s0; fz = s16 == s0; fv = (s16 != s16) || (s0 != s0); fc = s16 >= s0 || fv; /* 0x31854: vcmpe.f32 s16, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31858: vmrs APSR_nzcv, fpscr */
    s1 = -s0; /* 0x3185c: vneg.f32 s1, s0 */
    s1 = (!z && n == v) ? s1 : s0; /* 0x31860: vselgt.f32 s1, s1, s0 */
    flags_sub(r1, 0x3fc00000, &n, &z, &c, &v); /* 0x31864: cmp.w r1, #0x3fc00000 */
    if (n == v) { r1 = r3 + ((r0 << 2)); } /* 0x3186a: addge.w r1, r3, r0, lsl #2 */
    if (n == v) { *(float *)(r1 + (0)) = s20; } /* 0x3186e: vstrge s20, [r1] */
    if (n == v) { goto L31916; } /* 0x31872: bge 0x31916 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x1916> */
    r1 = to_bits(s0); /* 0x31874: vmov r1, s0 */
    flags_sub(r1, r12, &n, &z, &c, &v); /* 0x31878: cmp r1, r12 */
    if (c) { r1 = r3 + ((r0 << 2)); } /* 0x3187c: addhs.w r1, r3, r0, lsl #2 */
    if (c) { *(float *)(r1 + (0)) = s3; } /* 0x31880: vstrhs s3, [r1] */
    if (c) { goto L31916; } /* 0x31884: bhs 0x31916 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x1916> */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x31886: vcmpe.f32 s0, #0 */
    r1 = r3 + ((r0 << 2)); /* 0x3188a: add.w r1, r3, r0, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3188e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L318d6; } /* 0x31892: ble 0x318d6 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x18d6> */
    s7 = (s1 * s5); /* 0x31894: vmul.f32 s7, s1, s5 */
    s0 = s2; /* 0x31898: vmov.f32 s0, s2 */
    s1 = s2; /* 0x3189c: vmov.f32 s1, s2 */
    s0 = s0 + (s7 * s4); /* 0x318a0: vmla.f32 s0, s7, s4 */
    s0 = (s0 * s0); /* 0x318a4: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318a8: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318ac: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318b0: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318b4: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318b8: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318bc: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318c0: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318c4: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318c8: vmul.f32 s0, s0, s0 */
    s0 = (s1 - s0); /* 0x318cc: vsub.f32 s0, s1, s0 */
    s0 = (s0 * s20); /* 0x318d0: vmul.f32 s0, s0, s20 */
    goto L31912; /* 0x318d4: b 0x31912 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x1912> */
L318d6:
    s1 = (s1 * s6); /* 0x318d6: vmul.f32 s1, s1, s6 */
    s0 = s2; /* 0x318da: vmov.f32 s0, s2 */
    s0 = s0 + (s1 * s4); /* 0x318de: vmla.f32 s0, s1, s4 */
    s0 = (s0 * s0); /* 0x318e2: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318e6: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318ea: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318ee: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318f2: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318f6: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318fa: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318fe: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31902: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31906: vmul.f32 s0, s0, s0 */
    s0 = (s2 - s0); /* 0x3190a: vsub.f32 s0, s2, s0 */
    s0 = (s0 * s3); /* 0x3190e: vmul.f32 s0, s0, s3 */
L31912:
    *(float *)(r1 + (0)) = s0; /* 0x31912: vstr s0, [r1] */
L31916:
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x31916: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x31918: cmp r0, #0x4 */
    if (n != v) { goto L31810; } /* 0x3191a: blt.w 0x31810 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x1810> */
    r1 = (uintptr_t)((uint8_t *)state + 652); /* 0x3191e: ldr r1, [pc, #0x3fc] */
    r2 = 0x90; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x31920: movs r2, #0x90 */
    r8 = r1; /* 0x31922: mov r8, r1 */
    r0 = r8 + (0x10); /* 0x31924: add.w r0, r8, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x31928: bl 0x300b2 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0xb2> */
    s0 = *(float *)(sp + (0)); /* 0x3192c: vldr s0, [sp] */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 2052); /* 0x31930: ldr r1, [pc, #0x3ec] */
    r0 = 0x27; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x31932: movs r0, #0x27 */
    *(float *)(r8 + (12)) = s0; /* 0x31934: vstr s0, [r8, #12] */
    s0 = *(float *)(sp + (4)); /* 0x31938: vldr s0, [sp, #4] */
    *(float *)(r8 + (8)) = s0; /* 0x3193c: vstr s0, [r8, #8] */
    s0 = *(float *)(sp + (8)); /* 0x31940: vldr s0, [sp, #8] */
    *(float *)(r8 + (4)) = s0; /* 0x31944: vstr s0, [r8, #4] */
    s0 = *(float *)(sp + (12)); /* 0x31948: vldr s0, [sp, #12] */
    *(float *)(r8 + (0)) = s0; /* 0x3194c: vstr s0, [r8] */
L31950:
    r3 = r1 + ((r0 << 2)); /* 0x31950: add.w r3, r1, r0, lsl #2 */
    r2 = r8 + ((r0 << 2)); /* 0x31954: add.w r2, r8, r0, lsl #2 */
    s2 = *(float *)(r3 + (0)); /* 0x31958: vldr s2, [r3] */
    s3 = *(float *)(r2 + (0)); /* 0x3195c: vldr s3, [r2] */
    s0 = *(float *)(r3 + (-4)); /* 0x31960: vldr s0, [r3, #-4] */
    s1 = *(float *)(r2 + (-4)); /* 0x31964: vldr s1, [r2, #-4] */
    s16 = s16 + (s2 * s3); /* 0x31968: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x3196c: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x3196e: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x31972: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L31950; } /* 0x31976: bgt 0x31950 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x1950> */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31978: ldr r0, [pc, #0x3a8] */
    s0 = 5.000000e+00f; /* 0x3197a: vmov.f32 s0, #5.000000e+00 */
    s0 = (s16 * s0); /* 0x3197e: vmul.f32 s0, s16, s0 */
    *(float *)(r0 + (4)) = s21; /* 0x31982: vstr s21, [r0, #4] */
    s1 = *(float *)(r0 + (28)); /* 0x31986: vldr s1, [r0, #28] */
    r0 = (uintptr_t)((uint8_t *)state + 304); /* 0x3198a: ldr r0, [pc, #0x39c] */
    s1 = (s0 * s1); /* 0x3198c: vmul.f32 s1, s0, s1 */
    *(float *)(r0 + (0)) = s1; /* 0x31990: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31994: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x31996: vldr s0, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x3199a: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x3199e: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x319a0: vmul.f32 s0, s1, s0 */
    s2 = *(float *)(r0 + (4)); /* 0x319a4: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x319a8: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x319ac: subs r0, #0xc */
    s0 = s0 + (s2 * s3); /* 0x319ae: vmla.f32 s0, s2, s3 */
    s5 = *(float *)(r0 + (8)); /* 0x319b2: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x319b6: ldr r0, [pc, #0x374] */
    s6 = *(float *)(r0 + (0)); /* 0x319b8: vldr s6, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 316); /* 0x319bc: ldr r0, [pc, #0x370] */
    s0 = s0 + (s4 * s5); /* 0x319be: vmla.f32 s0, s4, s5 */
    s3 = *(float *)(r0 + (4)); /* 0x319c2: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x319c6: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x319ca: ldr r0, [pc, #0x360] */
    s0 = s0 - (s3 * s6); /* 0x319cc: vmls.f32 s0, s3, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x319d0: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 316); /* 0x319d4: ldr r0, [pc, #0x358] */
    s0 = s0 - (s4 * s5); /* 0x319d6: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x319da: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x319de: subs r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x319e0: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x319e4: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x319e8: adds r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x319ea: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x319ee: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x319f2: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x319f4: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x319f8: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x319fa: vldr s1, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x319fe: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31a02: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x31a04: vmul.f32 s1, s0, s1 */
    s2 = *(float *)(r0 + (4)); /* 0x31a08: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31a0c: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31a10: subs r0, #0xc */
    s1 = s1 + (s2 * s3); /* 0x31a12: vmla.f32 s1, s2, s3 */
    s5 = *(float *)(r0 + (8)); /* 0x31a16: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x31a1a: ldr r0, [pc, #0x318] */
    s6 = *(float *)(r0 + (0)); /* 0x31a1c: vldr s6, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 352); /* 0x31a20: ldr r0, [pc, #0x314] */
    s1 = s1 + (s4 * s5); /* 0x31a22: vmla.f32 s1, s4, s5 */
    s3 = *(float *)(r0 + (4)); /* 0x31a26: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31a2a: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x31a2e: ldr r0, [pc, #0x304] */
    s1 = s1 - (s3 * s6); /* 0x31a30: vmls.f32 s1, s3, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31a34: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 352); /* 0x31a38: ldr r0, [pc, #0x2fc] */
    s1 = s1 - (s4 * s5); /* 0x31a3a: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31a3e: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31a42: subs r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31a44: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31a48: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31a4c: adds r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31a4e: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31a52: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31a56: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x31a58: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31a5c: subs r0, #0xc */
    s2 = *(float *)(r0 + (0)); /* 0x31a5e: vldr s2, [r0] */
    s0 = *(float *)(r0 + (4)); /* 0x31a62: vldr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31a66: adds r0, #0xc */
    s2 = (s1 * s2); /* 0x31a68: vmul.f32 s2, s1, s2 */
    s3 = *(float *)(r0 + (4)); /* 0x31a6c: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31a70: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31a74: subs r0, #0xc */
    s2 = s2 + (s3 * s0); /* 0x31a76: vmla.f32 s2, s3, s0 */
    s5 = *(float *)(r0 + (8)); /* 0x31a7a: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 80); /* 0x31a7e: ldr r0, [pc, #0x2bc] */
    s6 = *(float *)(r0 + (0)); /* 0x31a80: vldr s6, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 388); /* 0x31a84: ldr r0, [pc, #0x2b8] */
    s2 = s2 + (s4 * s5); /* 0x31a86: vmla.f32 s2, s4, s5 */
    s0 = *(float *)(r0 + (4)); /* 0x31a8a: vldr s0, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31a8e: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 80); /* 0x31a92: ldr r0, [pc, #0x2a8] */
    s2 = s2 - (s0 * s6); /* 0x31a94: vmls.f32 s2, s0, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31a98: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 388); /* 0x31a9c: ldr r0, [pc, #0x2a0] */
    s2 = s2 - (s4 * s5); /* 0x31a9e: vmls.f32 s2, s4, s5 */
    *(float *)(r0 + (0)) = s2; /* 0x31aa2: vstr s2, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31aa6: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31aa8: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31aac: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31ab0: adds r0, #0xc */
    *(float *)(r0 + (8)) = s0; /* 0x31ab2: vstr s0, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31ab6: vstr s2, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31aba: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s2; /* 0x31abc: vstr s2, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31ac0: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x31ac2: vldr s0, [r0] */
    s1 = *(float *)(r0 + (4)); /* 0x31ac6: vldr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31aca: adds r0, #0xc */
    s0 = (s2 * s0); /* 0x31acc: vmul.f32 s0, s2, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x31ad0: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31ad4: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31ad8: subs r0, #0xc */
    s0 = s0 + (s3 * s1); /* 0x31ada: vmla.f32 s0, s3, s1 */
    s5 = *(float *)(r0 + (8)); /* 0x31ade: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 88); /* 0x31ae2: ldr r0, [pc, #0x260] */
    s6 = *(float *)(r0 + (0)); /* 0x31ae4: vldr s6, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 424); /* 0x31ae8: ldr r0, [pc, #0x25c] */
    s0 = s0 + (s4 * s5); /* 0x31aea: vmla.f32 s0, s4, s5 */
    s1 = *(float *)(r0 + (4)); /* 0x31aee: vldr s1, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31af2: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 88); /* 0x31af6: ldr r0, [pc, #0x24c] */
    s0 = s0 - (s1 * s6); /* 0x31af8: vmls.f32 s0, s1, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31afc: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 424); /* 0x31b00: ldr r0, [pc, #0x244] */
    s0 = s0 - (s4 * s5); /* 0x31b02: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x31b06: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31b0a: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31b0c: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31b10: vstr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31b14: adds r0, #0xc */
    *(float *)(r0 + (8)) = s1; /* 0x31b16: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31b1a: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31b1e: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x31b20: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31b24: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x31b26: vldr s1, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x31b2a: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31b2e: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x31b30: vmul.f32 s1, s0, s1 */
    s2 = *(float *)(r0 + (4)); /* 0x31b34: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31b38: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31b3c: subs r0, #0xc */
    s1 = s1 + (s2 * s3); /* 0x31b3e: vmla.f32 s1, s2, s3 */
    s5 = *(float *)(r0 + (8)); /* 0x31b42: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x31b46: ldr r0, [pc, #0x204] */
    s6 = *(float *)(r0 + (0)); /* 0x31b48: vldr s6, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 460); /* 0x31b4c: ldr r0, [pc, #0x200] */
    s1 = s1 + (s4 * s5); /* 0x31b4e: vmla.f32 s1, s4, s5 */
    s3 = *(float *)(r0 + (4)); /* 0x31b52: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31b56: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x31b5a: ldr r0, [pc, #0x1f0] */
    s1 = s1 - (s3 * s6); /* 0x31b5c: vmls.f32 s1, s3, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31b60: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 460); /* 0x31b64: ldr r0, [pc, #0x1e8] */
    s1 = s1 - (s4 * s5); /* 0x31b66: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31b6a: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31b6e: subs r0, #0xc */
    r1 = (uintptr_t)((uint8_t *)state + 520); /* 0x31b70: ldr r1, [pc, #0x1e8] */
    *(float *)(r0 + (8)) = s2; /* 0x31b72: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31b76: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31b7a: adds r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31b7c: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31b80: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31b84: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x31b86: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31b8a: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x31b8c: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31b90: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31b94: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x31b96: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x31b9a: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31b9e: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31ba2: subs r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x31ba4: vmla.f32 s0, s3, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x31ba8: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 104); /* 0x31bac: ldr r0, [pc, #0x1a4] */
    s0 = s0 + (s4 * s5); /* 0x31bae: vmla.f32 s0, s4, s5 */
    s4 = *(float *)(r0 + (0)); /* 0x31bb2: vldr s4, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 496); /* 0x31bb6: ldr r0, [pc, #0x1a0] */
    s2 = *(float *)(r0 + (4)); /* 0x31bb8: vldr s2, [r0, #4] */
    s0 = s0 - (s2 * s4); /* 0x31bbc: vmls.f32 s0, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x31bc0: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 104); /* 0x31bc4: ldr r0, [pc, #0x18c] */
    s5 = *(float *)(r0 + (4)); /* 0x31bc6: vldr s5, [r0, #4] */
    r0 = r1 - (0xc); /* 0x31bca: sub.w r0, r1, #0xc */
    r2 = r0 - (0xc); /* 0x31bce: sub.w r2, r0, #0xc */
    s0 = s0 - (s4 * s5); /* 0x31bd2: vmls.f32 s0, s4, s5 */
    *(float *)(r2 + (0)) = s0; /* 0x31bd6: vstr s0, [r2] */
    r2 = r0 - (0x18); /* 0x31bda: sub.w r2, r0, #0x18 */
    *(float *)(r2 + (8)) = s3; /* 0x31bde: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x31be2: vstr s1, [r2, #4] */
    r2 = r0 - (0xc); /* 0x31be6: sub.w r2, r0, #0xc */
    *(float *)(r2 + (8)) = s2; /* 0x31bea: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x31bee: vstr s0, [r2, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x31bf2: vstr s0, [r1] */
    s1 = *(float *)(r0 + (0)); /* 0x31bf6: vldr s1, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x31bfa: vldr s3, [r0, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x31bfe: vldr s2, [r1, #4] */
    s1 = (s0 * s1); /* 0x31c02: vmul.f32 s1, s0, s1 */
    s4 = *(float *)(r0 + (8)); /* 0x31c06: vldr s4, [r0, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 112); /* 0x31c0a: ldr r2, [pc, #0x154] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31c0c: adds r0, #0x18 */
    s1 = s1 + (s2 * s3); /* 0x31c0e: vmla.f32 s1, s2, s3 */
    s3 = *(float *)(r1 + (8)); /* 0x31c12: vldr s3, [r1, #8] */
    s5 = *(float *)(r2 + (4)); /* 0x31c16: vldr s5, [r2, #4] */
    s1 = s1 + (s3 * s4); /* 0x31c1a: vmla.f32 s1, s3, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31c1e: vldr s4, [r2] */
    s3 = *(float *)(r0 + (4)); /* 0x31c22: vldr s3, [r0, #4] */
    s1 = s1 - (s3 * s4); /* 0x31c26: vmls.f32 s1, s3, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x31c2a: vldr s4, [r0, #8] */
    s1 = s1 - (s4 * s5); /* 0x31c2e: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31c32: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s2; /* 0x31c36: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x31c3a: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x31c3e: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31c42: vstr s1, [r0, #4] */
    r1 = r0 + (0x18); /* 0x31c46: add.w r1, r0, #0x18 */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31c4a: adds r0, #0xc */
    *(float *)(r1 + (0)) = s1; /* 0x31c4c: vstr s1, [r1] */
    s0 = *(float *)(r0 + (0)); /* 0x31c50: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31c54: vldr s2, [r0, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x31c58: vldr s3, [r1, #4] */
    s0 = (s1 * s0); /* 0x31c5c: vmul.f32 s0, s1, s0 */
    s4 = *(float *)(r0 + (8)); /* 0x31c60: vldr s4, [r0, #8] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31c64: adds r0, #0x18 */
    flags_add(r2, 0x8, &n, &z, &c, &v); r2 = r2 + (0x8); /* 0x31c66: adds r2, #0x8 */
    s0 = s0 + (s3 * s2); /* 0x31c68: vmla.f32 s0, s3, s2 */
    s2 = *(float *)(r1 + (8)); /* 0x31c6c: vldr s2, [r1, #8] */
    s0 = s0 + (s2 * s4); /* 0x31c70: vmla.f32 s0, s2, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31c74: vldr s4, [r2] */
    s2 = *(float *)(r0 + (4)); /* 0x31c78: vldr s2, [r0, #4] */
    s5 = *(float *)(r2 + (4)); /* 0x31c7c: vldr s5, [r2, #4] */
    flags_add(r2, 0x8, &n, &z, &c, &v); r2 = r2 + (0x8); /* 0x31c80: adds r2, #0x8 */
    s0 = s0 - (s2 * s4); /* 0x31c82: vmls.f32 s0, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x31c86: vldr s4, [r0, #8] */
    s0 = s0 - (s4 * s5); /* 0x31c8a: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x31c8e: vstr s0, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x31c92: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31c96: vstr s1, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x31c9a: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31c9e: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31ca2: adds r0, #0x18 */
    r1 = r0 - (0xc); /* 0x31ca4: sub.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s0; /* 0x31ca8: vstr s0, [r0] */
    s1 = *(float *)(r1 + (0)); /* 0x31cac: vldr s1, [r1] */
    s2 = *(float *)(r1 + (4)); /* 0x31cb0: vldr s2, [r1, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x31cb4: vldr s3, [r0, #4] */
    s1 = (s0 * s1); /* 0x31cb8: vmul.f32 s1, s0, s1 */
    s4 = *(float *)(r1 + (8)); /* 0x31cbc: vldr s4, [r1, #8] */
    r1 = r0 + (0xc); /* 0x31cc0: add.w r1, r0, #0xc */
    s5 = *(float *)(r2 + (4)); /* 0x31cc4: vldr s5, [r2, #4] */
    s1 = s1 + (s3 * s2); /* 0x31cc8: vmla.f32 s1, s3, s2 */
    s2 = *(float *)(r0 + (8)); /* 0x31ccc: vldr s2, [r0, #8] */
    s1 = s1 + (s2 * s4); /* 0x31cd0: vmla.f32 s1, s2, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31cd4: vldr s4, [r2] */
    s2 = *(float *)(r1 + (4)); /* 0x31cd8: vldr s2, [r1, #4] */
    s1 = s1 - (s2 * s4); /* 0x31cdc: vmls.f32 s1, s2, s4 */
    s4 = *(float *)(r1 + (8)); /* 0x31ce0: vldr s4, [r1, #8] */
    s1 = s1 - (s4 * s5); /* 0x31ce4: vmls.f32 s1, s4, s5 */
    *(float *)(r1 + (0)) = s1; /* 0x31ce8: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x31cec: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31cf0: vstr s0, [r0, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x31cf4: vstr s2, [r1, #8] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x31cf8: adds r0, #0x24 */
    *(float *)(r1 + (4)) = s1; /* 0x31cfa: vstr s1, [r1, #4] */
    r1 = r0 - (0xc); /* 0x31cfe: sub.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s1; /* 0x31d02: vstr s1, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x31d06: vldr s0, [r1] */
    s2 = *(float *)(r1 + (4)); /* 0x31d0a: vldr s2, [r1, #4] */
    s3 = (s1 * s0); /* 0x31d0e: vmul.f32 s3, s1, s0 */
    s0 = *(float *)(r0 + (4)); /* 0x31d12: vldr s0, [r0, #4] */
    s3 = s3 + (s0 * s2); /* 0x31d16: vmla.f32 s3, s0, s2 */
    goto L31d64; /* 0x31d1a: b 0x31d64 <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x1d64> */
L31d64:
    s4 = *(float *)(r1 + (8)); /* 0x31d64: vldr s4, [r1, #8] */
    s2 = *(float *)(r0 + (8)); /* 0x31d68: vldr s2, [r0, #8] */
    flags_add(r2, 0x8, &n, &z, &c, &v); r2 = r2 + (0x8); /* 0x31d6c: adds r2, #0x8 */
    r1 = r0 + (0xc); /* 0x31d6e: add.w r1, r0, #0xc */
    s3 = s3 + (s2 * s4); /* 0x31d72: vmla.f32 s3, s2, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31d76: vldr s4, [r2] */
    s2 = *(float *)(r1 + (4)); /* 0x31d7a: vldr s2, [r1, #4] */
    s5 = *(float *)(r2 + (4)); /* 0x31d7e: vldr s5, [r2, #4] */
    s3 = s3 - (s2 * s4); /* 0x31d82: vmls.f32 s3, s2, s4 */
    s4 = *(float *)(r1 + (8)); /* 0x31d86: vldr s4, [r1, #8] */
    s3 = s3 - (s4 * s5); /* 0x31d8a: vmls.f32 s3, s4, s5 */
    *(float *)(r1 + (0)) = s3; /* 0x31d8e: vstr s3, [r1] */
    *(float *)(r0 + (8)) = s0; /* 0x31d92: vstr s0, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31d96: vstr s1, [r0, #4] */
    s0 = (s3 * s20); /* 0x31d9a: vmul.f32 s0, s3, s20 */
    *(float *)(r1 + (8)) = s2; /* 0x31d9e: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s3; /* 0x31da2: vstr s3, [r1, #4] */
    *(float *)(r9 + (0)) = s0; /* 0x31da6: vstr s0, [r9] */
    *(float *)(r9 + (4)) = s0; /* 0x31daa: vstr s0, [r9, #4] */
L31dae:
    flags_add(r7, 0x2, &n, &z, &c, &v); r7 = r7 + (0x2); /* 0x31dae: adds r7, r7, #0x2 */
    flags_sub(r7, r10, &n, &z, &c, &v); /* 0x31db0: cmp r7, r10 */
    if (n != v) { goto L314bc; } /* 0x31db2: blt.w 0x314bc <_binary__workspace_AmperoMini_Effects_stock_AMP_38_MesseIVLead1_bin_start+0x14bc> */
    return; /* 0x31dbe: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
