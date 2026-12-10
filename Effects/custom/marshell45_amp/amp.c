/* C transcription of Marshell45. Stock AMP SHA-256: 12690df5cc7680146fc6fdd8716ec640dab0eb0e821c7c123b578ad33cd04c9e */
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
    ; /* 0x31dec: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    s1 = 0x1.3333340000000p-4f; /* 0x31df0: vldr s1, [pc, #436] */
    s5 = 0x1.0c653e0000000p-6f; /* 0x31df4: vldr s5, [pc, #436] */
    s7 = 0x1.a7da0e0000000p-7f; /* 0x31df8: vldr s7, [pc, #436] */
    s2 = 0x1.3dbd660000000p-5f; /* 0x31dfc: vldr s2, [pc, #436] */
    s17 = 0x1.03c9fa0000000p-6f; /* 0x31e00: vldr s17, [pc, #436] */
    s19 = 0x1.6103e20000000p-5f; /* 0x31e04: vldr s19, [pc, #436] */
    s22 = 0x1.7a7a040000000p-7f; /* 0x31e08: vldr s22, [pc, #436] */
    s18 = 0x1.ac45220000000p-6f; /* 0x31e0c: vldr s18, [pc, #436] */
    s20 = 0x1.37d20c0000000p-4f; /* 0x31e10: vldr s20, [pc, #436] */
    s21 = 0x1.2e88500000000p-4f; /* 0x31e14: vldr s21, [pc, #436] */
    s23 = 0x1.871e380000000p-6f; /* 0x31e18: vldr s23, [pc, #436] */
    s11 = 0x1.3eaeba0000000p-1f; /* 0x31e1c: vldr s11, [pc, #436] */
    s13 = 0x1.b71cda0000000p+0f; /* 0x31e20: vldr s13, [pc, #436] */
    s15 = 0x1.9033a40000000p+0f; /* 0x31e24: vldr s15, [pc, #436] */
    s16 = 0x1.e1b8820000000p-2f; /* 0x31e28: vldr s16, [pc, #436] */
    s14 = 3.000000e+00f; /* 0x31e2c: vmov.f32 s14, #3.000000e+00 */
    s24 = 0x1.2f31900000000p+0f; /* 0x31e30: vldr s24, [pc, #432] */
    s3 = 0x1.27c8e80000000p-5f; /* 0x31e34: vldr s3, [pc, #432] */
    s27 = 0x1.6867380000000p+1f; /* 0x31e38: vldr s27, [pc, #432] */
    s4 = 0x1.2f1fa60000000p-7f; /* 0x31e3c: vldr s4, [pc, #432] */
    s25 = 0x1.b538c60000000p-7f; /* 0x31e40: vldr s25, [pc, #432] */
    s26 = 0x1.9727d40000000p+1f; /* 0x31e44: vldr s26, [pc, #432] */
    s28 = 0x1.0642a00000000p-5f; /* 0x31e48: vldr s28, [pc, #432] */
    s29 = 0x1.a360a20000000p-1f; /* 0x31e4c: vldr s29, [pc, #432] */
    s12 = 0x1.99999a0000000p-6f; /* 0x31e50: vldr s12, [pc, #432] */
    s6 = 0x1.fde45c0000000p-7f; /* 0x31e54: vldr s6, [pc, #432] */
    s8 = 0x1.5f4a480000000p-5f; /* 0x31e58: vldr s8, [pc, #432] */
    s9 = 0x1.40294a0000000p-5f; /* 0x31e5c: vldr s9, [pc, #432] */
    s30 = 0x1.8160680000000p-7f; /* 0x31e60: vldr s30, [pc, #432] */
    s31 = 0x1.ad6eca0000000p-12f; /* 0x31e64: vldr s31, [pc, #432] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31e68: ldr r0, [pc, #0x1b0] */
    s0 = *(float *)(r0 + (40)); /* 0x31e6a: vldr s0, [r0, #40] */
    s10 = (s0 * s1); /* 0x31e6e: vmul.f32 s10, s0, s1 */
    s1 = *(float *)(r0 + (32)); /* 0x31e72: vldr s1, [r0, #32] */
    s3 = (s0 * s3); /* 0x31e76: vmul.f32 s3, s0, s3 */
    s2 = (s0 * s2); /* 0x31e7a: vmul.f32 s2, s0, s2 */
    s24 = (s1 * s24); /* 0x31e7e: vmul.f32 s24, s1, s24 */
    s27 = (s1 * s27); /* 0x31e82: vmul.f32 s27, s1, s27 */
    s3 = s3 - (s1 * s26); /* 0x31e86: vmls.f32 s3, s1, s26 */
    s2 = s2 - (s1 * s5); /* 0x31e8a: vmls.f32 s2, s1, s5 */
    s24 = s24 - (s0 * s25); /* 0x31e8e: vmls.f32 s24, s0, s25 */
    s25 = *(float *)(r0 + (48)); /* 0x31e92: vldr s25, [r0, #48] */
    s27 = s27 - (s0 * s28); /* 0x31e96: vmls.f32 s27, s0, s28 */
    s4 = (s0 * s4); /* 0x31e9a: vmul.f32 s4, s0, s4 */
    s26 = (s10 * s25); /* 0x31e9e: vmul.f32 s26, s10, s25 */
    s11 = (s1 * s11); /* 0x31ea2: vmul.f32 s11, s1, s11 */
    s2 = s2 + (s25 * s21); /* 0x31ea6: vmla.f32 s2, s25, s21 */
    s4 = s4 - (s1 * s29); /* 0x31eaa: vmls.f32 s4, s1, s29 */
    s26 = s26 - (s0 * s19); /* 0x31eae: vmls.f32 s26, s0, s19 */
    s19 = (s1 * s7); /* 0x31eb2: vmul.f32 s19, s1, s7 */
    s24 = s24 + (s11 * s0); /* 0x31eb6: vmla.f32 s24, s11, s0 */
    s14 = (s1 * s14); /* 0x31eba: vmul.f32 s14, s1, s14 */
    s12 = (s0 * s12); /* 0x31ebe: vmul.f32 s12, s0, s12 */
    s19 = s19 - (s0 * s22); /* 0x31ec2: vmls.f32 s19, s0, s22 */
    s26 = s26 - (s25 * s20); /* 0x31ec6: vmls.f32 s26, s25, s20 */
    s20 = (s1 * s5); /* 0x31eca: vmul.f32 s20, s1, s5 */
    s5 = (s1 * s13); /* 0x31ece: vmul.f32 s5, s1, s13 */
    s13 = (s1 * s15); /* 0x31ed2: vmul.f32 s13, s1, s15 */
    s15 = (s1 * s16); /* 0x31ed6: vmul.f32 s15, s1, s16 */
    s20 = s20 + (s0 * s17); /* 0x31eda: vmla.f32 s20, s0, s17 */
    s26 = s26 - (s5 * s0); /* 0x31ede: vmls.f32 s26, s5, s0 */
    s3 = s3 - (s5 * s0); /* 0x31ee2: vmls.f32 s3, s5, s0 */
    s19 = s19 - (s25 * s23); /* 0x31ee6: vmls.f32 s19, s25, s23 */
    s27 = s27 + (s13 * s0); /* 0x31eea: vmla.f32 s27, s13, s0 */
    s5 = (s0 * s0); /* 0x31eee: vmul.f32 s5, s0, s0 */
    s20 = s20 + (s25 * s18); /* 0x31ef2: vmla.f32 s20, s25, s18 */
    s4 = s4 - (s15 * s0); /* 0x31ef6: vmls.f32 s4, s15, s0 */
    s2 = s2 + (s13 * s0); /* 0x31efa: vmla.f32 s2, s13, s0 */
    s19 = s19 - (s15 * s0); /* 0x31efe: vmls.f32 s19, s15, s0 */
    s26 = s26 - (s14 * s25); /* 0x31f02: vmls.f32 s26, s14, s25 */
    s24 = s24 - (s5 * s6); /* 0x31f06: vmls.f32 s24, s5, s6 */
    s20 = s20 + (s11 * s0); /* 0x31f0a: vmla.f32 s20, s11, s0 */
    s3 = s3 + (s5 * s8); /* 0x31f0e: vmla.f32 s3, s5, s8 */
    s27 = s27 - (s5 * s9); /* 0x31f12: vmls.f32 s27, s5, s9 */
    s2 = s2 + (s14 * s25); /* 0x31f16: vmla.f32 s2, s14, s25 */
    s19 = s19 - (s1 * s25); /* 0x31f1a: vmls.f32 s19, s1, s25 */
    s26 = s26 - (s1 * s7); /* 0x31f1e: vmls.f32 s26, s1, s7 */
    s20 = s20 + (s1 * s25); /* 0x31f22: vmla.f32 s20, s1, s25 */
    s0 = 0x1.5314d60000000p-12f; /* 0x31f26: vldr s0, [pc, #248] */
    r0 = (uintptr_t)((uint8_t *)state + 320); /* 0x31f2a: ldr r0, [pc, #0x108] */
    s2 = s2 - (s10 * s25); /* 0x31f2c: vmls.f32 s2, s10, s25 */
    s19 = s19 + (s12 * s25); /* 0x31f30: vmla.f32 s19, s12, s25 */
    s26 = s26 + (s5 * s8); /* 0x31f34: vmla.f32 s26, s5, s8 */
    s20 = s20 - (s12 * s25); /* 0x31f38: vmls.f32 s20, s12, s25 */
    s4 = s4 + (s5 * s30); /* 0x31f3c: vmla.f32 s4, s5, s30 */
    s13 = 0x1.faea6c0000000p-6f; /* 0x31f40: vldr s13, [pc, #224] */
    s2 = s2 - (s5 * s9); /* 0x31f44: vmls.f32 s2, s5, s9 */
    s19 = s19 + (s5 * s30); /* 0x31f48: vmla.f32 s19, s5, s30 */
    r1 = r0 - (0x10); /* 0x31f4c: sub.w r1, r0, #0x10 */
    s20 = s20 - (s5 * s6); /* 0x31f50: vmls.f32 s20, s5, s6 */
    s5 = (s26 - s0); /* 0x31f54: vsub.f32 s5, s26, s0 */
    s15 = 0x1.498d980000000p-4f; /* 0x31f58: vldr s15, [pc, #204] */
    s2 = (s2 - s31); /* 0x31f5c: vsub.f32 s2, s2, s31 */
    s16 = 0x1.1ae30a0000000p-4f; /* 0x31f60: vldr s16, [pc, #200] */
    s0 = (s19 + s0); /* 0x31f64: vadd.f32 s0, s19, s0 */
    s6 = (s20 + s31); /* 0x31f68: vadd.f32 s6, s20, s31 */
    s11 = 0x1.401fd60000000p-6f; /* 0x31f6c: vldr s11, [pc, #192] */
    s1 = (s24 + s13); /* 0x31f70: vadd.f32 s1, s24, s13 */
    *(float *)(r1 + (0)) = s6; /* 0x31f74: vstr s6, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x31f78: vstr s5, [r1, #4] */
    s3 = (s3 - s15); /* 0x31f7c: vsub.f32 s3, s3, s15 */
    *(float *)(r1 + (8)) = s2; /* 0x31f80: vstr s2, [r1, #8] */
    s7 = (s27 + s16); /* 0x31f84: vadd.f32 s7, s27, s16 */
    *(float *)(r1 + (12)) = s0; /* 0x31f88: vstr s0, [r1, #12] */
    s4 = (s4 - s11); /* 0x31f8c: vsub.f32 s4, s4, s11 */
    *(float *)(r0 + (0)) = s1; /* 0x31f90: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x31f94: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x31f98: vstr s7, [r0, #8] */
    *(float *)(r0 + (12)) = s4; /* 0x31f9c: vstr s4, [r0, #12] */
    ; /* 0x31fa0: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x31fa4: bx lr */
}

