/* C transcription of SolidSteel. Stock FX1 SHA-256: 4543618ad237f6cbe25b210cf7149d41276c5cb1f9bda5c650ed52feff62f7a3 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[128];

static const float knob_curve[] = {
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
    -0x1.205bc00000000p-10f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x1.05186e0000000p-9f, 0x1.05186e0000000p-8f, 0x1.87a4a40000000p-8f, 0x1.05186e0000000p-7f,
    0x1.465e8a0000000p-7f, 0x1.87a4a40000000p-7f, 0x1.c8eac00000000p-7f, 0x1.05186e0000000p-6f,
    0x1.25bb7c0000000p-6f, 0x1.465e8a0000000p-6f, 0x1.6701960000000p-6f, 0x1.87a4a40000000p-6f,
    0x1.a847b20000000p-6f, 0x1.c8eac00000000p-6f, 0x1.e98dce0000000p-6f, 0x1.051a860000000p-5f,
    0x1.156c0e0000000p-5f, 0x1.25bd940000000p-5f, 0x1.360f1c0000000p-5f, 0x1.4660a20000000p-5f,
    0x1.56b2280000000p-5f, 0x1.6703b00000000p-5f, 0x1.7755360000000p-5f, 0x1.87a6be0000000p-5f,
    0x1.97f8440000000p-5f, 0x1.a849cc0000000p-5f, 0x1.b89b520000000p-5f, 0x1.c8ecd80000000p-5f,
    0x1.d93e600000000p-5f, 0x1.e98fe60000000p-5f, 0x1.f9e16e0000000p-5f, 0x1.05197a0000000p-4f,
    0x1.0d423e0000000p-4f, 0x1.156c0e0000000p-4f, 0x1.1d94d00000000p-4f, 0x1.25bd940000000p-4f,
    0x1.2de6580000000p-4f, 0x1.360f1c0000000p-4f, 0x1.3e37de0000000p-4f, 0x1.4661ae0000000p-4f,
    0x1.4e8a720000000p-4f, 0x1.56b3360000000p-4f, 0x1.5edd060000000p-4f, 0x1.6705c80000000p-4f,
    0x1.6f2e8c0000000p-4f, 0x1.77585c0000000p-4f, 0x1.7f822c0000000p-4f, 0x1.87aaf00000000p-4f,
    0x1.8fd4c00000000p-4f, 0x1.97fe8e0000000p-4f, 0x1.a0285e0000000p-4f, 0x1.a8522e0000000p-4f,
    0x1.b07bfe0000000p-4f, 0x1.b8a5ce0000000p-4f, 0x1.c0d0aa0000000p-4f, 0x1.c8fb860000000p-4f,
    0x1.d125560000000p-4f, 0x1.d950340000000p-4f, 0x1.e17c1c0000000p-4f, 0x1.e9a6f80000000p-4f,
    0x1.f1d2e00000000p-4f, 0x1.f9feca0000000p-4f, 0x1.01155a0000000p-3f, 0x1.052bd40000000p-3f,
    0x1.09424e0000000p-3f, 0x1.0d59500000000p-3f, 0x1.116fca0000000p-3f, 0x1.1587500000000p-3f,
    0x1.199ed80000000p-3f, 0x1.1db65e0000000p-3f, 0x1.21ce6c0000000p-3f, 0x1.25e67a0000000p-3f,
    0x1.29ff0c0000000p-3f, 0x1.2e18260000000p-3f, 0x1.3231c60000000p-3f, 0x1.364b660000000p-3f,
    0x1.3a658c0000000p-3f, 0x1.3e80380000000p-3f, 0x1.429bf20000000p-3f, 0x1.46b7aa0000000p-3f,
    0x1.4ad3ea0000000p-3f, 0x1.4ef0ae0000000p-3f, 0x1.530e800000000p-3f, 0x1.572cd80000000p-3f,
    0x1.5b4bb60000000p-3f, 0x1.5f6ba00000000p-3f, 0x1.638c120000000p-3f, 0x1.67ad8e0000000p-3f,
    0x1.6bd0180000000p-3f, 0x1.6ff3ae0000000p-3f, 0x1.7418500000000p-3f, 0x1.783d7a0000000p-3f,
    0x1.7c64340000000p-3f, 0x1.808c820000000p-3f, 0x1.84b5560000000p-3f, 0x1.88e0440000000p-3f,
    0x1.8d0c3e0000000p-3f, 0x1.9139ca0000000p-3f, 0x1.9568e80000000p-3f, 0x1.99999a0000000p-3f,
    0x1.9dcbde0000000p-3f, 0x1.a2003a0000000p-3f, 0x1.a636b00000000p-3f, 0x1.aa6f400000000p-3f,
    0x1.aea9600000000p-3f, 0x1.b2e6220000000p-3f, 0x1.b725800000000p-3f, 0x1.bb66fa0000000p-3f,
    0x1.bfab100000000p-3f, 0x1.c3f1c80000000p-3f, 0x1.c83b1e0000000p-3f, 0x1.cc881e0000000p-3f,
    0x1.d0d7be0000000p-3f, 0x1.d52a840000000p-3f, 0x1.d980f60000000p-3f, 0x1.ddda8c0000000p-3f,
    0x1.e238540000000p-3f, 0x1.e699420000000p-3f, 0x1.eafee60000000p-3f, 0x1.ef68380000000p-3f,
    0x1.f3d6400000000p-3f, 0x1.f8487c0000000p-3f, 0x1.fcbff40000000p-3f, 0x1.009e120000000p-2f,
    0x1.02deca0000000p-2f, 0x1.0522200000000p-2f, 0x1.0768160000000p-2f, 0x1.09b1320000000p-2f,
    0x1.0bfd2e0000000p-2f, 0x1.0e4c520000000p-2f, 0x1.109e980000000p-2f, 0x1.12f48c0000000p-2f,
    0x1.154de80000000p-2f, 0x1.17aaac0000000p-2f, 0x1.1a0b5e0000000p-2f, 0x1.1c70440000000p-2f,
    0x1.1ed8d40000000p-2f, 0x1.2145d80000000p-2f, 0x1.23b7520000000p-2f, 0x1.262d400000000p-2f,
    0x1.28a7e80000000p-2f, 0x1.2b27880000000p-2f, 0x1.2dac260000000p-2f, 0x1.3036000000000p-2f,
    0x1.32c51a0000000p-2f, 0x1.3559f60000000p-2f, 0x1.37f4dc0000000p-2f, 0x1.3a95860000000p-2f,
    0x1.3d3c7a0000000p-2f, 0x1.3fe9fa0000000p-2f, 0x1.429e0a0000000p-2f, 0x1.4558ea0000000p-2f,
    0x1.481b220000000p-2f, 0x1.4ae46c0000000p-2f, 0x1.4db5960000000p-2f, 0x1.508e580000000p-2f,
    0x1.536f7e0000000p-2f, 0x1.5658c40000000p-2f, 0x1.594ab20000000p-2f, 0x1.5c45880000000p-2f,
    0x1.5f49d00000000p-2f, 0x1.6257420000000p-2f, 0x1.656eac0000000p-2f, 0x1.68900c0000000p-2f,
    0x1.6bbbe80000000p-2f, 0x1.6ef2840000000p-2f, 0x1.7234660000000p-2f, 0x1.75814a0000000p-2f,
    0x1.78da3c0000000p-2f, 0x1.7c3efa0000000p-2f, 0x1.7fb04e0000000p-2f, 0x1.832e7c0000000p-2f,
    0x1.86b9c40000000p-2f, 0x1.8a52ac0000000p-2f, 0x1.8df9be0000000p-2f, 0x1.91aef60000000p-2f,
    0x1.9573220000000p-2f, 0x1.9946800000000p-2f, 0x1.9d299a0000000p-2f, 0x1.a11cf40000000p-2f,
    0x1.a5208e0000000p-2f, 0x1.a935760000000p-2f, 0x1.ad5bac0000000p-2f, 0x1.b193f60000000p-2f,
    0x1.b5dee00000000p-2f, 0x1.ba3ca80000000p-2f, 0x1.beae180000000p-2f, 0x1.c333760000000p-2f,
    0x1.c7cd8a0000000p-2f, 0x1.cc7c960000000p-2f, 0x1.d141640000000p-2f, 0x1.d61cbc0000000p-2f,
    0x1.db0ea20000000p-2f, 0x1.e018620000000p-2f, 0x1.e539fc0000000p-2f, 0x1.ea743a0000000p-2f,
    0x1.efc82a0000000p-2f, 0x1.f535ca0000000p-2f, 0x1.fabe6a0000000p-2f, 0x1.0031060000000p-1f,
    0x1.0310fe0000000p-1f, 0x1.05ff600000000p-1f, 0x1.08fc720000000p-1f, 0x1.0c08b80000000p-1f,
    0x1.0f24520000000p-1f, 0x1.124fec0000000p-1f, 0x1.158bc60000000p-1f, 0x1.18d8660000000p-1f,
    0x1.1c35f00000000p-1f, 0x1.1fa50a0000000p-1f, 0x1.2325f60000000p-1f, 0x1.26b95e0000000p-1f,
    0x1.2a5f840000000p-1f, 0x1.2e18ce0000000p-1f, 0x1.31e5e20000000p-1f, 0x1.35c7040000000p-1f,
    0x1.39bcdc0000000p-1f, 0x1.3dc7ac0000000p-1f, 0x1.41e83e0000000p-1f, 0x1.461ed60000000p-1f,
    0x1.4a6bf80000000p-1f, 0x1.4ed04e0000000p-1f, 0x1.534c3c0000000p-1f, 0x1.57e06a0000000p-1f,
    0x1.5c8d3a0000000p-1f, 0x1.61537a0000000p-1f, 0x1.66336a0000000p-1f, 0x1.6b2df60000000p-1f,
    0x1.70435e0000000p-1f, 0x1.7574700000000p-1f, 0x1.7ac1d20000000p-1f, 0x1.802be80000000p-1f,
    0x1.85b39e0000000p-1f, 0x1.8b59580000000p-1f, 0x1.911dde0000000p-1f, 0x1.9701da0000000p-1f,
    0x1.9d05f20000000p-1f, 0x1.a32ad00000000p-1f, 0x1.a9711a0000000p-1f, 0x1.afd9980000000p-1f,
    0x1.b665160000000p-1f, 0x1.bd143c0000000p-1f, 0x1.c3e7d20000000p-1f, 0x1.cae07e0000000p-1f,
    0x1.d1ff0c0000000p-1f, 0x1.d944680000000p-1f, 0x1.e0b1360000000p-1f, 0x1.e846620000000p-1f,
    0x1.f004960000000p-1f, 0x1.f7ecde0000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
    0x1.0000000000000p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x1.05186e0000000p-8f, 0x1.05186e0000000p-7f, 0x1.87a4a40000000p-7f, 0x1.05186e0000000p-6f,
    0x1.465e8a0000000p-6f, 0x1.87a4a40000000p-6f, 0x1.c8eac00000000p-6f, 0x1.051a860000000p-5f,
    0x1.25bd940000000p-5f, 0x1.4660a20000000p-5f, 0x1.6703b00000000p-5f, 0x1.87a6be0000000p-5f,
    0x1.a849cc0000000p-5f, 0x1.c8ecd80000000p-5f, 0x1.e98fe60000000p-5f, 0x1.05197a0000000p-4f,
    0x1.156b000000000p-4f, 0x1.25bc880000000p-4f, 0x1.360e0e0000000p-4f, 0x1.465f960000000p-4f,
    0x1.56b11c0000000p-4f, 0x1.6702a40000000p-4f, 0x1.77542a0000000p-4f, 0x1.87a6be0000000p-4f,
    0x1.97f8440000000p-4f, 0x1.a849cc0000000p-4f, 0x1.b89b520000000p-4f, 0x1.c8ecd80000000p-4f,
    0x1.d93e600000000p-4f, 0x1.e98fe60000000p-4f, 0x1.f9e16e0000000p-4f, 0x1.05197a0000000p-3f,
    0x1.0d423e0000000p-3f, 0x1.156b000000000p-3f, 0x1.1d93c40000000p-3f, 0x1.25bc880000000p-3f,
    0x1.2de54c0000000p-3f, 0x1.360e0e0000000p-3f, 0x1.3e36d20000000p-3f, 0x1.46601c0000000p-3f,
    0x1.4e88e00000000p-3f, 0x1.56b1a20000000p-3f, 0x1.5eda660000000p-3f, 0x1.67032a0000000p-3f,
    0x1.6f2bec0000000p-3f, 0x1.7754b00000000p-3f, 0x1.7f7d740000000p-3f, 0x1.87a6380000000p-3f,
    0x1.8fcefa0000000p-3f, 0x1.97f7be0000000p-3f, 0x1.a020820000000p-3f, 0x1.a849440000000p-3f,
    0x1.b072080000000p-3f, 0x1.b89acc0000000p-3f, 0x1.c0c4160000000p-3f, 0x1.c8ecd80000000p-3f,
    0x1.d1159c0000000p-3f, 0x1.d93e600000000p-3f, 0x1.e167240000000p-3f, 0x1.e98fe60000000p-3f,
    0x1.f1b8aa0000000p-3f, 0x1.f9e16e0000000p-3f, 0x1.0105180000000p-2f, 0x1.05197a0000000p-2f,
    0x1.092ddc0000000p-2f, 0x1.0d423e0000000p-2f, 0x1.1156a00000000p-2f, 0x1.156b000000000p-2f,
    0x1.197f620000000p-2f, 0x1.1d93c40000000p-2f, 0x1.21a86a0000000p-2f, 0x1.25bcca0000000p-2f,
    0x1.29d12c0000000p-2f, 0x1.2de58e0000000p-2f, 0x1.31f9f00000000p-2f, 0x1.360e520000000p-2f,
    0x1.3a22b40000000p-2f, 0x1.3e37160000000p-2f, 0x1.424b760000000p-2f, 0x1.465fd80000000p-2f,
    0x1.4a743a0000000p-2f, 0x1.4e889c0000000p-2f, 0x1.529cfe0000000p-2f, 0x1.56b1600000000p-2f,
    0x1.5ac5c20000000p-2f, 0x1.5eda220000000p-2f, 0x1.62eec80000000p-2f, 0x1.67032a0000000p-2f,
    0x1.6b178c0000000p-2f, 0x1.6f2bec0000000p-2f, 0x1.73404e0000000p-2f, 0x1.7754b00000000p-2f,
    0x1.7b69120000000p-2f, 0x1.7f7d740000000p-2f, 0x1.8391d60000000p-2f, 0x1.87a6380000000p-2f,
    0x1.8bba980000000p-2f, 0x1.8fcefa0000000p-2f, 0x1.93e35c0000000p-2f, 0x1.97f7be0000000p-2f,
    0x1.9c0c200000000p-2f, 0x1.a020c40000000p-2f, 0x1.a435260000000p-2f, 0x1.a849880000000p-2f,
    0x1.ac5dea0000000p-2f, 0x1.b0724c0000000p-2f, 0x1.b486ae0000000p-2f, 0x1.b89b0e0000000p-2f,
    0x1.bcaf700000000p-2f, 0x1.c0c3d20000000p-2f, 0x1.c4d8340000000p-2f, 0x1.c8ec960000000p-2f,
    0x1.cd00f80000000p-2f, 0x1.d1155a0000000p-2f, 0x1.d529ba0000000p-2f, 0x1.d93e1c0000000p-2f,
    0x1.dd527e0000000p-2f, 0x1.e167240000000p-2f, 0x1.e57b840000000p-2f, 0x1.e98fe60000000p-2f,
    0x1.eda4480000000p-2f, 0x1.f1b8aa0000000p-2f, 0x1.f5cd0c0000000p-2f, 0x1.f9e16e0000000p-2f,
    0x1.fdf5d00000000p-2f, 0x1.0105180000000p-1f, 0x1.030f4a0000000p-1f, 0x1.05197a0000000p-1f,
    0x1.0723aa0000000p-1f, 0x1.092ddc0000000p-1f, 0x1.0b380c0000000p-1f, 0x1.0d423e0000000p-1f,
    0x1.0f4c6e0000000p-1f, 0x1.1156c00000000p-1f, 0x1.1360f20000000p-1f, 0x1.156b220000000p-1f,
    0x1.1775540000000p-1f, 0x1.197f840000000p-1f, 0x1.1b89b60000000p-1f, 0x1.1d93e60000000p-1f,
    0x1.1f9e160000000p-1f, 0x1.21a8480000000p-1f, 0x1.23b2780000000p-1f, 0x1.25bcaa0000000p-1f,
    0x1.27c6da0000000p-1f, 0x1.29d10c0000000p-1f, 0x1.2bdb3c0000000p-1f, 0x1.2de56c0000000p-1f,
    0x1.2fef9e0000000p-1f, 0x1.31f9f00000000p-1f, 0x1.3404200000000p-1f, 0x1.360e520000000p-1f,
    0x1.3818820000000p-1f, 0x1.3a22b40000000p-1f, 0x1.3c2ce40000000p-1f, 0x1.3e37160000000p-1f,
    0x1.4041460000000p-1f, 0x1.424b760000000p-1f, 0x1.4455a80000000p-1f, 0x1.465fd80000000p-1f,
    0x1.486a0a0000000p-1f, 0x1.4a743a0000000p-1f, 0x1.4c7e6c0000000p-1f, 0x1.4e889c0000000p-1f,
    0x1.5092ee0000000p-1f, 0x1.529d200000000p-1f, 0x1.54a7500000000p-1f, 0x1.56b1820000000p-1f,
    0x1.58bbb20000000p-1f, 0x1.5ac5e20000000p-1f, 0x1.5cd0140000000p-1f, 0x1.5eda440000000p-1f,
    0x1.60e4760000000p-1f, 0x1.62eea60000000p-1f, 0x1.64f8d80000000p-1f, 0x1.6703080000000p-1f,
    0x1.690d380000000p-1f, 0x1.6b176a0000000p-1f, 0x1.6d219a0000000p-1f, 0x1.6f2bcc0000000p-1f,
    0x1.71361e0000000p-1f, 0x1.73404e0000000p-1f, 0x1.754a800000000p-1f, 0x1.7754b00000000p-1f,
    0x1.795ee20000000p-1f, 0x1.7b69120000000p-1f, 0x1.7d73420000000p-1f, 0x1.7f7d740000000p-1f,
    0x1.8187a40000000p-1f, 0x1.8391d60000000p-1f, 0x1.859c060000000p-1f, 0x1.87a6380000000p-1f,
    0x1.89b0680000000p-1f, 0x1.8bba980000000p-1f, 0x1.8dc4ca0000000p-1f, 0x1.8fcefa0000000p-1f,
    0x1.91d94e0000000p-1f, 0x1.93e37e0000000p-1f, 0x1.95edae0000000p-1f, 0x1.97f7e00000000p-1f,
    0x1.9a02100000000p-1f, 0x1.9c0c420000000p-1f, 0x1.9e16720000000p-1f, 0x1.a020a40000000p-1f,
    0x1.a22ad40000000p-1f, 0x1.a435040000000p-1f, 0x1.a63f360000000p-1f, 0x1.a849660000000p-1f,
    0x1.aa53980000000p-1f, 0x1.ac5dc80000000p-1f, 0x1.ae67fa0000000p-1f, 0x1.b0724c0000000p-1f,
    0x1.b27c7c0000000p-1f, 0x1.b486ae0000000p-1f, 0x1.b690de0000000p-1f, 0x1.b89b0e0000000p-1f,
    0x1.baa5400000000p-1f, 0x1.bcaf700000000p-1f, 0x1.beb9a20000000p-1f, 0x1.c0c3d20000000p-1f,
    0x1.c2ce040000000p-1f, 0x1.c4d8340000000p-1f, 0x1.c6e2640000000p-1f, 0x1.c8ec960000000p-1f,
    0x1.caf6c60000000p-1f, 0x1.cd00f80000000p-1f, 0x1.cf0b280000000p-1f, 0x1.d1157a0000000p-1f,
    0x1.d31fac0000000p-1f, 0x1.d529dc0000000p-1f, 0x1.d7340e0000000p-1f, 0x1.d93e3e0000000p-1f,
    0x1.db48700000000p-1f, 0x1.dd52a00000000p-1f, 0x1.df5cd00000000p-1f, 0x1.e167020000000p-1f,
    0x1.e371320000000p-1f, 0x1.e57b640000000p-1f, 0x1.e785940000000p-1f, 0x1.e98fc60000000p-1f,
    0x1.eb99f60000000p-1f, 0x1.eda4260000000p-1f, 0x1.efae580000000p-1f, 0x1.f1b8aa0000000p-1f,
    0x1.f3c2da0000000p-1f, 0x1.f5cd0c0000000p-1f, 0x1.f7d73c0000000p-1f, 0x1.f9e16e0000000p-1f,
    0x1.fbeb9e0000000p-1f, 0x1.fdf5d00000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
    0x1.0000000000000p+0f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s16 = 0, s17 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23a84: push.w {r4, r5, r6, r7, r8, r9, r10, lr} */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23a88: ldr r1, [pc, #0x23c] */
    ; /* 0x23a8a: vpush {d8} */
    r2 = *(uint16_t *)(r0 + (0)); /* 0x23a8e: ldrh r2, [r0] */
    s2 = 0x0.0p+0f; /* 0x23a90: vldr s2, [pc, #568] */
    s1 = 0x0.0p+0f; /* 0x23a94: vldr s1, [pc, #564] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 164); /* 0x23a98: ldr r3, [pc, #0x234] */
    r6 = 0x0; z = (r6 == 0); n = ((int32_t)r6 < 0); /* 0x23a9a: movs r6, #0x0 */
    r10 = (uintptr_t)((const uint8_t *)knob_curve + 1188); /* 0x23a9c: ldr.w r10, [pc, #0x238] */
    r7 = r6; /* 0x23aa0: mov r7, r6 */
    r3 = r3 + (((uint32_t)r2 << 2)); /* 0x23aa2: add.w r3, r3, r2, lsl #2 */
    r9 = r6; /* 0x23aa6: mov r9, r6 */
    r2 = (uintptr_t)((uint8_t *)state + 128); /* 0x23aa8: ldr r2, [pc, #0x228] */
    r8 = r6; /* 0x23aaa: mov r8, r6 */
    s17 = *(float *)(r3 + (0)); /* 0x23aac: vldr s17, [r3] */
    r4 = r6; /* 0x23ab0: mov r4, r6 */
    r12 = r6; /* 0x23ab2: mov r12, r6 */
    *(float *)(r1 + (20)) = s17; /* 0x23ab4: vstr s17, [r1, #20] */
    r3 = *(uint16_t *)(r0 + (0x2)); /* 0x23ab8: ldrh r3, [r0, #0x2] */
    r5 = r6; /* 0x23aba: mov r5, r6 */
    r3 = r10 + (((uint32_t)r3 << 2)); /* 0x23abc: add.w r3, r10, r3, lsl #2 */
    r10 = (uintptr_t)((const uint8_t *)knob_curve + 164); /* 0x23ac0: ldr.w r10, [pc, #0x20c] */
    s16 = *(float *)(r3 + (0)); /* 0x23ac4: vldr s16, [r3] */
    *(float *)(r1 + (28)) = s16; /* 0x23ac8: vstr s16, [r1, #28] */
    r3 = *(uint16_t *)(r0 + (0x4)); /* 0x23acc: ldrh r3, [r0, #0x4] */
    r3 = r10 + (((uint32_t)r3 << 2)); /* 0x23ace: add.w r3, r10, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x23ad2: vldr s0, [r3] */
    *(float *)(r1 + (52)) = s0; /* 0x23ad6: vstr s0, [r1, #52] */
    r3 = *(uint16_t *)(r0 + (0x6)); /* 0x23ada: ldrh r3, [r0, #0x6] */
    s0 = from_bits(r3); /* 0x23adc: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x23ae0: vcvt.f32.u32 s0, s0 */
    *(float *)(r1 + (36)) = s0; /* 0x23ae4: vstr s0, [r1, #36] */
    r0 = *(uint16_t *)(r0 + (0x8)); /* 0x23ae8: ldrh r0, [r0, #0x8] */
    s0 = from_bits(r0); /* 0x23aea: vmov s0, r0 */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23aee: ldr r0, [pc, #0x1ec] */
    s0 = (float)to_bits(s0); /* 0x23af0: vcvt.f32.u32 s0, s0 */
    s3 = *(float *)(r0 + (0)); /* 0x23af4: vldr s3, [r0] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x23af8: movs r0, #0x0 */
    r3 = r0; /* 0x23afa: mov r3, r0 */
    s0 = (s0 * s3); /* 0x23afc: vmul.f32 s0, s0, s3 */
    *(float *)(r1 + (44)) = s0; /* 0x23b00: vstr s0, [r1, #44] */
    *(float *)(r1 + (8)) = s2; /* 0x23b04: vstr s2, [r1, #8] */
    *(float *)(r1 + (12)) = s1; /* 0x23b08: vstr s1, [r1, #12] */
    *(AliasWord *)(r1 + (0x38)) = r6; /* 0x23b0c: str r6, [r1, #0x38] */
    { const uintptr_t pair = r1 + (60); *(AliasWord *)pair = r6; *(AliasWord *)(pair + 4) = r7; } /* 0x23b0e: strd r6, r7, [r1, #60] */
    *(AliasWord *)(r1 + (0x50)) = r8; /* 0x23b12: str.w r8, [r1, #0x50] */
    r6 = r0; /* 0x23b16: mov r6, r0 */
    *(AliasWord *)(r1 + (0x44)) = r7; /* 0x23b18: str r7, [r1, #0x44] */
    r7 = r0; /* 0x23b1a: mov r7, r0 */
    { const uintptr_t pair = r1 + (84); *(AliasWord *)pair = r8; *(AliasWord *)(pair + 4) = r9; } /* 0x23b1c: strd r8, r9, [r1, #84] */
    *(AliasWord *)(r1 + (0x5c)) = r9; /* 0x23b20: str.w r9, [r1, #0x5c] */
    r1 = r0; /* 0x23b24: mov r1, r0 */
    *(AliasWord *)(r2 + (0)) = r12; /* 0x23b26: str.w r12, [r2] */
    *(AliasWord *)(r2 + (0x4)) = r12; /* 0x23b2a: str.w r12, [r2, #0x4] */
    { const uintptr_t pair = r2 + (8); *(AliasWord *)pair = r12; *(AliasWord *)(pair + 4) = r4; } /* 0x23b2e: strd r12, r4, [r2, #8] */
    *(AliasWord *)(r2 + (0x10)) = r4; /* 0x23b32: str r4, [r2, #0x10] */
    *(AliasWord *)(r2 + (0x30)) = r5; /* 0x23b34: str r5, [r2, #0x30] */
    *(AliasWord *)(r2 + (0x34)) = r5; /* 0x23b36: str r5, [r2, #0x34] */
    *(AliasWord *)(r2 + (0x14)) = r4; /* 0x23b38: str r4, [r2, #0x14] */
    { const uintptr_t pair = r2 + (56); *(AliasWord *)pair = r5; *(AliasWord *)(pair + 4) = r0; } /* 0x23b3a: strd r5, r0, [r2, #56] */
    *(AliasWord *)(r2 + (0x40)) = r0; /* 0x23b3e: str r0, [r2, #0x40] */
    *(AliasWord *)(r2 + (0x44)) = r0; /* 0x23b40: str r0, [r2, #0x44] */
    *(AliasWord *)(r2 + (0x58)) = r3; /* 0x23b42: str r3, [r2, #0x58] */
    *(AliasWord *)(r2 + (0x54)) = r0; /* 0x23b44: str r0, [r2, #0x54] */
    r0 = r2 + (0x9c); /* 0x23b46: add.w r0, r2, #0x9c */
    { const uintptr_t pair = r2 + (92); *(AliasWord *)pair = r3; *(AliasWord *)(pair + 4) = r6; } /* 0x23b4a: strd r3, r6, [r2, #92] */
    *(AliasWord *)(r2 + (0x64)) = r6; /* 0x23b4e: str r6, [r2, #0x64] */
    *(AliasWord *)(r2 + (0x78)) = r7; /* 0x23b50: str r7, [r2, #0x78] */
    *(AliasWord *)(r2 + (0x7c)) = r7; /* 0x23b52: str r7, [r2, #0x7c] */
    *(AliasWord *)(r2 + (0x68)) = r6; /* 0x23b54: str r6, [r2, #0x68] */
    { const uintptr_t pair = r2 + (128); *(AliasWord *)pair = r7; *(AliasWord *)(pair + 4) = r1; } /* 0x23b56: strd r7, r1, [r2, #128] */
    *(AliasWord *)(r2 + (0x88)) = r1; /* 0x23b5a: str.w r1, [r2, #0x88] */
    *(AliasWord *)(r2 + (0x8c)) = r1; /* 0x23b5e: str.w r1, [r2, #0x8c] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23b62: movs r1, #0xa0 */
    memset((void*)r0, 0, r1); /* 0x23b64: bl 0x2392c */
    s7 = 0x1.9f82340000000p+7f; /* 0x23b68: vldr s7, [pc, #372] */
    s0 = 0x1.f9f84c0000000p+0f; /* 0x23b6c: vldr s0, [pc, #372] */
    s5 = -0x1.9f82340000000p+7f; /* 0x23b70: vldr s5, [pc, #372] */
    s1 = 0x1.ede8e60000000p+0f; /* 0x23b74: vldr s1, [pc, #372] */
    s2 = 0x1.fff1220000000p-1f; /* 0x23b78: vldr s2, [pc, #372] */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x23b7c: ldr r0, [pc, #0x174] */
    s3 = -0x1.fff1220000000p-1f; /* 0x23b7e: vldr s3, [pc, #376] */
    s4 = -0x1.ffe24a0000000p-1f; /* 0x23b82: vldr s4, [pc, #376] */
    r1 = r0 + (0x18); /* 0x23b86: add.w r1, r0, #0x18 */
    s6 = -0x1.e7e13a0000000p-1f; /* 0x23b8a: vldr s6, [pc, #372] */
    *(float *)(r0 + (0)) = s2; /* 0x23b8e: vstr s2, [r0] */
    s0 = s0 + (s17 * s7); /* 0x23b92: vmla.f32 s0, s17, s7 */
    *(float *)(r0 + (4)) = s3; /* 0x23b96: vstr s3, [r0, #4] */
    flags_sub(r0, 0x48, &n, &z, &c, &v); r0 = r0 - (0x48); /* 0x23b9a: subs r0, #0x48 */
    s1 = -s1 + (s17 * s5); /* 0x23b9c: vnmls.f32 s1, s17, s5 */
    *(float *)(r0 + (0)) = s4; /* 0x23ba0: vstr s4, [r0] */
    flags_add(r0, 0x4, &n, &z, &c, &v); r0 = r0 + (0x4); /* 0x23ba4: adds r0, r0, #0x4 */
    *(float *)(r1 + (0)) = s0; /* 0x23ba6: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x23baa: vstr s1, [r1, #4] */
    *(float *)(r0 + (0)) = s6; /* 0x23bae: vstr s6, [r0] */
    s1 = 0x1.a11ba20000000p-4f; /* 0x23bb2: vldr s1, [pc, #336] */
    s3 = -0x1.a11ba20000000p-4f; /* 0x23bb6: vldr s3, [pc, #336] */
    s2 = -0x1.cbdc8c0000000p+0f; /* 0x23bba: vldr s2, [pc, #336] */
    s4 = 0x1.97b9180000000p-1f; /* 0x23bbe: vldr s4, [pc, #336] */
    s14 = 0x1.e5ee460000000p-1f; /* 0x23bc2: vldr s14, [pc, #336] */
    s13 = 0x1.cbdc8c0000000p+0f; /* 0x23bc6: vldr s13, [pc, #336] */
    s11 = 0x1.b1cad20000000p-1f; /* 0x23bca: vldr s11, [pc, #336] */
    s6 = 0x1.28f45a0000000p-8f; /* 0x23bce: vldr s6, [pc, #336] */
    s8 = 0x1.0b5ede0000000p-12f; /* 0x23bd2: vldr s8, [pc, #336] */
    s9 = 0x1.86cf500000000p-4f; /* 0x23bd6: vldr s9, [pc, #336] */
    s10 = 0x1.36c90e0000000p-5f; /* 0x23bda: vldr s10, [pc, #336] */
    s12 = 0x1.90c5f60000000p-5f; /* 0x23bde: vldr s12, [pc, #336] */
    r0 = (uintptr_t)((uint8_t *)state + 152); /* 0x23be2: ldr r0, [pc, #0x150] */
    s7 = -0x1.183e6e0000000p-8f; /* 0x23be4: vldr s7, [pc, #336] */
    s0 = (s16 * s16); /* 0x23be8: vmul.f32 s0, s16, s16 */
    r1 = r0 + (0xc); /* 0x23bec: add.w r1, r0, #0xc */
    r3 = (uintptr_t)((uint8_t *)state + 104); /* 0x23bf0: ldr r3, [pc, #0x15c] */
    r12 = r3 + (0x8); /* 0x23bf2: add.w r12, r3, #0x8 */
    s5 = (s0 * s1); /* 0x23bf6: vmul.f32 s5, s0, s1 */
    s3 = (s0 * s3); /* 0x23bfa: vmul.f32 s3, s0, s3 */
    s2 = (s0 * s2); /* 0x23bfe: vmul.f32 s2, s0, s2 */
    s4 = (s0 * s4); /* 0x23c02: vmul.f32 s4, s0, s4 */
    s5 = s5 - (s16 * s1); /* 0x23c06: vmls.f32 s5, s16, s1 */
    s3 = s3 + (s16 * s1); /* 0x23c0a: vmla.f32 s3, s16, s1 */
    s0 = s0 - (s16 * s14); /* 0x23c0e: vmls.f32 s0, s16, s14 */
    s2 = s2 + (s16 * s13); /* 0x23c12: vmla.f32 s2, s16, s13 */
    s4 = s4 - (s16 * s11); /* 0x23c16: vmls.f32 s4, s16, s11 */
    r4 = r3 + (0x10); /* 0x23c1a: add.w r4, r3, #0x10 */
    s1 = (s5 - s6); /* 0x23c1e: vsub.f32 s1, s5, s6 */
    s3 = (s3 + s8); /* 0x23c22: vadd.f32 s3, s3, s8 */
    s0 = (s0 - s9); /* 0x23c26: vsub.f32 s0, s0, s9 */
    *(float *)(r0 + (0)) = s1; /* 0x23c2a: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s7; /* 0x23c2e: vstr s7, [r0, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x23c32: vstr s3, [r0, #8] */
    s2 = (s2 + s10); /* 0x23c36: vadd.f32 s2, s2, s10 */
    *(float *)(r1 + (0)) = s0; /* 0x23c3a: vstr s0, [r1] */
    s4 = (s4 + s12); /* 0x23c3e: vadd.f32 s4, s4, s12 */
    *(float *)(r1 + (4)) = s2; /* 0x23c42: vstr s2, [r1, #4] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x23c46: adds r0, #0x30 */
    *(float *)(r1 + (8)) = s4; /* 0x23c48: vstr s4, [r1, #8] */
    s1 = -0x1.e54c980000000p+0f; /* 0x23c4c: vldr s1, [pc, #236] */
    s0 = -0x1.fb78040000000p+0f; /* 0x23c50: vldr s0, [pc, #236] */
    s2 = -0x1.86809e0000000p+0f; /* 0x23c54: vldr s2, [pc, #236] */
    s3 = 0x1.f333340000000p-1f; /* 0x23c58: vldr s3, [pc, #236] */
    s4 = 0x1.dc36120000000p-1f; /* 0x23c5c: vldr s4, [pc, #236] */
    s5 = 0x1.cf76600000000p-1f; /* 0x23c60: vldr s5, [pc, #240] */
    s6 = 0x1.fec56e0000000p-1f; /* 0x23c64: vldr s6, [pc, #240] */
    s7 = 0x1.f8ef340000000p-1f; /* 0x23c68: vldr s7, [pc, #240] */
    s8 = 0x1.f7c1be0000000p-1f; /* 0x23c6c: vldr s8, [pc, #240] */
    s9 = 0x1.25cfaa0000000p+0f; /* 0x23c70: vldr s9, [pc, #240] */
    s10 = 0x1.092a300000000p-1f; /* 0x23c74: vldr s10, [pc, #240] */
    r1 = r0 + (0x24); /* 0x23c78: add.w r1, r0, #0x24 */
    r2 = r0 + (0x48); /* 0x23c7c: add.w r2, r0, #0x48 */
    s11 = 0x1.54c9860000000p-1f; /* 0x23c80: vldr s11, [pc, #232] */
    *(float *)(r0 + (0)) = s3; /* 0x23c84: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23c88: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s4; /* 0x23c8c: vstr s4, [r0, #8] */
    *(float *)(r3 + (0)) = s1; /* 0x23c90: vstr s1, [r3] */
    *(float *)(r3 + (4)) = s5; /* 0x23c94: vstr s5, [r3, #4] */
    *(float *)(r1 + (0)) = s6; /* 0x23c98: vstr s6, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x23c9c: vstr s0, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x23ca0: vstr s7, [r1, #8] */
    *(float *)(r12 + (0)) = s0; /* 0x23ca4: vstr s0, [r12] */
    *(float *)(r12 + (4)) = s8; /* 0x23ca8: vstr s8, [r12, #4] */
    *(float *)(r2 + (0)) = s9; /* 0x23cac: vstr s9, [r2] */
    *(float *)(r2 + (4)) = s2; /* 0x23cb0: vstr s2, [r2, #4] */
    *(float *)(r2 + (8)) = s10; /* 0x23cb4: vstr s10, [r2, #8] */
    *(float *)(r4 + (0)) = s2; /* 0x23cb8: vstr s2, [r4] */
    *(float *)(r4 + (4)) = s11; /* 0x23cbc: vstr s11, [r4, #4] */
    ; /* 0x23cc0: vpop {d8} */
    return; /* 0x23cc4: pop.w {r4, r5, r6, r7, r8, r9, r10, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    float scratch[33];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23d70: push.w {r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r9 = r1; /* 0x23d74: mov r9, r1 */
    r10 = r0; /* 0x23d76: mov r10, r0 */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 164); /* 0x23d78: ldr r0, [pc, #0x3fc] */
    ; /* 0x23d7a: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x23d80: ldrh r1, [r2] */
    r6 = (uintptr_t)((uint8_t *)state + 0); /* 0x23d82: ldr r6, [pc, #0x3f8] */
    r1 = r0 + (((uint32_t)r1 << 2)); /* 0x23d84: add.w r1, r0, r1, lsl #2 */
    s0 = 0x0.0p+0f; /* 0x23d88: vldr s0, [pc, #1012] */
    r11 = (uintptr_t)on;
    r5 = 0x0; z = (r5 == 0); n = ((int32_t)r5 < 0); /* 0x23d90: movs r5, #0x0 */
    s17 = *(float *)(r1 + (0)); /* 0x23d92: vldr s17, [r1] */
    *(float *)(sp + (12)) = s0; /* 0x23d96: vstr s0, [sp, #12] */
    *(float *)(r6 + (16)) = s17; /* 0x23d9a: vstr s17, [r6, #16] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x23d9e: ldrh r1, [r2, #0x2] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 1188); /* 0x23da0: ldr r3, [pc, #0x3e0] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x23da2: add.w r1, r3, r1, lsl #2 */
    s18 = *(float *)(r1 + (0)); /* 0x23da6: vldr s18, [r1] */
    *(float *)(r6 + (24)) = s18; /* 0x23daa: vstr s18, [r6, #24] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x23dae: ldrh r1, [r2, #0x4] */
    r0 = r0 + (((uint32_t)r1 << 2)); /* 0x23db0: add.w r0, r0, r1, lsl #2 */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23db4: ldr r1, [pc, #0x3d0] */
    s1 = *(float *)(r0 + (0)); /* 0x23db6: vldr s1, [r0] */
    *(float *)(r6 + (48)) = s1; /* 0x23dba: vstr s1, [r6, #48] */
    r0 = *(uint16_t *)(r2 + (0x6)); /* 0x23dbe: ldrh r0, [r2, #0x6] */
    s0 = from_bits(r0); /* 0x23dc0: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x23dc4: vcvt.f32.u32 s0, s0 */
    *(float *)(sp + (100)) = s0; /* 0x23dc8: vstr s0, [sp, #100] */
    *(float *)(r6 + (32)) = s0; /* 0x23dcc: vstr s0, [r6, #32] */
    r0 = *(uint16_t *)(r2 + (0x8)); /* 0x23dd0: ldrh r0, [r2, #0x8] */
    s2 = *(float *)(r1 + (0)); /* 0x23dd2: vldr s2, [r1] */
    s0 = from_bits(r0); /* 0x23dd6: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x23dda: vcvt.f32.u32 s0, s0 */
    s3 = (s0 * s2); /* 0x23dde: vmul.f32 s3, s0, s2 */
    *(float *)(r6 + (40)) = s3; /* 0x23de2: vstr s3, [r6, #40] */
    s2 = 0x1.47ae140000000p-8f; /* 0x23de6: vldr s2, [pc, #932] */
    s0 = *(float *)(r6 + (52)); /* 0x23dea: vldr s0, [r6, #52] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23dee: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23df2: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23e24; } /* 0x23df6: beq 0x23e24 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23df8: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23dfc: vmrs APSR_nzcv, fpscr */
    s4 = s2; /* 0x23e00: vmov.f32 s4, s2 */
    if (z || n != v) { goto L23e16; } /* 0x23e04: ble 0x23e16 */
    s0 = (s0 + s4); /* 0x23e06: vadd.f32 s0, s0, s4 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23e0a: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e0e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23e28; } /* 0x23e12: ble 0x23e28 */
    goto L23e24; /* 0x23e14: b 0x23e24 */
L23e16: s0 = (s0 - s4); /* 0x23e16: vsub.f32 s0, s0, s4 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23e1a: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e1e: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23e28; } /* 0x23e22: bhs 0x23e28 */
L23e24: s0 = s1; /* 0x23e24: vmov.f32 s0, s1 */
L23e28: *(float *)(sp + (104)) = s0; /* 0x23e28: vstr s0, [sp, #104] */
    *(float *)(r6 + (52)) = s0; /* 0x23e2c: vstr s0, [r6, #52] */
    s0 = *(float *)(r6 + (44)); /* 0x23e30: vldr s0, [r6, #44] */
    fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x23e34: vcmp.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e38: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23e66; } /* 0x23e3c: beq 0x23e66 */
    fn = (s3 < s0); fz = (s3 == s0); fv = (s3 != s3 || s0 != s0); fc = !fn; /* 0x23e3e: vcmpe.f32 s3, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e42: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23e58; } /* 0x23e46: ble 0x23e58 */
    s2 = (s0 + s2); /* 0x23e48: vadd.f32 s2, s0, s2 */
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x23e4c: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e50: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23e6a; } /* 0x23e54: ble 0x23e6a */
    goto L23e66; /* 0x23e56: b 0x23e66 */
L23e58: s2 = (s0 - s2); /* 0x23e58: vsub.f32 s2, s0, s2 */
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x23e5c: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e60: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23e6a; } /* 0x23e64: bhs 0x23e6a */
L23e66: s2 = s3; /* 0x23e66: vmov.f32 s2, s3 */
L23e6a: *(float *)(sp + (44)) = s2; /* 0x23e6a: vstr s2, [sp, #44] */
    flags_sub(r9, 0x0, &n, &z, &c, &v); /* 0x23e6e: cmp.w r9, #0x0 */
    *(float *)(r6 + (44)) = s2; /* 0x23e72: vstr s2, [r6, #44] */
    ; /* 0x23e76: ittt le */
    ; /* 0x23e7a: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x23e7e: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s0 = (s18 * s18); /* 0x23e82: vmul.f32 s0, s18, s18 */
    *(float *)(sp + (108)) = s0; /* 0x23e86: vstr s0, [sp, #108] */
    s3 = -0x1.a11ba20000000p-4f; /* 0x23e8a: vldr s3, [pc, #772] */
    s5 = -0x1.cbdc8c0000000p+0f; /* 0x23e8e: vldr s5, [pc, #772] */
    s6 = 0x1.97b9180000000p-1f; /* 0x23e92: vldr s6, [pc, #772] */
    s0 = 0x1.f9f84c0000000p+0f; /* 0x23e96: vldr s0, [pc, #772] */
    s8 = 0x1.9f82340000000p+7f; /* 0x23e9a: vldr s8, [pc, #772] */
    s1 = 0x1.ede8e60000000p+0f; /* 0x23e9e: vldr s1, [pc, #772] */
    s7 = -0x1.9f82340000000p+7f; /* 0x23ea2: vldr s7, [pc, #772] */
    r8 = (uintptr_t)((uint8_t *)state + 152); /* 0x23ea6: ldr.w r8, [pc, #0x304] */
    s2 = 1.000000e+00f; /* 0x23eaa: vmov.f32 s2, #1.000000e+00 */
    s4 = 0x1.a11ba20000000p-4f; /* 0x23eae: vldr s4, [pc, #768] */
    s0 = s0 + (s17 * s8); /* 0x23eb2: vmla.f32 s0, s17, s8 */
    s1 = -s1 + (s17 * s7); /* 0x23eb6: vnmls.f32 s1, s17, s7 */
    *(float *)(sp + (120)) = s0; /* 0x23eba: vstr s0, [sp, #120] */
    *(float *)(sp + (116)) = s1; /* 0x23ebe: vstr s1, [sp, #116] */
    s0 = *(float *)(sp + (44)); /* 0x23ec2: vldr s0, [sp, #44] */
    s0 = (s2 - s0); /* 0x23ec6: vsub.f32 s0, s2, s0 */
    *(float *)(sp + (112)) = s0; /* 0x23eca: vstr s0, [sp, #112] */
    s0 = *(float *)(sp + (108)); /* 0x23ece: vldr s0, [sp, #108] */
    s0 = (s0 * s4); /* 0x23ed2: vmul.f32 s0, s0, s4 */
    *(float *)(sp + (52)) = s0; /* 0x23ed6: vstr s0, [sp, #52] */
    s0 = *(float *)(sp + (108)); /* 0x23eda: vldr s0, [sp, #108] */
    s0 = (s0 * s3); /* 0x23ede: vmul.f32 s0, s0, s3 */
    *(float *)(sp + (48)) = s0; /* 0x23ee2: vstr s0, [sp, #48] */
    s0 = *(float *)(sp + (108)); /* 0x23ee6: vldr s0, [sp, #108] */
    s0 = (s0 * s5); /* 0x23eea: vmul.f32 s0, s0, s5 */
    *(float *)(sp + (40)) = s0; /* 0x23eee: vstr s0, [sp, #40] */
    s0 = *(float *)(sp + (108)); /* 0x23ef2: vldr s0, [sp, #108] */
    s0 = (s0 * s6); /* 0x23ef6: vmul.f32 s0, s0, s6 */
    *(float *)(sp + (24)) = s0; /* 0x23efa: vstr s0, [sp, #24] */
    ; /* 0x23efe: nop  */
