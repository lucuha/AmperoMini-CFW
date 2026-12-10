/* C transcription of AMP/42_RectorDualV.bin. SHA-256: 0580347702582e06d0e2e43458dfd1ac210d81572705f22f1973cf25ea1cbfa7. */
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

static float state[217];

static const float stock_constants[] = {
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
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x321ba: ldr r0, [pc, #0x100] */
    s0 = 8.000000e+00f; /* 0x321bc: vmov.f32 s0, #8.000000e+00 */
    s18 = 2.000000e+01f; /* 0x321c4: vmov.f32 s18, #2.000000e+01 */
    s1 = *(float *)(r0 + (28)); /* 0x321c8: vldr s1, [r0, #28] */
    s0 = (s1 * s0); /* 0x321cc: vmul.f32 s0, s1, s0 */
    s16 = -s1; /* 0x321d0: vneg.f32 s16, s1 */
    s1 = (s0 / s18); /* 0x321d4: vdiv.f32 s1, s0, s18 */
    s0 = 1.000000e+01f; /* 0x321d8: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x321dc: bl 0x30418 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x418> */
    s1 = (s16 / s18); /* 0x321e0: vdiv.f32 s1, s16, s18 */
    s17 = s0; /* 0x321e4: vmov.f32 s17, s0 */
    s0 = 1.000000e+01f; /* 0x321e8: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x321ec: bl 0x30418 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x418> */
    s16 = s0; /* 0x321f0: vmov.f32 s16, s0 */
    s0 = 0x1.23ca620000000p-4f; /* 0x321f4: vldr s0, [pc, #200] */
    s0 = stock_lfo_tan(s0); /* 0x321f8: bl 0x30c0c <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0xc0c> */
    s2 = s0; /* 0x321fc: vmov.f32 s2, s0 */
    s0 = 0x1.d2dd6a0000000p-8f; /* 0x32200: vldr s0, [pc, #192] */
    s18 = s2; /* 0x32204: vmov.f32 s18, s2 */
    s0 = stock_lfo_tan(s0); /* 0x32208: bl 0x30c0c <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0xc0c> */
    s1 = 1.000000e+00f; /* 0x3220c: vmov.f32 s1, #1.000000e+00 */
    s2 = 2.000000e+00f; /* 0x32210: vmov.f32 s2, #2.000000e+00 */
    s3 = (s1 / s16); /* 0x32214: vdiv.f32 s3, s1, s16 */
    s6 = (s17 + s1); /* 0x32218: vadd.f32 s6, s17, s1 */
    s5 = (s16 + s1); /* 0x3221c: vadd.f32 s5, s16, s1 */
    r0 = (uintptr_t)((uint8_t *)state + 332); /* 0x32220: ldr r0, [pc, #0xa4] */
    r1 = (uintptr_t)((uint8_t *)state + 72); /* 0x32222: ldr r1, [pc, #0xa8] */
    s4 = (s1 / s17); /* 0x32224: vdiv.f32 s4, s1, s17 */
    s10 = (s3 + s1); /* 0x32228: vadd.f32 s10, s3, s1 */
    s7 = (s2 / s6); /* 0x3222c: vdiv.f32 s7, s2, s6 */
    s3 = (s4 + s1); /* 0x32230: vadd.f32 s3, s4, s1 */
    s4 = s1; /* 0x32234: vmov.f32 s4, s1 */
    s9 = (s2 / s5); /* 0x32238: vdiv.f32 s9, s2, s5 */
    s5 = s1; /* 0x3223c: vmov.f32 s5, s1 */
    s8 = (s2 / s10); /* 0x32240: vdiv.f32 s8, s2, s10 */
    s10 = (s18 + s7); /* 0x32244: vadd.f32 s10, s18, s7 */
    s7 = (s18 - s7); /* 0x32248: vsub.f32 s7, s18, s7 */
    s4 = s4 + (s0 * s9); /* 0x3224c: vmla.f32 s4, s0, s9 */
    s5 = -s5 + (s0 * s9); /* 0x32250: vnmls.f32 s5, s0, s9 */
    s6 = (s2 / s3); /* 0x32254: vdiv.f32 s6, s2, s3 */
    s3 = s1; /* 0x32258: vmov.f32 s3, s1 */
    s3 = s3 + (s0 * s8); /* 0x3225c: vmla.f32 s3, s0, s8 */
    s1 = -s1 + (s0 * s8); /* 0x32260: vnmls.f32 s1, s0, s8 */
    s0 = (s10 * s4); /* 0x32264: vmul.f32 s0, s10, s4 */
    s9 = (s18 + s6); /* 0x32268: vadd.f32 s9, s18, s6 */
    s2 = (s18 - s6); /* 0x3226c: vsub.f32 s2, s18, s6 */
    s6 = (s10 * s5); /* 0x32270: vmul.f32 s6, s10, s5 */
    s5 = (s7 * s5); /* 0x32274: vmul.f32 s5, s7, s5 */
    s8 = (s9 * s3); /* 0x32278: vmul.f32 s8, s9, s3 */
    s3 = (s2 * s3); /* 0x3227c: vmul.f32 s3, s2, s3 */
    s6 = s6 + (s7 * s4); /* 0x32280: vmla.f32 s6, s7, s4 */
    s9 = (s9 * s1); /* 0x32284: vmul.f32 s9, s9, s1 */
    s8 = s8 + (s2 * s1); /* 0x32288: vmla.f32 s8, s2, s1 */
    s2 = (s3 / s0); /* 0x3228c: vdiv.f32 s2, s3, s0 */
    s3 = (s5 / s0); /* 0x32290: vdiv.f32 s3, s5, s0 */
    s1 = (s9 / s0); /* 0x32294: vdiv.f32 s1, s9, s0 */
    s4 = (s8 / s0); /* 0x32298: vdiv.f32 s4, s8, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x3229c: vstr s1, [r0] */
    s5 = (s6 / s0); /* 0x322a0: vdiv.f32 s5, s6, s0 */
    *(float *)(r0 + (4)) = s4; /* 0x322a4: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x322a8: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s5; /* 0x322ac: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x322b0: vstr s3, [r1, #4] */
    return; /* 0x322b8: pop {r4, pc} */
}

static void update_tone(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    s1 = 0x1.3333340000000p-4f; /* 0x31e34: vldr s1, [pc, #436] */
    s5 = 0x1.224b040000000p-6f; /* 0x31e38: vldr s5, [pc, #436] */
    s7 = 0x1.fb18900000000p-7f; /* 0x31e3c: vldr s7, [pc, #436] */
    s2 = 0x1.776d2a0000000p-5f; /* 0x31e40: vldr s2, [pc, #436] */
    s17 = 0x1.1c79fe0000000p-6f; /* 0x31e44: vldr s17, [pc, #436] */
    s19 = 0x1.909f600000000p-5f; /* 0x31e48: vldr s19, [pc, #436] */
    s22 = 0x1.d42b260000000p-7f; /* 0x31e4c: vldr s22, [pc, #436] */
    s18 = 0x1.ac49b40000000p-6f; /* 0x31e50: vldr s18, [pc, #436] */
    s20 = 0x1.37d0e40000000p-4f; /* 0x31e54: vldr s20, [pc, #436] */
    s21 = 0x1.2e872c0000000p-4f; /* 0x31e58: vldr s21, [pc, #436] */
    s23 = 0x1.8722d40000000p-6f; /* 0x31e5c: vldr s23, [pc, #436] */
    s11 = 0x1.5cdc2c0000000p-1f; /* 0x31e60: vldr s11, [pc, #436] */
    s13 = 0x1.f1f86e0000000p+0f; /* 0x31e64: vldr s13, [pc, #436] */
    s15 = 0x1.d8a6980000000p+0f; /* 0x31e68: vldr s15, [pc, #436] */
    s16 = 0x1.2a38860000000p-1f; /* 0x31e6c: vldr s16, [pc, #436] */
    s14 = 3.000000e+00f; /* 0x31e70: vmov.f32 s14, #3.000000e+00 */
    s24 = 0x1.1bc17a0000000p+0f; /* 0x31e74: vldr s24, [pc, #432] */
    s3 = 0x1.d0b4fa0000000p-6f; /* 0x31e78: vldr s3, [pc, #432] */
    s27 = 0x1.721f420000000p+1f; /* 0x31e7c: vldr s27, [pc, #432] */
    s4 = 0x1.14ba3e0000000p-7f; /* 0x31e80: vldr s4, [pc, #432] */
    s25 = 0x1.448cfc0000000p-7f; /* 0x31e84: vldr s25, [pc, #432] */
    s26 = 0x1.8d973e0000000p+1f; /* 0x31e88: vldr s26, [pc, #432] */
    s28 = 0x1.b8cb980000000p-6f; /* 0x31e8c: vldr s28, [pc, #432] */
    s29 = 0x1.c9a3000000000p-1f; /* 0x31e90: vldr s29, [pc, #432] */
    s12 = 0x1.99999a0000000p-6f; /* 0x31e94: vldr s12, [pc, #432] */
    s6 = 0x1.1716880000000p-6f; /* 0x31e98: vldr s6, [pc, #432] */
    s8 = 0x1.8e605a0000000p-5f; /* 0x31e9c: vldr s8, [pc, #432] */
    s9 = 0x1.7a1ee60000000p-5f; /* 0x31ea0: vldr s9, [pc, #432] */
    s30 = 0x1.dd27380000000p-7f; /* 0x31ea4: vldr s30, [pc, #432] */
    s31 = 0x1.d078060000000p-12f; /* 0x31ea8: vldr s31, [pc, #432] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31eac: ldr r0, [pc, #0x1b0] */
    s0 = *(float *)(r0 + (52)); /* 0x31eae: vldr s0, [r0, #52] */
    s10 = (s0 * s1); /* 0x31eb2: vmul.f32 s10, s0, s1 */
    s1 = *(float *)(r0 + (44)); /* 0x31eb6: vldr s1, [r0, #44] */
    s3 = (s0 * s3); /* 0x31eba: vmul.f32 s3, s0, s3 */
    s2 = (s0 * s2); /* 0x31ebe: vmul.f32 s2, s0, s2 */
    s24 = (s1 * s24); /* 0x31ec2: vmul.f32 s24, s1, s24 */
    s27 = (s1 * s27); /* 0x31ec6: vmul.f32 s27, s1, s27 */
    s3 = s3 - (s1 * s26); /* 0x31eca: vmls.f32 s3, s1, s26 */
    s2 = s2 - (s1 * s5); /* 0x31ece: vmls.f32 s2, s1, s5 */
    s24 = s24 - (s0 * s25); /* 0x31ed2: vmls.f32 s24, s0, s25 */
    s25 = *(float *)(r0 + (60)); /* 0x31ed6: vldr s25, [r0, #60] */
    s27 = s27 - (s0 * s28); /* 0x31eda: vmls.f32 s27, s0, s28 */
    s4 = (s0 * s4); /* 0x31ede: vmul.f32 s4, s0, s4 */
    s26 = (s10 * s25); /* 0x31ee2: vmul.f32 s26, s10, s25 */
    s11 = (s1 * s11); /* 0x31ee6: vmul.f32 s11, s1, s11 */
    s2 = s2 + (s25 * s21); /* 0x31eea: vmla.f32 s2, s25, s21 */
    s4 = s4 - (s1 * s29); /* 0x31eee: vmls.f32 s4, s1, s29 */
    s26 = s26 - (s0 * s19); /* 0x31ef2: vmls.f32 s26, s0, s19 */
    s19 = (s1 * s7); /* 0x31ef6: vmul.f32 s19, s1, s7 */
    s24 = s24 + (s11 * s0); /* 0x31efa: vmla.f32 s24, s11, s0 */
    s14 = (s1 * s14); /* 0x31efe: vmul.f32 s14, s1, s14 */
    s12 = (s0 * s12); /* 0x31f02: vmul.f32 s12, s0, s12 */
    s19 = s19 - (s0 * s22); /* 0x31f06: vmls.f32 s19, s0, s22 */
    s26 = s26 - (s25 * s20); /* 0x31f0a: vmls.f32 s26, s25, s20 */
    s20 = (s1 * s5); /* 0x31f0e: vmul.f32 s20, s1, s5 */
    s5 = (s1 * s13); /* 0x31f12: vmul.f32 s5, s1, s13 */
    s13 = (s1 * s15); /* 0x31f16: vmul.f32 s13, s1, s15 */
    s15 = (s1 * s16); /* 0x31f1a: vmul.f32 s15, s1, s16 */
    s20 = s20 + (s0 * s17); /* 0x31f1e: vmla.f32 s20, s0, s17 */
    s26 = s26 - (s5 * s0); /* 0x31f22: vmls.f32 s26, s5, s0 */
    s3 = s3 - (s5 * s0); /* 0x31f26: vmls.f32 s3, s5, s0 */
    s19 = s19 - (s25 * s23); /* 0x31f2a: vmls.f32 s19, s25, s23 */
    s27 = s27 + (s13 * s0); /* 0x31f2e: vmla.f32 s27, s13, s0 */
    s5 = (s0 * s0); /* 0x31f32: vmul.f32 s5, s0, s0 */
    s20 = s20 + (s25 * s18); /* 0x31f36: vmla.f32 s20, s25, s18 */
    s4 = s4 - (s15 * s0); /* 0x31f3a: vmls.f32 s4, s15, s0 */
    s2 = s2 + (s13 * s0); /* 0x31f3e: vmla.f32 s2, s13, s0 */
    s19 = s19 - (s15 * s0); /* 0x31f42: vmls.f32 s19, s15, s0 */
    s26 = s26 - (s14 * s25); /* 0x31f46: vmls.f32 s26, s14, s25 */
    s24 = s24 - (s5 * s6); /* 0x31f4a: vmls.f32 s24, s5, s6 */
    s20 = s20 + (s11 * s0); /* 0x31f4e: vmla.f32 s20, s11, s0 */
    s3 = s3 + (s5 * s8); /* 0x31f52: vmla.f32 s3, s5, s8 */
    s27 = s27 - (s5 * s9); /* 0x31f56: vmls.f32 s27, s5, s9 */
    s2 = s2 + (s14 * s25); /* 0x31f5a: vmla.f32 s2, s14, s25 */
    s19 = s19 - (s1 * s25); /* 0x31f5e: vmls.f32 s19, s1, s25 */
    s26 = s26 - (s1 * s7); /* 0x31f62: vmls.f32 s26, s1, s7 */
    s20 = s20 + (s1 * s25); /* 0x31f66: vmla.f32 s20, s1, s25 */
    s0 = 0x1.95ad400000000p-12f; /* 0x31f6a: vldr s0, [pc, #248] */
    r0 = (uintptr_t)((uint8_t *)state + 284); /* 0x31f6e: ldr r0, [pc, #0x108] */
    s2 = s2 - (s10 * s25); /* 0x31f70: vmls.f32 s2, s10, s25 */
    s19 = s19 + (s12 * s25); /* 0x31f74: vmla.f32 s19, s12, s25 */
    s26 = s26 + (s5 * s8); /* 0x31f78: vmla.f32 s26, s5, s8 */
    s20 = s20 - (s12 * s25); /* 0x31f7c: vmls.f32 s20, s12, s25 */
    s4 = s4 + (s5 * s30); /* 0x31f80: vmla.f32 s4, s5, s30 */
    s13 = 0x1.da64700000000p-6f; /* 0x31f84: vldr s13, [pc, #224] */
    s2 = s2 - (s5 * s9); /* 0x31f88: vmls.f32 s2, s5, s9 */
    s19 = s19 + (s5 * s30); /* 0x31f8c: vmla.f32 s19, s5, s30 */
    r1 = r0 - (0x10); /* 0x31f90: sub.w r1, r0, #0x10 */
    s20 = s20 - (s5 * s6); /* 0x31f94: vmls.f32 s20, s5, s6 */
    s5 = (s26 - s0); /* 0x31f98: vsub.f32 s5, s26, s0 */
    s15 = 0x1.4242820000000p-4f; /* 0x31f9c: vldr s15, [pc, #204] */
    s2 = (s2 - s31); /* 0x31fa0: vsub.f32 s2, s2, s31 */
    s16 = 0x1.2303180000000p-4f; /* 0x31fa4: vldr s16, [pc, #200] */
    s0 = (s19 + s0); /* 0x31fa8: vadd.f32 s0, s19, s0 */
    s6 = (s20 + s31); /* 0x31fac: vadd.f32 s6, s20, s31 */
    s11 = 0x1.5d51f60000000p-6f; /* 0x31fb0: vldr s11, [pc, #192] */
    s1 = (s24 + s13); /* 0x31fb4: vadd.f32 s1, s24, s13 */
    *(float *)(r1 + (0)) = s6; /* 0x31fb8: vstr s6, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x31fbc: vstr s5, [r1, #4] */
    s3 = (s3 - s15); /* 0x31fc0: vsub.f32 s3, s3, s15 */
    *(float *)(r1 + (8)) = s2; /* 0x31fc4: vstr s2, [r1, #8] */
    s7 = (s27 + s16); /* 0x31fc8: vadd.f32 s7, s27, s16 */
    *(float *)(r1 + (12)) = s0; /* 0x31fcc: vstr s0, [r1, #12] */
    s4 = (s4 - s11); /* 0x31fd0: vsub.f32 s4, s4, s11 */
    *(float *)(r0 + (0)) = s1; /* 0x31fd4: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x31fd8: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x31fdc: vstr s7, [r0, #8] */
    *(float *)(r0 + (12)) = s4; /* 0x31fe0: vstr s4, [r0, #12] */
    return; /* 0x31fe8: bx lr */
}

static void update_fixed_tone(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x32080: ldr r0, [pc, #0xdc] */
    r1 = 0x3e99999au; /* 0x32082: ldr r1, [pc, #0xd8] */
    s0 = *(float *)(r0 + (20)); /* 0x32084: vldr s0, [r0, #20] */
    r0 = to_bits(s0); /* 0x32088: vmov r0, s0 */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x3208c: cmp r0, r1 */
    if (n != v) { s0 = 0x1.3333340000000p-2f; } /* 0x32090: vldrlt s0, [pc, #208] */
    s1 = (s0 * s0); /* 0x32094: vmul.f32 s1, s0, s0 */
    s6 = 0x1.137a6a0000000p-1f; /* 0x32098: vldr s6, [pc, #216] */
    s7 = -0x1.0dc3160000000p-1f; /* 0x3209c: vldr s7, [pc, #216] */
    s2 = -0x1.df1bce0000000p+0f; /* 0x320a0: vldr s2, [pc, #196] */
    s8 = -0x1.137a6a0000000p-1f; /* 0x320a4: vldr s8, [pc, #212] */
    s3 = 0x1.8818760000000p-1f; /* 0x320a8: vldr s3, [pc, #192] */
    s4 = 0x1.0dc3160000000p-1f; /* 0x320ac: vldr s4, [pc, #208] */
    s6 = (s1 * s6); /* 0x320b0: vmul.f32 s6, s1, s6 */
    s5 = 0x1.b0f9680000000p-4f; /* 0x320b4: vldr s5, [pc, #184] */
    s7 = (s1 * s7); /* 0x320b8: vmul.f32 s7, s1, s7 */
    s20 = 0x1.fd50720000000p-1f; /* 0x320bc: vldr s20, [pc, #196] */
    s2 = (s1 * s2); /* 0x320c0: vmul.f32 s2, s1, s2 */
    s8 = (s1 * s8); /* 0x320c4: vmul.f32 s8, s1, s8 */
    s16 = 0x1.1699fe0000000p-1f; /* 0x320c8: vldr s16, [pc, #200] */
    s3 = (s1 * s3); /* 0x320cc: vmul.f32 s3, s1, s3 */
    s4 = (s1 * s4); /* 0x320d0: vmul.f32 s4, s1, s4 */
    s19 = 0x1.df38820000000p+0f; /* 0x320d4: vldr s19, [pc, #176] */
    s9 = 0x1.0a92ec0000000p-1f; /* 0x320d8: vldr s9, [pc, #188] */
    s5 = (s1 * s5); /* 0x320dc: vmul.f32 s5, s1, s5 */
    s18 = 0x1.8ac8020000000p-1f; /* 0x320e0: vldr s18, [pc, #168] */
    s10 = 0x1.1678ce0000000p-1f; /* 0x320e4: vldr s10, [pc, #180] */
    s1 = s1 - (s0 * s20); /* 0x320e8: vmls.f32 s1, s0, s20 */
    s17 = 0x1.b2c45e0000000p-4f; /* 0x320ec: vldr s17, [pc, #160] */
    s11 = 0x1.0ab41c0000000p-1f; /* 0x320f0: vldr s11, [pc, #172] */
    s6 = s6 - (s0 * s16); /* 0x320f4: vmls.f32 s6, s0, s16 */
    s2 = s2 + (s0 * s19); /* 0x320f8: vmla.f32 s2, s0, s19 */
    s7 = s7 + (s0 * s9); /* 0x320fc: vmla.f32 s7, s0, s9 */
    r0 = (uintptr_t)((uint8_t *)state + 156); /* 0x32100: ldr r0, [pc, #0xb0] */
    s12 = 0x1.0eb0a80000000p-6f; /* 0x32102: vldr s12, [pc, #160] */
    s3 = s3 - (s0 * s18); /* 0x32106: vmls.f32 s3, s0, s18 */
    s8 = s8 + (s0 * s10); /* 0x3210a: vmla.f32 s8, s0, s10 */
    s5 = s5 - (s0 * s17); /* 0x3210e: vmls.f32 s5, s0, s17 */
    s4 = s4 - (s0 * s11); /* 0x32112: vmls.f32 s4, s0, s11 */
    s13 = 0x1.f0efba0000000p-10f; /* 0x32116: vldr s13, [pc, #144] */
    s14 = 0x1.0863460000000p-6f; /* 0x3211a: vldr s14, [pc, #144] */
    s0 = (s1 - s12); /* 0x3211e: vsub.f32 s0, s1, s12 */
    *(float *)(r0 + (0)) = s6; /* 0x32122: vstr s6, [r0] */
    s15 = 0x1.8c19b20000000p-10f; /* 0x32126: vldr s15, [pc, #136] */
    *(float *)(r0 + (4)) = s7; /* 0x3212a: vstr s7, [r0, #4] */
    s1 = (s2 - s13); /* 0x3212e: vsub.f32 s1, s2, s13 */
    *(float *)(r0 + (8)) = s8; /* 0x32132: vstr s8, [r0, #8] */
    r1 = r0 + (0x10); /* 0x32136: add.w r1, r0, #0x10 */
    s2 = (s3 + s14); /* 0x3213a: vadd.f32 s2, s3, s14 */
    *(float *)(r0 + (12)) = s4; /* 0x3213e: vstr s4, [r0, #12] */
    s3 = (s5 + s15); /* 0x32142: vadd.f32 s3, s5, s15 */
    *(float *)(r1 + (0)) = s0; /* 0x32146: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x3214a: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x3214e: vstr s2, [r1, #8] */
    *(float *)(r1 + (12)) = s3; /* 0x32152: vstr s3, [r1, #12] */
    return; /* 0x3215a: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    uintptr_t r0 = (uintptr_t)knob, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30f2e: ldr r2, [pc, #0x328] */
    r12 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x30f30: ldr.w r12, [pc, #0x330] */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x30f38: ldrh r1, [r0] */
    r1 = r2 + ((r1 << 2)); /* 0x30f3a: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x30f3e: ldr r2, [pc, #0x31c] */
    s0 = *(float *)(r1 + (0)); /* 0x30f40: vldr s0, [r1] */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 2048); /* 0x30f44: ldr r1, [pc, #0x318] */
    *(float *)(r2 + (20)) = s0; /* 0x30f46: vstr s0, [r2, #20] */
    r3 = *(uint16_t *)(r0 + (2)); /* 0x30f4a: ldrh r3, [r0, #0x2] */
    s1 = *(float *)(r1 + (0)); /* 0x30f4c: vldr s1, [r1] */
    s0 = from_bits(r3); /* 0x30f50: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30f54: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30f58: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (28)) = s0; /* 0x30f5c: vstr s0, [r2, #28] */
    r3 = *(uint16_t *)(r0 + (4)); /* 0x30f60: ldrh r3, [r0, #0x4] */
    s0 = from_bits(r3); /* 0x30f62: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30f66: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30f6a: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (36)) = s0; /* 0x30f6e: vstr s0, [r2, #36] */
    r3 = *(uint16_t *)(r0 + (6)); /* 0x30f72: ldrh r3, [r0, #0x6] */
    r3 = r12 + ((r3 << 2)); /* 0x30f74: add.w r3, r12, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x30f78: vldr s0, [r3] */
    *(float *)(r2 + (44)) = s0; /* 0x30f7c: vstr s0, [r2, #44] */
    r3 = *(uint16_t *)(r0 + (8)); /* 0x30f80: ldrh r3, [r0, #0x8] */
    s0 = from_bits(r3); /* 0x30f82: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30f86: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30f8a: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (52)) = s0; /* 0x30f8e: vstr s0, [r2, #52] */
    r0 = *(uint16_t *)(r0 + (10)); /* 0x30f92: ldrh r0, [r0, #0xa] */
    s0 = 0x0.0p+0f; /* 0x30f94: vldr s0, [pc, #720] */
    s2 = s1; /* 0x30f98: vmov.f32 s2, s1 */
    s1 = from_bits(r0); /* 0x30f9c: vmov s1, r0 */
    r0 = (uintptr_t)((uint8_t *)state + 120); /* 0x30fa0: ldr r0, [pc, #0x2c8] */
    r1 = 0x0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x30fa2: movs r1, #0x0 */
    s1 = (float)to_bits(s1); /* 0x30fa4: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s2); /* 0x30fa8: vmul.f32 s1, s1, s2 */
    *(float *)(r2 + (60)) = s1; /* 0x30fac: vstr s1, [r2, #60] */
    *(float *)(r2 + (0)) = s0; /* 0x30fb0: vstr s0, [r2] */
    *(float *)(r2 + (4)) = s0; /* 0x30fb4: vstr s0, [r2, #4] */
    *(float *)(r2 + (8)) = s0; /* 0x30fb8: vstr s0, [r2, #8] */
    *(float *)(r2 + (12)) = s0; /* 0x30fbc: vstr s0, [r2, #12] */
    *(ScalarWord *)(r0 + (12)) = r1; /* 0x30fc0: str r1, [r0, #0xc] */
    *(ScalarWord *)(r0 + (16)) = r1; /* 0x30fc2: str r1, [r0, #0x10] */
    *(ScalarWord *)(r0 + (20)) = r1; /* 0x30fc4: str r1, [r0, #0x14] */
    *(ScalarWord *)(r0 + (24)) = r1; /* 0x30fc6: str r1, [r0, #0x18] */
    *(ScalarWord *)(r0 + (28)) = r1; /* 0x30fc8: str r1, [r0, #0x1c] */
    *(ScalarWord *)(r0 + (32)) = r1; /* 0x30fca: str r1, [r0, #0x20] */
    *(ScalarWord *)(r0 + (68)) = r1; /* 0x30fcc: str r1, [r0, #0x44] */
    *(ScalarWord *)(r0 + (72)) = r1; /* 0x30fce: str r1, [r0, #0x48] */
    *(ScalarWord *)(r0 + (76)) = r1; /* 0x30fd0: str r1, [r0, #0x4c] */
    *(ScalarWord *)(r0 + (80)) = r1; /* 0x30fd2: str r1, [r0, #0x50] */
    *(ScalarWord *)(r0 + (84)) = r1; /* 0x30fd4: str r1, [r0, #0x54] */
    *(ScalarWord *)(r0 + (88)) = r1; /* 0x30fd6: str r1, [r0, #0x58] */
    *(ScalarWord *)(r0 + (92)) = r1; /* 0x30fd8: str r1, [r0, #0x5c] */
    *(ScalarWord *)(r0 + (96)) = r1; /* 0x30fda: str r1, [r0, #0x60] */
    *(ScalarWord *)(r0 + (124)) = r1; /* 0x30fdc: str r1, [r0, #0x7c] */
    *(ScalarWord *)(r0 + (128)) = r1; /* 0x30fde: str.w r1, [r0, #0x80] */
    *(ScalarWord *)(r0 + (132)) = r1; /* 0x30fe2: str.w r1, [r0, #0x84] */
    *(ScalarWord *)(r0 + (136)) = r1; /* 0x30fe6: str.w r1, [r0, #0x88] */
    *(ScalarWord *)(r0 + (140)) = r1; /* 0x30fea: str.w r1, [r0, #0x8c] */
    *(ScalarWord *)(r0 + (144)) = r1; /* 0x30fee: str.w r1, [r0, #0x90] */
    *(ScalarWord *)(r0 + (180)) = r1; /* 0x30ff2: str.w r1, [r0, #0xb4] */
    *(ScalarWord *)(r0 + (184)) = r1; /* 0x30ff6: str.w r1, [r0, #0xb8] */
    *(ScalarWord *)(r0 + (188)) = r1; /* 0x30ffa: str.w r1, [r0, #0xbc] */
    *(ScalarWord *)(r0 + (192)) = r1; /* 0x30ffe: str.w r1, [r0, #0xc0] */
    *(ScalarWord *)(r0 + (196)) = r1; /* 0x31002: str.w r1, [r0, #0xc4] */
    *(ScalarWord *)(r0 + (200)) = r1; /* 0x31006: str.w r1, [r0, #0xc8] */
    *(ScalarWord *)(r0 + (204)) = r1; /* 0x3100a: str.w r1, [r0, #0xcc] */
    *(ScalarWord *)(r0 + (208)) = r1; /* 0x3100e: str.w r1, [r0, #0xd0] */
    *(ScalarWord *)(r0 + (224)) = r1; /* 0x31012: str.w r1, [r0, #0xe0] */
    *(ScalarWord *)(r0 + (228)) = r1; /* 0x31016: str.w r1, [r0, #0xe4] */
    *(ScalarWord *)(r0 + (232)) = r1; /* 0x3101a: str.w r1, [r0, #0xe8] */
    *(ScalarWord *)(r0 + (236)) = r1; /* 0x3101e: str.w r1, [r0, #0xec] */
    *(ScalarWord *)(r0 + (240)) = r1; /* 0x31022: str.w r1, [r0, #0xf0] */
    *(ScalarWord *)(r0 + (244)) = r1; /* 0x31026: str.w r1, [r0, #0xf4] */
    *(ScalarWord *)(r0 + (260)) = r1; /* 0x3102a: str.w r1, [r0, #0x104] */
    *(ScalarWord *)(r0 + (264)) = r1; /* 0x3102e: str.w r1, [r0, #0x108] */
    *(ScalarWord *)(r0 + (268)) = r1; /* 0x31032: str.w r1, [r0, #0x10c] */
    *(ScalarWord *)(r0 + (272)) = r1; /* 0x31036: str.w r1, [r0, #0x110] */
    *(ScalarWord *)(r0 + (276)) = r1; /* 0x3103a: str.w r1, [r0, #0x114] */
    *(ScalarWord *)(r0 + (280)) = r1; /* 0x3103e: str.w r1, [r0, #0x118] */
    *(ScalarWord *)(r0 + (296)) = r1; /* 0x31042: str.w r1, [r0, #0x128] */
    *(ScalarWord *)(r0 + (300)) = r1; /* 0x31046: str.w r1, [r0, #0x12c] */
    *(ScalarWord *)(r0 + (304)) = r1; /* 0x3104a: str.w r1, [r0, #0x130] */
    *(ScalarWord *)(r0 + (308)) = r1; /* 0x3104e: str.w r1, [r0, #0x134] */
    *(ScalarWord *)(r0 + (312)) = r1; /* 0x31052: str.w r1, [r0, #0x138] */
    *(ScalarWord *)(r0 + (316)) = r1; /* 0x31056: str.w r1, [r0, #0x13c] */
    *(ScalarWord *)(r0 + (332)) = r1; /* 0x3105a: str.w r1, [r0, #0x14c] */
    *(ScalarWord *)(r0 + (336)) = r1; /* 0x3105e: str.w r1, [r0, #0x150] */
    *(ScalarWord *)(r0 + (340)) = r1; /* 0x31062: str.w r1, [r0, #0x154] */
    *(ScalarWord *)(r0 + (344)) = r1; /* 0x31066: str.w r1, [r0, #0x158] */
    *(ScalarWord *)(r0 + (348)) = r1; /* 0x3106a: str.w r1, [r0, #0x15c] */
    *(ScalarWord *)(r0 + (352)) = r1; /* 0x3106e: str.w r1, [r0, #0x160] */
    *(ScalarWord *)(r0 + (368)) = r1; /* 0x31072: str.w r1, [r0, #0x170] */
    *(ScalarWord *)(r0 + (372)) = r1; /* 0x31076: str.w r1, [r0, #0x174] */
    *(ScalarWord *)(r0 + (376)) = r1; /* 0x3107a: str.w r1, [r0, #0x178] */
    *(ScalarWord *)(r0 + (380)) = r1; /* 0x3107e: str.w r1, [r0, #0x17c] */
    *(ScalarWord *)(r0 + (384)) = r1; /* 0x31082: str.w r1, [r0, #0x180] */
    *(ScalarWord *)(r0 + (388)) = r1; /* 0x31086: str.w r1, [r0, #0x184] */
    *(ScalarWord *)(r0 + (404)) = r1; /* 0x3108a: str.w r1, [r0, #0x194] */
    *(ScalarWord *)(r0 + (408)) = r1; /* 0x3108e: str.w r1, [r0, #0x198] */
    *(ScalarWord *)(r0 + (412)) = r1; /* 0x31092: str.w r1, [r0, #0x19c] */
    *(ScalarWord *)(r0 + (416)) = r1; /* 0x31096: str.w r1, [r0, #0x1a0] */
    *(ScalarWord *)(r0 + (420)) = r1; /* 0x3109a: str.w r1, [r0, #0x1a4] */
    *(ScalarWord *)(r0 + (424)) = r1; /* 0x3109e: str.w r1, [r0, #0x1a8] */
    r1 = 0xa0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x310a2: movs r1, #0xa0 */
    r0 = r0 + (0x1ac); /* 0x310a4: add.w r0, r0, #0x1ac */
    memset((void *)r0, 0, r1); /* 0x310a8: bl 0x3012c <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x12c> */
    r0 = (uintptr_t)((uint8_t *)state + 708); /* 0x310ac: ldr r0, [pc, #0x1c0] */
    r1 = 0xa0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x310ae: movs r1, #0xa0 */
    memset((void *)r0, 0, r1); /* 0x310b0: bl 0x3012c <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x12c> */
    s0 = 0x1.d804e20000000p+11f; /* 0x310b4: vldr s0, [pc, #444] */
    s1 = -0x1.d543280000000p+12f; /* 0x310b8: vldr s1, [pc, #444] */
    s2 = 0x1.d287980000000p+11f; /* 0x310bc: vldr s2, [pc, #444] */
    s3 = -0x1.f0b6aa0000000p+0f; /* 0x310c0: vldr s3, [pc, #444] */
    s4 = 0x1.e1f4ae0000000p-1f; /* 0x310c4: vldr s4, [pc, #444] */
    r0 = (uintptr_t)((uint8_t *)state + 120); /* 0x310c8: ldr r0, [pc, #0x1a0] */
    *(float *)(r0 + (0)) = s0; /* 0x310ca: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x310ce: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x310d2: vstr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x310d6: ldr r0, [pc, #0x1b0] */
    *(float *)(r0 + (0)) = s3; /* 0x310d8: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x310dc: vstr s4, [r0, #4] */
    update_fixed_tone(); /* 0x310e0: bl 0x3207c <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x207c> */
    s17 = 0x1.6cbcfa0000000p-2f; /* 0x310e4: vldr s17, [pc, #420] */
    s0 = s17; /* 0x310e8: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, false); /* 0x310ec: bl 0x30a7c <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0xa7c> */
    s1 = 0x1.69fbe80000000p+0f; /* 0x310f0: vldr s1, [pc, #412] */
    s16 = (s0 / s1); /* 0x310f4: vdiv.f32 s16, s0, s1 */
    s0 = s17; /* 0x310f8: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x310fc: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x2c8> */
    s2 = 1.000000e+00f; /* 0x31100: vmov.f32 s2, #1.000000e+00 */
    s1 = 5.000000e-01f; /* 0x31104: vmov.f32 s1, #5.000000e-01 */
    s0 = (s2 - s0); /* 0x31108: vsub.f32 s0, s2, s0 */
    r5 = (uintptr_t)((uint8_t *)state + 220); /* 0x3110c: ldr r5, [pc, #0x184] */
    s0 = (s0 * s1); /* 0x3110e: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (0)) = s0; /* 0x31112: vstr s0, [r5] */
    s0 = s17; /* 0x31116: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x3111a: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x2c8> */
    s1 = 1.000000e+00f; /* 0x3111e: vmov.f32 s1, #1.000000e+00 */
    r4 = r5 + (0xc); /* 0x31122: add.w r4, r5, #0xc */
    s0 = (s1 - s0); /* 0x31126: vsub.f32 s0, s1, s0 */
    s1 = 1.000000e+00f; /* 0x3112a: vmov.f32 s1, #1.000000e+00 */
    *(float *)(r5 + (4)) = s0; /* 0x3112e: vstr s0, [r5, #4] */
    s0 = *(float *)(r5 + (0)); /* 0x31132: vldr s0, [r5] */
    s1 = (s16 + s1); /* 0x31136: vadd.f32 s1, s16, s1 */
    *(float *)(r5 + (8)) = s0; /* 0x3113a: vstr s0, [r5, #8] */
    s0 = s17; /* 0x3113e: vmov.f32 s0, s17 */
    *(float *)(r4 + (0)) = s1; /* 0x31142: vstr s1, [r4] */
    s0 = stock_lfo(s0, true); /* 0x31146: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x2c8> */
    s2 = -2.000000e+00f; /* 0x3114a: vmov.f32 s2, #-2.000000e+00 */
    s1 = 1.000000e+00f; /* 0x3114e: vmov.f32 s1, #1.000000e+00 */
    s0 = (s0 * s2); /* 0x31152: vmul.f32 s0, s0, s2 */
    s1 = (s1 - s16); /* 0x31156: vsub.f32 s1, s1, s16 */
    *(float *)(r4 + (4)) = s0; /* 0x3115a: vstr s0, [r4, #4] */
    *(float *)(r4 + (8)) = s1; /* 0x3115e: vstr s1, [r4, #8] */
    update_tone(); /* 0x31162: bl 0x31e30 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1e30> */
    update_presence(); /* 0x31166: bl 0x321b8 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x21b8> */
    s0 = 0x1.c09d120000000p+1f; /* 0x3116a: vldr s0, [pc, #300] */
    s1 = 0x1.696cac0000000p-7f; /* 0x3116e: vldr s1, [pc, #300] */
    r1 = r4 + (0x88); /* 0x31172: add.w r1, r4, #0x88 */
    s2 = -0x1.55bbf40000000p-6f; /* 0x31176: vldr s2, [pc, #296] */
    s3 = 0x1.42c2f40000000p-7f; /* 0x3117a: vldr s3, [pc, #296] */
    s4 = -0x1.fba9100000000p+0f; /* 0x3117e: vldr s4, [pc, #296] */
    s5 = 0x1.f771620000000p-1f; /* 0x31182: vldr s5, [pc, #296] */
    s6 = 0x1.c4186a0000000p+0f; /* 0x31186: vldr s6, [pc, #296] */
    r2 = r1 + (0x24); /* 0x3118a: add.w r2, r1, #0x24 */
    s7 = -0x1.c09d120000000p+1f; /* 0x3118e: vldr s7, [pc, #292] */
    s8 = 0x1.bd27800000000p+0f; /* 0x31192: vldr s8, [pc, #292] */
    s9 = -0x1.fefd800000000p+0f; /* 0x31196: vldr s9, [pc, #292] */
    s10 = 0x1.fdfca00000000p-1f; /* 0x3119a: vldr s10, [pc, #292] */
    s11 = 0x1.0363480000000p+1f; /* 0x3119e: vldr s11, [pc, #292] */
    r4 = (uintptr_t)((uint8_t *)state + 96); /* 0x311a2: ldr r4, [pc, #0x12c] */
    r3 = r1 + (0x48); /* 0x311a4: add.w r3, r1, #0x48 */
    *(float *)(r1 + (0)) = s1; /* 0x311a8: vstr s1, [r1] */
    *(float *)(r1 + (4)) = s2; /* 0x311ac: vstr s2, [r1, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x311b0: vstr s3, [r1, #8] */
    r12 = r1 + (0x6c); /* 0x311b4: add.w r12, r1, #0x6c */
    r0 = r1 + (0x90); /* 0x311b8: add.w r0, r1, #0x90 */
    r1 = r4 - (0x10); /* 0x311bc: sub.w r1, r4, #0x10 */
    s12 = -0x1.c09d120000000p+1f; /* 0x311c0: vldr s12, [pc, #240] */
    *(float *)(r1 + (0)) = s4; /* 0x311c4: vstr s4, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x311c8: vstr s5, [r1, #4] */
    *(float *)(r2 + (0)) = s6; /* 0x311cc: vstr s6, [r2] */
    flags_add(r1, 0x8, &n, &z, &c, &v); r1 = r1 + (0x8); /* 0x311d0: adds r1, #0x8 */
    *(float *)(r2 + (4)) = s7; /* 0x311d2: vstr s7, [r2, #4] */
    *(float *)(r2 + (8)) = s8; /* 0x311d6: vstr s8, [r2, #8] */
    *(float *)(r1 + (0)) = s9; /* 0x311da: vstr s9, [r1] */
    *(float *)(r1 + (4)) = s10; /* 0x311de: vstr s10, [r1, #4] */
    s13 = 0x1.7b15520000000p+0f; /* 0x311e2: vldr s13, [pc, #228] */
    *(float *)(r3 + (0)) = s11; /* 0x311e6: vstr s11, [r3] */
    s14 = -0x1.7b38a40000000p+0f; /* 0x311ea: vldr s14, [pc, #224] */
    *(float *)(r3 + (4)) = s12; /* 0x311ee: vstr s12, [r3, #4] */
    s15 = 0x1.01b4640000000p-1f; /* 0x311f2: vldr s15, [pc, #224] */
    *(float *)(r3 + (8)) = s13; /* 0x311f6: vstr s13, [r3, #8] */
    *(float *)(r4 + (0)) = s14; /* 0x311fa: vstr s14, [r4] */
    s16 = -0x1.68baba0000000p-2f; /* 0x311fe: vldr s16, [pc, #216] */
    *(float *)(r4 + (4)) = s15; /* 0x31202: vstr s15, [r4, #4] */
    s17 = 0x1.81a1d40000000p-1f; /* 0x31206: vldr s17, [pc, #212] */
    *(float *)(r12 + (0)) = s0; /* 0x3120a: vstr s0, [r12] */
    s18 = 0x1.7e0c6e0000000p-1f; /* 0x3120e: vldr s18, [pc, #208] */
    *(float *)(r12 + (4)) = s16; /* 0x31212: vstr s16, [r12, #4] */
    r5 = r4 + (0x8); /* 0x31216: add.w r5, r4, #0x8 */
    s19 = 0x1.30c35c0000000p-1f; /* 0x3121a: vldr s19, [pc, #200] */
    *(float *)(r12 + (8)) = s17; /* 0x3121e: vstr s17, [r12, #8] */
    *(float *)(r5 + (0)) = s18; /* 0x31222: vstr s18, [r5] */
    s20 = 0x1.988cdc0000000p+1f; /* 0x31226: vldr s20, [pc, #192] */
    *(float *)(r5 + (4)) = s19; /* 0x3122a: vstr s19, [r5, #4] */
    s21 = 0x1.528dd00000000p-2f; /* 0x3122e: vldr s21, [pc, #188] */
    *(float *)(r0 + (0)) = s0; /* 0x31232: vstr s0, [r0] */
    s22 = -0x1.77088a0000000p-2f; /* 0x31236: vldr s22, [pc, #184] */
    *(float *)(r0 + (4)) = s20; /* 0x3123a: vstr s20, [r0, #4] */
    r6 = r4 + (0x10); /* 0x3123e: add.w r6, r4, #0x10 */
    s23 = 0x1.621d2c0000000p-7f; /* 0x31242: vldr s23, [pc, #176] */
    *(float *)(r0 + (8)) = s21; /* 0x31246: vstr s21, [r0, #8] */
    *(float *)(r6 + (0)) = s22; /* 0x3124a: vstr s22, [r6] */
    *(float *)(r6 + (4)) = s23; /* 0x3124e: vstr s23, [r6, #4] */
    return; /* 0x31256: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    uintptr_t r0 = (uintptr_t)data, r1 = count, r10 = 0, r11 = 0, r12 = 0, r2 = (uintptr_t)knob, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    _Alignas(8) float scratch[9];
    sp = (uintptr_t)scratch;
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x312fc: ldr r5, [pc, #0x3fc] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x312fe: subs r7, r1, #0x0 */
    r0 = (uintptr_t)((const uint8_t *)stock_constants + 2048); /* 0x31300: ldr r0, [pc, #0x3fc] */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x31308: ldrh r1, [r2] */
    s16 = 0x0.0p+0f; /* 0x3130a: vldr s16, [pc, #1016] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x3130e: ldr r3, [pc, #0x3f8] */
    r4 = 0x0; /* 0x31310: mov.w r4, #0x0 */
    r8 = (uintptr_t)on; /* 0x31314: ldr.w r8, [sp, #0x98] */
    r1 = r3 + ((r1 << 2)); /* 0x31318: add.w r1, r3, r1, lsl #2 */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x3131c: ldr r3, [pc, #0x3ec] */
    s0 = *(float *)(r1 + (0)); /* 0x3131e: vldr s0, [r1] */
    *(float *)(r5 + (16)) = s0; /* 0x31322: vstr s0, [r5, #16] */
    r1 = *(uint16_t *)(r2 + (2)); /* 0x31326: ldrh r1, [r2, #0x2] */
    s1 = *(float *)(r0 + (0)); /* 0x31328: vldr s1, [r0] */
    s0 = from_bits(r1); /* 0x3132c: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x31330: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31334: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (24)) = s0; /* 0x31338: vstr s0, [r5, #24] */
    r1 = *(uint16_t *)(r2 + (4)); /* 0x3133c: ldrh r1, [r2, #0x4] */
    s0 = from_bits(r1); /* 0x3133e: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x31342: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31346: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (32)) = s0; /* 0x3134a: vstr s0, [r5, #32] */
    r1 = *(uint16_t *)(r2 + (6)); /* 0x3134e: ldrh r1, [r2, #0x6] */
    r1 = r3 + ((r1 << 2)); /* 0x31350: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x31354: vldr s0, [r1] */
    *(float *)(r5 + (40)) = s0; /* 0x31358: vstr s0, [r5, #40] */
    r1 = *(uint16_t *)(r2 + (8)); /* 0x3135c: ldrh r1, [r2, #0x8] */
    s0 = from_bits(r1); /* 0x3135e: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x31362: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31366: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (48)) = s0; /* 0x3136a: vstr s0, [r5, #48] */
    r1 = *(uint16_t *)(r2 + (10)); /* 0x3136e: ldrh r1, [r2, #0xa] */
    s0 = from_bits(r1); /* 0x31370: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x31374: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31378: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (56)) = s0; /* 0x3137c: vstr s0, [r5, #56] */
    if (z || n != v) { return; } /* 0x3138a: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s17 = 0x1.a36e2e0000000p-14f; /* 0x3138e: vldr s17, [pc, #896] */
    s19 = 0x1.137a6a0000000p-1f; /* 0x31392: vldr s19, [pc, #896] */
    s20 = 0x1.1699fe0000000p-1f; /* 0x31396: vldr s20, [pc, #896] */
    s21 = -0x1.0dc3160000000p-1f; /* 0x3139a: vldr s21, [pc, #896] */
    s22 = 0x1.0a92ec0000000p-1f; /* 0x3139e: vldr s22, [pc, #896] */
    s31 = -0x1.137a6a0000000p-1f; /* 0x313a2: vldr s31, [pc, #896] */
    s30 = 0x1.0dc3160000000p-1f; /* 0x313a6: vldr s30, [pc, #896] */
    s23 = 0x1.df38820000000p+0f; /* 0x313aa: vldr s23, [pc, #896] */
    s24 = 0x1.f0efba0000000p-10f; /* 0x313ae: vldr s24, [pc, #896] */
L313b4:
    s0 = *(float *)(r5 + (20)); /* 0x313b4: vldr s0, [r5, #20] */
    s5 = *(float *)(r5 + (16)); /* 0x313b8: vldr s5, [r5, #16] */
    fn = s0 < s5; fz = s0 == s5; fv = (s0 != s0) || (s5 != s5); fc = s0 >= s5 || fv; /* 0x313bc: vcmp.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x313c0: vmrs APSR_nzcv, fpscr */
    if (z) { goto L313ee; } /* 0x313c4: beq 0x313ee <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x13ee> */
    fn = s5 < s0; fz = s5 == s0; fv = (s5 != s5) || (s0 != s0); fc = s5 >= s0 || fv; /* 0x313c6: vcmpe.f32 s5, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x313ca: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L313e0; } /* 0x313ce: ble 0x313e0 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x13e0> */
    s0 = (s0 + s17); /* 0x313d0: vadd.f32 s0, s0, s17 */
    fn = s0 < s5; fz = s0 == s5; fv = (s0 != s0) || (s5 != s5); fc = s0 >= s5 || fv; /* 0x313d4: vcmpe.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x313d8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L313f2; } /* 0x313dc: ble 0x313f2 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x13f2> */
    goto L313ee; /* 0x313de: b 0x313ee <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x13ee> */
L313e0:
    s0 = (s0 - s17); /* 0x313e0: vsub.f32 s0, s0, s17 */
    fn = s0 < s5; fz = s0 == s5; fv = (s0 != s0) || (s5 != s5); fc = s0 >= s5 || fv; /* 0x313e4: vcmpe.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x313e8: vmrs APSR_nzcv, fpscr */
    if (c) { goto L313f2; } /* 0x313ec: bhs 0x313f2 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x13f2> */
L313ee:
    s0 = s5; /* 0x313ee: vmov.f32 s0, s5 */
L313f2:
    *(float *)(r5 + (20)) = s0; /* 0x313f2: vstr s0, [r5, #20] */
    s1 = *(float *)(r5 + (36)); /* 0x313f6: vldr s1, [r5, #36] */
    s2 = *(float *)(r5 + (32)); /* 0x313fa: vldr s2, [r5, #32] */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x313fe: vcmp.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31402: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31430; } /* 0x31406: beq 0x31430 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1430> */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x31408: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3140c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31422; } /* 0x31410: ble 0x31422 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1422> */
    s1 = (s1 + s17); /* 0x31412: vadd.f32 s1, s1, s17 */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x31416: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3141a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31434; } /* 0x3141e: ble 0x31434 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1434> */
    goto L31430; /* 0x31420: b 0x31430 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1430> */
L31422:
    s1 = (s1 - s17); /* 0x31422: vsub.f32 s1, s1, s17 */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x31426: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3142a: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31434; } /* 0x3142e: bhs 0x31434 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1434> */
