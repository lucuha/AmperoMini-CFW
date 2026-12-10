/* C transcription of Voxy30HWNorm. Stock AMP SHA-256: 73fa453a6ff7bbdd23a2574217416511d60d24fd2d41a51235fa35edc80e6f7f */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[163];

#include "../baseman_math.h"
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

static void update_tone_cut(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    ; /* 0x3268c: push {r4, lr} */
    ; /* 0x3268e: vpush {d8, d9} */
    s2 = 0x1.9000000000000p+5f; /* 0x32692: vldr s2, [pc, #260] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x32696: ldr r0, [pc, #0x108] */
    s0 = 1.500000e+01f; /* 0x32698: vmov.f32 s0, #1.500000e+01 */
    s16 = 0x0.0p+0f; /* 0x3269c: vldr s16, [pc, #252] */
    s1 = *(float *)(r0 + (20)); /* 0x326a0: vldr s1, [r0, #20] */
    s0 = s0 - (s1 * s2); /* 0x326a4: vmls.f32 s0, s1, s2 */
    s2 = 2.000000e+01f; /* 0x326a8: vmov.f32 s2, #2.000000e+01 */
    s1 = (s0 / s2); /* 0x326ac: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x326b0: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x326b4: bl 0x30d4c */
    s17 = s0; /* 0x326b8: vmov.f32 s17, s0 */
    s1 = s16; /* 0x326bc: vmov.f32 s1, s16 */
    s0 = 1.000000e+01f; /* 0x326c0: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x326c4: bl 0x30d4c */
    s19 = 0x1.23ca620000000p-2f; /* 0x326c8: vldr s19, [pc, #216] */
    s16 = s0; /* 0x326cc: vmov.f32 s16, s0 */
    s0 = s19; /* 0x326d0: vmov.f32 s0, s19 */
    s0 = stock_lfo_tan(s0); /* 0x326d4: bl 0x31540 */
    s2 = s0; /* 0x326d8: vmov.f32 s2, s0 */
    s0 = s19; /* 0x326dc: vmov.f32 s0, s19 */
    s18 = s2; /* 0x326e0: vmov.f32 s18, s2 */
    s0 = stock_lfo_tan(s0); /* 0x326e4: bl 0x31540 */
    s1 = 1.000000e+00f; /* 0x326e8: vmov.f32 s1, #1.000000e+00 */
    s2 = 2.000000e+00f; /* 0x326ec: vmov.f32 s2, #2.000000e+00 */
    s3 = (s1 / s16); /* 0x326f0: vdiv.f32 s3, s1, s16 */
    s7 = (s17 + s1); /* 0x326f4: vadd.f32 s7, s17, s1 */
    s5 = (s16 + s1); /* 0x326f8: vadd.f32 s5, s16, s1 */
    r0 = (uintptr_t)((uint8_t *)state + 248); /* 0x326fc: ldr r0, [pc, #0xa8] */
    r1 = (uintptr_t)((uint8_t *)state + 88); /* 0x326fe: ldr r1, [pc, #0xac] */
    s4 = (s1 / s17); /* 0x32700: vdiv.f32 s4, s1, s17 */
    s10 = (s3 + s1); /* 0x32704: vadd.f32 s10, s3, s1 */
    s6 = (s2 / s7); /* 0x32708: vdiv.f32 s6, s2, s7 */
    s3 = (s4 + s1); /* 0x3270c: vadd.f32 s3, s4, s1 */
    s4 = s1; /* 0x32710: vmov.f32 s4, s1 */
    s9 = (s2 / s5); /* 0x32714: vdiv.f32 s9, s2, s5 */
    s5 = s1; /* 0x32718: vmov.f32 s5, s1 */
    s8 = (s2 / s10); /* 0x3271c: vdiv.f32 s8, s2, s10 */
    s10 = (s18 + s6); /* 0x32720: vadd.f32 s10, s18, s6 */
    s6 = (s18 - s6); /* 0x32724: vsub.f32 s6, s18, s6 */
    s5 = s5 + (s0 * s9); /* 0x32728: vmla.f32 s5, s0, s9 */
    s4 = -s4 + (s0 * s9); /* 0x3272c: vnmls.f32 s4, s0, s9 */
    s7 = (s2 / s3); /* 0x32730: vdiv.f32 s7, s2, s3 */
    s3 = s1; /* 0x32734: vmov.f32 s3, s1 */
    s3 = s3 + (s0 * s8); /* 0x32738: vmla.f32 s3, s0, s8 */
    s1 = -s1 + (s0 * s8); /* 0x3273c: vnmls.f32 s1, s0, s8 */
    s0 = (s10 * s5); /* 0x32740: vmul.f32 s0, s10, s5 */
    s9 = (s18 + s7); /* 0x32744: vadd.f32 s9, s18, s7 */
    s2 = (s18 - s7); /* 0x32748: vsub.f32 s2, s18, s7 */
    s7 = (s10 * s4); /* 0x3274c: vmul.f32 s7, s10, s4 */
    s4 = (s6 * s4); /* 0x32750: vmul.f32 s4, s6, s4 */
    s8 = (s9 * s3); /* 0x32754: vmul.f32 s8, s9, s3 */
    s3 = (s2 * s3); /* 0x32758: vmul.f32 s3, s2, s3 */
    s9 = (s9 * s1); /* 0x3275c: vmul.f32 s9, s9, s1 */
    s7 = s7 + (s6 * s5); /* 0x32760: vmla.f32 s7, s6, s5 */
    s8 = s8 + (s2 * s1); /* 0x32764: vmla.f32 s8, s2, s1 */
    s2 = (s3 / s0); /* 0x32768: vdiv.f32 s2, s3, s0 */
    s3 = (s4 / s0); /* 0x3276c: vdiv.f32 s3, s4, s0 */
    s1 = (s9 / s0); /* 0x32770: vdiv.f32 s1, s9, s0 */
    s4 = (s8 / s0); /* 0x32774: vdiv.f32 s4, s8, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x32778: vstr s1, [r0] */
    s5 = (s7 / s0); /* 0x3277c: vdiv.f32 s5, s7, s0 */
    *(float *)(r0 + (4)) = s4; /* 0x32780: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x32784: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s5; /* 0x32788: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x3278c: vstr s3, [r1, #4] */
    ; /* 0x32790: vpop {d8, d9} */
    return; /* 0x32794: pop {r4, pc} */
}