static void update_presence(void)
{
    uintptr_t r0 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0;
    ; /* 0x32038: push {r4, r5, r6, lr} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x3203a: ldr r0, [pc, #0x98] */
    s1 = 0x1.6b33340000000p+4f; /* 0x3203c: vldr s1, [pc, #152] */
    s2 = 0x1.4000000000000p+5f; /* 0x32040: vldr s2, [pc, #152] */
    ; /* 0x32044: vpush {d8, d9, d10} */
    s0 = *(float *)(r0 + (56)); /* 0x32048: vldr s0, [r0, #56] */
    s0 = (s0 * s1); /* 0x3204c: vmul.f32 s0, s0, s1 */
    s1 = (s0 / s2); /* 0x32050: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x32054: vmov.f32 s0, #1.000000e+01 */
    s0 = presence_power(s1); /* 0x32058: bl 0x30600 */
    s19 = 0x1.54a1060000000p+1f; /* 0x3205c: vldr s19, [pc, #128] */
    s17 = s0; /* 0x32060: vmov.f32 s17, s0 */
    s0 = s19; /* 0x32064: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, false); /* 0x32068: bl 0x30c64 */
    s1 = 0x1.3333340000000p-2f; /* 0x3206c: vldr s1, [pc, #116] */
    s16 = 1.000000e+00f; /* 0x32070: vmov.f32 s16, #1.000000e+00 */
    r4 = (uintptr_t)((uint8_t *)state + 368); /* 0x32074: ldr r4, [pc, #0x70] */
    s18 = (s0 / s1); /* 0x32076: vdiv.f32 s18, s0, s1 */
    s0 = s16; /* 0x3207a: vmov.f32 s0, s16 */
    s0 = s0 + (s18 * s17); /* 0x3207e: vmla.f32 s0, s18, s17 */
    *(float *)(r4 + (0)) = s0; /* 0x32082: vstr s0, [r4] */
    s0 = s19; /* 0x32086: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, true); /* 0x3208a: bl 0x302c8 */
    s21 = (s18 / s17); /* 0x3208e: vdiv.f32 s21, s18, s17 */
    s20 = -2.000000e+00f; /* 0x32092: vmov.f32 s20, #-2.000000e+00 */
    s1 = s16; /* 0x32096: vmov.f32 s1, s16 */
    s0 = (s0 * s20); /* 0x3209a: vmul.f32 s0, s0, s20 */
    s1 = s1 - (s18 * s17); /* 0x3209e: vmls.f32 s1, s18, s17 */
    r5 = r4 + (0xc); /* 0x320a2: add.w r5, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x320a6: vstr s0, [r4, #4] */
    s0 = s19; /* 0x320aa: vmov.f32 s0, s19 */
    *(float *)(r4 + (8)) = s1; /* 0x320ae: vstr s1, [r4, #8] */
    s2 = (s21 + s16); /* 0x320b2: vadd.f32 s2, s21, s16 */
    *(float *)(r5 + (0)) = s2; /* 0x320b6: vstr s2, [r5] */
    s0 = stock_lfo(s0, true); /* 0x320ba: bl 0x302c8 */
    s0 = (s0 * s20); /* 0x320be: vmul.f32 s0, s0, s20 */
    s1 = (s16 - s21); /* 0x320c2: vsub.f32 s1, s16, s21 */
    *(float *)(r5 + (4)) = s0; /* 0x320c6: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x320ca: vstr s1, [r5, #8] */
    ; /* 0x320ce: vpop {d8, d9, d10} */
    return; /* 0x320d2: pop {r4, r5, r6, pc} */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x30f98: push {r4, r5, r6, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x30f9a: ldr r2, [pc, #0x370] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x30f9c: ldr r3, [pc, #0x374] */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x30f9e: ldr.w r12, [pc, #0x36c] */
    ; /* 0x30fa2: vpush {d8, d9} */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 0)); /* 0x30fa6: ldrh r1, [r0] */
    r1 = r2 + (((uint32_t)r1 << 2)); /* 0x30fa8: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x30fac: ldr r2, [pc, #0x360] */
    s16 = *(float *)(r1 + (0)); /* 0x30fae: vldr s16, [r1] */
    *(float *)(r2 + (24)) = s16; /* 0x30fb2: vstr s16, [r2, #24] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 2)); /* 0x30fb6: ldrh r1, [r0, #0x2] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x30fb8: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30fbc: vldr s0, [r1] */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x30fc0: ldr r1, [pc, #0x354] */
    *(float *)(r2 + (56)) = s0; /* 0x30fc2: vstr s0, [r2, #56] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 4)); /* 0x30fc6: ldrh r3, [r0, #0x4] */
    s1 = *(float *)(r1 + (0)); /* 0x30fc8: vldr s1, [r1] */
    s0 = from_bits(r3); /* 0x30fcc: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30fd0: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30fd4: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (64)) = s0; /* 0x30fd8: vstr s0, [r2, #64] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 6)); /* 0x30fdc: ldrh r3, [r0, #0x6] */
    r3 = r12 + (((uint32_t)r3 << 2)); /* 0x30fde: add.w r3, r12, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x30fe2: vldr s0, [r3] */
    *(float *)(r2 + (32)) = s0; /* 0x30fe6: vstr s0, [r2, #32] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 8)); /* 0x30fea: ldrh r3, [r0, #0x8] */
    s0 = from_bits(r3); /* 0x30fec: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30ff0: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30ff4: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (40)) = s0; /* 0x30ff8: vstr s0, [r2, #40] */
    r0 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 10)); /* 0x30ffc: ldrh r0, [r0, #0xa] */
    s0 = 0x0.0p+0f; /* 0x30ffe: vldr s0, [pc, #796] */
    s2 = s1; /* 0x31002: vmov.f32 s2, s1 */
    s1 = from_bits(r0); /* 0x31006: vmov s1, r0 */
    r1 = (uintptr_t)((uint8_t *)state + 148); /* 0x3100a: ldr r1, [pc, #0x314] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x3100c: movs r0, #0x0 */
    s1 = (float)to_bits(s1); /* 0x3100e: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s2); /* 0x31012: vmul.f32 s1, s1, s2 */
    *(float *)(r2 + (48)) = s1; /* 0x31016: vstr s1, [r2, #48] */
    *(float *)(r2 + (4)) = s0; /* 0x3101a: vstr s0, [r2, #4] */
    *(float *)(r2 + (8)) = s0; /* 0x3101e: vstr s0, [r2, #8] */
    *(float *)(r2 + (12)) = s0; /* 0x31022: vstr s0, [r2, #12] */
    *(float *)(r2 + (16)) = s0; /* 0x31026: vstr s0, [r2, #16] */
    *(AliasWord *)(r1 + (0xc)) = r0; /* 0x3102a: str r0, [r1, #0xc] */
    *(AliasWord *)(r1 + (0x10)) = r0; /* 0x3102c: str r0, [r1, #0x10] */
    *(AliasWord *)(r1 + (0x14)) = r0; /* 0x3102e: str r0, [r1, #0x14] */
    *(AliasWord *)(r1 + (0x18)) = r0; /* 0x31030: str r0, [r1, #0x18] */
    *(AliasWord *)(r1 + (0x1c)) = r0; /* 0x31032: str r0, [r1, #0x1c] */
    *(AliasWord *)(r1 + (0x20)) = r0; /* 0x31034: str r0, [r1, #0x20] */
    *(AliasWord *)(r1 + (0x30)) = r0; /* 0x31036: str r0, [r1, #0x30] */
    *(AliasWord *)(r1 + (0x34)) = r0; /* 0x31038: str r0, [r1, #0x34] */
    *(AliasWord *)(r1 + (0x38)) = r0; /* 0x3103a: str r0, [r1, #0x38] */
    *(AliasWord *)(r1 + (0x3c)) = r0; /* 0x3103c: str r0, [r1, #0x3c] */
    *(AliasWord *)(r1 + (0x40)) = r0; /* 0x3103e: str r0, [r1, #0x40] */
    *(AliasWord *)(r1 + (0x44)) = r0; /* 0x31040: str r0, [r1, #0x44] */
    *(AliasWord *)(r1 + (0x54)) = r0; /* 0x31042: str r0, [r1, #0x54] */
    *(AliasWord *)(r1 + (0x58)) = r0; /* 0x31044: str r0, [r1, #0x58] */
    *(AliasWord *)(r1 + (0x5c)) = r0; /* 0x31046: str r0, [r1, #0x5c] */
    *(AliasWord *)(r1 + (0x60)) = r0; /* 0x31048: str r0, [r1, #0x60] */
    *(AliasWord *)(r1 + (0x64)) = r0; /* 0x3104a: str r0, [r1, #0x64] */
    *(AliasWord *)(r1 + (0x68)) = r0; /* 0x3104c: str r0, [r1, #0x68] */
    *(AliasWord *)(r2 + (0x64)) = r0; /* 0x3104e: str r0, [r2, #0x64] */
    *(AliasWord *)(r2 + (0x68)) = r0; /* 0x31050: str r0, [r2, #0x68] */
    *(AliasWord *)(r2 + (0x6c)) = r0; /* 0x31052: str r0, [r2, #0x6c] */
    *(AliasWord *)(r2 + (0x70)) = r0; /* 0x31054: str r0, [r2, #0x70] */
    *(AliasWord *)(r1 + (0x84)) = r0; /* 0x31056: str.w r0, [r1, #0x84] */
    *(AliasWord *)(r1 + (0x88)) = r0; /* 0x3105a: str.w r0, [r1, #0x88] */
    *(AliasWord *)(r1 + (0x8c)) = r0; /* 0x3105e: str.w r0, [r1, #0x8c] */
    *(AliasWord *)(r1 + (0x90)) = r0; /* 0x31062: str.w r0, [r1, #0x90] */
    *(AliasWord *)(r1 + (0x94)) = r0; /* 0x31066: str.w r0, [r1, #0x94] */
    *(AliasWord *)(r1 + (0x98)) = r0; /* 0x3106a: str.w r0, [r1, #0x98] */
    *(AliasWord *)(r1 + (0xbc)) = r0; /* 0x3106e: str.w r0, [r1, #0xbc] */
    *(AliasWord *)(r1 + (0xc0)) = r0; /* 0x31072: str.w r0, [r1, #0xc0] */
    *(AliasWord *)(r1 + (0xc4)) = r0; /* 0x31076: str.w r0, [r1, #0xc4] */
    *(AliasWord *)(r1 + (0xc8)) = r0; /* 0x3107a: str.w r0, [r1, #0xc8] */
    *(AliasWord *)(r1 + (0xcc)) = r0; /* 0x3107e: str.w r0, [r1, #0xcc] */
    *(AliasWord *)(r1 + (0xd0)) = r0; /* 0x31082: str.w r0, [r1, #0xd0] */
    *(AliasWord *)(r1 + (0xd4)) = r0; /* 0x31086: str.w r0, [r1, #0xd4] */
    *(AliasWord *)(r1 + (0xd8)) = r0; /* 0x3108a: str.w r0, [r1, #0xd8] */
    *(AliasWord *)(r1 + (0xf4)) = r0; /* 0x3108e: str.w r0, [r1, #0xf4] */
    *(AliasWord *)(r1 + (0xf8)) = r0; /* 0x31092: str.w r0, [r1, #0xf8] */
    *(AliasWord *)(r1 + (0xfc)) = r0; /* 0x31096: str.w r0, [r1, #0xfc] */
    *(AliasWord *)(r1 + (0x100)) = r0; /* 0x3109a: str.w r0, [r1, #0x100] */
    *(AliasWord *)(r1 + (0x104)) = r0; /* 0x3109e: str.w r0, [r1, #0x104] */
    *(AliasWord *)(r1 + (0x108)) = r0; /* 0x310a2: str.w r0, [r1, #0x108] */
    *(AliasWord *)(r1 + (0x118)) = r0; /* 0x310a6: str.w r0, [r1, #0x118] */
    *(AliasWord *)(r1 + (0x11c)) = r0; /* 0x310aa: str.w r0, [r1, #0x11c] */
    *(AliasWord *)(r1 + (0x120)) = r0; /* 0x310ae: str.w r0, [r1, #0x120] */
    *(AliasWord *)(r1 + (0x124)) = r0; /* 0x310b2: str.w r0, [r1, #0x124] */
    *(AliasWord *)(r1 + (0x128)) = r0; /* 0x310b6: str.w r0, [r1, #0x128] */
    *(AliasWord *)(r1 + (0x12c)) = r0; /* 0x310ba: str.w r0, [r1, #0x12c] */
    *(AliasWord *)(r1 + (0x13c)) = r0; /* 0x310be: str.w r0, [r1, #0x13c] */
    *(AliasWord *)(r1 + (0x140)) = r0; /* 0x310c2: str.w r0, [r1, #0x140] */
    *(AliasWord *)(r1 + (0x144)) = r0; /* 0x310c6: str.w r0, [r1, #0x144] */
    *(AliasWord *)(r1 + (0x148)) = r0; /* 0x310ca: str.w r0, [r1, #0x148] */
    *(AliasWord *)(r1 + (0x14c)) = r0; /* 0x310ce: str.w r0, [r1, #0x14c] */
    *(AliasWord *)(r1 + (0x150)) = r0; /* 0x310d2: str.w r0, [r1, #0x150] */
    *(AliasWord *)(r1 + (0x160)) = r0; /* 0x310d6: str.w r0, [r1, #0x160] */
    *(AliasWord *)(r1 + (0x164)) = r0; /* 0x310da: str.w r0, [r1, #0x164] */
    *(AliasWord *)(r1 + (0x168)) = r0; /* 0x310de: str.w r0, [r1, #0x168] */
    *(AliasWord *)(r1 + (0x16c)) = r0; /* 0x310e2: str.w r0, [r1, #0x16c] */
    *(AliasWord *)(r1 + (0x170)) = r0; /* 0x310e6: str.w r0, [r1, #0x170] */
    *(AliasWord *)(r1 + (0x174)) = r0; /* 0x310ea: str.w r0, [r1, #0x174] */
    *(AliasWord *)(r1 + (0x184)) = r0; /* 0x310ee: str.w r0, [r1, #0x184] */
    *(AliasWord *)(r1 + (0x188)) = r0; /* 0x310f2: str.w r0, [r1, #0x188] */
    *(AliasWord *)(r1 + (0x18c)) = r0; /* 0x310f6: str.w r0, [r1, #0x18c] */
    *(AliasWord *)(r1 + (0x190)) = r0; /* 0x310fa: str.w r0, [r1, #0x190] */
    *(AliasWord *)(r1 + (0x194)) = r0; /* 0x310fe: str.w r0, [r1, #0x194] */
    *(AliasWord *)(r1 + (0x198)) = r0; /* 0x31102: str.w r0, [r1, #0x198] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x31106: movs r1, #0xa0 */
    r0 = (uintptr_t)((uint8_t *)state + 560); /* 0x31108: ldr r0, [pc, #0x218] */
    fir_reset(&fir_input); goto L3110e;