L31430:
    s1 = s2; /* 0x31430: vmov.f32 s1, s2 */
L31434:
    *(float *)(r5 + (36)) = s1; /* 0x31434: vstr s1, [r5, #36] */
    s2 = *(float *)(r5 + (52)); /* 0x31438: vldr s2, [r5, #52] */
    s1 = *(float *)(r5 + (48)); /* 0x3143c: vldr s1, [r5, #48] */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x31440: vcmp.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31444: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31472; } /* 0x31448: beq 0x31472 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1472> */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x3144a: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3144e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31464; } /* 0x31452: ble 0x31464 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1464> */
    s4 = (s2 + s17); /* 0x31454: vadd.f32 s4, s2, s17 */
    fn = s4 < s1; fz = s4 == s1; fv = (s4 != s4) || (s1 != s1); fc = s4 >= s1 || fv; /* 0x31458: vcmpe.f32 s4, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3145c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31476; } /* 0x31460: ble 0x31476 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1476> */
    goto L31472; /* 0x31462: b 0x31472 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1472> */
L31464:
    s4 = (s2 - s17); /* 0x31464: vsub.f32 s4, s2, s17 */
    fn = s4 < s1; fz = s4 == s1; fv = (s4 != s4) || (s1 != s1); fc = s4 >= s1 || fv; /* 0x31468: vcmpe.f32 s4, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3146c: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31476; } /* 0x31470: bhs 0x31476 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1476> */
