/* C transcription of Marshell45Plus. Stock AMP SHA-256: 7ec703b49e10204a822c7f3c38e9054b2b20579ce2ab8880f8d055ed2f3e8cf8 */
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
    ; /* 0x32020: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    s1 = 0x1.3333340000000p-4f; /* 0x32024: vldr s1, [pc, #436] */
    s5 = 0x1.0c653e0000000p-6f; /* 0x32028: vldr s5, [pc, #436] */
    s7 = 0x1.a7da0e0000000p-7f; /* 0x3202c: vldr s7, [pc, #436] */
    s2 = 0x1.3dbd660000000p-5f; /* 0x32030: vldr s2, [pc, #436] */
    s17 = 0x1.03c9fa0000000p-6f; /* 0x32034: vldr s17, [pc, #436] */
    s19 = 0x1.6103e20000000p-5f; /* 0x32038: vldr s19, [pc, #436] */
    s22 = 0x1.7a7a040000000p-7f; /* 0x3203c: vldr s22, [pc, #436] */
    s18 = 0x1.ac45220000000p-6f; /* 0x32040: vldr s18, [pc, #436] */
    s20 = 0x1.37d20c0000000p-4f; /* 0x32044: vldr s20, [pc, #436] */
    s21 = 0x1.2e88500000000p-4f; /* 0x32048: vldr s21, [pc, #436] */
    s23 = 0x1.871e380000000p-6f; /* 0x3204c: vldr s23, [pc, #436] */
    s11 = 0x1.3eaeba0000000p-1f; /* 0x32050: vldr s11, [pc, #436] */
    s13 = 0x1.b71cda0000000p+0f; /* 0x32054: vldr s13, [pc, #436] */
    s15 = 0x1.9033a40000000p+0f; /* 0x32058: vldr s15, [pc, #436] */
    s16 = 0x1.e1b8820000000p-2f; /* 0x3205c: vldr s16, [pc, #436] */
    s14 = 3.000000e+00f; /* 0x32060: vmov.f32 s14, #3.000000e+00 */
    s24 = 0x1.2f31900000000p+0f; /* 0x32064: vldr s24, [pc, #432] */
    s3 = 0x1.27c8e80000000p-5f; /* 0x32068: vldr s3, [pc, #432] */
    s27 = 0x1.6867380000000p+1f; /* 0x3206c: vldr s27, [pc, #432] */
    s4 = 0x1.2f1fa60000000p-7f; /* 0x32070: vldr s4, [pc, #432] */
    s25 = 0x1.b538c60000000p-7f; /* 0x32074: vldr s25, [pc, #432] */
    s26 = 0x1.9727d40000000p+1f; /* 0x32078: vldr s26, [pc, #432] */
    s28 = 0x1.0642a00000000p-5f; /* 0x3207c: vldr s28, [pc, #432] */
    s29 = 0x1.a360a20000000p-1f; /* 0x32080: vldr s29, [pc, #432] */
    s12 = 0x1.99999a0000000p-6f; /* 0x32084: vldr s12, [pc, #432] */
    s6 = 0x1.fde45c0000000p-7f; /* 0x32088: vldr s6, [pc, #432] */
    s8 = 0x1.5f4a480000000p-5f; /* 0x3208c: vldr s8, [pc, #432] */
    s9 = 0x1.40294a0000000p-5f; /* 0x32090: vldr s9, [pc, #432] */
    s30 = 0x1.8160680000000p-7f; /* 0x32094: vldr s30, [pc, #432] */
    s31 = 0x1.ad6eca0000000p-12f; /* 0x32098: vldr s31, [pc, #432] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x3209c: ldr r0, [pc, #0x1b0] */
    s0 = *(float *)(r0 + (36)); /* 0x3209e: vldr s0, [r0, #36] */
    s10 = (s0 * s1); /* 0x320a2: vmul.f32 s10, s0, s1 */
    s1 = *(float *)(r0 + (28)); /* 0x320a6: vldr s1, [r0, #28] */
    s3 = (s0 * s3); /* 0x320aa: vmul.f32 s3, s0, s3 */
    s2 = (s0 * s2); /* 0x320ae: vmul.f32 s2, s0, s2 */
    s24 = (s1 * s24); /* 0x320b2: vmul.f32 s24, s1, s24 */
    s27 = (s1 * s27); /* 0x320b6: vmul.f32 s27, s1, s27 */
    s3 = s3 - (s1 * s26); /* 0x320ba: vmls.f32 s3, s1, s26 */
    s2 = s2 - (s1 * s5); /* 0x320be: vmls.f32 s2, s1, s5 */
    s24 = s24 - (s0 * s25); /* 0x320c2: vmls.f32 s24, s0, s25 */
    s25 = *(float *)(r0 + (44)); /* 0x320c6: vldr s25, [r0, #44] */
    s27 = s27 - (s0 * s28); /* 0x320ca: vmls.f32 s27, s0, s28 */
    s4 = (s0 * s4); /* 0x320ce: vmul.f32 s4, s0, s4 */
    s26 = (s10 * s25); /* 0x320d2: vmul.f32 s26, s10, s25 */
    s11 = (s1 * s11); /* 0x320d6: vmul.f32 s11, s1, s11 */
    s2 = s2 + (s25 * s21); /* 0x320da: vmla.f32 s2, s25, s21 */
    s4 = s4 - (s1 * s29); /* 0x320de: vmls.f32 s4, s1, s29 */
    s26 = s26 - (s0 * s19); /* 0x320e2: vmls.f32 s26, s0, s19 */
    s19 = (s1 * s7); /* 0x320e6: vmul.f32 s19, s1, s7 */
    s24 = s24 + (s11 * s0); /* 0x320ea: vmla.f32 s24, s11, s0 */
    s14 = (s1 * s14); /* 0x320ee: vmul.f32 s14, s1, s14 */
    s12 = (s0 * s12); /* 0x320f2: vmul.f32 s12, s0, s12 */
    s19 = s19 - (s0 * s22); /* 0x320f6: vmls.f32 s19, s0, s22 */
    s26 = s26 - (s25 * s20); /* 0x320fa: vmls.f32 s26, s25, s20 */
    s20 = (s1 * s5); /* 0x320fe: vmul.f32 s20, s1, s5 */
    s5 = (s1 * s13); /* 0x32102: vmul.f32 s5, s1, s13 */
    s13 = (s1 * s15); /* 0x32106: vmul.f32 s13, s1, s15 */
    s15 = (s1 * s16); /* 0x3210a: vmul.f32 s15, s1, s16 */
    s20 = s20 + (s0 * s17); /* 0x3210e: vmla.f32 s20, s0, s17 */
    s26 = s26 - (s5 * s0); /* 0x32112: vmls.f32 s26, s5, s0 */
    s3 = s3 - (s5 * s0); /* 0x32116: vmls.f32 s3, s5, s0 */
    s19 = s19 - (s25 * s23); /* 0x3211a: vmls.f32 s19, s25, s23 */
    s27 = s27 + (s13 * s0); /* 0x3211e: vmla.f32 s27, s13, s0 */
    s5 = (s0 * s0); /* 0x32122: vmul.f32 s5, s0, s0 */
    s20 = s20 + (s25 * s18); /* 0x32126: vmla.f32 s20, s25, s18 */
    s4 = s4 - (s15 * s0); /* 0x3212a: vmls.f32 s4, s15, s0 */
    s2 = s2 + (s13 * s0); /* 0x3212e: vmla.f32 s2, s13, s0 */
    s19 = s19 - (s15 * s0); /* 0x32132: vmls.f32 s19, s15, s0 */
    s26 = s26 - (s14 * s25); /* 0x32136: vmls.f32 s26, s14, s25 */
    s24 = s24 - (s5 * s6); /* 0x3213a: vmls.f32 s24, s5, s6 */
    s20 = s20 + (s11 * s0); /* 0x3213e: vmla.f32 s20, s11, s0 */
    s3 = s3 + (s5 * s8); /* 0x32142: vmla.f32 s3, s5, s8 */
    s27 = s27 - (s5 * s9); /* 0x32146: vmls.f32 s27, s5, s9 */
    s2 = s2 + (s14 * s25); /* 0x3214a: vmla.f32 s2, s14, s25 */
    s19 = s19 - (s1 * s25); /* 0x3214e: vmls.f32 s19, s1, s25 */
    s26 = s26 - (s1 * s7); /* 0x32152: vmls.f32 s26, s1, s7 */
    s20 = s20 + (s1 * s25); /* 0x32156: vmla.f32 s20, s1, s25 */
    s0 = 0x1.5314d60000000p-12f; /* 0x3215a: vldr s0, [pc, #248] */
    r0 = (uintptr_t)((uint8_t *)state + 396); /* 0x3215e: ldr r0, [pc, #0x108] */
    s2 = s2 - (s10 * s25); /* 0x32160: vmls.f32 s2, s10, s25 */
    s19 = s19 + (s12 * s25); /* 0x32164: vmla.f32 s19, s12, s25 */
    s26 = s26 + (s5 * s8); /* 0x32168: vmla.f32 s26, s5, s8 */
    s20 = s20 - (s12 * s25); /* 0x3216c: vmls.f32 s20, s12, s25 */
    s4 = s4 + (s5 * s30); /* 0x32170: vmla.f32 s4, s5, s30 */
    s13 = 0x1.faea6c0000000p-6f; /* 0x32174: vldr s13, [pc, #224] */
    s2 = s2 - (s5 * s9); /* 0x32178: vmls.f32 s2, s5, s9 */
    s19 = s19 + (s5 * s30); /* 0x3217c: vmla.f32 s19, s5, s30 */
    r1 = r0 - (0x10); /* 0x32180: sub.w r1, r0, #0x10 */
    s20 = s20 - (s5 * s6); /* 0x32184: vmls.f32 s20, s5, s6 */
    s5 = (s26 - s0); /* 0x32188: vsub.f32 s5, s26, s0 */
    s15 = 0x1.498d980000000p-4f; /* 0x3218c: vldr s15, [pc, #204] */
    s2 = (s2 - s31); /* 0x32190: vsub.f32 s2, s2, s31 */
    s16 = 0x1.1ae30a0000000p-4f; /* 0x32194: vldr s16, [pc, #200] */
    s0 = (s19 + s0); /* 0x32198: vadd.f32 s0, s19, s0 */
    s6 = (s20 + s31); /* 0x3219c: vadd.f32 s6, s20, s31 */
    s11 = 0x1.401fd60000000p-6f; /* 0x321a0: vldr s11, [pc, #192] */
    s1 = (s24 + s13); /* 0x321a4: vadd.f32 s1, s24, s13 */
    *(float *)(r1 + (0)) = s6; /* 0x321a8: vstr s6, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x321ac: vstr s5, [r1, #4] */
    s3 = (s3 - s15); /* 0x321b0: vsub.f32 s3, s3, s15 */
    *(float *)(r1 + (8)) = s2; /* 0x321b4: vstr s2, [r1, #8] */
    s7 = (s27 + s16); /* 0x321b8: vadd.f32 s7, s27, s16 */
    *(float *)(r1 + (12)) = s0; /* 0x321bc: vstr s0, [r1, #12] */
    s4 = (s4 - s11); /* 0x321c0: vsub.f32 s4, s4, s11 */
    *(float *)(r0 + (0)) = s1; /* 0x321c4: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x321c8: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x321cc: vstr s7, [r0, #8] */
    *(float *)(r0 + (12)) = s4; /* 0x321d0: vstr s4, [r0, #12] */
    ; /* 0x321d4: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x321d8: bx lr */
}

