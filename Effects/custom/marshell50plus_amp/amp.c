/* C transcription of Marshell50Plus. Stock AMP SHA-256: 309fa548aa0732d999e56fe8d2a4075fd97287bff1e07d479d91a3746fdc6acd */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[384];

#include "coefficients.h"
static const float knob_curve[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.4f8b580000000p-16f,
    0x1.f751040000000p-15f, 0x1.2599ee0000000p-13f, 0x1.0624de0000000p-12f, 0x1.a36e2e0000000p-12f,
    0x1.2ad81a0000000p-11f, 0x1.98f1d40000000p-11f, 0x1.0b630a0000000p-10f, 0x1.522a700000000p-10f,
    0x1.a0cf180000000p-10f, 0x1.f751040000000p-10f, 0x1.2c27a60000000p-9f, 0x1.5f45e00000000p-9f,
    0x1.97a2480000000p-9f, 0x1.d3ed520000000p-9f, 0x1.0a13800000000p-8f, 0x1.2ccf6c0000000p-8f,
    0x1.50dae40000000p-8f, 0x1.7785720000000p-8f, 0x1.a027520000000p-8f, 0x1.cac0840000000p-8f,
    0x1.f751040000000p-8f, 0x1.13404e0000000p-7f, 0x1.2b7fe00000000p-7f, 0x1.450efe0000000p-7f,
    0x1.5f99c40000000p-7f, 0x1.7b20320000000p-7f, 0x1.97a2480000000p-7f, 0x1.b573ea0000000p-7f,
    0x1.d441360000000p-7f, 0x1.f3b6460000000p-7f, 0x1.0a3d700000000p-6f, 0x1.1b47840000000p-6f,
    0x1.2ca57a0000000p-6f, 0x1.3e81460000000p-6f, 0x1.5104d60000000p-6f, 0x1.64063a0000000p-6f,
    0x1.7785720000000p-6f, 0x1.8b82800000000p-6f, 0x1.a027520000000p-6f, 0x1.b520080000000p-6f,
    0x1.cac0840000000p-6f, 0x1.e0ded20000000p-6f, 0x1.f77af60000000p-6f, 0x1.074a780000000p-5f,
    0x1.132b560000000p-5f, 0x1.1f36260000000p-5f, 0x1.2b94da0000000p-5f, 0x1.3832760000000p-5f,
    0x1.450efe0000000p-5f, 0x1.523f680000000p-5f, 0x1.5f99c40000000p-5f, 0x1.6d48020000000p-5f,
    0x1.7b20320000000p-5f, 0x1.89613e0000000p-5f, 0x1.97cc3a0000000p-5f, 0x1.a676200000000p-5f,
    0x1.b573ea0000000p-5f, 0x1.c49ba60000000p-5f, 0x1.d417440000000p-5f, 0x1.e3d1cc0000000p-5f,
    0x1.f3cb3e0000000p-5f, 0x1.020c4a0000000p-4f, 0x1.0a47ec0000000p-4f, 0x1.12ad820000000p-4f,
    0x1.1b328c0000000p-4f, 0x1.23d70a0000000p-4f, 0x1.2ca57a0000000p-4f, 0x1.3588e40000000p-4f,
    0x1.3e963e0000000p-4f, 0x1.47b8900000000p-4f, 0x1.5104d60000000p-4f, 0x1.5a7b0c0000000p-4f,
    0x1.64063a0000000p-4f, 0x1.6db0de0000000p-4f, 0x1.7785720000000p-4f, 0x1.81797c0000000p-4f,
    0x1.8b8cfc0000000p-4f, 0x1.95bff00000000p-4f, 0x1.a01cd60000000p-4f, 0x1.aa8eb40000000p-4f,
    0x1.b52a840000000p-4f, 0x1.bfe5ca0000000p-4f, 0x1.cac0840000000p-4f, 0x1.d5bab20000000p-4f,
    0x1.e0d4560000000p-4f, 0x1.ec17ec0000000p-4f, 0x1.f77af60000000p-4f, 0x1.017eba0000000p-3f,
    0x1.074fb60000000p-3f, 0x1.0d306a0000000p-3f, 0x1.1326180000000p-3f, 0x1.1926420000000p-3f,
    0x1.1f3b640000000p-3f, 0x1.2560420000000p-3f, 0x1.2b94da0000000p-3f, 0x1.31de6a0000000p-3f,
    0x1.3832760000000p-3f, 0x1.3e9b7c0000000p-3f, 0x1.45143c0000000p-3f, 0x1.4b9cb60000000p-3f,
    0x1.5234ec0000000p-3f, 0x1.58dcdc0000000p-3f, 0x1.5f99c40000000p-3f, 0x1.6666660000000p-3f,
    0x1.6d42c40000000p-3f, 0x1.742edc0000000p-3f, 0x1.7b2aae0000000p-3f, 0x1.82363c0000000p-3f,
    0x1.8956c00000000p-3f, 0x1.9087020000000p-3f, 0x1.97c6fc0000000p-3f, 0x1.9f16b20000000p-3f,
    0x1.a676200000000p-3f, 0x1.adea8a0000000p-3f, 0x1.b5696e0000000p-3f, 0x1.bcfd4c0000000p-3f,
    0x1.c4a0e40000000p-3f, 0x1.cc54360000000p-3f, 0x1.d41c820000000p-3f, 0x1.dbef4a0000000p-3f,
    0x1.e3d70a0000000p-3f, 0x1.ebce860000000p-3f, 0x1.f3d5ba0000000p-3f, 0x1.fbecaa0000000p-3f,
    0x1.020c4a0000000p-2f, 0x1.06277c0000000p-2f, 0x1.0a4d2c0000000p-2f, 0x1.0e7ab80000000p-2f,
    0x1.12b0200000000p-2f, 0x1.16ed680000000p-2f, 0x1.1b352a0000000p-2f, 0x1.1f822c0000000p-2f,
    0x1.23d9aa0000000p-2f, 0x1.2839040000000p-2f, 0x1.2ca03c0000000p-2f, 0x1.3111f00000000p-2f,
    0x1.3588e40000000p-2f, 0x1.3a0a520000000p-2f, 0x1.3e939e0000000p-2f, 0x1.4324c80000000p-2f,
    0x1.47bdd00000000p-2f, 0x1.4c5eb40000000p-2f, 0x1.510a140000000p-2f, 0x1.55bab20000000p-2f,
    0x1.5a75ce0000000p-2f, 0x1.5f38c60000000p-2f, 0x1.64063a0000000p-2f, 0x1.68d8ec0000000p-2f,
    0x1.6db61c0000000p-2f, 0x1.7298880000000p-2f, 0x1.7785720000000p-2f, 0x1.7c7cd80000000p-2f,
    0x1.81797c0000000p-2f, 0x1.867dfe0000000p-2f, 0x1.8b8cfc0000000p-2f, 0x1.90a3d80000000p-2f,
    0x1.95c2900000000p-2f, 0x1.9ae9240000000p-2f, 0x1.a017980000000p-2f, 0x1.a550880000000p-2f,
    0x1.aa8eb40000000p-2f, 0x1.afd75e0000000p-2f, 0x1.b527e60000000p-2f, 0x1.ba82e80000000p-2f,
    0x1.bfe32a0000000p-2f, 0x1.c54de80000000p-2f, 0x1.cabde40000000p-2f, 0x1.d0385c0000000p-2f,
    0x1.d5bab20000000p-2f, 0x1.db47840000000p-2f, 0x1.e0d9940000000p-2f, 0x1.e676200000000p-2f,
    0x1.ec17ec0000000p-2f, 0x1.f1c4320000000p-2f, 0x1.f778580000000p-2f, 0x1.fd36f80000000p-2f,
    0x1.017d6c0000000p-1f, 0x1.04649a0000000p-1f, 0x1.074fb60000000p-1f, 0x1.0a3ec00000000p-1f,
    0x1.0d31ba0000000p-1f, 0x1.1028a20000000p-1f, 0x1.1324c80000000p-1f, 0x1.1624de0000000p-1f,
    0x1.1927920000000p-1f, 0x1.1c2f840000000p-1f, 0x1.1f3cb40000000p-1f, 0x1.224c840000000p-1f,
    0x1.2561920000000p-1f, 0x1.28793e0000000p-1f, 0x1.2b96280000000p-1f, 0x1.2eb7020000000p-1f,
    0x1.31dd1a0000000p-1f, 0x1.3505d00000000p-1f, 0x1.3833c60000000p-1f, 0x1.3b65aa0000000p-1f,
    0x1.3e9b7c0000000p-1f, 0x1.41d53c0000000p-1f, 0x1.4512ec0000000p-1f, 0x1.4855da0000000p-1f,
    0x1.4b9b660000000p-1f, 0x1.4ee6320000000p-1f, 0x1.5234ec0000000p-1f, 0x1.5587940000000p-1f,
    0x1.58df7a0000000p-1f, 0x1.5c3a000000000p-1f, 0x1.5f99c40000000p-1f, 0x1.62fd760000000p-1f,
    0x1.6665160000000p-1f, 0x1.69d0a60000000p-1f, 0x1.6d41740000000p-1f, 0x1.70b4e20000000p-1f,
    0x1.742d8c0000000p-1f, 0x1.77aa260000000p-1f, 0x1.7b2aae0000000p-1f, 0x1.7eaf260000000p-1f,
    0x1.8238da0000000p-1f, 0x1.85c52e0000000p-1f, 0x1.8956c00000000p-1f, 0x1.8cec420000000p-1f,
    0x1.9085b20000000p-1f, 0x1.9424600000000p-1f, 0x1.97c5ac0000000p-1f, 0x1.9b6c380000000p-1f,
    0x1.9f16b20000000p-1f, 0x1.a2c51a0000000p-1f, 0x1.a677700000000p-1f, 0x1.aa2db60000000p-1f,
    0x1.ade93a0000000p-1f, 0x1.b1a8ac0000000p-1f, 0x1.b56c0e0000000p-1f, 0x1.b9335e0000000p-1f,
    0x1.bcfe9c0000000p-1f, 0x1.c0cdc80000000p-1f, 0x1.c4a2340000000p-1f, 0x1.c87a8e0000000p-1f,
    0x1.cc56d60000000p-1f, 0x1.d0370c0000000p-1f, 0x1.d41b320000000p-1f, 0x1.d804960000000p-1f,
    0x1.dbf09a0000000p-1f, 0x1.dfe1da0000000p-1f, 0x1.e3d70a0000000p-1f, 0x1.e7d0280000000p-1f,
    0x1.ebce860000000p-1f, 0x1.efcf800000000p-1f, 0x1.f3d5ba0000000p-1f, 0x1.f7dfe40000000p-1f,
    0x1.fbedfa0000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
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

static void update_tone(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    ; /* 0x31fd0: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    s1 = 0x1.3333340000000p-4f; /* 0x31fd4: vldr s1, [pc, #436] */
    s5 = 0x1.5ca20c0000000p-6f; /* 0x31fd8: vldr s5, [pc, #436] */
    s7 = 0x1.2a33100000000p-6f; /* 0x31fdc: vldr s7, [pc, #436] */
    s2 = 0x1.fc18c60000000p-5f; /* 0x31fe0: vldr s2, [pc, #436] */
    s17 = 0x1.84dbc80000000p-6f; /* 0x31fe4: vldr s17, [pc, #436] */
    s19 = 0x1.10899a0000000p-4f; /* 0x31fe8: vldr s19, [pc, #436] */
    s22 = 0x1.3ae6e60000000p-6f; /* 0x31fec: vldr s22, [pc, #436] */
    s18 = 0x1.aa9e7a0000000p-6f; /* 0x31ff0: vldr s18, [pc, #436] */
    s20 = 0x1.37638c0000000p-4f; /* 0x31ff4: vldr s20, [pc, #436] */
    s21 = 0x1.2ef1fc0000000p-4f; /* 0x31ff8: vldr s21, [pc, #436] */
    s23 = 0x1.88d8360000000p-6f; /* 0x31ffc: vldr s23, [pc, #436] */
    s11 = 0x1.dd4e460000000p-1f; /* 0x32000: vldr s11, [pc, #436] */
    s13 = 0x1.52dda40000000p+1f; /* 0x32004: vldr s13, [pc, #436] */
    s15 = 0x1.3fc0980000000p+1f; /* 0x32008: vldr s15, [pc, #436] */
    s16 = 0x1.90da100000000p-1f; /* 0x3200c: vldr s16, [pc, #436] */
    s14 = 3.000000e+00f; /* 0x32010: vmov.f32 s14, #3.000000e+00 */
    s24 = 0x1.1e263e0000000p+0f; /* 0x32014: vldr s24, [pc, #432] */
    s3 = 0x1.6458b00000000p-7f; /* 0x32018: vldr s3, [pc, #432] */
    s27 = 0x1.70ece20000000p+1f; /* 0x3201c: vldr s27, [pc, #432] */
    s4 = 0x1.b965bc0000000p-9f; /* 0x32020: vldr s4, [pc, #432] */
    s25 = 0x1.e21e540000000p-9f; /* 0x32024: vldr s25, [pc, #432] */
    s26 = 0x1.8eae420000000p+1f; /* 0x32028: vldr s26, [pc, #432] */
    s28 = 0x1.5a2a840000000p-7f; /* 0x3202c: vldr s28, [pc, #432] */
    s29 = 0x1.c546ee0000000p-1f; /* 0x32030: vldr s29, [pc, #432] */
    s12 = 0x1.99999a0000000p-6f; /* 0x32034: vldr s12, [pc, #432] */
    s6 = 0x1.7dd83e0000000p-6f; /* 0x32038: vldr s6, [pc, #432] */
    s8 = 0x1.0f17b80000000p-4f; /* 0x3203c: vldr s8, [pc, #432] */
    s9 = 0x1.ff9a900000000p-5f; /* 0x32040: vldr s9, [pc, #432] */
    s30 = 0x1.40ae700000000p-6f; /* 0x32044: vldr s30, [pc, #432] */
    s31 = 0x1.16e8080000000p-11f; /* 0x32048: vldr s31, [pc, #432] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x3204c: ldr r0, [pc, #0x1b0] */
    s0 = *(float *)(r0 + (36)); /* 0x3204e: vldr s0, [r0, #36] */
    s10 = (s0 * s1); /* 0x32052: vmul.f32 s10, s0, s1 */
    s1 = *(float *)(r0 + (28)); /* 0x32056: vldr s1, [r0, #28] */
    s3 = (s0 * s3); /* 0x3205a: vmul.f32 s3, s0, s3 */
    s2 = (s0 * s2); /* 0x3205e: vmul.f32 s2, s0, s2 */
    s24 = (s1 * s24); /* 0x32062: vmul.f32 s24, s1, s24 */
    s27 = (s1 * s27); /* 0x32066: vmul.f32 s27, s1, s27 */
    s3 = s3 - (s1 * s26); /* 0x3206a: vmls.f32 s3, s1, s26 */
    s2 = s2 - (s1 * s5); /* 0x3206e: vmls.f32 s2, s1, s5 */
    s24 = s24 - (s0 * s25); /* 0x32072: vmls.f32 s24, s0, s25 */
    s25 = *(float *)(r0 + (44)); /* 0x32076: vldr s25, [r0, #44] */
    s27 = s27 - (s0 * s28); /* 0x3207a: vmls.f32 s27, s0, s28 */
    s4 = (s0 * s4); /* 0x3207e: vmul.f32 s4, s0, s4 */
    s26 = (s10 * s25); /* 0x32082: vmul.f32 s26, s10, s25 */
    s11 = (s1 * s11); /* 0x32086: vmul.f32 s11, s1, s11 */
    s2 = s2 + (s25 * s21); /* 0x3208a: vmla.f32 s2, s25, s21 */
    s4 = s4 - (s1 * s29); /* 0x3208e: vmls.f32 s4, s1, s29 */
    s26 = s26 - (s0 * s19); /* 0x32092: vmls.f32 s26, s0, s19 */
    s19 = (s1 * s7); /* 0x32096: vmul.f32 s19, s1, s7 */
    s24 = s24 + (s11 * s0); /* 0x3209a: vmla.f32 s24, s11, s0 */
    s14 = (s1 * s14); /* 0x3209e: vmul.f32 s14, s1, s14 */
    s12 = (s0 * s12); /* 0x320a2: vmul.f32 s12, s0, s12 */
    s19 = s19 - (s0 * s22); /* 0x320a6: vmls.f32 s19, s0, s22 */
    s26 = s26 - (s25 * s20); /* 0x320aa: vmls.f32 s26, s25, s20 */
    s20 = (s1 * s5); /* 0x320ae: vmul.f32 s20, s1, s5 */
    s5 = (s1 * s13); /* 0x320b2: vmul.f32 s5, s1, s13 */
    s13 = (s1 * s15); /* 0x320b6: vmul.f32 s13, s1, s15 */
    s15 = (s1 * s16); /* 0x320ba: vmul.f32 s15, s1, s16 */
    s20 = s20 + (s0 * s17); /* 0x320be: vmla.f32 s20, s0, s17 */
    s26 = s26 - (s5 * s0); /* 0x320c2: vmls.f32 s26, s5, s0 */
    s3 = s3 - (s5 * s0); /* 0x320c6: vmls.f32 s3, s5, s0 */
    s19 = s19 - (s25 * s23); /* 0x320ca: vmls.f32 s19, s25, s23 */
    s27 = s27 + (s13 * s0); /* 0x320ce: vmla.f32 s27, s13, s0 */
    s5 = (s0 * s0); /* 0x320d2: vmul.f32 s5, s0, s0 */
    s20 = s20 + (s25 * s18); /* 0x320d6: vmla.f32 s20, s25, s18 */
    s4 = s4 - (s15 * s0); /* 0x320da: vmls.f32 s4, s15, s0 */
    s2 = s2 + (s13 * s0); /* 0x320de: vmla.f32 s2, s13, s0 */
    s19 = s19 - (s15 * s0); /* 0x320e2: vmls.f32 s19, s15, s0 */
    s26 = s26 - (s14 * s25); /* 0x320e6: vmls.f32 s26, s14, s25 */
    s24 = s24 - (s5 * s6); /* 0x320ea: vmls.f32 s24, s5, s6 */
    s20 = s20 + (s11 * s0); /* 0x320ee: vmla.f32 s20, s11, s0 */
    s3 = s3 + (s5 * s8); /* 0x320f2: vmla.f32 s3, s5, s8 */
    s27 = s27 - (s5 * s9); /* 0x320f6: vmls.f32 s27, s5, s9 */
    s2 = s2 + (s14 * s25); /* 0x320fa: vmla.f32 s2, s14, s25 */
    s19 = s19 - (s1 * s25); /* 0x320fe: vmls.f32 s19, s1, s25 */
    s26 = s26 - (s1 * s7); /* 0x32102: vmls.f32 s26, s1, s7 */
    s20 = s20 + (s1 * s25); /* 0x32106: vmla.f32 s20, s1, s25 */
    s0 = 0x1.dd1e820000000p-12f; /* 0x3210a: vldr s0, [pc, #248] */
    r0 = (uintptr_t)((uint8_t *)state + 356); /* 0x3210e: ldr r0, [pc, #0x108] */
    s2 = s2 - (s10 * s25); /* 0x32110: vmls.f32 s2, s10, s25 */
    s19 = s19 + (s12 * s25); /* 0x32114: vmla.f32 s19, s12, s25 */
    s26 = s26 + (s5 * s8); /* 0x32118: vmla.f32 s26, s5, s8 */
    s20 = s20 - (s12 * s25); /* 0x3211c: vmls.f32 s20, s12, s25 */
    s4 = s4 + (s5 * s30); /* 0x32120: vmla.f32 s4, s5, s30 */
    s13 = 0x1.dc801e0000000p-6f; /* 0x32124: vldr s13, [pc, #224] */
    s2 = s2 - (s5 * s9); /* 0x32128: vmls.f32 s2, s5, s9 */
    s19 = s19 + (s5 * s30); /* 0x3212c: vmla.f32 s19, s5, s30 */
    r1 = r0 - (0x10); /* 0x32130: sub.w r1, r0, #0x10 */
    s20 = s20 - (s5 * s6); /* 0x32134: vmls.f32 s20, s5, s6 */
    s5 = (s26 - s0); /* 0x32138: vsub.f32 s5, s26, s0 */
    s15 = 0x1.42b76e0000000p-4f; /* 0x3213c: vldr s15, [pc, #204] */
    s2 = (s2 - s31); /* 0x32140: vsub.f32 s2, s2, s31 */
    s16 = 0x1.227cd40000000p-4f; /* 0x32144: vldr s16, [pc, #200] */
    s0 = (s19 + s0); /* 0x32148: vadd.f32 s0, s19, s0 */
    s6 = (s20 + s31); /* 0x3214c: vadd.f32 s6, s20, s31 */
    s11 = 0x1.5b7ba60000000p-6f; /* 0x32150: vldr s11, [pc, #192] */
    s1 = (s24 + s13); /* 0x32154: vadd.f32 s1, s24, s13 */
    *(float *)(r1 + (0)) = s6; /* 0x32158: vstr s6, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x3215c: vstr s5, [r1, #4] */
    s3 = (s3 - s15); /* 0x32160: vsub.f32 s3, s3, s15 */
    *(float *)(r1 + (8)) = s2; /* 0x32164: vstr s2, [r1, #8] */
    s7 = (s27 + s16); /* 0x32168: vadd.f32 s7, s27, s16 */
    *(float *)(r1 + (12)) = s0; /* 0x3216c: vstr s0, [r1, #12] */
    s4 = (s4 - s11); /* 0x32170: vsub.f32 s4, s4, s11 */
    *(float *)(r0 + (0)) = s1; /* 0x32174: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x32178: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x3217c: vstr s7, [r0, #8] */
    *(float *)(r0 + (12)) = s4; /* 0x32180: vstr s4, [r0, #12] */
    ; /* 0x32184: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x32188: bx lr */
}

static void update_presence(void)
{
    uintptr_t r0 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0;
    ; /* 0x3221c: push {r4, r5, r6, lr} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x3221e: ldr r0, [pc, #0x98] */
    s1 = 0x1.928f5c0000000p+2f; /* 0x32220: vldr s1, [pc, #152] */
    s2 = 0x1.4000000000000p+5f; /* 0x32224: vldr s2, [pc, #152] */
    ; /* 0x32228: vpush {d8, d9, d10} */
    s0 = *(float *)(r0 + (52)); /* 0x3222c: vldr s0, [r0, #52] */
    s0 = (s0 * s1); /* 0x32230: vmul.f32 s0, s0, s1 */
    s1 = (s0 / s2); /* 0x32234: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x32238: vmov.f32 s0, #1.000000e+01 */
    s0 = presence_power(s1); /* 0x3223c: bl 0x30600 */
    s19 = 0x1.da28e00000000p+0f; /* 0x32240: vldr s19, [pc, #128] */
    s17 = s0; /* 0x32244: vmov.f32 s17, s0 */
    s0 = s19; /* 0x32248: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, false); /* 0x3224c: bl 0x30c64 */
    s1 = 0x1.4dd2f20000000p-1f; /* 0x32250: vldr s1, [pc, #116] */
    s16 = 1.000000e+00f; /* 0x32254: vmov.f32 s16, #1.000000e+00 */
    r4 = (uintptr_t)((uint8_t *)state + 404); /* 0x32258: ldr r4, [pc, #0x70] */
    s18 = (s0 / s1); /* 0x3225a: vdiv.f32 s18, s0, s1 */
    s0 = s16; /* 0x3225e: vmov.f32 s0, s16 */
    s0 = s0 + (s18 * s17); /* 0x32262: vmla.f32 s0, s18, s17 */
    *(float *)(r4 + (0)) = s0; /* 0x32266: vstr s0, [r4] */
    s0 = s19; /* 0x3226a: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, true); /* 0x3226e: bl 0x302c8 */
    s21 = (s18 / s17); /* 0x32272: vdiv.f32 s21, s18, s17 */
    s20 = -2.000000e+00f; /* 0x32276: vmov.f32 s20, #-2.000000e+00 */
    s1 = s16; /* 0x3227a: vmov.f32 s1, s16 */
    s0 = (s0 * s20); /* 0x3227e: vmul.f32 s0, s0, s20 */
    s1 = s1 - (s18 * s17); /* 0x32282: vmls.f32 s1, s18, s17 */
    r5 = r4 + (0xc); /* 0x32286: add.w r5, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x3228a: vstr s0, [r4, #4] */
    s0 = s19; /* 0x3228e: vmov.f32 s0, s19 */
    *(float *)(r4 + (8)) = s1; /* 0x32292: vstr s1, [r4, #8] */
    s2 = (s21 + s16); /* 0x32296: vadd.f32 s2, s21, s16 */
    *(float *)(r5 + (0)) = s2; /* 0x3229a: vstr s2, [r5] */
    s0 = stock_lfo(s0, true); /* 0x3229e: bl 0x302c8 */
    s0 = (s0 * s20); /* 0x322a2: vmul.f32 s0, s0, s20 */
    s1 = (s16 - s21); /* 0x322a6: vsub.f32 s1, s16, s21 */
    *(float *)(r5 + (4)) = s0; /* 0x322aa: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x322ae: vstr s1, [r5, #8] */
    ; /* 0x322b2: vpop {d8, d9, d10} */
    return; /* 0x322b6: pop {r4, r5, r6, pc} */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x30f98: push.w {r4, r5, r6, r7, r8, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x30f9c: ldr r2, [pc, #0x3dc] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x30f9e: ldr r3, [pc, #0x3e4] */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x30fa0: ldr.w r12, [pc, #0x3e0] */
    ; /* 0x30fa4: vpush {d8, d9, d10, d11, d12, d13} */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 0)); /* 0x30fa8: ldrh r1, [r0] */
    r1 = r2 + (((uint32_t)r1 << 2)); /* 0x30faa: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x30fae: ldr r2, [pc, #0x3d0] */
    s16 = *(float *)(r1 + (0)); /* 0x30fb0: vldr s16, [r1] */
    *(float *)(r2 + (20)) = s16; /* 0x30fb4: vstr s16, [r2, #20] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 2)); /* 0x30fb8: ldrh r1, [r0, #0x2] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x30fba: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30fbe: vldr s0, [r1] */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x30fc2: ldr r1, [pc, #0x3c4] */
    *(float *)(r2 + (52)) = s0; /* 0x30fc4: vstr s0, [r2, #52] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 4)); /* 0x30fc8: ldrh r3, [r0, #0x4] */
    s1 = *(float *)(r1 + (0)); /* 0x30fca: vldr s1, [r1] */
    s0 = from_bits(r3); /* 0x30fce: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30fd2: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30fd6: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (60)) = s0; /* 0x30fda: vstr s0, [r2, #60] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 6)); /* 0x30fde: ldrh r3, [r0, #0x6] */
    r3 = r12 + (((uint32_t)r3 << 2)); /* 0x30fe0: add.w r3, r12, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x30fe4: vldr s0, [r3] */
    *(float *)(r2 + (28)) = s0; /* 0x30fe8: vstr s0, [r2, #28] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 8)); /* 0x30fec: ldrh r3, [r0, #0x8] */
    s0 = from_bits(r3); /* 0x30fee: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30ff2: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30ff6: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (36)) = s0; /* 0x30ffa: vstr s0, [r2, #36] */
    r0 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 10)); /* 0x30ffe: ldrh r0, [r0, #0xa] */
    s0 = 0x0.0p+0f; /* 0x31000: vldr s0, [pc, #904] */
    s2 = s1; /* 0x31004: vmov.f32 s2, s1 */
    s1 = from_bits(r0); /* 0x31008: vmov s1, r0 */
    r0 = (uintptr_t)((uint8_t *)state + 136); /* 0x3100c: ldr r0, [pc, #0x380] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x3100e: movs r1, #0x0 */
    s1 = (float)to_bits(s1); /* 0x31010: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s2); /* 0x31014: vmul.f32 s1, s1, s2 */
    *(float *)(r2 + (44)) = s1; /* 0x31018: vstr s1, [r2, #44] */
    *(float *)(r2 + (0)) = s0; /* 0x3101c: vstr s0, [r2] */
    *(float *)(r2 + (4)) = s0; /* 0x31020: vstr s0, [r2, #4] */
    *(float *)(r2 + (8)) = s0; /* 0x31024: vstr s0, [r2, #8] */
    *(float *)(r2 + (12)) = s0; /* 0x31028: vstr s0, [r2, #12] */
    *(AliasWord *)(r0 + (0xc)) = r1; /* 0x3102c: str r1, [r0, #0xc] */
    *(AliasWord *)(r0 + (0x10)) = r1; /* 0x3102e: str r1, [r0, #0x10] */
    *(AliasWord *)(r0 + (0x14)) = r1; /* 0x31030: str r1, [r0, #0x14] */
    *(AliasWord *)(r0 + (0x18)) = r1; /* 0x31032: str r1, [r0, #0x18] */
    *(AliasWord *)(r0 + (0x1c)) = r1; /* 0x31034: str r1, [r0, #0x1c] */
    *(AliasWord *)(r0 + (0x20)) = r1; /* 0x31036: str r1, [r0, #0x20] */
    *(AliasWord *)(r0 + (0x30)) = r1; /* 0x31038: str r1, [r0, #0x30] */
    *(AliasWord *)(r0 + (0x34)) = r1; /* 0x3103a: str r1, [r0, #0x34] */
    *(AliasWord *)(r0 + (0x38)) = r1; /* 0x3103c: str r1, [r0, #0x38] */
    *(AliasWord *)(r0 + (0x3c)) = r1; /* 0x3103e: str r1, [r0, #0x3c] */
    *(AliasWord *)(r0 + (0x40)) = r1; /* 0x31040: str r1, [r0, #0x40] */
    *(AliasWord *)(r0 + (0x44)) = r1; /* 0x31042: str r1, [r0, #0x44] */
    *(AliasWord *)(r0 + (0x54)) = r1; /* 0x31044: str r1, [r0, #0x54] */
    *(AliasWord *)(r0 + (0x58)) = r1; /* 0x31046: str r1, [r0, #0x58] */
    *(AliasWord *)(r0 + (0x5c)) = r1; /* 0x31048: str r1, [r0, #0x5c] */
    *(AliasWord *)(r0 + (0x60)) = r1; /* 0x3104a: str r1, [r0, #0x60] */
    *(AliasWord *)(r0 + (0x64)) = r1; /* 0x3104c: str r1, [r0, #0x64] */
    *(AliasWord *)(r0 + (0x68)) = r1; /* 0x3104e: str r1, [r0, #0x68] */
    *(AliasWord *)(r0 + (0x84)) = r1; /* 0x31050: str.w r1, [r0, #0x84] */
    *(AliasWord *)(r0 + (0x88)) = r1; /* 0x31054: str.w r1, [r0, #0x88] */
    *(AliasWord *)(r0 + (0x8c)) = r1; /* 0x31058: str.w r1, [r0, #0x8c] */
    *(AliasWord *)(r0 + (0x90)) = r1; /* 0x3105c: str.w r1, [r0, #0x90] */
    *(AliasWord *)(r0 + (0x94)) = r1; /* 0x31060: str.w r1, [r0, #0x94] */
    *(AliasWord *)(r0 + (0x98)) = r1; /* 0x31064: str.w r1, [r0, #0x98] */
    *(AliasWord *)(r0 + (0xb4)) = r1; /* 0x31068: str.w r1, [r0, #0xb4] */
    *(AliasWord *)(r0 + (0xb8)) = r1; /* 0x3106c: str.w r1, [r0, #0xb8] */
    *(AliasWord *)(r0 + (0xbc)) = r1; /* 0x31070: str.w r1, [r0, #0xbc] */
    *(AliasWord *)(r0 + (0xc0)) = r1; /* 0x31074: str.w r1, [r0, #0xc0] */
    *(AliasWord *)(r0 + (0xc4)) = r1; /* 0x31078: str.w r1, [r0, #0xc4] */
    *(AliasWord *)(r0 + (0xc8)) = r1; /* 0x3107c: str.w r1, [r0, #0xc8] */
    *(AliasWord *)(r0 + (0xec)) = r1; /* 0x31080: str.w r1, [r0, #0xec] */
    *(AliasWord *)(r0 + (0xf0)) = r1; /* 0x31084: str.w r1, [r0, #0xf0] */
    *(AliasWord *)(r0 + (0xf4)) = r1; /* 0x31088: str.w r1, [r0, #0xf4] */
    *(AliasWord *)(r0 + (0xf8)) = r1; /* 0x3108c: str.w r1, [r0, #0xf8] */
    *(AliasWord *)(r0 + (0xfc)) = r1; /* 0x31090: str.w r1, [r0, #0xfc] */
    *(AliasWord *)(r0 + (0x100)) = r1; /* 0x31094: str.w r1, [r0, #0x100] */
    *(AliasWord *)(r0 + (0x104)) = r1; /* 0x31098: str.w r1, [r0, #0x104] */
    *(AliasWord *)(r0 + (0x108)) = r1; /* 0x3109c: str.w r1, [r0, #0x108] */
    *(AliasWord *)(r0 + (0x124)) = r1; /* 0x310a0: str.w r1, [r0, #0x124] */
    *(AliasWord *)(r0 + (0x128)) = r1; /* 0x310a4: str.w r1, [r0, #0x128] */
    *(AliasWord *)(r0 + (0x12c)) = r1; /* 0x310a8: str.w r1, [r0, #0x12c] */
    *(AliasWord *)(r0 + (0x130)) = r1; /* 0x310ac: str.w r1, [r0, #0x130] */
    *(AliasWord *)(r0 + (0x134)) = r1; /* 0x310b0: str.w r1, [r0, #0x134] */
    *(AliasWord *)(r0 + (0x138)) = r1; /* 0x310b4: str.w r1, [r0, #0x138] */
    *(AliasWord *)(r0 + (0x148)) = r1; /* 0x310b8: str.w r1, [r0, #0x148] */
    *(AliasWord *)(r0 + (0x14c)) = r1; /* 0x310bc: str.w r1, [r0, #0x14c] */
    *(AliasWord *)(r0 + (0x150)) = r1; /* 0x310c0: str.w r1, [r0, #0x150] */
    *(AliasWord *)(r0 + (0x154)) = r1; /* 0x310c4: str.w r1, [r0, #0x154] */
    *(AliasWord *)(r0 + (0x158)) = r1; /* 0x310c8: str.w r1, [r0, #0x158] */
    *(AliasWord *)(r0 + (0x15c)) = r1; /* 0x310cc: str.w r1, [r0, #0x15c] */
    *(AliasWord *)(r0 + (0x16c)) = r1; /* 0x310d0: str.w r1, [r0, #0x16c] */
    *(AliasWord *)(r0 + (0x170)) = r1; /* 0x310d4: str.w r1, [r0, #0x170] */
    *(AliasWord *)(r0 + (0x174)) = r1; /* 0x310d8: str.w r1, [r0, #0x174] */
    *(AliasWord *)(r0 + (0x178)) = r1; /* 0x310dc: str.w r1, [r0, #0x178] */
    *(AliasWord *)(r0 + (0x17c)) = r1; /* 0x310e0: str.w r1, [r0, #0x17c] */
    *(AliasWord *)(r0 + (0x180)) = r1; /* 0x310e4: str.w r1, [r0, #0x180] */
    *(AliasWord *)(r0 + (0x190)) = r1; /* 0x310e8: str.w r1, [r0, #0x190] */
    *(AliasWord *)(r0 + (0x194)) = r1; /* 0x310ec: str.w r1, [r0, #0x194] */
    *(AliasWord *)(r0 + (0x198)) = r1; /* 0x310f0: str.w r1, [r0, #0x198] */
    *(AliasWord *)(r0 + (0x19c)) = r1; /* 0x310f4: str.w r1, [r0, #0x19c] */
    *(AliasWord *)(r0 + (0x1a0)) = r1; /* 0x310f8: str.w r1, [r0, #0x1a0] */
    *(AliasWord *)(r0 + (0x1a4)) = r1; /* 0x310fc: str.w r1, [r0, #0x1a4] */
    *(AliasWord *)(r0 + (0x1b4)) = r1; /* 0x31100: str.w r1, [r0, #0x1b4] */
    *(AliasWord *)(r0 + (0x1b8)) = r1; /* 0x31104: str.w r1, [r0, #0x1b8] */
    *(AliasWord *)(r0 + (0x1bc)) = r1; /* 0x31108: str.w r1, [r0, #0x1bc] */
    *(AliasWord *)(r0 + (0x1c0)) = r1; /* 0x3110c: str.w r1, [r0, #0x1c0] */
    *(AliasWord *)(r0 + (0x1c4)) = r1; /* 0x31110: str.w r1, [r0, #0x1c4] */
    *(AliasWord *)(r0 + (0x1c8)) = r1; /* 0x31114: str.w r1, [r0, #0x1c8] */
    *(AliasWord *)(r0 + (0x1d8)) = r1; /* 0x31118: str.w r1, [r0, #0x1d8] */
    *(AliasWord *)(r0 + (0x1dc)) = r1; /* 0x3111c: str.w r1, [r0, #0x1dc] */
    *(AliasWord *)(r0 + (0x1e0)) = r1; /* 0x31120: str.w r1, [r0, #0x1e0] */
    *(AliasWord *)(r0 + (0x1e4)) = r1; /* 0x31124: str.w r1, [r0, #0x1e4] */
    *(AliasWord *)(r0 + (0x1e8)) = r1; /* 0x31128: str.w r1, [r0, #0x1e8] */
    *(AliasWord *)(r0 + (0x1ec)) = r1; /* 0x3112c: str.w r1, [r0, #0x1ec] */
    *(AliasWord *)(r0 + (0x1fc)) = r1; /* 0x31130: str.w r1, [r0, #0x1fc] */
    *(AliasWord *)(r0 + (0x200)) = r1; /* 0x31134: str.w r1, [r0, #0x200] */
    *(AliasWord *)(r0 + (0x204)) = r1; /* 0x31138: str.w r1, [r0, #0x204] */
    *(AliasWord *)(r0 + (0x208)) = r1; /* 0x3113c: str.w r1, [r0, #0x208] */
    *(AliasWord *)(r0 + (0x20c)) = r1; /* 0x31140: str.w r1, [r0, #0x20c] */
    *(AliasWord *)(r0 + (0x210)) = r1; /* 0x31144: str.w r1, [r0, #0x210] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x31148: movs r1, #0xa0 */
    r0 = r0 + (0x214); /* 0x3114a: add.w r0, r0, #0x214 */
    fir_reset(&fir_input); goto L31152;
L31152: r0 = (uintptr_t)((uint8_t *)state + 828); /* 0x31152: ldr r0, [pc, #0x240] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x31154: movs r1, #0xa0 */
    fir_reset(&fir_output); goto L3115a;
L3115a: s0 = 0x1.2849c20000000p+4f; /* 0x3115a: vldr s0, [pc, #572] */
    s1 = -0x1.262d540000000p+5f; /* 0x3115e: vldr s1, [pc, #572] */
    s2 = 0x1.2414be0000000p+4f; /* 0x31162: vldr s2, [pc, #572] */
    s3 = -0x1.f6af540000000p+0f; /* 0x31166: vldr s3, [pc, #572] */
    s4 = 0x1.ed9a9c0000000p-1f; /* 0x3116a: vldr s4, [pc, #572] */
    s5 = 0x1.262d540000000p+5f; /* 0x3116e: vldr s5, [pc, #572] */
    s6 = 0x1.3037600000000p+4f; /* 0x31172: vldr s6, [pc, #572] */
    s7 = 0x1.ef657e0000000p-7f; /* 0x31176: vldr s7, [pc, #572] */
    s8 = -0x1.b149d40000000p-4f; /* 0x3117a: vldr s8, [pc, #572] */
    s9 = 0x1.421f600000000p-16f; /* 0x3117e: vldr s9, [pc, #572] */
    r0 = (uintptr_t)((uint8_t *)state + 136); /* 0x31182: ldr r0, [pc, #0x20c] */
    *(float *)(r0 + (0)) = s0; /* 0x31184: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x31188: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x3118c: vstr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x31190: ldr r0, [pc, #0x22c] */
    *(float *)(r0 + (0)) = s3; /* 0x31192: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x31196: vstr s4, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 172); /* 0x3119a: ldr r0, [pc, #0x228] */
    *(float *)(r0 + (0)) = s5; /* 0x3119c: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x311a0: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x311a4: vstr s7, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x311a8: ldr r0, [pc, #0x21c] */
    *(float *)(r0 + (0)) = s8; /* 0x311aa: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x311ae: vstr s9, [r0, #4] */
    s4 = 0x1.fd5ff80000000p-1f; /* 0x311b2: vldr s4, [pc, #536] */
    s3 = -0x1.e481d40000000p+0f; /* 0x311b6: vldr s3, [pc, #536] */
    s0 = 0x1.cba3b20000000p-1f; /* 0x311ba: vldr s0, [pc, #536] */
    s1 = -0x1.e461100000000p+0f; /* 0x311be: vldr s1, [pc, #536] */
    s2 = 0x1.c9454c0000000p-1f; /* 0x311c2: vldr s2, [pc, #536] */
    r0 = (uintptr_t)((uint8_t *)state + 208); /* 0x311c6: ldr r0, [pc, #0x218] */
    s4 = (s16 * s4); /* 0x311c8: vmul.f32 s4, s16, s4 */
    s3 = (s16 * s3); /* 0x311cc: vmul.f32 s3, s16, s3 */
    s0 = (s16 * s0); /* 0x311d0: vmul.f32 s0, s16, s0 */
    *(float *)(r0 + (0)) = s4; /* 0x311d4: vstr s4, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x311d8: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x311dc: vstr s0, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 80); /* 0x311e0: ldr r0, [pc, #0x200] */
    *(float *)(r0 + (0)) = s1; /* 0x311e2: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s2; /* 0x311e6: vstr s2, [r0, #4] */
    s0 = 0x1.339c0e0000000p+2f; /* 0x311ea: vldr s0, [pc, #508] */
    s1 = 0x1.1c5d640000000p-1f; /* 0x311ee: vldr s1, [pc, #508] */
    s2 = -0x1.67381e0000000p+1f; /* 0x311f2: vldr s2, [pc, #508] */
    s3 = 0x1.41f8a00000000p+1f; /* 0x311f6: vldr s3, [pc, #508] */
    s4 = 0x1.1c5d640000000p-1f; /* 0x311fa: vldr s4, [pc, #496] */
    s5 = -0x1.07e2820000000p-1f; /* 0x311fe: vldr s5, [pc, #504] */
    s6 = 0x1.045a1c0000000p+0f; /* 0x31202: vldr s6, [pc, #504] */
    s7 = -0x1.ffcb920000000p+0f; /* 0x31206: vldr s7, [pc, #504] */
    s8 = 0x1.f74bc60000000p-1f; /* 0x3120a: vldr s8, [pc, #504] */
    s9 = 0x1.061e500000000p+0f; /* 0x3120e: vldr s9, [pc, #504] */
    r0 = (uintptr_t)((uint8_t *)state + 304); /* 0x31212: ldr r0, [pc, #0x1f8] */
    s10 = -0x1.ffcb920000000p+0f; /* 0x31214: vldr s10, [pc, #488] */
    s11 = 0x1.f3c3620000000p-1f; /* 0x31218: vldr s11, [pc, #500] */
    r1 = r0 - (0x3c); /* 0x3121c: sub.w r1, r0, #0x3c */
    *(float *)(r1 + (0)) = s0; /* 0x31220: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x31224: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x31228: vstr s2, [r1, #8] */
    r1 = r0 - (0x30); /* 0x3122c: sub.w r1, r0, #0x30 */
    *(float *)(r1 + (0)) = s3; /* 0x31230: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s4; /* 0x31234: vstr s4, [r1, #4] */
    *(float *)(r1 + (8)) = s5; /* 0x31238: vstr s5, [r1, #8] */
    r1 = r0 - (0xc); /* 0x3123c: sub.w r1, r0, #0xc */
    *(float *)(r1 + (0)) = s6; /* 0x31240: vstr s6, [r1] */
    *(float *)(r1 + (4)) = s7; /* 0x31244: vstr s7, [r1, #4] */
    *(float *)(r1 + (8)) = s8; /* 0x31248: vstr s8, [r1, #8] */
    *(float *)(r0 + (0)) = s9; /* 0x3124c: vstr s9, [r0] */
    *(float *)(r0 + (4)) = s10; /* 0x31250: vstr s10, [r0, #4] */
    *(float *)(r0 + (8)) = s11; /* 0x31254: vstr s11, [r0, #8] */
    update_tone(); /* 0x31258: bl 0x31fd0 */
    update_presence(); /* 0x3125c: bl 0x3221c */
    s26 = 0x1.9187b80000000p-1f; /* 0x31260: vldr s26, [pc, #432] */
    r0 = (uintptr_t)((uint8_t *)state + 452); /* 0x31264: ldr r0, [pc, #0x1b0] */
    s27 = -0x1.3a7cea0000000p+0f; /* 0x31266: vldr s27, [pc, #436] */
    s0 = 0x1.3a7cea0000000p+0f; /* 0x3126a: vldr s0, [pc, #436] */
    s1 = 0x1.c6ec040000000p-2f; /* 0x3126e: vldr s1, [pc, #436] */
    s2 = -0x1.fedcc20000000p+0f; /* 0x31272: vldr s2, [pc, #436] */
    s3 = 0x1.fde0420000000p-1f; /* 0x31276: vldr s3, [pc, #436] */
    s4 = 0x1.3bb2900000000p-1f; /* 0x3127a: vldr s4, [pc, #436] */
    r1 = r0 + (0x24); /* 0x3127e: add.w r1, r0, #0x24 */
    s5 = -0x1.3a7cea0000000p+0f; /* 0x31282: vldr s5, [pc, #408] */
    s6 = 0x1.395e680000000p-1f; /* 0x31286: vldr s6, [pc, #428] */
    s7 = -0x1.7182f60000000p+0f; /* 0x3128a: vldr s7, [pc, #428] */
    s8 = 0x1.cadccc0000000p-2f; /* 0x3128e: vldr s8, [pc, #428] */
    s9 = 0x1.d563380000000p-1f; /* 0x31292: vldr s9, [pc, #428] */
    r2 = r0 + (0x48); /* 0x31296: add.w r2, r0, #0x48 */
    s10 = -0x1.3a7cea0000000p+0f; /* 0x3129a: vldr s10, [pc, #384] */
    s11 = 0x1.4c229e0000000p-2f; /* 0x3129e: vldr s11, [pc, #420] */
    s12 = -0x1.5b22800000000p+0f; /* 0x312a2: vldr s12, [pc, #420] */
    s13 = 0x1.72226a0000000p-2f; /* 0x312a6: vldr s13, [pc, #420] */
    r3 = r0 + (0x6c); /* 0x312aa: add.w r3, r0, #0x6c */
    s14 = -0x1.7872e60000000p-3f; /* 0x312ae: vldr s14, [pc, #416] */
    s15 = 0x1.044a440000000p+0f; /* 0x312b2: vldr s15, [pc, #416] */
    s16 = -0x1.05f17c0000000p-3f; /* 0x312b6: vldr s16, [pc, #416] */
    r5 = (uintptr_t)((uint8_t *)state + 112); /* 0x312ba: ldr r5, [pc, #0x1a0] */
    s17 = 0x1.acd3ac0000000p-1f; /* 0x312bc: vldr s17, [pc, #416] */
    s18 = 0x1.bddbe80000000p-1f; /* 0x312c0: vldr s18, [pc, #416] */
    r12 = r0 + (0x90); /* 0x312c4: add.w r12, r0, #0x90 */
    s19 = -0x1.3a7cea0000000p+0f; /* 0x312c8: vldr s19, [pc, #336] */
    s20 = 0x1.f4ba660000000p-2f; /* 0x312cc: vldr s20, [pc, #408] */
    s21 = 0x1.116e440000000p+0f; /* 0x312d0: vldr s21, [pc, #408] */
    r6 = r5 + (0x8); /* 0x312d4: add.w r6, r5, #0x8 */
    s22 = 0x1.b27cda0000000p-2f; /* 0x312d8: vldr s22, [pc, #404] */
    r4 = r0 + (0xb4); /* 0x312dc: add.w r4, r0, #0xb4 */
    s23 = 0x1.ea4f8a0000000p-1f; /* 0x312e0: vldr s23, [pc, #400] */
    s24 = 0x1.131f980000000p-4f; /* 0x312e4: vldr s24, [pc, #400] */
    s25 = -0x1.7d7ec80000000p+0f; /* 0x312e8: vldr s25, [pc, #400] */
    *(float *)(r0 + (0)) = s26; /* 0x312ec: vstr s26, [r0] */
    *(float *)(r0 + (4)) = s27; /* 0x312f0: vstr s27, [r0, #4] */
    r7 = r5 + (0x10); /* 0x312f4: add.w r7, r5, #0x10 */
    s26 = 0x1.5038c20000000p-1f; /* 0x312f8: vldr s26, [pc, #388] */
    *(float *)(r0 + (8)) = s1; /* 0x312fc: vstr s1, [r0, #8] */
    r0 = r5 - (0x18); /* 0x31300: sub.w r0, r5, #0x18 */
    *(float *)(r0 + (0)) = s2; /* 0x31304: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x31308: vstr s3, [r0, #4] */
    *(float *)(r1 + (0)) = s4; /* 0x3130c: vstr s4, [r1] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x31310: adds r0, #0x8 */
    *(float *)(r1 + (4)) = s5; /* 0x31312: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s6; /* 0x31316: vstr s6, [r1, #8] */
    *(float *)(r0 + (0)) = s7; /* 0x3131a: vstr s7, [r0] */
    *(float *)(r0 + (4)) = s8; /* 0x3131e: vstr s8, [r0, #4] */
    *(float *)(r2 + (0)) = s9; /* 0x31322: vstr s9, [r2] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x31326: adds r0, #0x8 */
    *(float *)(r2 + (4)) = s10; /* 0x31328: vstr s10, [r2, #4] */
    *(float *)(r2 + (8)) = s11; /* 0x3132c: vstr s11, [r2, #8] */
    *(float *)(r0 + (0)) = s12; /* 0x31330: vstr s12, [r0] */
    *(float *)(r0 + (4)) = s13; /* 0x31334: vstr s13, [r0, #4] */
    *(float *)(r3 + (0)) = s0; /* 0x31338: vstr s0, [r3] */
    *(float *)(r3 + (4)) = s14; /* 0x3133c: vstr s14, [r3, #4] */
    *(float *)(r3 + (8)) = s15; /* 0x31340: vstr s15, [r3, #8] */
    *(float *)(r5 + (0)) = s16; /* 0x31344: vstr s16, [r5] */
    *(float *)(r5 + (4)) = s17; /* 0x31348: vstr s17, [r5, #4] */
    *(float *)(r12 + (0)) = s18; /* 0x3134c: vstr s18, [r12] */
    *(float *)(r12 + (4)) = s19; /* 0x31350: vstr s19, [r12, #4] */
    *(float *)(r12 + (8)) = s20; /* 0x31354: vstr s20, [r12, #8] */
    *(float *)(r6 + (0)) = s21; /* 0x31358: vstr s21, [r6] */
    *(float *)(r6 + (4)) = s22; /* 0x3135c: vstr s22, [r6, #4] */
    *(float *)(r4 + (0)) = s0; /* 0x31360: vstr s0, [r4] */
    *(float *)(r4 + (4)) = s23; /* 0x31364: vstr s23, [r4, #4] */
    *(float *)(r4 + (8)) = s24; /* 0x31368: vstr s24, [r4, #8] */
    *(float *)(r7 + (0)) = s25; /* 0x3136c: vstr s25, [r7] */
    *(float *)(r7 + (4)) = s26; /* 0x31370: vstr s26, [r7, #4] */
    ; /* 0x31374: vpop {d8, d9, d10, d11, d12, d13} */
    return; /* 0x31378: pop.w {r4, r5, r6, r7, r8, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    float scratch[17];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x31484: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r8 = (uintptr_t)((uint8_t *)state + 0); /* 0x31488: ldr.w r8, [pc, #0x400] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r10 = r1 - (0x0); /* 0x3148c: subs.w r10, r1, #0x0 */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x31490: ldr r1, [pc, #0x3fc] */
    ; /* 0x31492: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r12 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 0)); /* 0x31498: ldrh.w r12, [r2] */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x3149c: ldr r0, [pc, #0x3f4] */
    s16 = 0x0.0p+0f; /* 0x3149e: vldr s16, [pc, #1016] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x314a2: ldr r3, [pc, #0x3f8] */
    r7 = 0x0; /* 0x314a4: mov.w r7, #0x0 */
    r11 = (uintptr_t)on;
    r3 = r3 + (((uint32_t)r12 << 2)); /* 0x314ac: add.w r3, r3, r12, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x314b0: vldr s0, [r3] */
    *(float *)(r8 + (16)) = s0; /* 0x314b4: vstr s0, [r8, #16] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 2)); /* 0x314b8: ldrh r3, [r2, #0x2] */
    r3 = r1 + (((uint32_t)r3 << 2)); /* 0x314ba: add.w r3, r1, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x314be: vldr s0, [r3] */
    *(float *)(r8 + (48)) = s0; /* 0x314c2: vstr s0, [r8, #48] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 4)); /* 0x314c6: ldrh r3, [r2, #0x4] */
    s1 = *(float *)(r0 + (0)); /* 0x314c8: vldr s1, [r0] */
    s0 = from_bits(r3); /* 0x314cc: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x314d0: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x314d4: vmul.f32 s0, s0, s1 */
    *(float *)(r8 + (56)) = s0; /* 0x314d8: vstr s0, [r8, #56] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 6)); /* 0x314dc: ldrh r3, [r2, #0x6] */
    r1 = r1 + (((uint32_t)r3 << 2)); /* 0x314de: add.w r1, r1, r3, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x314e2: vldr s0, [r1] */
    *(float *)(r8 + (24)) = s0; /* 0x314e6: vstr s0, [r8, #24] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 8)); /* 0x314ea: ldrh r1, [r2, #0x8] */
    s0 = from_bits(r1); /* 0x314ec: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x314f0: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x314f4: vmul.f32 s0, s0, s1 */
    *(float *)(r8 + (32)) = s0; /* 0x314f8: vstr s0, [r8, #32] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 10)); /* 0x314fc: ldrh r1, [r2, #0xa] */
    s0 = from_bits(r1); /* 0x314fe: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x31502: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31506: vmul.f32 s0, s0, s1 */
    *(float *)(r8 + (40)) = s0; /* 0x3150a: vstr s0, [r8, #40] */
    ; /* 0x3150e: itttt le */
    ; /* 0x31512: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x31518: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s18 = 0x1.a36e2e0000000p-14f; /* 0x3151c: vldr s18, [pc, #896] */
    s22 = 0x1.fd5ff80000000p-1f; /* 0x31520: vldr s22, [pc, #896] */
    s23 = -0x1.e481d40000000p+0f; /* 0x31524: vldr s23, [pc, #896] */
    s24 = 0x1.cba3b20000000p-1f; /* 0x31528: vldr s24, [pc, #896] */
    s25 = -0x1.e461100000000p+0f; /* 0x3152c: vldr s25, [pc, #896] */
    s26 = 0x1.c9454c0000000p-1f; /* 0x31530: vldr s26, [pc, #896] */
    s27 = 0x1.928f5c0000000p+2f; /* 0x31534: vldr s27, [pc, #896] */
    s28 = 0x1.4000000000000p+5f; /* 0x31538: vldr s28, [pc, #896] */
    s21 = 0x1.da28e00000000p+0f; /* 0x3153c: vldr s21, [pc, #896] */
L31540: s0 = *(float *)(r8 + (20)); /* 0x31540: vldr s0, [r8, #20] */
    s3 = *(float *)(r8 + (16)); /* 0x31544: vldr s3, [r8, #16] */
    fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x31548: vcmp.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3154c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3157a; } /* 0x31550: beq 0x3157a */
    fn = (s3 < s0); fz = (s3 == s0); fv = (s3 != s3 || s0 != s0); fc = !fn; /* 0x31552: vcmpe.f32 s3, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31556: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3156c; } /* 0x3155a: ble 0x3156c */
    s2 = (s0 + s18); /* 0x3155c: vadd.f32 s2, s0, s18 */
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x31560: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31564: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3157e; } /* 0x31568: ble 0x3157e */
    goto L3157a; /* 0x3156a: b 0x3157a */
L3156c: s2 = (s0 - s18); /* 0x3156c: vsub.f32 s2, s0, s18 */
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x31570: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31574: vmrs APSR_nzcv, fpscr */
    if (c) { goto L3157e; } /* 0x31578: bhs 0x3157e */
L3157a: s2 = s3; /* 0x3157a: vmov.f32 s2, s3 */
L3157e: *(float *)(r8 + (20)) = s2; /* 0x3157e: vstr s2, [r8, #20] */
    s0 = *(float *)(r8 + (60)); /* 0x31582: vldr s0, [r8, #60] */
    s1 = *(float *)(r8 + (56)); /* 0x31586: vldr s1, [r8, #56] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x3158a: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3158e: vmrs APSR_nzcv, fpscr */
    if (z) { goto L315bc; } /* 0x31592: beq 0x315bc */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x31594: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31598: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L315ae; } /* 0x3159c: ble 0x315ae */
    s0 = (s0 + s18); /* 0x3159e: vadd.f32 s0, s0, s18 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x315a2: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315a6: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L315c0; } /* 0x315aa: ble 0x315c0 */
    goto L315bc; /* 0x315ac: b 0x315bc */