L31472:
    s4 = s1; /* 0x31472: vmov.f32 s4, s1 */
L31476:
    *(float *)(r5 + (52)) = s4; /* 0x31476: vstr s4, [r5, #52] */
    s3 = *(float *)(r5 + (60)); /* 0x3147a: vldr s3, [r5, #60] */
    s2 = *(float *)(r5 + (56)); /* 0x3147e: vldr s2, [r5, #56] */
    fn = s3 < s2; fz = s3 == s2; fv = (s3 != s3) || (s2 != s2); fc = s3 >= s2 || fv; /* 0x31482: vcmp.f32 s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31486: vmrs APSR_nzcv, fpscr */
    if (z) { goto L314b4; } /* 0x3148a: beq 0x314b4 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x14b4> */
    fn = s2 < s3; fz = s2 == s3; fv = (s2 != s2) || (s3 != s3); fc = s2 >= s3 || fv; /* 0x3148c: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31490: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314a6; } /* 0x31494: ble 0x314a6 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x14a6> */
    s3 = (s3 + s17); /* 0x31496: vadd.f32 s3, s3, s17 */
    fn = s3 < s2; fz = s3 == s2; fv = (s3 != s3) || (s2 != s2); fc = s3 >= s2 || fv; /* 0x3149a: vcmpe.f32 s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3149e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314b8; } /* 0x314a2: ble 0x314b8 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x14b8> */
    goto L314b4; /* 0x314a4: b 0x314b4 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x14b4> */
