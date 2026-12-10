/* C transcription of TeleLine. Stock FX1 SHA-256: 134d8d22305105f348ce22e978bc668a70b9aa65eb52f560e04d0f37fffb734c */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[560];

#include "../stock_lfo.h"
static const float knob_curve[] = {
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
};
static const float shake_curve[] = {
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
static const float bandpass_coefficients[] = {
    0x1.a65c620000000p-2f, -0x1.a59c380000000p-1f, 0x1.a503900000000p-2f, 0x1.bd07a60000000p-2f,
    -0x1.a59c380000000p-1f, 0x1.96c80c0000000p-2f, 0x1.e841760000000p-2f, -0x1.a59c380000000p-1f,
    0x1.63370e0000000p-2f, 0x1.eb72d20000000p-2f, -0x1.a59c380000000p-1f, 0x1.9eaa7a0000000p-2f,
    0x1.054bea0000000p-1f, -0x1.a59c380000000p-1f, 0x1.6360ca0000000p-2f, 0x1.7c67e00000000p-4f,
    0x1.4942260000000p-2f, 0x1.7653a40000000p-1f, 0x1.d3e9200000000p-3f, 0x1.6ab1ba0000000p-3f,
    0x1.e5d1800000000p-7f, 0x1.0000000000000p+0f, -0x1.eef1b20000000p+0f, 0x1.e0ae8c0000000p-1f,
    0x1.0000000000000p+0f, -0x1.f0421a0000000p+0f, 0x1.e9a86a0000000p-1f, 0x1.0000000000000p+0f,
    -0x1.dc56b00000000p+0f, 0x1.d26bec0000000p-1f, 0x1.0000000000000p+0f, -0x1.ca72fc0000000p+0f,
    0x1.da722e0000000p-1f, 0x1.0000000000000p+0f, -0x1.faeb200000000p-1f, 0x1.9bb0600000000p-5f,
    0x1.0000000000000p+0f, -0x1.68b7860000000p+0f, 0x1.12d2860000000p-1f, 0x1.0000000000000p+0f,
    -0x1.5f99900000000p+0f, 0x1.3f3d340000000p-1f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s2 = 0, s3 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23cf8: push {r4, lr} */
    r3 = *(uint16_t *)(r0 + (0)); /* 0x23cfa: ldrh r3, [r0] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23cfc: movs r1, #0x0 */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23cfe: ldr.w r12, [pc, #0xa8] */
    r2 = 0x15f; /* 0x23d02: movw r2, #0x15f */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x23d06: ldr r4, [pc, #0x90] */
    r3 = r12 + (((uint32_t)r3 << 2)); /* 0x23d08: add.w r3, r12, r3, lsl #2 */
    r12 = (uintptr_t)((const uint8_t *)shake_curve + 0); /* 0x23d0c: ldr.w r12, [pc, #0x9c] */
    s3 = 0x1.3333340000000p-2f; /* 0x23d10: vldr s3, [pc, #136] */
    s2 = *(float *)(r3 + (0)); /* 0x23d14: vldr s2, [r3] */
    s1 = 0x1.99999a0000000p-1f; /* 0x23d18: vldr s1, [pc, #132] */
    *(float *)(r4 + (52)) = s2; /* 0x23d1c: vstr s2, [r4, #52] */
    *(float *)(r4 + (36)) = s3; /* 0x23d20: vstr s3, [r4, #36] */
    r0 = *(uint16_t *)(r0 + (0x2)); /* 0x23d24: ldrh r0, [r0, #0x2] */
    r3 = 0x95; z = (r3 == 0); n = ((int32_t)r3 < 0); /* 0x23d26: movs r3, #0x95 */
    s0 = 0x0.0p+0f; /* 0x23d28: vldr s0, [pc, #120] */
    r0 = r12 + (((uint32_t)r0 << 2)); /* 0x23d2c: add.w r0, r12, r0, lsl #2 */
    s2 = *(float *)(r0 + (0)); /* 0x23d30: vldr s2, [r0] */
    r0 = 0xb0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x23d34: movs r0, #0xb0 */
    s1 = (s2 * s1); /* 0x23d36: vmul.f32 s1, s2, s1 */
    *(float *)(r4 + (60)) = s1; /* 0x23d3a: vstr s1, [r4, #60] */
    { const uintptr_t pair = r4 + (16); *(AliasWord *)pair = r2; *(AliasWord *)(pair + 4) = r1; } /* 0x23d3e: strd r2, r1, [r4, #16] */
    *(AliasWord *)(r4 + (0x18)) = r1; /* 0x23d42: str r1, [r4, #0x18] */
    *(AliasWord *)(r4 + (0x1c)) = r1; /* 0x23d44: str r1, [r4, #0x1c] */
    *(float *)(r4 + (40)) = s0; /* 0x23d46: vstr s0, [r4, #40] */
    *(float *)(r4 + (4)) = s0; /* 0x23d4a: vstr s0, [r4, #4] */
    *(uint8_t *)(r4 + (0)) = r1; /* 0x23d4e: strb r1, [r4] */
    *(uint8_t *)(r4 + (0x1)) = r1; /* 0x23d50: strb r1, [r4, #0x1] */
    r1 = (uintptr_t)((uint8_t *)state + 60); /* 0x23d52: ldr r1, [pc, #0x5c] */
    *(AliasWord *)(r4 + (0x20)) = r3; /* 0x23d54: str r3, [r4, #0x20] */
    *(AliasWord *)(r4 + (0x8)) = r0; /* 0x23d56: str r0, [r4, #0x8] */
L23d58: flags_sub(r0, 0x1, &n, &z, &c, &v); r0 = r0 - (0x1); /* 0x23d58: subs r0, r0, #0x1 */
    *(float *)(r1 + (4)) = s0; /* 0x23d5a: vstr s0, [r1, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x23d5e: vstr s0, [r1, #8] */
    r1 = r1 + (0x8); /* 0x23d62: add.w r1, r1, #0x8 */
    if (!z) { goto L23d58; } /* 0x23d66: bne 0x23d58 */
    r1 = (uintptr_t)((uint8_t *)state + 1468); /* 0x23d68: ldr r1, [pc, #0x48] */
    r2 = 0x4b; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x23d6a: movs r2, #0x4b */
    *(AliasWord *)(r4 + (0x8)) = r0; /* 0x23d6c: str r0, [r4, #0x8] */
L23d6e: flags_sub(r2, 0x1, &n, &z, &c, &v); r2 = r2 - (0x1); /* 0x23d6e: subs r2, r2, #0x1 */
    *(float *)(r1 + (4)) = s0; /* 0x23d70: vstr s0, [r1, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x23d74: vstr s0, [r1, #8] */
    r1 = r1 + (0x8); /* 0x23d78: add.w r1, r1, #0x8 */
    if (!z) { goto L23d6e; } /* 0x23d7c: bne 0x23d6e */
    r0 = 0x96; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x23d7e: movs r0, #0x96 */
    *(AliasWord *)(r4 + (0x8)) = r0; /* 0x23d80: str r0, [r4, #0x8] */
    r0 = (uintptr_t)((uint8_t *)state + 2072); /* 0x23d82: ldr r0, [pc, #0x34] */
    r1 = 0x54; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23d84: movs r1, #0x54 */
    memset((void*)r0, 0, r1); /* 0x23d86: bl 0x238b2 */
    r0 = (uintptr_t)((uint8_t *)state + 2156); /* 0x23d8a: ldr r0, [pc, #0x30] */
    r1 = 0x54; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23d8c: movs r1, #0x54 */
    memset((void*)r0, 0, r1); /* 0x23d8e: bl 0x238b2 */
    r0 = 0x1; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x23d92: movs r0, #0x1 */
    *(AliasWord *)(r4 + (0xc)) = r0; /* 0x23d94: str r0, [r4, #0xc] */
    return; /* 0x23d96: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23dc0: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x23dc4: ldr r0, [pc, #0x364] */
    ; /* 0x23dc6: vpush {d8, d9, d10, d11} */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x23dca: ldrh r1, [r2] */
    s2 = 0x1.3333340000000p-2f; /* 0x23dcc: vldr s2, [pc, #864] */
    s0 = 0x1.99999a0000000p-1f; /* 0x23dd0: vldr s0, [pc, #864] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23dd4: ldr r3, [pc, #0x360] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x23dd6: add.w r1, r3, r1, lsl #2 */
    s1 = *(float *)(r1 + (0)); /* 0x23dda: vldr s1, [r1] */
    *(float *)(r0 + (48)) = s1; /* 0x23dde: vstr s1, [r0, #48] */
    *(float *)(r0 + (36)) = s2; /* 0x23de2: vstr s2, [r0, #36] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x23de6: ldrh r1, [r2, #0x2] */
    r2 = (uintptr_t)((const uint8_t *)shake_curve + 0); /* 0x23de8: ldr r2, [pc, #0x350] */
    r1 = r2 + (((uint32_t)r1 << 2)); /* 0x23dea: add.w r1, r2, r1, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x23dee: vldr s2, [r1] */
    s0 = (s2 * s0); /* 0x23df2: vmul.f32 s0, s2, s0 */
    *(float *)(r0 + (56)) = s0; /* 0x23df6: vstr s0, [r0, #56] */
    *(float *)(r0 + (52)) = s1; /* 0x23dfa: vstr s1, [r0, #52] */
    s1 = *(float *)(r0 + (60)); /* 0x23dfe: vldr s1, [r0, #60] */
    s2 = 0x1.0624de0000000p-10f; /* 0x23e02: vldr s2, [pc, #828] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23e06: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e0a: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23e38; } /* 0x23e0e: beq 0x23e38 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23e10: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e14: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23e2a; } /* 0x23e18: ble 0x23e2a */
    s1 = (s1 + s2); /* 0x23e1a: vadd.f32 s1, s1, s2 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23e1e: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e22: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23e3c; } /* 0x23e26: ble 0x23e3c */
    goto L23e38; /* 0x23e28: b 0x23e38 */
L23e2a: s1 = (s1 - s2); /* 0x23e2a: vsub.f32 s1, s1, s2 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23e2e: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e32: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23e3c; } /* 0x23e36: bhs 0x23e3c */
L23e38: s1 = s0; /* 0x23e38: vmov.f32 s1, s0 */
L23e3c: r1 = count;
    r5 = 0x0; /* 0x23e3e: mov.w r5, #0x0 */
    *(float *)(r0 + (60)) = s1; /* 0x23e42: vstr s1, [r0, #60] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); /* 0x23e46: cmp r1, #0x0 */
    ; /* 0x23e48: ittt le */
    ; /* 0x23e4a: vpople {d8, d9, d10, d11} */
    if (z || n != v) { return; } /* 0x23e50: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s20 = 2.000000e+00f; /* 0x23e54: vmov.f32 s20, #2.000000e+00 */
    s21 = 0x1.0000000000000p-31f; /* 0x23e58: vldr s21, [pc, #744] */
    s17 = 0x0.0p+0f; /* 0x23e5c: vldr s17, [pc, #744] */
    s22 = 0x1.99999a0000000p-4f; /* 0x23e60: vldr s22, [pc, #744] */
    r4 = (uintptr_t)((uint8_t *)state + 2072); /* 0x23e64: ldr r4, [pc, #0x2e8] */
    s19 = 0x1.c625280000000p-14f; /* 0x23e66: vldr s19, [pc, #748] */
    s18 = 0x1.5664640000000p-18f; /* 0x23e6a: vldr s18, [pc, #748] */
    s16 = 1.000000e+00f; /* 0x23e6e: vmov.f32 s16, #1.000000e+00 */
    r11 = r0; /* 0x23e72: mov r11, r0 */
L23e74: r0 = (uintptr_t)on;
    r0 = *(uint8_t *)(r0 + (0)); /* 0x23e76: ldrb r0, [r0] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23e78: cmp r0, #0x0 */
    if (z) { goto L24116; } /* 0x23e7a: beq.w 0x24116 */
    s0 = *(float *)(r11 + (36)); /* 0x23e7e: vldr s0, [r11, #36] */
    s9 = s18; /* 0x23e82: vmov.f32 s9, s18 */
    r0 = (uintptr_t)data;
    r9 = ~(uint32_t)(0x2c4); /* 0x23e88: mvn r9, #0x2c4 */
    s9 = s9 + (s0 * s19); /* 0x23e8c: vmla.f32 s9, s0, s19 */
    r1 = (uintptr_t)((uint8_t *)state + 12); /* 0x23e90: ldr r1, [pc, #0x2c8] */
    r6 = r0 + (((uint32_t)r5 << 2)); /* 0x23e92: add.w r6, r0, r5, lsl #2 */
    r2 = 0x0001f31du; /* 0x23e96: ldr r2, [pc, #0x2c8] */
    r8 = 0x41a7; /* 0x23e98: movw r8, #0x41a7 */
    s1 = *(float *)(r6 + (0)); /* 0x23e9c: vldr s1, [r6] */
    *(float *)(r11 + (44)) = s9; /* 0x23ea0: vstr s9, [r11, #44] */
    r0 = *(AliasWord *)(r1 + (0)); /* 0x23ea4: ldr r0, [r1] */
    r12 = r2 ? (uint32_t)r0 / (uint32_t)r2 : 0u; /* 0x23ea6: udiv r12, r0, r2 */
    r3 = r2 ? (uint32_t)r0 / (uint32_t)r2 : 0u; /* 0x23eaa: udiv r3, r0, r2 */
    r0 = (uint32_t)r0 - (uint32_t)r2 * (uint32_t)r12; /* 0x23eae: mls r0, r2, r12, r0 */
    r2 = r3 * (r9); /* 0x23eb2: mul r2, r3, r9 */
    r0 = r0 * (r8); /* 0x23eb6: mul r0, r0, r8 */
    r0 = r0 + (((uint32_t)r2 << 2)); /* 0x23eba: add.w r0, r0, r2, lsl #2 */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23ebe: cmp r0, #0x0 */
    ; /* 0x23ec0: itt le */
    if (z || n != v) { r2 = ~(uint32_t)(0x80000000); } /* 0x23ec2: mvnle r2, #0x80000000 */
    if (z || n != v) { r0 = r0 + (r2); } /* 0x23ec6: addle r0, r2 */
    *(AliasWord *)(r1 + (0)) = r0; /* 0x23ec8: str r0, [r1] */
    r0 = r0 & (~(uint32_t)(0x80000000)); /* 0x23eca: bic r0, r0, #0x80000000 */
    r1 = 0x3f7eb852u; /* 0x23ece: ldr r1, [pc, #0x294] */
    s2 = from_bits(r0); /* 0x23ed0: vmov s2, r0 */
    s0 = s16; /* 0x23ed4: vmov.f32 s0, s16 */
    s2 = (float)(int32_t)to_bits(s2); /* 0x23ed8: vcvt.f32.s32 s2, s2 */
    s2 = (s2 * s20); /* 0x23edc: vmul.f32 s2, s2, s20 */
    s0 = -s0 + (s2 * s21); /* 0x23ee0: vnmls.f32 s0, s2, s21 */
    r0 = to_bits(s0); /* 0x23ee4: vmov r0, s0 */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x23ee8: cmp r0, r1 */
    ; /* 0x23eea: it lt */
    if (n != v) { s0 = s17; } /* 0x23eec: vmovlt.f32 s0, s17 */
    r2 = 0x0; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x23ef0: movs r2, #0x0 */
    r9 = (uintptr_t)((const uint8_t *)bandpass_coefficients + 0); /* 0x23ef2: ldr.w r9, [pc, #0x274] */
    s0 = (s0 * s22); /* 0x23ef6: vmul.f32 s0, s0, s22 */
    s2 = *(float *)(r11 + (52)); /* 0x23efa: vldr s2, [r11, #52] */
    r8 = (uintptr_t)((uint8_t *)state + 2156); /* 0x23efe: ldr.w r8, [pc, #0x26c] */
    r10 = r9 + (0x54); /* 0x23f02: add.w r10, r9, #0x54 */
    s1 = s1 + (s0 * s2); /* 0x23f06: vmla.f32 s1, s0, s2 */
    *(float *)(r4 + (0)) = s1; /* 0x23f0a: vstr s1, [r4] */
    ; /* 0x23f0e: nop  */
L23f10: r12 = r2 + (((uint32_t)r2 << 1)); /* 0x23f10: add.w r12, r2, r2, lsl #1 */
    r3 = r9 + (((uint32_t)r12 << 2)); /* 0x23f14: add.w r3, r9, r12, lsl #2 */
    r1 = r4 + (((uint32_t)r12 << 2)); /* 0x23f18: add.w r1, r4, r12, lsl #2 */
    s1 = *(float *)(r3 + (0)); /* 0x23f1c: vldr s1, [r3] */
    s0 = *(float *)(r1 + (0)); /* 0x23f20: vldr s0, [r1] */
    s6 = *(float *)(r1 + (4)); /* 0x23f24: vldr s6, [r1, #4] */
    s7 = *(float *)(r3 + (4)); /* 0x23f28: vldr s7, [r3, #4] */
    s0 = (s0 * s1); /* 0x23f2c: vmul.f32 s0, s0, s1 */
    s5 = *(float *)(r3 + (8)); /* 0x23f30: vldr s5, [r3, #8] */
    s2 = *(float *)(r1 + (8)); /* 0x23f34: vldr s2, [r1, #8] */
    r0 = r8 + (((uint32_t)r12 << 2)); /* 0x23f38: add.w r0, r8, r12, lsl #2 */
    s0 = s0 + (s6 * s7); /* 0x23f3c: vmla.f32 s0, s6, s7 */
    r3 = r10 + (((uint32_t)r12 << 2)); /* 0x23f40: add.w r3, r10, r12, lsl #2 */
    s4 = *(float *)(r0 + (4)); /* 0x23f44: vldr s4, [r0, #4] */
    s8 = *(float *)(r3 + (4)); /* 0x23f48: vldr s8, [r3, #4] */
    s1 = *(float *)(r0 + (8)); /* 0x23f4c: vldr s1, [r0, #8] */
    s3 = *(float *)(r3 + (8)); /* 0x23f50: vldr s3, [r3, #8] */
    s0 = s0 + (s2 * s5); /* 0x23f54: vmla.f32 s0, s2, s5 */
    s0 = s0 - (s4 * s8); /* 0x23f58: vmls.f32 s0, s4, s8 */
    s0 = s0 - (s1 * s3); /* 0x23f5c: vmls.f32 s0, s1, s3 */
    *(float *)(r0 + (0)) = s0; /* 0x23f60: vstr s0, [r0] */
    s1 = *(float *)(r3 + (0)); /* 0x23f64: vldr s1, [r3] */
    s2 = (s0 / s1); /* 0x23f68: vdiv.f32 s2, s0, s1 */
    *(float *)(r0 + (0)) = s2; /* 0x23f6c: vstr s2, [r0] */
    s0 = *(float *)(r1 + (4)); /* 0x23f70: vldr s0, [r1, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x23f74: vstr s0, [r1, #8] */
    s0 = *(float *)(r1 + (0)); /* 0x23f78: vldr s0, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x23f7c: vstr s0, [r1, #4] */
    s0 = *(float *)(r0 + (4)); /* 0x23f80: vldr s0, [r0, #4] */
    flags_add(r2, 0x1, &n, &z, &c, &v); r1 = r2 + (0x1); /* 0x23f84: adds r1, r2, #0x1 */
    *(float *)(r0 + (8)) = s0; /* 0x23f86: vstr s0, [r0, #8] */
    s0 = *(float *)(r0 + (0)); /* 0x23f8a: vldr s0, [r0] */
    flags_sub(r1, 0x7, &n, &z, &c, &v); /* 0x23f8e: cmp r1, #0x7 */
    *(float *)(r0 + (4)) = s0; /* 0x23f90: vstr s0, [r0, #4] */
    ; /* 0x23f94: it eq */
    if (z) { r1 = 0x0; } /* 0x23f96: moveq r1, #0x0 */
    s0 = *(float *)(r0 + (0)); /* 0x23f98: vldr s0, [r0] */
    r0 = r1 + (((uint32_t)r1 << 1)); /* 0x23f9c: add.w r0, r1, r1, lsl #1 */
    flags_add(r2, 0x1, &n, &z, &c, &v); r2 = r2 + (0x1); /* 0x23fa0: adds r2, r2, #0x1 */
    r0 = r4 + (((uint32_t)r0 << 2)); /* 0x23fa2: add.w r0, r4, r0, lsl #2 */
    flags_sub(r2, 0x7, &n, &z, &c, &v); /* 0x23fa6: cmp r2, #0x7 */
    *(float *)(r0 + (0)) = s0; /* 0x23fa8: vstr s0, [r0] */
    if (n != v) { goto L23f10; } /* 0x23fac: blt 0x23f10 */
    r1 = *(AliasWord *)(r11 + (0x10)); /* 0x23fae: ldr.w r1, [r11, #0x10] */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x23fb2: ldr r0, [pc, #0x1bc] */
    s0 = *(float *)(r8 + (72)); /* 0x23fb4: vldr s0, [r8, #72] */
    r2 = r0 + (((uint32_t)r1 << 2)); /* 0x23fb8: add.w r2, r0, r1, lsl #2 */
    flags_add(r1, 0x1, &n, &z, &c, &v); r1 = r1 + (0x1); /* 0x23fbc: adds r1, r1, #0x1 */
    *(float *)(r2 + (0)) = s0; /* 0x23fbe: vstr s0, [r2] */
    flags_sub(r1, 0x160, &n, &z, &c, &v); /* 0x23fc2: cmp.w r1, #0x160 */
    *(AliasWord *)(r11 + (0x10)) = r1; /* 0x23fc6: str.w r1, [r11, #0x10] */
    ; /* 0x23fca: itt ge */
    if (n == v) { r1 = 0x0; } /* 0x23fcc: movge r1, #0x0 */
    if (n == v) { *(AliasWord *)(r11 + (0x10)) = r1; } /* 0x23fce: strge.w r1, [r11, #0x10] */
    r1 = *(AliasWord *)(r11 + (0x14)); /* 0x23fd2: ldr.w r1, [r11, #0x14] */
    r2 = r0 + (((uint32_t)r1 << 2)); /* 0x23fd6: add.w r2, r0, r1, lsl #2 */
    flags_add(r1, 0x1, &n, &z, &c, &v); r0 = r1 + (0x1); /* 0x23fda: adds r0, r1, #0x1 */
    s23 = *(float *)(r2 + (0)); /* 0x23fdc: vldr s23, [r2] */
    flags_sub(r0, 0x160, &n, &z, &c, &v); /* 0x23fe0: cmp.w r0, #0x160 */
    *(AliasWord *)(r11 + (0x14)) = r0; /* 0x23fe4: str.w r0, [r11, #0x14] */
    ; /* 0x23fe8: itt ge */
    if (n == v) { r0 = 0x0; } /* 0x23fea: movge r0, #0x0 */
    if (n == v) { *(AliasWord *)(r11 + (0x14)) = r0; } /* 0x23fec: strge.w r0, [r11, #0x14] */
    s0 = *(float *)(r11 + (40)); /* 0x23ff0: vldr s0, [r11, #40] */
    s1 = s9; /* 0x23ff4: vmov.f32 s1, s9 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23ff8: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23ffc: vmrs APSR_nzcv, fpscr */
    ; /* 0x24000: itt ne */
    if (!z) { r0 = 0x1; } /* 0x24002: movne r0, #0x1 */
    if (!z) { *(uint8_t *)(r11 + (0)) = r0; } /* 0x24004: strbne.w r0, [r11] */
    if (!z) { goto L24016; } /* 0x24008: bne 0x24016 */
    r0 = *(uint8_t *)(r11 + (0)); /* 0x2400a: ldrb.w r0, [r11] */
    flags_sub(r0, 0x1, &n, &z, &c, &v); /* 0x2400e: cmp r0, #0x1 */
    if (z) { goto L24016; } /* 0x24010: beq 0x24016 */
    if (r0 == 0) goto L24038; /* 0x24012: cbz r0, 0x24038 */
    goto L240b0; /* 0x24014: b 0x240b0 */
L24016: s1 = s9; /* 0x24016: vmov.f32 s1, s9 */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x2401a: movs r0, #0x0 */
    s2 = (s0 / s1); /* 0x2401c: vdiv.f32 s2, s0, s1 */
    s0 = *(float *)(r11 + (4)); /* 0x24020: vldr s0, [r11, #4] */
    s0 = (s2 * s0); /* 0x24024: vmul.f32 s0, s2, s0 */
    *(float *)(r11 + (4)) = s0; /* 0x24028: vstr s0, [r11, #4] */
    s0 = s9; /* 0x2402c: vmov.f32 s0, s9 */
    *(float *)(r11 + (40)) = s0; /* 0x24030: vstr s0, [r11, #40] */
    *(uint8_t *)(r11 + (0)) = r0; /* 0x24034: strb.w r0, [r11] */
L24038: s0 = 0x1.921fb40000000p+2f; /* 0x24038: vldr s0, [pc, #312] */
    s1 = *(float *)(r11 + (4)); /* 0x2403c: vldr s1, [r11, #4] */
    s0 = (s9 * s0); /* 0x24040: vmul.f32 s0, s9, s0 */
    s0 = (s0 * s1); /* 0x24044: vmul.f32 s0, s0, s1 */
    s0 = stock_lfo(s0, false); /* 0x24048: bl 0x239ec */
    r0 = *(AliasWord *)(r11 + (0x20)); /* 0x2404c: ldr.w r0, [r11, #0x20] */
    s1 = *(float *)(r11 + (4)); /* 0x24050: vldr s1, [r11, #4] */
    flags_sub(r0, 0x14, &n, &z, &c, &v); r0 = r0 - (0x14); /* 0x24054: subs r0, #0x14 */
    s3 = from_bits(r0); /* 0x24056: vmov s3, r0 */
    s0 = (s0 + s16); /* 0x2405a: vadd.f32 s0, s0, s16 */
    s4 = *(float *)(r11 + (60)); /* 0x2405e: vldr s4, [r11, #60] */
    s3 = (float)(int32_t)to_bits(s3); /* 0x24062: vcvt.f32.s32 s3, s3 */
    s5 = 5.000000e-01f; /* 0x24066: vmov.f32 s5, #5.000000e-01 */
    s1 = (s1 + s16); /* 0x2406a: vadd.f32 s1, s1, s16 */
    s0 = (s0 * s5); /* 0x2406e: vmul.f32 s0, s0, s5 */
    s4 = (s4 * s3); /* 0x24072: vmul.f32 s4, s4, s3 */
    s2 = 1.000000e+01f; /* 0x24076: vmov.f32 s2, #1.000000e+01 */
    *(float *)(r11 + (4)) = s1; /* 0x2407a: vstr s1, [r11, #4] */
    s5 = *(float *)(r11 + (44)); /* 0x2407e: vldr s5, [r11, #44] */
    s2 = s2 + (s4 * s0); /* 0x24082: vmla.f32 s2, s4, s0 */
    s3 = (s16 / s5); /* 0x24086: vdiv.f32 s3, s16, s5 */
    s0 = from_bits((uint32_t)truncate_signed(s2)); /* 0x2408a: vcvt.s32.f32 s0, s2 */
    r7 = to_bits(s0); /* 0x2408e: vmov r7, s0 */
    s0 = from_bits(r7); /* 0x24092: vmov s0, r7 */
    s0 = (float)(int32_t)to_bits(s0); /* 0x24096: vcvt.f32.s32 s0, s0 */
    s10 = (s2 - s0); /* 0x2409a: vsub.f32 s10, s2, s0 */
    fn = (s3 < s1); fz = (s3 == s1); fv = (s3 != s3 || s1 != s1); fc = !fn; /* 0x2409e: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240a2: vmrs APSR_nzcv, fpscr */
    ; /* 0x240a6: itt lo */
    if (!c) { s0 = (s1 - s3); } /* 0x240a8: vsublo.f32 s0, s1, s3 */
    if (!c) { *(float *)(r11 + (4)) = s0; } /* 0x240ac: vstrlo s0, [r11, #4] */
L240b0: r1 = (uintptr_t)((uint8_t *)state + 1472); /* 0x240b0: ldr r1, [pc, #0xc4] */
    r0 = *(AliasWord *)(r11 + (0x18)); /* 0x240b2: ldr.w r0, [r11, #0x18] */
    r2 = r1 + (((uint32_t)r0 << 2)); /* 0x240b6: add.w r2, r1, r0, lsl #2 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x240ba: adds r0, r0, #0x1 */
    *(float *)(r2 + (0)) = s23; /* 0x240bc: vstr s23, [r2] */
    flags_sub(r0, 0x95, &n, &z, &c, &v); /* 0x240c0: cmp r0, #0x95 */
    *(AliasWord *)(r11 + (0x18)) = r0; /* 0x240c2: str.w r0, [r11, #0x18] */
    ; /* 0x240c6: itt gt */
    if (!z && n == v) { r0 = 0x0; } /* 0x240c8: movgt r0, #0x0 */
    if (!z && n == v) { *(AliasWord *)(r11 + (0x18)) = r0; } /* 0x240ca: strgt.w r0, [r11, #0x18] */
    flags_sub(r0, r7, &n, &z, &c, &v); r0 = r0 - (r7); /* 0x240ce: subs r0, r0, r7 */
    *(AliasWord *)(r11 + (0x1c)) = r0; /* 0x240d0: str.w r0, [r11, #0x1c] */
    ; /* 0x240d4: itt mi */
    if (n) { r0 = r0 + (0x96); } /* 0x240d6: addmi r0, #0x96 */
    if (n) { *(AliasWord *)(r11 + (0x1c)) = r0; } /* 0x240d8: strmi.w r0, [r11, #0x1c] */
    r2 = r1 + (((uint32_t)r0 << 2)); /* 0x240dc: add.w r2, r1, r0, lsl #2 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); r0 = r0 - (0x1); /* 0x240e0: subs r0, r0, #0x1 */
    s1 = *(float *)(r2 + (0)); /* 0x240e2: vldr s1, [r2] */
    *(AliasWord *)(r11 + (0x1c)) = r0; /* 0x240e6: str.w r0, [r11, #0x1c] */
    ; /* 0x240ea: itt mi */
    if (n) { r0 = r0 + (0x96); } /* 0x240ec: addmi r0, #0x96 */
    if (n) { *(AliasWord *)(r11 + (0x1c)) = r0; } /* 0x240ee: strmi.w r0, [r11, #0x1c] */
    s2 = 1.500000e+01f; /* 0x240f2: vmov.f32 s2, #1.500000e+01 */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x240f6: add.w r0, r1, r0, lsl #2 */
    s3 = (s16 - s10); /* 0x240fa: vsub.f32 s3, s16, s10 */
    s0 = *(float *)(r0 + (0)); /* 0x240fe: vldr s0, [r0] */
    s0 = (s0 * s10); /* 0x24102: vmul.f32 s0, s0, s10 */
    s0 = s0 + (s1 * s3); /* 0x24106: vmla.f32 s0, s1, s3 */
    s0 = (s0 * s2); /* 0x2410a: vmul.f32 s0, s0, s2 */
    *(float *)(r6 + (0)) = s0; /* 0x2410e: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x24112: vstr s0, [r6, #4] */
L24116: r0 = count;
    flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x24118: adds r5, r5, #0x2 */
    flags_sub(r5, r0, &n, &z, &c, &v); /* 0x2411a: cmp r5, r0 */
    if (n != v) { goto L23e74; } /* 0x2411c: blt.w 0x23e74 */
    ; /* 0x24120: vpop {d8, d9, d10, d11} */
    return; /* 0x24126: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