static void update_presence(void)
{
    uintptr_t r0 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0;
    ; /* 0x3226c: push {r4, r5, r6, lr} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x3226e: ldr r0, [pc, #0x98] */
    s1 = 0x1.6b33340000000p+4f; /* 0x32270: vldr s1, [pc, #152] */
    s2 = 0x1.4000000000000p+5f; /* 0x32274: vldr s2, [pc, #152] */
    ; /* 0x32278: vpush {d8, d9, d10} */
    s0 = *(float *)(r0 + (52)); /* 0x3227c: vldr s0, [r0, #52] */
    s0 = (s0 * s1); /* 0x32280: vmul.f32 s0, s0, s1 */
    s1 = (s0 / s2); /* 0x32284: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x32288: vmov.f32 s0, #1.000000e+01 */
    s0 = presence_power(s1); /* 0x3228c: bl 0x30600 */
    s19 = 0x1.54a1060000000p+1f; /* 0x32290: vldr s19, [pc, #128] */
    s17 = s0; /* 0x32294: vmov.f32 s17, s0 */
    s0 = s19; /* 0x32298: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, false); /* 0x3229c: bl 0x30c64 */
    s1 = 0x1.3333340000000p-2f; /* 0x322a0: vldr s1, [pc, #116] */
    s16 = 1.000000e+00f; /* 0x322a4: vmov.f32 s16, #1.000000e+00 */
    r4 = (uintptr_t)((uint8_t *)state + 444); /* 0x322a8: ldr r4, [pc, #0x70] */
    s18 = (s0 / s1); /* 0x322aa: vdiv.f32 s18, s0, s1 */
    s0 = s16; /* 0x322ae: vmov.f32 s0, s16 */
    s0 = s0 + (s18 * s17); /* 0x322b2: vmla.f32 s0, s18, s17 */
    *(float *)(r4 + (0)) = s0; /* 0x322b6: vstr s0, [r4] */
    s0 = s19; /* 0x322ba: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, true); /* 0x322be: bl 0x302c8 */
    s21 = (s18 / s17); /* 0x322c2: vdiv.f32 s21, s18, s17 */
    s20 = -2.000000e+00f; /* 0x322c6: vmov.f32 s20, #-2.000000e+00 */
    s1 = s16; /* 0x322ca: vmov.f32 s1, s16 */
    s0 = (s0 * s20); /* 0x322ce: vmul.f32 s0, s0, s20 */
    s1 = s1 - (s18 * s17); /* 0x322d2: vmls.f32 s1, s18, s17 */
    r5 = r4 + (0xc); /* 0x322d6: add.w r5, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x322da: vstr s0, [r4, #4] */
    s0 = s19; /* 0x322de: vmov.f32 s0, s19 */
    *(float *)(r4 + (8)) = s1; /* 0x322e2: vstr s1, [r4, #8] */
    s2 = (s21 + s16); /* 0x322e6: vadd.f32 s2, s21, s16 */
    *(float *)(r5 + (0)) = s2; /* 0x322ea: vstr s2, [r5] */
    s0 = stock_lfo(s0, true); /* 0x322ee: bl 0x302c8 */
    s0 = (s0 * s20); /* 0x322f2: vmul.f32 s0, s0, s20 */
    s1 = (s16 - s21); /* 0x322f6: vsub.f32 s1, s16, s21 */
    *(float *)(r5 + (4)) = s0; /* 0x322fa: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x322fe: vstr s1, [r5, #8] */
    ; /* 0x32302: vpop {d8, d9, d10} */
    return; /* 0x32306: pop {r4, r5, r6, pc} */
}

static void update_fixed_filters(void)
{
    uintptr_t r0 = 0, r1 = 0, r2 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x31f18: ldr r2, [pc, #0x100] */
    s2 = -0x1.6c2a700000000p+1f; /* 0x31f1a: vldr s2, [pc, #192] */
    s3 = 0x1.5854e60000000p+1f; /* 0x31f1e: vldr s3, [pc, #192] */
    s4 = -0x1.b0a9c80000000p-1f; /* 0x31f22: vldr s4, [pc, #192] */
    s15 = 0x1.6c1abe0000000p+1f; /* 0x31f26: vldr s15, [pc, #196] */
    s14 = 0x1.58677c0000000p+1f; /* 0x31f2a: vldr s14, [pc, #196] */
    s11 = 0x1.786df00000000p+1f; /* 0x31f2e: vldr s11, [pc, #204] */
    s10 = 0x1.49d1b20000000p+1f; /* 0x31f32: vldr s10, [pc, #204] */
    s12 = 0x1.b0e8920000000p-1f; /* 0x31f36: vldr s12, [pc, #188] */
    s5 = 0x1.7f9bc20000000p-1f; /* 0x31f3a: vldr s5, [pc, #200] */
    r0 = (uintptr_t)((uint8_t *)state + 244); /* 0x31f3e: ldr r0, [pc, #0xd8] */
    s6 = 0x1.d2fc0c0000000p-4f; /* 0x31f40: vldr s6, [pc, #196] */
    s7 = 0x1.8a18ae0000000p-4f; /* 0x31f44: vldr s7, [pc, #196] */
    s8 = 0x1.d2e7120000000p-4f; /* 0x31f48: vldr s8, [pc, #196] */
    s9 = 0x1.8a2d900000000p-4f; /* 0x31f4c: vldr s9, [pc, #196] */
    r1 = r0 + (0x10); /* 0x31f50: add.w r1, r0, #0x10 */
    ; /* 0x31f54: vpush {d8} */
    s0 = *(float *)(r2 + (20)); /* 0x31f58: vldr s0, [r2, #20] */
    s16 = 0x1.1d06680000000p+0f; /* 0x31f5c: vldr s16, [pc, #152] */
    s17 = 0x1.ffb5b20000000p-1f; /* 0x31f60: vldr s17, [pc, #132] */
    s1 = (s0 * s0); /* 0x31f64: vmul.f32 s1, s0, s0 */
    s2 = (s1 * s2); /* 0x31f68: vmul.f32 s2, s1, s2 */
    s13 = s1; /* 0x31f6c: vmov.f32 s13, s1 */
    s3 = (s1 * s3); /* 0x31f70: vmul.f32 s3, s1, s3 */
    s4 = (s1 * s4); /* 0x31f74: vmul.f32 s4, s1, s4 */
    s1 = s1 - (s0 * s16); /* 0x31f78: vmls.f32 s1, s0, s16 */
    s16 = s2; /* 0x31f7c: vmov.f32 s16, s2 */
    s13 = s13 - (s0 * s17); /* 0x31f80: vmls.f32 s13, s0, s17 */
    s16 = s16 + (s0 * s15); /* 0x31f84: vmla.f32 s16, s0, s15 */
    s15 = s3; /* 0x31f88: vmov.f32 s15, s3 */
    s2 = s2 + (s0 * s11); /* 0x31f8c: vmla.f32 s2, s0, s11 */
    s15 = s15 - (s0 * s14); /* 0x31f90: vmls.f32 s15, s0, s14 */
    s14 = s4; /* 0x31f94: vmov.f32 s14, s4 */
    s3 = s3 - (s0 * s10); /* 0x31f98: vmls.f32 s3, s0, s10 */
    s14 = s14 + (s0 * s12); /* 0x31f9c: vmla.f32 s14, s0, s12 */
    s4 = s4 + (s0 * s5); /* 0x31fa0: vmla.f32 s4, s0, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31fa4: vstr s1, [r0] */
    s0 = (s13 - s6); /* 0x31fa8: vsub.f32 s0, s13, s6 */
    *(float *)(r0 + (4)) = s2; /* 0x31fac: vstr s2, [r0, #4] */
    s1 = (s16 + s7); /* 0x31fb0: vadd.f32 s1, s16, s7 */
    *(float *)(r0 + (8)) = s3; /* 0x31fb4: vstr s3, [r0, #8] */
    s5 = (s15 + s8); /* 0x31fb8: vadd.f32 s5, s15, s8 */
    *(float *)(r0 + (12)) = s4; /* 0x31fbc: vstr s4, [r0, #12] */
    s6 = (s14 - s9); /* 0x31fc0: vsub.f32 s6, s14, s9 */
    *(float *)(r1 + (0)) = s0; /* 0x31fc4: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x31fc8: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s5; /* 0x31fcc: vstr s5, [r1, #8] */
    *(float *)(r1 + (12)) = s6; /* 0x31fd0: vstr s6, [r1, #12] */
    ; /* 0x31fd4: vpop {d8} */
    return; /* 0x31fd8: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x30f98: push {r4, r5, r6, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x30f9a: ldr r2, [pc, #0x354] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x30f9c: ldr r3, [pc, #0x358] */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x30f9e: ldr.w r12, [pc, #0x350] */
    ; /* 0x30fa2: vpush {d8} */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 0)); /* 0x30fa6: ldrh r1, [r0] */
    r1 = r2 + (((uint32_t)r1 << 2)); /* 0x30fa8: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x30fac: ldr r2, [pc, #0x344] */
    s0 = *(float *)(r1 + (0)); /* 0x30fae: vldr s0, [r1] */
    *(float *)(r2 + (20)) = s0; /* 0x30fb2: vstr s0, [r2, #20] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 2)); /* 0x30fb6: ldrh r1, [r0, #0x2] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x30fb8: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30fbc: vldr s0, [r1] */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x30fc0: ldr r1, [pc, #0x338] */
    *(float *)(r2 + (52)) = s0; /* 0x30fc2: vstr s0, [r2, #52] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 4)); /* 0x30fc6: ldrh r3, [r0, #0x4] */
    s1 = *(float *)(r1 + (0)); /* 0x30fc8: vldr s1, [r1] */
    s0 = from_bits(r3); /* 0x30fcc: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30fd0: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30fd4: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (60)) = s0; /* 0x30fd8: vstr s0, [r2, #60] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 6)); /* 0x30fdc: ldrh r3, [r0, #0x6] */
    r3 = r12 + (((uint32_t)r3 << 2)); /* 0x30fde: add.w r3, r12, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x30fe2: vldr s0, [r3] */
    *(float *)(r2 + (28)) = s0; /* 0x30fe6: vstr s0, [r2, #28] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 8)); /* 0x30fea: ldrh r3, [r0, #0x8] */
    s0 = from_bits(r3); /* 0x30fec: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30ff0: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30ff4: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (36)) = s0; /* 0x30ff8: vstr s0, [r2, #36] */
    r0 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 10)); /* 0x30ffc: ldrh r0, [r0, #0xa] */
    s0 = 0x0.0p+0f; /* 0x30ffe: vldr s0, [pc, #768] */
    s2 = s1; /* 0x31002: vmov.f32 s2, s1 */
    s1 = from_bits(r0); /* 0x31006: vmov s1, r0 */
    r0 = (uintptr_t)((uint8_t *)state + 136); /* 0x3100a: ldr r0, [pc, #0x2f8] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x3100c: movs r1, #0x0 */
    s1 = (float)to_bits(s1); /* 0x3100e: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s2); /* 0x31012: vmul.f32 s1, s1, s2 */
    *(float *)(r2 + (44)) = s1; /* 0x31016: vstr s1, [r2, #44] */
    *(float *)(r2 + (0)) = s0; /* 0x3101a: vstr s0, [r2] */
    *(float *)(r2 + (4)) = s0; /* 0x3101e: vstr s0, [r2, #4] */
    *(float *)(r2 + (8)) = s0; /* 0x31022: vstr s0, [r2, #8] */
    *(float *)(r2 + (12)) = s0; /* 0x31026: vstr s0, [r2, #12] */
    *(AliasWord *)(r0 + (0xc)) = r1; /* 0x3102a: str r1, [r0, #0xc] */
    *(AliasWord *)(r0 + (0x10)) = r1; /* 0x3102c: str r1, [r0, #0x10] */
    *(AliasWord *)(r0 + (0x14)) = r1; /* 0x3102e: str r1, [r0, #0x14] */
    *(AliasWord *)(r0 + (0x18)) = r1; /* 0x31030: str r1, [r0, #0x18] */
    *(AliasWord *)(r0 + (0x1c)) = r1; /* 0x31032: str r1, [r0, #0x1c] */
    *(AliasWord *)(r0 + (0x20)) = r1; /* 0x31034: str r1, [r0, #0x20] */
    *(AliasWord *)(r0 + (0x30)) = r1; /* 0x31036: str r1, [r0, #0x30] */
    *(AliasWord *)(r0 + (0x34)) = r1; /* 0x31038: str r1, [r0, #0x34] */
    *(AliasWord *)(r0 + (0x38)) = r1; /* 0x3103a: str r1, [r0, #0x38] */
    *(AliasWord *)(r0 + (0x3c)) = r1; /* 0x3103c: str r1, [r0, #0x3c] */
    *(AliasWord *)(r0 + (0x40)) = r1; /* 0x3103e: str r1, [r0, #0x40] */
    *(AliasWord *)(r0 + (0x44)) = r1; /* 0x31040: str r1, [r0, #0x44] */
    *(AliasWord *)(r0 + (0x54)) = r1; /* 0x31042: str r1, [r0, #0x54] */
    *(AliasWord *)(r0 + (0x58)) = r1; /* 0x31044: str r1, [r0, #0x58] */
    *(AliasWord *)(r0 + (0x5c)) = r1; /* 0x31046: str r1, [r0, #0x5c] */
    *(AliasWord *)(r0 + (0x60)) = r1; /* 0x31048: str r1, [r0, #0x60] */
    *(AliasWord *)(r0 + (0x64)) = r1; /* 0x3104a: str r1, [r0, #0x64] */
    *(AliasWord *)(r0 + (0x68)) = r1; /* 0x3104c: str r1, [r0, #0x68] */
    *(AliasWord *)(r0 + (0x8c)) = r1; /* 0x3104e: str.w r1, [r0, #0x8c] */
    *(AliasWord *)(r0 + (0x90)) = r1; /* 0x31052: str.w r1, [r0, #0x90] */
    *(AliasWord *)(r0 + (0x94)) = r1; /* 0x31056: str.w r1, [r0, #0x94] */
    *(AliasWord *)(r0 + (0x98)) = r1; /* 0x3105a: str.w r1, [r0, #0x98] */
    *(AliasWord *)(r0 + (0x9c)) = r1; /* 0x3105e: str.w r1, [r0, #0x9c] */
    *(AliasWord *)(r0 + (0xa0)) = r1; /* 0x31062: str.w r1, [r0, #0xa0] */
    *(AliasWord *)(r0 + (0xa4)) = r1; /* 0x31066: str.w r1, [r0, #0xa4] */
    *(AliasWord *)(r0 + (0xa8)) = r1; /* 0x3106a: str.w r1, [r0, #0xa8] */
    *(AliasWord *)(r0 + (0xb8)) = r1; /* 0x3106e: str.w r1, [r0, #0xb8] */
    *(AliasWord *)(r0 + (0xbc)) = r1; /* 0x31072: str.w r1, [r0, #0xbc] */
    *(AliasWord *)(r0 + (0xc0)) = r1; /* 0x31076: str.w r1, [r0, #0xc0] */
    *(AliasWord *)(r0 + (0xc4)) = r1; /* 0x3107a: str.w r1, [r0, #0xc4] */
    *(AliasWord *)(r0 + (0xc8)) = r1; /* 0x3107e: str.w r1, [r0, #0xc8] */
    *(AliasWord *)(r0 + (0xcc)) = r1; /* 0x31082: str.w r1, [r0, #0xcc] */
    *(AliasWord *)(r0 + (0xdc)) = r1; /* 0x31086: str.w r1, [r0, #0xdc] */
    *(AliasWord *)(r0 + (0xe0)) = r1; /* 0x3108a: str.w r1, [r0, #0xe0] */
    *(AliasWord *)(r0 + (0xe4)) = r1; /* 0x3108e: str.w r1, [r0, #0xe4] */
    *(AliasWord *)(r0 + (0xe8)) = r1; /* 0x31092: str.w r1, [r0, #0xe8] */
    *(AliasWord *)(r0 + (0xec)) = r1; /* 0x31096: str.w r1, [r0, #0xec] */
    *(AliasWord *)(r0 + (0xf0)) = r1; /* 0x3109a: str.w r1, [r0, #0xf0] */
    *(AliasWord *)(r0 + (0x114)) = r1; /* 0x3109e: str.w r1, [r0, #0x114] */
    *(AliasWord *)(r0 + (0x118)) = r1; /* 0x310a2: str.w r1, [r0, #0x118] */
    *(AliasWord *)(r0 + (0x11c)) = r1; /* 0x310a6: str.w r1, [r0, #0x11c] */
    *(AliasWord *)(r0 + (0x120)) = r1; /* 0x310aa: str.w r1, [r0, #0x120] */
    *(AliasWord *)(r0 + (0x124)) = r1; /* 0x310ae: str.w r1, [r0, #0x124] */
    *(AliasWord *)(r0 + (0x128)) = r1; /* 0x310b2: str.w r1, [r0, #0x128] */
    *(AliasWord *)(r0 + (0x12c)) = r1; /* 0x310b6: str.w r1, [r0, #0x12c] */
    *(AliasWord *)(r0 + (0x130)) = r1; /* 0x310ba: str.w r1, [r0, #0x130] */
    *(AliasWord *)(r0 + (0x14c)) = r1; /* 0x310be: str.w r1, [r0, #0x14c] */
    *(AliasWord *)(r0 + (0x150)) = r1; /* 0x310c2: str.w r1, [r0, #0x150] */
    *(AliasWord *)(r0 + (0x154)) = r1; /* 0x310c6: str.w r1, [r0, #0x154] */
    *(AliasWord *)(r0 + (0x158)) = r1; /* 0x310ca: str.w r1, [r0, #0x158] */
    *(AliasWord *)(r0 + (0x15c)) = r1; /* 0x310ce: str.w r1, [r0, #0x15c] */
    *(AliasWord *)(r0 + (0x160)) = r1; /* 0x310d2: str.w r1, [r0, #0x160] */
    *(AliasWord *)(r0 + (0x170)) = r1; /* 0x310d6: str.w r1, [r0, #0x170] */
    *(AliasWord *)(r0 + (0x174)) = r1; /* 0x310da: str.w r1, [r0, #0x174] */
    *(AliasWord *)(r0 + (0x178)) = r1; /* 0x310de: str.w r1, [r0, #0x178] */
    *(AliasWord *)(r0 + (0x17c)) = r1; /* 0x310e2: str.w r1, [r0, #0x17c] */
    *(AliasWord *)(r0 + (0x180)) = r1; /* 0x310e6: str.w r1, [r0, #0x180] */
    *(AliasWord *)(r0 + (0x184)) = r1; /* 0x310ea: str.w r1, [r0, #0x184] */
    *(AliasWord *)(r0 + (0x194)) = r1; /* 0x310ee: str.w r1, [r0, #0x194] */
    *(AliasWord *)(r0 + (0x198)) = r1; /* 0x310f2: str.w r1, [r0, #0x198] */
    *(AliasWord *)(r0 + (0x19c)) = r1; /* 0x310f6: str.w r1, [r0, #0x19c] */
    *(AliasWord *)(r0 + (0x1a0)) = r1; /* 0x310fa: str.w r1, [r0, #0x1a0] */
    *(AliasWord *)(r0 + (0x1a4)) = r1; /* 0x310fe: str.w r1, [r0, #0x1a4] */
    *(AliasWord *)(r0 + (0x1a8)) = r1; /* 0x31102: str.w r1, [r0, #0x1a8] */
    *(AliasWord *)(r0 + (0x1b8)) = r1; /* 0x31106: str.w r1, [r0, #0x1b8] */
    *(AliasWord *)(r0 + (0x1bc)) = r1; /* 0x3110a: str.w r1, [r0, #0x1bc] */
    *(AliasWord *)(r0 + (0x1c0)) = r1; /* 0x3110e: str.w r1, [r0, #0x1c0] */
    *(AliasWord *)(r0 + (0x1c4)) = r1; /* 0x31112: str.w r1, [r0, #0x1c4] */
    *(AliasWord *)(r0 + (0x1c8)) = r1; /* 0x31116: str.w r1, [r0, #0x1c8] */
    *(AliasWord *)(r0 + (0x1cc)) = r1; /* 0x3111a: str.w r1, [r0, #0x1cc] */
    *(AliasWord *)(r0 + (0x1dc)) = r1; /* 0x3111e: str.w r1, [r0, #0x1dc] */
    *(AliasWord *)(r0 + (0x1e0)) = r1; /* 0x31122: str.w r1, [r0, #0x1e0] */
    *(AliasWord *)(r0 + (0x1e4)) = r1; /* 0x31126: str.w r1, [r0, #0x1e4] */
    *(AliasWord *)(r0 + (0x1e8)) = r1; /* 0x3112a: str.w r1, [r0, #0x1e8] */
    *(AliasWord *)(r0 + (0x1ec)) = r1; /* 0x3112e: str.w r1, [r0, #0x1ec] */
    *(AliasWord *)(r0 + (0x1f0)) = r1; /* 0x31132: str.w r1, [r0, #0x1f0] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x31136: movs r1, #0xa0 */
    r0 = r0 + (0x1f4); /* 0x31138: add.w r0, r0, #0x1f4 */
    fir_reset(&fir_input); goto L31140;