L314a6:
    s3 = (s3 - s17); /* 0x314a6: vsub.f32 s3, s3, s17 */
    fn = s3 < s2; fz = s3 == s2; fv = (s3 != s3) || (s2 != s2); fc = s3 >= s2 || fv; /* 0x314aa: vcmpe.f32 s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314ae: vmrs APSR_nzcv, fpscr */
    if (c) { goto L314b8; } /* 0x314b2: bhs 0x314b8 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x14b8> */
L314b4:
    s3 = s2; /* 0x314b4: vmov.f32 s3, s2 */
L314b8:
    *(float *)(r5 + (60)) = s3; /* 0x314b8: vstr s3, [r5, #60] */
    r0 = *(uint8_t *)(r8 + (0)); /* 0x314bc: ldrb.w r0, [r8] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x314c0: cmp r0, #0x0 */
    if (z) { goto L31dfa; } /* 0x314c2: beq.w 0x31dfa <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1dfa> */
    r0 = (uintptr_t)data; /* 0x314c6: ldr r0, [sp, #0x64] */
    fn = s0 < s5; fz = s0 == s5; fv = (s0 != s0) || (s5 != s5); fc = s0 >= s5 || fv; /* 0x314c8: vcmp.f32 s0, s5 */
    r6 = r0 + ((r4 << 2)); /* 0x314cc: add.w r6, r0, r4, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314d0: vmrs APSR_nzcv, fpscr */
    s18 = *(float *)(r6 + (0)); /* 0x314d4: vldr s18, [r6] */
    if (z) { goto L3158a; } /* 0x314d8: beq 0x3158a <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x158a> */
    r0 = to_bits(s0); /* 0x314da: vmov r0, s0 */
    r1 = 0x3e99999au; /* 0x314de: ldr r1, [pc, #0x254] */
    flags_sub(r1, r0, &n, &z, &c, &v); /* 0x314e0: cmp r1, r0 */
    if (!z && n == v) { s0 = 0x1.3333340000000p-2f; } /* 0x314e4: vldrgt s0, [pc, #592] */
    s5 = (s0 * s0); /* 0x314e8: vmul.f32 s5, s0, s0 */
    s8 = -0x1.df1bce0000000p+0f; /* 0x314ec: vldr s8, [pc, #588] */
    s7 = 0x1.8818760000000p-1f; /* 0x314f0: vldr s7, [pc, #588] */
    s6 = 0x1.b0f9680000000p-4f; /* 0x314f4: vldr s6, [pc, #588] */
    s12 = 0x1.fd50720000000p-1f; /* 0x314f8: vldr s12, [pc, #588] */
    s26 = 0x1.8ac8020000000p-1f; /* 0x314fc: vldr s26, [pc, #588] */
    s28 = 0x1.b2c45e0000000p-4f; /* 0x31500: vldr s28, [pc, #588] */
    s9 = 0x1.1678ce0000000p-1f; /* 0x31504: vldr s9, [pc, #588] */
    s11 = 0x1.0ab41c0000000p-1f; /* 0x31508: vldr s11, [pc, #588] */
    s13 = 0x1.0eb0a80000000p-6f; /* 0x3150c: vldr s13, [pc, #588] */
    s27 = 0x1.0863460000000p-6f; /* 0x31510: vldr s27, [pc, #588] */
    s29 = 0x1.8c19b20000000p-10f; /* 0x31514: vldr s29, [pc, #588] */
    s25 = (s5 * s6); /* 0x31518: vmul.f32 s25, s5, s6 */
    s14 = (s5 * s8); /* 0x3151c: vmul.f32 s14, s5, s8 */
    s15 = (s5 * s7); /* 0x31520: vmul.f32 s15, s5, s7 */
    s6 = (s5 * s19); /* 0x31524: vmul.f32 s6, s5, s19 */
    s7 = (s5 * s21); /* 0x31528: vmul.f32 s7, s5, s21 */
    s8 = (s5 * s31); /* 0x3152c: vmul.f32 s8, s5, s31 */
    s10 = (s5 * s30); /* 0x31530: vmul.f32 s10, s5, s30 */
    s5 = s5 - (s0 * s12); /* 0x31534: vmls.f32 s5, s0, s12 */
    s6 = s6 - (s0 * s20); /* 0x31538: vmls.f32 s6, s0, s20 */
    s14 = s14 + (s0 * s23); /* 0x3153c: vmla.f32 s14, s0, s23 */
    s7 = s7 + (s0 * s22); /* 0x31540: vmla.f32 s7, s0, s22 */
    r1 = (uintptr_t)((uint8_t *)state + 156); /* 0x31544: ldr r1, [pc, #0x220] */
    s15 = s15 - (s0 * s26); /* 0x31546: vmls.f32 s15, s0, s26 */
    s8 = s8 + (s0 * s9); /* 0x3154a: vmla.f32 s8, s0, s9 */
    s25 = s25 - (s0 * s28); /* 0x3154e: vmls.f32 s25, s0, s28 */
    s10 = s10 - (s0 * s11); /* 0x31552: vmls.f32 s10, s0, s11 */
    *(float *)(r1 + (0)) = s6; /* 0x31556: vstr s6, [r1] */
    s9 = (s5 - s13); /* 0x3155a: vsub.f32 s9, s5, s13 */
    *(float *)(r1 + (4)) = s7; /* 0x3155e: vstr s7, [r1, #4] */
    s11 = (s14 - s24); /* 0x31562: vsub.f32 s11, s14, s24 */
    *(float *)(r1 + (8)) = s8; /* 0x31566: vstr s8, [r1, #8] */
    r0 = r1 + (0x10); /* 0x3156a: add.w r0, r1, #0x10 */
    s0 = (s15 + s27); /* 0x3156e: vadd.f32 s0, s15, s27 */
    *(float *)(r1 + (12)) = s10; /* 0x31572: vstr s10, [r1, #12] */
    s5 = (s25 + s29); /* 0x31576: vadd.f32 s5, s25, s29 */
    *(float *)(r0 + (0)) = s9; /* 0x3157a: vstr s9, [r0] */
    *(float *)(r0 + (4)) = s11; /* 0x3157e: vstr s11, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x31582: vstr s0, [r0, #8] */
    *(float *)(r0 + (12)) = s5; /* 0x31586: vstr s5, [r0, #12] */
