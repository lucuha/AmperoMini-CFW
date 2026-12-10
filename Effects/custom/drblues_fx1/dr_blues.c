/* C transcription of DrBlues. Stock FX1 SHA-256: 228365dfe674e00914c02c524a9ebf5e5fa94503ed644755d88d0d4333543ca9 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[160];

static const float knob_curve[] = {
    -0x1.205bc00000000p-10f, -0x1.6f00680000000p-11f, 0x1.a36e2e0000000p-14f, 0x1.89374c0000000p-10f,
    0x1.a36e2e0000000p-9f, 0x1.3a92a40000000p-8f, 0x1.5b573e0000000p-8f, 0x1.bda5120000000p-9f,
    -0x1.a36e2e0000000p-10f, -0x1.2d77320000000p-7f, -0x1.1eb8520000000p-6f, -0x1.7dbf480000000p-6f,
    -0x1.73eab40000000p-6f, -0x1.930be00000000p-7f, 0x1.3dd9800000000p-7f, 0x1.58e21a0000000p-5f,
    0x1.4a8c160000000p-4f, 0x1.e8a71e0000000p-4f, 0x1.3404ea0000000p-3f, 0x1.57a7860000000p-3f,
    0x1.57a7860000000p-3f, 0x1.3404ea0000000p-3f, 0x1.e8a71e0000000p-4f, 0x1.4a8c160000000p-4f,
    0x1.58e21a0000000p-5f, 0x1.3dd9800000000p-7f, -0x1.930be00000000p-7f, -0x1.73eab40000000p-6f,
    -0x1.7dbf480000000p-6f, -0x1.1eb8520000000p-6f, -0x1.2d77320000000p-7f, -0x1.a36e2e0000000p-10f,
    0x1.bda5120000000p-9f, 0x1.5b573e0000000p-8f, 0x1.3a92a40000000p-8f, 0x1.a36e2e0000000p-9f,
    0x1.89374c0000000p-10f, 0x1.a36e2e0000000p-14f, -0x1.6f00680000000p-11f, -0x1.205bc00000000p-10f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.05186e0000000p-9f,
    0x1.05186e0000000p-8f, 0x1.87a4a40000000p-8f, 0x1.05186e0000000p-7f, 0x1.465e8a0000000p-7f,
    0x1.87a4a40000000p-7f, 0x1.c8eac00000000p-7f, 0x1.05186e0000000p-6f, 0x1.25bb7c0000000p-6f,
    0x1.465e8a0000000p-6f, 0x1.6701960000000p-6f, 0x1.87a4a40000000p-6f, 0x1.a847b20000000p-6f,
    0x1.c8eac00000000p-6f, 0x1.e98dce0000000p-6f, 0x1.051a860000000p-5f, 0x1.156c0e0000000p-5f,
    0x1.25bd940000000p-5f, 0x1.360f1c0000000p-5f, 0x1.4660a20000000p-5f, 0x1.56b2280000000p-5f,
    0x1.6703b00000000p-5f, 0x1.7755360000000p-5f, 0x1.87a6be0000000p-5f, 0x1.97f8440000000p-5f,
    0x1.a849cc0000000p-5f, 0x1.b89b520000000p-5f, 0x1.c8ecd80000000p-5f, 0x1.d93e600000000p-5f,
    0x1.e98fe60000000p-5f, 0x1.f9e16e0000000p-5f, 0x1.05197a0000000p-4f, 0x1.0d423e0000000p-4f,
    0x1.156c0e0000000p-4f, 0x1.1d94d00000000p-4f, 0x1.25bd940000000p-4f, 0x1.2de6580000000p-4f,
    0x1.360f1c0000000p-4f, 0x1.3e37de0000000p-4f, 0x1.4661ae0000000p-4f, 0x1.4e8a720000000p-4f,
    0x1.56b3360000000p-4f, 0x1.5edd060000000p-4f, 0x1.6705c80000000p-4f, 0x1.6f2e8c0000000p-4f,
    0x1.77585c0000000p-4f, 0x1.7f822c0000000p-4f, 0x1.87aaf00000000p-4f, 0x1.8fd4c00000000p-4f,
    0x1.97fe8e0000000p-4f, 0x1.a0285e0000000p-4f, 0x1.a8522e0000000p-4f, 0x1.b07bfe0000000p-4f,
    0x1.b8a5ce0000000p-4f, 0x1.c0d0aa0000000p-4f, 0x1.c8fb860000000p-4f, 0x1.d125560000000p-4f,
    0x1.d950340000000p-4f, 0x1.e17c1c0000000p-4f, 0x1.e9a6f80000000p-4f, 0x1.f1d2e00000000p-4f,
    0x1.f9feca0000000p-4f, 0x1.01155a0000000p-3f, 0x1.052bd40000000p-3f, 0x1.09424e0000000p-3f,
    0x1.0d59500000000p-3f, 0x1.116fca0000000p-3f, 0x1.1587500000000p-3f, 0x1.199ed80000000p-3f,
    0x1.1db65e0000000p-3f, 0x1.21ce6c0000000p-3f, 0x1.25e67a0000000p-3f, 0x1.29ff0c0000000p-3f,
    0x1.2e18260000000p-3f, 0x1.3231c60000000p-3f, 0x1.364b660000000p-3f, 0x1.3a658c0000000p-3f,
    0x1.3e80380000000p-3f, 0x1.429bf20000000p-3f, 0x1.46b7aa0000000p-3f, 0x1.4ad3ea0000000p-3f,
    0x1.4ef0ae0000000p-3f, 0x1.530e800000000p-3f, 0x1.572cd80000000p-3f, 0x1.5b4bb60000000p-3f,
    0x1.5f6ba00000000p-3f, 0x1.638c120000000p-3f, 0x1.67ad8e0000000p-3f, 0x1.6bd0180000000p-3f,
    0x1.6ff3ae0000000p-3f, 0x1.7418500000000p-3f, 0x1.783d7a0000000p-3f, 0x1.7c64340000000p-3f,
    0x1.808c820000000p-3f, 0x1.84b5560000000p-3f, 0x1.88e0440000000p-3f, 0x1.8d0c3e0000000p-3f,
    0x1.9139ca0000000p-3f, 0x1.9568e80000000p-3f, 0x1.99999a0000000p-3f, 0x1.9dcbde0000000p-3f,
    0x1.a2003a0000000p-3f, 0x1.a636b00000000p-3f, 0x1.aa6f400000000p-3f, 0x1.aea9600000000p-3f,
    0x1.b2e6220000000p-3f, 0x1.b725800000000p-3f, 0x1.bb66fa0000000p-3f, 0x1.bfab100000000p-3f,
    0x1.c3f1c80000000p-3f, 0x1.c83b1e0000000p-3f, 0x1.cc881e0000000p-3f, 0x1.d0d7be0000000p-3f,
    0x1.d52a840000000p-3f, 0x1.d980f60000000p-3f, 0x1.ddda8c0000000p-3f, 0x1.e238540000000p-3f,
    0x1.e699420000000p-3f, 0x1.eafee60000000p-3f, 0x1.ef68380000000p-3f, 0x1.f3d6400000000p-3f,
    0x1.f8487c0000000p-3f, 0x1.fcbff40000000p-3f, 0x1.009e120000000p-2f, 0x1.02deca0000000p-2f,
    0x1.0522200000000p-2f, 0x1.0768160000000p-2f, 0x1.09b1320000000p-2f, 0x1.0bfd2e0000000p-2f,
    0x1.0e4c520000000p-2f, 0x1.109e980000000p-2f, 0x1.12f48c0000000p-2f, 0x1.154de80000000p-2f,
    0x1.17aaac0000000p-2f, 0x1.1a0b5e0000000p-2f, 0x1.1c70440000000p-2f, 0x1.1ed8d40000000p-2f,
    0x1.2145d80000000p-2f, 0x1.23b7520000000p-2f, 0x1.262d400000000p-2f, 0x1.28a7e80000000p-2f,
    0x1.2b27880000000p-2f, 0x1.2dac260000000p-2f, 0x1.3036000000000p-2f, 0x1.32c51a0000000p-2f,
    0x1.3559f60000000p-2f, 0x1.37f4dc0000000p-2f, 0x1.3a95860000000p-2f, 0x1.3d3c7a0000000p-2f,
    0x1.3fe9fa0000000p-2f, 0x1.429e0a0000000p-2f, 0x1.4558ea0000000p-2f, 0x1.481b220000000p-2f,
    0x1.4ae46c0000000p-2f, 0x1.4db5960000000p-2f, 0x1.508e580000000p-2f, 0x1.536f7e0000000p-2f,
    0x1.5658c40000000p-2f, 0x1.594ab20000000p-2f, 0x1.5c45880000000p-2f, 0x1.5f49d00000000p-2f,
    0x1.6257420000000p-2f, 0x1.656eac0000000p-2f, 0x1.68900c0000000p-2f, 0x1.6bbbe80000000p-2f,
    0x1.6ef2840000000p-2f, 0x1.7234660000000p-2f, 0x1.75814a0000000p-2f, 0x1.78da3c0000000p-2f,
    0x1.7c3efa0000000p-2f, 0x1.7fb04e0000000p-2f, 0x1.832e7c0000000p-2f, 0x1.86b9c40000000p-2f,
    0x1.8a52ac0000000p-2f, 0x1.8df9be0000000p-2f, 0x1.91aef60000000p-2f, 0x1.9573220000000p-2f,
    0x1.9946800000000p-2f, 0x1.9d299a0000000p-2f, 0x1.a11cf40000000p-2f, 0x1.a5208e0000000p-2f,
    0x1.a935760000000p-2f, 0x1.ad5bac0000000p-2f, 0x1.b193f60000000p-2f, 0x1.b5dee00000000p-2f,
    0x1.ba3ca80000000p-2f, 0x1.beae180000000p-2f, 0x1.c333760000000p-2f, 0x1.c7cd8a0000000p-2f,
    0x1.cc7c960000000p-2f, 0x1.d141640000000p-2f, 0x1.d61cbc0000000p-2f, 0x1.db0ea20000000p-2f,
    0x1.e018620000000p-2f, 0x1.e539fc0000000p-2f, 0x1.ea743a0000000p-2f, 0x1.efc82a0000000p-2f,
    0x1.f535ca0000000p-2f, 0x1.fabe6a0000000p-2f, 0x1.0031060000000p-1f, 0x1.0310fe0000000p-1f,
    0x1.05ff600000000p-1f, 0x1.08fc720000000p-1f, 0x1.0c08b80000000p-1f, 0x1.0f24520000000p-1f,
    0x1.124fec0000000p-1f, 0x1.158bc60000000p-1f, 0x1.18d8660000000p-1f, 0x1.1c35f00000000p-1f,
    0x1.1fa50a0000000p-1f, 0x1.2325f60000000p-1f, 0x1.26b95e0000000p-1f, 0x1.2a5f840000000p-1f,
    0x1.2e18ce0000000p-1f, 0x1.31e5e20000000p-1f, 0x1.35c7040000000p-1f, 0x1.39bcdc0000000p-1f,
    0x1.3dc7ac0000000p-1f, 0x1.41e83e0000000p-1f, 0x1.461ed60000000p-1f, 0x1.4a6bf80000000p-1f,
    0x1.4ed04e0000000p-1f, 0x1.534c3c0000000p-1f, 0x1.57e06a0000000p-1f, 0x1.5c8d3a0000000p-1f,
    0x1.61537a0000000p-1f, 0x1.66336a0000000p-1f, 0x1.6b2df60000000p-1f, 0x1.70435e0000000p-1f,
    0x1.7574700000000p-1f, 0x1.7ac1d20000000p-1f, 0x1.802be80000000p-1f, 0x1.85b39e0000000p-1f,
    0x1.8b59580000000p-1f, 0x1.911dde0000000p-1f, 0x1.9701da0000000p-1f, 0x1.9d05f20000000p-1f,
    0x1.a32ad00000000p-1f, 0x1.a9711a0000000p-1f, 0x1.afd9980000000p-1f, 0x1.b665160000000p-1f,
    0x1.bd143c0000000p-1f, 0x1.c3e7d20000000p-1f, 0x1.cae07e0000000p-1f, 0x1.d1ff0c0000000p-1f,
    0x1.d944680000000p-1f, 0x1.e0b1360000000p-1f, 0x1.e846620000000p-1f, 0x1.f004960000000p-1f,
    0x1.f7ecde0000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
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
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23a84: push {r4, lr} */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 160); /* 0x23a86: ldr r3, [pc, #0x228] */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 1184); /* 0x23a88: ldr.w r12, [pc, #0x22c] */
    ; /* 0x23a8c: vpush {d8, d9, d10, d11, d12, d13, d14} */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x23a90: ldrh r1, [r0] */
    r2 = r3 + (((uint32_t)r1 << 2)); /* 0x23a92: add.w r2, r3, r1, lsl #2 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23a96: ldr r1, [pc, #0x21c] */
    s16 = *(float *)(r2 + (0)); /* 0x23a98: vldr s16, [r2] */
    *(float *)(r1 + (20)) = s16; /* 0x23a9c: vstr s16, [r1, #20] */
    r2 = *(uint16_t *)(r0 + (0x2)); /* 0x23aa0: ldrh r2, [r0, #0x2] */
    r2 = r12 + (((uint32_t)r2 << 2)); /* 0x23aa2: add.w r2, r12, r2, lsl #2 */
    s17 = *(float *)(r2 + (0)); /* 0x23aa6: vldr s17, [r2] */
    *(float *)(r1 + (28)) = s17; /* 0x23aaa: vstr s17, [r1, #28] */
    r0 = *(uint16_t *)(r0 + (0x4)); /* 0x23aae: ldrh r0, [r0, #0x4] */
    s0 = 0x0.0p+0f; /* 0x23ab0: vldr s0, [pc, #520] */
    r2 = 0x0; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x23ab4: movs r2, #0x0 */
    r3 = r3 + (((uint32_t)r0 << 2)); /* 0x23ab6: add.w r3, r3, r0, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 40); /* 0x23aba: ldr r0, [pc, #0x204] */
    s1 = *(float *)(r3 + (0)); /* 0x23abc: vldr s1, [r3] */
    *(float *)(r1 + (36)) = s1; /* 0x23ac0: vstr s1, [r1, #36] */
    *(float *)(r1 + (0)) = s0; /* 0x23ac4: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x23ac8: vstr s0, [r1, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x23acc: vstr s0, [r1, #8] */
    *(float *)(r1 + (12)) = s0; /* 0x23ad0: vstr s0, [r1, #12] */
    *(AliasWord *)(r0 + (0x40)) = r2; /* 0x23ad4: str r2, [r0, #0x40] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23ad6: movs r1, #0xa0 */
    *(AliasWord *)(r0 + (0x44)) = r2; /* 0x23ad8: str r2, [r0, #0x44] */
    *(AliasWord *)(r0 + (0x48)) = r2; /* 0x23ada: str r2, [r0, #0x48] */
    *(AliasWord *)(r0 + (0x4c)) = r2; /* 0x23adc: str r2, [r0, #0x4c] */
    *(AliasWord *)(r0 + (0x50)) = r2; /* 0x23ade: str r2, [r0, #0x50] */
    *(AliasWord *)(r0 + (0x54)) = r2; /* 0x23ae0: str r2, [r0, #0x54] */
    *(AliasWord *)(r0 + (0x58)) = r2; /* 0x23ae2: str r2, [r0, #0x58] */
    *(AliasWord *)(r0 + (0x5c)) = r2; /* 0x23ae4: str r2, [r0, #0x5c] */
    *(AliasWord *)(r0 + (0x60)) = r2; /* 0x23ae6: str r2, [r0, #0x60] */
    *(AliasWord *)(r0 + (0x64)) = r2; /* 0x23ae8: str r2, [r0, #0x64] */
    *(AliasWord *)(r0 + (0x68)) = r2; /* 0x23aea: str r2, [r0, #0x68] */
    *(AliasWord *)(r0 + (0x6c)) = r2; /* 0x23aec: str r2, [r0, #0x6c] */
    *(AliasWord *)(r0 + (0x70)) = r2; /* 0x23aee: str r2, [r0, #0x70] */
    *(AliasWord *)(r0 + (0x74)) = r2; /* 0x23af0: str r2, [r0, #0x74] */
    *(AliasWord *)(r0 + (0x78)) = r2; /* 0x23af2: str r2, [r0, #0x78] */
    *(AliasWord *)(r0 + (0x7c)) = r2; /* 0x23af4: str r2, [r0, #0x7c] */
    *(AliasWord *)(r0 + (0xc8)) = r2; /* 0x23af6: str.w r2, [r0, #0xc8] */
    *(AliasWord *)(r0 + (0xcc)) = r2; /* 0x23afa: str.w r2, [r0, #0xcc] */
    *(AliasWord *)(r0 + (0xd0)) = r2; /* 0x23afe: str.w r2, [r0, #0xd0] */
    *(AliasWord *)(r0 + (0xd4)) = r2; /* 0x23b02: str.w r2, [r0, #0xd4] */
    *(AliasWord *)(r0 + (0xd8)) = r2; /* 0x23b06: str.w r2, [r0, #0xd8] */
    *(AliasWord *)(r0 + (0xdc)) = r2; /* 0x23b0a: str.w r2, [r0, #0xdc] */
    *(AliasWord *)(r0 + (0xe0)) = r2; /* 0x23b0e: str.w r2, [r0, #0xe0] */
    *(AliasWord *)(r0 + (0xe4)) = r2; /* 0x23b12: str.w r2, [r0, #0xe4] */
    *(AliasWord *)(r0 + (0xe8)) = r2; /* 0x23b16: str.w r2, [r0, #0xe8] */
    *(AliasWord *)(r0 + (0xec)) = r2; /* 0x23b1a: str.w r2, [r0, #0xec] */
    *(AliasWord *)(r0 + (0xf0)) = r2; /* 0x23b1e: str.w r2, [r0, #0xf0] */
    *(AliasWord *)(r0 + (0xf4)) = r2; /* 0x23b22: str.w r2, [r0, #0xf4] */
    *(AliasWord *)(r0 + (0xf8)) = r2; /* 0x23b26: str.w r2, [r0, #0xf8] */
    *(AliasWord *)(r0 + (0xfc)) = r2; /* 0x23b2a: str.w r2, [r0, #0xfc] */
    *(AliasWord *)(r0 + (0x100)) = r2; /* 0x23b2e: str.w r2, [r0, #0x100] */
    *(AliasWord *)(r0 + (0x104)) = r2; /* 0x23b32: str.w r2, [r0, #0x104] */
    *(AliasWord *)(r0 + (0x108)) = r2; /* 0x23b36: str.w r2, [r0, #0x108] */
    *(AliasWord *)(r0 + (0x10c)) = r2; /* 0x23b3a: str.w r2, [r0, #0x10c] */
    r0 = r0 + (0x110); /* 0x23b3e: add.w r0, r0, #0x110 */
    memset((void*)r0, 0, r1); /* 0x23b42: bl 0x2392c */
    r0 = (uintptr_t)((uint8_t *)state + 472); /* 0x23b46: ldr r0, [pc, #0x17c] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23b48: movs r1, #0xa0 */
    memset((void*)r0, 0, r1); /* 0x23b4a: bl 0x2392c */
    s0 = 0x1.34362c0000000p+7f; /* 0x23b4e: vldr s0, [pc, #376] */
    s4 = 0x1.d0d6e00000000p+3f; /* 0x23b52: vldr s4, [pc, #376] */
    s3 = 0x1.a22c180000000p+5f; /* 0x23b56: vldr s3, [pc, #376] */
    s7 = 0x1.d69d660000000p+2f; /* 0x23b5a: vldr s7, [pc, #376] */
    s2 = 0x1.0408380000000p-1f; /* 0x23b5e: vldr s2, [pc, #376] */
    s11 = 0x1.0610240000000p-5f; /* 0x23b62: vldr s11, [pc, #376] */
    s1 = 0x1.90bf240000000p-1f; /* 0x23b66: vldr s1, [pc, #376] */
    s12 = 0x1.e0ff740000000p-7f; /* 0x23b6a: vldr s12, [pc, #376] */
    s4 = s4 + (s16 * s0); /* 0x23b6e: vmla.f32 s4, s16, s0 */
    s15 = -0x1.e770160000000p+0f; /* 0x23b72: vldr s15, [pc, #372] */
    s0 = 0x1.3319ce0000000p-4f; /* 0x23b76: vldr s0, [pc, #372] */
    s7 = s7 + (s16 * s3); /* 0x23b7a: vmla.f32 s7, s16, s3 */
    s11 = s11 + (s17 * s2); /* 0x23b7e: vmla.f32 s11, s17, s2 */
    s12 = s12 - (s17 * s1); /* 0x23b82: vmls.f32 s12, s17, s1 */
    s18 = -0x1.3067460000000p+7f; /* 0x23b86: vldr s18, [pc, #360] */
    s5 = 0x1.c883d00000000p+3f; /* 0x23b8a: vldr s5, [pc, #360] */
    s14 = 0x1.0d8c7e0000000p+0f; /* 0x23b8e: vldr s14, [pc, #360] */
    s8 = -0x1.fd5ffe0000000p+0f; /* 0x23b92: vldr s8, [pc, #360] */
    s2 = 0x1.08301a0000000p-2f; /* 0x23b96: vldr s2, [pc, #360] */
    r2 = (uintptr_t)((uint8_t *)state + 40); /* 0x23b9a: ldr r2, [pc, #0x124] */
    r3 = r2 + (0x20); /* 0x23b9c: add.w r3, r2, #0x20 */
    s28 = 0x1.cee0200000000p-1f; /* 0x23ba0: vldr s28, [pc, #352] */
    s6 = 0x1.95e8380000000p-1f; /* 0x23ba4: vldr s6, [pc, #352] */
    s1 = 1.000000e+00f; /* 0x23ba8: vmov.f32 s1, #1.000000e+00 */
    s27 = -0x1.92411c0000000p+5f; /* 0x23bac: vldr s27, [pc, #348] */
    s9 = 0x1.c582020000000p+2f; /* 0x23bb0: vldr s9, [pc, #348] */
    s24 = 0x1.2bc8960000000p-1f; /* 0x23bb4: vldr s24, [pc, #348] */
    s26 = 0x1.fabff20000000p-1f; /* 0x23bb8: vldr s26, [pc, #348] */
    s10 = 0x1.45dae40000000p-2f; /* 0x23bbc: vldr s10, [pc, #348] */
    s3 = -0x1.ff60f60000000p+0f; /* 0x23bc0: vldr s3, [pc, #348] */
    s25 = 0x1.196dda0000000p-2f; /* 0x23bc4: vldr s25, [pc, #348] */
    s13 = 0x1.1ba0900000000p-6f; /* 0x23bc8: vldr s13, [pc, #348] */
    s5 = -s5 + (s16 * s18); /* 0x23bcc: vnmls.f32 s5, s16, s18 */
    s0 = -s0 + (s16 * s15); /* 0x23bd0: vnmls.f32 s0, s16, s15 */
    s14 = (s16 + s14); /* 0x23bd4: vadd.f32 s14, s16, s14 */
    s15 = 0x1.4969160000000p-3f; /* 0x23bd8: vldr s15, [pc, #336] */
    s18 = -0x1.c506a40000000p-2f; /* 0x23bdc: vldr s18, [pc, #336] */
    s19 = 0x1.9d13b60000000p-2f; /* 0x23be0: vldr s19, [pc, #336] */
    s20 = -0x1.f3067a0000000p-4f; /* 0x23be4: vldr s20, [pc, #336] */
    s21 = -0x1.5dcd000000000p+1f; /* 0x23be8: vldr s21, [pc, #336] */
    s22 = 0x1.3bc3e40000000p+1f; /* 0x23bec: vldr s22, [pc, #336] */
    s23 = -0x1.77db860000000p-1f; /* 0x23bf0: vldr s23, [pc, #336] */
    *(float *)(r2 + (0)) = s4; /* 0x23bf4: vstr s4, [r2] */
    *(float *)(r2 + (4)) = s0; /* 0x23bf8: vstr s0, [r2, #4] */
    s6 = -s6 + (s16 * s28); /* 0x23bfc: vnmls.f32 s6, s16, s28 */
    *(float *)(r2 + (8)) = s5; /* 0x23c00: vstr s5, [r2, #8] */
    *(float *)(r3 + (0)) = s14; /* 0x23c04: vstr s14, [r3] */
    *(float *)(r3 + (4)) = s0; /* 0x23c08: vstr s0, [r3, #4] */
    s2 = -s2 + (s16 * s8); /* 0x23c0c: vnmls.f32 s2, s16, s8 */
    *(float *)(r3 + (8)) = s6; /* 0x23c10: vstr s6, [r3, #8] */
    *(float *)(r2 + (16)) = s15; /* 0x23c14: vstr s15, [r2, #16] */
    *(float *)(r2 + (20)) = s18; /* 0x23c18: vstr s18, [r2, #20] */
    *(float *)(r2 + (24)) = s19; /* 0x23c1c: vstr s19, [r2, #24] */
    *(float *)(r2 + (28)) = s20; /* 0x23c20: vstr s20, [r2, #28] */
    *(float *)(r3 + (16)) = s1; /* 0x23c24: vstr s1, [r3, #16] */
    s9 = -s9 + (s16 * s27); /* 0x23c28: vnmls.f32 s9, s16, s27 */
    *(float *)(r3 + (20)) = s21; /* 0x23c2c: vstr s21, [r3, #20] */
    *(float *)(r3 + (24)) = s22; /* 0x23c30: vstr s22, [r3, #24] */
    r0 = r2 + (0x80); /* 0x23c34: add.w r0, r2, #0x80 */
    s13 = -s13 + (s17 * s25); /* 0x23c38: vnmls.f32 s13, s17, s25 */
    *(float *)(r3 + (28)) = s23; /* 0x23c3c: vstr s23, [r3, #28] */
    s10 = -s10 + (s16 * s26); /* 0x23c40: vnmls.f32 s10, s16, s26 */
    s17 = (s16 + s24); /* 0x23c44: vadd.f32 s17, s16, s24 */
    *(float *)(r0 + (0)) = s7; /* 0x23c48: vstr s7, [r0] */
    *(float *)(r0 + (4)) = s2; /* 0x23c4c: vstr s2, [r0, #4] */
    r1 = r0 + (0x24); /* 0x23c50: add.w r1, r0, #0x24 */
    *(float *)(r0 + (8)) = s9; /* 0x23c54: vstr s9, [r0, #8] */
    *(float *)(r1 + (0)) = s17; /* 0x23c58: vstr s17, [r1] */
    s8 = 0x1.00c4000000000p+0f; /* 0x23c5c: vldr s8, [pc, #232] */
    s4 = 0x1.fd60340000000p-1f; /* 0x23c60: vldr s4, [pc, #232] */
    s16 = 0x1.fee8320000000p-1f; /* 0x23c64: vldr s16, [pc, #232] */
    s5 = -0x1.65df000000000p+0f; /* 0x23c68: vldr s5, [pc, #232] */
    s0 = 0x1.d39be60000000p-2f; /* 0x23c6c: vldr s0, [pc, #232] */
    *(float *)(r1 + (4)) = s2; /* 0x23c70: vstr s2, [r1, #4] */
    *(float *)(r1 + (8)) = s10; /* 0x23c74: vstr s10, [r1, #8] */
    *(float *)(r0 + (24)) = s8; /* 0x23c78: vstr s8, [r0, #24] */
    *(float *)(r0 + (28)) = s3; /* 0x23c7c: vstr s3, [r0, #28] */
    *(float *)(r0 + (32)) = s4; /* 0x23c80: vstr s4, [r0, #32] */
    *(float *)(r1 + (24)) = s1; /* 0x23c84: vstr s1, [r1, #24] */
    *(float *)(r1 + (28)) = s3; /* 0x23c88: vstr s3, [r1, #28] */
    *(float *)(r1 + (32)) = s16; /* 0x23c8c: vstr s16, [r1, #32] */
    *(float *)(r0 + (12)) = s11; /* 0x23c90: vstr s11, [r0, #12] */
    *(float *)(r0 + (16)) = s12; /* 0x23c94: vstr s12, [r0, #16] */
    *(float *)(r0 + (20)) = s13; /* 0x23c98: vstr s13, [r0, #20] */
    *(float *)(r1 + (12)) = s1; /* 0x23c9c: vstr s1, [r1, #12] */
    *(float *)(r1 + (16)) = s5; /* 0x23ca0: vstr s5, [r1, #16] */
    *(float *)(r1 + (20)) = s0; /* 0x23ca4: vstr s0, [r1, #20] */
    ; /* 0x23ca8: vpop {d8, d9, d10, d11, d12, d13, d14} */
    return; /* 0x23cac: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    float scratch[49];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23d5c: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 160); /* 0x23d60: ldr r0, [pc, #0x3fc] */
    r10 = r1; /* 0x23d62: mov r10, r1 */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x23d64: ldr r5, [pc, #0x3fc] */
    ; /* 0x23d66: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x23d6c: ldrh r1, [r2] */
    s17 = 0x0.0p+0f; /* 0x23d6e: vldr s17, [pc, #1016] */
    r11 = (uintptr_t)on;
    r8 = 0x0; /* 0x23d76: mov.w r8, #0x0 */
    r1 = r0 + (((uint32_t)r1 << 2)); /* 0x23d7a: add.w r1, r0, r1, lsl #2 */
    s19 = *(float *)(r1 + (0)); /* 0x23d7e: vldr s19, [r1] */
    *(float *)(r5 + (16)) = s19; /* 0x23d82: vstr s19, [r5, #16] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x23d86: ldrh r1, [r2, #0x2] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 1184); /* 0x23d88: ldr r3, [pc, #0x3e0] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x23d8a: add.w r1, r3, r1, lsl #2 */
    s21 = *(float *)(r1 + (0)); /* 0x23d8e: vldr s21, [r1] */
    *(float *)(r5 + (24)) = s21; /* 0x23d92: vstr s21, [r5, #24] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x23d96: ldrh r1, [r2, #0x4] */
    r0 = r0 + (((uint32_t)r1 << 2)); /* 0x23d98: add.w r0, r0, r1, lsl #2 */
    s0 = *(float *)(r0 + (0)); /* 0x23d9c: vldr s0, [r0] */
    *(float *)(r5 + (32)) = s0; /* 0x23da0: vstr s0, [r5, #32] */
    s2 = *(float *)(r5 + (36)); /* 0x23da4: vldr s2, [r5, #36] */
    s1 = 0x1.47ae140000000p-8f; /* 0x23da8: vldr s1, [pc, #964] */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x23dac: vcmp.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23db0: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23dde; } /* 0x23db4: beq 0x23dde */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x23db6: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23dba: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23dd0; } /* 0x23dbe: ble 0x23dd0 */
    s18 = (s2 + s1); /* 0x23dc0: vadd.f32 s18, s2, s1 */
    fn = (s18 < s0); fz = (s18 == s0); fv = (s18 != s18 || s0 != s0); fc = !fn; /* 0x23dc4: vcmpe.f32 s18, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23dc8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23de2; } /* 0x23dcc: ble 0x23de2 */
    goto L23dde; /* 0x23dce: b 0x23dde */
