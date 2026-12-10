/* C transcription of AlchemyPre. Stock AMP SHA-256: 6cf708b6cdbbe27e892474ac3832b7908a01f11e4c3aedbad0d617a9ae82176a */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[128];

static const float knob_curve[] = {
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
    0x1.c6d8820000000p+81f, 0x1.f2daca0000000p+33f, 0x1.95c8000000000p-135f, 0x1.465e8a0000000p-7f,
    0x1.465e8a0000000p-7f, 0x1.465e8a0000000p-7f, 0x1.465e8a0000000p-7f, 0x1.465e8a0000000p-7f,
    0x1.465e8a0000000p-7f, 0x1.465e8a0000000p-7f, 0x1.465e8a0000000p-7f, 0x1.87a4a40000000p-7f,
    0x1.c8eac00000000p-7f, 0x1.05186e0000000p-6f, 0x1.25bb7c0000000p-6f, 0x1.465e8a0000000p-6f,
    0x1.6701960000000p-6f, 0x1.87a4a40000000p-6f, 0x1.a847b20000000p-6f, 0x1.c8eac00000000p-6f,
    0x1.e98dce0000000p-6f, 0x1.051a860000000p-5f, 0x1.156c0e0000000p-5f, 0x1.25bd940000000p-5f,
    0x1.360f1c0000000p-5f, 0x1.4660a20000000p-5f, 0x1.56b2280000000p-5f, 0x1.6703b00000000p-5f,
    0x1.7755360000000p-5f, 0x1.87a6be0000000p-5f, 0x1.97f8440000000p-5f, 0x1.a849cc0000000p-5f,
    0x1.b89b520000000p-5f, 0x1.c8ecd80000000p-5f, 0x1.d93e600000000p-5f, 0x1.e98fe60000000p-5f,
    0x1.f9e16e0000000p-5f, 0x1.05197a0000000p-4f, 0x1.0d423e0000000p-4f, 0x1.156c0e0000000p-4f,
    0x1.1d94d00000000p-4f, 0x1.25bd940000000p-4f, 0x1.2de6580000000p-4f, 0x1.360f1c0000000p-4f,
    0x1.3e37de0000000p-4f, 0x1.4661ae0000000p-4f, 0x1.4e8a720000000p-4f, 0x1.56b3360000000p-4f,
    0x1.5edd060000000p-4f, 0x1.6705c80000000p-4f, 0x1.6f2e8c0000000p-4f, 0x1.77585c0000000p-4f,
    0x1.7f822c0000000p-4f, 0x1.87aaf00000000p-4f, 0x1.8fd4c00000000p-4f, 0x1.97fe8e0000000p-4f,
    0x1.a0285e0000000p-4f, 0x1.a8522e0000000p-4f, 0x1.b07bfe0000000p-4f, 0x1.b8a5ce0000000p-4f,
    0x1.c0d0aa0000000p-4f, 0x1.c8fb860000000p-4f, 0x1.d125560000000p-4f, 0x1.d950340000000p-4f,
    0x1.e17c1c0000000p-4f, 0x1.e9a6f80000000p-4f, 0x1.f1d2e00000000p-4f, 0x1.f9feca0000000p-4f,
    0x1.01155a0000000p-3f, 0x1.052bd40000000p-3f, 0x1.09424e0000000p-3f, 0x1.0d59500000000p-3f,
    0x1.116fca0000000p-3f, 0x1.1587500000000p-3f, 0x1.199ed80000000p-3f, 0x1.1db65e0000000p-3f,
    0x1.21ce6c0000000p-3f, 0x1.25e67a0000000p-3f, 0x1.29ff0c0000000p-3f, 0x1.2e18260000000p-3f,
    0x1.3231c60000000p-3f, 0x1.364b660000000p-3f, 0x1.3a658c0000000p-3f, 0x1.3e80380000000p-3f,
    0x1.429bf20000000p-3f, 0x1.46b7aa0000000p-3f, 0x1.4ad3ea0000000p-3f, 0x1.4ef0ae0000000p-3f,
    0x1.530e800000000p-3f, 0x1.572cd80000000p-3f, 0x1.5b4bb60000000p-3f, 0x1.5f6ba00000000p-3f,
    0x1.638c120000000p-3f, 0x1.67ad8e0000000p-3f, 0x1.6bd0180000000p-3f, 0x1.6ff3ae0000000p-3f,
    0x1.7418500000000p-3f, 0x1.783d7a0000000p-3f, 0x1.7c64340000000p-3f, 0x1.808c820000000p-3f,
    0x1.84b5560000000p-3f, 0x1.88e0440000000p-3f, 0x1.8d0c3e0000000p-3f, 0x1.9139ca0000000p-3f,
    0x1.9568e80000000p-3f, 0x1.99999a0000000p-3f, 0x1.9dcbde0000000p-3f, 0x1.a2003a0000000p-3f,
    0x1.a636b00000000p-3f, 0x1.aa6f400000000p-3f, 0x1.aea9600000000p-3f, 0x1.b2e6220000000p-3f,
    0x1.b725800000000p-3f, 0x1.bb66fa0000000p-3f, 0x1.bfab100000000p-3f, 0x1.c3f1c80000000p-3f,
    0x1.c83b1e0000000p-3f, 0x1.cc881e0000000p-3f, 0x1.d0d7be0000000p-3f, 0x1.d52a840000000p-3f,
    0x1.d980f60000000p-3f, 0x1.ddda8c0000000p-3f, 0x1.e238540000000p-3f, 0x1.e699420000000p-3f,
    0x1.eafee60000000p-3f, 0x1.ef68380000000p-3f, 0x1.f3d6400000000p-3f, 0x1.f8487c0000000p-3f,
    0x1.fcbff40000000p-3f, 0x1.009e120000000p-2f, 0x1.02deca0000000p-2f, 0x1.0522200000000p-2f,
    0x1.0768160000000p-2f, 0x1.09b1320000000p-2f, 0x1.0bfd2e0000000p-2f, 0x1.0e4c520000000p-2f,
    0x1.109e980000000p-2f, 0x1.12f48c0000000p-2f, 0x1.154de80000000p-2f, 0x1.17aaac0000000p-2f,
    0x1.1a0b5e0000000p-2f, 0x1.1c70440000000p-2f, 0x1.1ed8d40000000p-2f, 0x1.2145d80000000p-2f,
    0x1.23b7520000000p-2f, 0x1.262d400000000p-2f, 0x1.28a7e80000000p-2f, 0x1.2b27880000000p-2f,
    0x1.2dac260000000p-2f, 0x1.3036000000000p-2f, 0x1.32c51a0000000p-2f, 0x1.3559f60000000p-2f,
    0x1.37f4dc0000000p-2f, 0x1.3a95860000000p-2f, 0x1.3d3c7a0000000p-2f, 0x1.3fe9fa0000000p-2f,
    0x1.429e0a0000000p-2f, 0x1.4558ea0000000p-2f, 0x1.481b220000000p-2f, 0x1.4ae46c0000000p-2f,
    0x1.4db5960000000p-2f, 0x1.508e580000000p-2f, 0x1.536f7e0000000p-2f, 0x1.5658c40000000p-2f,
    0x1.594ab20000000p-2f, 0x1.5c45880000000p-2f, 0x1.5f49d00000000p-2f, 0x1.6257420000000p-2f,
    0x1.656eac0000000p-2f, 0x1.68900c0000000p-2f, 0x1.6bbbe80000000p-2f, 0x1.6ef2840000000p-2f,
    0x1.7234660000000p-2f, 0x1.75814a0000000p-2f, 0x1.78da3c0000000p-2f, 0x1.7c3efa0000000p-2f,
    0x1.7fb04e0000000p-2f, 0x1.832e7c0000000p-2f, 0x1.86b9c40000000p-2f, 0x1.8a52ac0000000p-2f,
    0x1.8df9be0000000p-2f, 0x1.91aef60000000p-2f, 0x1.9573220000000p-2f, 0x1.9946800000000p-2f,
    0x1.9d299a0000000p-2f, 0x1.a11cf40000000p-2f, 0x1.a5208e0000000p-2f, 0x1.a935760000000p-2f,
    0x1.ad5bac0000000p-2f, 0x1.b193f60000000p-2f, 0x1.b5dee00000000p-2f, 0x1.ba3ca80000000p-2f,
    0x1.beae180000000p-2f, 0x1.c333760000000p-2f, 0x1.c7cd8a0000000p-2f, 0x1.cc7c960000000p-2f,
    0x1.d141640000000p-2f, 0x1.d61cbc0000000p-2f, 0x1.db0ea20000000p-2f, 0x1.e018620000000p-2f,
    0x1.e539fc0000000p-2f, 0x1.ea743a0000000p-2f, 0x1.efc82a0000000p-2f, 0x1.f535ca0000000p-2f,
    0x1.fabe6a0000000p-2f, 0x1.0031060000000p-1f, 0x1.0310fe0000000p-1f, 0x1.05ff600000000p-1f,
    0x1.08fc720000000p-1f, 0x1.0c08b80000000p-1f, 0x1.0f24520000000p-1f, 0x1.124fec0000000p-1f,
    0x1.158bc60000000p-1f, 0x1.18d8660000000p-1f, 0x1.1c35f00000000p-1f, 0x1.1fa50a0000000p-1f,
    0x1.2325f60000000p-1f, 0x1.26b95e0000000p-1f, 0x1.2a5f840000000p-1f, 0x1.2e18ce0000000p-1f,
    0x1.31e5e20000000p-1f, 0x1.35c7040000000p-1f, 0x1.39bcdc0000000p-1f, 0x1.3dc7ac0000000p-1f,
    0x1.41e83e0000000p-1f, 0x1.461ed60000000p-1f, 0x1.4a6bf80000000p-1f, 0x1.4ed04e0000000p-1f,
    0x1.534c3c0000000p-1f, 0x1.57e06a0000000p-1f, 0x1.5c8d3a0000000p-1f, 0x1.61537a0000000p-1f,
    0x1.66336a0000000p-1f, 0x1.6b2df60000000p-1f, 0x1.70435e0000000p-1f, 0x1.7574700000000p-1f,
    0x1.7ac1d20000000p-1f, 0x1.802be80000000p-1f, 0x1.85b39e0000000p-1f, 0x1.8b59580000000p-1f,
    0x1.911dde0000000p-1f, 0x1.9701da0000000p-1f, 0x1.9d05f20000000p-1f, 0x1.a32ad00000000p-1f,
    0x1.a9711a0000000p-1f, 0x1.afd9980000000p-1f, 0x1.b665160000000p-1f, 0x1.bd143c0000000p-1f,
    0x1.c3e7d20000000p-1f, 0x1.cae07e0000000p-1f, 0x1.d1ff0c0000000p-1f, 0x1.d944680000000p-1f,
    0x1.e0b1360000000p-1f, 0x1.e846620000000p-1f, 0x1.f004960000000p-1f, 0x1.f7ecde0000000p-1f,
    0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
};

