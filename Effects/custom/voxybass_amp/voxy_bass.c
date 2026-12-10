/* C transcription of VoxyBass. Stock AMP SHA-256: 3f23ea75f28df70372ebe38897e60edad461adc87ec5a36f28fbc6bff84302bc */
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
    0x1.f0deac0000000p+115f, 0x1.e6c2840000000p+103f, 0x0.0p+0f, 0x1.47ae140000000p-7f,
    0x1.47ae140000000p-7f, 0x1.0624de0000000p-10f, 0x1.6872b00000000p-10f, 0x1.ca7d680000000p-10f,
    0x1.16659e0000000p-9f, 0x1.476af80000000p-9f, 0x1.7891e20000000p-9f, 0x1.a9973e0000000p-9f,
    0x1.dabe280000000p-9f, 0x1.05e1c20000000p-8f, 0x1.1e75360000000p-8f, 0x1.36f7e40000000p-8f,
    0x1.4f8b580000000p-8f, 0x1.680e060000000p-8f, 0x1.80a17c0000000p-8f, 0x1.9924280000000p-8f,
    0x1.b1b79e0000000p-8f, 0x1.ca3a4c0000000p-8f, 0x1.e2cdc00000000p-8f, 0x1.fb506e0000000p-8f,
    0x1.09f1f20000000p-7f, 0x1.1633480000000p-7f, 0x1.227d020000000p-7f, 0x1.2ebe5a0000000p-7f,
    0x1.3b08140000000p-7f, 0x1.47496a0000000p-7f, 0x1.5393260000000p-7f, 0x1.5fd47c0000000p-7f,
    0x1.6c1e360000000p-7f, 0x1.785f8e0000000p-7f, 0x1.84a9480000000p-7f, 0x1.90ea9e0000000p-7f,
    0x1.9d34580000000p-7f, 0x1.a97e140000000p-7f, 0x1.b5bf6a0000000p-7f, 0x1.c209240000000p-7f,
    0x1.ce52de0000000p-7f, 0x1.da94360000000p-7f, 0x1.e6ddf00000000p-7f, 0x1.f327aa0000000p-7f,
    0x1.ff71640000000p-7f, 0x1.05d95e0000000p-6f, 0x1.0bfe3c0000000p-6f, 0x1.1223180000000p-6f,
    0x1.1847f60000000p-6f, 0x1.1e71040000000p-6f, 0x1.2495e20000000p-6f, 0x1.2ababe0000000p-6f,
    0x1.30e3ce0000000p-6f, 0x1.3708aa0000000p-6f, 0x1.3d31ba0000000p-6f, 0x1.435ac80000000p-6f,
    0x1.4983d80000000p-6f, 0x1.4face60000000p-6f, 0x1.55d5f60000000p-6f, 0x1.5c03360000000p-6f,
    0x1.622c460000000p-6f, 0x1.6859860000000p-6f, 0x1.6e8af80000000p-6f, 0x1.74b8380000000p-6f,
    0x1.7ae9ac0000000p-6f, 0x1.811b1e0000000p-6f, 0x1.8750c20000000p-6f, 0x1.8d86660000000p-6f,
    0x1.93c03c0000000p-6f, 0x1.99fa120000000p-6f, 0x1.a033e80000000p-6f, 0x1.a671f00000000p-6f,
    0x1.acb4280000000p-6f, 0x1.b2f6620000000p-6f, 0x1.b93cce0000000p-6f, 0x1.bf876a0000000p-6f,
    0x1.c5d2060000000p-6f, 0x1.cc20d60000000p-6f, 0x1.d278080000000p-6f, 0x1.d8cf3a0000000p-6f,
    0x1.df2a9e0000000p-6f, 0x1.e58e640000000p-6f, 0x1.ebf22c0000000p-6f, 0x1.f25e560000000p-6f,
    0x1.f8ceb40000000p-6f, 0x1.ff47740000000p-6f, 0x1.02e2320000000p-5f, 0x1.0622c40000000p-5f,
    0x1.0969a00000000p-5f, 0x1.0cb2960000000p-5f, 0x1.0fffbc0000000p-5f, 0x1.1351160000000p-5f,
    0x1.16a6a00000000p-5f, 0x1.1a02760000000p-5f, 0x1.1d627c0000000p-5f, 0x1.20c6b40000000p-5f,
    0x1.2431380000000p-5f, 0x1.27a2060000000p-5f, 0x1.2b191e0000000p-5f, 0x1.2e96800000000p-5f,
    0x1.321a2e0000000p-5f, 0x1.35a6400000000p-5f, 0x1.39389c0000000p-5f, 0x1.3cd5740000000p-5f,
    0x1.4078960000000p-5f, 0x1.44241c0000000p-5f, 0x1.47da1e0000000p-5f, 0x1.4b9a9e0000000p-5f,
    0x1.4f65980000000p-5f, 0x1.5338f80000000p-5f, 0x1.571b040000000p-5f, 0x1.5b05740000000p-5f,
    0x1.5efe940000000p-5f, 0x1.6304460000000p-5f, 0x1.6716900000000p-5f, 0x1.6b39a00000000p-5f,
    0x1.6f69440000000p-5f, 0x1.73a7980000000p-5f, 0x1.77f8ca0000000p-5f, 0x1.7c58ac0000000p-5f,
    0x1.80cb6c0000000p-5f, 0x1.85510e0000000p-5f, 0x1.89e98e0000000p-5f, 0x1.8e97080000000p-5f,
    0x1.9357600000000p-5f, 0x1.982eca0000000p-5f, 0x1.9d1d480000000p-5f, 0x1.a222d60000000p-5f,
    0x1.a7418e0000000p-5f, 0x1.ac79700000000p-5f, 0x1.b1cc960000000p-5f, 0x1.b73b000000000p-5f,
    0x1.bcc6c60000000p-5f, 0x1.c26fe80000000p-5f, 0x1.c8387e0000000p-5f, 0x1.ce208a0000000p-5f,
    0x1.d42c3c0000000p-5f, 0x1.da597e0000000p-5f, 0x1.e0ac7e0000000p-5f, 0x1.e723240000000p-5f,
    0x1.edc1a40000000p-5f, 0x1.f48a160000000p-5f, 0x1.fb7a600000000p-5f, 0x1.014c660000000p-4f,
    0x1.04f0960000000p-4f, 0x1.08ace20000000p-4f, 0x1.0c814e0000000p-4f, 0x1.106ee40000000p-4f,
    0x1.1476b00000000p-4f, 0x1.1899c00000000p-4f, 0x1.1cd8120000000p-4f, 0x1.2132b60000000p-4f,
    0x1.25abc00000000p-4f, 0x1.2a43360000000p-4f, 0x1.2efa1e0000000p-4f, 0x1.33d2960000000p-4f,
    0x1.38cc9a0000000p-4f, 0x1.3de93a0000000p-4f, 0x1.432a8c0000000p-4f, 0x1.48919e0000000p-4f,
    0x1.4e1f7e0000000p-4f, 0x1.53d5340000000p-4f, 0x1.59b3d00000000p-4f, 0x1.5fbc5e0000000p-4f,
    0x1.65f2020000000p-4f, 0x1.6c53b00000000p-4f, 0x1.72e48e0000000p-4f, 0x1.79a5a80000000p-4f,
    0x1.8099180000000p-4f, 0x1.87bdd00000000p-4f, 0x1.8f190e0000000p-4f, 0x1.96a9c60000000p-4f,
    0x1.9e72100000000p-4f, 0x1.a674080000000p-4f, 0x1.aeb1c40000000p-4f, 0x1.b72c520000000p-4f,
    0x1.bfe5ca0000000p-4f, 0x1.c8df380000000p-4f, 0x1.d21bc20000000p-4f, 0x1.db9d800000000p-4f,
    0x1.e564740000000p-4f, 0x1.ef74ce0000000p-4f, 0x1.f9cf9a0000000p-4f, 0x1.023b7a0000000p-3f,
    0x1.07b6780000000p-3f, 0x1.0d5a5c0000000p-3f, 0x1.1327aa0000000p-3f, 0x1.191ff80000000p-3f,
    0x1.1f43c80000000p-3f, 0x1.2595360000000p-3f, 0x1.2c14c60000000p-3f, 0x1.32c40e0000000p-3f,
    0x1.39a49c0000000p-3f, 0x1.40b6fa0000000p-3f, 0x1.47fd400000000p-3f, 0x1.4f77f20000000p-3f,
    0x1.5729b20000000p-3f, 0x1.5f13060000000p-3f, 0x1.67357e0000000p-3f, 0x1.6f92b00000000p-3f,
    0x1.782c2c0000000p-3f, 0x1.8103860000000p-3f, 0x1.8a1a500000000p-3f, 0x1.93721e0000000p-3f,
    0x1.9d0c800000000p-3f, 0x1.a6eb0c0000000p-3f, 0x1.b10f520000000p-3f, 0x1.bb7bf20000000p-3f,
    0x1.c631f80000000p-3f, 0x1.d132f80000000p-3f, 0x1.dc81900000000p-3f, 0x1.e81f540000000p-3f,
    0x1.f40dd40000000p-3f, 0x1.0027960000000p-2f, 0x1.0672fc0000000p-2f, 0x1.0ce9a20000000p-2f,
    0x1.138d1e0000000p-2f, 0x1.1a5df20000000p-2f, 0x1.215db40000000p-2f, 0x1.288ce80000000p-2f,
    0x1.2fed200000000p-2f, 0x1.377f6c0000000p-2f, 0x1.3f44d40000000p-2f, 0x1.473eac0000000p-2f,
    0x1.4f6e400000000p-2f, 0x1.57d45a0000000p-2f, 0x1.60728e0000000p-2f, 0x1.694a2c0000000p-2f,
    0x1.725c820000000p-2f, 0x1.7baa9c0000000p-2f, 0x1.8535ca0000000p-2f, 0x1.8effe20000000p-2f,
    0x1.9909f20000000p-2f, 0x1.a355480000000p-2f, 0x1.ade3b80000000p-2f, 0x1.b8b6520000000p-2f,
    0x1.c3cea60000000p-2f, 0x1.cf2e480000000p-2f, 0x1.dad70e0000000p-2f, 0x1.e6ca040000000p-2f,
    0x1.f309420000000p-2f, 0x1.ff95d40000000p-2f, 0x1.0638ec0000000p-1f, 0x1.0ccf6c0000000p-1f,
    0x1.138f360000000p-1f, 0x1.1a79360000000p-1f, 0x1.218e540000000p-1f, 0x1.28cf5c0000000p-1f,
    0x1.303d580000000p-1f, 0x1.37d9120000000p-1f, 0x1.3fa3980000000p-1f, 0x1.479dd40000000p-1f,
    0x1.4fc8b00000000p-1f, 0x1.58255c0000000p-1f, 0x1.60b47c0000000p-1f, 0x1.6977640000000p-1f,
    0x1.726f1e0000000p-1f, 0x1.e666660000000p-1f, 0x1.e666660000000p-1f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x30158: push.w {r4, r5, r6, r7, r8, r9} */
    r8 = *(uint16_t *)(r0 + (0)); /* 0x3015c: ldrh.w r8, [r0] */
    r2 = 0x0; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x30160: movs r2, #0x0 */
    r7 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x30162: ldr r7, [pc, #0xcc] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x30164: ldr r4, [pc, #0xcc] */
    r8 = r7 + (((uint32_t)r8 << 2)); /* 0x30166: add.w r8, r7, r8, lsl #2 */
    r9 = (uintptr_t)((const uint8_t *)knob_curve + 1036); /* 0x3016a: ldr.w r9, [pc, #0xf8] */
    s10 = 0x1.cccccc0000000p-1f; /* 0x3016e: vldr s10, [pc, #200] */
    s8 = *(float *)(r8 + (0)); /* 0x30172: vldr s8, [r8] */
    r1 = (uintptr_t)((uint8_t *)state + 40); /* 0x30176: ldr r1, [pc, #0xc4] */
    r5 = r4 + (0x18); /* 0x30178: add.w r5, r4, #0x18 */
    *(float *)(r4 + (4)) = s8; /* 0x3017c: vstr s8, [r4, #4] */
    r8 = *(uint16_t *)(r0 + (0x2)); /* 0x30180: ldrh.w r8, [r0, #0x2] */
    r3 = r1; /* 0x30184: mov r3, r1 */
    s2 = 0x1.7650720000000p-1f; /* 0x30186: vldr s2, [pc, #184] */
    s3 = -0x1.558fa60000000p+0f; /* 0x3018a: vldr s3, [pc, #184] */
    r8 = r9 + (((uint32_t)r8 << 2)); /* 0x3018e: add.w r8, r9, r8, lsl #2 */
    s0 = 0x1.3512b00000000p-1f; /* 0x30192: vldr s0, [pc, #180] */
    s8 = *(float *)(r8 + (0)); /* 0x30196: vldr s8, [r8] */
    s1 = -0x1.d4b4800000000p+0f; /* 0x3019a: vldr s1, [pc, #176] */
    s4 = 0x1.a9d69a0000000p-1f; /* 0x3019e: vldr s4, [pc, #176] */
    s8 = (s8 * s10); /* 0x301a2: vmul.f32 s8, s8, s10 */
    s5 = 0x1.558fa60000000p+0f; /* 0x301a6: vldr s5, [pc, #172] */
    r12 = r1 + (0x24); /* 0x301aa: add.w r12, r1, #0x24 */
    *(float *)(r4 + (12)) = s8; /* 0x301ae: vstr s8, [r4, #12] */
    r0 = *(uint16_t *)(r0 + (0x4)); /* 0x301b2: ldrh r0, [r0, #0x4] */
    r6 = r4 + (0x20); /* 0x301b4: add.w r6, r4, #0x20 */
    s6 = 0x1.2129020000000p-2f; /* 0x301b8: vldr s6, [pc, #156] */
    s7 = 0x1.076e1e0000000p-5f; /* 0x301bc: vldr s7, [pc, #156] */
    r0 = r7 + (((uint32_t)r0 << 2)); /* 0x301c0: add.w r0, r7, r0, lsl #2 */
    s9 = 0x1.99b6480000000p-3f; /* 0x301c4: vldr s9, [pc, #152] */
    s8 = *(float *)(r0 + (0)); /* 0x301c8: vldr s8, [r0] */
    *(float *)(r4 + (20)) = s8; /* 0x301cc: vstr s8, [r4, #20] */
    *(AliasWord *)(r1 + (0xc)) = r2; /* 0x301d0: str r2, [r1, #0xc] */
    *(AliasWord *)(r1 + (0x10)) = r2; /* 0x301d2: str r2, [r1, #0x10] */
    *(AliasWord *)(r1 + (0x14)) = r2; /* 0x301d4: str r2, [r1, #0x14] */
    *(AliasWord *)(r1 + (0x18)) = r2; /* 0x301d6: str r2, [r1, #0x18] */
    *(AliasWord *)(r1 + (0x1c)) = r2; /* 0x301d8: str r2, [r1, #0x1c] */
    *(AliasWord *)(r1 + (0x20)) = r2; /* 0x301da: str r2, [r1, #0x20] */
    *(AliasWord *)(r1 + (0x30)) = r2; /* 0x301dc: str r2, [r1, #0x30] */
    *(AliasWord *)(r1 + (0x34)) = r2; /* 0x301de: str r2, [r1, #0x34] */
    *(AliasWord *)(r1 + (0x38)) = r2; /* 0x301e0: str r2, [r1, #0x38] */
    *(AliasWord *)(r1 + (0x3c)) = r2; /* 0x301e2: str r2, [r1, #0x3c] */
    *(AliasWord *)(r1 + (0x40)) = r2; /* 0x301e4: str r2, [r1, #0x40] */
    *(AliasWord *)(r1 + (0x44)) = r2; /* 0x301e6: str r2, [r1, #0x44] */
    *(AliasWord *)(r1 + (0x68)) = r2; /* 0x301e8: str r2, [r1, #0x68] */
    *(AliasWord *)(r1 + (0x6c)) = r2; /* 0x301ea: str r2, [r1, #0x6c] */
    *(AliasWord *)(r1 + (0x70)) = r2; /* 0x301ec: str r2, [r1, #0x70] */
    *(AliasWord *)(r1 + (0x74)) = r2; /* 0x301ee: str r2, [r1, #0x74] */
    *(AliasWord *)(r1 + (0x78)) = r2; /* 0x301f0: str r2, [r1, #0x78] */
    *(AliasWord *)(r1 + (0x7c)) = r2; /* 0x301f2: str r2, [r1, #0x7c] */
    *(AliasWord *)(r1 + (0x80)) = r2; /* 0x301f4: str.w r2, [r1, #0x80] */
    *(AliasWord *)(r1 + (0x84)) = r2; /* 0x301f8: str.w r2, [r1, #0x84] */
    *(float *)(r3 + (0)) = s2; /* 0x301fc: vstr s2, [r3] */
    *(float *)(r3 + (4)) = s3; /* 0x30200: vstr s3, [r3, #4] */
    *(float *)(r3 + (8)) = s0; /* 0x30204: vstr s0, [r3, #8] */
    *(float *)(r5 + (0)) = s1; /* 0x30208: vstr s1, [r5] */
    *(float *)(r5 + (4)) = s4; /* 0x3020c: vstr s4, [r5, #4] */
    *(float *)(r12 + (0)) = s5; /* 0x30210: vstr s5, [r12] */
    *(float *)(r12 + (4)) = s6; /* 0x30214: vstr s6, [r12, #4] */
    s8 = 0x1.fb76980000000p-6f; /* 0x30218: vldr s8, [pc, #76] */
    *(float *)(r12 + (8)) = s7; /* 0x3021c: vstr s7, [r12, #8] */
    *(float *)(r6 + (0)) = s9; /* 0x30220: vstr s9, [r6] */
    *(float *)(r6 + (4)) = s8; /* 0x30224: vstr s8, [r6, #4] */
    ; /* 0x30228: pop.w {r4, r5, r6, r7, r8, r9} */
    goto L30740; /* 0x3022c: b.w 0x30740 */
L30740: ; /* 0x30740: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x30744: ldr r2, [pc, #0x144] */
    s7 = 0x1.0f2b6c0000000p-10f; /* 0x30746: vldr s7, [pc, #328] */
    s2 = 0x1.6b07b60000000p-2f; /* 0x3074a: vldr s2, [pc, #328] */
    s1 = 0x1.4e1a6a0000000p-4f; /* 0x3074e: vldr s1, [pc, #328] */
    s8 = 0x1.0dc68a0000000p-10f; /* 0x30752: vldr s8, [pc, #328] */
    s6 = 0x1.fb732e0000000p-1f; /* 0x30756: vldr s6, [pc, #328] */
    s15 = 0x1.3073360000000p-2f; /* 0x3075a: vldr s15, [pc, #328] */
    s13 = 0x1.80434e0000000p+1f; /* 0x3075e: vldr s13, [pc, #328] */
    s16 = 0x1.8086400000000p+1f; /* 0x30762: vldr s16, [pc, #328] */
    s18 = 0x1.0085e40000000p+0f; /* 0x30766: vldr s18, [pc, #328] */
    s9 = 0x1.7c96600000000p+1f; /* 0x3076a: vldr s9, [pc, #328] */
    s11 = 0x1.1c363a0000000p-3f; /* 0x3076e: vldr s11, [pc, #328] */
    s10 = 0x1.5acd2a0000000p+0f; /* 0x30772: vldr s10, [pc, #328] */
    s22 = -0x1.c6bcfa0000000p+1f; /* 0x30776: vldr s22, [pc, #328] */
    s25 = 0x1.85de620000000p+1f; /* 0x3077a: vldr s25, [pc, #328] */
    s28 = -0x1.b21fe20000000p-1f; /* 0x3077e: vldr s28, [pc, #328] */
    s12 = 0x1.1c570c0000000p-3f; /* 0x30782: vldr s12, [pc, #328] */
    s14 = 0x1.6b12100000000p-2f; /* 0x30786: vldr s14, [pc, #328] */
    s17 = 0x1.3062c60000000p-2f; /* 0x3078a: vldr s17, [pc, #328] */
    s19 = 0x1.4df1020000000p-4f; /* 0x3078e: vldr s19, [pc, #328] */
    s20 = 0x1.5d93920000000p+0f; /* 0x30792: vldr s20, [pc, #328] */
    s23 = 0x1.cab9e40000000p+1f; /* 0x30796: vldr s23, [pc, #328] */
    s26 = 0x1.898e2a0000000p+1f; /* 0x3079a: vldr s26, [pc, #328] */
    s29 = 0x1.b678d40000000p-1f; /* 0x3079e: vldr s29, [pc, #328] */
    s31 = 0x1.1c4b3e0000000p-13f; /* 0x307a2: vldr s31, [pc, #328] */
    s21 = 0x1.7032280000000p-10f; /* 0x307a6: vldr s21, [pc, #328] */
    s24 = 0x1.ceb2240000000p-11f; /* 0x307aa: vldr s24, [pc, #328] */
    s27 = 0x1.6f905c0000000p-10f; /* 0x307ae: vldr s27, [pc, #328] */
    s30 = 0x1.cff5ce0000000p-11f; /* 0x307b2: vldr s30, [pc, #328] */
    s0 = *(float *)(r2 + (12)); /* 0x307b6: vldr s0, [r2, #12] */
    r0 = (uintptr_t)((uint8_t *)state + 112); /* 0x307ba: ldr r0, [pc, #0x144] */
    s5 = (s0 * s1); /* 0x307bc: vmul.f32 s5, s0, s1 */
    s1 = (s0 * s0); /* 0x307c0: vmul.f32 s1, s0, s0 */
    s4 = (s0 * s2); /* 0x307c4: vmul.f32 s4, s0, s2 */
    s2 = *(float *)(r2 + (20)); /* 0x307c8: vldr s2, [r2, #20] */
    r1 = r0 + (0x10); /* 0x307cc: add.w r1, r0, #0x10 */
    s10 = (s1 * s10); /* 0x307d0: vmul.f32 s10, s1, s10 */
    s4 = s4 + (s2 * s8); /* 0x307d4: vmla.f32 s4, s2, s8 */
    s5 = s5 - (s2 * s8); /* 0x307d8: vmls.f32 s5, s2, s8 */
    s3 = (s0 * s2); /* 0x307dc: vmul.f32 s3, s0, s2 */
    s10 = s10 - (s0 * s20); /* 0x307e0: vmls.f32 s10, s0, s20 */
    s20 = (s1 * s22); /* 0x307e4: vmul.f32 s20, s1, s22 */
    s4 = s4 + (s3 * s13); /* 0x307e8: vmla.f32 s4, s3, s13 */
    s5 = s5 + (s3 * s18); /* 0x307ec: vmla.f32 s5, s3, s18 */
    s20 = s20 + (s0 * s23); /* 0x307f0: vmla.f32 s20, s0, s23 */
    s10 = (s10 - s21); /* 0x307f4: vsub.f32 s10, s10, s21 */
    s21 = (s20 + s24); /* 0x307f8: vadd.f32 s21, s20, s24 */
    s20 = (s2 * s7); /* 0x307fc: vmul.f32 s20, s2, s7 */
    s20 = s20 - (s0 * s15); /* 0x30800: vmls.f32 s20, s0, s15 */
    s15 = (s1 * s2); /* 0x30804: vmul.f32 s15, s1, s2 */
    s8 = (s15 * s6); /* 0x30808: vmul.f32 s8, s15, s6 */
    s20 = s20 - (s3 * s16); /* 0x3080c: vmls.f32 s20, s3, s16 */
    s4 = s4 - (s15 * s9); /* 0x30810: vmls.f32 s4, s15, s9 */
    s5 = s5 - (s15 * s6); /* 0x30814: vmls.f32 s5, s15, s6 */
    s8 = s8 - (s2 * s7); /* 0x30818: vmls.f32 s8, s2, s7 */
    s2 = (s1 * s25); /* 0x3081c: vmul.f32 s2, s1, s25 */
    s16 = (s1 * s28); /* 0x30820: vmul.f32 s16, s1, s28 */
    s20 = s20 + (s15 * s9); /* 0x30824: vmla.f32 s20, s15, s9 */
    s4 = s4 - (s1 * s14); /* 0x30828: vmls.f32 s4, s1, s14 */
    s2 = s2 - (s0 * s26); /* 0x3082c: vmls.f32 s2, s0, s26 */
    s3 = (s8 - s3); /* 0x30830: vsub.f32 s3, s8, s3 */
    s16 = s16 + (s0 * s29); /* 0x30834: vmla.f32 s16, s0, s29 */
    s5 = s5 - (s1 * s19); /* 0x30838: vmls.f32 s5, s1, s19 */
    s20 = s20 + (s1 * s17); /* 0x3083c: vmla.f32 s20, s1, s17 */
    s3 = s3 - (s0 * s11); /* 0x30840: vmls.f32 s3, s0, s11 */
    s7 = 0x1.760c900000000p-14f; /* 0x30844: vldr s7, [pc, #188] */
    s2 = (s2 + s27); /* 0x30848: vadd.f32 s2, s2, s27 */
    s6 = (s16 - s30); /* 0x3084c: vsub.f32 s6, s16, s30 */
    s0 = (s20 + s31); /* 0x30850: vadd.f32 s0, s20, s31 */
    s3 = s3 + (s1 * s12); /* 0x30854: vmla.f32 s3, s1, s12 */
    s1 = (s3 - s31); /* 0x30858: vsub.f32 s1, s3, s31 */
    s3 = (s4 + s7); /* 0x3085c: vadd.f32 s3, s4, s7 */
    s4 = (s5 - s7); /* 0x30860: vsub.f32 s4, s5, s7 */
    *(float *)(r0 + (0)) = s1; /* 0x30864: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x30868: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x3086c: vstr s0, [r0, #8] */
    *(float *)(r0 + (12)) = s4; /* 0x30870: vstr s4, [r0, #12] */
    *(float *)(r1 + (0)) = s10; /* 0x30874: vstr s10, [r1] */
    *(float *)(r1 + (4)) = s21; /* 0x30878: vstr s21, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x3087c: vstr s2, [r1, #8] */
    *(float *)(r1 + (12)) = s6; /* 0x30880: vstr s6, [r1, #12] */
    ; /* 0x30884: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x30888: bx lr */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    float scratch[9];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x3026c: push.w {r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    ; /* 0x30270: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r12 = *(uint16_t *)(r2 + (0)); /* 0x30276: ldrh.w r12, [r2] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x3027a: ldr r3, [pc, #0x3f8] */
    r11 = (uintptr_t)((uint8_t *)state + 0); /* 0x3027c: ldr.w r11, [pc, #0x3f8] */
    s0 = 0x1.cccccc0000000p-1f; /* 0x30280: vldr s0, [pc, #1016] */
    r4 = r3 + (((uint32_t)r12 << 2)); /* 0x30284: add.w r4, r3, r12, lsl #2 */
    r10 = (uintptr_t)on;
    r5 = (uintptr_t)((const uint8_t *)knob_curve + 1036); /* 0x3028c: ldr r5, [pc, #0x3f0] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); /* 0x3028e: cmp r1, #0x0 */
    s5 = *(float *)(r4 + (0)); /* 0x30290: vldr s5, [r4] */
    r12 = 0x0; /* 0x30294: mov.w r12, #0x0 */
    *(float *)(r11 + (0)) = s5; /* 0x30298: vstr s5, [r11] */
    r4 = *(uint16_t *)(r2 + (0x2)); /* 0x3029c: ldrh r4, [r2, #0x2] */
    r4 = r5 + (((uint32_t)r4 << 2)); /* 0x3029e: add.w r4, r5, r4, lsl #2 */
    s1 = *(float *)(r4 + (0)); /* 0x302a2: vldr s1, [r4] */
    s4 = (s1 * s0); /* 0x302a6: vmul.f32 s4, s1, s0 */
    *(float *)(r11 + (8)) = s4; /* 0x302aa: vstr s4, [r11, #8] */
    r2 = *(uint16_t *)(r2 + (0x4)); /* 0x302ae: ldrh r2, [r2, #0x4] */
    r2 = r3 + (((uint32_t)r2 << 2)); /* 0x302b0: add.w r2, r3, r2, lsl #2 */
    s3 = *(float *)(r2 + (0)); /* 0x302b4: vldr s3, [r2] */
    *(float *)(r11 + (16)) = s3; /* 0x302b8: vstr s3, [r11, #16] */
    ; /* 0x302bc: ittt le */
    ; /* 0x302c0: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x302c4: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    r5 = (uintptr_t)((uint8_t *)state + 40); /* 0x302c8: ldr r5, [pc, #0x3b8] */
    r3 = (uintptr_t)((uint8_t *)state + 24); /* 0x302ca: ldr r3, [pc, #0x3bc] */
    r4 = r5 + (0x24); /* 0x302cc: add.w r4, r5, #0x24 */
    r2 = r3 + (0x8); /* 0x302d0: add.w r2, r3, #0x8 */
    s30 = 0x1.fb732e0000000p-1f; /* 0x302d4: vldr s30, [pc, #948] */
    s31 = 0x1.7c96600000000p+1f; /* 0x302d8: vldr s31, [pc, #948] */
    s15 = 0x1.6b12100000000p-2f; /* 0x302dc: vldr s15, [pc, #948] */
    s16 = 0x1.3062c60000000p-2f; /* 0x302e0: vldr s16, [pc, #948] */
    s0 = *(float *)(r5 + (0)); /* 0x302e4: vldr s0, [r5] */
    *(float *)(sp + (32)) = s0; /* 0x302e8: vstr s0, [sp, #32] */
    s0 = *(float *)(r5 + (4)); /* 0x302ec: vldr s0, [r5, #4] */
    *(float *)(sp + (28)) = s0; /* 0x302f0: vstr s0, [sp, #28] */
    s0 = *(float *)(r5 + (8)); /* 0x302f4: vldr s0, [r5, #8] */
    *(float *)(sp + (24)) = s0; /* 0x302f8: vstr s0, [sp, #24] */
    s0 = *(float *)(r3 + (0)); /* 0x302fc: vldr s0, [r3] */
    *(float *)(sp + (20)) = s0; /* 0x30300: vstr s0, [sp, #20] */
    s0 = *(float *)(r3 + (4)); /* 0x30304: vldr s0, [r3, #4] */
    *(float *)(sp + (16)) = s0; /* 0x30308: vstr s0, [sp, #16] */
    s0 = *(float *)(r4 + (0)); /* 0x3030c: vldr s0, [r4] */
    *(float *)(sp + (12)) = s0; /* 0x30310: vstr s0, [sp, #12] */
    s0 = *(float *)(r4 + (4)); /* 0x30314: vldr s0, [r4, #4] */
    *(float *)(sp + (8)) = s0; /* 0x30318: vstr s0, [sp, #8] */
    s0 = *(float *)(r4 + (8)); /* 0x3031c: vldr s0, [r4, #8] */
    *(float *)(sp + (4)) = s0; /* 0x30320: vstr s0, [sp, #4] */
    s0 = *(float *)(r2 + (0)); /* 0x30324: vldr s0, [r2] */
    *(float *)(sp + (0)) = s0; /* 0x30328: vstr s0, [sp] */
    s29 = *(float *)(r2 + (4)); /* 0x3032c: vldr s29, [r2, #4] */
    s0 = *(float *)(r11 + (12)); /* 0x30330: vldr s0, [r11, #12] */
    s1 = *(float *)(r11 + (20)); /* 0x30334: vldr s1, [r11, #20] */
    s2 = *(float *)(r11 + (4)); /* 0x30338: vldr s2, [r11, #4] */
L3033c: fn = (s2 < s5); fz = (s2 == s5); fv = (s2 != s2 || s5 != s5); fc = !fn; /* 0x3033c: vcmp.f32 s2, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30340: vmrs APSR_nzcv, fpscr */
    if (z) { goto L30372; } /* 0x30344: beq 0x30372 */
    fn = (s5 < s2); fz = (s5 == s2); fv = (s5 != s5 || s2 != s2); fc = !fn; /* 0x30346: vcmpe.f32 s5, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3034a: vmrs APSR_nzcv, fpscr */
    s6 = 0x1.a36e2e0000000p-14f; /* 0x3034e: vldr s6, [pc, #844] */
    if (z || n != v) { goto L30364; } /* 0x30352: ble 0x30364 */
    s2 = (s2 + s6); /* 0x30354: vadd.f32 s2, s2, s6 */
    fn = (s2 < s5); fz = (s2 == s5); fv = (s2 != s2 || s5 != s5); fc = !fn; /* 0x30358: vcmpe.f32 s2, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3035c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30376; } /* 0x30360: ble 0x30376 */
    goto L30372; /* 0x30362: b 0x30372 */
L30364: s2 = (s2 - s6); /* 0x30364: vsub.f32 s2, s2, s6 */
    fn = (s2 < s5); fz = (s2 == s5); fv = (s2 != s2 || s5 != s5); fc = !fn; /* 0x30368: vcmpe.f32 s2, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3036c: vmrs APSR_nzcv, fpscr */
    if (c) { goto L30376; } /* 0x30370: bhs 0x30376 */
L30372: s2 = s5; /* 0x30372: vmov.f32 s2, s5 */
L30376: fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x30376: vcmp.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3037a: vmrs APSR_nzcv, fpscr */
    if (z) { goto L303ac; } /* 0x3037e: beq 0x303ac */
    fn = (s4 < s0); fz = (s4 == s0); fv = (s4 != s4 || s0 != s0); fc = !fn; /* 0x30380: vcmpe.f32 s4, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30384: vmrs APSR_nzcv, fpscr */
    s6 = 0x1.a36e2e0000000p-14f; /* 0x30388: vldr s6, [pc, #784] */
    if (z || n != v) { goto L3039e; } /* 0x3038c: ble 0x3039e */
    s0 = (s0 + s6); /* 0x3038e: vadd.f32 s0, s0, s6 */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x30392: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30396: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L303b0; } /* 0x3039a: ble 0x303b0 */
    goto L303ac; /* 0x3039c: b 0x303ac */
L3039e: s0 = (s0 - s6); /* 0x3039e: vsub.f32 s0, s0, s6 */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x303a2: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x303a6: vmrs APSR_nzcv, fpscr */
    if (c) { goto L303b0; } /* 0x303aa: bhs 0x303b0 */
L303ac: s0 = s4; /* 0x303ac: vmov.f32 s0, s4 */
L303b0: fn = (s1 < s3); fz = (s1 == s3); fv = (s1 != s1 || s3 != s3); fc = !fn; /* 0x303b0: vcmp.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x303b4: vmrs APSR_nzcv, fpscr */
    if (z) { goto L303e6; } /* 0x303b8: beq 0x303e6 */
    fn = (s3 < s1); fz = (s3 == s1); fv = (s3 != s3 || s1 != s1); fc = !fn; /* 0x303ba: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x303be: vmrs APSR_nzcv, fpscr */
    s6 = 0x1.a36e2e0000000p-14f; /* 0x303c2: vldr s6, [pc, #728] */
    if (z || n != v) { goto L303d8; } /* 0x303c6: ble 0x303d8 */
    s1 = (s1 + s6); /* 0x303c8: vadd.f32 s1, s1, s6 */
    fn = (s1 < s3); fz = (s1 == s3); fv = (s1 != s1 || s3 != s3); fc = !fn; /* 0x303cc: vcmpe.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x303d0: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L303ea; } /* 0x303d4: ble 0x303ea */
    goto L303e6; /* 0x303d6: b 0x303e6 */
L303d8: s1 = (s1 - s6); /* 0x303d8: vsub.f32 s1, s1, s6 */
    fn = (s1 < s3); fz = (s1 == s3); fv = (s1 != s1 || s3 != s3); fc = !fn; /* 0x303dc: vcmpe.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x303e0: vmrs APSR_nzcv, fpscr */
    if (c) { goto L303ea; } /* 0x303e4: bhs 0x303ea */
L303e6: s1 = s3; /* 0x303e6: vmov.f32 s1, s3 */
L303ea: r2 = *(uint8_t *)(r10 + (0)); /* 0x303ea: ldrb.w r2, [r10] */
    flags_sub(r2, 0x0, &n, &z, &c, &v); /* 0x303ee: cmp r2, #0x0 */
    if (z) { goto L30720; } /* 0x303f0: beq.w 0x30720 */
    fn = (s1 < s3); fz = (s1 == s3); fv = (s1 != s1 || s3 != s3); fc = !fn; /* 0x303f4: vcmp.f32 s1, s3 */
    lr = r0 + (((uint32_t)r12 << 2)); /* 0x303f8: add.w lr, r0, r12, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x303fc: vmrs APSR_nzcv, fpscr */
    s7 = *(float *)(lr + (0)); /* 0x30400: vldr s7, [lr] */
    ; /* 0x30404: itt eq */
    if (z) { fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; } /* 0x30406: vcmpeq.f32 s0, s4 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x3040a: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L3050c; } /* 0x3040e: beq 0x3050c */
    s13 = 0x1.0f2b6c0000000p-10f; /* 0x30410: vldr s13, [pc, #652] */
    s6 = 0x1.6b07b60000000p-2f; /* 0x30414: vldr s6, [pc, #652] */
    s11 = 0x1.0dc68a0000000p-10f; /* 0x30418: vldr s11, [pc, #652] */
    s9 = 0x1.4e1a6a0000000p-4f; /* 0x3041c: vldr s9, [pc, #652] */
    s12 = 0x1.3073360000000p-2f; /* 0x30420: vldr s12, [pc, #652] */
    s8 = (s0 * s6); /* 0x30424: vmul.f32 s8, s0, s6 */
    s10 = (s0 * s9); /* 0x30428: vmul.f32 s10, s0, s9 */
    s9 = (s1 * s13); /* 0x3042c: vmul.f32 s9, s1, s13 */
    s6 = (s0 * s0); /* 0x30430: vmul.f32 s6, s0, s0 */
    s8 = s8 + (s1 * s11); /* 0x30434: vmla.f32 s8, s1, s11 */
    s10 = s10 - (s1 * s11); /* 0x30438: vmls.f32 s10, s1, s11 */
    s9 = s9 - (s0 * s12); /* 0x3043c: vmls.f32 s9, s0, s12 */
    s23 = (s6 * s1); /* 0x30440: vmul.f32 s23, s6, s1 */
    s18 = 0x1.80434e0000000p+1f; /* 0x30444: vldr s18, [pc, #620] */
    s14 = 0x1.8086400000000p+1f; /* 0x30448: vldr s14, [pc, #620] */
    s17 = 0x1.0085e40000000p+0f; /* 0x3044c: vldr s17, [pc, #620] */
    s11 = (s0 * s1); /* 0x30450: vmul.f32 s11, s0, s1 */
    s12 = (s23 * s30); /* 0x30454: vmul.f32 s12, s23, s30 */
    s8 = s8 + (s11 * s18); /* 0x30458: vmla.f32 s8, s11, s18 */
    s10 = s10 + (s11 * s17); /* 0x3045c: vmla.f32 s10, s11, s17 */
    s9 = s9 - (s11 * s14); /* 0x30460: vmls.f32 s9, s11, s14 */
    s12 = s12 - (s1 * s13); /* 0x30464: vmls.f32 s12, s1, s13 */
    s25 = 0x1.1c363a0000000p-3f; /* 0x30468: vldr s25, [pc, #596] */
    s17 = 0x1.5acd2a0000000p+0f; /* 0x3046c: vldr s17, [pc, #596] */
    s18 = -0x1.c6bcfa0000000p+1f; /* 0x30470: vldr s18, [pc, #596] */
    s19 = 0x1.85de620000000p+1f; /* 0x30474: vldr s19, [pc, #596] */
    s20 = -0x1.b21fe20000000p-1f; /* 0x30478: vldr s20, [pc, #596] */
    s13 = (s12 - s11); /* 0x3047c: vsub.f32 s13, s12, s11 */
    s14 = 0x1.1c570c0000000p-3f; /* 0x30480: vldr s14, [pc, #592] */
    s11 = 0x1.1c4b3e0000000p-13f; /* 0x30484: vldr s11, [pc, #592] */
    s12 = 0x1.760c900000000p-14f; /* 0x30488: vldr s12, [pc, #592] */
    s21 = 0x1.4df1020000000p-4f; /* 0x3048c: vldr s21, [pc, #592] */
    s22 = 0x1.5d93920000000p+0f; /* 0x30490: vldr s22, [pc, #592] */
    s24 = 0x1.cab9e40000000p+1f; /* 0x30494: vldr s24, [pc, #592] */
    s26 = 0x1.898e2a0000000p+1f; /* 0x30498: vldr s26, [pc, #592] */
    s28 = 0x1.b678d40000000p-1f; /* 0x3049c: vldr s28, [pc, #592] */
    s8 = s8 - (s23 * s31); /* 0x304a0: vmls.f32 s8, s23, s31 */
    s10 = s10 - (s23 * s30); /* 0x304a4: vmls.f32 s10, s23, s30 */
    s9 = s9 + (s23 * s31); /* 0x304a8: vmla.f32 s9, s23, s31 */
    s13 = s13 - (s0 * s25); /* 0x304ac: vmls.f32 s13, s0, s25 */
    s17 = (s6 * s17); /* 0x304b0: vmul.f32 s17, s6, s17 */
    s18 = (s6 * s18); /* 0x304b4: vmul.f32 s18, s6, s18 */
    s19 = (s6 * s19); /* 0x304b8: vmul.f32 s19, s6, s19 */
    s20 = (s6 * s20); /* 0x304bc: vmul.f32 s20, s6, s20 */
    s23 = 0x1.7032280000000p-10f; /* 0x304c0: vldr s23, [pc, #560] */
    s25 = 0x1.ceb2240000000p-11f; /* 0x304c4: vldr s25, [pc, #560] */
    s27 = 0x1.6f905c0000000p-10f; /* 0x304c8: vldr s27, [pc, #560] */
    s17 = s17 - (s0 * s22); /* 0x304cc: vmls.f32 s17, s0, s22 */
    s22 = 0x1.cff5ce0000000p-11f; /* 0x304d0: vldr s22, [pc, #556] */
    s18 = s18 + (s0 * s24); /* 0x304d4: vmla.f32 s18, s0, s24 */
    s19 = s19 - (s0 * s26); /* 0x304d8: vmls.f32 s19, s0, s26 */
    s20 = s20 + (s0 * s28); /* 0x304dc: vmla.f32 s20, s0, s28 */
    s8 = s8 - (s6 * s15); /* 0x304e0: vmls.f32 s8, s6, s15 */
    s13 = s13 + (s6 * s14); /* 0x304e4: vmla.f32 s13, s6, s14 */
    r2 = (uintptr_t)((uint8_t *)state + 112); /* 0x304e8: ldr r2, [pc, #0x218] */
    s10 = s10 - (s6 * s21); /* 0x304ea: vmls.f32 s10, s6, s21 */
    s9 = s9 + (s6 * s16); /* 0x304ee: vmla.f32 s9, s6, s16 */
    s6 = (s17 - s23); /* 0x304f2: vsub.f32 s6, s17, s23 */
    s14 = (s18 + s25); /* 0x304f6: vadd.f32 s14, s18, s25 */
    s17 = (s19 + s27); /* 0x304fa: vadd.f32 s17, s19, s27 */
    s18 = (s20 - s22); /* 0x304fe: vsub.f32 s18, s20, s22 */
    s8 = (s8 + s12); /* 0x30502: vadd.f32 s8, s8, s12 */
    r3 = r2 + (0x10); /* 0x30506: add.w r3, r2, #0x10 */
    goto L3050e; /* 0x3050a: b 0x3050e */
L3050c: goto L3053a; /* 0x3050c: b 0x3053a */
L3050e: s9 = (s9 + s11); /* 0x3050e: vadd.f32 s9, s9, s11 */
    s11 = (s13 - s11); /* 0x30512: vsub.f32 s11, s13, s11 */
    s10 = (s10 - s12); /* 0x30516: vsub.f32 s10, s10, s12 */
    *(float *)(r2 + (0)) = s11; /* 0x3051a: vstr s11, [r2] */
    *(float *)(r2 + (4)) = s8; /* 0x3051e: vstr s8, [r2, #4] */
    *(float *)(r2 + (8)) = s9; /* 0x30522: vstr s9, [r2, #8] */
    *(float *)(r2 + (12)) = s10; /* 0x30526: vstr s10, [r2, #12] */
    *(float *)(r3 + (0)) = s6; /* 0x3052a: vstr s6, [r3] */
    *(float *)(r3 + (4)) = s14; /* 0x3052e: vstr s14, [r3, #4] */
    *(float *)(r3 + (8)) = s17; /* 0x30532: vstr s17, [r3, #8] */
    *(float *)(r3 + (12)) = s18; /* 0x30536: vstr s18, [r3, #12] */
L3053a: r4 = (uintptr_t)((uint8_t *)state + 52); /* 0x3053a: ldr r4, [pc, #0x1cc] */
    r2 = r4 + (0x5c); /* 0x3053c: add.w r2, r4, #0x5c */
    r5 = r4 + (0xc); /* 0x30540: add.w r5, r4, #0xc */
    r6 = r4 + (0x24); /* 0x30544: add.w r6, r4, #0x24 */
    r7 = r4 + (0x30); /* 0x30548: add.w r7, r4, #0x30 */
    r8 = r2 - (0x20); /* 0x3054c: sub.w r8, r2, #0x20 */
    r3 = r2 + (0x10); /* 0x30550: add.w r3, r2, #0x10 */
    r9 = r2 - (0x10); /* 0x30554: sub.w r9, r2, #0x10 */
    s8 = 0x1.9000000000000p+5f; /* 0x30558: vldr s8, [pc, #432] */
    *(float *)(r4 + (0)) = s7; /* 0x3055c: vstr s7, [r4] */
    s6 = *(float *)(sp + (32)); /* 0x30560: vldr s6, [sp, #32] */
    s10 = *(float *)(r4 + (4)); /* 0x30564: vldr s10, [r4, #4] */
    s11 = *(float *)(sp + (28)); /* 0x30568: vldr s11, [sp, #28] */
    s6 = (s7 * s6); /* 0x3056c: vmul.f32 s6, s7, s6 */
    s13 = *(float *)(r4 + (8)); /* 0x30570: vldr s13, [r4, #8] */
    s9 = *(float *)(r5 + (4)); /* 0x30574: vldr s9, [r5, #4] */
    s12 = *(float *)(r5 + (8)); /* 0x30578: vldr s12, [r5, #8] */
    s6 = s6 + (s10 * s11); /* 0x3057c: vmla.f32 s6, s10, s11 */
    s11 = *(float *)(sp + (24)); /* 0x30580: vldr s11, [sp, #24] */
    s6 = s6 + (s13 * s11); /* 0x30584: vmla.f32 s6, s13, s11 */
    s11 = *(float *)(sp + (20)); /* 0x30588: vldr s11, [sp, #20] */
    s6 = s6 - (s9 * s11); /* 0x3058c: vmls.f32 s6, s9, s11 */
    s11 = *(float *)(sp + (16)); /* 0x30590: vldr s11, [sp, #16] */
    s6 = s6 - (s12 * s11); /* 0x30594: vmls.f32 s6, s12, s11 */
    *(float *)(r5 + (0)) = s6; /* 0x30598: vstr s6, [r5] */
    *(float *)(r4 + (8)) = s10; /* 0x3059c: vstr s10, [r4, #8] */
    *(float *)(r4 + (4)) = s7; /* 0x305a0: vstr s7, [r4, #4] */
    *(float *)(r5 + (8)) = s9; /* 0x305a4: vstr s9, [r5, #8] */
    *(float *)(r5 + (4)) = s6; /* 0x305a8: vstr s6, [r5, #4] */
    *(float *)(r6 + (0)) = s6; /* 0x305ac: vstr s6, [r6] */
    s7 = *(float *)(sp + (12)); /* 0x305b0: vldr s7, [sp, #12] */
    s11 = *(float *)(r6 + (4)); /* 0x305b4: vldr s11, [r6, #4] */
    s9 = *(float *)(sp + (8)); /* 0x305b8: vldr s9, [sp, #8] */
    s7 = (s6 * s7); /* 0x305bc: vmul.f32 s7, s6, s7 */
    s13 = *(float *)(r6 + (8)); /* 0x305c0: vldr s13, [r6, #8] */
    s10 = *(float *)(r7 + (4)); /* 0x305c4: vldr s10, [r7, #4] */
    s12 = *(float *)(r7 + (8)); /* 0x305c8: vldr s12, [r7, #8] */
    s7 = s7 + (s11 * s9); /* 0x305cc: vmla.f32 s7, s11, s9 */
    s9 = *(float *)(sp + (4)); /* 0x305d0: vldr s9, [sp, #4] */
    s7 = s7 + (s13 * s9); /* 0x305d4: vmla.f32 s7, s13, s9 */
    s9 = *(float *)(sp + (0)); /* 0x305d8: vldr s9, [sp] */
    s7 = s7 - (s10 * s9); /* 0x305dc: vmls.f32 s7, s10, s9 */
    s7 = s7 - (s12 * s29); /* 0x305e0: vmls.f32 s7, s12, s29 */
    *(float *)(r7 + (0)) = s7; /* 0x305e4: vstr s7, [r7] */
    *(float *)(r6 + (8)) = s11; /* 0x305e8: vstr s11, [r6, #8] */
    *(float *)(r6 + (4)) = s6; /* 0x305ec: vstr s6, [r6, #4] */
    *(float *)(r7 + (8)) = s10; /* 0x305f0: vstr s10, [r7, #8] */
    *(float *)(r7 + (4)) = s7; /* 0x305f4: vstr s7, [r7, #4] */
    *(float *)(r2 + (0)) = s7; /* 0x305f8: vstr s7, [r2] */
    s6 = *(float *)(r8 + (0)); /* 0x305fc: vldr s6, [r8] */
    s23 = *(float *)(r8 + (4)); /* 0x30600: vldr s23, [r8, #4] */
    s13 = *(float *)(r2 + (4)); /* 0x30604: vldr s13, [r2, #4] */
    s6 = (s7 * s6); /* 0x30608: vmul.f32 s6, s7, s6 */
    s22 = *(float *)(r8 + (8)); /* 0x3060c: vldr s22, [r8, #8] */
    s12 = *(float *)(r2 + (8)); /* 0x30610: vldr s12, [r2, #8] */
    s21 = *(float *)(r8 + (12)); /* 0x30614: vldr s21, [r8, #12] */
    s6 = s6 + (s13 * s23); /* 0x30618: vmla.f32 s6, s13, s23 */
    s20 = *(float *)(r2 + (12)); /* 0x3061c: vldr s20, [r2, #12] */
    s19 = *(float *)(r9 + (4)); /* 0x30620: vldr s19, [r9, #4] */
    s11 = *(float *)(r3 + (4)); /* 0x30624: vldr s11, [r3, #4] */
    s18 = *(float *)(r9 + (8)); /* 0x30628: vldr s18, [r9, #8] */
    s10 = *(float *)(r3 + (8)); /* 0x3062c: vldr s10, [r3, #8] */
    s6 = s6 + (s12 * s22); /* 0x30630: vmla.f32 s6, s12, s22 */
    s9 = *(float *)(r3 + (12)); /* 0x30634: vldr s9, [r3, #12] */
    s17 = *(float *)(r9 + (12)); /* 0x30638: vldr s17, [r9, #12] */
    s14 = *(float *)(r9 + (0)); /* 0x3063c: vldr s14, [r9] */
    s6 = s6 + (s20 * s21); /* 0x30640: vmla.f32 s6, s20, s21 */
    s6 = s6 - (s11 * s19); /* 0x30644: vmls.f32 s6, s11, s19 */
    s6 = s6 - (s10 * s18); /* 0x30648: vmls.f32 s6, s10, s18 */
    s6 = s6 - (s9 * s17); /* 0x3064c: vmls.f32 s6, s9, s17 */
    s9 = (s6 / s14); /* 0x30650: vdiv.f32 s9, s6, s14 */
    *(float *)(r3 + (0)) = s9; /* 0x30654: vstr s9, [r3] */
    s6 = (s9 * s2); /* 0x30658: vmul.f32 s6, s9, s2 */
    *(float *)(r2 + (12)) = s12; /* 0x3065c: vstr s12, [r2, #12] */
    *(float *)(r2 + (8)) = s13; /* 0x30660: vstr s13, [r2, #8] */
    *(float *)(r2 + (4)) = s7; /* 0x30664: vstr s7, [r2, #4] */
    *(float *)(r3 + (12)) = s10; /* 0x30668: vstr s10, [r3, #12] */
    *(float *)(r3 + (8)) = s11; /* 0x3066c: vstr s11, [r3, #8] */
    goto L30710; /* 0x30670: b 0x30710 */
L30710: s6 = (s6 * s8); /* 0x30710: vmul.f32 s6, s6, s8 */
    *(float *)(r3 + (4)) = s9; /* 0x30714: vstr s9, [r3, #4] */
    *(float *)(lr + (0)) = s6; /* 0x30718: vstr s6, [lr] */
    *(float *)(lr + (4)) = s6; /* 0x3071c: vstr s6, [lr, #4] */
L30720: r12 = r12 + (0x2); /* 0x30720: add.w r12, r12, #0x2 */
    flags_sub(r12, r1, &n, &z, &c, &v); /* 0x30724: cmp r12, r1 */
    if (n != v) { goto L3033c; } /* 0x30726: blt.w 0x3033c */
    *(float *)(r11 + (4)) = s2; /* 0x3072a: vstr s2, [r11, #4] */
    *(float *)(r11 + (12)) = s0; /* 0x3072e: vstr s0, [r11, #12] */
    *(float *)(r11 + (20)) = s1; /* 0x30732: vstr s1, [r11, #20] */
    ; /* 0x30738: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x3073c: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