L315ae: s0 = (s0 - s18); /* 0x315ae: vsub.f32 s0, s0, s18 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x315b2: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315b6: vmrs APSR_nzcv, fpscr */
    if (c) { goto L315c0; } /* 0x315ba: bhs 0x315c0 */
L315bc: s0 = s1; /* 0x315bc: vmov.f32 s0, s1 */
L315c0: *(float *)(r8 + (60)) = s0; /* 0x315c0: vstr s0, [r8, #60] */
    s0 = *(float *)(r8 + (36)); /* 0x315c4: vldr s0, [r8, #36] */
    s5 = *(float *)(r8 + (32)); /* 0x315c8: vldr s5, [r8, #32] */
    fn = (s0 < s5); fz = (s0 == s5); fv = (s0 != s0 || s5 != s5); fc = !fn; /* 0x315cc: vcmp.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315d0: vmrs APSR_nzcv, fpscr */
    if (z) { goto L315fe; } /* 0x315d4: beq 0x315fe */
    fn = (s5 < s0); fz = (s5 == s0); fv = (s5 != s5 || s0 != s0); fc = !fn; /* 0x315d6: vcmpe.f32 s5, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315da: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L315f0; } /* 0x315de: ble 0x315f0 */
    s1 = (s0 + s18); /* 0x315e0: vadd.f32 s1, s0, s18 */
    fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x315e4: vcmpe.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315e8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31602; } /* 0x315ec: ble 0x31602 */
    goto L315fe; /* 0x315ee: b 0x315fe */