static void initialize_filter(void)
{
    uintptr_t r0 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0;
    ; /* 0x327b0: push {r4, r5, r6, lr} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x327b2: ldr r0, [pc, #0x98] */
    s1 = -1.300000e+01f; /* 0x327b4: vmov.f32 s1, #-1.300000e+01 */
    s2 = 0x1.4000000000000p+5f; /* 0x327b8: vldr s2, [pc, #148] */
    ; /* 0x327bc: vpush {d8, d9, d10} */
    s0 = *(float *)(r0 + (20)); /* 0x327c0: vldr s0, [r0, #20] */
    s0 = (s0 * s1); /* 0x327c4: vmul.f32 s0, s0, s1 */
    s1 = (s0 / s2); /* 0x327c8: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x327cc: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x327d0: bl 0x30d4c */
    s19 = 0x1.6cbcfa0000000p+0f; /* 0x327d4: vldr s19, [pc, #124] */
    s17 = s0; /* 0x327d8: vmov.f32 s17, s0 */
    s0 = s19; /* 0x327dc: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, false); /* 0x327e0: bl 0x313b0 */
    s1 = 0x1.69fbe80000000p+0f; /* 0x327e4: vldr s1, [pc, #112] */
    s16 = 1.000000e+00f; /* 0x327e8: vmov.f32 s16, #1.000000e+00 */
    r4 = (uintptr_t)((uint8_t *)state + 284); /* 0x327ec: ldr r4, [pc, #0x6c] */
    s18 = (s0 / s1); /* 0x327ee: vdiv.f32 s18, s0, s1 */
    s0 = s16; /* 0x327f2: vmov.f32 s0, s16 */
    s0 = s0 + (s18 * s17); /* 0x327f6: vmla.f32 s0, s18, s17 */
    *(float *)(r4 + (0)) = s0; /* 0x327fa: vstr s0, [r4] */
    s0 = s19; /* 0x327fe: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, true); /* 0x32802: bl 0x302f8 */
    s21 = (s18 / s17); /* 0x32806: vdiv.f32 s21, s18, s17 */
    s20 = -2.000000e+00f; /* 0x3280a: vmov.f32 s20, #-2.000000e+00 */
    s1 = s16; /* 0x3280e: vmov.f32 s1, s16 */
    s0 = (s0 * s20); /* 0x32812: vmul.f32 s0, s0, s20 */
    s1 = s1 - (s18 * s17); /* 0x32816: vmls.f32 s1, s18, s17 */
    r5 = r4 + (0xc); /* 0x3281a: add.w r5, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x3281e: vstr s0, [r4, #4] */
    s0 = s19; /* 0x32822: vmov.f32 s0, s19 */
    *(float *)(r4 + (8)) = s1; /* 0x32826: vstr s1, [r4, #8] */
    s2 = (s21 + s16); /* 0x3282a: vadd.f32 s2, s21, s16 */
    *(float *)(r5 + (0)) = s2; /* 0x3282e: vstr s2, [r5] */
    s0 = stock_lfo(s0, true); /* 0x32832: bl 0x302f8 */
    s0 = (s0 * s20); /* 0x32836: vmul.f32 s0, s0, s20 */
    s1 = (s16 - s21); /* 0x3283a: vsub.f32 s1, s16, s21 */
    *(float *)(r5 + (4)) = s0; /* 0x3283e: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x32842: vstr s1, [r5, #8] */
    ; /* 0x32846: vpop {d8, d9, d10} */
    return; /* 0x3284a: pop {r4, r5, r6, pc} */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s16 = 0, s17 = 0, s18 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x31a08: push {r4, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x31a0a: ldr r2, [pc, #0x30c] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x31a0c: ldr r3, [pc, #0x310] */
    ; /* 0x31a0e: vpush {d8, d9, d10} */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x31a12: ldrh r1, [r0] */
    r1 = r2 + (((uint32_t)r1 << 2)); /* 0x31a14: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x31a18: ldr r2, [pc, #0x300] */
    s16 = *(float *)(r1 + (0)); /* 0x31a1a: vldr s16, [r1] */
    *(float *)(r2 + (12)) = s16; /* 0x31a1e: vstr s16, [r2, #12] */
    r1 = *(uint16_t *)(r0 + (0x2)); /* 0x31a22: ldrh r1, [r0, #0x2] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x31a24: add.w r1, r3, r1, lsl #2 */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x31a28: ldr r3, [pc, #0x2f8] */
    s0 = *(float *)(r1 + (0)); /* 0x31a2a: vldr s0, [r1] */
    *(float *)(r2 + (20)) = s0; /* 0x31a2e: vstr s0, [r2, #20] */
    r1 = *(uint16_t *)(r0 + (0x4)); /* 0x31a32: ldrh r1, [r0, #0x4] */
    s1 = *(float *)(r3 + (0)); /* 0x31a34: vldr s1, [r3] */
    s0 = from_bits(r1); /* 0x31a38: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x31a3c: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31a40: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (28)) = s0; /* 0x31a44: vstr s0, [r2, #28] */
    r1 = *(uint16_t *)(r0 + (0x6)); /* 0x31a48: ldrh r1, [r0, #0x6] */
    s17 = 0x0.0p+0f; /* 0x31a4a: vldr s17, [pc, #732] */
    s0 = from_bits(r1); /* 0x31a4e: vmov s0, r1 */
    r1 = (uintptr_t)((uint8_t *)state + 128); /* 0x31a52: ldr r1, [pc, #0x2d8] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x31a54: movs r0, #0x0 */
    s0 = (float)to_bits(s0); /* 0x31a56: vcvt.f32.u32 s0, s0 */
    *(float *)(r2 + (36)) = s0; /* 0x31a5a: vstr s0, [r2, #36] */
    *(float *)(r2 + (0)) = s17; /* 0x31a5e: vstr s17, [r2] */
    *(float *)(r2 + (4)) = s17; /* 0x31a62: vstr s17, [r2, #4] */
    *(AliasWord *)(r1 + (0xc)) = r0; /* 0x31a66: str r0, [r1, #0xc] */
    *(AliasWord *)(r1 + (0x10)) = r0; /* 0x31a68: str r0, [r1, #0x10] */
    *(AliasWord *)(r1 + (0x14)) = r0; /* 0x31a6a: str r0, [r1, #0x14] */
    *(AliasWord *)(r1 + (0x18)) = r0; /* 0x31a6c: str r0, [r1, #0x18] */
    *(AliasWord *)(r1 + (0x1c)) = r0; /* 0x31a6e: str r0, [r1, #0x1c] */
    *(AliasWord *)(r1 + (0x20)) = r0; /* 0x31a70: str r0, [r1, #0x20] */
    *(AliasWord *)(r1 + (0x30)) = r0; /* 0x31a72: str r0, [r1, #0x30] */
    *(AliasWord *)(r1 + (0x34)) = r0; /* 0x31a74: str r0, [r1, #0x34] */
    *(AliasWord *)(r1 + (0x38)) = r0; /* 0x31a76: str r0, [r1, #0x38] */
    *(AliasWord *)(r1 + (0x3c)) = r0; /* 0x31a78: str r0, [r1, #0x3c] */
    *(AliasWord *)(r1 + (0x40)) = r0; /* 0x31a7a: str r0, [r1, #0x40] */
    *(AliasWord *)(r1 + (0x44)) = r0; /* 0x31a7c: str r0, [r1, #0x44] */
    *(AliasWord *)(r2 + (0x48)) = r0; /* 0x31a7e: str r0, [r2, #0x48] */
    *(AliasWord *)(r2 + (0x4c)) = r0; /* 0x31a80: str r0, [r2, #0x4c] */
    *(AliasWord *)(r2 + (0x50)) = r0; /* 0x31a82: str r0, [r2, #0x50] */
    *(AliasWord *)(r2 + (0x54)) = r0; /* 0x31a84: str r0, [r2, #0x54] */
    *(AliasWord *)(r1 + (0x60)) = r0; /* 0x31a86: str r0, [r1, #0x60] */
    *(AliasWord *)(r1 + (0x64)) = r0; /* 0x31a88: str r0, [r1, #0x64] */
    *(AliasWord *)(r1 + (0x68)) = r0; /* 0x31a8a: str r0, [r1, #0x68] */
    *(AliasWord *)(r1 + (0x6c)) = r0; /* 0x31a8c: str r0, [r1, #0x6c] */
    *(AliasWord *)(r1 + (0x70)) = r0; /* 0x31a8e: str r0, [r1, #0x70] */
    *(AliasWord *)(r1 + (0x74)) = r0; /* 0x31a90: str r0, [r1, #0x74] */
    *(AliasWord *)(r1 + (0x84)) = r0; /* 0x31a92: str.w r0, [r1, #0x84] */
    *(AliasWord *)(r1 + (0x88)) = r0; /* 0x31a96: str.w r0, [r1, #0x88] */
    *(AliasWord *)(r1 + (0x8c)) = r0; /* 0x31a9a: str.w r0, [r1, #0x8c] */
    *(AliasWord *)(r1 + (0x90)) = r0; /* 0x31a9e: str.w r0, [r1, #0x90] */
    *(AliasWord *)(r1 + (0x94)) = r0; /* 0x31aa2: str.w r0, [r1, #0x94] */
    *(AliasWord *)(r1 + (0x98)) = r0; /* 0x31aa6: str.w r0, [r1, #0x98] */
    *(AliasWord *)(r1 + (0xb4)) = r0; /* 0x31aaa: str.w r0, [r1, #0xb4] */
    *(AliasWord *)(r1 + (0xb8)) = r0; /* 0x31aae: str.w r0, [r1, #0xb8] */
    *(AliasWord *)(r1 + (0xbc)) = r0; /* 0x31ab2: str.w r0, [r1, #0xbc] */
    *(AliasWord *)(r1 + (0xc0)) = r0; /* 0x31ab6: str.w r0, [r1, #0xc0] */
    *(AliasWord *)(r1 + (0xc4)) = r0; /* 0x31aba: str.w r0, [r1, #0xc4] */
    *(AliasWord *)(r1 + (0xc8)) = r0; /* 0x31abe: str.w r0, [r1, #0xc8] */
    *(AliasWord *)(r1 + (0xd8)) = r0; /* 0x31ac2: str.w r0, [r1, #0xd8] */
    *(AliasWord *)(r1 + (0xdc)) = r0; /* 0x31ac6: str.w r0, [r1, #0xdc] */
    *(AliasWord *)(r1 + (0xe0)) = r0; /* 0x31aca: str.w r0, [r1, #0xe0] */
    *(AliasWord *)(r1 + (0xe4)) = r0; /* 0x31ace: str.w r0, [r1, #0xe4] */
    *(AliasWord *)(r1 + (0xe8)) = r0; /* 0x31ad2: str.w r0, [r1, #0xe8] */
    *(AliasWord *)(r1 + (0xec)) = r0; /* 0x31ad6: str.w r0, [r1, #0xec] */
    *(AliasWord *)(r1 + (0xfc)) = r0; /* 0x31ada: str.w r0, [r1, #0xfc] */
    *(AliasWord *)(r1 + (0x100)) = r0; /* 0x31ade: str.w r0, [r1, #0x100] */
    *(AliasWord *)(r1 + (0x104)) = r0; /* 0x31ae2: str.w r0, [r1, #0x104] */
    *(AliasWord *)(r1 + (0x108)) = r0; /* 0x31ae6: str.w r0, [r1, #0x108] */
    *(AliasWord *)(r1 + (0x10c)) = r0; /* 0x31aea: str.w r0, [r1, #0x10c] */
    *(AliasWord *)(r1 + (0x110)) = r0; /* 0x31aee: str.w r0, [r1, #0x110] */
    *(AliasWord *)(r1 + (0x120)) = r0; /* 0x31af2: str.w r0, [r1, #0x120] */
    *(AliasWord *)(r1 + (0x124)) = r0; /* 0x31af6: str.w r0, [r1, #0x124] */
    *(AliasWord *)(r1 + (0x128)) = r0; /* 0x31afa: str.w r0, [r1, #0x128] */
    *(AliasWord *)(r1 + (0x12c)) = r0; /* 0x31afe: str.w r0, [r1, #0x12c] */
    *(AliasWord *)(r1 + (0x130)) = r0; /* 0x31b02: str.w r0, [r1, #0x130] */
    *(AliasWord *)(r1 + (0x134)) = r0; /* 0x31b06: str.w r0, [r1, #0x134] */
    *(AliasWord *)(r1 + (0x144)) = r0; /* 0x31b0a: str.w r0, [r1, #0x144] */
    *(AliasWord *)(r1 + (0x148)) = r0; /* 0x31b0e: str.w r0, [r1, #0x148] */
    *(AliasWord *)(r1 + (0x14c)) = r0; /* 0x31b12: str.w r0, [r1, #0x14c] */
    *(AliasWord *)(r1 + (0x150)) = r0; /* 0x31b16: str.w r0, [r1, #0x150] */
    *(AliasWord *)(r1 + (0x154)) = r0; /* 0x31b1a: str.w r0, [r1, #0x154] */
    *(AliasWord *)(r1 + (0x158)) = r0; /* 0x31b1e: str.w r0, [r1, #0x158] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x31b22: movs r1, #0xa0 */
    r0 = (uintptr_t)((uint8_t *)state + 476); /* 0x31b24: ldr r0, [pc, #0x208] */
    memset((void *)r0, 0, r1); /* 0x31b26: bl 0x3012c */
    s0 = 0x1.a602480000000p+2f; /* 0x31b2a: vldr s0, [pc, #520] */
    s1 = -0x1.2e4e140000000p+3f; /* 0x31b2e: vldr s1, [pc, #520] */
    s2 = 0x1.6da9080000000p+1f; /* 0x31b32: vldr s2, [pc, #520] */
    s3 = -0x1.6d31220000000p+0f; /* 0x31b36: vldr s3, [pc, #520] */
    s4 = 0x1.b595580000000p-2f; /* 0x31b3a: vldr s4, [pc, #520] */
    s5 = 0x1.2e4e140000000p+3f; /* 0x31b3e: vldr s5, [pc, #520] */
    s6 = 0x1.055f400000000p+3f; /* 0x31b42: vldr s6, [pc, #520] */
    s7 = 0x1.bdfaac0000000p-1f; /* 0x31b46: vldr s7, [pc, #520] */
    s8 = 0x1.7bf8360000000p-1f; /* 0x31b4a: vldr s8, [pc, #520] */
    s9 = 0x1.9d7f020000000p-7f; /* 0x31b4e: vldr s9, [pc, #520] */
    r0 = (uintptr_t)((uint8_t *)state + 128); /* 0x31b52: ldr r0, [pc, #0x1d8] */
    s18 = -2.000000e+00f; /* 0x31b54: vmov.f32 s18, #-2.000000e+00 */
    *(float *)(r0 + (0)) = s0; /* 0x31b58: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x31b5c: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x31b60: vstr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 40); /* 0x31b64: ldr r0, [pc, #0x1f4] */
    s0 = (s16 * s16); /* 0x31b66: vmul.f32 s0, s16, s16 */
    s2 = 2.000000e+00f; /* 0x31b6a: vmov.f32 s2, #2.000000e+00 */
    *(float *)(r0 + (0)) = s3; /* 0x31b6e: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x31b72: vstr s4, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 164); /* 0x31b76: ldr r0, [pc, #0x1e8] */
    *(float *)(r0 + (0)) = s5; /* 0x31b78: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x31b7c: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x31b80: vstr s7, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 48); /* 0x31b84: ldr r0, [pc, #0x1dc] */
    *(float *)(r0 + (0)) = s8; /* 0x31b86: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x31b8a: vstr s9, [r0, #4] */
    s7 = 0x1.ffe0620000000p-1f; /* 0x31b8e: vldr s7, [pc, #472] */
    s3 = -0x1.ffe0620000000p-1f; /* 0x31b92: vldr s3, [pc, #472] */
    s4 = 0x1.05ce180000000p+0f; /* 0x31b96: vldr s4, [pc, #472] */
    s5 = 0x1.f463da0000000p-1f; /* 0x31b9a: vldr s5, [pc, #472] */
    s12 = 0x1.ffe0620000000p-1f; /* 0x31b9e: vldr s12, [pc, #456] */
    s9 = 0x1.000fcc0000000p+0f; /* 0x31ba2: vldr s9, [pc, #468] */
    s1 = (s0 * s18); /* 0x31ba6: vmul.f32 s1, s0, s18 */
    s8 = 0x1.778fae0000000p-6f; /* 0x31baa: vldr s8, [pc, #464] */
    s6 = 0x1.6f17840000000p-17f; /* 0x31bae: vldr s6, [pc, #464] */
    s10 = 0x1.7761cc0000000p-6f; /* 0x31bb2: vldr s10, [pc, #464] */
    s11 = (s16 * s3); /* 0x31bb6: vmul.f32 s11, s16, s3 */
    s3 = s0; /* 0x31bba: vmov.f32 s3, s0 */
    s1 = s1 + (s16 * s2); /* 0x31bbe: vmla.f32 s1, s16, s2 */
    s3 = s3 - (s16 * s4); /* 0x31bc2: vmls.f32 s3, s16, s4 */
    s4 = s0; /* 0x31bc6: vmov.f32 s4, s0 */
    s7 = (s16 * s7); /* 0x31bca: vmul.f32 s7, s16, s7 */
    s4 = s4 - (s16 * s5); /* 0x31bce: vmls.f32 s4, s16, s5 */
    s5 = s0; /* 0x31bd2: vmov.f32 s5, s0 */
    s0 = s0 - (s16 * s9); /* 0x31bd6: vmls.f32 s0, s16, s9 */
    s5 = s5 - (s16 * s12); /* 0x31bda: vmls.f32 s5, s16, s12 */
    s2 = 1.000000e+00f; /* 0x31bde: vmov.f32 s2, #1.000000e+00 */
    s9 = -0x1.ffc0c80000000p-1f; /* 0x31be2: vldr s9, [pc, #420] */
    r1 = (uintptr_t)((uint8_t *)state + 56); /* 0x31be6: ldr r1, [pc, #0x1a8] */
    r0 = (uintptr_t)((uint8_t *)state + 212); /* 0x31be8: ldr r0, [pc, #0x1a0] */
    s6 = (s1 - s6); /* 0x31bea: vsub.f32 s6, s1, s6 */
    *(float *)(r1 + (0)) = s7; /* 0x31bee: vstr s7, [r1] */
    *(float *)(r1 + (4)) = s11; /* 0x31bf2: vstr s11, [r1, #4] */
    flags_add(r1, 0x8, &n, &z, &c, &v); r1 = r1 + (0x8); /* 0x31bf6: adds r1, #0x8 */
    s5 = (s5 - s8); /* 0x31bf8: vsub.f32 s5, s5, s8 */
    *(float *)(r1 + (0)) = s2; /* 0x31bfc: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s9; /* 0x31c00: vstr s9, [r1, #4] */
    r1 = r0 - (0xc); /* 0x31c04: sub.w r1, r0, #0xc */
    s0 = (s0 + s10); /* 0x31c08: vadd.f32 s0, s0, s10 */
    *(float *)(r1 + (0)) = s3; /* 0x31c0c: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x31c10: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s4; /* 0x31c14: vstr s4, [r1, #8] */
    *(float *)(r0 + (0)) = s5; /* 0x31c18: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x31c1c: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x31c20: vstr s0, [r0, #8] */
    update_tone_cut(); /* 0x31c24: bl 0x3268c */
    initialize_filter(); /* 0x31c28: bl 0x327b0 */
    s0 = 0x1.58f4340000000p+0f; /* 0x31c2c: vldr s0, [pc, #356] */
    s1 = 0x1.5a293e0000000p-1f; /* 0x31c30: vldr s1, [pc, #356] */
    r2 = (uintptr_t)((uint8_t *)state + 332); /* 0x31c34: ldr r2, [pc, #0x164] */
    s2 = -0x1.58f4340000000p+0f; /* 0x31c36: vldr s2, [pc, #360] */
    s3 = 0x1.57c89c0000000p-1f; /* 0x31c3a: vldr s3, [pc, #360] */
    s4 = -0x1.ff06e20000000p+0f; /* 0x31c3e: vldr s4, [pc, #360] */
    r3 = (uintptr_t)((uint8_t *)state + 96); /* 0x31c42: ldr r3, [pc, #0x168] */
    s5 = 0x1.fe1cc00000000p-1f; /* 0x31c44: vldr s5, [pc, #360] */
    r0 = r2 + (0x24); /* 0x31c48: add.w r0, r2, #0x24 */
    s6 = -0x1.55d9620000000p+0f; /* 0x31c4c: vldr s6, [pc, #356] */
    s7 = 0x1.7f89d40000000p-4f; /* 0x31c50: vldr s7, [pc, #356] */
    s8 = -0x1.dde8f40000000p-1f; /* 0x31c54: vldr s8, [pc, #356] */
    r12 = r3 + (0x8); /* 0x31c58: add.w r12, r3, #0x8 */
    s9 = 0x1.8b04ac0000000p-6f; /* 0x31c5c: vldr s9, [pc, #352] */
    s10 = 0x1.1840a40000000p+0f; /* 0x31c60: vldr s10, [pc, #352] */
    r1 = r0 + (0x24); /* 0x31c64: add.w r1, r0, #0x24 */
    s11 = 0x1.429aa20000000p-1f; /* 0x31c68: vldr s11, [pc, #348] */
    s12 = 0x1.3e91220000000p+0f; /* 0x31c6c: vldr s12, [pc, #348] */
    r4 = r3 + (0x10); /* 0x31c70: add.w r4, r3, #0x10 */
    s13 = 0x1.4848d20000000p-1f; /* 0x31c74: vldr s13, [pc, #344] */
    *(float *)(r2 + (0)) = s1; /* 0x31c78: vstr s1, [r2] */
    *(float *)(r2 + (4)) = s2; /* 0x31c7c: vstr s2, [r2, #4] */
    *(float *)(r2 + (8)) = s3; /* 0x31c80: vstr s3, [r2, #8] */
    *(float *)(r3 + (0)) = s4; /* 0x31c84: vstr s4, [r3] */
    *(float *)(r3 + (4)) = s5; /* 0x31c88: vstr s5, [r3, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x31c8c: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x31c90: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x31c94: vstr s7, [r0, #8] */
    *(float *)(r12 + (0)) = s8; /* 0x31c98: vstr s8, [r12] */
    *(float *)(r12 + (4)) = s9; /* 0x31c9c: vstr s9, [r12, #4] */
    *(float *)(r1 + (0)) = s10; /* 0x31ca0: vstr s10, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x31ca4: vstr s0, [r1, #4] */
    *(float *)(r1 + (8)) = s11; /* 0x31ca8: vstr s11, [r1, #8] */
    *(float *)(r4 + (0)) = s12; /* 0x31cac: vstr s12, [r4] */
    *(float *)(r4 + (4)) = s13; /* 0x31cb0: vstr s13, [r4, #4] */
    r0 = 0x3f7eba4au; goto L31ce0;
L31ce0: s0 = from_bits(r0); /* 0x31ce0: vmov s0, r0 */
    s1 = 1.000000e+00f; /* 0x31ce4: vmov.f32 s1, #1.000000e+00 */
    r0 = (uintptr_t)((uint8_t *)state + 440); /* 0x31ce8: ldr r0, [pc, #0xfc] */
    r1 = r4 + (0x8); /* 0x31cea: add.w r1, r4, #0x8 */
    s1 = (s1 - s0); /* 0x31cee: vsub.f32 s1, s1, s0 */
    s2 = (s0 * s18); /* 0x31cf2: vmul.f32 s2, s0, s18 */
    s0 = (s0 * s0); /* 0x31cf6: vmul.f32 s0, s0, s0 */
    s1 = (s1 * s1); /* 0x31cfa: vmul.f32 s1, s1, s1 */
    *(float *)(r0 + (0)) = s1; /* 0x31cfe: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s17; /* 0x31d02: vstr s17, [r0, #4] */
    *(float *)(r0 + (8)) = s17; /* 0x31d06: vstr s17, [r0, #8] */
    *(float *)(r1 + (0)) = s2; /* 0x31d0a: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x31d0e: vstr s0, [r1, #4] */
    ; /* 0x31d12: vpop {d8, d9, d10} */
    return; /* 0x31d16: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x31dec: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r8 = r1 - (0x0); /* 0x31df0: subs.w r8, r1, #0x0 */
    ; /* 0x31df4: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x31df8: ldrh r0, [r2] */
    s20 = 0x0.0p+0f; /* 0x31dfa: vldr s20, [pc, #1016] */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x31dfe: ldr r1, [pc, #0x3f8] */
    r6 = 0x0; /* 0x31e00: mov.w r6, #0x0 */
    r9 = (uintptr_t)on;
    r1 = r1 + (((uint32_t)r0 << 2)); /* 0x31e08: add.w r1, r1, r0, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31e0c: ldr r0, [pc, #0x3ec] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x31e0e: ldr r3, [pc, #0x3f0] */
    s0 = *(float *)(r1 + (0)); /* 0x31e10: vldr s0, [r1] */
    *(float *)(r0 + (8)) = s0; /* 0x31e14: vstr s0, [r0, #8] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x31e18: ldrh r1, [r2, #0x2] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x31e1a: add.w r1, r3, r1, lsl #2 */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x31e1e: ldr r3, [pc, #0x3e4] */
    s0 = *(float *)(r1 + (0)); /* 0x31e20: vldr s0, [r1] */
    *(float *)(r0 + (16)) = s0; /* 0x31e24: vstr s0, [r0, #16] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x31e28: ldrh r1, [r2, #0x4] */
    s1 = *(float *)(r3 + (0)); /* 0x31e2a: vldr s1, [r3] */
    s0 = from_bits(r1); /* 0x31e2e: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x31e32: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31e36: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (24)) = s0; /* 0x31e3a: vstr s0, [r0, #24] */
    r1 = *(uint16_t *)(r2 + (0x6)); /* 0x31e3e: ldrh r1, [r2, #0x6] */
    s0 = from_bits(r1); /* 0x31e40: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x31e44: vcvt.f32.u32 s0, s0 */
    *(float *)(r0 + (32)) = s0; /* 0x31e48: vstr s0, [r0, #32] */
    ; /* 0x31e4c: ittt le */
    ; /* 0x31e4e: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x31e54: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s17 = 0x1.a36e2e0000000p-14f; /* 0x31e58: vldr s17, [pc, #940] */
    s19 = 0x1.ffe0620000000p-1f; /* 0x31e5c: vldr s19, [pc, #940] */
    s21 = -0x1.ffe0620000000p-1f; /* 0x31e60: vldr s21, [pc, #940] */
    s22 = -0x1.ffc0c80000000p-1f; /* 0x31e64: vldr s22, [pc, #940] */
    s23 = 0x1.05ce180000000p+0f; /* 0x31e68: vldr s23, [pc, #940] */
    s24 = 0x1.f463da0000000p-1f; /* 0x31e6c: vldr s24, [pc, #940] */
    s18 = -2.000000e+00f; /* 0x31e70: vmov.f32 s18, #-2.000000e+00 */
L31e74: r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x31e74: ldr r4, [pc, #0x384] */
    s0 = *(float *)(r4 + (12)); /* 0x31e76: vldr s0, [r4, #12] */
    s4 = *(float *)(r4 + (8)); /* 0x31e7a: vldr s4, [r4, #8] */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x31e7e: vcmp.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31e82: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31eb0; } /* 0x31e86: beq 0x31eb0 */
    fn = (s4 < s0); fz = (s4 == s0); fv = (s4 != s4 || s0 != s0); fc = !fn; /* 0x31e88: vcmpe.f32 s4, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31e8c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31ea2; } /* 0x31e90: ble 0x31ea2 */
    s0 = (s0 + s17); /* 0x31e92: vadd.f32 s0, s0, s17 */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x31e96: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31e9a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31eb4; } /* 0x31e9e: ble 0x31eb4 */
    goto L31eb0; /* 0x31ea0: b 0x31eb0 */
L31ea2: s0 = (s0 - s17); /* 0x31ea2: vsub.f32 s0, s0, s17 */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x31ea6: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31eaa: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31eb4; } /* 0x31eae: bhs 0x31eb4 */
L31eb0: s0 = s4; /* 0x31eb0: vmov.f32 s0, s4 */
L31eb4: *(float *)(r4 + (12)) = s0; /* 0x31eb4: vstr s0, [r4, #12] */
    s2 = *(float *)(r4 + (20)); /* 0x31eb8: vldr s2, [r4, #20] */
    s1 = *(float *)(r4 + (16)); /* 0x31ebc: vldr s1, [r4, #16] */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x31ec0: vcmp.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31ec4: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31ef2; } /* 0x31ec8: beq 0x31ef2 */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x31eca: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31ece: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31ee4; } /* 0x31ed2: ble 0x31ee4 */
    s2 = (s2 + s17); /* 0x31ed4: vadd.f32 s2, s2, s17 */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x31ed8: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31edc: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31ef6; } /* 0x31ee0: ble 0x31ef6 */
    goto L31ef2; /* 0x31ee2: b 0x31ef2 */
L31ee4: s2 = (s2 - s17); /* 0x31ee4: vsub.f32 s2, s2, s17 */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x31ee8: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31eec: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31ef6; } /* 0x31ef0: bhs 0x31ef6 */
L31ef2: s2 = s1; /* 0x31ef2: vmov.f32 s2, s1 */
L31ef6: *(float *)(r4 + (20)) = s2; /* 0x31ef6: vstr s2, [r4, #20] */
    s5 = s2; /* 0x31efa: vmov.f32 s5, s2 */
    s2 = *(float *)(r4 + (28)); /* 0x31efe: vldr s2, [r4, #28] */
    s3 = *(float *)(r4 + (24)); /* 0x31f02: vldr s3, [r4, #24] */
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x31f06: vcmp.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31f0a: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31f38; } /* 0x31f0e: beq 0x31f38 */
    fn = (s3 < s2); fz = (s3 == s2); fv = (s3 != s3 || s2 != s2); fc = !fn; /* 0x31f10: vcmpe.f32 s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31f14: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31f2a; } /* 0x31f18: ble 0x31f2a */
    s2 = (s2 + s17); /* 0x31f1a: vadd.f32 s2, s2, s17 */
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x31f1e: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31f22: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31f3c; } /* 0x31f26: ble 0x31f3c */
    goto L31f38; /* 0x31f28: b 0x31f38 */
