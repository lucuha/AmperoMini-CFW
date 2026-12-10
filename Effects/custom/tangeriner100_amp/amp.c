/* C transcription of AMP/41_TangerineR100.bin. SHA-256: fb1b334853c1cb02b98f510fd935fa7006a34a3bc1de6c9c2c06b4422974629b. */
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

static float state[192];

static const float stock_constants[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.05186e0000000p-8f,
    0x1.05186e0000000p-7f, 0x1.87a4a40000000p-7f, 0x1.05186e0000000p-6f, 0x1.465e8a0000000p-6f,
    0x1.87a4a40000000p-6f, 0x1.c8eac00000000p-6f, 0x1.051a860000000p-5f, 0x1.25bd940000000p-5f,
    0x1.4660a20000000p-5f, 0x1.6703b00000000p-5f, 0x1.87a6be0000000p-5f, 0x1.a849cc0000000p-5f,
    0x1.c8ecd80000000p-5f, 0x1.e98fe60000000p-5f, 0x1.05197a0000000p-4f, 0x1.156b000000000p-4f,
    0x1.25bc880000000p-4f, 0x1.360e0e0000000p-4f, 0x1.465f960000000p-4f, 0x1.56b11c0000000p-4f,
    0x1.6702a40000000p-4f, 0x1.77542a0000000p-4f, 0x1.87a6be0000000p-4f, 0x1.97f8440000000p-4f,
    0x1.a849cc0000000p-4f, 0x1.b89b520000000p-4f, 0x1.c8ecd80000000p-4f, 0x1.d93e600000000p-4f,
    0x1.e98fe60000000p-4f, 0x1.f9e16e0000000p-4f, 0x1.05197a0000000p-3f, 0x1.0d423e0000000p-3f,
    0x1.156b000000000p-3f, 0x1.1d93c40000000p-3f, 0x1.25bc880000000p-3f, 0x1.2de54c0000000p-3f,
    0x1.360e0e0000000p-3f, 0x1.3e36d20000000p-3f, 0x1.46601c0000000p-3f, 0x1.4e88e00000000p-3f,
    0x1.56b1a20000000p-3f, 0x1.5eda660000000p-3f, 0x1.67032a0000000p-3f, 0x1.6f2bec0000000p-3f,
    0x1.7754b00000000p-3f, 0x1.7f7d740000000p-3f, 0x1.87a6380000000p-3f, 0x1.8fcefa0000000p-3f,
    0x1.97f7be0000000p-3f, 0x1.a020820000000p-3f, 0x1.a849440000000p-3f, 0x1.b072080000000p-3f,
    0x1.b89acc0000000p-3f, 0x1.c0c4160000000p-3f, 0x1.c8ecd80000000p-3f, 0x1.d1159c0000000p-3f,
    0x1.d93e600000000p-3f, 0x1.e167240000000p-3f, 0x1.e98fe60000000p-3f, 0x1.f1b8aa0000000p-3f,
    0x1.f9e16e0000000p-3f, 0x1.0105180000000p-2f, 0x1.05197a0000000p-2f, 0x1.092ddc0000000p-2f,
    0x1.0d423e0000000p-2f, 0x1.1156a00000000p-2f, 0x1.156b000000000p-2f, 0x1.197f620000000p-2f,
    0x1.1d93c40000000p-2f, 0x1.21a86a0000000p-2f, 0x1.25bcca0000000p-2f, 0x1.29d12c0000000p-2f,
    0x1.2de58e0000000p-2f, 0x1.31f9f00000000p-2f, 0x1.360e520000000p-2f, 0x1.3a22b40000000p-2f,
    0x1.3e37160000000p-2f, 0x1.424b760000000p-2f, 0x1.465fd80000000p-2f, 0x1.4a743a0000000p-2f,
    0x1.4e889c0000000p-2f, 0x1.529cfe0000000p-2f, 0x1.56b1600000000p-2f, 0x1.5ac5c20000000p-2f,
    0x1.5eda220000000p-2f, 0x1.62eec80000000p-2f, 0x1.67032a0000000p-2f, 0x1.6b178c0000000p-2f,
    0x1.6f2bec0000000p-2f, 0x1.73404e0000000p-2f, 0x1.7754b00000000p-2f, 0x1.7b69120000000p-2f,
    0x1.7f7d740000000p-2f, 0x1.8391d60000000p-2f, 0x1.87a6380000000p-2f, 0x1.8bba980000000p-2f,
    0x1.8fcefa0000000p-2f, 0x1.93e35c0000000p-2f, 0x1.97f7be0000000p-2f, 0x1.9c0c200000000p-2f,
    0x1.a020c40000000p-2f, 0x1.a435260000000p-2f, 0x1.a849880000000p-2f, 0x1.ac5dea0000000p-2f,
    0x1.b0724c0000000p-2f, 0x1.b486ae0000000p-2f, 0x1.b89b0e0000000p-2f, 0x1.bcaf700000000p-2f,
    0x1.c0c3d20000000p-2f, 0x1.c4d8340000000p-2f, 0x1.c8ec960000000p-2f, 0x1.cd00f80000000p-2f,
    0x1.d1155a0000000p-2f, 0x1.d529ba0000000p-2f, 0x1.d93e1c0000000p-2f, 0x1.dd527e0000000p-2f,
    0x1.e167240000000p-2f, 0x1.e57b840000000p-2f, 0x1.e98fe60000000p-2f, 0x1.eda4480000000p-2f,
    0x1.f1b8aa0000000p-2f, 0x1.f5cd0c0000000p-2f, 0x1.f9e16e0000000p-2f, 0x1.fdf5d00000000p-2f,
    0x1.0105180000000p-1f, 0x1.030f4a0000000p-1f, 0x1.05197a0000000p-1f, 0x1.0723aa0000000p-1f,
    0x1.092ddc0000000p-1f, 0x1.0b380c0000000p-1f, 0x1.0d423e0000000p-1f, 0x1.0f4c6e0000000p-1f,
    0x1.1156c00000000p-1f, 0x1.1360f20000000p-1f, 0x1.156b220000000p-1f, 0x1.1775540000000p-1f,
    0x1.197f840000000p-1f, 0x1.1b89b60000000p-1f, 0x1.1d93e60000000p-1f, 0x1.1f9e160000000p-1f,
    0x1.21a8480000000p-1f, 0x1.23b2780000000p-1f, 0x1.25bcaa0000000p-1f, 0x1.27c6da0000000p-1f,
    0x1.29d10c0000000p-1f, 0x1.2bdb3c0000000p-1f, 0x1.2de56c0000000p-1f, 0x1.2fef9e0000000p-1f,
    0x1.31f9f00000000p-1f, 0x1.3404200000000p-1f, 0x1.360e520000000p-1f, 0x1.3818820000000p-1f,
    0x1.3a22b40000000p-1f, 0x1.3c2ce40000000p-1f, 0x1.3e37160000000p-1f, 0x1.4041460000000p-1f,
    0x1.424b760000000p-1f, 0x1.4455a80000000p-1f, 0x1.465fd80000000p-1f, 0x1.486a0a0000000p-1f,
    0x1.4a743a0000000p-1f, 0x1.4c7e6c0000000p-1f, 0x1.4e889c0000000p-1f, 0x1.5092ee0000000p-1f,
    0x1.529d200000000p-1f, 0x1.54a7500000000p-1f, 0x1.56b1820000000p-1f, 0x1.58bbb20000000p-1f,
    0x1.5ac5e20000000p-1f, 0x1.5cd0140000000p-1f, 0x1.5eda440000000p-1f, 0x1.60e4760000000p-1f,
    0x1.62eea60000000p-1f, 0x1.64f8d80000000p-1f, 0x1.6703080000000p-1f, 0x1.690d380000000p-1f,
    0x1.6b176a0000000p-1f, 0x1.6d219a0000000p-1f, 0x1.6f2bcc0000000p-1f, 0x1.71361e0000000p-1f,
    0x1.73404e0000000p-1f, 0x1.754a800000000p-1f, 0x1.7754b00000000p-1f, 0x1.795ee20000000p-1f,
    0x1.7b69120000000p-1f, 0x1.7d73420000000p-1f, 0x1.7f7d740000000p-1f, 0x1.8187a40000000p-1f,
    0x1.8391d60000000p-1f, 0x1.859c060000000p-1f, 0x1.87a6380000000p-1f, 0x1.89b0680000000p-1f,
    0x1.8bba980000000p-1f, 0x1.8dc4ca0000000p-1f, 0x1.8fcefa0000000p-1f, 0x1.91d94e0000000p-1f,
    0x1.93e37e0000000p-1f, 0x1.95edae0000000p-1f, 0x1.97f7e00000000p-1f, 0x1.9a02100000000p-1f,
    0x1.9c0c420000000p-1f, 0x1.9e16720000000p-1f, 0x1.a020a40000000p-1f, 0x1.a22ad40000000p-1f,
    0x1.a435040000000p-1f, 0x1.a63f360000000p-1f, 0x1.a849660000000p-1f, 0x1.aa53980000000p-1f,
    0x1.ac5dc80000000p-1f, 0x1.ae67fa0000000p-1f, 0x1.b0724c0000000p-1f, 0x1.b27c7c0000000p-1f,
    0x1.b486ae0000000p-1f, 0x1.b690de0000000p-1f, 0x1.b89b0e0000000p-1f, 0x1.baa5400000000p-1f,
    0x1.bcaf700000000p-1f, 0x1.beb9a20000000p-1f, 0x1.c0c3d20000000p-1f, 0x1.c2ce040000000p-1f,
    0x1.c4d8340000000p-1f, 0x1.c6e2640000000p-1f, 0x1.c8ec960000000p-1f, 0x1.caf6c60000000p-1f,
    0x1.cd00f80000000p-1f, 0x1.cf0b280000000p-1f, 0x1.d1157a0000000p-1f, 0x1.d31fac0000000p-1f,
    0x1.d529dc0000000p-1f, 0x1.d7340e0000000p-1f, 0x1.d93e3e0000000p-1f, 0x1.db48700000000p-1f,
    0x1.dd52a00000000p-1f, 0x1.df5cd00000000p-1f, 0x1.e167020000000p-1f, 0x1.e371320000000p-1f,
    0x1.e57b640000000p-1f, 0x1.e785940000000p-1f, 0x1.e98fc60000000p-1f, 0x1.eb99f60000000p-1f,
    0x1.eda4260000000p-1f, 0x1.efae580000000p-1f, 0x1.f1b8aa0000000p-1f, 0x1.f3c2da0000000p-1f,
    0x1.f5cd0c0000000p-1f, 0x1.f7d73c0000000p-1f, 0x1.f9e16e0000000p-1f, 0x1.fbeb9e0000000p-1f,
    0x1.fdf5d00000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
    -0x1.5dce120000000p-15f, -0x1.81ebfe0000000p-8f, 0x1.36800a0000000p-4f, 0x1.fa3afa0000000p-5f,
    -0x1.b1e8440000000p-8f, -0x1.0ac1fa0000000p-11f, -0x1.aac1e00000000p-9f, 0x1.676d7c0000000p-4f,
    0x1.812ad80000000p-5f, -0x1.8d9b5e0000000p-8f, -0x1.32ff300000000p-10f, 0x1.d536280000000p-10f,
    0x1.8b1ba20000000p-4f, 0x1.0c183c0000000p-5f, -0x1.3c8ba20000000p-8f, -0x1.1816780000000p-9f,
    0x1.38b1f80000000p-7f, 0x1.9debf40000000p-4f, 0x1.47694c0000000p-6f, -0x1.bebeee0000000p-9f,
    -0x1.bebeee0000000p-9f, 0x1.47694c0000000p-6f, 0x1.9debf40000000p-4f, 0x1.38b1f80000000p-7f,
    -0x1.1816780000000p-9f, -0x1.3c8ba20000000p-8f, 0x1.0c183c0000000p-5f, 0x1.8b1ba20000000p-4f,
    0x1.d536280000000p-10f, -0x1.32ff300000000p-10f, -0x1.8d9b5e0000000p-8f, 0x1.812ad80000000p-5f,
    0x1.676d7c0000000p-4f, -0x1.aac1e00000000p-9f, -0x1.0ac1fa0000000p-11f, -0x1.b1e8440000000p-8f,
    0x1.fa3afa0000000p-5f, 0x1.36800a0000000p-4f, -0x1.81ebfe0000000p-8f, -0x1.5dce120000000p-15f,
    -0x1.5dce120000000p-15f, -0x1.0ac1fa0000000p-11f, -0x1.32ff300000000p-10f, -0x1.1816780000000p-9f,
    -0x1.bebeee0000000p-9f, -0x1.3c8ba20000000p-8f, -0x1.8d9b5e0000000p-8f, -0x1.b1e8440000000p-8f,
    -0x1.81ebfe0000000p-8f, -0x1.aac1e00000000p-9f, 0x1.d536280000000p-10f, 0x1.38b1f80000000p-7f,
    0x1.47694c0000000p-6f, 0x1.0c183c0000000p-5f, 0x1.812ad80000000p-5f, 0x1.fa3afa0000000p-5f,
    0x1.36800a0000000p-4f, 0x1.676d7c0000000p-4f, 0x1.8b1ba20000000p-4f, 0x1.9debf40000000p-4f,
    0x1.dcc2a80000000p+79f, 0x1.d2e4ca0000000p+93f, 0x1.62a4ca0000000p-31f, 0x1.8000000000000p-144f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.4e7eea0000000p-12f,
    0x1.4df8b20000000p-11f, 0x1.f538260000000p-11f, 0x1.4e3bce0000000p-10f, 0x1.a1db880000000p-10f,
    0x1.f538260000000p-10f, 0x1.246bf00000000p-9f, 0x1.4e3bce0000000p-9f, 0x1.780baa0000000p-9f,
    0x1.a1b9fa0000000p-9f, 0x1.cb89d60000000p-9f, 0x1.f559b40000000p-9f, 0x1.0f84020000000p-8f,
    0x1.246bf00000000p-8f, 0x1.3953de0000000p-8f, 0x1.4e3bce0000000p-8f, 0x1.6312f40000000p-8f,
    0x1.77fae40000000p-8f, 0x1.8ce2d20000000p-8f, 0x1.a1cac00000000p-8f, 0x1.b6a1e80000000p-8f,
    0x1.cb89d60000000p-8f, 0x1.e071c60000000p-8f, 0x1.f548ec0000000p-8f, 0x1.05186e0000000p-7f,
    0x1.0f8c640000000p-7f, 0x1.1a005c0000000p-7f, 0x1.2474540000000p-7f, 0x1.2edfe80000000p-7f,
    0x1.3953de0000000p-7f, 0x1.43c7d60000000p-7f, 0x1.4e3bce0000000p-7f, 0x1.58afc40000000p-7f,
    0x1.631b580000000p-7f, 0x1.6d8f500000000p-7f, 0x1.7803460000000p-7f, 0x1.82773e0000000p-7f,
    0x1.8ceb360000000p-7f, 0x1.975f2c0000000p-7f, 0x1.a1d3240000000p-7f, 0x1.ac4f7e0000000p-7f,
    0x1.b6c3760000000p-7f, 0x1.c1376e0000000p-7f, 0x1.cbb3c80000000p-7f, 0x1.d627c00000000p-7f,
    0x1.e0a41a0000000p-7f, 0x1.eb20740000000p-7f, 0x1.f5946c0000000p-7f, 0x1.0008640000000p-6f,
    0x1.054ac20000000p-6f, 0x1.0a88f00000000p-6f, 0x1.0fcb500000000p-6f, 0x1.150dae0000000p-6f,
    0x1.1a500e0000000p-6f, 0x1.1f926c0000000p-6f, 0x1.24d8fe0000000p-6f, 0x1.2a1f8e0000000p-6f,
    0x1.2f66200000000p-6f, 0x1.34b0e20000000p-6f, 0x1.39ffd60000000p-6f, 0x1.3f4a980000000p-6f,
    0x1.449dbe0000000p-6f, 0x1.49ecb40000000p-6f, 0x1.4f440a0000000p-6f, 0x1.549b620000000p-6f,
    0x1.59f6ec0000000p-6f, 0x1.5f52760000000p-6f, 0x1.64b6620000000p-6f, 0x1.6a1a500000000p-6f,
    0x1.6f826e0000000p-6f, 0x1.74f2f20000000p-6f, 0x1.7a63740000000p-6f, 0x1.7fdc5a0000000p-6f,
    0x1.8559700000000p-6f, 0x1.8adaba0000000p-6f, 0x1.9064660000000p-6f, 0x1.95f2460000000p-6f,
    0x1.9b88880000000p-6f, 0x1.a1272c0000000p-6f, 0x1.a6ca040000000p-6f, 0x1.ac79700000000p-6f,
    0x1.b231400000000p-6f, 0x1.b7f1740000000p-6f, 0x1.bdba0a0000000p-6f, 0x1.c393680000000p-6f,
    0x1.c970f80000000p-6f, 0x1.cf5f4e0000000p-6f, 0x1.d55a3a0000000p-6f, 0x1.db61bc0000000p-6f,
    0x1.e175d20000000p-6f, 0x1.e79aae0000000p-6f, 0x1.edd0520000000p-6f, 0x1.f416be0000000p-6f,
    0x1.fa72220000000p-6f, 0x1.006f260000000p-5f, 0x1.03ada00000000p-5f, 0x1.06f8ae0000000p-5f,
    0x1.0a4e380000000p-5f, 0x1.0dae3e0000000p-5f, 0x1.111ada0000000p-5f, 0x1.1496240000000p-5f,
    0x1.181e040000000p-5f, 0x1.1bb2780000000p-5f, 0x1.1f57b40000000p-5f, 0x1.230db60000000p-5f,
    0x1.26d2680000000p-5f, 0x1.2aa7de0000000p-5f, 0x1.2e90360000000p-5f, 0x1.328d860000000p-5f,
    0x1.369b9e0000000p-5f, 0x1.3ac0c60000000p-5f, 0x1.3efae80000000p-5f, 0x1.434a020000000p-5f,
    0x1.47b2460000000p-5f, 0x1.4c33b60000000p-5f, 0x1.50d0680000000p-5f, 0x1.5586440000000p-5f,
    0x1.5a597e0000000p-5f, 0x1.5f4a120000000p-5f, 0x1.6458040000000p-5f, 0x1.6987840000000p-5f,
    0x1.6ed8900000000p-5f, 0x1.744b2c0000000p-5f, 0x1.79e3860000000p-5f, 0x1.7fa1a00000000p-5f,
    0x1.8587940000000p-5f, 0x1.8b95600000000p-5f, 0x1.91cd1c0000000p-5f, 0x1.9832fc0000000p-5f,
    0x1.9ec7000000000p-5f, 0x1.a589260000000p-5f, 0x1.ac7fba0000000p-5f, 0x1.b3a8a40000000p-5f,
    0x1.bb05fa0000000p-5f, 0x1.c29e0a0000000p-5f, 0x1.ca6ca00000000p-5f, 0x1.d27a200000000p-5f,
    0x1.dac4720000000p-5f, 0x1.e34fc60000000p-5f, 0x1.ec1e360000000p-5f, 0x1.f531dc0000000p-5f,
    0x1.fe8cce0000000p-5f, 0x1.0419a00000000p-4f, 0x1.0913a40000000p-4f, 0x1.0e35820000000p-4f,
    0x1.1380460000000p-4f, 0x1.18f6060000000p-4f, 0x1.1e98dc0000000p-4f, 0x1.2468ca0000000p-4f,
    0x1.2a67e80000000p-4f, 0x1.30984e0000000p-4f, 0x1.36fc160000000p-4f, 0x1.3d933e0000000p-4f,
    0x1.4460ee0000000p-4f, 0x1.4b66300000000p-4f, 0x1.52a62a0000000p-4f, 0x1.5a20de0000000p-4f,
    0x1.61d96e0000000p-4f, 0x1.69d1f60000000p-4f, 0x1.720b800000000p-4f, 0x1.7a89340000000p-4f,
    0x1.834c1a0000000p-4f, 0x1.8c575c0000000p-4f, 0x1.95ad100000000p-4f, 0x1.9f4f500000000p-4f,
    0x1.a940360000000p-4f, 0x1.b382e40000000p-4f, 0x1.be19760000000p-4f, 0x1.c906040000000p-4f,
    0x1.d44bb20000000p-4f, 0x1.dfeda60000000p-4f, 0x1.ebecee0000000p-4f, 0x1.f84ec60000000p-4f,
    0x1.0289980000000p-3f, 0x1.091fb40000000p-3f, 0x1.0feac40000000p-3f, 0x1.16ec5c0000000p-3f,
    0x1.1e25840000000p-3f, 0x1.2598e20000000p-3f, 0x1.2d477c0000000p-3f, 0x1.3532e80000000p-3f,
    0x1.3d5d3e0000000p-3f, 0x1.45c8100000000p-3f, 0x1.4e74f20000000p-3f, 0x1.5765fe0000000p-3f,
    0x1.609d4a0000000p-3f, 0x1.6a1be20000000p-3f, 0x1.73e4680000000p-3f, 0x1.7df8f40000000p-3f,
    0x1.885b9e0000000p-3f, 0x1.930d740000000p-3f, 0x1.9e121e0000000p-3f, 0x1.a96aae0000000p-3f,
    0x1.b519380000000p-3f, 0x1.c120e20000000p-3f, 0x1.cd83c60000000p-3f, 0x1.da43780000000p-3f,
    0x1.e763a20000000p-3f, 0x1.f4e5500000000p-3f, 0x1.0166160000000p-2f, 0x1.088d2a0000000p-2f,
    0x1.0fe9320000000p-2f, 0x1.177b7c0000000p-2f, 0x1.1f455a0000000p-2f, 0x1.27481c0000000p-2f,
    0x1.2f85940000000p-2f, 0x1.37fed20000000p-2f, 0x1.40b5240000000p-2f, 0x1.49aaa40000000p-2f,
    0x1.52e05c0000000p-2f, 0x1.5c58260000000p-2f, 0x1.66134c0000000p-2f, 0x1.7013660000000p-2f,
    0x1.7a5a8a0000000p-2f, 0x1.84ea080000000p-2f, 0x1.8fc3720000000p-2f, 0x1.9ae8e20000000p-2f,
    0x1.a65c2e0000000p-2f, 0x1.b21ea40000000p-2f, 0x1.be32a00000000p-2f, 0x1.ca99b60000000p-2f,
    0x1.d755bc0000000p-2f, 0x1.e4690e0000000p-2f, 0x1.f1d53c0000000p-2f, 0x1.ff9c620000000p-2f,
    0x1.06e04c0000000p-1f, 0x1.0e221c0000000p-1f, 0x1.15946c0000000p-1f, 0x1.1d38680000000p-1f,
    0x1.250f620000000p-1f, 0x1.2d1a220000000p-1f, 0x1.355a180000000p-1f, 0x1.3dd0320000000p-1f,
    0x1.467dbc0000000p-1f, 0x1.4f63e40000000p-1f, 0x1.5883dc0000000p-1f, 0x1.61def00000000p-1f,
    0x1.6b76700000000p-1f, 0x1.754b6a0000000p-1f, 0x1.7f5f4e0000000p-1f, 0x1.89b38e0000000p-1f,
    0x1.9449560000000p-1f, 0x1.9f223a0000000p-1f, 0x1.aa3f460000000p-1f, 0x1.b5a2500000000p-1f,
    0x1.c14c880000000p-1f, 0x1.cd3f5c0000000p-1f, 0x1.d97c5e0000000p-1f, 0x1.e605260000000p-1f,
    0x1.f2db400000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
    0x1.8bbc000000000p-132f, 0x1.0368000000000p-63f, 0x1.0000000000000p-143f, 0x1.8028000000000p-132f,
    0x1.8bdc000000000p-132f, 0x1.0368800000000p-63f, 0x1.c000000000000p-141f, 0x1.8036000000000p-132f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
};