L31140: r0 = (uintptr_t)((uint8_t *)state + 796); /* 0x31140: ldr r0, [pc, #0x1c4] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x31142: movs r1, #0xa0 */
    fir_reset(&fir_output); goto L31148;
L31148: s0 = 0x1.18df900000000p+3f; /* 0x31148: vldr s0, [pc, #448] */
    s1 = -0x1.80024e0000000p+3f; /* 0x3114c: vldr s1, [pc, #448] */
    s2 = 0x1.0764300000000p+2f; /* 0x31150: vldr s2, [pc, #448] */
    s3 = -0x1.ac3ade0000000p+0f; /* 0x31154: vldr s3, [pc, #448] */
    s4 = 0x1.588b680000000p-1f; /* 0x31158: vldr s4, [pc, #448] */
    s5 = 0x1.bfe2b40000000p+2f; /* 0x3115c: vldr s5, [pc, #448] */
    s6 = 0x1.2826e20000000p+3f; /* 0x31160: vldr s6, [pc, #448] */
    s7 = 0x1.5e16700000000p+1f; /* 0x31164: vldr s7, [pc, #448] */
    s8 = -0x1.cf21960000000p-1f; /* 0x31168: vldr s8, [pc, #448] */
    s9 = 0x1.37e4220000000p-3f; /* 0x3116c: vldr s9, [pc, #448] */
    s10 = 0x1.7612060000000p+3f; /* 0x31170: vldr s10, [pc, #448] */
    s11 = -0x1.80024e0000000p+3f; /* 0x31174: vldr s11, [pc, #408] */
    s12 = 0x1.3fae580000000p-2f; /* 0x31178: vldr s12, [pc, #444] */
    s13 = 0x1.c1c4fc0000000p-1f; /* 0x3117c: vldr s13, [pc, #444] */
    s14 = 0x1.6259920000000p-6f; /* 0x31180: vldr s14, [pc, #444] */
    r0 = (uintptr_t)((uint8_t *)state + 136); /* 0x31184: ldr r0, [pc, #0x17c] */
    *(float *)(r0 + (0)) = s0; /* 0x31186: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x3118a: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x3118e: vstr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x31192: ldr r0, [pc, #0x1b0] */
    *(float *)(r0 + (0)) = s3; /* 0x31194: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x31198: vstr s4, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 172); /* 0x3119c: ldr r0, [pc, #0x1a8] */
    *(float *)(r0 + (0)) = s5; /* 0x3119e: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x311a2: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x311a6: vstr s7, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x311aa: ldr r0, [pc, #0x1a0] */
    *(float *)(r0 + (0)) = s8; /* 0x311ac: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x311b0: vstr s9, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 208); /* 0x311b4: ldr r0, [pc, #0x198] */
    *(float *)(r0 + (0)) = s10; /* 0x311b6: vstr s10, [r0] */
    *(float *)(r0 + (4)) = s11; /* 0x311ba: vstr s11, [r0, #4] */
    *(float *)(r0 + (8)) = s12; /* 0x311be: vstr s12, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 80); /* 0x311c2: ldr r0, [pc, #0x190] */
    *(float *)(r0 + (0)) = s13; /* 0x311c4: vstr s13, [r0] */
    *(float *)(r0 + (4)) = s14; /* 0x311c8: vstr s14, [r0, #4] */
    update_fixed_filters(); /* 0x311cc: bl 0x31f18 */
    s0 = 0x1.6dbd560000000p+0f; /* 0x311d0: vldr s0, [pc, #388] */
    s1 = -0x1.4729920000000p+0f; /* 0x311d4: vldr s1, [pc, #388] */
    s2 = 0x1.784b6c0000000p-7f; /* 0x311d8: vldr s2, [pc, #388] */
    s3 = -0x1.9e9df60000000p-1f; /* 0x311dc: vldr s3, [pc, #388] */
    s4 = 0x1.4497e00000000p-7f; /* 0x311e0: vldr s4, [pc, #388] */
    s5 = 0x1.6dbd560000000p+0f; /* 0x311e4: vldr s5, [pc, #368] */
    r0 = (uintptr_t)((uint8_t *)state + 344); /* 0x311e8: ldr r0, [pc, #0x180] */
    s6 = 0x1.c2b94e0000000p-4f; /* 0x311ea: vldr s6, [pc, #388] */
    s7 = 0x1.26a65c0000000p-13f; /* 0x311ee: vldr s7, [pc, #388] */
    s8 = 0x1.644c960000000p-2f; /* 0x311f2: vldr s8, [pc, #388] */
    s9 = 0x1.9109f20000000p-2f; /* 0x311f6: vldr s9, [pc, #388] */
    r1 = r0 - (0x24); /* 0x311fa: sub.w r1, r0, #0x24 */
    *(float *)(r1 + (0)) = s0; /* 0x311fe: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x31202: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x31206: vstr s2, [r1, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 88); /* 0x3120a: ldr r1, [pc, #0x174] */
    *(float *)(r1 + (0)) = s3; /* 0x3120c: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s4; /* 0x31210: vstr s4, [r1, #4] */
    *(float *)(r0 + (0)) = s5; /* 0x31214: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x31218: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x3121c: vstr s7, [r0, #8] */
    r0 = r1 + (0x8); /* 0x31220: add.w r0, r1, #0x8 */
    *(float *)(r0 + (0)) = s8; /* 0x31224: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x31228: vstr s9, [r0, #4] */
    update_tone(); /* 0x3122c: bl 0x32020 */
    update_presence(); /* 0x31230: bl 0x3226c */
    s0 = -0x1.2d76020000000p+0f; /* 0x31234: vldr s0, [pc, #332] */
    s1 = 0x1.2d76020000000p+0f; /* 0x31238: vldr s1, [pc, #332] */
    s2 = 0x1.689f540000000p-1f; /* 0x3123c: vldr s2, [pc, #332] */
    r0 = (uintptr_t)((uint8_t *)state + 492); /* 0x31240: ldr r0, [pc, #0x14c] */
    s3 = 0x1.e4c6240000000p-2f; /* 0x31242: vldr s3, [pc, #336] */
    s4 = -0x1.568e680000000p+0f; /* 0x31246: vldr s4, [pc, #336] */
    r12 = (uintptr_t)((uint8_t *)state + 104); /* 0x3124a: ldr.w r12, [pc, #0x150] */
    s5 = 0x1.6a48020000000p-2f; /* 0x3124e: vldr s5, [pc, #336] */
    s6 = 0x1.22f5220000000p+0f; /* 0x31252: vldr s6, [pc, #336] */
    r1 = r0 + (0x24); /* 0x31256: add.w r1, r0, #0x24 */
    s7 = 0x1.3ffc700000000p-4f; /* 0x3125a: vldr s7, [pc, #332] */
    s8 = -0x1.09d2760000000p+0f; /* 0x3125e: vldr s8, [pc, #332] */
    r4 = r12 + (0x8); /* 0x31262: add.w r4, r12, #0x8 */
    s9 = 0x1.45cf4c0000000p-5f; /* 0x31266: vldr s9, [pc, #328] */
    r2 = r0 + (0x48); /* 0x3126a: add.w r2, r0, #0x48 */
    s10 = 0x1.f886240000000p-6f; /* 0x3126e: vldr s10, [pc, #324] */
    s11 = 0x1.346c400000000p-2f; /* 0x31272: vldr s11, [pc, #324] */
    s12 = 0x1.7e18620000000p-1f; /* 0x31276: vldr s12, [pc, #324] */
    r5 = r4 + (0x8); /* 0x3127a: add.w r5, r4, #0x8 */
    s13 = 0x1.d566a60000000p-2f; /* 0x3127e: vldr s13, [pc, #320] */
    r3 = r0 + (0x6c); /* 0x31282: add.w r3, r0, #0x6c */
    s14 = 0x1.335f660000000p-1f; /* 0x31286: vldr s14, [pc, #316] */
    s15 = 0x1.5417e40000000p-4f; /* 0x3128a: vldr s15, [pc, #316] */
    *(float *)(r0 + (0)) = s2; /* 0x3128e: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x31292: vstr s0, [r0, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x31296: vstr s3, [r0, #8] */
    *(float *)(r12 + (0)) = s4; /* 0x3129a: vstr s4, [r12] */
    *(float *)(r12 + (4)) = s5; /* 0x3129e: vstr s5, [r12, #4] */
    *(float *)(r1 + (0)) = s6; /* 0x312a2: vstr s6, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x312a6: vstr s0, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x312aa: vstr s7, [r1, #8] */
    *(float *)(r4 + (0)) = s8; /* 0x312ae: vstr s8, [r4] */
    *(float *)(r4 + (4)) = s9; /* 0x312b2: vstr s9, [r4, #4] */
    *(float *)(r2 + (0)) = s1; /* 0x312b6: vstr s1, [r2] */
    *(float *)(r2 + (4)) = s10; /* 0x312ba: vstr s10, [r2, #4] */
    *(float *)(r2 + (8)) = s11; /* 0x312be: vstr s11, [r2, #8] */
    *(float *)(r5 + (0)) = s12; /* 0x312c2: vstr s12, [r5] */
    *(float *)(r5 + (4)) = s13; /* 0x312c6: vstr s13, [r5, #4] */
    *(float *)(r3 + (0)) = s1; /* 0x312ca: vstr s1, [r3] */
    s16 = -0x1.1e50760000000p-2f; /* 0x312ce: vldr s16, [pc, #252] */
    *(float *)(r3 + (4)) = s14; /* 0x312d2: vstr s14, [r3, #4] */
    r6 = r4 + (0x10); /* 0x312d6: add.w r6, r4, #0x10 */
    s17 = 0x1.4ede8a0000000p-7f; /* 0x312da: vldr s17, [pc, #244] */
    *(float *)(r3 + (8)) = s15; /* 0x312de: vstr s15, [r3, #8] */
    *(float *)(r6 + (0)) = s16; /* 0x312e2: vstr s16, [r6] */
    *(float *)(r6 + (4)) = s17; /* 0x312e6: vstr s17, [r6, #4] */
    ; /* 0x312ea: vpop {d8} */
    return; /* 0x312ee: pop {r4, r5, r6, pc} */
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
    float scratch[17];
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
    *(float *)(r5 + (16)) = s0; /* 0x31400: vstr s0, [r5, #16] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 2)); /* 0x31404: ldrh r3, [r2, #0x2] */
    r3 = r12 + (((uint32_t)r3 << 2)); /* 0x31406: add.w r3, r12, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x3140a: vldr s0, [r3] */
    *(float *)(r5 + (48)) = s0; /* 0x3140e: vstr s0, [r5, #48] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 4)); /* 0x31412: ldrh r3, [r2, #0x4] */
    s1 = *(float *)(r0 + (0)); /* 0x31414: vldr s1, [r0] */
    s0 = from_bits(r3); /* 0x31418: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x3141c: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31420: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (56)) = s0; /* 0x31424: vstr s0, [r5, #56] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 6)); /* 0x31428: ldrh r3, [r2, #0x6] */
    r1 = r1 + (((uint32_t)r3 << 2)); /* 0x3142a: add.w r1, r1, r3, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x3142e: vldr s0, [r1] */
    *(float *)(r5 + (24)) = s0; /* 0x31432: vstr s0, [r5, #24] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 8)); /* 0x31436: ldrh r1, [r2, #0x8] */
    s0 = from_bits(r1); /* 0x31438: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x3143c: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31440: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (32)) = s0; /* 0x31444: vstr s0, [r5, #32] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 10)); /* 0x31448: ldrh r1, [r2, #0xa] */
    s0 = from_bits(r1); /* 0x3144a: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x3144e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31452: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (40)) = s0; /* 0x31456: vstr s0, [r5, #40] */
    ; /* 0x3145a: itttt le */
    ; /* 0x3145e: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x31464: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s18 = 0x1.a36e2e0000000p-14f; /* 0x31468: vldr s18, [pc, #896] */
    s22 = 0x1.1d06680000000p+0f; /* 0x3146c: vldr s22, [pc, #896] */
    s19 = -0x1.6c2a700000000p+1f; /* 0x31470: vldr s19, [pc, #896] */
    s23 = 0x1.786df00000000p+1f; /* 0x31474: vldr s23, [pc, #896] */
    s20 = 0x1.5854e60000000p+1f; /* 0x31478: vldr s20, [pc, #896] */
    s24 = 0x1.49d1b20000000p+1f; /* 0x3147c: vldr s24, [pc, #896] */
    s21 = -0x1.b0a9c80000000p-1f; /* 0x31480: vldr s21, [pc, #896] */
    s25 = 0x1.7f9bc20000000p-1f; /* 0x31484: vldr s25, [pc, #896] */