L3110e: r0 = (uintptr_t)((uint8_t *)state + 720); /* 0x3110e: ldr r0, [pc, #0x218] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x31110: movs r1, #0xa0 */
    fir_reset(&fir_output); goto L31116;
L31116: s0 = 0x1.18df900000000p+3f; /* 0x31116: vldr s0, [pc, #532] */
    s1 = -0x1.80024e0000000p+3f; /* 0x3111a: vldr s1, [pc, #532] */
    s2 = 0x1.0764300000000p+2f; /* 0x3111e: vldr s2, [pc, #532] */
    s3 = -0x1.ac3ade0000000p+0f; /* 0x31122: vldr s3, [pc, #532] */
    s4 = 0x1.588b680000000p-1f; /* 0x31126: vldr s4, [pc, #532] */
    s5 = 0x1.bfe2b40000000p+2f; /* 0x3112a: vldr s5, [pc, #532] */
    s6 = 0x1.2826e20000000p+3f; /* 0x3112e: vldr s6, [pc, #532] */
    s7 = 0x1.5e16700000000p+1f; /* 0x31132: vldr s7, [pc, #532] */
    s8 = -0x1.cf21960000000p-1f; /* 0x31136: vldr s8, [pc, #532] */
    s9 = 0x1.37e4220000000p-3f; /* 0x3113a: vldr s9, [pc, #532] */
    s10 = 0x1.7612060000000p+3f; /* 0x3113e: vldr s10, [pc, #532] */
    r0 = (uintptr_t)((uint8_t *)state + 220); /* 0x31142: ldr r0, [pc, #0x214] */
    s11 = -0x1.80024e0000000p+3f; /* 0x31144: vldr s11, [pc, #488] */
    s12 = 0x1.3fae580000000p-2f; /* 0x31148: vldr s12, [pc, #528] */
    s13 = 0x1.c1c4fc0000000p-1f; /* 0x3114c: vldr s13, [pc, #528] */
    s14 = 0x1.6259920000000p-6f; /* 0x31150: vldr s14, [pc, #528] */
    r1 = r0 - (0x48); /* 0x31154: sub.w r1, r0, #0x48 */
    *(float *)(r1 + (0)) = s0; /* 0x31158: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x3115c: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x31160: vstr s2, [r1, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 68); /* 0x31164: ldr r1, [pc, #0x200] */
    *(float *)(r1 + (0)) = s3; /* 0x31166: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s4; /* 0x3116a: vstr s4, [r1, #4] */
    r1 = r0 - (0x24); /* 0x3116e: sub.w r1, r0, #0x24 */
    *(float *)(r1 + (0)) = s5; /* 0x31172: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s6; /* 0x31176: vstr s6, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x3117a: vstr s7, [r1, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 76); /* 0x3117e: ldr r1, [pc, #0x1ec] */
    *(float *)(r1 + (0)) = s8; /* 0x31180: vstr s8, [r1] */
    *(float *)(r1 + (4)) = s9; /* 0x31184: vstr s9, [r1, #4] */
    *(float *)(r0 + (0)) = s10; /* 0x31188: vstr s10, [r0] */
    *(float *)(r0 + (4)) = s11; /* 0x3118c: vstr s11, [r0, #4] */
    *(float *)(r0 + (8)) = s12; /* 0x31190: vstr s12, [r0, #8] */
    r0 = r1 + (0x8); /* 0x31194: add.w r0, r1, #0x8 */
    *(float *)(r0 + (0)) = s13; /* 0x31198: vstr s13, [r0] */
    *(float *)(r0 + (4)) = s14; /* 0x3119c: vstr s14, [r0, #4] */
    s1 = 0x1.ffb5bc0000000p-1f; /* 0x311a0: vldr s1, [pc, #460] */
    s0 = -0x1.ffb5bc0000000p-1f; /* 0x311a4: vldr s0, [pc, #460] */
    s2 = -0x1.ff6b7c0000000p-1f; /* 0x311a8: vldr s2, [pc, #460] */
    s1 = (s16 * s1); /* 0x311ac: vmul.f32 s1, s16, s1 */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x311b0: adds r0, #0x8 */
    s0 = (s16 * s0); /* 0x311b2: vmul.f32 s0, s16, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x311b6: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x311ba: vstr s0, [r0, #4] */
    flags_sub(r0, 0x5c, &n, &z, &c, &v); r0 = r0 - (0x5c); /* 0x311be: subs r0, #0x5c */
    *(float *)(r0 + (0)) = s2; /* 0x311c0: vstr s2, [r0] */
    s17 = 0x1.b5af940000000p-3f; /* 0x311c4: vldr s17, [pc, #436] */
    s0 = s17; /* 0x311c8: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, false); /* 0x311cc: bl 0x30c64 */
    s1 = 0x1.69fbe80000000p+0f; /* 0x311d0: vldr s1, [pc, #428] */
    s16 = (s0 / s1); /* 0x311d4: vdiv.f32 s16, s0, s1 */
    s0 = s17; /* 0x311d8: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x311dc: bl 0x302c8 */
    s2 = 1.000000e+00f; /* 0x311e0: vmov.f32 s2, #1.000000e+00 */
    s1 = 5.000000e-01f; /* 0x311e4: vmov.f32 s1, #5.000000e-01 */
    s0 = (s2 - s0); /* 0x311e8: vsub.f32 s0, s2, s0 */
    r5 = (uintptr_t)((uint8_t *)state + 256); /* 0x311ec: ldr r5, [pc, #0x194] */
    s0 = (s0 * s1); /* 0x311ee: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (0)) = s0; /* 0x311f2: vstr s0, [r5] */
    s0 = s17; /* 0x311f6: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x311fa: bl 0x302c8 */
    s1 = 1.000000e+00f; /* 0x311fe: vmov.f32 s1, #1.000000e+00 */
    r4 = r5 + (0xc); /* 0x31202: add.w r4, r5, #0xc */
    s0 = (s1 - s0); /* 0x31206: vsub.f32 s0, s1, s0 */
    s1 = 1.000000e+00f; /* 0x3120a: vmov.f32 s1, #1.000000e+00 */
    *(float *)(r5 + (4)) = s0; /* 0x3120e: vstr s0, [r5, #4] */
    s0 = *(float *)(r5 + (0)); /* 0x31212: vldr s0, [r5] */
    s1 = (s16 + s1); /* 0x31216: vadd.f32 s1, s16, s1 */
    *(float *)(r5 + (8)) = s0; /* 0x3121a: vstr s0, [r5, #8] */
    s0 = s17; /* 0x3121e: vmov.f32 s0, s17 */
    *(float *)(r4 + (0)) = s1; /* 0x31222: vstr s1, [r4] */
    s0 = stock_lfo(s0, true); /* 0x31226: bl 0x302c8 */
    s2 = -2.000000e+00f; /* 0x3122a: vmov.f32 s2, #-2.000000e+00 */
    s1 = 1.000000e+00f; /* 0x3122e: vmov.f32 s1, #1.000000e+00 */
    s0 = (s0 * s2); /* 0x31232: vmul.f32 s0, s0, s2 */
    s1 = (s1 - s16); /* 0x31236: vsub.f32 s1, s1, s16 */
    *(float *)(r4 + (4)) = s0; /* 0x3123a: vstr s0, [r4, #4] */
    *(float *)(r4 + (8)) = s1; /* 0x3123e: vstr s1, [r4, #8] */
    update_tone(); /* 0x31242: bl 0x31dec */
    update_presence(); /* 0x31246: bl 0x32038 */
    s0 = 0x1.2d76020000000p+0f; /* 0x3124a: vldr s0, [pc, #316] */
    s1 = 0x1.689f540000000p-1f; /* 0x3124e: vldr s1, [pc, #316] */
    r0 = r4 + (0x94); /* 0x31252: add.w r0, r4, #0x94 */
    s2 = -0x1.2d76020000000p+0f; /* 0x31256: vldr s2, [pc, #312] */
    s3 = 0x1.e4c6240000000p-2f; /* 0x3125a: vldr s3, [pc, #312] */
    s4 = -0x1.568e680000000p+0f; /* 0x3125e: vldr s4, [pc, #312] */
    s5 = 0x1.6a48020000000p-2f; /* 0x31262: vldr s5, [pc, #312] */
    s6 = 0x1.22f5220000000p+0f; /* 0x31266: vldr s6, [pc, #312] */
    r2 = r0 + (0x24); /* 0x3126a: add.w r2, r0, #0x24 */
    s7 = -0x1.2d76020000000p+0f; /* 0x3126e: vldr s7, [pc, #288] */
    s8 = 0x1.3ffc700000000p-4f; /* 0x31272: vldr s8, [pc, #304] */
    s9 = -0x1.09d2760000000p+0f; /* 0x31276: vldr s9, [pc, #304] */
    r12 = (uintptr_t)((uint8_t *)state + 124); /* 0x3127a: ldr.w r12, [pc, #0x130] */
    s10 = 0x1.45cf4c0000000p-5f; /* 0x3127e: vldr s10, [pc, #304] */
    r1 = r0 + (0x48); /* 0x31282: add.w r1, r0, #0x48 */
    s11 = 0x1.f886240000000p-6f; /* 0x31286: vldr s11, [pc, #300] */
    s12 = 0x1.346c400000000p-2f; /* 0x3128a: vldr s12, [pc, #300] */
    s13 = 0x1.7e18620000000p-1f; /* 0x3128e: vldr s13, [pc, #300] */
    r4 = r12 + (0x8); /* 0x31292: add.w r4, r12, #0x8 */
    s14 = 0x1.d566a60000000p-2f; /* 0x31296: vldr s14, [pc, #296] */
    r3 = r0 + (0x6c); /* 0x3129a: add.w r3, r0, #0x6c */
    s15 = 0x1.335f660000000p-1f; /* 0x3129e: vldr s15, [pc, #292] */
    s16 = 0x1.5417e40000000p-4f; /* 0x312a2: vldr s16, [pc, #292] */
    s17 = -0x1.1e50760000000p-2f; /* 0x312a6: vldr s17, [pc, #292] */
    *(float *)(r0 + (0)) = s1; /* 0x312aa: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s2; /* 0x312ae: vstr s2, [r0, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x312b2: vstr s3, [r0, #8] */
    r0 = r4 - (0x10); /* 0x312b6: sub.w r0, r4, #0x10 */
    r5 = r4 + (0x8); /* 0x312ba: add.w r5, r4, #0x8 */
    *(float *)(r0 + (0)) = s4; /* 0x312be: vstr s4, [r0] */
    *(float *)(r0 + (4)) = s5; /* 0x312c2: vstr s5, [r0, #4] */
    *(float *)(r2 + (0)) = s6; /* 0x312c6: vstr s6, [r2] */
    *(float *)(r2 + (4)) = s7; /* 0x312ca: vstr s7, [r2, #4] */
    *(float *)(r2 + (8)) = s8; /* 0x312ce: vstr s8, [r2, #8] */
    *(float *)(r12 + (0)) = s9; /* 0x312d2: vstr s9, [r12] */
    *(float *)(r12 + (4)) = s10; /* 0x312d6: vstr s10, [r12, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x312da: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s11; /* 0x312de: vstr s11, [r1, #4] */
    *(float *)(r1 + (8)) = s12; /* 0x312e2: vstr s12, [r1, #8] */
    *(float *)(r4 + (0)) = s13; /* 0x312e6: vstr s13, [r4] */
    *(float *)(r4 + (4)) = s14; /* 0x312ea: vstr s14, [r4, #4] */
    *(float *)(r3 + (0)) = s0; /* 0x312ee: vstr s0, [r3] */
    *(float *)(r3 + (4)) = s15; /* 0x312f2: vstr s15, [r3, #4] */
    s18 = 0x1.4ede8a0000000p-7f; /* 0x312f6: vldr s18, [pc, #216] */
    *(float *)(r3 + (8)) = s16; /* 0x312fa: vstr s16, [r3, #8] */
    *(float *)(r5 + (0)) = s17; /* 0x312fe: vstr s17, [r5] */
    *(float *)(r5 + (4)) = s18; /* 0x31302: vstr s18, [r5, #4] */
    ; /* 0x31306: vpop {d8, d9} */
    return; /* 0x3130a: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    float scratch[23];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x313d4: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x313d8: subs r7, r1, #0x0 */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x313da: ldr r1, [pc, #0x3fc] */
    ; /* 0x313dc: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 0)); /* 0x313e2: ldrh r3, [r2] */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x313e4: ldr r5, [pc, #0x3f4] */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x313e6: ldr r0, [pc, #0x3f8] */
    s16 = 0x0.0p+0f; /* 0x313e8: vldr s16, [pc, #1016] */
    r3 = r1 + (((uint32_t)r3 << 2)); /* 0x313ec: add.w r3, r1, r3, lsl #2 */
    r8 = (uintptr_t)on;
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x313f4: ldr.w r12, [pc, #0x3f0] */
    r4 = 0x0; /* 0x313f8: mov.w r4, #0x0 */
    s0 = *(float *)(r3 + (0)); /* 0x313fc: vldr s0, [r3] */
    *(float *)(r5 + (20)) = s0; /* 0x31400: vstr s0, [r5, #20] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 2)); /* 0x31404: ldrh r3, [r2, #0x2] */
    r3 = r12 + (((uint32_t)r3 << 2)); /* 0x31406: add.w r3, r12, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x3140a: vldr s0, [r3] */
    *(float *)(r5 + (52)) = s0; /* 0x3140e: vstr s0, [r5, #52] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 4)); /* 0x31412: ldrh r3, [r2, #0x4] */
    s1 = *(float *)(r0 + (0)); /* 0x31414: vldr s1, [r0] */
    s0 = from_bits(r3); /* 0x31418: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x3141c: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31420: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (60)) = s0; /* 0x31424: vstr s0, [r5, #60] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 6)); /* 0x31428: ldrh r3, [r2, #0x6] */
    r1 = r1 + (((uint32_t)r3 << 2)); /* 0x3142a: add.w r1, r1, r3, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x3142e: vldr s0, [r1] */
    *(float *)(r5 + (28)) = s0; /* 0x31432: vstr s0, [r5, #28] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 8)); /* 0x31436: ldrh r1, [r2, #0x8] */
    s0 = from_bits(r1); /* 0x31438: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x3143c: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31440: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (36)) = s0; /* 0x31444: vstr s0, [r5, #36] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 10)); /* 0x31448: ldrh r1, [r2, #0xa] */
    s0 = from_bits(r1); /* 0x3144a: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x3144e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31452: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (44)) = s0; /* 0x31456: vstr s0, [r5, #44] */
    ; /* 0x3145a: itttt le */
    ; /* 0x3145e: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x31464: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s19 = 0x1.a36e2e0000000p-14f; /* 0x31468: vldr s19, [pc, #896] */
    s24 = 0x1.ffb5bc0000000p-1f; /* 0x3146c: vldr s24, [pc, #896] */
    s25 = -0x1.ffb5bc0000000p-1f; /* 0x31470: vldr s25, [pc, #896] */
    s26 = -0x1.ff6b7c0000000p-1f; /* 0x31474: vldr s26, [pc, #896] */
    s27 = 0x1.6b33340000000p+4f; /* 0x31478: vldr s27, [pc, #896] */
    s21 = 0x1.54a1060000000p+1f; /* 0x3147c: vldr s21, [pc, #896] */
    s28 = 0x1.3333340000000p-2f; /* 0x31480: vldr s28, [pc, #896] */
    s23 = -2.000000e+00f; /* 0x31484: vmov.f32 s23, #-2.000000e+00 */
    s20 = 0x1.4000000000000p+5f; /* 0x31488: vldr s20, [pc, #892] */
L3148c: s1 = *(float *)(r5 + (64)); /* 0x3148c: vldr s1, [r5, #64] */
    s2 = *(float *)(r5 + (60)); /* 0x31490: vldr s2, [r5, #60] */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x31494: vcmp.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31498: vmrs APSR_nzcv, fpscr */
    if (z) { goto L314c6; } /* 0x3149c: beq 0x314c6 */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x3149e: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314a2: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314b8; } /* 0x314a6: ble 0x314b8 */
    s0 = (s1 + s19); /* 0x314a8: vadd.f32 s0, s1, s19 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x314ac: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314b0: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314ca; } /* 0x314b4: ble 0x314ca */
    goto L314c6; /* 0x314b6: b 0x314c6 */
L314b8: s0 = (s1 - s19); /* 0x314b8: vsub.f32 s0, s1, s19 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x314bc: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314c0: vmrs APSR_nzcv, fpscr */
    if (c) { goto L314ca; } /* 0x314c4: bhs 0x314ca */
L314c6: s0 = s2; /* 0x314c6: vmov.f32 s0, s2 */
L314ca: *(float *)(r5 + (64)) = s0; /* 0x314ca: vstr s0, [r5, #64] */
    s0 = *(float *)(r5 + (48)); /* 0x314ce: vldr s0, [r5, #48] */
    s2 = *(float *)(r5 + (44)); /* 0x314d2: vldr s2, [r5, #44] */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x314d6: vcmp.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314da: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31508; } /* 0x314de: beq 0x31508 */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x314e0: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314e4: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314fa; } /* 0x314e8: ble 0x314fa */
    s0 = (s0 + s19); /* 0x314ea: vadd.f32 s0, s0, s19 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x314ee: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314f2: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3150c; } /* 0x314f6: ble 0x3150c */
    goto L31508; /* 0x314f8: b 0x31508 */