L31f2a: s2 = (s2 - s17); /* 0x31f2a: vsub.f32 s2, s2, s17 */
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x31f2e: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31f32: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31f3c; } /* 0x31f36: bhs 0x31f3c */
L31f38: s2 = s3; /* 0x31f38: vmov.f32 s2, s3 */
L31f3c: *(float *)(r4 + (28)) = s2; /* 0x31f3c: vstr s2, [r4, #28] */
    s2 = *(float *)(r4 + (32)); /* 0x31f40: vldr s2, [r4, #32] */
    *(float *)(r4 + (36)) = s2; /* 0x31f44: vstr s2, [r4, #36] */
    r0 = *(uint8_t *)(r9 + (0)); /* 0x31f48: ldrb.w r0, [r9] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x31f4c: cmp r0, #0x0 */
    if (z) { goto L3264c; } /* 0x31f4e: beq.w 0x3264c */
    r0 = (uintptr_t)data;
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x31f54: vcmp.f32 s0, s4 */
    r7 = r0 + (((uint32_t)r6 << 2)); /* 0x31f58: add.w r7, r0, r6, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31f5c: vmrs APSR_nzcv, fpscr */
    s16 = *(float *)(r7 + (0)); /* 0x31f60: vldr s16, [r7] */
    if (z) { goto L31fee; } /* 0x31f64: beq 0x31fee */
    s7 = 2.000000e+00f; /* 0x31f66: vmov.f32 s7, #2.000000e+00 */
    s11 = 0x1.000fcc0000000p+0f; /* 0x31f6a: vldr s11, [pc, #692] */
    s8 = 0x1.778fae0000000p-6f; /* 0x31f6e: vldr s8, [pc, #692] */
    s9 = 0x1.6f17840000000p-17f; /* 0x31f72: vldr s9, [pc, #692] */
    s10 = 0x1.7761cc0000000p-6f; /* 0x31f76: vldr s10, [pc, #692] */
    s2 = (s0 * s0); /* 0x31f7a: vmul.f32 s2, s0, s0 */
    s14 = (s0 * s19); /* 0x31f7e: vmul.f32 s14, s0, s19 */
    r3 = (uintptr_t)((uint8_t *)state + 56); /* 0x31f82: ldr r3, [pc, #0x2ac] */
    s12 = (s0 * s21); /* 0x31f84: vmul.f32 s12, s0, s21 */
    s4 = s2; /* 0x31f88: vmov.f32 s4, s2 */
    s6 = (s2 * s18); /* 0x31f8c: vmul.f32 s6, s2, s18 */
    s3 = s2; /* 0x31f90: vmov.f32 s3, s2 */
    s4 = s4 - (s0 * s11); /* 0x31f94: vmls.f32 s4, s0, s11 */
    s3 = s3 - (s0 * s19); /* 0x31f98: vmls.f32 s3, s0, s19 */
    s11 = s2; /* 0x31f9c: vmov.f32 s11, s2 */
    s6 = s6 + (s0 * s7); /* 0x31fa0: vmla.f32 s6, s0, s7 */
    s11 = s11 - (s0 * s23); /* 0x31fa4: vmls.f32 s11, s0, s23 */
    *(float *)(r3 + (0)) = s14; /* 0x31fa8: vstr s14, [r3] */
    r2 = r3 + (0x8); /* 0x31fac: add.w r2, r3, #0x8 */
    r0 = (uintptr_t)((uint8_t *)state + 200); /* 0x31fb0: ldr r0, [pc, #0x280] */
    s13 = 1.000000e+00f; /* 0x31fb2: vmov.f32 s13, #1.000000e+00 */
    s2 = s2 - (s0 * s24); /* 0x31fb6: vmls.f32 s2, s0, s24 */
    *(float *)(r3 + (4)) = s12; /* 0x31fba: vstr s12, [r3, #4] */
    *(float *)(r2 + (0)) = s13; /* 0x31fbe: vstr s13, [r2] */
    *(float *)(r2 + (4)) = s22; /* 0x31fc2: vstr s22, [r2, #4] */
    s0 = (s3 - s8); /* 0x31fc6: vsub.f32 s0, s3, s8 */
    s3 = (s4 + s10); /* 0x31fca: vadd.f32 s3, s4, s10 */
    *(float *)(r0 + (0)) = s11; /* 0x31fce: vstr s11, [r0] */
    s4 = (s6 - s9); /* 0x31fd2: vsub.f32 s4, s6, s9 */
    *(float *)(r0 + (4)) = s6; /* 0x31fd6: vstr s6, [r0, #4] */
    r1 = r0 + (0xc); /* 0x31fda: add.w r1, r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31fde: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s0; /* 0x31fe2: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s4; /* 0x31fe6: vstr s4, [r1, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x31fea: vstr s3, [r1, #8] */
