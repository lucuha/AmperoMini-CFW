/* C transcription of AMP/09_BlackPrince.bin. SHA-256: 58f6bd03146c2092d23117fe72944936a3e6d9dbd5d57d3bd5e862879b86f1da. */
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

static float state[212];

static const float stock_constants[] = {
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
    uintptr_t r0 = 0, r1 = 0, r2 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    s17 = 1.000000e+00f; /* 0x315c0: vmov.f32 s17, #1.000000e+00 */
    s3 = 3.000000e+00f; /* 0x315c4: vmov.f32 s3, #3.000000e+00 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x315c8: ldr r2, [pc, #0xe4] */
    s10 = 0x1.4b11e80000000p+0f; /* 0x315ca: vldr s10, [pc, #232] */
    s16 = 0x1.df9eea0000000p-10f; /* 0x315ce: vldr s16, [pc, #232] */
    s4 = 0x1.738c7a0000000p-10f; /* 0x315d2: vldr s4, [pc, #232] */
    s8 = 0x1.ca14700000000p-4f; /* 0x315d6: vldr s8, [pc, #232] */
    s7 = -0x1.3497520000000p-2f; /* 0x315da: vldr s7, [pc, #232] */
    s5 = 0x1.136b540000000p-2f; /* 0x315de: vldr s5, [pc, #232] */
    s6 = 0x1.741f500000000p-10f; /* 0x315e2: vldr s6, [pc, #232] */
    s15 = 0x1.4564760000000p-4f; /* 0x315e6: vldr s15, [pc, #232] */
    s19 = 0x1.cbcb520000000p-1f; /* 0x315ea: vldr s19, [pc, #232] */
    s14 = 0x1.4ef39c0000000p-10f; /* 0x315ee: vldr s14, [pc, #232] */
    s9 = 0x1.3ff25e0000000p-13f; /* 0x315f2: vldr s9, [pc, #232] */
    s11 = 0x1.ecddb00000000p-14f; /* 0x315f6: vldr s11, [pc, #232] */
    s18 = -0x1.bdcb360000000p+1f; /* 0x315fa: vldr s18, [pc, #232] */
    s13 = 0x1.4ebe540000000p-10f; /* 0x315fe: vldr s13, [pc, #232] */
    s2 = 0x1.8b351a0000000p+1f; /* 0x31602: vldr s2, [pc, #232] */
    s0 = *(float *)(r2 + (12)); /* 0x31606: vldr s0, [r2, #12] */
    s12 = 0x1.df69a20000000p-10f; /* 0x3160a: vldr s12, [pc, #228] */
    s1 = *(float *)(r2 + (20)); /* 0x3160e: vldr s1, [r2, #20] */
    s16 = s16 + (s0 * s10); /* 0x31612: vmla.f32 s16, s0, s10 */
    s12 = -s12 + (s0 * s2); /* 0x31616: vnmls.f32 s12, s0, s2 */
    s10 = (s0 * s8); /* 0x3161a: vmul.f32 s10, s0, s8 */
    s7 = (s0 * s7); /* 0x3161e: vmul.f32 s7, s0, s7 */
    s5 = (s0 * s5); /* 0x31622: vmul.f32 s5, s0, s5 */
    s8 = (s1 * s4); /* 0x31626: vmul.f32 s8, s1, s4 */
    s2 = (s17 / s16); /* 0x3162a: vdiv.f32 s2, s17, s16 */
    s10 = s10 + (s1 * s6); /* 0x3162e: vmla.f32 s10, s1, s6 */
    s3 = (s0 * s3); /* 0x31632: vmul.f32 s3, s0, s3 */
    s7 = s7 - (s1 * s4); /* 0x31636: vmls.f32 s7, s1, s4 */
    s5 = s5 - (s1 * s6); /* 0x3163a: vmls.f32 s5, s1, s6 */
    s8 = s8 - (s0 * s15); /* 0x3163e: vmls.f32 s8, s0, s15 */
    s14 = s14 - (s0 * s19); /* 0x31642: vmls.f32 s14, s0, s19 */
    s10 = s10 + (s0 * s1); /* 0x31646: vmla.f32 s10, s0, s1 */
    s13 = -s13 + (s0 * s18); /* 0x3164a: vnmls.f32 s13, s0, s18 */
    s7 = s7 - (s3 * s1); /* 0x3164e: vmls.f32 s7, s3, s1 */
    s5 = s5 + (s3 * s1); /* 0x31652: vmla.f32 s5, s3, s1 */
    s8 = s8 - (s0 * s1); /* 0x31656: vmls.f32 s8, s0, s1 */
    r0 = (uintptr_t)((uint8_t *)state + 280); /* 0x3165a: ldr r0, [pc, #0x98] */
    s0 = (s10 + s9); /* 0x3165c: vadd.f32 s0, s10, s9 */
    r1 = r0 + (0x10); /* 0x31660: add.w r1, r0, #0x10 */
    s3 = (s7 - s11); /* 0x31664: vsub.f32 s3, s7, s11 */
    s4 = (s5 - s9); /* 0x31668: vsub.f32 s4, s5, s9 */
    s1 = (s0 * s2); /* 0x3166c: vmul.f32 s1, s0, s2 */
    s5 = (s8 + s11); /* 0x31670: vadd.f32 s5, s8, s11 */
    s3 = (s3 * s2); /* 0x31674: vmul.f32 s3, s3, s2 */
    s0 = (s4 * s2); /* 0x31678: vmul.f32 s0, s4, s2 */
    *(float *)(r0 + (0)) = s1; /* 0x3167c: vstr s1, [r0] */
    s4 = (s5 * s2); /* 0x31680: vmul.f32 s4, s5, s2 */
    s5 = (s13 * s2); /* 0x31684: vmul.f32 s5, s13, s2 */
    *(float *)(r0 + (4)) = s3; /* 0x31688: vstr s3, [r0, #4] */
    s6 = (s12 * s2); /* 0x3168c: vmul.f32 s6, s12, s2 */
    *(float *)(r0 + (8)) = s0; /* 0x31690: vstr s0, [r0, #8] */
    s2 = (s14 * s2); /* 0x31694: vmul.f32 s2, s14, s2 */
    *(float *)(r0 + (12)) = s4; /* 0x31698: vstr s4, [r0, #12] */
    *(float *)(r1 + (0)) = s5; /* 0x3169c: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s6; /* 0x316a0: vstr s6, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x316a4: vstr s2, [r1, #8] */
    return; /* 0x316ac: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    uintptr_t r0 = (uintptr_t)knob, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    s1 = 1.000000e+00f; /* 0x304dc: vmov.f32 s1, #1.000000e+00 */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x304e4: ldrh r1, [r0] */
    s7 = 0x0.0p+0f; /* 0x304e6: vldr s7, [pc, #1016] */
    s8 = 0x0.0p+0f; /* 0x304ea: vldr s8, [pc, #1012] */
    s9 = 0x1.190cea0000000p+2f; /* 0x304ee: vldr s9, [pc, #1012] */
    s10 = -0x1.06c8740000000p+3f; /* 0x304f2: vldr s10, [pc, #1012] */
    s11 = 0x1.e90bee0000000p+1f; /* 0x304f6: vldr s11, [pc, #1012] */
    s12 = -0x1.dea2aa0000000p+0f; /* 0x304fa: vldr s12, [pc, #1012] */
    s13 = 0x1.bd499e0000000p-1f; /* 0x304fe: vldr s13, [pc, #1012] */
    s14 = 0x1.9973ac0000000p+2f; /* 0x30502: vldr s14, [pc, #1012] */
    s15 = 0x1.06c8740000000p+3f; /* 0x30506: vldr s15, [pc, #1012] */
    s16 = 0x1.22634e0000000p+1f; /* 0x3050a: vldr s16, [pc, #1012] */
    s2 = 0x1.3b6b3e0000000p+0f; /* 0x3050e: vldr s2, [pc, #1012] */
    s3 = 0x1.3e19900000000p-2f; /* 0x30512: vldr s3, [pc, #1012] */
    s4 = 0x1.06c8740000000p+3f; /* 0x30516: vldr s4, [pc, #996] */
    s5 = 0x1.75e2040000000p-2f; /* 0x3051a: vldr s5, [pc, #1008] */
    s17 = 0x1.d9a58e0000000p-6f; /* 0x3051e: vldr s17, [pc, #1008] */
    s18 = 0x1.77cf440000000p-21f; /* 0x30522: vldr s18, [pc, #1008] */
    s19 = 0x1.040bfe0000000p-16f; /* 0x30526: vldr s19, [pc, #1008] */
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x3052a: ldr r2, [pc, #0x3f0] */
    r1 = r2 + ((r1 << 2)); /* 0x3052c: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 2048); /* 0x30530: ldr r2, [pc, #0x3f0] */
    s0 = *(float *)(r1 + (0)); /* 0x30532: vldr s0, [r1] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x30536: ldr r1, [pc, #0x3e8] */
    *(float *)(r1 + (4)) = s0; /* 0x30538: vstr s0, [r1, #4] */
    r1 = *(uint16_t *)(r0 + (2)); /* 0x3053c: ldrh r1, [r0, #0x2] */
    s6 = *(float *)(r2 + (0)); /* 0x3053e: vldr s6, [r2] */
    s0 = from_bits(r1); /* 0x30542: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x30546: ldr r1, [pc, #0x3d8] */
    r2 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30548: ldr r2, [pc, #0x3d0] */
    s0 = (float)to_bits(s0); /* 0x3054a: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s6); /* 0x3054e: vmul.f32 s0, s0, s6 */
    *(float *)(r1 + (28)) = s0; /* 0x30552: vstr s0, [r1, #28] */
    r1 = *(uint16_t *)(r0 + (4)); /* 0x30556: ldrh r1, [r0, #0x4] */
    r1 = r2 + ((r1 << 2)); /* 0x30558: add.w r1, r2, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x3055c: vldr s0, [r1] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x30560: ldr r1, [pc, #0x3bc] */
    *(float *)(r1 + (12)) = s0; /* 0x30562: vstr s0, [r1, #12] */
    r0 = *(uint16_t *)(r0 + (6)); /* 0x30566: ldrh r0, [r0, #0x6] */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x30568: ldr r1, [pc, #0x3bc] */
    r0 = r1 + ((r0 << 2)); /* 0x3056a: add.w r0, r1, r0, lsl #2 */
    s0 = *(float *)(r0 + (0)); /* 0x3056e: vldr s0, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x30572: ldr r0, [pc, #0x3ac] */
    *(float *)(r0 + (20)) = s0; /* 0x30574: vstr s0, [r0, #20] */
    *(float *)(r0 + (32)) = s1; /* 0x30578: vstr s1, [r0, #32] */
    *(float *)(r0 + (36)) = s7; /* 0x3057c: vstr s7, [r0, #36] */
    *(float *)(r0 + (40)) = s8; /* 0x30580: vstr s8, [r0, #40] */
    r0 = (uintptr_t)((uint8_t *)state + 172); /* 0x30584: ldr r0, [pc, #0x3a4] */
    *(float *)(r0 + (0)) = s9; /* 0x30586: vstr s9, [r0] */
    *(float *)(r0 + (4)) = s10; /* 0x3058a: vstr s10, [r0, #4] */
    *(float *)(r0 + (8)) = s11; /* 0x3058e: vstr s11, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 44); /* 0x30592: ldr r0, [pc, #0x39c] */
    *(float *)(r0 + (0)) = s12; /* 0x30594: vstr s12, [r0] */
    *(float *)(r0 + (4)) = s13; /* 0x30598: vstr s13, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 208); /* 0x3059c: ldr r0, [pc, #0x394] */
    *(float *)(r0 + (0)) = s14; /* 0x3059e: vstr s14, [r0] */
    *(float *)(r0 + (4)) = s15; /* 0x305a2: vstr s15, [r0, #4] */
    *(float *)(r0 + (8)) = s16; /* 0x305a6: vstr s16, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 52); /* 0x305aa: ldr r0, [pc, #0x38c] */
    *(float *)(r0 + (0)) = s2; /* 0x305ac: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x305b0: vstr s3, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 244); /* 0x305b4: ldr r0, [pc, #0x384] */
    *(float *)(r0 + (0)) = s4; /* 0x305b6: vstr s4, [r0] */
    *(float *)(r0 + (4)) = s5; /* 0x305ba: vstr s5, [r0, #4] */
    *(float *)(r0 + (8)) = s17; /* 0x305be: vstr s17, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 60); /* 0x305c2: ldr r0, [pc, #0x37c] */
    *(float *)(r0 + (0)) = s18; /* 0x305c4: vstr s18, [r0] */
    *(float *)(r0 + (4)) = s19; /* 0x305c8: vstr s19, [r0, #4] */
    update_tone(); /* 0x305cc: bl 0x315bc <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0x15bc> */
    s0 = 0x1.4f69920000000p+0f; /* 0x305d0: vldr s0, [pc, #880] */
    r1 = 0x0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x305d4: movs r1, #0x0 */
    s6 = 0x1.6a89ba0000000p-1f; /* 0x305d6: vldr s6, [pc, #880] */
    s7 = -0x1.4f69920000000p+0f; /* 0x305da: vldr s7, [pc, #880] */
    s8 = 0x1.3477fc0000000p-1f; /* 0x305de: vldr s8, [pc, #880] */
    s9 = -0x1.7e354c0000000p+0f; /* 0x305e2: vldr s9, [pc, #880] */
    s10 = 0x1.fbb28c0000000p-2f; /* 0x305e6: vldr s10, [pc, #880] */
    s11 = 0x1.4fd3620000000p-1f; /* 0x305ea: vldr s11, [pc, #880] */
    s12 = -0x1.4f69920000000p+0f; /* 0x305ee: vldr s12, [pc, #860] */
    s13 = 0x1.4f0b180000000p-1f; /* 0x305f2: vldr s13, [pc, #876] */
    s14 = -0x1.dd3dce0000000p+0f; /* 0x305f6: vldr s14, [pc, #876] */
    s15 = 0x1.bc69620000000p-1f; /* 0x305fa: vldr s15, [pc, #876] */
    s16 = 0x1.a1dc6c0000000p-1f; /* 0x305fe: vldr s16, [pc, #876] */
    s28 = -0x1.4f69920000000p+0f; /* 0x30602: vldr s28, [pc, #840] */
    s17 = 0x1.ffdb240000000p-2f; /* 0x30606: vldr s17, [pc, #872] */
    s18 = -0x1.fee2da0000000p+0f; /* 0x3060a: vldr s18, [pc, #872] */
    s19 = 0x1.fdcce60000000p-1f; /* 0x3060e: vldr s19, [pc, #872] */
    s20 = 0x1.500d400000000p-1f; /* 0x30612: vldr s20, [pc, #872] */
    s27 = -0x1.4f69920000000p+0f; /* 0x30616: vldr s27, [pc, #820] */
    s22 = 0x1.4ec9600000000p-1f; /* 0x3061a: vldr s22, [pc, #868] */
    s23 = -0x1.3c7ca40000000p+0f; /* 0x3061e: vldr s23, [pc, #868] */
    s24 = 0x1.ea645e0000000p-2f; /* 0x30622: vldr s24, [pc, #868] */
    s25 = 0x1.87b11e0000000p-1f; /* 0x30626: vldr s25, [pc, #868] */
    s26 = -0x1.4f69920000000p+0f; /* 0x3062a: vldr s26, [pc, #800] */
    s21 = 0x1.2908c00000000p-1f; /* 0x3062e: vldr s21, [pc, #864] */
    s1 = -0x1.28686c0000000p+0f; /* 0x30632: vldr s1, [pc, #864] */
    s2 = 0x1.3c25f80000000p-2f; /* 0x30636: vldr s2, [pc, #864] */
    s3 = -0x1.1f8a360000000p+0f; /* 0x3063a: vldr s3, [pc, #864] */
    s4 = 0x1.2492580000000p-2f; /* 0x3063e: vldr s4, [pc, #864] */
    s5 = -0x1.ff559a0000000p+0f; /* 0x30642: vldr s5, [pc, #864] */
    r0 = (uintptr_t)((uint8_t *)state + 340); /* 0x30646: ldr r0, [pc, #0x360] */
    *(float *)(r0 + (0)) = s6; /* 0x30648: vstr s6, [r0] */
    s6 = 0x1.febcb60000000p-1f; /* 0x3064c: vldr s6, [pc, #860] */
    *(float *)(r0 + (4)) = s7; /* 0x30650: vstr s7, [r0, #4] */
    s7 = 0x1.180f040000000p+0f; /* 0x30654: vldr s7, [pc, #856] */
    *(float *)(r0 + (8)) = s8; /* 0x30658: vstr s8, [r0, #8] */
    s8 = -0x1.4f69920000000p+0f; /* 0x3065c: vldr s8, [pc, #748] */
    r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x30660: ldr r0, [pc, #0x350] */
    *(float *)(r0 + (0)) = s9; /* 0x30662: vstr s9, [r0] */
    s9 = 0x1.daec660000000p-3f; /* 0x30666: vldr s9, [pc, #848] */
    *(float *)(r0 + (4)) = s10; /* 0x3066a: vstr s10, [r0, #4] */
    s10 = -0x1.4d99380000000p-3f; /* 0x3066e: vldr s10, [pc, #844] */
    r0 = (uintptr_t)((uint8_t *)state + 376); /* 0x30672: ldr r0, [pc, #0x34c] */
    r2 = (uintptr_t)((uint8_t *)state + 116); /* 0x30674: ldr r2, [pc, #0x34c] */
    *(float *)(r0 + (0)) = s11; /* 0x30676: vstr s11, [r0] */
    s11 = 0x1.2dbf560000000p-7f; /* 0x3067a: vldr s11, [pc, #844] */
    *(float *)(r0 + (4)) = s12; /* 0x3067e: vstr s12, [r0, #4] */
    s12 = 0x1.e013980000000p-1f; /* 0x30682: vldr s12, [pc, #840] */
    *(float *)(r0 + (8)) = s13; /* 0x30686: vstr s13, [r0, #8] */
    r12 = r0 + (0xd8); /* 0x3068a: add.w r12, r0, #0xd8 */
    s13 = -0x1.4f69920000000p+0f; /* 0x3068e: vldr s13, [pc, #700] */
    r0 = r2 - (0x28); /* 0x30692: sub.w r0, r2, #0x28 */
    *(float *)(r0 + (0)) = s14; /* 0x30696: vstr s14, [r0] */
    s14 = 0x1.f1e7740000000p-2f; /* 0x3069a: vldr s14, [pc, #820] */
    *(float *)(r0 + (4)) = s15; /* 0x3069e: vstr s15, [r0, #4] */
    s15 = -0x1.bafb860000000p+0f; /* 0x306a2: vldr s15, [pc, #816] */
    r0 = r12 - (0xb4); /* 0x306a6: sub.w r0, r12, #0xb4 */
    r9 = r2 + (0x8); /* 0x306aa: add.w r9, r2, #0x8 */
    *(float *)(r0 + (0)) = s16; /* 0x306ae: vstr s16, [r0] */
    s16 = 0x1.93a2be0000000p-1f; /* 0x306b2: vldr s16, [pc, #804] */
    *(float *)(r0 + (4)) = s28; /* 0x306b6: vstr s28, [r0, #4] */
    *(float *)(r0 + (8)) = s17; /* 0x306ba: vstr s17, [r0, #8] */
    flags_add(r0, 0xd8, &n, &z, &c, &v); r0 = r0 + (0xd8); /* 0x306be: adds r0, #0xd8 */
    s17 = -0x1.a849ec0000000p-2f; /* 0x306c0: vldr s17, [pc, #792] */
    r3 = r2 - (0x20); /* 0x306c4: sub.w r3, r2, #0x20 */
    *(float *)(r3 + (0)) = s18; /* 0x306c8: vstr s18, [r3] */
    s18 = 0x1.ce090c0000000p-6f; /* 0x306cc: vldr s18, [pc, #784] */
    *(float *)(r3 + (4)) = s19; /* 0x306d0: vstr s19, [r3, #4] */
    s19 = -0x1.17f0540000000p+0f; /* 0x306d4: vldr s19, [pc, #780] */
    r3 = r0 - (0xb4); /* 0x306d8: sub.w r3, r0, #0xb4 */
    r8 = r2 + (0x10); /* 0x306dc: add.w r8, r2, #0x10 */
    *(float *)(r3 + (0)) = s20; /* 0x306e0: vstr s20, [r3] */
    s20 = 0x1.9a6c780000000p-4f; /* 0x306e4: vldr s20, [pc, #768] */
    *(float *)(r3 + (4)) = s27; /* 0x306e8: vstr s27, [r3, #4] */
    *(float *)(r3 + (8)) = s22; /* 0x306ec: vstr s22, [r3, #8] */
    r4 = r0 + (0x24); /* 0x306f0: add.w r4, r0, #0x24 */
    s22 = -0x1.992c720000000p-3f; /* 0x306f4: vldr s22, [pc, #756] */
    r3 = r2 - (0x18); /* 0x306f8: sub.w r3, r2, #0x18 */
    *(float *)(r3 + (0)) = s23; /* 0x306fc: vstr s23, [r3] */
    s23 = 0x1.35b1920000000p-7f; /* 0x30700: vldr s23, [pc, #748] */
    *(float *)(r3 + (4)) = s24; /* 0x30704: vstr s24, [r3, #4] */
    s24 = -0x1.6e33020000000p-1f; /* 0x30708: vldr s24, [pc, #744] */
    r3 = r0 - (0x90); /* 0x3070c: sub.w r3, r0, #0x90 */
    r6 = r2 + (0x18); /* 0x30710: add.w r6, r2, #0x18 */
    *(float *)(r3 + (0)) = s25; /* 0x30714: vstr s25, [r3] */
    s25 = 0x1.cf6d400000000p-2f; /* 0x30718: vldr s25, [pc, #732] */
    *(float *)(r3 + (4)) = s26; /* 0x3071c: vstr s26, [r3, #4] */
    *(float *)(r3 + (8)) = s21; /* 0x30720: vstr s21, [r3, #8] */
    r3 = r0 + (0x48); /* 0x30724: add.w r3, r0, #0x48 */
    s21 = -0x1.c2c4e00000000p-1f; /* 0x30728: vldr s21, [pc, #720] */
    r5 = r2 - (0x10); /* 0x3072c: sub.w r5, r2, #0x10 */
    *(float *)(r5 + (0)) = s1; /* 0x30730: vstr s1, [r5] */
    s1 = 0x1.3060a80000000p-1f; /* 0x30734: vldr s1, [pc, #712] */
    *(float *)(r5 + (4)) = s2; /* 0x30738: vstr s2, [r5, #4] */
    s2 = -0x1.70d9bc0000000p-5f; /* 0x3073c: vldr s2, [pc, #708] */
    r5 = r0 - (0x6c); /* 0x30740: sub.w r5, r0, #0x6c */
    r7 = r0 - (0x6c); /* 0x30744: sub.w r7, r0, #0x6c */
    *(float *)(r5 + (0)) = s0; /* 0x30748: vstr s0, [r5] */
    *(float *)(r7 + (4)) = s3; /* 0x3074c: vstr s3, [r7, #4] */
    *(float *)(r7 + (8)) = s4; /* 0x30750: vstr s4, [r7, #8] */
    r7 = r2 - (0x8); /* 0x30754: sub.w r7, r2, #0x8 */
    r5 = r2 + (0x20); /* 0x30758: add.w r5, r2, #0x20 */
    *(float *)(r7 + (0)) = s5; /* 0x3075c: vstr s5, [r7] */
    *(float *)(r7 + (4)) = s6; /* 0x30760: vstr s6, [r7, #4] */
    r7 = r0 - (0x48); /* 0x30764: sub.w r7, r0, #0x48 */
    *(float *)(r7 + (0)) = s7; /* 0x30768: vstr s7, [r7] */
    *(float *)(r7 + (4)) = s8; /* 0x3076c: vstr s8, [r7, #4] */
    *(float *)(r7 + (8)) = s9; /* 0x30770: vstr s9, [r7, #8] */
    *(float *)(r2 + (0)) = s10; /* 0x30774: vstr s10, [r2] */
    *(float *)(r2 + (4)) = s11; /* 0x30778: vstr s11, [r2, #4] */
    s3 = 0x1.1ffe520000000p-4f; /* 0x3077c: vldr s3, [pc, #648] */
    s4 = 0x1.21ec260000000p-1f; /* 0x30780: vldr s4, [pc, #648] */
    *(float *)(r12 + (0)) = s12; /* 0x30784: vstr s12, [r12] */
    *(float *)(r12 + (4)) = s13; /* 0x30788: vstr s13, [r12, #4] */
    *(float *)(r12 + (8)) = s14; /* 0x3078c: vstr s14, [r12, #8] */
    r2 = r0 + (0x6c); /* 0x30790: add.w r2, r0, #0x6c */
    s5 = 0x1.7f709c0000000p-3f; /* 0x30794: vldr s5, [pc, #632] */
    s6 = 0x1.ca9b9a0000000p-5f; /* 0x30798: vldr s6, [pc, #632] */
    s7 = 0x1.17330e0000000p-1f; /* 0x3079c: vldr s7, [pc, #632] */
    *(float *)(r9 + (0)) = s15; /* 0x307a0: vstr s15, [r9] */
    *(float *)(r9 + (4)) = s16; /* 0x307a4: vstr s16, [r9, #4] */
    r7 = r5 + (0x8); /* 0x307a8: add.w r7, r5, #0x8 */
    s8 = 0x1.51d3d20000000p-5f; /* 0x307ac: vldr s8, [pc, #620] */
    *(float *)(r0 + (0)) = s0; /* 0x307b0: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s17; /* 0x307b4: vstr s17, [r0, #4] */
    *(float *)(r0 + (8)) = s18; /* 0x307b8: vstr s18, [r0, #8] */
    r12 = r0 + (0x90); /* 0x307bc: add.w r12, r0, #0x90 */
    s9 = 0x1.3e23440000000p+0f; /* 0x307c0: vldr s9, [pc, #604] */
    s10 = 0x1.044b100000000p-2f; /* 0x307c4: vldr s10, [pc, #604] */
    s11 = 0x1.14f6fa0000000p+0f; /* 0x307c8: vldr s11, [pc, #604] */
    *(float *)(r8 + (0)) = s19; /* 0x307cc: vstr s19, [r8] */
    *(float *)(r8 + (4)) = s20; /* 0x307d0: vstr s20, [r8, #4] */
    r9 = r5 + (0x10); /* 0x307d4: add.w r9, r5, #0x10 */
    s12 = 0x1.6d6c780000000p-2f; /* 0x307d8: vldr s12, [pc, #592] */
    *(float *)(r4 + (0)) = s0; /* 0x307dc: vstr s0, [r4] */
    *(float *)(r4 + (4)) = s22; /* 0x307e0: vstr s22, [r4, #4] */
    *(float *)(r4 + (8)) = s23; /* 0x307e4: vstr s23, [r4, #8] */
    *(float *)(r6 + (0)) = s24; /* 0x307e8: vstr s24, [r6] */
    *(float *)(r6 + (4)) = s25; /* 0x307ec: vstr s25, [r6, #4] */
    *(float *)(r3 + (0)) = s0; /* 0x307f0: vstr s0, [r3] */
    *(float *)(r3 + (4)) = s21; /* 0x307f4: vstr s21, [r3, #4] */
    *(float *)(r3 + (8)) = s1; /* 0x307f8: vstr s1, [r3, #8] */
    *(float *)(r5 + (0)) = s2; /* 0x307fc: vstr s2, [r5] */
    *(float *)(r5 + (4)) = s3; /* 0x30800: vstr s3, [r5, #4] */
    *(float *)(r2 + (0)) = s4; /* 0x30804: vstr s4, [r2] */
    *(float *)(r2 + (4)) = s5; /* 0x30808: vstr s5, [r2, #4] */
    *(float *)(r2 + (8)) = s6; /* 0x3080c: vstr s6, [r2, #8] */
    *(float *)(r7 + (0)) = s7; /* 0x30810: vstr s7, [r7] */
    *(float *)(r7 + (4)) = s8; /* 0x30814: vstr s8, [r7, #4] */
    r0 = r0 - (0x1c8); /* 0x30818: sub.w r0, r0, #0x1c8 */
    *(float *)(r12 + (0)) = s0; /* 0x3081c: vstr s0, [r12] */
    *(float *)(r12 + (4)) = s9; /* 0x30820: vstr s9, [r12, #4] */
    *(float *)(r12 + (8)) = s10; /* 0x30824: vstr s10, [r12, #8] */
    *(float *)(r9 + (0)) = s11; /* 0x30828: vstr s11, [r9] */
    *(float *)(r9 + (4)) = s12; /* 0x3082c: vstr s12, [r9, #4] */
    *(ScalarWord *)(r0 + (12)) = r1; /* 0x30830: str r1, [r0, #0xc] */
    *(ScalarWord *)(r0 + (16)) = r1; /* 0x30832: str r1, [r0, #0x10] */
    *(ScalarWord *)(r0 + (20)) = r1; /* 0x30834: str r1, [r0, #0x14] */
    *(ScalarWord *)(r0 + (24)) = r1; /* 0x30836: str r1, [r0, #0x18] */
    *(ScalarWord *)(r0 + (28)) = r1; /* 0x30838: str r1, [r0, #0x1c] */
    *(ScalarWord *)(r0 + (32)) = r1; /* 0x3083a: str r1, [r0, #0x20] */
    *(ScalarWord *)(r0 + (48)) = r1; /* 0x3083c: str r1, [r0, #0x30] */
    *(ScalarWord *)(r0 + (52)) = r1; /* 0x3083e: str r1, [r0, #0x34] */
    *(ScalarWord *)(r0 + (56)) = r1; /* 0x30840: str r1, [r0, #0x38] */
    *(ScalarWord *)(r0 + (60)) = r1; /* 0x30842: str r1, [r0, #0x3c] */
    *(ScalarWord *)(r0 + (64)) = r1; /* 0x30844: str r1, [r0, #0x40] */
    *(ScalarWord *)(r0 + (68)) = r1; /* 0x30846: str r1, [r0, #0x44] */
    *(ScalarWord *)(r0 + (84)) = r1; /* 0x30848: str r1, [r0, #0x54] */
    *(ScalarWord *)(r0 + (88)) = r1; /* 0x3084a: str r1, [r0, #0x58] */
    *(ScalarWord *)(r0 + (92)) = r1; /* 0x3084c: str r1, [r0, #0x5c] */
    *(ScalarWord *)(r0 + (96)) = r1; /* 0x3084e: str r1, [r0, #0x60] */
    *(ScalarWord *)(r0 + (100)) = r1; /* 0x30850: str r1, [r0, #0x64] */
    *(ScalarWord *)(r0 + (104)) = r1; /* 0x30852: str r1, [r0, #0x68] */
    *(ScalarWord *)(r0 + (136)) = r1; /* 0x30854: str.w r1, [r0, #0x88] */
    *(ScalarWord *)(r0 + (140)) = r1; /* 0x30858: str.w r1, [r0, #0x8c] */
    *(ScalarWord *)(r0 + (144)) = r1; /* 0x3085c: str.w r1, [r0, #0x90] */
    *(ScalarWord *)(r0 + (148)) = r1; /* 0x30860: str.w r1, [r0, #0x94] */
    *(ScalarWord *)(r0 + (152)) = r1; /* 0x30864: str.w r1, [r0, #0x98] */
    *(ScalarWord *)(r0 + (156)) = r1; /* 0x30868: str.w r1, [r0, #0x9c] */
    *(ScalarWord *)(r0 + (160)) = r1; /* 0x3086c: str.w r1, [r0, #0xa0] */
    *(ScalarWord *)(r0 + (164)) = r1; /* 0x30870: str.w r1, [r0, #0xa4] */
    *(ScalarWord *)(r0 + (180)) = r1; /* 0x30874: str.w r1, [r0, #0xb4] */
    *(ScalarWord *)(r0 + (184)) = r1; /* 0x30878: str.w r1, [r0, #0xb8] */
    *(ScalarWord *)(r0 + (188)) = r1; /* 0x3087c: str.w r1, [r0, #0xbc] */
    *(ScalarWord *)(r0 + (192)) = r1; /* 0x30880: str.w r1, [r0, #0xc0] */
    *(ScalarWord *)(r0 + (196)) = r1; /* 0x30884: str.w r1, [r0, #0xc4] */
    *(ScalarWord *)(r0 + (200)) = r1; /* 0x30888: str.w r1, [r0, #0xc8] */
    *(ScalarWord *)(r0 + (216)) = r1; /* 0x3088c: str.w r1, [r0, #0xd8] */
    *(ScalarWord *)(r0 + (220)) = r1; /* 0x30890: str.w r1, [r0, #0xdc] */
    *(ScalarWord *)(r0 + (224)) = r1; /* 0x30894: str.w r1, [r0, #0xe0] */
    *(ScalarWord *)(r0 + (228)) = r1; /* 0x30898: str.w r1, [r0, #0xe4] */
    *(ScalarWord *)(r0 + (232)) = r1; /* 0x3089c: str.w r1, [r0, #0xe8] */
    *(ScalarWord *)(r0 + (236)) = r1; /* 0x308a0: str.w r1, [r0, #0xec] */
    *(ScalarWord *)(r0 + (252)) = r1; /* 0x308a4: str.w r1, [r0, #0xfc] */
    *(ScalarWord *)(r0 + (256)) = r1; /* 0x308a8: str.w r1, [r0, #0x100] */
    *(ScalarWord *)(r0 + (260)) = r1; /* 0x308ac: str.w r1, [r0, #0x104] */
    *(ScalarWord *)(r0 + (264)) = r1; /* 0x308b0: str.w r1, [r0, #0x108] */
    *(ScalarWord *)(r0 + (268)) = r1; /* 0x308b4: str.w r1, [r0, #0x10c] */
    *(ScalarWord *)(r0 + (272)) = r1; /* 0x308b8: str.w r1, [r0, #0x110] */
    *(ScalarWord *)(r0 + (288)) = r1; /* 0x308bc: str.w r1, [r0, #0x120] */
    *(ScalarWord *)(r0 + (292)) = r1; /* 0x308c0: str.w r1, [r0, #0x124] */
    *(ScalarWord *)(r0 + (296)) = r1; /* 0x308c4: str.w r1, [r0, #0x128] */
    *(ScalarWord *)(r0 + (300)) = r1; /* 0x308c8: str.w r1, [r0, #0x12c] */
    *(ScalarWord *)(r0 + (304)) = r1; /* 0x308cc: str.w r1, [r0, #0x130] */
    *(ScalarWord *)(r0 + (308)) = r1; /* 0x308d0: str.w r1, [r0, #0x134] */
    *(ScalarWord *)(r0 + (324)) = r1; /* 0x308d4: str.w r1, [r0, #0x144] */
    *(ScalarWord *)(r0 + (328)) = r1; /* 0x308d8: str.w r1, [r0, #0x148] */
    goto L30a30; /* 0x308dc: b 0x30a30 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xa30> */
L30a30:
    *(ScalarWord *)(r0 + (332)) = r1; /* 0x30a30: str.w r1, [r0, #0x14c] */
    *(ScalarWord *)(r0 + (336)) = r1; /* 0x30a34: str.w r1, [r0, #0x150] */
    *(ScalarWord *)(r0 + (340)) = r1; /* 0x30a38: str.w r1, [r0, #0x154] */
    *(ScalarWord *)(r0 + (344)) = r1; /* 0x30a3c: str.w r1, [r0, #0x158] */
    *(ScalarWord *)(r0 + (360)) = r1; /* 0x30a40: str.w r1, [r0, #0x168] */
    *(ScalarWord *)(r0 + (364)) = r1; /* 0x30a44: str.w r1, [r0, #0x16c] */
    *(ScalarWord *)(r0 + (368)) = r1; /* 0x30a48: str.w r1, [r0, #0x170] */
    *(ScalarWord *)(r0 + (372)) = r1; /* 0x30a4c: str.w r1, [r0, #0x174] */
    *(ScalarWord *)(r0 + (376)) = r1; /* 0x30a50: str.w r1, [r0, #0x178] */
    *(ScalarWord *)(r0 + (380)) = r1; /* 0x30a54: str.w r1, [r0, #0x17c] */
    *(ScalarWord *)(r0 + (396)) = r1; /* 0x30a58: str.w r1, [r0, #0x18c] */
    *(ScalarWord *)(r0 + (400)) = r1; /* 0x30a5c: str.w r1, [r0, #0x190] */
    *(ScalarWord *)(r0 + (404)) = r1; /* 0x30a60: str.w r1, [r0, #0x194] */
    *(ScalarWord *)(r0 + (408)) = r1; /* 0x30a64: str.w r1, [r0, #0x198] */
    *(ScalarWord *)(r0 + (412)) = r1; /* 0x30a68: str.w r1, [r0, #0x19c] */
    *(ScalarWord *)(r0 + (416)) = r1; /* 0x30a6c: str.w r1, [r0, #0x1a0] */
    *(ScalarWord *)(r0 + (432)) = r1; /* 0x30a70: str.w r1, [r0, #0x1b0] */
    *(ScalarWord *)(r0 + (436)) = r1; /* 0x30a74: str.w r1, [r0, #0x1b4] */
    *(ScalarWord *)(r0 + (440)) = r1; /* 0x30a78: str.w r1, [r0, #0x1b8] */
    *(ScalarWord *)(r0 + (444)) = r1; /* 0x30a7c: str.w r1, [r0, #0x1bc] */
    *(ScalarWord *)(r0 + (448)) = r1; /* 0x30a80: str.w r1, [r0, #0x1c0] */
    *(ScalarWord *)(r0 + (452)) = r1; /* 0x30a84: str.w r1, [r0, #0x1c4] */
    *(ScalarWord *)(r0 + (468)) = r1; /* 0x30a88: str.w r1, [r0, #0x1d4] */
    *(ScalarWord *)(r0 + (472)) = r1; /* 0x30a8c: str.w r1, [r0, #0x1d8] */
    *(ScalarWord *)(r0 + (476)) = r1; /* 0x30a90: str.w r1, [r0, #0x1dc] */
    *(ScalarWord *)(r0 + (480)) = r1; /* 0x30a94: str.w r1, [r0, #0x1e0] */
    *(ScalarWord *)(r0 + (484)) = r1; /* 0x30a98: str.w r1, [r0, #0x1e4] */
    *(ScalarWord *)(r0 + (488)) = r1; /* 0x30a9c: str.w r1, [r0, #0x1e8] */
    *(ScalarWord *)(r0 + (504)) = r1; /* 0x30aa0: str.w r1, [r0, #0x1f8] */
    *(ScalarWord *)(r0 + (508)) = r1; /* 0x30aa4: str.w r1, [r0, #0x1fc] */
    *(ScalarWord *)(r0 + (512)) = r1; /* 0x30aa8: str.w r1, [r0, #0x200] */
    *(ScalarWord *)(r0 + (516)) = r1; /* 0x30aac: str.w r1, [r0, #0x204] */
    *(ScalarWord *)(r0 + (520)) = r1; /* 0x30ab0: str.w r1, [r0, #0x208] */
    *(ScalarWord *)(r0 + (524)) = r1; /* 0x30ab4: str.w r1, [r0, #0x20c] */
    *(ScalarWord *)(r0 + (540)) = r1; /* 0x30ab8: str.w r1, [r0, #0x21c] */
    *(ScalarWord *)(r0 + (544)) = r1; /* 0x30abc: str.w r1, [r0, #0x220] */
    *(ScalarWord *)(r0 + (548)) = r1; /* 0x30ac0: str.w r1, [r0, #0x224] */
    *(ScalarWord *)(r0 + (552)) = r1; /* 0x30ac4: str.w r1, [r0, #0x228] */
    *(ScalarWord *)(r0 + (556)) = r1; /* 0x30ac8: str.w r1, [r0, #0x22c] */
    *(ScalarWord *)(r0 + (560)) = r1; /* 0x30acc: str.w r1, [r0, #0x230] */
    *(ScalarWord *)(r0 + (576)) = r1; /* 0x30ad0: str.w r1, [r0, #0x240] */
    *(ScalarWord *)(r0 + (580)) = r1; /* 0x30ad4: str.w r1, [r0, #0x244] */
    *(ScalarWord *)(r0 + (584)) = r1; /* 0x30ad8: str.w r1, [r0, #0x248] */
    *(ScalarWord *)(r0 + (588)) = r1; /* 0x30adc: str.w r1, [r0, #0x24c] */
    *(ScalarWord *)(r0 + (592)) = r1; /* 0x30ae0: str.w r1, [r0, #0x250] */
    *(ScalarWord *)(r0 + (596)) = r1; /* 0x30ae4: str.w r1, [r0, #0x254] */
    *(ScalarWord *)(r0 + (612)) = r1; /* 0x30ae8: str.w r1, [r0, #0x264] */
    *(ScalarWord *)(r0 + (616)) = r1; /* 0x30aec: str.w r1, [r0, #0x268] */
    *(ScalarWord *)(r0 + (620)) = r1; /* 0x30af0: str.w r1, [r0, #0x26c] */
    *(ScalarWord *)(r0 + (624)) = r1; /* 0x30af4: str.w r1, [r0, #0x270] */
    *(ScalarWord *)(r0 + (628)) = r1; /* 0x30af8: str.w r1, [r0, #0x274] */
    *(ScalarWord *)(r0 + (632)) = r1; /* 0x30afc: str.w r1, [r0, #0x278] */
    r1 = 0xa0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x30b00: movs r1, #0xa0 */
    r0 = r0 + (0x27c); /* 0x30b02: add.w r0, r0, #0x27c */
    memset((void *)r0, 0, r1); return; /* 0x30b0e: b.w 0x3012c <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0x12c> */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    uintptr_t lr = 0, r0 = (uintptr_t)data, r1 = count, r10 = 0, r11 = 0, r12 = 0, r2 = (uintptr_t)knob, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r9 = r1; /* 0x30b18: mov r9, r1 */
    r0 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30b1a: ldr r0, [pc, #0x3e0] */
    r7 = (uintptr_t)((uint8_t *)state + 0); /* 0x30b1c: ldr r7, [pc, #0x3e0] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 2048); /* 0x30b1e: ldr r3, [pc, #0x3e4] */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x30b24: ldrh r1, [r2] */
    r10 = (uintptr_t)on; /* 0x30b26: ldr.w r10, [sp, #0x60] */
    r1 = r0 + ((r1 << 2)); /* 0x30b2a: add.w r1, r0, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30b2e: vldr s0, [r1] */
    *(float *)(r7 + (0)) = s0; /* 0x30b32: vstr s0, [r7] */
    r1 = *(uint16_t *)(r2 + (2)); /* 0x30b36: ldrh r1, [r2, #0x2] */
    s1 = *(float *)(r3 + (0)); /* 0x30b38: vldr s1, [r3] */
    s0 = from_bits(r1); /* 0x30b3c: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x30b40: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30b44: vmul.f32 s0, s0, s1 */
    *(float *)(r7 + (24)) = s0; /* 0x30b48: vstr s0, [r7, #24] */
    r1 = *(uint16_t *)(r2 + (4)); /* 0x30b4c: ldrh r1, [r2, #0x4] */
    r0 = r0 + ((r1 << 2)); /* 0x30b4e: add.w r0, r0, r1, lsl #2 */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x30b52: ldr r1, [pc, #0x3b4] */
    s0 = *(float *)(r0 + (0)); /* 0x30b54: vldr s0, [r0] */
    *(float *)(r7 + (8)) = s0; /* 0x30b58: vstr s0, [r7, #8] */
    r0 = *(uint16_t *)(r2 + (6)); /* 0x30b5c: ldrh r0, [r2, #0x6] */
    r0 = r1 + ((r0 << 2)); /* 0x30b5e: add.w r0, r1, r0, lsl #2 */
    s1 = *(float *)(r0 + (0)); /* 0x30b62: vldr s1, [r0] */
    r0 = r7; /* 0x30b66: mov r0, r7 */
    *(float *)(r7 + (16)) = s1; /* 0x30b68: vstr s1, [r7, #16] */
    s2 = *(float *)(r7 + (12)); /* 0x30b6c: vldr s2, [r7, #12] */
    s3 = *(float *)(r0 + (20)); /* 0x30b70: vldr s3, [r0, #20] */
    fn = s2 < s0; fz = s2 == s0; fv = (s2 != s2) || (s0 != s0); fc = s2 >= s0 || fv; /* 0x30b74: vcmp.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30b78: vmrs APSR_nzcv, fpscr */
    if (z) { fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; } /* 0x30b7e: vcmpeq.f32 s3, s1 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x30b82: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L30c08; } /* 0x30b86: beq 0x30c08 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xc08> */
    s4 = 0x1.0624de0000000p-8f; /* 0x30b88: vldr s4, [pc, #896] */
    fn = s2 < s0; fz = s2 == s0; fv = (s2 != s2) || (s0 != s0); fc = s2 >= s0 || fv; /* 0x30b8c: vcmp.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30b90: vmrs APSR_nzcv, fpscr */
    if (z) { goto L30bc2; } /* 0x30b94: beq 0x30bc2 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xbc2> */
    fn = s0 < s2; fz = s0 == s2; fv = (s0 != s0) || (s2 != s2); fc = s0 >= s2 || fv; /* 0x30b96: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30b9a: vmrs APSR_nzcv, fpscr */
    s5 = s4; /* 0x30b9e: vmov.f32 s5, s4 */
    if (z || n != v) { goto L30bb4; } /* 0x30ba2: ble 0x30bb4 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xbb4> */
    s2 = (s2 + s5); /* 0x30ba4: vadd.f32 s2, s2, s5 */
    fn = s2 < s0; fz = s2 == s0; fv = (s2 != s2) || (s0 != s0); fc = s2 >= s0 || fv; /* 0x30ba8: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30bac: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30bc6; } /* 0x30bb0: ble 0x30bc6 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xbc6> */
    goto L30bc2; /* 0x30bb2: b 0x30bc2 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xbc2> */
L30bb4:
    s2 = (s2 - s5); /* 0x30bb4: vsub.f32 s2, s2, s5 */
    fn = s2 < s0; fz = s2 == s0; fv = (s2 != s2) || (s0 != s0); fc = s2 >= s0 || fv; /* 0x30bb8: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30bbc: vmrs APSR_nzcv, fpscr */
    if (c) { goto L30bc6; } /* 0x30bc0: bhs 0x30bc6 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xbc6> */
L30bc2:
    s2 = s0; /* 0x30bc2: vmov.f32 s2, s0 */
L30bc6:
    fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; /* 0x30bc6: vcmp.f32 s3, s1 */
    *(float *)(r7 + (12)) = s2; /* 0x30bca: vstr s2, [r7, #12] */
    n = fn; z = fz; c = fc; v = fv; /* 0x30bce: vmrs APSR_nzcv, fpscr */
    if (z) { goto L30bfc; } /* 0x30bd2: beq 0x30bfc <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xbfc> */
    fn = s1 < s3; fz = s1 == s3; fv = (s1 != s1) || (s3 != s3); fc = s1 >= s3 || fv; /* 0x30bd4: vcmpe.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30bd8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30bee; } /* 0x30bdc: ble 0x30bee <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xbee> */
    s0 = (s3 + s4); /* 0x30bde: vadd.f32 s0, s3, s4 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x30be2: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30be6: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30c00; } /* 0x30bea: ble 0x30c00 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xc00> */
    goto L30bfc; /* 0x30bec: b 0x30bfc <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xbfc> */
L30bee:
    s0 = (s3 - s4); /* 0x30bee: vsub.f32 s0, s3, s4 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x30bf2: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30bf6: vmrs APSR_nzcv, fpscr */
    if (c) { goto L30c00; } /* 0x30bfa: bhs 0x30c00 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xc00> */
L30bfc:
    s0 = s1; /* 0x30bfc: vmov.f32 s0, s1 */
L30c00:
    *(float *)(r7 + (20)) = s0; /* 0x30c00: vstr s0, [r7, #20] */
    update_tone(); /* 0x30c04: bl 0x315bc <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0x15bc> */
L30c08:
    flags_sub(r9, 0x0, &n, &z, &c, &v); /* 0x30c08: cmp.w r9, #0x0 */
    r6 = 0x0; /* 0x30c0c: mov.w r6, #0x0 */
    if (z || n != v) { return; } /* 0x30c18: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    r5 = (uintptr_t)((uint8_t *)state + 256); /* 0x30c1c: ldr r5, [pc, #0x2f0] */
    s17 = 1.000000e+00f; /* 0x30c1e: vmov.f32 s17, #1.000000e+00 */
    s18 = -1.000000e+01f; /* 0x30c22: vmov.f32 s18, #-1.000000e+01 */
    r4 = r5 + (0x44); /* 0x30c26: add.w r4, r5, #0x44 */
L30c2c:
    r0 = *(uint8_t *)(r10 + (0)); /* 0x30c2c: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x30c30: cmp r0, #0x0 */
    if (z) { goto L3159c; } /* 0x30c32: beq.w 0x3159c <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0x159c> */
    s0 = *(float *)(r7 + (4)); /* 0x30c36: vldr s0, [r7, #4] */
    s2 = *(float *)(r7 + (0)); /* 0x30c3a: vldr s2, [r7] */
    fn = s0 < s2; fz = s0 == s2; fv = (s0 != s0) || (s2 != s2); fc = s0 >= s2 || fv; /* 0x30c3e: vcmp.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30c42: vmrs APSR_nzcv, fpscr */
    if (z) { goto L30c74; } /* 0x30c46: beq 0x30c74 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xc74> */
    fn = s2 < s0; fz = s2 == s0; fv = (s2 != s2) || (s0 != s0); fc = s2 >= s0 || fv; /* 0x30c48: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30c4c: vmrs APSR_nzcv, fpscr */
    s1 = 0x1.0624de0000000p-11f; /* 0x30c50: vldr s1, [pc, #704] */
    if (z || n != v) { goto L30c66; } /* 0x30c54: ble 0x30c66 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xc66> */
    s1 = (s0 + s1); /* 0x30c56: vadd.f32 s1, s0, s1 */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x30c5a: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30c5e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30c78; } /* 0x30c62: ble 0x30c78 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xc78> */
    goto L30c74; /* 0x30c64: b 0x30c74 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xc74> */
L30c66:
    s1 = (s0 - s1); /* 0x30c66: vsub.f32 s1, s0, s1 */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x30c6a: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30c6e: vmrs APSR_nzcv, fpscr */
    if (c) { goto L30c78; } /* 0x30c72: bhs 0x30c78 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xc78> */
L30c74:
    s1 = s2; /* 0x30c74: vmov.f32 s1, s2 */
L30c78:
    *(float *)(r7 + (4)) = s1; /* 0x30c78: vstr s1, [r7, #4] */
    s0 = *(float *)(r7 + (28)); /* 0x30c7c: vldr s0, [r7, #28] */
    s2 = *(float *)(r7 + (24)); /* 0x30c80: vldr s2, [r7, #24] */
    fn = s0 < s2; fz = s0 == s2; fv = (s0 != s0) || (s2 != s2); fc = s0 >= s2 || fv; /* 0x30c84: vcmp.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30c88: vmrs APSR_nzcv, fpscr */
    if (z) { goto L30cba; } /* 0x30c8c: beq 0x30cba <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xcba> */
    fn = s2 < s0; fz = s2 == s0; fv = (s2 != s2) || (s0 != s0); fc = s2 >= s0 || fv; /* 0x30c8e: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30c92: vmrs APSR_nzcv, fpscr */
    s3 = 0x1.0624de0000000p-11f; /* 0x30c96: vldr s3, [pc, #636] */
    if (z || n != v) { goto L30cac; } /* 0x30c9a: ble 0x30cac <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xcac> */
    s0 = (s0 + s3); /* 0x30c9c: vadd.f32 s0, s0, s3 */
    fn = s0 < s2; fz = s0 == s2; fv = (s0 != s0) || (s2 != s2); fc = s0 >= s2 || fv; /* 0x30ca0: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30ca4: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30cbe; } /* 0x30ca8: ble 0x30cbe <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xcbe> */
    goto L30cba; /* 0x30caa: b 0x30cba <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xcba> */
L30cac:
    s0 = (s0 - s3); /* 0x30cac: vsub.f32 s0, s0, s3 */
    fn = s0 < s2; fz = s0 == s2; fv = (s0 != s0) || (s2 != s2); fc = s0 >= s2 || fv; /* 0x30cb0: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30cb4: vmrs APSR_nzcv, fpscr */
    if (c) { goto L30cbe; } /* 0x30cb8: bhs 0x30cbe <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xcbe> */
L30cba:
    s0 = s2; /* 0x30cba: vmov.f32 s0, s2 */
L30cbe:
    r0 = (uintptr_t)data; /* 0x30cbe: ldr r0, [sp, #0x28] */
    r3 = (uintptr_t)((uint8_t *)state + 244); /* 0x30cc0: ldr r3, [pc, #0x258] */
    r8 = r0 + ((r6 << 2)); /* 0x30cc2: add.w r8, r0, r6, lsl #2 */
    lr = (uintptr_t)((uint8_t *)state + 52); /* 0x30cc6: ldr.w lr, [pc, #0x250] */
    r1 = r3 + (0x18); /* 0x30cca: add.w r1, r3, #0x18 */
    *(float *)(r7 + (28)) = s0; /* 0x30cce: vstr s0, [r7, #28] */
    r0 = r1 + (0x28); /* 0x30cd2: add.w r0, r1, #0x28 */
    s0 = *(float *)(r8 + (0)); /* 0x30cd6: vldr s0, [r8] */
    r11 = r0 - (0x7c); /* 0x30cda: sub.w r11, r0, #0x7c */
    r2 = r0 - (0x1c); /* 0x30cde: sub.w r2, r0, #0x1c */
    *(float *)(r11 + (0)) = s0; /* 0x30ce2: vstr s0, [r11] */
    r11 = r0 - (0x88); /* 0x30ce6: sub.w r11, r0, #0x88 */
    r12 = r0 - (0xc); /* 0x30cea: sub.w r12, r0, #0xc */
    s2 = *(float *)(r11 + (0)); /* 0x30cee: vldr s2, [r11] */
    s11 = *(float *)(r11 + (4)); /* 0x30cf2: vldr s11, [r11, #4] */
    r11 = r0 - (0x7c); /* 0x30cf6: sub.w r11, r0, #0x7c */
    s2 = (s0 * s2); /* 0x30cfa: vmul.f32 s2, s0, s2 */
    s6 = *(float *)(r11 + (8)); /* 0x30cfe: vldr s6, [r11, #8] */
    r11 = r0 - (0x88); /* 0x30d02: sub.w r11, r0, #0x88 */
    s10 = *(float *)(r11 + (8)); /* 0x30d06: vldr s10, [r11, #8] */
    r11 = lr - (0x8); /* 0x30d0a: sub.w r11, lr, #0x8 */
    s9 = *(float *)(r11 + (0)); /* 0x30d0e: vldr s9, [r11] */
    r11 = r0 - (0x70); /* 0x30d12: sub.w r11, r0, #0x70 */
    s7 = *(float *)(r11 + (8)); /* 0x30d16: vldr s7, [r11, #8] */
    r11 = lr - (0x8); /* 0x30d1a: sub.w r11, lr, #0x8 */
    s8 = *(float *)(r11 + (4)); /* 0x30d1e: vldr s8, [r11, #4] */
    s4 = 0x1.99999a0000000p-2f; /* 0x30d22: vldr s4, [pc, #508] */
    s5 = 0x1.99999a0000000p-3f; /* 0x30d26: vldr s5, [pc, #508] */
    r11 = r0 - (0x7c); /* 0x30d2a: sub.w r11, r0, #0x7c */
    s3 = *(float *)(r11 + (4)); /* 0x30d2e: vldr s3, [r11, #4] */
    r11 = r0 - (0x70); /* 0x30d32: sub.w r11, r0, #0x70 */
    s2 = s2 + (s3 * s11); /* 0x30d36: vmla.f32 s2, s3, s11 */
    s2 = s2 + (s6 * s10); /* 0x30d3a: vmla.f32 s2, s6, s10 */
    s6 = *(float *)(r11 + (4)); /* 0x30d3e: vldr s6, [r11, #4] */
    s2 = s2 - (s6 * s9); /* 0x30d42: vmls.f32 s2, s6, s9 */
    s2 = s2 - (s7 * s8); /* 0x30d46: vmls.f32 s2, s7, s8 */
    *(float *)(r11 + (0)) = s2; /* 0x30d4a: vstr s2, [r11] */
    r11 = r0 - (0x7c); /* 0x30d4e: sub.w r11, r0, #0x7c */
    *(float *)(r11 + (8)) = s3; /* 0x30d52: vstr s3, [r11, #8] */
    *(float *)(r11 + (4)) = s0; /* 0x30d56: vstr s0, [r11, #4] */
    r11 = r0 - (0x70); /* 0x30d5a: sub.w r11, r0, #0x70 */
    *(float *)(r11 + (8)) = s6; /* 0x30d5e: vstr s6, [r11, #8] */
    *(float *)(r11 + (4)) = s2; /* 0x30d62: vstr s2, [r11, #4] */
    r11 = r0 - (0x58); /* 0x30d66: sub.w r11, r0, #0x58 */
    *(float *)(r11 + (0)) = s2; /* 0x30d6a: vstr s2, [r11] */
    r11 = r0 - (0x64); /* 0x30d6e: sub.w r11, r0, #0x64 */
    s8 = *(float *)(lr + (0)); /* 0x30d72: vldr s8, [lr] */
    s0 = *(float *)(r11 + (0)); /* 0x30d76: vldr s0, [r11] */
    s12 = *(float *)(r11 + (4)); /* 0x30d7a: vldr s12, [r11, #4] */
    r11 = r0 - (0x58); /* 0x30d7e: sub.w r11, r0, #0x58 */
    s0 = (s2 * s0); /* 0x30d82: vmul.f32 s0, s2, s0 */
    s10 = *(float *)(r11 + (8)); /* 0x30d86: vldr s10, [r11, #8] */
    r11 = r0 - (0x64); /* 0x30d8a: sub.w r11, r0, #0x64 */
    s9 = *(float *)(lr + (4)); /* 0x30d8e: vldr s9, [lr, #4] */
    s11 = *(float *)(r11 + (8)); /* 0x30d92: vldr s11, [r11, #8] */
    r11 = r0 - (0x58); /* 0x30d96: sub.w r11, r0, #0x58 */
    s6 = *(float *)(r11 + (4)); /* 0x30d9a: vldr s6, [r11, #4] */
    r11 = r0 - (0x4c); /* 0x30d9e: sub.w r11, r0, #0x4c */
    s0 = s0 + (s6 * s12); /* 0x30da2: vmla.f32 s0, s6, s12 */
    s3 = *(float *)(r11 + (4)); /* 0x30da6: vldr s3, [r11, #4] */
    s7 = *(float *)(r11 + (8)); /* 0x30daa: vldr s7, [r11, #8] */
    s0 = s0 + (s10 * s11); /* 0x30dae: vmla.f32 s0, s10, s11 */
    s0 = s0 - (s3 * s8); /* 0x30db2: vmls.f32 s0, s3, s8 */
    s0 = s0 - (s7 * s9); /* 0x30db6: vmls.f32 s0, s7, s9 */
    *(float *)(r11 + (0)) = s0; /* 0x30dba: vstr s0, [r11] */
    r11 = r0 - (0x58); /* 0x30dbe: sub.w r11, r0, #0x58 */
    *(float *)(r11 + (8)) = s6; /* 0x30dc2: vstr s6, [r11, #8] */
    *(float *)(r11 + (4)) = s2; /* 0x30dc6: vstr s2, [r11, #4] */
    r11 = r0 - (0x4c); /* 0x30dca: sub.w r11, r0, #0x4c */
    *(float *)(r11 + (8)) = s3; /* 0x30dce: vstr s3, [r11, #8] */
    *(float *)(r11 + (4)) = s0; /* 0x30dd2: vstr s0, [r11, #4] */
    *(float *)(r5 + (0)) = s0; /* 0x30dd6: vstr s0, [r5] */
    s2 = *(float *)(r3 + (0)); /* 0x30dda: vldr s2, [r3] */
    s12 = *(float *)(r3 + (4)); /* 0x30dde: vldr s12, [r3, #4] */
    s6 = *(float *)(r5 + (4)); /* 0x30de2: vldr s6, [r5, #4] */
    s2 = (s0 * s2); /* 0x30de6: vmul.f32 s2, s0, s2 */
    s11 = *(float *)(r3 + (8)); /* 0x30dea: vldr s11, [r3, #8] */
    s10 = *(float *)(r5 + (8)); /* 0x30dee: vldr s10, [r5, #8] */
    r3 = lr + (0x8); /* 0x30df2: add.w r3, lr, #0x8 */
    s2 = s2 + (s6 * s12); /* 0x30df6: vmla.f32 s2, s6, s12 */
    s9 = *(float *)(r3 + (0)); /* 0x30dfa: vldr s9, [r3] */
    s3 = *(float *)(r1 + (4)); /* 0x30dfe: vldr s3, [r1, #4] */
    s8 = *(float *)(r3 + (4)); /* 0x30e02: vldr s8, [r3, #4] */
    s7 = *(float *)(r1 + (8)); /* 0x30e06: vldr s7, [r1, #8] */
    s22 = 2.000000e+00f; /* 0x30e0a: vmov.f32 s22, #2.000000e+00 */
    s2 = s2 + (s10 * s11); /* 0x30e0e: vmla.f32 s2, s10, s11 */
    s23 = 1.000000e+01f; /* 0x30e12: vmov.f32 s23, #1.000000e+01 */
    s2 = s2 - (s3 * s9); /* 0x30e16: vmls.f32 s2, s3, s9 */
    s2 = s2 - (s7 * s8); /* 0x30e1a: vmls.f32 s2, s7, s8 */
    *(float *)(r1 + (0)) = s2; /* 0x30e1e: vstr s2, [r1] */
    *(float *)(r5 + (8)) = s6; /* 0x30e22: vstr s6, [r5, #8] */
    *(float *)(r5 + (4)) = s0; /* 0x30e26: vstr s0, [r5, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x30e2a: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x30e2e: vstr s2, [r1, #4] */
    *(float *)(r0 + (0)) = s2; /* 0x30e32: vstr s2, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x30e36: vldr s0, [r2] */
    s16 = *(float *)(r2 + (4)); /* 0x30e3a: vldr s16, [r2, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x30e3e: vldr s3, [r0, #4] */
    s0 = (s2 * s0); /* 0x30e42: vmul.f32 s0, s2, s0 */
    s15 = *(float *)(r2 + (8)); /* 0x30e46: vldr s15, [r2, #8] */
    s6 = *(float *)(r0 + (8)); /* 0x30e4a: vldr s6, [r0, #8] */
    s14 = *(float *)(r2 + (12)); /* 0x30e4e: vldr s14, [r2, #12] */
    s0 = s0 + (s3 * s16); /* 0x30e52: vmla.f32 s0, s3, s16 */
    s13 = *(float *)(r0 + (12)); /* 0x30e56: vldr s13, [r0, #12] */
    s9 = *(float *)(r12 + (0)); /* 0x30e5a: vldr s9, [r12] */
    s7 = *(float *)(r4 + (4)); /* 0x30e5e: vldr s7, [r4, #4] */
    s10 = *(float *)(r12 + (4)); /* 0x30e62: vldr s10, [r12, #4] */
    s8 = *(float *)(r4 + (8)); /* 0x30e66: vldr s8, [r4, #8] */
    s0 = s0 + (s6 * s15); /* 0x30e6a: vmla.f32 s0, s6, s15 */
    s11 = *(float *)(r12 + (8)); /* 0x30e6e: vldr s11, [r12, #8] */
    s12 = *(float *)(r4 + (12)); /* 0x30e72: vldr s12, [r4, #12] */
    s16 = 0x0.0p+0f; /* 0x30e76: vldr s16, [pc, #176] */
    s0 = s0 + (s13 * s14); /* 0x30e7a: vmla.f32 s0, s13, s14 */
    s0 = s0 - (s7 * s9); /* 0x30e7e: vmls.f32 s0, s7, s9 */
    s0 = s0 - (s8 * s10); /* 0x30e82: vmls.f32 s0, s8, s10 */
    s0 = s0 - (s12 * s11); /* 0x30e86: vmls.f32 s0, s12, s11 */
    *(float *)(r4 + (0)) = s0; /* 0x30e8a: vstr s0, [r4] */
    *(float *)(r0 + (12)) = s6; /* 0x30e8e: vstr s6, [r0, #12] */
    *(float *)(r0 + (8)) = s3; /* 0x30e92: vstr s3, [r0, #8] */
    s1 = (s0 * s1); /* 0x30e96: vmul.f32 s1, s0, s1 */
    *(float *)(r0 + (4)) = s2; /* 0x30e9a: vstr s2, [r0, #4] */
    *(float *)(r4 + (12)) = s8; /* 0x30e9e: vstr s8, [r4, #12] */
    *(float *)(r4 + (8)) = s7; /* 0x30ea2: vstr s7, [r4, #8] */
    *(float *)(r4 + (4)) = s0; /* 0x30ea6: vstr s0, [r4, #4] */
    s0 = (s1 * s4); /* 0x30eaa: vmul.f32 s0, s1, s4 */
    s2 = 3.000000e+00f; /* 0x30eae: vmov.f32 s2, #3.000000e+00 */
    s1 = (s0 * s5); /* 0x30eb2: vmul.f32 s1, s0, s5 */
    *(float *)(r7 + (40)) = s1; /* 0x30eb6: vstr s1, [r7, #40] */
    s0 = *(float *)(r7 + (36)); /* 0x30eba: vldr s0, [r7, #36] */
    s3 = (s1 - s0); /* 0x30ebe: vsub.f32 s3, s1, s0 */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x30ec2: vcmpe.f32 s0, #0 */
    s1 = (s3 / s2); /* 0x30ec6: vdiv.f32 s1, s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30eca: vmrs APSR_nzcv, fpscr */
    s20 = s0; /* 0x30ece: vmov.f32 s20, s0 */
    s19 = s0; /* 0x30ed2: vmov.f32 s19, s0 */
    s20 = s20 + (s1 * s22); /* 0x30ed6: vmla.f32 s20, s1, s22 */
    s19 = s19 + (s1 * s2); /* 0x30eda: vmla.f32 s19, s1, s2 */
    s21 = (s0 + s1); /* 0x30ede: vadd.f32 s21, s0, s1 */
    if (z || n != v) { goto L30f2c; } /* 0x30ee2: ble 0x30f2c <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xf2c> */
    s1 = -2.000000e+00f; /* 0x30ee4: vmov.f32 s1, #-2.000000e+00 */
    s0 = (s0 * s1); /* 0x30ee8: vmul.f32 s0, s0, s1 */
    s0 = stock_exp(s0); /* 0x30eec: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x30ef0: vsub.f32 s0, s17, s0 */
    s24 = (s0 * s23); /* 0x30ef4: vmul.f32 s24, s0, s23 */
    goto L30f3c; /* 0x30ef8: b 0x30f3c <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xf3c> */
L30f2c:
    s0 = (s0 * s22); /* 0x30f2c: vmul.f32 s0, s0, s22 */
    s0 = stock_exp(s0); /* 0x30f30: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x30f34: vsub.f32 s0, s17, s0 */
    s24 = (s0 * s18); /* 0x30f38: vmul.f32 s24, s0, s18 */
L30f3c:
    fn = s21 < 0.0f; fz = s21 == 0.0f; fv = (s21 != s21) || (0.0f != 0.0f); fc = s21 >= 0.0f || fv; /* 0x30f3c: vcmpe.f32 s21, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30f40: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30f5c; } /* 0x30f44: ble 0x30f5c <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xf5c> */
    s0 = -2.000000e+00f; /* 0x30f46: vmov.f32 s0, #-2.000000e+00 */
    s0 = (s21 * s0); /* 0x30f4a: vmul.f32 s0, s21, s0 */
    s0 = stock_exp(s0); /* 0x30f4e: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x30f52: vsub.f32 s0, s17, s0 */
    s21 = (s0 * s23); /* 0x30f56: vmul.f32 s21, s0, s23 */
    goto L30f6c; /* 0x30f5a: b 0x30f6c <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xf6c> */
L30f5c:
    s0 = (s21 * s22); /* 0x30f5c: vmul.f32 s0, s21, s22 */
    s0 = stock_exp(s0); /* 0x30f60: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x30f64: vsub.f32 s0, s17, s0 */
    s21 = (s0 * s18); /* 0x30f68: vmul.f32 s21, s0, s18 */
L30f6c:
    fn = s20 < 0.0f; fz = s20 == 0.0f; fv = (s20 != s20) || (0.0f != 0.0f); fc = s20 >= 0.0f || fv; /* 0x30f6c: vcmpe.f32 s20, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30f70: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30f8c; } /* 0x30f74: ble 0x30f8c <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xf8c> */
    s0 = -2.000000e+00f; /* 0x30f76: vmov.f32 s0, #-2.000000e+00 */
    s0 = (s20 * s0); /* 0x30f7a: vmul.f32 s0, s20, s0 */
    s0 = stock_exp(s0); /* 0x30f7e: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x30f82: vsub.f32 s0, s17, s0 */
    s20 = (s0 * s23); /* 0x30f86: vmul.f32 s20, s0, s23 */
    goto L30f9c; /* 0x30f8a: b 0x30f9c <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xf9c> */
L30f8c:
    s0 = (s20 * s22); /* 0x30f8c: vmul.f32 s0, s20, s22 */
    s0 = stock_exp(s0); /* 0x30f90: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x30f94: vsub.f32 s0, s17, s0 */
    s20 = (s0 * s18); /* 0x30f98: vmul.f32 s20, s0, s18 */
L30f9c:
    fn = s19 < 0.0f; fz = s19 == 0.0f; fv = (s19 != s19) || (0.0f != 0.0f); fc = s19 >= 0.0f || fv; /* 0x30f9c: vcmpe.f32 s19, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30fa0: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30fbc; } /* 0x30fa4: ble 0x30fbc <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xfbc> */
    s0 = -2.000000e+00f; /* 0x30fa6: vmov.f32 s0, #-2.000000e+00 */
    s0 = (s19 * s0); /* 0x30faa: vmul.f32 s0, s19, s0 */
    s0 = stock_exp(s0); /* 0x30fae: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x30fb2: vsub.f32 s0, s17, s0 */
    s19 = (s0 * s23); /* 0x30fb6: vmul.f32 s19, s0, s23 */
    goto L30fcc; /* 0x30fba: b 0x30fcc <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xfcc> */
L30fbc:
    s0 = (s19 * s22); /* 0x30fbc: vmul.f32 s0, s19, s22 */
    s0 = stock_exp(s0); /* 0x30fc0: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0x2c8> */
    s0 = (s17 - s0); /* 0x30fc4: vsub.f32 s0, s17, s0 */
    s19 = (s0 * s18); /* 0x30fc8: vmul.f32 s19, s0, s18 */
L30fcc:
    r1 = (uintptr_t)((uint8_t *)state + 808); /* 0x30fcc: ldr r1, [pc, #0x3f8] */
    r2 = 0x90; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x30fce: movs r2, #0x90 */
    r11 = r1; /* 0x30fd0: mov r11, r1 */
    r0 = r11 + (0x10); /* 0x30fd2: add.w r0, r11, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x30fd6: bl 0x300b2 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xb2> */
    *(float *)(r11 + (12)) = s24; /* 0x30fda: vstr s24, [r11, #12] */
    *(float *)(r11 + (8)) = s21; /* 0x30fde: vstr s21, [r11, #8] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 2052); /* 0x30fe2: ldr r3, [pc, #0x3e8] */
    r0 = 0x27; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x30fe4: movs r0, #0x27 */
    *(float *)(r11 + (4)) = s20; /* 0x30fe6: vstr s20, [r11, #4] */
    *(float *)(r11 + (0)) = s19; /* 0x30fea: vstr s19, [r11] */
L30ff0:
    r1 = r3 + ((r0 << 2)); /* 0x30ff0: add.w r1, r3, r0, lsl #2 */
    r2 = r11 + ((r0 << 2)); /* 0x30ff4: add.w r2, r11, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x30ff8: vldr s2, [r1] */
    s3 = *(float *)(r2 + (0)); /* 0x30ffc: vldr s3, [r2] */
    s0 = *(float *)(r1 + (-4)); /* 0x31000: vldr s0, [r1, #-4] */
    s1 = *(float *)(r2 + (-4)); /* 0x31004: vldr s1, [r2, #-4] */
    s16 = s16 + (s2 * s3); /* 0x31008: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x3100c: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x3100e: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x31012: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L30ff0; } /* 0x31016: bgt 0x30ff0 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xff0> */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31018: ldr r0, [pc, #0x3b4] */
    s0 = *(float *)(r7 + (40)); /* 0x3101a: vldr s0, [r7, #40] */
    *(float *)(r0 + (36)) = s0; /* 0x3101e: vstr s0, [r0, #36] */
    r0 = (uintptr_t)((uint8_t *)state + 352); /* 0x31022: ldr r0, [pc, #0x3b0] */
    *(float *)(r0 + (0)) = s16; /* 0x31024: vstr s16, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31028: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x3102a: vldr s1, [r0] */
    s0 = *(float *)(r0 + (4)); /* 0x3102e: vldr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31032: adds r0, #0xc */
    s1 = (s16 * s1); /* 0x31034: vmul.f32 s1, s16, s1 */
    s2 = *(float *)(r0 + (4)); /* 0x31038: vldr s2, [r0, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x3103c: vldr s3, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31040: subs r0, #0xc */
    s1 = s1 + (s2 * s0); /* 0x31042: vmla.f32 s1, s2, s0 */
    s5 = *(float *)(r0 + (8)); /* 0x31046: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x3104a: ldr r0, [pc, #0x38c] */
    s4 = *(float *)(r0 + (0)); /* 0x3104c: vldr s4, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 364); /* 0x31050: ldr r0, [pc, #0x388] */
    s1 = s1 + (s3 * s5); /* 0x31052: vmla.f32 s1, s3, s5 */
    s0 = *(float *)(r0 + (4)); /* 0x31056: vldr s0, [r0, #4] */
    s5 = *(float *)(r0 + (8)); /* 0x3105a: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x3105e: ldr r0, [pc, #0x378] */
    s1 = s1 - (s0 * s4); /* 0x31060: vmls.f32 s1, s0, s4 */
    s3 = *(float *)(r0 + (4)); /* 0x31064: vldr s3, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 364); /* 0x31068: ldr r0, [pc, #0x370] */
    s1 = s1 - (s5 * s3); /* 0x3106a: vmls.f32 s1, s5, s3 */
    *(float *)(r0 + (0)) = s1; /* 0x3106e: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31072: subs r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31074: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s16; /* 0x31078: vstr s16, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x3107c: adds r0, #0xc */
    *(float *)(r0 + (8)) = s0; /* 0x3107e: vstr s0, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31082: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31086: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x31088: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3108c: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x3108e: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31092: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31096: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x31098: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x3109c: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x310a0: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x310a4: subs r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x310a6: vmla.f32 s0, s3, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x310aa: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x310ae: ldr r0, [pc, #0x330] */
    s6 = *(float *)(r0 + (0)); /* 0x310b0: vldr s6, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 400); /* 0x310b4: ldr r0, [pc, #0x32c] */
    s0 = s0 + (s4 * s5); /* 0x310b6: vmla.f32 s0, s4, s5 */
    s2 = *(float *)(r0 + (4)); /* 0x310ba: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x310be: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x310c2: ldr r0, [pc, #0x31c] */
    s0 = s0 - (s2 * s6); /* 0x310c4: vmls.f32 s0, s2, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x310c8: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 400); /* 0x310cc: ldr r0, [pc, #0x314] */
    s0 = s0 - (s4 * s5); /* 0x310ce: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x310d2: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x310d6: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x310d8: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x310dc: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x310e0: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x310e2: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x310e6: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x310ea: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x310ec: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x310f0: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x310f2: vldr s1, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x310f6: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x310fa: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x310fc: vmul.f32 s1, s0, s1 */
    s2 = *(float *)(r0 + (4)); /* 0x31100: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31104: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31108: subs r0, #0xc */
    s1 = s1 + (s2 * s3); /* 0x3110a: vmla.f32 s1, s2, s3 */
    s5 = *(float *)(r0 + (8)); /* 0x3110e: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 84); /* 0x31112: ldr r0, [pc, #0x2d4] */
    s6 = *(float *)(r0 + (0)); /* 0x31114: vldr s6, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 436); /* 0x31118: ldr r0, [pc, #0x2d0] */
    s1 = s1 + (s4 * s5); /* 0x3111a: vmla.f32 s1, s4, s5 */
    s3 = *(float *)(r0 + (4)); /* 0x3111e: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31122: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 84); /* 0x31126: ldr r0, [pc, #0x2c0] */
    s1 = s1 - (s3 * s6); /* 0x31128: vmls.f32 s1, s3, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x3112c: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 436); /* 0x31130: ldr r0, [pc, #0x2b8] */
    s1 = s1 - (s4 * s5); /* 0x31132: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31136: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3113a: subs r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x3113c: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31140: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31144: adds r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31146: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x3114a: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x3114e: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x31150: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31154: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x31156: vldr s0, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x3115a: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x3115e: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x31160: vmul.f32 s0, s1, s0 */
    s2 = *(float *)(r0 + (4)); /* 0x31164: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31168: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3116c: subs r0, #0xc */
    s0 = s0 + (s2 * s3); /* 0x3116e: vmla.f32 s0, s2, s3 */
    s6 = *(float *)(r0 + (8)); /* 0x31172: vldr s6, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 92); /* 0x31176: ldr r0, [pc, #0x278] */
    s5 = *(float *)(r0 + (0)); /* 0x31178: vldr s5, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 472); /* 0x3117c: ldr r0, [pc, #0x274] */
    s0 = s0 + (s4 * s6); /* 0x3117e: vmla.f32 s0, s4, s6 */
    s3 = *(float *)(r0 + (4)); /* 0x31182: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31186: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 92); /* 0x3118a: ldr r0, [pc, #0x264] */
    s0 = s0 - (s3 * s5); /* 0x3118c: vmls.f32 s0, s3, s5 */
    s6 = *(float *)(r0 + (4)); /* 0x31190: vldr s6, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 472); /* 0x31194: ldr r0, [pc, #0x25c] */
    s0 = s0 - (s4 * s6); /* 0x31196: vmls.f32 s0, s4, s6 */
    *(float *)(r0 + (0)) = s0; /* 0x3119a: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3119e: subs r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x311a0: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x311a4: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x311a8: adds r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x311aa: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x311ae: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x311b2: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x311b4: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x311b8: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x311ba: vldr s1, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x311be: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x311c2: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x311c4: vmul.f32 s1, s0, s1 */
    s2 = *(float *)(r0 + (4)); /* 0x311c8: vldr s2, [r0, #4] */
    s5 = *(float *)(r0 + (8)); /* 0x311cc: vldr s5, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x311d0: subs r0, #0xc */
    s1 = s1 + (s2 * s3); /* 0x311d2: vmla.f32 s1, s2, s3 */
    s6 = *(float *)(r0 + (8)); /* 0x311d6: vldr s6, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 100); /* 0x311da: ldr r0, [pc, #0x21c] */
    s4 = *(float *)(r0 + (0)); /* 0x311dc: vldr s4, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 508); /* 0x311e0: ldr r0, [pc, #0x218] */
    s1 = s1 + (s5 * s6); /* 0x311e2: vmla.f32 s1, s5, s6 */
    s3 = *(float *)(r0 + (4)); /* 0x311e6: vldr s3, [r0, #4] */
    s6 = *(float *)(r0 + (8)); /* 0x311ea: vldr s6, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 100); /* 0x311ee: ldr r0, [pc, #0x208] */
    s1 = s1 - (s3 * s4); /* 0x311f0: vmls.f32 s1, s3, s4 */
    s5 = *(float *)(r0 + (4)); /* 0x311f4: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 508); /* 0x311f8: ldr r0, [pc, #0x200] */
    s1 = s1 - (s6 * s5); /* 0x311fa: vmls.f32 s1, s6, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x311fe: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31202: subs r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31204: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31208: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x3120c: adds r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x3120e: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31212: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31216: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x31218: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3121c: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x3121e: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31222: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31226: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x31228: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x3122c: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31230: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31234: subs r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x31236: vmla.f32 s0, s3, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x3123a: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 108); /* 0x3123e: ldr r0, [pc, #0x1c0] */
    s6 = *(float *)(r0 + (0)); /* 0x31240: vldr s6, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 544); /* 0x31244: ldr r0, [pc, #0x1bc] */
    s0 = s0 + (s4 * s5); /* 0x31246: vmla.f32 s0, s4, s5 */
    s2 = *(float *)(r0 + (4)); /* 0x3124a: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x3124e: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 108); /* 0x31252: ldr r0, [pc, #0x1ac] */
    s0 = s0 - (s2 * s6); /* 0x31254: vmls.f32 s0, s2, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31258: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 544); /* 0x3125c: ldr r0, [pc, #0x1a4] */
    s0 = s0 - (s4 * s5); /* 0x3125e: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x31262: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31266: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31268: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x3126c: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31270: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31272: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31276: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x3127a: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x3127c: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31280: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x31282: vldr s1, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31286: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x3128a: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x3128c: vmul.f32 s1, s0, s1 */
    s3 = *(float *)(r0 + (4)); /* 0x31290: vldr s3, [r0, #4] */
    s1 = s1 + (s3 * s2); /* 0x31294: vmla.f32 s1, s3, s2 */
    s2 = *(float *)(r0 + (8)); /* 0x31298: vldr s2, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3129c: subs r0, #0xc */
    s4 = *(float *)(r0 + (8)); /* 0x3129e: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 116); /* 0x312a2: ldr r0, [pc, #0x164] */
    s1 = s1 + (s2 * s4); /* 0x312a4: vmla.f32 s1, s2, s4 */
    s4 = *(float *)(r0 + (0)); /* 0x312a8: vldr s4, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 580); /* 0x312ac: ldr r0, [pc, #0x15c] */
    s2 = *(float *)(r0 + (4)); /* 0x312ae: vldr s2, [r0, #4] */
    s1 = s1 - (s2 * s4); /* 0x312b2: vmls.f32 s1, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x312b6: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 116); /* 0x312ba: ldr r0, [pc, #0x14c] */
    s5 = *(float *)(r0 + (4)); /* 0x312bc: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 580); /* 0x312c0: ldr r0, [pc, #0x148] */
    s1 = s1 - (s4 * s5); /* 0x312c2: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x312c6: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x312ca: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x312cc: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x312d0: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x312d4: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x312d6: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x312da: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x312de: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x312e0: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x312e4: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x312e6: vldr s0, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x312ea: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x312ee: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x312f0: vmul.f32 s0, s1, s0 */
    s2 = *(float *)(r0 + (4)); /* 0x312f4: vldr s2, [r0, #4] */
    s0 = s0 + (s2 * s3); /* 0x312f8: vmla.f32 s0, s2, s3 */
    s3 = *(float *)(r0 + (8)); /* 0x312fc: vldr s3, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31300: subs r0, #0xc */
    s4 = *(float *)(r0 + (8)); /* 0x31302: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 124); /* 0x31306: ldr r0, [pc, #0x108] */
    s0 = s0 + (s3 * s4); /* 0x31308: vmla.f32 s0, s3, s4 */
    s4 = *(float *)(r0 + (0)); /* 0x3130c: vldr s4, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 616); /* 0x31310: ldr r0, [pc, #0x100] */
    s3 = *(float *)(r0 + (4)); /* 0x31312: vldr s3, [r0, #4] */
    s0 = s0 - (s3 * s4); /* 0x31316: vmls.f32 s0, s3, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x3131a: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 124); /* 0x3131e: ldr r0, [pc, #0xf0] */
    s5 = *(float *)(r0 + (4)); /* 0x31320: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 616); /* 0x31324: ldr r0, [pc, #0xec] */
    s0 = s0 - (s4 * s5); /* 0x31326: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x3132a: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3132e: subs r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31330: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31334: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31338: adds r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x3133a: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x3133e: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31342: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x31344: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31348: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x3134a: vldr s1, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x3134e: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31352: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x31354: vmul.f32 s1, s0, s1 */
    s2 = *(float *)(r0 + (4)); /* 0x31358: vldr s2, [r0, #4] */
    s1 = s1 + (s2 * s3); /* 0x3135c: vmla.f32 s1, s2, s3 */
    s3 = *(float *)(r0 + (8)); /* 0x31360: vldr s3, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31364: subs r0, #0xc */
    s4 = *(float *)(r0 + (8)); /* 0x31366: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 132); /* 0x3136a: ldr r0, [pc, #0xac] */
    s1 = s1 + (s3 * s4); /* 0x3136c: vmla.f32 s1, s3, s4 */
    s4 = *(float *)(r0 + (0)); /* 0x31370: vldr s4, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 652); /* 0x31374: ldr r0, [pc, #0xa4] */
    s3 = *(float *)(r0 + (4)); /* 0x31376: vldr s3, [r0, #4] */
    s1 = s1 - (s3 * s4); /* 0x3137a: vmls.f32 s1, s3, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x3137e: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 132); /* 0x31382: ldr r0, [pc, #0x94] */
    s5 = *(float *)(r0 + (4)); /* 0x31384: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 652); /* 0x31388: ldr r0, [pc, #0x90] */
    s1 = s1 - (s4 * s5); /* 0x3138a: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x3138e: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31392: subs r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31394: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31398: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x3139c: adds r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x3139e: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x313a2: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x313a6: adds r0, #0x18 */
    r1 = r0 - (0xc); /* 0x313a8: sub.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s1; /* 0x313ac: vstr s1, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x313b0: vldr s0, [r1] */
    s3 = *(float *)(r0 + (4)); /* 0x313b4: vldr s3, [r0, #4] */
    s2 = (s1 * s0); /* 0x313b8: vmul.f32 s2, s1, s0 */
    s0 = *(float *)(r1 + (4)); /* 0x313bc: vldr s0, [r1, #4] */
    s2 = s2 + (s3 * s0); /* 0x313c0: vmla.f32 s2, s3, s0 */
    goto L31420; /* 0x313c4: b 0x31420 <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0x1420> */
L31420:
    s4 = *(float *)(r1 + (8)); /* 0x31420: vldr s4, [r1, #8] */
    s0 = *(float *)(r0 + (8)); /* 0x31424: vldr s0, [r0, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 140); /* 0x31428: ldr r2, [pc, #0x184] */
    r1 = r0 + (0xc); /* 0x3142a: add.w r1, r0, #0xc */
    s2 = s2 + (s0 * s4); /* 0x3142e: vmla.f32 s2, s0, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31432: vldr s4, [r2] */
    s0 = *(float *)(r1 + (4)); /* 0x31436: vldr s0, [r1, #4] */
    s5 = *(float *)(r2 + (4)); /* 0x3143a: vldr s5, [r2, #4] */
    flags_add(r2, 0x8, &n, &z, &c, &v); r2 = r2 + (0x8); /* 0x3143e: adds r2, #0x8 */
    s2 = s2 - (s0 * s4); /* 0x31440: vmls.f32 s2, s0, s4 */
    s4 = *(float *)(r1 + (8)); /* 0x31444: vldr s4, [r1, #8] */
    s2 = s2 - (s4 * s5); /* 0x31448: vmls.f32 s2, s4, s5 */
    *(float *)(r1 + (0)) = s2; /* 0x3144c: vstr s2, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x31450: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31454: vstr s1, [r0, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x31458: vstr s0, [r1, #8] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x3145c: adds r0, #0x24 */
    *(float *)(r1 + (4)) = s2; /* 0x3145e: vstr s2, [r1, #4] */
    r1 = r0 - (0xc); /* 0x31462: sub.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s2; /* 0x31466: vstr s2, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x3146a: vldr s0, [r1] */
    s1 = *(float *)(r1 + (4)); /* 0x3146e: vldr s1, [r1, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x31472: vldr s3, [r0, #4] */
    s0 = (s2 * s0); /* 0x31476: vmul.f32 s0, s2, s0 */
    s4 = *(float *)(r1 + (8)); /* 0x3147a: vldr s4, [r1, #8] */
    r1 = r0 + (0xc); /* 0x3147e: add.w r1, r0, #0xc */
    s5 = *(float *)(r2 + (4)); /* 0x31482: vldr s5, [r2, #4] */
    s0 = s0 + (s3 * s1); /* 0x31486: vmla.f32 s0, s3, s1 */
    s1 = *(float *)(r0 + (8)); /* 0x3148a: vldr s1, [r0, #8] */
    s0 = s0 + (s1 * s4); /* 0x3148e: vmla.f32 s0, s1, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31492: vldr s4, [r2] */
    s1 = *(float *)(r1 + (4)); /* 0x31496: vldr s1, [r1, #4] */
    flags_add(r2, 0x8, &n, &z, &c, &v); r2 = r2 + (0x8); /* 0x3149a: adds r2, #0x8 */
    s0 = s0 - (s1 * s4); /* 0x3149c: vmls.f32 s0, s1, s4 */
    s4 = *(float *)(r1 + (8)); /* 0x314a0: vldr s4, [r1, #8] */
    s0 = s0 - (s4 * s5); /* 0x314a4: vmls.f32 s0, s4, s5 */
    *(float *)(r1 + (0)) = s0; /* 0x314a8: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x314ac: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x314b0: vstr s2, [r0, #4] */
    *(float *)(r1 + (8)) = s1; /* 0x314b4: vstr s1, [r1, #8] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x314b8: adds r0, #0x24 */
    *(float *)(r1 + (4)) = s0; /* 0x314ba: vstr s0, [r1, #4] */
    r1 = r0 - (0xc); /* 0x314be: sub.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s0; /* 0x314c2: vstr s0, [r0] */
    s1 = *(float *)(r1 + (0)); /* 0x314c6: vldr s1, [r1] */
    s3 = *(float *)(r1 + (4)); /* 0x314ca: vldr s3, [r1, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x314ce: vldr s2, [r0, #4] */
    s1 = (s0 * s1); /* 0x314d2: vmul.f32 s1, s0, s1 */
    s4 = *(float *)(r1 + (8)); /* 0x314d6: vldr s4, [r1, #8] */
    r1 = r0 + (0xc); /* 0x314da: add.w r1, r0, #0xc */
    s5 = *(float *)(r2 + (4)); /* 0x314de: vldr s5, [r2, #4] */
    s1 = s1 + (s2 * s3); /* 0x314e2: vmla.f32 s1, s2, s3 */
    s3 = *(float *)(r0 + (8)); /* 0x314e6: vldr s3, [r0, #8] */
    s1 = s1 + (s3 * s4); /* 0x314ea: vmla.f32 s1, s3, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x314ee: vldr s4, [r2] */
    s3 = *(float *)(r1 + (4)); /* 0x314f2: vldr s3, [r1, #4] */
    s1 = s1 - (s3 * s4); /* 0x314f6: vmls.f32 s1, s3, s4 */
    s4 = *(float *)(r1 + (8)); /* 0x314fa: vldr s4, [r1, #8] */
    s1 = s1 - (s4 * s5); /* 0x314fe: vmls.f32 s1, s4, s5 */
    *(float *)(r1 + (0)) = s1; /* 0x31502: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s2; /* 0x31506: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x3150a: vstr s0, [r0, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x3150e: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31512: vstr s1, [r1, #4] */
    r1 = r0 + (0x24); /* 0x31516: add.w r1, r0, #0x24 */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x3151a: adds r0, #0x18 */
    *(float *)(r1 + (0)) = s1; /* 0x3151c: vstr s1, [r1] */
    s0 = *(float *)(r0 + (0)); /* 0x31520: vldr s0, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x31524: vldr s3, [r0, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x31528: vldr s2, [r1, #4] */
    s0 = (s1 * s0); /* 0x3152c: vmul.f32 s0, s1, s0 */
    s4 = *(float *)(r0 + (8)); /* 0x31530: vldr s4, [r0, #8] */
    s0 = s0 + (s2 * s3); /* 0x31534: vmla.f32 s0, s2, s3 */
    s3 = *(float *)(r1 + (8)); /* 0x31538: vldr s3, [r1, #8] */
    s0 = s0 + (s3 * s4); /* 0x3153c: vmla.f32 s0, s3, s4 */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31540: adds r0, #0x18 */
    flags_add(r2, 0x8, &n, &z, &c, &v); r2 = r2 + (0x8); /* 0x31542: adds r2, #0x8 */
    s3 = *(float *)(r0 + (4)); /* 0x31544: vldr s3, [r0, #4] */
    s4 = *(float *)(r2 + (0)); /* 0x31548: vldr s4, [r2] */
    s5 = *(float *)(r2 + (4)); /* 0x3154c: vldr s5, [r2, #4] */
    s0 = s0 - (s3 * s4); /* 0x31550: vmls.f32 s0, s3, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x31554: vldr s4, [r0, #8] */
    s0 = s0 - (s4 * s5); /* 0x31558: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x3155c: vstr s0, [r0] */
    *(float *)(r1 + (8)) = s2; /* 0x31560: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31564: vstr s1, [r1, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x31568: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x3156c: vstr s0, [r0, #4] */
    r0 = r2 - (0xa4); /* 0x31570: sub.w r0, r2, #0xa4 */
    s1 = *(float *)(r0 + (28)); /* 0x31574: vldr s1, [r0, #28] */
    s0 = (s0 * s1); /* 0x31578: vmul.f32 s0, s0, s1 */
    s1 = 2.000000e+01f; /* 0x3157c: vmov.f32 s1, #2.000000e+01 */
    s0 = (s0 * s1); /* 0x31580: vmul.f32 s0, s0, s1 */
    s1 = 0x1.51eb860000000p-1f; /* 0x31584: vldr s1, [pc, #44] */
    s0 = (s0 * s1); /* 0x31588: vmul.f32 s0, s0, s1 */
    s1 = 0x1.99999a0000000p-1f; /* 0x3158c: vldr s1, [pc, #40] */
    s0 = (s0 * s1); /* 0x31590: vmul.f32 s0, s0, s1 */
    *(float *)(r8 + (0)) = s0; /* 0x31594: vstr s0, [r8] */
    *(float *)(r8 + (4)) = s0; /* 0x31598: vstr s0, [r8, #4] */
L3159c:
    flags_add(r6, 0x2, &n, &z, &c, &v); r6 = r6 + (0x2); /* 0x3159c: adds r6, r6, #0x2 */
    flags_sub(r6, r9, &n, &z, &c, &v); /* 0x3159e: cmp r6, r9 */
    if (n != v) { goto L30c2c; } /* 0x315a0: blt.w 0x30c2c <_binary__workspace_AmperoMini_Effects_stock_AMP_09_BlackPrince_bin_start+0xc2c> */
    return; /* 0x315aa: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