L314fa: s0 = (s0 - s19); /* 0x314fa: vsub.f32 s0, s0, s19 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x314fe: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31502: vmrs APSR_nzcv, fpscr */
    if (c) { goto L3150c; } /* 0x31506: bhs 0x3150c */
L31508: s0 = s2; /* 0x31508: vmov.f32 s0, s2 */
L3150c: *(float *)(r5 + (48)) = s0; /* 0x3150c: vstr s0, [r5, #48] */
    r0 = *(uint8_t *)(r8 + (0)); /* 0x31510: ldrb.w r0, [r8] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x31514: cmp r0, #0x0 */
    if (z) { goto L31dcc; } /* 0x31516: beq.w 0x31dcc */
    r0 = (uintptr_t)data;
    s3 = *(float *)(r5 + (24)); /* 0x3151c: vldr s3, [r5, #24] */
    s1 = *(float *)(r5 + (20)); /* 0x31520: vldr s1, [r5, #20] */
    r6 = r0 + (((uint32_t)r4 << 2)); /* 0x31524: add.w r6, r0, r4, lsl #2 */
    s17 = *(float *)(r6 + (0)); /* 0x31528: vldr s17, [r6] */
    fn = (s3 < s1); fz = (s3 == s1); fv = (s3 != s3 || s1 != s1); fc = !fn; /* 0x3152c: vcmp.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31530: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31552; } /* 0x31534: beq 0x31552 */
    r0 = (uintptr_t)((uint8_t *)state + 92); /* 0x31536: ldr r0, [pc, #0x2d4] */
    *(float *)(r5 + (24)) = s1; /* 0x31538: vstr s1, [r5, #24] */
    s3 = (s1 * s24); /* 0x3153c: vmul.f32 s3, s1, s24 */
    s1 = (s1 * s25); /* 0x31540: vmul.f32 s1, s1, s25 */
    *(float *)(r0 + (0)) = s3; /* 0x31544: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x31548: vstr s1, [r0, #4] */
    flags_sub(r0, 0x5c, &n, &z, &c, &v); r0 = r0 - (0x5c); /* 0x3154c: subs r0, #0x5c */
    *(float *)(r0 + (0)) = s26; /* 0x3154e: vstr s26, [r0] */