L3158a:
    fn = s3 < s2; fz = s3 == s2; fv = (s3 != s3) || (s2 != s2); fc = s3 >= s2 || fv; /* 0x3158a: vcmp.f32 s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3158e: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L315b0; } /* 0x31592: bne 0x315b0 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x15b0> */
    s0 = *(float *)(r5 + (44)); /* 0x31594: vldr s0, [r5, #44] */
    s2 = *(float *)(r5 + (40)); /* 0x31598: vldr s2, [r5, #40] */
    fn = s0 < s2; fz = s0 == s2; fv = (s0 != s0) || (s2 != s2); fc = s0 >= s2 || fv; /* 0x3159c: vcmp.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315a0: vmrs APSR_nzcv, fpscr */
    if (z) { fn = s4 < s1; fz = s4 == s1; fv = (s4 != s4) || (s1 != s1); fc = s4 >= s1 || fv; } /* 0x315a6: vcmpeq.f32 s4, s1 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x315aa: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L315bc; } /* 0x315ae: beq 0x315bc <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x15bc> */
L315b0:
    s0 = *(float *)(r5 + (40)); /* 0x315b0: vldr s0, [r5, #40] */
    *(float *)(r5 + (44)) = s0; /* 0x315b4: vstr s0, [r5, #44] */
    update_tone(); /* 0x315b8: bl 0x31e30 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1e30> */
L315bc:
    s1 = *(float *)(r5 + (28)); /* 0x315bc: vldr s1, [r5, #28] */
    s0 = *(float *)(r5 + (24)); /* 0x315c0: vldr s0, [r5, #24] */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x315c4: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315c8: vmrs APSR_nzcv, fpscr */
    if (!z) { *(float *)(r5 + (28)) = s0; } /* 0x315ce: vstrne s0, [r5, #28] */
    if (!z) { update_presence(); } /* 0x315d2: blne 0x321b8 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x21b8> */
    r0 = (uintptr_t)((uint8_t *)state + 132); /* 0x315d6: ldr r0, [pc, #0x194] */
    r1 = r0 + (0x18); /* 0x315d8: add.w r1, r0, #0x18 */
    *(float *)(r0 + (0)) = s18; /* 0x315dc: vstr s18, [r0] */
    flags_add(r0, 0x48, &n, &z, &c, &v); r0 = r0 + (0x48); /* 0x315e0: adds r0, #0x48 */
    r11 = r0 - (0x54); /* 0x315e2: sub.w r11, r0, #0x54 */
    r12 = r0 - (0x20); /* 0x315e6: sub.w r12, r0, #0x20 */
    s0 = *(float *)(r11 + (0)); /* 0x315ea: vldr s0, [r11] */
    s8 = *(float *)(r11 + (4)); /* 0x315ee: vldr s8, [r11, #4] */
    r11 = r0 - (0x48); /* 0x315f2: sub.w r11, r0, #0x48 */
    s0 = (s18 * s0); /* 0x315f6: vmul.f32 s0, s18, s0 */
    s1 = *(float *)(r11 + (4)); /* 0x315fa: vldr s1, [r11, #4] */
    s6 = *(float *)(r11 + (8)); /* 0x315fe: vldr s6, [r11, #8] */
    r11 = r0 - (0x54); /* 0x31602: sub.w r11, r0, #0x54 */
    s0 = s0 + (s1 * s8); /* 0x31606: vmla.f32 s0, s1, s8 */
    s7 = *(float *)(r11 + (8)); /* 0x3160a: vldr s7, [r11, #8] */
    r11 = (uintptr_t)((uint8_t *)state + 64); /* 0x3160e: ldr.w r11, [pc, #0x160] */
    r2 = r0 + (0x28); /* 0x31612: add.w r2, r0, #0x28 */
    r9 = r0 + (0x10); /* 0x31616: add.w r9, r0, #0x10 */
    r3 = r0 + (0x34); /* 0x3161a: add.w r3, r0, #0x34 */
    s5 = *(float *)(r11 + (0)); /* 0x3161e: vldr s5, [r11] */
    s0 = s0 + (s6 * s7); /* 0x31622: vmla.f32 s0, s6, s7 */
    r11 = r0 - (0x3c); /* 0x31626: sub.w r11, r0, #0x3c */
    r10 = r0 + (0x1c); /* 0x3162a: add.w r10, r0, #0x1c */
    s2 = *(float *)(r11 + (4)); /* 0x3162e: vldr s2, [r11, #4] */
    s3 = *(float *)(r11 + (8)); /* 0x31632: vldr s3, [r11, #8] */
    r11 = (uintptr_t)((uint8_t *)state + 64); /* 0x31636: ldr.w r11, [pc, #0x138] */
    s0 = s0 - (s2 * s5); /* 0x3163a: vmls.f32 s0, s2, s5 */
    s4 = *(float *)(r11 + (4)); /* 0x3163e: vldr s4, [r11, #4] */
    r11 = r0 - (0x3c); /* 0x31642: sub.w r11, r0, #0x3c */
    s0 = s0 - (s3 * s4); /* 0x31646: vmls.f32 s0, s3, s4 */
    *(float *)(r11 + (0)) = s0; /* 0x3164a: vstr s0, [r11] */
    r11 = r0 - (0x48); /* 0x3164e: sub.w r11, r0, #0x48 */
    *(float *)(r11 + (8)) = s1; /* 0x31652: vstr s1, [r11, #8] */
    *(float *)(r11 + (4)) = s18; /* 0x31656: vstr s18, [r11, #4] */
    r11 = r0 - (0x3c); /* 0x3165a: sub.w r11, r0, #0x3c */
    *(float *)(r11 + (8)) = s2; /* 0x3165e: vstr s2, [r11, #8] */
    *(float *)(r11 + (4)) = s0; /* 0x31662: vstr s0, [r11, #4] */
    s1 = *(float *)(r5 + (20)); /* 0x31666: vldr s1, [r5, #20] */
    r11 = r0 - (0x10); /* 0x3166a: sub.w r11, r0, #0x10 */
    s3 = (s0 * s1); /* 0x3166e: vmul.f32 s3, s0, s1 */
    *(float *)(r11 + (0)) = s3; /* 0x31672: vstr s3, [r11] */
    s0 = *(float *)(r1 + (0)); /* 0x31676: vldr s0, [r1] */
    s14 = *(float *)(r1 + (4)); /* 0x3167a: vldr s14, [r1, #4] */
    s1 = *(float *)(r11 + (4)); /* 0x3167e: vldr s1, [r11, #4] */
    s0 = (s3 * s0); /* 0x31682: vmul.f32 s0, s3, s0 */
    s8 = *(float *)(r1 + (8)); /* 0x31686: vldr s8, [r1, #8] */
    s6 = *(float *)(r11 + (8)); /* 0x3168a: vldr s6, [r11, #8] */
    s2 = *(float *)(r1 + (12)); /* 0x3168e: vldr s2, [r1, #12] */
    s0 = s0 + (s1 * s14); /* 0x31692: vmla.f32 s0, s1, s14 */
    r1 = r0 - (0x10); /* 0x31696: sub.w r1, r0, #0x10 */
    s12 = *(float *)(r12 + (4)); /* 0x3169a: vldr s12, [r12, #4] */
    s13 = *(float *)(r1 + (12)); /* 0x3169e: vldr s13, [r1, #12] */
    s5 = *(float *)(r0 + (4)); /* 0x316a2: vldr s5, [r0, #4] */
    s11 = *(float *)(r12 + (8)); /* 0x316a6: vldr s11, [r12, #8] */
    s0 = s0 + (s6 * s8); /* 0x316aa: vmla.f32 s0, s6, s8 */
    s4 = *(float *)(r0 + (8)); /* 0x316ae: vldr s4, [r0, #8] */
    s9 = *(float *)(r0 + (12)); /* 0x316b2: vldr s9, [r0, #12] */
    s10 = *(float *)(r12 + (12)); /* 0x316b6: vldr s10, [r12, #12] */
    s7 = *(float *)(r12 + (0)); /* 0x316ba: vldr s7, [r12] */
    s0 = s0 + (s13 * s2); /* 0x316be: vmla.f32 s0, s13, s2 */
    s0 = s0 - (s5 * s12); /* 0x316c2: vmls.f32 s0, s5, s12 */
    s0 = s0 - (s4 * s11); /* 0x316c6: vmls.f32 s0, s4, s11 */
    s0 = s0 - (s9 * s10); /* 0x316ca: vmls.f32 s0, s9, s10 */
    s2 = (s0 / s7); /* 0x316ce: vdiv.f32 s2, s0, s7 */
    *(float *)(r0 + (0)) = s2; /* 0x316d2: vstr s2, [r0] */
    *(float *)(r1 + (12)) = s6; /* 0x316d6: vstr s6, [r1, #12] */
    *(float *)(r1 + (8)) = s1; /* 0x316da: vstr s1, [r1, #8] */
    *(float *)(r1 + (4)) = s3; /* 0x316de: vstr s3, [r1, #4] */
    *(float *)(r0 + (12)) = s4; /* 0x316e2: vstr s4, [r0, #12] */
    *(float *)(r0 + (8)) = s5; /* 0x316e6: vstr s5, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x316ea: vstr s2, [r0, #4] */
    *(float *)(r2 + (0)) = s2; /* 0x316ee: vstr s2, [r2] */
    s0 = *(float *)(r9 + (0)); /* 0x316f2: vldr s0, [r9] */
    s10 = *(float *)(r9 + (4)); /* 0x316f6: vldr s10, [r9, #4] */
    goto L31774; /* 0x316fa: b 0x31774 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1774> */
