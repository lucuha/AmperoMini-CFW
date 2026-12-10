/* C transcription of Voxy30HWTB. Stock AMP SHA-256: ee231a99405d1cad245dd8e43b55a40af35fdfba6e9cd6f15d1a391238dddbf9 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[197];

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
    ; /* 0x32a9c: push {r4, lr} */
    ; /* 0x32a9e: vpush {d8, d9} */
    s2 = 0x1.4000000000000p+5f; /* 0x32aa2: vldr s2, [pc, #260] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x32aa6: ldr r0, [pc, #0x108] */
    s0 = 1.000000e+01f; /* 0x32aa8: vmov.f32 s0, #1.000000e+01 */
    s16 = 0x0.0p+0f; /* 0x32aac: vldr s16, [pc, #252] */
    s1 = *(float *)(r0 + (36)); /* 0x32ab0: vldr s1, [r0, #36] */
    s0 = s0 - (s1 * s2); /* 0x32ab4: vmls.f32 s0, s1, s2 */
    s2 = 2.000000e+01f; /* 0x32ab8: vmov.f32 s2, #2.000000e+01 */
    s1 = (s0 / s2); /* 0x32abc: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x32ac0: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x32ac4: bl 0x30d4c */
    s17 = s0; /* 0x32ac8: vmov.f32 s17, s0 */
    s1 = s16; /* 0x32acc: vmov.f32 s1, s16 */
    s0 = 1.000000e+01f; /* 0x32ad0: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x32ad4: bl 0x30d4c */
    s19 = 0x1.23ca620000000p-2f; /* 0x32ad8: vldr s19, [pc, #216] */
    s16 = s0; /* 0x32adc: vmov.f32 s16, s0 */
    s0 = s19; /* 0x32ae0: vmov.f32 s0, s19 */
    s0 = stock_lfo_tan(s0); /* 0x32ae4: bl 0x31540 */
    s2 = s0; /* 0x32ae8: vmov.f32 s2, s0 */
    s0 = s19; /* 0x32aec: vmov.f32 s0, s19 */
    s18 = s2; /* 0x32af0: vmov.f32 s18, s2 */
    s0 = stock_lfo_tan(s0); /* 0x32af4: bl 0x31540 */
    s1 = 1.000000e+00f; /* 0x32af8: vmov.f32 s1, #1.000000e+00 */
    s2 = 2.000000e+00f; /* 0x32afc: vmov.f32 s2, #2.000000e+00 */
    s3 = (s1 / s16); /* 0x32b00: vdiv.f32 s3, s1, s16 */
    s7 = (s17 + s1); /* 0x32b04: vadd.f32 s7, s17, s1 */
    s5 = (s16 + s1); /* 0x32b08: vadd.f32 s5, s16, s1 */
    r0 = (uintptr_t)((uint8_t *)state + 312); /* 0x32b0c: ldr r0, [pc, #0xa8] */
    r1 = (uintptr_t)((uint8_t *)state + 72); /* 0x32b0e: ldr r1, [pc, #0xac] */
    s4 = (s1 / s17); /* 0x32b10: vdiv.f32 s4, s1, s17 */
    s10 = (s3 + s1); /* 0x32b14: vadd.f32 s10, s3, s1 */
    s6 = (s2 / s7); /* 0x32b18: vdiv.f32 s6, s2, s7 */
    s3 = (s4 + s1); /* 0x32b1c: vadd.f32 s3, s4, s1 */
    s4 = s1; /* 0x32b20: vmov.f32 s4, s1 */
    s9 = (s2 / s5); /* 0x32b24: vdiv.f32 s9, s2, s5 */
    s5 = s1; /* 0x32b28: vmov.f32 s5, s1 */
    s8 = (s2 / s10); /* 0x32b2c: vdiv.f32 s8, s2, s10 */
    s10 = (s18 + s6); /* 0x32b30: vadd.f32 s10, s18, s6 */
    s6 = (s18 - s6); /* 0x32b34: vsub.f32 s6, s18, s6 */
    s5 = s5 + (s0 * s9); /* 0x32b38: vmla.f32 s5, s0, s9 */
    s4 = -s4 + (s0 * s9); /* 0x32b3c: vnmls.f32 s4, s0, s9 */
    s7 = (s2 / s3); /* 0x32b40: vdiv.f32 s7, s2, s3 */
    s3 = s1; /* 0x32b44: vmov.f32 s3, s1 */
    s3 = s3 + (s0 * s8); /* 0x32b48: vmla.f32 s3, s0, s8 */
    s1 = -s1 + (s0 * s8); /* 0x32b4c: vnmls.f32 s1, s0, s8 */
    s0 = (s10 * s5); /* 0x32b50: vmul.f32 s0, s10, s5 */
    s9 = (s18 + s7); /* 0x32b54: vadd.f32 s9, s18, s7 */
    s2 = (s18 - s7); /* 0x32b58: vsub.f32 s2, s18, s7 */
    s7 = (s10 * s4); /* 0x32b5c: vmul.f32 s7, s10, s4 */
    s4 = (s6 * s4); /* 0x32b60: vmul.f32 s4, s6, s4 */
    s8 = (s9 * s3); /* 0x32b64: vmul.f32 s8, s9, s3 */
    s3 = (s2 * s3); /* 0x32b68: vmul.f32 s3, s2, s3 */
    s9 = (s9 * s1); /* 0x32b6c: vmul.f32 s9, s9, s1 */
    s7 = s7 + (s6 * s5); /* 0x32b70: vmla.f32 s7, s6, s5 */
    s8 = s8 + (s2 * s1); /* 0x32b74: vmla.f32 s8, s2, s1 */
    s2 = (s3 / s0); /* 0x32b78: vdiv.f32 s2, s3, s0 */
    s3 = (s4 / s0); /* 0x32b7c: vdiv.f32 s3, s4, s0 */
    s1 = (s9 / s0); /* 0x32b80: vdiv.f32 s1, s9, s0 */
    s4 = (s8 / s0); /* 0x32b84: vdiv.f32 s4, s8, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x32b88: vstr s1, [r0] */
    s5 = (s7 / s0); /* 0x32b8c: vdiv.f32 s5, s7, s0 */
    *(float *)(r0 + (4)) = s4; /* 0x32b90: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x32b94: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s5; /* 0x32b98: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x32b9c: vstr s3, [r1, #4] */
    ; /* 0x32ba0: vpop {d8, d9} */
    return; /* 0x32ba4: pop {r4, pc} */
}

static void initialize_tone(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    ; /* 0x32bc0: vpush {d8, d9, d10, d11} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x32bc4: ldr r0, [pc, #0x150] */
    s3 = 0x1.fb732e0000000p-1f; /* 0x32bc6: vldr s3, [pc, #340] */
    s0 = *(float *)(r0 + (20)); /* 0x32bca: vldr s0, [r0, #20] */
    s8 = 0x1.0f2b6c0000000p-10f; /* 0x32bce: vldr s8, [pc, #336] */
    s2 = (s0 * s0); /* 0x32bd2: vmul.f32 s2, s0, s0 */
    s5 = 0x1.6c6c920000000p-2f; /* 0x32bd6: vldr s5, [pc, #332] */
    s9 = 0x1.0dc68a0000000p-10f; /* 0x32bda: vldr s9, [pc, #332] */
    s4 = 0x1.4886f40000000p-4f; /* 0x32bde: vldr s4, [pc, #332] */
    s7 = (s2 * s3); /* 0x32be2: vmul.f32 s7, s2, s3 */
    s1 = *(float *)(r0 + (28)); /* 0x32be6: vldr s1, [r0, #28] */
    s14 = 0x1.80434e0000000p+1f; /* 0x32bea: vldr s14, [pc, #324] */
    s10 = 0x1.7c96600000000p+1f; /* 0x32bee: vldr s10, [pc, #324] */
    s11 = 0x1.2ee7fa0000000p-2f; /* 0x32bf2: vldr s11, [pc, #324] */
    s13 = 0x1.8086400000000p+1f; /* 0x32bf6: vldr s13, [pc, #324] */
    s12 = 0x1.0085e40000000p+0f; /* 0x32bfa: vldr s12, [pc, #324] */
    s6 = (s0 * s5); /* 0x32bfe: vmul.f32 s6, s0, s5 */
    s5 = (s1 * s8); /* 0x32c02: vmul.f32 s5, s1, s8 */
    s4 = (s0 * s4); /* 0x32c06: vmul.f32 s4, s0, s4 */
    s3 = (s7 * s1); /* 0x32c0a: vmul.f32 s3, s7, s1 */
    s6 = s6 + (s1 * s9); /* 0x32c0e: vmla.f32 s6, s1, s9 */
    s5 = s5 - (s0 * s11); /* 0x32c12: vmls.f32 s5, s0, s11 */
    s4 = s4 - (s1 * s9); /* 0x32c16: vmls.f32 s4, s1, s9 */
    s3 = s3 - (s1 * s8); /* 0x32c1a: vmls.f32 s3, s1, s8 */
    s17 = (s0 * s14); /* 0x32c1e: vmul.f32 s17, s0, s14 */
    s16 = (s0 * s13); /* 0x32c22: vmul.f32 s16, s0, s13 */
    s15 = (s0 * s12); /* 0x32c26: vmul.f32 s15, s0, s12 */
    s23 = 0x1.1f4cb20000000p-3f; /* 0x32c2a: vldr s23, [pc, #280] */
    s11 = 0x1.5edc2c0000000p+0f; /* 0x32c2e: vldr s11, [pc, #280] */
    s12 = -0x1.c8bfa00000000p+1f; /* 0x32c32: vldr s12, [pc, #280] */
    s13 = 0x1.83d6e00000000p+1f; /* 0x32c36: vldr s13, [pc, #280] */
    s14 = -0x1.aa154a0000000p-1f; /* 0x32c3a: vldr s14, [pc, #280] */
    s6 = s6 + (s17 * s1); /* 0x32c3e: vmla.f32 s6, s17, s1 */
    s5 = s5 - (s16 * s1); /* 0x32c42: vmls.f32 s5, s16, s1 */
    s4 = s4 + (s15 * s1); /* 0x32c46: vmla.f32 s4, s15, s1 */
    s3 = s3 - (s0 * s1); /* 0x32c4a: vmls.f32 s3, s0, s1 */
    s10 = (s2 * s10); /* 0x32c4e: vmul.f32 s10, s2, s10 */
    s15 = 0x1.1f6dee0000000p-3f; /* 0x32c52: vldr s15, [pc, #260] */
    s8 = 0x1.1f650e0000000p-13f; /* 0x32c56: vldr s8, [pc, #260] */
    s16 = 0x1.6c76bc0000000p-2f; /* 0x32c5a: vldr s16, [pc, #260] */
    s9 = 0x1.6fd8f00000000p-14f; /* 0x32c5e: vldr s9, [pc, #260] */
    s17 = 0x1.2ed75c0000000p-2f; /* 0x32c62: vldr s17, [pc, #260] */
    s18 = 0x1.485e500000000p-4f; /* 0x32c66: vldr s18, [pc, #260] */
    s19 = 0x1.61aae60000000p+0f; /* 0x32c6a: vldr s19, [pc, #260] */
    s11 = (s2 * s11); /* 0x32c6e: vmul.f32 s11, s2, s11 */
    s6 = s6 - (s10 * s1); /* 0x32c72: vmls.f32 s6, s10, s1 */
    s5 = s5 + (s10 * s1); /* 0x32c76: vmla.f32 s5, s10, s1 */
    s12 = (s2 * s12); /* 0x32c7a: vmul.f32 s12, s2, s12 */
    s20 = 0x1.ccc1c20000000p+1f; /* 0x32c7e: vldr s20, [pc, #244] */
    s13 = (s2 * s13); /* 0x32c82: vmul.f32 s13, s2, s13 */
    s14 = (s2 * s14); /* 0x32c86: vmul.f32 s14, s2, s14 */
    s21 = 0x1.8782800000000p+1f; /* 0x32c8a: vldr s21, [pc, #236] */
    s22 = 0x1.ae59660000000p-1f; /* 0x32c8e: vldr s22, [pc, #236] */
    s4 = s4 - (s7 * s1); /* 0x32c92: vmls.f32 s4, s7, s1 */
    s3 = s3 - (s0 * s23); /* 0x32c96: vmls.f32 s3, s0, s23 */
    s11 = s11 - (s0 * s19); /* 0x32c9a: vmls.f32 s11, s0, s19 */
    s12 = s12 + (s0 * s20); /* 0x32c9e: vmla.f32 s12, s0, s20 */
    s13 = s13 - (s0 * s21); /* 0x32ca2: vmls.f32 s13, s0, s21 */
    s14 = s14 + (s0 * s22); /* 0x32ca6: vmla.f32 s14, s0, s22 */
    s6 = s6 - (s2 * s16); /* 0x32caa: vmls.f32 s6, s2, s16 */
    s5 = s5 + (s2 * s17); /* 0x32cae: vmla.f32 s5, s2, s17 */
    s1 = 0x1.74822a0000000p-10f; /* 0x32cb2: vldr s1, [pc, #204] */
    s7 = 0x1.c607d00000000p-11f; /* 0x32cb6: vldr s7, [pc, #204] */
    s10 = 0x1.73d5f60000000p-10f; /* 0x32cba: vldr s10, [pc, #204] */
    s23 = 0x1.c760220000000p-11f; /* 0x32cbe: vldr s23, [pc, #204] */
    s4 = s4 - (s2 * s18); /* 0x32cc2: vmls.f32 s4, s2, s18 */
    s3 = s3 + (s2 * s15); /* 0x32cc6: vmla.f32 s3, s2, s15 */
    s0 = (s11 - s1); /* 0x32cca: vsub.f32 s0, s11, s1 */
    s1 = (s12 + s7); /* 0x32cce: vadd.f32 s1, s12, s7 */
    r0 = (uintptr_t)((uint8_t *)state + 248); /* 0x32cd2: ldr r0, [pc, #0xbc] */
    s2 = (s13 + s10); /* 0x32cd4: vadd.f32 s2, s13, s10 */
    s7 = (s14 - s23); /* 0x32cd8: vsub.f32 s7, s14, s23 */
    s6 = (s6 + s9); /* 0x32cdc: vadd.f32 s6, s6, s9 */
    s5 = (s5 + s8); /* 0x32ce0: vadd.f32 s5, s5, s8 */
    r1 = r0 + (0x10); /* 0x32ce4: add.w r1, r0, #0x10 */
    s3 = (s3 - s8); /* 0x32ce8: vsub.f32 s3, s3, s8 */
    s4 = (s4 - s9); /* 0x32cec: vsub.f32 s4, s4, s9 */
    *(float *)(r0 + (0)) = s3; /* 0x32cf0: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x32cf4: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s5; /* 0x32cf8: vstr s5, [r0, #8] */
    *(float *)(r0 + (12)) = s4; /* 0x32cfc: vstr s4, [r0, #12] */
    *(float *)(r1 + (0)) = s0; /* 0x32d00: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x32d04: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x32d08: vstr s2, [r1, #8] */
    *(float *)(r1 + (12)) = s7; /* 0x32d0c: vstr s7, [r1, #12] */
    ; /* 0x32d10: vpop {d8, d9, d10, d11} */
    return; /* 0x32d14: bx lr */
}