L315f0: s1 = (s0 - s18); /* 0x315f0: vsub.f32 s1, s0, s18 */
    fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x315f4: vcmpe.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315f8: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31602; } /* 0x315fc: bhs 0x31602 */
L315fe: s1 = s5; /* 0x315fe: vmov.f32 s1, s5 */
L31602: *(float *)(r8 + (36)) = s1; /* 0x31602: vstr s1, [r8, #36] */
    s0 = *(float *)(r8 + (44)); /* 0x31606: vldr s0, [r8, #44] */
    s4 = *(float *)(r8 + (40)); /* 0x3160a: vldr s4, [r8, #40] */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x3160e: vcmp.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31612: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31640; } /* 0x31616: beq 0x31640 */
    fn = (s4 < s0); fz = (s4 == s0); fv = (s4 != s4 || s0 != s0); fc = !fn; /* 0x31618: vcmpe.f32 s4, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3161c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31632; } /* 0x31620: ble 0x31632 */
    s0 = (s0 + s18); /* 0x31622: vadd.f32 s0, s0, s18 */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x31626: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3162a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31644; } /* 0x3162e: ble 0x31644 */
    goto L31640; /* 0x31630: b 0x31640 */
L31632: s0 = (s0 - s18); /* 0x31632: vsub.f32 s0, s0, s18 */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x31636: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3163a: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31644; } /* 0x3163e: bhs 0x31644 */
L31640: s0 = s4; /* 0x31640: vmov.f32 s0, s4 */
L31644: *(float *)(r8 + (44)) = s0; /* 0x31644: vstr s0, [r8, #44] */
    r0 = *(uint8_t *)(r11 + (0)); /* 0x31648: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x3164c: cmp r0, #0x0 */
    if (z) { goto L31fa6; } /* 0x3164e: beq.w 0x31fa6 */
    r0 = (uintptr_t)data;
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x31654: vcmp.f32 s2, s3 */
    r9 = r0 + (((uint32_t)r7 << 2)); /* 0x31658: add.w r9, r0, r7, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3165c: vmrs APSR_nzcv, fpscr */
    s17 = *(float *)(r9 + (0)); /* 0x31660: vldr s17, [r9] */
    if (z) { goto L3168a; } /* 0x31664: beq 0x3168a */
    r0 = (uintptr_t)((uint8_t *)state + 208); /* 0x31666: ldr r0, [pc, #0x25c] */
    s3 = (s2 * s22); /* 0x31668: vmul.f32 s3, s2, s22 */
    s6 = (s2 * s23); /* 0x3166c: vmul.f32 s6, s2, s23 */
    s2 = (s2 * s24); /* 0x31670: vmul.f32 s2, s2, s24 */
    r1 = (uintptr_t)((uint8_t *)state + 80); /* 0x31674: ldr r1, [pc, #0x250] */
    *(float *)(r0 + (0)) = s3; /* 0x31676: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x3167a: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x3167e: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s25; /* 0x31682: vstr s25, [r1] */
    *(float *)(r1 + (4)) = s26; /* 0x31686: vstr s26, [r1, #4] */