L31fee: fn = (s5 < s1); fz = (s5 == s1); fv = (s5 != s5 || s1 != s1); fc = !fn; /* 0x31fee: vcmp.f32 s5, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31ff2: vmrs APSR_nzcv, fpscr */
    if (z) { goto L32088; } /* 0x31ff6: beq 0x32088 */
    update_tone_cut(); /* 0x31ff8: bl 0x3268c */
    s1 = *(float *)(r4 + (20)); /* 0x31ffc: vldr s1, [r4, #20] */
    s0 = -1.300000e+01f; /* 0x32000: vmov.f32 s0, #-1.300000e+01 */
    s0 = (s1 * s0); /* 0x32004: vmul.f32 s0, s1, s0 */
    s2 = 0x1.4000000000000p+5f; /* 0x32008: vldr s2, [pc, #556] */
    s1 = (s0 / s2); /* 0x3200c: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x32010: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x32014: bl 0x30d4c */
    s29 = 0x1.6cbcfa0000000p+0f; /* 0x32018: vldr s29, [pc, #544] */
    s26 = s0; /* 0x3201c: vmov.f32 s26, s0 */
    s0 = s29; /* 0x32020: vmov.f32 s0, s29 */
    s0 = stock_lfo(s0, false); /* 0x32024: bl 0x313b0 */
    s1 = 0x1.69fbe80000000p+0f; /* 0x32028: vldr s1, [pc, #532] */
    s25 = 1.000000e+00f; /* 0x3202c: vmov.f32 s25, #1.000000e+00 */
    r10 = (uintptr_t)((uint8_t *)state + 284); /* 0x32030: ldr.w r10, [pc, #0x210] */
    s28 = (s0 / s1); /* 0x32034: vdiv.f32 s28, s0, s1 */
    s1 = s25; /* 0x32038: vmov.f32 s1, s25 */
    s0 = s29; /* 0x3203c: vmov.f32 s0, s29 */
    s1 = s1 + (s28 * s26); /* 0x32040: vmla.f32 s1, s28, s26 */
    *(float *)(r10 + (0)) = s1; /* 0x32044: vstr s1, [r10] */
    s0 = stock_lfo(s0, true); /* 0x32048: bl 0x302f8 */
    s27 = (s28 / s26); /* 0x3204c: vdiv.f32 s27, s28, s26 */
    s1 = s25; /* 0x32050: vmov.f32 s1, s25 */
    s0 = (s0 * s18); /* 0x32054: vmul.f32 s0, s0, s18 */
    s1 = s1 - (s28 * s26); /* 0x32058: vmls.f32 s1, s28, s26 */
    r5 = r10 + (0xc); /* 0x3205c: add.w r5, r10, #0xc */
    *(float *)(r10 + (4)) = s0; /* 0x32060: vstr s0, [r10, #4] */
    s0 = s29; /* 0x32064: vmov.f32 s0, s29 */
    *(float *)(r10 + (8)) = s1; /* 0x32068: vstr s1, [r10, #8] */
    s2 = (s27 + s25); /* 0x3206c: vadd.f32 s2, s27, s25 */
    *(float *)(r5 + (0)) = s2; /* 0x32070: vstr s2, [r5] */
    s0 = stock_lfo(s0, true); /* 0x32074: bl 0x302f8 */
    s0 = (s0 * s18); /* 0x32078: vmul.f32 s0, s0, s18 */
    s1 = (s25 - s27); /* 0x3207c: vsub.f32 s1, s25, s27 */
    *(float *)(r5 + (4)) = s0; /* 0x32080: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x32084: vstr s1, [r5, #8] */