static void update_tone_coefficients(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    ; /* 0x308a0: vpush {d8, d9, d10} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x308a4: ldr r0, [pc, #0x12c] */
    s2 = 0x1.9b75280000000p-2f; /* 0x308a6: vldr s2, [pc, #304] */
    s9 = 0x1.17cd8e0000000p-8f; /* 0x308aa: vldr s9, [pc, #304] */
    s1 = *(float *)(r0 + (20)); /* 0x308ae: vldr s1, [r0, #20] */
    s3 = 0x1.d682960000000p-13f; /* 0x308b2: vldr s3, [pc, #300] */
    s4 = -0x1.bc9a500000000p-9f; /* 0x308b6: vldr s4, [pc, #300] */
    s6 = 0x1.6a66c80000000p-13f; /* 0x308ba: vldr s6, [pc, #300] */
    s5 = 0x1.bc9a500000000p-9f; /* 0x308be: vldr s5, [pc, #300] */
    s10 = (s1 * s2); /* 0x308c2: vmul.f32 s10, s1, s2 */
    s0 = *(float *)(r0 + (28)); /* 0x308c6: vldr s0, [r0, #28] */
    s11 = 0x1.741f500000000p-10f; /* 0x308ca: vldr s11, [pc, #292] */
    s17 = 0x1.43f6f80000000p-3f; /* 0x308ce: vldr s17, [pc, #292] */
    s15 = 0x1.738c7a0000000p-10f; /* 0x308d2: vldr s15, [pc, #292] */
    s18 = 0x1.c0b3ce0000000p-2f; /* 0x308d6: vldr s18, [pc, #292] */
    s19 = 0x1.f2f3580000000p-4f; /* 0x308da: vldr s19, [pc, #292] */
    s12 = 0x1.2f88660000000p+0f; /* 0x308de: vldr s12, [pc, #292] */
    s13 = -0x1.97a7760000000p+1f; /* 0x308e2: vldr s13, [pc, #292] */
    s14 = 0x1.683bce0000000p+1f; /* 0x308e6: vldr s14, [pc, #292] */
    s8 = (s1 * s9); /* 0x308ea: vmul.f32 s8, s1, s9 */
    s4 = (s1 * s4); /* 0x308ee: vmul.f32 s4, s1, s4 */
    s7 = (s10 * s0); /* 0x308f2: vmul.f32 s7, s10, s0 */
    s5 = (s1 * s5); /* 0x308f6: vmul.f32 s5, s1, s5 */
    s8 = s8 + (s0 * s3); /* 0x308fa: vmla.f32 s8, s0, s3 */
    s4 = s4 - (s0 * s6); /* 0x308fe: vmls.f32 s4, s0, s6 */
    s2 = *(float *)(r0 + (36)); /* 0x30902: vldr s2, [r0, #36] */
    s7 = s7 - (s0 * s3); /* 0x30906: vmls.f32 s7, s0, s3 */
    s5 = s5 + (s0 * s6); /* 0x3090a: vmla.f32 s5, s0, s6 */
    s12 = (s1 * s12); /* 0x3090e: vmul.f32 s12, s1, s12 */
    s8 = s8 + (s2 * s11); /* 0x30912: vmla.f32 s8, s2, s11 */
    s4 = s4 - (s2 * s15); /* 0x30916: vmls.f32 s4, s2, s15 */
    s14 = (s1 * s14); /* 0x3091a: vmul.f32 s14, s1, s14 */
    s17 = (s1 * s17); /* 0x3091e: vmul.f32 s17, s1, s17 */
    s7 = s7 - (s2 * s11); /* 0x30922: vmls.f32 s7, s2, s11 */
    s13 = (s1 * s13); /* 0x30926: vmul.f32 s13, s1, s13 */
    s18 = (s1 * s18); /* 0x3092a: vmul.f32 s18, s1, s18 */
    s5 = s5 + (s2 * s15); /* 0x3092e: vmla.f32 s5, s2, s15 */
    s16 = (s0 * s6); /* 0x30932: vmul.f32 s16, s0, s6 */
    s19 = (s1 * s19); /* 0x30936: vmul.f32 s19, s1, s19 */
    s12 = s12 + (s0 * s3); /* 0x3093a: vmla.f32 s12, s0, s3 */
    s21 = 0x1.a1622c0000000p-1f; /* 0x3093e: vldr s21, [pc, #208] */
    s14 = s14 - (s0 * s3); /* 0x30942: vmls.f32 s14, s0, s3 */
    s8 = s8 + (s17 * s0); /* 0x30946: vmla.f32 s8, s17, s0 */
    s20 = 3.000000e+00f; /* 0x3094a: vmov.f32 s20, #3.000000e+00 */
    s13 = s13 - (s0 * s6); /* 0x3094e: vmls.f32 s13, s0, s6 */
    s4 = s4 - (s18 * s0); /* 0x30952: vmls.f32 s4, s18, s0 */
    s7 = s7 - (s1 * s9); /* 0x30956: vmls.f32 s7, s1, s9 */
    s16 = s16 - (s1 * s21); /* 0x3095a: vmls.f32 s16, s1, s21 */
    s3 = (s1 * s20); /* 0x3095e: vmul.f32 s3, s1, s20 */
    s5 = s5 - (s19 * s0); /* 0x30962: vmls.f32 s5, s19, s0 */
    s12 = s12 + (s17 * s0); /* 0x30966: vmla.f32 s12, s17, s0 */
    s8 = s8 + (s1 * s2); /* 0x3096a: vmla.f32 s8, s1, s2 */
    s13 = s13 - (s18 * s0); /* 0x3096e: vmls.f32 s13, s18, s0 */
    s4 = s4 - (s3 * s2); /* 0x30972: vmls.f32 s4, s3, s2 */
    r0 = (uintptr_t)((uint8_t *)state + 160); /* 0x30976: ldr r0, [pc, #0xac] */
    s14 = s14 + (s10 * s0); /* 0x30978: vmla.f32 s14, s10, s0 */
    s7 = s7 + (s3 * s2); /* 0x3097c: vmla.f32 s7, s3, s2 */
    s6 = 0x1.b7a0a60000000p-10f; /* 0x30980: vldr s6, [pc, #144] */
    s16 = s16 - (s19 * s0); /* 0x30984: vmls.f32 s16, s19, s0 */
    s5 = s5 - (s1 * s2); /* 0x30988: vmls.f32 s5, s1, s2 */
    s11 = 0x1.2ff0800000000p-10f; /* 0x3098c: vldr s11, [pc, #136] */
    s15 = 0x1.b76b5e0000000p-10f; /* 0x30990: vldr s15, [pc, #136] */
    *(float *)(r0 + (0)) = s8; /* 0x30994: vstr s8, [r0] */
    s21 = 0x1.3025c80000000p-10f; /* 0x30998: vldr s21, [pc, #132] */
    s0 = (s12 + s6); /* 0x3099c: vadd.f32 s0, s12, s6 */
    *(float *)(r0 + (4)) = s4; /* 0x309a0: vstr s4, [r0, #4] */
    s6 = (s13 - s11); /* 0x309a4: vsub.f32 s6, s13, s11 */
    *(float *)(r0 + (8)) = s7; /* 0x309a8: vstr s7, [r0, #8] */
    r1 = r0 + (0x10); /* 0x309ac: add.w r1, r0, #0x10 */
    s9 = (s14 - s15); /* 0x309b0: vsub.f32 s9, s14, s15 */
    *(float *)(r0 + (12)) = s5; /* 0x309b4: vstr s5, [r0, #12] */
    s10 = (s16 + s21); /* 0x309b8: vadd.f32 s10, s16, s21 */
    *(float *)(r1 + (0)) = s0; /* 0x309bc: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s6; /* 0x309c0: vstr s6, [r1, #4] */
    *(float *)(r1 + (8)) = s9; /* 0x309c4: vstr s9, [r1, #8] */
    *(float *)(r1 + (12)) = s10; /* 0x309c8: vstr s10, [r1, #12] */
    ; /* 0x309cc: vpop {d8, d9, d10} */
    return; /* 0x309d0: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x30158: push.w {r4, r5, r6, r7, r8, r9, r10, lr} */
    r7 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x3015c: ldr r7, [pc, #0x210] */
    r2 = 0x0; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x3015e: movs r2, #0x0 */
    r3 = (uintptr_t)((uint8_t *)state + 0); /* 0x30160: ldr r3, [pc, #0x210] */
    r1 = (uintptr_t)((uint8_t *)state + 88); /* 0x30162: ldr r1, [pc, #0x214] */
    ; /* 0x30164: vpush {d8, d9} */
    r8 = *(uint16_t *)(r0 + (0)); /* 0x30168: ldrh.w r8, [r0] */
    s8 = 0x1.65b1740000000p+2f; /* 0x3016c: vldr s8, [pc, #524] */
    r12 = r1; /* 0x30170: mov r12, r1 */
    s9 = -0x1.2831260000000p+3f; /* 0x30172: vldr s9, [pc, #524] */
    s1 = 0x1.d563000000000p+1f; /* 0x30176: vldr s1, [pc, #524] */
    s2 = -0x1.a8203e0000000p+0f; /* 0x3017a: vldr s2, [pc, #524] */
    r5 = r3 + (0x28); /* 0x3017e: add.w r5, r3, #0x28 */
    s3 = 0x1.50416e0000000p-1f; /* 0x30182: vldr s3, [pc, #520] */
    s4 = 0x1.2831260000000p+3f; /* 0x30186: vldr s4, [pc, #520] */
    r4 = r1 + (0x24); /* 0x3018a: add.w r4, r1, #0x24 */
    s5 = 0x1.66d7020000000p+1f; /* 0x3018e: vldr s5, [pc, #516] */
    s6 = 0x1.5c89be0000000p-4f; /* 0x30192: vldr s6, [pc, #516] */
    s7 = 0x1.4e57100000000p-3f; /* 0x30196: vldr s7, [pc, #516] */
    r8 = r7 + (((uint32_t)r8 << 2)); /* 0x3019a: add.w r8, r7, r8, lsl #2 */
    r9 = (uintptr_t)((const uint8_t *)knob_curve + 1036); /* 0x3019e: ldr.w r9, [pc, #0x200] */
    r6 = r3 + (0x30); /* 0x301a2: add.w r6, r3, #0x30 */
    s0 = *(float *)(r8 + (0)); /* 0x301a6: vldr s0, [r8] */
    *(float *)(r3 + (4)) = s0; /* 0x301aa: vstr s0, [r3, #4] */
    r8 = *(uint16_t *)(r0 + (0x2)); /* 0x301ae: ldrh.w r8, [r0, #0x2] */
    s0 = from_bits(r8); /* 0x301b2: vmov s0, r8 */
    s0 = (float)to_bits(s0); /* 0x301b6: vcvt.f32.u32 s0, s0 */
    *(float *)(r3 + (12)) = s0; /* 0x301ba: vstr s0, [r3, #12] */
    r8 = *(uint16_t *)(r0 + (0x4)); /* 0x301be: ldrh.w r8, [r0, #0x4] */
    r8 = r9 + (((uint32_t)r8 << 2)); /* 0x301c2: add.w r8, r9, r8, lsl #2 */
    s0 = *(float *)(r8 + (0)); /* 0x301c6: vldr s0, [r8] */
    *(float *)(r3 + (20)) = s0; /* 0x301ca: vstr s0, [r3, #20] */
    r8 = *(uint16_t *)(r0 + (0x6)); /* 0x301ce: ldrh.w r8, [r0, #0x6] */
    r8 = r7 + (((uint32_t)r8 << 2)); /* 0x301d2: add.w r8, r7, r8, lsl #2 */
    s0 = *(float *)(r8 + (0)); /* 0x301d6: vldr s0, [r8] */
    *(float *)(r3 + (28)) = s0; /* 0x301da: vstr s0, [r3, #28] */
    r0 = *(uint16_t *)(r0 + (0x8)); /* 0x301de: ldrh r0, [r0, #0x8] */
    r0 = r7 + (((uint32_t)r0 << 2)); /* 0x301e0: add.w r0, r7, r0, lsl #2 */
    s0 = *(float *)(r0 + (0)); /* 0x301e4: vldr s0, [r0] */
    *(float *)(r3 + (36)) = s0; /* 0x301e8: vstr s0, [r3, #36] */
    *(AliasWord *)(r1 + (0xc)) = r2; /* 0x301ec: str r2, [r1, #0xc] */
    *(AliasWord *)(r1 + (0x10)) = r2; /* 0x301ee: str r2, [r1, #0x10] */
    *(AliasWord *)(r1 + (0x14)) = r2; /* 0x301f0: str r2, [r1, #0x14] */
    *(AliasWord *)(r1 + (0x18)) = r2; /* 0x301f2: str r2, [r1, #0x18] */
    *(AliasWord *)(r1 + (0x1c)) = r2; /* 0x301f4: str r2, [r1, #0x1c] */
    *(AliasWord *)(r1 + (0x20)) = r2; /* 0x301f6: str r2, [r1, #0x20] */
    *(AliasWord *)(r1 + (0x30)) = r2; /* 0x301f8: str r2, [r1, #0x30] */
    *(AliasWord *)(r1 + (0x34)) = r2; /* 0x301fa: str r2, [r1, #0x34] */
    *(AliasWord *)(r1 + (0x38)) = r2; /* 0x301fc: str r2, [r1, #0x38] */
    *(AliasWord *)(r1 + (0x3c)) = r2; /* 0x301fe: str r2, [r1, #0x3c] */
    *(AliasWord *)(r1 + (0x40)) = r2; /* 0x30200: str r2, [r1, #0x40] */
    *(AliasWord *)(r1 + (0x44)) = r2; /* 0x30202: str r2, [r1, #0x44] */
    *(AliasWord *)(r1 + (0x68)) = r2; /* 0x30204: str r2, [r1, #0x68] */
    *(AliasWord *)(r1 + (0x6c)) = r2; /* 0x30206: str r2, [r1, #0x6c] */
    *(AliasWord *)(r1 + (0x70)) = r2; /* 0x30208: str r2, [r1, #0x70] */
    *(AliasWord *)(r1 + (0x74)) = r2; /* 0x3020a: str r2, [r1, #0x74] */
    *(AliasWord *)(r1 + (0x78)) = r2; /* 0x3020c: str r2, [r1, #0x78] */
    *(AliasWord *)(r1 + (0x7c)) = r2; /* 0x3020e: str r2, [r1, #0x7c] */
    *(AliasWord *)(r1 + (0x80)) = r2; /* 0x30210: str.w r2, [r1, #0x80] */
    *(AliasWord *)(r1 + (0x84)) = r2; /* 0x30214: str.w r2, [r1, #0x84] */
    *(AliasWord *)(r1 + (0x94)) = r2; /* 0x30218: str.w r2, [r1, #0x94] */
    *(AliasWord *)(r1 + (0x98)) = r2; /* 0x3021c: str.w r2, [r1, #0x98] */
    *(AliasWord *)(r1 + (0x9c)) = r2; /* 0x30220: str.w r2, [r1, #0x9c] */
    *(AliasWord *)(r1 + (0xa0)) = r2; /* 0x30224: str.w r2, [r1, #0xa0] */
    *(AliasWord *)(r1 + (0xa4)) = r2; /* 0x30228: str.w r2, [r1, #0xa4] */
    *(AliasWord *)(r1 + (0xa8)) = r2; /* 0x3022c: str.w r2, [r1, #0xa8] */
    *(AliasWord *)(r1 + (0xb8)) = r2; /* 0x30230: str.w r2, [r1, #0xb8] */
    *(AliasWord *)(r1 + (0xbc)) = r2; /* 0x30234: str.w r2, [r1, #0xbc] */
    *(AliasWord *)(r1 + (0xc0)) = r2; /* 0x30238: str.w r2, [r1, #0xc0] */
    *(AliasWord *)(r1 + (0xc4)) = r2; /* 0x3023c: str.w r2, [r1, #0xc4] */
    *(AliasWord *)(r1 + (0xc8)) = r2; /* 0x30240: str.w r2, [r1, #0xc8] */
    *(AliasWord *)(r1 + (0xcc)) = r2; /* 0x30244: str.w r2, [r1, #0xcc] */
    *(AliasWord *)(r1 + (0xdc)) = r2; /* 0x30248: str.w r2, [r1, #0xdc] */
    *(AliasWord *)(r1 + (0xe0)) = r2; /* 0x3024c: str.w r2, [r1, #0xe0] */
    *(AliasWord *)(r1 + (0xe4)) = r2; /* 0x30250: str.w r2, [r1, #0xe4] */
    s0 = 0x1.ebc83a0000000p-11f; /* 0x30254: vldr s0, [pc, #332] */
    *(AliasWord *)(r1 + (0xe8)) = r2; /* 0x30258: str.w r2, [r1, #0xe8] */
    *(AliasWord *)(r1 + (0xec)) = r2; /* 0x3025c: str.w r2, [r1, #0xec] */
    *(AliasWord *)(r1 + (0xf0)) = r2; /* 0x30260: str.w r2, [r1, #0xf0] */
    *(AliasWord *)(r1 + (0x100)) = r2; /* 0x30264: str.w r2, [r1, #0x100] */
    *(AliasWord *)(r1 + (0x104)) = r2; /* 0x30268: str.w r2, [r1, #0x104] */
    *(AliasWord *)(r1 + (0x108)) = r2; /* 0x3026c: str.w r2, [r1, #0x108] */
    *(AliasWord *)(r1 + (0x10c)) = r2; /* 0x30270: str.w r2, [r1, #0x10c] */
    *(AliasWord *)(r1 + (0x110)) = r2; /* 0x30274: str.w r2, [r1, #0x110] */
    *(AliasWord *)(r1 + (0x114)) = r2; /* 0x30278: str.w r2, [r1, #0x114] */
    *(float *)(r12 + (0)) = s8; /* 0x3027c: vstr s8, [r12] */
    *(float *)(r12 + (4)) = s9; /* 0x30280: vstr s9, [r12, #4] */
    *(float *)(r12 + (8)) = s1; /* 0x30284: vstr s1, [r12, #8] */
    *(float *)(r5 + (0)) = s2; /* 0x30288: vstr s2, [r5] */
    *(float *)(r5 + (4)) = s3; /* 0x3028c: vstr s3, [r5, #4] */
    *(float *)(r4 + (0)) = s4; /* 0x30290: vstr s4, [r4] */
    *(float *)(r4 + (4)) = s5; /* 0x30294: vstr s5, [r4, #4] */
    *(float *)(r4 + (8)) = s6; /* 0x30298: vstr s6, [r4, #8] */
    *(float *)(r6 + (0)) = s7; /* 0x3029c: vstr s7, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x302a0: vstr s0, [r6, #4] */
    update_tone_coefficients(); /* 0x302a4: bl 0x308a0 */
    r1 = r4 + (0x64); /* 0x302a8: add.w r1, r4, #0x64 */
    s0 = 0x1.82d64a0000000p+1f; /* 0x302ac: vldr s0, [pc, #248] */
    s1 = -0x1.e6842e0000000p-7f; /* 0x302b0: vldr s1, [pc, #248] */
    s2 = 0x1.6a634c0000000p-19f; /* 0x302b4: vldr s2, [pc, #248] */
    *(float *)(r1 + (0)) = s0; /* 0x302b8: vstr s0, [r1] */
    s3 = -0x1.a713ce0000000p-2f; /* 0x302bc: vldr s3, [pc, #244] */
    *(float *)(r1 + (4)) = s1; /* 0x302c0: vstr s1, [r1, #4] */
    r12 = r5 + (0x10); /* 0x302c4: add.w r12, r5, #0x10 */
    s4 = 0x1.27476c0000000p-20f; /* 0x302c8: vldr s4, [pc, #236] */
    *(float *)(r1 + (8)) = s2; /* 0x302cc: vstr s2, [r1, #8] */
    s5 = 0x1.42786c0000000p+2f; /* 0x302d0: vldr s5, [pc, #232] */
    *(float *)(r12 + (0)) = s3; /* 0x302d4: vstr s3, [r12] */
    r2 = r1 + (0x24); /* 0x302d8: add.w r2, r1, #0x24 */
    s6 = 0x1.f276c80000000p+0f; /* 0x302dc: vldr s6, [pc, #224] */
    *(float *)(r12 + (4)) = s4; /* 0x302e0: vstr s4, [r12, #4] */
    s7 = 0x1.a044ae0000000p-5f; /* 0x302e4: vldr s7, [pc, #220] */
    *(float *)(r2 + (0)) = s5; /* 0x302e8: vstr s5, [r2] */
    r4 = r5 + (0x18); /* 0x302ec: add.w r4, r5, #0x18 */
    s8 = 0x1.8cb8e00000000p-3f; /* 0x302f0: vldr s8, [pc, #212] */
    *(float *)(r2 + (4)) = s6; /* 0x302f4: vstr s6, [r2, #4] */
    s9 = 0x1.0c6f7a0000000p-21f; /* 0x302f8: vldr s9, [pc, #208] */
    *(float *)(r2 + (8)) = s7; /* 0x302fc: vstr s7, [r2, #8] */
    s10 = 0x1.1764320000000p+2f; /* 0x30300: vldr s10, [pc, #204] */
    *(float *)(r4 + (0)) = s8; /* 0x30304: vstr s8, [r4] */
    r0 = r1 + (0x48); /* 0x30308: add.w r0, r1, #0x48 */
    s11 = -0x1.d3f7ce0000000p+2f; /* 0x3030c: vldr s11, [pc, #196] */
    *(float *)(r4 + (4)) = s9; /* 0x30310: vstr s9, [r4, #4] */
    s12 = 0x1.79c8b60000000p+1f; /* 0x30314: vldr s12, [pc, #192] */
    *(float *)(r0 + (0)) = s10; /* 0x30318: vstr s10, [r0] */
    s13 = -0x1.a9045c0000000p+0f; /* 0x3031c: vldr s13, [pc, #188] */
    *(float *)(r0 + (4)) = s11; /* 0x30320: vstr s11, [r0, #4] */
    r5 = r4 + (0x8); /* 0x30324: add.w r5, r4, #0x8 */
    s14 = 0x1.52a6ba0000000p-1f; /* 0x30328: vldr s14, [pc, #180] */
    *(float *)(r0 + (8)) = s12; /* 0x3032c: vstr s12, [r0, #8] */
    s15 = 0x1.d3f7ce0000000p+2f; /* 0x30330: vldr s15, [pc, #176] */
    *(float *)(r5 + (0)) = s13; /* 0x30334: vstr s13, [r5] */
    r3 = r0 + (0x24); /* 0x30338: add.w r3, r0, #0x24 */
    s16 = 0x1.ac8d920000000p-12f; /* 0x3033c: vldr s16, [pc, #168] */
    *(float *)(r5 + (4)) = s14; /* 0x30340: vstr s14, [r5, #4] */
    s17 = 0x1.c56e340000000p-8f; /* 0x30344: vldr s17, [pc, #164] */
    *(float *)(r3 + (0)) = s15; /* 0x30348: vstr s15, [r3] */
    s18 = -0x1.e0aad00000000p-15f; /* 0x3034c: vldr s18, [pc, #160] */
    *(float *)(r3 + (4)) = s16; /* 0x30350: vstr s16, [r3, #4] */
    r6 = r4 + (0x10); /* 0x30354: add.w r6, r4, #0x10 */
    s19 = 0x1.1bd2c40000000p-10f; /* 0x30358: vldr s19, [pc, #152] */
    *(float *)(r3 + (8)) = s17; /* 0x3035c: vstr s17, [r3, #8] */
    *(float *)(r6 + (0)) = s18; /* 0x30360: vstr s18, [r6] */
    *(float *)(r6 + (4)) = s19; /* 0x30364: vstr s19, [r6, #4] */
    ; /* 0x30368: vpop {d8, d9} */
    return; /* 0x3036c: pop.w {r4, r5, r6, r7, r8, r9, r10, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s16 = 0, s17 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x303f8: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x303fc: subs r7, r1, #0x0 */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x303fe: ldr r0, [pc, #0x3fc] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x30400: ldr r4, [pc, #0x3fc] */
    r5 = 0x0; /* 0x30402: mov.w r5, #0x0 */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 1036); /* 0x30406: ldr r3, [pc, #0x3fc] */
    ; /* 0x30408: vpush {d8} */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x3040c: ldrh r1, [r2] */
    r8 = (uintptr_t)on;
    r1 = r0 + (((uint32_t)r1 << 2)); /* 0x30412: add.w r1, r0, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30416: vldr s0, [r1] */
    *(float *)(r4 + (0)) = s0; /* 0x3041a: vstr s0, [r4] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x3041e: ldrh r1, [r2, #0x2] */
    s0 = from_bits(r1); /* 0x30420: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x30424: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (8)) = s0; /* 0x30428: vstr s0, [r4, #8] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x3042c: ldrh r1, [r2, #0x4] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x3042e: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30432: vldr s0, [r1] */
    *(float *)(r4 + (16)) = s0; /* 0x30436: vstr s0, [r4, #16] */
    r1 = *(uint16_t *)(r2 + (0x6)); /* 0x3043a: ldrh r1, [r2, #0x6] */
    r1 = r0 + (((uint32_t)r1 << 2)); /* 0x3043c: add.w r1, r0, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30440: vldr s0, [r1] */
    *(float *)(r4 + (24)) = s0; /* 0x30444: vstr s0, [r4, #24] */
    r1 = *(uint16_t *)(r2 + (0x8)); /* 0x30448: ldrh r1, [r2, #0x8] */
    r0 = r0 + (((uint32_t)r1 << 2)); /* 0x3044a: add.w r0, r0, r1, lsl #2 */
    s0 = *(float *)(r0 + (0)); /* 0x3044e: vldr s0, [r0] */
    *(float *)(r4 + (32)) = s0; /* 0x30452: vstr s0, [r4, #32] */
    ; /* 0x30456: iteee gt */
    if (!z && n == v) { s16 = 0x1.a36e2e0000000p-14f; } /* 0x30458: vldrgt s16, [pc, #940] */
    ; /* 0x3045c: vpople {d8} */
    if (z || n != v) { return; } /* 0x30462: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    ; /* 0x30466: nop  */
L30468: s0 = *(float *)(r4 + (4)); /* 0x30468: vldr s0, [r4, #4] */
    s1 = *(float *)(r4 + (0)); /* 0x3046c: vldr s1, [r4] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x30470: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30474: vmrs APSR_nzcv, fpscr */
    if (z) { goto L304a2; } /* 0x30478: beq 0x304a2 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x3047a: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3047e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30494; } /* 0x30482: ble 0x30494 */
    s0 = (s0 + s16); /* 0x30484: vadd.f32 s0, s0, s16 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x30488: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3048c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L304a6; } /* 0x30490: ble 0x304a6 */
    goto L304a2; /* 0x30492: b 0x304a2 */
L30494: s0 = (s0 - s16); /* 0x30494: vsub.f32 s0, s0, s16 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x30498: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3049c: vmrs APSR_nzcv, fpscr */
    if (c) { goto L304a6; } /* 0x304a0: bhs 0x304a6 */
L304a2: s0 = s1; /* 0x304a2: vmov.f32 s0, s1 */
L304a6: *(float *)(r4 + (4)) = s0; /* 0x304a6: vstr s0, [r4, #4] */
    s0 = *(float *)(r4 + (28)); /* 0x304aa: vldr s0, [r4, #28] */
    s2 = *(float *)(r4 + (24)); /* 0x304ae: vldr s2, [r4, #24] */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x304b2: vcmp.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x304b6: vmrs APSR_nzcv, fpscr */
    if (z) { goto L304e4; } /* 0x304ba: beq 0x304e4 */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x304bc: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x304c0: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L304d6; } /* 0x304c4: ble 0x304d6 */
    s0 = (s0 + s16); /* 0x304c6: vadd.f32 s0, s0, s16 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x304ca: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x304ce: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L304e8; } /* 0x304d2: ble 0x304e8 */
    goto L304e4; /* 0x304d4: b 0x304e4 */
L304d6: s0 = (s0 - s16); /* 0x304d6: vsub.f32 s0, s0, s16 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x304da: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x304de: vmrs APSR_nzcv, fpscr */
    if (c) { goto L304e8; } /* 0x304e2: bhs 0x304e8 */
L304e4: s0 = s2; /* 0x304e4: vmov.f32 s0, s2 */
L304e8: *(float *)(r4 + (28)) = s0; /* 0x304e8: vstr s0, [r4, #28] */
    s1 = *(float *)(r4 + (36)); /* 0x304ec: vldr s1, [r4, #36] */
    s3 = *(float *)(r4 + (32)); /* 0x304f0: vldr s3, [r4, #32] */
    fn = (s1 < s3); fz = (s1 == s3); fv = (s1 != s1 || s3 != s3); fc = !fn; /* 0x304f4: vcmp.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x304f8: vmrs APSR_nzcv, fpscr */
    if (z) { goto L30526; } /* 0x304fc: beq 0x30526 */
    fn = (s3 < s1); fz = (s3 == s1); fv = (s3 != s3 || s1 != s1); fc = !fn; /* 0x304fe: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30502: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30518; } /* 0x30506: ble 0x30518 */
    s1 = (s1 + s16); /* 0x30508: vadd.f32 s1, s1, s16 */
    fn = (s1 < s3); fz = (s1 == s3); fv = (s1 != s1 || s3 != s3); fc = !fn; /* 0x3050c: vcmpe.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30510: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3052a; } /* 0x30514: ble 0x3052a */
    goto L30526; /* 0x30516: b 0x30526 */
L30518: s1 = (s1 - s16); /* 0x30518: vsub.f32 s1, s1, s16 */
    fn = (s1 < s3); fz = (s1 == s3); fv = (s1 != s1 || s3 != s3); fc = !fn; /* 0x3051c: vcmpe.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30520: vmrs APSR_nzcv, fpscr */
    if (c) { goto L3052a; } /* 0x30524: bhs 0x3052a */
L30526: s1 = s3; /* 0x30526: vmov.f32 s1, s3 */
L3052a: *(float *)(r4 + (36)) = s1; /* 0x3052a: vstr s1, [r4, #36] */
    r0 = *(uint8_t *)(r8 + (0)); /* 0x3052e: ldrb.w r0, [r8] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x30532: cmp r0, #0x0 */
    if (z) { goto L30888; } /* 0x30534: beq.w 0x30888 */
    r0 = (uintptr_t)data;
    fn = (s1 < s3); fz = (s1 == s3); fv = (s1 != s1 || s3 != s3); fc = !fn; /* 0x3053a: vcmp.f32 s1, s3 */
    r6 = r0 + (((uint32_t)r5 << 2)); /* 0x3053e: add.w r6, r0, r5, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30542: vmrs APSR_nzcv, fpscr */
    s17 = *(float *)(r6 + (0)); /* 0x30546: vldr s17, [r6] */
    ; /* 0x3054a: itt eq */
    if (z) { fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; } /* 0x3054c: vcmpeq.f32 s0, s2 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x30550: vmrseq APSR_nzcv, fpscr */
    if (!z) { goto L30568; } /* 0x30554: bne 0x30568 */
    s1 = *(float *)(r4 + (20)); /* 0x30556: vldr s1, [r4, #20] */
    s0 = *(float *)(r4 + (16)); /* 0x3055a: vldr s0, [r4, #16] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x3055e: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30562: vmrs APSR_nzcv, fpscr */
    if (z) { goto L30574; } /* 0x30566: beq 0x30574 */
L30568: s0 = *(float *)(r4 + (16)); /* 0x30568: vldr s0, [r4, #16] */
    *(float *)(r4 + (20)) = s0; /* 0x3056c: vstr s0, [r4, #20] */
    update_tone_coefficients(); /* 0x30570: bl 0x308a0 */
L30574: r3 = (uintptr_t)((uint8_t *)state + 100); /* 0x30574: ldr r3, [pc, #0x294] */
    r11 = (uintptr_t)((uint8_t *)state + 40); /* 0x30576: ldr.w r11, [pc, #0x298] */
    r2 = r3 - (0xc); /* 0x3057a: sub.w r2, r3, #0xc */
    *(float *)(r3 + (0)) = s17; /* 0x3057e: vstr s17, [r3] */
    s0 = *(float *)(r2 + (0)); /* 0x30582: vldr s0, [r2] */
    s7 = *(float *)(r2 + (4)); /* 0x30586: vldr s7, [r2, #4] */
    s2 = *(float *)(r3 + (4)); /* 0x3058a: vldr s2, [r3, #4] */
    s0 = (s17 * s0); /* 0x3058e: vmul.f32 s0, s17, s0 */
    s8 = *(float *)(r2 + (8)); /* 0x30592: vldr s8, [r2, #8] */
    s6 = *(float *)(r3 + (8)); /* 0x30596: vldr s6, [r3, #8] */
    r1 = r2 + (0x18); /* 0x3059a: add.w r1, r2, #0x18 */
    s0 = s0 + (s2 * s7); /* 0x3059e: vmla.f32 s0, s2, s7 */
    s5 = *(float *)(r11 + (0)); /* 0x305a2: vldr s5, [r11] */
    s1 = *(float *)(r1 + (4)); /* 0x305a6: vldr s1, [r1, #4] */
    s4 = *(float *)(r11 + (4)); /* 0x305aa: vldr s4, [r11, #4] */
    s3 = *(float *)(r1 + (8)); /* 0x305ae: vldr s3, [r1, #8] */
    r12 = r1 + (0x18); /* 0x305b2: add.w r12, r1, #0x18 */
    s0 = s0 + (s6 * s8); /* 0x305b6: vmla.f32 s0, s6, s8 */
    lr = r1 + (0xc); /* 0x305ba: add.w lr, r1, #0xc */
    r9 = r1 + (0x24); /* 0x305be: add.w r9, r1, #0x24 */
    r0 = r1 + (0x50); /* 0x305c2: add.w r0, r1, #0x50 */
    r10 = r0 - (0x20); /* 0x305c6: sub.w r10, r0, #0x20 */
    r2 = r0 + (0x10); /* 0x305ca: add.w r2, r0, #0x10 */
    s0 = s0 - (s1 * s5); /* 0x305ce: vmls.f32 s0, s1, s5 */
    r11 = r0 - (0x10); /* 0x305d2: sub.w r11, r0, #0x10 */
    s0 = s0 - (s3 * s4); /* 0x305d6: vmls.f32 s0, s3, s4 */
    *(float *)(r1 + (0)) = s0; /* 0x305da: vstr s0, [r1] */
    *(float *)(r3 + (8)) = s2; /* 0x305de: vstr s2, [r3, #8] */
    *(float *)(r3 + (4)) = s17; /* 0x305e2: vstr s17, [r3, #4] */
    *(float *)(r1 + (8)) = s1; /* 0x305e6: vstr s1, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x305ea: vstr s0, [r1, #4] */
    *(float *)(r12 + (0)) = s0; /* 0x305ee: vstr s0, [r12] */
    s2 = *(float *)(lr + (0)); /* 0x305f2: vldr s2, [lr] */
    s9 = *(float *)(lr + (4)); /* 0x305f6: vldr s9, [lr, #4] */
    s1 = *(float *)(r12 + (4)); /* 0x305fa: vldr s1, [r12, #4] */
    s2 = (s0 * s2); /* 0x305fe: vmul.f32 s2, s0, s2 */
    s7 = *(float *)(lr + (8)); /* 0x30602: vldr s7, [lr, #8] */
    s8 = *(float *)(r12 + (8)); /* 0x30606: vldr s8, [r12, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 48); /* 0x3060a: ldr r1, [pc, #0x208] */
    s2 = s2 + (s1 * s9); /* 0x3060c: vmla.f32 s2, s1, s9 */
    s3 = *(float *)(r9 + (4)); /* 0x30610: vldr s3, [r9, #4] */
    s6 = *(float *)(r1 + (0)); /* 0x30614: vldr s6, [r1] */
    s5 = *(float *)(r1 + (4)); /* 0x30618: vldr s5, [r1, #4] */
    s4 = *(float *)(r9 + (8)); /* 0x3061c: vldr s4, [r9, #8] */
    s2 = s2 + (s8 * s7); /* 0x30620: vmla.f32 s2, s8, s7 */
    s2 = s2 - (s3 * s6); /* 0x30624: vmls.f32 s2, s3, s6 */
    s2 = s2 - (s4 * s5); /* 0x30628: vmls.f32 s2, s4, s5 */
    *(float *)(r9 + (0)) = s2; /* 0x3062c: vstr s2, [r9] */
    *(float *)(r12 + (8)) = s1; /* 0x30630: vstr s1, [r12, #8] */
    *(float *)(r12 + (4)) = s0; /* 0x30634: vstr s0, [r12, #4] */
    *(float *)(r9 + (8)) = s3; /* 0x30638: vstr s3, [r9, #8] */
    *(float *)(r9 + (4)) = s2; /* 0x3063c: vstr s2, [r9, #4] */
    *(float *)(r0 + (0)) = s2; /* 0x30640: vstr s2, [r0] */
    s0 = *(float *)(r10 + (0)); /* 0x30644: vldr s0, [r10] */
    s12 = *(float *)(r10 + (4)); /* 0x30648: vldr s12, [r10, #4] */
    s6 = *(float *)(r0 + (4)); /* 0x3064c: vldr s6, [r0, #4] */
    s0 = (s2 * s0); /* 0x30650: vmul.f32 s0, s2, s0 */
    s11 = *(float *)(r10 + (8)); /* 0x30654: vldr s11, [r10, #8] */
    s3 = *(float *)(r0 + (8)); /* 0x30658: vldr s3, [r0, #8] */
    s10 = *(float *)(r10 + (12)); /* 0x3065c: vldr s10, [r10, #12] */
    s0 = s0 + (s6 * s12); /* 0x30660: vmla.f32 s0, s6, s12 */
    s9 = *(float *)(r0 + (12)); /* 0x30664: vldr s9, [r0, #12] */
    s8 = *(float *)(r11 + (4)); /* 0x30668: vldr s8, [r11, #4] */
    s4 = *(float *)(r2 + (4)); /* 0x3066c: vldr s4, [r2, #4] */
    s7 = *(float *)(r11 + (8)); /* 0x30670: vldr s7, [r11, #8] */
    s5 = *(float *)(r2 + (8)); /* 0x30674: vldr s5, [r2, #8] */
    s0 = s0 + (s3 * s11); /* 0x30678: vmla.f32 s0, s3, s11 */
    s1 = *(float *)(r2 + (12)); /* 0x3067c: vldr s1, [r2, #12] */
    s14 = *(float *)(r11 + (12)); /* 0x30680: vldr s14, [r11, #12] */
    s13 = *(float *)(r11 + (0)); /* 0x30684: vldr s13, [r11] */
    s0 = s0 + (s9 * s10); /* 0x30688: vmla.f32 s0, s9, s10 */
    s0 = s0 - (s4 * s8); /* 0x3068c: vmls.f32 s0, s4, s8 */
    s0 = s0 - (s5 * s7); /* 0x30690: vmls.f32 s0, s5, s7 */
    s0 = s0 - (s1 * s14); /* 0x30694: vmls.f32 s0, s1, s14 */
    s1 = (s0 / s13); /* 0x30698: vdiv.f32 s1, s0, s13 */
    *(float *)(r2 + (0)) = s1; /* 0x3069c: vstr s1, [r2] */
    *(float *)(r0 + (12)) = s3; /* 0x306a0: vstr s3, [r0, #12] */
    *(float *)(r0 + (8)) = s6; /* 0x306a4: vstr s6, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x306a8: vstr s2, [r0, #4] */
    *(float *)(r2 + (12)) = s5; /* 0x306ac: vstr s5, [r2, #12] */
    *(float *)(r2 + (8)) = s4; /* 0x306b0: vstr s4, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x306b4: vstr s1, [r2, #4] */
    s0 = *(float *)(r4 + (8)); /* 0x306b8: vldr s0, [r4, #8] */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x306bc: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x306c0: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L30786; } /* 0x306c4: bne 0x30786 */
    r2 = r0 + (0x2c); /* 0x306c6: add.w r2, r0, #0x2c */
    r10 = (uintptr_t)((uint8_t *)state + 56); /* 0x306ca: ldr.w r10, [pc, #0x14c] */
    r1 = r0 + (0x20); /* 0x306ce: add.w r1, r0, #0x20 */
    *(float *)(r2 + (0)) = s1; /* 0x306d2: vstr s1, [r2] */
    s2 = *(float *)(r1 + (0)); /* 0x306d6: vldr s2, [r1] */
    s9 = *(float *)(r1 + (4)); /* 0x306da: vldr s9, [r1, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x306de: vldr s3, [r2, #4] */
    s2 = (s1 * s2); /* 0x306e2: vmul.f32 s2, s1, s2 */
    s8 = *(float *)(r1 + (8)); /* 0x306e6: vldr s8, [r1, #8] */
    s7 = *(float *)(r2 + (8)); /* 0x306ea: vldr s7, [r2, #8] */
    r3 = r0 + (0x38); /* 0x306ee: add.w r3, r0, #0x38 */
    s2 = s2 + (s3 * s9); /* 0x306f2: vmla.f32 s2, s3, s9 */
    s6 = *(float *)(r10 + (0)); /* 0x306f6: vldr s6, [r10] */
    s0 = *(float *)(r3 + (4)); /* 0x306fa: vldr s0, [r3, #4] */
    s5 = *(float *)(r10 + (4)); /* 0x306fe: vldr s5, [r10, #4] */
    s4 = *(float *)(r3 + (8)); /* 0x30702: vldr s4, [r3, #8] */
    r12 = r0 + (0x50); /* 0x30706: add.w r12, r0, #0x50 */
    s2 = s2 + (s7 * s8); /* 0x3070a: vmla.f32 s2, s7, s8 */
    flags_add(r0, 0x44, &n, &z, &c, &v); r0 = r0 + (0x44); /* 0x3070e: adds r0, #0x44 */
    r9 = r0 + (0x18); /* 0x30710: add.w r9, r0, #0x18 */
    r11 = r10 + (0x8); /* 0x30714: add.w r11, r10, #0x8 */
    s2 = s2 - (s0 * s6); /* 0x30718: vmls.f32 s2, s0, s6 */
    s2 = s2 - (s4 * s5); /* 0x3071c: vmls.f32 s2, s4, s5 */
    *(float *)(r3 + (0)) = s2; /* 0x30720: vstr s2, [r3] */
    *(float *)(r2 + (8)) = s3; /* 0x30724: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x30728: vstr s1, [r2, #4] */
    *(float *)(r3 + (8)) = s0; /* 0x3072c: vstr s0, [r3, #8] */
    *(float *)(r3 + (4)) = s2; /* 0x30730: vstr s2, [r3, #4] */
    *(float *)(r12 + (0)) = s2; /* 0x30734: vstr s2, [r12] */
    s0 = *(float *)(r0 + (0)); /* 0x30738: vldr s0, [r0] */
    s9 = *(float *)(r0 + (4)); /* 0x3073c: vldr s9, [r0, #4] */
    s1 = *(float *)(r12 + (4)); /* 0x30740: vldr s1, [r12, #4] */
    s0 = (s2 * s0); /* 0x30744: vmul.f32 s0, s2, s0 */
    s8 = *(float *)(r0 + (8)); /* 0x30748: vldr s8, [r0, #8] */
    s7 = *(float *)(r12 + (8)); /* 0x3074c: vldr s7, [r12, #8] */
    s6 = *(float *)(r11 + (0)); /* 0x30750: vldr s6, [r11] */
    s0 = s0 + (s1 * s9); /* 0x30754: vmla.f32 s0, s1, s9 */
    s3 = *(float *)(r9 + (4)); /* 0x30758: vldr s3, [r9, #4] */
    s5 = *(float *)(r11 + (4)); /* 0x3075c: vldr s5, [r11, #4] */
    s4 = *(float *)(r9 + (8)); /* 0x30760: vldr s4, [r9, #8] */
    s0 = s0 + (s7 * s8); /* 0x30764: vmla.f32 s0, s7, s8 */
    s0 = s0 - (s3 * s6); /* 0x30768: vmls.f32 s0, s3, s6 */
    s0 = s0 - (s4 * s5); /* 0x3076c: vmls.f32 s0, s4, s5 */
    *(float *)(r9 + (0)) = s0; /* 0x30770: vstr s0, [r9] */
    *(float *)(r12 + (8)) = s1; /* 0x30774: vstr s1, [r12, #8] */
    *(float *)(r12 + (4)) = s2; /* 0x30778: vstr s2, [r12, #4] */
    *(float *)(r9 + (8)) = s3; /* 0x3077c: vstr s3, [r9, #8] */
    *(float *)(r9 + (4)) = s0; /* 0x30780: vstr s0, [r9, #4] */
    goto L30870; /* 0x30784: b 0x30870 */