L3168a: fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x3168a: vcmp.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3168e: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L316b0; } /* 0x31692: bne 0x316b0 */
    s0 = *(float *)(r8 + (28)); /* 0x31694: vldr s0, [r8, #28] */
    s2 = *(float *)(r8 + (24)); /* 0x31698: vldr s2, [r8, #24] */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x3169c: vcmp.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x316a0: vmrs APSR_nzcv, fpscr */
    ; /* 0x316a4: itt eq */
    if (z) { fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; } /* 0x316a6: vcmpeq.f32 s1, s5 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x316aa: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L316bc; } /* 0x316ae: beq 0x316bc */
L316b0: s0 = *(float *)(r8 + (24)); /* 0x316b0: vldr s0, [r8, #24] */
    *(float *)(r8 + (28)) = s0; /* 0x316b4: vstr s0, [r8, #28] */
    update_tone(); /* 0x316b8: bl 0x31fd0 */
L316bc: s1 = *(float *)(r8 + (52)); /* 0x316bc: vldr s1, [r8, #52] */
    s0 = *(float *)(r8 + (48)); /* 0x316c0: vldr s0, [r8, #48] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x316c4: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x316c8: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31750; } /* 0x316cc: beq 0x31750 */
    *(float *)(r8 + (52)) = s0; /* 0x316ce: vstr s0, [r8, #52] */
    s0 = (s0 * s27); /* 0x316d2: vmul.f32 s0, s0, s27 */
    s1 = (s0 / s28); /* 0x316d6: vdiv.f32 s1, s0, s28 */
    s0 = 1.000000e+01f; /* 0x316da: vmov.f32 s0, #1.000000e+01 */
    s0 = presence_power(s1); /* 0x316de: bl 0x30600 */
    s20 = s0; /* 0x316e2: vmov.f32 s20, s0 */
    s0 = s21; /* 0x316e6: vmov.f32 s0, s21 */
    s0 = stock_lfo(s0, false); /* 0x316ea: bl 0x30c64 */
    s1 = 0x1.4dd2f20000000p-1f; /* 0x316ee: vldr s1, [pc, #476] */
    s19 = 1.000000e+00f; /* 0x316f2: vmov.f32 s19, #1.000000e+00 */
    r4 = (uintptr_t)((uint8_t *)state + 404); /* 0x316f6: ldr r4, [pc, #0x1d8] */
    s29 = (s0 / s1); /* 0x316f8: vdiv.f32 s29, s0, s1 */
    s0 = s19; /* 0x316fc: vmov.f32 s0, s19 */
    s0 = s0 + (s29 * s20); /* 0x31700: vmla.f32 s0, s29, s20 */
    *(float *)(r4 + (0)) = s0; /* 0x31704: vstr s0, [r4] */
    s0 = s21; /* 0x31708: vmov.f32 s0, s21 */
    s0 = stock_lfo(s0, true); /* 0x3170c: bl 0x302c8 */
    s30 = (s29 / s20); /* 0x31710: vdiv.f32 s30, s29, s20 */
    s31 = -2.000000e+00f; /* 0x31714: vmov.f32 s31, #-2.000000e+00 */
    s1 = s19; /* 0x31718: vmov.f32 s1, s19 */
    s0 = (s0 * s31); /* 0x3171c: vmul.f32 s0, s0, s31 */
    s1 = s1 - (s29 * s20); /* 0x31720: vmls.f32 s1, s29, s20 */
    r5 = r4 + (0xc); /* 0x31724: add.w r5, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x31728: vstr s0, [r4, #4] */
    s0 = s21; /* 0x3172c: vmov.f32 s0, s21 */
    *(float *)(r4 + (8)) = s1; /* 0x31730: vstr s1, [r4, #8] */
    s2 = (s30 + s19); /* 0x31734: vadd.f32 s2, s30, s19 */
    *(float *)(r5 + (0)) = s2; /* 0x31738: vstr s2, [r5] */
    s0 = stock_lfo(s0, true); /* 0x3173c: bl 0x302c8 */
    s0 = (s0 * s31); /* 0x31740: vmul.f32 s0, s0, s31 */
    s1 = (s19 - s30); /* 0x31744: vsub.f32 s1, s19, s30 */
    *(float *)(r5 + (4)) = s0; /* 0x31748: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x3174c: vstr s1, [r5, #8] */