L32088: s0 = 0x1.19999a0000000p+0f; /* 0x32088: vldr s0, [pc, #444] */
    r1 = (uintptr_t)((uint8_t *)state + 140); /* 0x3208c: ldr r1, [pc, #0x1bc] */
    r10 = (uintptr_t)((uint8_t *)state + 40); /* 0x3208e: ldr.w r10, [pc, #0x1c0] */
    s1 = (s16 * s0); /* 0x32092: vmul.f32 s1, s16, s0 */
    r12 = r1 - (0xc); /* 0x32096: sub.w r12, r1, #0xc */
    r2 = r1 + (0xc); /* 0x3209a: add.w r2, r1, #0xc */
    *(float *)(r1 + (0)) = s1; /* 0x3209e: vstr s1, [r1] */
    s0 = *(float *)(r12 + (0)); /* 0x320a2: vldr s0, [r12] */
    s9 = *(float *)(r12 + (4)); /* 0x320a6: vldr s9, [r12, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x320aa: vldr s2, [r1, #4] */
    s0 = (s1 * s0); /* 0x320ae: vmul.f32 s0, s1, s0 */
    s8 = *(float *)(r12 + (8)); /* 0x320b2: vldr s8, [r12, #8] */
    s7 = *(float *)(r1 + (8)); /* 0x320b6: vldr s7, [r1, #8] */
    s6 = *(float *)(r10 + (0)); /* 0x320ba: vldr s6, [r10] */
    s0 = s0 + (s2 * s9); /* 0x320be: vmla.f32 s0, s2, s9 */
    s3 = *(float *)(r2 + (4)); /* 0x320c2: vldr s3, [r2, #4] */
    s5 = *(float *)(r10 + (4)); /* 0x320c6: vldr s5, [r10, #4] */
    s4 = *(float *)(r2 + (8)); /* 0x320ca: vldr s4, [r2, #8] */
    r3 = r1 + (0x24); /* 0x320ce: add.w r3, r1, #0x24 */
    r5 = r1 + (0x18); /* 0x320d2: add.w r5, r1, #0x18 */
    s0 = s0 + (s7 * s8); /* 0x320d6: vmla.f32 s0, s7, s8 */
    r0 = r1 + (0x30); /* 0x320da: add.w r0, r1, #0x30 */
    r11 = r10 + (0x8); /* 0x320de: add.w r11, r10, #0x8 */
    s0 = s0 - (s3 * s6); /* 0x320e2: vmls.f32 s0, s3, s6 */
    s0 = s0 - (s4 * s5); /* 0x320e6: vmls.f32 s0, s4, s5 */
    *(float *)(r2 + (0)) = s0; /* 0x320ea: vstr s0, [r2] */
    *(float *)(r1 + (8)) = s2; /* 0x320ee: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x320f2: vstr s1, [r1, #4] */
    *(float *)(r2 + (8)) = s3; /* 0x320f6: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x320fa: vstr s0, [r2, #4] */
    *(float *)(r3 + (0)) = s0; /* 0x320fe: vstr s0, [r3] */
    s1 = *(float *)(r5 + (0)); /* 0x32102: vldr s1, [r5] */
    s9 = *(float *)(r5 + (4)); /* 0x32106: vldr s9, [r5, #4] */
    s3 = *(float *)(r3 + (4)); /* 0x3210a: vldr s3, [r3, #4] */
    s1 = (s0 * s1); /* 0x3210e: vmul.f32 s1, s0, s1 */
    s8 = *(float *)(r5 + (8)); /* 0x32112: vldr s8, [r5, #8] */
    s7 = *(float *)(r3 + (8)); /* 0x32116: vldr s7, [r3, #8] */
    s6 = *(float *)(r11 + (0)); /* 0x3211a: vldr s6, [r11] */
    s1 = s1 + (s3 * s9); /* 0x3211e: vmla.f32 s1, s3, s9 */
    s2 = *(float *)(r0 + (4)); /* 0x32122: vldr s2, [r0, #4] */
    s5 = *(float *)(r11 + (4)); /* 0x32126: vldr s5, [r11, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x3212a: vldr s4, [r0, #8] */
    s1 = s1 + (s7 * s8); /* 0x3212e: vmla.f32 s1, s7, s8 */
    s1 = s1 - (s2 * s6); /* 0x32132: vmls.f32 s1, s2, s6 */
    s1 = s1 - (s4 * s5); /* 0x32136: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x3213a: vstr s1, [r0] */
    *(float *)(r3 + (8)) = s3; /* 0x3213e: vstr s3, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x32142: vstr s0, [r3, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x32146: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x3214a: vstr s1, [r0, #4] */
    s0 = *(float *)(r4 + (36)); /* 0x3214e: vldr s0, [r4, #36] */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x32152: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32156: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L321a6; } /* 0x3215a: bne 0x321a6 */
    r1 = r10 + (0x20); /* 0x3215c: add.w r1, r10, #0x20 */
    r2 = r1 - (0x10); /* 0x32160: sub.w r2, r1, #0x10 */
    *(float *)(r1 + (0)) = s1; /* 0x32164: vstr s1, [r1] */
    s2 = *(float *)(r2 + (0)); /* 0x32168: vldr s2, [r2] */
    s6 = *(float *)(r2 + (4)); /* 0x3216c: vldr s6, [r2, #4] */
    s5 = *(float *)(r1 + (4)); /* 0x32170: vldr s5, [r1, #4] */
    s2 = (s1 * s2); /* 0x32174: vmul.f32 s2, s1, s2 */
    r0 = r1 + (0x8); /* 0x32178: add.w r0, r1, #0x8 */
    r3 = r0 - (0x10); /* 0x3217c: sub.w r3, r0, #0x10 */
    s0 = *(float *)(r0 + (4)); /* 0x32180: vldr s0, [r0, #4] */
    s2 = s2 + (s5 * s6); /* 0x32184: vmla.f32 s2, s5, s6 */
    s4 = *(float *)(r3 + (4)); /* 0x32188: vldr s4, [r3, #4] */
    s3 = *(float *)(r3 + (0)); /* 0x3218c: vldr s3, [r3] */
    s2 = s2 - (s0 * s4); /* 0x32190: vmls.f32 s2, s0, s4 */
    s0 = (s2 / s3); /* 0x32194: vdiv.f32 s0, s2, s3 */
    *(float *)(r0 + (0)) = s0; /* 0x32198: vstr s0, [r0] */
    *(float *)(r1 + (4)) = s1; /* 0x3219c: vstr s1, [r1, #4] */
    *(float *)(r0 + (4)) = s0; /* 0x321a0: vstr s0, [r0, #4] */
    goto L32274; /* 0x321a4: b 0x32274 */
