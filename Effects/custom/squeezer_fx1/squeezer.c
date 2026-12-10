/* C transcription of Squeezer. Stock FX1 SHA-256: 9b044169a9f67a0ee7435ea5a535b2386a97c0fb0657e698f70a6e2ddaea0b1e */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[32];

#include "../comprosso_fx1/log10.h"
static const float knob_curve[] = {
    0x1.0101020000000p-8f,
};
static const float attack_curve[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.4f8b580000000p-17f,
    0x1.4f8b580000000p-17f, 0x1.4f8b580000000p-17f, 0x1.4f8b580000000p-17f, 0x1.4f8b580000000p-17f,
    0x1.4f8b580000000p-17f, 0x1.4f8b580000000p-17f, 0x1.4f8b580000000p-16f, 0x1.4f8b580000000p-16f,
    0x1.4f8b580000000p-16f, 0x1.f751040000000p-16f, 0x1.f751040000000p-16f, 0x1.f751040000000p-16f,
    0x1.4f8b580000000p-15f, 0x1.4f8b580000000p-15f, 0x1.a36e2e0000000p-15f, 0x1.f751040000000p-15f,
    0x1.f751040000000p-15f, 0x1.2599ee0000000p-14f, 0x1.4f8b580000000p-14f, 0x1.797cc40000000p-14f,
    0x1.a36e2e0000000p-14f, 0x1.cd5f9a0000000p-14f, 0x1.f751040000000p-14f, 0x1.2599ee0000000p-13f,
    0x1.3a92a40000000p-13f, 0x1.64840e0000000p-13f, 0x1.8e757a0000000p-13f, 0x1.b866e40000000p-13f,
    0x1.e258500000000p-13f, 0x1.0624de0000000p-12f, 0x1.1b1d920000000p-12f, 0x1.3a92a40000000p-12f,
    0x1.5a07b40000000p-12f, 0x1.797cc40000000p-12f, 0x1.a36e2e0000000p-12f, 0x1.c2e33e0000000p-12f,
    0x1.ecd4aa0000000p-12f, 0x1.0b630a0000000p-11f, 0x1.2599ee0000000p-11f, 0x1.3fd0d00000000p-11f,
    0x1.5a07b40000000p-11f, 0x1.743e960000000p-11f, 0x1.93b3a60000000p-11f, 0x1.b328b60000000p-11f,
    0x1.d7dbf40000000p-11f, 0x1.fc8f320000000p-11f, 0x1.13404e0000000p-10f, 0x1.2839040000000p-10f,
    0x1.3fd0d00000000p-10f, 0x1.57689c0000000p-10f, 0x1.6f00680000000p-10f, 0x1.8bd6620000000p-10f,
    0x1.a8ac5c0000000p-10f, 0x1.c582560000000p-10f, 0x1.e7967c0000000p-10f, 0x1.04d5520000000p-9f,
    0x1.172ef00000000p-9f, 0x1.2988900000000p-9f, 0x1.3d31ba0000000p-9f, 0x1.5379fa0000000p-9f,
    0x1.69c23c0000000p-9f, 0x1.815a080000000p-9f, 0x1.9a41600000000p-9f, 0x1.b478420000000p-9f,
    0x1.cffeb00000000p-9f, 0x1.ee24360000000p-9f, 0x1.0624de0000000p-8f, 0x1.16872c0000000p-8f,
    0x1.26e9780000000p-8f, 0x1.3943180000000p-8f, 0x1.4b9cb60000000p-8f, 0x1.5f45e00000000p-8f,
    0x1.7396d00000000p-8f, 0x1.89374c0000000p-8f, 0x1.a027520000000p-8f, 0x1.b7bf1e0000000p-8f,
    0x1.cffeb00000000p-8f, 0x1.ea35940000000p-8f, 0x1.028a1e0000000p-7f, 0x1.10f51a0000000p-7f,
    0x1.1fb3fa0000000p-7f, 0x1.2f1aa00000000p-7f, 0x1.3f290a0000000p-7f, 0x1.50331e0000000p-7f,
    0x1.61e4f80000000p-7f, 0x1.743e960000000p-7f, 0x1.873ffa0000000p-7f, 0x1.9b3d080000000p-7f,
    0x1.b035be0000000p-7f, 0x1.c5d6380000000p-7f, 0x1.dc725c0000000p-7f, 0x1.f40a280000000p-7f,
    0x1.0624de0000000p-6f, 0x1.12ec6c0000000p-6f, 0x1.2031ce0000000p-6f, 0x1.2df5060000000p-6f,
    0x1.3c36120000000p-6f, 0x1.4b1ee20000000p-6f, 0x1.5a85880000000p-6f, 0x1.6a93f20000000p-6f,
    0x1.7b4a240000000p-6f, 0x1.8ca81a0000000p-6f, 0x1.9e83e40000000p-6f, 0x1.b131660000000p-6f,
    0x1.c486ae0000000p-6f, 0x1.d883ba0000000p-6f, 0x1.ed527e0000000p-6f, 0x1.0164840000000p-5f,
    0x1.0c9d9e0000000p-5f, 0x1.182a9a0000000p-5f, 0x1.2420700000000p-5f, 0x1.307f240000000p-5f,
    0x1.3d46b20000000p-5f, 0x1.4a8c160000000p-5f, 0x1.584f4c0000000p-5f, 0x1.667b600000000p-5f,
    0x1.7525460000000p-5f, 0x1.844d020000000p-5f, 0x1.94078a0000000p-5f, 0x1.a43fe60000000p-5f,
    0x1.b4f6160000000p-5f, 0x1.c6540c0000000p-5f, 0x1.d82fd80000000p-5f, 0x1.ea9e6e0000000p-5f,
    0x1.fdb4cc0000000p-5f, 0x1.08aefc0000000p-4f, 0x1.12ccf60000000p-4f, 0x1.1d49520000000p-4f,
    0x1.280f120000000p-4f, 0x1.3333340000000p-4f, 0x1.3eb5b20000000p-4f, 0x1.4a8c160000000p-4f,
    0x1.56c0d60000000p-4f, 0x1.6353f80000000p-4f, 0x1.7045780000000p-4f, 0x1.7d9fd40000000p-4f,
    0x1.8b630a0000000p-4f, 0x1.9984a00000000p-4f, 0x1.a819900000000p-4f, 0x1.b721d60000000p-4f,
    0x1.c692f60000000p-4f, 0x1.d677700000000p-4f, 0x1.e6d9be0000000p-4f, 0x1.f7af640000000p-4f,
    0x1.0481700000000p-3f, 0x1.0d6a160000000p-3f, 0x1.1691a80000000p-3f, 0x1.1ff8220000000p-3f,
    0x1.29a8040000000p-3f, 0x1.339c0e0000000p-3f, 0x1.3dd4420000000p-3f, 0x1.4855da0000000p-3f,
    0x1.5320da0000000p-3f, 0x1.5e35400000000p-3f, 0x1.699d880000000p-3f, 0x1.754f380000000p-3f,
    0x1.814f8c0000000p-3f, 0x1.8da3c20000000p-3f, 0x1.9a4bdc0000000p-3f, 0x1.a747d80000000p-3f,
    0x1.b49cf60000000p-3f, 0x1.c24b340000000p-3f, 0x1.d052940000000p-3f, 0x1.deb8520000000p-3f,
    0x1.ed7c700000000p-3f, 0x1.fca42a0000000p-3f, 0x1.0615220000000p-2f, 0x1.0e09fe0000000p-2f,
    0x1.1635e80000000p-2f, 0x1.1e939e0000000p-2f, 0x1.2725c40000000p-2f, 0x1.2feef60000000p-2f,
    0x1.38f1d40000000p-2f, 0x1.422bbe0000000p-2f, 0x1.4b9f560000000p-2f, 0x1.554c980000000p-2f,
    0x1.5f36260000000p-2f, 0x1.695e9e0000000p-2f, 0x1.73c6000000000p-2f, 0x1.7e69ae0000000p-2f,
    0x1.8951820000000p-2f, 0x1.9478420000000p-2f, 0x1.9fe32a0000000p-2f, 0x1.ab94da0000000p-2f,
    0x1.b78ab00000000p-2f, 0x1.c3c7500000000p-2f, 0x1.d04ab60000000p-2f, 0x1.dd1a220000000p-2f,
    0x1.ea32f40000000p-2f, 0x1.f79a6c0000000p-2f, 0x1.02a6f40000000p-1f, 0x1.09a8040000000p-1f,
    0x1.10d1b80000000p-1f, 0x1.18255c0000000p-1f, 0x1.1fa1a00000000p-1f, 0x1.2749280000000p-1f,
    0x1.2f1aa00000000p-1f, 0x1.3719f80000000p-1f, 0x1.3f44920000000p-1f, 0x1.479d0a0000000p-1f,
    0x1.5024b40000000p-1f, 0x1.58da3c0000000p-1f, 0x1.61c0440000000p-1f, 0x1.6ad81a0000000p-1f,
    0x1.7420700000000p-1f, 0x1.7d9a960000000p-1f, 0x1.8749280000000p-1f, 0x1.912c280000000p-1f,
    0x1.9b43960000000p-1f, 0x1.a590c00000000p-1f, 0x1.b014f80000000p-1f, 0x1.bad18e0000000p-1f,
    0x1.c5c52e0000000p-1f, 0x1.d0f3cc0000000p-1f, 0x1.dc5d640000000p-1f, 0x1.e800a80000000p-1f,
    0x1.f3e1860000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
};
static const float release_curve[] = {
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

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x243b8: push {r4, r5, r6, lr} */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x243ba: ldr r1, [pc, #0x17c] */
    r12 = 0x0; /* 0x243bc: mov.w r12, #0x0 */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x243c0: ldr r4, [pc, #0x178] */
    r5 = (uintptr_t)((const uint8_t *)attack_curve + 0); /* 0x243c2: ldr r5, [pc, #0x184] */
    r6 = (uintptr_t)((const uint8_t *)release_curve + 0); /* 0x243c4: ldr r6, [pc, #0x184] */
    r3 = (uintptr_t)((uint8_t *)state + 76); /* 0x243c6: ldr r3, [pc, #0x17c] */
    s1 = 0x0.0p+0f; /* 0x243c8: vldr s1, [pc, #372] */
    ; /* 0x243cc: vpush {d8} */
    r2 = *(uint16_t *)(r0 + (0)); /* 0x243d0: ldrh r2, [r0] */
    s2 = *(float *)(r1 + (0)); /* 0x243d2: vldr s2, [r1] */
    s0 = from_bits(r2); /* 0x243d6: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x243da: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s2); /* 0x243de: vmul.f32 s0, s0, s2 */
    *(float *)(r4 + (24)) = s0; /* 0x243e2: vstr s0, [r4, #24] */
    r2 = *(uint16_t *)(r0 + (0x2)); /* 0x243e6: ldrh r2, [r0, #0x2] */
    s0 = from_bits(r2); /* 0x243e8: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x243ec: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s2); /* 0x243f0: vmul.f32 s0, s0, s2 */
    *(float *)(r4 + (32)) = s0; /* 0x243f4: vstr s0, [r4, #32] */
    r2 = *(uint16_t *)(r0 + (0x4)); /* 0x243f8: ldrh r2, [r0, #0x4] */
    s0 = from_bits(r2); /* 0x243fa: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x243fe: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s2); /* 0x24402: vmul.f32 s0, s0, s2 */
    *(float *)(r4 + (40)) = s0; /* 0x24406: vstr s0, [r4, #40] */
    r2 = *(uint16_t *)(r0 + (0x6)); /* 0x2440a: ldrh r2, [r0, #0x6] */
    r2 = *(AliasWord *)(r5 + (((uint32_t)r2 << 2))); /* 0x2440c: ldr.w r2, [r5, r2, lsl #2] */
    *(AliasWord *)(r4 + (0x30)) = r2; /* 0x24410: str r2, [r4, #0x30] */
    r5 = *(uint16_t *)(r0 + (0x8)); /* 0x24412: ldrh r5, [r0, #0x8] */
    r5 = r6 + (((uint32_t)r5 << 2)); /* 0x24414: add.w r5, r6, r5, lsl #2 */
    s0 = *(float *)(r5 + (0)); /* 0x24418: vldr s0, [r5] */
    *(float *)(r4 + (56)) = s0; /* 0x2441c: vstr s0, [r4, #56] */
    r5 = *(uint16_t *)(r0 + (0xa)); /* 0x24420: ldrh r5, [r0, #0xa] */
    s0 = from_bits(r5); /* 0x24422: vmov s0, r5 */
    s0 = (float)to_bits(s0); /* 0x24426: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s2); /* 0x2442a: vmul.f32 s0, s0, s2 */
    *(float *)(r4 + (64)) = s0; /* 0x2442e: vstr s0, [r4, #64] */
    r0 = *(uint16_t *)(r0 + (0xc)); /* 0x24432: ldrh r0, [r0, #0xc] */
    s0 = from_bits(r0); /* 0x24434: vmov s0, r0 */
    r0 = r2; /* 0x24438: mov r0, r2 */
    s0 = (float)to_bits(s0); /* 0x2443a: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s2); /* 0x2443e: vmul.f32 s0, s0, s2 */
    *(float *)(r4 + (72)) = s0; /* 0x24442: vstr s0, [r4, #72] */
    *(float *)(r4 + (16)) = s1; /* 0x24446: vstr s1, [r4, #16] */
    *(AliasWord *)(r3 + (0)) = r12; /* 0x2444a: str.w r12, [r3] */
    *(AliasWord *)(r3 + (0x4)) = r12; /* 0x2444e: str.w r12, [r3, #0x4] */
    *(AliasWord *)(r3 + (0x8)) = r12; /* 0x24452: str.w r12, [r3, #0x8] */
    *(AliasWord *)(r3 + (0xc)) = r12; /* 0x24456: str.w r12, [r3, #0xc] */
    *(AliasWord *)(r3 + (0x10)) = r12; /* 0x2445a: str.w r12, [r3, #0x10] */
    *(AliasWord *)(r3 + (0x14)) = r12; /* 0x2445e: str.w r12, [r3, #0x14] */
    ; /* 0x24462: bl 0x24f50 */
    ;
    ;
    ; /* 0x2446e: bl 0x24b80 */
    r0 = to_bits((float)((double)from_bits(r0) * 0x1.999999999999ap-4 + 0x1.89374bc6a7efap-9));
    ;
    ; /* 0x2447a: bl 0x24a30 */
    ; /* 0x2447e: bl 0x249cc */
    s0 = from_bits(r0); /* 0x24482: vmov s0, r0 */
    s16 = 0x1.5888000000000p+15f; /* 0x24486: vldr s16, [pc, #216] */
    s17 = -0x1.193dda0000000p+1f; /* 0x2448a: vldr s17, [pc, #216] */
    *(float *)(r4 + (0)) = s0; /* 0x2448e: vstr s0, [r4] */
    s1 = (s0 * s16); /* 0x24492: vmul.f32 s1, s0, s16 */
    s0 = (s17 / s1); /* 0x24496: vdiv.f32 s0, s17, s1 */
    s0 = stock_drive_exp(s0); /* 0x2449a: bl 0x2399c */
    *(float *)(r4 + (4)) = s0; /* 0x2449e: vstr s0, [r4, #4] */
    r0 = *(AliasWord *)(r4 + (0x38)); /* 0x244a2: ldr r0, [r4, #0x38] */
    ; /* 0x244a4: bl 0x24f50 */
    r0 = to_bits((float)((double)from_bits(r0) + 0x1.47ae147ae147bp-7));
    ;
    ; /* 0x244b0: bl 0x24a30 */
    ; /* 0x244b4: bl 0x249cc */
    s0 = from_bits(r0); /* 0x244b8: vmov s0, r0 */
    *(float *)(r4 + (8)) = s0; /* 0x244bc: vstr s0, [r4, #8] */
    s1 = (s0 * s16); /* 0x244c0: vmul.f32 s1, s0, s16 */
    s0 = (s17 / s1); /* 0x244c4: vdiv.f32 s0, s17, s1 */
    s0 = stock_drive_exp(s0); /* 0x244c8: bl 0x2399c */
    *(float *)(r4 + (12)) = s0; /* 0x244cc: vstr s0, [r4, #12] */
    s0 = *(float *)(r4 + (64)); /* 0x244d0: vldr s0, [r4, #64] */
    s1 = 0x1.1062620000000p+0f; /* 0x244d4: vldr s1, [pc, #152] */
    s2 = 0x1.21f9d20000000p+0f; /* 0x244d8: vldr s2, [pc, #152] */
    s8 = -0x1.093c0e0000000p+1f; /* 0x244dc: vldr s8, [pc, #164] */
    s4 = 0x1.55b1480000000p+1f; /* 0x244e0: vldr s4, [pc, #164] */
    s3 = 0x1.192e1a0000000p+1f; /* 0x244e4: vldr s3, [pc, #168] */
    s7 = 0x1.8ee9ca0000000p+0f; /* 0x244e8: vldr s7, [pc, #148] */
    s9 = 0x1.093c0e0000000p+1f; /* 0x244ec: vldr s9, [pc, #136] */
    s5 = 0x1.2f76ac0000000p+2f; /* 0x244f0: vldr s5, [pc, #136] */
    s2 = s2 + (s0 * s1); /* 0x244f4: vmla.f32 s2, s0, s1 */
    s4 = -s4 + (s0 * s8); /* 0x244f8: vnmls.f32 s4, s0, s8 */
    s3 = -s3 + (s0 * s1); /* 0x244fc: vnmls.f32 s3, s0, s1 */
    r0 = (uintptr_t)((uint8_t *)state + 100); /* 0x24500: ldr r0, [pc, #0x90] */
    s6 = 0x1.4774e60000000p+1f; /* 0x24502: vldr s6, [pc, #136] */
    s1 = (s0 + s7); /* 0x24506: vadd.f32 s1, s0, s7 */
    s5 = s5 - (s0 * s9); /* 0x2450a: vmls.f32 s5, s0, s9 */
    s0 = (s0 - s6); /* 0x2450e: vsub.f32 s0, s0, s6 */
    *(float *)(r0 + (0)) = s1; /* 0x24512: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x24516: vstr s4, [r0, #4] */
    r1 = r0 + (0xc); /* 0x2451a: add.w r1, r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x2451e: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s0; /* 0x24522: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x24526: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x2452a: vstr s3, [r1, #8] */
    ; /* 0x2452e: vpop {d8} */
    return; /* 0x24532: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x24598: push.w {r4, r5, r6, r7, r8, r9, r10, lr} */
    r6 = r1; /* 0x2459c: mov r6, r1 */
    r7 = r0; /* 0x2459e: mov r7, r0 */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x245a0: ldr r0, [pc, #0x38c] */
    r5 = 0x0; z = (r5 == 0); n = ((int32_t)r5 < 0); /* 0x245a2: movs r5, #0x0 */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x245a4: ldr r4, [pc, #0x38c] */
    r3 = (uintptr_t)((const uint8_t *)attack_curve + 0); /* 0x245a6: ldr r3, [pc, #0x390] */
    ; /* 0x245a8: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x245ac: ldrh r1, [r2] */
    s1 = *(float *)(r0 + (0)); /* 0x245ae: vldr s1, [r0] */
    s0 = from_bits(r1); /* 0x245b2: vmov s0, r1 */
    r8 = (uintptr_t)on;
    s0 = (float)to_bits(s0); /* 0x245ba: vcvt.f32.u32 s0, s0 */
    s2 = (s0 * s1); /* 0x245be: vmul.f32 s2, s0, s1 */
    *(float *)(r4 + (20)) = s2; /* 0x245c2: vstr s2, [r4, #20] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x245c6: ldrh r1, [r2, #0x2] */
    s0 = from_bits(r1); /* 0x245c8: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x245cc: vcvt.f32.u32 s0, s0 */
    s3 = (s0 * s1); /* 0x245d0: vmul.f32 s3, s0, s1 */
    *(float *)(r4 + (28)) = s3; /* 0x245d4: vstr s3, [r4, #28] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x245d8: ldrh r1, [r2, #0x4] */
    s0 = from_bits(r1); /* 0x245da: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x245de: vcvt.f32.u32 s0, s0 */
    s1 = (s0 * s1); /* 0x245e2: vmul.f32 s1, s0, s1 */
    *(float *)(r4 + (36)) = s1; /* 0x245e6: vstr s1, [r4, #36] */
    r1 = *(uint16_t *)(r2 + (0x6)); /* 0x245ea: ldrh r1, [r2, #0x6] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x245ec: add.w r1, r3, r1, lsl #2 */
    r3 = (uintptr_t)((const uint8_t *)release_curve + 0); /* 0x245f0: ldr r3, [pc, #0x348] */
    s0 = *(float *)(r1 + (0)); /* 0x245f2: vldr s0, [r1] */
    *(float *)(r4 + (44)) = s0; /* 0x245f6: vstr s0, [r4, #44] */
    r1 = *(uint16_t *)(r2 + (0x8)); /* 0x245fa: ldrh r1, [r2, #0x8] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x245fc: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x24600: vldr s0, [r1] */
    *(float *)(r4 + (52)) = s0; /* 0x24604: vstr s0, [r4, #52] */
    r1 = *(uint16_t *)(r2 + (0xa)); /* 0x24608: ldrh r1, [r2, #0xa] */
    s4 = *(float *)(r0 + (0)); /* 0x2460a: vldr s4, [r0] */
    s0 = from_bits(r1); /* 0x2460e: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x24612: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s4); /* 0x24616: vmul.f32 s0, s0, s4 */
    *(float *)(r4 + (60)) = s0; /* 0x2461a: vstr s0, [r4, #60] */
    r1 = *(uint16_t *)(r2 + (0xc)); /* 0x2461e: ldrh r1, [r2, #0xc] */
    s0 = from_bits(r1); /* 0x24620: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x24624: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s4); /* 0x24628: vmul.f32 s0, s0, s4 */
    *(float *)(r4 + (68)) = s0; /* 0x2462c: vstr s0, [r4, #68] */
    *(float *)(r4 + (24)) = s2; /* 0x24630: vstr s2, [r4, #24] */
    *(float *)(r4 + (32)) = s3; /* 0x24634: vstr s3, [r4, #32] */
    s3 = 0x1.47ae140000000p-8f; /* 0x24638: vldr s3, [pc, #772] */
    s2 = *(float *)(r4 + (40)); /* 0x2463c: vldr s2, [r4, #40] */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x24640: vcmp.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24644: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24676; } /* 0x24648: beq 0x24676 */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x2464a: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2464e: vmrs APSR_nzcv, fpscr */
    s4 = s3; /* 0x24652: vmov.f32 s4, s3 */
    if (z || n != v) { goto L24668; } /* 0x24656: ble 0x24668 */
    s2 = (s2 + s4); /* 0x24658: vadd.f32 s2, s2, s4 */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x2465c: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24660: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L2467a; } /* 0x24664: ble 0x2467a */
    goto L24676; /* 0x24666: b 0x24676 */
L24668: s2 = (s2 - s4); /* 0x24668: vsub.f32 s2, s2, s4 */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x2466c: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24670: vmrs APSR_nzcv, fpscr */
    if (c) { goto L2467a; } /* 0x24674: bhs 0x2467a */
L24676: s2 = s1; /* 0x24676: vmov.f32 s2, s1 */
L2467a: *(float *)(r4 + (40)) = s2; /* 0x2467a: vstr s2, [r4, #40] */
    s1 = *(float *)(r4 + (72)); /* 0x2467e: vldr s1, [r4, #72] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24682: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24686: vmrs APSR_nzcv, fpscr */
    if (z) { goto L246b4; } /* 0x2468a: beq 0x246b4 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x2468c: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24690: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L246a6; } /* 0x24694: ble 0x246a6 */
    s1 = (s1 + s3); /* 0x24696: vadd.f32 s1, s1, s3 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x2469a: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2469e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L246b8; } /* 0x246a2: ble 0x246b8 */
    goto L246b4; /* 0x246a4: b 0x246b4 */
L246a6: s1 = (s1 - s3); /* 0x246a6: vsub.f32 s1, s1, s3 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x246aa: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x246ae: vmrs APSR_nzcv, fpscr */
    if (c) { goto L246b8; } /* 0x246b2: bhs 0x246b8 */
L246b4: s1 = s0; /* 0x246b4: vmov.f32 s1, s0 */
L246b8: flags_sub(r6, 0x0, &n, &z, &c, &v); /* 0x246b8: cmp r6, #0x0 */
    *(float *)(r4 + (72)) = s1; /* 0x246ba: vstr s1, [r4, #72] */
    ; /* 0x246be: itt le */
    ; /* 0x246c0: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x246c4: pople.w {r4, r5, r6, r7, r8, r9, r10, pc} */
    s30 = -0x1.9000000000000p+5f; /* 0x246c8: vldr s30, [pc, #632] */
    s31 = 1.900000e+01f; /* 0x246cc: vmov.f32 s31, #1.900000e+01 */
    ;
    ;
    s28 = 0x1.5888000000000p+15f; /* 0x246d8: vldr s28, [pc, #636] */
    s29 = -0x1.193dda0000000p+1f; /* 0x246dc: vldr s29, [pc, #636] */
    ;
    s21 = 0x1.1062620000000p+0f; /* 0x246e4: vldr s21, [pc, #640] */
L246e8: s18 = 1.000000e+00f; /* 0x246e8: vmov.f32 s18, #1.000000e+00 */
    s0 = *(float *)(r4 + (32)); /* 0x246ec: vldr s0, [r4, #32] */
    s20 = s18; /* 0x246f0: vmov.f32 s20, s18 */
    s1 = *(float *)(r4 + (24)); /* 0x246f4: vldr s1, [r4, #24] */
    s20 = s20 + (s0 * s31); /* 0x246f8: vmla.f32 s20, s0, s31 */
    r0 = *(uint8_t *)(r8 + (0)); /* 0x246fc: ldrb.w r0, [r8] */
    s17 = (s1 * s30); /* 0x24700: vmul.f32 s17, s1, s30 */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x24704: cmp r0, #0x0 */
    if (z) { goto L247fe; } /* 0x24706: beq 0x247fe */
    s1 = *(float *)(r4 + (48)); /* 0x24708: vldr s1, [r4, #48] */
    s0 = *(float *)(r4 + (44)); /* 0x2470c: vldr s0, [r4, #44] */
    r9 = r7 + (((uint32_t)r5 << 2)); /* 0x24710: add.w r9, r7, r5, lsl #2 */
    s16 = *(float *)(r9 + (0)); /* 0x24714: vldr s16, [r9] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24718: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2471c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L2475a; } /* 0x24720: beq 0x2475a */
    *(float *)(r4 + (48)) = s0; /* 0x24722: vstr s0, [r4, #48] */
    r0 = to_bits(s0); /* 0x24726: vmov r0, s0 */
    ; /* 0x2472a: bl 0x24f50 */
    ;
    ; /* 0x24732: bl 0x24b80 */
    r0 = to_bits((float)((double)from_bits(r0) * 0x1.999999999999ap-4 + 0x1.89374bc6a7efap-9));
    ; /* 0x2473a: bl 0x24a30 */
    ; /* 0x2473e: bl 0x249cc */
    s0 = from_bits(r0); /* 0x24742: vmov s0, r0 */
    *(float *)(r4 + (0)) = s0; /* 0x24746: vstr s0, [r4] */
    s1 = (s0 * s28); /* 0x2474a: vmul.f32 s1, s0, s28 */
    s0 = (s29 / s1); /* 0x2474e: vdiv.f32 s0, s29, s1 */
    s0 = stock_drive_exp(s0); /* 0x24752: bl 0x2399c */
    *(float *)(r4 + (4)) = s0; /* 0x24756: vstr s0, [r4, #4] */
L2475a: s1 = *(float *)(r4 + (56)); /* 0x2475a: vldr s1, [r4, #56] */
    s0 = *(float *)(r4 + (52)); /* 0x2475e: vldr s0, [r4, #52] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24762: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24766: vmrs APSR_nzcv, fpscr */
    if (z) { goto L2479c; } /* 0x2476a: beq 0x2479c */
    *(float *)(r4 + (56)) = s0; /* 0x2476c: vstr s0, [r4, #56] */
    r0 = to_bits(s0); /* 0x24770: vmov r0, s0 */
    ; /* 0x24774: bl 0x24f50 */
    r0 = to_bits((float)((double)from_bits(r0) + 0x1.47ae147ae147bp-7));
    ; /* 0x2477c: bl 0x24a30 */
    ; /* 0x24780: bl 0x249cc */
    s0 = from_bits(r0); /* 0x24784: vmov s0, r0 */
    *(float *)(r4 + (8)) = s0; /* 0x24788: vstr s0, [r4, #8] */
    s1 = (s0 * s28); /* 0x2478c: vmul.f32 s1, s0, s28 */
    s0 = (s29 / s1); /* 0x24790: vdiv.f32 s0, s29, s1 */
    s0 = stock_drive_exp(s0); /* 0x24794: bl 0x2399c */
    *(float *)(r4 + (12)) = s0; /* 0x24798: vstr s0, [r4, #12] */
L2479c: s1 = *(float *)(r4 + (64)); /* 0x2479c: vldr s1, [r4, #64] */
    s0 = *(float *)(r4 + (60)); /* 0x247a0: vldr s0, [r4, #60] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x247a4: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x247a8: vmrs APSR_nzcv, fpscr */
    if (z) { goto L2480c; } /* 0x247ac: beq 0x2480c */
    *(float *)(r4 + (64)) = s0; /* 0x247ae: vstr s0, [r4, #64] */
    s1 = 0x1.21f9d20000000p+0f; /* 0x247b2: vldr s1, [pc, #440] */
    s8 = 0x1.093c0e0000000p+1f; /* 0x247b6: vldr s8, [pc, #440] */
    s3 = 0x1.2f76ac0000000p+2f; /* 0x247ba: vldr s3, [pc, #440] */
    s7 = 0x1.8ee9ca0000000p+0f; /* 0x247be: vldr s7, [pc, #440] */
    s5 = -0x1.093c0e0000000p+1f; /* 0x247c2: vldr s5, [pc, #440] */
    s4 = 0x1.55b1480000000p+1f; /* 0x247c6: vldr s4, [pc, #440] */
    s6 = 0x1.4774e60000000p+1f; /* 0x247ca: vldr s6, [pc, #440] */
    s2 = 0x1.192e1a0000000p+1f; /* 0x247ce: vldr s2, [pc, #440] */
    s4 = -s4 + (s0 * s5); /* 0x247d2: vnmls.f32 s4, s0, s5 */
    r0 = (uintptr_t)((uint8_t *)state + 100); /* 0x247d6: ldr r0, [pc, #0x1b4] */
    s5 = (s0 + s7); /* 0x247d8: vadd.f32 s5, s0, s7 */
    s1 = s1 + (s0 * s21); /* 0x247dc: vmla.f32 s1, s0, s21 */
    s3 = s3 - (s0 * s8); /* 0x247e0: vmls.f32 s3, s0, s8 */
    s2 = -s2 + (s0 * s21); /* 0x247e4: vnmls.f32 s2, s0, s21 */
    *(float *)(r0 + (0)) = s5; /* 0x247e8: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x247ec: vstr s4, [r0, #4] */
    s6 = (s0 - s6); /* 0x247f0: vsub.f32 s6, s0, s6 */
    *(float *)(r0 + (8)) = s1; /* 0x247f4: vstr s1, [r0, #8] */
    r1 = r0 + (0xc); /* 0x247f8: add.w r1, r0, #0xc */
    goto L24800; /* 0x247fc: b 0x24800 */
L247fe: goto L2491c; /* 0x247fe: b 0x2491c */
L24800: *(float *)(r1 + (0)) = s6; /* 0x24800: vstr s6, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x24804: vstr s3, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x24808: vstr s2, [r1, #8] */
L2480c: s0 = __builtin_fabsf(s16); /* 0x2480c: vabs.f32 s0, s16 */
    s0 = compressor_log10(s0); /* 0x24810: bl 0x23b84 */
    s2 = 2.000000e+01f; /* 0x24814: vmov.f32 s2, #2.000000e+01 */
    s0 = (s0 * s2); /* 0x24818: vmul.f32 s0, s0, s2 */
    fn = (s0 < s17); fz = (s0 == s17); fv = (s0 != s0 || s17 != s17); fc = !fn; /* 0x2481c: vcmpe.f32 s0, s17 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24820: vmrs APSR_nzcv, fpscr */
    ; /* 0x24824: it lo */
    if (!c) { s1 = s0; } /* 0x24826: vmovlo.f32 s1, s0 */
    if (!c) { goto L24838; } /* 0x2482a: blo 0x24838 */
    s1 = (s0 - s17); /* 0x2482c: vsub.f32 s1, s0, s17 */
    s3 = (s1 / s20); /* 0x24830: vdiv.f32 s3, s1, s20 */
    s1 = (s3 + s17); /* 0x24834: vadd.f32 s1, s3, s17 */
L24838: s3 = *(float *)(r4 + (16)); /* 0x24838: vldr s3, [r4, #16] */
    s0 = (s1 - s0); /* 0x2483c: vsub.f32 s0, s1, s0 */
    fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x24840: vcmpe.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24844: vmrs APSR_nzcv, fpscr */
    if (c && !z) { goto L2485c; } /* 0x24848: bhi 0x2485c */
    s1 = *(float *)(r4 + (4)); /* 0x2484a: vldr s1, [r4, #4] */
    s19 = (s1 * s3); /* 0x2484e: vmul.f32 s19, s1, s3 */
    s1 = (s18 - s1); /* 0x24852: vsub.f32 s1, s18, s1 */
    s19 = s19 + (s1 * s0); /* 0x24856: vmla.f32 s19, s1, s0 */
    goto L24876; /* 0x2485a: b 0x24876 */
L2485c: fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x2485c: vcmpe.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24860: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L24876; } /* 0x24864: ble 0x24876 */
    s1 = *(float *)(r4 + (12)); /* 0x24866: vldr s1, [r4, #12] */
    s19 = (s1 * s3); /* 0x2486a: vmul.f32 s19, s1, s3 */
    s1 = (s18 - s1); /* 0x2486e: vsub.f32 s1, s18, s1 */
    s19 = s19 + (s1 * s0); /* 0x24872: vmla.f32 s19, s1, s0 */
L24876: s0 = 1.000000e+01f; /* 0x24876: vmov.f32 s0, #1.000000e+01 */
    *(float *)(r4 + (16)) = s19; /* 0x2487a: vstr s19, [r4, #16] */
    s1 = (s19 / s2); /* 0x2487e: vdiv.f32 s1, s19, s2 */
    s0 = stock_gain_pow10(s1); /* 0x24882: bl 0x23d04 */
    s2 = *(float *)(r4 + (72)); /* 0x24886: vldr s2, [r4, #72] */
    s4 = (s16 * s0); /* 0x2488a: vmul.f32 s4, s16, s0 */
    s1 = 7.000000e+00f; /* 0x2488e: vmov.f32 s1, #7.000000e+00 */
    s0 = (s18 - s2); /* 0x24892: vsub.f32 s0, s18, s2 */
    s3 = *(float *)(r4 + (40)); /* 0x24896: vldr s3, [r4, #40] */
    s1 = (s4 * s1); /* 0x2489a: vmul.f32 s1, s4, s1 */
    r1 = (uintptr_t)((uint8_t *)state + 76); /* 0x2489e: ldr r1, [pc, #0xf0] */
    s0 = (s0 * s16); /* 0x248a0: vmul.f32 s0, s0, s16 */
    r2 = r1 + (0x18); /* 0x248a4: add.w r2, r1, #0x18 */
    r0 = r1 + (0xc); /* 0x248a8: add.w r0, r1, #0xc */
    r3 = r0 + (0x18); /* 0x248ac: add.w r3, r0, #0x18 */
    s0 = s0 + (s2 * s1); /* 0x248b0: vmla.f32 s0, s2, s1 */
    s2 = (s0 * s3); /* 0x248b4: vmul.f32 s2, s0, s3 */
    *(float *)(r1 + (0)) = s2; /* 0x248b8: vstr s2, [r1] */
    s0 = *(float *)(r2 + (0)); /* 0x248bc: vldr s0, [r2] */
    s10 = *(float *)(r2 + (4)); /* 0x248c0: vldr s10, [r2, #4] */
    s4 = *(float *)(r1 + (4)); /* 0x248c4: vldr s4, [r1, #4] */
    s0 = (s2 * s0); /* 0x248c8: vmul.f32 s0, s2, s0 */
    s9 = *(float *)(r2 + (8)); /* 0x248cc: vldr s9, [r2, #8] */
    s8 = *(float *)(r1 + (8)); /* 0x248d0: vldr s8, [r1, #8] */
    s7 = *(float *)(r3 + (4)); /* 0x248d4: vldr s7, [r3, #4] */
    s0 = s0 + (s4 * s10); /* 0x248d8: vmla.f32 s0, s4, s10 */
    s3 = *(float *)(r0 + (4)); /* 0x248dc: vldr s3, [r0, #4] */
    s1 = *(float *)(r0 + (8)); /* 0x248e0: vldr s1, [r0, #8] */
    s6 = *(float *)(r3 + (8)); /* 0x248e4: vldr s6, [r3, #8] */
    s5 = *(float *)(r3 + (0)); /* 0x248e8: vldr s5, [r3] */
    s0 = s0 + (s8 * s9); /* 0x248ec: vmla.f32 s0, s8, s9 */
    s0 = s0 - (s3 * s7); /* 0x248f0: vmls.f32 s0, s3, s7 */
    s0 = s0 - (s1 * s6); /* 0x248f4: vmls.f32 s0, s1, s6 */
    s1 = (s0 / s5); /* 0x248f8: vdiv.f32 s1, s0, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x248fc: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s4; /* 0x24900: vstr s4, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x24904: vstr s2, [r1, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x24908: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x2490c: vstr s1, [r0, #4] */
    *(float *)(r9 + (0)) = s1; /* 0x24910: vstr s1, [r9] */
    s0 = *(float *)(r0 + (0)); /* 0x24914: vldr s0, [r0] */
    *(float *)(r9 + (4)) = s0; /* 0x24918: vstr s0, [r9, #4] */
L2491c: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x2491c: adds r5, r5, #0x2 */
    flags_sub(r5, r6, &n, &z, &c, &v); /* 0x2491e: cmp r5, r6 */
    if (n != v) { goto L246e8; } /* 0x24920: blt.w 0x246e8 */
    ; /* 0x24924: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x24928: pop.w {r4, r5, r6, r7, r8, r9, r10, pc} */
}

AMPERO_EFFECT(init, process);