L31750: r0 = (uintptr_t)((uint8_t *)state + 148); /* 0x31750: ldr r0, [pc, #0x180] */
    r1 = (uintptr_t)((uint8_t *)state + 80); /* 0x31752: ldr r1, [pc, #0x174] */
    *(float *)(r0 + (0)) = s17; /* 0x31754: vstr s17, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31758: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x3175a: vldr s0, [r0] */
    s1 = *(float *)(r0 + (4)); /* 0x3175e: vldr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31762: adds r0, #0xc */
    s0 = (s17 * s0); /* 0x31764: vmul.f32 s0, s17, s0 */
    s2 = *(float *)(r0 + (4)); /* 0x31768: vldr s2, [r0, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x3176c: vldr s3, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31770: subs r0, #0xc */
    s0 = s0 + (s2 * s1); /* 0x31772: vmla.f32 s0, s2, s1 */
    s4 = *(float *)(r0 + (8)); /* 0x31776: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x3177a: ldr r0, [pc, #0x15c] */
    s5 = *(float *)(r0 + (0)); /* 0x3177c: vldr s5, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 160); /* 0x31780: ldr r0, [pc, #0x158] */
    s0 = s0 + (s3 * s4); /* 0x31782: vmla.f32 s0, s3, s4 */
    s1 = *(float *)(r0 + (4)); /* 0x31786: vldr s1, [r0, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x3178a: vldr s3, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x3178e: ldr r0, [pc, #0x148] */
    s0 = s0 - (s1 * s5); /* 0x31790: vmls.f32 s0, s1, s5 */
    s4 = *(float *)(r0 + (4)); /* 0x31794: vldr s4, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 160); /* 0x31798: ldr r0, [pc, #0x140] */
    s0 = s0 - (s3 * s4); /* 0x3179a: vmls.f32 s0, s3, s4 */
    *(float *)(r0 + (0)) = s0; /* 0x3179e: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x317a2: subs r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x317a4: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s17; /* 0x317a8: vstr s17, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x317ac: adds r0, #0xc */
    *(float *)(r0 + (8)) = s1; /* 0x317ae: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x317b2: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x317b6: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x317b8: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x317bc: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x317be: vldr s1, [r0] */
    s4 = *(float *)(r0 + (4)); /* 0x317c2: vldr s4, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x317c6: adds r0, #0xc */
    s2 = (s0 * s1); /* 0x317c8: vmul.f32 s2, s0, s1 */
    s3 = *(float *)(r0 + (4)); /* 0x317cc: vldr s3, [r0, #4] */
    s1 = *(float *)(r0 + (8)); /* 0x317d0: vldr s1, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x317d4: subs r0, #0xc */
    s2 = s2 + (s3 * s4); /* 0x317d6: vmla.f32 s2, s3, s4 */
    s5 = *(float *)(r0 + (8)); /* 0x317da: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x317de: ldr r0, [pc, #0x100] */
    s6 = *(float *)(r0 + (0)); /* 0x317e0: vldr s6, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 196); /* 0x317e4: ldr r0, [pc, #0xfc] */
    s2 = s2 + (s1 * s5); /* 0x317e6: vmla.f32 s2, s1, s5 */
    s4 = *(float *)(r0 + (4)); /* 0x317ea: vldr s4, [r0, #4] */
    s1 = *(float *)(r0 + (8)); /* 0x317ee: vldr s1, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x317f2: ldr r0, [pc, #0xec] */
    s2 = s2 - (s4 * s6); /* 0x317f4: vmls.f32 s2, s4, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x317f8: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 196); /* 0x317fc: ldr r0, [pc, #0xe4] */
    s6 = 0x1.3333340000000p-3f; /* 0x317fe: vldr s6, [pc, #232] */
    s2 = s2 - (s1 * s5); /* 0x31802: vmls.f32 s2, s1, s5 */
    *(float *)(r0 + (0)) = s2; /* 0x31806: vstr s2, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3180a: subs r0, #0xc */
    s1 = (s2 * s6); /* 0x3180c: vmul.f32 s1, s2, s6 */
    *(float *)(r0 + (8)) = s3; /* 0x31810: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31814: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31818: adds r0, #0xc */
    *(float *)(r0 + (8)) = s4; /* 0x3181a: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x3181e: vstr s2, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31822: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x31824: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31828: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x3182a: vldr s0, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x3182e: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31832: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x31834: vmul.f32 s0, s1, s0 */
    s2 = *(float *)(r0 + (4)); /* 0x31838: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x3183c: adds r0, #0xc */
    r2 = r0 - (0xc); /* 0x3183e: sub.w r2, r0, #0xc */
    s4 = *(float *)(r2 + (8)); /* 0x31842: vldr s4, [r2, #8] */
    r2 = r0 - (0x18); /* 0x31846: sub.w r2, r0, #0x18 */
    s0 = s0 + (s2 * s3); /* 0x3184a: vmla.f32 s0, s2, s3 */
    s5 = *(float *)(r2 + (8)); /* 0x3184e: vldr s5, [r2, #8] */
    s6 = *(float *)(r1 + (0)); /* 0x31852: vldr s6, [r1] */
    s3 = *(float *)(r0 + (4)); /* 0x31856: vldr s3, [r0, #4] */
    r2 = r0 + (0x24); /* 0x3185a: add.w r2, r0, #0x24 */
    r3 = r0 + (0xc); /* 0x3185e: add.w r3, r0, #0xc */
    s0 = s0 + (s4 * s5); /* 0x31862: vmla.f32 s0, s4, s5 */
    s5 = *(float *)(r1 + (4)); /* 0x31866: vldr s5, [r1, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x3186a: vldr s4, [r0, #8] */
    r1 = r0 - (0xc); /* 0x3186e: sub.w r1, r0, #0xc */
    s0 = s0 - (s3 * s6); /* 0x31872: vmls.f32 s0, s3, s6 */
    s0 = s0 - (s4 * s5); /* 0x31876: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x3187a: vstr s0, [r0] */
    *(float *)(r1 + (8)) = s2; /* 0x3187e: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31882: vstr s1, [r1, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x31886: vstr s3, [r0, #8] */
    goto L318ec; /* 0x3188a: b 0x318ec */