L23dd0: s18 = (s2 - s1); /* 0x23dd0: vsub.f32 s18, s2, s1 */
    fn = (s18 < s0); fz = (s18 == s0); fv = (s18 != s18 || s0 != s0); fc = !fn; /* 0x23dd4: vcmpe.f32 s18, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23dd8: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23de2; } /* 0x23ddc: bhs 0x23de2 */
L23dde: s18 = s0; /* 0x23dde: vmov.f32 s18, s0 */
L23de2: flags_sub(r10, 0x0, &n, &z, &c, &v); /* 0x23de2: cmp.w r10, #0x0 */
    *(float *)(r5 + (36)) = s18; /* 0x23de6: vstr s18, [r5, #36] */
    ; /* 0x23dea: itttt le */
    ; /* 0x23dee: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x23df4: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s11 = 0x1.0d8c7e0000000p+0f; /* 0x23df8: vldr s11, [pc, #888] */
    s16 = 0x1.cee0200000000p-1f; /* 0x23dfc: vldr s16, [pc, #888] */
    s2 = 0x1.95e8380000000p-1f; /* 0x23e00: vldr s2, [pc, #888] */
    s15 = 0x1.a22c180000000p+5f; /* 0x23e04: vldr s15, [pc, #888] */
    s3 = 0x1.d69d660000000p+2f; /* 0x23e08: vldr s3, [pc, #888] */
    s14 = -0x1.fd5ffe0000000p+0f; /* 0x23e0c: vldr s14, [pc, #888] */
    s1 = 0x1.08301a0000000p-2f; /* 0x23e10: vldr s1, [pc, #888] */
    s12 = -0x1.92411c0000000p+5f; /* 0x23e14: vldr s12, [pc, #888] */
    s0 = 0x1.c582020000000p+2f; /* 0x23e18: vldr s0, [pc, #888] */
    s13 = 0x1.2bc8960000000p-1f; /* 0x23e1c: vldr s13, [pc, #888] */
    s4 = 0x1.d0d6e00000000p+3f; /* 0x23e20: vldr s4, [pc, #888] */
    s27 = 0x1.34362c0000000p+7f; /* 0x23e24: vldr s27, [pc, #888] */
    s5 = 0x1.3319ce0000000p-4f; /* 0x23e28: vldr s5, [pc, #888] */
    s26 = -0x1.e770160000000p+0f; /* 0x23e2c: vldr s26, [pc, #888] */
    s6 = 0x1.c883d00000000p+3f; /* 0x23e30: vldr s6, [pc, #888] */
    s25 = -0x1.3067460000000p+7f; /* 0x23e34: vldr s25, [pc, #888] */
    s7 = 0x1.45dae40000000p-2f; /* 0x23e38: vldr s7, [pc, #888] */
    s24 = 0x1.fabff20000000p-1f; /* 0x23e3c: vldr s24, [pc, #888] */
    s8 = 0x1.0610240000000p-5f; /* 0x23e40: vldr s8, [pc, #888] */
    s23 = 0x1.0408380000000p-1f; /* 0x23e44: vldr s23, [pc, #888] */
    s9 = 0x1.e0ff740000000p-7f; /* 0x23e48: vldr s9, [pc, #888] */
    s22 = 0x1.90bf240000000p-1f; /* 0x23e4c: vldr s22, [pc, #888] */
    s10 = 0x1.1ba0900000000p-6f; /* 0x23e50: vldr s10, [pc, #888] */
    s20 = 0x1.196dda0000000p-2f; /* 0x23e54: vldr s20, [pc, #888] */
    s4 = s4 + (s19 * s27); /* 0x23e58: vmla.f32 s4, s19, s27 */
    s5 = -s5 + (s19 * s26); /* 0x23e5c: vnmls.f32 s5, s19, s26 */
    s6 = -s6 + (s19 * s25); /* 0x23e60: vnmls.f32 s6, s19, s25 */
    s7 = -s7 + (s19 * s24); /* 0x23e64: vnmls.f32 s7, s19, s24 */
    s8 = s8 + (s21 * s23); /* 0x23e68: vmla.f32 s8, s21, s23 */
    *(float *)(sp + (164)) = s4; /* 0x23e6c: vstr s4, [sp, #164] */
    s9 = s9 - (s21 * s22); /* 0x23e70: vmls.f32 s9, s21, s22 */
    *(float *)(sp + (40)) = s5; /* 0x23e74: vstr s5, [sp, #40] */
    s10 = -s10 + (s21 * s20); /* 0x23e78: vnmls.f32 s10, s21, s20 */
    *(float *)(sp + (160)) = s6; /* 0x23e7c: vstr s6, [sp, #160] */
    r6 = (uintptr_t)((uint8_t *)state + 168); /* 0x23e80: ldr r6, [pc, #0x350] */
    *(float *)(sp + (136)) = s7; /* 0x23e82: vstr s7, [sp, #136] */
    *(float *)(sp + (132)) = s8; /* 0x23e86: vstr s8, [sp, #132] */
    *(float *)(sp + (128)) = s9; /* 0x23e8a: vstr s9, [sp, #128] */
    r0 = r6 - (0x80); /* 0x23e8e: sub.w r0, r6, #0x80 */
    *(float *)(sp + (124)) = s10; /* 0x23e92: vstr s10, [sp, #124] */
    s4 = *(float *)(r0 + (16)); /* 0x23e96: vldr s4, [r0, #16] */
    s2 = -s2 + (s19 * s16); /* 0x23e9a: vnmls.f32 s2, s19, s16 */
    *(float *)(sp + (36)) = s4; /* 0x23e9e: vstr s4, [sp, #36] */
    s4 = *(float *)(r0 + (20)); /* 0x23ea2: vldr s4, [r0, #20] */
    s3 = s3 + (s19 * s15); /* 0x23ea6: vmla.f32 s3, s19, s15 */
    *(float *)(sp + (120)) = s4; /* 0x23eaa: vstr s4, [sp, #120] */
    s4 = *(float *)(r0 + (24)); /* 0x23eae: vldr s4, [r0, #24] */
    s1 = -s1 + (s19 * s14); /* 0x23eb2: vnmls.f32 s1, s19, s14 */
    *(float *)(sp + (116)) = s4; /* 0x23eb6: vstr s4, [sp, #116] */
    s4 = *(float *)(r0 + (28)); /* 0x23eba: vldr s4, [r0, #28] */
    flags_add(r0, 0x20, &n, &z, &c, &v); r0 = r0 + (0x20); /* 0x23ebe: adds r0, #0x20 */
    *(float *)(sp + (112)) = s4; /* 0x23ec0: vstr s4, [sp, #112] */
    s4 = *(float *)(r0 + (28)); /* 0x23ec4: vldr s4, [r0, #28] */
    s30 = *(float *)(r0 + (20)); /* 0x23ec8: vldr s30, [r0, #20] */
    s26 = *(float *)(r0 + (24)); /* 0x23ecc: vldr s26, [r0, #24] */
    *(float *)(sp + (100)) = s4; /* 0x23ed0: vstr s4, [sp, #100] */
    s4 = *(float *)(r6 + (28)); /* 0x23ed4: vldr s4, [r6, #28] */
    s25 = *(float *)(r0 + (16)); /* 0x23ed8: vldr s25, [r0, #16] */
    s24 = *(float *)(r6 + (24)); /* 0x23edc: vldr s24, [r6, #24] */
    *(float *)(sp + (96)) = s4; /* 0x23ee0: vstr s4, [sp, #96] */
    s4 = *(float *)(r6 + (32)); /* 0x23ee4: vldr s4, [r6, #32] */
    flags_add(r0, 0x84, &n, &z, &c, &v); r0 = r0 + (0x84); /* 0x23ee8: adds r0, #0x84 */
    *(float *)(sp + (92)) = s4; /* 0x23eea: vstr s4, [sp, #92] */
    s4 = *(float *)(r0 + (28)); /* 0x23eee: vldr s4, [r0, #28] */
    s0 = -s0 + (s19 * s12); /* 0x23ef2: vnmls.f32 s0, s19, s12 */
    *(float *)(sp + (88)) = s4; /* 0x23ef6: vstr s4, [sp, #88] */
    s4 = *(float *)(r0 + (32)); /* 0x23efa: vldr s4, [r0, #32] */
    *(float *)(sp + (84)) = s4; /* 0x23efe: vstr s4, [sp, #84] */
    s4 = *(float *)(r0 + (24)); /* 0x23f02: vldr s4, [r0, #24] */
    *(float *)(sp + (56)) = s4; /* 0x23f06: vstr s4, [sp, #56] */
    *(float *)(sp + (152)) = s2; /* 0x23f0a: vstr s2, [sp, #152] */
    *(float *)(sp + (148)) = s3; /* 0x23f0e: vstr s3, [sp, #148] */
    *(float *)(sp + (44)) = s1; /* 0x23f12: vstr s1, [sp, #44] */
    *(float *)(sp + (144)) = s0; /* 0x23f16: vstr s0, [sp, #144] */
    s0 = (s19 + s11); /* 0x23f1a: vadd.f32 s0, s19, s11 */
    *(float *)(sp + (156)) = s0; /* 0x23f1e: vstr s0, [sp, #156] */
    s0 = (s19 + s13); /* 0x23f22: vadd.f32 s0, s19, s13 */
    *(float *)(sp + (140)) = s0; /* 0x23f26: vstr s0, [sp, #140] */
    ; /* 0x23f2a: nop  */