L31488: s0 = *(float *)(r5 + (60)); /* 0x31488: vldr s0, [r5, #60] */
    s1 = *(float *)(r5 + (56)); /* 0x3148c: vldr s1, [r5, #56] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x31490: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31494: vmrs APSR_nzcv, fpscr */
    if (z) { goto L314c2; } /* 0x31498: beq 0x314c2 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x3149a: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3149e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314b4; } /* 0x314a2: ble 0x314b4 */
    s0 = (s0 + s18); /* 0x314a4: vadd.f32 s0, s0, s18 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x314a8: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314ac: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314c6; } /* 0x314b0: ble 0x314c6 */
    goto L314c2; /* 0x314b2: b 0x314c2 */
L314b4: s0 = (s0 - s18); /* 0x314b4: vsub.f32 s0, s0, s18 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x314b8: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314bc: vmrs APSR_nzcv, fpscr */
    if (c) { goto L314c6; } /* 0x314c0: bhs 0x314c6 */
L314c2: s0 = s1; /* 0x314c2: vmov.f32 s0, s1 */
L314c6: *(float *)(r5 + (60)) = s0; /* 0x314c6: vstr s0, [r5, #60] */
    s1 = *(float *)(r5 + (44)); /* 0x314ca: vldr s1, [r5, #44] */
    s0 = *(float *)(r5 + (40)); /* 0x314ce: vldr s0, [r5, #40] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x314d2: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314d6: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31504; } /* 0x314da: beq 0x31504 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x314dc: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314e0: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L314f6; } /* 0x314e4: ble 0x314f6 */
    s2 = (s1 + s18); /* 0x314e6: vadd.f32 s2, s1, s18 */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x314ea: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314ee: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31508; } /* 0x314f2: ble 0x31508 */
    goto L31504; /* 0x314f4: b 0x31504 */