L318ec: *(float *)(r0 + (4)) = s0; /* 0x318ec: vstr s0, [r0, #4] */
    *(float *)(r2 + (0)) = s0; /* 0x318f0: vstr s0, [r2] */
    s3 = *(float *)(r3 + (0)); /* 0x318f4: vldr s3, [r3] */
    s2 = *(float *)(r3 + (4)); /* 0x318f8: vldr s2, [r3, #4] */
    s1 = *(float *)(r2 + (4)); /* 0x318fc: vldr s1, [r2, #4] */
    s3 = (s0 * s3); /* 0x31900: vmul.f32 s3, s0, s3 */
    s6 = *(float *)(r3 + (8)); /* 0x31904: vldr s6, [r3, #8] */
    s5 = *(float *)(r2 + (8)); /* 0x31908: vldr s5, [r2, #8] */
    r1 = r0 + (0x30); /* 0x3190c: add.w r1, r0, #0x30 */
    s3 = s3 + (s1 * s2); /* 0x31910: vmla.f32 s3, s1, s2 */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31914: adds r0, #0x18 */
    s4 = *(float *)(r1 + (4)); /* 0x31916: vldr s4, [r1, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x3191a: vldr s2, [r0, #4] */
    s7 = *(float *)(r0 + (0)); /* 0x3191e: vldr s7, [r0] */
    s20 = 3.000000e+00f; /* 0x31922: vmov.f32 s20, #3.000000e+00 */
    s3 = s3 + (s5 * s6); /* 0x31926: vmla.f32 s3, s5, s6 */
    s5 = *(float *)(r1 + (8)); /* 0x3192a: vldr s5, [r1, #8] */
    s6 = *(float *)(r0 + (8)); /* 0x3192e: vldr s6, [r0, #8] */
    flags_add(r0, 0x3c, &n, &z, &c, &v); r0 = r0 + (0x3c); /* 0x31932: adds r0, #0x3c */
    r3 = r0 - (0x18); /* 0x31934: sub.w r3, r0, #0x18 */
    s19 = 2.000000e+00f; /* 0x31938: vmov.f32 s19, #2.000000e+00 */
    s3 = s3 - (s4 * s2); /* 0x3193c: vmls.f32 s3, s4, s2 */
    s3 = s3 - (s5 * s6); /* 0x31940: vmls.f32 s3, s5, s6 */
    s2 = (s3 / s7); /* 0x31944: vdiv.f32 s2, s3, s7 */
    *(float *)(r1 + (0)) = s2; /* 0x31948: vstr s2, [r1] */
    *(float *)(r2 + (8)) = s1; /* 0x3194c: vstr s1, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x31950: vstr s0, [r2, #4] */
    *(float *)(r1 + (8)) = s4; /* 0x31954: vstr s4, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x31958: vstr s2, [r1, #4] */
    *(float *)(r0 + (0)) = s2; /* 0x3195c: vstr s2, [r0] */
    s0 = *(float *)(r3 + (0)); /* 0x31960: vldr s0, [r3] */
    s4 = *(float *)(r3 + (4)); /* 0x31964: vldr s4, [r3, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x31968: vldr s3, [r0, #4] */
    s0 = (s2 * s0); /* 0x3196c: vmul.f32 s0, s2, s0 */
    s5 = *(float *)(r3 + (8)); /* 0x31970: vldr s5, [r3, #8] */
    s1 = *(float *)(r0 + (8)); /* 0x31974: vldr s1, [r0, #8] */
    r1 = r0 + (0xc); /* 0x31978: add.w r1, r0, #0xc */
    s0 = s0 + (s3 * s4); /* 0x3197c: vmla.f32 s0, s3, s4 */
    r2 = r0 - (0xc); /* 0x31980: sub.w r2, r0, #0xc */
    s4 = *(float *)(r1 + (4)); /* 0x31984: vldr s4, [r1, #4] */
    s6 = *(float *)(r2 + (4)); /* 0x31988: vldr s6, [r2, #4] */
    s0 = s0 + (s1 * s5); /* 0x3198c: vmla.f32 s0, s1, s5 */
    s1 = *(float *)(r1 + (8)); /* 0x31990: vldr s1, [r1, #8] */
    s5 = *(float *)(r2 + (8)); /* 0x31994: vldr s5, [r2, #8] */
    s0 = s0 - (s4 * s6); /* 0x31998: vmls.f32 s0, s4, s6 */
    s6 = *(float *)(r2 + (0)); /* 0x3199c: vldr s6, [r2] */
    s0 = s0 - (s1 * s5); /* 0x319a0: vmls.f32 s0, s1, s5 */
    s1 = (s0 / s6); /* 0x319a4: vdiv.f32 s1, s0, s6 */
    *(float *)(r1 + (0)) = s1; /* 0x319a8: vstr s1, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x319ac: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x319b0: vstr s2, [r0, #4] */
    *(float *)(r1 + (8)) = s4; /* 0x319b4: vstr s4, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x319b8: vstr s1, [r1, #4] */
    *(float *)(r8 + (0)) = s1; /* 0x319bc: vstr s1, [r8] */
    s0 = *(float *)(r8 + (4)); /* 0x319c0: vldr s0, [r8, #4] */
    s2 = (s1 - s0); /* 0x319c4: vsub.f32 s2, s1, s0 */
    s1 = (s2 / s20); /* 0x319c8: vdiv.f32 s1, s2, s20 */
    s31 = 0x1.3333340000000p-2f; /* 0x319cc: vldr s31, [pc, #1016] */
    s2 = s0; /* 0x319d0: vmov.f32 s2, s0 */
    s3 = s0; /* 0x319d4: vmov.f32 s3, s0 */
    s2 = s2 + (s1 * s19); /* 0x319d8: vmla.f32 s2, s1, s19 */
    s3 = s3 + (s1 * s20); /* 0x319dc: vmla.f32 s3, s1, s20 */
    s29 = 0x1.9000000000000p+5f; /* 0x319e0: vldr s29, [pc, #1000] */
    s30 = -0x1.9000000000000p+5f; /* 0x319e4: vldr s30, [pc, #1000] */
    s1 = (s0 + s1); /* 0x319e8: vadd.f32 s1, s0, s1 */
    *(float *)(sp + (48)) = s0; /* 0x319ec: vstr s0, [sp, #48] */
    r6 = 0x4; z = (r6 == 0); n = ((int32_t)r6 < 0); /* 0x319f0: movs r6, #0x4 */
    r4 = sp; /* 0x319f2: mov r4, sp */
    *(float *)(sp + (52)) = s1; /* 0x319f4: vstr s1, [sp, #52] */
    *(float *)(sp + (56)) = s2; /* 0x319f8: vstr s2, [sp, #56] */
    s17 = 1.000000e+00f; /* 0x319fc: vmov.f32 s17, #1.000000e+00 */
    *(float *)(sp + (60)) = s3; /* 0x31a00: vstr s3, [sp, #60] */
    r5 = sp + (0x30); /* 0x31a04: add r5, sp, #0x30 */
    ; /* 0x31a06: nop  */