L23f2c: r0 = *(uint8_t *)(r11 + (0)); /* 0x23f2c: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23f30: cmp r0, #0x0 */
    if (z) { goto L24574; } /* 0x23f32: beq.w 0x24574 */
    r0 = (uintptr_t)data;
    s0 = *(float *)(r5 + (20)); /* 0x23f38: vldr s0, [r5, #20] */
    r9 = r0 + (((uint32_t)r8 << 2)); /* 0x23f3c: add.w r9, r0, r8, lsl #2 */
    s7 = *(float *)(r9 + (0)); /* 0x23f40: vldr s7, [r9] */
    fn = (s0 < s19); fz = (s0 == s19); fv = (s0 != s0 || s19 != s19); fc = !fn; /* 0x23f44: vcmp.f32 s0, s19 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f48: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23fb4; } /* 0x23f4c: beq 0x23fb4 */
    s1 = *(float *)(sp + (40)); /* 0x23f4e: vldr s1, [sp, #40] */
    s0 = *(float *)(sp + (44)); /* 0x23f52: vldr s0, [sp, #44] */
    r2 = (uintptr_t)((uint8_t *)state + 40); /* 0x23f56: ldr r2, [pc, #0x280] */
    *(float *)(r5 + (20)) = s19; /* 0x23f58: vstr s19, [r5, #20] */
    s2 = *(float *)(sp + (164)); /* 0x23f5c: vldr s2, [sp, #164] */
    r0 = r2 + (0x20); /* 0x23f60: add.w r0, r2, #0x20 */
    *(float *)(r2 + (0)) = s2; /* 0x23f64: vstr s2, [r2] */
    *(float *)(r2 + (4)) = s1; /* 0x23f68: vstr s1, [r2, #4] */
    s2 = *(float *)(sp + (160)); /* 0x23f6c: vldr s2, [sp, #160] */
    r1 = r0 + (0x84); /* 0x23f70: add.w r1, r0, #0x84 */
    *(float *)(r2 + (8)) = s2; /* 0x23f74: vstr s2, [r2, #8] */
    s2 = *(float *)(sp + (156)); /* 0x23f78: vldr s2, [sp, #156] */
    *(float *)(r0 + (0)) = s2; /* 0x23f7c: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23f80: vstr s1, [r0, #4] */
    s1 = *(float *)(sp + (152)); /* 0x23f84: vldr s1, [sp, #152] */
    *(float *)(r0 + (8)) = s1; /* 0x23f88: vstr s1, [r0, #8] */
    s1 = *(float *)(sp + (148)); /* 0x23f8c: vldr s1, [sp, #148] */
    *(float *)(r6 + (0)) = s1; /* 0x23f90: vstr s1, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x23f94: vstr s0, [r6, #4] */
    s1 = *(float *)(sp + (144)); /* 0x23f98: vldr s1, [sp, #144] */
    *(float *)(r6 + (8)) = s1; /* 0x23f9c: vstr s1, [r6, #8] */
    s1 = *(float *)(sp + (140)); /* 0x23fa0: vldr s1, [sp, #140] */
    *(float *)(r1 + (0)) = s1; /* 0x23fa4: vstr s1, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x23fa8: vstr s0, [r1, #4] */
    s0 = *(float *)(sp + (136)); /* 0x23fac: vldr s0, [sp, #136] */
    *(float *)(r1 + (8)) = s0; /* 0x23fb0: vstr s0, [r1, #8] */