L314f6: s2 = (s1 - s18); /* 0x314f6: vsub.f32 s2, s1, s18 */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x314fa: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314fe: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31508; } /* 0x31502: bhs 0x31508 */
L31504: s2 = s0; /* 0x31504: vmov.f32 s2, s0 */
L31508: *(float *)(r5 + (44)) = s2; /* 0x31508: vstr s2, [r5, #44] */
    r0 = *(uint8_t *)(r8 + (0)); /* 0x3150c: ldrb.w r0, [r8] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x31510: cmp r0, #0x0 */
    if (z) { goto L31ef8; } /* 0x31512: beq.w 0x31ef8 */
    r0 = (uintptr_t)data;
    s3 = *(float *)(r5 + (20)); /* 0x31518: vldr s3, [r5, #20] */
    s1 = *(float *)(r5 + (16)); /* 0x3151c: vldr s1, [r5, #16] */
    r6 = r0 + (((uint32_t)r4 << 2)); /* 0x31520: add.w r6, r0, r4, lsl #2 */
    s17 = *(float *)(r6 + (0)); /* 0x31524: vldr s17, [r6] */
    fn = (s3 < s1); fz = (s3 == s1); fv = (s3 != s3 || s1 != s1); fc = !fn; /* 0x31528: vcmp.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3152c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L315cc; } /* 0x31530: beq 0x315cc */
    *(float *)(r5 + (20)) = s1; /* 0x31532: vstr s1, [r5, #20] */
    s8 = 0x1.ffb5b20000000p-1f; /* 0x31536: vldr s8, [pc, #724] */
    s10 = 0x1.6c1abe0000000p+1f; /* 0x3153a: vldr s10, [pc, #724] */
    s12 = 0x1.58677c0000000p+1f; /* 0x3153e: vldr s12, [pc, #724] */
    s14 = 0x1.b0e8920000000p-1f; /* 0x31542: vldr s14, [pc, #724] */
    s9 = 0x1.d2fc0c0000000p-4f; /* 0x31546: vldr s9, [pc, #724] */
    s11 = 0x1.8a18ae0000000p-4f; /* 0x3154a: vldr s11, [pc, #724] */
    s13 = 0x1.d2e7120000000p-4f; /* 0x3154e: vldr s13, [pc, #724] */
    s15 = 0x1.8a2d900000000p-4f; /* 0x31552: vldr s15, [pc, #724] */
    s3 = (s1 * s1); /* 0x31556: vmul.f32 s3, s1, s1 */
    r1 = (uintptr_t)((uint8_t *)state + 244); /* 0x3155a: ldr r1, [pc, #0x2d0] */
    r0 = r1 + (0x10); /* 0x3155c: add.w r0, r1, #0x10 */
    s5 = (s3 * s19); /* 0x31560: vmul.f32 s5, s3, s19 */
    s4 = s3; /* 0x31564: vmov.f32 s4, s3 */
    s6 = (s3 * s20); /* 0x31568: vmul.f32 s6, s3, s20 */
    s4 = s4 - (s1 * s8); /* 0x3156c: vmls.f32 s4, s1, s8 */
    s8 = s5; /* 0x31570: vmov.f32 s8, s5 */
    s7 = (s3 * s21); /* 0x31574: vmul.f32 s7, s3, s21 */
    s8 = s8 + (s1 * s10); /* 0x31578: vmla.f32 s8, s1, s10 */
    s10 = s6; /* 0x3157c: vmov.f32 s10, s6 */
    s3 = s3 - (s1 * s22); /* 0x31580: vmls.f32 s3, s1, s22 */
    s10 = s10 - (s1 * s12); /* 0x31584: vmls.f32 s10, s1, s12 */
    s12 = s7; /* 0x31588: vmov.f32 s12, s7 */
    s5 = s5 + (s1 * s23); /* 0x3158c: vmla.f32 s5, s1, s23 */
    s6 = s6 - (s1 * s24); /* 0x31590: vmls.f32 s6, s1, s24 */
    s12 = s12 + (s1 * s14); /* 0x31594: vmla.f32 s12, s1, s14 */
    s7 = s7 + (s1 * s25); /* 0x31598: vmla.f32 s7, s1, s25 */
    *(float *)(r1 + (0)) = s3; /* 0x3159c: vstr s3, [r1] */
    s1 = (s4 - s9); /* 0x315a0: vsub.f32 s1, s4, s9 */
    *(float *)(r1 + (4)) = s5; /* 0x315a4: vstr s5, [r1, #4] */
    s4 = (s8 + s11); /* 0x315a8: vadd.f32 s4, s8, s11 */
    *(float *)(r1 + (8)) = s6; /* 0x315ac: vstr s6, [r1, #8] */
    s8 = (s10 + s13); /* 0x315b0: vadd.f32 s8, s10, s13 */
    *(float *)(r1 + (12)) = s7; /* 0x315b4: vstr s7, [r1, #12] */
    s3 = (s12 - s15); /* 0x315b8: vsub.f32 s3, s12, s15 */
    *(float *)(r0 + (0)) = s1; /* 0x315bc: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x315c0: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s8; /* 0x315c4: vstr s8, [r0, #8] */
    *(float *)(r0 + (12)) = s3; /* 0x315c8: vstr s3, [r0, #12] */
L315cc: fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x315cc: vcmp.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315d0: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L315fa; } /* 0x315d4: bne 0x315fa */
    s1 = *(float *)(r5 + (28)); /* 0x315d6: vldr s1, [r5, #28] */
    s0 = *(float *)(r5 + (24)); /* 0x315da: vldr s0, [r5, #24] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x315de: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315e2: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L315fa; } /* 0x315e6: bne 0x315fa */
    s1 = *(float *)(r5 + (36)); /* 0x315e8: vldr s1, [r5, #36] */
    s0 = *(float *)(r5 + (32)); /* 0x315ec: vldr s0, [r5, #32] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x315f0: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315f4: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3160e; } /* 0x315f8: beq 0x3160e */
L315fa: s0 = *(float *)(r5 + (24)); /* 0x315fa: vldr s0, [r5, #24] */
    *(float *)(r5 + (28)) = s0; /* 0x315fe: vstr s0, [r5, #28] */
    s0 = *(float *)(r5 + (32)); /* 0x31602: vldr s0, [r5, #32] */
    *(float *)(r5 + (36)) = s0; /* 0x31606: vstr s0, [r5, #36] */
    update_tone(); /* 0x3160a: bl 0x32020 */
L3160e: s1 = *(float *)(r5 + (52)); /* 0x3160e: vldr s1, [r5, #52] */
    s0 = *(float *)(r5 + (48)); /* 0x31612: vldr s0, [r5, #48] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x31616: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3161a: vmrs APSR_nzcv, fpscr */
    if (z) { goto L316b4; } /* 0x3161e: beq 0x316b4 */
    *(float *)(r5 + (52)) = s0; /* 0x31620: vstr s0, [r5, #52] */
    s1 = 0x1.6b33340000000p+4f; /* 0x31624: vldr s1, [pc, #520] */
    s0 = (s0 * s1); /* 0x31628: vmul.f32 s0, s0, s1 */
    s2 = 0x1.4000000000000p+5f; /* 0x3162c: vldr s2, [pc, #516] */
    s1 = (s0 / s2); /* 0x31630: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x31634: vmov.f32 s0, #1.000000e+01 */
    s0 = presence_power(s1); /* 0x31638: bl 0x30600 */
    s31 = 0x1.54a1060000000p+1f; /* 0x3163c: vldr s31, [pc, #504] */
    s26 = s0; /* 0x31640: vmov.f32 s26, s0 */
    s0 = s31; /* 0x31644: vmov.f32 s0, s31 */
    s0 = stock_lfo(s0, false); /* 0x31648: bl 0x30c64 */
    s1 = 0x1.3333340000000p-2f; /* 0x3164c: vldr s1, [pc, #492] */
    s27 = 1.000000e+00f; /* 0x31650: vmov.f32 s27, #1.000000e+00 */
    r9 = (uintptr_t)((uint8_t *)state + 444); /* 0x31654: ldr.w r9, [pc, #0x1e8] */
    s29 = (s0 / s1); /* 0x31658: vdiv.f32 s29, s0, s1 */
    s0 = s27; /* 0x3165c: vmov.f32 s0, s27 */
    s0 = s0 + (s29 * s26); /* 0x31660: vmla.f32 s0, s29, s26 */
    *(float *)(r9 + (0)) = s0; /* 0x31664: vstr s0, [r9] */
    s0 = s31; /* 0x31668: vmov.f32 s0, s31 */
    s0 = stock_lfo(s0, true); /* 0x3166c: bl 0x302c8 */
    s30 = (s29 / s26); /* 0x31670: vdiv.f32 s30, s29, s26 */
    s1 = s0; /* 0x31674: vmov.f32 s1, s0 */
    s0 = s27; /* 0x31678: vmov.f32 s0, s27 */
    s28 = -2.000000e+00f; /* 0x3167c: vmov.f32 s28, #-2.000000e+00 */
    s0 = s0 - (s29 * s26); /* 0x31680: vmls.f32 s0, s29, s26 */
    s1 = (s1 * s28); /* 0x31684: vmul.f32 s1, s1, s28 */
    r10 = r9 + (0xc); /* 0x31688: add.w r10, r9, #0xc */
    *(float *)(r9 + (4)) = s1; /* 0x3168c: vstr s1, [r9, #4] */
    *(float *)(r9 + (8)) = s0; /* 0x31690: vstr s0, [r9, #8] */
    s0 = s31; /* 0x31694: vmov.f32 s0, s31 */
    s2 = (s30 + s27); /* 0x31698: vadd.f32 s2, s30, s27 */
    *(float *)(r10 + (0)) = s2; /* 0x3169c: vstr s2, [r10] */
    s0 = stock_lfo(s0, true); /* 0x316a0: bl 0x302c8 */
    s0 = (s0 * s28); /* 0x316a4: vmul.f32 s0, s0, s28 */
    s1 = (s27 - s30); /* 0x316a8: vsub.f32 s1, s27, s30 */
    *(float *)(r10 + (4)) = s0; /* 0x316ac: vstr s0, [r10, #4] */
    *(float *)(r10 + (8)) = s1; /* 0x316b0: vstr s1, [r10, #8] */
L316b4: r0 = (uintptr_t)((uint8_t *)state + 148); /* 0x316b4: ldr r0, [pc, #0x18c] */
    *(float *)(r0 + (0)) = s17; /* 0x316b6: vstr s17, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x316ba: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x316bc: vldr s0, [r0] */
    s1 = *(float *)(r0 + (4)); /* 0x316c0: vldr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x316c4: adds r0, #0xc */
    s0 = (s17 * s0); /* 0x316c6: vmul.f32 s0, s17, s0 */
    s2 = *(float *)(r0 + (4)); /* 0x316ca: vldr s2, [r0, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x316ce: vldr s3, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x316d2: subs r0, #0xc */
    s0 = s0 + (s2 * s1); /* 0x316d4: vmla.f32 s0, s2, s1 */
    s4 = *(float *)(r0 + (8)); /* 0x316d8: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x316dc: ldr r0, [pc, #0x168] */
    s5 = *(float *)(r0 + (0)); /* 0x316de: vldr s5, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 160); /* 0x316e2: ldr r0, [pc, #0x168] */
    s0 = s0 + (s3 * s4); /* 0x316e4: vmla.f32 s0, s3, s4 */
    s1 = *(float *)(r0 + (4)); /* 0x316e8: vldr s1, [r0, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x316ec: vldr s3, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 64); /* 0x316f0: ldr r0, [pc, #0x154] */
    s0 = s0 - (s1 * s5); /* 0x316f2: vmls.f32 s0, s1, s5 */
    s4 = *(float *)(r0 + (4)); /* 0x316f6: vldr s4, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 160); /* 0x316fa: ldr r0, [pc, #0x150] */
    s0 = s0 - (s3 * s4); /* 0x316fc: vmls.f32 s0, s3, s4 */
    *(float *)(r0 + (0)) = s0; /* 0x31700: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31704: subs r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31706: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s17; /* 0x3170a: vstr s17, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x3170e: adds r0, #0xc */
    *(float *)(r0 + (8)) = s1; /* 0x31710: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31714: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31718: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x3171a: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3171e: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x31720: vldr s1, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31724: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31728: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x3172a: vmul.f32 s1, s0, s1 */
    s3 = *(float *)(r0 + (4)); /* 0x3172e: vldr s3, [r0, #4] */
    s5 = *(float *)(r0 + (8)); /* 0x31732: vldr s5, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31736: subs r0, #0xc */
    s1 = s1 + (s3 * s2); /* 0x31738: vmla.f32 s1, s3, s2 */
    s6 = *(float *)(r0 + (8)); /* 0x3173c: vldr s6, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x31740: ldr r0, [pc, #0x10c] */
    s4 = *(float *)(r0 + (0)); /* 0x31742: vldr s4, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 196); /* 0x31746: ldr r0, [pc, #0x10c] */
    s1 = s1 + (s5 * s6); /* 0x31748: vmla.f32 s1, s5, s6 */
    s2 = *(float *)(r0 + (4)); /* 0x3174c: vldr s2, [r0, #4] */
    s5 = *(float *)(r0 + (8)); /* 0x31750: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x31754: ldr r0, [pc, #0xf8] */
    s1 = s1 - (s2 * s4); /* 0x31756: vmls.f32 s1, s2, s4 */
    s6 = *(float *)(r0 + (4)); /* 0x3175a: vldr s6, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 196); /* 0x3175e: ldr r0, [pc, #0xf4] */
    s1 = s1 - (s5 * s6); /* 0x31760: vmls.f32 s1, s5, s6 */
    *(float *)(r0 + (0)) = s1; /* 0x31764: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31768: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x3176a: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x3176e: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31772: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31774: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31778: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x3177c: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x3177e: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31782: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x31784: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31788: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x3178c: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x3178e: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x31792: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31796: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3179a: subs r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x3179c: vmla.f32 s0, s3, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x317a0: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 80); /* 0x317a4: ldr r0, [pc, #0xb0] */
    s6 = *(float *)(r0 + (0)); /* 0x317a6: vldr s6, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 232); /* 0x317aa: ldr r0, [pc, #0xb0] */
    s0 = s0 + (s4 * s5); /* 0x317ac: vmla.f32 s0, s4, s5 */
    s2 = *(float *)(r0 + (4)); /* 0x317b0: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x317b4: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 80); /* 0x317b8: ldr r0, [pc, #0x9c] */
    s0 = s0 - (s2 * s6); /* 0x317ba: vmls.f32 s0, s2, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x317be: vldr s5, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 232); /* 0x317c2: ldr r0, [pc, #0x98] */
    s0 = s0 - (s4 * s5); /* 0x317c4: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x317c8: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x317cc: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x317ce: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x317d2: vstr s1, [r0, #4] */
    goto L31860; /* 0x317d6: b 0x31860 */