L31774:
    s0 = (s2 * s0); /* 0x31774: vmul.f32 s0, s2, s0 */
    s3 = *(float *)(r2 + (4)); /* 0x31778: vldr s3, [r2, #4] */
    s7 = *(float *)(r9 + (8)); /* 0x3177c: vldr s7, [r9, #8] */
    s6 = *(float *)(r2 + (8)); /* 0x31780: vldr s6, [r2, #8] */
    s0 = s0 + (s3 * s10); /* 0x31784: vmla.f32 s0, s3, s10 */
    s5 = *(float *)(r10 + (4)); /* 0x31788: vldr s5, [r10, #4] */
    s1 = *(float *)(r3 + (4)); /* 0x3178c: vldr s1, [r3, #4] */
    s9 = *(float *)(r3 + (8)); /* 0x31790: vldr s9, [r3, #8] */
    s4 = *(float *)(r10 + (8)); /* 0x31794: vldr s4, [r10, #8] */
    s8 = *(float *)(r10 + (0)); /* 0x31798: vldr s8, [r10] */
    s0 = s0 + (s6 * s7); /* 0x3179c: vmla.f32 s0, s6, s7 */
    r12 = 0x41c80000u; /* 0x317a0: ldr.w r12, [pc, #0x438] */
    r0 = 0x0; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x317a4: movs r0, #0x0 */
    r9 = 0xc1c80000u; /* 0x317a6: ldr.w r9, [pc, #0x438] */
    s25 = 3.000000e+00f; /* 0x317aa: vmov.f32 s25, #3.000000e+00 */
    s27 = 2.000000e+00f; /* 0x317ae: vmov.f32 s27, #2.000000e+00 */
    s18 = 1.000000e+00f; /* 0x317b2: vmov.f32 s18, #1.000000e+00 */
    s0 = s0 - (s1 * s5); /* 0x317b6: vmls.f32 s0, s1, s5 */
    s0 = s0 - (s9 * s4); /* 0x317ba: vmls.f32 s0, s9, s4 */
    s28 = (s0 / s8); /* 0x317be: vdiv.f32 s28, s0, s8 */
    *(float *)(r3 + (0)) = s28; /* 0x317c2: vstr s28, [r3] */
    *(float *)(r2 + (8)) = s3; /* 0x317c6: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s2; /* 0x317ca: vstr s2, [r2, #4] */
    *(float *)(r3 + (8)) = s1; /* 0x317ce: vstr s1, [r3, #8] */
    *(float *)(r3 + (4)) = s28; /* 0x317d2: vstr s28, [r3, #4] */
    *(float *)(r5 + (0)) = s28; /* 0x317d6: vstr s28, [r5] */
    s1 = *(float *)(r5 + (4)); /* 0x317da: vldr s1, [r5, #4] */
    s2 = 2.500000e+01f; /* 0x317de: vmov.f32 s2, #2.500000e+01 */
    s3 = -2.500000e+01f; /* 0x317e2: vmov.f32 s3, #-2.500000e+01 */
    r2 = sp + (0x10); /* 0x317e6: add r2, sp, #0x10 */
    r3 = sp; /* 0x317e8: mov r3, sp */
    s26 = 0x1.0000000000000p-10f; /* 0x317ea: vldr s26, [pc, #1016] */
    s4 = (s28 - s1); /* 0x317ee: vsub.f32 s4, s28, s1 */
    s5 = s1; /* 0x317f2: vmov.f32 s5, s1 */
    *(float *)(sp + (0)) = s1; /* 0x317f6: vstr s1, [sp] */
    s0 = (s4 / s25); /* 0x317fa: vdiv.f32 s0, s4, s25 */
    s4 = s1; /* 0x317fe: vmov.f32 s4, s1 */
    s4 = s4 + (s0 * s27); /* 0x31802: vmla.f32 s4, s0, s27 */
    s5 = s5 + (s0 * s25); /* 0x31806: vmla.f32 s5, s0, s25 */
    s0 = (s1 + s0); /* 0x3180a: vadd.f32 s0, s1, s0 */
    *(float *)(sp + (4)) = s0; /* 0x3180e: vstr s0, [sp, #4] */
    *(float *)(sp + (8)) = s4; /* 0x31812: vstr s4, [sp, #8] */
    *(float *)(sp + (12)) = s5; /* 0x31816: vstr s5, [sp, #12] */
L3181c:
    r1 = r3 + ((r0 << 2)); /* 0x3181c: add.w r1, r3, r0, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x31820: vldr s0, [r1] */
    r1 = to_bits(s0); /* 0x31824: vmov r1, s0 */
    fn = s16 < s0; fz = s16 == s0; fv = (s16 != s16) || (s0 != s0); fc = s16 >= s0 || fv; /* 0x31828: vcmpe.f32 s16, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3182c: vmrs APSR_nzcv, fpscr */
    s1 = -s0; /* 0x31830: vneg.f32 s1, s0 */
    s1 = (!z && n == v) ? s1 : s0; /* 0x31834: vselgt.f32 s1, s1, s0 */
    flags_sub(r1, r12, &n, &z, &c, &v); /* 0x31838: cmp r1, r12 */
    if (n == v) { r1 = r2 + ((r0 << 2)); } /* 0x3183c: addge.w r1, r2, r0, lsl #2 */
    if (n == v) { *(float *)(r1 + (0)) = s2; } /* 0x31840: vstrge s2, [r1] */
    if (n == v) { goto L318e8; } /* 0x31844: bge 0x318e8 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x18e8> */
    r1 = to_bits(s0); /* 0x31846: vmov r1, s0 */
    flags_sub(r1, r9, &n, &z, &c, &v); /* 0x3184a: cmp r1, r9 */
    if (c) { r1 = r2 + ((r0 << 2)); } /* 0x3184e: addhs.w r1, r2, r0, lsl #2 */
    if (c) { *(float *)(r1 + (0)) = s3; } /* 0x31852: vstrhs s3, [r1] */
    if (c) { goto L318e8; } /* 0x31856: bhs 0x318e8 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x18e8> */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x31858: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3185c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L318a4; } /* 0x31860: ble 0x318a4 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x18a4> */
    s0 = -s1; /* 0x31862: vneg.f32 s0, s1 */
    s1 = s18; /* 0x31866: vmov.f32 s1, s18 */
    r1 = r2 + ((r0 << 2)); /* 0x3186a: add.w r1, r2, r0, lsl #2 */
    s1 = s1 + (s0 * s26); /* 0x3186e: vmla.f32 s1, s0, s26 */
    s0 = (s1 * s1); /* 0x31872: vmul.f32 s0, s1, s1 */
    s0 = (s0 * s0); /* 0x31876: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3187a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3187e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31882: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31886: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3188a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3188e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31892: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31896: vmul.f32 s0, s0, s0 */
    s0 = (s18 - s0); /* 0x3189a: vsub.f32 s0, s18, s0 */
    s0 = (s0 * s2); /* 0x3189e: vmul.f32 s0, s0, s2 */
    goto L318e4; /* 0x318a2: b 0x318e4 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x18e4> */
L318a4:
    s1 = -s1; /* 0x318a4: vneg.f32 s1, s1 */
    s0 = s18; /* 0x318a8: vmov.f32 s0, s18 */
    r1 = r2 + ((r0 << 2)); /* 0x318ac: add.w r1, r2, r0, lsl #2 */
    s0 = s0 + (s1 * s26); /* 0x318b0: vmla.f32 s0, s1, s26 */
    s0 = (s0 * s0); /* 0x318b4: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318b8: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318bc: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318c0: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318c4: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318c8: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318cc: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318d0: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318d4: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x318d8: vmul.f32 s0, s0, s0 */
    s0 = (s18 - s0); /* 0x318dc: vsub.f32 s0, s18, s0 */
    s0 = (s0 * s3); /* 0x318e0: vmul.f32 s0, s0, s3 */
L318e4:
    *(float *)(r1 + (0)) = s0; /* 0x318e4: vstr s0, [r1] */
L318e8:
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x318e8: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x318ea: cmp r0, #0x4 */
    if (n != v) { goto L3181c; } /* 0x318ec: blt 0x3181c <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x181c> */
    r1 = (uintptr_t)((uint8_t *)state + 548); /* 0x318ee: ldr r1, [pc, #0x2f8] */
    r2 = 0x90; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x318f0: movs r2, #0x90 */
    s29 = s16; /* 0x318f2: vmov.f32 s29, s16 */
    r10 = r1; /* 0x318f6: mov r10, r1 */
    r0 = r10 + (0x10); /* 0x318f8: add.w r0, r10, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x318fc: bl 0x300b2 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0xb2> */
    s0 = *(float *)(sp + (16)); /* 0x31900: vldr s0, [sp, #16] */
    r9 = (uintptr_t)((const uint8_t *)stock_constants + 2052); /* 0x31904: ldr.w r9, [pc, #0x2e4] */
    r0 = 0x27; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x31908: movs r0, #0x27 */
    *(float *)(r10 + (12)) = s0; /* 0x3190a: vstr s0, [r10, #12] */
    s0 = *(float *)(sp + (20)); /* 0x3190e: vldr s0, [sp, #20] */
    *(float *)(r10 + (8)) = s0; /* 0x31912: vstr s0, [r10, #8] */
    s0 = *(float *)(sp + (24)); /* 0x31916: vldr s0, [sp, #24] */
    *(float *)(r10 + (4)) = s0; /* 0x3191a: vstr s0, [r10, #4] */
    s0 = *(float *)(sp + (28)); /* 0x3191e: vldr s0, [sp, #28] */
    *(float *)(r10 + (0)) = s0; /* 0x31922: vstr s0, [r10] */