L23fb4: s0 = *(float *)(r5 + (28)); /* 0x23fb4: vldr s0, [r5, #28] */
    fn = (s0 < s21); fz = (s0 == s21); fv = (s0 != s0 || s21 != s21); fc = !fn; /* 0x23fb8: vcmp.f32 s0, s21 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fbc: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23ff8; } /* 0x23fc0: beq 0x23ff8 */
    r0 = (uintptr_t)((uint8_t *)state + 204); /* 0x23fc2: ldr r0, [pc, #0x218] */
    s1 = 1.000000e+00f; /* 0x23fc4: vmov.f32 s1, #1.000000e+00 */
    s2 = -0x1.65df000000000p+0f; /* 0x23fc8: vldr s2, [pc, #532] */
    s3 = 0x1.d39be60000000p-2f; /* 0x23fcc: vldr s3, [pc, #532] */
    *(float *)(r5 + (28)) = s21; /* 0x23fd0: vstr s21, [r5, #28] */
    s0 = *(float *)(sp + (132)); /* 0x23fd4: vldr s0, [sp, #132] */
    *(float *)(r6 + (12)) = s0; /* 0x23fd8: vstr s0, [r6, #12] */
    s0 = *(float *)(sp + (128)); /* 0x23fdc: vldr s0, [sp, #128] */
    *(float *)(r6 + (16)) = s0; /* 0x23fe0: vstr s0, [r6, #16] */
    s0 = *(float *)(sp + (124)); /* 0x23fe4: vldr s0, [sp, #124] */
    *(float *)(r6 + (20)) = s0; /* 0x23fe8: vstr s0, [r6, #20] */
    *(float *)(r0 + (12)) = s1; /* 0x23fec: vstr s1, [r0, #12] */
    *(float *)(r0 + (16)) = s2; /* 0x23ff0: vstr s2, [r0, #16] */
    *(float *)(r0 + (20)) = s3; /* 0x23ff4: vstr s3, [r0, #20] */