L31860: flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31860: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31862: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31866: vstr s0, [r0, #4] */
    flags_add(r0, 0x2c, &n, &z, &c, &v); r0 = r0 + (0x2c); /* 0x3186a: adds r0, #0x2c */
    *(float *)(r0 + (0)) = s0; /* 0x3186c: vstr s0, [r0] */
    flags_sub(r0, 0x20, &n, &z, &c, &v); r0 = r0 - (0x20); /* 0x31870: subs r0, #0x20 */
    s1 = *(float *)(r0 + (0)); /* 0x31872: vldr s1, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31876: vldr s2, [r0, #4] */
    flags_add(r0, 0x20, &n, &z, &c, &v); r0 = r0 + (0x20); /* 0x3187a: adds r0, #0x20 */
    s1 = (s0 * s1); /* 0x3187c: vmul.f32 s1, s0, s1 */
    s6 = *(float *)(r0 + (4)); /* 0x31880: vldr s6, [r0, #4] */
    flags_sub(r0, 0x20, &n, &z, &c, &v); r0 = r0 - (0x20); /* 0x31884: subs r0, #0x20 */
    s3 = *(float *)(r0 + (8)); /* 0x31886: vldr s3, [r0, #8] */
    flags_add(r0, 0x20, &n, &z, &c, &v); r0 = r0 + (0x20); /* 0x3188a: adds r0, #0x20 */
    s1 = s1 + (s6 * s2); /* 0x3188c: vmla.f32 s1, s6, s2 */
    s4 = *(float *)(r0 + (8)); /* 0x31890: vldr s4, [r0, #8] */
    flags_add(r0, 0x10, &n, &z, &c, &v); r0 = r0 + (0x10); /* 0x31894: adds r0, #0x10 */
    r2 = r0 - (0x10); /* 0x31896: sub.w r2, r0, #0x10 */
    r1 = r0 - (0x20); /* 0x3189a: sub.w r1, r0, #0x20 */
    s2 = *(float *)(r2 + (12)); /* 0x3189e: vldr s2, [r2, #12] */
    s1 = s1 + (s4 * s3); /* 0x318a2: vmla.f32 s1, s4, s3 */
    r2 = r0 - (0x30); /* 0x318a6: sub.w r2, r0, #0x30 */
    s7 = *(float *)(r1 + (4)); /* 0x318aa: vldr s7, [r1, #4] */
    s5 = *(float *)(r2 + (12)); /* 0x318ae: vldr s5, [r2, #12] */
    s3 = *(float *)(r0 + (4)); /* 0x318b2: vldr s3, [r0, #4] */
    s8 = *(float *)(r1 + (12)); /* 0x318b6: vldr s8, [r1, #12] */
    s1 = s1 + (s2 * s5); /* 0x318ba: vmla.f32 s1, s2, s5 */
    s2 = *(float *)(r1 + (8)); /* 0x318be: vldr s2, [r1, #8] */
    s5 = *(float *)(r0 + (8)); /* 0x318c2: vldr s5, [r0, #8] */
    s9 = *(float *)(r1 + (0)); /* 0x318c6: vldr s9, [r1] */
    r3 = r0 - (0x10); /* 0x318ca: sub.w r3, r0, #0x10 */
    r2 = r0 + (0x1c); /* 0x318ce: add.w r2, r0, #0x1c */
    s1 = s1 - (s3 * s7); /* 0x318d2: vmls.f32 s1, s3, s7 */
    s7 = *(float *)(r0 + (12)); /* 0x318d6: vldr s7, [r0, #12] */
    r1 = r0 + (0x10); /* 0x318da: add.w r1, r0, #0x10 */
    s1 = s1 - (s5 * s2); /* 0x318de: vmls.f32 s1, s5, s2 */
    s1 = s1 - (s7 * s8); /* 0x318e2: vmls.f32 s1, s7, s8 */
    s2 = (s1 / s9); /* 0x318e6: vdiv.f32 s2, s1, s9 */
    *(float *)(r0 + (0)) = s2; /* 0x318ea: vstr s2, [r0] */
    *(float *)(r3 + (12)) = s4; /* 0x318ee: vstr s4, [r3, #12] */
    *(float *)(r3 + (8)) = s6; /* 0x318f2: vstr s6, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x318f6: vstr s0, [r3, #4] */
    *(float *)(r0 + (12)) = s5; /* 0x318fa: vstr s5, [r0, #12] */
    *(float *)(r0 + (8)) = s3; /* 0x318fe: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31902: vstr s2, [r0, #4] */
    *(float *)(r2 + (0)) = s2; /* 0x31906: vstr s2, [r2] */
    s0 = *(float *)(r1 + (0)); /* 0x3190a: vldr s0, [r1] */
    s1 = *(float *)(r1 + (4)); /* 0x3190e: vldr s1, [r1, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x31912: vldr s3, [r2, #4] */
    s0 = (s2 * s0); /* 0x31916: vmul.f32 s0, s2, s0 */
    s5 = *(float *)(r1 + (8)); /* 0x3191a: vldr s5, [r1, #8] */
    s4 = *(float *)(r2 + (8)); /* 0x3191e: vldr s4, [r2, #8] */
    r3 = (uintptr_t)((uint8_t *)state + 88); /* 0x31922: ldr r3, [pc, #0x3f4] */
    flags_add(r0, 0x28, &n, &z, &c, &v); r0 = r0 + (0x28); /* 0x31924: adds r0, #0x28 */
    s0 = s0 + (s3 * s1); /* 0x31926: vmla.f32 s0, s3, s1 */
    s1 = *(float *)(r0 + (4)); /* 0x3192a: vldr s1, [r0, #4] */
    s6 = *(float *)(r3 + (0)); /* 0x3192e: vldr s6, [r3] */
    r1 = r0 + (0x18); /* 0x31932: add.w r1, r0, #0x18 */
    s0 = s0 + (s4 * s5); /* 0x31936: vmla.f32 s0, s4, s5 */
    s5 = *(float *)(r3 + (4)); /* 0x3193a: vldr s5, [r3, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x3193e: vldr s4, [r0, #8] */
    r3 = r0 + (0xc); /* 0x31942: add.w r3, r0, #0xc */
    s0 = s0 - (s1 * s6); /* 0x31946: vmls.f32 s0, s1, s6 */
    s0 = s0 - (s4 * s5); /* 0x3194a: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x3194e: vstr s0, [r0] */
    *(float *)(r2 + (8)) = s3; /* 0x31952: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s2; /* 0x31956: vstr s2, [r2, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x3195a: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x3195e: vstr s0, [r0, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x31962: vstr s0, [r1] */
    s1 = *(float *)(r3 + (0)); /* 0x31966: vldr s1, [r3] */
    s4 = *(float *)(r3 + (4)); /* 0x3196a: vldr s4, [r3, #4] */
    s5 = *(float *)(r3 + (8)); /* 0x3196e: vldr s5, [r3, #8] */
    s1 = (s0 * s1); /* 0x31972: vmul.f32 s1, s0, s1 */
    s3 = *(float *)(r1 + (4)); /* 0x31976: vldr s3, [r1, #4] */
    s2 = *(float *)(r1 + (8)); /* 0x3197a: vldr s2, [r1, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 96); /* 0x3197e: ldr r2, [pc, #0x39c] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x31980: adds r0, #0x24 */
    s1 = s1 + (s3 * s4); /* 0x31982: vmla.f32 s1, s3, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31986: vldr s4, [r2] */
    s1 = s1 + (s2 * s5); /* 0x3198a: vmla.f32 s1, s2, s5 */
    s2 = *(float *)(r0 + (4)); /* 0x3198e: vldr s2, [r0, #4] */
    s5 = *(float *)(r2 + (4)); /* 0x31992: vldr s5, [r2, #4] */
    s1 = s1 - (s2 * s4); /* 0x31996: vmls.f32 s1, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x3199a: vldr s4, [r0, #8] */
    s1 = s1 - (s4 * s5); /* 0x3199e: vmls.f32 s1, s4, s5 */
    s4 = 0x1.0a3d700000000p-3f; /* 0x319a2: vldr s4, [pc, #892] */
    *(float *)(r0 + (0)) = s1; /* 0x319a6: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x319aa: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x319ae: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x319b2: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x319b6: vstr s1, [r0, #4] */
    s1 = (s1 * s4); /* 0x319ba: vmul.f32 s1, s1, s4 */
    *(float *)(r5 + (0)) = s1; /* 0x319be: vstr s1, [r5] */
    s30 = 0x1.99999a0000000p-3f; /* 0x319c2: vldr s30, [pc, #864] */
    s0 = *(float *)(r5 + (4)); /* 0x319c6: vldr s0, [r5, #4] */
    s27 = 3.000000e+00f; /* 0x319ca: vmov.f32 s27, #3.000000e+00 */
    *(float *)(sp + (48)) = s0; /* 0x319ce: vstr s0, [sp, #48] */
    s2 = (s1 - s0); /* 0x319d2: vsub.f32 s2, s1, s0 */
    s28 = 2.000000e+00f; /* 0x319d6: vmov.f32 s28, #2.000000e+00 */
    r10 = sp + (0x30); /* 0x319da: add.w r10, sp, #0x30 */
    r9 = sp; /* 0x319de: mov r9, sp */
    s1 = (s2 / s27); /* 0x319e0: vdiv.f32 s1, s2, s27 */
    s2 = (s0 + s1); /* 0x319e4: vadd.f32 s2, s0, s1 */
    *(float *)(sp + (52)) = s2; /* 0x319e8: vstr s2, [sp, #52] */
    s2 = s0; /* 0x319ec: vmov.f32 s2, s0 */
    s0 = s0 + (s1 * s27); /* 0x319f0: vmla.f32 s0, s1, s27 */
    s2 = s2 + (s1 * s28); /* 0x319f4: vmla.f32 s2, s1, s28 */
    *(float *)(sp + (56)) = s2; /* 0x319f8: vstr s2, [sp, #56] */
    *(float *)(sp + (60)) = s0; /* 0x319fc: vstr s0, [sp, #60] */
    s26 = 0x1.4000000000000p+5f; /* 0x31a00: vldr s26, [pc, #-464] */
    s29 = -0x1.4000000000000p+5f; /* 0x31a04: vldr s29, [pc, #800] */
    s17 = 1.000000e+00f; /* 0x31a08: vmov.f32 s17, #1.000000e+00 */
    r11 = 0x4; /* 0x31a0c: mov.w r11, #0x4 */
L31a10: s0 = *(float *)(r10 + (0)); /* 0x31a10: vldr s0, [r10] */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x31a14: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31a18: vmrs APSR_nzcv, fpscr */
    ; /* 0x31a1c: ite lo */
    if (!c) { s1 = -(s0); } /* 0x31a1e: vneglo.f32 s1, s0 */
    if (c) { s1 = s0; } /* 0x31a22: vmovhs.f32 s1, s0 */
    fn = (s0 < s26); fz = (s0 == s26); fv = (s0 != s0 || s26 != s26); fc = !fn; /* 0x31a26: vcmpe.f32 s0, s26 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31a2a: vmrs APSR_nzcv, fpscr */
    ; /* 0x31a2e: it ge */
    if (n == v) { s0 = s26; } /* 0x31a30: vmovge.f32 s0, s26 */
    if (n == v) { goto L31a72; } /* 0x31a34: bge 0x31a72 */
    fn = (s0 < s29); fz = (s0 == s29); fv = (s0 != s0 || s29 != s29); fc = !fn; /* 0x31a36: vcmpe.f32 s0, s29 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31a3a: vmrs APSR_nzcv, fpscr */
    ; /* 0x31a3e: it ls */
    if (!c || z) { s0 = s29; } /* 0x31a40: vmovls.f32 s0, s29 */
    if (!c || z) { goto L31a72; } /* 0x31a44: bls 0x31a72 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x31a46: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31a4a: vmrs APSR_nzcv, fpscr */
    s0 = s30; /* 0x31a4e: vmov.f32 s0, s30 */
    s0 = -(s0 * s1); /* 0x31a52: vnmul.f32 s0, s0, s1 */
    if (z || n != v) { goto L31a66; } /* 0x31a56: ble 0x31a66 */
    s0 = marshell_exp(s0); /* 0x31a58: bl 0x30418 */
    s0 = (s17 - s0); /* 0x31a5c: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s26); /* 0x31a60: vmul.f32 s0, s0, s26 */
    goto L31a72; /* 0x31a64: b 0x31a72 */
L31a66: s0 = marshell_exp(s0); /* 0x31a66: bl 0x30418 */
    s0 = (s17 - s0); /* 0x31a6a: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s29); /* 0x31a6e: vmul.f32 s0, s0, s29 */
L31a72: flags_sub(r11, 0x1, &n, &z, &c, &v); r11 = r11 - (0x1); /* 0x31a72: subs.w r11, r11, #0x1 */
    r10 = r10 + (0x4); /* 0x31a76: add.w r10, r10, #0x4 */
    *(float *)r9 = s0; r9 += 4; /* 0x31a7a: vstmia r9!, {s0} */
    if (!z) { goto L31a10; } /* 0x31a7e: bne 0x31a10 */
    s26 = fir_push(&fir_input, (const float *)(sp + 0), knob_curve + 513, s16); goto L31ae0;
L31ae0: s0 = 0x1.99999a0000000p-4f; /* 0x31ae0: vldr s0, [pc, #592] */
    r0 = (uintptr_t)((uint8_t *)state + 412); /* 0x31ae4: ldr r0, [pc, #0x250] */
    r12 = 0xbfc00000u; /* 0x31ae6: ldr.w r12, [pc, #0x254] */
    s1 = (s26 * s0); /* 0x31aea: vmul.f32 s1, s26, s0 */
    s0 = *(float *)(r5 + (0)); /* 0x31aee: vldr s0, [r5] */
    r2 = r0 - (0x20); /* 0x31af2: sub.w r2, r0, #0x20 */
    *(float *)(r5 + (4)) = s0; /* 0x31af6: vstr s0, [r5, #4] */
    *(float *)(r0 + (0)) = s1; /* 0x31afa: vstr s1, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x31afe: vldr s0, [r2] */
    s13 = *(float *)(r2 + (4)); /* 0x31b02: vldr s13, [r2, #4] */
    s5 = *(float *)(r0 + (4)); /* 0x31b06: vldr s5, [r0, #4] */
    s0 = (s1 * s0); /* 0x31b0a: vmul.f32 s0, s1, s0 */
    s14 = *(float *)(r2 + (8)); /* 0x31b0e: vldr s14, [r2, #8] */
    s3 = *(float *)(r0 + (8)); /* 0x31b12: vldr s3, [r0, #8] */
    s8 = *(float *)(r2 + (12)); /* 0x31b16: vldr s8, [r2, #12] */
    s0 = s0 + (s5 * s13); /* 0x31b1a: vmla.f32 s0, s5, s13 */
    s7 = *(float *)(r0 + (12)); /* 0x31b1e: vldr s7, [r0, #12] */
    r1 = r0 + (0x10); /* 0x31b22: add.w r1, r0, #0x10 */
    r3 = r0 - (0x10); /* 0x31b26: sub.w r3, r0, #0x10 */
    s2 = *(float *)(r1 + (4)); /* 0x31b2a: vldr s2, [r1, #4] */
    s9 = *(float *)(r3 + (4)); /* 0x31b2e: vldr s9, [r3, #4] */
    s0 = s0 + (s3 * s14); /* 0x31b32: vmla.f32 s0, s3, s14 */
    s10 = *(float *)(r3 + (8)); /* 0x31b36: vldr s10, [r3, #8] */
    s4 = *(float *)(r1 + (8)); /* 0x31b3a: vldr s4, [r1, #8] */
    s11 = *(float *)(r1 + (12)); /* 0x31b3e: vldr s11, [r1, #12] */
    s12 = *(float *)(r3 + (12)); /* 0x31b42: vldr s12, [r3, #12] */
    s6 = *(float *)(r3 + (0)); /* 0x31b46: vldr s6, [r3] */
    s0 = s0 + (s7 * s8); /* 0x31b4a: vmla.f32 s0, s7, s8 */
    r3 = sp + (0x10); /* 0x31b4e: add r3, sp, #0x10 */
    r2 = sp + (0x20); /* 0x31b50: add r2, sp, #0x20 */
    s0 = s0 - (s2 * s9); /* 0x31b52: vmls.f32 s0, s2, s9 */
    s0 = s0 - (s4 * s10); /* 0x31b56: vmls.f32 s0, s4, s10 */
    s0 = s0 - (s11 * s12); /* 0x31b5a: vmls.f32 s0, s11, s12 */
    s26 = (s0 / s6); /* 0x31b5e: vdiv.f32 s26, s0, s6 */
    *(float *)(r1 + (0)) = s26; /* 0x31b62: vstr s26, [r1] */
    *(float *)(r0 + (12)) = s3; /* 0x31b66: vstr s3, [r0, #12] */
    *(float *)(r0 + (8)) = s5; /* 0x31b6a: vstr s5, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31b6e: vstr s1, [r0, #4] */
    *(float *)(r1 + (12)) = s4; /* 0x31b72: vstr s4, [r1, #12] */
    *(float *)(r1 + (8)) = s2; /* 0x31b76: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s26; /* 0x31b7a: vstr s26, [r1, #4] */
    *(float *)(r5 + (8)) = s26; /* 0x31b7e: vstr s26, [r5, #8] */
    s1 = *(float *)(r5 + (12)); /* 0x31b82: vldr s1, [r5, #12] */
    s3 = 1.500000e+00f; /* 0x31b86: vmov.f32 s3, #1.500000e+00 */
    s4 = -1.500000e+00f; /* 0x31b8a: vmov.f32 s4, #-1.500000e+00 */
    s5 = -7.000000e+00f; /* 0x31b8e: vmov.f32 s5, #-7.000000e+00 */
    s6 = 0x1.0000000000000p-10f; /* 0x31b92: vldr s6, [pc, #428] */
    s2 = (s26 - s1); /* 0x31b96: vsub.f32 s2, s26, s1 */
    s7 = s1; /* 0x31b9a: vmov.f32 s7, s1 */
    *(float *)(sp + (16)) = s1; /* 0x31b9e: vstr s1, [sp, #16] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x31ba2: movs r0, #0x0 */
    s0 = (s2 / s27); /* 0x31ba4: vdiv.f32 s0, s2, s27 */
    s2 = s1; /* 0x31ba8: vmov.f32 s2, s1 */
    s2 = s2 + (s0 * s28); /* 0x31bac: vmla.f32 s2, s0, s28 */
    s7 = s7 + (s0 * s27); /* 0x31bb0: vmla.f32 s7, s0, s27 */
    s0 = (s1 + s0); /* 0x31bb4: vadd.f32 s0, s1, s0 */
    *(float *)(sp + (20)) = s0; /* 0x31bb8: vstr s0, [sp, #20] */
    *(float *)(sp + (24)) = s2; /* 0x31bbc: vstr s2, [sp, #24] */
    *(float *)(sp + (28)) = s7; /* 0x31bc0: vstr s7, [sp, #28] */
L31bc4: r1 = r3 + (((uint32_t)r0 << 2)); /* 0x31bc4: add.w r1, r3, r0, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x31bc8: vldr s0, [r1] */
    r1 = to_bits(s0); /* 0x31bcc: vmov r1, s0 */
    fn = (s16 < s0); fz = (s16 == s0); fv = (s16 != s16 || s0 != s0); fc = !fn; /* 0x31bd0: vcmpe.f32 s16, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31bd4: vmrs APSR_nzcv, fpscr */
    s1 = -(s0); /* 0x31bd8: vneg.f32 s1, s0 */
    s1 = (!z && n == v) ? s1 : s0; /* 0x31bdc: vselgt.f32 s1, s1, s0 */
    flags_sub(r1, 0x3fc00000, &n, &z, &c, &v); /* 0x31be0: cmp.w r1, #0x3fc00000 */
    ; /* 0x31be4: itt ge */
    if (n == v) { r1 = r2 + (((uint32_t)r0 << 2)); } /* 0x31be6: addge.w r1, r2, r0, lsl #2 */
    if (n == v) { *(float *)(r1 + (0)) = s3; } /* 0x31bea: vstrge s3, [r1] */
    if (n == v) { goto L31c54; } /* 0x31bee: bge 0x31c54 */
    r1 = to_bits(s0); /* 0x31bf0: vmov r1, s0 */
    flags_sub(r1, r12, &n, &z, &c, &v); /* 0x31bf4: cmp r1, r12 */
    ; /* 0x31bf6: itt hs */
    if (c) { r1 = r2 + (((uint32_t)r0 << 2)); } /* 0x31bf8: addhs.w r1, r2, r0, lsl #2 */
    if (c) { *(float *)(r1 + (0)) = s4; } /* 0x31bfc: vstrhs s4, [r1] */
    if (c) { goto L31c54; } /* 0x31c00: bhs 0x31c54 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x31c02: vcmpe.f32 s0, #0 */
    r1 = r2 + (((uint32_t)r0 << 2)); /* 0x31c06: add.w r1, r2, r0, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31c0a: vmrs APSR_nzcv, fpscr */
    s0 = (s1 * s5); /* 0x31c0e: vmul.f32 s0, s1, s5 */
    s2 = s17; /* 0x31c12: vmov.f32 s2, s17 */
    s2 = s2 + (s0 * s6); /* 0x31c16: vmla.f32 s2, s0, s6 */
    s0 = (s2 * s2); /* 0x31c1a: vmul.f32 s0, s2, s2 */
    s0 = (s0 * s0); /* 0x31c1e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31c22: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31c26: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31c2a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31c2e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31c32: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31c36: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31c3a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31c3e: vmul.f32 s0, s0, s0 */
    s0 = (s17 - s0); /* 0x31c42: vsub.f32 s0, s17, s0 */
    ; /* 0x31c46: ite gt */
    if (!z && n == v) { s0 = (s0 * s3); } /* 0x31c48: vmulgt.f32 s0, s0, s3 */
    if (z || n != v) { s0 = (s0 * s4); } /* 0x31c4c: vmulle.f32 s0, s0, s4 */
    *(float *)(r1 + (0)) = s0; /* 0x31c50: vstr s0, [r1] */
L31c54: flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x31c54: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x31c56: cmp r0, #0x4 */
    if (n != v) { goto L31bc4; } /* 0x31c58: blt 0x31bc4 */
    s29 = fir_push(&fir_output, (const float *)(sp + 32), knob_curve + 513, s16); goto L31cb8;
L31cb8: r12 = (uintptr_t)((uint8_t *)state + 468); /* 0x31cb8: ldr.w r12, [pc, #0x8c] */
    *(float *)(r5 + (12)) = s26; /* 0x31cbc: vstr s26, [r5, #12] */
    r1 = r12 - (0x18); /* 0x31cc0: sub.w r1, r12, #0x18 */
    *(float *)(r12 + (0)) = s29; /* 0x31cc4: vstr s29, [r12] */
    s0 = *(float *)(r1 + (0)); /* 0x31cc8: vldr s0, [r1] */
    r0 = r1 + (0x48); /* 0x31ccc: add.w r0, r1, #0x48 */
    r11 = r1 + (0x24); /* 0x31cd0: add.w r11, r1, #0x24 */
    s8 = *(float *)(r1 + (4)); /* 0x31cd4: vldr s8, [r1, #4] */
    s9 = *(float *)(r1 + (8)); /* 0x31cd8: vldr s9, [r1, #8] */
    r9 = r1 + (0x30); /* 0x31cdc: add.w r9, r1, #0x30 */
    r1 = r0 - (0x3c); /* 0x31ce0: sub.w r1, r0, #0x3c */
    s1 = (s29 * s0); /* 0x31ce4: vmul.f32 s1, s29, s0 */
    s6 = *(float *)(r1 + (4)); /* 0x31ce8: vldr s6, [r1, #4] */
    s5 = *(float *)(r1 + (8)); /* 0x31cec: vldr s5, [r1, #8] */
    s4 = *(float *)(r1 + (0)); /* 0x31cf0: vldr s4, [r1] */
    s2 = *(float *)(r12 + (4)); /* 0x31cf4: vldr s2, [r12, #4] */
    s7 = *(float *)(r12 + (8)); /* 0x31cf8: vldr s7, [r12, #8] */
    s3 = *(float *)(r11 + (4)); /* 0x31cfc: vldr s3, [r11, #4] */
    s0 = *(float *)(r11 + (8)); /* 0x31d00: vldr s0, [r11, #8] */
    r2 = r0 + (0x18); /* 0x31d04: add.w r2, r0, #0x18 */
    r10 = r0 + (0xc); /* 0x31d08: add.w r10, r0, #0xc */
    r3 = r0 + (0x24); /* 0x31d0c: add.w r3, r0, #0x24 */
    r1 = r0 + (0x3c); /* 0x31d10: add.w r1, r0, #0x3c */
    goto L31d4c; /* 0x31d14: b 0x31d4c */
L31d4c: s1 = s1 + (s2 * s8); /* 0x31d4c: vmla.f32 s1, s2, s8 */
    lr = r0 - (0xc); /* 0x31d50: sub.w lr, r0, #0xc */
    s1 = s1 + (s7 * s9); /* 0x31d54: vmla.f32 s1, s7, s9 */
    s1 = s1 - (s3 * s6); /* 0x31d58: vmls.f32 s1, s3, s6 */
    s1 = s1 - (s0 * s5); /* 0x31d5c: vmls.f32 s1, s0, s5 */
    s0 = (s1 / s4); /* 0x31d60: vdiv.f32 s0, s1, s4 */
    *(float *)(r11 + (0)) = s0; /* 0x31d64: vstr s0, [r11] */
    *(float *)(r12 + (8)) = s2; /* 0x31d68: vstr s2, [r12, #8] */
    *(float *)(r12 + (4)) = s29; /* 0x31d6c: vstr s29, [r12, #4] */
    *(float *)(r11 + (8)) = s3; /* 0x31d70: vstr s3, [r11, #8] */
    r12 = r0 - (0xc); /* 0x31d74: sub.w r12, r0, #0xc */
    *(float *)(r11 + (4)) = s0; /* 0x31d78: vstr s0, [r11, #4] */
    *(float *)(r12 + (0)) = s0; /* 0x31d7c: vstr s0, [r12] */
    s1 = *(float *)(r9 + (0)); /* 0x31d80: vldr s1, [r9] */
    s8 = *(float *)(r9 + (4)); /* 0x31d84: vldr s8, [r9, #4] */
    s9 = *(float *)(r9 + (8)); /* 0x31d88: vldr s9, [r9, #8] */
    r9 = r0 - (0xc); /* 0x31d8c: sub.w r9, r0, #0xc */
    s2 = (s0 * s1); /* 0x31d90: vmul.f32 s2, s0, s1 */
    s3 = *(float *)(r9 + (4)); /* 0x31d94: vldr s3, [r9, #4] */
    s7 = *(float *)(r9 + (8)); /* 0x31d98: vldr s7, [r9, #8] */
    r9 = (uintptr_t)((uint8_t *)state + 104); /* 0x31d9c: ldr.w r9, [pc, #0x16c] */
    r11 = r0 + (0x30); /* 0x31da0: add.w r11, r0, #0x30 */
    s2 = s2 + (s3 * s8); /* 0x31da4: vmla.f32 s2, s3, s8 */
    s1 = *(float *)(r0 + (4)); /* 0x31da8: vldr s1, [r0, #4] */
    s6 = *(float *)(r9 + (0)); /* 0x31dac: vldr s6, [r9] */
    s4 = *(float *)(r0 + (8)); /* 0x31db0: vldr s4, [r0, #8] */
    s5 = *(float *)(r9 + (4)); /* 0x31db4: vldr s5, [r9, #4] */
    r12 = r0 + (0x48); /* 0x31db8: add.w r12, r0, #0x48 */
    s2 = s2 + (s7 * s9); /* 0x31dbc: vmla.f32 s2, s7, s9 */
    r9 = r0 + (0x60); /* 0x31dc0: add.w r9, r0, #0x60 */
    s2 = s2 - (s1 * s6); /* 0x31dc4: vmls.f32 s2, s1, s6 */
    s2 = s2 - (s4 * s5); /* 0x31dc8: vmls.f32 s2, s4, s5 */
    *(float *)(r0 + (0)) = s2; /* 0x31dcc: vstr s2, [r0] */
    *(float *)(lr + (8)) = s3; /* 0x31dd0: vstr s3, [lr, #8] */
    *(float *)(lr + (4)) = s0; /* 0x31dd4: vstr s0, [lr, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x31dd8: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31ddc: vstr s2, [r0, #4] */
    *(float *)(r2 + (0)) = s2; /* 0x31de0: vstr s2, [r2] */
    s0 = *(float *)(r10 + (0)); /* 0x31de4: vldr s0, [r10] */
    s8 = *(float *)(r10 + (4)); /* 0x31de8: vldr s8, [r10, #4] */
    s9 = *(float *)(r10 + (8)); /* 0x31dec: vldr s9, [r10, #8] */
    s1 = (s2 * s0); /* 0x31df0: vmul.f32 s1, s2, s0 */
    s0 = *(float *)(r2 + (4)); /* 0x31df4: vldr s0, [r2, #4] */
    s7 = *(float *)(r2 + (8)); /* 0x31df8: vldr s7, [r2, #8] */
    r10 = (uintptr_t)((uint8_t *)state + 112); /* 0x31dfc: ldr.w r10, [pc, #0x110] */
    flags_add(r0, 0x54, &n, &z, &c, &v); r0 = r0 + (0x54); /* 0x31e00: adds r0, #0x54 */
    s1 = s1 + (s0 * s8); /* 0x31e02: vmla.f32 s1, s0, s8 */
    s3 = *(float *)(r3 + (4)); /* 0x31e06: vldr s3, [r3, #4] */
    s6 = *(float *)(r10 + (0)); /* 0x31e0a: vldr s6, [r10] */
    s5 = *(float *)(r3 + (8)); /* 0x31e0e: vldr s5, [r3, #8] */
    s4 = *(float *)(r10 + (4)); /* 0x31e12: vldr s4, [r10, #4] */
    r10 = r0 + (0x18); /* 0x31e16: add.w r10, r0, #0x18 */
    s1 = s1 + (s7 * s9); /* 0x31e1a: vmla.f32 s1, s7, s9 */
    s1 = s1 - (s3 * s6); /* 0x31e1e: vmls.f32 s1, s3, s6 */
    s1 = s1 - (s5 * s4); /* 0x31e22: vmls.f32 s1, s5, s4 */
    s4 = 5.000000e-01f; /* 0x31e26: vmov.f32 s4, #5.000000e-01 */
    *(float *)(r3 + (0)) = s1; /* 0x31e2a: vstr s1, [r3] */
    *(float *)(r2 + (8)) = s0; /* 0x31e2e: vstr s0, [r2, #8] */
    *(float *)(r2 + (4)) = s2; /* 0x31e32: vstr s2, [r2, #4] */
    *(float *)(r3 + (8)) = s3; /* 0x31e36: vstr s3, [r3, #8] */
    *(float *)(r3 + (4)) = s1; /* 0x31e3a: vstr s1, [r3, #4] */
    *(float *)(r1 + (0)) = s1; /* 0x31e3e: vstr s1, [r1] */
    s0 = *(float *)(r11 + (0)); /* 0x31e42: vldr s0, [r11] */
    s5 = *(float *)(r11 + (4)); /* 0x31e46: vldr s5, [r11, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x31e4a: vldr s2, [r1, #4] */
    s0 = (s1 * s0); /* 0x31e4e: vmul.f32 s0, s1, s0 */
    r2 = (uintptr_t)((uint8_t *)state + 128); /* 0x31e52: ldr r2, [pc, #0xc0] */
    s10 = *(float *)(r11 + (8)); /* 0x31e54: vldr s10, [r11, #8] */
    r3 = r2 - (0x8); /* 0x31e58: sub.w r3, r2, #0x8 */
    s0 = s0 + (s2 * s5); /* 0x31e5c: vmla.f32 s0, s2, s5 */
    s9 = *(float *)(r1 + (8)); /* 0x31e60: vldr s9, [r1, #8] */
    s6 = *(float *)(r3 + (0)); /* 0x31e64: vldr s6, [r3] */
    s3 = *(float *)(r12 + (4)); /* 0x31e68: vldr s3, [r12, #4] */
    s7 = *(float *)(r12 + (8)); /* 0x31e6c: vldr s7, [r12, #8] */
    s8 = *(float *)(r3 + (4)); /* 0x31e70: vldr s8, [r3, #4] */
    s0 = s0 + (s9 * s10); /* 0x31e74: vmla.f32 s0, s9, s10 */
    s0 = s0 - (s3 * s6); /* 0x31e78: vmls.f32 s0, s3, s6 */
    s0 = s0 - (s7 * s8); /* 0x31e7c: vmls.f32 s0, s7, s8 */
    *(float *)(r12 + (0)) = s0; /* 0x31e80: vstr s0, [r12] */
    *(float *)(r1 + (8)) = s2; /* 0x31e84: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31e88: vstr s1, [r1, #4] */
    *(float *)(r12 + (8)) = s3; /* 0x31e8c: vstr s3, [r12, #8] */
    *(float *)(r12 + (4)) = s0; /* 0x31e90: vstr s0, [r12, #4] */
    *(float *)(r9 + (0)) = s0; /* 0x31e94: vstr s0, [r9] */
    s1 = *(float *)(r0 + (0)); /* 0x31e98: vldr s1, [r0] */
    s5 = *(float *)(r0 + (4)); /* 0x31e9c: vldr s5, [r0, #4] */
    s3 = *(float *)(r9 + (4)); /* 0x31ea0: vldr s3, [r9, #4] */
    s1 = (s0 * s1); /* 0x31ea4: vmul.f32 s1, s0, s1 */
    s10 = *(float *)(r0 + (8)); /* 0x31ea8: vldr s10, [r0, #8] */
    s9 = *(float *)(r9 + (8)); /* 0x31eac: vldr s9, [r9, #8] */
    s8 = *(float *)(r2 + (0)); /* 0x31eb0: vldr s8, [r2] */
    s1 = s1 + (s3 * s5); /* 0x31eb4: vmla.f32 s1, s3, s5 */
    s2 = *(float *)(r10 + (4)); /* 0x31eb8: vldr s2, [r10, #4] */
    s7 = *(float *)(r2 + (4)); /* 0x31ebc: vldr s7, [r2, #4] */
    s6 = *(float *)(r10 + (8)); /* 0x31ec0: vldr s6, [r10, #8] */
    s1 = s1 + (s9 * s10); /* 0x31ec4: vmla.f32 s1, s9, s10 */
    s1 = s1 - (s2 * s8); /* 0x31ec8: vmls.f32 s1, s2, s8 */
    s1 = s1 - (s6 * s7); /* 0x31ecc: vmls.f32 s1, s6, s7 */
    *(float *)(r10 + (0)) = s1; /* 0x31ed0: vstr s1, [r10] */
    *(float *)(r9 + (8)) = s3; /* 0x31ed4: vstr s3, [r9, #8] */
    *(float *)(r9 + (4)) = s0; /* 0x31ed8: vstr s0, [r9, #4] */
    *(float *)(r10 + (8)) = s2; /* 0x31edc: vstr s2, [r10, #8] */
    *(float *)(r10 + (4)) = s1; /* 0x31ee0: vstr s1, [r10, #4] */
    s0 = (s1 * s4); /* 0x31ee4: vmul.f32 s0, s1, s4 */
    s1 = *(float *)(r5 + (60)); /* 0x31ee8: vldr s1, [r5, #60] */
    s0 = (s0 * s1); /* 0x31eec: vmul.f32 s0, s0, s1 */
    *(float *)(r6 + (0)) = s0; /* 0x31ef0: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x31ef4: vstr s0, [r6, #4] */
L31ef8: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x31ef8: adds r4, r4, #0x2 */
    flags_sub(r4, r7, &n, &z, &c, &v); /* 0x31efa: cmp r4, r7 */
    if (n != v) { goto L31488; } /* 0x31efc: blt.w 0x31488 */
    ; /* 0x31f02: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x31f08: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