L31928:
    r2 = r10 + ((r0 << 2)); /* 0x31928: add.w r2, r10, r0, lsl #2 */
    r1 = r9 + ((r0 << 2)); /* 0x3192c: add.w r1, r9, r0, lsl #2 */
    s0 = *(float *)(r2 + (0)); /* 0x31930: vldr s0, [r2] */
    s3 = *(float *)(r1 + (0)); /* 0x31934: vldr s3, [r1] */
    s2 = *(float *)(r2 + (-4)); /* 0x31938: vldr s2, [r2, #-4] */
    s1 = *(float *)(r1 + (-4)); /* 0x3193c: vldr s1, [r1, #-4] */
    s29 = s29 + (s3 * s0); /* 0x31940: vmla.f32 s29, s3, s0 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x31944: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x31946: cmp.w r0, #0xffffffff */
    s29 = s29 + (s1 * s2); /* 0x3194a: vmla.f32 s29, s1, s2 */
    if (!z && n == v) { goto L31928; } /* 0x3194e: bgt 0x31928 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1928> */
    s0 = 0x1.99999a0000000p-4f; /* 0x31950: vldr s0, [pc, #668] */
    r0 = (uintptr_t)((uint8_t *)state + 300); /* 0x31954: ldr r0, [pc, #0x29c] */
    r3 = r0 - (0x20); /* 0x31956: sub.w r3, r0, #0x20 */
    r1 = r0 + (0x10); /* 0x3195a: add.w r1, r0, #0x10 */
    r2 = r0 - (0x10); /* 0x3195e: sub.w r2, r0, #0x10 */
    s15 = 0x1.99999a0000000p-1f; /* 0x31962: vldr s15, [pc, #660] */
    s1 = (s29 * s0); /* 0x31966: vmul.f32 s1, s29, s0 */
    *(float *)(r5 + (4)) = s28; /* 0x3196a: vstr s28, [r5, #4] */
    r12 = sp + (0x10); /* 0x3196e: add.w r12, sp, #0x10 */
    *(float *)(r0 + (0)) = s1; /* 0x31972: vstr s1, [r0] */
    s0 = *(float *)(r3 + (0)); /* 0x31976: vldr s0, [r3] */
    s6 = *(float *)(r3 + (4)); /* 0x3197a: vldr s6, [r3, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x3197e: vldr s2, [r0, #4] */
    s0 = (s1 * s0); /* 0x31982: vmul.f32 s0, s1, s0 */
    s7 = *(float *)(r3 + (8)); /* 0x31986: vldr s7, [r3, #8] */
    s3 = *(float *)(r0 + (8)); /* 0x3198a: vldr s3, [r0, #8] */
    s9 = *(float *)(r3 + (12)); /* 0x3198e: vldr s9, [r3, #12] */
    s0 = s0 + (s2 * s6); /* 0x31992: vmla.f32 s0, s2, s6 */
    s8 = *(float *)(r0 + (12)); /* 0x31996: vldr s8, [r0, #12] */
    s10 = *(float *)(r2 + (4)); /* 0x3199a: vldr s10, [r2, #4] */
    s4 = *(float *)(r1 + (4)); /* 0x3199e: vldr s4, [r1, #4] */
    s11 = *(float *)(r2 + (8)); /* 0x319a2: vldr s11, [r2, #8] */
    s5 = *(float *)(r1 + (8)); /* 0x319a6: vldr s5, [r1, #8] */
    s0 = s0 + (s3 * s7); /* 0x319aa: vmla.f32 s0, s3, s7 */
    s12 = *(float *)(r1 + (12)); /* 0x319ae: vldr s12, [r1, #12] */
    s13 = *(float *)(r2 + (12)); /* 0x319b2: vldr s13, [r2, #12] */
    s14 = *(float *)(r2 + (0)); /* 0x319b6: vldr s14, [r2] */
    r2 = 0x40400000u; /* 0x319ba: ldr r2, [pc, #0x240] */
    r3 = sp; /* 0x319bc: mov r3, sp */
    s0 = s0 + (s8 * s9); /* 0x319be: vmla.f32 s0, s8, s9 */
    s0 = s0 - (s4 * s10); /* 0x319c2: vmls.f32 s0, s4, s10 */
    s0 = s0 - (s5 * s11); /* 0x319c6: vmls.f32 s0, s5, s11 */
    s0 = s0 - (s12 * s13); /* 0x319ca: vmls.f32 s0, s12, s13 */
    s6 = (s0 / s14); /* 0x319ce: vdiv.f32 s6, s0, s14 */
    *(float *)(r1 + (0)) = s6; /* 0x319d2: vstr s6, [r1] */
    *(float *)(r0 + (12)) = s3; /* 0x319d6: vstr s3, [r0, #12] */
    *(float *)(r0 + (8)) = s2; /* 0x319da: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x319de: vstr s1, [r0, #4] */
    *(float *)(r1 + (12)) = s5; /* 0x319e2: vstr s5, [r1, #12] */
    *(float *)(r1 + (8)) = s4; /* 0x319e6: vstr s4, [r1, #8] */
    *(float *)(r1 + (4)) = s6; /* 0x319ea: vstr s6, [r1, #4] */
    s0 = (s6 * s15); /* 0x319ee: vmul.f32 s0, s6, s15 */
    s1 = *(float *)(r5 + (36)); /* 0x319f2: vldr s1, [r5, #36] */
    r0 = 0x0; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x319f6: movs r0, #0x0 */
    s2 = -3.000000e+00f; /* 0x319f8: vmov.f32 s2, #-3.000000e+00 */
    s28 = (s0 * s1); /* 0x319fc: vmul.f32 s28, s0, s1 */
    s3 = -2.000000e+00f; /* 0x31a00: vmov.f32 s3, #-2.000000e+00 */
    *(float *)(r5 + (8)) = s28; /* 0x31a04: vstr s28, [r5, #8] */
    s0 = *(float *)(r5 + (12)); /* 0x31a08: vldr s0, [r5, #12] */
    *(float *)(sp + (0)) = s0; /* 0x31a0c: vstr s0, [sp] */
    s4 = (s28 - s0); /* 0x31a10: vsub.f32 s4, s28, s0 */
    s5 = s0; /* 0x31a14: vmov.f32 s5, s0 */
    s1 = (s4 / s25); /* 0x31a18: vdiv.f32 s1, s4, s25 */
    s4 = s0; /* 0x31a1c: vmov.f32 s4, s0 */
    s4 = s4 + (s1 * s27); /* 0x31a20: vmla.f32 s4, s1, s27 */
    s5 = s5 + (s1 * s25); /* 0x31a24: vmla.f32 s5, s1, s25 */
    s0 = (s0 + s1); /* 0x31a28: vadd.f32 s0, s0, s1 */
    *(float *)(sp + (4)) = s0; /* 0x31a2c: vstr s0, [sp, #4] */
    *(float *)(sp + (8)) = s4; /* 0x31a30: vstr s4, [sp, #8] */
    *(float *)(sp + (12)) = s5; /* 0x31a34: vstr s5, [sp, #12] */
L31a38:
    r1 = r3 + ((r0 << 2)); /* 0x31a38: add.w r1, r3, r0, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x31a3c: vldr s0, [r1] */
    r1 = to_bits(s0); /* 0x31a40: vmov r1, s0 */
    fn = s16 < s0; fz = s16 == s0; fv = (s16 != s16) || (s0 != s0); fc = s16 >= s0 || fv; /* 0x31a44: vcmpe.f32 s16, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31a48: vmrs APSR_nzcv, fpscr */
    s1 = -s0; /* 0x31a4c: vneg.f32 s1, s0 */
    s1 = (!z && n == v) ? s1 : s0; /* 0x31a50: vselgt.f32 s1, s1, s0 */
    flags_sub(r1, r2, &n, &z, &c, &v); /* 0x31a54: cmp r1, r2 */
    if (n == v) { r1 = r12 + ((r0 << 2)); } /* 0x31a58: addge.w r1, r12, r0, lsl #2 */
    if (n == v) { *(float *)(r1 + (0)) = s25; } /* 0x31a5c: vstrge s25, [r1] */
    if (n == v) { goto L31b06; } /* 0x31a60: bge 0x31b06 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1b06> */
    r1 = to_bits(s0); /* 0x31a62: vmov r1, s0 */
    flags_add(r1, 0x3fc00000, &n, &z, &c, &v); /* 0x31a66: cmn.w r1, #0x3fc00000 */
    if (c) { r1 = r12 + ((r0 << 2)); } /* 0x31a6c: addhs.w r1, r12, r0, lsl #2 */
    if (c) { *(float *)(r1 + (0)) = s2; } /* 0x31a70: vstrhs s2, [r1] */
    if (c) { goto L31b06; } /* 0x31a74: bhs 0x31b06 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1b06> */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x31a76: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31a7a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31ac2; } /* 0x31a7e: ble 0x31ac2 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1ac2> */
    s1 = -s1; /* 0x31a80: vneg.f32 s1, s1 */
    s0 = s18; /* 0x31a84: vmov.f32 s0, s18 */
    r1 = r12 + ((r0 << 2)); /* 0x31a88: add.w r1, r12, r0, lsl #2 */
    s0 = s0 + (s1 * s26); /* 0x31a8c: vmla.f32 s0, s1, s26 */
    s0 = (s0 * s0); /* 0x31a90: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31a94: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31a98: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31a9c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31aa0: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31aa4: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31aa8: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31aac: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31ab0: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31ab4: vmul.f32 s0, s0, s0 */
    s0 = (s18 - s0); /* 0x31ab8: vsub.f32 s0, s18, s0 */
    s0 = (s0 * s25); /* 0x31abc: vmul.f32 s0, s0, s25 */
    goto L31b02; /* 0x31ac0: b 0x31b02 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1b02> */
L31ac2:
    s0 = (s1 * s3); /* 0x31ac2: vmul.f32 s0, s1, s3 */
    s1 = s18; /* 0x31ac6: vmov.f32 s1, s18 */
    r1 = r12 + ((r0 << 2)); /* 0x31aca: add.w r1, r12, r0, lsl #2 */
    s1 = s1 + (s0 * s26); /* 0x31ace: vmla.f32 s1, s0, s26 */
    s0 = (s1 * s1); /* 0x31ad2: vmul.f32 s0, s1, s1 */
    s0 = (s0 * s0); /* 0x31ad6: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31ada: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31ade: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31ae2: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31ae6: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31aea: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31aee: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31af2: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31af6: vmul.f32 s0, s0, s0 */
    s0 = (s18 - s0); /* 0x31afa: vsub.f32 s0, s18, s0 */
    s0 = (s0 * s2); /* 0x31afe: vmul.f32 s0, s0, s2 */
L31b02:
    *(float *)(r1 + (0)) = s0; /* 0x31b02: vstr s0, [r1] */
L31b06:
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x31b06: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x31b08: cmp r0, #0x4 */
    if (n != v) { goto L31a38; } /* 0x31b0a: blt 0x31a38 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1a38> */
    r1 = (uintptr_t)((uint8_t *)state + 708); /* 0x31b0c: ldr r1, [pc, #0xf0] */
    r2 = 0x90; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x31b0e: movs r2, #0x90 */
    s29 = s16; /* 0x31b10: vmov.f32 s29, s16 */
    r10 = r1; /* 0x31b14: mov r10, r1 */
    r0 = r10 + (0x10); /* 0x31b16: add.w r0, r10, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x31b1a: bl 0x300b2 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0xb2> */
    s0 = *(float *)(sp + (16)); /* 0x31b1e: vldr s0, [sp, #16] */
    r0 = 0x27; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x31b22: movs r0, #0x27 */
    *(float *)(r10 + (12)) = s0; /* 0x31b24: vstr s0, [r10, #12] */
    s0 = *(float *)(sp + (20)); /* 0x31b28: vldr s0, [sp, #20] */
    *(float *)(r10 + (8)) = s0; /* 0x31b2c: vstr s0, [r10, #8] */
    s0 = *(float *)(sp + (24)); /* 0x31b30: vldr s0, [sp, #24] */
    *(float *)(r10 + (4)) = s0; /* 0x31b34: vstr s0, [r10, #4] */
    s0 = *(float *)(sp + (28)); /* 0x31b38: vldr s0, [sp, #28] */
    *(float *)(r10 + (0)) = s0; /* 0x31b3c: vstr s0, [r10] */