static void initialize_filter(void)
{
    uintptr_t r0 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0;
    ; /* 0x32d94: push {r4, r5, r6, lr} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x32d96: ldr r0, [pc, #0x98] */
    s1 = -1.200000e+01f; /* 0x32d98: vmov.f32 s1, #-1.200000e+01 */
    s2 = 0x1.4000000000000p+5f; /* 0x32d9c: vldr s2, [pc, #148] */
    ; /* 0x32da0: vpush {d8, d9, d10} */
    s0 = *(float *)(r0 + (36)); /* 0x32da4: vldr s0, [r0, #36] */
    s0 = (s0 * s1); /* 0x32da8: vmul.f32 s0, s0, s1 */
    s1 = (s0 / s2); /* 0x32dac: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x32db0: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x32db4: bl 0x30d4c */
    s19 = 0x1.6cbcfa0000000p+0f; /* 0x32db8: vldr s19, [pc, #124] */
    s17 = s0; /* 0x32dbc: vmov.f32 s17, s0 */
    s0 = s19; /* 0x32dc0: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, false); /* 0x32dc4: bl 0x313b0 */
    s1 = 0x1.69fbe80000000p+0f; /* 0x32dc8: vldr s1, [pc, #112] */
    s16 = 1.000000e+00f; /* 0x32dcc: vmov.f32 s16, #1.000000e+00 */
    r4 = (uintptr_t)((uint8_t *)state + 348); /* 0x32dd0: ldr r4, [pc, #0x6c] */
    s18 = (s0 / s1); /* 0x32dd2: vdiv.f32 s18, s0, s1 */
    s0 = s16; /* 0x32dd6: vmov.f32 s0, s16 */
    s0 = s0 + (s18 * s17); /* 0x32dda: vmla.f32 s0, s18, s17 */
    *(float *)(r4 + (0)) = s0; /* 0x32dde: vstr s0, [r4] */
    s0 = s19; /* 0x32de2: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, true); /* 0x32de6: bl 0x302f8 */
    s21 = (s18 / s17); /* 0x32dea: vdiv.f32 s21, s18, s17 */
    s20 = -2.000000e+00f; /* 0x32dee: vmov.f32 s20, #-2.000000e+00 */
    s1 = s16; /* 0x32df2: vmov.f32 s1, s16 */
    s0 = (s0 * s20); /* 0x32df6: vmul.f32 s0, s0, s20 */
    s1 = s1 - (s18 * s17); /* 0x32dfa: vmls.f32 s1, s18, s17 */
    r5 = r4 + (0xc); /* 0x32dfe: add.w r5, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x32e02: vstr s0, [r4, #4] */
    s0 = s19; /* 0x32e06: vmov.f32 s0, s19 */
    *(float *)(r4 + (8)) = s1; /* 0x32e0a: vstr s1, [r4, #8] */
    s2 = (s21 + s16); /* 0x32e0e: vadd.f32 s2, s21, s16 */
    *(float *)(r5 + (0)) = s2; /* 0x32e12: vstr s2, [r5] */
    s0 = stock_lfo(s0, true); /* 0x32e16: bl 0x302f8 */
    s0 = (s0 * s20); /* 0x32e1a: vmul.f32 s0, s0, s20 */
    s1 = (s16 - s21); /* 0x32e1e: vsub.f32 s1, s16, s21 */
    *(float *)(r5 + (4)) = s0; /* 0x32e22: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x32e26: vstr s1, [r5, #8] */
    ; /* 0x32e2a: vpop {d8, d9, d10} */
    return; /* 0x32e2e: pop {r4, r5, r6, pc} */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x31a08: push {r4, r5, r6, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x31a0a: ldr r2, [pc, #0x3b4] */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x31a0c: ldr.w r12, [pc, #0x3bc] */
    ; /* 0x31a10: vpush {d8, d9, d10, d11} */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x31a14: ldrh r1, [r0] */
    r1 = r2 + (((uint32_t)r1 << 2)); /* 0x31a16: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x31a1a: ldr r2, [pc, #0x3a8] */
    s16 = *(float *)(r1 + (0)); /* 0x31a1c: vldr s16, [r1] */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x31a20: ldr r1, [pc, #0x3a4] */
    *(float *)(r2 + (12)) = s16; /* 0x31a22: vstr s16, [r2, #12] */
    r3 = *(uint16_t *)(r0 + (0x2)); /* 0x31a26: ldrh r3, [r0, #0x2] */
    r3 = r1 + (((uint32_t)r3 << 2)); /* 0x31a28: add.w r3, r1, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x31a2c: vldr s0, [r3] */
    *(float *)(r2 + (36)) = s0; /* 0x31a30: vstr s0, [r2, #36] */
    r3 = *(uint16_t *)(r0 + (0x4)); /* 0x31a34: ldrh r3, [r0, #0x4] */
    s1 = *(float *)(r12 + (0)); /* 0x31a36: vldr s1, [r12] */
    s0 = from_bits(r3); /* 0x31a3a: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x31a3e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31a42: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (44)) = s0; /* 0x31a46: vstr s0, [r2, #44] */
    r3 = *(uint16_t *)(r0 + (0x6)); /* 0x31a4a: ldrh r3, [r0, #0x6] */
    r3 = r1 + (((uint32_t)r3 << 2)); /* 0x31a4c: add.w r3, r1, r3, lsl #2 */
    s1 = 0x1.cccccc0000000p-1f; /* 0x31a50: vldr s1, [pc, #892] */
    s0 = *(float *)(r3 + (0)); /* 0x31a54: vldr s0, [r3] */
    s0 = (s0 * s1); /* 0x31a58: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (20)) = s0; /* 0x31a5c: vstr s0, [r2, #20] */
    r3 = *(uint16_t *)(r0 + (0x8)); /* 0x31a60: ldrh r3, [r0, #0x8] */
    r1 = r1 + (((uint32_t)r3 << 2)); /* 0x31a62: add.w r1, r1, r3, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x31a66: vldr s0, [r1] */
    *(float *)(r2 + (28)) = s0; /* 0x31a6a: vstr s0, [r2, #28] */
    r0 = *(uint16_t *)(r0 + (0xa)); /* 0x31a6e: ldrh r0, [r0, #0xa] */
    s17 = 0x0.0p+0f; /* 0x31a70: vldr s17, [pc, #864] */
    s0 = from_bits(r0); /* 0x31a74: vmov s0, r0 */
    r0 = (uintptr_t)((uint8_t *)state + 128); /* 0x31a78: ldr r0, [pc, #0x35c] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x31a7a: movs r1, #0x0 */
    s0 = (float)to_bits(s0); /* 0x31a7c: vcvt.f32.u32 s0, s0 */
    *(float *)(r2 + (52)) = s0; /* 0x31a80: vstr s0, [r2, #52] */
    *(float *)(r2 + (0)) = s17; /* 0x31a84: vstr s17, [r2] */
    *(float *)(r2 + (4)) = s17; /* 0x31a88: vstr s17, [r2, #4] */
    *(AliasWord *)(r0 + (0xc)) = r1; /* 0x31a8c: str r1, [r0, #0xc] */
    *(AliasWord *)(r0 + (0x10)) = r1; /* 0x31a8e: str r1, [r0, #0x10] */
    *(AliasWord *)(r0 + (0x14)) = r1; /* 0x31a90: str r1, [r0, #0x14] */
    *(AliasWord *)(r0 + (0x18)) = r1; /* 0x31a92: str r1, [r0, #0x18] */
    *(AliasWord *)(r0 + (0x1c)) = r1; /* 0x31a94: str r1, [r0, #0x1c] */
    *(AliasWord *)(r0 + (0x20)) = r1; /* 0x31a96: str r1, [r0, #0x20] */
    *(AliasWord *)(r0 + (0x30)) = r1; /* 0x31a98: str r1, [r0, #0x30] */
    *(AliasWord *)(r0 + (0x34)) = r1; /* 0x31a9a: str r1, [r0, #0x34] */
    *(AliasWord *)(r0 + (0x38)) = r1; /* 0x31a9c: str r1, [r0, #0x38] */
    *(AliasWord *)(r0 + (0x3c)) = r1; /* 0x31a9e: str r1, [r0, #0x3c] */
    *(AliasWord *)(r0 + (0x40)) = r1; /* 0x31aa0: str r1, [r0, #0x40] */
    *(AliasWord *)(r0 + (0x44)) = r1; /* 0x31aa2: str r1, [r0, #0x44] */
    *(AliasWord *)(r0 + (0x60)) = r1; /* 0x31aa4: str r1, [r0, #0x60] */
    *(AliasWord *)(r0 + (0x64)) = r1; /* 0x31aa6: str r1, [r0, #0x64] */
    *(AliasWord *)(r0 + (0x68)) = r1; /* 0x31aa8: str r1, [r0, #0x68] */
    *(AliasWord *)(r0 + (0x6c)) = r1; /* 0x31aaa: str r1, [r0, #0x6c] */
    *(AliasWord *)(r0 + (0x70)) = r1; /* 0x31aac: str r1, [r0, #0x70] */
    *(AliasWord *)(r0 + (0x74)) = r1; /* 0x31aae: str r1, [r0, #0x74] */
    *(AliasWord *)(r0 + (0x98)) = r1; /* 0x31ab0: str.w r1, [r0, #0x98] */
    *(AliasWord *)(r0 + (0x9c)) = r1; /* 0x31ab4: str.w r1, [r0, #0x9c] */
    *(AliasWord *)(r0 + (0xa0)) = r1; /* 0x31ab8: str.w r1, [r0, #0xa0] */
    *(AliasWord *)(r0 + (0xa4)) = r1; /* 0x31abc: str.w r1, [r0, #0xa4] */
    *(AliasWord *)(r0 + (0xa8)) = r1; /* 0x31ac0: str.w r1, [r0, #0xa8] */
    *(AliasWord *)(r0 + (0xac)) = r1; /* 0x31ac4: str.w r1, [r0, #0xac] */
    *(AliasWord *)(r0 + (0xb0)) = r1; /* 0x31ac8: str.w r1, [r0, #0xb0] */
    *(AliasWord *)(r0 + (0xb4)) = r1; /* 0x31acc: str.w r1, [r0, #0xb4] */
    *(AliasWord *)(r0 + (0xc4)) = r1; /* 0x31ad0: str.w r1, [r0, #0xc4] */
    *(AliasWord *)(r0 + (0xc8)) = r1; /* 0x31ad4: str.w r1, [r0, #0xc8] */
    *(AliasWord *)(r0 + (0xcc)) = r1; /* 0x31ad8: str.w r1, [r0, #0xcc] */
    *(AliasWord *)(r0 + (0xd0)) = r1; /* 0x31adc: str.w r1, [r0, #0xd0] */
    *(AliasWord *)(r0 + (0xd4)) = r1; /* 0x31ae0: str.w r1, [r0, #0xd4] */
    *(AliasWord *)(r0 + (0xd8)) = r1; /* 0x31ae4: str.w r1, [r0, #0xd8] */
    *(AliasWord *)(r0 + (0xf4)) = r1; /* 0x31ae8: str.w r1, [r0, #0xf4] */
    *(AliasWord *)(r0 + (0xf8)) = r1; /* 0x31aec: str.w r1, [r0, #0xf8] */
    *(AliasWord *)(r0 + (0xfc)) = r1; /* 0x31af0: str.w r1, [r0, #0xfc] */
    *(AliasWord *)(r0 + (0x100)) = r1; /* 0x31af4: str.w r1, [r0, #0x100] */
    *(AliasWord *)(r0 + (0x104)) = r1; /* 0x31af8: str.w r1, [r0, #0x104] */
    *(AliasWord *)(r0 + (0x108)) = r1; /* 0x31afc: str.w r1, [r0, #0x108] */
    *(AliasWord *)(r0 + (0x118)) = r1; /* 0x31b00: str.w r1, [r0, #0x118] */
    *(AliasWord *)(r0 + (0x11c)) = r1; /* 0x31b04: str.w r1, [r0, #0x11c] */
    *(AliasWord *)(r0 + (0x120)) = r1; /* 0x31b08: str.w r1, [r0, #0x120] */
    *(AliasWord *)(r0 + (0x124)) = r1; /* 0x31b0c: str.w r1, [r0, #0x124] */
    *(AliasWord *)(r0 + (0x128)) = r1; /* 0x31b10: str.w r1, [r0, #0x128] */
    *(AliasWord *)(r0 + (0x12c)) = r1; /* 0x31b14: str.w r1, [r0, #0x12c] */
    *(AliasWord *)(r0 + (0x13c)) = r1; /* 0x31b18: str.w r1, [r0, #0x13c] */
    *(AliasWord *)(r0 + (0x140)) = r1; /* 0x31b1c: str.w r1, [r0, #0x140] */
    *(AliasWord *)(r0 + (0x144)) = r1; /* 0x31b20: str.w r1, [r0, #0x144] */
    *(AliasWord *)(r0 + (0x148)) = r1; /* 0x31b24: str.w r1, [r0, #0x148] */
    *(AliasWord *)(r0 + (0x14c)) = r1; /* 0x31b28: str.w r1, [r0, #0x14c] */
    *(AliasWord *)(r0 + (0x150)) = r1; /* 0x31b2c: str.w r1, [r0, #0x150] */
    *(AliasWord *)(r0 + (0x160)) = r1; /* 0x31b30: str.w r1, [r0, #0x160] */
    *(AliasWord *)(r0 + (0x164)) = r1; /* 0x31b34: str.w r1, [r0, #0x164] */
    *(AliasWord *)(r0 + (0x168)) = r1; /* 0x31b38: str.w r1, [r0, #0x168] */
    *(AliasWord *)(r0 + (0x16c)) = r1; /* 0x31b3c: str.w r1, [r0, #0x16c] */
    *(AliasWord *)(r0 + (0x170)) = r1; /* 0x31b40: str.w r1, [r0, #0x170] */
    *(AliasWord *)(r0 + (0x174)) = r1; /* 0x31b44: str.w r1, [r0, #0x174] */
    *(AliasWord *)(r0 + (0x184)) = r1; /* 0x31b48: str.w r1, [r0, #0x184] */
    *(AliasWord *)(r0 + (0x188)) = r1; /* 0x31b4c: str.w r1, [r0, #0x188] */
    *(AliasWord *)(r0 + (0x18c)) = r1; /* 0x31b50: str.w r1, [r0, #0x18c] */
    *(AliasWord *)(r0 + (0x190)) = r1; /* 0x31b54: str.w r1, [r0, #0x190] */
    *(AliasWord *)(r0 + (0x194)) = r1; /* 0x31b58: str.w r1, [r0, #0x194] */
    *(AliasWord *)(r0 + (0x198)) = r1; /* 0x31b5c: str.w r1, [r0, #0x198] */
    *(AliasWord *)(r0 + (0x1a8)) = r1; /* 0x31b60: str.w r1, [r0, #0x1a8] */
    *(AliasWord *)(r0 + (0x1ac)) = r1; /* 0x31b64: str.w r1, [r0, #0x1ac] */
    *(AliasWord *)(r0 + (0x1b0)) = r1; /* 0x31b68: str.w r1, [r0, #0x1b0] */
    *(AliasWord *)(r0 + (0x1b4)) = r1; /* 0x31b6c: str.w r1, [r0, #0x1b4] */
    *(AliasWord *)(r0 + (0x1b8)) = r1; /* 0x31b70: str.w r1, [r0, #0x1b8] */
    *(AliasWord *)(r0 + (0x1bc)) = r1; /* 0x31b74: str.w r1, [r0, #0x1bc] */
    *(AliasWord *)(r0 + (0x1cc)) = r1; /* 0x31b78: str.w r1, [r0, #0x1cc] */
    *(AliasWord *)(r0 + (0x1d0)) = r1; /* 0x31b7c: str.w r1, [r0, #0x1d0] */
    *(AliasWord *)(r0 + (0x1d4)) = r1; /* 0x31b80: str.w r1, [r0, #0x1d4] */
    *(AliasWord *)(r0 + (0x1d8)) = r1; /* 0x31b84: str.w r1, [r0, #0x1d8] */
    *(AliasWord *)(r0 + (0x1dc)) = r1; /* 0x31b88: str.w r1, [r0, #0x1dc] */
    *(AliasWord *)(r0 + (0x1e0)) = r1; /* 0x31b8c: str.w r1, [r0, #0x1e0] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x31b90: movs r1, #0xa0 */
    r0 = r0 + (0x1e4); /* 0x31b92: add.w r0, r0, #0x1e4 */
    memset((void *)r0, 0, r1); /* 0x31b96: bl 0x3012c */
    s0 = 0x1.a602480000000p+2f; /* 0x31b9a: vldr s0, [pc, #576] */
    s1 = -0x1.2e4e140000000p+3f; /* 0x31b9e: vldr s1, [pc, #576] */
    s2 = 0x1.6da9080000000p+1f; /* 0x31ba2: vldr s2, [pc, #576] */
    s3 = -0x1.6d31220000000p+0f; /* 0x31ba6: vldr s3, [pc, #576] */
    s4 = 0x1.b595580000000p-2f; /* 0x31baa: vldr s4, [pc, #576] */
    s5 = 0x1.2e4e140000000p+3f; /* 0x31bae: vldr s5, [pc, #576] */
    s6 = 0x1.055f400000000p+3f; /* 0x31bb2: vldr s6, [pc, #576] */
    s7 = 0x1.bdfaac0000000p-1f; /* 0x31bb6: vldr s7, [pc, #576] */
    s8 = 0x1.7bf8360000000p-1f; /* 0x31bba: vldr s8, [pc, #576] */
    s9 = 0x1.9d7f020000000p-7f; /* 0x31bbe: vldr s9, [pc, #576] */
    r0 = (uintptr_t)((uint8_t *)state + 128); /* 0x31bc2: ldr r0, [pc, #0x214] */
    *(float *)(r0 + (0)) = s0; /* 0x31bc4: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x31bc8: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x31bcc: vstr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 56); /* 0x31bd0: ldr r0, [pc, #0x230] */
    s0 = (s16 * s16); /* 0x31bd2: vmul.f32 s0, s16, s16 */
    s1 = -2.000000e+00f; /* 0x31bd6: vmov.f32 s1, #-2.000000e+00 */
    *(float *)(r0 + (0)) = s3; /* 0x31bda: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x31bde: vstr s4, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 164); /* 0x31be2: ldr r0, [pc, #0x224] */
    *(float *)(r0 + (0)) = s5; /* 0x31be4: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x31be8: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x31bec: vstr s7, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x31bf0: ldr r0, [pc, #0x218] */
    *(float *)(r0 + (0)) = s8; /* 0x31bf2: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x31bf6: vstr s9, [r0, #4] */
    s3 = 0x1.60bff40000000p+0f; /* 0x31bfa: vldr s3, [pc, #532] */
    s6 = 2.000000e+00f; /* 0x31bfe: vmov.f32 s6, #2.000000e+00 */
    s4 = 0x1.3e801a0000000p-1f; /* 0x31c02: vldr s4, [pc, #528] */
    s10 = 0x1.e74c460000000p-1f; /* 0x31c06: vldr s10, [pc, #528] */
    s9 = 0x1.0c59da0000000p+0f; /* 0x31c0a: vldr s9, [pc, #528] */
    s1 = (s0 * s1); /* 0x31c0e: vmul.f32 s1, s0, s1 */
    s8 = 0x1.c713200000000p-2f; /* 0x31c12: vldr s8, [pc, #524] */
    s7 = 0x1.2abd7e0000000p-5f; /* 0x31c16: vldr s7, [pc, #524] */
    s5 = 0x1.a1bb6a0000000p-2f; /* 0x31c1a: vldr s5, [pc, #524] */
    s2 = s0; /* 0x31c1e: vmov.f32 s2, s0 */
    s1 = s1 + (s16 * s6); /* 0x31c22: vmla.f32 s1, s16, s6 */
    s2 = s2 - (s16 * s3); /* 0x31c26: vmls.f32 s2, s16, s3 */
    s3 = s0; /* 0x31c2a: vmov.f32 s3, s0 */
    r0 = (uintptr_t)((uint8_t *)state + 200); /* 0x31c2e: ldr r0, [pc, #0x1fc] */
    s3 = s3 - (s16 * s4); /* 0x31c30: vmls.f32 s3, s16, s4 */
    s4 = s0; /* 0x31c34: vmov.f32 s4, s0 */
    s0 = s0 - (s16 * s9); /* 0x31c38: vmls.f32 s0, s16, s9 */
    s4 = s4 - (s16 * s10); /* 0x31c3c: vmls.f32 s4, s16, s10 */
    *(float *)(r0 + (0)) = s2; /* 0x31c40: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x31c44: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x31c48: vstr s3, [r0, #8] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31c4c: adds r0, #0xc */
    s0 = (s0 + s5); /* 0x31c4e: vadd.f32 s0, s0, s5 */
    s4 = (s4 - s8); /* 0x31c52: vsub.f32 s4, s4, s8 */
    s5 = (s1 - s7); /* 0x31c56: vsub.f32 s5, s1, s7 */
    *(float *)(r0 + (0)) = s4; /* 0x31c5a: vstr s4, [r0] */
    *(float *)(r0 + (4)) = s5; /* 0x31c5e: vstr s5, [r0, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x31c62: vstr s0, [r0, #8] */
    initialize_tone(); /* 0x31c66: bl 0x32bc0 */
    update_tone_cut(); /* 0x31c6a: bl 0x32a9c */
    initialize_filter(); /* 0x31c6e: bl 0x32d94 */
    s0 = 0x1.6d6f440000000p+0f; /* 0x31c72: vldr s0, [pc, #444] */
    s1 = 0x1.6ee6c80000000p-1f; /* 0x31c76: vldr s1, [pc, #444] */
    r12 = (uintptr_t)((uint8_t *)state + 396); /* 0x31c7a: ldr.w r12, [pc, #0x1bc] */
    s2 = -0x1.6d6f440000000p+0f; /* 0x31c7e: vldr s2, [pc, #444] */
    s3 = 0x1.6c01020000000p-1f; /* 0x31c82: vldr s3, [pc, #444] */
    s4 = -0x1.fed3960000000p+0f; /* 0x31c86: vldr s4, [pc, #444] */
    s5 = 0x1.fdb4280000000p-1f; /* 0x31c8a: vldr s5, [pc, #444] */
    s6 = 0x1.ca26a80000000p-1f; /* 0x31c8e: vldr s6, [pc, #444] */
    r3 = r12 + (0x24); /* 0x31c92: add.w r3, r12, #0x24 */
    s7 = -0x1.6d6f440000000p+0f; /* 0x31c96: vldr s7, [pc, #420] */
    s8 = 0x1.9fca3c0000000p-1f; /* 0x31c9a: vldr s8, [pc, #436] */
    s9 = -0x1.9954a20000000p+0f; /* 0x31c9e: vldr s9, [pc, #436] */
    s10 = 0x1.d2cd680000000p-1f; /* 0x31ca2: vldr s10, [pc, #436] */
    r2 = r3 + (0x24); /* 0x31ca6: add.w r2, r3, #0x24 */
    s11 = -0x1.22dcda0000000p-3f; /* 0x31caa: vldr s11, [pc, #432] */
    s12 = 0x1.4090140000000p-6f; /* 0x31cae: vldr s12, [pc, #432] */
    s13 = -0x1.f96d100000000p-2f; /* 0x31cb2: vldr s13, [pc, #432] */
    r4 = (uintptr_t)((uint8_t *)state + 96); /* 0x31cb6: ldr r4, [pc, #0x1b0] */
    s14 = 0x1.dbd05a0000000p-3f; /* 0x31cb8: vldr s14, [pc, #432] */
    r1 = r2 + (0x24); /* 0x31cbc: add.w r1, r2, #0x24 */
    s15 = 0x1.9b9bb80000000p-4f; /* 0x31cc0: vldr s15, [pc, #428] */
    s16 = 0x1.2fb6a60000000p-8f; /* 0x31cc4: vldr s16, [pc, #428] */
    s18 = 0x1.a376be0000000p-1f; /* 0x31cc8: vldr s18, [pc, #428] */
    r5 = r4 + (0x8); /* 0x31ccc: add.w r5, r4, #0x8 */
    s19 = 0x1.06e61e0000000p-2f; /* 0x31cd0: vldr s19, [pc, #424] */
    s20 = 0x1.c7d2420000000p-1f; /* 0x31cd4: vldr s20, [pc, #424] */
    r0 = r1 + (0x24); /* 0x31cd8: add.w r0, r1, #0x24 */
    s21 = 0x1.38b3220000000p-1f; /* 0x31cdc: vldr s21, [pc, #420] */
    s22 = 0x1.573de40000000p+0f; /* 0x31ce0: vldr s22, [pc, #420] */
    r6 = r4 + (0x10); /* 0x31ce4: add.w r6, r4, #0x10 */
    s23 = 0x1.0845f00000000p-1f; /* 0x31ce8: vldr s23, [pc, #416] */
    *(float *)(r12 + (0)) = s1; /* 0x31cec: vstr s1, [r12] */
    *(float *)(r12 + (4)) = s2; /* 0x31cf0: vstr s2, [r12, #4] */
    *(float *)(r12 + (8)) = s3; /* 0x31cf4: vstr s3, [r12, #8] */
    r12 = r4 - (0x10); /* 0x31cf8: sub.w r12, r4, #0x10 */
    *(float *)(r12 + (0)) = s4; /* 0x31cfc: vstr s4, [r12] */
    *(float *)(r12 + (4)) = s5; /* 0x31d00: vstr s5, [r12, #4] */
    *(float *)(r3 + (0)) = s6; /* 0x31d04: vstr s6, [r3] */
    *(float *)(r3 + (4)) = s7; /* 0x31d08: vstr s7, [r3, #4] */
    *(float *)(r3 + (8)) = s8; /* 0x31d0c: vstr s8, [r3, #8] */
    r3 = r4 - (0x8); /* 0x31d10: sub.w r3, r4, #0x8 */
    *(float *)(r3 + (0)) = s9; /* 0x31d14: vstr s9, [r3] */
    *(float *)(r3 + (4)) = s10; /* 0x31d18: vstr s10, [r3, #4] */
    *(float *)(r2 + (0)) = s0; /* 0x31d1c: vstr s0, [r2] */
    *(float *)(r2 + (4)) = s11; /* 0x31d20: vstr s11, [r2, #4] */
    *(float *)(r2 + (8)) = s12; /* 0x31d24: vstr s12, [r2, #8] */
    *(float *)(r4 + (0)) = s13; /* 0x31d28: vstr s13, [r4] */
    *(float *)(r4 + (4)) = s14; /* 0x31d2c: vstr s14, [r4, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x31d30: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s15; /* 0x31d34: vstr s15, [r1, #4] */
    *(float *)(r1 + (8)) = s16; /* 0x31d38: vstr s16, [r1, #8] */
    *(float *)(r5 + (0)) = s18; /* 0x31d3c: vstr s18, [r5] */
    *(float *)(r5 + (4)) = s19; /* 0x31d40: vstr s19, [r5, #4] */
    *(float *)(r0 + (0)) = s20; /* 0x31d44: vstr s20, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x31d48: vstr s0, [r0, #4] */
    *(float *)(r0 + (8)) = s21; /* 0x31d4c: vstr s21, [r0, #8] */
    *(float *)(r6 + (0)) = s22; /* 0x31d50: vstr s22, [r6] */
    *(float *)(r6 + (4)) = s23; /* 0x31d54: vstr s23, [r6, #4] */
    r0 = 0x3f7eba4au; goto L31d84;
L31d84: s0 = from_bits(r0); /* 0x31d84: vmov s0, r0 */
    s1 = 1.000000e+00f; /* 0x31d88: vmov.f32 s1, #1.000000e+00 */
    r0 = (uintptr_t)((uint8_t *)state + 576); /* 0x31d8c: ldr r0, [pc, #0x110] */
    r1 = r4 + (0x18); /* 0x31d8e: add.w r1, r4, #0x18 */
    s1 = (s1 - s0); /* 0x31d92: vsub.f32 s1, s1, s0 */
    s2 = -2.000000e+00f; /* 0x31d96: vmov.f32 s2, #-2.000000e+00 */
    s2 = (s0 * s2); /* 0x31d9a: vmul.f32 s2, s0, s2 */
    s1 = (s1 * s1); /* 0x31d9e: vmul.f32 s1, s1, s1 */
    s0 = (s0 * s0); /* 0x31da2: vmul.f32 s0, s0, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x31da6: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s17; /* 0x31daa: vstr s17, [r0, #4] */
    *(float *)(r0 + (8)) = s17; /* 0x31dae: vstr s17, [r0, #8] */
    *(float *)(r1 + (0)) = s2; /* 0x31db2: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x31db6: vstr s0, [r1, #4] */
    ; /* 0x31dba: vpop {d8, d9, d10, d11} */
    return; /* 0x31dbe: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x31ea4: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r8 = r1 - (0x0); /* 0x31ea8: subs.w r8, r1, #0x0 */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x31eac: ldr r1, [pc, #0x3fc] */
    ; /* 0x31eae: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x31eb2: ldrh r0, [r2] */
    s1 = 0x1.cccccc0000000p-1f; /* 0x31eb4: vldr s1, [pc, #1016] */
    s16 = 0x0.0p+0f; /* 0x31eb8: vldr s16, [pc, #1016] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x31ebc: ldr r3, [pc, #0x3f8] */
    r5 = 0x0; /* 0x31ebe: mov.w r5, #0x0 */
    r9 = (uintptr_t)on;
    r3 = r3 + (((uint32_t)r0 << 2)); /* 0x31ec6: add.w r3, r3, r0, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31eca: ldr r0, [pc, #0x3f0] */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x31ecc: ldr.w r12, [pc, #0x3f0] */
    s0 = *(float *)(r3 + (0)); /* 0x31ed0: vldr s0, [r3] */
    *(float *)(r0 + (8)) = s0; /* 0x31ed4: vstr s0, [r0, #8] */
    r3 = *(uint16_t *)(r2 + (0x2)); /* 0x31ed8: ldrh r3, [r2, #0x2] */
    r3 = r1 + (((uint32_t)r3 << 2)); /* 0x31eda: add.w r3, r1, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x31ede: vldr s0, [r3] */
    *(float *)(r0 + (32)) = s0; /* 0x31ee2: vstr s0, [r0, #32] */
    r3 = *(uint16_t *)(r2 + (0x4)); /* 0x31ee6: ldrh r3, [r2, #0x4] */
    s2 = *(float *)(r12 + (0)); /* 0x31ee8: vldr s2, [r12] */
    s0 = from_bits(r3); /* 0x31eec: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x31ef0: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s2); /* 0x31ef4: vmul.f32 s0, s0, s2 */
    *(float *)(r0 + (40)) = s0; /* 0x31ef8: vstr s0, [r0, #40] */
    r3 = *(uint16_t *)(r2 + (0x6)); /* 0x31efc: ldrh r3, [r2, #0x6] */
    r3 = r1 + (((uint32_t)r3 << 2)); /* 0x31efe: add.w r3, r1, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x31f02: vldr s0, [r3] */
    s0 = (s0 * s1); /* 0x31f06: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (16)) = s0; /* 0x31f0a: vstr s0, [r0, #16] */
    r3 = *(uint16_t *)(r2 + (0x8)); /* 0x31f0e: ldrh r3, [r2, #0x8] */
    r1 = r1 + (((uint32_t)r3 << 2)); /* 0x31f10: add.w r1, r1, r3, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x31f14: vldr s0, [r1] */
    *(float *)(r0 + (24)) = s0; /* 0x31f18: vstr s0, [r0, #24] */
    r1 = *(uint16_t *)(r2 + (0xa)); /* 0x31f1c: ldrh r1, [r2, #0xa] */
    s0 = from_bits(r1); /* 0x31f1e: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x31f22: vcvt.f32.u32 s0, s0 */
    *(float *)(r0 + (48)) = s0; /* 0x31f26: vstr s0, [r0, #48] */
    ; /* 0x31f2a: ittt le */
    ; /* 0x31f2c: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x31f32: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s17 = 0x1.a36e2e0000000p-14f; /* 0x31f36: vldr s17, [pc, #908] */
    s31 = 0x1.fb732e0000000p-1f; /* 0x31f3a: vldr s31, [pc, #908] */
    s19 = 0x1.0f2b6c0000000p-10f; /* 0x31f3e: vldr s19, [pc, #908] */
    s22 = 0x1.1f4cb20000000p-3f; /* 0x31f42: vldr s22, [pc, #908] */
    s21 = 0x1.1f6dee0000000p-3f; /* 0x31f46: vldr s21, [pc, #908] */
    s20 = 0x1.1f650e0000000p-13f; /* 0x31f4a: vldr s20, [pc, #908] */
    s30 = 0x1.0dc68a0000000p-10f; /* 0x31f4e: vldr s30, [pc, #908] */
L31f52: r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31f52: ldr r0, [pc, #0x368] */
    s0 = *(float *)(r0 + (12)); /* 0x31f54: vldr s0, [r0, #12] */
    s5 = *(float *)(r0 + (8)); /* 0x31f58: vldr s5, [r0, #8] */
    fn = (s0 < s5); fz = (s0 == s5); fv = (s0 != s0 || s5 != s5); fc = !fn; /* 0x31f5c: vcmp.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31f60: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31f8e; } /* 0x31f64: beq 0x31f8e */
    fn = (s5 < s0); fz = (s5 == s0); fv = (s5 != s5 || s0 != s0); fc = !fn; /* 0x31f66: vcmpe.f32 s5, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31f6a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31f80; } /* 0x31f6e: ble 0x31f80 */
    s2 = (s0 + s17); /* 0x31f70: vadd.f32 s2, s0, s17 */
    fn = (s2 < s5); fz = (s2 == s5); fv = (s2 != s2 || s5 != s5); fc = !fn; /* 0x31f74: vcmpe.f32 s2, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31f78: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31f92; } /* 0x31f7c: ble 0x31f92 */
    goto L31f8e; /* 0x31f7e: b 0x31f8e */
L31f80: s2 = (s0 - s17); /* 0x31f80: vsub.f32 s2, s0, s17 */
    fn = (s2 < s5); fz = (s2 == s5); fv = (s2 != s2 || s5 != s5); fc = !fn; /* 0x31f84: vcmpe.f32 s2, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31f88: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31f92; } /* 0x31f8c: bhs 0x31f92 */
L31f8e: s2 = s5; /* 0x31f8e: vmov.f32 s2, s5 */
L31f92: *(float *)(r0 + (12)) = s2; /* 0x31f92: vstr s2, [r0, #12] */
    s0 = *(float *)(r0 + (36)); /* 0x31f96: vldr s0, [r0, #36] */
    s1 = *(float *)(r0 + (32)); /* 0x31f9a: vldr s1, [r0, #32] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x31f9e: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31fa2: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31fd0; } /* 0x31fa6: beq 0x31fd0 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x31fa8: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31fac: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31fc2; } /* 0x31fb0: ble 0x31fc2 */
    s3 = (s0 + s17); /* 0x31fb2: vadd.f32 s3, s0, s17 */
    fn = (s3 < s1); fz = (s3 == s1); fv = (s3 != s3 || s1 != s1); fc = !fn; /* 0x31fb6: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31fba: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31fd4; } /* 0x31fbe: ble 0x31fd4 */
    goto L31fd0; /* 0x31fc0: b 0x31fd0 */
L31fc2: s3 = (s0 - s17); /* 0x31fc2: vsub.f32 s3, s0, s17 */
    fn = (s3 < s1); fz = (s3 == s1); fv = (s3 != s3 || s1 != s1); fc = !fn; /* 0x31fc6: vcmpe.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31fca: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31fd4; } /* 0x31fce: bhs 0x31fd4 */
L31fd0: s3 = s1; /* 0x31fd0: vmov.f32 s3, s1 */
L31fd4: *(float *)(r0 + (36)) = s3; /* 0x31fd4: vstr s3, [r0, #36] */
    s0 = *(float *)(r0 + (44)); /* 0x31fd8: vldr s0, [r0, #44] */
    s4 = *(float *)(r0 + (40)); /* 0x31fdc: vldr s4, [r0, #40] */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x31fe0: vcmp.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31fe4: vmrs APSR_nzcv, fpscr */
    if (z) { goto L32012; } /* 0x31fe8: beq 0x32012 */
    fn = (s4 < s0); fz = (s4 == s0); fv = (s4 != s4 || s0 != s0); fc = !fn; /* 0x31fea: vcmpe.f32 s4, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31fee: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L32004; } /* 0x31ff2: ble 0x32004 */
    s0 = (s0 + s17); /* 0x31ff4: vadd.f32 s0, s0, s17 */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x31ff8: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31ffc: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L32016; } /* 0x32000: ble 0x32016 */
    goto L32012; /* 0x32002: b 0x32012 */
L32004: s0 = (s0 - s17); /* 0x32004: vsub.f32 s0, s0, s17 */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x32008: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3200c: vmrs APSR_nzcv, fpscr */
    if (c) { goto L32016; } /* 0x32010: bhs 0x32016 */
L32012: s0 = s4; /* 0x32012: vmov.f32 s0, s4 */
L32016: *(float *)(r0 + (44)) = s0; /* 0x32016: vstr s0, [r0, #44] */
    s0 = *(float *)(r0 + (20)); /* 0x3201a: vldr s0, [r0, #20] */
    s6 = *(float *)(r0 + (16)); /* 0x3201e: vldr s6, [r0, #16] */
    fn = (s0 < s6); fz = (s0 == s6); fv = (s0 != s0 || s6 != s6); fc = !fn; /* 0x32022: vcmp.f32 s0, s6 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32026: vmrs APSR_nzcv, fpscr */
    if (z) { goto L32054; } /* 0x3202a: beq 0x32054 */
    fn = (s6 < s0); fz = (s6 == s0); fv = (s6 != s6 || s0 != s0); fc = !fn; /* 0x3202c: vcmpe.f32 s6, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32030: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L32046; } /* 0x32034: ble 0x32046 */
    s0 = (s0 + s17); /* 0x32036: vadd.f32 s0, s0, s17 */
    fn = (s0 < s6); fz = (s0 == s6); fv = (s0 != s0 || s6 != s6); fc = !fn; /* 0x3203a: vcmpe.f32 s0, s6 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3203e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L32058; } /* 0x32042: ble 0x32058 */
    goto L32054; /* 0x32044: b 0x32054 */
L32046: s0 = (s0 - s17); /* 0x32046: vsub.f32 s0, s0, s17 */
    fn = (s0 < s6); fz = (s0 == s6); fv = (s0 != s0 || s6 != s6); fc = !fn; /* 0x3204a: vcmpe.f32 s0, s6 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3204e: vmrs APSR_nzcv, fpscr */
    if (c) { goto L32058; } /* 0x32052: bhs 0x32058 */
L32054: s0 = s6; /* 0x32054: vmov.f32 s0, s6 */
L32058: *(float *)(r0 + (20)) = s0; /* 0x32058: vstr s0, [r0, #20] */
    s4 = *(float *)(r0 + (28)); /* 0x3205c: vldr s4, [r0, #28] */
    s7 = *(float *)(r0 + (24)); /* 0x32060: vldr s7, [r0, #24] */
    fn = (s4 < s7); fz = (s4 == s7); fv = (s4 != s4 || s7 != s7); fc = !fn; /* 0x32064: vcmp.f32 s4, s7 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32068: vmrs APSR_nzcv, fpscr */
    if (z) { goto L32096; } /* 0x3206c: beq 0x32096 */
    fn = (s7 < s4); fz = (s7 == s4); fv = (s7 != s7 || s4 != s4); fc = !fn; /* 0x3206e: vcmpe.f32 s7, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32072: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L32088; } /* 0x32076: ble 0x32088 */
    s27 = (s4 + s17); /* 0x32078: vadd.f32 s27, s4, s17 */
    fn = (s27 < s7); fz = (s27 == s7); fv = (s27 != s27 || s7 != s7); fc = !fn; /* 0x3207c: vcmpe.f32 s27, s7 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32080: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3209a; } /* 0x32084: ble 0x3209a */
    goto L32096; /* 0x32086: b 0x32096 */
L32088: s27 = (s4 - s17); /* 0x32088: vsub.f32 s27, s4, s17 */
    fn = (s27 < s7); fz = (s27 == s7); fv = (s27 != s27 || s7 != s7); fc = !fn; /* 0x3208c: vcmpe.f32 s27, s7 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32090: vmrs APSR_nzcv, fpscr */
    if (c) { goto L3209a; } /* 0x32094: bhs 0x3209a */
L32096: s27 = s7; /* 0x32096: vmov.f32 s27, s7 */
L3209a: *(float *)(r0 + (28)) = s27; /* 0x3209a: vstr s27, [r0, #28] */
    s4 = *(float *)(r0 + (48)); /* 0x3209e: vldr s4, [r0, #48] */
    *(float *)(r0 + (52)) = s4; /* 0x320a2: vstr s4, [r0, #52] */
    r1 = *(uint8_t *)(r9 + (0)); /* 0x320a6: ldrb.w r1, [r9] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); /* 0x320aa: cmp r1, #0x0 */
    if (z) { goto L32a60; } /* 0x320ac: beq.w 0x32a60 */
    r1 = (uintptr_t)data;
    fn = (s2 < s5); fz = (s2 == s5); fv = (s2 != s2 || s5 != s5); fc = !fn; /* 0x320b2: vcmp.f32 s2, s5 */
    r7 = r1 + (((uint32_t)r5 << 2)); /* 0x320b6: add.w r7, r1, r5, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x320ba: vmrs APSR_nzcv, fpscr */
    s18 = *(float *)(r7 + (0)); /* 0x320be: vldr s18, [r7] */
    if (z) { goto L3213a; } /* 0x320c2: beq 0x3213a */
    s5 = -2.000000e+00f; /* 0x320c4: vmov.f32 s5, #-2.000000e+00 */
    s13 = 2.000000e+00f; /* 0x320c8: vmov.f32 s13, #2.000000e+00 */
    s9 = 0x1.e74c460000000p-1f; /* 0x320cc: vldr s9, [pc, #528] */
    s23 = 0x1.0c59da0000000p+0f; /* 0x320d0: vldr s23, [pc, #528] */
    s15 = 0x1.60bff40000000p+0f; /* 0x320d4: vldr s15, [pc, #528] */
    s14 = 0x1.3e801a0000000p-1f; /* 0x320d8: vldr s14, [pc, #528] */
    s10 = 0x1.c713200000000p-2f; /* 0x320dc: vldr s10, [pc, #528] */
    s11 = 0x1.2abd7e0000000p-5f; /* 0x320e0: vldr s11, [pc, #528] */
    s12 = 0x1.a1bb6a0000000p-2f; /* 0x320e4: vldr s12, [pc, #528] */
    s4 = (s2 * s2); /* 0x320e8: vmul.f32 s4, s2, s2 */
    r1 = (uintptr_t)((uint8_t *)state + 200); /* 0x320ec: ldr r1, [pc, #0x20c] */
    r2 = r1 + (0xc); /* 0x320ee: add.w r2, r1, #0xc */
    s8 = s4; /* 0x320f2: vmov.f32 s8, s4 */
    s5 = (s4 * s5); /* 0x320f6: vmul.f32 s5, s4, s5 */
    s8 = s8 - (s2 * s9); /* 0x320fa: vmls.f32 s8, s2, s9 */
    s9 = s4; /* 0x320fe: vmov.f32 s9, s4 */
    s9 = s9 - (s2 * s23); /* 0x32102: vmls.f32 s9, s2, s23 */
    s23 = s4; /* 0x32106: vmov.f32 s23, s4 */
    s5 = s5 + (s2 * s13); /* 0x3210a: vmla.f32 s5, s2, s13 */
    s23 = s23 - (s2 * s15); /* 0x3210e: vmls.f32 s23, s2, s15 */
    s4 = s4 - (s2 * s14); /* 0x32112: vmls.f32 s4, s2, s14 */
    s2 = (s8 - s10); /* 0x32116: vsub.f32 s2, s8, s10 */
    s8 = (s9 + s12); /* 0x3211a: vadd.f32 s8, s9, s12 */
    *(float *)(r1 + (0)) = s23; /* 0x3211e: vstr s23, [r1] */
    s9 = (s5 - s11); /* 0x32122: vsub.f32 s9, s5, s11 */
    *(float *)(r1 + (4)) = s5; /* 0x32126: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s4; /* 0x3212a: vstr s4, [r1, #8] */
    *(float *)(r2 + (0)) = s2; /* 0x3212e: vstr s2, [r2] */
    *(float *)(r2 + (4)) = s9; /* 0x32132: vstr s9, [r2, #4] */
    *(float *)(r2 + (8)) = s8; /* 0x32136: vstr s8, [r2, #8] */
L3213a: fn = (s0 < s6); fz = (s0 == s6); fv = (s0 != s0 || s6 != s6); fc = !fn; /* 0x3213a: vcmp.f32 s0, s6 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3213e: vmrs APSR_nzcv, fpscr */
    ; /* 0x32142: itt eq */
    if (z) { fn = (s27 < s7); fz = (s27 == s7); fv = (s27 != s27 || s7 != s7); fc = !fn; } /* 0x32144: vcmpeq.f32 s27, s7 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x32148: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L3224a; } /* 0x3214c: beq 0x3224a */
    s2 = (s0 * s0); /* 0x3214e: vmul.f32 s2, s0, s0 */
    s5 = 0x1.6c6c920000000p-2f; /* 0x32152: vldr s5, [pc, #428] */
    s4 = 0x1.4886f40000000p-4f; /* 0x32156: vldr s4, [pc, #428] */
    s29 = (s2 * s31); /* 0x3215a: vmul.f32 s29, s2, s31 */
    s11 = 0x1.80434e0000000p+1f; /* 0x3215e: vldr s11, [pc, #424] */
    s13 = 0x1.7c96600000000p+1f; /* 0x32162: vldr s13, [pc, #424] */
    s9 = 0x1.2ee7fa0000000p-2f; /* 0x32166: vldr s9, [pc, #424] */
    s8 = 0x1.8086400000000p+1f; /* 0x3216a: vldr s8, [pc, #424] */
    s10 = 0x1.0085e40000000p+0f; /* 0x3216e: vldr s10, [pc, #424] */
    s7 = (s0 * s4); /* 0x32172: vmul.f32 s7, s0, s4 */
    s5 = (s0 * s5); /* 0x32176: vmul.f32 s5, s0, s5 */
    s6 = (s27 * s19); /* 0x3217a: vmul.f32 s6, s27, s19 */
    s4 = (s29 * s27); /* 0x3217e: vmul.f32 s4, s29, s27 */
    s7 = s7 - (s27 * s30); /* 0x32182: vmls.f32 s7, s27, s30 */
    s5 = s5 + (s27 * s30); /* 0x32186: vmla.f32 s5, s27, s30 */
    s6 = s6 - (s0 * s9); /* 0x3218a: vmls.f32 s6, s0, s9 */
    s4 = s4 - (s27 * s19); /* 0x3218e: vmls.f32 s4, s27, s19 */
    s15 = (s0 * s11); /* 0x32192: vmul.f32 s15, s0, s11 */
    s8 = (s0 * s8); /* 0x32196: vmul.f32 s8, s0, s8 */
    s14 = (s0 * s10); /* 0x3219a: vmul.f32 s14, s0, s10 */
    s9 = 0x1.5edc2c0000000p+0f; /* 0x3219e: vldr s9, [pc, #380] */
    s10 = -0x1.c8bfa00000000p+1f; /* 0x321a2: vldr s10, [pc, #380] */
    s11 = 0x1.83d6e00000000p+1f; /* 0x321a6: vldr s11, [pc, #380] */
    s12 = -0x1.aa154a0000000p-1f; /* 0x321aa: vldr s12, [pc, #380] */
    s5 = s5 + (s15 * s27); /* 0x321ae: vmla.f32 s5, s15, s27 */
    s7 = s7 + (s14 * s27); /* 0x321b2: vmla.f32 s7, s14, s27 */
    s6 = s6 - (s8 * s27); /* 0x321b6: vmls.f32 s6, s8, s27 */
    s4 = s4 - (s0 * s27); /* 0x321ba: vmls.f32 s4, s0, s27 */
    s28 = (s2 * s13); /* 0x321be: vmul.f32 s28, s2, s13 */
    s13 = 0x1.6c76bc0000000p-2f; /* 0x321c2: vldr s13, [pc, #360] */
    s8 = 0x1.6fd8f00000000p-14f; /* 0x321c6: vldr s8, [pc, #360] */
    s14 = 0x1.2ed75c0000000p-2f; /* 0x321ca: vldr s14, [pc, #360] */
    s15 = 0x1.485e500000000p-4f; /* 0x321ce: vldr s15, [pc, #360] */
    s23 = 0x1.61aae60000000p+0f; /* 0x321d2: vldr s23, [pc, #360] */
    s24 = 0x1.ccc1c20000000p+1f; /* 0x321d6: vldr s24, [pc, #360] */
    s25 = 0x1.8782800000000p+1f; /* 0x321da: vldr s25, [pc, #360] */
    s26 = 0x1.ae59660000000p-1f; /* 0x321de: vldr s26, [pc, #360] */
    s5 = s5 - (s28 * s27); /* 0x321e2: vmls.f32 s5, s28, s27 */
    s7 = s7 - (s29 * s27); /* 0x321e6: vmls.f32 s7, s29, s27 */
    s6 = s6 + (s28 * s27); /* 0x321ea: vmla.f32 s6, s28, s27 */
    s4 = s4 - (s0 * s22); /* 0x321ee: vmls.f32 s4, s0, s22 */
    s9 = (s2 * s9); /* 0x321f2: vmul.f32 s9, s2, s9 */
    s10 = (s2 * s10); /* 0x321f6: vmul.f32 s10, s2, s10 */
    s11 = (s2 * s11); /* 0x321fa: vmul.f32 s11, s2, s11 */
    s12 = (s2 * s12); /* 0x321fe: vmul.f32 s12, s2, s12 */
    s27 = 0x1.74822a0000000p-10f; /* 0x32202: vldr s27, [pc, #328] */
    s28 = 0x1.c607d00000000p-11f; /* 0x32206: vldr s28, [pc, #328] */
    s29 = 0x1.73d5f60000000p-10f; /* 0x3220a: vldr s29, [pc, #328] */
    s9 = s9 - (s0 * s23); /* 0x3220e: vmls.f32 s9, s0, s23 */
    s23 = 0x1.c760220000000p-11f; /* 0x32212: vldr s23, [pc, #324] */
    s10 = s10 + (s0 * s24); /* 0x32216: vmla.f32 s10, s0, s24 */
    s11 = s11 - (s0 * s25); /* 0x3221a: vmls.f32 s11, s0, s25 */
    s12 = s12 + (s0 * s26); /* 0x3221e: vmla.f32 s12, s0, s26 */
    r1 = (uintptr_t)((uint8_t *)state + 248); /* 0x32222: ldr r1, [pc, #0x138] */
    s5 = s5 - (s2 * s13); /* 0x32224: vmls.f32 s5, s2, s13 */
    s7 = s7 - (s2 * s15); /* 0x32228: vmls.f32 s7, s2, s15 */
    s6 = s6 + (s2 * s14); /* 0x3222c: vmla.f32 s6, s2, s14 */
    s4 = s4 + (s2 * s21); /* 0x32230: vmla.f32 s4, s2, s21 */
    s2 = (s9 - s27); /* 0x32234: vsub.f32 s2, s9, s27 */
    s0 = (s10 + s28); /* 0x32238: vadd.f32 s0, s10, s28 */
    s9 = (s11 + s29); /* 0x3223c: vadd.f32 s9, s11, s29 */
    s10 = (s12 - s23); /* 0x32240: vsub.f32 s10, s12, s23 */
    r2 = r1 + (0x10); /* 0x32244: add.w r2, r1, #0x10 */
    goto L3224c; /* 0x32248: b 0x3224c */
L3224a: goto L3227c; /* 0x3224a: b 0x3227c */
L3224c: s4 = (s4 - s20); /* 0x3224c: vsub.f32 s4, s4, s20 */
    s5 = (s5 + s8); /* 0x32250: vadd.f32 s5, s5, s8 */
    s6 = (s6 + s20); /* 0x32254: vadd.f32 s6, s6, s20 */
    s7 = (s7 - s8); /* 0x32258: vsub.f32 s7, s7, s8 */
    *(float *)(r1 + (0)) = s4; /* 0x3225c: vstr s4, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x32260: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s6; /* 0x32264: vstr s6, [r1, #8] */
    *(float *)(r1 + (12)) = s7; /* 0x32268: vstr s7, [r1, #12] */
    *(float *)(r2 + (0)) = s2; /* 0x3226c: vstr s2, [r2] */
    *(float *)(r2 + (4)) = s0; /* 0x32270: vstr s0, [r2, #4] */
    *(float *)(r2 + (8)) = s9; /* 0x32274: vstr s9, [r2, #8] */
    *(float *)(r2 + (12)) = s10; /* 0x32278: vstr s10, [r2, #12] */
L3227c: fn = (s3 < s1); fz = (s3 == s1); fv = (s3 != s3 || s1 != s1); fc = !fn; /* 0x3227c: vcmp.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32280: vmrs APSR_nzcv, fpscr */
    if (z) { goto L322aa; } /* 0x32284: beq 0x322aa */
    update_tone_cut(); /* 0x32286: bl 0x32a9c */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x3228a: ldr r0, [pc, #0x30] */
    s1 = -1.200000e+01f; /* 0x3228c: vmov.f32 s1, #-1.200000e+01 */
    s2 = 0x1.4000000000000p+5f; /* 0x32290: vldr s2, [pc, #204] */
    s0 = *(float *)(r0 + (36)); /* 0x32294: vldr s0, [r0, #36] */
    s0 = (s0 * s1); /* 0x32298: vmul.f32 s0, s0, s1 */
    s1 = (s0 / s2); /* 0x3229c: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x322a0: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x322a4: bl 0x30d4c */
    goto L32364; /* 0x322a8: b 0x32364 */
L322aa: goto L323d6; /* 0x322aa: b 0x323d6 */
L32364: s26 = 0x1.6cbcfa0000000p+0f; /* 0x32364: vldr s26, [pc, #988] */
    s23 = s0; /* 0x32368: vmov.f32 s23, s0 */
    s0 = s26; /* 0x3236c: vmov.f32 s0, s26 */
    s0 = stock_lfo(s0, false); /* 0x32370: bl 0x313b0 */
    s1 = 0x1.69fbe80000000p+0f; /* 0x32374: vldr s1, [pc, #976] */
    s25 = 1.000000e+00f; /* 0x32378: vmov.f32 s25, #1.000000e+00 */
    r6 = (uintptr_t)((uint8_t *)state + 348); /* 0x3237c: ldr r6, [pc, #0x3cc] */
    s24 = (s0 / s1); /* 0x3237e: vdiv.f32 s24, s0, s1 */
    s0 = s25; /* 0x32382: vmov.f32 s0, s25 */
    s0 = s0 + (s24 * s23); /* 0x32386: vmla.f32 s0, s24, s23 */
    *(float *)(r6 + (0)) = s0; /* 0x3238a: vstr s0, [r6] */
    s0 = s26; /* 0x3238e: vmov.f32 s0, s26 */
    s0 = stock_lfo(s0, true); /* 0x32392: bl 0x302f8 */
    s27 = (s24 / s23); /* 0x32396: vdiv.f32 s27, s24, s23 */
    s28 = -2.000000e+00f; /* 0x3239a: vmov.f32 s28, #-2.000000e+00 */
    s1 = s25; /* 0x3239e: vmov.f32 s1, s25 */
    s0 = (s0 * s28); /* 0x323a2: vmul.f32 s0, s0, s28 */
    s1 = s1 - (s24 * s23); /* 0x323a6: vmls.f32 s1, s24, s23 */
    r4 = r6 + (0xc); /* 0x323aa: add.w r4, r6, #0xc */
    *(float *)(r6 + (4)) = s0; /* 0x323ae: vstr s0, [r6, #4] */
    s0 = s26; /* 0x323b2: vmov.f32 s0, s26 */
    *(float *)(r6 + (8)) = s1; /* 0x323b6: vstr s1, [r6, #8] */
    s2 = (s27 + s25); /* 0x323ba: vadd.f32 s2, s27, s25 */
    *(float *)(r4 + (0)) = s2; /* 0x323be: vstr s2, [r4] */
    s0 = stock_lfo(s0, true); /* 0x323c2: bl 0x302f8 */
    s0 = (s0 * s28); /* 0x323c6: vmul.f32 s0, s0, s28 */
    s1 = (s25 - s27); /* 0x323ca: vsub.f32 s1, s25, s27 */
    *(float *)(r4 + (4)) = s0; /* 0x323ce: vstr s0, [r4, #4] */
    *(float *)(r4 + (8)) = s1; /* 0x323d2: vstr s1, [r4, #8] */
L323d6: s0 = 0x1.19999a0000000p+0f; /* 0x323d6: vldr s0, [pc, #888] */
    r6 = (uintptr_t)((uint8_t *)state + 140); /* 0x323da: ldr r6, [pc, #0x378] */
    r11 = (uintptr_t)((uint8_t *)state + 56); /* 0x323dc: ldr.w r11, [pc, #0x378] */
    s1 = (s18 * s0); /* 0x323e0: vmul.f32 s1, s18, s0 */
    r0 = r6 - (0xc); /* 0x323e4: sub.w r0, r6, #0xc */
    r1 = r0 + (0x18); /* 0x323e8: add.w r1, r0, #0x18 */
    *(float *)(r6 + (0)) = s1; /* 0x323ec: vstr s1, [r6] */
    s0 = *(float *)(r0 + (0)); /* 0x323f0: vldr s0, [r0] */
    s4 = *(float *)(r0 + (4)); /* 0x323f4: vldr s4, [r0, #4] */
    s3 = *(float *)(r6 + (4)); /* 0x323f8: vldr s3, [r6, #4] */
    s0 = (s1 * s0); /* 0x323fc: vmul.f32 s0, s1, s0 */
    s9 = *(float *)(r0 + (8)); /* 0x32400: vldr s9, [r0, #8] */
    s8 = *(float *)(r6 + (8)); /* 0x32404: vldr s8, [r6, #8] */
    s7 = *(float *)(r11 + (0)); /* 0x32408: vldr s7, [r11] */
    s0 = s0 + (s3 * s4); /* 0x3240c: vmla.f32 s0, s3, s4 */
    s2 = *(float *)(r1 + (4)); /* 0x32410: vldr s2, [r1, #4] */
    s5 = *(float *)(r11 + (4)); /* 0x32414: vldr s5, [r11, #4] */
    s6 = *(float *)(r1 + (8)); /* 0x32418: vldr s6, [r1, #8] */
    r2 = r0 + (0x30); /* 0x3241c: add.w r2, r0, #0x30 */
    r4 = r0 + (0x24); /* 0x32420: add.w r4, r0, #0x24 */
    s0 = s0 + (s8 * s9); /* 0x32424: vmla.f32 s0, s8, s9 */
    r3 = r0 + (0x3c); /* 0x32428: add.w r3, r0, #0x3c */
    lr = r11 + (0x8); /* 0x3242c: add.w lr, r11, #0x8 */
    r12 = r0 + (0x60); /* 0x32430: add.w r12, r0, #0x60 */
    r10 = r0 + (0x48); /* 0x32434: add.w r10, r0, #0x48 */
    flags_add(r0, 0x6c, &n, &z, &c, &v); r0 = r0 + (0x6c); /* 0x32438: adds r0, #0x6c */
    s0 = s0 - (s2 * s7); /* 0x3243a: vmls.f32 s0, s2, s7 */
    r11 = r0 - (0x18); /* 0x3243e: sub.w r11, r0, #0x18 */
    s0 = s0 - (s6 * s5); /* 0x32442: vmls.f32 s0, s6, s5 */
    *(float *)(r1 + (0)) = s0; /* 0x32446: vstr s0, [r1] */
    *(float *)(r6 + (8)) = s3; /* 0x3244a: vstr s3, [r6, #8] */
    *(float *)(r6 + (4)) = s1; /* 0x3244e: vstr s1, [r6, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x32452: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x32456: vstr s0, [r1, #4] */
    *(float *)(r2 + (0)) = s0; /* 0x3245a: vstr s0, [r2] */
    s1 = *(float *)(r4 + (0)); /* 0x3245e: vldr s1, [r4] */
    s9 = *(float *)(r4 + (4)); /* 0x32462: vldr s9, [r4, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x32466: vldr s3, [r2, #4] */
    s1 = (s0 * s1); /* 0x3246a: vmul.f32 s1, s0, s1 */
    s6 = *(float *)(r4 + (8)); /* 0x3246e: vldr s6, [r4, #8] */
    s5 = *(float *)(r2 + (8)); /* 0x32472: vldr s5, [r2, #8] */
    s4 = *(float *)(lr + (0)); /* 0x32476: vldr s4, [lr] */
    s1 = s1 + (s3 * s9); /* 0x3247a: vmla.f32 s1, s3, s9 */
    s2 = *(float *)(r3 + (4)); /* 0x3247e: vldr s2, [r3, #4] */
    s7 = *(float *)(lr + (4)); /* 0x32482: vldr s7, [lr, #4] */
    s8 = *(float *)(r3 + (8)); /* 0x32486: vldr s8, [r3, #8] */
    r6 = lr - (0x40); /* 0x3248a: sub.w r6, lr, #0x40 */
    s1 = s1 + (s5 * s6); /* 0x3248e: vmla.f32 s1, s5, s6 */
    s1 = s1 - (s2 * s4); /* 0x32492: vmls.f32 s1, s2, s4 */
    s1 = s1 - (s8 * s7); /* 0x32496: vmls.f32 s1, s8, s7 */
    *(float *)(r3 + (0)) = s1; /* 0x3249a: vstr s1, [r3] */
    *(float *)(r2 + (8)) = s3; /* 0x3249e: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x324a2: vstr s0, [r2, #4] */
    *(float *)(r3 + (8)) = s2; /* 0x324a6: vstr s2, [r3, #8] */
    *(float *)(r3 + (4)) = s1; /* 0x324aa: vstr s1, [r3, #4] */
    *(float *)(r12 + (0)) = s1; /* 0x324ae: vstr s1, [r12] */
    s3 = *(float *)(r10 + (0)); /* 0x324b2: vldr s3, [r10] */
    s6 = *(float *)(r10 + (4)); /* 0x324b6: vldr s6, [r10, #4] */
    s2 = *(float *)(r12 + (4)); /* 0x324ba: vldr s2, [r12, #4] */
    s3 = (s1 * s3); /* 0x324be: vmul.f32 s3, s1, s3 */
    s5 = *(float *)(r10 + (8)); /* 0x324c2: vldr s5, [r10, #8] */
    s0 = *(float *)(r12 + (8)); /* 0x324c6: vldr s0, [r12, #8] */
    s10 = *(float *)(r11 + (4)); /* 0x324ca: vldr s10, [r11, #4] */
    s3 = s3 + (s2 * s6); /* 0x324ce: vmla.f32 s3, s2, s6 */
    s4 = *(float *)(r0 + (4)); /* 0x324d2: vldr s4, [r0, #4] */
    s8 = *(float *)(r0 + (8)); /* 0x324d6: vldr s8, [r0, #8] */
    s9 = *(float *)(r11 + (8)); /* 0x324da: vldr s9, [r11, #8] */
    s7 = *(float *)(r11 + (0)); /* 0x324de: vldr s7, [r11] */
    s3 = s3 + (s0 * s5); /* 0x324e2: vmla.f32 s3, s0, s5 */
    s3 = s3 - (s4 * s10); /* 0x324e6: vmls.f32 s3, s4, s10 */
    s3 = s3 - (s8 * s9); /* 0x324ea: vmls.f32 s3, s8, s9 */
    s0 = (s3 / s7); /* 0x324ee: vdiv.f32 s0, s3, s7 */
    *(float *)(r0 + (0)) = s0; /* 0x324f2: vstr s0, [r0] */
    *(float *)(r12 + (8)) = s2; /* 0x324f6: vstr s2, [r12, #8] */
    *(float *)(r12 + (4)) = s1; /* 0x324fa: vstr s1, [r12, #4] */
    *(float *)(r0 + (8)) = s4; /* 0x324fe: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x32502: vstr s0, [r0, #4] */
    s1 = *(float *)(r6 + (52)); /* 0x32506: vldr s1, [r6, #52] */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x3250a: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3250e: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L3259e; } /* 0x32512: bne 0x3259e */
    r1 = r0 + (0x2c); /* 0x32514: add.w r1, r0, #0x2c */
    r2 = r0 + (0xc); /* 0x32518: add.w r2, r0, #0xc */
    *(float *)(r1 + (0)) = s0; /* 0x3251c: vstr s0, [r1] */
    s1 = *(float *)(r2 + (0)); /* 0x32520: vldr s1, [r2] */
    s14 = *(float *)(r2 + (4)); /* 0x32524: vldr s14, [r2, #4] */
    s4 = *(float *)(r1 + (4)); /* 0x32528: vldr s4, [r1, #4] */
    s1 = (s0 * s1); /* 0x3252c: vmul.f32 s1, s0, s1 */
    s13 = *(float *)(r2 + (8)); /* 0x32530: vldr s13, [r2, #8] */
    s5 = *(float *)(r1 + (8)); /* 0x32534: vldr s5, [r1, #8] */
    s12 = *(float *)(r2 + (12)); /* 0x32538: vldr s12, [r2, #12] */
    s1 = s1 + (s4 * s14); /* 0x3253c: vmla.f32 s1, s4, s14 */
    s11 = *(float *)(r1 + (12)); /* 0x32540: vldr s11, [r1, #12] */
    flags_add(r0, 0x3c, &n, &z, &c, &v); r0 = r0 + (0x3c); /* 0x32544: adds r0, #0x3c */
    r3 = r0 - (0x20); /* 0x32546: sub.w r3, r0, #0x20 */
    s3 = *(float *)(r0 + (4)); /* 0x3254a: vldr s3, [r0, #4] */
    s10 = *(float *)(r3 + (4)); /* 0x3254e: vldr s10, [r3, #4] */
    s1 = s1 + (s5 * s13); /* 0x32552: vmla.f32 s1, s5, s13 */
    s9 = *(float *)(r3 + (8)); /* 0x32556: vldr s9, [r3, #8] */
    s6 = *(float *)(r0 + (8)); /* 0x3255a: vldr s6, [r0, #8] */
    s2 = *(float *)(r0 + (12)); /* 0x3255e: vldr s2, [r0, #12] */
    s8 = *(float *)(r3 + (12)); /* 0x32562: vldr s8, [r3, #12] */
    s7 = *(float *)(r3 + (0)); /* 0x32566: vldr s7, [r3] */
    s1 = s1 + (s11 * s12); /* 0x3256a: vmla.f32 s1, s11, s12 */
    s1 = s1 - (s3 * s10); /* 0x3256e: vmls.f32 s1, s3, s10 */
    s1 = s1 - (s6 * s9); /* 0x32572: vmls.f32 s1, s6, s9 */
    s1 = s1 - (s2 * s8); /* 0x32576: vmls.f32 s1, s2, s8 */
    s2 = (s1 / s7); /* 0x3257a: vdiv.f32 s2, s1, s7 */
    *(float *)(r0 + (0)) = s2; /* 0x3257e: vstr s2, [r0] */
    *(float *)(r1 + (12)) = s5; /* 0x32582: vstr s5, [r1, #12] */
    *(float *)(r1 + (8)) = s4; /* 0x32586: vstr s4, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x3258a: vstr s0, [r1, #4] */
    *(float *)(r0 + (12)) = s6; /* 0x3258e: vstr s6, [r0, #12] */
    *(float *)(r0 + (8)) = s3; /* 0x32592: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x32596: vstr s2, [r0, #4] */
    s0 = s2; /* 0x3259a: vmov.f32 s0, s2 */
L3259e: s24 = 6.000000e+00f; /* 0x3259e: vmov.f32 s24, #6.000000e+00 */
    s1 = *(float *)(r6 + (44)); /* 0x325a2: vldr s1, [r6, #44] */
    s0 = (s0 * s24); /* 0x325a6: vmul.f32 s0, s0, s24 */
    r1 = (uintptr_t)((uint8_t *)state + 324); /* 0x325aa: ldr r1, [pc, #0x1b0] */
    r10 = (uintptr_t)((uint8_t *)state + 72); /* 0x325ac: ldr.w r10, [pc, #0x1b0] */
    r11 = r1 - (0xc); /* 0x325b0: sub.w r11, r1, #0xc */
    s0 = (s0 * s1); /* 0x325b4: vmul.f32 s0, s0, s1 */
    r0 = r1 + (0xc); /* 0x325b8: add.w r0, r1, #0xc */
    r2 = r0 + (0xfc); /* 0x325bc: add.w r2, r0, #0xfc */
    *(float *)(r1 + (0)) = s0; /* 0x325c0: vstr s0, [r1] */
    s1 = *(float *)(r11 + (0)); /* 0x325c4: vldr s1, [r11] */
    s6 = *(float *)(r11 + (4)); /* 0x325c8: vldr s6, [r11, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x325cc: vldr s2, [r1, #4] */
    s1 = (s0 * s1); /* 0x325d0: vmul.f32 s1, s0, s1 */
    s5 = *(float *)(r11 + (8)); /* 0x325d4: vldr s5, [r11, #8] */
    s3 = *(float *)(r1 + (8)); /* 0x325d8: vldr s3, [r1, #8] */
    s9 = *(float *)(r10 + (0)); /* 0x325dc: vldr s9, [r10] */
    s1 = s1 + (s2 * s6); /* 0x325e0: vmla.f32 s1, s2, s6 */
    s4 = *(float *)(r0 + (4)); /* 0x325e4: vldr s4, [r0, #4] */
    s8 = *(float *)(r10 + (4)); /* 0x325e8: vldr s8, [r10, #4] */
    s7 = *(float *)(r0 + (8)); /* 0x325ec: vldr s7, [r0, #8] */
    r4 = r0 + (0xf0); /* 0x325f0: add.w r4, r0, #0xf0 */
    r3 = r0 + (0x108); /* 0x325f4: add.w r3, r0, #0x108 */
    s1 = s1 + (s3 * s5); /* 0x325f8: vmla.f32 s1, s3, s5 */
    r12 = r10 + (0x30); /* 0x325fc: add.w r12, r10, #0x30 */
    s25 = 1.000000e+00f; /* 0x32600: vmov.f32 s25, #1.000000e+00 */
    s1 = s1 - (s4 * s9); /* 0x32604: vmls.f32 s1, s4, s9 */
    s1 = s1 - (s7 * s8); /* 0x32608: vmls.f32 s1, s7, s8 */
    *(float *)(r0 + (0)) = s1; /* 0x3260c: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s2; /* 0x32610: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x32614: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s4; /* 0x32618: vstr s4, [r0, #8] */
    s3 = __builtin_fabsf(s1); /* 0x3261c: vabs.f32 s3, s1 */
    *(float *)(r0 + (4)) = s1; /* 0x32620: vstr s1, [r0, #4] */
    *(float *)(r2 + (0)) = s3; /* 0x32624: vstr s3, [r2] */
    s2 = *(float *)(r4 + (0)); /* 0x32628: vldr s2, [r4] */
    s5 = *(float *)(r4 + (4)); /* 0x3262c: vldr s5, [r4, #4] */
    s0 = *(float *)(r2 + (4)); /* 0x32630: vldr s0, [r2, #4] */
    s2 = (s3 * s2); /* 0x32634: vmul.f32 s2, s3, s2 */
    s10 = *(float *)(r4 + (8)); /* 0x32638: vldr s10, [r4, #8] */
    s9 = *(float *)(r2 + (8)); /* 0x3263c: vldr s9, [r2, #8] */
    s8 = *(float *)(r12 + (0)); /* 0x32640: vldr s8, [r12] */
    s2 = s2 + (s0 * s5); /* 0x32644: vmla.f32 s2, s0, s5 */
    s4 = *(float *)(r3 + (4)); /* 0x32648: vldr s4, [r3, #4] */
    s7 = *(float *)(r12 + (4)); /* 0x3264c: vldr s7, [r12, #4] */
    s6 = *(float *)(r3 + (8)); /* 0x32650: vldr s6, [r3, #8] */
    s5 = 5.000000e+00f; /* 0x32654: vmov.f32 s5, #5.000000e+00 */
    s2 = s2 + (s9 * s10); /* 0x32658: vmla.f32 s2, s9, s10 */
    s2 = s2 - (s4 * s8); /* 0x3265c: vmls.f32 s2, s4, s8 */
    s2 = s2 - (s6 * s7); /* 0x32660: vmls.f32 s2, s6, s7 */
    *(float *)(r3 + (0)) = s2; /* 0x32664: vstr s2, [r3] */
    *(float *)(r2 + (8)) = s0; /* 0x32668: vstr s0, [r2, #8] */
    *(float *)(r2 + (4)) = s3; /* 0x3266c: vstr s3, [r2, #4] */
    *(float *)(r3 + (8)) = s4; /* 0x32670: vstr s4, [r3, #8] */
    *(float *)(r3 + (4)) = s2; /* 0x32674: vstr s2, [r3, #4] */
    *(float *)(r6 + (0)) = s1; /* 0x32678: vstr s1, [r6] */
    s0 = *(float *)(r6 + (4)); /* 0x3267c: vldr s0, [r6, #4] */
    s3 = 3.000000e+00f; /* 0x32680: vmov.f32 s3, #3.000000e+00 */
    s4 = 2.000000e+00f; /* 0x32684: vmov.f32 s4, #2.000000e+00 */
    s23 = 0x1.99999a0000000p-4f; /* 0x32688: vldr s23, [pc, #216] */
    s24 = s24 + (s2 * s5); /* 0x3268c: vmla.f32 s24, s2, s5 */
    s2 = (s1 - s0); /* 0x32690: vsub.f32 s2, s1, s0 */
    s1 = s25; /* 0x32694: vmov.f32 s1, s25 */
    s28 = s0; /* 0x32698: vmov.f32 s28, s0 */
    s18 = s0; /* 0x3269c: vmov.f32 s18, s0 */
    r1 = 0x3dcccccdu; /* 0x326a0: ldr r1, [pc, #0xc4] */
    s1 = s1 + (s24 * s3); /* 0x326a2: vmla.f32 s1, s24, s3 */
    s29 = (s25 / s1); /* 0x326a6: vdiv.f32 s29, s25, s1 */
    s1 = (s2 / s3); /* 0x326aa: vdiv.f32 s1, s2, s3 */
    r0 = to_bits(s29); /* 0x326ae: vmov r0, s29 */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x326b2: cmp r0, r1 */
    s28 = s28 + (s1 * s4); /* 0x326b4: vmla.f32 s28, s1, s4 */
    s18 = s18 + (s1 * s3); /* 0x326b8: vmla.f32 s18, s1, s3 */
    s27 = (s0 + s1); /* 0x326bc: vadd.f32 s27, s0, s1 */
    ; /* 0x326c0: it lt */
    if (n != v) { s29 = s23; } /* 0x326c2: vmovlt.f32 s29, s23 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x326c6: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x326ca: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L326e2; } /* 0x326ce: ble 0x326e2 */
    s0 = -(s24 * s0); /* 0x326d0: vnmul.f32 s0, s24, s0 */
    s0 = stock_drive_exp(s0); /* 0x326d4: bl 0x307a0 */
    s0 = (s25 - s0); /* 0x326d8: vsub.f32 s0, s25, s0 */
    s0 = (s0 * s23); /* 0x326dc: vmul.f32 s0, s0, s23 */
    goto L326f2; /* 0x326e0: b 0x326f2 */
L326e2: s0 = (s0 * s24); /* 0x326e2: vmul.f32 s0, s0, s24 */
    s0 = stock_drive_exp(s0); /* 0x326e6: bl 0x307a0 */
    s0 = (s25 - s0); /* 0x326ea: vsub.f32 s0, s25, s0 */
    s0 = -(s23 * s0); /* 0x326ee: vnmul.f32 s0, s23, s0 */
L326f2: fn = (s27 < 0.0f); fz = (s27 == 0.0f); fv = (s27 != s27 || 0.0f != 0.0f); fc = !fn; /* 0x326f2: vcmpe.f32 s27, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x326f6: vmrs APSR_nzcv, fpscr */
    s26 = (s0 * s29); /* 0x326fa: vmul.f32 s26, s0, s29 */
    if (z || n != v) { goto L32712; } /* 0x326fe: ble 0x32712 */
    s0 = -(s24 * s27); /* 0x32700: vnmul.f32 s0, s24, s27 */
    s0 = stock_drive_exp(s0); /* 0x32704: bl 0x307a0 */
    s0 = (s25 - s0); /* 0x32708: vsub.f32 s0, s25, s0 */
    s0 = (s0 * s23); /* 0x3270c: vmul.f32 s0, s0, s23 */
    goto L32722; /* 0x32710: b 0x32722 */
L32712: s0 = (s27 * s24); /* 0x32712: vmul.f32 s0, s27, s24 */
    s0 = stock_drive_exp(s0); /* 0x32716: bl 0x307a0 */
    s0 = (s25 - s0); /* 0x3271a: vsub.f32 s0, s25, s0 */
    s0 = -(s23 * s0); /* 0x3271e: vnmul.f32 s0, s23, s0 */
L32722: fn = (s28 < 0.0f); fz = (s28 == 0.0f); fv = (s28 != s28 || 0.0f != 0.0f); fc = !fn; /* 0x32722: vcmpe.f32 s28, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32726: vmrs APSR_nzcv, fpscr */
    s27 = (s0 * s29); /* 0x3272a: vmul.f32 s27, s0, s29 */
    if (z || n != v) { goto L3276c; } /* 0x3272e: ble 0x3276c */
    s0 = -(s24 * s28); /* 0x32730: vnmul.f32 s0, s24, s28 */
    s0 = stock_drive_exp(s0); /* 0x32734: bl 0x307a0 */
    s0 = (s25 - s0); /* 0x32738: vsub.f32 s0, s25, s0 */
    s0 = (s0 * s23); /* 0x3273c: vmul.f32 s0, s0, s23 */
    goto L3277c; /* 0x32740: b 0x3277c */
L3276c: s0 = (s28 * s24); /* 0x3276c: vmul.f32 s0, s28, s24 */
    s0 = stock_drive_exp(s0); /* 0x32770: bl 0x307a0 */
    s0 = (s25 - s0); /* 0x32774: vsub.f32 s0, s25, s0 */
    s0 = -(s23 * s0); /* 0x32778: vnmul.f32 s0, s23, s0 */
L3277c: fn = (s18 < 0.0f); fz = (s18 == 0.0f); fv = (s18 != s18 || 0.0f != 0.0f); fc = !fn; /* 0x3277c: vcmpe.f32 s18, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32780: vmrs APSR_nzcv, fpscr */
    s28 = (s0 * s29); /* 0x32784: vmul.f32 s28, s0, s29 */
    if (z || n != v) { goto L3279c; } /* 0x32788: ble 0x3279c */
    s0 = -(s24 * s18); /* 0x3278a: vnmul.f32 s0, s24, s18 */
    s0 = stock_drive_exp(s0); /* 0x3278e: bl 0x307a0 */
    s0 = (s25 - s0); /* 0x32792: vsub.f32 s0, s25, s0 */
    s0 = (s0 * s23); /* 0x32796: vmul.f32 s0, s0, s23 */
    goto L327ac; /* 0x3279a: b 0x327ac */
L3279c: s0 = (s18 * s24); /* 0x3279c: vmul.f32 s0, s18, s24 */
    s0 = stock_drive_exp(s0); /* 0x327a0: bl 0x307a0 */
    s0 = (s25 - s0); /* 0x327a4: vsub.f32 s0, s25, s0 */
    s0 = -(s23 * s0); /* 0x327a8: vnmul.f32 s0, s23, s0 */
L327ac: r1 = (uintptr_t)((uint8_t *)state + 612); /* 0x327ac: ldr r1, [pc, #0x2c4] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x327ae: movs r2, #0x90 */
    s18 = s16; /* 0x327b0: vmov.f32 s18, s16 */
    r4 = r1; /* 0x327b4: mov r4, r1 */
    s23 = (s0 * s29); /* 0x327b6: vmul.f32 s23, s0, s29 */
    r0 = r4 + (0x10); /* 0x327ba: add.w r0, r4, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x327be: bl 0x300b2 */
    *(float *)(r4 + (12)) = s26; /* 0x327c2: vstr s26, [r4, #12] */
    *(float *)(r4 + (8)) = s27; /* 0x327c6: vstr s27, [r4, #8] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 2052); /* 0x327ca: ldr r3, [pc, #0x2ac] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x327cc: movs r0, #0x27 */
    *(float *)(r4 + (4)) = s28; /* 0x327ce: vstr s28, [r4, #4] */
    *(float *)(r4 + (0)) = s23; /* 0x327d2: vstr s23, [r4] */
    ; /* 0x327d6: nop  */
L327d8: r2 = r3 + (((uint32_t)r0 << 2)); /* 0x327d8: add.w r2, r3, r0, lsl #2 */
    r1 = r4 + (((uint32_t)r0 << 2)); /* 0x327dc: add.w r1, r4, r0, lsl #2 */
    s2 = *(float *)(r2 + (0)); /* 0x327e0: vldr s2, [r2] */
    s3 = *(float *)(r1 + (0)); /* 0x327e4: vldr s3, [r1] */
    s0 = *(float *)(r2 + (-4)); /* 0x327e8: vldr s0, [r2, #-4] */
    s1 = *(float *)(r1 + (-4)); /* 0x327ec: vldr s1, [r1, #-4] */
    s18 = s18 + (s2 * s3); /* 0x327f0: vmla.f32 s18, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x327f4: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x327f6: cmp.w r0, #0xffffffff */
    s18 = s18 + (s0 * s1); /* 0x327fa: vmla.f32 s18, s0, s1 */
    if (!z && n == v) { goto L327d8; } /* 0x327fe: bgt 0x327d8 */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x32800: ldr r1, [pc, #0x27c] */
    r0 = (uintptr_t)((uint8_t *)state + 372); /* 0x32802: ldr r0, [pc, #0x278] */
    s0 = *(float *)(r6 + (0)); /* 0x32804: vldr s0, [r6] */
    r2 = r0 - (0x18); /* 0x32808: sub.w r2, r0, #0x18 */
    *(float *)(r1 + (4)) = s0; /* 0x3280c: vstr s0, [r1, #4] */
    *(float *)(r0 + (0)) = s18; /* 0x32810: vstr s18, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x32814: vldr s0, [r2] */
    s3 = *(float *)(r2 + (4)); /* 0x32818: vldr s3, [r2, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x3281c: vldr s2, [r0, #4] */
    s1 = (s18 * s0); /* 0x32820: vmul.f32 s1, s18, s0 */
    s4 = *(float *)(r2 + (8)); /* 0x32824: vldr s4, [r2, #8] */
    s0 = *(float *)(r0 + (8)); /* 0x32828: vldr s0, [r0, #8] */
    r1 = r0 + (0xc); /* 0x3282c: add.w r1, r0, #0xc */
    s1 = s1 + (s2 * s3); /* 0x32830: vmla.f32 s1, s2, s3 */
    r2 = r0 - (0xc); /* 0x32834: sub.w r2, r0, #0xc */
    s3 = *(float *)(r1 + (4)); /* 0x32838: vldr s3, [r1, #4] */
    s5 = *(float *)(r2 + (4)); /* 0x3283c: vldr s5, [r2, #4] */
    s1 = s1 + (s0 * s4); /* 0x32840: vmla.f32 s1, s0, s4 */
    s0 = *(float *)(r1 + (8)); /* 0x32844: vldr s0, [r1, #8] */
    s4 = *(float *)(r2 + (8)); /* 0x32848: vldr s4, [r2, #8] */
    s1 = s1 - (s3 * s5); /* 0x3284c: vmls.f32 s1, s3, s5 */
    s5 = *(float *)(r2 + (0)); /* 0x32850: vldr s5, [r2] */
    s1 = s1 - (s0 * s4); /* 0x32854: vmls.f32 s1, s0, s4 */
    s0 = (s1 / s5); /* 0x32858: vdiv.f32 s0, s1, s5 */
    *(float *)(r1 + (0)) = s0; /* 0x3285c: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s2; /* 0x32860: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s18; /* 0x32864: vstr s18, [r0, #4] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x32868: adds r0, #0x24 */
    *(float *)(r1 + (8)) = s3; /* 0x3286a: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x3286e: vstr s0, [r1, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x32872: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x32876: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x32878: vldr s1, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x3287c: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x32880: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x32882: vmul.f32 s1, s0, s1 */
    s3 = *(float *)(r0 + (4)); /* 0x32886: vldr s3, [r0, #4] */
    s6 = *(float *)(r0 + (8)); /* 0x3288a: vldr s6, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3288e: subs r0, #0xc */
    s1 = s1 + (s3 * s2); /* 0x32890: vmla.f32 s1, s3, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x32894: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 80); /* 0x32898: ldr r0, [pc, #0x1e8] */
    s4 = *(float *)(r0 + (0)); /* 0x3289a: vldr s4, [r0] */
    s1 = s1 + (s6 * s5); /* 0x3289e: vmla.f32 s1, s6, s5 */
    r0 = r1 + (0x24); /* 0x328a2: add.w r0, r1, #0x24 */
    flags_add(r1, 0x30, &n, &z, &c, &v); r1 = r1 + (0x30); /* 0x328a6: adds r1, #0x30 */
    s2 = *(float *)(r0 + (4)); /* 0x328a8: vldr s2, [r0, #4] */
    s5 = *(float *)(r0 + (8)); /* 0x328ac: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 80); /* 0x328b0: ldr r0, [pc, #0x1d0] */
    s1 = s1 - (s2 * s4); /* 0x328b2: vmls.f32 s1, s2, s4 */
    s6 = *(float *)(r0 + (4)); /* 0x328b6: vldr s6, [r0, #4] */
    r0 = r1 - (0xc); /* 0x328ba: sub.w r0, r1, #0xc */
    s1 = s1 - (s5 * s6); /* 0x328be: vmls.f32 s1, s5, s6 */
    *(float *)(r0 + (0)) = s1; /* 0x328c2: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x328c6: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x328c8: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x328cc: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x328d0: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x328d2: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x328d6: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x328da: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x328dc: vstr s1, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x328e0: vldr s0, [r1] */
    s2 = *(float *)(r1 + (4)); /* 0x328e4: vldr s2, [r1, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x328e8: vldr s3, [r0, #4] */
    s0 = (s1 * s0); /* 0x328ec: vmul.f32 s0, s1, s0 */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x328f0: adds r0, #0xc */
    s5 = *(float *)(r1 + (8)); /* 0x328f2: vldr s5, [r1, #8] */
    r1 = r0 - (0xc); /* 0x328f6: sub.w r1, r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x328fa: vmla.f32 s0, s3, s2 */
    s4 = *(float *)(r1 + (8)); /* 0x328fe: vldr s4, [r1, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 88); /* 0x32902: ldr r1, [pc, #0x184] */
    s2 = *(float *)(r0 + (4)); /* 0x32904: vldr s2, [r0, #4] */
    s6 = *(float *)(r1 + (0)); /* 0x32908: vldr s6, [r1] */
    s0 = s0 + (s4 * s5); /* 0x3290c: vmla.f32 s0, s4, s5 */
    s4 = *(float *)(r0 + (8)); /* 0x32910: vldr s4, [r0, #8] */
    s5 = *(float *)(r1 + (4)); /* 0x32914: vldr s5, [r1, #4] */
    r2 = r0 - (0xc); /* 0x32918: sub.w r2, r0, #0xc */
    r1 = r0 + (0x18); /* 0x3291c: add.w r1, r0, #0x18 */
    r3 = r0 + (0xc); /* 0x32920: add.w r3, r0, #0xc */
    s0 = s0 - (s2 * s6); /* 0x32924: vmls.f32 s0, s2, s6 */
    s0 = s0 - (s4 * s5); /* 0x32928: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x3292c: vstr s0, [r0] */
    *(float *)(r2 + (8)) = s3; /* 0x32930: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x32934: vstr s1, [r2, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x32938: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x3293c: vstr s0, [r0, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x32940: vstr s0, [r1] */
    s1 = *(float *)(r3 + (0)); /* 0x32944: vldr s1, [r3] */
    s2 = *(float *)(r3 + (4)); /* 0x32948: vldr s2, [r3, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x3294c: vldr s3, [r1, #4] */
    s1 = (s0 * s1); /* 0x32950: vmul.f32 s1, s0, s1 */
    s5 = *(float *)(r3 + (8)); /* 0x32954: vldr s5, [r3, #8] */
    s4 = *(float *)(r1 + (8)); /* 0x32958: vldr s4, [r1, #8] */
    r2 = r0 + (0x24); /* 0x3295c: add.w r2, r0, #0x24 */
    r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x32960: ldr r0, [pc, #0x128] */
    s1 = s1 + (s3 * s2); /* 0x32962: vmla.f32 s1, s3, s2 */
    s2 = *(float *)(r2 + (4)); /* 0x32966: vldr s2, [r2, #4] */
    s6 = *(float *)(r0 + (0)); /* 0x3296a: vldr s6, [r0] */
    s1 = s1 + (s4 * s5); /* 0x3296e: vmla.f32 s1, s4, s5 */
    s4 = *(float *)(r2 + (8)); /* 0x32972: vldr s4, [r2, #8] */
    s5 = *(float *)(r0 + (4)); /* 0x32976: vldr s5, [r0, #4] */
    r0 = r1 + (0x24); /* 0x3297a: add.w r0, r1, #0x24 */
    r3 = r0 - (0xc); /* 0x3297e: sub.w r3, r0, #0xc */
    s1 = s1 - (s2 * s6); /* 0x32982: vmls.f32 s1, s2, s6 */
    s1 = s1 - (s4 * s5); /* 0x32986: vmls.f32 s1, s4, s5 */
    *(float *)(r2 + (0)) = s1; /* 0x3298a: vstr s1, [r2] */
    *(float *)(r1 + (8)) = s3; /* 0x3298e: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x32992: vstr s0, [r1, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x32996: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x3299a: vstr s1, [r2, #4] */
    *(float *)(r0 + (0)) = s1; /* 0x3299e: vstr s1, [r0] */
    s0 = *(float *)(r3 + (0)); /* 0x329a2: vldr s0, [r3] */
    s3 = *(float *)(r3 + (4)); /* 0x329a6: vldr s3, [r3, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x329aa: vldr s2, [r0, #4] */
    s0 = (s1 * s0); /* 0x329ae: vmul.f32 s0, s1, s0 */
    s5 = *(float *)(r3 + (8)); /* 0x329b2: vldr s5, [r3, #8] */
    s4 = *(float *)(r0 + (8)); /* 0x329b6: vldr s4, [r0, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 104); /* 0x329ba: ldr r2, [pc, #0xd4] */
    r1 = r0 + (0xc); /* 0x329bc: add.w r1, r0, #0xc */
    s0 = s0 + (s2 * s3); /* 0x329c0: vmla.f32 s0, s2, s3 */
    s3 = *(float *)(r1 + (4)); /* 0x329c4: vldr s3, [r1, #4] */
    s6 = *(float *)(r2 + (0)); /* 0x329c8: vldr s6, [r2] */
    r3 = r0 + (0x18); /* 0x329cc: add.w r3, r0, #0x18 */
    s0 = s0 + (s4 * s5); /* 0x329d0: vmla.f32 s0, s4, s5 */
    s5 = *(float *)(r2 + (4)); /* 0x329d4: vldr s5, [r2, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x329d8: vldr s4, [r1, #8] */
    r2 = r0 + (0x24); /* 0x329dc: add.w r2, r0, #0x24 */
    s0 = s0 - (s3 * s6); /* 0x329e0: vmls.f32 s0, s3, s6 */
    s0 = s0 - (s4 * s5); /* 0x329e4: vmls.f32 s0, s4, s5 */
    *(float *)(r1 + (0)) = s0; /* 0x329e8: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s2; /* 0x329ec: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x329f0: vstr s1, [r0, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x329f4: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x329f8: vstr s0, [r1, #4] */
    *(float *)(r2 + (0)) = s0; /* 0x329fc: vstr s0, [r2] */
    s1 = *(float *)(r3 + (0)); /* 0x32a00: vldr s1, [r3] */
    s2 = *(float *)(r3 + (4)); /* 0x32a04: vldr s2, [r3, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x32a08: vldr s3, [r2, #4] */
    s1 = (s0 * s1); /* 0x32a0c: vmul.f32 s1, s0, s1 */
    s5 = *(float *)(r3 + (8)); /* 0x32a10: vldr s5, [r3, #8] */
    s4 = *(float *)(r2 + (8)); /* 0x32a14: vldr s4, [r2, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 112); /* 0x32a18: ldr r1, [pc, #0x78] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x32a1a: adds r0, #0x30 */
    s1 = s1 + (s3 * s2); /* 0x32a1c: vmla.f32 s1, s3, s2 */
    s2 = *(float *)(r0 + (8)); /* 0x32a20: vldr s2, [r0, #8] */
    s6 = *(float *)(r1 + (0)); /* 0x32a24: vldr s6, [r1] */
    s1 = s1 + (s4 * s5); /* 0x32a28: vmla.f32 s1, s4, s5 */
    s5 = *(float *)(r1 + (4)); /* 0x32a2c: vldr s5, [r1, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x32a30: vldr s4, [r0, #4] */
    s1 = s1 - (s4 * s6); /* 0x32a34: vmls.f32 s1, s4, s6 */
    s6 = 0x1.1800000000000p+6f; /* 0x32a38: vldr s6, [pc, #92] */
    s1 = s1 - (s2 * s5); /* 0x32a3c: vmls.f32 s1, s2, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x32a40: vstr s1, [r0] */
    *(float *)(r2 + (8)) = s3; /* 0x32a44: vstr s3, [r2, #8] */
    s2 = (s1 * s6); /* 0x32a48: vmul.f32 s2, s1, s6 */
    *(float *)(r2 + (4)) = s0; /* 0x32a4c: vstr s0, [r2, #4] */
    *(float *)(r0 + (8)) = s4; /* 0x32a50: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x32a54: vstr s1, [r0, #4] */
    *(float *)(r7 + (0)) = s2; /* 0x32a58: vstr s2, [r7] */
    *(float *)(r7 + (4)) = s2; /* 0x32a5c: vstr s2, [r7, #4] */
L32a60: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x32a60: adds r5, r5, #0x2 */
    flags_sub(r5, r8, &n, &z, &c, &v); /* 0x32a62: cmp r5, r8 */
    if (n != v) { goto L31f52; } /* 0x32a64: blt.w 0x31f52 */
    ; /* 0x32a68: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x32a6e: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