static void update_tone(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    s11 = 0x1.3333340000000p-3f; /* 0x30bdc: vldr s11, [pc, #420] */
    s3 = 0x1.b975520000000p-4f; /* 0x30be0: vldr s3, [pc, #420] */
    s7 = 0x1.2e08260000000p-6f; /* 0x30be4: vldr s7, [pc, #420] */
    s20 = 0x1.d4ad000000000p-4f; /* 0x30be8: vldr s20, [pc, #420] */
    s14 = 0x1.0a127e0000000p-6f; /* 0x30bec: vldr s14, [pc, #420] */
    s18 = 0x1.4b2e120000000p-5f; /* 0x30bf0: vldr s18, [pc, #420] */
    s23 = 0x1.14beb40000000p-5f; /* 0x30bf4: vldr s23, [pc, #420] */
    s21 = 0x1.3764d60000000p-3f; /* 0x30bf8: vldr s21, [pc, #420] */
    s22 = 0x1.2ef3400000000p-3f; /* 0x30bfc: vldr s22, [pc, #420] */
    s19 = 0x1.aa994c0000000p-5f; /* 0x30c00: vldr s19, [pc, #420] */
    s12 = 0x1.235e320000000p+1f; /* 0x30c04: vldr s12, [pc, #420] */
    s16 = 0x1.15bd620000000p+1f; /* 0x30c08: vldr s16, [pc, #420] */
    s24 = 0x1.88d3080000000p-5f; /* 0x30c0c: vldr s24, [pc, #420] */
    s25 = 0x1.1973860000000p+0f; /* 0x30c10: vldr s25, [pc, #420] */
    s4 = 0x1.449eb00000000p-5f; /* 0x30c14: vldr s4, [pc, #420] */
    s28 = 0x1.73463c0000000p+1f; /* 0x30c18: vldr s28, [pc, #420] */
    s2 = 0x1.8ebc1a0000000p-7f; /* 0x30c1c: vldr s2, [pc, #420] */
    s8 = 0x1.96a94c0000000p-1f; /* 0x30c20: vldr s8, [pc, #420] */
    s17 = 0x1.6026200000000p-1f; /* 0x30c24: vldr s17, [pc, #420] */
    s13 = 3.000000e+00f; /* 0x30c28: vmov.f32 s13, #3.000000e+00 */
    s26 = 0x1.be5d9e0000000p-7f; /* 0x30c2c: vldr s26, [pc, #416] */
    s27 = 0x1.8c71de0000000p+1f; /* 0x30c30: vldr s27, [pc, #416] */
    s29 = 0x1.38b6540000000p-5f; /* 0x30c34: vldr s29, [pc, #416] */
    s30 = 0x1.ce38980000000p-1f; /* 0x30c38: vldr s30, [pc, #416] */
    s9 = 0x1.99999a0000000p-5f; /* 0x30c3c: vldr s9, [pc, #416] */
    s10 = 0x1.45543e0000000p-5f; /* 0x30c40: vldr s10, [pc, #416] */
    s15 = 0x1.d2304e0000000p-4f; /* 0x30c44: vldr s15, [pc, #416] */
    s31 = 0x1.bc62360000000p-4f; /* 0x30c48: vldr s31, [pc, #416] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x30c4c: ldr r0, [pc, #0x1a0] */
    s0 = *(float *)(r0 + (28)); /* 0x30c4e: vldr s0, [r0, #28] */
    s1 = *(float *)(r0 + (36)); /* 0x30c52: vldr s1, [r0, #36] */
    s5 = (s0 * s4); /* 0x30c56: vmul.f32 s5, s0, s4 */
    s4 = (s0 * s1); /* 0x30c5a: vmul.f32 s4, s0, s1 */
    s6 = (s0 * s2); /* 0x30c5e: vmul.f32 s6, s0, s2 */
    s3 = (s0 * s3); /* 0x30c62: vmul.f32 s3, s0, s3 */
    s2 = (s4 * s11); /* 0x30c66: vmul.f32 s2, s4, s11 */
    s2 = s2 - (s0 * s20); /* 0x30c6a: vmls.f32 s2, s0, s20 */
    s20 = *(float *)(r0 + (20)); /* 0x30c6e: vldr s20, [r0, #20] */
    s3 = s3 - (s20 * s7); /* 0x30c72: vmls.f32 s3, s20, s7 */
    s5 = s5 - (s20 * s27); /* 0x30c76: vmls.f32 s5, s20, s27 */
    s2 = s2 - (s1 * s21); /* 0x30c7a: vmls.f32 s2, s1, s21 */
    s21 = (s20 * s25); /* 0x30c7e: vmul.f32 s21, s20, s25 */
    s25 = (s20 * s28); /* 0x30c82: vmul.f32 s25, s20, s28 */
    s6 = s6 - (s20 * s30); /* 0x30c86: vmls.f32 s6, s20, s30 */
    s3 = s3 + (s1 * s22); /* 0x30c8a: vmla.f32 s3, s1, s22 */
    s21 = s21 - (s0 * s26); /* 0x30c8e: vmls.f32 s21, s0, s26 */
    s22 = (s20 * s7); /* 0x30c92: vmul.f32 s22, s20, s7 */
    s26 = (s20 * s14); /* 0x30c96: vmul.f32 s26, s20, s14 */
    s7 = (s20 * s0); /* 0x30c9a: vmul.f32 s7, s20, s0 */
    s25 = s25 - (s0 * s29); /* 0x30c9e: vmls.f32 s25, s0, s29 */
    s22 = s22 + (s0 * s18); /* 0x30ca2: vmla.f32 s22, s0, s18 */
    s26 = s26 - (s0 * s23); /* 0x30ca6: vmls.f32 s26, s0, s23 */
    s2 = s2 - (s7 * s12); /* 0x30caa: vmls.f32 s2, s7, s12 */
    s3 = s3 + (s7 * s16); /* 0x30cae: vmla.f32 s3, s7, s16 */
    s21 = s21 + (s7 * s8); /* 0x30cb2: vmla.f32 s21, s7, s8 */
    s5 = s5 - (s7 * s12); /* 0x30cb6: vmls.f32 s5, s7, s12 */
    s22 = s22 + (s1 * s19); /* 0x30cba: vmla.f32 s22, s1, s19 */
    s26 = s26 - (s1 * s24); /* 0x30cbe: vmls.f32 s26, s1, s24 */
    s1 = (s20 * s1); /* 0x30cc2: vmul.f32 s1, s20, s1 */
    s25 = s25 + (s7 * s16); /* 0x30cc6: vmla.f32 s25, s7, s16 */
    s6 = s6 - (s7 * s17); /* 0x30cca: vmls.f32 s6, s7, s17 */
    s0 = (s0 * s0); /* 0x30cce: vmul.f32 s0, s0, s0 */
    s22 = s22 + (s7 * s8); /* 0x30cd2: vmla.f32 s22, s7, s8 */
    s26 = s26 - (s7 * s17); /* 0x30cd6: vmls.f32 s26, s7, s17 */
    s2 = s2 - (s1 * s13); /* 0x30cda: vmls.f32 s2, s1, s13 */
    s3 = s3 + (s1 * s13); /* 0x30cde: vmla.f32 s3, s1, s13 */
    s12 = 0x1.19b8180000000p-5f; /* 0x30ce2: vldr s12, [pc, #272] */
    s7 = 0x1.a9b7320000000p-11f; /* 0x30ce6: vldr s7, [pc, #272] */
    s8 = 0x1.e3403a0000000p-11f; /* 0x30cea: vldr s8, [pc, #272] */
    s13 = 0x1.d4b2940000000p-5f; /* 0x30cee: vldr s13, [pc, #272] */
    s16 = 0x1.4100460000000p-3f; /* 0x30cf2: vldr s16, [pc, #272] */
    s17 = 0x1.246f3e0000000p-3f; /* 0x30cf6: vldr s17, [pc, #272] */
    s2 = s2 - (s20 * s14); /* 0x30cfa: vmls.f32 s2, s20, s14 */
    s14 = (s22 + s1); /* 0x30cfe: vadd.f32 s14, s22, s1 */
    s1 = (s26 - s1); /* 0x30d02: vsub.f32 s1, s26, s1 */
    s3 = s3 - (s4 * s11); /* 0x30d06: vmls.f32 s3, s4, s11 */
    s21 = s21 - (s0 * s10); /* 0x30d0a: vmls.f32 s21, s0, s10 */
    s14 = s14 - (s4 * s9); /* 0x30d0e: vmls.f32 s14, s4, s9 */
    s1 = s1 + (s4 * s9); /* 0x30d12: vmla.f32 s1, s4, s9 */
    s2 = s2 + (s0 * s15); /* 0x30d16: vmla.f32 s2, s0, s15 */
    r0 = (uintptr_t)((uint8_t *)state + 188); /* 0x30d1a: ldr r0, [pc, #0xf4] */
    s3 = s3 - (s0 * s31); /* 0x30d1c: vmls.f32 s3, s0, s31 */
    s5 = s5 + (s0 * s15); /* 0x30d20: vmla.f32 s5, s0, s15 */
    s14 = s14 - (s0 * s10); /* 0x30d24: vmls.f32 s14, s0, s10 */
    s1 = s1 + (s0 * s12); /* 0x30d28: vmla.f32 s1, s0, s12 */
    s25 = s25 - (s0 * s31); /* 0x30d2c: vmls.f32 s25, s0, s31 */
    s6 = s6 + (s0 * s12); /* 0x30d30: vmla.f32 s6, s0, s12 */
    s2 = (s2 - s7); /* 0x30d34: vsub.f32 s2, s2, s7 */
    r1 = r0 - (0x10); /* 0x30d38: sub.w r1, r0, #0x10 */
    s9 = (s14 + s8); /* 0x30d3c: vadd.f32 s9, s14, s8 */
    s3 = (s3 - s8); /* 0x30d40: vsub.f32 s3, s3, s8 */
    s1 = (s1 + s7); /* 0x30d44: vadd.f32 s1, s1, s7 */
    *(float *)(r1 + (0)) = s9; /* 0x30d48: vstr s9, [r1] */
    s11 = 0x1.625c160000000p-5f; /* 0x30d4c: vldr s11, [pc, #188] */
    s0 = (s21 + s13); /* 0x30d50: vadd.f32 s0, s21, s13 */
    *(float *)(r1 + (4)) = s2; /* 0x30d54: vstr s2, [r1, #4] */
    s4 = (s5 - s16); /* 0x30d58: vsub.f32 s4, s5, s16 */
    *(float *)(r1 + (8)) = s3; /* 0x30d5c: vstr s3, [r1, #8] */
    s5 = (s25 + s17); /* 0x30d60: vadd.f32 s5, s25, s17 */
    *(float *)(r1 + (12)) = s1; /* 0x30d64: vstr s1, [r1, #12] */
    s6 = (s6 - s11); /* 0x30d68: vsub.f32 s6, s6, s11 */
    *(float *)(r0 + (0)) = s0; /* 0x30d6c: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x30d70: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s5; /* 0x30d74: vstr s5, [r0, #8] */
    *(float *)(r0 + (12)) = s6; /* 0x30d78: vstr s6, [r0, #12] */
    return; /* 0x30d80: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    uintptr_t r0 = (uintptr_t)knob, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int n = 0, z = 0;
    r4 = *(uint16_t *)(r0 + (0)); /* 0x30286: ldrh r4, [r0] */
    r2 = 0x0; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x30288: movs r2, #0x0 */
    r12 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x3028a: ldr.w r12, [pc, #0x13c] */
    r3 = (uintptr_t)((uint8_t *)state + 0); /* 0x3028e: ldr r3, [pc, #0x13c] */
    r4 = r12 + ((r4 << 2)); /* 0x30290: add.w r4, r12, r4, lsl #2 */
    r5 = (uintptr_t)((const uint8_t *)stock_constants + 1280); /* 0x30294: ldr r5, [pc, #0x13c] */
    r1 = (uintptr_t)((uint8_t *)state + 64); /* 0x30296: ldr r1, [pc, #0x138] */
    s0 = *(float *)(r4 + (0)); /* 0x30298: vldr s0, [r4] */
    *(float *)(r3 + (4)) = s0; /* 0x3029c: vstr s0, [r3, #4] */
    r4 = *(uint16_t *)(r0 + (2)); /* 0x302a0: ldrh r4, [r0, #0x2] */
    r4 = r12 + ((r4 << 2)); /* 0x302a2: add.w r4, r12, r4, lsl #2 */
    s0 = *(float *)(r4 + (0)); /* 0x302a6: vldr s0, [r4] */
    *(float *)(r3 + (12)) = s0; /* 0x302aa: vstr s0, [r3, #12] */
    r4 = *(uint16_t *)(r0 + (4)); /* 0x302ae: ldrh r4, [r0, #0x4] */
    r4 = r5 + ((r4 << 2)); /* 0x302b0: add.w r4, r5, r4, lsl #2 */
    s0 = *(float *)(r4 + (0)); /* 0x302b4: vldr s0, [r4] */
    *(float *)(r3 + (20)) = s0; /* 0x302b8: vstr s0, [r3, #20] */
    r4 = *(uint16_t *)(r0 + (6)); /* 0x302bc: ldrh r4, [r0, #0x6] */
    r4 = r12 + ((r4 << 2)); /* 0x302be: add.w r4, r12, r4, lsl #2 */
    s0 = *(float *)(r4 + (0)); /* 0x302c2: vldr s0, [r4] */
    *(float *)(r3 + (28)) = s0; /* 0x302c6: vstr s0, [r3, #28] */
    r0 = *(uint16_t *)(r0 + (8)); /* 0x302ca: ldrh r0, [r0, #0x8] */
    r0 = r12 + ((r0 << 2)); /* 0x302cc: add.w r0, r12, r0, lsl #2 */
    s0 = *(float *)(r0 + (0)); /* 0x302d0: vldr s0, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 256); /* 0x302d4: ldr r0, [pc, #0x100] */
    *(float *)(r3 + (36)) = s0; /* 0x302d6: vstr s0, [r3, #36] */
    *(ScalarWord *)(r1 + (12)) = r2; /* 0x302da: str r2, [r1, #0xc] */
    *(ScalarWord *)(r1 + (16)) = r2; /* 0x302dc: str r2, [r1, #0x10] */
    *(ScalarWord *)(r1 + (20)) = r2; /* 0x302de: str r2, [r1, #0x14] */
    *(ScalarWord *)(r1 + (24)) = r2; /* 0x302e0: str r2, [r1, #0x18] */
    *(ScalarWord *)(r1 + (28)) = r2; /* 0x302e2: str r2, [r1, #0x1c] */
    *(ScalarWord *)(r1 + (32)) = r2; /* 0x302e4: str r2, [r1, #0x20] */
    *(ScalarWord *)(r1 + (48)) = r2; /* 0x302e6: str r2, [r1, #0x30] */
    *(ScalarWord *)(r1 + (52)) = r2; /* 0x302e8: str r2, [r1, #0x34] */
    *(ScalarWord *)(r1 + (56)) = r2; /* 0x302ea: str r2, [r1, #0x38] */
    *(ScalarWord *)(r1 + (60)) = r2; /* 0x302ec: str r2, [r1, #0x3c] */
    *(ScalarWord *)(r1 + (64)) = r2; /* 0x302ee: str r2, [r1, #0x40] */
    *(ScalarWord *)(r1 + (68)) = r2; /* 0x302f0: str r2, [r1, #0x44] */
    *(ScalarWord *)(r1 + (84)) = r2; /* 0x302f2: str r2, [r1, #0x54] */
    *(ScalarWord *)(r1 + (88)) = r2; /* 0x302f4: str r2, [r1, #0x58] */
    *(ScalarWord *)(r1 + (92)) = r2; /* 0x302f6: str r2, [r1, #0x5c] */
    *(ScalarWord *)(r1 + (96)) = r2; /* 0x302f8: str r2, [r1, #0x60] */
    *(ScalarWord *)(r1 + (100)) = r2; /* 0x302fa: str r2, [r1, #0x64] */
    *(ScalarWord *)(r1 + (104)) = r2; /* 0x302fc: str r2, [r1, #0x68] */
    *(ScalarWord *)(r1 + (140)) = r2; /* 0x302fe: str.w r2, [r1, #0x8c] */
    *(ScalarWord *)(r1 + (144)) = r2; /* 0x30302: str.w r2, [r1, #0x90] */
    *(ScalarWord *)(r1 + (148)) = r2; /* 0x30306: str.w r2, [r1, #0x94] */
    *(ScalarWord *)(r1 + (152)) = r2; /* 0x3030a: str.w r2, [r1, #0x98] */
    *(ScalarWord *)(r1 + (156)) = r2; /* 0x3030e: str.w r2, [r1, #0x9c] */
    *(ScalarWord *)(r1 + (160)) = r2; /* 0x30312: str.w r2, [r1, #0xa0] */
    *(ScalarWord *)(r1 + (164)) = r2; /* 0x30316: str.w r2, [r1, #0xa4] */
    *(ScalarWord *)(r1 + (168)) = r2; /* 0x3031a: str.w r2, [r1, #0xa8] */
    *(ScalarWord *)(r1 + (172)) = r2; /* 0x3031e: str.w r2, [r1, #0xac] */
    *(ScalarWord *)(r1 + (176)) = r2; /* 0x30322: str.w r2, [r1, #0xb0] */
    *(ScalarWord *)(r1 + (180)) = r2; /* 0x30326: str.w r2, [r1, #0xb4] */
    *(ScalarWord *)(r1 + (184)) = r2; /* 0x3032a: str.w r2, [r1, #0xb8] */
    *(ScalarWord *)(r1 + (188)) = r2; /* 0x3032e: str.w r2, [r1, #0xbc] */
    r1 = 0xa0; z = r1 == 0; n = (int32_t)r1 < 0; /* 0x30332: movs r1, #0xa0 */
    memset((void *)r0, 0, r1); /* 0x30334: bl 0x3012c <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x12c> */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x30338: ldr r0, [pc, #0x94] */
    s1 = 0x1.8e9d1c0000000p-2f; /* 0x3033a: vldr s1, [pc, #164] */
    r3 = (uintptr_t)((uint8_t *)state + 40); /* 0x3033e: ldr r3, [pc, #0xb0] */
    r1 = r0 + (0x24); /* 0x30340: add.w r1, r0, #0x24 */
    s2 = -0x1.8db8ba0000000p-1f; /* 0x30344: vldr s2, [pc, #156] */
    s3 = 0x1.8cd4da0000000p-2f; /* 0x30348: vldr s3, [pc, #156] */
    *(float *)(r0 + (0)) = s1; /* 0x3034c: vstr s1, [r0] */
    s4 = -0x1.fb5db80000000p+0f; /* 0x30350: vldr s4, [pc, #152] */
    *(float *)(r0 + (4)) = s2; /* 0x30354: vstr s2, [r0, #4] */
    s5 = 0x1.f6ce860000000p-1f; /* 0x30358: vldr s5, [pc, #152] */
    *(float *)(r0 + (8)) = s3; /* 0x3035c: vstr s3, [r0, #8] */
    s0 = 0x1.8db8ba0000000p-1f; /* 0x30360: vldr s0, [pc, #120] */
    *(float *)(r3 + (0)) = s4; /* 0x30364: vstr s4, [r3] */
    s6 = -0x1.2b819e0000000p-1f; /* 0x30368: vldr s6, [pc, #140] */
    *(float *)(r3 + (4)) = s5; /* 0x3036c: vstr s5, [r3, #4] */
    s7 = 0x1.0ed22a0000000p-5f; /* 0x30370: vldr s7, [pc, #136] */
    *(float *)(r1 + (0)) = s0; /* 0x30374: vstr s0, [r1] */
    s8 = -0x1.e89bde0000000p-2f; /* 0x30378: vldr s8, [pc, #132] */
    *(float *)(r1 + (4)) = s6; /* 0x3037c: vstr s6, [r1, #4] */
    r12 = r3 + (0x8); /* 0x30380: add.w r12, r3, #0x8 */
    s9 = 0x1.31564e0000000p-6f; /* 0x30384: vldr s9, [pc, #124] */
    *(float *)(r1 + (8)) = s7; /* 0x30388: vstr s7, [r1, #8] */
    *(float *)(r12 + (0)) = s8; /* 0x3038c: vstr s8, [r12] */
    r2 = r0 + (0x48); /* 0x30390: add.w r2, r0, #0x48 */
    s10 = 0x1.9d72f20000000p-2f; /* 0x30394: vldr s10, [pc, #112] */
    *(float *)(r12 + (4)) = s9; /* 0x30398: vstr s9, [r12, #4] */
    s11 = 0x1.c595a00000000p-6f; /* 0x3039c: vldr s11, [pc, #108] */
    *(float *)(r2 + (0)) = s0; /* 0x303a0: vstr s0, [r2] */
    s12 = -0x1.dbb1180000000p-1f; /* 0x303a4: vldr s12, [pc, #104] */
    *(float *)(r2 + (4)) = s10; /* 0x303a8: vstr s10, [r2, #4] */
    r4 = r3 + (0x10); /* 0x303ac: add.w r4, r3, #0x10 */
    s13 = 0x1.042cec0000000p-3f; /* 0x303b0: vldr s13, [pc, #96] */
    *(float *)(r2 + (8)) = s11; /* 0x303b4: vstr s11, [r2, #8] */
    *(float *)(r4 + (0)) = s12; /* 0x303b8: vstr s12, [r4] */
    *(float *)(r4 + (4)) = s13; /* 0x303bc: vstr s13, [r4, #4] */
    update_tone(); return; /* 0x303c4: b.w 0x30bd8 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0xbd8> */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    uintptr_t r0 = (uintptr_t)data, r1 = count, r10 = 0, r11 = 0, r2 = (uintptr_t)knob, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    _Alignas(8) float scratch[4];
    sp = (uintptr_t)scratch;
    flags_sub(r1, 0x0, &n, &z, &c, &v); r9 = r1 - (0x0); /* 0x3041c: subs.w r9, r1, #0x0 */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x30426: ldrh r1, [r2] */
    r0 = (uintptr_t)((const uint8_t *)stock_constants + 0); /* 0x30428: ldr r0, [pc, #0x3f4] */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x3042a: ldr r5, [pc, #0x3f8] */
    r4 = 0x0; /* 0x3042c: mov.w r4, #0x0 */
    r1 = r0 + ((r1 << 2)); /* 0x30430: add.w r1, r0, r1, lsl #2 */
    r10 = (uintptr_t)on; /* 0x30434: ldr.w r10, [sp, #0x88] */
    r3 = (uintptr_t)((const uint8_t *)stock_constants + 1280); /* 0x30438: ldr r3, [pc, #0x3ec] */
    s0 = *(float *)(r1 + (0)); /* 0x3043a: vldr s0, [r1] */
    *(float *)(r5 + (0)) = s0; /* 0x3043e: vstr s0, [r5] */
    r1 = *(uint16_t *)(r2 + (2)); /* 0x30442: ldrh r1, [r2, #0x2] */
    r1 = r0 + ((r1 << 2)); /* 0x30444: add.w r1, r0, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30448: vldr s0, [r1] */
    *(float *)(r5 + (8)) = s0; /* 0x3044c: vstr s0, [r5, #8] */
    r1 = *(uint16_t *)(r2 + (4)); /* 0x30450: ldrh r1, [r2, #0x4] */
    r1 = r3 + ((r1 << 2)); /* 0x30452: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30456: vldr s0, [r1] */
    *(float *)(r5 + (16)) = s0; /* 0x3045a: vstr s0, [r5, #16] */
    r1 = *(uint16_t *)(r2 + (6)); /* 0x3045e: ldrh r1, [r2, #0x6] */
    r1 = r0 + ((r1 << 2)); /* 0x30460: add.w r1, r0, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30464: vldr s0, [r1] */
    *(float *)(r5 + (24)) = s0; /* 0x30468: vstr s0, [r5, #24] */
    r1 = *(uint16_t *)(r2 + (8)); /* 0x3046c: ldrh r1, [r2, #0x8] */
    r0 = r0 + ((r1 << 2)); /* 0x3046e: add.w r0, r0, r1, lsl #2 */
    s0 = *(float *)(r0 + (0)); /* 0x30472: vldr s0, [r0] */
    *(float *)(r5 + (32)) = s0; /* 0x30476: vstr s0, [r5, #32] */
    if (z || n != v) { return; } /* 0x30484: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    r0 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x30488: ldr r0, [pc, #0x3a0] */
    s31 = 0x1.a36e2e0000000p-14f; /* 0x3048a: vldr s31, [pc, #932] */
    r1 = r0 + (0x28); /* 0x3048e: add.w r1, r0, #0x28 */
    *(ScalarWord *)(sp + (12)) = r1; /* 0x30492: str r1, [sp, #0xc] */
    flags_add(r1, 0x14, &n, &z, &c, &v); r1 = r1 + (0x14); /* 0x30494: adds r1, #0x14 */
    *(ScalarWord *)(sp + (8)) = r1; /* 0x30496: str r1, [sp, #0x8] */
    flags_add(r1, 0x14, &n, &z, &c, &v); r1 = r1 + (0x14); /* 0x30498: adds r1, #0x14 */
    *(ScalarWord *)(sp + (4)) = r1; /* 0x3049a: str r1, [sp, #0x4] */
    flags_add(r1, 0x14, &n, &z, &c, &v); r1 = r1 + (0x14); /* 0x3049c: adds r1, #0x14 */
    *(ScalarWord *)(sp + (0)) = r1; /* 0x3049e: str r1, [sp] */
    r11 = r0 + (0x78); /* 0x304a0: add.w r11, r0, #0x78 */
    r7 = r0 + (0x8c); /* 0x304a4: add.w r7, r0, #0x8c */
L304a8:
    s0 = *(float *)(r5 + (4)); /* 0x304a8: vldr s0, [r5, #4] */
    s1 = *(float *)(r5 + (0)); /* 0x304ac: vldr s1, [r5] */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x304b0: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x304b4: vmrs APSR_nzcv, fpscr */
    if (z) { goto L304e2; } /* 0x304b8: beq 0x304e2 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x4e2> */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x304ba: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x304be: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L304d4; } /* 0x304c2: ble 0x304d4 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x4d4> */
    s0 = (s0 + s31); /* 0x304c4: vadd.f32 s0, s0, s31 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x304c8: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x304cc: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L304e6; } /* 0x304d0: ble 0x304e6 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x4e6> */
    goto L304e2; /* 0x304d2: b 0x304e2 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x4e2> */
L304d4:
    s0 = (s0 - s31); /* 0x304d4: vsub.f32 s0, s0, s31 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x304d8: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x304dc: vmrs APSR_nzcv, fpscr */
    if (c) { goto L304e6; } /* 0x304e0: bhs 0x304e6 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x4e6> */
L304e2:
    s0 = s1; /* 0x304e2: vmov.f32 s0, s1 */
L304e6:
    *(float *)(r5 + (4)) = s0; /* 0x304e6: vstr s0, [r5, #4] */
    s0 = *(float *)(r5 + (12)); /* 0x304ea: vldr s0, [r5, #12] */
    s1 = *(float *)(r5 + (8)); /* 0x304ee: vldr s1, [r5, #8] */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x304f2: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x304f6: vmrs APSR_nzcv, fpscr */
    if (z) { goto L30524; } /* 0x304fa: beq 0x30524 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x524> */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x304fc: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30500: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30516; } /* 0x30504: ble 0x30516 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x516> */
    s0 = (s0 + s31); /* 0x30506: vadd.f32 s0, s0, s31 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x3050a: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3050e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30528; } /* 0x30512: ble 0x30528 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x528> */
    goto L30524; /* 0x30514: b 0x30524 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x524> */
L30516:
    s0 = (s0 - s31); /* 0x30516: vsub.f32 s0, s0, s31 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x3051a: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3051e: vmrs APSR_nzcv, fpscr */
    if (c) { goto L30528; } /* 0x30522: bhs 0x30528 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x528> */
L30524:
    s0 = s1; /* 0x30524: vmov.f32 s0, s1 */
L30528:
    *(float *)(r5 + (12)) = s0; /* 0x30528: vstr s0, [r5, #12] */
    s0 = *(float *)(r5 + (36)); /* 0x3052c: vldr s0, [r5, #36] */
    s1 = *(float *)(r5 + (32)); /* 0x30530: vldr s1, [r5, #32] */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x30534: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30538: vmrs APSR_nzcv, fpscr */
    if (z) { goto L30566; } /* 0x3053c: beq 0x30566 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x566> */
    fn = s1 < s0; fz = s1 == s0; fv = (s1 != s1) || (s0 != s0); fc = s1 >= s0 || fv; /* 0x3053e: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30542: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30558; } /* 0x30546: ble 0x30558 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x558> */
    s0 = (s0 + s31); /* 0x30548: vadd.f32 s0, s0, s31 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x3054c: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30550: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3056a; } /* 0x30554: ble 0x3056a <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x56a> */
    goto L30566; /* 0x30556: b 0x30566 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x566> */
L30558:
    s0 = (s0 - s31); /* 0x30558: vsub.f32 s0, s0, s31 */
    fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; /* 0x3055c: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30560: vmrs APSR_nzcv, fpscr */
    if (c) { goto L3056a; } /* 0x30564: bhs 0x3056a <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x56a> */
L30566:
    s0 = s1; /* 0x30566: vmov.f32 s0, s1 */
L3056a:
    *(float *)(r5 + (36)) = s0; /* 0x3056a: vstr s0, [r5, #36] */
    r0 = *(uint8_t *)(r10 + (0)); /* 0x3056e: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x30572: cmp r0, #0x0 */
    if (z) { goto L30bb8; } /* 0x30574: beq.w 0x30bb8 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0xbb8> */
    r0 = (uintptr_t)data; /* 0x30578: ldr r0, [sp, #0x54] */
    s3 = *(float *)(r5 + (20)); /* 0x3057a: vldr s3, [r5, #20] */
    s2 = *(float *)(r5 + (16)); /* 0x3057e: vldr s2, [r5, #16] */
    r8 = r0 + ((r4 << 2)); /* 0x30582: add.w r8, r0, r4, lsl #2 */
    s16 = *(float *)(r8 + (0)); /* 0x30586: vldr s16, [r8] */
    fn = s3 < s2; fz = s3 == s2; fv = (s3 != s3) || (s2 != s2); fc = s3 >= s2 || fv; /* 0x3058a: vcmp.f32 s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3058e: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L305b0; } /* 0x30592: bne 0x305b0 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x5b0> */
    s4 = *(float *)(r5 + (28)); /* 0x30594: vldr s4, [r5, #28] */
    s3 = *(float *)(r5 + (24)); /* 0x30598: vldr s3, [r5, #24] */
    fn = s4 < s3; fz = s4 == s3; fv = (s4 != s4) || (s3 != s3); fc = s4 >= s3 || fv; /* 0x3059c: vcmp.f32 s4, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x305a0: vmrs APSR_nzcv, fpscr */
    if (z) { fn = s0 < s1; fz = s0 == s1; fv = (s0 != s0) || (s1 != s1); fc = s0 >= s1 || fv; } /* 0x305a6: vcmpeq.f32 s0, s1 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x305aa: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L305c0; } /* 0x305ae: beq 0x305c0 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x5c0> */
L305b0:
    *(float *)(r5 + (20)) = s2; /* 0x305b0: vstr s2, [r5, #20] */
    s0 = *(float *)(r5 + (24)); /* 0x305b4: vldr s0, [r5, #24] */
    *(float *)(r5 + (28)) = s0; /* 0x305b8: vstr s0, [r5, #28] */
    update_tone(); /* 0x305bc: bl 0x30bd8 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0xbd8> */
L305c0:
    s0 = 0x1.1800000000000p+6f; /* 0x305c0: vldr s0, [pc, #624] */
    s1 = *(float *)(r5 + (4)); /* 0x305c4: vldr s1, [r5, #4] */
    s2 = (s16 * s0); /* 0x305c8: vmul.f32 s2, s16, s0 */
    s0 = 0x1.6666660000000p-1f; /* 0x305cc: vldr s0, [pc, #616] */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x305d0: ldr r0, [pc, #0x268] */
    r3 = (uintptr_t)((uint8_t *)state + 40); /* 0x305d2: ldr r3, [pc, #0x26c] */
    s1 = (s2 * s1); /* 0x305d4: vmul.f32 s1, s2, s1 */
    r2 = r0 - (0xc); /* 0x305d8: sub.w r2, r0, #0xc */
    r1 = r0 + (0xc); /* 0x305dc: add.w r1, r0, #0xc */
    s1 = (s1 * s0); /* 0x305e0: vmul.f32 s1, s1, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x305e4: vstr s1, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x305e8: vldr s0, [r2] */
    s3 = *(float *)(r2 + (4)); /* 0x305ec: vldr s3, [r2, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x305f0: vldr s2, [r0, #4] */
    s0 = (s1 * s0); /* 0x305f4: vmul.f32 s0, s1, s0 */
    s5 = *(float *)(r2 + (8)); /* 0x305f8: vldr s5, [r2, #8] */
    s4 = *(float *)(r0 + (8)); /* 0x305fc: vldr s4, [r0, #8] */
    s6 = *(float *)(r3 + (0)); /* 0x30600: vldr s6, [r3] */
    s0 = s0 + (s2 * s3); /* 0x30604: vmla.f32 s0, s2, s3 */
    s3 = *(float *)(r1 + (4)); /* 0x30608: vldr s3, [r1, #4] */
    r2 = r0 + (0x24); /* 0x3060c: add.w r2, r0, #0x24 */
    s0 = s0 + (s4 * s5); /* 0x30610: vmla.f32 s0, s4, s5 */
    s5 = *(float *)(r3 + (4)); /* 0x30614: vldr s5, [r3, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x30618: vldr s4, [r1, #8] */
    r3 = r0 + (0x18); /* 0x3061c: add.w r3, r0, #0x18 */
    s0 = s0 - (s3 * s6); /* 0x30620: vmls.f32 s0, s3, s6 */
    s0 = s0 - (s4 * s5); /* 0x30624: vmls.f32 s0, s4, s5 */
    *(float *)(r1 + (0)) = s0; /* 0x30628: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s2; /* 0x3062c: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x30630: vstr s1, [r0, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x30634: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x30638: vstr s0, [r1, #4] */
    *(float *)(r2 + (0)) = s0; /* 0x3063c: vstr s0, [r2] */
    s1 = *(float *)(r3 + (0)); /* 0x30640: vldr s1, [r3] */
    s2 = *(float *)(r3 + (4)); /* 0x30644: vldr s2, [r3, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x30648: vldr s3, [r2, #4] */
    s1 = (s0 * s1); /* 0x3064c: vmul.f32 s1, s0, s1 */
    s6 = *(float *)(r3 + (8)); /* 0x30650: vldr s6, [r3, #8] */
    s4 = *(float *)(r2 + (8)); /* 0x30654: vldr s4, [r2, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 48); /* 0x30658: ldr r1, [pc, #0x1e8] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x3065a: adds r0, #0x30 */
    s1 = s1 + (s3 * s2); /* 0x3065c: vmla.f32 s1, s3, s2 */
    s2 = *(float *)(r0 + (4)); /* 0x30660: vldr s2, [r0, #4] */
    s5 = *(float *)(r1 + (0)); /* 0x30664: vldr s5, [r1] */
    r3 = r0 + (0xc); /* 0x30668: add.w r3, r0, #0xc */
    s1 = s1 + (s4 * s6); /* 0x3066c: vmla.f32 s1, s4, s6 */
    s6 = *(float *)(r1 + (4)); /* 0x30670: vldr s6, [r1, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x30674: vldr s4, [r0, #8] */
    r1 = r0 + (0x18); /* 0x30678: add.w r1, r0, #0x18 */
    s1 = s1 - (s2 * s5); /* 0x3067c: vmls.f32 s1, s2, s5 */
    s1 = s1 - (s4 * s6); /* 0x30680: vmls.f32 s1, s4, s6 */
    *(float *)(r0 + (0)) = s1; /* 0x30684: vstr s1, [r0] */
    *(float *)(r2 + (8)) = s3; /* 0x30688: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x3068c: vstr s0, [r2, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x30690: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x30694: vstr s1, [r0, #4] */
    *(float *)(r1 + (0)) = s1; /* 0x30698: vstr s1, [r1] */
    s0 = *(float *)(r3 + (0)); /* 0x3069c: vldr s0, [r3] */
    s3 = *(float *)(r3 + (4)); /* 0x306a0: vldr s3, [r3, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x306a4: vldr s2, [r1, #4] */
    s0 = (s1 * s0); /* 0x306a8: vmul.f32 s0, s1, s0 */
    s5 = *(float *)(r3 + (8)); /* 0x306ac: vldr s5, [r3, #8] */
    s4 = *(float *)(r1 + (8)); /* 0x306b0: vldr s4, [r1, #8] */
    r2 = r0 + (0x24); /* 0x306b4: add.w r2, r0, #0x24 */
    r0 = (uintptr_t)((uint8_t *)state + 56); /* 0x306b8: ldr r0, [pc, #0x18c] */
    s0 = s0 + (s2 * s3); /* 0x306ba: vmla.f32 s0, s2, s3 */
    s3 = *(float *)(r2 + (4)); /* 0x306be: vldr s3, [r2, #4] */
    s6 = *(float *)(r0 + (0)); /* 0x306c2: vldr s6, [r0] */
    s0 = s0 + (s4 * s5); /* 0x306c6: vmla.f32 s0, s4, s5 */
    s5 = *(float *)(r0 + (4)); /* 0x306ca: vldr s5, [r0, #4] */
    s4 = *(float *)(r2 + (8)); /* 0x306ce: vldr s4, [r2, #8] */
    r0 = r1 + (0x58); /* 0x306d2: add.w r0, r1, #0x58 */
    s0 = s0 - (s3 * s6); /* 0x306d6: vmls.f32 s0, s3, s6 */
    s0 = s0 - (s4 * s5); /* 0x306da: vmls.f32 s0, s4, s5 */
    *(float *)(r2 + (0)) = s0; /* 0x306de: vstr s0, [r2] */
    *(float *)(r1 + (8)) = s2; /* 0x306e2: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x306e6: vstr s1, [r1, #4] */
    *(float *)(r2 + (8)) = s3; /* 0x306ea: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x306ee: vstr s0, [r2, #4] */
    s1 = *(float *)(r0 + (12)); /* 0x306f2: vldr s1, [r0, #12] */
    r6 = r0 + (0x14); /* 0x306f6: add.w r6, r0, #0x14 */
    *(float *)(r0 + (16)) = s1; /* 0x306fa: vstr s1, [r0, #16] */
    s1 = *(float *)(r0 + (8)); /* 0x306fe: vldr s1, [r0, #8] */
    *(float *)(r0 + (12)) = s1; /* 0x30702: vstr s1, [r0, #12] */
    s1 = *(float *)(r0 + (4)); /* 0x30706: vldr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x3070a: vstr s1, [r0, #8] */
    s1 = *(float *)(r0 + (0)); /* 0x3070e: vldr s1, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x30712: vstr s1, [r0, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x30716: vstr s0, [r0] */
    s5 = 0x1.f7e9100000000p-1f; /* 0x3071a: vldr s5, [pc, #304] */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 1024); /* 0x3071e: ldr r1, [pc, #0x10c] */
    s3 = *(float *)(r0 + (0)); /* 0x30720: vldr s3, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x30724: vldr s2, [r0, #4] */
    s11 = *(float *)(r1 + (0)); /* 0x30728: vldr s11, [r1] */
    s12 = *(float *)(r1 + (4)); /* 0x3072c: vldr s12, [r1, #4] */
    s13 = *(float *)(r1 + (8)); /* 0x30730: vldr s13, [r1, #8] */
    s14 = *(float *)(r1 + (12)); /* 0x30734: vldr s14, [r1, #12] */
    s15 = *(float *)(r1 + (16)); /* 0x30738: vldr s15, [r1, #16] */
    s7 = *(float *)(r1 + (20)); /* 0x3073c: vldr s7, [r1, #20] */
    s25 = *(float *)(r1 + (24)); /* 0x30740: vldr s25, [r1, #24] */
    s0 = *(float *)(r1 + (28)); /* 0x30744: vldr s0, [r1, #28] */
    s24 = *(float *)(r1 + (32)); /* 0x30748: vldr s24, [r1, #32] */
    s10 = *(float *)(r1 + (36)); /* 0x3074c: vldr s10, [r1, #36] */
    r1 = *(ScalarWord *)(sp + (12)); /* 0x30750: ldr r1, [sp, #0xc] */
    s7 = (s7 * s3); /* 0x30752: vmul.f32 s7, s7, s3 */
    s30 = *(float *)(r11 + (4)); /* 0x30756: vldr s30, [r11, #4] */
    s16 = *(float *)(r1 + (0)); /* 0x3075a: vldr s16, [r1] */
    s17 = *(float *)(r1 + (4)); /* 0x3075e: vldr s17, [r1, #4] */
    s18 = *(float *)(r1 + (8)); /* 0x30762: vldr s18, [r1, #8] */
    s19 = *(float *)(r1 + (12)); /* 0x30766: vldr s19, [r1, #12] */
    s20 = *(float *)(r1 + (16)); /* 0x3076a: vldr s20, [r1, #16] */
    r1 = *(ScalarWord *)(sp + (8)); /* 0x3076e: ldr r1, [sp, #0x8] */
    s7 = s7 + (s2 * s25); /* 0x30770: vmla.f32 s7, s2, s25 */
    s4 = 0x1.0c5eb40000000p-4f; /* 0x30774: vldr s4, [pc, #216] */
    s1 = *(float *)(r1 + (0)); /* 0x30778: vldr s1, [r1] */
    s21 = *(float *)(r1 + (8)); /* 0x3077c: vldr s21, [r1, #8] */
    s22 = *(float *)(r1 + (12)); /* 0x30780: vldr s22, [r1, #12] */
    s8 = (s1 * s3); /* 0x30784: vmul.f32 s8, s1, s3 */
    s1 = *(float *)(r1 + (4)); /* 0x30788: vldr s1, [r1, #4] */
    s23 = *(float *)(r1 + (16)); /* 0x3078c: vldr s23, [r1, #16] */
    r1 = *(ScalarWord *)(sp + (4)); /* 0x30790: ldr r1, [sp, #0x4] */
    s8 = s8 + (s2 * s1); /* 0x30792: vmla.f32 s8, s2, s1 */
    s1 = *(float *)(r1 + (0)); /* 0x30796: vldr s1, [r1] */
    s6 = *(float *)(r1 + (8)); /* 0x3079a: vldr s6, [r1, #8] */
    s26 = *(float *)(r1 + (12)); /* 0x3079e: vldr s26, [r1, #12] */
    s9 = (s1 * s3); /* 0x307a2: vmul.f32 s9, s1, s3 */
    s1 = *(float *)(r1 + (4)); /* 0x307a6: vldr s1, [r1, #4] */
    s9 = s9 + (s2 * s1); /* 0x307aa: vmla.f32 s9, s2, s1 */
    s1 = *(float *)(r0 + (8)); /* 0x307ae: vldr s1, [r0, #8] */
    s7 = s7 + (s1 * s0); /* 0x307b2: vmla.f32 s7, s1, s0 */
    s0 = *(float *)(r0 + (16)); /* 0x307b6: vldr s0, [r0, #16] */
    s9 = s9 + (s1 * s6); /* 0x307ba: vmla.f32 s9, s1, s6 */
    s6 = *(float *)(r0 + (12)); /* 0x307be: vldr s6, [r0, #12] */
    r0 = *(ScalarWord *)(sp + (0)); /* 0x307c2: ldr r0, [sp] */
    s7 = s7 + (s6 * s24); /* 0x307c4: vmla.f32 s7, s6, s24 */
    s24 = *(float *)(r1 + (16)); /* 0x307c8: vldr s24, [r1, #16] */
    s9 = s9 + (s6 * s26); /* 0x307cc: vmla.f32 s9, s6, s26 */
    s25 = *(float *)(r0 + (0)); /* 0x307d0: vldr s25, [r0] */
    s26 = *(float *)(r0 + (4)); /* 0x307d4: vldr s26, [r0, #4] */
    s27 = *(float *)(r0 + (8)); /* 0x307d8: vldr s27, [r0, #8] */
    s7 = s7 + (s0 * s10); /* 0x307dc: vmla.f32 s7, s0, s10 */
    s10 = *(float *)(r11 + (0)); /* 0x307e0: vldr s10, [r11] */
    s28 = *(float *)(r0 + (12)); /* 0x307e4: vldr s28, [r0, #12] */
    s29 = *(float *)(r0 + (16)); /* 0x307e8: vldr s29, [r0, #16] */
    s10 = (s10 * s3); /* 0x307ec: vmul.f32 s10, s10, s3 */
    s10 = s10 + (s2 * s30); /* 0x307f0: vmla.f32 s10, s2, s30 */
    s30 = *(float *)(r11 + (8)); /* 0x307f4: vldr s30, [r11, #8] */
    s10 = s10 + (s1 * s30); /* 0x307f8: vmla.f32 s10, s1, s30 */
    s30 = *(float *)(r11 + (12)); /* 0x307fc: vldr s30, [r11, #12] */
    s10 = s10 + (s6 * s30); /* 0x30800: vmla.f32 s10, s6, s30 */
    s16 = (s16 * s3); /* 0x30804: vmul.f32 s16, s16, s3 */
    s11 = (s11 * s3); /* 0x30808: vmul.f32 s11, s11, s3 */
    s16 = s16 + (s2 * s17); /* 0x3080c: vmla.f32 s16, s2, s17 */
    s16 = s16 + (s1 * s18); /* 0x30810: vmla.f32 s16, s1, s18 */
    s16 = s16 + (s6 * s19); /* 0x30814: vmla.f32 s16, s6, s19 */
    s16 = s16 + (s0 * s20); /* 0x30818: vmla.f32 s16, s0, s20 */
    goto L30854; /* 0x3081c: b 0x30854 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x854> */
L30854:
    s11 = s11 + (s2 * s12); /* 0x30854: vmla.f32 s11, s2, s12 */
    s12 = (s25 * s3); /* 0x30858: vmul.f32 s12, s25, s3 */
    s8 = s8 + (s1 * s21); /* 0x3085c: vmla.f32 s8, s1, s21 */
    s9 = s9 + (s0 * s24); /* 0x30860: vmla.f32 s9, s0, s24 */
    s12 = s12 + (s2 * s26); /* 0x30864: vmla.f32 s12, s2, s26 */
    s11 = s11 + (s1 * s13); /* 0x30868: vmla.f32 s11, s1, s13 */
    s13 = 8.000000e+00f; /* 0x3086c: vmov.f32 s13, #8.000000e+00 */
    s8 = s8 + (s6 * s22); /* 0x30870: vmla.f32 s8, s6, s22 */
    s12 = s12 + (s1 * s27); /* 0x30874: vmla.f32 s12, s1, s27 */
    s11 = s11 + (s6 * s14); /* 0x30878: vmla.f32 s11, s6, s14 */
    s14 = *(float *)(r7 + (0)); /* 0x3087c: vldr s14, [r7] */
    s8 = s8 + (s0 * s23); /* 0x30880: vmla.f32 s8, s0, s23 */
    s14 = (s14 * s3); /* 0x30884: vmul.f32 s14, s14, s3 */
    s3 = *(float *)(r7 + (4)); /* 0x30888: vldr s3, [r7, #4] */
    s12 = s12 + (s6 * s28); /* 0x3088c: vmla.f32 s12, s6, s28 */
    s11 = s11 + (s0 * s15); /* 0x30890: vmla.f32 s11, s0, s15 */
    s14 = s14 + (s2 * s3); /* 0x30894: vmla.f32 s14, s2, s3 */
    s2 = *(float *)(r7 + (8)); /* 0x30898: vldr s2, [r7, #8] */
    s15 = *(float *)(r11 + (16)); /* 0x3089c: vldr s15, [r11, #16] */
    s3 = (s8 * s13); /* 0x308a0: vmul.f32 s3, s8, s13 */
    s12 = s12 + (s0 * s29); /* 0x308a4: vmla.f32 s12, s0, s29 */
    s10 = s10 + (s0 * s15); /* 0x308a8: vmla.f32 s10, s0, s15 */
    s14 = s14 + (s1 * s2); /* 0x308ac: vmla.f32 s14, s1, s2 */
    s1 = *(float *)(r7 + (12)); /* 0x308b0: vldr s1, [r7, #12] */
    s11 = (s11 * s13); /* 0x308b4: vmul.f32 s11, s11, s13 */
    s2 = (s9 * s13); /* 0x308b8: vmul.f32 s2, s9, s13 */
    s8 = (s10 * s13); /* 0x308bc: vmul.f32 s8, s10, s13 */
    s14 = s14 + (s6 * s1); /* 0x308c0: vmla.f32 s14, s6, s1 */
    s1 = *(float *)(r7 + (16)); /* 0x308c4: vldr s1, [r7, #16] */
    s6 = (s12 * s13); /* 0x308c8: vmul.f32 s6, s12, s13 */
    fn = s11 < 0.0f; fz = s11 == 0.0f; fv = (s11 != s11) || (0.0f != 0.0f); fc = s11 >= 0.0f || fv; /* 0x308cc: vcmpe.f32 s11, #0 */
    s14 = s14 + (s0 * s1); /* 0x308d0: vmla.f32 s14, s0, s1 */
    s1 = (s7 * s13); /* 0x308d4: vmul.f32 s1, s7, s13 */
    s0 = (s16 * s13); /* 0x308d8: vmul.f32 s0, s16, s13 */
    s7 = (s14 * s13); /* 0x308dc: vmul.f32 s7, s14, s13 */
    n = fn; z = fz; c = fc; v = fv; /* 0x308e0: vmrs APSR_nzcv, fpscr */
    if (!c) { s9 = -s11; } /* 0x308e6: vneglo.f32 s9, s11 */
    if (c) { s9 = s11; } /* 0x308ea: vmovhs.f32 s9, s11 */
    s10 = (s5 * s9); /* 0x308ee: vmul.f32 s10, s5, s9 */
    s9 = (s9 + s4); /* 0x308f2: vadd.f32 s9, s9, s4 */
    fn = s11 < 0.0f; fz = s11 == 0.0f; fv = (s11 != s11) || (0.0f != 0.0f); fc = s11 >= 0.0f || fv; /* 0x308f6: vcmpe.f32 s11, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x308fa: vmrs APSR_nzcv, fpscr */
    s11 = (s10 / s9); /* 0x308fe: vdiv.f32 s11, s10, s9 */
    if (!c) { r0 = 0xffffffff; } /* 0x30904: movlo.w r0, #0xffffffff */
    if (c) { r0 = 0x1; } /* 0x30908: movhs r0, #0x1 */
    s9 = from_bits(r0); /* 0x3090a: vmov s9, r0 */
    fn = s1 < 0.0f; fz = s1 == 0.0f; fv = (s1 != s1) || (0.0f != 0.0f); fc = s1 >= 0.0f || fv; /* 0x3090e: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30912: vmrs APSR_nzcv, fpscr */
    s9 = (float)(int32_t)to_bits(s9); /* 0x30916: vcvt.f32.s32 s9, s9 */
    s16 = (s11 * s9); /* 0x3091a: vmul.f32 s16, s11, s9 */
    if (!c) { s9 = -s1; } /* 0x30920: vneglo.f32 s9, s1 */
    if (c) { s9 = s1; } /* 0x30924: vmovhs.f32 s9, s1 */
    s10 = (s5 * s9); /* 0x30928: vmul.f32 s10, s5, s9 */
    s11 = (s9 + s4); /* 0x3092c: vadd.f32 s11, s9, s4 */
    fn = s1 < 0.0f; fz = s1 == 0.0f; fv = (s1 != s1) || (0.0f != 0.0f); fc = s1 >= 0.0f || fv; /* 0x30930: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30934: vmrs APSR_nzcv, fpscr */
    s9 = (s10 / s11); /* 0x30938: vdiv.f32 s9, s10, s11 */
    if (!c) { r0 = 0xffffffff; } /* 0x3093e: movlo.w r0, #0xffffffff */
    if (c) { r0 = 0x1; } /* 0x30942: movhs r0, #0x1 */
    s1 = from_bits(r0); /* 0x30944: vmov s1, r0 */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x30948: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3094c: vmrs APSR_nzcv, fpscr */
    s1 = (float)(int32_t)to_bits(s1); /* 0x30950: vcvt.f32.s32 s1, s1 */
    s17 = (s9 * s1); /* 0x30954: vmul.f32 s17, s9, s1 */
    if (!c) { s1 = -s0; } /* 0x3095a: vneglo.f32 s1, s0 */
    if (c) { s1 = s0; } /* 0x3095e: vmovhs.f32 s1, s0 */
    s9 = (s5 * s1); /* 0x30962: vmul.f32 s9, s5, s1 */
    s10 = (s1 + s4); /* 0x30966: vadd.f32 s10, s1, s4 */
    fn = s0 < 0.0f; fz = s0 == 0.0f; fv = (s0 != s0) || (0.0f != 0.0f); fc = s0 >= 0.0f || fv; /* 0x3096a: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3096e: vmrs APSR_nzcv, fpscr */
    s1 = (s9 / s10); /* 0x30972: vdiv.f32 s1, s9, s10 */
    if (!c) { r0 = 0xffffffff; } /* 0x30978: movlo.w r0, #0xffffffff */
    if (c) { r0 = 0x1; } /* 0x3097c: movhs r0, #0x1 */
    s0 = from_bits(r0); /* 0x3097e: vmov s0, r0 */
    fn = s3 < 0.0f; fz = s3 == 0.0f; fv = (s3 != s3) || (0.0f != 0.0f); fc = s3 >= 0.0f || fv; /* 0x30982: vcmpe.f32 s3, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30986: vmrs APSR_nzcv, fpscr */
    s0 = (float)(int32_t)to_bits(s0); /* 0x3098a: vcvt.f32.s32 s0, s0 */
    s18 = (s1 * s0); /* 0x3098e: vmul.f32 s18, s1, s0 */
    if (!c) { s0 = -s3; } /* 0x30994: vneglo.f32 s0, s3 */
    if (c) { s0 = s3; } /* 0x30998: vmovhs.f32 s0, s3 */
    s1 = (s5 * s0); /* 0x3099c: vmul.f32 s1, s5, s0 */
    s0 = (s0 + s4); /* 0x309a0: vadd.f32 s0, s0, s4 */
    fn = s3 < 0.0f; fz = s3 == 0.0f; fv = (s3 != s3) || (0.0f != 0.0f); fc = s3 >= 0.0f || fv; /* 0x309a4: vcmpe.f32 s3, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x309a8: vmrs APSR_nzcv, fpscr */
    s3 = (s1 / s0); /* 0x309ac: vdiv.f32 s3, s1, s0 */
    if (!c) { r0 = 0xffffffff; } /* 0x309b2: movlo.w r0, #0xffffffff */
    if (c) { r0 = 0x1; } /* 0x309b6: movhs r0, #0x1 */
    s0 = from_bits(r0); /* 0x309b8: vmov s0, r0 */
    fn = s2 < 0.0f; fz = s2 == 0.0f; fv = (s2 != s2) || (0.0f != 0.0f); fc = s2 >= 0.0f || fv; /* 0x309bc: vcmpe.f32 s2, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x309c0: vmrs APSR_nzcv, fpscr */
    s0 = (float)(int32_t)to_bits(s0); /* 0x309c4: vcvt.f32.s32 s0, s0 */
    s19 = (s3 * s0); /* 0x309c8: vmul.f32 s19, s3, s0 */
    if (!c) { s0 = -s2; } /* 0x309ce: vneglo.f32 s0, s2 */
    if (c) { s0 = s2; } /* 0x309d2: vmovhs.f32 s0, s2 */
    s1 = (s5 * s0); /* 0x309d6: vmul.f32 s1, s5, s0 */
    s0 = (s0 + s4); /* 0x309da: vadd.f32 s0, s0, s4 */
    fn = s2 < 0.0f; fz = s2 == 0.0f; fv = (s2 != s2) || (0.0f != 0.0f); fc = s2 >= 0.0f || fv; /* 0x309de: vcmpe.f32 s2, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x309e2: vmrs APSR_nzcv, fpscr */
    s2 = (s1 / s0); /* 0x309e6: vdiv.f32 s2, s1, s0 */
    if (!c) { r0 = 0xffffffff; } /* 0x309ec: movlo.w r0, #0xffffffff */
    if (c) { r0 = 0x1; } /* 0x309f0: movhs r0, #0x1 */
    s0 = from_bits(r0); /* 0x309f2: vmov s0, r0 */
    fn = s6 < 0.0f; fz = s6 == 0.0f; fv = (s6 != s6) || (0.0f != 0.0f); fc = s6 >= 0.0f || fv; /* 0x309f6: vcmpe.f32 s6, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x309fa: vmrs APSR_nzcv, fpscr */
    s0 = (float)(int32_t)to_bits(s0); /* 0x309fe: vcvt.f32.s32 s0, s0 */
    s21 = (s2 * s0); /* 0x30a02: vmul.f32 s21, s2, s0 */
    if (!c) { s0 = -s6; } /* 0x30a08: vneglo.f32 s0, s6 */
    if (c) { s0 = s6; } /* 0x30a0c: vmovhs.f32 s0, s6 */
    s1 = (s5 * s0); /* 0x30a10: vmul.f32 s1, s5, s0 */
    s0 = (s0 + s4); /* 0x30a14: vadd.f32 s0, s0, s4 */
    fn = s6 < 0.0f; fz = s6 == 0.0f; fv = (s6 != s6) || (0.0f != 0.0f); fc = s6 >= 0.0f || fv; /* 0x30a18: vcmpe.f32 s6, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30a1c: vmrs APSR_nzcv, fpscr */
    s2 = (s1 / s0); /* 0x30a20: vdiv.f32 s2, s1, s0 */
    if (!c) { r0 = 0xffffffff; } /* 0x30a26: movlo.w r0, #0xffffffff */
    if (c) { r0 = 0x1; } /* 0x30a2a: movhs r0, #0x1 */
    s0 = from_bits(r0); /* 0x30a2c: vmov s0, r0 */
    fn = s8 < 0.0f; fz = s8 == 0.0f; fv = (s8 != s8) || (0.0f != 0.0f); fc = s8 >= 0.0f || fv; /* 0x30a30: vcmpe.f32 s8, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30a34: vmrs APSR_nzcv, fpscr */
    s0 = (float)(int32_t)to_bits(s0); /* 0x30a38: vcvt.f32.s32 s0, s0 */
    s22 = (s2 * s0); /* 0x30a3c: vmul.f32 s22, s2, s0 */
    if (!c) { s0 = -s8; } /* 0x30a42: vneglo.f32 s0, s8 */
    if (c) { s0 = s8; } /* 0x30a46: vmovhs.f32 s0, s8 */
    s1 = (s5 * s0); /* 0x30a4a: vmul.f32 s1, s5, s0 */
    s0 = (s0 + s4); /* 0x30a4e: vadd.f32 s0, s0, s4 */
    fn = s8 < 0.0f; fz = s8 == 0.0f; fv = (s8 != s8) || (0.0f != 0.0f); fc = s8 >= 0.0f || fv; /* 0x30a52: vcmpe.f32 s8, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30a56: vmrs APSR_nzcv, fpscr */
    s2 = (s1 / s0); /* 0x30a5a: vdiv.f32 s2, s1, s0 */
    if (!c) { r0 = 0xffffffff; } /* 0x30a60: movlo.w r0, #0xffffffff */
    if (c) { r0 = 0x1; } /* 0x30a64: movhs r0, #0x1 */
    s0 = from_bits(r0); /* 0x30a66: vmov s0, r0 */
    fn = s7 < 0.0f; fz = s7 == 0.0f; fv = (s7 != s7) || (0.0f != 0.0f); fc = s7 >= 0.0f || fv; /* 0x30a6a: vcmpe.f32 s7, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30a6e: vmrs APSR_nzcv, fpscr */
    s0 = (float)(int32_t)to_bits(s0); /* 0x30a72: vcvt.f32.s32 s0, s0 */
    s20 = (s2 * s0); /* 0x30a76: vmul.f32 s20, s2, s0 */
    if (!c) { s0 = -s7; } /* 0x30a7c: vneglo.f32 s0, s7 */
    if (c) { s0 = s7; } /* 0x30a80: vmovhs.f32 s0, s7 */
    s1 = (s5 * s0); /* 0x30a84: vmul.f32 s1, s5, s0 */
    s0 = (s0 + s4); /* 0x30a88: vadd.f32 s0, s0, s4 */
    fn = s7 < 0.0f; fz = s7 == 0.0f; fv = (s7 != s7) || (0.0f != 0.0f); fc = s7 >= 0.0f || fv; /* 0x30a8c: vcmpe.f32 s7, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30a90: vmrs APSR_nzcv, fpscr */
    s2 = (s1 / s0); /* 0x30a94: vdiv.f32 s2, s1, s0 */
    if (!c) { r0 = 0xffffffff; } /* 0x30a9a: movlo.w r0, #0xffffffff */
    if (c) { r0 = 0x1; } /* 0x30a9e: movhs r0, #0x1 */
    s0 = from_bits(r0); /* 0x30aa0: vmov s0, r0 */
    r2 = 0x80; z = r2 == 0; n = (int32_t)r2 < 0; /* 0x30aa4: movs r2, #0x80 */
    r1 = r6; /* 0x30aa6: mov r1, r6 */
    r0 = r6 + (0x20); /* 0x30aa8: add.w r0, r6, #0x20 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x30aac: vcvt.f32.s32 s0, s0 */
    s23 = (s2 * s0); /* 0x30ab0: vmul.f32 s23, s2, s0 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x30ab4: bl 0x300b2 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0xb2> */
    *(float *)(r6 + (28)) = s16; /* 0x30ab8: vstr s16, [r6, #28] */
    *(float *)(r6 + (24)) = s17; /* 0x30abc: vstr s17, [r6, #24] */
    *(float *)(r6 + (20)) = s18; /* 0x30ac0: vstr s18, [r6, #20] */
    *(float *)(r6 + (16)) = s19; /* 0x30ac4: vstr s19, [r6, #16] */
    *(float *)(r6 + (12)) = s21; /* 0x30ac8: vstr s21, [r6, #12] */
    *(float *)(r6 + (8)) = s22; /* 0x30acc: vstr s22, [r6, #8] */
    r1 = (uintptr_t)((const uint8_t *)stock_constants + 1180); /* 0x30ad0: ldr r1, [pc, #0xfc] */
    flags_sub(r6, 0x4, &n, &z, &c, &v); r0 = r6 - (0x4); /* 0x30ad2: subs r0, r6, #0x4 */
    *(float *)(r6 + (4)) = s20; /* 0x30ad4: vstr s20, [r6, #4] */
    s0 = 0x0.0p+0f; /* 0x30ad8: vldr s0, [pc, #240] */
    r3 = 0xa; z = r3 == 0; n = (int32_t)r3 < 0; /* 0x30adc: movs.w r3, #0xa */
    *(float *)(r6 + (0)) = s23; /* 0x30ae0: vstr s23, [r6] */
    r2 = r6 + (0xa0); /* 0x30ae4: add.w r2, r6, #0xa0 */
L30ae8:
    s1 = *(float *)(r0 + (4)); /* 0x30ae8: vldr s1, [r0, #4] */
    s4 = *(float *)(r2 + (-4)); /* 0x30aec: vldr s4, [r2, #-4] */
    s3 = *(float *)(r1 + (4)); /* 0x30af0: vldr s3, [r1, #4] */
    s2 = *(float *)(r0 + (8)); /* 0x30af4: vldr s2, [r0, #8] */
    s5 = (s1 + s4); /* 0x30af8: vadd.f32 s5, s1, s4 */
    s4 = *(float *)(r2 + (-8)); /* 0x30afc: vldr s4, [r2, #-8] */
    s1 = *(float *)(r1 + (8)); /* 0x30b00: vldr s1, [r1, #8] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x30b04: adds r0, #0x8 */
    s0 = s0 + (s5 * s3); /* 0x30b06: vmla.f32 s0, s5, s3 */
    s2 = (s2 + s4); /* 0x30b0a: vadd.f32 s2, s2, s4 */
    flags_add(r1, 0x8, &n, &z, &c, &v); r1 = r1 + (0x8); /* 0x30b0e: adds r1, #0x8 */
    flags_sub(r2, 0x8, &n, &z, &c, &v); r2 = r2 - (0x8); /* 0x30b10: subs r2, #0x8 */
    flags_sub(r3, 0x1, &n, &z, &c, &v); r3 = r3 - (0x1); /* 0x30b12: subs r3, r3, #0x1 */
    s0 = s0 + (s2 * s1); /* 0x30b14: vmla.f32 s0, s2, s1 */
    if (!z) { goto L30ae8; } /* 0x30b18: bne 0x30ae8 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0xae8> */
    r0 = (uintptr_t)((uint8_t *)state + 204); /* 0x30b1a: ldr r0, [pc, #0xb8] */
    s7 = 2.500000e+00f; /* 0x30b1c: vmov.f32 s7, #2.500000e+00 */
    r3 = r0 - (0x20); /* 0x30b20: sub.w r3, r0, #0x20 */
    *(float *)(r0 + (0)) = s0; /* 0x30b24: vstr s0, [r0] */
    s1 = *(float *)(r3 + (0)); /* 0x30b28: vldr s1, [r3] */
    s15 = *(float *)(r3 + (4)); /* 0x30b2c: vldr s15, [r3, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x30b30: vldr s2, [r0, #4] */
    s1 = (s0 * s1); /* 0x30b34: vmul.f32 s1, s0, s1 */
    s14 = *(float *)(r3 + (8)); /* 0x30b38: vldr s14, [r3, #8] */
    s6 = *(float *)(r0 + (8)); /* 0x30b3c: vldr s6, [r0, #8] */
    s13 = *(float *)(r3 + (12)); /* 0x30b40: vldr s13, [r3, #12] */
    s1 = s1 + (s2 * s15); /* 0x30b44: vmla.f32 s1, s2, s15 */
    s12 = *(float *)(r0 + (12)); /* 0x30b48: vldr s12, [r0, #12] */
    r1 = r0 + (0x10); /* 0x30b4c: add.w r1, r0, #0x10 */
    r2 = r0 - (0x10); /* 0x30b50: sub.w r2, r0, #0x10 */
    s5 = *(float *)(r1 + (4)); /* 0x30b54: vldr s5, [r1, #4] */
    s11 = *(float *)(r2 + (4)); /* 0x30b58: vldr s11, [r2, #4] */
    s1 = s1 + (s6 * s14); /* 0x30b5c: vmla.f32 s1, s6, s14 */
    s10 = *(float *)(r2 + (8)); /* 0x30b60: vldr s10, [r2, #8] */
    s4 = *(float *)(r1 + (8)); /* 0x30b64: vldr s4, [r1, #8] */
    s3 = *(float *)(r1 + (12)); /* 0x30b68: vldr s3, [r1, #12] */
    s9 = *(float *)(r2 + (12)); /* 0x30b6c: vldr s9, [r2, #12] */
    s8 = *(float *)(r2 + (0)); /* 0x30b70: vldr s8, [r2] */
    s1 = s1 + (s12 * s13); /* 0x30b74: vmla.f32 s1, s12, s13 */
    s1 = s1 - (s5 * s11); /* 0x30b78: vmls.f32 s1, s5, s11 */
    s1 = s1 - (s4 * s10); /* 0x30b7c: vmls.f32 s1, s4, s10 */
    s1 = s1 - (s3 * s9); /* 0x30b80: vmls.f32 s1, s3, s9 */
    s3 = (s1 / s8); /* 0x30b84: vdiv.f32 s3, s1, s8 */
    *(float *)(r1 + (0)) = s3; /* 0x30b88: vstr s3, [r1] */
    *(float *)(r0 + (12)) = s6; /* 0x30b8c: vstr s6, [r0, #12] */
    *(float *)(r0 + (8)) = s2; /* 0x30b90: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x30b94: vstr s0, [r0, #4] */
    *(float *)(r1 + (12)) = s4; /* 0x30b98: vstr s4, [r1, #12] */
    *(float *)(r1 + (8)) = s5; /* 0x30b9c: vstr s5, [r1, #8] */
    *(float *)(r1 + (4)) = s3; /* 0x30ba0: vstr s3, [r1, #4] */
    s0 = (s3 * s7); /* 0x30ba4: vmul.f32 s0, s3, s7 */
    s1 = *(float *)(r5 + (12)); /* 0x30ba8: vldr s1, [r5, #12] */
    s0 = (s0 * s1); /* 0x30bac: vmul.f32 s0, s0, s1 */
    *(float *)(r8 + (0)) = s0; /* 0x30bb0: vstr s0, [r8] */
    *(float *)(r8 + (4)) = s0; /* 0x30bb4: vstr s0, [r8, #4] */
L30bb8:
    flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x30bb8: adds r4, r4, #0x2 */
    flags_sub(r4, r9, &n, &z, &c, &v); /* 0x30bba: cmp r4, r9 */
    if (n != v) { goto L304a8; } /* 0x30bbc: blt.w 0x304a8 <_binary__workspace_AmperoMini_Effects_stock_AMP_41_TangerineR100_bin_start+0x4a8> */
    return; /* 0x30bc8: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