L31b40:
    r1 = r9 + ((r0 << 2)); /* 0x31b40: add.w r1, r9, r0, lsl #2 */
    r2 = r10 + ((r0 << 2)); /* 0x31b44: add.w r2, r10, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x31b48: vldr s2, [r1] */
    s3 = *(float *)(r2 + (0)); /* 0x31b4c: vldr s3, [r2] */
    s1 = *(float *)(r1 + (-4)); /* 0x31b50: vldr s1, [r1, #-4] */
    s0 = *(float *)(r2 + (-4)); /* 0x31b54: vldr s0, [r2, #-4] */
    s29 = s29 + (s2 * s3); /* 0x31b58: vmla.f32 s29, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x31b5c: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x31b5e: cmp.w r0, #0xffffffff */
    s29 = s29 + (s1 * s0); /* 0x31b62: vmla.f32 s29, s1, s0 */
    if (!z && n == v) { goto L31b40; } /* 0x31b66: bgt 0x31b40 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1b40> */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31b68: ldr r0, [pc, #0x98] */
    *(float *)(r0 + (12)) = s28; /* 0x31b6a: vstr s28, [r0, #12] */
    r0 = (uintptr_t)((uint8_t *)state + 344); /* 0x31b6e: ldr r0, [pc, #0x98] */
    *(float *)(r0 + (0)) = s29; /* 0x31b70: vstr s29, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31b74: subs r0, #0xc */
    s2 = *(float *)(r0 + (0)); /* 0x31b76: vldr s2, [r0] */
    s1 = *(float *)(r0 + (4)); /* 0x31b7a: vldr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31b7e: adds r0, #0xc */
    s2 = (s29 * s2); /* 0x31b80: vmul.f32 s2, s29, s2 */
    s0 = *(float *)(r0 + (4)); /* 0x31b84: vldr s0, [r0, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x31b88: vldr s3, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31b8c: subs r0, #0xc */
    s2 = s2 + (s0 * s1); /* 0x31b8e: vmla.f32 s2, s0, s1 */
    s4 = *(float *)(r0 + (8)); /* 0x31b92: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x31b96: ldr r0, [pc, #0x74] */
    s5 = *(float *)(r0 + (0)); /* 0x31b98: vldr s5, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 356); /* 0x31b9c: ldr r0, [pc, #0x70] */
    s2 = s2 + (s3 * s4); /* 0x31b9e: vmla.f32 s2, s3, s4 */
    s1 = *(float *)(r0 + (4)); /* 0x31ba2: vldr s1, [r0, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x31ba6: vldr s3, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x31baa: ldr r0, [pc, #0x60] */
    s2 = s2 - (s1 * s5); /* 0x31bac: vmls.f32 s2, s1, s5 */
    s4 = *(float *)(r0 + (4)); /* 0x31bb0: vldr s4, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 356); /* 0x31bb4: ldr r0, [pc, #0x58] */
    s2 = s2 - (s3 * s4); /* 0x31bb6: vmls.f32 s2, s3, s4 */
    *(float *)(r0 + (0)) = s2; /* 0x31bba: vstr s2, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31bbe: subs r0, #0xc */
    *(float *)(r0 + (8)) = s0; /* 0x31bc0: vstr s0, [r0, #8] */
    *(float *)(r0 + (4)) = s29; /* 0x31bc4: vstr s29, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31bc8: adds r0, #0xc */
    *(float *)(r0 + (8)) = s1; /* 0x31bca: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31bce: vstr s2, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31bd2: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s2; /* 0x31bd4: vstr s2, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31bd8: subs r0, #0xc */
    goto L31c14; /* 0x31bda: b 0x31c14 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x1c14> */
L31c14:
    s0 = *(float *)(r0 + (0)); /* 0x31c14: vldr s0, [r0] */
    s1 = *(float *)(r0 + (4)); /* 0x31c18: vldr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31c1c: adds r0, #0xc */
    r1 = (uintptr_t)((uint8_t *)state + 416); /* 0x31c1e: ldr r1, [pc, #0x1f8] */
    s0 = (s2 * s0); /* 0x31c20: vmul.f32 s0, s2, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x31c24: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31c28: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31c2c: subs r0, #0xc */
    r3 = (uintptr_t)((uint8_t *)state + 88); /* 0x31c2e: ldr r3, [pc, #0x1ec] */
    s0 = s0 + (s3 * s1); /* 0x31c30: vmla.f32 s0, s3, s1 */
    s5 = *(float *)(r0 + (8)); /* 0x31c34: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 80); /* 0x31c38: ldr r0, [pc, #0x1d4] */
    s6 = *(float *)(r0 + (0)); /* 0x31c3a: vldr s6, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 392); /* 0x31c3e: ldr r0, [pc, #0x1d4] */
    s0 = s0 + (s4 * s5); /* 0x31c40: vmla.f32 s0, s4, s5 */
    s1 = *(float *)(r0 + (4)); /* 0x31c44: vldr s1, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31c48: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 80); /* 0x31c4c: ldr r0, [pc, #0x1c0] */
    s0 = s0 - (s1 * s6); /* 0x31c4e: vmls.f32 s0, s1, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31c52: vldr s5, [r0, #4] */
    r0 = r1 - (0xc); /* 0x31c56: sub.w r0, r1, #0xc */
    r2 = r0 - (0xc); /* 0x31c5a: sub.w r2, r0, #0xc */
    s0 = s0 - (s4 * s5); /* 0x31c5e: vmls.f32 s0, s4, s5 */
    *(float *)(r2 + (0)) = s0; /* 0x31c62: vstr s0, [r2] */
    r2 = r0 - (0x18); /* 0x31c66: sub.w r2, r0, #0x18 */
    *(float *)(r2 + (8)) = s3; /* 0x31c6a: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s2; /* 0x31c6e: vstr s2, [r2, #4] */
    r2 = r0 - (0xc); /* 0x31c72: sub.w r2, r0, #0xc */
    *(float *)(r2 + (8)) = s1; /* 0x31c76: vstr s1, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x31c7a: vstr s0, [r2, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x31c7e: vstr s0, [r1] */
    s2 = *(float *)(r0 + (0)); /* 0x31c82: vldr s2, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x31c86: vldr s3, [r0, #4] */
    s1 = *(float *)(r1 + (4)); /* 0x31c8a: vldr s1, [r1, #4] */
    s2 = (s0 * s2); /* 0x31c8e: vmul.f32 s2, s0, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x31c92: vldr s5, [r0, #8] */
    s4 = *(float *)(r1 + (8)); /* 0x31c96: vldr s4, [r1, #8] */
    r2 = r0 + (0x18); /* 0x31c9a: add.w r2, r0, #0x18 */
    s2 = s2 + (s1 * s3); /* 0x31c9e: vmla.f32 s2, s1, s3 */
    s6 = *(float *)(r3 + (0)); /* 0x31ca2: vldr s6, [r3] */
    s3 = *(float *)(r2 + (4)); /* 0x31ca6: vldr s3, [r2, #4] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x31caa: adds r0, #0x30 */
    r12 = r0 + (0x18); /* 0x31cac: add.w r12, r0, #0x18 */
    s2 = s2 + (s4 * s5); /* 0x31cb0: vmla.f32 s2, s4, s5 */
    s5 = *(float *)(r3 + (4)); /* 0x31cb4: vldr s5, [r3, #4] */
    s4 = *(float *)(r2 + (8)); /* 0x31cb8: vldr s4, [r2, #8] */
    r3 = r0 - (0xc); /* 0x31cbc: sub.w r3, r0, #0xc */
    s2 = s2 - (s3 * s6); /* 0x31cc0: vmls.f32 s2, s3, s6 */
    s2 = s2 - (s4 * s5); /* 0x31cc4: vmls.f32 s2, s4, s5 */
    *(float *)(r2 + (0)) = s2; /* 0x31cc8: vstr s2, [r2] */
    *(float *)(r1 + (8)) = s1; /* 0x31ccc: vstr s1, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x31cd0: vstr s0, [r1, #4] */
    *(float *)(r2 + (8)) = s3; /* 0x31cd4: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s2; /* 0x31cd8: vstr s2, [r2, #4] */
    *(float *)(r0 + (0)) = s2; /* 0x31cdc: vstr s2, [r0] */
    s1 = *(float *)(r3 + (0)); /* 0x31ce0: vldr s1, [r3] */
    s0 = *(float *)(r3 + (4)); /* 0x31ce4: vldr s0, [r3, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x31ce8: vldr s3, [r0, #4] */
    s1 = (s2 * s1); /* 0x31cec: vmul.f32 s1, s2, s1 */
    s5 = *(float *)(r3 + (8)); /* 0x31cf0: vldr s5, [r3, #8] */
    s4 = *(float *)(r0 + (8)); /* 0x31cf4: vldr s4, [r0, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 96); /* 0x31cf8: ldr r2, [pc, #0x124] */
    r1 = r0 + (0xc); /* 0x31cfa: add.w r1, r0, #0xc */
    s1 = s1 + (s3 * s0); /* 0x31cfe: vmla.f32 s1, s3, s0 */
    s0 = *(float *)(r1 + (4)); /* 0x31d02: vldr s0, [r1, #4] */
    s6 = *(float *)(r2 + (0)); /* 0x31d06: vldr s6, [r2] */
    s1 = s1 + (s4 * s5); /* 0x31d0a: vmla.f32 s1, s4, s5 */
    s5 = *(float *)(r2 + (4)); /* 0x31d0e: vldr s5, [r2, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x31d12: vldr s4, [r1, #8] */
    r2 = r0 + (0x24); /* 0x31d16: add.w r2, r0, #0x24 */
    s1 = s1 - (s0 * s6); /* 0x31d1a: vmls.f32 s1, s0, s6 */
    s1 = s1 - (s4 * s5); /* 0x31d1e: vmls.f32 s1, s4, s5 */
    *(float *)(r1 + (0)) = s1; /* 0x31d22: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x31d26: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31d2a: vstr s2, [r0, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x31d2e: vstr s0, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31d32: vstr s1, [r1, #4] */
    *(float *)(r2 + (0)) = s1; /* 0x31d36: vstr s1, [r2] */
    s0 = *(float *)(r12 + (0)); /* 0x31d3a: vldr s0, [r12] */
    s2 = *(float *)(r12 + (4)); /* 0x31d3e: vldr s2, [r12, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x31d42: vldr s3, [r2, #4] */
    s0 = (s1 * s0); /* 0x31d46: vmul.f32 s0, s1, s0 */
    s5 = *(float *)(r12 + (8)); /* 0x31d4a: vldr s5, [r12, #8] */
    s4 = *(float *)(r2 + (8)); /* 0x31d4e: vldr s4, [r2, #8] */
    r3 = r0 + (0x30); /* 0x31d52: add.w r3, r0, #0x30 */
    r0 = (uintptr_t)((uint8_t *)state + 104); /* 0x31d56: ldr r0, [pc, #0xcc] */
    s0 = s0 + (s3 * s2); /* 0x31d58: vmla.f32 s0, s3, s2 */
    s2 = *(float *)(r3 + (4)); /* 0x31d5c: vldr s2, [r3, #4] */
    s6 = *(float *)(r0 + (0)); /* 0x31d60: vldr s6, [r0] */
    s0 = s0 + (s4 * s5); /* 0x31d64: vmla.f32 s0, s4, s5 */
    s5 = *(float *)(r0 + (4)); /* 0x31d68: vldr s5, [r0, #4] */
    s4 = *(float *)(r3 + (8)); /* 0x31d6c: vldr s4, [r3, #8] */
    r0 = r1 + (0x3c); /* 0x31d70: add.w r0, r1, #0x3c */
    r1 = r0 - (0xc); /* 0x31d74: sub.w r1, r0, #0xc */
    s0 = s0 - (s2 * s6); /* 0x31d78: vmls.f32 s0, s2, s6 */
    s0 = s0 - (s4 * s5); /* 0x31d7c: vmls.f32 s0, s4, s5 */
    *(float *)(r3 + (0)) = s0; /* 0x31d80: vstr s0, [r3] */
    *(float *)(r2 + (8)) = s3; /* 0x31d84: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x31d88: vstr s1, [r2, #4] */
    *(float *)(r3 + (8)) = s2; /* 0x31d8c: vstr s2, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x31d90: vstr s0, [r3, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x31d94: vstr s0, [r0] */
    s1 = *(float *)(r1 + (0)); /* 0x31d98: vldr s1, [r1] */
    s2 = *(float *)(r1 + (4)); /* 0x31d9c: vldr s2, [r1, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x31da0: vldr s4, [r0, #4] */
    s1 = (s0 * s1); /* 0x31da4: vmul.f32 s1, s0, s1 */
    s5 = *(float *)(r1 + (8)); /* 0x31da8: vldr s5, [r1, #8] */
    s3 = *(float *)(r0 + (8)); /* 0x31dac: vldr s3, [r0, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 112); /* 0x31db0: ldr r2, [pc, #0x74] */
    r1 = r0 + (0xc); /* 0x31db2: add.w r1, r0, #0xc */
    s1 = s1 + (s4 * s2); /* 0x31db6: vmla.f32 s1, s4, s2 */
    s2 = *(float *)(r1 + (8)); /* 0x31dba: vldr s2, [r1, #8] */
    s6 = *(float *)(r2 + (0)); /* 0x31dbe: vldr s6, [r2] */
    s1 = s1 + (s3 * s5); /* 0x31dc2: vmla.f32 s1, s3, s5 */
    s3 = *(float *)(r1 + (4)); /* 0x31dc6: vldr s3, [r1, #4] */
    s5 = *(float *)(r2 + (4)); /* 0x31dca: vldr s5, [r2, #4] */
    s1 = s1 - (s3 * s6); /* 0x31dce: vmls.f32 s1, s3, s6 */
    s6 = 0x1.6666660000000p-2f; /* 0x31dd2: vldr s6, [pc, #88] */
    s1 = s1 - (s2 * s5); /* 0x31dd6: vmls.f32 s1, s2, s5 */
    *(float *)(r1 + (0)) = s1; /* 0x31dda: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s4; /* 0x31dde: vstr s4, [r0, #8] */
    s2 = (s1 * s6); /* 0x31de2: vmul.f32 s2, s1, s6 */
    *(float *)(r0 + (4)) = s0; /* 0x31de6: vstr s0, [r0, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x31dea: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31dee: vstr s1, [r1, #4] */
    *(float *)(r6 + (0)) = s2; /* 0x31df2: vstr s2, [r6] */
    *(float *)(r6 + (4)) = s2; /* 0x31df6: vstr s2, [r6, #4] */
L31dfa:
    flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x31dfa: adds r4, r4, #0x2 */
    flags_sub(r4, r7, &n, &z, &c, &v); /* 0x31dfc: cmp r4, r7 */
    if (n != v) { goto L313b4; } /* 0x31dfe: blt.w 0x313b4 <_binary__workspace_AmperoMini_Effects_stock_AMP_42_RectorDualV_bin_start+0x13b4> */
    return; /* 0x31e0a: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
