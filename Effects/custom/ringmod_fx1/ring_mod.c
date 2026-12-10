/* C transcription of RingMod. Stock FX1 SHA-256: a4805b32b1ebfc799a61f50b35955443c0879a94ea4604c5364cee4625b587c4 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[64];

#include "../stock_lfo.h"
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
};
static const float tone_curve[] = {
    0x1.99999a0000000p-4f, 0x1.99999a0000000p-4f, 0x1.99999a0000000p-4f, 0x1.a849cc0000000p-4f,
    0x1.b6f8f00000000p-4f, 0x1.c5a9220000000p-4f, 0x1.d459540000000p-4f, 0x1.e308780000000p-4f,
    0x1.f1b8aa0000000p-4f, 0x1.00346e0000000p-3f, 0x1.078c000000000p-3f, 0x1.0ee41a0000000p-3f,
    0x1.163c320000000p-3f, 0x1.1d93c40000000p-3f, 0x1.24ebde0000000p-3f, 0x1.2c43f60000000p-3f,
    0x1.339b880000000p-3f, 0x1.3af3a20000000p-3f, 0x1.424bba0000000p-3f, 0x1.49a34c0000000p-3f,
    0x1.50fb660000000p-3f, 0x1.5852f80000000p-3f, 0x1.5fab100000000p-3f, 0x1.67032a0000000p-3f,
    0x1.6e5abc0000000p-3f, 0x1.75b2d40000000p-3f, 0x1.7d0aee0000000p-3f, 0x1.8462800000000p-3f,
    0x1.8bba980000000p-3f, 0x1.9312b20000000p-3f, 0x1.9a6a440000000p-3f, 0x1.a1c25e0000000p-3f,
    0x1.a91a760000000p-3f, 0x1.b072080000000p-3f, 0x1.b7ca220000000p-3f, 0x1.bf223a0000000p-3f,
    0x1.c679cc0000000p-3f, 0x1.cdd1e60000000p-3f, 0x1.d529fe0000000p-3f, 0x1.dc81900000000p-3f,
    0x1.e3d9aa0000000p-3f, 0x1.eb31c20000000p-3f, 0x1.f289540000000p-3f, 0x1.f9e16e0000000p-3f,
    0x1.009cc40000000p-2f, 0x1.04488c0000000p-2f, 0x1.07f4980000000p-2f, 0x1.0ba0a60000000p-2f,
    0x1.0f4c6e0000000p-2f, 0x1.12f87a0000000p-2f, 0x1.16a4880000000p-2f, 0x1.1a50500000000p-2f,
    0x1.1dfc5c0000000p-2f, 0x1.21a86a0000000p-2f, 0x1.2554320000000p-2f, 0x1.29003e0000000p-2f,
    0x1.2cac080000000p-2f, 0x1.3058140000000p-2f, 0x1.3404200000000p-2f, 0x1.37afea0000000p-2f,
    0x1.3b5bf60000000p-2f, 0x1.3f08040000000p-2f, 0x1.42b3cc0000000p-2f, 0x1.465fd80000000p-2f,
    0x1.4a0be60000000p-2f, 0x1.4db7ae0000000p-2f, 0x1.5163ba0000000p-2f, 0x1.550fc80000000p-2f,
    0x1.58bb900000000p-2f, 0x1.5c679c0000000p-2f, 0x1.6013aa0000000p-2f, 0x1.63bf720000000p-2f,
    0x1.676b7e0000000p-2f, 0x1.6b178c0000000p-2f, 0x1.6ec3540000000p-2f, 0x1.726f600000000p-2f,
    0x1.761b6e0000000p-2f, 0x1.79c7360000000p-2f, 0x1.7d73420000000p-2f, 0x1.811f500000000p-2f,
    0x1.84cb180000000p-2f, 0x1.8877240000000p-2f, 0x1.8c23320000000p-2f, 0x1.8fcefa0000000p-2f,
    0x1.937b080000000p-2f, 0x1.9727140000000p-2f, 0x1.9ad2dc0000000p-2f, 0x1.9e7eea0000000p-2f,
    0x1.a22af60000000p-2f, 0x1.a5d6be0000000p-2f, 0x1.a982cc0000000p-2f, 0x1.ad2ed80000000p-2f,
    0x1.b0daa00000000p-2f, 0x1.b486ae0000000p-2f, 0x1.b832760000000p-2f, 0x1.bbde820000000p-2f,
    0x1.bf8a900000000p-2f, 0x1.c336580000000p-2f, 0x1.c6e2640000000p-2f, 0x1.ca8e720000000p-2f,
    0x1.ce3a3a0000000p-2f, 0x1.d1e6460000000p-2f, 0x1.d592540000000p-2f, 0x1.d93e1c0000000p-2f,
    0x1.dcea280000000p-2f, 0x1.e096360000000p-2f, 0x1.e441fe0000000p-2f, 0x1.e7ee0c0000000p-2f,
    0x1.eb9a180000000p-2f, 0x1.ef45e00000000p-2f, 0x1.f2f1ee0000000p-2f, 0x1.f69dfa0000000p-2f,
    0x1.fa49c20000000p-2f, 0x1.fdf5d00000000p-2f, 0x1.00d0ee0000000p-1f, 0x1.02a6d20000000p-1f,
    0x1.047cd80000000p-1f, 0x1.0652de0000000p-1f, 0x1.0828c40000000p-1f, 0x1.09feca0000000p-1f,
    0x1.0bd4d00000000p-1f, 0x1.0daab40000000p-1f, 0x1.0f80ba0000000p-1f, 0x1.1156c00000000p-1f,
    0x1.132ca60000000p-1f, 0x1.1502ac0000000p-1f, 0x1.16d8b20000000p-1f, 0x1.18ae960000000p-1f,
    0x1.1a849c0000000p-1f, 0x1.1c5a820000000p-1f, 0x1.1e30880000000p-1f, 0x1.20068e0000000p-1f,
    0x1.21dc720000000p-1f, 0x1.23b2780000000p-1f, 0x1.25887e0000000p-1f, 0x1.275e640000000p-1f,
    0x1.29346a0000000p-1f, 0x1.2b0a700000000p-1f, 0x1.2ce0540000000p-1f, 0x1.2eb65a0000000p-1f,
    0x1.308c600000000p-1f, 0x1.3262460000000p-1f, 0x1.34384c0000000p-1f, 0x1.360e520000000p-1f,
    0x1.37e4360000000p-1f, 0x1.39ba3c0000000p-1f, 0x1.3b90420000000p-1f, 0x1.3d66280000000p-1f,
    0x1.3f3c2e0000000p-1f, 0x1.4112340000000p-1f, 0x1.42e8180000000p-1f, 0x1.44be1e0000000p-1f,
    0x1.4694240000000p-1f, 0x1.486a0a0000000p-1f, 0x1.4a40100000000p-1f, 0x1.4c16160000000p-1f,
    0x1.4debfa0000000p-1f, 0x1.4fc2000000000p-1f, 0x1.5198060000000p-1f, 0x1.536dec0000000p-1f,
    0x1.5543f20000000p-1f, 0x1.5719f80000000p-1f, 0x1.58efdc0000000p-1f, 0x1.5ac5e20000000p-1f,
    0x1.5c9bc80000000p-1f, 0x1.5e71ce0000000p-1f, 0x1.6047d40000000p-1f, 0x1.621db80000000p-1f,
    0x1.63f3be0000000p-1f, 0x1.65c9c40000000p-1f, 0x1.679faa0000000p-1f, 0x1.6975b00000000p-1f,
    0x1.6b4bb60000000p-1f, 0x1.6d219a0000000p-1f, 0x1.6ef7a00000000p-1f, 0x1.70cda60000000p-1f,
    0x1.72a38c0000000p-1f, 0x1.7479920000000p-1f, 0x1.764f980000000p-1f, 0x1.78257c0000000p-1f,
    0x1.79fb820000000p-1f, 0x1.7bd1880000000p-1f, 0x1.7da76e0000000p-1f, 0x1.7f7d740000000p-1f,
    0x1.81537a0000000p-1f, 0x1.83295e0000000p-1f, 0x1.84ff640000000p-1f, 0x1.86d56c0000000p-1f,
    0x1.88ab500000000p-1f, 0x1.8a81560000000p-1f, 0x1.8c575c0000000p-1f, 0x1.8e2d400000000p-1f,
    0x1.9003460000000p-1f, 0x1.91d94e0000000p-1f, 0x1.93af320000000p-1f, 0x1.9585380000000p-1f,
    0x1.975b3e0000000p-1f, 0x1.9931220000000p-1f, 0x1.9b07280000000p-1f, 0x1.9cdd300000000p-1f,
    0x1.9eb3140000000p-1f, 0x1.a0891a0000000p-1f, 0x1.a25efe0000000p-1f, 0x1.a435040000000p-1f,
    0x1.a60b0a0000000p-1f, 0x1.a7e0f00000000p-1f, 0x1.a9b6f60000000p-1f, 0x1.ab8cfc0000000p-1f,
    0x1.ad62e00000000p-1f, 0x1.af38e60000000p-1f, 0x1.b10eee0000000p-1f, 0x1.b2e4d20000000p-1f,
    0x1.b4bad80000000p-1f, 0x1.b690de0000000p-1f, 0x1.b866c20000000p-1f, 0x1.ba3cc80000000p-1f,
    0x1.bc12d00000000p-1f, 0x1.bde8b40000000p-1f, 0x1.bfbeba0000000p-1f, 0x1.c194c00000000p-1f,
    0x1.c36aa40000000p-1f, 0x1.c540aa0000000p-1f, 0x1.c716b20000000p-1f, 0x1.c8ec960000000p-1f,
    0x1.cac29c0000000p-1f, 0x1.cc98a20000000p-1f, 0x1.ce6e860000000p-1f, 0x1.d0448c0000000p-1f,
    0x1.d21a940000000p-1f, 0x1.d3f0780000000p-1f, 0x1.d5c67e0000000p-1f, 0x1.d79c840000000p-1f,
    0x1.d972680000000p-1f, 0x1.db48700000000p-1f, 0x1.dd1e760000000p-1f, 0x1.def45a0000000p-1f,
    0x1.e0ca600000000p-1f, 0x1.e2a0440000000p-1f, 0x1.e4764a0000000p-1f, 0x1.e64c520000000p-1f,
    0x1.e822360000000p-1f, 0x1.e9f83c0000000p-1f, 0x1.ebce420000000p-1f, 0x1.eda4260000000p-1f,
    0x1.ef7a2c0000000p-1f, 0x1.f150340000000p-1f, 0x1.f326180000000p-1f, 0x1.f4fc1e0000000p-1f,
    0x1.f6d2240000000p-1f, 0x1.f8a8080000000p-1f, 0x1.fa7e0e0000000p-1f, 0x1.fc54160000000p-1f,
    0x1.fe29fa0000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23c30: push {r4, r5} */
    r5 = *(uint16_t *)(r0 + (0)); /* 0x23c32: ldrh r5, [r0] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23c34: movs r4, #0x0 */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23c36: ldr r2, [pc, #0x74] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23c38: ldr r1, [pc, #0x74] */
    r5 = r2 + (((uint32_t)r5 << 2)); /* 0x23c3a: add.w r5, r2, r5, lsl #2 */
    s1 = 0x0.0p+0f; /* 0x23c3e: vldr s1, [pc, #132] */
    s0 = *(float *)(r5 + (0)); /* 0x23c42: vldr s0, [r5] */
    r3 = r1 + (0x20); /* 0x23c46: add.w r3, r1, #0x20 */
    *(float *)(r1 + (12)) = s0; /* 0x23c4a: vstr s0, [r1, #12] */
    r0 = *(uint16_t *)(r0 + (0x2)); /* 0x23c4e: ldrh r0, [r0, #0x2] */
    r12 = r1 + (0x28); /* 0x23c50: add.w r12, r1, #0x28 */
    s6 = 0x1.f400000000000p+10f; /* 0x23c54: vldr s6, [pc, #92] */
    s2 = 0x1.9000000000000p+6f; /* 0x23c58: vldr s2, [pc, #92] */
    r0 = r2 + (((uint32_t)r0 << 2)); /* 0x23c5c: add.w r0, r2, r0, lsl #2 */
    s5 = 5.000000e-01f; /* 0x23c60: vmov.f32 s5, #5.000000e-01 */
    s0 = *(float *)(r0 + (0)); /* 0x23c64: vldr s0, [r0] */
    s3 = 0x1.9000000000000p+5f; /* 0x23c68: vldr s3, [pc, #80] */
    *(float *)(r1 + (16)) = s0; /* 0x23c6c: vstr s0, [r1, #16] */
    *(float *)(r3 + (0)) = s1; /* 0x23c70: vstr s1, [r3] */
    *(float *)(r3 + (4)) = s1; /* 0x23c74: vstr s1, [r3, #4] */
    s6 = (s0 * s6); /* 0x23c78: vmul.f32 s6, s0, s6 */
    *(float *)(r12 + (0)) = s1; /* 0x23c7c: vstr s1, [r12] */
    *(float *)(r12 + (4)) = s1; /* 0x23c80: vstr s1, [r12, #4] */
    *(uint8_t *)(r1 + (0)) = r4; /* 0x23c84: strb r4, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x23c86: vstr s1, [r1, #4] */
    s1 = (s6 * s0); /* 0x23c8a: vmul.f32 s1, s6, s0 */
    s5 = (s0 - s5); /* 0x23c8e: vsub.f32 s5, s0, s5 */
    s4 = 0x1.5888000000000p+15f; /* 0x23c92: vldr s4, [pc, #44] */
    s2 = s2 + (s1 * s0); /* 0x23c96: vmla.f32 s2, s1, s0 */
    s2 = s2 + (s5 * s3); /* 0x23c9a: vmla.f32 s2, s5, s3 */
    s0 = (s2 / s4); /* 0x23c9e: vdiv.f32 s0, s2, s4 */
    *(float *)(r1 + (24)) = s0; /* 0x23ca2: vstr s0, [r1, #24] */
    ; /* 0x23ca6: pop {r4, r5} */
    return; /* 0x23ca8: bx lr */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23cc8: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x23ccc: ldr r4, [pc, #0x1b8] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x23cce: subs r7, r1, #0x0 */
    r9 = r0; /* 0x23cd0: mov r9, r0 */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23cd2: ldr r0, [pc, #0x1b0] */
    s0 = 5.000000e-01f; /* 0x23cd4: vmov.f32 s0, #5.000000e-01 */
    ; /* 0x23cd8: vpush {d8, d9, d10, d11, d12, d13, d14} */
    r3 = *(uint16_t *)(r2 + (0x2)); /* 0x23cdc: ldrh r3, [r2, #0x2] */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x23cde: ldrh r1, [r2] */
    s22 = 0x0.0p+0f; /* 0x23ce0: vldr s22, [pc, #424] */
    r3 = r0 + (((uint32_t)r3 << 2)); /* 0x23ce4: add.w r3, r0, r3, lsl #2 */
    r11 = (uintptr_t)on;
    r1 = r0 + (((uint32_t)r1 << 2)); /* 0x23cec: add.w r1, r0, r1, lsl #2 */
    r5 = 0x0; /* 0x23cf0: mov.w r5, #0x0 */
    s1 = *(float *)(r3 + (0)); /* 0x23cf4: vldr s1, [r3] */
    s17 = *(float *)(r1 + (0)); /* 0x23cf8: vldr s17, [r1] */
    *(float *)(r4 + (20)) = s1; /* 0x23cfc: vstr s1, [r4, #20] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x23d00: ldrh r1, [r2, #0x4] */
    r2 = *(uint16_t *)(r2 + (0x6)); /* 0x23d02: ldrh r2, [r2, #0x6] */
    r0 = r0 + (((uint32_t)r1 << 2)); /* 0x23d04: add.w r0, r0, r1, lsl #2 */
    s1 = *(float *)(r0 + (0)); /* 0x23d08: vldr s1, [r0] */
    r0 = (uintptr_t)((const uint8_t *)tone_curve + 0); /* 0x23d0c: ldr r0, [pc, #0x180] */
    r0 = r0 + (((uint32_t)r2 << 2)); /* 0x23d0e: add.w r0, r0, r2, lsl #2 */
    s24 = (s1 - s0); /* 0x23d12: vsub.f32 s24, s1, s0 */
    s19 = *(float *)(r0 + (0)); /* 0x23d16: vldr s19, [r0] */
    ; /* 0x23d1a: itt le */
    ; /* 0x23d1c: vpople {d8, d9, d10, d11, d12, d13, d14} */
    if (z || n != v) { return; } /* 0x23d20: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s18 = 1.000000e+00f; /* 0x23d24: vmov.f32 s18, #1.000000e+00 */
    s26 = 0x1.f400000000000p+10f; /* 0x23d28: vldr s26, [pc, #360] */
    s23 = 0x1.9000000000000p+6f; /* 0x23d2c: vldr s23, [pc, #360] */
    s27 = 0x1.9000000000000p+5f; /* 0x23d30: vldr s27, [pc, #360] */
    s28 = 0x1.5888000000000p+15f; /* 0x23d34: vldr s28, [pc, #360] */
    s29 = 0x1.921fb60000000p+2f; /* 0x23d38: vldr s29, [pc, #360] */
    r10 = (uintptr_t)((uint8_t *)state + 8); /* 0x23d3c: ldr.w r10, [pc, #0x168] */
    s20 = (s19 - s18); /* 0x23d40: vsub.f32 s20, s19, s18 */
    s25 = 0x1.0624de0000000p-11f; /* 0x23d44: vldr s25, [pc, #356] */
    r8 = r10 + (0x18); /* 0x23d48: add.w r8, r10, #0x18 */
L23d4c: r0 = *(uint8_t *)(r11 + (0)); /* 0x23d4c: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23d50: cmp r0, #0x0 */
    if (z) { goto L23e46; } /* 0x23d52: beq 0x23e46 */
    s0 = *(float *)(r4 + (20)); /* 0x23d54: vldr s0, [r4, #20] */
    r6 = r9 + (((uint32_t)r5 << 2)); /* 0x23d58: add.w r6, r9, r5, lsl #2 */
    s1 = (s0 * s26); /* 0x23d5c: vmul.f32 s1, s0, s26 */
    s21 = *(float *)(r6 + (0)); /* 0x23d60: vldr s21, [r6] */
    s2 = (s1 * s0); /* 0x23d64: vmul.f32 s2, s1, s0 */
    s1 = s23; /* 0x23d68: vmov.f32 s1, s23 */
    s1 = s1 + (s2 * s0); /* 0x23d6c: vmla.f32 s1, s2, s0 */
    s1 = s1 + (s24 * s27); /* 0x23d70: vmla.f32 s1, s24, s27 */
    s0 = (s1 / s28); /* 0x23d74: vdiv.f32 s0, s1, s28 */
    *(float *)(r4 + (28)) = s0; /* 0x23d78: vstr s0, [r4, #28] */
    s1 = *(float *)(r4 + (24)); /* 0x23d7c: vldr s1, [r4, #24] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23d80: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23d84: vmrs APSR_nzcv, fpscr */
    ; /* 0x23d88: itt ne */
    if (!z) { r0 = 0x1; } /* 0x23d8a: movne r0, #0x1 */
    if (!z) { *(uint8_t *)(r4 + (0)) = r0; } /* 0x23d8c: strbne r0, [r4] */
    if (!z) { goto L23d96; } /* 0x23d8e: bne 0x23d96 */
    r0 = *(uint8_t *)(r4 + (0)); /* 0x23d90: ldrb r0, [r4] */
    flags_sub(r0, 0x1, &n, &z, &c, &v); /* 0x23d92: cmp r0, #0x1 */
    if (!z) { goto L23dae; } /* 0x23d94: bne 0x23dae */
L23d96: s2 = (s1 / s0); /* 0x23d96: vdiv.f32 s2, s1, s0 */
    s1 = *(float *)(r4 + (4)); /* 0x23d9a: vldr s1, [r4, #4] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x23d9e: movs r0, #0x0 */
    s1 = (s2 * s1); /* 0x23da0: vmul.f32 s1, s2, s1 */
    *(float *)(r4 + (4)) = s1; /* 0x23da4: vstr s1, [r4, #4] */
    *(float *)(r4 + (24)) = s0; /* 0x23da8: vstr s0, [r4, #24] */
    *(uint8_t *)(r4 + (0)) = r0; /* 0x23dac: strb r0, [r4] */
L23dae: s0 = (s0 * s29); /* 0x23dae: vmul.f32 s0, s0, s29 */
    s1 = *(float *)(r4 + (4)); /* 0x23db2: vldr s1, [r4, #4] */
    s0 = (s0 * s1); /* 0x23db6: vmul.f32 s0, s0, s1 */
    s0 = stock_lfo(s0, true); /* 0x23dba: bl 0x23974 */
    s1 = *(float *)(r4 + (4)); /* 0x23dbe: vldr s1, [r4, #4] */
    s1 = (s1 + s18); /* 0x23dc2: vadd.f32 s1, s1, s18 */
    *(float *)(r4 + (4)) = s1; /* 0x23dc6: vstr s1, [r4, #4] */
    s3 = *(float *)(r4 + (28)); /* 0x23dca: vldr s3, [r4, #28] */
    s2 = (s18 / s3); /* 0x23dce: vdiv.f32 s2, s18, s3 */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x23dd2: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23dd6: vmrs APSR_nzcv, fpscr */
    ; /* 0x23dda: itt lo */
    if (!c) { s1 = (s1 - s2); } /* 0x23ddc: vsublo.f32 s1, s1, s2 */
    if (!c) { *(float *)(r4 + (4)) = s1; } /* 0x23de0: vstrlo s1, [r4, #4] */
    s1 = (s21 * s0); /* 0x23de4: vmul.f32 s1, s21, s0 */
    r1 = (uintptr_t)((uint8_t *)state + 48); /* 0x23de8: ldr r1, [pc, #0xc4] */
    r0 = r1 - (0x8); /* 0x23dea: sub.w r0, r1, #0x8 */
    *(float *)(r1 + (0)) = s19; /* 0x23dee: vstr s19, [r1] */
    *(float *)(r1 + (4)) = s22; /* 0x23df2: vstr s22, [r1, #4] */
    *(float *)(r10 + (0)) = s20; /* 0x23df6: vstr s20, [r10] */
    *(float *)(r8 + (0)) = s1; /* 0x23dfa: vstr s1, [r8] */
    s0 = (s1 * s19); /* 0x23dfe: vmul.f32 s0, s1, s19 */
    s3 = *(float *)(r8 + (4)); /* 0x23e02: vldr s3, [r8, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x23e06: vldr s2, [r0, #4] */
    s0 = s0 + (s3 * s22); /* 0x23e0a: vmla.f32 s0, s3, s22 */
    s0 = s0 - (s2 * s20); /* 0x23e0e: vmls.f32 s0, s2, s20 */
    *(float *)(r0 + (0)) = s0; /* 0x23e12: vstr s0, [r0] */
    *(float *)(r8 + (4)) = s1; /* 0x23e16: vstr s1, [r8, #4] */
    *(float *)(r0 + (4)) = s0; /* 0x23e1a: vstr s0, [r0, #4] */
    s1 = *(float *)(r4 + (12)); /* 0x23e1e: vldr s1, [r4, #12] */
    fn = (s1 < s17); fz = (s1 == s17); fv = (s1 != s1 || s17 != s17); fc = !fn; /* 0x23e22: vcmp.f32 s1, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e26: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23e56; } /* 0x23e2a: beq 0x23e56 */
    fn = (s17 < s1); fz = (s17 == s1); fv = (s17 != s17 || s1 != s1); fc = !fn; /* 0x23e2c: vcmpe.f32 s17, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e30: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23e48; } /* 0x23e34: ble 0x23e48 */
    s16 = (s1 + s25); /* 0x23e36: vadd.f32 s16, s1, s25 */
    fn = (s16 < s17); fz = (s16 == s17); fv = (s16 != s16 || s17 != s17); fc = !fn; /* 0x23e3a: vcmpe.f32 s16, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e3e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23e5a; } /* 0x23e42: ble 0x23e5a */
    goto L23e56; /* 0x23e44: b 0x23e56 */
L23e46: goto L23e72; /* 0x23e46: b 0x23e72 */
L23e48: s16 = (s1 - s25); /* 0x23e48: vsub.f32 s16, s1, s25 */
    fn = (s16 < s17); fz = (s16 == s17); fv = (s16 != s16 || s17 != s17); fc = !fn; /* 0x23e4c: vcmpe.f32 s16, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e50: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23e5a; } /* 0x23e54: bhs 0x23e5a */
L23e56: s16 = s17; /* 0x23e56: vmov.f32 s16, s17 */
L23e5a: *(float *)(r4 + (12)) = s16; /* 0x23e5a: vstr s16, [r4, #12] */
    s0 = (s0 * s16); /* 0x23e5e: vmul.f32 s0, s0, s16 */
    s1 = (s18 - s16); /* 0x23e62: vsub.f32 s1, s18, s16 */
    s0 = s0 + (s1 * s21); /* 0x23e66: vmla.f32 s0, s1, s21 */
    *(float *)(r6 + (0)) = s0; /* 0x23e6a: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x23e6e: vstr s0, [r6, #4] */
L23e72: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x23e72: adds r5, r5, #0x2 */
    flags_sub(r5, r7, &n, &z, &c, &v); /* 0x23e74: cmp r5, r7 */
    if (n != v) { goto L23d4c; } /* 0x23e76: blt.w 0x23d4c */
    ; /* 0x23e7a: vpop {d8, d9, d10, d11, d12, d13, d14} */
    return; /* 0x23e7e: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
