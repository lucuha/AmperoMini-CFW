/* C transcription of Satisfaction. Stock FX1 SHA-256: dd4162dc6402ed21ba8640b43a5425b9e568a7aa598b99a952eacf93f456a0de */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[128];

#include "../stock_drive_exp.h"
static const float knob_curve[] = {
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
};
static const float saturation_scale_and_fir[] = {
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
static const float mix_curve[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.86540c0000000p-3f,
    0x1.e08af00000000p-3f, 0x1.0f598a0000000p-2f, 0x1.27d0280000000p-2f, 0x1.3c4b0a0000000p-2f,
    0x1.4e11dc0000000p-2f, 0x1.5de3fc0000000p-2f, 0x1.6c2f840000000p-2f, 0x1.7948560000000p-2f,
    0x1.85681e0000000p-2f, 0x1.90b3920000000p-2f, 0x1.9b4a240000000p-2f, 0x1.a54b480000000p-2f,
    0x1.aec17e0000000p-2f, 0x1.b7c45c0000000p-2f, 0x1.c05e600000000p-2f, 0x1.c897640000000p-2f,
    0x1.d07f240000000p-2f, 0x1.d815a00000000p-2f, 0x1.df67f40000000p-2f, 0x1.e67b600000000p-2f,
    0x1.ed4fe00000000p-2f, 0x1.f3eff20000000p-2f, 0x1.fa5b960000000p-2f, 0x1.004d560000000p-1f,
    0x1.0355480000000p-1f, 0x1.0649900000000p-1f, 0x1.092a300000000p-1f, 0x1.0bf8760000000p-1f,
    0x1.0eb5b20000000p-1f, 0x1.1163340000000p-1f, 0x1.1400fc0000000p-1f, 0x1.1690580000000p-1f,
    0x1.1911480000000p-1f, 0x1.1b866e0000000p-1f, 0x1.1dee780000000p-1f, 0x1.2049660000000p-1f,
    0x1.229b280000000p-1f, 0x1.24e11e0000000p-1f, 0x1.271c980000000p-1f, 0x1.294d940000000p-1f,
    0x1.2b76b40000000p-1f, 0x1.2d95580000000p-1f, 0x1.2fac1e0000000p-1f, 0x1.31b9b60000000p-1f,
    0x1.33bf720000000p-1f, 0x1.35bd520000000p-1f, 0x1.37b3520000000p-1f, 0x1.39a2c60000000p-1f,
    0x1.3b8bac0000000p-1f, 0x1.3d6cb60000000p-1f, 0x1.3f47300000000p-1f, 0x1.411b1e0000000p-1f,
    0x1.42e9cc0000000p-1f, 0x1.44b1ee0000000p-1f, 0x1.4674d20000000p-1f, 0x1.4831260000000p-1f,
    0x1.49e98e0000000p-1f, 0x1.4b9b660000000p-1f, 0x1.4d48020000000p-1f, 0x1.4ef0ae0000000p-1f,
    0x1.50941c0000000p-1f, 0x1.52324c0000000p-1f, 0x1.53cc8e0000000p-1f, 0x1.5561920000000p-1f,
    0x1.56f2a60000000p-1f, 0x1.587fcc0000000p-1f, 0x1.5a09020000000p-1f, 0x1.5b8e4c0000000p-1f,
    0x1.5d0e560000000p-1f, 0x1.5e8bc20000000p-1f, 0x1.60053e0000000p-1f, 0x1.617acc0000000p-1f,
    0x1.62ec6c0000000p-1f, 0x1.645b6c0000000p-1f, 0x1.65c67e0000000p-1f, 0x1.672ef00000000p-1f,
    0x1.6893740000000p-1f, 0x1.69f55a0000000p-1f, 0x1.6b53500000000p-1f, 0x1.6caea80000000p-1f,
    0x1.6e06100000000p-1f, 0x1.6f5c280000000p-1f, 0x1.70ae540000000p-1f, 0x1.71fdde0000000p-1f,
    0x1.734aca0000000p-1f, 0x1.7495180000000p-1f, 0x1.75dcc60000000p-1f, 0x1.7721d60000000p-1f,
    0x1.7864460000000p-1f, 0x1.79a4160000000p-1f, 0x1.7ae1480000000p-1f, 0x1.7c1d2a0000000p-1f,
    0x1.7d551e0000000p-1f, 0x1.7e8bc20000000p-1f, 0x1.7fbfc60000000p-1f, 0x1.80f27c0000000p-1f,
    0x1.8221420000000p-1f, 0x1.834eba0000000p-1f, 0x1.847ae20000000p-1f, 0x1.85a46a0000000p-1f,
    0x1.86cb540000000p-1f, 0x1.87f0ee0000000p-1f, 0x1.8913e80000000p-1f, 0x1.8a35940000000p-1f,
    0x1.8b54a00000000p-1f, 0x1.8c725c0000000p-1f, 0x1.8d8d7a0000000p-1f, 0x1.8ea7480000000p-1f,
    0x1.8fbfc60000000p-1f, 0x1.90d5a60000000p-1f, 0x1.91ea360000000p-1f, 0x1.92fc260000000p-1f,
    0x1.940e180000000p-1f, 0x1.951d680000000p-1f, 0x1.962b6a0000000p-1f, 0x1.9736ce0000000p-1f,
    0x1.9840e20000000p-1f, 0x1.994af40000000p-1f, 0x1.9a526a0000000p-1f, 0x1.9b573e0000000p-1f,
    0x1.9c5c140000000p-1f, 0x1.9d5e4a0000000p-1f, 0x1.9e60800000000p-1f, 0x1.9f60180000000p-1f,
    0x1.a05e600000000p-1f, 0x1.a15b580000000p-1f, 0x1.a257000000000p-1f, 0x1.a351580000000p-1f,
    0x1.a44a620000000p-1f, 0x1.a5421c0000000p-1f, 0x1.a638860000000p-1f, 0x1.a72da20000000p-1f,
    0x1.a8216c0000000p-1f, 0x1.a913e80000000p-1f, 0x1.aa05140000000p-1f, 0x1.aaf4f00000000p-1f,
    0x1.abe37e0000000p-1f, 0x1.acd0bc0000000p-1f, 0x1.adbdf80000000p-1f, 0x1.aea8980000000p-1f,
    0x1.af93360000000p-1f, 0x1.b07b360000000p-1f, 0x1.b163340000000p-1f, 0x1.b249e40000000p-1f,
    0x1.b32f440000000p-1f, 0x1.b413560000000p-1f, 0x1.b4f7660000000p-1f, 0x1.b5d8d80000000p-1f,
    0x1.b6ba4a0000000p-1f, 0x1.b79a6c0000000p-1f, 0x1.b8793e0000000p-1f, 0x1.b958100000000p-1f,
    0x1.ba34440000000p-1f, 0x1.bb10780000000p-1f, 0x1.bbeb5c0000000p-1f, 0x1.bcc6400000000p-1f,
    0x1.bd9e840000000p-1f, 0x1.be76c80000000p-1f, 0x1.bf4dbe0000000p-1f, 0x1.c024b40000000p-1f,
    0x1.c0f90a0000000p-1f, 0x1.c1ceb00000000p-1f, 0x1.c2a1b60000000p-1f, 0x1.c374bc0000000p-1f,
    0x1.c445240000000p-1f, 0x1.c516dc0000000p-1f, 0x1.c5e5f40000000p-1f, 0x1.c6b50c0000000p-1f,
    0x1.c784240000000p-1f, 0x1.c8509c0000000p-1f, 0x1.c91d140000000p-1f, 0x1.c9e98e0000000p-1f,
    0x1.cab4b80000000p-1f, 0x1.cb7e900000000p-1f, 0x1.cc471c0000000p-1f, 0x1.cd0fa60000000p-1f,
    0x1.cdd8300000000p-1f, 0x1.ce9e1c0000000p-1f, 0x1.cf64060000000p-1f, 0x1.d029f20000000p-1f,
    0x1.d0ee8e0000000p-1f, 0x1.d1b1da0000000p-1f, 0x1.d275260000000p-1f, 0x1.d337220000000p-1f,
    0x1.d3f91e0000000p-1f, 0x1.d4b9cc0000000p-1f, 0x1.d57a780000000p-1f, 0x1.d639d60000000p-1f,
    0x1.d6f7e40000000p-1f, 0x1.d7b5f20000000p-1f, 0x1.d874000000000p-1f, 0x1.d930be0000000p-1f,
    0x1.d9ec2c0000000p-1f, 0x1.daa79c0000000p-1f, 0x1.db61bc0000000p-1f, 0x1.dc1bda0000000p-1f,
    0x1.dcd5fa0000000p-1f, 0x1.dd8eca0000000p-1f, 0x1.de464a0000000p-1f, 0x1.defdca0000000p-1f,
    0x1.dfb3fa0000000p-1f, 0x1.e06a2c0000000p-1f, 0x1.e1205c0000000p-1f, 0x1.e1d3ee0000000p-1f,
    0x1.e288ce0000000p-1f, 0x1.e33c600000000p-1f, 0x1.e3eff20000000p-1f, 0x1.e4a2340000000p-1f,
    0x1.e553260000000p-1f, 0x1.e604180000000p-1f, 0x1.e6b50c0000000p-1f, 0x1.e764ae0000000p-1f,
    0x1.e814500000000p-1f, 0x1.e8c3f40000000p-1f, 0x1.e972480000000p-1f, 0x1.ea1f4c0000000p-1f,
    0x1.eacc4e0000000p-1f, 0x1.eb79520000000p-1f, 0x1.ec25080000000p-1f, 0x1.ecd0bc0000000p-1f,
    0x1.ed7c700000000p-1f, 0x1.ee26d40000000p-1f, 0x1.eecfea0000000p-1f, 0x1.ef7a4e0000000p-1f,
    0x1.f022140000000p-1f, 0x1.f0cb2a0000000p-1f, 0x1.f172f00000000p-1f, 0x1.f21ab40000000p-1f,
    0x1.f2c12a0000000p-1f, 0x1.f367a00000000p-1f, 0x1.f40cc80000000p-1f, 0x1.f4b1ee0000000p-1f,
    0x1.f557140000000p-1f, 0x1.f5faec0000000p-1f, 0x1.f69ec20000000p-1f, 0x1.f7429a0000000p-1f,
    0x1.f7e5220000000p-1f, 0x1.f887a80000000p-1f, 0x1.f92a300000000p-1f, 0x1.f9cb680000000p-1f,
    0x1.fa6ca00000000p-1f, 0x1.fb0c880000000p-1f, 0x1.fbac720000000p-1f, 0x1.fc4c5a0000000p-1f,
    0x1.fceaf20000000p-1f, 0x1.fd898c0000000p-1f, 0x1.fe28240000000p-1f, 0x1.fec56e0000000p-1f,
    0x1.ff62b60000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
};

static void update_high_cut(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0;
    ; /* 0x24440: push {r4, lr} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x24442: ldr r0, [pc, #0xb4] */
    s2 = 0x1.f400000000000p+12f; /* 0x24444: vldr s2, [pc, #168] */
    s0 = 0x1.f400000000000p+10f; /* 0x24448: vldr s0, [pc, #168] */
    ; /* 0x2444c: vpush {d8} */
    s16 = 1.000000e+00f; /* 0x24450: vmov.f32 s16, #1.000000e+00 */
    s1 = *(float *)(r0 + (36)); /* 0x24454: vldr s1, [r0, #36] */
    s17 = 0x1.69fbe80000000p-1f; /* 0x24458: vldr s17, [pc, #160] */
    s0 = s0 + (s1 * s2); /* 0x2445c: vmla.f32 s0, s1, s2 */
    s2 = 0x1.921fb60000000p+1f; /* 0x24460: vldr s2, [pc, #156] */
    s1 = 0x1.5888000000000p+15f; /* 0x24464: vldr s1, [pc, #156] */
    s2 = (s0 * s2); /* 0x24468: vmul.f32 s2, s0, s2 */
    s0 = (s2 / s1); /* 0x2446c: vdiv.f32 s0, s2, s1 */
    s0 = stock_cutoff_tangent(s0); /* 0x24470: bl 0x23ac8 */
    s2 = 2.000000e+00f; /* 0x24474: vmov.f32 s2, #2.000000e+00 */
    s1 = (s0 * s0); /* 0x24478: vmul.f32 s1, s0, s0 */
    s5 = (s0 * s2); /* 0x2447c: vmul.f32 s5, s0, s2 */
    s2 = s0; /* 0x24480: vmov.f32 s2, s0 */
    s3 = s16; /* 0x24484: vmov.f32 s3, s16 */
    s2 = s2 + (s1 * s17); /* 0x24488: vmla.f32 s2, s1, s17 */
    s3 = -s3 + (s0 * s0); /* 0x2448c: vnmls.f32 s3, s0, s0 */
    s5 = (s5 * s0); /* 0x24490: vmul.f32 s5, s5, s0 */
    s0 = -s0 + (s1 * s17); /* 0x24494: vnmls.f32 s0, s1, s17 */
    s4 = 0x1.69fbe80000000p+0f; /* 0x24498: vldr s4, [pc, #108] */
    r0 = (uintptr_t)((uint8_t *)state + 136); /* 0x2449c: ldr r0, [pc, #0x6c] */
    s6 = (s2 + s17); /* 0x2449e: vadd.f32 s6, s2, s17 */
    s3 = (s4 * s3); /* 0x244a2: vmul.f32 s3, s4, s3 */
    s4 = (s1 * s17); /* 0x244a6: vmul.f32 s4, s1, s17 */
    s2 = (s0 + s17); /* 0x244aa: vadd.f32 s2, s0, s17 */
    s0 = (s16 / s6); /* 0x244ae: vdiv.f32 s0, s16, s6 */
    s1 = (s5 * s17); /* 0x244b2: vmul.f32 s1, s5, s17 */
    r1 = r0 + (0xc); /* 0x244b6: add.w r1, r0, #0xc */
    s4 = (s4 * s0); /* 0x244ba: vmul.f32 s4, s4, s0 */
    s5 = (s1 * s0); /* 0x244be: vmul.f32 s5, s1, s0 */
    s1 = (s3 * s0); /* 0x244c2: vmul.f32 s1, s3, s0 */
    s2 = (s2 * s0); /* 0x244c6: vmul.f32 s2, s2, s0 */
    s0 = (s4 * s16); /* 0x244ca: vmul.f32 s0, s4, s16 */
    s3 = (s5 * s16); /* 0x244ce: vmul.f32 s3, s5, s16 */
    *(float *)(r0 + (0)) = s0; /* 0x244d2: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x244d6: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x244da: vstr s0, [r0, #8] */
    *(float *)(r1 + (0)) = s16; /* 0x244de: vstr s16, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x244e2: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x244e6: vstr s2, [r1, #8] */
    ; /* 0x244ea: vpop {d8} */
    return; /* 0x244ee: pop {r4, pc} */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23dc0: push {r4, lr} */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23dc2: ldr.w r12, [pc, #0x114] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23dc6: ldr r1, [pc, #0x114] */
    ; /* 0x23dc8: vpush {d8} */
    s16 = 1.000000e+00f; /* 0x23dcc: vmov.f32 s16, #1.000000e+00 */
    r4 = *(uint16_t *)(r0 + (0)); /* 0x23dd0: ldrh r4, [r0] */
    s0 = 0x0.0p+0f; /* 0x23dd2: vldr s0, [pc, #268] */
    r2 = (uintptr_t)((uint8_t *)state + 40); /* 0x23dd6: ldr r2, [pc, #0x10c] */
    r3 = 0x0; z = (r3 == 0); n = ((int32_t)r3 < 0); /* 0x23dd8: movs r3, #0x0 */
    r4 = r12 + (((uint32_t)r4 << 2)); /* 0x23dda: add.w r4, r12, r4, lsl #2 */
    s1 = *(float *)(r4 + (0)); /* 0x23dde: vldr s1, [r4] */
    *(float *)(r1 + (20)) = s1; /* 0x23de2: vstr s1, [r1, #20] */
    r4 = *(uint16_t *)(r0 + (0x2)); /* 0x23de6: ldrh r4, [r0, #0x2] */
    r12 = r12 + (((uint32_t)r4 << 2)); /* 0x23de8: add.w r12, r12, r4, lsl #2 */
    s1 = *(float *)(r12 + (0)); /* 0x23dec: vldr s1, [r12] */
    *(float *)(r1 + (28)) = s1; /* 0x23df0: vstr s1, [r1, #28] */
    r12 = *(uint16_t *)(r0 + (0x4)); /* 0x23df4: ldrh.w r12, [r0, #0x4] */
    s1 = from_bits(r12); /* 0x23df8: vmov s1, r12 */
    r12 = (uintptr_t)((const uint8_t *)saturation_scale_and_fir + 0); /* 0x23dfc: ldr.w r12, [pc, #0xe8] */
    s1 = (float)to_bits(s1); /* 0x23e00: vcvt.f32.u32 s1, s1 */
    s2 = *(float *)(r12 + (0)); /* 0x23e04: vldr s2, [r12] */
    r12 = (uintptr_t)((const uint8_t *)mix_curve + 0); /* 0x23e08: ldr.w r12, [pc, #0xe0] */
    s1 = (s1 * s2); /* 0x23e0c: vmul.f32 s1, s1, s2 */
    *(float *)(r1 + (12)) = s1; /* 0x23e10: vstr s1, [r1, #12] */
    r0 = *(uint16_t *)(r0 + (0x6)); /* 0x23e14: ldrh r0, [r0, #0x6] */
    r0 = r12 + (((uint32_t)r0 << 2)); /* 0x23e16: add.w r0, r12, r0, lsl #2 */
    s1 = *(float *)(r0 + (0)); /* 0x23e1a: vldr s1, [r0] */
    r0 = r2 + (0x90); /* 0x23e1e: add.w r0, r2, #0x90 */
    s1 = (s16 - s1); /* 0x23e22: vsub.f32 s1, s16, s1 */
    *(float *)(r1 + (36)) = s1; /* 0x23e26: vstr s1, [r1, #36] */
    *(float *)(r1 + (0)) = s0; /* 0x23e2a: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x23e2e: vstr s0, [r1, #4] */
    *(AliasWord *)(r2 + (0x18)) = r3; /* 0x23e32: str r3, [r2, #0x18] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23e34: movs r1, #0xa0 */
    *(AliasWord *)(r2 + (0x1c)) = r3; /* 0x23e36: str r3, [r2, #0x1c] */
    *(AliasWord *)(r2 + (0x20)) = r3; /* 0x23e38: str r3, [r2, #0x20] */
    *(AliasWord *)(r2 + (0x24)) = r3; /* 0x23e3a: str r3, [r2, #0x24] */
    *(AliasWord *)(r2 + (0x28)) = r3; /* 0x23e3c: str r3, [r2, #0x28] */
    *(AliasWord *)(r2 + (0x2c)) = r3; /* 0x23e3e: str r3, [r2, #0x2c] */
    *(AliasWord *)(r2 + (0x48)) = r3; /* 0x23e40: str r3, [r2, #0x48] */
    *(AliasWord *)(r2 + (0x4c)) = r3; /* 0x23e42: str r3, [r2, #0x4c] */
    *(AliasWord *)(r2 + (0x50)) = r3; /* 0x23e44: str r3, [r2, #0x50] */
    *(AliasWord *)(r2 + (0x54)) = r3; /* 0x23e46: str r3, [r2, #0x54] */
    *(AliasWord *)(r2 + (0x58)) = r3; /* 0x23e48: str r3, [r2, #0x58] */
    *(AliasWord *)(r2 + (0x5c)) = r3; /* 0x23e4a: str r3, [r2, #0x5c] */
    *(AliasWord *)(r2 + (0x78)) = r3; /* 0x23e4c: str r3, [r2, #0x78] */
    *(AliasWord *)(r2 + (0x7c)) = r3; /* 0x23e4e: str r3, [r2, #0x7c] */
    *(AliasWord *)(r2 + (0x80)) = r3; /* 0x23e50: str.w r3, [r2, #0x80] */
    *(AliasWord *)(r2 + (0x84)) = r3; /* 0x23e54: str.w r3, [r2, #0x84] */
    *(AliasWord *)(r2 + (0x88)) = r3; /* 0x23e58: str.w r3, [r2, #0x88] */
    *(AliasWord *)(r2 + (0x8c)) = r3; /* 0x23e5c: str.w r3, [r2, #0x8c] */
    memset((void*)r0, 0, r1); /* 0x23e60: bl 0x2392c */
    r0 = (uintptr_t)((uint8_t *)state + 40); /* 0x23e64: ldr r0, [pc, #0x7c] */
    s0 = -0x1.e64c300000000p+0f; /* 0x23e66: vldr s0, [pc, #136] */
    s1 = 0x1.78902e0000000p+1f; /* 0x23e6a: vldr s1, [pc, #136] */
    s2 = -0x1.0816f00000000p+0f; /* 0x23e6e: vldr s2, [pc, #136] */
    *(float *)(r0 + (0)) = s0; /* 0x23e72: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23e76: vstr s1, [r0, #4] */
    r1 = r0 + (0xc); /* 0x23e7a: add.w r1, r0, #0xc */
    s3 = -0x1.1951820000000p+0f; /* 0x23e7e: vldr s3, [pc, #124] */
    *(float *)(r0 + (8)) = s2; /* 0x23e82: vstr s2, [r0, #8] */
    s4 = 0x1.bc01a40000000p-4f; /* 0x23e86: vldr s4, [pc, #120] */
    *(float *)(r1 + (0)) = s16; /* 0x23e8a: vstr s16, [r1] */
    s5 = -0x1.0779a60000000p-1f; /* 0x23e8e: vldr s5, [pc, #116] */
    *(float *)(r1 + (4)) = s3; /* 0x23e92: vstr s3, [r1, #4] */
    r2 = r0 + (0x30); /* 0x23e96: add.w r2, r0, #0x30 */
    s6 = 0x1.272b020000000p-1f; /* 0x23e9a: vldr s6, [pc, #108] */
    *(float *)(r1 + (8)) = s4; /* 0x23e9e: vstr s4, [r1, #8] */
    s7 = -0x1.d2f1aa0000000p-5f; /* 0x23ea2: vldr s7, [pc, #104] */
    *(float *)(r2 + (0)) = s5; /* 0x23ea6: vstr s5, [r2] */
    *(float *)(r2 + (4)) = s6; /* 0x23eaa: vstr s6, [r2, #4] */
    r3 = r0 + (0x3c); /* 0x23eae: add.w r3, r0, #0x3c */
    s8 = -0x1.864c300000000p+0f; /* 0x23eb2: vldr s8, [pc, #92] */
    *(float *)(r2 + (8)) = s7; /* 0x23eb6: vstr s7, [r2, #8] */
    s9 = 0x1.0f69440000000p-1f; /* 0x23eba: vldr s9, [pc, #88] */
    *(float *)(r3 + (0)) = s16; /* 0x23ebe: vstr s16, [r3] */
    *(float *)(r3 + (4)) = s8; /* 0x23ec2: vstr s8, [r3, #4] */
    *(float *)(r3 + (8)) = s9; /* 0x23ec6: vstr s9, [r3, #8] */
    ; /* 0x23eca: vpop {d8} */
    ; /* 0x23ece: pop.w {r4, lr} */
    update_high_cut(); return;
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    float scratch[8];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23f18: push.w {r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x23f1c: subs r7, r1, #0x0 */
    r8 = r0; /* 0x23f1e: mov r8, r0 */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23f20: ldr r0, [pc, #0x3fc] */
    ; /* 0x23f22: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x23f28: ldrh r1, [r2] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x23f2a: ldr r4, [pc, #0x3f8] */
    s17 = 1.000000e+00f; /* 0x23f2c: vmov.f32 s17, #1.000000e+00 */
    s22 = 0x0.0p+0f; /* 0x23f30: vldr s22, [pc, #1012] */
    r1 = r0 + (((uint32_t)r1 << 2)); /* 0x23f34: add.w r1, r0, r1, lsl #2 */
    r9 = (uintptr_t)on;
    r5 = 0x0; /* 0x23f3c: mov.w r5, #0x0 */
    s0 = *(float *)(r1 + (0)); /* 0x23f40: vldr s0, [r1] */
    *(float *)(r4 + (16)) = s0; /* 0x23f44: vstr s0, [r4, #16] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x23f48: ldrh r1, [r2, #0x2] */
    r0 = r0 + (((uint32_t)r1 << 2)); /* 0x23f4a: add.w r0, r0, r1, lsl #2 */
    r1 = (uintptr_t)((const uint8_t *)saturation_scale_and_fir + 0); /* 0x23f4e: ldr r1, [pc, #0x3dc] */
    s0 = *(float *)(r0 + (0)); /* 0x23f50: vldr s0, [r0] */
    *(float *)(r4 + (24)) = s0; /* 0x23f54: vstr s0, [r4, #24] */
    r0 = *(uint16_t *)(r2 + (0x4)); /* 0x23f58: ldrh r0, [r2, #0x4] */
    s1 = *(float *)(r1 + (0)); /* 0x23f5a: vldr s1, [r1] */
    s0 = from_bits(r0); /* 0x23f5e: vmov s0, r0 */
    r1 = (uintptr_t)((const uint8_t *)mix_curve + 0); /* 0x23f62: ldr r1, [pc, #0x3cc] */
    s0 = (float)to_bits(s0); /* 0x23f64: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23f68: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (8)) = s0; /* 0x23f6c: vstr s0, [r4, #8] */
    r0 = *(uint16_t *)(r2 + (0x6)); /* 0x23f70: ldrh r0, [r2, #0x6] */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x23f72: add.w r0, r1, r0, lsl #2 */
    s0 = *(float *)(r0 + (0)); /* 0x23f76: vldr s0, [r0] */
    s0 = (s17 - s0); /* 0x23f7a: vsub.f32 s0, s17, s0 */
    *(float *)(r4 + (32)) = s0; /* 0x23f7e: vstr s0, [r4, #32] */
    ; /* 0x23f82: ittt le */
    ; /* 0x23f86: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x23f8a: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s21 = 0x1.a36e2e0000000p-14f; /* 0x23f8e: vldr s21, [pc, #932] */
    s27 = 0x1.f400000000000p+12f; /* 0x23f92: vldr s27, [pc, #932] */
    s23 = 0x1.f400000000000p+10f; /* 0x23f96: vldr s23, [pc, #932] */
    s20 = 0x1.69fbe80000000p-1f; /* 0x23f9a: vldr s20, [pc, #932] */
    s28 = 0x1.921fb60000000p+1f; /* 0x23f9e: vldr s28, [pc, #932] */
    s29 = 0x1.5888000000000p+15f; /* 0x23fa2: vldr s29, [pc, #932] */
    s30 = 0x1.69fbe80000000p+0f; /* 0x23fa6: vldr s30, [pc, #932] */
    s24 = 3.000000e+00f; /* 0x23faa: vmov.f32 s24, #3.000000e+00 */
    s26 = 2.000000e+01f; /* 0x23fae: vmov.f32 s26, #2.000000e+01 */
    ; /* 0x23fb2: nop  */
L23fb4: s1 = *(float *)(r4 + (20)); /* 0x23fb4: vldr s1, [r4, #20] */
    s0 = *(float *)(r4 + (16)); /* 0x23fb8: vldr s0, [r4, #16] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23fbc: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fc0: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23fee; } /* 0x23fc4: beq 0x23fee */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23fc6: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fca: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23fe0; } /* 0x23fce: ble 0x23fe0 */
    s1 = (s1 + s21); /* 0x23fd0: vadd.f32 s1, s1, s21 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23fd4: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fd8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23ff2; } /* 0x23fdc: ble 0x23ff2 */
    goto L23fee; /* 0x23fde: b 0x23fee */
L23fe0: s1 = (s1 - s21); /* 0x23fe0: vsub.f32 s1, s1, s21 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23fe4: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fe8: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23ff2; } /* 0x23fec: bhs 0x23ff2 */
L23fee: s1 = s0; /* 0x23fee: vmov.f32 s1, s0 */
L23ff2: *(float *)(r4 + (20)) = s1; /* 0x23ff2: vstr s1, [r4, #20] */
    s1 = *(float *)(r4 + (28)); /* 0x23ff6: vldr s1, [r4, #28] */
    s2 = *(float *)(r4 + (24)); /* 0x23ffa: vldr s2, [r4, #24] */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x23ffe: vcmp.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24002: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24030; } /* 0x24006: beq 0x24030 */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x24008: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2400c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24022; } /* 0x24010: ble 0x24022 */
    s0 = (s1 + s21); /* 0x24012: vadd.f32 s0, s1, s21 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x24016: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2401a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24034; } /* 0x2401e: ble 0x24034 */
    goto L24030; /* 0x24020: b 0x24030 */
L24022: s0 = (s1 - s21); /* 0x24022: vsub.f32 s0, s1, s21 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x24026: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2402a: vmrs APSR_nzcv, fpscr */
    if (c) { goto L24034; } /* 0x2402e: bhs 0x24034 */
L24030: s0 = s2; /* 0x24030: vmov.f32 s0, s2 */
L24034: *(float *)(r4 + (28)) = s0; /* 0x24034: vstr s0, [r4, #28] */
    s0 = *(float *)(r4 + (12)); /* 0x24038: vldr s0, [r4, #12] */
    s1 = *(float *)(r4 + (8)); /* 0x2403c: vldr s1, [r4, #8] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24040: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24044: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24072; } /* 0x24048: beq 0x24072 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x2404a: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2404e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24064; } /* 0x24052: ble 0x24064 */
    s0 = (s0 + s21); /* 0x24054: vadd.f32 s0, s0, s21 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24058: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2405c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24076; } /* 0x24060: ble 0x24076 */
    goto L24072; /* 0x24062: b 0x24072 */
L24064: s0 = (s0 - s21); /* 0x24064: vsub.f32 s0, s0, s21 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24068: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2406c: vmrs APSR_nzcv, fpscr */
    if (c) { goto L24076; } /* 0x24070: bhs 0x24076 */
L24072: s0 = s1; /* 0x24072: vmov.f32 s0, s1 */
L24076: *(float *)(r4 + (12)) = s0; /* 0x24076: vstr s0, [r4, #12] */
    r0 = *(uint8_t *)(r9 + (0)); /* 0x2407a: ldrb.w r0, [r9] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x2407e: cmp r0, #0x0 */
    if (z) { goto L2442c; } /* 0x24080: beq.w 0x2442c */
    s0 = *(float *)(r4 + (36)); /* 0x24084: vldr s0, [r4, #36] */
    s1 = *(float *)(r4 + (32)); /* 0x24088: vldr s1, [r4, #32] */
    r6 = r8 + (((uint32_t)r5 << 2)); /* 0x2408c: add.w r6, r8, r5, lsl #2 */
    s19 = *(float *)(r6 + (0)); /* 0x24090: vldr s19, [r6] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x24094: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24098: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24128; } /* 0x2409c: beq 0x24128 */
    s0 = s23; /* 0x2409e: vmov.f32 s0, s23 */
    *(float *)(r4 + (36)) = s1; /* 0x240a2: vstr s1, [r4, #36] */
    s0 = s0 + (s1 * s27); /* 0x240a6: vmla.f32 s0, s1, s27 */
    s1 = (s0 * s28); /* 0x240aa: vmul.f32 s1, s0, s28 */
    s0 = (s1 / s29); /* 0x240ae: vdiv.f32 s0, s1, s29 */
    s0 = stock_cutoff_tangent(s0); /* 0x240b2: bl 0x23ac8 */
    s3 = s17; /* 0x240b6: vmov.f32 s3, s17 */
    s2 = 2.000000e+00f; /* 0x240ba: vmov.f32 s2, #2.000000e+00 */
    s3 = -s3 + (s0 * s0); /* 0x240be: vnmls.f32 s3, s0, s0 */
    s1 = (s0 * s0); /* 0x240c2: vmul.f32 s1, s0, s0 */
    s4 = (s0 * s2); /* 0x240c6: vmul.f32 s4, s0, s2 */
    r0 = (uintptr_t)((uint8_t *)state + 136); /* 0x240ca: ldr r0, [pc, #0x284] */
    s5 = (s1 * s20); /* 0x240cc: vmul.f32 s5, s1, s20 */
    s2 = (s30 * s3); /* 0x240d0: vmul.f32 s2, s30, s3 */
    s3 = s0; /* 0x240d4: vmov.f32 s3, s0 */
    s4 = (s4 * s0); /* 0x240d8: vmul.f32 s4, s4, s0 */
    s3 = s3 + (s1 * s20); /* 0x240dc: vmla.f32 s3, s1, s20 */
    s0 = -s0 + (s1 * s20); /* 0x240e0: vnmls.f32 s0, s1, s20 */
    r1 = r0 + (0xc); /* 0x240e4: add.w r1, r0, #0xc */
    s1 = (s4 * s20); /* 0x240e8: vmul.f32 s1, s4, s20 */
    s6 = (s3 + s20); /* 0x240ec: vadd.f32 s6, s3, s20 */
    s3 = (s0 + s20); /* 0x240f0: vadd.f32 s3, s0, s20 */
    s0 = (s17 / s6); /* 0x240f4: vdiv.f32 s0, s17, s6 */
    s4 = (s5 * s0); /* 0x240f8: vmul.f32 s4, s5, s0 */
    s5 = (s1 * s0); /* 0x240fc: vmul.f32 s5, s1, s0 */
    s1 = (s2 * s0); /* 0x24100: vmul.f32 s1, s2, s0 */
    s2 = (s3 * s0); /* 0x24104: vmul.f32 s2, s3, s0 */
    s0 = (s4 * s17); /* 0x24108: vmul.f32 s0, s4, s17 */
    s3 = (s5 * s17); /* 0x2410c: vmul.f32 s3, s5, s17 */
    *(float *)(r0 + (0)) = s0; /* 0x24110: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x24114: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x24118: vstr s0, [r0, #8] */
    *(float *)(r1 + (0)) = s17; /* 0x2411c: vstr s17, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x24120: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x24124: vstr s2, [r1, #8] */
L24128: r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x24128: ldr r0, [pc, #0x228] */
    s25 = 2.000000e+00f; /* 0x2412a: vmov.f32 s25, #2.000000e+00 */
    r3 = r0 - (0x18); /* 0x2412e: sub.w r3, r0, #0x18 */
    *(float *)(r0 + (0)) = s19; /* 0x24132: vstr s19, [r0] */
    s0 = *(float *)(r3 + (0)); /* 0x24136: vldr s0, [r3] */
    s9 = *(float *)(r3 + (4)); /* 0x2413a: vldr s9, [r3, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x2413e: vldr s2, [r0, #4] */
    s0 = (s19 * s0); /* 0x24142: vmul.f32 s0, s19, s0 */
    s8 = *(float *)(r3 + (8)); /* 0x24146: vldr s8, [r3, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x2414a: vldr s7, [r0, #8] */
    r1 = r0 + (0xc); /* 0x2414e: add.w r1, r0, #0xc */
    s0 = s0 + (s2 * s9); /* 0x24152: vmla.f32 s0, s2, s9 */
    r2 = r0 - (0xc); /* 0x24156: sub.w r2, r0, #0xc */
    s1 = *(float *)(r1 + (4)); /* 0x2415a: vldr s1, [r1, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x2415e: vldr s3, [r2, #4] */
    s5 = *(float *)(r1 + (8)); /* 0x24162: vldr s5, [r1, #8] */
    s6 = *(float *)(r2 + (8)); /* 0x24166: vldr s6, [r2, #8] */
    s0 = s0 + (s7 * s8); /* 0x2416a: vmla.f32 s0, s7, s8 */
    s4 = *(float *)(r2 + (0)); /* 0x2416e: vldr s4, [r2] */
    r2 = sp; /* 0x24172: mov r2, sp */
    s0 = s0 - (s1 * s3); /* 0x24174: vmls.f32 s0, s1, s3 */
    s0 = s0 - (s5 * s6); /* 0x24178: vmls.f32 s0, s5, s6 */
    s18 = (s0 / s4); /* 0x2417c: vdiv.f32 s18, s0, s4 */
    *(float *)(r1 + (0)) = s18; /* 0x24180: vstr s18, [r1] */
    *(float *)(r0 + (8)) = s2; /* 0x24184: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s19; /* 0x24188: vstr s19, [r0, #4] */
    *(float *)(r1 + (8)) = s1; /* 0x2418c: vstr s1, [r1, #8] */
    *(float *)(r1 + (4)) = s18; /* 0x24190: vstr s18, [r1, #4] */
    *(float *)(r4 + (0)) = s18; /* 0x24194: vstr s18, [r4] */
    s0 = *(float *)(r4 + (4)); /* 0x24198: vldr s0, [r4, #4] */
    r1 = sp + (0x10); /* 0x2419c: add r1, sp, #0x10 */
    s3 = 0x1.0000000000000p-10f; /* 0x2419e: vldr s3, [pc, #440] */
    s1 = (s18 - s0); /* 0x241a2: vsub.f32 s1, s18, s0 */
    s4 = s0; /* 0x241a6: vmov.f32 s4, s0 */
    *(float *)(sp + (0)) = s0; /* 0x241aa: vstr s0, [sp] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x241ae: movs r0, #0x0 */
    s2 = (s1 / s24); /* 0x241b0: vdiv.f32 s2, s1, s24 */
    s1 = s0; /* 0x241b4: vmov.f32 s1, s0 */
    s1 = s1 + (s2 * s25); /* 0x241b8: vmla.f32 s1, s2, s25 */
    s4 = s4 + (s2 * s24); /* 0x241bc: vmla.f32 s4, s2, s24 */
    s0 = (s0 + s2); /* 0x241c0: vadd.f32 s0, s0, s2 */
    *(float *)(sp + (4)) = s0; /* 0x241c4: vstr s0, [sp, #4] */
    *(float *)(sp + (8)) = s1; /* 0x241c8: vstr s1, [sp, #8] */
    *(float *)(sp + (12)) = s4; /* 0x241cc: vstr s4, [sp, #12] */
    s0 = *(float *)(r4 + (20)); /* 0x241d0: vldr s0, [r4, #20] */
    s1 = s17; /* 0x241d4: vmov.f32 s1, s17 */
    s1 = s1 + (s0 * s26); /* 0x241d8: vmla.f32 s1, s0, s26 */
L241dc: r3 = r2 + (((uint32_t)r0 << 2)); /* 0x241dc: add.w r3, r2, r0, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x241e0: vldr s0, [r3] */
    fn = (s22 < s0); fz = (s22 == s0); fv = (s22 != s22 || s0 != s0); fc = !fn; /* 0x241e4: vcmpe.f32 s22, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x241e8: vmrs APSR_nzcv, fpscr */
    s2 = -(s0); /* 0x241ec: vneg.f32 s2, s0 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x241f0: vcmpe.f32 s0, #0 */
    s4 = (!z && n == v) ? s2 : s0; /* 0x241f4: vselgt.f32 s4, s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x241f8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24244; } /* 0x241fc: ble 0x24244 */
    s0 = s1; /* 0x241fe: vmov.f32 s0, s1 */
    s2 = s17; /* 0x24202: vmov.f32 s2, s17 */
    s0 = -(s0 * s4); /* 0x24206: vnmul.f32 s0, s0, s4 */
    s4 = s2; /* 0x2420a: vmov.f32 s4, s2 */
    r3 = r1 + (((uint32_t)r0 << 2)); /* 0x2420e: add.w r3, r1, r0, lsl #2 */
    s4 = s4 + (s0 * s3); /* 0x24212: vmla.f32 s4, s0, s3 */
    s0 = (s4 * s4); /* 0x24216: vmul.f32 s0, s4, s4 */
    s0 = (s0 * s0); /* 0x2421a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x2421e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x24222: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x24226: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x2422a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x2422e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x24232: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x24236: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x2423a: vmul.f32 s0, s0, s0 */
    s0 = (s2 - s0); /* 0x2423e: vsub.f32 s0, s2, s0 */
    goto L24284; /* 0x24242: b 0x24284 */
L24244: s0 = s1; /* 0x24244: vmov.f32 s0, s1 */
    r3 = r1 + (((uint32_t)r0 << 2)); /* 0x24248: add.w r3, r1, r0, lsl #2 */
    s2 = -(s0 * s4); /* 0x2424c: vnmul.f32 s2, s0, s4 */
    s0 = s17; /* 0x24250: vmov.f32 s0, s17 */
    s0 = s0 + (s2 * s3); /* 0x24254: vmla.f32 s0, s2, s3 */
    s0 = (s0 * s0); /* 0x24258: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x2425c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x24260: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x24264: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x24268: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x2426c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x24270: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x24274: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x24278: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x2427c: vmul.f32 s0, s0, s0 */
    s0 = (s0 - s17); /* 0x24280: vsub.f32 s0, s0, s17 */
L24284: flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x24284: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x24286: cmp r0, #0x4 */
    *(float *)(r3 + (0)) = s0; /* 0x24288: vstr s0, [r3] */
    if (n != v) { goto L241dc; } /* 0x2428c: blt 0x241dc */
    r1 = (uintptr_t)((uint8_t *)state + 184); /* 0x2428e: ldr r1, [pc, #0xcc] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x24290: movs r2, #0x90 */
    s16 = s22; /* 0x24292: vmov.f32 s16, s22 */
    r10 = r1; /* 0x24296: mov r10, r1 */
    r0 = r10 + (0x10); /* 0x24298: add.w r0, r10, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x2429c: bl 0x238b2 */
    s0 = *(float *)(sp + (16)); /* 0x242a0: vldr s0, [sp, #16] */
    r2 = (uintptr_t)((const uint8_t *)saturation_scale_and_fir + 4); /* 0x242a4: ldr r2, [pc, #0xb8] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x242a6: movs r0, #0x27 */
    *(float *)(r10 + (12)) = s0; /* 0x242a8: vstr s0, [r10, #12] */
    s0 = *(float *)(sp + (20)); /* 0x242ac: vldr s0, [sp, #20] */
    *(float *)(r10 + (8)) = s0; /* 0x242b0: vstr s0, [r10, #8] */
    s0 = *(float *)(sp + (24)); /* 0x242b4: vldr s0, [sp, #24] */
    *(float *)(r10 + (4)) = s0; /* 0x242b8: vstr s0, [r10, #4] */
    s0 = *(float *)(sp + (28)); /* 0x242bc: vldr s0, [sp, #28] */
    *(float *)(r10 + (0)) = s0; /* 0x242c0: vstr s0, [r10] */
L242c4: r3 = r2 + (((uint32_t)r0 << 2)); /* 0x242c4: add.w r3, r2, r0, lsl #2 */
    r1 = r10 + (((uint32_t)r0 << 2)); /* 0x242c8: add.w r1, r10, r0, lsl #2 */
    s3 = *(float *)(r3 + (0)); /* 0x242cc: vldr s3, [r3] */
    s1 = *(float *)(r1 + (0)); /* 0x242d0: vldr s1, [r1] */
    s2 = *(float *)(r3 + (-4)); /* 0x242d4: vldr s2, [r3, #-4] */
    s0 = *(float *)(r1 + (-4)); /* 0x242d8: vldr s0, [r1, #-4] */
    s16 = s16 + (s3 * s1); /* 0x242dc: vmla.f32 s16, s3, s1 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x242e0: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x242e2: cmp.w r0, #0xffffffff */
    s16 = s16 + (s2 * s0); /* 0x242e6: vmla.f32 s16, s2, s0 */
    if (!z && n == v) { goto L242c4; } /* 0x242ea: bgt 0x242c4 */
    r2 = (uintptr_t)((uint8_t *)state + 112); /* 0x242ec: ldr r2, [pc, #0x74] */
    *(float *)(r4 + (4)) = s18; /* 0x242ee: vstr s18, [r4, #4] */
    r12 = r2 - (0x18); /* 0x242f2: sub.w r12, r2, #0x18 */
    *(float *)(r2 + (0)) = s16; /* 0x242f6: vstr s16, [r2] */
    s0 = *(float *)(r12 + (0)); /* 0x242fa: vldr s0, [r12] */
    r0 = r2 + (0x30); /* 0x242fe: add.w r0, r2, #0x30 */
    s8 = *(float *)(r12 + (4)); /* 0x24302: vldr s8, [r12, #4] */
    s2 = (s16 * s0); /* 0x24306: vmul.f32 s2, s16, s0 */
    r3 = r2 + (0xc); /* 0x2430a: add.w r3, r2, #0xc */
    r10 = r2 - (0xc); /* 0x2430e: sub.w r10, r2, #0xc */
    r11 = r0 - (0x18); /* 0x24312: sub.w r11, r0, #0x18 */
    r1 = r0 + (0xc); /* 0x24316: add.w r1, r0, #0xc */
    lr = r0 - (0xc); /* 0x2431a: sub.w lr, r0, #0xc */
    goto L24368; /* 0x2431e: b 0x24368 */
L24368: s1 = *(float *)(r2 + (4)); /* 0x24368: vldr s1, [r2, #4] */
    s9 = *(float *)(r12 + (8)); /* 0x2436c: vldr s9, [r12, #8] */
    s7 = *(float *)(r2 + (8)); /* 0x24370: vldr s7, [r2, #8] */
    s2 = s2 + (s1 * s8); /* 0x24374: vmla.f32 s2, s1, s8 */
    s6 = *(float *)(r10 + (4)); /* 0x24378: vldr s6, [r10, #4] */
    s3 = *(float *)(r3 + (4)); /* 0x2437c: vldr s3, [r3, #4] */
    s0 = *(float *)(r3 + (8)); /* 0x24380: vldr s0, [r3, #8] */
    s5 = *(float *)(r10 + (8)); /* 0x24384: vldr s5, [r10, #8] */
    s4 = *(float *)(r10 + (0)); /* 0x24388: vldr s4, [r10] */
    s2 = s2 + (s7 * s9); /* 0x2438c: vmla.f32 s2, s7, s9 */
    s2 = s2 - (s3 * s6); /* 0x24390: vmls.f32 s2, s3, s6 */
    s2 = s2 - (s0 * s5); /* 0x24394: vmls.f32 s2, s0, s5 */
    s0 = (s2 / s4); /* 0x24398: vdiv.f32 s0, s2, s4 */
    *(float *)(r3 + (0)) = s0; /* 0x2439c: vstr s0, [r3] */
    *(float *)(r2 + (8)) = s1; /* 0x243a0: vstr s1, [r2, #8] */
    *(float *)(r2 + (4)) = s16; /* 0x243a4: vstr s16, [r2, #4] */
    *(float *)(r3 + (8)) = s3; /* 0x243a8: vstr s3, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x243ac: vstr s0, [r3, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x243b0: vstr s0, [r0] */
    s2 = *(float *)(r11 + (0)); /* 0x243b4: vldr s2, [r11] */
    s10 = *(float *)(r11 + (4)); /* 0x243b8: vldr s10, [r11, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x243bc: vldr s3, [r0, #4] */
    s2 = (s0 * s2); /* 0x243c0: vmul.f32 s2, s0, s2 */
    s9 = *(float *)(r11 + (8)); /* 0x243c4: vldr s9, [r11, #8] */
    s8 = *(float *)(r0 + (8)); /* 0x243c8: vldr s8, [r0, #8] */
    s7 = *(float *)(lr + (4)); /* 0x243cc: vldr s7, [lr, #4] */
    s2 = s2 + (s3 * s10); /* 0x243d0: vmla.f32 s2, s3, s10 */
    s4 = *(float *)(r1 + (4)); /* 0x243d4: vldr s4, [r1, #4] */
    s1 = *(float *)(r1 + (8)); /* 0x243d8: vldr s1, [r1, #8] */
    s6 = *(float *)(lr + (8)); /* 0x243dc: vldr s6, [lr, #8] */
    s5 = *(float *)(lr + (0)); /* 0x243e0: vldr s5, [lr] */
    s2 = s2 + (s8 * s9); /* 0x243e4: vmla.f32 s2, s8, s9 */
    s2 = s2 - (s4 * s7); /* 0x243e8: vmls.f32 s2, s4, s7 */
    s2 = s2 - (s1 * s6); /* 0x243ec: vmls.f32 s2, s1, s6 */
    s1 = (s2 / s5); /* 0x243f0: vdiv.f32 s1, s2, s5 */
    *(float *)(r1 + (0)) = s1; /* 0x243f4: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x243f8: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x243fc: vstr s0, [r0, #4] */
    *(float *)(r1 + (8)) = s4; /* 0x24400: vstr s4, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x24404: vstr s1, [r1, #4] */
    s0 = *(float *)(r4 + (28)); /* 0x24408: vldr s0, [r4, #28] */
    s3 = *(float *)(r4 + (12)); /* 0x2440c: vldr s3, [r4, #12] */
    s2 = (s17 - s0); /* 0x24410: vsub.f32 s2, s17, s0 */
    s2 = (s2 * s19); /* 0x24414: vmul.f32 s2, s2, s19 */
    s2 = s2 + (s0 * s1); /* 0x24418: vmla.f32 s2, s0, s1 */
    s0 = (s2 * s3); /* 0x2441c: vmul.f32 s0, s2, s3 */
    s0 = (s0 * s25); /* 0x24420: vmul.f32 s0, s0, s25 */
    *(float *)(r6 + (0)) = s0; /* 0x24424: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x24428: vstr s0, [r6, #4] */
L2442c: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x2442c: adds r5, r5, #0x2 */
    flags_sub(r5, r7, &n, &z, &c, &v); /* 0x2442e: cmp r5, r7 */
    if (n != v) { goto L23fb4; } /* 0x24430: blt.w 0x23fb4 */
    ; /* 0x24436: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x2443a: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