L31552: fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x31552: vcmp.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31556: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L31580; } /* 0x3155a: bne 0x31580 */
    s1 = *(float *)(r5 + (32)); /* 0x3155c: vldr s1, [r5, #32] */
    s0 = *(float *)(r5 + (28)); /* 0x31560: vldr s0, [r5, #28] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x31564: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31568: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L31580; } /* 0x3156c: bne 0x31580 */
    s1 = *(float *)(r5 + (40)); /* 0x3156e: vldr s1, [r5, #40] */
    s0 = *(float *)(r5 + (36)); /* 0x31572: vldr s0, [r5, #36] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x31576: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3157a: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31594; } /* 0x3157e: beq 0x31594 */
L31580: s0 = *(float *)(r5 + (28)); /* 0x31580: vldr s0, [r5, #28] */
    *(float *)(r5 + (32)) = s0; /* 0x31584: vstr s0, [r5, #32] */
    s0 = *(float *)(r5 + (36)); /* 0x31588: vldr s0, [r5, #36] */
    *(float *)(r5 + (40)) = s0; /* 0x3158c: vstr s0, [r5, #40] */
    update_tone(); /* 0x31590: bl 0x31dec */
L31594: s1 = *(float *)(r5 + (56)); /* 0x31594: vldr s1, [r5, #56] */
    s0 = *(float *)(r5 + (52)); /* 0x31598: vldr s0, [r5, #52] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x3159c: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315a0: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31622; } /* 0x315a4: beq 0x31622 */
    *(float *)(r5 + (56)) = s0; /* 0x315a6: vstr s0, [r5, #56] */
    s0 = (s0 * s27); /* 0x315aa: vmul.f32 s0, s0, s27 */
    s1 = (s0 / s20); /* 0x315ae: vdiv.f32 s1, s0, s20 */
    s0 = 1.000000e+01f; /* 0x315b2: vmov.f32 s0, #1.000000e+01 */
    s0 = presence_power(s1); /* 0x315b6: bl 0x30600 */
    s29 = s0; /* 0x315ba: vmov.f32 s29, s0 */
    s0 = s21; /* 0x315be: vmov.f32 s0, s21 */
    s0 = stock_lfo(s0, false); /* 0x315c2: bl 0x30c64 */
    s22 = (s0 / s28); /* 0x315c6: vdiv.f32 s22, s0, s28 */
    s18 = 1.000000e+00f; /* 0x315ca: vmov.f32 s18, #1.000000e+00 */
    r9 = (uintptr_t)((uint8_t *)state + 368); /* 0x315ce: ldr.w r9, [pc, #0x240] */
    s0 = s18; /* 0x315d2: vmov.f32 s0, s18 */
    s0 = s0 + (s22 * s29); /* 0x315d6: vmla.f32 s0, s22, s29 */
    *(float *)(r9 + (0)) = s0; /* 0x315da: vstr s0, [r9] */
    s0 = s21; /* 0x315de: vmov.f32 s0, s21 */
    s0 = stock_lfo(s0, true); /* 0x315e2: bl 0x302c8 */
    s30 = (s22 / s29); /* 0x315e6: vdiv.f32 s30, s22, s29 */
    s1 = s18; /* 0x315ea: vmov.f32 s1, s18 */
    s0 = (s0 * s23); /* 0x315ee: vmul.f32 s0, s0, s23 */
    s1 = s1 - (s22 * s29); /* 0x315f2: vmls.f32 s1, s22, s29 */
    r10 = r9 + (0xc); /* 0x315f6: add.w r10, r9, #0xc */
    *(float *)(r9 + (4)) = s0; /* 0x315fa: vstr s0, [r9, #4] */
    s0 = s21; /* 0x315fe: vmov.f32 s0, s21 */
    *(float *)(r9 + (8)) = s1; /* 0x31602: vstr s1, [r9, #8] */
    s2 = (s30 + s18); /* 0x31606: vadd.f32 s2, s30, s18 */
    *(float *)(r10 + (0)) = s2; /* 0x3160a: vstr s2, [r10] */
    s0 = stock_lfo(s0, true); /* 0x3160e: bl 0x302c8 */
    s0 = (s0 * s23); /* 0x31612: vmul.f32 s0, s0, s23 */
    s1 = (s18 - s30); /* 0x31616: vsub.f32 s1, s18, s30 */
    *(float *)(r10 + (4)) = s0; /* 0x3161a: vstr s0, [r10, #4] */
    *(float *)(r10 + (8)) = s1; /* 0x3161e: vstr s1, [r10, #8] */
L31622: r0 = (uintptr_t)((uint8_t *)state + 160); /* 0x31622: ldr r0, [pc, #0x1f0] */
    *(float *)(r0 + (0)) = s17; /* 0x31624: vstr s17, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31628: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x3162a: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x3162e: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31632: adds r0, #0xc */
    s0 = (s17 * s0); /* 0x31634: vmul.f32 s0, s17, s0 */
    s1 = *(float *)(r0 + (4)); /* 0x31638: vldr s1, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x3163c: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31640: subs r0, #0xc */
    s0 = s0 + (s1 * s2); /* 0x31642: vmla.f32 s0, s1, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x31646: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x3164a: ldr r0, [pc, #0x1cc] */
    s3 = *(float *)(r0 + (0)); /* 0x3164c: vldr s3, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 172); /* 0x31650: ldr r0, [pc, #0x1c8] */
    s0 = s0 + (s4 * s5); /* 0x31652: vmla.f32 s0, s4, s5 */
    s2 = *(float *)(r0 + (4)); /* 0x31656: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x3165a: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x3165e: ldr r0, [pc, #0x1b8] */
    s0 = s0 - (s2 * s3); /* 0x31660: vmls.f32 s0, s2, s3 */
    s5 = *(float *)(r0 + (4)); /* 0x31664: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 172); /* 0x31668: ldr r0, [pc, #0x1b0] */
    s0 = s0 - (s4 * s5); /* 0x3166a: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x3166e: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31672: subs r0, #0xc */
    *(float *)(r0 + (8)) = s1; /* 0x31674: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s17; /* 0x31678: vstr s17, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x3167c: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x3167e: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31682: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31686: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x31688: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3168c: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x3168e: vldr s1, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x31692: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31696: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x31698: vmul.f32 s1, s0, s1 */
    s2 = *(float *)(r0 + (4)); /* 0x3169c: vldr s2, [r0, #4] */
    s6 = *(float *)(r0 + (8)); /* 0x316a0: vldr s6, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x316a4: subs r0, #0xc */
    s1 = s1 + (s2 * s3); /* 0x316a6: vmla.f32 s1, s2, s3 */
    s4 = *(float *)(r0 + (8)); /* 0x316aa: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x316ae: ldr r0, [pc, #0x170] */
    s5 = *(float *)(r0 + (0)); /* 0x316b0: vldr s5, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 208); /* 0x316b4: ldr r0, [pc, #0x16c] */
    s1 = s1 + (s6 * s4); /* 0x316b6: vmla.f32 s1, s6, s4 */
    s3 = *(float *)(r0 + (4)); /* 0x316ba: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x316be: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x316c2: ldr r0, [pc, #0x15c] */
    s1 = s1 - (s3 * s5); /* 0x316c4: vmls.f32 s1, s3, s5 */
    s6 = *(float *)(r0 + (4)); /* 0x316c8: vldr s6, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 220); /* 0x316cc: ldr r0, [pc, #0x158] */
    r1 = r0 - (0xc); /* 0x316ce: sub.w r1, r0, #0xc */
    r2 = r0 + (0x18); /* 0x316d2: add.w r2, r0, #0x18 */
    s1 = s1 - (s4 * s6); /* 0x316d6: vmls.f32 s1, s4, s6 */
    *(float *)(r1 + (0)) = s1; /* 0x316da: vstr s1, [r1] */
    r1 = r0 - (0x18); /* 0x316de: sub.w r1, r0, #0x18 */
    *(float *)(r1 + (8)) = s2; /* 0x316e2: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x316e6: vstr s0, [r1, #4] */
    r1 = r0 - (0xc); /* 0x316ea: sub.w r1, r0, #0xc */
    *(float *)(r1 + (8)) = s3; /* 0x316ee: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x316f2: vstr s1, [r1, #4] */
    r1 = r0 + (0xc); /* 0x316f6: add.w r1, r0, #0xc */
    *(float *)(r1 + (0)) = s1; /* 0x316fa: vstr s1, [r1] */
    s0 = *(float *)(r0 + (0)); /* 0x316fe: vldr s0, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x31702: vldr s3, [r0, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x31706: vldr s2, [r1, #4] */
    s0 = (s1 * s0); /* 0x3170a: vmul.f32 s0, s1, s0 */
    r1 = (uintptr_t)((uint8_t *)state + 84); /* 0x3170e: ldr r1, [pc, #0x11c] */
    s6 = *(float *)(r0 + (8)); /* 0x31710: vldr s6, [r0, #8] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31714: adds r0, #0xc */
    s0 = s0 + (s2 * s3); /* 0x31716: vmla.f32 s0, s2, s3 */
    s5 = *(float *)(r0 + (8)); /* 0x3171a: vldr s5, [r0, #8] */
    s4 = *(float *)(r1 + (0)); /* 0x3171e: vldr s4, [r1] */
    s3 = *(float *)(r2 + (4)); /* 0x31722: vldr s3, [r2, #4] */
    r3 = r2 - (0xc); /* 0x31726: sub.w r3, r2, #0xc */
    s0 = s0 + (s5 * s6); /* 0x3172a: vmla.f32 s0, s5, s6 */
    s6 = *(float *)(r1 + (4)); /* 0x3172e: vldr s6, [r1, #4] */
    s5 = *(float *)(r2 + (8)); /* 0x31732: vldr s5, [r2, #8] */
    flags_add(r1, 0x10, &n, &z, &c, &v); r1 = r1 + (0x10); /* 0x31736: adds r1, #0x10 */
    r0 = r1 - (0x8); /* 0x31738: sub.w r0, r1, #0x8 */
    s0 = s0 - (s3 * s4); /* 0x3173c: vmls.f32 s0, s3, s4 */
    s0 = s0 - (s5 * s6); /* 0x31740: vmls.f32 s0, s5, s6 */
    *(float *)(r2 + (0)) = s0; /* 0x31744: vstr s0, [r2] */
    *(float *)(r3 + (8)) = s2; /* 0x31748: vstr s2, [r3, #8] */
    *(float *)(r3 + (4)) = s1; /* 0x3174c: vstr s1, [r3, #4] */
    *(float *)(r2 + (8)) = s3; /* 0x31750: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x31754: vstr s0, [r2, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x31758: vstr s0, [r1] */
    s3 = *(float *)(r0 + (0)); /* 0x3175c: vldr s3, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31760: vldr s2, [r0, #4] */
    s1 = *(float *)(r1 + (4)); /* 0x31764: vldr s1, [r1, #4] */
    s3 = (s0 * s3); /* 0x31768: vmul.f32 s3, s0, s3 */
    r3 = r0 + (0x10); /* 0x3176c: add.w r3, r0, #0x10 */
    flags_sub(r0, 0x5c, &n, &z, &c, &v); r0 = r0 - (0x5c); /* 0x31770: subs r0, #0x5c */
    s4 = *(float *)(r3 + (4)); /* 0x31772: vldr s4, [r3, #4] */
    s3 = s3 + (s1 * s2); /* 0x31776: vmla.f32 s3, s1, s2 */
    s5 = *(float *)(r0 + (0)); /* 0x3177a: vldr s5, [r0] */
    r0 = r2 + (0x24); /* 0x3177e: add.w r0, r2, #0x24 */
    r2 = r0 - (0x18); /* 0x31782: sub.w r2, r0, #0x18 */
    s3 = s3 - (s4 * s5); /* 0x31786: vmls.f32 s3, s4, s5 */
    *(float *)(r3 + (0)) = s3; /* 0x3178a: vstr s3, [r3] */
    *(float *)(r1 + (4)) = s0; /* 0x3178e: vstr s0, [r1, #4] */
    *(float *)(r3 + (4)) = s3; /* 0x31792: vstr s3, [r3, #4] */
    *(float *)(r0 + (0)) = s3; /* 0x31796: vstr s3, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x3179a: vldr s0, [r2] */
    s1 = *(float *)(r2 + (4)); /* 0x3179e: vldr s1, [r2, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x317a2: vldr s2, [r0, #4] */
    s0 = (s3 * s0); /* 0x317a6: vmul.f32 s0, s3, s0 */
    s6 = *(float *)(r2 + (8)); /* 0x317aa: vldr s6, [r2, #8] */
    s5 = *(float *)(r0 + (8)); /* 0x317ae: vldr s5, [r0, #8] */
    r1 = r0 + (0xc); /* 0x317b2: add.w r1, r0, #0xc */
    s0 = s0 + (s2 * s1); /* 0x317b6: vmla.f32 s0, s2, s1 */
    r3 = r0 - (0xc); /* 0x317ba: sub.w r3, r0, #0xc */
    s1 = *(float *)(r1 + (4)); /* 0x317be: vldr s1, [r1, #4] */
    s4 = *(float *)(r3 + (4)); /* 0x317c2: vldr s4, [r3, #4] */
    s7 = *(float *)(r3 + (8)); /* 0x317c6: vldr s7, [r3, #8] */
    s0 = s0 + (s5 * s6); /* 0x317ca: vmla.f32 s0, s5, s6 */
    s6 = *(float *)(r1 + (8)); /* 0x317ce: vldr s6, [r1, #8] */
    s0 = s0 - (s1 * s4); /* 0x317d2: vmls.f32 s0, s1, s4 */
    goto L31830; /* 0x317d6: b 0x31830 */