L30786: r2 = (uintptr_t)((uint8_t *)state + 308); /* 0x30786: ldr r2, [pc, #0x94] */
    r12 = (uintptr_t)((uint8_t *)state + 72); /* 0x30788: ldr.w r12, [pc, #0x94] */
    r9 = r2 - (0xc); /* 0x3078c: sub.w r9, r2, #0xc */
    *(float *)(r2 + (0)) = s1; /* 0x30790: vstr s1, [r2] */
    s2 = *(float *)(r9 + (0)); /* 0x30794: vldr s2, [r9] */
    s9 = *(float *)(r9 + (4)); /* 0x30798: vldr s9, [r9, #4] */
    s0 = *(float *)(r2 + (4)); /* 0x3079c: vldr s0, [r2, #4] */
    s2 = (s1 * s2); /* 0x307a0: vmul.f32 s2, s1, s2 */
    s8 = *(float *)(r9 + (8)); /* 0x307a4: vldr s8, [r9, #8] */
    s7 = *(float *)(r2 + (8)); /* 0x307a8: vldr s7, [r2, #8] */
    r1 = r2 + (0xc); /* 0x307ac: add.w r1, r2, #0xc */
    s2 = s2 + (s0 * s9); /* 0x307b0: vmla.f32 s2, s0, s9 */
    s6 = *(float *)(r12 + (0)); /* 0x307b4: vldr s6, [r12] */
    s3 = *(float *)(r1 + (4)); /* 0x307b8: vldr s3, [r1, #4] */
    s5 = *(float *)(r12 + (4)); /* 0x307bc: vldr s5, [r12, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x307c0: vldr s4, [r1, #8] */
    r0 = r1 + (0x18); /* 0x307c4: add.w r0, r1, #0x18 */
    s2 = s2 + (s7 * s8); /* 0x307c8: vmla.f32 s2, s7, s8 */
    r11 = r0 - (0xc); /* 0x307cc: sub.w r11, r0, #0xc */
    r3 = r0 + (0xc); /* 0x307d0: add.w r3, r0, #0xc */
    r10 = r12 + (0x8); /* 0x307d4: add.w r10, r12, #0x8 */
    s2 = s2 - (s3 * s6); /* 0x307d8: vmls.f32 s2, s3, s6 */
    s2 = s2 - (s4 * s5); /* 0x307dc: vmls.f32 s2, s4, s5 */
    *(float *)(r1 + (0)) = s2; /* 0x307e0: vstr s2, [r1] */
    *(float *)(r2 + (8)) = s0; /* 0x307e4: vstr s0, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x307e8: vstr s1, [r2, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x307ec: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x307f0: vstr s2, [r1, #4] */
    *(float *)(r0 + (0)) = s2; /* 0x307f4: vstr s2, [r0] */
    goto L30824; /* 0x307f8: b 0x30824 */