L321a6: r0 = (uintptr_t)((uint8_t *)state + 224); /* 0x321a6: ldr r0, [pc, #0xac] */
    r3 = r0 - (0x18); /* 0x321a8: sub.w r3, r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x321ac: vstr s1, [r0] */
    s2 = *(float *)(r3 + (0)); /* 0x321b0: vldr s2, [r3] */
    s10 = *(float *)(r3 + (4)); /* 0x321b4: vldr s10, [r3, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x321b8: vldr s4, [r0, #4] */
    s2 = (s1 * s2); /* 0x321bc: vmul.f32 s2, s1, s2 */
    s9 = *(float *)(r3 + (8)); /* 0x321c0: vldr s9, [r3, #8] */
    s8 = *(float *)(r0 + (8)); /* 0x321c4: vldr s8, [r0, #8] */
    r1 = r0 + (0xc); /* 0x321c8: add.w r1, r0, #0xc */
    s2 = s2 + (s4 * s10); /* 0x321cc: vmla.f32 s2, s4, s10 */
    r2 = r0 - (0xc); /* 0x321d0: sub.w r2, r0, #0xc */
    s3 = *(float *)(r1 + (4)); /* 0x321d4: vldr s3, [r1, #4] */
    s7 = *(float *)(r2 + (4)); /* 0x321d8: vldr s7, [r2, #4] */
    s0 = *(float *)(r1 + (8)); /* 0x321dc: vldr s0, [r1, #8] */
    s6 = *(float *)(r2 + (8)); /* 0x321e0: vldr s6, [r2, #8] */
    s2 = s2 + (s8 * s9); /* 0x321e4: vmla.f32 s2, s8, s9 */
    s5 = *(float *)(r2 + (0)); /* 0x321e8: vldr s5, [r2] */
    s2 = s2 - (s3 * s7); /* 0x321ec: vmls.f32 s2, s3, s7 */
    goto L32258; /* 0x321f0: b 0x32258 */
L32258: s2 = s2 - (s0 * s6); /* 0x32258: vmls.f32 s2, s0, s6 */
    s0 = (s2 / s5); /* 0x3225c: vdiv.f32 s0, s2, s5 */
    *(float *)(r1 + (0)) = s0; /* 0x32260: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s4; /* 0x32264: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x32268: vstr s1, [r0, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x3226c: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x32270: vstr s0, [r1, #4] */
L32274: s1 = *(float *)(r4 + (28)); /* 0x32274: vldr s1, [r4, #28] */
    r3 = (uintptr_t)((uint8_t *)state + 260); /* 0x32278: ldr r3, [pc, #0x3e4] */
    r11 = (uintptr_t)((uint8_t *)state + 88); /* 0x3227a: ldr.w r11, [pc, #0x3e8] */
    s1 = (s0 * s1); /* 0x3227e: vmul.f32 s1, s0, s1 */
    r0 = r3 - (0xc); /* 0x32282: sub.w r0, r3, #0xc */
    r2 = r0 + (0x18); /* 0x32286: add.w r2, r0, #0x18 */
    *(float *)(r3 + (0)) = s1; /* 0x3228a: vstr s1, [r3] */
    s0 = *(float *)(r0 + (0)); /* 0x3228e: vldr s0, [r0] */
    s9 = *(float *)(r0 + (4)); /* 0x32292: vldr s9, [r0, #4] */
    s4 = *(float *)(r3 + (4)); /* 0x32296: vldr s4, [r3, #4] */
    s0 = (s1 * s0); /* 0x3229a: vmul.f32 s0, s1, s0 */
    s8 = *(float *)(r0 + (8)); /* 0x3229e: vldr s8, [r0, #8] */
    s7 = *(float *)(r3 + (8)); /* 0x322a2: vldr s7, [r3, #8] */
    s6 = *(float *)(r11 + (0)); /* 0x322a6: vldr s6, [r11] */
    s0 = s0 + (s4 * s9); /* 0x322aa: vmla.f32 s0, s4, s9 */
    s2 = *(float *)(r2 + (4)); /* 0x322ae: vldr s2, [r2, #4] */
    s5 = *(float *)(r11 + (4)); /* 0x322b2: vldr s5, [r11, #4] */
    s3 = *(float *)(r2 + (8)); /* 0x322b6: vldr s3, [r2, #8] */
    r1 = r0 + (0xcc); /* 0x322ba: add.w r1, r0, #0xcc */
    r5 = r0 + (0xc0); /* 0x322be: add.w r5, r0, #0xc0 */
    s0 = s0 + (s7 * s8); /* 0x322c2: vmla.f32 s0, s7, s8 */
    r12 = r0 + (0xd8); /* 0x322c6: add.w r12, r0, #0xd8 */
    r10 = r11 + (0x20); /* 0x322ca: add.w r10, r11, #0x20 */
    s0 = s0 - (s2 * s6); /* 0x322ce: vmls.f32 s0, s2, s6 */
    s0 = s0 - (s3 * s5); /* 0x322d2: vmls.f32 s0, s3, s5 */
    *(float *)(r2 + (0)) = s0; /* 0x322d6: vstr s0, [r2] */
    *(float *)(r3 + (8)) = s4; /* 0x322da: vstr s4, [r3, #8] */
    *(float *)(r3 + (4)) = s1; /* 0x322de: vstr s1, [r3, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x322e2: vstr s2, [r2, #8] */
    s3 = __builtin_fabsf(s0); /* 0x322e6: vabs.f32 s3, s0 */
    *(float *)(r2 + (4)) = s0; /* 0x322ea: vstr s0, [r2, #4] */
    *(float *)(r1 + (0)) = s3; /* 0x322ee: vstr s3, [r1] */
    s2 = *(float *)(r5 + (0)); /* 0x322f2: vldr s2, [r5] */
    s6 = *(float *)(r5 + (4)); /* 0x322f6: vldr s6, [r5, #4] */
    s1 = *(float *)(r1 + (4)); /* 0x322fa: vldr s1, [r1, #4] */
    s2 = (s3 * s2); /* 0x322fe: vmul.f32 s2, s3, s2 */
    s10 = *(float *)(r5 + (8)); /* 0x32302: vldr s10, [r5, #8] */
    s5 = *(float *)(r1 + (8)); /* 0x32306: vldr s5, [r1, #8] */
    s9 = *(float *)(r10 + (0)); /* 0x3230a: vldr s9, [r10] */
    s2 = s2 + (s1 * s6); /* 0x3230e: vmla.f32 s2, s1, s6 */
    s4 = *(float *)(r12 + (4)); /* 0x32312: vldr s4, [r12, #4] */
    s8 = *(float *)(r10 + (4)); /* 0x32316: vldr s8, [r10, #4] */
    s7 = *(float *)(r12 + (8)); /* 0x3231a: vldr s7, [r12, #8] */
    s2 = s2 + (s5 * s10); /* 0x3231e: vmla.f32 s2, s5, s10 */
    s2 = s2 - (s4 * s9); /* 0x32322: vmls.f32 s2, s4, s9 */
    s2 = s2 - (s7 * s8); /* 0x32326: vmls.f32 s2, s7, s8 */
    *(float *)(r12 + (0)) = s2; /* 0x3232a: vstr s2, [r12] */
    *(float *)(r1 + (8)) = s1; /* 0x3232e: vstr s1, [r1, #8] */
    *(float *)(r1 + (4)) = s3; /* 0x32332: vstr s3, [r1, #4] */
    *(float *)(r12 + (8)) = s4; /* 0x32336: vstr s4, [r12, #8] */
    *(float *)(r12 + (4)) = s2; /* 0x3233a: vstr s2, [r12, #4] */
    *(float *)(r4 + (0)) = s0; /* 0x3233e: vstr s0, [r4] */
    s1 = *(float *)(r4 + (4)); /* 0x32342: vldr s1, [r4, #4] */
    s25 = 0x1.3333340000000p-2f; /* 0x32346: vldr s25, [pc, #800] */
    s5 = 1.500000e+00f; /* 0x3234a: vmov.f32 s5, #1.500000e+00 */
    r1 = 0x3e2e147bu; /* 0x3234e: ldr r1, [pc, #0x31c] */
    s25 = s25 + (s2 * s5); /* 0x32350: vmla.f32 s25, s2, s5 */
    s5 = (s0 - s1); /* 0x32354: vsub.f32 s5, s0, s1 */
    s27 = 1.000000e+00f; /* 0x32358: vmov.f32 s27, #1.000000e+00 */
    s3 = 3.000000e+00f; /* 0x3235c: vmov.f32 s3, #3.000000e+00 */
    s4 = 2.000000e+00f; /* 0x32360: vmov.f32 s4, #2.000000e+00 */
    s31 = 0x1.99999a0000000p-4f; /* 0x32364: vldr s31, [pc, #776] */
    s2 = s27; /* 0x32368: vmov.f32 s2, s27 */
    s0 = s1; /* 0x3236c: vmov.f32 s0, s1 */
    s2 = s2 + (s25 * s3); /* 0x32370: vmla.f32 s2, s25, s3 */
    s30 = s0; /* 0x32374: vmov.f32 s30, s0 */
    s16 = s0; /* 0x32378: vmov.f32 s16, s0 */
    s26 = (s27 / s2); /* 0x3237c: vdiv.f32 s26, s27, s2 */
    s2 = (s5 / s3); /* 0x32380: vdiv.f32 s2, s5, s3 */
    r0 = to_bits(s26); /* 0x32384: vmov r0, s26 */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x32388: cmp r0, r1 */
    s30 = s30 + (s2 * s4); /* 0x3238a: vmla.f32 s30, s2, s4 */
    s16 = s16 + (s2 * s3); /* 0x3238e: vmla.f32 s16, s2, s3 */
    s29 = (s1 + s2); /* 0x32392: vadd.f32 s29, s1, s2 */
    ; /* 0x32396: it lt */
    if (n != v) { s26 = 0x1.5c28f60000000p-3f; } /* 0x32398: vldrlt s26, [pc, #728] */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x3239c: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x323a0: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L323b8; } /* 0x323a4: ble 0x323b8 */
    s0 = -(s25 * s0); /* 0x323a6: vnmul.f32 s0, s25, s0 */
    s0 = stock_drive_exp(s0); /* 0x323aa: bl 0x307a0 */
    s0 = (s27 - s0); /* 0x323ae: vsub.f32 s0, s27, s0 */
    s0 = (s0 * s31); /* 0x323b2: vmul.f32 s0, s0, s31 */
    goto L323c8; /* 0x323b6: b 0x323c8 */