L23ff8: s0 = 0x1.6666660000000p-1f; /* 0x23ff8: vldr s0, [pc, #492] */
    r1 = (uintptr_t)((uint8_t *)state + 104); /* 0x23ffc: ldr r1, [pc, #0x1ec] */
    s22 = 3.000000e+00f; /* 0x23ffe: vmov.f32 s22, #3.000000e+00 */
    r0 = r1 + (0x20); /* 0x24002: add.w r0, r1, #0x20 */
    s23 = 2.000000e+00f; /* 0x24006: vmov.f32 s23, #2.000000e+00 */
    r2 = r1 - (0x40); /* 0x2400a: sub.w r2, r1, #0x40 */
    r3 = r0 - (0x40); /* 0x2400e: sub.w r3, r0, #0x40 */
    s6 = 0x1.7e35400000000p+0f; /* 0x24012: vldr s6, [pc, #476] */
    s5 = 0x1.363d700000000p+5f; /* 0x24016: vldr s5, [pc, #476] */
    s4 = 0x1.b3851e0000000p+3f; /* 0x2401a: vldr s4, [pc, #476] */
    s3 = 0x1.2051ec0000000p+5f; /* 0x2401e: vldr s3, [pc, #476] */
    s2 = 0x1.d6147a0000000p+3f; /* 0x24022: vldr s2, [pc, #476] */
    s1 = 0x1.a0147a0000000p+5f; /* 0x24026: vldr s1, [pc, #476] */
    s7 = (s7 * s0); /* 0x2402a: vmul.f32 s7, s7, s0 */
    *(float *)(r1 + (0)) = s7; /* 0x2402e: vstr s7, [r1] */
    s0 = *(float *)(r2 + (0)); /* 0x24032: vldr s0, [r2] */
    s10 = *(float *)(r2 + (4)); /* 0x24036: vldr s10, [r2, #4] */
    s8 = *(float *)(r1 + (4)); /* 0x2403a: vldr s8, [r1, #4] */
    s0 = (s7 * s0); /* 0x2403e: vmul.f32 s0, s7, s0 */
    s12 = *(float *)(r2 + (8)); /* 0x24042: vldr s12, [r2, #8] */
    s11 = *(float *)(r1 + (8)); /* 0x24046: vldr s11, [r1, #8] */
    s13 = *(float *)(r3 + (4)); /* 0x2404a: vldr s13, [r3, #4] */
    s0 = s0 + (s8 * s10); /* 0x2404e: vmla.f32 s0, s8, s10 */
    s9 = *(float *)(r0 + (4)); /* 0x24052: vldr s9, [r0, #4] */
    s14 = *(float *)(r0 + (8)); /* 0x24056: vldr s14, [r0, #8] */
    s15 = *(float *)(r3 + (8)); /* 0x2405a: vldr s15, [r3, #8] */
    s16 = *(float *)(r3 + (0)); /* 0x2405e: vldr s16, [r3] */
    s0 = s0 + (s11 * s12); /* 0x24062: vmla.f32 s0, s11, s12 */
    s0 = s0 - (s9 * s13); /* 0x24066: vmls.f32 s0, s9, s13 */
    s0 = s0 - (s14 * s15); /* 0x2406a: vmls.f32 s0, s14, s15 */
    s10 = (s0 / s16); /* 0x2406e: vdiv.f32 s10, s0, s16 */
    *(float *)(r0 + (0)) = s10; /* 0x24072: vstr s10, [r0] */
    *(float *)(r1 + (8)) = s8; /* 0x24076: vstr s8, [r1, #8] */
    *(float *)(r1 + (4)) = s7; /* 0x2407a: vstr s7, [r1, #4] */
    *(float *)(r0 + (8)) = s9; /* 0x2407e: vstr s9, [r0, #8] */
    *(float *)(r0 + (4)) = s10; /* 0x24082: vstr s10, [r0, #4] */
    *(float *)(r1 + (16)) = s10; /* 0x24086: vstr s10, [r1, #16] */
    s0 = *(float *)(sp + (36)); /* 0x2408a: vldr s0, [sp, #36] */
    s7 = *(float *)(r1 + (20)); /* 0x2408e: vldr s7, [r1, #20] */
    s12 = *(float *)(sp + (120)); /* 0x24092: vldr s12, [sp, #120] */
    s0 = (s10 * s0); /* 0x24096: vmul.f32 s0, s10, s0 */
    s8 = *(float *)(r1 + (24)); /* 0x2409a: vldr s8, [r1, #24] */
    s13 = *(float *)(r1 + (28)); /* 0x2409e: vldr s13, [r1, #28] */
    s9 = *(float *)(r0 + (20)); /* 0x240a2: vldr s9, [r0, #20] */
    s0 = s0 + (s7 * s12); /* 0x240a6: vmla.f32 s0, s7, s12 */
    s12 = *(float *)(sp + (116)); /* 0x240aa: vldr s12, [sp, #116] */
    s11 = *(float *)(r0 + (24)); /* 0x240ae: vldr s11, [r0, #24] */
    s14 = *(float *)(r0 + (28)); /* 0x240b2: vldr s14, [r0, #28] */
    s0 = s0 + (s8 * s12); /* 0x240b6: vmla.f32 s0, s8, s12 */
    s12 = *(float *)(sp + (112)); /* 0x240ba: vldr s12, [sp, #112] */
    s0 = s0 + (s13 * s12); /* 0x240be: vmla.f32 s0, s13, s12 */
    s12 = *(float *)(sp + (100)); /* 0x240c2: vldr s12, [sp, #100] */
    s0 = s0 - (s9 * s30); /* 0x240c6: vmls.f32 s0, s9, s30 */
    s0 = s0 - (s11 * s26); /* 0x240ca: vmls.f32 s0, s11, s26 */
    s0 = s0 - (s14 * s12); /* 0x240ce: vmls.f32 s0, s14, s12 */
    s20 = (s0 / s25); /* 0x240d2: vdiv.f32 s20, s0, s25 */
    *(float *)(r0 + (16)) = s20; /* 0x240d6: vstr s20, [r0, #16] */
    *(float *)(r1 + (28)) = s8; /* 0x240da: vstr s8, [r1, #28] */
    *(float *)(r1 + (24)) = s7; /* 0x240de: vstr s7, [r1, #24] */
    *(float *)(r1 + (20)) = s10; /* 0x240e2: vstr s10, [r1, #20] */
    *(float *)(r0 + (28)) = s11; /* 0x240e6: vstr s11, [r0, #28] */
    *(float *)(r0 + (24)) = s9; /* 0x240ea: vstr s9, [r0, #24] */
    *(float *)(r0 + (20)) = s20; /* 0x240ee: vstr s20, [r0, #20] */
    *(float *)(r5 + (0)) = s20; /* 0x240f2: vstr s20, [r5] */
    s0 = *(float *)(r5 + (4)); /* 0x240f6: vldr s0, [r5, #4] */
    s7 = (s20 - s0); /* 0x240fa: vsub.f32 s7, s20, s0 */
    fn = (s17 < s0); fz = (s17 == s0); fv = (s17 != s17 || s0 != s0); fc = !fn; /* 0x240fe: vcmpe.f32 s17, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24102: vmrs APSR_nzcv, fpscr */
    s10 = (s7 / s22); /* 0x24106: vdiv.f32 s10, s7, s22 */
    s8 = -(s0); /* 0x2410a: vneg.f32 s8, s0 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x2410e: vcmpe.f32 s0, #0 */
    s9 = (!z && n == v) ? s8 : s0; /* 0x24112: vselgt.f32 s9, s8, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24116: vmrs APSR_nzcv, fpscr */
    s8 = s0; /* 0x2411a: vmov.f32 s8, s0 */
    s8 = s8 + (s10 * s23); /* 0x2411e: vmla.f32 s8, s10, s23 */
    s7 = s0; /* 0x24122: vmov.f32 s7, s0 */
    s7 = s7 + (s10 * s22); /* 0x24126: vmla.f32 s7, s10, s22 */
    s10 = (s0 + s10); /* 0x2412a: vadd.f32 s10, s0, s10 */
    ; /* 0x2412e: ite lo */
    if (!c) { r0 = 0xffffffff; } /* 0x24130: movlo.w r0, #0xffffffff */
    if (c) { r0 = 0x1; } /* 0x24134: movhs r0, #0x1 */
    s0 = (s9 * s9); /* 0x24136: vmul.f32 s0, s9, s9 */
    s12 = from_bits(r0); /* 0x2413a: vmov s12, r0 */
    fn = (s17 < s10); fz = (s17 == s10); fv = (s17 != s17 || s10 != s10); fc = !fn; /* 0x2413e: vcmpe.f32 s17, s10 */
    s14 = -(s10); /* 0x24142: vneg.f32 s14, s10 */
    s11 = (s0 * s9); /* 0x24146: vmul.f32 s11, s0, s9 */
    s12 = (float)(int32_t)to_bits(s12); /* 0x2414a: vcvt.f32.s32 s12, s12 */
    s13 = (s6 * s11); /* 0x2414e: vmul.f32 s13, s6, s11 */
    s11 = s11 + (s3 * s0); /* 0x24152: vmla.f32 s11, s3, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24156: vmrs APSR_nzcv, fpscr */
    s13 = s13 + (s5 * s0); /* 0x2415a: vmla.f32 s13, s5, s0 */
    goto L24208; /* 0x2415e: b 0x24208 */
