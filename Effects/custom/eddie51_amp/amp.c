/* C transcription of AMP/36_Eddie51.bin. SHA-256: af677dd10c7b2293c893fddccd327ebdc8c9ef2577280078de37ceb85208a207. */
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

static float state[143];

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

#include "../stock_lfo.h"
#include "../gatedboost_fx1/gated_boost_math.h"
static void update_presence(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x3230a: ldr r0, [pc, #0x118] */
    s0 = *(float *)(r0 + (20)); /* 0x32310: vldr s0, [r0, #20] */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x32314: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32318: vmrs APSR_nzcv, fpscr */
    if (z) { s0 = 0x1.47ae140000000p-7f; } /* 0x3231e: vldreq s0, [pc, #264] */
    if (z) { *(float *)(r0 + (20)) = s0; } /* 0x32322: vstreq s0, [r0, #20] */
    s0 = 5.000000e+00f; /* 0x32326: vmov.f32 s0, #5.000000e+00 */
    s1 = *(float *)(r0 + (20)); /* 0x3232a: vldr s1, [r0, #20] */
    s18 = 2.000000e+01f; /* 0x3232e: vmov.f32 s18, #2.000000e+01 */
    s0 = (s1 * s0); /* 0x32332: vmul.f32 s0, s1, s0 */
    s16 = -s1; /* 0x32336: vneg.f32 s16, s1 */
    s1 = (s0 / s18); /* 0x3233a: vdiv.f32 s1, s0, s18 */
    s0 = 1.000000e+01f; /* 0x3233e: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x32342: bl 0x30418 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x418> */
    s1 = (s16 / s18); /* 0x32346: vdiv.f32 s1, s16, s18 */
    s17 = s0; /* 0x3234a: vmov.f32 s17, s0 */
    s0 = 1.000000e+01f; /* 0x3234e: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x32352: bl 0x30418 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x418> */
    s19 = 0x1.23ca620000000p-5f; /* 0x32356: vldr s19, [pc, #212] */
    s16 = s0; /* 0x3235a: vmov.f32 s16, s0 */
    s0 = s19; /* 0x3235e: vmov.f32 s0, s19 */
    s0 = stock_lfo_tan(s0); /* 0x32362: bl 0x30c0c <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0xc0c> */
    s2 = s0; /* 0x32366: vmov.f32 s2, s0 */
    s0 = s19; /* 0x3236a: vmov.f32 s0, s19 */
    s18 = s2; /* 0x3236e: vmov.f32 s18, s2 */
    s0 = stock_lfo_tan(s0); /* 0x32372: bl 0x30c0c <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0xc0c> */
    s1 = 1.000000e+00f; /* 0x32376: vmov.f32 s1, #1.000000e+00 */
    s2 = 2.000000e+00f; /* 0x3237a: vmov.f32 s2, #2.000000e+00 */
    s3 = (s1 / s16); /* 0x3237e: vdiv.f32 s3, s1, s16 */
    s7 = (s17 + s1); /* 0x32382: vadd.f32 s7, s17, s1 */
    s5 = (s16 + s1); /* 0x32386: vadd.f32 s5, s16, s1 */
    r0 = (uintptr_t)((uint8_t *)state + 344); /* 0x3238a: ldr r0, [pc, #0xa4] */
    r1 = (uintptr_t)((uint8_t *)state + 72); /* 0x3238c: ldr r1, [pc, #0xa4] */
    s6 = (s2 / s7); /* 0x3238e: vdiv.f32 s6, s2, s7 */
    s8 = (s3 + s1); /* 0x32392: vadd.f32 s8, s3, s1 */
    s4 = (s1 / s17); /* 0x32396: vdiv.f32 s4, s1, s17 */
    s10 = (s18 + s6); /* 0x3239a: vadd.f32 s10, s18, s6 */
    s6 = (s18 - s6); /* 0x3239e: vsub.f32 s6, s18, s6 */
    s9 = (s2 / s5); /* 0x323a2: vdiv.f32 s9, s2, s5 */
    s5 = s1; /* 0x323a6: vmov.f32 s5, s1 */
    s3 = (s4 + s1); /* 0x323aa: vadd.f32 s3, s4, s1 */
    s4 = s1; /* 0x323ae: vmov.f32 s4, s1 */
    s7 = (s2 / s8); /* 0x323b2: vdiv.f32 s7, s2, s8 */
    s5 = s5 + (s0 * s9); /* 0x323b6: vmla.f32 s5, s0, s9 */
    s8 = (s2 / s3); /* 0x323ba: vdiv.f32 s8, s2, s3 */
    s3 = s1; /* 0x323be: vmov.f32 s3, s1 */
    s3 = -s3 + (s0 * s9); /* 0x323c2: vnmls.f32 s3, s0, s9 */
    s4 = s4 + (s0 * s7); /* 0x323c6: vmla.f32 s4, s0, s7 */
    s1 = -s1 + (s0 * s7); /* 0x323ca: vnmls.f32 s1, s0, s7 */
    s0 = (s10 * s5); /* 0x323ce: vmul.f32 s0, s10, s5 */
    s7 = (s10 * s3); /* 0x323d2: vmul.f32 s7, s10, s3 */
    s3 = (s6 * s3); /* 0x323d6: vmul.f32 s3, s6, s3 */
    s7 = s7 + (s6 * s5); /* 0x323da: vmla.f32 s7, s6, s5 */
    s5 = (s3 / s0); /* 0x323de: vdiv.f32 s5, s3, s0 */
    s9 = (s18 + s8); /* 0x323e2: vadd.f32 s9, s18, s8 */
    s2 = (s18 - s8); /* 0x323e6: vsub.f32 s2, s18, s8 */
    s8 = (s9 * s4); /* 0x323ea: vmul.f32 s8, s9, s4 */
    s4 = (s2 * s4); /* 0x323ee: vmul.f32 s4, s2, s4 */
    s9 = (s9 * s1); /* 0x323f2: vmul.f32 s9, s9, s1 */
    s8 = s8 + (s2 * s1); /* 0x323f6: vmla.f32 s8, s2, s1 */
    s2 = (s4 / s0); /* 0x323fa: vdiv.f32 s2, s4, s0 */
    s1 = (s9 / s0); /* 0x323fe: vdiv.f32 s1, s9, s0 */
    s3 = (s8 / s0); /* 0x32402: vdiv.f32 s3, s8, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x32406: vstr s1, [r0] */
    s4 = (s7 / s0); /* 0x3240a: vdiv.f32 s4, s7, s0 */
    *(float *)(r0 + (4)) = s3; /* 0x3240e: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x32412: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s4; /* 0x32416: vstr s4, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x3241a: vstr s5, [r1, #4] */
    return; /* 0x32422: pop {r4, pc} */
}

static void update_tone(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31cb0: ldr r0, [pc, #0x3f4] */
    s11 = 0x1.8a006e0000000p+0f; /* 0x31cb2: vldr s11, [pc, #1016] */
    s25 = 0x1.ddc0c00000000p-2f; /* 0x31cb6: vldr s25, [pc, #1016] */
    s1 = 0x1.9fb73a0000000p-1f; /* 0x31cba: vldr s1, [pc, #1016] */
    s2 = 0x1.1324c80000000p+1f; /* 0x31cbe: vldr s2, [pc, #1016] */
    s4 = 0x1.2599780000000p-6f; /* 0x31cc2: vldr s4, [pc, #1016] */
    s12 = 0x1.a059360000000p-5f; /* 0x31cc6: vldr s12, [pc, #1016] */
    s19 = 0x1.89052c0000000p-5f; /* 0x31cca: vldr s19, [pc, #1016] */
    s26 = 0x1.ede2dc0000000p-7f; /* 0x31cce: vldr s26, [pc, #1016] */
    s5 = 0x1.bc1fce0000000p-9f; /* 0x31cd2: vldr s5, [pc, #1016] */
    s13 = 0x1.3211500000000p-7f; /* 0x31cd6: vldr s13, [pc, #1016] */
    s20 = 0x1.18d08c0000000p-7f; /* 0x31cda: vldr s20, [pc, #1016] */
    s27 = 0x1.570dd80000000p-9f; /* 0x31cde: vldr s27, [pc, #1016] */
    s6 = 0x1.0a57ca0000000p+0f; /* 0x31ce2: vldr s6, [pc, #1016] */
    s14 = 0x1.7e2e780000000p+1f; /* 0x31ce6: vldr s14, [pc, #1016] */
    s21 = 0x1.6cdd7a0000000p+1f; /* 0x31cea: vldr s21, [pc, #1016] */
    s28 = 0x1.cf6b9e0000000p-1f; /* 0x31cee: vldr s28, [pc, #1016] */
    s7 = 0x1.9c26140000000p-3f; /* 0x31cf2: vldr s7, [pc, #1016] */
    s15 = 0x1.2469900000000p-1f; /* 0x31cf6: vldr s15, [pc, #1016] */
    s22 = 0x1.1409040000000p-1f; /* 0x31cfa: vldr s22, [pc, #1016] */
    s24 = 0x1.5aa3f00000000p-3f; /* 0x31cfe: vldr s24, [pc, #1016] */
    s8 = 0x1.975cc20000000p-9f; /* 0x31d02: vldr s8, [pc, #1016] */
    s16 = 0x1.1b3bf20000000p-7f; /* 0x31d06: vldr s16, [pc, #1016] */
    s23 = 0x1.05a6f00000000p-7f; /* 0x31d0a: vldr s23, [pc, #1016] */
    s30 = 0x1.4108b40000000p-9f; /* 0x31d0e: vldr s30, [pc, #1016] */
    s9 = 0x1.1294960000000p-1f; /* 0x31d12: vldr s9, [pc, #1016] */
    s18 = 0x1.7826560000000p+0f; /* 0x31d16: vldr s18, [pc, #1016] */
    s17 = 0x1.25475a0000000p+1f; /* 0x31d1a: vldr s17, [pc, #1016] */
    s31 = 0x1.572c940000000p-1f; /* 0x31d1e: vldr s31, [pc, #1016] */
    s10 = 0x1.7f3a9c0000000p-3f; /* 0x31d22: vldr s10, [pc, #1016] */
    s3 = 0x1.1d57ee0000000p-1f; /* 0x31d26: vldr s3, [pc, #1016] */
    s0 = *(float *)(r0 + (36)); /* 0x31d2a: vldr s0, [r0, #36] */
    s29 = (s0 * s24); /* 0x31d2e: vmul.f32 s29, s0, s24 */
    s24 = (s0 * s18); /* 0x31d32: vmul.f32 s24, s0, s18 */
    s18 = (s0 * s3); /* 0x31d36: vmul.f32 s18, s0, s3 */
    s1 = (s0 * s1); /* 0x31d3a: vmul.f32 s1, s0, s1 */
    s2 = (s0 * s2); /* 0x31d3e: vmul.f32 s2, s0, s2 */
    s3 = *(float *)(r0 + (44)); /* 0x31d42: vldr s3, [r0, #44] */
    s6 = (s0 * s6); /* 0x31d46: vmul.f32 s6, s0, s6 */
    s21 = (s0 * s21); /* 0x31d4a: vmul.f32 s21, s0, s21 */
    s1 = s1 + (s3 * s4); /* 0x31d4e: vmla.f32 s1, s3, s4 */
    s2 = s2 + (s3 * s19); /* 0x31d52: vmla.f32 s2, s3, s19 */
    s4 = *(float *)(r0 + (52)); /* 0x31d56: vldr s4, [r0, #52] */
    s11 = (s0 * s11); /* 0x31d5a: vmul.f32 s11, s0, s11 */
    s25 = (s0 * s25); /* 0x31d5e: vmul.f32 s25, s0, s25 */
    s14 = (s0 * s14); /* 0x31d62: vmul.f32 s14, s0, s14 */
    s1 = s1 + (s4 * s5); /* 0x31d66: vmla.f32 s1, s4, s5 */
    s2 = s2 + (s4 * s20); /* 0x31d6a: vmla.f32 s2, s4, s20 */
    s5 = (s3 * s3); /* 0x31d6e: vmul.f32 s5, s3, s3 */
    s28 = (s0 * s28); /* 0x31d72: vmul.f32 s28, s0, s28 */
    s7 = (s0 * s7); /* 0x31d76: vmul.f32 s7, s0, s7 */
    s15 = (s0 * s15); /* 0x31d7a: vmul.f32 s15, s0, s15 */
    s1 = s1 + (s6 * s3); /* 0x31d7e: vmla.f32 s1, s6, s3 */
    s2 = s2 + (s21 * s3); /* 0x31d82: vmla.f32 s2, s21, s3 */
    s6 = (s11 * s5); /* 0x31d86: vmul.f32 s6, s11, s5 */
    s22 = (s0 * s22); /* 0x31d8a: vmul.f32 s22, s0, s22 */
    s9 = (s0 * s9); /* 0x31d8e: vmul.f32 s9, s0, s9 */
    s10 = (s0 * s10); /* 0x31d92: vmul.f32 s10, s0, s10 */
    s11 = (s25 * s5); /* 0x31d96: vmul.f32 s11, s25, s5 */
    s8 = (s3 * s8); /* 0x31d9a: vmul.f32 s8, s3, s8 */
    s16 = (s3 * s16); /* 0x31d9e: vmul.f32 s16, s3, s16 */
    s19 = (s3 * s23); /* 0x31da2: vmul.f32 s19, s3, s23 */
    s20 = (s3 * s30); /* 0x31da6: vmul.f32 s20, s3, s30 */
    s21 = 0x1.1b43e20000000p-1f; /* 0x31daa: vldr s21, [pc, #888] */
    s23 = 0x1.76ea780000000p-3f; /* 0x31dae: vldr s23, [pc, #888] */
    s6 = s6 - (s3 * s12); /* 0x31db2: vmls.f32 s6, s3, s12 */
    s11 = s11 - (s3 * s26); /* 0x31db6: vmls.f32 s11, s3, s26 */
    s21 = (s0 * s21); /* 0x31dba: vmul.f32 s21, s0, s21 */
    s23 = (s0 * s23); /* 0x31dbe: vmul.f32 s23, s0, s23 */
    s12 = (s4 * s4); /* 0x31dc2: vmul.f32 s12, s4, s4 */
    s25 = 0x1.c2ba460000000p-9f; /* 0x31dc6: vldr s25, [pc, #868] */
    s6 = s6 - (s4 * s13); /* 0x31dca: vmls.f32 s6, s4, s13 */
    s11 = s11 - (s4 * s27); /* 0x31dce: vmls.f32 s11, s4, s27 */
    s1 = s1 + (s7 * s4); /* 0x31dd2: vmla.f32 s1, s7, s4 */
    s2 = s2 + (s22 * s4); /* 0x31dd6: vmla.f32 s2, s22, s4 */
    s13 = 0x1.4d9cac0000000p-7f; /* 0x31dda: vldr s13, [pc, #852] */
    s22 = 0x1.492db00000000p-7f; /* 0x31dde: vldr s22, [pc, #852] */
    s26 = 0x1.b0fe3a0000000p-9f; /* 0x31de2: vldr s26, [pc, #852] */
    s7 = (s3 * s25); /* 0x31de6: vmul.f32 s7, s3, s25 */
    s25 = 0x1.7ae89e0000000p+0f; /* 0x31dea: vldr s25, [pc, #848] */
    s6 = s6 - (s14 * s3); /* 0x31dee: vmls.f32 s6, s14, s3 */
    s11 = s11 - (s28 * s3); /* 0x31df2: vmls.f32 s11, s28, s3 */
    s1 = s1 + (s8 * s4); /* 0x31df6: vmla.f32 s1, s8, s4 */
    s2 = s2 + (s19 * s4); /* 0x31dfa: vmla.f32 s2, s19, s4 */
    s13 = (s3 * s13); /* 0x31dfe: vmul.f32 s13, s3, s13 */
    s14 = (s3 * s22); /* 0x31e02: vmul.f32 s14, s3, s22 */
    s19 = (s3 * s26); /* 0x31e06: vmul.f32 s19, s3, s26 */
    s27 = (s0 * s25); /* 0x31e0a: vmul.f32 s27, s0, s25 */
    s8 = 0x1.83c1ac0000000p-7f; /* 0x31e0e: vldr s8, [pc, #816] */
    s22 = 0x1.5854140000000p-7f; /* 0x31e12: vldr s22, [pc, #816] */
    s25 = 0x1.69bf320000000p-5f; /* 0x31e16: vldr s25, [pc, #816] */
    s26 = 0x1.9cde8c0000000p-8f; /* 0x31e1a: vldr s26, [pc, #816] */
    s6 = s6 - (s15 * s4); /* 0x31e1e: vmls.f32 s6, s15, s4 */
    s11 = s11 - (s29 * s4); /* 0x31e22: vmls.f32 s11, s29, s4 */
    s1 = s1 - (s9 * s5); /* 0x31e26: vmls.f32 s1, s9, s5 */
    s2 = s2 - (s24 * s5); /* 0x31e2a: vmls.f32 s2, s24, s5 */
    s9 = 0x1.23f5940000000p-6f; /* 0x31e2e: vldr s9, [pc, #800] */
    s15 = 0x1.1272be0000000p-6f; /* 0x31e32: vldr s15, [pc, #800] */
    s6 = s6 - (s16 * s4); /* 0x31e36: vmls.f32 s6, s16, s4 */
    s11 = s11 - (s20 * s4); /* 0x31e3a: vmls.f32 s11, s20, s4 */
    s1 = s1 - (s10 * s12); /* 0x31e3e: vmls.f32 s1, s10, s12 */
    s2 = s2 - (s21 * s12); /* 0x31e42: vmls.f32 s2, s21, s12 */
    s16 = 0x1.56d3500000000p-8f; /* 0x31e46: vldr s16, [pc, #784] */
    s21 = (s3 * s25); /* 0x31e4a: vmul.f32 s21, s3, s25 */
    s10 = (s0 * s8); /* 0x31e4e: vmul.f32 s10, s0, s8 */
    s20 = (s27 * s5); /* 0x31e52: vmul.f32 s20, s27, s5 */
    s24 = (s0 * s22); /* 0x31e56: vmul.f32 s24, s0, s22 */
    s25 = (s5 * s26); /* 0x31e5a: vmul.f32 s25, s5, s26 */
    s9 = (s5 * s9); /* 0x31e5e: vmul.f32 s9, s5, s9 */
    s15 = (s5 * s15); /* 0x31e62: vmul.f32 s15, s5, s15 */
    s26 = 0x1.0af0c00000000p-6f; /* 0x31e66: vldr s26, [pc, #756] */
    s27 = 0x1.7ce8680000000p-5f; /* 0x31e6a: vldr s27, [pc, #756] */
    s28 = 0x1.c93ca00000000p-7f; /* 0x31e6e: vldr s28, [pc, #756] */
    s6 = s6 - (s0 * s17); /* 0x31e72: vmls.f32 s6, s0, s17 */
    s11 = s11 - (s0 * s31); /* 0x31e76: vmls.f32 s11, s0, s31 */
    s1 = s1 - (s7 * s12); /* 0x31e7a: vmls.f32 s1, s7, s12 */
    s2 = s2 - (s14 * s12); /* 0x31e7e: vmls.f32 s2, s14, s12 */
    s10 = s10 + (s3 * s26); /* 0x31e82: vmla.f32 s10, s3, s26 */
    s20 = s20 - (s3 * s27); /* 0x31e86: vmls.f32 s20, s3, s27 */
    s21 = s21 - (s0 * s8); /* 0x31e8a: vmls.f32 s21, s0, s8 */
    s24 = s24 - (s3 * s28); /* 0x31e8e: vmls.f32 s24, s3, s28 */
    s7 = (s5 * s16); /* 0x31e92: vmul.f32 s7, s5, s16 */
    s26 = 0x1.9899aa0000000p-7f; /* 0x31e96: vldr s26, [pc, #720] */
    s27 = 0x1.2a060e0000000p-5f; /* 0x31e9a: vldr s27, [pc, #720] */
    s28 = 0x1.21b03a0000000p-5f; /* 0x31e9e: vldr s28, [pc, #720] */
    s29 = 0x1.77426c0000000p-7f; /* 0x31ea2: vldr s29, [pc, #720] */
    s16 = 0x1.f6c9a00000000p-6f; /* 0x31ea6: vldr s16, [pc, #720] */
    s8 = 0x1.66842e0000000p-4f; /* 0x31eaa: vldr s8, [pc, #720] */
    s17 = 0x1.5421de0000000p-4f; /* 0x31eae: vldr s17, [pc, #720] */
    s14 = 0x1.ad40600000000p-6f; /* 0x31eb2: vldr s14, [pc, #720] */
    s6 = s6 + (s18 * s12); /* 0x31eb6: vmla.f32 s6, s18, s12 */
    s11 = s11 + (s23 * s12); /* 0x31eba: vmla.f32 s11, s23, s12 */
    s1 = s1 - (s25 * s4); /* 0x31ebe: vmls.f32 s1, s25, s4 */
    s2 = s2 - (s15 * s4); /* 0x31ec2: vmls.f32 s2, s15, s4 */
    s10 = s10 + (s4 * s26); /* 0x31ec6: vmla.f32 s10, s4, s26 */
    s20 = s20 - (s4 * s27); /* 0x31eca: vmls.f32 s20, s4, s27 */
    s21 = s21 + (s4 * s28); /* 0x31ece: vmla.f32 s21, s4, s28 */
    s24 = s24 - (s4 * s29); /* 0x31ed2: vmls.f32 s24, s4, s29 */
    s27 = 0x1.6f8aa00000000p+1f; /* 0x31ed6: vldr s27, [pc, #688] */
    s28 = 0x1.5f15400000000p+1f; /* 0x31eda: vldr s28, [pc, #688] */
    s29 = 0x1.be2a840000000p-1f; /* 0x31ede: vldr s29, [pc, #688] */
    s18 = 0x1.9ce5980000000p-9f; /* 0x31ee2: vldr s18, [pc, #688] */
    s23 = 0x1.2b19060000000p-7f; /* 0x31ee6: vldr s23, [pc, #688] */
    s25 = 0x1.209d3e0000000p-7f; /* 0x31eea: vldr s25, [pc, #688] */
    s26 = 0x1.72f6760000000p-9f; /* 0x31eee: vldr s26, [pc, #688] */
    s15 = 0x1.7b128c0000000p-1f; /* 0x31ef2: vldr s15, [pc, #688] */
    s6 = s6 + (s13 * s12); /* 0x31ef6: vmla.f32 s6, s13, s12 */
    s11 = s11 + (s19 * s12); /* 0x31efa: vmla.f32 s11, s19, s12 */
    s1 = s1 - (s5 * s16); /* 0x31efe: vmls.f32 s1, s5, s16 */
    s2 = s2 - (s5 * s17); /* 0x31f02: vmls.f32 s2, s5, s17 */
    s10 = s10 + (s0 * s3); /* 0x31f06: vmla.f32 s10, s0, s3 */
    s16 = (s0 * s27); /* 0x31f0a: vmul.f32 s16, s0, s27 */
    s17 = (s0 * s28); /* 0x31f0e: vmul.f32 s17, s0, s28 */
    s19 = (s0 * s29); /* 0x31f12: vmul.f32 s19, s0, s29 */
    s13 = 0x1.1c4dec0000000p+1f; /* 0x31f16: vldr s13, [pc, #656] */
    s27 = 0x1.a322840000000p-8f; /* 0x31f1a: vldr s27, [pc, #656] */
    s28 = 0x1.3935560000000p-6f; /* 0x31f1e: vldr s28, [pc, #656] */
    s29 = 0x1.3810d40000000p-6f; /* 0x31f22: vldr s29, [pc, #656] */
    s6 = s6 + (s9 * s4); /* 0x31f26: vmla.f32 s6, s9, s4 */
    s11 = s11 + (s7 * s4); /* 0x31f2a: vmla.f32 s11, s7, s4 */
    s20 = s20 - (s16 * s3); /* 0x31f2e: vmls.f32 s20, s16, s3 */
    s21 = s21 + (s17 * s3); /* 0x31f32: vmla.f32 s21, s17, s3 */
    s24 = s24 - (s19 * s3); /* 0x31f36: vmls.f32 s24, s19, s3 */
    s1 = s1 - (s12 * s18); /* 0x31f3a: vmls.f32 s1, s12, s18 */
    s2 = s2 - (s12 * s25); /* 0x31f3e: vmls.f32 s2, s12, s25 */
    s18 = 0x1.9e90640000000p-8f; /* 0x31f42: vldr s18, [pc, #628] */
    s16 = (s5 * s27); /* 0x31f46: vmul.f32 s16, s5, s27 */
    s17 = (s5 * s28); /* 0x31f4a: vmul.f32 s17, s5, s28 */
    s19 = (s5 * s29); /* 0x31f4e: vmul.f32 s19, s5, s29 */
    s25 = (s0 * s15); /* 0x31f52: vmul.f32 s25, s0, s15 */
    s7 = 0x1.9fbda00000000p-4f; /* 0x31f56: vldr s7, [pc, #612] */
    s9 = 0x1.37ce380000000p-2f; /* 0x31f5a: vldr s9, [pc, #612] */
    s15 = 0x1.d94ed00000000p-11f; /* 0x31f5e: vldr s15, [pc, #612] */
    s27 = 0x1.3e6a260000000p-9f; /* 0x31f62: vldr s27, [pc, #612] */
    s28 = 0x1.19d9340000000p-9f; /* 0x31f66: vldr s28, [pc, #612] */
    s6 = s6 + (s5 * s8); /* 0x31f6a: vmla.f32 s6, s5, s8 */
    s11 = s11 + (s5 * s14); /* 0x31f6e: vmla.f32 s11, s5, s14 */
    s10 = s10 + (s25 * s4); /* 0x31f72: vmla.f32 s10, s25, s4 */
    s24 = s24 - (s25 * s4); /* 0x31f76: vmls.f32 s24, s25, s4 */
    s1 = s1 + (s16 * s12); /* 0x31f7a: vmla.f32 s1, s16, s12 */
    s2 = s2 + (s19 * s12); /* 0x31f7e: vmla.f32 s2, s19, s12 */
    s14 = (s5 * s18); /* 0x31f82: vmul.f32 s14, s5, s18 */
    s8 = (s0 * s13); /* 0x31f86: vmul.f32 s8, s0, s13 */
    s13 = 0x1.470b020000000p-11f; /* 0x31f8a: vldr s13, [pc, #580] */
    s15 = (s3 * s15); /* 0x31f8e: vmul.f32 s15, s3, s15 */
    s16 = (s3 * s27); /* 0x31f92: vmul.f32 s16, s3, s27 */
    s18 = (s3 * s28); /* 0x31f96: vmul.f32 s18, s3, s28 */
    s19 = 0x1.66b55c0000000p-3f; /* 0x31f9a: vldr s19, [pc, #568] */
    s25 = 0x1.facee80000000p-2f; /* 0x31f9e: vldr s25, [pc, #568] */
    s27 = 0x1.db8dcc0000000p-2f; /* 0x31fa2: vldr s27, [pc, #568] */
    s28 = 0x1.2833240000000p-3f; /* 0x31fa6: vldr s28, [pc, #568] */
    s20 = s20 - (s8 * s4); /* 0x31faa: vmls.f32 s20, s8, s4 */
    s21 = s21 + (s8 * s4); /* 0x31fae: vmla.f32 s21, s8, s4 */
    s8 = (s3 * s13); /* 0x31fb2: vmul.f32 s8, s3, s13 */
    s6 = s6 + (s12 * s23); /* 0x31fb6: vmla.f32 s6, s12, s23 */
    s11 = s11 + (s12 * s26); /* 0x31fba: vmla.f32 s11, s12, s26 */
    s13 = (s0 * s19); /* 0x31fbe: vmul.f32 s13, s0, s19 */
    s10 = s10 + (s15 * s4); /* 0x31fc2: vmla.f32 s10, s15, s4 */
    s19 = (s0 * s25); /* 0x31fc6: vmul.f32 s19, s0, s25 */
    s7 = (s0 * s7); /* 0x31fca: vmul.f32 s7, s0, s7 */
    s9 = (s0 * s9); /* 0x31fce: vmul.f32 s9, s0, s9 */
    s23 = (s0 * s27); /* 0x31fd2: vmul.f32 s23, s0, s27 */
    s25 = (s0 * s28); /* 0x31fd6: vmul.f32 s25, s0, s28 */
    s27 = 0x1.07eae20000000p-1f; /* 0x31fda: vldr s27, [pc, #520] */
    s28 = 0x1.69f0f60000000p+0f; /* 0x31fde: vldr s28, [pc, #520] */
    s29 = 0x1.cbf70c0000000p-2f; /* 0x31fe2: vldr s29, [pc, #520] */
    s15 = 0x1.9344c40000000p-3f; /* 0x31fe6: vldr s15, [pc, #520] */
    s26 = 0x1.2e73900000000p-1f; /* 0x31fea: vldr s26, [pc, #520] */
    s6 = s6 - (s17 * s12); /* 0x31fee: vmls.f32 s6, s17, s12 */
    s11 = s11 - (s14 * s12); /* 0x31ff2: vmls.f32 s11, s14, s12 */
    s20 = s20 - (s16 * s4); /* 0x31ff6: vmls.f32 s20, s16, s4 */
    s21 = s21 + (s18 * s4); /* 0x31ffa: vmla.f32 s21, s18, s4 */
    s24 = s24 - (s8 * s4); /* 0x31ffe: vmls.f32 s24, s8, s4 */
    s17 = (s19 * s3); /* 0x32002: vmul.f32 s17, s19, s3 */
    s7 = (s7 * s5); /* 0x32006: vmul.f32 s7, s7, s5 */
    s9 = (s9 * s5); /* 0x3200a: vmul.f32 s9, s9, s5 */
    s8 = (s0 * s27); /* 0x3200e: vmul.f32 s8, s0, s27 */
    s14 = (s0 * s28); /* 0x32012: vmul.f32 s14, s0, s28 */
    s16 = (s0 * s29); /* 0x32016: vmul.f32 s16, s0, s29 */
    s13 = (s13 * s3); /* 0x3201a: vmul.f32 s13, s13, s3 */
    s18 = (s23 * s3); /* 0x3201e: vmul.f32 s18, s23, s3 */
    s19 = (s25 * s3); /* 0x32022: vmul.f32 s19, s25, s3 */
    s23 = 0x1.a56b8a0000000p-7f; /* 0x32026: vldr s23, [pc, #464] */
    s25 = 0x1.39c79c0000000p-5f; /* 0x3202a: vldr s25, [pc, #464] */
    s27 = 0x1.377e8c0000000p-5f; /* 0x3202e: vldr s27, [pc, #464] */
    s1 = s1 + (s7 * s12); /* 0x32032: vmla.f32 s1, s7, s12 */
    s2 = s2 + (s9 * s12); /* 0x32036: vmla.f32 s2, s9, s12 */
    s10 = s10 - (s8 * s5); /* 0x3203a: vmls.f32 s10, s8, s5 */
    s15 = (s0 * s15); /* 0x3203e: vmul.f32 s15, s0, s15 */
    s26 = (s0 * s26); /* 0x32042: vmul.f32 s26, s0, s26 */
    s28 = 0x1.9c475e0000000p-7f; /* 0x32046: vldr s28, [pc, #444] */
    s8 = (s5 * s23); /* 0x3204a: vmul.f32 s8, s5, s23 */
    s23 = (s5 * s25); /* 0x3204e: vmul.f32 s23, s5, s25 */
    s25 = (s5 * s27); /* 0x32052: vmul.f32 s25, s5, s27 */
    s27 = 0x1.71cd700000000p-4f; /* 0x32056: vldr s27, [pc, #432] */
    s29 = 0x1.053dc80000000p-2f; /* 0x3205a: vldr s29, [pc, #432] */
    s6 = s6 - (s9 * s12); /* 0x3205e: vmls.f32 s6, s9, s12 */
    s11 = s11 - (s7 * s12); /* 0x32062: vmls.f32 s11, s7, s12 */
    s20 = s20 - (s0 * s22); /* 0x32066: vmls.f32 s20, s0, s22 */
    s21 = s21 - (s14 * s5); /* 0x3206a: vmls.f32 s21, s14, s5 */
    s24 = s24 + (s16 * s5); /* 0x3206e: vmla.f32 s24, s16, s5 */
    s7 = (s5 * s28); /* 0x32072: vmul.f32 s7, s5, s28 */
    s9 = 0x1.ea43000000000p-3f; /* 0x32076: vldr s9, [pc, #408] */
    s14 = 0x1.315c4c0000000p-4f; /* 0x3207a: vldr s14, [pc, #408] */
    s16 = (s0 * s27); /* 0x3207e: vmul.f32 s16, s0, s27 */
    s29 = (s0 * s29); /* 0x32082: vmul.f32 s29, s0, s29 */
    s22 = 0x1.089f0a0000000p-6f; /* 0x32086: vldr s22, [pc, #400] */
    s27 = 0x1.7beb540000000p-5f; /* 0x3208a: vldr s27, [pc, #400] */
    s28 = 0x1.6ae80c0000000p-5f; /* 0x3208e: vldr s28, [pc, #400] */
    s1 = s1 + (s13 * s4); /* 0x32092: vmla.f32 s1, s13, s4 */
    s2 = s2 + (s18 * s4); /* 0x32096: vmla.f32 s2, s18, s4 */
    s13 = (s15 * s3); /* 0x3209a: vmul.f32 s13, s15, s3 */
    s3 = (s26 * s3); /* 0x3209e: vmul.f32 s3, s26, s3 */
    s9 = (s0 * s9); /* 0x320a2: vmul.f32 s9, s0, s9 */
    goto L32224; /* 0x320a6: b 0x32224 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x2224> */
L32224:
    s10 = s10 - (s8 * s4); /* 0x32224: vmls.f32 s10, s8, s4 */
    s11 = s11 - (s19 * s4); /* 0x32228: vmls.f32 s11, s19, s4 */
    s6 = s6 - (s17 * s4); /* 0x3222c: vmls.f32 s6, s17, s4 */
    s20 = s20 + (s23 * s4); /* 0x32230: vmla.f32 s20, s23, s4 */
    s0 = (s0 * s14); /* 0x32234: vmul.f32 s0, s0, s14 */
    s21 = s21 - (s25 * s4); /* 0x32238: vmls.f32 s21, s25, s4 */
    s24 = s24 + (s7 * s4); /* 0x3223c: vmla.f32 s24, s7, s4 */
    s1 = s1 - (s13 * s12); /* 0x32240: vmls.f32 s1, s13, s12 */
    s10 = s10 - (s5 * s22); /* 0x32244: vmls.f32 s10, s5, s22 */
    s11 = s11 + (s13 * s12); /* 0x32248: vmla.f32 s11, s13, s12 */
    s15 = (s16 * s5); /* 0x3224c: vmul.f32 s15, s16, s5 */
    s6 = s6 + (s3 * s12); /* 0x32250: vmla.f32 s6, s3, s12 */
    s16 = 0x1.cd310c0000000p-7f; /* 0x32254: vldr s16, [pc, #144] */
    s2 = s2 - (s3 * s12); /* 0x32258: vmls.f32 s2, s3, s12 */
    s0 = (s0 * s5); /* 0x3225c: vmul.f32 s0, s0, s5 */
    s20 = s20 + (s5 * s27); /* 0x32260: vmla.f32 s20, s5, s27 */
    s18 = (s29 * s5); /* 0x32264: vmul.f32 s18, s29, s5 */
    s8 = 0x1.90d0980000000p-13f; /* 0x32268: vldr s8, [pc, #128] */
    s9 = (s9 * s5); /* 0x3226c: vmul.f32 s9, s9, s5 */
    s21 = s21 - (s5 * s28); /* 0x32270: vmls.f32 s21, s5, s28 */
    s14 = 0x1.63eca80000000p-13f; /* 0x32274: vldr s14, [pc, #120] */
    s24 = s24 + (s5 * s16); /* 0x32278: vmla.f32 s24, s5, s16 */
    r0 = (uintptr_t)((uint8_t *)state + 280); /* 0x3227c: ldr r0, [pc, #0x84] */
    s1 = s1 - (s15 * s4); /* 0x3227e: vmls.f32 s1, s15, s4 */
    s3 = (s10 + s8); /* 0x32282: vadd.f32 s3, s10, s8 */
    s11 = s11 + (s0 * s4); /* 0x32286: vmla.f32 s11, s0, s4 */
    s6 = s6 + (s18 * s4); /* 0x3228a: vmla.f32 s6, s18, s4 */
    s2 = s2 - (s9 * s4); /* 0x3228e: vmls.f32 s2, s9, s4 */
    s0 = (s20 - s14); /* 0x32292: vsub.f32 s0, s20, s14 */
    s7 = 0x1.bfcfba0000000p-7f; /* 0x32296: vldr s7, [pc, #92] */
    *(float *)(r0 + (0)) = s3; /* 0x3229a: vstr s3, [r0] */
    s17 = 0x1.32f6980000000p-5f; /* 0x3229e: vldr s17, [pc, #88] */
    s4 = (s21 - s8); /* 0x322a2: vsub.f32 s4, s21, s8 */
    s19 = 0x1.17e49e0000000p-5f; /* 0x322a6: vldr s19, [pc, #84] */
    s5 = (s24 + s14); /* 0x322aa: vadd.f32 s5, s24, s14 */
    *(float *)(r0 + (4)) = s0; /* 0x322ae: vstr s0, [r0, #4] */
    s22 = 0x1.5378a20000000p-7f; /* 0x322b2: vldr s22, [pc, #76] */
    s1 = (s1 + s7); /* 0x322b6: vadd.f32 s1, s1, s7 */
    *(float *)(r0 + (8)) = s4; /* 0x322ba: vstr s4, [r0, #8] */
    s0 = (s6 - s17); /* 0x322be: vsub.f32 s0, s6, s17 */
    r1 = r0 + (0x10); /* 0x322c2: add.w r1, r0, #0x10 */
    s2 = (s2 + s19); /* 0x322c6: vadd.f32 s2, s2, s19 */
    *(float *)(r0 + (12)) = s5; /* 0x322ca: vstr s5, [r0, #12] */
    s3 = (s11 - s22); /* 0x322ce: vsub.f32 s3, s11, s22 */
    *(float *)(r1 + (0)) = s1; /* 0x322d2: vstr s1, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x322d6: vstr s0, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x322da: vstr s2, [r1, #8] */
    *(float *)(r1 + (12)) = s3; /* 0x322de: vstr s3, [r1, #12] */
    return; /* 0x322e6: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    uintptr_t r0 = (uintptr_t)knob, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30f2e: ldr r1, [pc, #0x398] */
    r12 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x30f30: ldr.w r12, [pc, #0x39c] */
    r2 = *(uint16_t *)(r0 + (0)); /* 0x30f38: ldrh r2, [r0] */
    r3 = r1 + ((r2 << 2)); /* 0x30f3a: add.w r3, r1, r2, lsl #2 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x30f3e: ldr r2, [pc, #0x38c] */
    s16 = *(float *)(r3 + (0)); /* 0x30f40: vldr s16, [r3] */
    *(float *)(r2 + (12)) = s16; /* 0x30f44: vstr s16, [r2, #12] */
    r3 = *(uint16_t *)(r0 + (2)); /* 0x30f48: ldrh r3, [r0, #0x2] */
    r3 = r12 + ((r3 << 2)); /* 0x30f4a: add.w r3, r12, r3, lsl #2 */
    r12 = (uintptr_t)((const uint8_t *)stock_constants + 2048); /* 0x30f4e: ldr.w r12, [pc, #0x384] */
    s0 = *(float *)(r3 + (0)); /* 0x30f52: vldr s0, [r3] */
    *(float *)(r2 + (20)) = s0; /* 0x30f56: vstr s0, [r2, #20] */
    r3 = *(uint16_t *)(r0 + (4)); /* 0x30f5a: ldrh r3, [r0, #0x4] */
    s1 = *(float *)(r12 + (0)); /* 0x30f5c: vldr s1, [r12] */
    s0 = from_bits(r3); /* 0x30f60: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30f64: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30f68: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (28)) = s0; /* 0x30f6c: vstr s0, [r2, #28] */
    r3 = *(uint16_t *)(r0 + (6)); /* 0x30f70: ldrh r3, [r0, #0x6] */
    r3 = r1 + ((r3 << 2)); /* 0x30f72: add.w r3, r1, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x30f76: vldr s0, [r3] */
    *(float *)(r2 + (36)) = s0; /* 0x30f7a: vstr s0, [r2, #36] */
    r3 = *(uint16_t *)(r0 + (8)); /* 0x30f7e: ldrh r3, [r0, #0x8] */
    r1 = r1 + ((r3 << 2)); /* 0x30f80: add.w r1, r1, r3, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30f84: vldr s0, [r1] */
    r1 = r12; /* 0x30f88: mov r1, r12 */
    *(float *)(r2 + (44)) = s0; /* 0x30f8a: vstr s0, [r2, #44] */
    r0 = *(uint16_t *)(r0 + (10)); /* 0x30f8e: ldrh r0, [r0, #0xa] */
    s1 = *(float *)(r1 + (0)); /* 0x30f90: vldr s1, [r1] */
    s0 = from_bits(r0); /* 0x30f94: vmov s0, r0 */
    r1 = 0x0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x30f98: movs r1, #0x0 */
    s0 = (float)to_bits(s0); /* 0x30f9a: vcvt.f32.u32 s0, s0 */
    s2 = 0x0.0p+0f; /* 0x30f9e: vldr s2, [pc, #824] */
    s3 = 0x0.0p+0f; /* 0x30fa2: vldr s3, [pc, #820] */
    r0 = (uintptr_t)((uint8_t *)state + 112); /* 0x30fa6: ldr r0, [pc, #0x334] */
    s0 = (s0 * s1); /* 0x30fa8: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (52)) = s0; /* 0x30fac: vstr s0, [r2, #52] */
    *(float *)(r2 + (0)) = s2; /* 0x30fb0: vstr s2, [r2] */
    *(float *)(r2 + (4)) = s3; /* 0x30fb4: vstr s3, [r2, #4] */
    *(ScalarWord *)(r0 + (12)) = r1; /* 0x30fb8: str r1, [r0, #0xc] */
    *(ScalarWord *)(r0 + (16)) = r1; /* 0x30fba: str r1, [r0, #0x10] */
    *(ScalarWord *)(r0 + (20)) = r1; /* 0x30fbc: str r1, [r0, #0x14] */
    *(ScalarWord *)(r0 + (24)) = r1; /* 0x30fbe: str r1, [r0, #0x18] */
    *(ScalarWord *)(r0 + (28)) = r1; /* 0x30fc0: str r1, [r0, #0x1c] */
    *(ScalarWord *)(r0 + (32)) = r1; /* 0x30fc2: str r1, [r0, #0x20] */
    *(ScalarWord *)(r0 + (48)) = r1; /* 0x30fc4: str r1, [r0, #0x30] */
    *(ScalarWord *)(r0 + (52)) = r1; /* 0x30fc6: str r1, [r0, #0x34] */
    *(ScalarWord *)(r0 + (56)) = r1; /* 0x30fc8: str r1, [r0, #0x38] */
    *(ScalarWord *)(r0 + (60)) = r1; /* 0x30fca: str r1, [r0, #0x3c] */
    *(ScalarWord *)(r0 + (64)) = r1; /* 0x30fcc: str r1, [r0, #0x40] */
    *(ScalarWord *)(r0 + (68)) = r1; /* 0x30fce: str r1, [r0, #0x44] */
    *(ScalarWord *)(r0 + (96)) = r1; /* 0x30fd0: str r1, [r0, #0x60] */
    *(ScalarWord *)(r0 + (100)) = r1; /* 0x30fd2: str r1, [r0, #0x64] */
    *(ScalarWord *)(r0 + (104)) = r1; /* 0x30fd4: str r1, [r0, #0x68] */
    *(ScalarWord *)(r0 + (108)) = r1; /* 0x30fd6: str r1, [r0, #0x6c] */
    *(ScalarWord *)(r0 + (112)) = r1; /* 0x30fd8: str r1, [r0, #0x70] */
    *(ScalarWord *)(r0 + (116)) = r1; /* 0x30fda: str r1, [r0, #0x74] */
    *(ScalarWord *)(r0 + (144)) = r1; /* 0x30fdc: str.w r1, [r0, #0x90] */
    *(ScalarWord *)(r0 + (148)) = r1; /* 0x30fe0: str.w r1, [r0, #0x94] */
    *(ScalarWord *)(r0 + (152)) = r1; /* 0x30fe4: str.w r1, [r0, #0x98] */
    *(ScalarWord *)(r0 + (156)) = r1; /* 0x30fe8: str.w r1, [r0, #0x9c] */
    *(ScalarWord *)(r0 + (160)) = r1; /* 0x30fec: str.w r1, [r0, #0xa0] */
    *(ScalarWord *)(r0 + (164)) = r1; /* 0x30ff0: str.w r1, [r0, #0xa4] */
    *(ScalarWord *)(r0 + (200)) = r1; /* 0x30ff4: str.w r1, [r0, #0xc8] */
    *(ScalarWord *)(r0 + (204)) = r1; /* 0x30ff8: str.w r1, [r0, #0xcc] */
    *(ScalarWord *)(r0 + (208)) = r1; /* 0x30ffc: str.w r1, [r0, #0xd0] */
    *(ScalarWord *)(r0 + (212)) = r1; /* 0x31000: str.w r1, [r0, #0xd4] */
    *(ScalarWord *)(r0 + (216)) = r1; /* 0x31004: str.w r1, [r0, #0xd8] */
    *(ScalarWord *)(r0 + (220)) = r1; /* 0x31008: str.w r1, [r0, #0xdc] */
    *(ScalarWord *)(r0 + (224)) = r1; /* 0x3100c: str.w r1, [r0, #0xe0] */
    *(ScalarWord *)(r0 + (228)) = r1; /* 0x31010: str.w r1, [r0, #0xe4] */
    *(ScalarWord *)(r0 + (244)) = r1; /* 0x31014: str.w r1, [r0, #0xf4] */
    *(ScalarWord *)(r0 + (248)) = r1; /* 0x31018: str.w r1, [r0, #0xf8] */
    *(ScalarWord *)(r0 + (252)) = r1; /* 0x3101c: str.w r1, [r0, #0xfc] */
    *(ScalarWord *)(r0 + (256)) = r1; /* 0x31020: str.w r1, [r0, #0x100] */
    *(ScalarWord *)(r0 + (260)) = r1; /* 0x31024: str.w r1, [r0, #0x104] */
    *(ScalarWord *)(r0 + (264)) = r1; /* 0x31028: str.w r1, [r0, #0x108] */
    *(ScalarWord *)(r0 + (280)) = r1; /* 0x3102c: str.w r1, [r0, #0x118] */
    *(ScalarWord *)(r0 + (284)) = r1; /* 0x31030: str.w r1, [r0, #0x11c] */
    *(ScalarWord *)(r0 + (288)) = r1; /* 0x31034: str.w r1, [r0, #0x120] */
    *(ScalarWord *)(r0 + (292)) = r1; /* 0x31038: str.w r1, [r0, #0x124] */
    *(ScalarWord *)(r0 + (296)) = r1; /* 0x3103c: str.w r1, [r0, #0x128] */
    *(ScalarWord *)(r0 + (300)) = r1; /* 0x31040: str.w r1, [r0, #0x12c] */
    *(ScalarWord *)(r0 + (316)) = r1; /* 0x31044: str.w r1, [r0, #0x13c] */
    *(ScalarWord *)(r0 + (320)) = r1; /* 0x31048: str.w r1, [r0, #0x140] */
    *(ScalarWord *)(r0 + (324)) = r1; /* 0x3104c: str.w r1, [r0, #0x144] */
    *(ScalarWord *)(r0 + (328)) = r1; /* 0x31050: str.w r1, [r0, #0x148] */
    *(ScalarWord *)(r0 + (332)) = r1; /* 0x31054: str.w r1, [r0, #0x14c] */
    *(ScalarWord *)(r0 + (336)) = r1; /* 0x31058: str.w r1, [r0, #0x150] */
    *(ScalarWord *)(r0 + (352)) = r1; /* 0x3105c: str.w r1, [r0, #0x160] */
    *(ScalarWord *)(r0 + (356)) = r1; /* 0x31060: str.w r1, [r0, #0x164] */
    *(ScalarWord *)(r0 + (360)) = r1; /* 0x31064: str.w r1, [r0, #0x168] */
    *(ScalarWord *)(r0 + (364)) = r1; /* 0x31068: str.w r1, [r0, #0x16c] */
    *(ScalarWord *)(r0 + (368)) = r1; /* 0x3106c: str.w r1, [r0, #0x170] */
    *(ScalarWord *)(r0 + (372)) = r1; /* 0x31070: str.w r1, [r0, #0x174] */
    *(ScalarWord *)(r0 + (388)) = r1; /* 0x31074: str.w r1, [r0, #0x184] */
    *(ScalarWord *)(r0 + (392)) = r1; /* 0x31078: str.w r1, [r0, #0x188] */
    *(ScalarWord *)(r0 + (396)) = r1; /* 0x3107c: str.w r1, [r0, #0x18c] */
    *(ScalarWord *)(r0 + (400)) = r1; /* 0x31080: str.w r1, [r0, #0x190] */
    *(ScalarWord *)(r0 + (404)) = r1; /* 0x31084: str.w r1, [r0, #0x194] */
    *(ScalarWord *)(r0 + (408)) = r1; /* 0x31088: str.w r1, [r0, #0x198] */
    r1 = 0xa0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x3108c: movs r1, #0xa0 */
    r0 = r0 + (0x19c); /* 0x3108e: add.w r0, r0, #0x19c */
    memset((void *)r0, 0, r1); /* 0x31092: bl 0x3012c <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x12c> */
    s0 = 0x1.a8b1ca0000000p+3f; /* 0x31096: vldr s0, [pc, #584] */
    s1 = -0x1.9b7fee0000000p+4f; /* 0x3109a: vldr s1, [pc, #584] */
    s2 = 0x1.8e5cdc0000000p+3f; /* 0x3109e: vldr s2, [pc, #584] */
    s3 = -0x1.e7bb5e0000000p+0f; /* 0x310a2: vldr s3, [pc, #584] */
    s4 = 0x1.d13f140000000p-1f; /* 0x310a6: vldr s4, [pc, #584] */
    s5 = 0x1.9b7fee0000000p+4f; /* 0x310aa: vldr s5, [pc, #584] */
    r0 = (uintptr_t)((uint8_t *)state + 148); /* 0x310ae: ldr r0, [pc, #0x248] */
    s6 = 0x1.1085da0000000p+4f; /* 0x310b0: vldr s6, [pc, #584] */
    s7 = 0x1.123cb60000000p+2f; /* 0x310b4: vldr s7, [pc, #584] */
    s8 = -0x1.658ef20000000p-1f; /* 0x310b8: vldr s8, [pc, #584] */
    s9 = 0x1.7ecdd00000000p-5f; /* 0x310bc: vldr s9, [pc, #584] */
    r1 = r0 - (0x24); /* 0x310c0: sub.w r1, r0, #0x24 */
    *(float *)(r1 + (0)) = s0; /* 0x310c4: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x310c8: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x310cc: vstr s2, [r1, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 56); /* 0x310d0: ldr r1, [pc, #0x238] */
    *(float *)(r1 + (0)) = s3; /* 0x310d2: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s4; /* 0x310d6: vstr s4, [r1, #4] */
    *(float *)(r0 + (0)) = s5; /* 0x310da: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x310de: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x310e2: vstr s7, [r0, #8] */
    r0 = r1 + (0x8); /* 0x310e6: add.w r0, r1, #0x8 */
    *(float *)(r0 + (0)) = s8; /* 0x310ea: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x310ee: vstr s9, [r0, #4] */
    s2 = 0x1.f3d0320000000p-1f; /* 0x310f2: vldr s2, [pc, #540] */
    s3 = -0x1.ee35c60000000p+0f; /* 0x310f6: vldr s3, [pc, #540] */
    s1 = 0x1.e89b520000000p-1f; /* 0x310fa: vldr s1, [pc, #540] */
    s5 = -0x1.ee12c60000000p+0f; /* 0x310fe: vldr s5, [pc, #540] */
    s4 = 0x1.dcb1780000000p-1f; /* 0x31102: vldr s4, [pc, #540] */
    s0 = (s16 * s16); /* 0x31106: vmul.f32 s0, s16, s16 */
    s14 = 0x1.f78c800000000p-1f; /* 0x3110a: vldr s14, [pc, #536] */
    s12 = 0x1.ee35c60000000p+0f; /* 0x3110e: vldr s12, [pc, #536] */
    s8 = 0x1.e4df080000000p-1f; /* 0x31112: vldr s8, [pc, #536] */
    s9 = 0x1.f7e0220000000p-1f; /* 0x31116: vldr s9, [pc, #536] */
    s7 = 0x1.ee2a1c0000000p+0f; /* 0x3111a: vldr s7, [pc, #536] */
    s6 = 0x1.e4a2b40000000p-1f; /* 0x3111e: vldr s6, [pc, #536] */
    s2 = (s0 * s2); /* 0x31122: vmul.f32 s2, s0, s2 */
    s3 = (s0 * s3); /* 0x31126: vmul.f32 s3, s0, s3 */
    s1 = (s0 * s1); /* 0x3112a: vmul.f32 s1, s0, s1 */
    s5 = (s0 * s5); /* 0x3112e: vmul.f32 s5, s0, s5 */
    s4 = (s0 * s4); /* 0x31132: vmul.f32 s4, s0, s4 */
    s10 = 0x1.8060a40000000p-6f; /* 0x31136: vldr s10, [pc, #516] */
    s11 = 0x1.f16d2a0000000p-11f; /* 0x3113a: vldr s11, [pc, #516] */
    s13 = 0x1.70d5400000000p-6f; /* 0x3113e: vldr s13, [pc, #516] */
    s0 = s0 - (s16 * s9); /* 0x31142: vmls.f32 s0, s16, s9 */
    s2 = s2 - (s16 * s14); /* 0x31146: vmls.f32 s2, s16, s14 */
    s5 = s5 + (s16 * s7); /* 0x3114a: vmla.f32 s5, s16, s7 */
    s3 = s3 + (s16 * s12); /* 0x3114e: vmla.f32 s3, s16, s12 */
    s4 = s4 - (s16 * s6); /* 0x31152: vmls.f32 s4, s16, s6 */
    r0 = (uintptr_t)((uint8_t *)state + 184); /* 0x31156: ldr r0, [pc, #0x1f0] */
    s1 = s1 - (s16 * s8); /* 0x31158: vmls.f32 s1, s16, s8 */
    s0 = (s0 - s10); /* 0x3115c: vsub.f32 s0, s0, s10 */
    *(float *)(r0 + (0)) = s2; /* 0x31160: vstr s2, [r0] */
    s5 = (s5 - s11); /* 0x31164: vsub.f32 s5, s5, s11 */
    *(float *)(r0 + (4)) = s3; /* 0x31168: vstr s3, [r0, #4] */
    r1 = r0 + (0xc); /* 0x3116c: add.w r1, r0, #0xc */
    s4 = (s4 + s13); /* 0x31170: vadd.f32 s4, s4, s13 */
    *(float *)(r0 + (8)) = s1; /* 0x31174: vstr s1, [r0, #8] */
    *(float *)(r1 + (0)) = s0; /* 0x31178: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x3117c: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s4; /* 0x31180: vstr s4, [r1, #8] */
    s17 = 0x1.7b53e60000000p-3f; /* 0x31184: vldr s17, [pc, #452] */
    s0 = s17; /* 0x31188: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, false); /* 0x3118c: bl 0x30a7c <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0xa7c> */
    s1 = 0x1.69fbe80000000p+0f; /* 0x31190: vldr s1, [pc, #444] */
    s16 = (s0 / s1); /* 0x31194: vdiv.f32 s16, s0, s1 */
    s0 = s17; /* 0x31198: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x3119c: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x2c8> */
    s2 = 1.000000e+00f; /* 0x311a0: vmov.f32 s2, #1.000000e+00 */
    s1 = 5.000000e-01f; /* 0x311a4: vmov.f32 s1, #5.000000e-01 */
    s0 = (s2 - s0); /* 0x311a8: vsub.f32 s0, s2, s0 */
    r4 = (uintptr_t)((uint8_t *)state + 232); /* 0x311ac: ldr r4, [pc, #0x1a4] */
    s0 = (s0 * s1); /* 0x311ae: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (0)) = s0; /* 0x311b2: vstr s0, [r4] */
    s0 = s17; /* 0x311b6: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x311ba: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x2c8> */
    s1 = 1.000000e+00f; /* 0x311be: vmov.f32 s1, #1.000000e+00 */
    r5 = r4 + (0xc); /* 0x311c2: add.w r5, r4, #0xc */
    s0 = (s1 - s0); /* 0x311c6: vsub.f32 s0, s1, s0 */
    s1 = 1.000000e+00f; /* 0x311ca: vmov.f32 s1, #1.000000e+00 */
    *(float *)(r4 + (4)) = s0; /* 0x311ce: vstr s0, [r4, #4] */
    s0 = *(float *)(r4 + (0)); /* 0x311d2: vldr s0, [r4] */
    s1 = (s16 + s1); /* 0x311d6: vadd.f32 s1, s16, s1 */
    *(float *)(r4 + (8)) = s0; /* 0x311da: vstr s0, [r4, #8] */
    s0 = s17; /* 0x311de: vmov.f32 s0, s17 */
    *(float *)(r5 + (0)) = s1; /* 0x311e2: vstr s1, [r5] */
    s0 = stock_lfo(s0, true); /* 0x311e6: bl 0x302c8 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x2c8> */
    s2 = -2.000000e+00f; /* 0x311ea: vmov.f32 s2, #-2.000000e+00 */
    s1 = 1.000000e+00f; /* 0x311ee: vmov.f32 s1, #1.000000e+00 */
    s0 = (s0 * s2); /* 0x311f2: vmul.f32 s0, s0, s2 */
    s1 = (s1 - s16); /* 0x311f6: vsub.f32 s1, s1, s16 */
    *(float *)(r5 + (4)) = s0; /* 0x311fa: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x311fe: vstr s1, [r5, #8] */
    update_tone(); /* 0x31202: bl 0x31cac <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x1cac> */
    update_presence(); /* 0x31206: bl 0x32308 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x2308> */
    s0 = 0x1.50559e0000000p+0f; /* 0x3120a: vldr s0, [pc, #332] */
    s1 = 0x1.600c300000000p-1f; /* 0x3120e: vldr s1, [pc, #332] */
    r0 = r4 + (0x94); /* 0x31212: add.w r0, r4, #0x94 */
    s2 = -0x1.50559e0000000p+0f; /* 0x31216: vldr s2, [pc, #328] */
    s3 = 0x1.418a4e0000000p-1f; /* 0x3121a: vldr s3, [pc, #328] */
    s4 = -0x1.f1576e0000000p+0f; /* 0x3121e: vldr s4, [pc, #328] */
    s5 = 0x1.e37a6a0000000p-1f; /* 0x31222: vldr s5, [pc, #328] */
    r1 = r0 + (0x24); /* 0x31226: add.w r1, r0, #0x24 */
    s6 = 0x1.81dba20000000p-3f; /* 0x3122a: vldr s6, [pc, #324] */
    s7 = 0x1.972dd60000000p-2f; /* 0x3122e: vldr s7, [pc, #324] */
    s8 = 0x1.c7413c0000000p-2f; /* 0x31232: vldr s8, [pc, #324] */
    s9 = 0x1.e8816c0000000p-2f; /* 0x31236: vldr s9, [pc, #324] */
    r2 = r0 + (0x48); /* 0x3123a: add.w r2, r0, #0x48 */
    s10 = -0x1.22ee780000000p-4f; /* 0x3123e: vldr s10, [pc, #320] */
    s11 = 0x1.08a9800000000p+0f; /* 0x31242: vldr s11, [pc, #320] */
    s12 = -0x1.640d900000000p-4f; /* 0x31246: vldr s12, [pc, #320] */
    r12 = (uintptr_t)((uint8_t *)state + 96); /* 0x3124a: ldr.w r12, [pc, #0x140] */
    s13 = 0x1.9ddf340000000p-1f; /* 0x3124e: vldr s13, [pc, #320] */
    s14 = 0x1.cd2c1e0000000p-1f; /* 0x31252: vldr s14, [pc, #320] */
    r3 = r0 + (0x6c); /* 0x31256: add.w r3, r0, #0x6c */
    s15 = 0x1.461c7e0000000p-1f; /* 0x3125a: vldr s15, [pc, #316] */
    s16 = 0x1.66d8920000000p+0f; /* 0x3125e: vldr s16, [pc, #316] */
    r4 = r12 + (0x8); /* 0x31262: add.w r4, r12, #0x8 */
    s17 = 0x1.668b160000000p-1f; /* 0x31266: vldr s17, [pc, #312] */
    *(float *)(r0 + (0)) = s1; /* 0x3126a: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s2; /* 0x3126e: vstr s2, [r0, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x31272: vstr s3, [r0, #8] */
    r0 = r4 - (0x18); /* 0x31276: sub.w r0, r4, #0x18 */
    *(float *)(r0 + (0)) = s4; /* 0x3127a: vstr s4, [r0] */
    *(float *)(r0 + (4)) = s5; /* 0x3127e: vstr s5, [r0, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x31282: vstr s0, [r1] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x31286: adds r0, #0x8 */
    *(float *)(r1 + (4)) = s6; /* 0x31288: vstr s6, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x3128c: vstr s7, [r1, #8] */
    *(float *)(r0 + (0)) = s8; /* 0x31290: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x31294: vstr s9, [r0, #4] */
    *(float *)(r2 + (0)) = s0; /* 0x31298: vstr s0, [r2] */
    *(float *)(r2 + (4)) = s10; /* 0x3129c: vstr s10, [r2, #4] */
    *(float *)(r2 + (8)) = s11; /* 0x312a0: vstr s11, [r2, #8] */
    *(float *)(r12 + (0)) = s12; /* 0x312a4: vstr s12, [r12] */
    *(float *)(r12 + (4)) = s13; /* 0x312a8: vstr s13, [r12, #4] */
    *(float *)(r3 + (0)) = s14; /* 0x312ac: vstr s14, [r3] */
    *(float *)(r3 + (4)) = s0; /* 0x312b0: vstr s0, [r3, #4] */
    *(float *)(r3 + (8)) = s15; /* 0x312b4: vstr s15, [r3, #8] */
    *(float *)(r4 + (0)) = s16; /* 0x312b8: vstr s16, [r4] */
    *(float *)(r4 + (4)) = s17; /* 0x312bc: vstr s17, [r4, #4] */
    return; /* 0x312c4: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    uintptr_t lr = 0, r0 = (uintptr_t)data, r1 = count, r10 = 0, r11 = 0, r12 = 0, r2 = (uintptr_t)knob, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    _Alignas(8) float scratch[9];
    sp = (uintptr_t)scratch;
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x313a8: subs r7, r1, #0x0 */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x313aa: ldr r1, [pc, #0x3fc] */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x313b2: ldrh r0, [r2] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 2048); /* 0x313b4: ldr r3, [pc, #0x3f4] */
    s16 = 0x0.0p+0f; /* 0x313b6: vldr s16, [pc, #1016] */
    r12 = r1 + ((r0 << 2)); /* 0x313ba: add.w r12, r1, r0, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x313be: ldr r0, [pc, #0x3f4] */
    r8 = (uintptr_t)on; /* 0x313c0: ldr.w r8, [sp, #0x98] */
    r5 = 0x0; /* 0x313c4: mov.w r5, #0x0 */
    s0 = *(float *)(r12 + (0)); /* 0x313c8: vldr s0, [r12] */
    *(float *)(r0 + (8)) = s0; /* 0x313cc: vstr s0, [r0, #8] */
    r12 = *(uint16_t *)(r2 + (2)); /* 0x313d0: ldrh.w r12, [r2, #0x2] */
    r4 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x313d4: ldr r4, [pc, #0x3e0] */
    r12 = r4 + ((r12 << 2)); /* 0x313d6: add.w r12, r4, r12, lsl #2 */
    s0 = *(float *)(r12 + (0)); /* 0x313da: vldr s0, [r12] */
    *(float *)(r0 + (16)) = s0; /* 0x313de: vstr s0, [r0, #16] */
    r12 = *(uint16_t *)(r2 + (4)); /* 0x313e2: ldrh.w r12, [r2, #0x4] */
    s1 = *(float *)(r3 + (0)); /* 0x313e6: vldr s1, [r3] */
    s0 = from_bits(r12); /* 0x313ea: vmov s0, r12 */
    s0 = (float)to_bits(s0); /* 0x313ee: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x313f2: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (24)) = s0; /* 0x313f6: vstr s0, [r0, #24] */
    r12 = *(uint16_t *)(r2 + (6)); /* 0x313fa: ldrh.w r12, [r2, #0x6] */
    r12 = r1 + ((r12 << 2)); /* 0x313fe: add.w r12, r1, r12, lsl #2 */
    s0 = *(float *)(r12 + (0)); /* 0x31402: vldr s0, [r12] */
    *(float *)(r0 + (32)) = s0; /* 0x31406: vstr s0, [r0, #32] */
    r12 = *(uint16_t *)(r2 + (8)); /* 0x3140a: ldrh.w r12, [r2, #0x8] */
    r1 = r1 + ((r12 << 2)); /* 0x3140e: add.w r1, r1, r12, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x31412: vldr s0, [r1] */
    *(float *)(r0 + (40)) = s0; /* 0x31416: vstr s0, [r0, #40] */
    r1 = *(uint16_t *)(r2 + (10)); /* 0x3141a: ldrh r1, [r2, #0xa] */
    s0 = from_bits(r1); /* 0x3141c: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x31420: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31424: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (48)) = s0; /* 0x31428: vstr s0, [r0, #48] */
    if (z || n != v) { return; } /* 0x31436: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s17 = 0x1.a36e2e0000000p-14f; /* 0x3143a: vldr s17, [pc, #896] */
    s19 = 0x1.f3d0320000000p-1f; /* 0x3143e: vldr s19, [pc, #896] */
    s20 = 0x1.f78c800000000p-1f; /* 0x31442: vldr s20, [pc, #896] */
    s21 = -0x1.ee35c60000000p+0f; /* 0x31446: vldr s21, [pc, #896] */
    s22 = 0x1.ee35c60000000p+0f; /* 0x3144a: vldr s22, [pc, #896] */
    s23 = 0x1.e89b520000000p-1f; /* 0x3144e: vldr s23, [pc, #896] */
    s24 = 0x1.e4df080000000p-1f; /* 0x31452: vldr s24, [pc, #896] */
    s25 = 0x1.f7e0220000000p-1f; /* 0x31456: vldr s25, [pc, #896] */
    s26 = 0x1.8060a40000000p-6f; /* 0x3145a: vldr s26, [pc, #896] */
    s29 = -0x1.ee12c60000000p+0f; /* 0x3145e: vldr s29, [pc, #896] */
    s27 = 0x1.ee2a1c0000000p+0f; /* 0x31462: vldr s27, [pc, #896] */
    s28 = 0x1.f16d2a0000000p-11f; /* 0x31466: vldr s28, [pc, #896] */
    r4 = (uintptr_t)((uint8_t *)state + 184); /* 0x3146a: ldr r4, [pc, #0x380] */
L3146c:
    r9 = (uintptr_t)((uint8_t *)state + 0); /* 0x3146c: ldr.w r9, [pc, #0x344] */
    s0 = *(float *)(r9 + (12)); /* 0x31470: vldr s0, [r9, #12] */
    s5 = *(float *)(r9 + (8)); /* 0x31474: vldr s5, [r9, #8] */
    fn = s0 < s5; fz = s0 == s5; fv = (s0 != s0) || (s5 != s5); fc = s0 >= s5 || fv; /* 0x31478: vcmp.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3147c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L314aa; } /* 0x31480: beq 0x314aa <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x14aa> */
    fn = s5 < s0; fz = s5 == s0; fv = (s5 != s5) || (s0 != s0); fc = s5 >= s0 || fv; /* 0x31482: vcmpe.f32 s5, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31486: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3149c; } /* 0x3148a: ble 0x3149c <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x149c> */
    s0 = (s0 + s17); /* 0x3148c: vadd.f32 s0, s0, s17 */
    fn = s0 < s5; fz = s0 == s5; fv = (s0 != s0) || (s5 != s5); fc = s0 >= s5 || fv; /* 0x31490: vcmpe.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31494: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314ae; } /* 0x31498: ble 0x314ae <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x14ae> */
    goto L314aa; /* 0x3149a: b 0x314aa <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x14aa> */
L3149c:
    s0 = (s0 - s17); /* 0x3149c: vsub.f32 s0, s0, s17 */
    fn = s0 < s5; fz = s0 == s5; fv = (s0 != s0) || (s5 != s5); fc = s0 >= s5 || fv; /* 0x314a0: vcmpe.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314a4: vmrs APSR_nzcv, fpscr */
    if (c) { goto L314ae; } /* 0x314a8: bhs 0x314ae <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x14ae> */
L314aa:
    s0 = s5; /* 0x314aa: vmov.f32 s0, s5 */
L314ae:
    *(float *)(r9 + (12)) = s0; /* 0x314ae: vstr s0, [r9, #12] */
    s1 = *(float *)(r9 + (28)); /* 0x314b2: vldr s1, [r9, #28] */
    s2 = *(float *)(r9 + (24)); /* 0x314b6: vldr s2, [r9, #24] */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x314ba: vcmp.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314be: vmrs APSR_nzcv, fpscr */
    if (z) { goto L314ec; } /* 0x314c2: beq 0x314ec <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x14ec> */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x314c4: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314c8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314de; } /* 0x314cc: ble 0x314de <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x14de> */
    s1 = (s1 + s17); /* 0x314ce: vadd.f32 s1, s1, s17 */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x314d2: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314d6: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314f0; } /* 0x314da: ble 0x314f0 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x14f0> */
    goto L314ec; /* 0x314dc: b 0x314ec <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x14ec> */
L314de:
    s1 = (s1 - s17); /* 0x314de: vsub.f32 s1, s1, s17 */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x314e2: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314e6: vmrs APSR_nzcv, fpscr */
    if (c) { goto L314f0; } /* 0x314ea: bhs 0x314f0 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x14f0> */
L314ec:
    s1 = s2; /* 0x314ec: vmov.f32 s1, s2 */
L314f0:
    *(float *)(r9 + (28)) = s1; /* 0x314f0: vstr s1, [r9, #28] */
    s2 = *(float *)(r9 + (44)); /* 0x314f4: vldr s2, [r9, #44] */
    s1 = *(float *)(r9 + (40)); /* 0x314f8: vldr s1, [r9, #40] */
    fn = s2 < s1; fz = s2 == s1; fv = (s2 != s2) || (s1 != s1); fc = s2 >= s1 || fv; /* 0x314fc: vcmp.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31500: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3152e; } /* 0x31504: beq 0x3152e <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x152e> */
    fn = s1 < s2; fz = s1 == s2; fv = (s1 != s1) || (s2 != s2); fc = s1 >= s2 || fv; /* 0x31506: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3150a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31520; } /* 0x3150e: ble 0x31520 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x1520> */
    s3 = (s2 + s17); /* 0x31510: vadd.f32 s3, s2, s17 */
    fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; /* 0x31514: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31518: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31532; } /* 0x3151c: ble 0x31532 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x1532> */
    goto L3152e; /* 0x3151e: b 0x3152e <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x152e> */
L31520:
    s3 = (s2 - s17); /* 0x31520: vsub.f32 s3, s2, s17 */
    fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; /* 0x31524: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31528: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31532; } /* 0x3152c: bhs 0x31532 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x1532> */
L3152e:
    s3 = s1; /* 0x3152e: vmov.f32 s3, s1 */
L31532:
    *(float *)(r9 + (44)) = s3; /* 0x31532: vstr s3, [r9, #44] */
    s4 = *(float *)(r9 + (52)); /* 0x31536: vldr s4, [r9, #52] */
    s2 = *(float *)(r9 + (48)); /* 0x3153a: vldr s2, [r9, #48] */
    fn = s4 < s2; fz = s4 == s2; fv = (s4 != s4) || (s2 != s2); fc = s4 >= s2 || fv; /* 0x3153e: vcmp.f32 s4, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31542: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31570; } /* 0x31546: beq 0x31570 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x1570> */
    fn = s2 < s4; fz = s2 == s4; fv = (s2 != s2) || (s4 != s4); fc = s2 >= s4 || fv; /* 0x31548: vcmpe.f32 s2, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3154c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31562; } /* 0x31550: ble 0x31562 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x1562> */
    s4 = (s4 + s17); /* 0x31552: vadd.f32 s4, s4, s17 */
    fn = s4 < s2; fz = s4 == s2; fv = (s4 != s4) || (s2 != s2); fc = s4 >= s2 || fv; /* 0x31556: vcmpe.f32 s4, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3155a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31574; } /* 0x3155e: ble 0x31574 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x1574> */
    goto L31570; /* 0x31560: b 0x31570 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x1570> */
L31562:
    s4 = (s4 - s17); /* 0x31562: vsub.f32 s4, s4, s17 */
    fn = s4 < s2; fz = s4 == s2; fv = (s4 != s4) || (s2 != s2); fc = s4 >= s2 || fv; /* 0x31566: vcmpe.f32 s4, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3156a: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31574; } /* 0x3156e: bhs 0x31574 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x1574> */
L31570:
    s4 = s2; /* 0x31570: vmov.f32 s4, s2 */
L31574:
    *(float *)(r9 + (52)) = s4; /* 0x31574: vstr s4, [r9, #52] */
    r0 = *(uint8_t *)(r8 + (0)); /* 0x31578: ldrb.w r0, [r8] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x3157c: cmp r0, #0x0 */
    if (z) { goto L31c94; } /* 0x3157e: beq.w 0x31c94 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x1c94> */
    r0 = (uintptr_t)data; /* 0x31582: ldr r0, [sp, #0x64] */
    fn = s0 < s5; fz = s0 == s5; fv = (s0 != s0) || (s5 != s5); fc = s0 >= s5 || fv; /* 0x31584: vcmp.f32 s0, s5 */
    r6 = r0 + ((r5 << 2)); /* 0x31588: add.w r6, r0, r5, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3158c: vmrs APSR_nzcv, fpscr */
    s18 = *(float *)(r6 + (0)); /* 0x31590: vldr s18, [r6] */
    if (z) { goto L315f8; } /* 0x31594: beq 0x315f8 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x15f8> */
    s6 = 0x1.dcb1780000000p-1f; /* 0x31596: vldr s6, [pc, #600] */
    s11 = 0x1.e4a2b40000000p-1f; /* 0x3159a: vldr s11, [pc, #600] */
    s12 = 0x1.70d5400000000p-6f; /* 0x3159e: vldr s12, [pc, #600] */
    s5 = (s0 * s0); /* 0x315a2: vmul.f32 s5, s0, s0 */
    r0 = (uintptr_t)((uint8_t *)state + 196); /* 0x315a6: ldr r0, [pc, #0x254] */
    s10 = (s5 * s6); /* 0x315a8: vmul.f32 s10, s5, s6 */
    s6 = (s5 * s19); /* 0x315ac: vmul.f32 s6, s5, s19 */
    s9 = (s5 * s29); /* 0x315b0: vmul.f32 s9, s5, s29 */
    s7 = (s5 * s21); /* 0x315b4: vmul.f32 s7, s5, s21 */
    s8 = (s5 * s23); /* 0x315b8: vmul.f32 s8, s5, s23 */
    s5 = s5 - (s0 * s25); /* 0x315bc: vmls.f32 s5, s0, s25 */
    s9 = s9 + (s0 * s27); /* 0x315c0: vmla.f32 s9, s0, s27 */
    s6 = s6 - (s0 * s20); /* 0x315c4: vmls.f32 s6, s0, s20 */
    s10 = s10 - (s0 * s11); /* 0x315c8: vmls.f32 s10, s0, s11 */
    s7 = s7 + (s0 * s22); /* 0x315cc: vmla.f32 s7, s0, s22 */
    s8 = s8 - (s0 * s24); /* 0x315d0: vmls.f32 s8, s0, s24 */
    s0 = (s5 - s26); /* 0x315d4: vsub.f32 s0, s5, s26 */
    *(float *)(r4 + (0)) = s6; /* 0x315d8: vstr s6, [r4] */
    s5 = (s9 - s28); /* 0x315dc: vsub.f32 s5, s9, s28 */
    *(float *)(r4 + (4)) = s7; /* 0x315e0: vstr s7, [r4, #4] */
    s9 = (s10 + s12); /* 0x315e4: vadd.f32 s9, s10, s12 */
    *(float *)(r4 + (8)) = s8; /* 0x315e8: vstr s8, [r4, #8] */
    *(float *)(r0 + (0)) = s0; /* 0x315ec: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s5; /* 0x315f0: vstr s5, [r0, #4] */
    *(float *)(r0 + (8)) = s9; /* 0x315f4: vstr s9, [r0, #8] */
L315f8:
    s5 = *(float *)(r9 + (36)); /* 0x315f8: vldr s5, [r9, #36] */
    s0 = *(float *)(r9 + (32)); /* 0x315fc: vldr s0, [r9, #32] */
    fn = s5 < s0; fz = s5 == s0; fv = (s5 != s5) || (s0 != s0); fc = s5 >= s0 || fv; /* 0x31600: vcmp.f32 s5, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31604: vmrs APSR_nzcv, fpscr */
    if (z) { fn = s3 < s1; fz = s3 == s1; fv = (s3 != s3) || (s1 != s1); fc = s3 >= s1 || fv; } /* 0x3160a: vcmpeq.f32 s3, s1 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x3160e: vmrseq APSR_nzcv, fpscr */
    if (z) { fn = s4 < s2; fz = s4 == s2; fv = (s4 != s4) || (s2 != s2); fc = s4 >= s2 || fv; } /* 0x31612: vcmpeq.f32 s4, s2 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x31616: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L31624; } /* 0x3161a: beq 0x31624 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x1624> */
    *(float *)(r9 + (36)) = s0; /* 0x3161c: vstr s0, [r9, #36] */
    update_tone(); /* 0x31620: bl 0x31cac <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x1cac> */
L31624:
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31624: ldr r0, [pc, #0x18c] */
    s1 = *(float *)(r0 + (20)); /* 0x31626: vldr s1, [r0, #20] */
    s0 = *(float *)(r0 + (16)); /* 0x3162a: vldr s0, [r0, #16] */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x3162e: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31632: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31640; } /* 0x31636: beq 0x31640 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x1640> */
    *(float *)(r0 + (20)) = s0; /* 0x31638: vstr s0, [r0, #20] */
    update_presence(); /* 0x3163c: bl 0x32308 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x2308> */
L31640:
    r0 = (uintptr_t)((uint8_t *)state + 124); /* 0x31640: ldr r0, [pc, #0x1bc] */
    *(float *)(r0 + (0)) = s18; /* 0x31642: vstr s18, [r0] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x31646: adds r0, #0x30 */
    lr = r0 - (0x3c); /* 0x31648: sub.w lr, r0, #0x3c */
    r2 = r0 + (0x24); /* 0x3164c: add.w r2, r0, #0x24 */
    s0 = *(float *)(lr + (0)); /* 0x31650: vldr s0, [lr] */
    s7 = *(float *)(lr + (4)); /* 0x31654: vldr s7, [lr, #4] */
    lr = r0 - (0x30); /* 0x31658: sub.w lr, r0, #0x30 */
    s0 = (s18 * s0); /* 0x3165c: vmul.f32 s0, s18, s0 */
    s1 = *(float *)(lr + (8)); /* 0x31660: vldr s1, [lr, #8] */
    lr = r0 - (0x3c); /* 0x31664: sub.w lr, r0, #0x3c */
    r3 = r0 + (0x30); /* 0x31668: add.w r3, r0, #0x30 */
    s6 = *(float *)(lr + (8)); /* 0x3166c: vldr s6, [lr, #8] */
    lr = (uintptr_t)((uint8_t *)state + 56); /* 0x31670: ldr.w lr, [pc, #0x190] */
    r9 = r0 + (0x18); /* 0x31674: add.w r9, r0, #0x18 */
    r1 = r0 + (0x54); /* 0x31678: add.w r1, r0, #0x54 */
    r10 = r0 + (0x3c); /* 0x3167c: add.w r10, r0, #0x3c */
    s4 = *(float *)(lr + (0)); /* 0x31680: vldr s4, [lr] */
    lr = r0 - (0x24); /* 0x31684: sub.w lr, r0, #0x24 */
    r12 = r0 + (0x60); /* 0x31688: add.w r12, r0, #0x60 */
    s3 = *(float *)(lr + (8)); /* 0x3168c: vldr s3, [lr, #8] */
    lr = (uintptr_t)((uint8_t *)state + 56); /* 0x31690: ldr.w lr, [pc, #0x170] */
    r11 = r0 + (0x48); /* 0x31694: add.w r11, r0, #0x48 */
    s5 = *(float *)(lr + (4)); /* 0x31698: vldr s5, [lr, #4] */
    lr = r0 - (0x30); /* 0x3169c: sub.w lr, r0, #0x30 */
    s2 = *(float *)(lr + (4)); /* 0x316a0: vldr s2, [lr, #4] */
    lr = r0 - (0x24); /* 0x316a4: sub.w lr, r0, #0x24 */
    s0 = s0 + (s2 * s7); /* 0x316a8: vmla.f32 s0, s2, s7 */
    s0 = s0 + (s1 * s6); /* 0x316ac: vmla.f32 s0, s1, s6 */
    s1 = *(float *)(lr + (4)); /* 0x316b0: vldr s1, [lr, #4] */
    s0 = s0 - (s1 * s4); /* 0x316b4: vmls.f32 s0, s1, s4 */
    s0 = s0 - (s3 * s5); /* 0x316b8: vmls.f32 s0, s3, s5 */
    *(float *)(lr + (0)) = s0; /* 0x316bc: vstr s0, [lr] */
    lr = r0 - (0x30); /* 0x316c0: sub.w lr, r0, #0x30 */
    *(float *)(lr + (8)) = s2; /* 0x316c4: vstr s2, [lr, #8] */
    *(float *)(lr + (4)) = s18; /* 0x316c8: vstr s18, [lr, #4] */
    lr = r0 - (0x24); /* 0x316cc: sub.w lr, r0, #0x24 */
    *(float *)(lr + (8)) = s1; /* 0x316d0: vstr s1, [lr, #8] */
    *(float *)(lr + (4)) = s0; /* 0x316d4: vstr s0, [lr, #4] */
    lr = r0 - (0xc); /* 0x316d8: sub.w lr, r0, #0xc */
    *(float *)(lr + (0)) = s0; /* 0x316dc: vstr s0, [lr] */
    lr = r0 - (0x18); /* 0x316e0: sub.w lr, r0, #0x18 */
    s4 = *(float *)(r0 + (8)); /* 0x316e4: vldr s4, [r0, #8] */
    s1 = *(float *)(lr + (0)); /* 0x316e8: vldr s1, [lr] */
    s8 = *(float *)(lr + (4)); /* 0x316ec: vldr s8, [lr, #4] */
    lr = r0 - (0xc); /* 0x316f0: sub.w lr, r0, #0xc */
    s1 = (s0 * s1); /* 0x316f4: vmul.f32 s1, s0, s1 */
    s2 = *(float *)(lr + (8)); /* 0x316f8: vldr s2, [lr, #8] */
    lr = r0 - (0x18); /* 0x316fc: sub.w lr, r0, #0x18 */
    s7 = *(float *)(lr + (8)); /* 0x31700: vldr s7, [lr, #8] */
    lr = (uintptr_t)((uint8_t *)state + 64); /* 0x31704: ldr.w lr, [pc, #0x100] */
    s6 = *(float *)(lr + (0)); /* 0x31708: vldr s6, [lr] */
    s5 = *(float *)(lr + (4)); /* 0x3170c: vldr s5, [lr, #4] */
    lr = r0 - (0xc); /* 0x31710: sub.w lr, r0, #0xc */
    s3 = *(float *)(lr + (4)); /* 0x31714: vldr s3, [lr, #4] */
    s1 = s1 + (s3 * s8); /* 0x31718: vmla.f32 s1, s3, s8 */
    s1 = s1 + (s2 * s7); /* 0x3171c: vmla.f32 s1, s2, s7 */
    s2 = *(float *)(r0 + (4)); /* 0x31720: vldr s2, [r0, #4] */
    s1 = s1 - (s2 * s6); /* 0x31724: vmls.f32 s1, s2, s6 */
    s1 = s1 - (s4 * s5); /* 0x31728: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x3172c: vstr s1, [r0] */
    *(float *)(lr + (8)) = s3; /* 0x31730: vstr s3, [lr, #8] */
    *(float *)(lr + (4)) = s0; /* 0x31734: vstr s0, [lr, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x31738: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x3173c: vstr s1, [r0, #4] */
    *(float *)(r2 + (0)) = s1; /* 0x31740: vstr s1, [r2] */
    s0 = *(float *)(r4 + (0)); /* 0x31744: vldr s0, [r4] */
    s2 = *(float *)(r4 + (4)); /* 0x31748: vldr s2, [r4, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x3174c: vldr s3, [r2, #4] */
    s9 = *(float *)(r4 + (8)); /* 0x31750: vldr s9, [r4, #8] */
    s8 = *(float *)(r2 + (8)); /* 0x31754: vldr s8, [r2, #8] */
    s7 = *(float *)(r9 + (4)); /* 0x31758: vldr s7, [r9, #4] */
    s4 = *(float *)(r3 + (4)); /* 0x3175c: vldr s4, [r3, #4] */
    s10 = *(float *)(r3 + (8)); /* 0x31760: vldr s10, [r3, #8] */
    s6 = *(float *)(r9 + (8)); /* 0x31764: vldr s6, [r9, #8] */
    s0 = (s1 * s0); /* 0x31768: vmul.f32 s0, s1, s0 */
    s5 = *(float *)(r9 + (0)); /* 0x3176c: vldr s5, [r9] */
    s0 = s0 + (s3 * s2); /* 0x31770: vmla.f32 s0, s3, s2 */
    s0 = s0 + (s8 * s9); /* 0x31774: vmla.f32 s0, s8, s9 */
    s0 = s0 - (s4 * s7); /* 0x31778: vmls.f32 s0, s4, s7 */
    s0 = s0 - (s10 * s6); /* 0x3177c: vmls.f32 s0, s10, s6 */
    s2 = (s0 / s5); /* 0x31780: vdiv.f32 s2, s0, s5 */
    *(float *)(r3 + (0)) = s2; /* 0x31784: vstr s2, [r3] */
    *(float *)(r2 + (8)) = s3; /* 0x31788: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x3178c: vstr s1, [r2, #4] */
    *(float *)(r3 + (8)) = s4; /* 0x31790: vstr s4, [r3, #8] */
    *(float *)(r3 + (4)) = s2; /* 0x31794: vstr s2, [r3, #4] */
    *(float *)(r1 + (0)) = s2; /* 0x31798: vstr s2, [r1] */
    s0 = *(float *)(r10 + (0)); /* 0x3179c: vldr s0, [r10] */
    s10 = *(float *)(r10 + (4)); /* 0x317a0: vldr s10, [r10, #4] */
    goto L3180c; /* 0x317a4: b 0x3180c <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x180c> */
L3180c:
    s0 = (s2 * s0); /* 0x3180c: vmul.f32 s0, s2, s0 */
    s3 = *(float *)(r1 + (4)); /* 0x31810: vldr s3, [r1, #4] */
    s4 = *(float *)(r10 + (8)); /* 0x31814: vldr s4, [r10, #8] */
    s9 = *(float *)(r1 + (8)); /* 0x31818: vldr s9, [r1, #8] */
    s0 = s0 + (s3 * s10); /* 0x3181c: vmla.f32 s0, s3, s10 */
    s7 = *(float *)(r11 + (4)); /* 0x31820: vldr s7, [r11, #4] */
    s1 = *(float *)(r12 + (4)); /* 0x31824: vldr s1, [r12, #4] */
    s5 = *(float *)(r12 + (8)); /* 0x31828: vldr s5, [r12, #8] */
    s6 = *(float *)(r11 + (8)); /* 0x3182c: vldr s6, [r11, #8] */
    s8 = *(float *)(r11 + (0)); /* 0x31830: vldr s8, [r11] */
    s0 = s0 + (s9 * s4); /* 0x31834: vmla.f32 s0, s9, s4 */
    s0 = s0 - (s1 * s7); /* 0x31838: vmls.f32 s0, s1, s7 */
    s0 = s0 - (s5 * s6); /* 0x3183c: vmls.f32 s0, s5, s6 */
    s30 = (s0 / s8); /* 0x31840: vdiv.f32 s30, s0, s8 */
    *(float *)(r12 + (0)) = s30; /* 0x31844: vstr s30, [r12] */
    *(float *)(r1 + (8)) = s3; /* 0x31848: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x3184c: vstr s2, [r1, #4] */
    *(float *)(r12 + (8)) = s1; /* 0x31850: vstr s1, [r12, #8] */
    *(float *)(r12 + (4)) = s30; /* 0x31854: vstr s30, [r12, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31858: ldr r0, [pc, #0x3f8] */
    r3 = sp + (0x10); /* 0x3185a: add r3, sp, #0x10 */
    s31 = 3.000000e+00f; /* 0x3185c: vmov.f32 s31, #3.000000e+00 */
    s8 = 2.000000e+00f; /* 0x31860: vmov.f32 s8, #2.000000e+00 */
    *(float *)(r0 + (0)) = s30; /* 0x31864: vstr s30, [r0] */
    s0 = *(float *)(r0 + (4)); /* 0x31868: vldr s0, [r0, #4] */
    s2 = 5.000000e-01f; /* 0x3186c: vmov.f32 s2, #5.000000e-01 */
    s4 = -5.000000e-01f; /* 0x31870: vmov.f32 s4, #-5.000000e-01 */
    s6 = -7.000000e+00f; /* 0x31874: vmov.f32 s6, #-7.000000e+00 */
    r2 = sp; /* 0x31878: mov r2, sp */
    s5 = 0x1.0000000000000p-10f; /* 0x3187a: vldr s5, [pc, #988] */
    s9 = (s30 - s0); /* 0x3187e: vsub.f32 s9, s30, s0 */
    *(float *)(sp + (0)) = s0; /* 0x31882: vstr s0, [sp] */
    r0 = 0x0; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x31886: movs r0, #0x0 */
    s3 = 1.000000e+00f; /* 0x31888: vmov.f32 s3, #1.000000e+00 */
    s1 = (s9 / s31); /* 0x3188c: vdiv.f32 s1, s9, s31 */
    s9 = s0; /* 0x31890: vmov.f32 s9, s0 */
    s7 = -5.000000e+00f; /* 0x31894: vmov.f32 s7, #-5.000000e+00 */
    s9 = s9 + (s1 * s8); /* 0x31898: vmla.f32 s9, s1, s8 */
    s8 = s0; /* 0x3189c: vmov.f32 s8, s0 */
    s0 = (s0 + s1); /* 0x318a0: vadd.f32 s0, s0, s1 */
    s8 = s8 + (s1 * s31); /* 0x318a4: vmla.f32 s8, s1, s31 */
    *(float *)(sp + (4)) = s0; /* 0x318a8: vstr s0, [sp, #4] */
    *(float *)(sp + (8)) = s9; /* 0x318ac: vstr s9, [sp, #8] */
    *(float *)(sp + (12)) = s8; /* 0x318b0: vstr s8, [sp, #12] */
L318b4:
    r1 = r2 + ((r0 << 2)); /* 0x318b4: add.w r1, r2, r0, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x318b8: vldr s0, [r1] */
    r1 = to_bits(s0); /* 0x318bc: vmov r1, s0 */
    fn = s16 < s0; fz = s16 == s0; fv = (s16 != s16) || (s0 != s0); fc = s16 >= s0 || fv; /* 0x318c0: vcmpe.f32 s16, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x318c4: vmrs APSR_nzcv, fpscr */
    s1 = -s0; /* 0x318c8: vneg.f32 s1, s0 */
    s1 = (!z && n == v) ? s1 : s0; /* 0x318cc: vselgt.f32 s1, s1, s0 */
    flags_sub(r1, 0x3f000000, &n, &z, &c, &v); /* 0x318d0: cmp.w r1, #0x3f000000 */
    if (n == v) { r1 = r3 + ((r0 << 2)); } /* 0x318d6: addge.w r1, r3, r0, lsl #2 */
    if (n == v) { *(float *)(r1 + (0)) = s2; } /* 0x318da: vstrge s2, [r1] */
    if (n == v) { goto L31980; } /* 0x318de: bge 0x31980 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x1980> */
    r1 = to_bits(s0); /* 0x318e0: vmov r1, s0 */
    flags_sub(r1, 0xbf000000, &n, &z, &c, &v); /* 0x318e4: cmp.w r1, #0xbf000000 */
    if (c) { r1 = r3 + ((r0 << 2)); } /* 0x318ea: addhs.w r1, r3, r0, lsl #2 */
    if (c) { *(float *)(r1 + (0)) = s4; } /* 0x318ee: vstrhs s4, [r1] */
    if (c) { goto L31980; } /* 0x318f2: bhs 0x31980 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x1980> */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x318f4: vcmpe.f32 s0, #0 */
    r1 = r3 + ((r0 << 2)); /* 0x318f8: add.w r1, r3, r0, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x318fc: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31940; } /* 0x31900: ble 0x31940 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x1940> */
    s1 = (s1 * s6); /* 0x31902: vmul.f32 s1, s1, s6 */
    s0 = s3; /* 0x31906: vmov.f32 s0, s3 */
    s0 = s0 + (s1 * s5); /* 0x3190a: vmla.f32 s0, s1, s5 */
    s0 = (s0 * s0); /* 0x3190e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31912: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31916: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3191a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3191e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31922: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31926: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3192a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3192e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31932: vmul.f32 s0, s0, s0 */
    s0 = (s3 - s0); /* 0x31936: vsub.f32 s0, s3, s0 */
    s0 = (s0 * s2); /* 0x3193a: vmul.f32 s0, s0, s2 */
    goto L3197c; /* 0x3193e: b 0x3197c <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x197c> */
L31940:
    s0 = (s1 * s7); /* 0x31940: vmul.f32 s0, s1, s7 */
    s1 = s3; /* 0x31944: vmov.f32 s1, s3 */
    s1 = s1 + (s0 * s5); /* 0x31948: vmla.f32 s1, s0, s5 */
    s0 = (s1 * s1); /* 0x3194c: vmul.f32 s0, s1, s1 */
    s0 = (s0 * s0); /* 0x31950: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31954: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31958: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3195c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31960: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31964: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31968: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x3196c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31970: vmul.f32 s0, s0, s0 */
    s0 = (s3 - s0); /* 0x31974: vsub.f32 s0, s3, s0 */
    s0 = (s0 * s4); /* 0x31978: vmul.f32 s0, s0, s4 */
L3197c:
    *(float *)(r1 + (0)) = s0; /* 0x3197c: vstr s0, [r1] */
L31980:
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x31980: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x31982: cmp r0, #0x4 */
    if (n != v) { goto L318b4; } /* 0x31984: blt 0x318b4 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x18b4> */
    r1 = (uintptr_t)((uint8_t *)state + 524); /* 0x31986: ldr r1, [pc, #0x2d4] */
    r2 = 0x90; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x31988: movs r2, #0x90 */
    s18 = s16; /* 0x3198a: vmov.f32 s18, s16 */
    r9 = r1; /* 0x3198e: mov r9, r1 */
    r0 = r9 + (0x10); /* 0x31990: add.w r0, r9, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x31994: bl 0x300b2 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0xb2> */
    s0 = *(float *)(sp + (16)); /* 0x31998: vldr s0, [sp, #16] */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 2052); /* 0x3199c: ldr r1, [pc, #0x2c0] */
    r0 = 0x27; z = r0 == 0; n = (int32_t)r0 < 0; /* 0x3199e: movs r0, #0x27 */
    *(float *)(r9 + (12)) = s0; /* 0x319a0: vstr s0, [r9, #12] */
    s0 = *(float *)(sp + (20)); /* 0x319a4: vldr s0, [sp, #20] */
    *(float *)(r9 + (8)) = s0; /* 0x319a8: vstr s0, [r9, #8] */
    s0 = *(float *)(sp + (24)); /* 0x319ac: vldr s0, [sp, #24] */
    *(float *)(r9 + (4)) = s0; /* 0x319b0: vstr s0, [r9, #4] */
    s0 = *(float *)(sp + (28)); /* 0x319b4: vldr s0, [sp, #28] */
    *(float *)(r9 + (0)) = s0; /* 0x319b8: vstr s0, [r9] */
L319bc:
    r3 = r1 + ((r0 << 2)); /* 0x319bc: add.w r3, r1, r0, lsl #2 */
    r2 = r9 + ((r0 << 2)); /* 0x319c0: add.w r2, r9, r0, lsl #2 */
    s3 = *(float *)(r3 + (0)); /* 0x319c4: vldr s3, [r3] */
    s2 = *(float *)(r2 + (0)); /* 0x319c8: vldr s2, [r2] */
    s0 = *(float *)(r3 + (-4)); /* 0x319cc: vldr s0, [r3, #-4] */
    s1 = *(float *)(r2 + (-4)); /* 0x319d0: vldr s1, [r2, #-4] */
    s18 = s18 + (s3 * s2); /* 0x319d4: vmla.f32 s18, s3, s2 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x319d8: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x319da: cmp.w r0, #0xffffffff */
    s18 = s18 + (s0 * s1); /* 0x319de: vmla.f32 s18, s0, s1 */
    if (!z && n == v) { goto L319bc; } /* 0x319e2: bgt 0x319bc <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x19bc> */
    r3 = (uintptr_t)((uint8_t *)state + 0); /* 0x319e4: ldr r3, [pc, #0x26c] */
    r0 = (uintptr_t)((uint8_t *)state + 312); /* 0x319e6: ldr r0, [pc, #0x27c] */
    *(float *)(r3 + (4)) = s30; /* 0x319e8: vstr s30, [r3, #4] */
    r2 = r0 - (0x20); /* 0x319ec: sub.w r2, r0, #0x20 */
    *(float *)(r0 + (0)) = s18; /* 0x319f0: vstr s18, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x319f4: vldr s0, [r2] */
    s3 = *(float *)(r2 + (4)); /* 0x319f8: vldr s3, [r2, #4] */
    s5 = *(float *)(r0 + (4)); /* 0x319fc: vldr s5, [r0, #4] */
    s0 = (s18 * s0); /* 0x31a00: vmul.f32 s0, s18, s0 */
    s1 = *(float *)(r2 + (8)); /* 0x31a04: vldr s1, [r2, #8] */
    s2 = *(float *)(r0 + (8)); /* 0x31a08: vldr s2, [r0, #8] */
    s6 = *(float *)(r2 + (12)); /* 0x31a0c: vldr s6, [r2, #12] */
    s0 = s0 + (s5 * s3); /* 0x31a10: vmla.f32 s0, s5, s3 */
    s3 = *(float *)(r0 + (12)); /* 0x31a14: vldr s3, [r0, #12] */
    r1 = r0 + (0x10); /* 0x31a18: add.w r1, r0, #0x10 */
    r2 = r0 - (0x10); /* 0x31a1c: sub.w r2, r0, #0x10 */
    s4 = *(float *)(r2 + (4)); /* 0x31a20: vldr s4, [r2, #4] */
    s0 = s0 + (s2 * s1); /* 0x31a24: vmla.f32 s0, s2, s1 */
    s1 = *(float *)(r1 + (4)); /* 0x31a28: vldr s1, [r1, #4] */
    s7 = *(float *)(r2 + (12)); /* 0x31a2c: vldr s7, [r2, #12] */
    s0 = s0 + (s3 * s6); /* 0x31a30: vmla.f32 s0, s3, s6 */
    s6 = *(float *)(r2 + (8)); /* 0x31a34: vldr s6, [r2, #8] */
    s3 = *(float *)(r1 + (8)); /* 0x31a38: vldr s3, [r1, #8] */
    s0 = s0 - (s1 * s4); /* 0x31a3c: vmls.f32 s0, s1, s4 */
    s4 = *(float *)(r1 + (12)); /* 0x31a40: vldr s4, [r1, #12] */
    s0 = s0 - (s3 * s6); /* 0x31a44: vmls.f32 s0, s3, s6 */
    s6 = *(float *)(r2 + (0)); /* 0x31a48: vldr s6, [r2] */
    s0 = s0 - (s4 * s7); /* 0x31a4c: vmls.f32 s0, s4, s7 */
    s4 = (s0 / s6); /* 0x31a50: vdiv.f32 s4, s0, s6 */
    *(float *)(r1 + (0)) = s4; /* 0x31a54: vstr s4, [r1] */
    *(float *)(r0 + (12)) = s2; /* 0x31a58: vstr s2, [r0, #12] */
    *(float *)(r0 + (8)) = s5; /* 0x31a5c: vstr s5, [r0, #8] */
    *(float *)(r0 + (4)) = s18; /* 0x31a60: vstr s18, [r0, #4] */
    *(float *)(r1 + (12)) = s3; /* 0x31a64: vstr s3, [r1, #12] */
    *(float *)(r1 + (8)) = s1; /* 0x31a68: vstr s1, [r1, #8] */
    *(float *)(r1 + (4)) = s4; /* 0x31a6c: vstr s4, [r1, #4] */
    s0 = (s4 * s31); /* 0x31a70: vmul.f32 s0, s4, s31 */
    s1 = *(float *)(r3 + (28)); /* 0x31a74: vldr s1, [r3, #28] */
    flags_add(r0, 0x2c, &n, &z, &c, &v); r0 = r0 + (0x2c); /* 0x31a78: adds r0, #0x2c */
    s0 = (s0 * s1); /* 0x31a7a: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (0)) = s0; /* 0x31a7e: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31a82: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x31a84: vldr s1, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31a88: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31a8c: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x31a8e: vmul.f32 s1, s0, s1 */
    s3 = *(float *)(r0 + (4)); /* 0x31a92: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31a96: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31a9a: subs r0, #0xc */
    s1 = s1 + (s3 * s2); /* 0x31a9c: vmla.f32 s1, s3, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x31aa0: vldr s5, [r0, #8] */
    r0 = r3 + (0x48); /* 0x31aa4: add.w r0, r3, #0x48 */
    s6 = *(float *)(r0 + (0)); /* 0x31aa8: vldr s6, [r0] */
    r0 = r1 + (0x28); /* 0x31aac: add.w r0, r1, #0x28 */
    s1 = s1 + (s4 * s5); /* 0x31ab0: vmla.f32 s1, s4, s5 */
    s2 = *(float *)(r0 + (4)); /* 0x31ab4: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31ab8: vldr s4, [r0, #8] */
    r0 = r3 + (0x48); /* 0x31abc: add.w r0, r3, #0x48 */
    flags_add(r1, 0x34, &n, &z, &c, &v); r1 = r1 + (0x34); /* 0x31ac0: adds r1, #0x34 */
    s5 = *(float *)(r0 + (4)); /* 0x31ac2: vldr s5, [r0, #4] */
    s1 = s1 - (s2 * s6); /* 0x31ac6: vmls.f32 s1, s2, s6 */
    r0 = r1 - (0xc); /* 0x31aca: sub.w r0, r1, #0xc */
    s1 = s1 - (s4 * s5); /* 0x31ace: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31ad2: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31ad6: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31ad8: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31adc: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31ae0: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31ae2: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31ae6: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31aea: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x31aec: vstr s1, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x31af0: vldr s0, [r1] */
    s2 = *(float *)(r1 + (4)); /* 0x31af4: vldr s2, [r1, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x31af8: vldr s3, [r0, #4] */
    s0 = (s1 * s0); /* 0x31afc: vmul.f32 s0, s1, s0 */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31b00: adds r0, #0xc */
    s5 = *(float *)(r1 + (8)); /* 0x31b02: vldr s5, [r1, #8] */
    r1 = r0 - (0xc); /* 0x31b06: sub.w r1, r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x31b0a: vmla.f32 s0, s3, s2 */
    s4 = *(float *)(r1 + (8)); /* 0x31b0e: vldr s4, [r1, #8] */
    r1 = r3 + (0x50); /* 0x31b12: add.w r1, r3, #0x50 */
    s2 = *(float *)(r0 + (4)); /* 0x31b16: vldr s2, [r0, #4] */
    s6 = *(float *)(r1 + (0)); /* 0x31b1a: vldr s6, [r1] */
    r2 = r0 - (0xc); /* 0x31b1e: sub.w r2, r0, #0xc */
    s0 = s0 + (s4 * s5); /* 0x31b22: vmla.f32 s0, s4, s5 */
    s4 = *(float *)(r0 + (8)); /* 0x31b26: vldr s4, [r0, #8] */
    s5 = *(float *)(r1 + (4)); /* 0x31b2a: vldr s5, [r1, #4] */
    r1 = r0 + (0x18); /* 0x31b2e: add.w r1, r0, #0x18 */
    r3 = r0 + (0xc); /* 0x31b32: add.w r3, r0, #0xc */
    s0 = s0 - (s2 * s6); /* 0x31b36: vmls.f32 s0, s2, s6 */
    s0 = s0 - (s4 * s5); /* 0x31b3a: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x31b3e: vstr s0, [r0] */
    *(float *)(r2 + (8)) = s3; /* 0x31b42: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x31b46: vstr s1, [r2, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x31b4a: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31b4e: vstr s0, [r0, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x31b52: vstr s0, [r1] */
    s1 = *(float *)(r3 + (0)); /* 0x31b56: vldr s1, [r3] */
    s3 = *(float *)(r3 + (4)); /* 0x31b5a: vldr s3, [r3, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x31b5e: vldr s2, [r1, #4] */
    s1 = (s0 * s1); /* 0x31b62: vmul.f32 s1, s0, s1 */
    s6 = *(float *)(r3 + (8)); /* 0x31b66: vldr s6, [r3, #8] */
    s4 = *(float *)(r1 + (8)); /* 0x31b6a: vldr s4, [r1, #8] */
    r2 = r0 + (0x24); /* 0x31b6e: add.w r2, r0, #0x24 */
    r0 = (uintptr_t)((uint8_t *)state + 88); /* 0x31b72: ldr r0, [pc, #0xf4] */
    s1 = s1 + (s2 * s3); /* 0x31b74: vmla.f32 s1, s2, s3 */
    s3 = *(float *)(r2 + (4)); /* 0x31b78: vldr s3, [r2, #4] */
    s5 = *(float *)(r0 + (0)); /* 0x31b7c: vldr s5, [r0] */
    s1 = s1 + (s4 * s6); /* 0x31b80: vmla.f32 s1, s4, s6 */
    s4 = *(float *)(r2 + (8)); /* 0x31b84: vldr s4, [r2, #8] */
    s6 = *(float *)(r0 + (4)); /* 0x31b88: vldr s6, [r0, #4] */
    r0 = r1 + (0x24); /* 0x31b8c: add.w r0, r1, #0x24 */
    r3 = r0 - (0xc); /* 0x31b90: sub.w r3, r0, #0xc */
    s1 = s1 - (s3 * s5); /* 0x31b94: vmls.f32 s1, s3, s5 */
    s1 = s1 - (s4 * s6); /* 0x31b98: vmls.f32 s1, s4, s6 */
    *(float *)(r2 + (0)) = s1; /* 0x31b9c: vstr s1, [r2] */
    *(float *)(r1 + (8)) = s2; /* 0x31ba0: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x31ba4: vstr s0, [r1, #4] */
    *(float *)(r2 + (8)) = s3; /* 0x31ba8: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x31bac: vstr s1, [r2, #4] */
    *(float *)(r0 + (0)) = s1; /* 0x31bb0: vstr s1, [r0] */
    s0 = *(float *)(r3 + (0)); /* 0x31bb4: vldr s0, [r3] */
    s2 = *(float *)(r3 + (4)); /* 0x31bb8: vldr s2, [r3, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x31bbc: vldr s3, [r0, #4] */
    s0 = (s1 * s0); /* 0x31bc0: vmul.f32 s0, s1, s0 */
    s5 = *(float *)(r3 + (8)); /* 0x31bc4: vldr s5, [r3, #8] */
    s4 = *(float *)(r0 + (8)); /* 0x31bc8: vldr s4, [r0, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 96); /* 0x31bcc: ldr r1, [pc, #0x9c] */
    r2 = r0 + (0xc); /* 0x31bce: add.w r2, r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x31bd2: vmla.f32 s0, s3, s2 */
    s2 = *(float *)(r2 + (4)); /* 0x31bd6: vldr s2, [r2, #4] */
    s6 = *(float *)(r1 + (0)); /* 0x31bda: vldr s6, [r1] */
    r3 = r0 + (0x18); /* 0x31bde: add.w r3, r0, #0x18 */
    s0 = s0 + (s4 * s5); /* 0x31be2: vmla.f32 s0, s4, s5 */
    s4 = *(float *)(r2 + (8)); /* 0x31be6: vldr s4, [r2, #8] */
    s5 = *(float *)(r1 + (4)); /* 0x31bea: vldr s5, [r1, #4] */
    r1 = r0 + (0x24); /* 0x31bee: add.w r1, r0, #0x24 */
    s0 = s0 - (s2 * s6); /* 0x31bf2: vmls.f32 s0, s2, s6 */
    s0 = s0 - (s4 * s5); /* 0x31bf6: vmls.f32 s0, s4, s5 */
    *(float *)(r2 + (0)) = s0; /* 0x31bfa: vstr s0, [r2] */
    *(float *)(r0 + (8)) = s3; /* 0x31bfe: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31c02: vstr s1, [r0, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x31c06: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x31c0a: vstr s0, [r2, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x31c0e: vstr s0, [r1] */
    s1 = *(float *)(r3 + (0)); /* 0x31c12: vldr s1, [r3] */
    s3 = *(float *)(r3 + (4)); /* 0x31c16: vldr s3, [r3, #4] */
    s2 = (s0 * s1); /* 0x31c1a: vmul.f32 s2, s0, s1 */
    s1 = *(float *)(r1 + (4)); /* 0x31c1e: vldr s1, [r1, #4] */
    s4 = *(float *)(r3 + (8)); /* 0x31c22: vldr s4, [r3, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 104); /* 0x31c26: ldr r2, [pc, #0x48] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x31c28: adds r0, #0x30 */
    s2 = s2 + (s1 * s3); /* 0x31c2a: vmla.f32 s2, s1, s3 */
    s3 = *(float *)(r1 + (8)); /* 0x31c2e: vldr s3, [r1, #8] */
    s5 = *(float *)(r2 + (4)); /* 0x31c32: vldr s5, [r2, #4] */
    s2 = s2 + (s3 * s4); /* 0x31c36: vmla.f32 s2, s3, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31c3a: vldr s4, [r2] */
    s3 = *(float *)(r0 + (4)); /* 0x31c3e: vldr s3, [r0, #4] */
    s2 = s2 - (s3 * s4); /* 0x31c42: vmls.f32 s2, s3, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x31c46: vldr s4, [r0, #8] */
    s2 = s2 - (s4 * s5); /* 0x31c4a: vmls.f32 s2, s4, s5 */
    *(float *)(r0 + (0)) = s2; /* 0x31c4e: vstr s2, [r0] */
    goto L31c74; /* 0x31c52: b 0x31c74 <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x1c74> */
L31c74:
    *(float *)(r1 + (8)) = s1; /* 0x31c74: vstr s1, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x31c78: vstr s0, [r1, #4] */
    s0 = 0x1.99999a0000000p-1f; /* 0x31c7c: vldr s0, [pc, #40] */
    *(float *)(r0 + (8)) = s3; /* 0x31c80: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31c84: vstr s2, [r0, #4] */
    s0 = (s2 * s0); /* 0x31c88: vmul.f32 s0, s2, s0 */
    *(float *)(r6 + (0)) = s0; /* 0x31c8c: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x31c90: vstr s0, [r6, #4] */
L31c94:
    flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x31c94: adds r5, r5, #0x2 */
    flags_sub(r5, r7, &n, &z, &c, &v); /* 0x31c96: cmp r5, r7 */
    if (n != v) { goto L3146c; } /* 0x31c98: blt.w 0x3146c <_binary__workspace_AmperoMini_Effects_stock_AMP_36_Eddie51_bin_start+0x146c> */
    return; /* 0x31ca4: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