L323b8: s0 = (s0 * s25); /* 0x323b8: vmul.f32 s0, s0, s25 */
    s0 = stock_drive_exp(s0); /* 0x323bc: bl 0x307a0 */
    s0 = (s27 - s0); /* 0x323c0: vsub.f32 s0, s27, s0 */
    s0 = -(s31 * s0); /* 0x323c4: vnmul.f32 s0, s31, s0 */
L323c8: fn = (s29 < 0.0f); fz = (s29 == 0.0f); fv = (s29 != s29 || 0.0f != 0.0f); fc = !fn; /* 0x323c8: vcmpe.f32 s29, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x323cc: vmrs APSR_nzcv, fpscr */
    s28 = (s0 * s26); /* 0x323d0: vmul.f32 s28, s0, s26 */
    if (z || n != v) { goto L323e8; } /* 0x323d4: ble 0x323e8 */
    s0 = -(s25 * s29); /* 0x323d6: vnmul.f32 s0, s25, s29 */
    s0 = stock_drive_exp(s0); /* 0x323da: bl 0x307a0 */
    s0 = (s27 - s0); /* 0x323de: vsub.f32 s0, s27, s0 */
    s0 = (s0 * s31); /* 0x323e2: vmul.f32 s0, s0, s31 */
    goto L323f8; /* 0x323e6: b 0x323f8 */
L323e8: s0 = (s29 * s25); /* 0x323e8: vmul.f32 s0, s29, s25 */
    s0 = stock_drive_exp(s0); /* 0x323ec: bl 0x307a0 */
    s0 = (s27 - s0); /* 0x323f0: vsub.f32 s0, s27, s0 */
    s0 = -(s31 * s0); /* 0x323f4: vnmul.f32 s0, s31, s0 */
L323f8: fn = (s30 < 0.0f); fz = (s30 == 0.0f); fv = (s30 != s30 || 0.0f != 0.0f); fc = !fn; /* 0x323f8: vcmpe.f32 s30, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x323fc: vmrs APSR_nzcv, fpscr */
    s29 = (s0 * s26); /* 0x32400: vmul.f32 s29, s0, s26 */
    if (z || n != v) { goto L32418; } /* 0x32404: ble 0x32418 */
    s0 = -(s25 * s30); /* 0x32406: vnmul.f32 s0, s25, s30 */
    s0 = stock_drive_exp(s0); /* 0x3240a: bl 0x307a0 */
    s0 = (s27 - s0); /* 0x3240e: vsub.f32 s0, s27, s0 */
    s0 = (s0 * s31); /* 0x32412: vmul.f32 s0, s0, s31 */
    goto L32428; /* 0x32416: b 0x32428 */
L32418: s0 = (s30 * s25); /* 0x32418: vmul.f32 s0, s30, s25 */
    s0 = stock_drive_exp(s0); /* 0x3241c: bl 0x307a0 */
    s0 = (s27 - s0); /* 0x32420: vsub.f32 s0, s27, s0 */
    s0 = -(s31 * s0); /* 0x32424: vnmul.f32 s0, s31, s0 */
L32428: fn = (s16 < 0.0f); fz = (s16 == 0.0f); fv = (s16 != s16 || 0.0f != 0.0f); fc = !fn; /* 0x32428: vcmpe.f32 s16, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3242c: vmrs APSR_nzcv, fpscr */
    s30 = (s0 * s26); /* 0x32430: vmul.f32 s30, s0, s26 */
    if (z || n != v) { goto L32448; } /* 0x32434: ble 0x32448 */
    s0 = -(s25 * s16); /* 0x32436: vnmul.f32 s0, s25, s16 */
    s0 = stock_drive_exp(s0); /* 0x3243a: bl 0x307a0 */
    s0 = (s27 - s0); /* 0x3243e: vsub.f32 s0, s27, s0 */
    s0 = (s0 * s31); /* 0x32442: vmul.f32 s0, s0, s31 */
    goto L32458; /* 0x32446: b 0x32458 */
L32448: s0 = (s16 * s25); /* 0x32448: vmul.f32 s0, s16, s25 */
    s0 = stock_drive_exp(s0); /* 0x3244c: bl 0x307a0 */
    s0 = (s27 - s0); /* 0x32450: vsub.f32 s0, s27, s0 */
    s0 = -(s31 * s0); /* 0x32454: vnmul.f32 s0, s31, s0 */
L32458: r1 = (uintptr_t)((uint8_t *)state + 476); /* 0x32458: ldr r1, [pc, #0x21c] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x3245a: movs r2, #0x90 */
    s16 = s20; /* 0x3245c: vmov.f32 s16, s20 */
    r5 = r1; /* 0x32460: mov r5, r1 */
    s25 = (s0 * s26); /* 0x32462: vmul.f32 s25, s0, s26 */
    r0 = r5 + (0x10); /* 0x32466: add.w r0, r5, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x3246a: bl 0x300b2 */
    *(float *)(r5 + (12)) = s28; /* 0x3246e: vstr s28, [r5, #12] */
    *(float *)(r5 + (8)) = s29; /* 0x32472: vstr s29, [r5, #8] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 2052); /* 0x32476: ldr r3, [pc, #0x204] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x32478: movs r0, #0x27 */
    *(float *)(r5 + (4)) = s30; /* 0x3247a: vstr s30, [r5, #4] */
    *(float *)(r5 + (0)) = s25; /* 0x3247e: vstr s25, [r5] */
    ; /* 0x32482: nop  */