L31830: s0 = s0 - (s6 * s7); /* 0x31830: vmls.f32 s0, s6, s7 */
    s5 = *(float *)(r3 + (0)); /* 0x31834: vldr s5, [r3] */
    s6 = 0x1.0a3d700000000p-3f; /* 0x31838: vldr s6, [pc, #1016] */
    s18 = 3.000000e+00f; /* 0x3183c: vmov.f32 s18, #3.000000e+00 */
    s22 = 2.000000e+00f; /* 0x31840: vmov.f32 s22, #2.000000e+00 */
    s4 = (s0 / s5); /* 0x31844: vdiv.f32 s4, s0, s5 */
    *(float *)(r1 + (0)) = s4; /* 0x31848: vstr s4, [r1] */
    *(float *)(r0 + (8)) = s2; /* 0x3184c: vstr s2, [r0, #8] */
    s0 = (s4 * s6); /* 0x31850: vmul.f32 s0, s4, s6 */
    *(float *)(r0 + (4)) = s3; /* 0x31854: vstr s3, [r0, #4] */
    *(float *)(r1 + (8)) = s1; /* 0x31858: vstr s1, [r1, #8] */
    *(float *)(r1 + (4)) = s4; /* 0x3185c: vstr s4, [r1, #4] */
    *(float *)(r5 + (4)) = s0; /* 0x31860: vstr s0, [r5, #4] */
    s1 = *(float *)(r5 + (8)); /* 0x31864: vldr s1, [r5, #8] */
    s2 = (s0 - s1); /* 0x31868: vsub.f32 s2, s0, s1 */
    s3 = s1; /* 0x3186c: vmov.f32 s3, s1 */
    s0 = (s2 / s18); /* 0x31870: vdiv.f32 s0, s2, s18 */
    s2 = s1; /* 0x31874: vmov.f32 s2, s1 */
    s2 = s2 + (s0 * s22); /* 0x31878: vmla.f32 s2, s0, s22 */
    s3 = s3 + (s0 * s18); /* 0x3187c: vmla.f32 s3, s0, s18 */
    s30 = 0x1.99999a0000000p-3f; /* 0x31880: vldr s30, [pc, #948] */
    s0 = (s1 + s0); /* 0x31884: vadd.f32 s0, s1, s0 */
    r10 = sp + (0x38); /* 0x31888: add.w r10, sp, #0x38 */
    r9 = sp + (0x28); /* 0x3188c: add.w r9, sp, #0x28 */
    s29 = -0x1.4000000000000p+5f; /* 0x31890: vldr s29, [pc, #936] */
    *(float *)(sp + (56)) = s1; /* 0x31894: vstr s1, [sp, #56] */
    *(float *)(sp + (60)) = s0; /* 0x31898: vstr s0, [sp, #60] */
    *(float *)(sp + (64)) = s2; /* 0x3189c: vstr s2, [sp, #64] */
    s17 = 1.000000e+00f; /* 0x318a0: vmov.f32 s17, #1.000000e+00 */
    *(float *)(sp + (68)) = s3; /* 0x318a4: vstr s3, [sp, #68] */
    r11 = 0x4; /* 0x318a8: mov.w r11, #0x4 */
L318ac: s0 = *(float *)(r10 + (0)); /* 0x318ac: vldr s0, [r10] */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x318b0: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x318b4: vmrs APSR_nzcv, fpscr */
    ; /* 0x318b8: ite lo */
    if (!c) { s1 = -(s0); } /* 0x318ba: vneglo.f32 s1, s0 */
    if (c) { s1 = s0; } /* 0x318be: vmovhs.f32 s1, s0 */
    s2 = s20; /* 0x318c2: vmov.f32 s2, s20 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x318c6: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x318ca: vmrs APSR_nzcv, fpscr */
    ; /* 0x318ce: it ge */
    if (n == v) { s0 = s20; } /* 0x318d0: vmovge.f32 s0, s20 */
    if (n == v) { goto L31916; } /* 0x318d4: bge 0x31916 */
    fn = (s0 < s29); fz = (s0 == s29); fv = (s0 != s0 || s29 != s29); fc = !fn; /* 0x318d6: vcmpe.f32 s0, s29 */
    n = fn; z = fz; c = fc; v = fv; /* 0x318da: vmrs APSR_nzcv, fpscr */
    ; /* 0x318de: it ls */
    if (!c || z) { s0 = s29; } /* 0x318e0: vmovls.f32 s0, s29 */
    if (!c || z) { goto L31916; } /* 0x318e4: bls 0x31916 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x318e6: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x318ea: vmrs APSR_nzcv, fpscr */
    s0 = s30; /* 0x318ee: vmov.f32 s0, s30 */
    s0 = -(s0 * s1); /* 0x318f2: vnmul.f32 s0, s0, s1 */
    if (z || n != v) { goto L3190a; } /* 0x318f6: ble 0x3190a */
    s0 = marshell_exp(s0); /* 0x318f8: bl 0x30418 */
    s1 = (s17 - s0); /* 0x318fc: vsub.f32 s1, s17, s0 */
    s0 = s20; /* 0x31900: vmov.f32 s0, s20 */
    s0 = (s1 * s0); /* 0x31904: vmul.f32 s0, s1, s0 */
    goto L31916; /* 0x31908: b 0x31916 */
L3190a: s0 = marshell_exp(s0); /* 0x3190a: bl 0x30418 */
    s0 = (s17 - s0); /* 0x3190e: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s29); /* 0x31912: vmul.f32 s0, s0, s29 */
L31916: flags_sub(r11, 0x1, &n, &z, &c, &v); r11 = r11 - (0x1); /* 0x31916: subs.w r11, r11, #0x1 */
    r10 = r10 + (0x4); /* 0x3191a: add.w r10, r10, #0x4 */
    *(float *)r9 = s0; r9 += 4; /* 0x3191e: vstmia r9!, {s0} */
    if (!z) { goto L318ac; } /* 0x31922: bne 0x318ac */
    s29 = fir_push(&fir_input, (const float *)(sp + 40), knob_curve + 513, s16); goto L31984;