L23f00: r0 = *(uint8_t *)(r11 + (0)); /* 0x23f00: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23f04: cmp r0, #0x0 */
    if (z) { goto L247cc; } /* 0x23f06: beq.w 0x247cc */
    s0 = *(float *)(r6 + (20)); /* 0x23f0a: vldr s0, [r6, #20] */
    r7 = r10 + (((uint32_t)r5 << 2)); /* 0x23f0e: add.w r7, r10, r5, lsl #2 */
    s1 = *(float *)(r7 + (0)); /* 0x23f12: vldr s1, [r7] */
    fn = (s0 < s17); fz = (s0 == s17); fv = (s0 != s0 || s17 != s17); fc = !fn; /* 0x23f16: vcmp.f32 s0, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f1a: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23f40; } /* 0x23f1e: beq 0x23f40 */
    r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x23f20: ldr r0, [pc, #0x290] */
    s0 = -0x1.e7e13a0000000p-1f; /* 0x23f22: vldr s0, [pc, #660] */
    *(float *)(r6 + (20)) = s17; /* 0x23f26: vstr s17, [r6, #20] */
    s2 = *(float *)(sp + (120)); /* 0x23f2a: vldr s2, [sp, #120] */
    *(float *)(r0 + (0)) = s2; /* 0x23f2e: vstr s2, [r0] */
    s2 = *(float *)(sp + (116)); /* 0x23f32: vldr s2, [sp, #116] */
    *(float *)(r0 + (4)) = s2; /* 0x23f36: vstr s2, [r0, #4] */
    flags_sub(r0, 0x5c, &n, &z, &c, &v); r0 = r0 - (0x5c); /* 0x23f3a: subs r0, #0x5c */
    *(float *)(r0 + (0)) = s0; /* 0x23f3c: vstr s0, [r0] */
L23f40: s0 = *(float *)(r6 + (28)); /* 0x23f40: vldr s0, [r6, #28] */
    fn = (s0 < s18); fz = (s0 == s18); fv = (s0 != s0 || s18 != s18); fc = !fn; /* 0x23f44: vcmp.f32 s0, s18 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f48: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23fd0; } /* 0x23f4c: beq 0x23fd0 */
    *(float *)(r6 + (28)) = s18; /* 0x23f4e: vstr s18, [r6, #28] */
    s2 = 0x1.a11ba20000000p-4f; /* 0x23f52: vldr s2, [pc, #604] */
    s3 = 0x1.e5ee460000000p-1f; /* 0x23f56: vldr s3, [pc, #612] */
    s7 = 0x1.cbdc8c0000000p+0f; /* 0x23f5a: vldr s7, [pc, #612] */
    s8 = 0x1.b1cad20000000p-1f; /* 0x23f5e: vldr s8, [pc, #612] */
    s0 = *(float *)(sp + (108)); /* 0x23f62: vldr s0, [sp, #108] */
    s11 = 0x1.28f45a0000000p-8f; /* 0x23f66: vldr s11, [pc, #608] */
    s12 = 0x1.0b5ede0000000p-12f; /* 0x23f6a: vldr s12, [pc, #608] */
    s5 = 0x1.86cf500000000p-4f; /* 0x23f6e: vldr s5, [pc, #608] */
    s10 = 0x1.36c90e0000000p-5f; /* 0x23f72: vldr s10, [pc, #608] */
    s9 = 0x1.90c5f60000000p-5f; /* 0x23f76: vldr s9, [pc, #608] */
    s4 = -0x1.183e6e0000000p-8f; /* 0x23f7a: vldr s4, [pc, #608] */
    s6 = *(float *)(sp + (40)); /* 0x23f7e: vldr s6, [sp, #40] */
    s0 = s0 - (s18 * s3); /* 0x23f82: vmls.f32 s0, s18, s3 */
    s3 = *(float *)(sp + (24)); /* 0x23f86: vldr s3, [sp, #24] */
    s6 = s6 + (s18 * s7); /* 0x23f8a: vmla.f32 s6, s18, s7 */
    s7 = *(float *)(sp + (52)); /* 0x23f8e: vldr s7, [sp, #52] */
    s3 = s3 - (s18 * s8); /* 0x23f92: vmls.f32 s3, s18, s8 */
    s8 = *(float *)(sp + (48)); /* 0x23f96: vldr s8, [sp, #48] */
    s7 = s7 - (s18 * s2); /* 0x23f9a: vmls.f32 s7, s18, s2 */
    r0 = (uintptr_t)((uint8_t *)state + 164); /* 0x23f9e: ldr r0, [pc, #0x240] */
    s8 = s8 + (s18 * s2); /* 0x23fa0: vmla.f32 s8, s18, s2 */
    s0 = (s0 - s5); /* 0x23fa4: vsub.f32 s0, s0, s5 */
    s5 = (s6 + s10); /* 0x23fa8: vadd.f32 s5, s6, s10 */
    s3 = (s3 + s9); /* 0x23fac: vadd.f32 s3, s3, s9 */
    s2 = (s7 - s11); /* 0x23fb0: vsub.f32 s2, s7, s11 */
    s7 = (s8 + s12); /* 0x23fb4: vadd.f32 s7, s8, s12 */
    *(float *)(r8 + (0)) = s2; /* 0x23fb8: vstr s2, [r8] */
    *(float *)(r8 + (4)) = s4; /* 0x23fbc: vstr s4, [r8, #4] */
    *(float *)(r8 + (8)) = s7; /* 0x23fc0: vstr s7, [r8, #8] */
    *(float *)(r0 + (0)) = s0; /* 0x23fc4: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s5; /* 0x23fc8: vstr s5, [r0, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x23fcc: vstr s3, [r0, #8] */
L23fd0: r1 = (uintptr_t)((uint8_t *)state + 56); /* 0x23fd0: ldr r1, [pc, #0x210] */
    r2 = r1 + (0x10); /* 0x23fd2: add.w r2, r1, #0x10 */
    *(float *)(r1 + (0)) = s1; /* 0x23fd6: vstr s1, [r1] */
    s0 = *(float *)(r2 + (0)); /* 0x23fda: vldr s0, [r2] */
    s5 = *(float *)(r2 + (4)); /* 0x23fde: vldr s5, [r2, #4] */
    s4 = *(float *)(r1 + (4)); /* 0x23fe2: vldr s4, [r1, #4] */
    s0 = (s1 * s0); /* 0x23fe6: vmul.f32 s0, s1, s0 */
    r0 = r1 + (0x8); /* 0x23fea: add.w r0, r1, #0x8 */
    r2 = r0 - (0x40); /* 0x23fee: sub.w r2, r0, #0x40 */
    s2 = *(float *)(r0 + (4)); /* 0x23ff2: vldr s2, [r0, #4] */
    s0 = s0 + (s4 * s5); /* 0x23ff6: vmla.f32 s0, s4, s5 */
    s3 = *(float *)(r2 + (0)); /* 0x23ffa: vldr s3, [r2] */
    r2 = r0 + (0x10); /* 0x23ffe: add.w r2, r0, #0x10 */
    s0 = s0 - (s2 * s3); /* 0x24002: vmls.f32 s0, s2, s3 */
    *(float *)(sp + (128)) = s0; /* 0x24006: vstr s0, [sp, #128] */
    *(float *)(r0 + (0)) = s0; /* 0x2400a: vstr s0, [r0] */
    *(float *)(r1 + (4)) = s1; /* 0x2400e: vstr s1, [r1, #4] */
    *(float *)(r0 + (4)) = s0; /* 0x24012: vstr s0, [r0, #4] */
    r1 = r0 + (0x20); /* 0x24016: add.w r1, r0, #0x20 */
    *(float *)(r2 + (0)) = s0; /* 0x2401a: vstr s0, [r2] */
    s1 = *(float *)(r1 + (0)); /* 0x2401e: vldr s1, [r1] */
    s5 = *(float *)(r1 + (4)); /* 0x24022: vldr s5, [r1, #4] */
    s4 = *(float *)(r2 + (4)); /* 0x24026: vldr s4, [r2, #4] */
    s1 = (s0 * s1); /* 0x2402a: vmul.f32 s1, s0, s1 */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x2402e: adds r0, #0x18 */
    r1 = r0 - (0x54); /* 0x24030: sub.w r1, r0, #0x54 */
    s2 = *(float *)(r0 + (4)); /* 0x24034: vldr s2, [r0, #4] */
    s1 = s1 + (s4 * s5); /* 0x24038: vmla.f32 s1, s4, s5 */
    s3 = *(float *)(r1 + (0)); /* 0x2403c: vldr s3, [r1] */
    s1 = s1 - (s2 * s3); /* 0x24040: vmls.f32 s1, s2, s3 */
    *(float *)(r0 + (0)) = s1; /* 0x24044: vstr s1, [r0] */
    *(float *)(r2 + (4)) = s0; /* 0x24048: vstr s0, [r2, #4] */
    *(float *)(r0 + (4)) = s1; /* 0x2404c: vstr s1, [r0, #4] */
    s0 = 0x1.4ccccc0000000p+0f; /* 0x24050: vldr s0, [pc, #404] */
    s5 = 1.000000e+00f; /* 0x24054: vmov.f32 s5, #1.000000e+00 */
    s25 = 1.000000e+01f; /* 0x24058: vmov.f32 s25, #1.000000e+01 */
    s8 = (s1 * s0); /* 0x2405c: vmul.f32 s8, s1, s0 */
    s7 = 3.000000e+00f; /* 0x24060: vmov.f32 s7, #3.000000e+00 */
    *(float *)(sp + (124)) = s8; /* 0x24064: vstr s8, [sp, #124] */
    *(float *)(r6 + (8)) = s8; /* 0x24068: vstr s8, [r6, #8] */
    s0 = *(float *)(r6 + (12)); /* 0x2406c: vldr s0, [r6, #12] */
    s1 = *(float *)(r6 + (20)); /* 0x24070: vldr s1, [r6, #20] */
    s27 = 0x1.00a5260000000p-1f; /* 0x24074: vldr s27, [pc, #372] */
    s3 = 0x1.2592100000000p-2f; /* 0x24078: vldr s3, [pc, #372] */
    s11 = 0x1.34fb540000000p-3f; /* 0x2407c: vldr s11, [pc, #372] */
    s23 = 0x1.6e464a0000000p-1f; /* 0x24080: vldr s23, [pc, #372] */
    s24 = 0x1.0f301e0000000p-9f; /* 0x24084: vldr s24, [pc, #372] */
    s2 = 0x0.0p+0f; /* 0x24088: vldr s2, [pc, #244] */
    s4 = -0x1.39fbe80000000p+0f; /* 0x2408c: vldr s4, [pc, #368] */
    s13 = 0x1.76d0400000000p-11f; /* 0x24090: vldr s13, [pc, #368] */
    s14 = 0x1.d78ab00000000p-2f; /* 0x24094: vldr s14, [pc, #368] */
    s15 = 0x1.307f240000000p-3f; /* 0x24098: vldr s15, [pc, #368] */
    s19 = 0x1.383ada0000000p-6f; /* 0x2409c: vldr s19, [pc, #368] */
    s6 = -0x1.dcf95e0000000p-1f; /* 0x240a0: vldr s6, [pc, #368] */
    s20 = 0x1.6d9e140000000p-11f; /* 0x240a4: vldr s20, [pc, #368] */
    s21 = 0x1.c4d5520000000p-2f; /* 0x240a8: vldr s21, [pc, #368] */
    s22 = 0x1.1595fe0000000p-3f; /* 0x240ac: vldr s22, [pc, #368] */
    r2 = 0x40b33332u; /* 0x240b0: ldr r2, [pc, #0x170] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x240b2: movs r0, #0x0 */
    r3 = 0x01d33332u; /* 0x240b4: ldr r3, [pc, #0x170] */
    s9 = 2.000000e+00f; /* 0x240b6: vmov.f32 s9, #2.000000e+00 */
    s16 = s2; /* 0x240ba: vmov.f32 s16, s2 */
    s10 = 0x1.99999a0000000p-4f; /* 0x240be: vldr s10, [pc, #364] */
    s12 = 0x1.99999a0000000p-5f; /* 0x240c2: vldr s12, [pc, #364] */
    s3 = s3 - (s1 * s27); /* 0x240c6: vmls.f32 s3, s1, s27 */
    s27 = s5; /* 0x240ca: vmov.f32 s27, s5 */
    s26 = (s8 - s0); /* 0x240ce: vsub.f32 s26, s8, s0 */
    s27 = s27 + (s1 * s25); /* 0x240d2: vmla.f32 s27, s1, s25 */
    s1 = (s1 * s1); /* 0x240d6: vmul.f32 s1, s1, s1 */
    s8 = s2; /* 0x240da: vmov.f32 s8, s2 */
    s25 = (s26 / s7); /* 0x240de: vdiv.f32 s25, s26, s7 */
    s3 = s3 + (s1 * s11); /* 0x240e2: vmla.f32 s3, s1, s11 */
    *(float *)(sp + (72)) = s0; /* 0x240e6: vstr s0, [sp, #72] */
    s28 = (s5 / s27); /* 0x240ea: vdiv.f32 s28, s5, s27 */
    s3 = s3 + (s28 * s23); /* 0x240ee: vmla.f32 s3, s28, s23 */
    s11 = (s28 * s28); /* 0x240f2: vmul.f32 s11, s28, s28 */
    s23 = s0; /* 0x240f6: vmov.f32 s23, s0 */
    s1 = s0; /* 0x240fa: vmov.f32 s1, s0 */
    s23 = s23 + (s25 * s9); /* 0x240fe: vmla.f32 s23, s25, s9 */
    s1 = s1 + (s25 * s7); /* 0x24102: vmla.f32 s1, s25, s7 */
    s3 = s3 - (s11 * s24); /* 0x24106: vmls.f32 s3, s11, s24 */
    s0 = (s0 + s25); /* 0x2410a: vadd.f32 s0, s0, s25 */
    *(float *)(sp + (76)) = s0; /* 0x2410e: vstr s0, [sp, #76] */
    *(float *)(sp + (80)) = s23; /* 0x24112: vstr s23, [sp, #80] */
    s9 = (s5 - s3); /* 0x24116: vsub.f32 s9, s5, s3 */
    *(float *)(sp + (84)) = s1; /* 0x2411a: vstr s1, [sp, #84] */
L2411e: r1 = sp + (0x48); /* 0x2411e: add r1, sp, #0x48 */
    r12 = 0xc1200000u; /* 0x24120: ldr.w r12, [pc, #0x110] */
    r1 = r1 + (((uint32_t)r0 << 2)); /* 0x24124: add.w r1, r1, r0, lsl #2 */
    s1 = *(float *)(r1 + (0)); /* 0x24128: vldr s1, [r1] */
    r1 = to_bits(s1); /* 0x2412c: vmov r1, s1 */
    fn = (s16 < s1); fz = (s16 == s1); fv = (s16 != s16 || s1 != s1); fc = !fn; /* 0x24130: vcmpe.f32 s16, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24134: vmrs APSR_nzcv, fpscr */
    s0 = -(s1); /* 0x24138: vneg.f32 s0, s1 */
    s0 = (!z && n == v) ? s0 : s1; /* 0x2413c: vselgt.f32 s0, s0, s1 */
    flags_sub(r1, r12, &n, &z, &c, &v); /* 0x24140: cmp r1, r12 */
    if (!c || z) { goto L24176; } /* 0x24142: bls 0x24176 */
    s1 = 2.000000e+01f; /* 0x24144: vmov.f32 s1, #2.000000e+01 */
    s11 = 0x1.86b9c40000000p-6f; /* 0x24148: vldr s11, [pc, #236] */
    s23 = (s0 + s1); /* 0x2414c: vadd.f32 s23, s0, s1 */
    s1 = (s0 * s12); /* 0x24150: vmul.f32 s1, s0, s12 */
    s2 = s4; /* 0x24154: vmov.f32 s2, s4 */
    s8 = (s5 / s23); /* 0x24158: vdiv.f32 s8, s5, s23 */
    s2 = s2 - (s1 * s11); /* 0x2415c: vmls.f32 s2, s1, s11 */
    s23 = (s1 * s13); /* 0x24160: vmul.f32 s23, s1, s13 */
    s11 = s6; /* 0x24164: vmov.f32 s11, s6 */
    s24 = (s1 * s20); /* 0x24168: vmul.f32 s24, s1, s20 */
    s11 = s11 - (s1 * s19); /* 0x2416c: vmls.f32 s11, s1, s19 */
    s2 = s2 + (s23 * s1); /* 0x24170: vmla.f32 s2, s23, s1 */
    goto L2423c; /* 0x24174: b 0x2423c */
L24176: goto L24262; /* 0x24176: b 0x24262 */
L2423c: s11 = s11 + (s24 * s1); /* 0x2423c: vmla.f32 s11, s24, s1 */
    s0 = (s0 * s8); /* 0x24240: vmul.f32 s0, s0, s8 */
    s2 = s2 - (s0 * s14); /* 0x24244: vmls.f32 s2, s0, s14 */
    s11 = s11 - (s0 * s21); /* 0x24248: vmls.f32 s11, s0, s21 */
    s1 = (s0 * s15); /* 0x2424c: vmul.f32 s1, s0, s15 */
    s23 = (s0 * s22); /* 0x24250: vmul.f32 s23, s0, s22 */
    s2 = s2 + (s1 * s0); /* 0x24254: vmla.f32 s2, s1, s0 */
    s8 = s11; /* 0x24258: vmov.f32 s8, s11 */
    s8 = s8 + (s23 * s0); /* 0x2425c: vmla.f32 s8, s23, s0 */
    goto L24486; /* 0x24260: b 0x24486 */
L24262: r1 = to_bits(s1); /* 0x24262: vmov r1, s1 */
    r1 = r1 + (r2); /* 0x24266: add r1, r2 */
    flags_sub(r3, r1, &n, &z, &c, &v); /* 0x24268: cmp r3, r1 */
    if (!c) { goto L242da; } /* 0x2426a: blo 0x242da */
    s23 = 0x1.ad71f40000000p-2f; /* 0x2426c: vldr s23, [pc, #1016] */
    s2 = 0x1.5942c40000000p+2f; /* 0x24270: vldr s2, [pc, #1016] */
    s27 = 0x1.a44fa00000000p-3f; /* 0x24274: vldr s27, [pc, #1016] */
    s8 = 0x1.1c91d20000000p+0f; /* 0x24278: vldr s8, [pc, #1016] */
    s24 = 0x1.51e1080000000p-3f; /* 0x2427c: vldr s24, [pc, #1016] */
    s28 = 0x1.1816ac0000000p-4f; /* 0x24280: vldr s28, [pc, #1016] */
    s25 = 0x1.518c4a0000000p+5f; /* 0x24284: vldr s25, [pc, #1016] */
    s29 = 0x1.5e538e0000000p+3f; /* 0x24288: vldr s29, [pc, #1016] */
    s26 = 0x1.10e45a0000000p+6f; /* 0x2428c: vldr s26, [pc, #1016] */
    s30 = 0x1.c8db8c0000000p+3f; /* 0x24290: vldr s30, [pc, #1016] */
    s11 = s5; /* 0x24294: vmov.f32 s11, s5 */
    s1 = (s0 * s10); /* 0x24298: vmul.f32 s1, s0, s10 */
    s11 = s11 + (s0 * s7); /* 0x2429c: vmla.f32 s11, s0, s7 */
    s2 = s2 - (s1 * s23); /* 0x242a0: vmls.f32 s2, s1, s23 */
    s8 = s8 - (s1 * s27); /* 0x242a4: vmls.f32 s8, s1, s27 */
    s23 = (s1 * s24); /* 0x242a8: vmul.f32 s23, s1, s24 */
    s31 = (s5 / s11); /* 0x242ac: vdiv.f32 s31, s5, s11 */
    s11 = (s1 * s28); /* 0x242b0: vmul.f32 s11, s1, s28 */
    s2 = s2 + (s23 * s1); /* 0x242b4: vmla.f32 s2, s23, s1 */
    s8 = s8 + (s11 * s1); /* 0x242b8: vmla.f32 s8, s11, s1 */
    s0 = (s0 * s31); /* 0x242bc: vmul.f32 s0, s0, s31 */
    s2 = s2 - (s0 * s25); /* 0x242c0: vmls.f32 s2, s0, s25 */
    s8 = s8 - (s0 * s29); /* 0x242c4: vmls.f32 s8, s0, s29 */
    s11 = (s0 * s26); /* 0x242c8: vmul.f32 s11, s0, s26 */
    s1 = (s0 * s30); /* 0x242cc: vmul.f32 s1, s0, s30 */
    s2 = s2 + (s11 * s0); /* 0x242d0: vmla.f32 s2, s11, s0 */
    s8 = s8 + (s1 * s0); /* 0x242d4: vmla.f32 s8, s1, s0 */
    goto L24486; /* 0x242d8: b 0x24486 */
L242da: r1 = to_bits(s1); /* 0x242da: vmov r1, s1 */
    r12 = 0xbf4ccccdu; /* 0x242de: ldr.w r12, [pc, #0x3b0] */
    flags_sub(r1, r12, &n, &z, &c, &v); /* 0x242e2: cmp r1, r12 */
    ; /* 0x242e4: itt ls */
    if (!c || z) { fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; } /* 0x242e6: vcmpels.f32 s1, #0 */
    if (!c || z) { n = fn; z = fz; c = fc; v = fv; } /* 0x242ea: vmrsls APSR_nzcv, fpscr */
    if (c) { goto L2433a; } /* 0x242ee: bhs 0x2433a */
    s2 = -0x1.63f1420000000p-4f; /* 0x242f0: vldr s2, [pc, #928] */
    s8 = -0x1.29930c0000000p-1f; /* 0x242f4: vldr s8, [pc, #928] */
    s24 = 0x1.318fc60000000p-4f; /* 0x242f8: vldr s24, [pc, #928] */
    s11 = 0x1.7d07c80000000p-2f; /* 0x242fc: vldr s11, [pc, #928] */
    s0 = 0x1.f70a3e0000000p-1f; /* 0x24300: vldr s0, [pc, #928] */
    s23 = 0x1.dc5d640000000p-1f; /* 0x24304: vldr s23, [pc, #928] */
    s2 = (s1 * s2); /* 0x24308: vmul.f32 s2, s1, s2 */
    s8 = (s1 * s8); /* 0x2430c: vmul.f32 s8, s1, s8 */
    s24 = (s1 * s24); /* 0x24310: vmul.f32 s24, s1, s24 */
    s11 = (s1 * s11); /* 0x24314: vmul.f32 s11, s1, s11 */
    s2 = (s2 * s1); /* 0x24318: vmul.f32 s2, s2, s1 */
    s8 = (s8 * s1); /* 0x2431c: vmul.f32 s8, s8, s1 */
    s2 = (s2 * s1); /* 0x24320: vmul.f32 s2, s2, s1 */
    s8 = (s8 * s1); /* 0x24324: vmul.f32 s8, s8, s1 */
    s2 = s2 - (s24 * s1); /* 0x24328: vmls.f32 s2, s24, s1 */
    s8 = s8 - (s11 * s1); /* 0x2432c: vmls.f32 s8, s11, s1 */
    s2 = s2 + (s1 * s0); /* 0x24330: vmla.f32 s2, s1, s0 */
    s8 = s8 + (s1 * s23); /* 0x24334: vmla.f32 s8, s1, s23 */
    goto L24486; /* 0x24338: b 0x24486 */
L2433a: fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x2433a: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2433e: vmrs APSR_nzcv, fpscr */
    if (n != v) { goto L2439a; } /* 0x24342: blt 0x2439a */
    r1 = to_bits(s1); /* 0x24344: vmov r1, s1 */
    r12 = 0x3ecccccdu; /* 0x24348: ldr.w r12, [pc, #0x360] */
    flags_sub(r12, r1, &n, &z, &c, &v); /* 0x2434c: cmp r12, r1 */
    if (z || n != v) { goto L2439a; } /* 0x2434e: ble 0x2439a */
    s2 = -0x1.4538f00000000p-1f; /* 0x24350: vldr s2, [pc, #860] */
    s8 = -0x1.2dfa440000000p+1f; /* 0x24354: vldr s8, [pc, #860] */
    s24 = 0x1.130be00000000p-2f; /* 0x24358: vldr s24, [pc, #860] */
    s0 = 0x1.25bc020000000p-1f; /* 0x2435c: vldr s0, [pc, #860] */
    s23 = 0x1.f096bc0000000p-1f; /* 0x24360: vldr s23, [pc, #860] */
    s11 = 0x1.ea57a80000000p-1f; /* 0x24364: vldr s11, [pc, #860] */
    s2 = (s1 * s2); /* 0x24368: vmul.f32 s2, s1, s2 */
    s8 = (s1 * s8); /* 0x2436c: vmul.f32 s8, s1, s8 */
    s24 = (s1 * s24); /* 0x24370: vmul.f32 s24, s1, s24 */
    s0 = (s1 * s0); /* 0x24374: vmul.f32 s0, s1, s0 */
    s2 = (s2 * s1); /* 0x24378: vmul.f32 s2, s2, s1 */
    s8 = (s8 * s1); /* 0x2437c: vmul.f32 s8, s8, s1 */
    s2 = (s2 * s1); /* 0x24380: vmul.f32 s2, s2, s1 */
    s8 = (s8 * s1); /* 0x24384: vmul.f32 s8, s8, s1 */
    s2 = s2 + (s24 * s1); /* 0x24388: vmla.f32 s2, s24, s1 */
    s8 = s8 + (s0 * s1); /* 0x2438c: vmla.f32 s8, s0, s1 */
    s2 = s2 + (s1 * s23); /* 0x24390: vmla.f32 s2, s1, s23 */
    s8 = s8 + (s1 * s11); /* 0x24394: vmla.f32 s8, s1, s11 */
    goto L24486; /* 0x24398: b 0x24486 */
L2439a: r4 = to_bits(s1); /* 0x2439a: vmov r4, s1 */
    r1 = 0xc1333333u; /* 0x2439e: ldr r1, [pc, #0x328] */
    r12 = 0x02333333u; /* 0x243a0: ldr.w r12, [pc, #0x328] */
    r1 = r1 + (r4); /* 0x243a4: add r1, r4 */
    flags_sub(r1, r12, &n, &z, &c, &v); /* 0x243a6: cmp r1, r12 */
    if (c) { goto L24410; } /* 0x243a8: bhs 0x24410 */
    s24 = 0x1.599ed80000000p-3f; /* 0x243aa: vldr s24, [pc, #804] */
    s2 = -0x1.c86c220000000p+1f; /* 0x243ae: vldr s2, [pc, #804] */
    s28 = 0x1.27ea600000000p-3f; /* 0x243b2: vldr s28, [pc, #804] */
    s8 = -0x1.6b9cb60000000p-1f; /* 0x243b6: vldr s8, [pc, #804] */
    s25 = -0x1.4a2db60000000p-4f; /* 0x243ba: vldr s25, [pc, #804] */
    s29 = -0x1.1545420000000p-4f; /* 0x243be: vldr s29, [pc, #804] */
    s26 = 0x1.009d4a0000000p+3f; /* 0x243c2: vldr s26, [pc, #804] */
    s30 = 0x1.bf27bc0000000p+0f; /* 0x243c6: vldr s30, [pc, #804] */
    s27 = 0x1.ed4c980000000p+1f; /* 0x243ca: vldr s27, [pc, #804] */
    s31 = -0x1.25ec800000000p-1f; /* 0x243ce: vldr s31, [pc, #804] */
    s23 = (s0 + s10); /* 0x243d2: vadd.f32 s23, s0, s10 */
    s1 = (s0 * s10); /* 0x243d6: vmul.f32 s1, s0, s10 */
    s11 = (s5 / s23); /* 0x243da: vdiv.f32 s11, s5, s23 */
    s2 = s2 + (s1 * s24); /* 0x243de: vmla.f32 s2, s1, s24 */
    s24 = (s1 * s25); /* 0x243e2: vmul.f32 s24, s1, s25 */
    s8 = s8 + (s1 * s28); /* 0x243e6: vmla.f32 s8, s1, s28 */
    s23 = (s1 * s29); /* 0x243ea: vmul.f32 s23, s1, s29 */
    s2 = s2 + (s24 * s1); /* 0x243ee: vmla.f32 s2, s24, s1 */
    s8 = s8 + (s23 * s1); /* 0x243f2: vmla.f32 s8, s23, s1 */
    s0 = (s0 * s11); /* 0x243f6: vmul.f32 s0, s0, s11 */
    s2 = s2 + (s0 * s26); /* 0x243fa: vmla.f32 s2, s0, s26 */
    s11 = (s0 * s27); /* 0x243fe: vmul.f32 s11, s0, s27 */
    s8 = s8 + (s0 * s30); /* 0x24402: vmla.f32 s8, s0, s30 */
    s1 = (s0 * s31); /* 0x24406: vmul.f32 s1, s0, s31 */
    s2 = s2 - (s11 * s0); /* 0x2440a: vmls.f32 s2, s11, s0 */
    goto L24482; /* 0x2440e: b 0x24482 */
L24410: r1 = to_bits(s1); /* 0x24410: vmov r1, s1 */
    flags_sub(r1, 0x41000000, &n, &z, &c, &v); /* 0x24414: cmp.w r1, #0x41000000 */
    if (n != v) { goto L24486; } /* 0x24418: blt 0x24486 */
    s1 = 2.000000e+00f; /* 0x2441a: vmov.f32 s1, #2.000000e+00 */
    s28 = 0x1.d273d60000000p-7f; /* 0x2441e: vldr s28, [pc, #728] */
    s2 = 0x1.305bc00000000p+0f; /* 0x24422: vldr s2, [pc, #728] */
    s30 = 0x1.89f83c0000000p-7f; /* 0x24426: vldr s30, [pc, #728] */
    s8 = 0x1.0b4a240000000p+0f; /* 0x2442a: vldr s8, [pc, #728] */
    s29 = 0x1.0fbbb40000000p-11f; /* 0x2442e: vldr s29, [pc, #728] */
    s31 = 0x1.106e380000000p-11f; /* 0x24432: vldr s31, [pc, #728] */
    s23 = 0x1.7eab360000000p+0f; /* 0x24436: vldr s23, [pc, #728] */
    s25 = 0x1.80f90a0000000p+0f; /* 0x2443a: vldr s25, [pc, #728] */
    s24 = 0x1.107c840000000p+0f; /* 0x2443e: vldr s24, [pc, #728] */
    s26 = 0x1.1119ce0000000p+0f; /* 0x24442: vldr s26, [pc, #728] */
    s27 = (s0 + s1); /* 0x24446: vadd.f32 s27, s0, s1 */
    s1 = (s0 * s12); /* 0x2444a: vmul.f32 s1, s0, s12 */
    s11 = (s5 / s27); /* 0x2444e: vdiv.f32 s11, s5, s27 */
    s2 = s2 + (s1 * s28); /* 0x24452: vmla.f32 s2, s1, s28 */
    s28 = (s1 * s29); /* 0x24456: vmul.f32 s28, s1, s29 */
    s8 = s8 + (s1 * s30); /* 0x2445a: vmla.f32 s8, s1, s30 */
    s27 = (s1 * s31); /* 0x2445e: vmul.f32 s27, s1, s31 */
    s2 = s2 - (s28 * s1); /* 0x24462: vmls.f32 s2, s28, s1 */
    s8 = s8 - (s27 * s1); /* 0x24466: vmls.f32 s8, s27, s1 */
    s0 = (s0 * s11); /* 0x2446a: vmul.f32 s0, s0, s11 */
    s2 = s2 - (s0 * s23); /* 0x2446e: vmls.f32 s2, s0, s23 */
    s11 = (s0 * s24); /* 0x24472: vmul.f32 s11, s0, s24 */
    s8 = s8 - (s0 * s25); /* 0x24476: vmls.f32 s8, s0, s25 */
    s1 = (s0 * s26); /* 0x2447a: vmul.f32 s1, s0, s26 */
    s2 = s2 + (s11 * s0); /* 0x2447e: vmla.f32 s2, s11, s0 */
L24482: s8 = s8 + (s1 * s0); /* 0x24482: vmla.f32 s8, s1, s0 */
L24486: r1 = sp + (0x38); /* 0x24486: add r1, sp, #0x38 */
    r1 = r1 + (((uint32_t)r0 << 2)); /* 0x24488: add.w r1, r1, r0, lsl #2 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x2448c: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x2448e: cmp r0, #0x4 */
    s0 = (s9 * s8); /* 0x24490: vmul.f32 s0, s9, s8 */
    s0 = s0 + (s3 * s2); /* 0x24494: vmla.f32 s0, s3, s2 */
    *(float *)(r1 + (0)) = s0; /* 0x24498: vstr s0, [r1] */
    if (n != v) { goto L2411e; } /* 0x2449c: blt.w 0x2411e */
    r1 = (uintptr_t)((uint8_t *)state + 284); /* 0x244a0: ldr r1, [pc, #0x27c] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x244a2: movs r2, #0x90 */
    r4 = r1; /* 0x244a4: mov r4, r1 */
    r0 = r4 + (0x10); /* 0x244a6: add.w r0, r4, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x244aa: bl 0x238b2 */
    s0 = *(float *)(sp + (56)); /* 0x244ae: vldr s0, [sp, #56] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 4); /* 0x244b2: ldr r3, [pc, #0x270] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x244b4: movs r0, #0x27 */
    *(float *)(r4 + (12)) = s0; /* 0x244b6: vstr s0, [r4, #12] */
    s0 = *(float *)(sp + (60)); /* 0x244ba: vldr s0, [sp, #60] */
    *(float *)(r4 + (8)) = s0; /* 0x244be: vstr s0, [r4, #8] */
    s0 = *(float *)(sp + (64)); /* 0x244c2: vldr s0, [sp, #64] */
    *(float *)(r4 + (4)) = s0; /* 0x244c6: vstr s0, [r4, #4] */
    s0 = *(float *)(sp + (68)); /* 0x244ca: vldr s0, [sp, #68] */
    *(float *)(r4 + (0)) = s0; /* 0x244ce: vstr s0, [r4] */
    ; /* 0x244d2: nop  */
L244d4: r1 = r3 + (((uint32_t)r0 << 2)); /* 0x244d4: add.w r1, r3, r0, lsl #2 */
    r2 = r4 + (((uint32_t)r0 << 2)); /* 0x244d8: add.w r2, r4, r0, lsl #2 */
    s3 = *(float *)(r1 + (0)); /* 0x244dc: vldr s3, [r1] */
    s1 = *(float *)(r2 + (0)); /* 0x244e0: vldr s1, [r2] */
    s2 = *(float *)(r1 + (-4)); /* 0x244e4: vldr s2, [r1, #-4] */
    s0 = *(float *)(r2 + (-4)); /* 0x244e8: vldr s0, [r2, #-4] */
    s16 = s16 + (s3 * s1); /* 0x244ec: vmla.f32 s16, s3, s1 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x244f0: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x244f2: cmp.w r0, #0xffffffff */
    s16 = s16 + (s2 * s0); /* 0x244f6: vmla.f32 s16, s2, s0 */
    if (!z && n == v) { goto L244d4; } /* 0x244fa: bgt 0x244d4 */
    r0 = (uintptr_t)((uint8_t *)state + 128); /* 0x244fc: ldr r0, [pc, #0x228] */
    s0 = *(float *)(sp + (124)); /* 0x244fe: vldr s0, [sp, #124] */
    r1 = r0 + (0xc); /* 0x24502: add.w r1, r0, #0xc */
    *(float *)(r6 + (12)) = s0; /* 0x24506: vstr s0, [r6, #12] */
    *(float *)(r0 + (0)) = s16; /* 0x2450a: vstr s16, [r0] */
    s1 = *(float *)(r8 + (0)); /* 0x2450e: vldr s1, [r8] */
    s9 = *(float *)(r8 + (4)); /* 0x24512: vldr s9, [r8, #4] */
    s8 = *(float *)(r8 + (8)); /* 0x24516: vldr s8, [r8, #8] */
    s2 = (s16 * s1); /* 0x2451a: vmul.f32 s2, s16, s1 */
    s1 = *(float *)(r0 + (4)); /* 0x2451e: vldr s1, [r0, #4] */
    s7 = *(float *)(r0 + (8)); /* 0x24522: vldr s7, [r0, #8] */
    r2 = r0 + (0x24); /* 0x24526: add.w r2, r0, #0x24 */
    s2 = s2 + (s1 * s9); /* 0x2452a: vmla.f32 s2, s1, s9 */
    s5 = *(float *)(r2 + (4)); /* 0x2452e: vldr s5, [r2, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x24532: vldr s3, [r1, #4] */
    s0 = *(float *)(r2 + (8)); /* 0x24536: vldr s0, [r2, #8] */
    s6 = *(float *)(r1 + (8)); /* 0x2453a: vldr s6, [r1, #8] */
    s4 = *(float *)(r2 + (0)); /* 0x2453e: vldr s4, [r2] */
    s2 = s2 + (s7 * s8); /* 0x24542: vmla.f32 s2, s7, s8 */
    s2 = s2 - (s3 * s5); /* 0x24546: vmls.f32 s2, s3, s5 */
    s2 = s2 - (s6 * s0); /* 0x2454a: vmls.f32 s2, s6, s0 */
    s0 = (s2 / s4); /* 0x2454e: vdiv.f32 s0, s2, s4 */
    *(float *)(r1 + (0)) = s0; /* 0x24552: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s1; /* 0x24556: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s16; /* 0x2455a: vstr s16, [r0, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x2455e: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x24562: vstr s0, [r1, #4] */
    s1 = *(float *)(sp + (100)); /* 0x24566: vldr s1, [sp, #100] */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x2456a: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2456e: vmrs APSR_nzcv, fpscr */
    ; /* 0x24572: it eq */
    if (z) { *(float *)(sp + (12)) = s0; } /* 0x24574: vstreq s0, [sp, #12] */
    if (z) { goto L24664; } /* 0x24578: beq 0x24664 */
    r0 = to_bits(s1); /* 0x2457a: vmov r0, s1 */
    flags_sub(r0, 0x3f800000, &n, &z, &c, &v); /* 0x2457e: cmp.w r0, #0x3f800000 */
    if (z) { goto L24590; } /* 0x24582: beq 0x24590 */
    r0 = to_bits(s1); /* 0x24584: vmov r0, s1 */
    flags_sub(r0, 0x40000000, &n, &z, &c, &v); /* 0x24588: cmp.w r0, #0x40000000 */
    if (z) { goto L245f2; } /* 0x2458c: beq 0x245f2 */
    goto L24794; /* 0x2458e: b 0x24794 */
L24590: r0 = (uintptr_t)((uint8_t *)state + 176); /* 0x24590: ldr r0, [pc, #0x198] */
    r3 = (uintptr_t)((uint8_t *)state + 104); /* 0x24592: ldr r3, [pc, #0x19c] */
    r2 = r0 + (0x18); /* 0x24594: add.w r2, r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x24598: vstr s0, [r0] */
    s1 = *(float *)(r2 + (0)); /* 0x2459c: vldr s1, [r2] */
    s9 = *(float *)(r2 + (4)); /* 0x245a0: vldr s9, [r2, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x245a4: vldr s3, [r0, #4] */
    s1 = (s0 * s1); /* 0x245a8: vmul.f32 s1, s0, s1 */
    s8 = *(float *)(r2 + (8)); /* 0x245ac: vldr s8, [r2, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x245b0: vldr s7, [r0, #8] */
    r1 = r0 + (0xc); /* 0x245b4: add.w r1, r0, #0xc */
    s1 = s1 + (s3 * s9); /* 0x245b8: vmla.f32 s1, s3, s9 */
    s4 = *(float *)(r3 + (0)); /* 0x245bc: vldr s4, [r3] */
    s2 = *(float *)(r1 + (4)); /* 0x245c0: vldr s2, [r1, #4] */
    s5 = *(float *)(r3 + (4)); /* 0x245c4: vldr s5, [r3, #4] */
    s6 = *(float *)(r1 + (8)); /* 0x245c8: vldr s6, [r1, #8] */
    s1 = s1 + (s7 * s8); /* 0x245cc: vmla.f32 s1, s7, s8 */
    s1 = s1 - (s2 * s4); /* 0x245d0: vmls.f32 s1, s2, s4 */
    s1 = s1 - (s6 * s5); /* 0x245d4: vmls.f32 s1, s6, s5 */
    *(float *)(r1 + (0)) = s1; /* 0x245d8: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x245dc: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x245e0: vstr s0, [r0, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x245e4: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x245e8: vstr s1, [r1, #4] */
    *(float *)(sp + (12)) = s1; /* 0x245ec: vstr s1, [sp, #12] */
    goto L24794; /* 0x245f0: b 0x24794 */
L245f2: r1 = (uintptr_t)((uint8_t *)state + 212); /* 0x245f2: ldr r1, [pc, #0x140] */
    r2 = (uintptr_t)((uint8_t *)state + 112); /* 0x245f4: ldr r2, [pc, #0x140] */
    r3 = r1 + (0x18); /* 0x245f6: add.w r3, r1, #0x18 */
    *(float *)(r1 + (0)) = s0; /* 0x245fa: vstr s0, [r1] */
    s1 = *(float *)(r3 + (0)); /* 0x245fe: vldr s1, [r3] */
    s9 = *(float *)(r3 + (4)); /* 0x24602: vldr s9, [r3, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x24606: vldr s2, [r1, #4] */
    s1 = (s0 * s1); /* 0x2460a: vmul.f32 s1, s0, s1 */
    s8 = *(float *)(r3 + (8)); /* 0x2460e: vldr s8, [r3, #8] */
    s7 = *(float *)(r1 + (8)); /* 0x24612: vldr s7, [r1, #8] */
    r0 = r1 + (0xc); /* 0x24616: add.w r0, r1, #0xc */
    r3 = (uintptr_t)((uint8_t *)state + 120); /* 0x2461a: ldr r3, [pc, #0x120] */
    s1 = s1 + (s2 * s9); /* 0x2461c: vmla.f32 s1, s2, s9 */
    s5 = *(float *)(r2 + (0)); /* 0x24620: vldr s5, [r2] */
    s3 = *(float *)(r0 + (4)); /* 0x24624: vldr s3, [r0, #4] */
    s6 = *(float *)(r2 + (4)); /* 0x24628: vldr s6, [r2, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x2462c: vldr s4, [r0, #8] */
    s1 = s1 + (s7 * s8); /* 0x24630: vmla.f32 s1, s7, s8 */
    s1 = s1 - (s3 * s5); /* 0x24634: vmls.f32 s1, s3, s5 */
    s1 = s1 - (s4 * s6); /* 0x24638: vmls.f32 s1, s4, s6 */
    *(float *)(r0 + (0)) = s1; /* 0x2463c: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s2; /* 0x24640: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x24644: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x24648: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x2464c: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x24650: adds r0, #0x18 */
    r1 = r0 + (0x18); /* 0x24652: add.w r1, r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x24656: vstr s1, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x2465a: vldr s0, [r1] */
    r2 = r0 + (0xc); /* 0x2465e: add.w r2, r0, #0xc */
    goto L24740; /* 0x24662: b 0x24740 */
L24664: goto L24794; /* 0x24664: b 0x24794 */
L24740: s0 = (s1 * s0); /* 0x24740: vmul.f32 s0, s1, s0 */
    s9 = *(float *)(r1 + (4)); /* 0x24744: vldr s9, [r1, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x24748: vldr s2, [r0, #4] */
    s8 = *(float *)(r1 + (8)); /* 0x2474c: vldr s8, [r1, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x24750: vldr s7, [r0, #8] */
    s0 = s0 + (s2 * s9); /* 0x24754: vmla.f32 s0, s2, s9 */
    s5 = *(float *)(r3 + (0)); /* 0x24758: vldr s5, [r3] */
    s3 = *(float *)(r2 + (4)); /* 0x2475c: vldr s3, [r2, #4] */
    s6 = *(float *)(r3 + (4)); /* 0x24760: vldr s6, [r3, #4] */
    s4 = *(float *)(r2 + (8)); /* 0x24764: vldr s4, [r2, #8] */
    s0 = s0 + (s7 * s8); /* 0x24768: vmla.f32 s0, s7, s8 */
    s0 = s0 - (s3 * s5); /* 0x2476c: vmls.f32 s0, s3, s5 */
    s0 = s0 - (s4 * s6); /* 0x24770: vmls.f32 s0, s4, s6 */
    *(float *)(r2 + (0)) = s0; /* 0x24774: vstr s0, [r2] */
    *(float *)(r0 + (8)) = s2; /* 0x24778: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x2477c: vstr s1, [r0, #4] */
    s1 = 0x1.99999a0000000p-1f; /* 0x24780: vldr s1, [pc, #92] */
    *(float *)(r2 + (8)) = s3; /* 0x24784: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x24788: vstr s0, [r2, #4] */
    s0 = (s0 * s1); /* 0x2478c: vmul.f32 s0, s0, s1 */
    *(float *)(sp + (12)) = s0; /* 0x24790: vstr s0, [sp, #12] */
L24794: s0 = *(float *)(sp + (128)); /* 0x24794: vldr s0, [sp, #128] */
    s1 = 4.000000e+00f; /* 0x24798: vmov.f32 s1, #4.000000e+00 */
    s3 = *(float *)(sp + (44)); /* 0x2479c: vldr s3, [sp, #44] */
    s1 = (s0 * s1); /* 0x247a0: vmul.f32 s1, s0, s1 */
    s0 = *(float *)(sp + (112)); /* 0x247a4: vldr s0, [sp, #112] */
    s2 = 0x1.99999a0000000p-1f; /* 0x247a8: vldr s2, [pc, #52] */
    s0 = (s1 * s0); /* 0x247ac: vmul.f32 s0, s1, s0 */
    s1 = *(float *)(sp + (12)); /* 0x247b0: vldr s1, [sp, #12] */
    s0 = s0 + (s1 * s3); /* 0x247b4: vmla.f32 s0, s1, s3 */
    s1 = (s0 * s2); /* 0x247b8: vmul.f32 s1, s0, s2 */
    s0 = *(float *)(sp + (104)); /* 0x247bc: vldr s0, [sp, #104] */
    s0 = (s1 * s0); /* 0x247c0: vmul.f32 s0, s1, s0 */
    *(float *)(r7 + (0)) = s0; /* 0x247c4: vstr s0, [r7] */
    *(float *)(r7 + (4)) = s0; /* 0x247c8: vstr s0, [r7, #4] */
L247cc: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x247cc: adds r5, r5, #0x2 */
    flags_sub(r5, r9, &n, &z, &c, &v); /* 0x247ce: cmp r5, r9 */
    if (n != v) { goto L23f00; } /* 0x247d0: blt.w 0x23f00 */
    ; /* 0x247d6: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x247da: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