L30824: s0 = *(float *)(r11 + (0)); /* 0x30824: vldr s0, [r11] */
    s9 = *(float *)(r11 + (4)); /* 0x30828: vldr s9, [r11, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x3082c: vldr s3, [r0, #4] */
    s0 = (s2 * s0); /* 0x30830: vmul.f32 s0, s2, s0 */
    s8 = *(float *)(r11 + (8)); /* 0x30834: vldr s8, [r11, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x30838: vldr s7, [r0, #8] */
    s6 = *(float *)(r10 + (0)); /* 0x3083c: vldr s6, [r10] */
    s0 = s0 + (s3 * s9); /* 0x30840: vmla.f32 s0, s3, s9 */
    s1 = *(float *)(r3 + (4)); /* 0x30844: vldr s1, [r3, #4] */
    s5 = *(float *)(r10 + (4)); /* 0x30848: vldr s5, [r10, #4] */
    s4 = *(float *)(r3 + (8)); /* 0x3084c: vldr s4, [r3, #8] */
    s0 = s0 + (s7 * s8); /* 0x30850: vmla.f32 s0, s7, s8 */
    s0 = s0 - (s1 * s6); /* 0x30854: vmls.f32 s0, s1, s6 */
    s0 = s0 - (s4 * s5); /* 0x30858: vmls.f32 s0, s4, s5 */
    *(float *)(r3 + (0)) = s0; /* 0x3085c: vstr s0, [r3] */
    *(float *)(r0 + (8)) = s3; /* 0x30860: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x30864: vstr s2, [r0, #4] */
    *(float *)(r3 + (8)) = s1; /* 0x30868: vstr s1, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x3086c: vstr s0, [r3, #4] */
L30870: s1 = *(float *)(r4 + (4)); /* 0x30870: vldr s1, [r4, #4] */
    s2 = 0x1.99999a0000000p-6f; /* 0x30874: vldr s2, [pc, #36] */
    s0 = (s0 * s1); /* 0x30878: vmul.f32 s0, s0, s1 */
    s0 = (s0 * s2); /* 0x3087c: vmul.f32 s0, s0, s2 */
    *(float *)(r6 + (0)) = s0; /* 0x30880: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x30884: vstr s0, [r6, #4] */
L30888: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x30888: adds r5, r5, #0x2 */
    flags_sub(r5, r7, &n, &z, &c, &v); /* 0x3088a: cmp r5, r7 */
    if (n != v) { goto L30468; } /* 0x3088c: blt.w 0x30468 */
    ; /* 0x30890: vpop {d8} */
    return; /* 0x30896: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