L31a08: s0 = *(float *)(r5 + (0)); /* 0x31a08: vldr s0, [r5] */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x31a0c: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31a10: vmrs APSR_nzcv, fpscr */
    ; /* 0x31a14: ite lo */
    if (!c) { s1 = -(s0); } /* 0x31a16: vneglo.f32 s1, s0 */
    if (c) { s1 = s0; } /* 0x31a1a: vmovhs.f32 s1, s0 */
    fn = (s0 < s29); fz = (s0 == s29); fv = (s0 != s0 || s29 != s29); fc = !fn; /* 0x31a1e: vcmpe.f32 s0, s29 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31a22: vmrs APSR_nzcv, fpscr */
    ; /* 0x31a26: it ge */
    if (n == v) { s0 = s29; } /* 0x31a28: vmovge.f32 s0, s29 */
    if (n == v) { goto L31a6a; } /* 0x31a2c: bge 0x31a6a */
    fn = (s0 < s30); fz = (s0 == s30); fv = (s0 != s0 || s30 != s30); fc = !fn; /* 0x31a2e: vcmpe.f32 s0, s30 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31a32: vmrs APSR_nzcv, fpscr */
    ; /* 0x31a36: it ls */
    if (!c || z) { s0 = s30; } /* 0x31a38: vmovls.f32 s0, s30 */
    if (!c || z) { goto L31a6a; } /* 0x31a3c: bls 0x31a6a */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x31a3e: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31a42: vmrs APSR_nzcv, fpscr */
    s0 = s31; /* 0x31a46: vmov.f32 s0, s31 */
    s0 = -(s0 * s1); /* 0x31a4a: vnmul.f32 s0, s0, s1 */
    if (z || n != v) { goto L31a5e; } /* 0x31a4e: ble 0x31a5e */
    s0 = marshell_exp(s0); /* 0x31a50: bl 0x30418 */
    s0 = (s17 - s0); /* 0x31a54: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s29); /* 0x31a58: vmul.f32 s0, s0, s29 */
    goto L31a6a; /* 0x31a5c: b 0x31a6a */
L31a5e: s0 = marshell_exp(s0); /* 0x31a5e: bl 0x30418 */
    s0 = (s17 - s0); /* 0x31a62: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s30); /* 0x31a66: vmul.f32 s0, s0, s30 */
L31a6a: flags_add(r5, 0x4, &n, &z, &c, &v); r5 = r5 + (0x4); /* 0x31a6a: adds r5, r5, #0x4 */
    flags_sub(r6, 0x1, &n, &z, &c, &v); r6 = r6 - (0x1); /* 0x31a6c: subs r6, r6, #0x1 */
    *(float *)r4 = s0; r4 += 4; /* 0x31a6e: vstmia r4!, {s0} */
    if (!z) { goto L31a08; } /* 0x31a72: bne 0x31a08 */
    s29 = fir_push(&fir_input, (const float *)(sp + 0), knob_curve + 513, s16); goto L31ad4;
L31ad4: s0 = 0x1.47ae140000000p-6f; /* 0x31ad4: vldr s0, [pc, #772] */
    r0 = (uintptr_t)((uint8_t *)state + 372); /* 0x31ad8: ldr r0, [pc, #0x304] */
    s2 = (s29 * s0); /* 0x31ada: vmul.f32 s2, s29, s0 */
    s0 = *(float *)(r8 + (0)); /* 0x31ade: vldr s0, [r8] */
    r2 = r0 - (0x20); /* 0x31ae2: sub.w r2, r0, #0x20 */
    *(float *)(r8 + (4)) = s0; /* 0x31ae6: vstr s0, [r8, #4] */
    *(float *)(r0 + (0)) = s2; /* 0x31aea: vstr s2, [r0] */
    s1 = *(float *)(r2 + (0)); /* 0x31aee: vldr s1, [r2] */
    s6 = *(float *)(r2 + (4)); /* 0x31af2: vldr s6, [r2, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x31af6: vldr s3, [r0, #4] */
    s1 = (s2 * s1); /* 0x31afa: vmul.f32 s1, s2, s1 */
    s7 = *(float *)(r2 + (8)); /* 0x31afe: vldr s7, [r2, #8] */
    s4 = *(float *)(r0 + (8)); /* 0x31b02: vldr s4, [r0, #8] */
    s9 = *(float *)(r2 + (12)); /* 0x31b06: vldr s9, [r2, #12] */
    s1 = s1 + (s3 * s6); /* 0x31b0a: vmla.f32 s1, s3, s6 */
    s8 = *(float *)(r0 + (12)); /* 0x31b0e: vldr s8, [r0, #12] */
    r1 = r0 + (0x10); /* 0x31b12: add.w r1, r0, #0x10 */
    r3 = r0 - (0x10); /* 0x31b16: sub.w r3, r0, #0x10 */
    s0 = *(float *)(r1 + (4)); /* 0x31b1a: vldr s0, [r1, #4] */
    s10 = *(float *)(r3 + (4)); /* 0x31b1e: vldr s10, [r3, #4] */
    s1 = s1 + (s4 * s7); /* 0x31b22: vmla.f32 s1, s4, s7 */
    s11 = *(float *)(r3 + (8)); /* 0x31b26: vldr s11, [r3, #8] */
    s5 = *(float *)(r1 + (8)); /* 0x31b2a: vldr s5, [r1, #8] */
    s12 = *(float *)(r1 + (12)); /* 0x31b2e: vldr s12, [r1, #12] */
    s13 = *(float *)(r3 + (12)); /* 0x31b32: vldr s13, [r3, #12] */
    s14 = *(float *)(r3 + (0)); /* 0x31b36: vldr s14, [r3] */
    s1 = s1 + (s8 * s9); /* 0x31b3a: vmla.f32 s1, s8, s9 */
    r2 = sp + (0x10); /* 0x31b3e: add r2, sp, #0x10 */
    r3 = sp + (0x20); /* 0x31b40: add r3, sp, #0x20 */
    s1 = s1 - (s0 * s10); /* 0x31b42: vmls.f32 s1, s0, s10 */
    s1 = s1 - (s5 * s11); /* 0x31b46: vmls.f32 s1, s5, s11 */
    s1 = s1 - (s12 * s13); /* 0x31b4a: vmls.f32 s1, s12, s13 */
    s29 = (s1 / s14); /* 0x31b4e: vdiv.f32 s29, s1, s14 */
    *(float *)(r1 + (0)) = s29; /* 0x31b52: vstr s29, [r1] */
    *(float *)(r0 + (12)) = s4; /* 0x31b56: vstr s4, [r0, #12] */
    *(float *)(r0 + (8)) = s3; /* 0x31b5a: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31b5e: vstr s2, [r0, #4] */
    *(float *)(r1 + (12)) = s5; /* 0x31b62: vstr s5, [r1, #12] */
    *(float *)(r1 + (8)) = s0; /* 0x31b66: vstr s0, [r1, #8] */
    *(float *)(r1 + (4)) = s29; /* 0x31b6a: vstr s29, [r1, #4] */
    *(float *)(r8 + (8)) = s29; /* 0x31b6e: vstr s29, [r8, #8] */
    s0 = *(float *)(r8 + (12)); /* 0x31b72: vldr s0, [r8, #12] */
    s2 = -2.000000e+00f; /* 0x31b76: vmov.f32 s2, #-2.000000e+00 */
    s3 = -2.500000e+01f; /* 0x31b7a: vmov.f32 s3, #-2.500000e+01 */
    s4 = 0x1.0000000000000p-10f; /* 0x31b7e: vldr s4, [pc, #612] */
    s5 = (s29 - s0); /* 0x31b82: vsub.f32 s5, s29, s0 */
    s6 = s0; /* 0x31b86: vmov.f32 s6, s0 */
    *(float *)(sp + (16)) = s0; /* 0x31b8a: vstr s0, [sp, #16] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x31b8e: movs r0, #0x0 */
    s1 = (s5 / s20); /* 0x31b90: vdiv.f32 s1, s5, s20 */
    s5 = s0; /* 0x31b94: vmov.f32 s5, s0 */
    s5 = s5 + (s1 * s19); /* 0x31b98: vmla.f32 s5, s1, s19 */
    s6 = s6 + (s1 * s20); /* 0x31b9c: vmla.f32 s6, s1, s20 */
    s0 = (s0 + s1); /* 0x31ba0: vadd.f32 s0, s0, s1 */
    *(float *)(sp + (20)) = s0; /* 0x31ba4: vstr s0, [sp, #20] */
    *(float *)(sp + (24)) = s5; /* 0x31ba8: vstr s5, [sp, #24] */
    *(float *)(sp + (28)) = s6; /* 0x31bac: vstr s6, [sp, #28] */
L31bb0: r1 = r2 + (((uint32_t)r0 << 2)); /* 0x31bb0: add.w r1, r2, r0, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x31bb4: vldr s0, [r1] */
    r1 = to_bits(s0); /* 0x31bb8: vmov r1, s0 */
    fn = (s16 < s0); fz = (s16 == s0); fv = (s16 != s16 || s0 != s0); fc = !fn; /* 0x31bbc: vcmpe.f32 s16, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31bc0: vmrs APSR_nzcv, fpscr */
    s1 = -(s0); /* 0x31bc4: vneg.f32 s1, s0 */
    s1 = (!z && n == v) ? s1 : s0; /* 0x31bc8: vselgt.f32 s1, s1, s0 */
    flags_sub(r1, 0x40000000, &n, &z, &c, &v); /* 0x31bcc: cmp.w r1, #0x40000000 */
    ; /* 0x31bd0: itt ge */
    if (n == v) { r1 = r3 + (((uint32_t)r0 << 2)); } /* 0x31bd2: addge.w r1, r3, r0, lsl #2 */
    if (n == v) { *(float *)(r1 + (0)) = s19; } /* 0x31bd6: vstrge s19, [r1] */
    if (n == v) { goto L31c42; } /* 0x31bda: bge 0x31c42 */
    r1 = to_bits(s0); /* 0x31bdc: vmov r1, s0 */
    flags_sub(r1, 0xc0000000, &n, &z, &c, &v); /* 0x31be0: cmp.w r1, #0xc0000000 */
    ; /* 0x31be4: itt hs */
    if (c) { r1 = r3 + (((uint32_t)r0 << 2)); } /* 0x31be6: addhs.w r1, r3, r0, lsl #2 */
    if (c) { *(float *)(r1 + (0)) = s2; } /* 0x31bea: vstrhs s2, [r1] */
    if (c) { goto L31c42; } /* 0x31bee: bhs 0x31c42 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x31bf0: vcmpe.f32 s0, #0 */
    r1 = r3 + (((uint32_t)r0 << 2)); /* 0x31bf4: add.w r1, r3, r0, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31bf8: vmrs APSR_nzcv, fpscr */
    s1 = (s1 * s3); /* 0x31bfc: vmul.f32 s1, s1, s3 */
    s0 = s17; /* 0x31c00: vmov.f32 s0, s17 */
    s0 = s0 + (s1 * s4); /* 0x31c04: vmla.f32 s0, s1, s4 */
    s0 = (s0 * s0); /* 0x31c08: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31c0c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31c10: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31c14: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31c18: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31c1c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31c20: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31c24: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31c28: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31c2c: vmul.f32 s0, s0, s0 */
    s0 = (s17 - s0); /* 0x31c30: vsub.f32 s0, s17, s0 */
    ; /* 0x31c34: ite gt */
    if (!z && n == v) { s0 = (s0 * s19); } /* 0x31c36: vmulgt.f32 s0, s0, s19 */
    if (z || n != v) { s0 = (s0 * s2); } /* 0x31c3a: vmulle.f32 s0, s0, s2 */
    *(float *)(r1 + (0)) = s0; /* 0x31c3e: vstr s0, [r1] */
L31c42: flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x31c42: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x31c44: cmp r0, #0x4 */
    if (n != v) { goto L31bb0; } /* 0x31c46: blt 0x31bb0 */
    s30 = fir_push(&fir_output, (const float *)(sp + 32), knob_curve + 513, s16); goto L31ca4;