L31984: s0 = 0x1.99999a0000000p-4f; /* 0x31984: vldr s0, [pc, #704] */
    r2 = (uintptr_t)((uint8_t *)state + 336); /* 0x31988: ldr r2, [pc, #0x2c0] */
    r12 = 0xbfc00000u; /* 0x3198a: ldr.w r12, [pc, #0x2c4] */
    s2 = (s29 * s0); /* 0x3198e: vmul.f32 s2, s29, s0 */
    s0 = *(float *)(r5 + (4)); /* 0x31992: vldr s0, [r5, #4] */
    r1 = r2 - (0x20); /* 0x31996: sub.w r1, r2, #0x20 */
    *(float *)(r5 + (8)) = s0; /* 0x3199a: vstr s0, [r5, #8] */
    *(float *)(r2 + (0)) = s2; /* 0x3199e: vstr s2, [r2] */
    s1 = *(float *)(r1 + (0)); /* 0x319a2: vldr s1, [r1] */
    s6 = *(float *)(r1 + (4)); /* 0x319a6: vldr s6, [r1, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x319aa: vldr s3, [r2, #4] */
    s1 = (s2 * s1); /* 0x319ae: vmul.f32 s1, s2, s1 */
    s7 = *(float *)(r1 + (8)); /* 0x319b2: vldr s7, [r1, #8] */
    s4 = *(float *)(r2 + (8)); /* 0x319b6: vldr s4, [r2, #8] */
    s9 = *(float *)(r1 + (12)); /* 0x319ba: vldr s9, [r1, #12] */
    s1 = s1 + (s3 * s6); /* 0x319be: vmla.f32 s1, s3, s6 */
    s8 = *(float *)(r2 + (12)); /* 0x319c2: vldr s8, [r2, #12] */
    r0 = r1 + (0x30); /* 0x319c6: add.w r0, r1, #0x30 */
    r3 = r0 - (0x20); /* 0x319ca: sub.w r3, r0, #0x20 */
    s0 = *(float *)(r0 + (4)); /* 0x319ce: vldr s0, [r0, #4] */
    s10 = *(float *)(r3 + (4)); /* 0x319d2: vldr s10, [r3, #4] */
    s1 = s1 + (s4 * s7); /* 0x319d6: vmla.f32 s1, s4, s7 */
    s11 = *(float *)(r3 + (8)); /* 0x319da: vldr s11, [r3, #8] */
    s5 = *(float *)(r0 + (8)); /* 0x319de: vldr s5, [r0, #8] */
    s12 = *(float *)(r0 + (12)); /* 0x319e2: vldr s12, [r0, #12] */
    s13 = *(float *)(r3 + (12)); /* 0x319e6: vldr s13, [r3, #12] */
    s14 = *(float *)(r3 + (0)); /* 0x319ea: vldr s14, [r3] */
    s1 = s1 + (s8 * s9); /* 0x319ee: vmla.f32 s1, s8, s9 */
    r3 = sp + (0x48); /* 0x319f2: add r3, sp, #0x48 */
    s1 = s1 - (s0 * s10); /* 0x319f4: vmls.f32 s1, s0, s10 */
    s1 = s1 - (s5 * s11); /* 0x319f8: vmls.f32 s1, s5, s11 */
    s1 = s1 - (s12 * s13); /* 0x319fc: vmls.f32 s1, s12, s13 */
    s29 = (s1 / s14); /* 0x31a00: vdiv.f32 s29, s1, s14 */
    *(float *)(r0 + (0)) = s29; /* 0x31a04: vstr s29, [r0] */
    *(float *)(r2 + (12)) = s4; /* 0x31a08: vstr s4, [r2, #12] */
    *(float *)(r2 + (8)) = s3; /* 0x31a0c: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s2; /* 0x31a10: vstr s2, [r2, #4] */
    *(float *)(r0 + (12)) = s5; /* 0x31a14: vstr s5, [r0, #12] */
    *(float *)(r0 + (8)) = s0; /* 0x31a18: vstr s0, [r0, #8] */
    *(float *)(r0 + (4)) = s29; /* 0x31a1c: vstr s29, [r0, #4] */
    *(float *)(r5 + (12)) = s29; /* 0x31a20: vstr s29, [r5, #12] */
    s1 = *(float *)(r5 + (16)); /* 0x31a24: vldr s1, [r5, #16] */
    s3 = 1.500000e+00f; /* 0x31a28: vmov.f32 s3, #1.500000e+00 */
    s4 = -1.500000e+00f; /* 0x31a2c: vmov.f32 s4, #-1.500000e+00 */
    s2 = -7.000000e+00f; /* 0x31a30: vmov.f32 s2, #-7.000000e+00 */
    r2 = sp + (0x8); /* 0x31a34: add r2, sp, #0x8 */
    s5 = 0x1.0000000000000p-10f; /* 0x31a36: vldr s5, [pc, #540] */
    s6 = (s29 - s1); /* 0x31a3a: vsub.f32 s6, s29, s1 */
    s7 = s1; /* 0x31a3e: vmov.f32 s7, s1 */
    *(float *)(sp + (72)) = s1; /* 0x31a42: vstr s1, [sp, #72] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x31a46: movs r0, #0x0 */
    s0 = (s6 / s18); /* 0x31a48: vdiv.f32 s0, s6, s18 */
    s6 = s1; /* 0x31a4c: vmov.f32 s6, s1 */
    s6 = s6 + (s0 * s22); /* 0x31a50: vmla.f32 s6, s0, s22 */
    s7 = s7 + (s0 * s18); /* 0x31a54: vmla.f32 s7, s0, s18 */
    s0 = (s1 + s0); /* 0x31a58: vadd.f32 s0, s1, s0 */
    *(float *)(sp + (76)) = s0; /* 0x31a5c: vstr s0, [sp, #76] */
    *(float *)(sp + (80)) = s6; /* 0x31a60: vstr s6, [sp, #80] */
    *(float *)(sp + (84)) = s7; /* 0x31a64: vstr s7, [sp, #84] */
L31a68: r1 = r3 + (((uint32_t)r0 << 2)); /* 0x31a68: add.w r1, r3, r0, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x31a6c: vldr s0, [r1] */
    r1 = to_bits(s0); /* 0x31a70: vmov r1, s0 */
    fn = (s16 < s0); fz = (s16 == s0); fv = (s16 != s16 || s0 != s0); fc = !fn; /* 0x31a74: vcmpe.f32 s16, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31a78: vmrs APSR_nzcv, fpscr */
    s1 = -(s0); /* 0x31a7c: vneg.f32 s1, s0 */
    s1 = (!z && n == v) ? s1 : s0; /* 0x31a80: vselgt.f32 s1, s1, s0 */
    flags_sub(r1, 0x3fc00000, &n, &z, &c, &v); /* 0x31a84: cmp.w r1, #0x3fc00000 */
    ; /* 0x31a88: itt ge */
    if (n == v) { r1 = r2 + (((uint32_t)r0 << 2)); } /* 0x31a8a: addge.w r1, r2, r0, lsl #2 */
    if (n == v) { *(float *)(r1 + (0)) = s3; } /* 0x31a8e: vstrge s3, [r1] */
    if (n == v) { goto L31b32; } /* 0x31a92: bge 0x31b32 */
    r1 = to_bits(s0); /* 0x31a94: vmov r1, s0 */
    flags_sub(r1, r12, &n, &z, &c, &v); /* 0x31a98: cmp r1, r12 */
    ; /* 0x31a9a: itt hs */
    if (c) { r1 = r2 + (((uint32_t)r0 << 2)); } /* 0x31a9c: addhs.w r1, r2, r0, lsl #2 */
    if (c) { *(float *)(r1 + (0)) = s4; } /* 0x31aa0: vstrhs s4, [r1] */
    if (c) { goto L31b32; } /* 0x31aa4: bhs 0x31b32 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x31aa6: vcmpe.f32 s0, #0 */
    r1 = r2 + (((uint32_t)r0 << 2)); /* 0x31aaa: add.w r1, r2, r0, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31aae: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31af2; } /* 0x31ab2: ble 0x31af2 */
    s1 = (s1 * s2); /* 0x31ab4: vmul.f32 s1, s1, s2 */
    s0 = s17; /* 0x31ab8: vmov.f32 s0, s17 */
    s0 = s0 + (s1 * s5); /* 0x31abc: vmla.f32 s0, s1, s5 */
    s0 = (s0 * s0); /* 0x31ac0: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31ac4: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31ac8: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31acc: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31ad0: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31ad4: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31ad8: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31adc: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31ae0: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31ae4: vmul.f32 s0, s0, s0 */
    s0 = (s17 - s0); /* 0x31ae8: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s3); /* 0x31aec: vmul.f32 s0, s0, s3 */
    goto L31b2e; /* 0x31af0: b 0x31b2e */
L31af2: s0 = (s1 * s2); /* 0x31af2: vmul.f32 s0, s1, s2 */
    s1 = s17; /* 0x31af6: vmov.f32 s1, s17 */
    s1 = s1 + (s0 * s5); /* 0x31afa: vmla.f32 s1, s0, s5 */
    s0 = (s1 * s1); /* 0x31afe: vmul.f32 s0, s1, s1 */
    s0 = (s0 * s0); /* 0x31b02: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b06: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b0a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b0e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b12: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b16: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b1a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b1e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b22: vmul.f32 s0, s0, s0 */
    s0 = (s17 - s0); /* 0x31b26: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s4); /* 0x31b2a: vmul.f32 s0, s0, s4 */
L31b2e: *(float *)(r1 + (0)) = s0; /* 0x31b2e: vstr s0, [r1] */
L31b32: flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x31b32: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x31b34: cmp r0, #0x4 */
    if (n != v) { goto L31a68; } /* 0x31b36: blt 0x31a68 */
    s30 = fir_push(&fir_output, (const float *)(sp + 8), knob_curve + 513, s16); goto L31b94;
L31b94: r12 = (uintptr_t)((uint8_t *)state + 392); /* 0x31b94: ldr.w r12, [pc, #0xc4] */
    *(float *)(r5 + (16)) = s29; /* 0x31b98: vstr s29, [r5, #16] */
    r1 = r12 - (0x18); /* 0x31b9c: sub.w r1, r12, #0x18 */
    *(float *)(r12 + (0)) = s30; /* 0x31ba0: vstr s30, [r12] */
    s0 = *(float *)(r1 + (0)); /* 0x31ba4: vldr s0, [r1] */
    s8 = *(float *)(r1 + (4)); /* 0x31ba8: vldr s8, [r1, #4] */
    s2 = *(float *)(r12 + (4)); /* 0x31bac: vldr s2, [r12, #4] */
    s0 = (s30 * s0); /* 0x31bb0: vmul.f32 s0, s30, s0 */
    s9 = *(float *)(r1 + (8)); /* 0x31bb4: vldr s9, [r1, #8] */
    s7 = *(float *)(r12 + (8)); /* 0x31bb8: vldr s7, [r12, #8] */
    r11 = r1 + (0x24); /* 0x31bbc: add.w r11, r1, #0x24 */
    s0 = s0 + (s2 * s8); /* 0x31bc0: vmla.f32 s0, s2, s8 */
    r9 = r1 + (0x30); /* 0x31bc4: add.w r9, r1, #0x30 */
    r0 = r1 + (0x48); /* 0x31bc8: add.w r0, r1, #0x48 */
    r1 = r0 - (0x3c); /* 0x31bcc: sub.w r1, r0, #0x3c */
    s3 = *(float *)(r11 + (4)); /* 0x31bd0: vldr s3, [r11, #4] */
    s6 = *(float *)(r1 + (4)); /* 0x31bd4: vldr s6, [r1, #4] */
    s0 = s0 + (s7 * s9); /* 0x31bd8: vmla.f32 s0, s7, s9 */
    s1 = *(float *)(r11 + (8)); /* 0x31bdc: vldr s1, [r11, #8] */
    s5 = *(float *)(r1 + (8)); /* 0x31be0: vldr s5, [r1, #8] */
    s4 = *(float *)(r1 + (0)); /* 0x31be4: vldr s4, [r1] */
    r2 = r0 + (0x18); /* 0x31be8: add.w r2, r0, #0x18 */
    r10 = r0 + (0xc); /* 0x31bec: add.w r10, r0, #0xc */
    s0 = s0 - (s3 * s6); /* 0x31bf0: vmls.f32 s0, s3, s6 */
    r3 = r0 + (0x24); /* 0x31bf4: add.w r3, r0, #0x24 */
    r1 = r0 + (0x3c); /* 0x31bf8: add.w r1, r0, #0x3c */
    s0 = s0 - (s1 * s5); /* 0x31bfc: vmls.f32 s0, s1, s5 */
    s1 = (s0 / s4); /* 0x31c00: vdiv.f32 s1, s0, s4 */
    *(float *)(r11 + (0)) = s1; /* 0x31c04: vstr s1, [r11] */
    *(float *)(r12 + (8)) = s2; /* 0x31c08: vstr s2, [r12, #8] */
    *(float *)(r12 + (4)) = s30; /* 0x31c0c: vstr s30, [r12, #4] */
    *(float *)(r11 + (8)) = s3; /* 0x31c10: vstr s3, [r11, #8] */
    r12 = r0 - (0xc); /* 0x31c14: sub.w r12, r0, #0xc */
    *(float *)(r11 + (4)) = s1; /* 0x31c18: vstr s1, [r11, #4] */
    *(float *)(r12 + (0)) = s1; /* 0x31c1c: vstr s1, [r12] */
    s0 = *(float *)(r9 + (0)); /* 0x31c20: vldr s0, [r9] */
    r11 = r0 + (0x30); /* 0x31c24: add.w r11, r0, #0x30 */
    r12 = r0 + (0x48); /* 0x31c28: add.w r12, r0, #0x48 */
    s0 = (s1 * s0); /* 0x31c2c: vmul.f32 s0, s1, s0 */
    goto L31c60; /* 0x31c30: b 0x31c60 */