L32484: r2 = r3 + (((uint32_t)r0 << 2)); /* 0x32484: add.w r2, r3, r0, lsl #2 */
    r1 = r5 + (((uint32_t)r0 << 2)); /* 0x32488: add.w r1, r5, r0, lsl #2 */
    s3 = *(float *)(r2 + (0)); /* 0x3248c: vldr s3, [r2] */
    s2 = *(float *)(r1 + (0)); /* 0x32490: vldr s2, [r1] */
    s0 = *(float *)(r2 + (-4)); /* 0x32494: vldr s0, [r2, #-4] */
    s1 = *(float *)(r1 + (-4)); /* 0x32498: vldr s1, [r1, #-4] */
    s16 = s16 + (s3 * s2); /* 0x3249c: vmla.f32 s16, s3, s2 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x324a0: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x324a2: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x324a6: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L32484; } /* 0x324aa: bgt 0x32484 */
    r11 = (uintptr_t)((uint8_t *)state + 96); /* 0x324ac: ldr.w r11, [pc, #0x1d4] */
    s0 = *(float *)(r4 + (0)); /* 0x324b0: vldr s0, [r4] */
    r0 = (uintptr_t)((uint8_t *)state + 308); /* 0x324b4: ldr r0, [pc, #0x1c8] */
    r4 = r11 - (0x60); /* 0x324b6: sub.w r4, r11, #0x60 */
    *(float *)(r4 + (4)) = s0; /* 0x324ba: vstr s0, [r4, #4] */
    r12 = r0 - (0x18); /* 0x324be: sub.w r12, r0, #0x18 */
    *(float *)(r0 + (0)) = s16; /* 0x324c2: vstr s16, [r0] */
    s0 = *(float *)(r12 + (0)); /* 0x324c6: vldr s0, [r12] */
    s8 = *(float *)(r12 + (4)); /* 0x324ca: vldr s8, [r12, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x324ce: vldr s2, [r0, #4] */
    s1 = (s16 * s0); /* 0x324d2: vmul.f32 s1, s16, s0 */
    s9 = *(float *)(r12 + (8)); /* 0x324d6: vldr s9, [r12, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x324da: vldr s7, [r0, #8] */
    lr = r0 + (0xc); /* 0x324de: add.w lr, r0, #0xc */
    s1 = s1 + (s2 * s8); /* 0x324e2: vmla.f32 s1, s2, s8 */
    r10 = r0 - (0xc); /* 0x324e6: sub.w r10, r0, #0xc */
    s3 = *(float *)(lr + (4)); /* 0x324ea: vldr s3, [lr, #4] */
    s6 = *(float *)(r10 + (4)); /* 0x324ee: vldr s6, [r10, #4] */
    s0 = *(float *)(lr + (8)); /* 0x324f2: vldr s0, [lr, #8] */
    s5 = *(float *)(r10 + (8)); /* 0x324f6: vldr s5, [r10, #8] */
    s1 = s1 + (s7 * s9); /* 0x324fa: vmla.f32 s1, s7, s9 */
    s4 = *(float *)(r10 + (0)); /* 0x324fe: vldr s4, [r10] */
    r3 = r0 + (0x24); /* 0x32502: add.w r3, r0, #0x24 */
    r5 = r0 + (0x18); /* 0x32506: add.w r5, r0, #0x18 */
    r1 = r0 + (0x30); /* 0x3250a: add.w r1, r0, #0x30 */
    r2 = r0 + (0x48); /* 0x3250e: add.w r2, r0, #0x48 */
    s1 = s1 - (s3 * s6); /* 0x32512: vmls.f32 s1, s3, s6 */
    r10 = r0 + (0x3c); /* 0x32516: add.w r10, r0, #0x3c */
    r12 = r0 + (0x54); /* 0x3251a: add.w r12, r0, #0x54 */
    s1 = s1 - (s0 * s5); /* 0x3251e: vmls.f32 s1, s0, s5 */
    s0 = (s1 / s4); /* 0x32522: vdiv.f32 s0, s1, s4 */
    *(float *)(lr + (0)) = s0; /* 0x32526: vstr s0, [lr] */
    *(float *)(r0 + (8)) = s2; /* 0x3252a: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s16; /* 0x3252e: vstr s16, [r0, #4] */
    *(float *)(lr + (8)) = s3; /* 0x32532: vstr s3, [lr, #8] */
    *(float *)(lr + (4)) = s0; /* 0x32536: vstr s0, [lr, #4] */
    *(float *)(r3 + (0)) = s0; /* 0x3253a: vstr s0, [r3] */
    s1 = *(float *)(r5 + (0)); /* 0x3253e: vldr s1, [r5] */
    s8 = *(float *)(r5 + (4)); /* 0x32542: vldr s8, [r5, #4] */
    s3 = *(float *)(r3 + (4)); /* 0x32546: vldr s3, [r3, #4] */
    s1 = (s0 * s1); /* 0x3254a: vmul.f32 s1, s0, s1 */
    s9 = *(float *)(r5 + (8)); /* 0x3254e: vldr s9, [r5, #8] */
    s7 = *(float *)(r3 + (8)); /* 0x32552: vldr s7, [r3, #8] */
    s6 = *(float *)(r11 + (0)); /* 0x32556: vldr s6, [r11] */
    s1 = s1 + (s3 * s8); /* 0x3255a: vmla.f32 s1, s3, s8 */
    s2 = *(float *)(r1 + (4)); /* 0x3255e: vldr s2, [r1, #4] */
    s5 = *(float *)(r11 + (4)); /* 0x32562: vldr s5, [r11, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x32566: vldr s4, [r1, #8] */
    flags_add(r0, 0x6c, &n, &z, &c, &v); r0 = r0 + (0x6c); /* 0x3256a: adds r0, #0x6c */
    lr = r4 + (0x68); /* 0x3256c: add.w lr, r4, #0x68 */
    s1 = s1 + (s7 * s9); /* 0x32570: vmla.f32 s1, s7, s9 */
    r5 = r0 - (0xc); /* 0x32574: sub.w r5, r0, #0xc */
    r4 = r0 + (0xc); /* 0x32578: add.w r4, r0, #0xc */
    s1 = s1 - (s2 * s6); /* 0x3257c: vmls.f32 s1, s2, s6 */
    s1 = s1 - (s4 * s5); /* 0x32580: vmls.f32 s1, s4, s5 */
    *(float *)(r1 + (0)) = s1; /* 0x32584: vstr s1, [r1] */
    *(float *)(r3 + (8)) = s3; /* 0x32588: vstr s3, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x3258c: vstr s0, [r3, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x32590: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x32594: vstr s1, [r1, #4] */
    *(float *)(r2 + (0)) = s1; /* 0x32598: vstr s1, [r2] */
    r1 = r11 + (0x10); /* 0x3259c: add.w r1, r11, #0x10 */
    s5 = 0x1.9000000000000p+5f; /* 0x325a0: vldr s5, [pc, #228] */
    s0 = *(float *)(r10 + (0)); /* 0x325a4: vldr s0, [r10] */
    s10 = *(float *)(r10 + (4)); /* 0x325a8: vldr s10, [r10, #4] */
    s2 = *(float *)(r2 + (4)); /* 0x325ac: vldr s2, [r2, #4] */
    s0 = (s1 * s0); /* 0x325b0: vmul.f32 s0, s1, s0 */
    s9 = *(float *)(r10 + (8)); /* 0x325b4: vldr s9, [r10, #8] */
    s8 = *(float *)(r2 + (8)); /* 0x325b8: vldr s8, [r2, #8] */
    s7 = *(float *)(lr + (0)); /* 0x325bc: vldr s7, [lr] */
    s0 = s0 + (s2 * s10); /* 0x325c0: vmla.f32 s0, s2, s10 */
    s3 = *(float *)(r12 + (4)); /* 0x325c4: vldr s3, [r12, #4] */
    s6 = *(float *)(lr + (4)); /* 0x325c8: vldr s6, [lr, #4] */
    s4 = *(float *)(r12 + (8)); /* 0x325cc: vldr s4, [r12, #8] */
    s0 = s0 + (s8 * s9); /* 0x325d0: vmla.f32 s0, s8, s9 */
    s0 = s0 - (s3 * s7); /* 0x325d4: vmls.f32 s0, s3, s7 */
    s0 = s0 - (s4 * s6); /* 0x325d8: vmls.f32 s0, s4, s6 */
    *(float *)(r12 + (0)) = s0; /* 0x325dc: vstr s0, [r12] */
    *(float *)(r2 + (8)) = s2; /* 0x325e0: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x325e4: vstr s1, [r2, #4] */
    *(float *)(r12 + (8)) = s3; /* 0x325e8: vstr s3, [r12, #8] */
    *(float *)(r12 + (4)) = s0; /* 0x325ec: vstr s0, [r12, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x325f0: vstr s0, [r0] */
    s1 = *(float *)(r5 + (0)); /* 0x325f4: vldr s1, [r5] */
    s10 = *(float *)(r5 + (4)); /* 0x325f8: vldr s10, [r5, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x325fc: vldr s3, [r0, #4] */
    s1 = (s0 * s1); /* 0x32600: vmul.f32 s1, s0, s1 */
    s9 = *(float *)(r5 + (8)); /* 0x32604: vldr s9, [r5, #8] */
    s8 = *(float *)(r0 + (8)); /* 0x32608: vldr s8, [r0, #8] */
    s7 = *(float *)(r1 + (0)); /* 0x3260c: vldr s7, [r1] */
    s1 = s1 + (s3 * s10); /* 0x32610: vmla.f32 s1, s3, s10 */
    s4 = *(float *)(r4 + (4)); /* 0x32614: vldr s4, [r4, #4] */
    s6 = *(float *)(r1 + (4)); /* 0x32618: vldr s6, [r1, #4] */
    s2 = *(float *)(r4 + (8)); /* 0x3261c: vldr s2, [r4, #8] */
    s1 = s1 + (s8 * s9); /* 0x32620: vmla.f32 s1, s8, s9 */
    s1 = s1 - (s4 * s7); /* 0x32624: vmls.f32 s1, s4, s7 */
    s1 = s1 - (s2 * s6); /* 0x32628: vmls.f32 s1, s2, s6 */
    *(float *)(r4 + (0)) = s1; /* 0x3262c: vstr s1, [r4] */
    *(float *)(r0 + (8)) = s3; /* 0x32630: vstr s3, [r0, #8] */
    s2 = (s1 * s5); /* 0x32634: vmul.f32 s2, s1, s5 */
    *(float *)(r0 + (4)) = s0; /* 0x32638: vstr s0, [r0, #4] */
    *(float *)(r4 + (8)) = s4; /* 0x3263c: vstr s4, [r4, #8] */
    *(float *)(r4 + (4)) = s1; /* 0x32640: vstr s1, [r4, #4] */
    *(float *)(r7 + (0)) = s2; /* 0x32644: vstr s2, [r7] */
    *(float *)(r7 + (4)) = s2; /* 0x32648: vstr s2, [r7, #4] */
L3264c: flags_add(r6, 0x2, &n, &z, &c, &v); r6 = r6 + (0x2); /* 0x3264c: adds r6, r6, #0x2 */
    flags_sub(r6, r8, &n, &z, &c, &v); /* 0x3264e: cmp r6, r8 */
    if (n != v) { goto L31e74; } /* 0x32650: blt.w 0x31e74 */
    ; /* 0x32654: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x3265a: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