L31ca4: r2 = (uintptr_t)((uint8_t *)state + 428); /* 0x31ca4: ldr r2, [pc, #0x144] */
    *(float *)(r8 + (12)) = s29; /* 0x31ca6: vstr s29, [r8, #12] */
    r1 = r2 - (0x18); /* 0x31caa: sub.w r1, r2, #0x18 */
    *(float *)(r2 + (0)) = s30; /* 0x31cae: vstr s30, [r2] */
    s0 = *(float *)(r1 + (0)); /* 0x31cb2: vldr s0, [r1] */
    s3 = *(float *)(r1 + (4)); /* 0x31cb6: vldr s3, [r1, #4] */
    s2 = *(float *)(r2 + (4)); /* 0x31cba: vldr s2, [r2, #4] */
    s0 = (s30 * s0); /* 0x31cbe: vmul.f32 s0, s30, s0 */
    s4 = *(float *)(r1 + (8)); /* 0x31cc2: vldr s4, [r1, #8] */
    s1 = *(float *)(r2 + (8)); /* 0x31cc6: vldr s1, [r2, #8] */
    r0 = r1 + (0x24); /* 0x31cca: add.w r0, r1, #0x24 */
    s0 = s0 + (s2 * s3); /* 0x31cce: vmla.f32 s0, s2, s3 */
    r1 = r0 - (0x18); /* 0x31cd2: sub.w r1, r0, #0x18 */
    s3 = *(float *)(r0 + (4)); /* 0x31cd6: vldr s3, [r0, #4] */
    s5 = *(float *)(r1 + (4)); /* 0x31cda: vldr s5, [r1, #4] */
    s0 = s0 + (s1 * s4); /* 0x31cde: vmla.f32 s0, s1, s4 */
    s1 = *(float *)(r0 + (8)); /* 0x31ce2: vldr s1, [r0, #8] */
    s4 = *(float *)(r1 + (8)); /* 0x31ce6: vldr s4, [r1, #8] */
    s0 = s0 - (s3 * s5); /* 0x31cea: vmls.f32 s0, s3, s5 */
    s5 = *(float *)(r1 + (0)); /* 0x31cee: vldr s5, [r1] */
    s0 = s0 - (s1 * s4); /* 0x31cf2: vmls.f32 s0, s1, s4 */
    s1 = (s0 / s5); /* 0x31cf6: vdiv.f32 s1, s0, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31cfa: vstr s1, [r0] */
    *(float *)(r2 + (8)) = s2; /* 0x31cfe: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s30; /* 0x31d02: vstr s30, [r2, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x31d06: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31d0a: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31d0e: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x31d10: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31d14: subs r0, #0xc */
    s2 = *(float *)(r0 + (0)); /* 0x31d16: vldr s2, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x31d1a: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31d1e: adds r0, #0xc */
    s2 = (s1 * s2); /* 0x31d20: vmul.f32 s2, s1, s2 */
    s0 = *(float *)(r0 + (4)); /* 0x31d24: vldr s0, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31d28: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31d2c: subs r0, #0xc */
    s2 = s2 + (s0 * s3); /* 0x31d2e: vmla.f32 s2, s0, s3 */
    s6 = *(float *)(r0 + (8)); /* 0x31d32: vldr s6, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 88); /* 0x31d36: ldr r0, [pc, #0xb8] */
    s5 = *(float *)(r0 + (0)); /* 0x31d38: vldr s5, [r0] */
    s2 = s2 + (s4 * s6); /* 0x31d3c: vmla.f32 s2, s4, s6 */
    r0 = r1 + (0x3c); /* 0x31d40: add.w r0, r1, #0x3c */
    s3 = *(float *)(r0 + (4)); /* 0x31d44: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31d48: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 88); /* 0x31d4c: ldr r0, [pc, #0xa0] */
    s2 = s2 - (s3 * s5); /* 0x31d4e: vmls.f32 s2, s3, s5 */
    s6 = *(float *)(r0 + (4)); /* 0x31d52: vldr s6, [r0, #4] */
    r0 = r1 + (0x3c); /* 0x31d56: add.w r0, r1, #0x3c */
    s2 = s2 - (s4 * s6); /* 0x31d5a: vmls.f32 s2, s4, s6 */
    *(float *)(r0 + (0)) = s2; /* 0x31d5e: vstr s2, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31d62: subs r0, #0xc */
    *(float *)(r0 + (8)) = s0; /* 0x31d64: vstr s0, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31d68: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31d6c: adds r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31d6e: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31d72: vstr s2, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31d76: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s2; /* 0x31d78: vstr s2, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31d7c: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x31d7e: vldr s0, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x31d82: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31d86: adds r0, #0xc */
    s0 = (s2 * s0); /* 0x31d88: vmul.f32 s0, s2, s0 */
    s1 = *(float *)(r0 + (4)); /* 0x31d8c: vldr s1, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31d90: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31d94: subs r0, #0xc */
    s0 = s0 + (s1 * s3); /* 0x31d96: vmla.f32 s0, s1, s3 */
    s6 = *(float *)(r0 + (8)); /* 0x31d9a: vldr s6, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x31d9e: ldr r0, [pc, #0x54] */
    s5 = *(float *)(r0 + (0)); /* 0x31da0: vldr s5, [r0] */
    s0 = s0 + (s4 * s6); /* 0x31da4: vmla.f32 s0, s4, s6 */
    r0 = r1 + (0x60); /* 0x31da8: add.w r0, r1, #0x60 */
    s3 = *(float *)(r0 + (4)); /* 0x31dac: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31db0: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x31db4: ldr r0, [pc, #0x3c] */
    s0 = s0 - (s3 * s5); /* 0x31db6: vmls.f32 s0, s3, s5 */
    s6 = *(float *)(r0 + (4)); /* 0x31dba: vldr s6, [r0, #4] */
    r0 = r1 + (0x6c); /* 0x31dbe: add.w r0, r1, #0x6c */
    s0 = s0 - (s4 * s6); /* 0x31dc2: vmls.f32 s0, s4, s6 */
    goto L31df8; /* 0x31dc6: b 0x31df8 */
L31df8: r1 = r0 - (0xc); /* 0x31df8: sub.w r1, r0, #0xc */
    *(float *)(r1 + (0)) = s0; /* 0x31dfc: vstr s0, [r1] */
    r1 = r0 - (0x18); /* 0x31e00: sub.w r1, r0, #0x18 */
    *(float *)(r1 + (8)) = s1; /* 0x31e04: vstr s1, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x31e08: vstr s2, [r1, #4] */
    r1 = r0 - (0xc); /* 0x31e0c: sub.w r1, r0, #0xc */
    *(float *)(r1 + (8)) = s3; /* 0x31e10: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x31e14: vstr s0, [r1, #4] */
    r1 = r0 + (0xc); /* 0x31e18: add.w r1, r0, #0xc */
    *(float *)(r1 + (0)) = s0; /* 0x31e1c: vstr s0, [r1] */
    s2 = *(float *)(r0 + (0)); /* 0x31e20: vldr s2, [r0] */
    s1 = *(float *)(r0 + (4)); /* 0x31e24: vldr s1, [r0, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x31e28: vldr s3, [r1, #4] */
    s2 = (s0 * s2); /* 0x31e2c: vmul.f32 s2, s0, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x31e30: vldr s5, [r0, #8] */
    r1 = r0 + (0x18); /* 0x31e34: add.w r1, r0, #0x18 */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31e38: adds r0, #0xc */
    s2 = s2 + (s3 * s1); /* 0x31e3a: vmla.f32 s2, s3, s1 */
    s4 = *(float *)(r0 + (8)); /* 0x31e3e: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 104); /* 0x31e42: ldr r0, [pc, #0x178] */
    r2 = r1 + (0x18); /* 0x31e44: add.w r2, r1, #0x18 */
    s1 = *(float *)(r1 + (4)); /* 0x31e48: vldr s1, [r1, #4] */
    s6 = *(float *)(r0 + (0)); /* 0x31e4c: vldr s6, [r0] */
    s2 = s2 + (s4 * s5); /* 0x31e50: vmla.f32 s2, s4, s5 */
    s4 = *(float *)(r1 + (8)); /* 0x31e54: vldr s4, [r1, #8] */
    s5 = *(float *)(r0 + (4)); /* 0x31e58: vldr s5, [r0, #4] */
    r0 = r1 + (0xc); /* 0x31e5c: add.w r0, r1, #0xc */
    r3 = r0 - (0x18); /* 0x31e60: sub.w r3, r0, #0x18 */
    s2 = s2 - (s1 * s6); /* 0x31e64: vmls.f32 s2, s1, s6 */
    s2 = s2 - (s4 * s5); /* 0x31e68: vmls.f32 s2, s4, s5 */
    *(float *)(r1 + (0)) = s2; /* 0x31e6c: vstr s2, [r1] */
    *(float *)(r3 + (8)) = s3; /* 0x31e70: vstr s3, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x31e74: vstr s0, [r3, #4] */
    *(float *)(r1 + (8)) = s1; /* 0x31e78: vstr s1, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x31e7c: vstr s2, [r1, #4] */
    *(float *)(r2 + (0)) = s2; /* 0x31e80: vstr s2, [r2] */
    s1 = *(float *)(r0 + (0)); /* 0x31e84: vldr s1, [r0] */
    s0 = *(float *)(r0 + (4)); /* 0x31e88: vldr s0, [r0, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x31e8c: vldr s3, [r2, #4] */
    s1 = (s2 * s1); /* 0x31e90: vmul.f32 s1, s2, s1 */
    s5 = *(float *)(r0 + (8)); /* 0x31e94: vldr s5, [r0, #8] */
    s4 = *(float *)(r2 + (8)); /* 0x31e98: vldr s4, [r2, #8] */
    r1 = r0 + (0x18); /* 0x31e9c: add.w r1, r0, #0x18 */
    r0 = (uintptr_t)((uint8_t *)state + 112); /* 0x31ea0: ldr r0, [pc, #0x11c] */
    s1 = s1 + (s3 * s0); /* 0x31ea2: vmla.f32 s1, s3, s0 */
    s0 = *(float *)(r1 + (4)); /* 0x31ea6: vldr s0, [r1, #4] */
    s6 = *(float *)(r0 + (0)); /* 0x31eaa: vldr s6, [r0] */
    r3 = r1 + (0x18); /* 0x31eae: add.w r3, r1, #0x18 */
    s1 = s1 + (s4 * s5); /* 0x31eb2: vmla.f32 s1, s4, s5 */
    s4 = *(float *)(r1 + (8)); /* 0x31eb6: vldr s4, [r1, #8] */
    s5 = *(float *)(r0 + (4)); /* 0x31eba: vldr s5, [r0, #4] */
    r0 = r1 + (0xc); /* 0x31ebe: add.w r0, r1, #0xc */
    s1 = s1 - (s0 * s6); /* 0x31ec2: vmls.f32 s1, s0, s6 */
    s1 = s1 - (s4 * s5); /* 0x31ec6: vmls.f32 s1, s4, s5 */
    *(float *)(r1 + (0)) = s1; /* 0x31eca: vstr s1, [r1] */
    *(float *)(r2 + (8)) = s3; /* 0x31ece: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s2; /* 0x31ed2: vstr s2, [r2, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x31ed6: vstr s0, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31eda: vstr s1, [r1, #4] */
    *(float *)(r3 + (0)) = s1; /* 0x31ede: vstr s1, [r3] */
    s0 = *(float *)(r0 + (0)); /* 0x31ee2: vldr s0, [r0] */
    s4 = *(float *)(r0 + (4)); /* 0x31ee6: vldr s4, [r0, #4] */
    s2 = *(float *)(r3 + (4)); /* 0x31eea: vldr s2, [r3, #4] */
    s0 = (s1 * s0); /* 0x31eee: vmul.f32 s0, s1, s0 */
    s5 = *(float *)(r0 + (8)); /* 0x31ef2: vldr s5, [r0, #8] */
    s3 = *(float *)(r3 + (8)); /* 0x31ef6: vldr s3, [r3, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 120); /* 0x31efa: ldr r1, [pc, #0xc8] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31efc: adds r0, #0x18 */
    s0 = s0 + (s2 * s4); /* 0x31efe: vmla.f32 s0, s2, s4 */
    s4 = *(float *)(r1 + (0)); /* 0x31f02: vldr s4, [r1] */
    s0 = s0 + (s3 * s5); /* 0x31f06: vmla.f32 s0, s3, s5 */
    s3 = *(float *)(r0 + (4)); /* 0x31f0a: vldr s3, [r0, #4] */
    s5 = *(float *)(r1 + (4)); /* 0x31f0e: vldr s5, [r1, #4] */
    s0 = s0 - (s3 * s4); /* 0x31f12: vmls.f32 s0, s3, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x31f16: vldr s4, [r0, #8] */
    r1 = r0 + (0x18); /* 0x31f1a: add.w r1, r0, #0x18 */
    r2 = r0 + (0xc); /* 0x31f1e: add.w r2, r0, #0xc */
    s0 = s0 - (s4 * s5); /* 0x31f22: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x31f26: vstr s0, [r0] */
    *(float *)(r3 + (8)) = s2; /* 0x31f2a: vstr s2, [r3, #8] */
    *(float *)(r3 + (4)) = s1; /* 0x31f2e: vstr s1, [r3, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x31f32: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31f36: vstr s0, [r0, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x31f3a: vstr s0, [r1] */
    s1 = *(float *)(r2 + (0)); /* 0x31f3e: vldr s1, [r2] */
    s3 = *(float *)(r2 + (4)); /* 0x31f42: vldr s3, [r2, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x31f46: vldr s2, [r1, #4] */
    s1 = (s0 * s1); /* 0x31f4a: vmul.f32 s1, s0, s1 */
    s4 = *(float *)(r2 + (8)); /* 0x31f4e: vldr s4, [r2, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 128); /* 0x31f52: ldr r2, [pc, #0x74] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x31f54: adds r0, #0x24 */
    s1 = s1 + (s2 * s3); /* 0x31f56: vmla.f32 s1, s2, s3 */
    s3 = *(float *)(r1 + (8)); /* 0x31f5a: vldr s3, [r1, #8] */
    s5 = *(float *)(r2 + (4)); /* 0x31f5e: vldr s5, [r2, #4] */
    s1 = s1 + (s3 * s4); /* 0x31f62: vmla.f32 s1, s3, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31f66: vldr s4, [r2] */
    s3 = *(float *)(r0 + (4)); /* 0x31f6a: vldr s3, [r0, #4] */
    s1 = s1 - (s3 * s4); /* 0x31f6e: vmls.f32 s1, s3, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x31f72: vldr s4, [r0, #8] */
    s1 = s1 - (s4 * s5); /* 0x31f76: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31f7a: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s2; /* 0x31f7e: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x31f82: vstr s0, [r1, #4] */
    s0 = 0x1.99999a0000000p-1f; /* 0x31f86: vldr s0, [pc, #68] */
    *(float *)(r0 + (8)) = s3; /* 0x31f8a: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31f8e: vstr s1, [r0, #4] */
    s0 = (s1 * s0); /* 0x31f92: vmul.f32 s0, s1, s0 */
    s1 = *(float *)(r8 + (60)); /* 0x31f96: vldr s1, [r8, #60] */
    s0 = (s0 * s1); /* 0x31f9a: vmul.f32 s0, s0, s1 */
    *(float *)(r9 + (0)) = s0; /* 0x31f9e: vstr s0, [r9] */
    *(float *)(r9 + (4)) = s0; /* 0x31fa2: vstr s0, [r9, #4] */
L31fa6: flags_add(r7, 0x2, &n, &z, &c, &v); r7 = r7 + (0x2); /* 0x31fa6: adds r7, r7, #0x2 */
    flags_sub(r7, r10, &n, &z, &c, &v); /* 0x31fa8: cmp r7, r10 */
    if (n != v) { goto L31540; } /* 0x31faa: blt.w 0x31540 */
    ; /* 0x31fb0: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x31fb6: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