L24208: fn = (s10 < 0.0f); fz = (s10 == 0.0f); fv = (s10 != s10 || 0.0f != 0.0f); fc = !fn; /* 0x24208: vcmpe.f32 s10, #0 */
    s0 = (!z && n == v) ? s14 : s10; /* 0x2420c: vselgt.f32 s0, s14, s10 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24210: vmrs APSR_nzcv, fpscr */
    s13 = s13 + (s4 * s9); /* 0x24214: vmla.f32 s13, s4, s9 */
    s11 = s11 + (s2 * s9); /* 0x24218: vmla.f32 s11, s2, s9 */
    s9 = (s13 * s12); /* 0x2421c: vmul.f32 s9, s13, s12 */
    s10 = (s11 + s1); /* 0x24220: vadd.f32 s10, s11, s1 */
    s27 = (s9 / s10); /* 0x24224: vdiv.f32 s27, s9, s10 */
    ; /* 0x24228: ite lo */
    if (!c) { r0 = 0xffffffff; } /* 0x2422a: movlo.w r0, #0xffffffff */
    if (c) { r0 = 0x1; } /* 0x2422e: movhs r0, #0x1 */
    s9 = (s0 * s0); /* 0x24230: vmul.f32 s9, s0, s0 */
    s11 = from_bits(r0); /* 0x24234: vmov s11, r0 */
    fn = (s17 < s8); fz = (s17 == s8); fv = (s17 != s17 || s8 != s8); fc = !fn; /* 0x24238: vcmpe.f32 s17, s8 */
    s13 = -(s8); /* 0x2423c: vneg.f32 s13, s8 */
    s10 = (s9 * s0); /* 0x24240: vmul.f32 s10, s9, s0 */
    s11 = (float)(int32_t)to_bits(s11); /* 0x24244: vcvt.f32.s32 s11, s11 */
    s12 = (s6 * s10); /* 0x24248: vmul.f32 s12, s6, s10 */
    s10 = s10 + (s3 * s9); /* 0x2424c: vmla.f32 s10, s3, s9 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24250: vmrs APSR_nzcv, fpscr */
    s12 = s12 + (s5 * s9); /* 0x24254: vmla.f32 s12, s5, s9 */
    fn = (s8 < 0.0f); fz = (s8 == 0.0f); fv = (s8 != s8 || 0.0f != 0.0f); fc = !fn; /* 0x24258: vcmpe.f32 s8, #0 */
    s9 = (!z && n == v) ? s13 : s8; /* 0x2425c: vselgt.f32 s9, s13, s8 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24260: vmrs APSR_nzcv, fpscr */
    s12 = s12 + (s4 * s0); /* 0x24264: vmla.f32 s12, s4, s0 */
    s10 = s10 + (s2 * s0); /* 0x24268: vmla.f32 s10, s2, s0 */
    s0 = (s12 * s11); /* 0x2426c: vmul.f32 s0, s12, s11 */
    s8 = (s10 + s1); /* 0x24270: vadd.f32 s8, s10, s1 */
    s28 = (s0 / s8); /* 0x24274: vdiv.f32 s28, s0, s8 */
    ; /* 0x24278: ite lo */
    if (!c) { r0 = 0xffffffff; } /* 0x2427a: movlo.w r0, #0xffffffff */
    if (c) { r0 = 0x1; } /* 0x2427e: movhs r0, #0x1 */
    s0 = (s9 * s9); /* 0x24280: vmul.f32 s0, s9, s9 */
    s10 = from_bits(r0); /* 0x24284: vmov s10, r0 */
    fn = (s17 < s7); fz = (s17 == s7); fv = (s17 != s17 || s7 != s7); fc = !fn; /* 0x24288: vcmpe.f32 s17, s7 */
    s12 = -(s7); /* 0x2428c: vneg.f32 s12, s7 */
    s8 = (s0 * s9); /* 0x24290: vmul.f32 s8, s0, s9 */
    s10 = (float)(int32_t)to_bits(s10); /* 0x24294: vcvt.f32.s32 s10, s10 */
    s11 = (s6 * s8); /* 0x24298: vmul.f32 s11, s6, s8 */
    s8 = s8 + (s3 * s0); /* 0x2429c: vmla.f32 s8, s3, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x242a0: vmrs APSR_nzcv, fpscr */
    s11 = s11 + (s5 * s0); /* 0x242a4: vmla.f32 s11, s5, s0 */
    fn = (s7 < 0.0f); fz = (s7 == 0.0f); fv = (s7 != s7 || 0.0f != 0.0f); fc = !fn; /* 0x242a8: vcmpe.f32 s7, #0 */
    s0 = (!z && n == v) ? s12 : s7; /* 0x242ac: vselgt.f32 s0, s12, s7 */
    n = fn; z = fz; c = fc; v = fv; /* 0x242b0: vmrs APSR_nzcv, fpscr */
    s11 = s11 + (s4 * s9); /* 0x242b4: vmla.f32 s11, s4, s9 */
    s8 = s8 + (s2 * s9); /* 0x242b8: vmla.f32 s8, s2, s9 */
    s7 = (s11 * s10); /* 0x242bc: vmul.f32 s7, s11, s10 */
    s8 = (s8 + s1); /* 0x242c0: vadd.f32 s8, s8, s1 */
    s29 = (s7 / s8); /* 0x242c4: vdiv.f32 s29, s7, s8 */
    ; /* 0x242c8: ite lo */
    if (!c) { r0 = 0xffffffff; } /* 0x242ca: movlo.w r0, #0xffffffff */
    if (c) { r0 = 0x1; } /* 0x242ce: movhs r0, #0x1 */
    s8 = (s0 * s0); /* 0x242d0: vmul.f32 s8, s0, s0 */
    s7 = from_bits(r0); /* 0x242d4: vmov s7, r0 */
    r1 = (uintptr_t)((uint8_t *)state + 312); /* 0x242d8: ldr r1, [pc, #0x2b0] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x242da: movs r2, #0x90 */
    s16 = s17; /* 0x242dc: vmov.f32 s16, s17 */
    s9 = (s8 * s0); /* 0x242e0: vmul.f32 s9, s8, s0 */
    s7 = (float)(int32_t)to_bits(s7); /* 0x242e4: vcvt.f32.s32 s7, s7 */
    r7 = r1; /* 0x242e8: mov r7, r1 */
    r0 = r7 + (0x10); /* 0x242ea: add.w r0, r7, #0x10 */
    s6 = (s6 * s9); /* 0x242ee: vmul.f32 s6, s6, s9 */
    s9 = s9 + (s3 * s8); /* 0x242f2: vmla.f32 s9, s3, s8 */
    s6 = s6 + (s5 * s8); /* 0x242f6: vmla.f32 s6, s5, s8 */
    s9 = s9 + (s2 * s0); /* 0x242fa: vmla.f32 s9, s2, s0 */
    s6 = s6 + (s4 * s0); /* 0x242fe: vmla.f32 s6, s4, s0 */
    s1 = (s9 + s1); /* 0x24302: vadd.f32 s1, s9, s1 */
    s0 = (s6 * s7); /* 0x24306: vmul.f32 s0, s6, s7 */
    s31 = (s0 / s1); /* 0x2430a: vdiv.f32 s31, s0, s1 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x2430e: bl 0x238b2 */
    *(float *)(r7 + (12)) = s27; /* 0x24312: vstr s27, [r7, #12] */
    *(float *)(r7 + (8)) = s28; /* 0x24316: vstr s28, [r7, #8] */
    r4 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x2431a: ldr r4, [pc, #0x274] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x2431c: movs r0, #0x27 */
    *(float *)(r7 + (4)) = s29; /* 0x2431e: vstr s29, [r7, #4] */
    *(float *)(r7 + (0)) = s31; /* 0x24322: vstr s31, [r7] */
    ; /* 0x24326: nop  */
L24328: r2 = r7 + (((uint32_t)r0 << 2)); /* 0x24328: add.w r2, r7, r0, lsl #2 */
    r1 = r4 + (((uint32_t)r0 << 2)); /* 0x2432c: add.w r1, r4, r0, lsl #2 */
    s3 = *(float *)(r2 + (0)); /* 0x24330: vldr s3, [r2] */
    s2 = *(float *)(r1 + (0)); /* 0x24334: vldr s2, [r1] */
    s1 = *(float *)(r2 + (-4)); /* 0x24338: vldr s1, [r2, #-4] */
    s0 = *(float *)(r1 + (-4)); /* 0x2433c: vldr s0, [r1, #-4] */
    s16 = s16 + (s2 * s3); /* 0x24340: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x24344: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x24346: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x2434a: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L24328; } /* 0x2434e: bgt 0x24328 */
    r0 = (uintptr_t)((uint8_t *)state + 240); /* 0x24350: ldr r0, [pc, #0x240] */
    *(float *)(r5 + (4)) = s20; /* 0x24352: vstr s20, [r5, #4] */
    r1 = r0 + (0x24); /* 0x24356: add.w r1, r0, #0x24 */
    *(float *)(r0 + (0)) = s16; /* 0x2435a: vstr s16, [r0] */
    s0 = *(float *)(r6 + (0)); /* 0x2435e: vldr s0, [r6] */
    s3 = *(float *)(r6 + (4)); /* 0x24362: vldr s3, [r6, #4] */
    s1 = *(float *)(r0 + (4)); /* 0x24366: vldr s1, [r0, #4] */
    s0 = (s16 * s0); /* 0x2436a: vmul.f32 s0, s16, s0 */
    s9 = *(float *)(r6 + (8)); /* 0x2436e: vldr s9, [r6, #8] */
    s8 = *(float *)(r0 + (8)); /* 0x24372: vldr s8, [r0, #8] */
    r2 = r0 - (0x24); /* 0x24376: sub.w r2, r0, #0x24 */
    s0 = s0 + (s1 * s3); /* 0x2437a: vmla.f32 s0, s1, s3 */
    s7 = *(float *)(r2 + (4)); /* 0x2437e: vldr s7, [r2, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x24382: vldr s2, [r1, #4] */
    s5 = *(float *)(r1 + (8)); /* 0x24386: vldr s5, [r1, #8] */
    s6 = *(float *)(r2 + (8)); /* 0x2438a: vldr s6, [r2, #8] */
    s4 = *(float *)(r2 + (0)); /* 0x2438e: vldr s4, [r2] */
    s0 = s0 + (s8 * s9); /* 0x24392: vmla.f32 s0, s8, s9 */
    s0 = s0 - (s2 * s7); /* 0x24396: vmls.f32 s0, s2, s7 */
    s0 = s0 - (s5 * s6); /* 0x2439a: vmls.f32 s0, s5, s6 */
    s20 = (s0 / s4); /* 0x2439e: vdiv.f32 s20, s0, s4 */
    *(float *)(r1 + (0)) = s20; /* 0x243a2: vstr s20, [r1] */
    *(float *)(r0 + (8)) = s1; /* 0x243a6: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s16; /* 0x243aa: vstr s16, [r0, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x243ae: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s20; /* 0x243b2: vstr s20, [r1, #4] */
    *(float *)(r5 + (8)) = s20; /* 0x243b6: vstr s20, [r5, #8] */
    s0 = *(float *)(r5 + (12)); /* 0x243ba: vldr s0, [r5, #12] */
    r0 = to_bits(s0); /* 0x243be: vmov r0, s0 */
    s2 = (s20 - s0); /* 0x243c2: vsub.f32 s2, s20, s0 */
    s28 = s0; /* 0x243c6: vmov.f32 s28, s0 */
    s27 = s0; /* 0x243ca: vmov.f32 s27, s0 */
    flags_sub(r0, 0x40800000, &n, &z, &c, &v); /* 0x243ce: cmp.w r0, #0x40800000 */
    s1 = (s2 / s22); /* 0x243d2: vdiv.f32 s1, s2, s22 */
    s28 = s28 + (s1 * s23); /* 0x243d6: vmla.f32 s28, s1, s23 */
    s27 = s27 + (s1 * s22); /* 0x243da: vmla.f32 s27, s1, s22 */
    s22 = (s0 + s1); /* 0x243de: vadd.f32 s22, s0, s1 */
    ; /* 0x243e2: it gt */
    if (!z && n == v) { s23 = 4.000000e+00f; } /* 0x243e4: vmovgt.f32 s23, #4.000000e+00 */
    if (!z && n == v) { goto L243fc; } /* 0x243e8: bgt 0x243fc */
    r0 = to_bits(s0); /* 0x243ea: vmov r0, s0 */
    flags_add(r0, 0x3f800000, &n, &z, &c, &v); /* 0x243ee: cmn.w r0, #0x3f800000 */
    ; /* 0x243f2: ite hi */
    if (c && !z) { s23 = -4.000000e+00f; } /* 0x243f4: vmovhi.f32 s23, #-4.000000e+00 */
    if (!c || z) { s23 = s0; } /* 0x243f8: vmovls.f32 s23, s0 */
L243fc: r0 = to_bits(s22); /* 0x243fc: vmov r0, s22 */
    flags_sub(r0, 0x40800000, &n, &z, &c, &v); /* 0x24400: cmp.w r0, #0x40800000 */
    ; /* 0x24404: it gt */
    if (!z && n == v) { s22 = 4.000000e+00f; } /* 0x24406: vmovgt.f32 s22, #4.000000e+00 */
    if (!z && n == v) { goto L2441a; } /* 0x2440a: bgt 0x2441a */
    r0 = to_bits(s22); /* 0x2440c: vmov r0, s22 */
    flags_add(r0, 0x3f800000, &n, &z, &c, &v); /* 0x24410: cmn.w r0, #0x3f800000 */
    ; /* 0x24414: it hi */
    if (c && !z) { s22 = -4.000000e+00f; } /* 0x24416: vmovhi.f32 s22, #-4.000000e+00 */
L2441a: r0 = to_bits(s28); /* 0x2441a: vmov r0, s28 */
    flags_sub(r0, 0x40800000, &n, &z, &c, &v); /* 0x2441e: cmp.w r0, #0x40800000 */
    ; /* 0x24422: it gt */
    if (!z && n == v) { s28 = 4.000000e+00f; } /* 0x24424: vmovgt.f32 s28, #4.000000e+00 */
    if (!z && n == v) { goto L24438; } /* 0x24428: bgt 0x24438 */
    r0 = to_bits(s28); /* 0x2442a: vmov r0, s28 */
    flags_add(r0, 0x3f800000, &n, &z, &c, &v); /* 0x2442e: cmn.w r0, #0x3f800000 */
    ; /* 0x24432: it hi */
    if (c && !z) { s28 = -4.000000e+00f; } /* 0x24434: vmovhi.f32 s28, #-4.000000e+00 */
L24438: r0 = to_bits(s27); /* 0x24438: vmov r0, s27 */
    flags_sub(r0, 0x40800000, &n, &z, &c, &v); /* 0x2443c: cmp.w r0, #0x40800000 */
    ; /* 0x24440: it gt */
    if (!z && n == v) { s27 = 4.000000e+00f; } /* 0x24442: vmovgt.f32 s27, #4.000000e+00 */
    if (!z && n == v) { goto L24456; } /* 0x24446: bgt 0x24456 */
    r0 = to_bits(s27); /* 0x24448: vmov r0, s27 */
    flags_add(r0, 0x3f800000, &n, &z, &c, &v); /* 0x2444c: cmn.w r0, #0x3f800000 */
    ; /* 0x24450: it hi */
    if (c && !z) { s27 = -4.000000e+00f; } /* 0x24452: vmovhi.f32 s27, #-4.000000e+00 */
L24456: s16 = s17; /* 0x24456: vmov.f32 s16, s17 */
    r1 = (uintptr_t)((uint8_t *)state + 472); /* 0x2445a: ldr r1, [pc, #0x13c] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x2445c: movs r2, #0x90 */
    r7 = r1; /* 0x2445e: mov r7, r1 */
    r0 = r7 + (0x10); /* 0x24460: add.w r0, r7, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x24464: bl 0x238b2 */
    *(float *)(r7 + (12)) = s23; /* 0x24468: vstr s23, [r7, #12] */
    *(float *)(r7 + (8)) = s22; /* 0x2446c: vstr s22, [r7, #8] */
    *(float *)(r7 + (4)) = s28; /* 0x24470: vstr s28, [r7, #4] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x24474: movs.w r0, #0x27 */
    *(float *)(r7 + (0)) = s27; /* 0x24478: vstr s27, [r7] */
L2447c: r1 = r4 + (((uint32_t)r0 << 2)); /* 0x2447c: add.w r1, r4, r0, lsl #2 */
    r2 = r7 + (((uint32_t)r0 << 2)); /* 0x24480: add.w r2, r7, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x24484: vldr s2, [r1] */
    s3 = *(float *)(r2 + (0)); /* 0x24488: vldr s3, [r2] */
    s0 = *(float *)(r1 + (-4)); /* 0x2448c: vldr s0, [r1, #-4] */
    s1 = *(float *)(r2 + (-4)); /* 0x24490: vldr s1, [r2, #-4] */
    s16 = s16 + (s2 * s3); /* 0x24494: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x24498: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x2449a: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x2449e: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L2447c; } /* 0x244a2: bgt 0x2447c */
    r0 = (uintptr_t)((uint8_t *)state + 240); /* 0x244a4: ldr r0, [pc, #0xec] */
    *(float *)(r5 + (12)) = s20; /* 0x244a6: vstr s20, [r5, #12] */
    r1 = r0 + (0x24); /* 0x244aa: add.w r1, r0, #0x24 */
    *(float *)(r0 + (12)) = s16; /* 0x244ae: vstr s16, [r0, #12] */
    s1 = *(float *)(r6 + (12)); /* 0x244b2: vldr s1, [r6, #12] */
    s10 = *(float *)(r6 + (16)); /* 0x244b6: vldr s10, [r6, #16] */
    s3 = *(float *)(r0 + (16)); /* 0x244ba: vldr s3, [r0, #16] */
    s1 = (s16 * s1); /* 0x244be: vmul.f32 s1, s16, s1 */
    s9 = *(float *)(r6 + (20)); /* 0x244c2: vldr s9, [r6, #20] */
    s8 = *(float *)(r0 + (20)); /* 0x244c6: vldr s8, [r0, #20] */
    r2 = r0 - (0x24); /* 0x244ca: sub.w r2, r0, #0x24 */
    s1 = s1 + (s3 * s10); /* 0x244ce: vmla.f32 s1, s3, s10 */
    s7 = *(float *)(r2 + (16)); /* 0x244d2: vldr s7, [r2, #16] */
    s2 = *(float *)(r1 + (16)); /* 0x244d6: vldr s2, [r1, #16] */
    s0 = *(float *)(r1 + (20)); /* 0x244da: vldr s0, [r1, #20] */
    s4 = *(float *)(r2 + (20)); /* 0x244de: vldr s4, [r2, #20] */
    s6 = *(float *)(r2 + (12)); /* 0x244e2: vldr s6, [r2, #12] */
    s1 = s1 + (s8 * s9); /* 0x244e6: vmla.f32 s1, s8, s9 */
    s5 = 0x1.3333340000000p-1f; /* 0x244ea: vldr s5, [pc, #176] */
    s1 = s1 - (s2 * s7); /* 0x244ee: vmls.f32 s1, s2, s7 */
    s1 = s1 - (s0 * s4); /* 0x244f2: vmls.f32 s1, s0, s4 */
    s0 = (s1 / s6); /* 0x244f6: vdiv.f32 s0, s1, s6 */
    *(float *)(r1 + (12)) = s0; /* 0x244fa: vstr s0, [r1, #12] */
    *(float *)(r0 + (20)) = s3; /* 0x244fe: vstr s3, [r0, #20] */
    *(float *)(r0 + (16)) = s16; /* 0x24502: vstr s16, [r0, #16] */
    *(float *)(r1 + (20)) = s2; /* 0x24506: vstr s2, [r1, #20] */
    *(float *)(r1 + (16)) = s0; /* 0x2450a: vstr s0, [r1, #16] */
    *(float *)(r0 + (24)) = s0; /* 0x2450e: vstr s0, [r0, #24] */
    s1 = (s0 * s24); /* 0x24512: vmul.f32 s1, s0, s24 */
    s4 = *(float *)(r0 + (28)); /* 0x24516: vldr s4, [r0, #28] */
    s3 = *(float *)(sp + (96)); /* 0x2451a: vldr s3, [sp, #96] */
    s7 = *(float *)(r0 + (32)); /* 0x2451e: vldr s7, [r0, #32] */
    s2 = *(float *)(r1 + (28)); /* 0x24522: vldr s2, [r1, #28] */
    s1 = s1 + (s4 * s3); /* 0x24526: vmla.f32 s1, s4, s3 */
    s3 = *(float *)(sp + (92)); /* 0x2452a: vldr s3, [sp, #92] */
    s6 = *(float *)(r1 + (32)); /* 0x2452e: vldr s6, [r1, #32] */
    s1 = s1 + (s7 * s3); /* 0x24532: vmla.f32 s1, s7, s3 */
    s3 = *(float *)(sp + (88)); /* 0x24536: vldr s3, [sp, #88] */
    s1 = s1 - (s2 * s3); /* 0x2453a: vmls.f32 s1, s2, s3 */
    s3 = *(float *)(sp + (84)); /* 0x2453e: vldr s3, [sp, #84] */
    s1 = s1 - (s6 * s3); /* 0x24542: vmls.f32 s1, s6, s3 */
    s6 = *(float *)(sp + (56)); /* 0x24546: vldr s6, [sp, #56] */
    s3 = (s1 / s6); /* 0x2454a: vdiv.f32 s3, s1, s6 */
    *(float *)(r1 + (24)) = s3; /* 0x2454e: vstr s3, [r1, #24] */
    s1 = (s3 * s5); /* 0x24552: vmul.f32 s1, s3, s5 */
    *(float *)(r0 + (32)) = s4; /* 0x24556: vstr s4, [r0, #32] */
    *(float *)(r0 + (28)) = s0; /* 0x2455a: vstr s0, [r0, #28] */
    *(float *)(r1 + (32)) = s2; /* 0x2455e: vstr s2, [r1, #32] */
    s0 = (s1 * s18); /* 0x24562: vmul.f32 s0, s1, s18 */
    *(float *)(r1 + (28)) = s3; /* 0x24566: vstr s3, [r1, #28] */
    *(float *)(r9 + (0)) = s0; /* 0x2456a: vstr s0, [r9] */
    *(float *)(r9 + (4)) = s0; /* 0x2456e: vstr s0, [r9, #4] */
    ; /* 0x24572: nop  */
L24574: r8 = r8 + (0x2); /* 0x24574: add.w r8, r8, #0x2 */
    flags_sub(r8, r10, &n, &z, &c, &v); /* 0x24578: cmp r8, r10 */
    if (n != v) { goto L23f2c; } /* 0x2457a: blt.w 0x23f2c */
    ; /* 0x24580: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x24586: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