L31c60: s8 = *(float *)(r9 + (4)); /* 0x31c60: vldr s8, [r9, #4] */
    s9 = *(float *)(r9 + (8)); /* 0x31c64: vldr s9, [r9, #8] */
    r9 = r0 - (0xc); /* 0x31c68: sub.w r9, r0, #0xc */
    s3 = *(float *)(r0 + (4)); /* 0x31c6c: vldr s3, [r0, #4] */
    s2 = *(float *)(r9 + (4)); /* 0x31c70: vldr s2, [r9, #4] */
    s7 = *(float *)(r9 + (8)); /* 0x31c74: vldr s7, [r9, #8] */
    r9 = (uintptr_t)((uint8_t *)state + 116); /* 0x31c78: ldr.w r9, [pc, #0x164] */
    lr = r0 - (0xc); /* 0x31c7c: sub.w lr, r0, #0xc */
    s0 = s0 + (s2 * s8); /* 0x31c80: vmla.f32 s0, s2, s8 */
    s4 = *(float *)(r0 + (8)); /* 0x31c84: vldr s4, [r0, #8] */
    s6 = *(float *)(r9 + (0)); /* 0x31c88: vldr s6, [r9] */
    s5 = *(float *)(r9 + (4)); /* 0x31c8c: vldr s5, [r9, #4] */
    r9 = r0 + (0x60); /* 0x31c90: add.w r9, r0, #0x60 */
    s0 = s0 + (s7 * s9); /* 0x31c94: vmla.f32 s0, s7, s9 */
    s0 = s0 - (s3 * s6); /* 0x31c98: vmls.f32 s0, s3, s6 */
    s0 = s0 - (s4 * s5); /* 0x31c9c: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x31ca0: vstr s0, [r0] */
    *(float *)(lr + (8)) = s2; /* 0x31ca4: vstr s2, [lr, #8] */
    *(float *)(lr + (4)) = s1; /* 0x31ca8: vstr s1, [lr, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x31cac: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31cb0: vstr s0, [r0, #4] */
    *(float *)(r2 + (0)) = s0; /* 0x31cb4: vstr s0, [r2] */
    s1 = *(float *)(r10 + (0)); /* 0x31cb8: vldr s1, [r10] */
    s9 = *(float *)(r10 + (4)); /* 0x31cbc: vldr s9, [r10, #4] */
    s2 = *(float *)(r2 + (4)); /* 0x31cc0: vldr s2, [r2, #4] */
    s1 = (s0 * s1); /* 0x31cc4: vmul.f32 s1, s0, s1 */
    s6 = *(float *)(r10 + (8)); /* 0x31cc8: vldr s6, [r10, #8] */
    s8 = *(float *)(r2 + (8)); /* 0x31ccc: vldr s8, [r2, #8] */
    r10 = (uintptr_t)((uint8_t *)state + 124); /* 0x31cd0: ldr.w r10, [pc, #0x110] */
    flags_add(r0, 0x54, &n, &z, &c, &v); r0 = r0 + (0x54); /* 0x31cd4: adds r0, #0x54 */
    s1 = s1 + (s2 * s9); /* 0x31cd6: vmla.f32 s1, s2, s9 */
    s3 = *(float *)(r3 + (4)); /* 0x31cda: vldr s3, [r3, #4] */
    s5 = *(float *)(r10 + (0)); /* 0x31cde: vldr s5, [r10] */
    s4 = *(float *)(r3 + (8)); /* 0x31ce2: vldr s4, [r3, #8] */
    s7 = *(float *)(r10 + (4)); /* 0x31ce6: vldr s7, [r10, #4] */
    r10 = r0 + (0x18); /* 0x31cea: add.w r10, r0, #0x18 */
    s1 = s1 + (s8 * s6); /* 0x31cee: vmla.f32 s1, s8, s6 */
    s1 = s1 - (s3 * s5); /* 0x31cf2: vmls.f32 s1, s3, s5 */
    s1 = s1 - (s4 * s7); /* 0x31cf6: vmls.f32 s1, s4, s7 */
    s4 = 5.000000e-01f; /* 0x31cfa: vmov.f32 s4, #5.000000e-01 */
    *(float *)(r3 + (0)) = s1; /* 0x31cfe: vstr s1, [r3] */
    *(float *)(r2 + (8)) = s2; /* 0x31d02: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x31d06: vstr s0, [r2, #4] */
    *(float *)(r3 + (8)) = s3; /* 0x31d0a: vstr s3, [r3, #8] */
    *(float *)(r3 + (4)) = s1; /* 0x31d0e: vstr s1, [r3, #4] */
    *(float *)(r1 + (0)) = s1; /* 0x31d12: vstr s1, [r1] */
    s0 = *(float *)(r11 + (0)); /* 0x31d16: vldr s0, [r11] */
    s10 = *(float *)(r11 + (4)); /* 0x31d1a: vldr s10, [r11, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x31d1e: vldr s2, [r1, #4] */
    s0 = (s1 * s0); /* 0x31d22: vmul.f32 s0, s1, s0 */
    s9 = *(float *)(r11 + (8)); /* 0x31d26: vldr s9, [r11, #8] */
    s8 = *(float *)(r1 + (8)); /* 0x31d2a: vldr s8, [r1, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 140); /* 0x31d2e: ldr r2, [pc, #0xb8] */
    s0 = s0 + (s2 * s10); /* 0x31d30: vmla.f32 s0, s2, s10 */
    r3 = r2 - (0x8); /* 0x31d34: sub.w r3, r2, #0x8 */
    s3 = *(float *)(r12 + (4)); /* 0x31d38: vldr s3, [r12, #4] */
    s7 = *(float *)(r3 + (0)); /* 0x31d3c: vldr s7, [r3] */
    s5 = *(float *)(r12 + (8)); /* 0x31d40: vldr s5, [r12, #8] */
    s6 = *(float *)(r3 + (4)); /* 0x31d44: vldr s6, [r3, #4] */
    s0 = s0 + (s8 * s9); /* 0x31d48: vmla.f32 s0, s8, s9 */
    s0 = s0 - (s3 * s7); /* 0x31d4c: vmls.f32 s0, s3, s7 */
    s0 = s0 - (s5 * s6); /* 0x31d50: vmls.f32 s0, s5, s6 */
    *(float *)(r12 + (0)) = s0; /* 0x31d54: vstr s0, [r12] */
    *(float *)(r1 + (8)) = s2; /* 0x31d58: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31d5c: vstr s1, [r1, #4] */
    *(float *)(r12 + (8)) = s3; /* 0x31d60: vstr s3, [r12, #8] */
    *(float *)(r12 + (4)) = s0; /* 0x31d64: vstr s0, [r12, #4] */
    *(float *)(r9 + (0)) = s0; /* 0x31d68: vstr s0, [r9] */
    s1 = *(float *)(r0 + (0)); /* 0x31d6c: vldr s1, [r0] */
    s10 = *(float *)(r0 + (4)); /* 0x31d70: vldr s10, [r0, #4] */
    s3 = *(float *)(r9 + (4)); /* 0x31d74: vldr s3, [r9, #4] */
    s5 = *(float *)(r0 + (8)); /* 0x31d78: vldr s5, [r0, #8] */
    s9 = *(float *)(r9 + (8)); /* 0x31d7c: vldr s9, [r9, #8] */
    s8 = *(float *)(r2 + (0)); /* 0x31d80: vldr s8, [r2] */
    s2 = *(float *)(r10 + (4)); /* 0x31d84: vldr s2, [r10, #4] */
    s1 = (s0 * s1); /* 0x31d88: vmul.f32 s1, s0, s1 */
    s7 = *(float *)(r2 + (4)); /* 0x31d8c: vldr s7, [r2, #4] */
    s6 = *(float *)(r10 + (8)); /* 0x31d90: vldr s6, [r10, #8] */
    s1 = s1 + (s3 * s10); /* 0x31d94: vmla.f32 s1, s3, s10 */
    s1 = s1 + (s9 * s5); /* 0x31d98: vmla.f32 s1, s9, s5 */
    s1 = s1 - (s2 * s8); /* 0x31d9c: vmls.f32 s1, s2, s8 */
    s1 = s1 - (s6 * s7); /* 0x31da0: vmls.f32 s1, s6, s7 */
    *(float *)(r10 + (0)) = s1; /* 0x31da4: vstr s1, [r10] */
    *(float *)(r9 + (8)) = s3; /* 0x31da8: vstr s3, [r9, #8] */
    *(float *)(r9 + (4)) = s0; /* 0x31dac: vstr s0, [r9, #4] */
    *(float *)(r10 + (8)) = s2; /* 0x31db0: vstr s2, [r10, #8] */
    *(float *)(r10 + (4)) = s1; /* 0x31db4: vstr s1, [r10, #4] */
    s0 = (s1 * s4); /* 0x31db8: vmul.f32 s0, s1, s4 */
    s1 = *(float *)(r5 + (64)); /* 0x31dbc: vldr s1, [r5, #64] */
    s0 = (s0 * s1); /* 0x31dc0: vmul.f32 s0, s0, s1 */
    *(float *)(r6 + (0)) = s0; /* 0x31dc4: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x31dc8: vstr s0, [r6, #4] */
L31dcc: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x31dcc: adds r4, r4, #0x2 */
    flags_sub(r4, r7, &n, &z, &c, &v); /* 0x31dce: cmp r4, r7 */
    if (n != v) { goto L3148c; } /* 0x31dd0: blt.w 0x3148c */
    ; /* 0x31dd6: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x31ddc: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
