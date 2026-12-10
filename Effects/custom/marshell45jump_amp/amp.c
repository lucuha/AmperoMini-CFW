/* C transcription of Marshell45Jump. Stock AMP SHA-256: 09519df2c8c5196609300d3693fd3f021a76f895748a87c2dd32ce982b243b3f */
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
    ; /* 0x32218: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    s1 = 0x1.3333340000000p-4f; /* 0x3221c: vldr s1, [pc, #436] */
    s5 = 0x1.0c653e0000000p-6f; /* 0x32220: vldr s5, [pc, #436] */
    s7 = 0x1.a7da0e0000000p-7f; /* 0x32224: vldr s7, [pc, #436] */
    s2 = 0x1.3dbd660000000p-5f; /* 0x32228: vldr s2, [pc, #436] */
    s17 = 0x1.03c9fa0000000p-6f; /* 0x3222c: vldr s17, [pc, #436] */
    s19 = 0x1.6103e20000000p-5f; /* 0x32230: vldr s19, [pc, #436] */
    s22 = 0x1.7a7a040000000p-7f; /* 0x32234: vldr s22, [pc, #436] */
    s18 = 0x1.ac45220000000p-6f; /* 0x32238: vldr s18, [pc, #436] */
    s20 = 0x1.37d20c0000000p-4f; /* 0x3223c: vldr s20, [pc, #436] */
    s21 = 0x1.2e88500000000p-4f; /* 0x32240: vldr s21, [pc, #436] */
    s23 = 0x1.871e380000000p-6f; /* 0x32244: vldr s23, [pc, #436] */
    s11 = 0x1.3eaeba0000000p-1f; /* 0x32248: vldr s11, [pc, #436] */
    s13 = 0x1.b71cda0000000p+0f; /* 0x3224c: vldr s13, [pc, #436] */
    s15 = 0x1.9033a40000000p+0f; /* 0x32250: vldr s15, [pc, #436] */
    s16 = 0x1.e1b8820000000p-2f; /* 0x32254: vldr s16, [pc, #436] */
    s14 = 3.000000e+00f; /* 0x32258: vmov.f32 s14, #3.000000e+00 */
    s24 = 0x1.2f31900000000p+0f; /* 0x3225c: vldr s24, [pc, #432] */
    s3 = 0x1.27c8e80000000p-5f; /* 0x32260: vldr s3, [pc, #432] */
    s27 = 0x1.6867380000000p+1f; /* 0x32264: vldr s27, [pc, #432] */
    s4 = 0x1.2f1fa60000000p-7f; /* 0x32268: vldr s4, [pc, #432] */
    s25 = 0x1.b538c60000000p-7f; /* 0x3226c: vldr s25, [pc, #432] */
    s26 = 0x1.9727d40000000p+1f; /* 0x32270: vldr s26, [pc, #432] */
    s28 = 0x1.0642a00000000p-5f; /* 0x32274: vldr s28, [pc, #432] */
    s29 = 0x1.a360a20000000p-1f; /* 0x32278: vldr s29, [pc, #432] */
    s12 = 0x1.99999a0000000p-6f; /* 0x3227c: vldr s12, [pc, #432] */
    s6 = 0x1.fde45c0000000p-7f; /* 0x32280: vldr s6, [pc, #432] */
    s8 = 0x1.5f4a480000000p-5f; /* 0x32284: vldr s8, [pc, #432] */
    s9 = 0x1.40294a0000000p-5f; /* 0x32288: vldr s9, [pc, #432] */
    s30 = 0x1.8160680000000p-7f; /* 0x3228c: vldr s30, [pc, #432] */
    s31 = 0x1.ad6eca0000000p-12f; /* 0x32290: vldr s31, [pc, #432] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x32294: ldr r0, [pc, #0x1b0] */
    s0 = *(float *)(r0 + (48)); /* 0x32296: vldr s0, [r0, #48] */
    s10 = (s0 * s1); /* 0x3229a: vmul.f32 s10, s0, s1 */
    s1 = *(float *)(r0 + (40)); /* 0x3229e: vldr s1, [r0, #40] */
    s3 = (s0 * s3); /* 0x322a2: vmul.f32 s3, s0, s3 */
    s2 = (s0 * s2); /* 0x322a6: vmul.f32 s2, s0, s2 */
    s24 = (s1 * s24); /* 0x322aa: vmul.f32 s24, s1, s24 */
    s27 = (s1 * s27); /* 0x322ae: vmul.f32 s27, s1, s27 */
    s3 = s3 - (s1 * s26); /* 0x322b2: vmls.f32 s3, s1, s26 */
    s2 = s2 - (s1 * s5); /* 0x322b6: vmls.f32 s2, s1, s5 */
    s24 = s24 - (s0 * s25); /* 0x322ba: vmls.f32 s24, s0, s25 */
    s25 = *(float *)(r0 + (56)); /* 0x322be: vldr s25, [r0, #56] */
    s27 = s27 - (s0 * s28); /* 0x322c2: vmls.f32 s27, s0, s28 */
    s4 = (s0 * s4); /* 0x322c6: vmul.f32 s4, s0, s4 */
    s26 = (s10 * s25); /* 0x322ca: vmul.f32 s26, s10, s25 */
    s11 = (s1 * s11); /* 0x322ce: vmul.f32 s11, s1, s11 */
    s2 = s2 + (s25 * s21); /* 0x322d2: vmla.f32 s2, s25, s21 */
    s4 = s4 - (s1 * s29); /* 0x322d6: vmls.f32 s4, s1, s29 */
    s26 = s26 - (s0 * s19); /* 0x322da: vmls.f32 s26, s0, s19 */
    s19 = (s1 * s7); /* 0x322de: vmul.f32 s19, s1, s7 */
    s24 = s24 + (s11 * s0); /* 0x322e2: vmla.f32 s24, s11, s0 */
    s14 = (s1 * s14); /* 0x322e6: vmul.f32 s14, s1, s14 */
    s12 = (s0 * s12); /* 0x322ea: vmul.f32 s12, s0, s12 */
    s19 = s19 - (s0 * s22); /* 0x322ee: vmls.f32 s19, s0, s22 */
    s26 = s26 - (s25 * s20); /* 0x322f2: vmls.f32 s26, s25, s20 */
    s20 = (s1 * s5); /* 0x322f6: vmul.f32 s20, s1, s5 */
    s5 = (s1 * s13); /* 0x322fa: vmul.f32 s5, s1, s13 */
    s13 = (s1 * s15); /* 0x322fe: vmul.f32 s13, s1, s15 */
    s15 = (s1 * s16); /* 0x32302: vmul.f32 s15, s1, s16 */
    s20 = s20 + (s0 * s17); /* 0x32306: vmla.f32 s20, s0, s17 */
    s26 = s26 - (s5 * s0); /* 0x3230a: vmls.f32 s26, s5, s0 */
    s3 = s3 - (s5 * s0); /* 0x3230e: vmls.f32 s3, s5, s0 */
    s19 = s19 - (s25 * s23); /* 0x32312: vmls.f32 s19, s25, s23 */
    s27 = s27 + (s13 * s0); /* 0x32316: vmla.f32 s27, s13, s0 */
    s5 = (s0 * s0); /* 0x3231a: vmul.f32 s5, s0, s0 */
    s20 = s20 + (s25 * s18); /* 0x3231e: vmla.f32 s20, s25, s18 */
    s4 = s4 - (s15 * s0); /* 0x32322: vmls.f32 s4, s15, s0 */
    s2 = s2 + (s13 * s0); /* 0x32326: vmla.f32 s2, s13, s0 */
    s19 = s19 - (s15 * s0); /* 0x3232a: vmls.f32 s19, s15, s0 */
    s26 = s26 - (s14 * s25); /* 0x3232e: vmls.f32 s26, s14, s25 */
    s24 = s24 - (s5 * s6); /* 0x32332: vmls.f32 s24, s5, s6 */
    s20 = s20 + (s11 * s0); /* 0x32336: vmla.f32 s20, s11, s0 */
    s3 = s3 + (s5 * s8); /* 0x3233a: vmla.f32 s3, s5, s8 */
    s27 = s27 - (s5 * s9); /* 0x3233e: vmls.f32 s27, s5, s9 */
    s2 = s2 + (s14 * s25); /* 0x32342: vmla.f32 s2, s14, s25 */
    s19 = s19 - (s1 * s25); /* 0x32346: vmls.f32 s19, s1, s25 */
    s26 = s26 - (s1 * s7); /* 0x3234a: vmls.f32 s26, s1, s7 */
    s20 = s20 + (s1 * s25); /* 0x3234e: vmla.f32 s20, s1, s25 */
    s0 = 0x1.5314d60000000p-12f; /* 0x32352: vldr s0, [pc, #248] */
    r0 = (uintptr_t)((uint8_t *)state + 480); /* 0x32356: ldr r0, [pc, #0x108] */
    s2 = s2 - (s10 * s25); /* 0x32358: vmls.f32 s2, s10, s25 */
    s19 = s19 + (s12 * s25); /* 0x3235c: vmla.f32 s19, s12, s25 */
    s26 = s26 + (s5 * s8); /* 0x32360: vmla.f32 s26, s5, s8 */
    s20 = s20 - (s12 * s25); /* 0x32364: vmls.f32 s20, s12, s25 */
    s4 = s4 + (s5 * s30); /* 0x32368: vmla.f32 s4, s5, s30 */
    s13 = 0x1.faea6c0000000p-6f; /* 0x3236c: vldr s13, [pc, #224] */
    s2 = s2 - (s5 * s9); /* 0x32370: vmls.f32 s2, s5, s9 */
    s19 = s19 + (s5 * s30); /* 0x32374: vmla.f32 s19, s5, s30 */
    r1 = r0 - (0x10); /* 0x32378: sub.w r1, r0, #0x10 */
    s20 = s20 - (s5 * s6); /* 0x3237c: vmls.f32 s20, s5, s6 */
    s5 = (s26 - s0); /* 0x32380: vsub.f32 s5, s26, s0 */
    s15 = 0x1.498d980000000p-4f; /* 0x32384: vldr s15, [pc, #204] */
    s2 = (s2 - s31); /* 0x32388: vsub.f32 s2, s2, s31 */
    s16 = 0x1.1ae30a0000000p-4f; /* 0x3238c: vldr s16, [pc, #200] */
    s0 = (s19 + s0); /* 0x32390: vadd.f32 s0, s19, s0 */
    s6 = (s20 + s31); /* 0x32394: vadd.f32 s6, s20, s31 */
    s11 = 0x1.401fd60000000p-6f; /* 0x32398: vldr s11, [pc, #192] */
    s1 = (s24 + s13); /* 0x3239c: vadd.f32 s1, s24, s13 */
    *(float *)(r1 + (0)) = s6; /* 0x323a0: vstr s6, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x323a4: vstr s5, [r1, #4] */
    s3 = (s3 - s15); /* 0x323a8: vsub.f32 s3, s3, s15 */
    *(float *)(r1 + (8)) = s2; /* 0x323ac: vstr s2, [r1, #8] */
    s7 = (s27 + s16); /* 0x323b0: vadd.f32 s7, s27, s16 */
    *(float *)(r1 + (12)) = s0; /* 0x323b4: vstr s0, [r1, #12] */
    s4 = (s4 - s11); /* 0x323b8: vsub.f32 s4, s4, s11 */
    *(float *)(r0 + (0)) = s1; /* 0x323bc: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x323c0: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x323c4: vstr s7, [r0, #8] */
    *(float *)(r0 + (12)) = s4; /* 0x323c8: vstr s4, [r0, #12] */
    ; /* 0x323cc: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x323d0: bx lr */
}

static void update_presence(void)
{
    uintptr_t r0 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0;
    ; /* 0x32464: push {r4, r5, r6, lr} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x32466: ldr r0, [pc, #0x98] */
    s1 = 0x1.6b33340000000p+4f; /* 0x32468: vldr s1, [pc, #152] */
    s2 = 0x1.4000000000000p+5f; /* 0x3246c: vldr s2, [pc, #152] */
    ; /* 0x32470: vpush {d8, d9, d10} */
    s0 = *(float *)(r0 + (64)); /* 0x32474: vldr s0, [r0, #64] */
    s0 = (s0 * s1); /* 0x32478: vmul.f32 s0, s0, s1 */
    s1 = (s0 / s2); /* 0x3247c: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x32480: vmov.f32 s0, #1.000000e+01 */
    s0 = presence_power(s1); /* 0x32484: bl 0x30600 */
    s19 = 0x1.54a1060000000p+1f; /* 0x32488: vldr s19, [pc, #128] */
    s17 = s0; /* 0x3248c: vmov.f32 s17, s0 */
    s0 = s19; /* 0x32490: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, false); /* 0x32494: bl 0x30c64 */
    s1 = 0x1.3333340000000p-2f; /* 0x32498: vldr s1, [pc, #116] */
    s16 = 1.000000e+00f; /* 0x3249c: vmov.f32 s16, #1.000000e+00 */
    r4 = (uintptr_t)((uint8_t *)state + 528); /* 0x324a0: ldr r4, [pc, #0x70] */
    s18 = (s0 / s1); /* 0x324a2: vdiv.f32 s18, s0, s1 */
    s0 = s16; /* 0x324a6: vmov.f32 s0, s16 */
    s0 = s0 + (s18 * s17); /* 0x324aa: vmla.f32 s0, s18, s17 */
    *(float *)(r4 + (0)) = s0; /* 0x324ae: vstr s0, [r4] */
    s0 = s19; /* 0x324b2: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, true); /* 0x324b6: bl 0x302c8 */
    s21 = (s18 / s17); /* 0x324ba: vdiv.f32 s21, s18, s17 */
    s20 = -2.000000e+00f; /* 0x324be: vmov.f32 s20, #-2.000000e+00 */
    s1 = s16; /* 0x324c2: vmov.f32 s1, s16 */
    s0 = (s0 * s20); /* 0x324c6: vmul.f32 s0, s0, s20 */
    s1 = s1 - (s18 * s17); /* 0x324ca: vmls.f32 s1, s18, s17 */
    r5 = r4 + (0xc); /* 0x324ce: add.w r5, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x324d2: vstr s0, [r4, #4] */
    s0 = s19; /* 0x324d6: vmov.f32 s0, s19 */
    *(float *)(r4 + (8)) = s1; /* 0x324da: vstr s1, [r4, #8] */
    s2 = (s21 + s16); /* 0x324de: vadd.f32 s2, s21, s16 */
    *(float *)(r5 + (0)) = s2; /* 0x324e2: vstr s2, [r5] */
    s0 = stock_lfo(s0, true); /* 0x324e6: bl 0x302c8 */
    s0 = (s0 * s20); /* 0x324ea: vmul.f32 s0, s0, s20 */
    s1 = (s16 - s21); /* 0x324ee: vsub.f32 s1, s16, s21 */
    *(float *)(r5 + (4)) = s0; /* 0x324f2: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x324f6: vstr s1, [r5, #8] */
    ; /* 0x324fa: vpop {d8, d9, d10} */
    return; /* 0x324fe: pop {r4, r5, r6, pc} */
}

static void update_fixed_filters(void)
{
    uintptr_t r0 = 0, r1 = 0, r2 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x32110: ldr r2, [pc, #0x100] */
    s2 = -0x1.6c2a700000000p+1f; /* 0x32112: vldr s2, [pc, #192] */
    s3 = 0x1.5854e60000000p+1f; /* 0x32116: vldr s3, [pc, #192] */
    s4 = -0x1.b0a9c80000000p-1f; /* 0x3211a: vldr s4, [pc, #192] */
    s15 = 0x1.6c1abe0000000p+1f; /* 0x3211e: vldr s15, [pc, #196] */
    s14 = 0x1.58677c0000000p+1f; /* 0x32122: vldr s14, [pc, #196] */
    s11 = 0x1.786df00000000p+1f; /* 0x32126: vldr s11, [pc, #204] */
    s10 = 0x1.49d1b20000000p+1f; /* 0x3212a: vldr s10, [pc, #204] */
    s12 = 0x1.b0e8920000000p-1f; /* 0x3212e: vldr s12, [pc, #188] */
    s5 = 0x1.7f9bc20000000p-1f; /* 0x32132: vldr s5, [pc, #200] */
    r0 = (uintptr_t)((uint8_t *)state + 328); /* 0x32136: ldr r0, [pc, #0xd8] */
    s6 = 0x1.d2fc0c0000000p-4f; /* 0x32138: vldr s6, [pc, #196] */
    s7 = 0x1.8a18ae0000000p-4f; /* 0x3213c: vldr s7, [pc, #196] */
    s8 = 0x1.d2e7120000000p-4f; /* 0x32140: vldr s8, [pc, #196] */
    s9 = 0x1.8a2d900000000p-4f; /* 0x32144: vldr s9, [pc, #196] */
    r1 = r0 + (0x10); /* 0x32148: add.w r1, r0, #0x10 */
    ; /* 0x3214c: vpush {d8} */
    s0 = *(float *)(r2 + (32)); /* 0x32150: vldr s0, [r2, #32] */
    s16 = 0x1.1d06680000000p+0f; /* 0x32154: vldr s16, [pc, #152] */
    s17 = 0x1.ffb5b20000000p-1f; /* 0x32158: vldr s17, [pc, #132] */
    s1 = (s0 * s0); /* 0x3215c: vmul.f32 s1, s0, s0 */
    s2 = (s1 * s2); /* 0x32160: vmul.f32 s2, s1, s2 */
    s13 = s1; /* 0x32164: vmov.f32 s13, s1 */
    s3 = (s1 * s3); /* 0x32168: vmul.f32 s3, s1, s3 */
    s4 = (s1 * s4); /* 0x3216c: vmul.f32 s4, s1, s4 */
    s1 = s1 - (s0 * s16); /* 0x32170: vmls.f32 s1, s0, s16 */
    s16 = s2; /* 0x32174: vmov.f32 s16, s2 */
    s13 = s13 - (s0 * s17); /* 0x32178: vmls.f32 s13, s0, s17 */
    s16 = s16 + (s0 * s15); /* 0x3217c: vmla.f32 s16, s0, s15 */
    s15 = s3; /* 0x32180: vmov.f32 s15, s3 */
    s2 = s2 + (s0 * s11); /* 0x32184: vmla.f32 s2, s0, s11 */
    s15 = s15 - (s0 * s14); /* 0x32188: vmls.f32 s15, s0, s14 */
    s14 = s4; /* 0x3218c: vmov.f32 s14, s4 */
    s3 = s3 - (s0 * s10); /* 0x32190: vmls.f32 s3, s0, s10 */
    s14 = s14 + (s0 * s12); /* 0x32194: vmla.f32 s14, s0, s12 */
    s4 = s4 + (s0 * s5); /* 0x32198: vmla.f32 s4, s0, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x3219c: vstr s1, [r0] */
    s0 = (s13 - s6); /* 0x321a0: vsub.f32 s0, s13, s6 */
    *(float *)(r0 + (4)) = s2; /* 0x321a4: vstr s2, [r0, #4] */
    s1 = (s16 + s7); /* 0x321a8: vadd.f32 s1, s16, s7 */
    *(float *)(r0 + (8)) = s3; /* 0x321ac: vstr s3, [r0, #8] */
    s5 = (s15 + s8); /* 0x321b0: vadd.f32 s5, s15, s8 */
    *(float *)(r0 + (12)) = s4; /* 0x321b4: vstr s4, [r0, #12] */
    s6 = (s14 - s9); /* 0x321b8: vsub.f32 s6, s14, s9 */
    *(float *)(r1 + (0)) = s0; /* 0x321bc: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x321c0: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s5; /* 0x321c4: vstr s5, [r1, #8] */
    *(float *)(r1 + (12)) = s6; /* 0x321c8: vstr s6, [r1, #12] */
    ; /* 0x321cc: vpop {d8} */
    return; /* 0x321d0: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x30f98: push {r4, lr} */
    ; /* 0x30f9a: vpush {d8, d9} */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 0)); /* 0x30f9e: ldrh r1, [r0] */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x30fa0: ldr r2, [pc, #0x3f8] */
    s1 = 5.000000e-01f; /* 0x30fa2: vmov.f32 s1, #5.000000e-01 */
    r1 = r2 + (((uint32_t)r1 << 2)); /* 0x30fa6: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x30faa: ldr r2, [pc, #0x3f4] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x30fac: ldr r3, [pc, #0x3f4] */
    s0 = *(float *)(r1 + (0)); /* 0x30fae: vldr s0, [r1] */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x30fb2: ldr.w r12, [pc, #0x3e8] */
    s16 = (s0 * s1); /* 0x30fb6: vmul.f32 s16, s0, s1 */
    *(float *)(r2 + (24)) = s16; /* 0x30fba: vstr s16, [r2, #24] */
    *(float *)(r2 + (32)) = s0; /* 0x30fbe: vstr s0, [r2, #32] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 2)); /* 0x30fc2: ldrh r1, [r0, #0x2] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x30fc4: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30fc8: vldr s0, [r1] */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x30fcc: ldr r1, [pc, #0x3d8] */
    *(float *)(r2 + (64)) = s0; /* 0x30fce: vstr s0, [r2, #64] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 4)); /* 0x30fd2: ldrh r3, [r0, #0x4] */
    s1 = *(float *)(r1 + (0)); /* 0x30fd4: vldr s1, [r1] */
    s0 = from_bits(r3); /* 0x30fd8: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30fdc: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30fe0: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (72)) = s0; /* 0x30fe4: vstr s0, [r2, #72] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 6)); /* 0x30fe8: ldrh r3, [r0, #0x6] */
    r3 = r12 + (((uint32_t)r3 << 2)); /* 0x30fea: add.w r3, r12, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x30fee: vldr s0, [r3] */
    *(float *)(r2 + (40)) = s0; /* 0x30ff2: vstr s0, [r2, #40] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 8)); /* 0x30ff6: ldrh r3, [r0, #0x8] */
    s0 = from_bits(r3); /* 0x30ff8: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30ffc: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31000: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (48)) = s0; /* 0x31004: vstr s0, [r2, #48] */
    r0 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 10)); /* 0x31008: ldrh r0, [r0, #0xa] */
    s0 = 0x0.0p+0f; /* 0x3100a: vldr s0, [pc, #928] */
    s2 = s1; /* 0x3100e: vmov.f32 s2, s1 */
    s1 = from_bits(r0); /* 0x31012: vmov s1, r0 */
    r1 = (uintptr_t)((uint8_t *)state + 172); /* 0x31016: ldr r1, [pc, #0x398] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x31018: movs r0, #0x0 */
    s1 = (float)to_bits(s1); /* 0x3101a: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s2); /* 0x3101e: vmul.f32 s1, s1, s2 */
    *(float *)(r2 + (56)) = s1; /* 0x31022: vstr s1, [r2, #56] */
    *(float *)(r2 + (4)) = s0; /* 0x31026: vstr s0, [r2, #4] */
    *(float *)(r2 + (8)) = s0; /* 0x3102a: vstr s0, [r2, #8] */
    *(float *)(r2 + (12)) = s0; /* 0x3102e: vstr s0, [r2, #12] */
    *(float *)(r2 + (16)) = s0; /* 0x31032: vstr s0, [r2, #16] */
    *(AliasWord *)(r1 + (0xc)) = r0; /* 0x31036: str r0, [r1, #0xc] */
    *(AliasWord *)(r1 + (0x10)) = r0; /* 0x31038: str r0, [r1, #0x10] */
    *(AliasWord *)(r1 + (0x14)) = r0; /* 0x3103a: str r0, [r1, #0x14] */
    *(AliasWord *)(r1 + (0x18)) = r0; /* 0x3103c: str r0, [r1, #0x18] */
    *(AliasWord *)(r1 + (0x1c)) = r0; /* 0x3103e: str r0, [r1, #0x1c] */
    *(AliasWord *)(r1 + (0x20)) = r0; /* 0x31040: str r0, [r1, #0x20] */
    *(AliasWord *)(r1 + (0x30)) = r0; /* 0x31042: str r0, [r1, #0x30] */
    *(AliasWord *)(r1 + (0x34)) = r0; /* 0x31044: str r0, [r1, #0x34] */
    *(AliasWord *)(r1 + (0x38)) = r0; /* 0x31046: str r0, [r1, #0x38] */
    *(AliasWord *)(r1 + (0x3c)) = r0; /* 0x31048: str r0, [r1, #0x3c] */
    *(AliasWord *)(r1 + (0x40)) = r0; /* 0x3104a: str r0, [r1, #0x40] */
    *(AliasWord *)(r1 + (0x44)) = r0; /* 0x3104c: str r0, [r1, #0x44] */
    *(AliasWord *)(r1 + (0x54)) = r0; /* 0x3104e: str r0, [r1, #0x54] */
    *(AliasWord *)(r1 + (0x58)) = r0; /* 0x31050: str r0, [r1, #0x58] */
    *(AliasWord *)(r1 + (0x5c)) = r0; /* 0x31052: str r0, [r1, #0x5c] */
    *(AliasWord *)(r1 + (0x60)) = r0; /* 0x31054: str r0, [r1, #0x60] */
    *(AliasWord *)(r1 + (0x64)) = r0; /* 0x31056: str r0, [r1, #0x64] */
    *(AliasWord *)(r1 + (0x68)) = r0; /* 0x31058: str r0, [r1, #0x68] */
    *(AliasWord *)(r2 + (0x6c)) = r0; /* 0x3105a: str r0, [r2, #0x6c] */
    *(AliasWord *)(r2 + (0x70)) = r0; /* 0x3105c: str r0, [r2, #0x70] */
    *(AliasWord *)(r2 + (0x74)) = r0; /* 0x3105e: str r0, [r2, #0x74] */
    *(AliasWord *)(r2 + (0x78)) = r0; /* 0x31060: str r0, [r2, #0x78] */
    *(AliasWord *)(r1 + (0x84)) = r0; /* 0x31062: str.w r0, [r1, #0x84] */
    *(AliasWord *)(r1 + (0x88)) = r0; /* 0x31066: str.w r0, [r1, #0x88] */
    *(AliasWord *)(r1 + (0x8c)) = r0; /* 0x3106a: str.w r0, [r1, #0x8c] */
    *(AliasWord *)(r1 + (0x90)) = r0; /* 0x3106e: str.w r0, [r1, #0x90] */
    *(AliasWord *)(r1 + (0x94)) = r0; /* 0x31072: str.w r0, [r1, #0x94] */
    *(AliasWord *)(r1 + (0x98)) = r0; /* 0x31076: str.w r0, [r1, #0x98] */
    *(AliasWord *)(r1 + (0xbc)) = r0; /* 0x3107a: str.w r0, [r1, #0xbc] */
    *(AliasWord *)(r1 + (0xc0)) = r0; /* 0x3107e: str.w r0, [r1, #0xc0] */
    *(AliasWord *)(r1 + (0xc4)) = r0; /* 0x31082: str.w r0, [r1, #0xc4] */
    *(AliasWord *)(r1 + (0xc8)) = r0; /* 0x31086: str.w r0, [r1, #0xc8] */
    *(AliasWord *)(r1 + (0xcc)) = r0; /* 0x3108a: str.w r0, [r1, #0xcc] */
    *(AliasWord *)(r1 + (0xd0)) = r0; /* 0x3108e: str.w r0, [r1, #0xd0] */
    *(AliasWord *)(r1 + (0xd4)) = r0; /* 0x31092: str.w r0, [r1, #0xd4] */
    *(AliasWord *)(r1 + (0xd8)) = r0; /* 0x31096: str.w r0, [r1, #0xd8] */
    *(AliasWord *)(r1 + (0xe8)) = r0; /* 0x3109a: str.w r0, [r1, #0xe8] */
    *(AliasWord *)(r1 + (0xec)) = r0; /* 0x3109e: str.w r0, [r1, #0xec] */
    *(AliasWord *)(r1 + (0xf0)) = r0; /* 0x310a2: str.w r0, [r1, #0xf0] */
    *(AliasWord *)(r1 + (0xf4)) = r0; /* 0x310a6: str.w r0, [r1, #0xf4] */
    *(AliasWord *)(r1 + (0xf8)) = r0; /* 0x310aa: str.w r0, [r1, #0xf8] */
    *(AliasWord *)(r1 + (0xfc)) = r0; /* 0x310ae: str.w r0, [r1, #0xfc] */
    *(AliasWord *)(r1 + (0x10c)) = r0; /* 0x310b2: str.w r0, [r1, #0x10c] */
    *(AliasWord *)(r1 + (0x110)) = r0; /* 0x310b6: str.w r0, [r1, #0x110] */
    *(AliasWord *)(r1 + (0x114)) = r0; /* 0x310ba: str.w r0, [r1, #0x114] */
    *(AliasWord *)(r1 + (0x118)) = r0; /* 0x310be: str.w r0, [r1, #0x118] */
    *(AliasWord *)(r1 + (0x11c)) = r0; /* 0x310c2: str.w r0, [r1, #0x11c] */
    *(AliasWord *)(r1 + (0x120)) = r0; /* 0x310c6: str.w r0, [r1, #0x120] */
    *(AliasWord *)(r1 + (0x144)) = r0; /* 0x310ca: str.w r0, [r1, #0x144] */
    *(AliasWord *)(r1 + (0x148)) = r0; /* 0x310ce: str.w r0, [r1, #0x148] */
    *(AliasWord *)(r1 + (0x14c)) = r0; /* 0x310d2: str.w r0, [r1, #0x14c] */
    *(AliasWord *)(r1 + (0x150)) = r0; /* 0x310d6: str.w r0, [r1, #0x150] */
    *(AliasWord *)(r1 + (0x154)) = r0; /* 0x310da: str.w r0, [r1, #0x154] */
    *(AliasWord *)(r1 + (0x158)) = r0; /* 0x310de: str.w r0, [r1, #0x158] */
    *(AliasWord *)(r1 + (0x15c)) = r0; /* 0x310e2: str.w r0, [r1, #0x15c] */
    *(AliasWord *)(r1 + (0x160)) = r0; /* 0x310e6: str.w r0, [r1, #0x160] */
    *(AliasWord *)(r1 + (0x17c)) = r0; /* 0x310ea: str.w r0, [r1, #0x17c] */
    *(AliasWord *)(r1 + (0x180)) = r0; /* 0x310ee: str.w r0, [r1, #0x180] */
    *(AliasWord *)(r1 + (0x184)) = r0; /* 0x310f2: str.w r0, [r1, #0x184] */
    *(AliasWord *)(r1 + (0x188)) = r0; /* 0x310f6: str.w r0, [r1, #0x188] */
    *(AliasWord *)(r1 + (0x18c)) = r0; /* 0x310fa: str.w r0, [r1, #0x18c] */
    *(AliasWord *)(r1 + (0x190)) = r0; /* 0x310fe: str.w r0, [r1, #0x190] */
    *(AliasWord *)(r1 + (0x1a0)) = r0; /* 0x31102: str.w r0, [r1, #0x1a0] */
    *(AliasWord *)(r1 + (0x1a4)) = r0; /* 0x31106: str.w r0, [r1, #0x1a4] */
    *(AliasWord *)(r1 + (0x1a8)) = r0; /* 0x3110a: str.w r0, [r1, #0x1a8] */
    *(AliasWord *)(r1 + (0x1ac)) = r0; /* 0x3110e: str.w r0, [r1, #0x1ac] */
    *(AliasWord *)(r1 + (0x1b0)) = r0; /* 0x31112: str.w r0, [r1, #0x1b0] */
    *(AliasWord *)(r1 + (0x1b4)) = r0; /* 0x31116: str.w r0, [r1, #0x1b4] */
    *(AliasWord *)(r1 + (0x1c4)) = r0; /* 0x3111a: str.w r0, [r1, #0x1c4] */
    *(AliasWord *)(r1 + (0x1c8)) = r0; /* 0x3111e: str.w r0, [r1, #0x1c8] */
    *(AliasWord *)(r1 + (0x1cc)) = r0; /* 0x31122: str.w r0, [r1, #0x1cc] */
    *(AliasWord *)(r1 + (0x1d0)) = r0; /* 0x31126: str.w r0, [r1, #0x1d0] */
    *(AliasWord *)(r1 + (0x1d4)) = r0; /* 0x3112a: str.w r0, [r1, #0x1d4] */
    *(AliasWord *)(r1 + (0x1d8)) = r0; /* 0x3112e: str.w r0, [r1, #0x1d8] */
    *(AliasWord *)(r1 + (0x1e8)) = r0; /* 0x31132: str.w r0, [r1, #0x1e8] */
    *(AliasWord *)(r1 + (0x1ec)) = r0; /* 0x31136: str.w r0, [r1, #0x1ec] */
    *(AliasWord *)(r1 + (0x1f0)) = r0; /* 0x3113a: str.w r0, [r1, #0x1f0] */
    *(AliasWord *)(r1 + (0x1f4)) = r0; /* 0x3113e: str.w r0, [r1, #0x1f4] */
    *(AliasWord *)(r1 + (0x1f8)) = r0; /* 0x31142: str.w r0, [r1, #0x1f8] */
    *(AliasWord *)(r1 + (0x1fc)) = r0; /* 0x31146: str.w r0, [r1, #0x1fc] */
    *(AliasWord *)(r1 + (0x20c)) = r0; /* 0x3114a: str.w r0, [r1, #0x20c] */
    *(AliasWord *)(r1 + (0x210)) = r0; /* 0x3114e: str.w r0, [r1, #0x210] */
    *(AliasWord *)(r1 + (0x214)) = r0; /* 0x31152: str.w r0, [r1, #0x214] */
    *(AliasWord *)(r1 + (0x218)) = r0; /* 0x31156: str.w r0, [r1, #0x218] */
    *(AliasWord *)(r1 + (0x21c)) = r0; /* 0x3115a: str.w r0, [r1, #0x21c] */
    *(AliasWord *)(r1 + (0x220)) = r0; /* 0x3115e: str.w r0, [r1, #0x220] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x31162: movs r1, #0xa0 */
    r0 = (uintptr_t)((uint8_t *)state + 720); /* 0x31164: ldr r0, [pc, #0x24c] */
    fir_reset(&fir_input); goto L3116a;
L3116a: r0 = (uintptr_t)((uint8_t *)state + 880); /* 0x3116a: ldr r0, [pc, #0x24c] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x3116c: movs r1, #0xa0 */
    fir_reset(&fir_output); goto L31172;
L31172: s0 = 0x1.18df900000000p+3f; /* 0x31172: vldr s0, [pc, #584] */
    r1 = (uintptr_t)((uint8_t *)state + 172); /* 0x31176: ldr r1, [pc, #0x238] */
    s1 = -0x1.80024e0000000p+3f; /* 0x31178: vldr s1, [pc, #580] */
    s2 = 0x1.0764300000000p+2f; /* 0x3117c: vldr s2, [pc, #580] */
    s3 = -0x1.ac3ade0000000p+0f; /* 0x31180: vldr s3, [pc, #580] */
    s4 = 0x1.588b680000000p-1f; /* 0x31184: vldr s4, [pc, #580] */
    s5 = 0x1.bfe2b40000000p+2f; /* 0x31188: vldr s5, [pc, #580] */
    r0 = r1 + (0x24); /* 0x3118c: add.w r0, r1, #0x24 */
    s6 = 0x1.2826e20000000p+3f; /* 0x31190: vldr s6, [pc, #576] */
    s7 = 0x1.5e16700000000p+1f; /* 0x31194: vldr s7, [pc, #576] */
    s8 = -0x1.cf21960000000p-1f; /* 0x31198: vldr s8, [pc, #576] */
    s9 = 0x1.37e4220000000p-3f; /* 0x3119c: vldr s9, [pc, #576] */
    s10 = 0x1.7612060000000p+3f; /* 0x311a0: vldr s10, [pc, #576] */
    r2 = r0 + (0x24); /* 0x311a4: add.w r2, r0, #0x24 */
    s11 = -0x1.80024e0000000p+3f; /* 0x311a8: vldr s11, [pc, #532] */
    s12 = 0x1.3fae580000000p-2f; /* 0x311ac: vldr s12, [pc, #568] */
    s13 = 0x1.c1c4fc0000000p-1f; /* 0x311b0: vldr s13, [pc, #568] */
    s14 = 0x1.6259920000000p-6f; /* 0x311b4: vldr s14, [pc, #568] */
    *(float *)(r1 + (0)) = s0; /* 0x311b8: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x311bc: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x311c0: vstr s2, [r1, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 76); /* 0x311c4: ldr r1, [pc, #0x22c] */
    *(float *)(r1 + (0)) = s3; /* 0x311c6: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s4; /* 0x311ca: vstr s4, [r1, #4] */
    *(float *)(r0 + (0)) = s5; /* 0x311ce: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x311d2: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x311d6: vstr s7, [r0, #8] */
    r0 = r1 + (0x8); /* 0x311da: add.w r0, r1, #0x8 */
    *(float *)(r0 + (0)) = s8; /* 0x311de: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x311e2: vstr s9, [r0, #4] */
    *(float *)(r2 + (0)) = s10; /* 0x311e6: vstr s10, [r2] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x311ea: adds r0, #0x8 */
    *(float *)(r2 + (4)) = s11; /* 0x311ec: vstr s11, [r2, #4] */
    *(float *)(r2 + (8)) = s12; /* 0x311f0: vstr s12, [r2, #8] */
    *(float *)(r0 + (0)) = s13; /* 0x311f4: vstr s13, [r0] */
    *(float *)(r0 + (4)) = s14; /* 0x311f8: vstr s14, [r0, #4] */
    s1 = 0x1.ffb5bc0000000p-1f; /* 0x311fc: vldr s1, [pc, #504] */
    s0 = -0x1.ffb5bc0000000p-1f; /* 0x31200: vldr s0, [pc, #504] */
    s2 = -0x1.ff6b7c0000000p-1f; /* 0x31204: vldr s2, [pc, #504] */
    s1 = (s16 * s1); /* 0x31208: vmul.f32 s1, s16, s1 */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x3120c: adds r0, #0x8 */
    s0 = (s16 * s0); /* 0x3120e: vmul.f32 s0, s16, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x31212: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x31216: vstr s0, [r0, #4] */
    flags_sub(r0, 0x64, &n, &z, &c, &v); r0 = r0 - (0x64); /* 0x3121a: subs r0, #0x64 */
    *(float *)(r0 + (0)) = s2; /* 0x3121c: vstr s2, [r0] */
    s18 = 0x1.b5af940000000p-3f; /* 0x31220: vldr s18, [pc, #480] */
    s0 = s18; /* 0x31224: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, false); /* 0x31228: bl 0x30c64 */
    s1 = 0x1.69fbe80000000p+0f; /* 0x3122c: vldr s1, [pc, #472] */
    s17 = (s0 / s1); /* 0x31230: vdiv.f32 s17, s0, s1 */
    s0 = s18; /* 0x31234: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x31238: bl 0x302c8 */
    s16 = 1.000000e+00f; /* 0x3123c: vmov.f32 s16, #1.000000e+00 */
    s1 = 5.000000e-01f; /* 0x31240: vmov.f32 s1, #5.000000e-01 */
    s0 = (s16 - s0); /* 0x31244: vsub.f32 s0, s16, s0 */
    r4 = (uintptr_t)((uint8_t *)state + 280); /* 0x31248: ldr r4, [pc, #0x1c0] */
    s0 = (s0 * s1); /* 0x3124a: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (0)) = s0; /* 0x3124e: vstr s0, [r4] */
    s0 = s18; /* 0x31252: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x31256: bl 0x302c8 */
    s0 = (s16 - s0); /* 0x3125a: vsub.f32 s0, s16, s0 */
    s1 = (s17 + s16); /* 0x3125e: vadd.f32 s1, s17, s16 */
    r0 = r4 + (0xc); /* 0x31262: add.w r0, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x31266: vstr s0, [r4, #4] */
    s0 = *(float *)(r4 + (0)); /* 0x3126a: vldr s0, [r4] */
    *(float *)(r4 + (8)) = s0; /* 0x3126e: vstr s0, [r4, #8] */
    *(float *)(r0 + (0)) = s1; /* 0x31272: vstr s1, [r0] */
    s0 = s18; /* 0x31276: vmov.f32 s0, s18 */
    s0 = stock_lfo(s0, true); /* 0x3127a: bl 0x302c8 */
    s1 = -2.000000e+00f; /* 0x3127e: vmov.f32 s1, #-2.000000e+00 */
    r0 = r4 + (0xc); /* 0x31282: add.w r0, r4, #0xc */
    s0 = (s0 * s1); /* 0x31286: vmul.f32 s0, s0, s1 */
    s1 = (s16 - s17); /* 0x3128a: vsub.f32 s1, s16, s17 */
    *(float *)(r0 + (4)) = s0; /* 0x3128e: vstr s0, [r0, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x31292: vstr s1, [r0, #8] */
    update_fixed_filters(); /* 0x31296: bl 0x32110 */
    s0 = 0x1.6dbd560000000p+0f; /* 0x3129a: vldr s0, [pc, #372] */
    r0 = r4 + (0x70); /* 0x3129e: add.w r0, r4, #0x70 */
    s1 = -0x1.4729920000000p+0f; /* 0x312a2: vldr s1, [pc, #368] */
    s2 = 0x1.784b6c0000000p-7f; /* 0x312a6: vldr s2, [pc, #368] */
    s3 = -0x1.9e9df60000000p-1f; /* 0x312aa: vldr s3, [pc, #368] */
    s4 = 0x1.4497e00000000p-7f; /* 0x312ae: vldr s4, [pc, #368] */
    s5 = 0x1.6dbd560000000p+0f; /* 0x312b2: vldr s5, [pc, #348] */
    r1 = r0 + (0x24); /* 0x312b6: add.w r1, r0, #0x24 */
    s6 = 0x1.c2b94e0000000p-4f; /* 0x312ba: vldr s6, [pc, #360] */
    s7 = 0x1.26a65c0000000p-13f; /* 0x312be: vldr s7, [pc, #360] */
    s8 = 0x1.644c960000000p-2f; /* 0x312c2: vldr s8, [pc, #360] */
    s9 = 0x1.9109f20000000p-2f; /* 0x312c6: vldr s9, [pc, #360] */
    *(float *)(r0 + (0)) = s0; /* 0x312ca: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x312ce: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x312d2: vstr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 124); /* 0x312d6: ldr r0, [pc, #0x15c] */
    *(float *)(r0 + (0)) = s3; /* 0x312d8: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x312dc: vstr s4, [r0, #4] */
    *(float *)(r1 + (0)) = s5; /* 0x312e0: vstr s5, [r1] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x312e4: adds r0, #0x8 */
    *(float *)(r1 + (4)) = s6; /* 0x312e6: vstr s6, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x312ea: vstr s7, [r1, #8] */
    *(float *)(r0 + (0)) = s8; /* 0x312ee: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x312f2: vstr s9, [r0, #4] */
    update_tone(); /* 0x312f6: bl 0x32218 */
    update_presence(); /* 0x312fa: bl 0x32464 */
    s0 = 0x1.689f540000000p-1f; /* 0x312fe: vldr s0, [pc, #312] */
    r2 = r4 + (0x128); /* 0x31302: add.w r2, r4, #0x128 */
    s1 = -0x1.2d76020000000p+0f; /* 0x31306: vldr s1, [pc, #308] */
    s2 = 0x1.e4c6240000000p-2f; /* 0x3130a: vldr s2, [pc, #308] */
    s3 = -0x1.568e680000000p+0f; /* 0x3130e: vldr s3, [pc, #308] */
    s4 = 0x1.6a48020000000p-2f; /* 0x31312: vldr s4, [pc, #308] */
    s5 = 0x1.22f5220000000p+0f; /* 0x31316: vldr s5, [pc, #308] */
    r0 = r2 + (0x24); /* 0x3131a: add.w r0, r2, #0x24 */
    s6 = -0x1.2d76020000000p+0f; /* 0x3131e: vldr s6, [pc, #284] */
    s7 = 0x1.3ffc700000000p-4f; /* 0x31322: vldr s7, [pc, #300] */
    s8 = -0x1.09d2760000000p+0f; /* 0x31326: vldr s8, [pc, #300] */
    s9 = 0x1.45cf4c0000000p-5f; /* 0x3132a: vldr s9, [pc, #300] */
    s10 = 0x1.2d76020000000p+0f; /* 0x3132e: vldr s10, [pc, #300] */
    r3 = r0 + (0x24); /* 0x31332: add.w r3, r0, #0x24 */
    s11 = 0x1.f886240000000p-6f; /* 0x31336: vldr s11, [pc, #296] */
    s12 = 0x1.346c400000000p-2f; /* 0x3133a: vldr s12, [pc, #296] */
    s13 = 0x1.7e18620000000p-1f; /* 0x3133e: vldr s13, [pc, #296] */
    s14 = 0x1.d566a60000000p-2f; /* 0x31342: vldr s14, [pc, #296] */
    s15 = 0x1.2d76020000000p+0f; /* 0x31346: vldr s15, [pc, #276] */
    r1 = r0 + (0x48); /* 0x3134a: add.w r1, r0, #0x48 */
    s16 = 0x1.335f660000000p-1f; /* 0x3134e: vldr s16, [pc, #288] */
    s17 = 0x1.5417e40000000p-4f; /* 0x31352: vldr s17, [pc, #288] */
    s18 = -0x1.1e50760000000p-2f; /* 0x31356: vldr s18, [pc, #288] */
    s19 = 0x1.4ede8a0000000p-7f; /* 0x3135a: vldr s19, [pc, #288] */
    *(float *)(r2 + (0)) = s0; /* 0x3135e: vstr s0, [r2] */
    *(float *)(r2 + (4)) = s1; /* 0x31362: vstr s1, [r2, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x31366: vstr s2, [r2, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 140); /* 0x3136a: ldr r2, [pc, #0x114] */
    *(float *)(r2 + (0)) = s3; /* 0x3136c: vstr s3, [r2] */
    *(float *)(r2 + (4)) = s4; /* 0x31370: vstr s4, [r2, #4] */
    *(float *)(r0 + (0)) = s5; /* 0x31374: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x31378: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x3137c: vstr s7, [r0, #8] */
    r0 = r2 + (0x8); /* 0x31380: add.w r0, r2, #0x8 */
    *(float *)(r0 + (0)) = s8; /* 0x31384: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x31388: vstr s9, [r0, #4] */
    *(float *)(r3 + (0)) = s10; /* 0x3138c: vstr s10, [r3] */
    *(float *)(r3 + (4)) = s11; /* 0x31390: vstr s11, [r3, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x31394: adds r0, #0x8 */
    *(float *)(r3 + (8)) = s12; /* 0x31396: vstr s12, [r3, #8] */
    goto L31484; /* 0x3139a: b 0x31484 */
L31484: *(float *)(r0 + (0)) = s13; /* 0x31484: vstr s13, [r0] */
    *(float *)(r0 + (4)) = s14; /* 0x31488: vstr s14, [r0, #4] */
    *(float *)(r1 + (0)) = s15; /* 0x3148c: vstr s15, [r1] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x31490: adds r0, #0x8 */
    *(float *)(r1 + (4)) = s16; /* 0x31492: vstr s16, [r1, #4] */
    *(float *)(r1 + (8)) = s17; /* 0x31496: vstr s17, [r1, #8] */
    *(float *)(r0 + (0)) = s18; /* 0x3149a: vstr s18, [r0] */
    *(float *)(r0 + (4)) = s19; /* 0x3149e: vstr s19, [r0, #4] */
    ; /* 0x314a2: vpop {d8, d9} */
    return; /* 0x314a6: pop {r4, pc} */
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
    float scratch[23];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x314a8: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x314ac: subs r7, r1, #0x0 */
    ; /* 0x314ae: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 0)); /* 0x314b4: ldrh r1, [r2] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x314b6: ldr r3, [pc, #0x3f8] */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x314b8: ldr r5, [pc, #0x3f8] */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x314ba: ldr r0, [pc, #0x3fc] */
    s19 = 5.000000e-01f; /* 0x314bc: vmov.f32 s19, #5.000000e-01 */
    s16 = 0x0.0p+0f; /* 0x314c0: vldr s16, [pc, #1016] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x314c4: add.w r1, r3, r1, lsl #2 */
    r8 = (uintptr_t)on;
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x314cc: ldr.w r12, [pc, #0x3f0] */
    r4 = 0x0; /* 0x314d0: mov.w r4, #0x0 */
    s0 = *(float *)(r1 + (0)); /* 0x314d4: vldr s0, [r1] */
    s1 = (s0 * s19); /* 0x314d8: vmul.f32 s1, s0, s19 */
    *(float *)(r5 + (20)) = s1; /* 0x314dc: vstr s1, [r5, #20] */
    *(float *)(r5 + (28)) = s0; /* 0x314e0: vstr s0, [r5, #28] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 2)); /* 0x314e4: ldrh r1, [r2, #0x2] */
    r1 = r12 + (((uint32_t)r1 << 2)); /* 0x314e6: add.w r1, r12, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x314ea: vldr s0, [r1] */
    *(float *)(r5 + (60)) = s0; /* 0x314ee: vstr s0, [r5, #60] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 4)); /* 0x314f2: ldrh r1, [r2, #0x4] */
    s1 = *(float *)(r0 + (0)); /* 0x314f4: vldr s1, [r0] */
    s0 = from_bits(r1); /* 0x314f8: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x314fc: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31500: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (68)) = s0; /* 0x31504: vstr s0, [r5, #68] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 6)); /* 0x31508: ldrh r1, [r2, #0x6] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x3150a: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x3150e: vldr s0, [r1] */
    *(float *)(r5 + (36)) = s0; /* 0x31512: vstr s0, [r5, #36] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 8)); /* 0x31516: ldrh r1, [r2, #0x8] */
    s0 = from_bits(r1); /* 0x31518: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x3151c: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31520: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (44)) = s0; /* 0x31524: vstr s0, [r5, #44] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 10)); /* 0x31528: ldrh r1, [r2, #0xa] */
    s0 = from_bits(r1); /* 0x3152a: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x3152e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31532: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (52)) = s0; /* 0x31536: vstr s0, [r5, #52] */
    ; /* 0x3153a: itttt le */
    ; /* 0x3153e: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x31544: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s18 = 0x1.a36e2e0000000p-14f; /* 0x31548: vldr s18, [pc, #888] */
    s23 = 0x1.1d06680000000p+0f; /* 0x3154c: vldr s23, [pc, #888] */
    s20 = -0x1.6c2a700000000p+1f; /* 0x31550: vldr s20, [pc, #888] */
    s24 = 0x1.786df00000000p+1f; /* 0x31554: vldr s24, [pc, #888] */
    s21 = 0x1.5854e60000000p+1f; /* 0x31558: vldr s21, [pc, #888] */
    s22 = -0x1.b0a9c80000000p-1f; /* 0x3155c: vldr s22, [pc, #888] */
    s25 = 0x1.58677c0000000p+1f; /* 0x31560: vldr s25, [pc, #888] */
L31564: s0 = *(float *)(r5 + (72)); /* 0x31564: vldr s0, [r5, #72] */
    s1 = *(float *)(r5 + (68)); /* 0x31568: vldr s1, [r5, #68] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x3156c: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31570: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3159e; } /* 0x31574: beq 0x3159e */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x31576: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3157a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31590; } /* 0x3157e: ble 0x31590 */
    s0 = (s0 + s18); /* 0x31580: vadd.f32 s0, s0, s18 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x31584: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31588: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L315a2; } /* 0x3158c: ble 0x315a2 */
    goto L3159e; /* 0x3158e: b 0x3159e */
L31590: s0 = (s0 - s18); /* 0x31590: vsub.f32 s0, s0, s18 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x31594: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31598: vmrs APSR_nzcv, fpscr */
    if (c) { goto L315a2; } /* 0x3159c: bhs 0x315a2 */
L3159e: s0 = s1; /* 0x3159e: vmov.f32 s0, s1 */
L315a2: *(float *)(r5 + (72)) = s0; /* 0x315a2: vstr s0, [r5, #72] */
    s1 = *(float *)(r5 + (56)); /* 0x315a6: vldr s1, [r5, #56] */
    s0 = *(float *)(r5 + (52)); /* 0x315aa: vldr s0, [r5, #52] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x315ae: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315b2: vmrs APSR_nzcv, fpscr */
    if (z) { goto L315e0; } /* 0x315b6: beq 0x315e0 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x315b8: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315bc: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L315d2; } /* 0x315c0: ble 0x315d2 */
    s2 = (s1 + s18); /* 0x315c2: vadd.f32 s2, s1, s18 */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x315c6: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315ca: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L315e4; } /* 0x315ce: ble 0x315e4 */
    goto L315e0; /* 0x315d0: b 0x315e0 */
L315d2: s2 = (s1 - s18); /* 0x315d2: vsub.f32 s2, s1, s18 */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x315d6: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315da: vmrs APSR_nzcv, fpscr */
    if (c) { goto L315e4; } /* 0x315de: bhs 0x315e4 */
L315e0: s2 = s0; /* 0x315e0: vmov.f32 s2, s0 */
L315e4: *(float *)(r5 + (56)) = s2; /* 0x315e4: vstr s2, [r5, #56] */
    r0 = *(uint8_t *)(r8 + (0)); /* 0x315e8: ldrb.w r0, [r8] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x315ec: cmp r0, #0x0 */
    if (z) { goto L320e0; } /* 0x315ee: beq.w 0x320e0 */
    r0 = (uintptr_t)data;
    s3 = *(float *)(r5 + (24)); /* 0x315f4: vldr s3, [r5, #24] */
    s1 = *(float *)(r5 + (20)); /* 0x315f8: vldr s1, [r5, #20] */
    r6 = r0 + (((uint32_t)r4 << 2)); /* 0x315fc: add.w r6, r0, r4, lsl #2 */
    s17 = *(float *)(r6 + (0)); /* 0x31600: vldr s17, [r6] */
    fn = (s3 < s1); fz = (s3 == s1); fv = (s3 != s3 || s1 != s1); fc = !fn; /* 0x31604: vcmp.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31608: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31636; } /* 0x3160c: beq 0x31636 */
    *(float *)(r5 + (24)) = s1; /* 0x3160e: vstr s1, [r5, #24] */
    s4 = 0x1.ffb5bc0000000p-1f; /* 0x31612: vldr s4, [pc, #716] */
    s3 = -0x1.ffb5bc0000000p-1f; /* 0x31616: vldr s3, [pc, #716] */
    r0 = (uintptr_t)((uint8_t *)state + 100); /* 0x3161a: ldr r0, [pc, #0x2cc] */
    s5 = -0x1.ff6b7c0000000p-1f; /* 0x3161c: vldr s5, [pc, #716] */
    s4 = (s1 * s4); /* 0x31620: vmul.f32 s4, s1, s4 */
    s1 = (s1 * s3); /* 0x31624: vmul.f32 s1, s1, s3 */
    *(float *)(r0 + (0)) = s4; /* 0x31628: vstr s4, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x3162c: vstr s1, [r0, #4] */
    flags_sub(r0, 0x64, &n, &z, &c, &v); r0 = r0 - (0x64); /* 0x31630: subs r0, #0x64 */
    *(float *)(r0 + (0)) = s5; /* 0x31632: vstr s5, [r0] */
L31636: s3 = *(float *)(r5 + (32)); /* 0x31636: vldr s3, [r5, #32] */
    s1 = *(float *)(r5 + (28)); /* 0x3163a: vldr s1, [r5, #28] */
    fn = (s3 < s1); fz = (s3 == s1); fv = (s3 != s3 || s1 != s1); fc = !fn; /* 0x3163e: vcmp.f32 s3, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31642: vmrs APSR_nzcv, fpscr */
    if (z) { goto L316e6; } /* 0x31646: beq 0x316e6 */
    *(float *)(r5 + (32)) = s1; /* 0x31648: vstr s1, [r5, #32] */
    s10 = 0x1.ffb5b20000000p-1f; /* 0x3164c: vldr s10, [pc, #672] */
    s12 = 0x1.6c1abe0000000p+1f; /* 0x31650: vldr s12, [pc, #672] */
    s15 = 0x1.b0e8920000000p-1f; /* 0x31654: vldr s15, [pc, #672] */
    s8 = 0x1.49d1b20000000p+1f; /* 0x31658: vldr s8, [pc, #672] */
    s9 = 0x1.7f9bc20000000p-1f; /* 0x3165c: vldr s9, [pc, #672] */
    s11 = 0x1.d2fc0c0000000p-4f; /* 0x31660: vldr s11, [pc, #672] */
    s13 = 0x1.8a18ae0000000p-4f; /* 0x31664: vldr s13, [pc, #672] */
    s14 = 0x1.d2e7120000000p-4f; /* 0x31668: vldr s14, [pc, #672] */
    s26 = 0x1.8a2d900000000p-4f; /* 0x3166c: vldr s26, [pc, #672] */
    s3 = (s1 * s1); /* 0x31670: vmul.f32 s3, s1, s1 */
    r0 = (uintptr_t)((uint8_t *)state + 328); /* 0x31674: ldr r0, [pc, #0x29c] */
    r1 = r0 + (0x10); /* 0x31676: add.w r1, r0, #0x10 */
    s5 = (s3 * s20); /* 0x3167a: vmul.f32 s5, s3, s20 */
    s4 = s3; /* 0x3167e: vmov.f32 s4, s3 */
    s6 = (s3 * s21); /* 0x31682: vmul.f32 s6, s3, s21 */
    s7 = (s3 * s22); /* 0x31686: vmul.f32 s7, s3, s22 */
    s4 = s4 - (s1 * s10); /* 0x3168a: vmls.f32 s4, s1, s10 */
    s10 = s5; /* 0x3168e: vmov.f32 s10, s5 */
    s3 = s3 - (s1 * s23); /* 0x31692: vmls.f32 s3, s1, s23 */
    s10 = s10 + (s1 * s12); /* 0x31696: vmla.f32 s10, s1, s12 */
    s12 = s6; /* 0x3169a: vmov.f32 s12, s6 */
    s27 = s7; /* 0x3169e: vmov.f32 s27, s7 */
    s5 = s5 + (s1 * s24); /* 0x316a2: vmla.f32 s5, s1, s24 */
    s12 = s12 - (s1 * s25); /* 0x316a6: vmls.f32 s12, s1, s25 */
    s6 = s6 - (s1 * s8); /* 0x316aa: vmls.f32 s6, s1, s8 */
    s27 = s27 + (s1 * s15); /* 0x316ae: vmla.f32 s27, s1, s15 */
    s7 = s7 + (s1 * s9); /* 0x316b2: vmla.f32 s7, s1, s9 */
    *(float *)(r0 + (0)) = s3; /* 0x316b6: vstr s3, [r0] */
    s1 = (s4 - s11); /* 0x316ba: vsub.f32 s1, s4, s11 */
    *(float *)(r0 + (4)) = s5; /* 0x316be: vstr s5, [r0, #4] */
    s3 = (s10 + s13); /* 0x316c2: vadd.f32 s3, s10, s13 */
    *(float *)(r0 + (8)) = s6; /* 0x316c6: vstr s6, [r0, #8] */
    s4 = (s12 + s14); /* 0x316ca: vadd.f32 s4, s12, s14 */
    *(float *)(r0 + (12)) = s7; /* 0x316ce: vstr s7, [r0, #12] */
    s8 = (s27 - s26); /* 0x316d2: vsub.f32 s8, s27, s26 */
    *(float *)(r1 + (0)) = s1; /* 0x316d6: vstr s1, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x316da: vstr s3, [r1, #4] */
    *(float *)(r1 + (8)) = s4; /* 0x316de: vstr s4, [r1, #8] */
    *(float *)(r1 + (12)) = s8; /* 0x316e2: vstr s8, [r1, #12] */
L316e6: fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x316e6: vcmp.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x316ea: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L31714; } /* 0x316ee: bne 0x31714 */
    s1 = *(float *)(r5 + (40)); /* 0x316f0: vldr s1, [r5, #40] */
    s0 = *(float *)(r5 + (36)); /* 0x316f4: vldr s0, [r5, #36] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x316f8: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x316fc: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L31714; } /* 0x31700: bne 0x31714 */
    s1 = *(float *)(r5 + (48)); /* 0x31702: vldr s1, [r5, #48] */
    s0 = *(float *)(r5 + (44)); /* 0x31706: vldr s0, [r5, #44] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x3170a: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3170e: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31728; } /* 0x31712: beq 0x31728 */
L31714: s0 = *(float *)(r5 + (36)); /* 0x31714: vldr s0, [r5, #36] */
    *(float *)(r5 + (40)) = s0; /* 0x31718: vstr s0, [r5, #40] */
    s0 = *(float *)(r5 + (44)); /* 0x3171c: vldr s0, [r5, #44] */
    *(float *)(r5 + (48)) = s0; /* 0x31720: vstr s0, [r5, #48] */
    update_tone(); /* 0x31724: bl 0x32218 */
L31728: s1 = *(float *)(r5 + (64)); /* 0x31728: vldr s1, [r5, #64] */
    s0 = *(float *)(r5 + (60)); /* 0x3172c: vldr s0, [r5, #60] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x31730: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31734: vmrs APSR_nzcv, fpscr */
    if (z) { goto L317ca; } /* 0x31738: beq 0x317ca */
    *(float *)(r5 + (64)) = s0; /* 0x3173a: vstr s0, [r5, #64] */
    s1 = 0x1.6b33340000000p+4f; /* 0x3173e: vldr s1, [pc, #472] */
    s0 = (s0 * s1); /* 0x31742: vmul.f32 s0, s0, s1 */
    s2 = 0x1.4000000000000p+5f; /* 0x31746: vldr s2, [pc, #468] */
    s1 = (s0 / s2); /* 0x3174a: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x3174e: vmov.f32 s0, #1.000000e+01 */
    s0 = presence_power(s1); /* 0x31752: bl 0x30600 */
    s29 = s0; /* 0x31756: vmov.f32 s29, s0 */
    s31 = 0x1.54a1060000000p+1f; /* 0x3175a: vldr s31, [pc, #452] */
    s0 = s31; /* 0x3175e: vmov.f32 s0, s31 */
    s0 = stock_lfo(s0, false); /* 0x31762: bl 0x30c64 */
    s1 = 0x1.3333340000000p-2f; /* 0x31766: vldr s1, [pc, #444] */
    s30 = 1.000000e+00f; /* 0x3176a: vmov.f32 s30, #1.000000e+00 */
    r10 = (uintptr_t)((uint8_t *)state + 528); /* 0x3176e: ldr.w r10, [pc, #0x1b8] */
    s26 = (s0 / s1); /* 0x31772: vdiv.f32 s26, s0, s1 */
    s0 = s30; /* 0x31776: vmov.f32 s0, s30 */
    s0 = s0 + (s26 * s29); /* 0x3177a: vmla.f32 s0, s26, s29 */
    *(float *)(r10 + (0)) = s0; /* 0x3177e: vstr s0, [r10] */
    s0 = s31; /* 0x31782: vmov.f32 s0, s31 */
    s0 = stock_lfo(s0, true); /* 0x31786: bl 0x302c8 */
    s27 = (s26 / s29); /* 0x3178a: vdiv.f32 s27, s26, s29 */
    s28 = -2.000000e+00f; /* 0x3178e: vmov.f32 s28, #-2.000000e+00 */
    s1 = s30; /* 0x31792: vmov.f32 s1, s30 */
    s0 = (s0 * s28); /* 0x31796: vmul.f32 s0, s0, s28 */
    s1 = s1 - (s26 * s29); /* 0x3179a: vmls.f32 s1, s26, s29 */
    r9 = r10 + (0xc); /* 0x3179e: add.w r9, r10, #0xc */
    *(float *)(r10 + (4)) = s0; /* 0x317a2: vstr s0, [r10, #4] */
    s0 = s31; /* 0x317a6: vmov.f32 s0, s31 */
    *(float *)(r10 + (8)) = s1; /* 0x317aa: vstr s1, [r10, #8] */
    s2 = (s27 + s30); /* 0x317ae: vadd.f32 s2, s27, s30 */
    *(float *)(r9 + (0)) = s2; /* 0x317b2: vstr s2, [r9] */
    s0 = stock_lfo(s0, true); /* 0x317b6: bl 0x302c8 */
    s0 = (s0 * s28); /* 0x317ba: vmul.f32 s0, s0, s28 */
    s1 = (s30 - s27); /* 0x317be: vsub.f32 s1, s30, s27 */
    *(float *)(r9 + (4)) = s0; /* 0x317c2: vstr s0, [r9, #4] */
    *(float *)(r9 + (8)) = s1; /* 0x317c6: vstr s1, [r9, #8] */
L317ca: r0 = (uintptr_t)((uint8_t *)state + 184); /* 0x317ca: ldr r0, [pc, #0x160] */
    r1 = r0 - (0xc); /* 0x317cc: sub.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s17; /* 0x317d0: vstr s17, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x317d4: vldr s0, [r1] */
    s1 = *(float *)(r1 + (4)); /* 0x317d8: vldr s1, [r1, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x317dc: vldr s2, [r0, #4] */
    s0 = (s17 * s0); /* 0x317e0: vmul.f32 s0, s17, s0 */
    s5 = *(float *)(r0 + (8)); /* 0x317e4: vldr s5, [r0, #8] */
    s3 = *(float *)(r1 + (8)); /* 0x317e8: vldr s3, [r1, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 76); /* 0x317ec: ldr r1, [pc, #0x140] */
    r2 = r0 + (0xc); /* 0x317ee: add.w r2, r0, #0xc */
    s0 = s0 + (s2 * s1); /* 0x317f2: vmla.f32 s0, s2, s1 */
    s1 = *(float *)(r2 + (4)); /* 0x317f6: vldr s1, [r2, #4] */
    s4 = *(float *)(r1 + (0)); /* 0x317fa: vldr s4, [r1] */
    s0 = s0 + (s5 * s3); /* 0x317fe: vmla.f32 s0, s5, s3 */
    s3 = *(float *)(r2 + (8)); /* 0x31802: vldr s3, [r2, #8] */
    s5 = *(float *)(r1 + (4)); /* 0x31806: vldr s5, [r1, #4] */
    r1 = r0 + (0x24); /* 0x3180a: add.w r1, r0, #0x24 */
    s0 = s0 - (s1 * s4); /* 0x3180e: vmls.f32 s0, s1, s4 */
    s0 = s0 - (s3 * s5); /* 0x31812: vmls.f32 s0, s3, s5 */
    *(float *)(r2 + (0)) = s0; /* 0x31816: vstr s0, [r2] */
    *(float *)(r0 + (8)) = s2; /* 0x3181a: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s17; /* 0x3181e: vstr s17, [r0, #4] */
    *(float *)(r2 + (8)) = s1; /* 0x31822: vstr s1, [r2, #8] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31826: adds r0, #0x18 */
    *(float *)(r2 + (4)) = s0; /* 0x31828: vstr s0, [r2, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x3182c: vstr s0, [r1] */
    s1 = *(float *)(r0 + (0)); /* 0x31830: vldr s1, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x31834: vldr s3, [r0, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x31838: vldr s2, [r1, #4] */
    s1 = (s0 * s1); /* 0x3183c: vmul.f32 s1, s0, s1 */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31840: adds r0, #0x18 */
    r2 = r0 - (0x18); /* 0x31842: sub.w r2, r0, #0x18 */
    s5 = *(float *)(r1 + (8)); /* 0x31846: vldr s5, [r1, #8] */
    s1 = s1 + (s2 * s3); /* 0x3184a: vmla.f32 s1, s2, s3 */
    s6 = *(float *)(r2 + (8)); /* 0x3184e: vldr s6, [r2, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 84); /* 0x31852: ldr r2, [pc, #0xe0] */
    s3 = *(float *)(r0 + (4)); /* 0x31854: vldr s3, [r0, #4] */
    s4 = *(float *)(r2 + (0)); /* 0x31858: vldr s4, [r2] */
    s1 = s1 + (s5 * s6); /* 0x3185c: vmla.f32 s1, s5, s6 */
    s5 = *(float *)(r0 + (8)); /* 0x31860: vldr s5, [r0, #8] */
    s6 = *(float *)(r2 + (4)); /* 0x31864: vldr s6, [r2, #4] */
    r2 = r0 + (0x18); /* 0x31868: add.w r2, r0, #0x18 */
    s1 = s1 - (s3 * s4); /* 0x3186c: vmls.f32 s1, s3, s4 */
    s1 = s1 - (s5 * s6); /* 0x31870: vmls.f32 s1, s5, s6 */
    *(float *)(r0 + (0)) = s1; /* 0x31874: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s2; /* 0x31878: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x3187c: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x31880: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31884: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31888: adds r0, #0xc */
    *(float *)(r2 + (0)) = s1; /* 0x3188a: vstr s1, [r2] */
    s2 = *(float *)(r0 + (0)); /* 0x3188e: vldr s2, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x31892: vldr s3, [r0, #4] */
    s0 = *(float *)(r2 + (4)); /* 0x31896: vldr s0, [r2, #4] */
    s2 = (s1 * s2); /* 0x3189a: vmul.f32 s2, s1, s2 */
    s4 = *(float *)(r2 + (8)); /* 0x3189e: vldr s4, [r2, #8] */
    s5 = *(float *)(r0 + (8)); /* 0x318a2: vldr s5, [r0, #8] */
    r1 = r0 + (0x18); /* 0x318a6: add.w r1, r0, #0x18 */
    s2 = s2 + (s0 * s3); /* 0x318aa: vmla.f32 s2, s0, s3 */
    goto L31938; /* 0x318ae: b 0x31938 */
L31938: r0 = (uintptr_t)((uint8_t *)state + 92); /* 0x31938: ldr r0, [pc, #0x3f8] */
    s2 = s2 + (s4 * s5); /* 0x3193a: vmla.f32 s2, s4, s5 */
    s3 = *(float *)(r1 + (4)); /* 0x3193e: vldr s3, [r1, #4] */
    s6 = *(float *)(r0 + (0)); /* 0x31942: vldr s6, [r0] */
    s4 = *(float *)(r1 + (8)); /* 0x31946: vldr s4, [r1, #8] */
    s5 = *(float *)(r0 + (4)); /* 0x3194a: vldr s5, [r0, #4] */
    r0 = r1 + (0x5c); /* 0x3194e: add.w r0, r1, #0x5c */
    s2 = s2 - (s3 * s6); /* 0x31952: vmls.f32 s2, s3, s6 */
    r3 = r0 - (0x20); /* 0x31956: sub.w r3, r0, #0x20 */
    s2 = s2 - (s4 * s5); /* 0x3195a: vmls.f32 s2, s4, s5 */
    *(float *)(r1 + (0)) = s2; /* 0x3195e: vstr s2, [r1] */
    *(float *)(r2 + (8)) = s0; /* 0x31962: vstr s0, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x31966: vstr s1, [r2, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x3196a: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x3196e: vstr s2, [r1, #4] */
    *(float *)(r0 + (0)) = s2; /* 0x31972: vstr s2, [r0] */
    s0 = *(float *)(r3 + (0)); /* 0x31976: vldr s0, [r3] */
    s3 = *(float *)(r3 + (4)); /* 0x3197a: vldr s3, [r3, #4] */
    s5 = *(float *)(r0 + (4)); /* 0x3197e: vldr s5, [r0, #4] */
    s4 = (s2 * s0); /* 0x31982: vmul.f32 s4, s2, s0 */
    s0 = *(float *)(r3 + (8)); /* 0x31986: vldr s0, [r3, #8] */
    s1 = *(float *)(r0 + (8)); /* 0x3198a: vldr s1, [r0, #8] */
    s7 = *(float *)(r3 + (12)); /* 0x3198e: vldr s7, [r3, #12] */
    s4 = s4 + (s5 * s3); /* 0x31992: vmla.f32 s4, s5, s3 */
    s6 = *(float *)(r0 + (12)); /* 0x31996: vldr s6, [r0, #12] */
    r1 = r0 + (0x10); /* 0x3199a: add.w r1, r0, #0x10 */
    r2 = r0 - (0x10); /* 0x3199e: sub.w r2, r0, #0x10 */
    s3 = *(float *)(r1 + (4)); /* 0x319a2: vldr s3, [r1, #4] */
    s8 = *(float *)(r2 + (12)); /* 0x319a6: vldr s8, [r2, #12] */
    s4 = s4 + (s1 * s0); /* 0x319aa: vmla.f32 s4, s1, s0 */
    s0 = *(float *)(r2 + (4)); /* 0x319ae: vldr s0, [r2, #4] */
    s4 = s4 + (s6 * s7); /* 0x319b2: vmla.f32 s4, s6, s7 */
    s7 = *(float *)(r2 + (8)); /* 0x319b6: vldr s7, [r2, #8] */
    s6 = *(float *)(r1 + (8)); /* 0x319ba: vldr s6, [r1, #8] */
    s4 = s4 - (s3 * s0); /* 0x319be: vmls.f32 s4, s3, s0 */
    s0 = *(float *)(r1 + (12)); /* 0x319c2: vldr s0, [r1, #12] */
    s4 = s4 - (s6 * s7); /* 0x319c6: vmls.f32 s4, s6, s7 */
    s7 = *(float *)(r2 + (0)); /* 0x319ca: vldr s7, [r2] */
    s4 = s4 - (s0 * s8); /* 0x319ce: vmls.f32 s4, s0, s8 */
    s0 = (s4 / s7); /* 0x319d2: vdiv.f32 s0, s4, s7 */
    *(float *)(r1 + (0)) = s0; /* 0x319d6: vstr s0, [r1] */
    *(float *)(r0 + (12)) = s1; /* 0x319da: vstr s1, [r0, #12] */
    *(float *)(r0 + (8)) = s5; /* 0x319de: vstr s5, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x319e2: vstr s2, [r0, #4] */
    *(float *)(r1 + (12)) = s6; /* 0x319e6: vstr s6, [r1, #12] */
    flags_add(r0, 0x2c, &n, &z, &c, &v); r0 = r0 + (0x2c); /* 0x319ea: adds r0, #0x2c */
    *(float *)(r1 + (8)) = s3; /* 0x319ec: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x319f0: vstr s0, [r1, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x319f4: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x319f8: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x319fa: vldr s1, [r0] */
    s4 = *(float *)(r0 + (4)); /* 0x319fe: vldr s4, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31a02: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x31a04: vmul.f32 s1, s0, s1 */
    s3 = *(float *)(r0 + (4)); /* 0x31a08: vldr s3, [r0, #4] */
    s5 = *(float *)(r0 + (8)); /* 0x31a0c: vldr s5, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31a10: subs r0, #0xc */
    s1 = s1 + (s3 * s4); /* 0x31a12: vmla.f32 s1, s3, s4 */
    s6 = *(float *)(r0 + (8)); /* 0x31a16: vldr s6, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 124); /* 0x31a1a: ldr r0, [pc, #0x31c] */
    s7 = *(float *)(r0 + (0)); /* 0x31a1c: vldr s7, [r0] */
    s1 = s1 + (s5 * s6); /* 0x31a20: vmla.f32 s1, s5, s6 */
    r0 = r1 + (0x28); /* 0x31a24: add.w r0, r1, #0x28 */
    s4 = *(float *)(r0 + (4)); /* 0x31a28: vldr s4, [r0, #4] */
    s5 = *(float *)(r0 + (8)); /* 0x31a2c: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 124); /* 0x31a30: ldr r0, [pc, #0x304] */
    s1 = s1 - (s4 * s7); /* 0x31a32: vmls.f32 s1, s4, s7 */
    s6 = *(float *)(r0 + (4)); /* 0x31a36: vldr s6, [r0, #4] */
    r0 = r1 + (0x28); /* 0x31a3a: add.w r0, r1, #0x28 */
    s1 = s1 - (s5 * s6); /* 0x31a3e: vmls.f32 s1, s5, s6 */
    *(float *)(r0 + (0)) = s1; /* 0x31a42: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31a46: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31a48: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31a4c: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31a50: adds r0, #0xc */
    r1 = (uintptr_t)((uint8_t *)state + 132); /* 0x31a52: ldr r1, [pc, #0x2e8] */
    r10 = sp + (0x48); /* 0x31a54: add.w r10, sp, #0x48 */
    *(float *)(r0 + (8)) = s4; /* 0x31a58: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31a5c: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31a60: adds r0, #0x18 */
    r9 = sp + (0x38); /* 0x31a62: add.w r9, sp, #0x38 */
    *(float *)(r0 + (0)) = s1; /* 0x31a66: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31a6a: subs r0, #0xc */
    s3 = *(float *)(r0 + (0)); /* 0x31a6c: vldr s3, [r0] */
    s0 = *(float *)(r0 + (4)); /* 0x31a70: vldr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31a74: adds r0, #0xc */
    s3 = (s1 * s3); /* 0x31a76: vmul.f32 s3, s1, s3 */
    s4 = *(float *)(r0 + (4)); /* 0x31a7a: vldr s4, [r0, #4] */
    s5 = *(float *)(r0 + (8)); /* 0x31a7e: vldr s5, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31a82: subs r0, #0xc */
    s3 = s3 + (s4 * s0); /* 0x31a84: vmla.f32 s3, s4, s0 */
    s6 = *(float *)(r0 + (8)); /* 0x31a88: vldr s6, [r0, #8] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31a8c: adds r0, #0x18 */
    r2 = r0 - (0xc); /* 0x31a8e: sub.w r2, r0, #0xc */
    s0 = *(float *)(r0 + (4)); /* 0x31a92: vldr s0, [r0, #4] */
    s3 = s3 + (s5 * s6); /* 0x31a96: vmla.f32 s3, s5, s6 */
    s5 = *(float *)(r1 + (0)); /* 0x31a9a: vldr s5, [r1] */
    s6 = *(float *)(r1 + (4)); /* 0x31a9e: vldr s6, [r1, #4] */
    flags_sub(r1, 0x18, &n, &z, &c, &v); r1 = r1 - (0x18); /* 0x31aa2: subs r1, #0x18 */
    s3 = s3 - (s0 * s5); /* 0x31aa4: vmls.f32 s3, s0, s5 */
    s5 = *(float *)(r0 + (8)); /* 0x31aa8: vldr s5, [r0, #8] */
    s3 = s3 - (s5 * s6); /* 0x31aac: vmls.f32 s3, s5, s6 */
    *(float *)(r0 + (0)) = s3; /* 0x31ab0: vstr s3, [r0] */
    *(float *)(r2 + (8)) = s4; /* 0x31ab4: vstr s4, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x31ab8: vstr s1, [r2, #4] */
    *(float *)(r0 + (8)) = s0; /* 0x31abc: vstr s0, [r0, #8] */
    *(float *)(r0 + (4)) = s3; /* 0x31ac0: vstr s3, [r0, #4] */
    r0 = r1 - (0x8); /* 0x31ac4: sub.w r0, r1, #0x8 */
    *(float *)(r1 + (0)) = s2; /* 0x31ac8: vstr s2, [r1] */
    s0 = *(float *)(r0 + (0)); /* 0x31acc: vldr s0, [r0] */
    s1 = *(float *)(r1 + (4)); /* 0x31ad0: vldr s1, [r1, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x31ad4: vldr s4, [r0, #4] */
    s0 = (s2 * s0); /* 0x31ad8: vmul.f32 s0, s2, s0 */
    flags_add(r0, 0x10, &n, &z, &c, &v); r0 = r0 + (0x10); /* 0x31adc: adds r0, #0x10 */
    r2 = r0 - (0x74); /* 0x31ade: sub.w r2, r0, #0x74 */
    s0 = s0 + (s1 * s4); /* 0x31ae2: vmla.f32 s0, s1, s4 */
    s1 = *(float *)(r0 + (4)); /* 0x31ae6: vldr s1, [r0, #4] */
    s4 = *(float *)(r2 + (0)); /* 0x31aea: vldr s4, [r2] */
    s0 = s0 - (s1 * s4); /* 0x31aee: vmls.f32 s0, s1, s4 */
    *(float *)(r0 + (0)) = s0; /* 0x31af2: vstr s0, [r0] */
    *(float *)(r1 + (4)) = s2; /* 0x31af6: vstr s2, [r1, #4] */
    *(float *)(r0 + (4)) = s0; /* 0x31afa: vstr s0, [r0, #4] */
    r0 = r3 - (0x18); /* 0x31afe: sub.w r0, r3, #0x18 */
    r1 = r0 - (0x18); /* 0x31b02: sub.w r1, r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x31b06: vstr s0, [r0] */
    s1 = *(float *)(r1 + (0)); /* 0x31b0a: vldr s1, [r1] */
    s2 = *(float *)(r1 + (4)); /* 0x31b0e: vldr s2, [r1, #4] */
    s5 = *(float *)(r0 + (4)); /* 0x31b12: vldr s5, [r0, #4] */
    s1 = (s0 * s1); /* 0x31b16: vmul.f32 s1, s0, s1 */
    s4 = *(float *)(r1 + (8)); /* 0x31b1a: vldr s4, [r1, #8] */
    r1 = r0 - (0xc); /* 0x31b1e: sub.w r1, r0, #0xc */
    r2 = r0 + (0xc); /* 0x31b22: add.w r2, r0, #0xc */
    s1 = s1 + (s5 * s2); /* 0x31b26: vmla.f32 s1, s5, s2 */
    s2 = *(float *)(r0 + (8)); /* 0x31b2a: vldr s2, [r0, #8] */
    s6 = *(float *)(r1 + (8)); /* 0x31b2e: vldr s6, [r1, #8] */
    s1 = s1 + (s2 * s4); /* 0x31b32: vmla.f32 s1, s2, s4 */
    s4 = *(float *)(r1 + (4)); /* 0x31b36: vldr s4, [r1, #4] */
    s2 = *(float *)(r2 + (4)); /* 0x31b3a: vldr s2, [r2, #4] */
    s1 = s1 - (s2 * s4); /* 0x31b3e: vmls.f32 s1, s2, s4 */
    s4 = *(float *)(r2 + (8)); /* 0x31b42: vldr s4, [r2, #8] */
    s1 = s1 - (s4 * s6); /* 0x31b46: vmls.f32 s1, s4, s6 */
    s6 = *(float *)(r1 + (0)); /* 0x31b4a: vldr s6, [r1] */
    r1 = r0 + (0xc); /* 0x31b4e: add.w r1, r0, #0xc */
    s4 = (s1 / s6); /* 0x31b52: vdiv.f32 s4, s1, s6 */
    *(float *)(r1 + (0)) = s4; /* 0x31b56: vstr s4, [r1] */
    *(float *)(r0 + (8)) = s5; /* 0x31b5a: vstr s5, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31b5e: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31b62: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31b64: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s4; /* 0x31b68: vstr s4, [r0, #4] */
    s0 = 0x1.0a3d700000000p-3f; /* 0x31b6c: vldr s0, [pc, #464] */
    s1 = (s3 + s4); /* 0x31b70: vadd.f32 s1, s3, s4 */
    s3 = 3.000000e+00f; /* 0x31b74: vmov.f32 s3, #3.000000e+00 */
    s1 = (s1 * s0); /* 0x31b78: vmul.f32 s1, s1, s0 */
    *(float *)(r5 + (4)) = s1; /* 0x31b7c: vstr s1, [r5, #4] */
    s0 = *(float *)(r5 + (8)); /* 0x31b80: vldr s0, [r5, #8] */
    *(float *)(sp + (72)) = s0; /* 0x31b84: vstr s0, [sp, #72] */
    s2 = (s1 - s0); /* 0x31b88: vsub.f32 s2, s1, s0 */
    s1 = (s2 / s3); /* 0x31b8c: vdiv.f32 s1, s2, s3 */
    s3 = 2.000000e+00f; /* 0x31b90: vmov.f32 s3, #2.000000e+00 */
    s2 = (s0 + s1); /* 0x31b94: vadd.f32 s2, s0, s1 */
    *(float *)(sp + (76)) = s2; /* 0x31b98: vstr s2, [sp, #76] */
    s2 = s0; /* 0x31b9c: vmov.f32 s2, s0 */
    s2 = s2 + (s1 * s3); /* 0x31ba0: vmla.f32 s2, s1, s3 */
    *(float *)(sp + (80)) = s2; /* 0x31ba4: vstr s2, [sp, #80] */
    s2 = 3.000000e+00f; /* 0x31ba8: vmov.f32 s2, #3.000000e+00 */
    s0 = s0 + (s1 * s2); /* 0x31bac: vmla.f32 s0, s1, s2 */
    *(float *)(sp + (84)) = s0; /* 0x31bb0: vstr s0, [sp, #84] */
    s30 = 0x1.99999a0000000p-3f; /* 0x31bb4: vldr s30, [pc, #396] */
    s29 = 0x1.99999a0000000p-3f; /* 0x31bb8: vldr s29, [pc, #392] */
    s26 = 0x1.4000000000000p+5f; /* 0x31bbc: vldr s26, [pc, #-676] */
    s28 = -0x1.4000000000000p+5f; /* 0x31bc0: vldr s28, [pc, #388] */
    s27 = 1.000000e+00f; /* 0x31bc4: vmov.f32 s27, #1.000000e+00 */
    r11 = 0x4; /* 0x31bc8: mov.w r11, #0x4 */
L31bcc: s0 = *(float *)(r10 + (0)); /* 0x31bcc: vldr s0, [r10] */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x31bd0: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31bd4: vmrs APSR_nzcv, fpscr */
    ; /* 0x31bd8: ite lo */
    if (!c) { s1 = -(s0); } /* 0x31bda: vneglo.f32 s1, s0 */
    if (c) { s1 = s0; } /* 0x31bde: vmovhs.f32 s1, s0 */
    fn = (s0 < s26); fz = (s0 == s26); fv = (s0 != s0 || s26 != s26); fc = !fn; /* 0x31be2: vcmpe.f32 s0, s26 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31be6: vmrs APSR_nzcv, fpscr */
    ; /* 0x31bea: it ge */
    if (n == v) { s17 = s26; } /* 0x31bec: vmovge.f32 s17, s26 */
    if (n == v) { goto L31c2e; } /* 0x31bf0: bge 0x31c2e */
    fn = (s0 < s28); fz = (s0 == s28); fv = (s0 != s0 || s28 != s28); fc = !fn; /* 0x31bf2: vcmpe.f32 s0, s28 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31bf6: vmrs APSR_nzcv, fpscr */
    ; /* 0x31bfa: it ls */
    if (!c || z) { s17 = s28; } /* 0x31bfc: vmovls.f32 s17, s28 */
    if (!c || z) { goto L31c2e; } /* 0x31c00: bls 0x31c2e */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x31c02: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31c06: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31c1e; } /* 0x31c0a: ble 0x31c1e */
    s0 = -(s30 * s1); /* 0x31c0c: vnmul.f32 s0, s30, s1 */
    s0 = marshell_exp(s0); /* 0x31c10: bl 0x30418 */
    s0 = (s27 - s0); /* 0x31c14: vsub.f32 s0, s27, s0 */
    s17 = (s0 * s26); /* 0x31c18: vmul.f32 s17, s0, s26 */
    goto L31c2e; /* 0x31c1c: b 0x31c2e */
L31c1e: s0 = -(s29 * s1); /* 0x31c1e: vnmul.f32 s0, s29, s1 */
    s0 = marshell_exp(s0); /* 0x31c22: bl 0x30418 */
    s0 = (s27 - s0); /* 0x31c26: vsub.f32 s0, s27, s0 */
    s17 = (s0 * s28); /* 0x31c2a: vmul.f32 s17, s0, s28 */
L31c2e: flags_sub(r11, 0x1, &n, &z, &c, &v); r11 = r11 - (0x1); /* 0x31c2e: subs.w r11, r11, #0x1 */
    r10 = r10 + (0x4); /* 0x31c32: add.w r10, r10, #0x4 */
    *(float *)r9 = s17; r9 += 4; /* 0x31c36: vstmia r9!, {s17} */
    if (!z) { goto L31bcc; } /* 0x31c3a: bne 0x31bcc */
    s26 = fir_push(&fir_input, (const float *)(sp + 56), knob_curve + 513, s16); goto L31c9c;
L31c9c: r0 = (uintptr_t)((uint8_t *)state + 496); /* 0x31c9c: ldr r0, [pc, #0xb8] */
    s0 = 0x1.99999a0000000p-4f; /* 0x31c9e: vldr s0, [pc, #180] */
    r2 = r0 - (0x20); /* 0x31ca2: sub.w r2, r0, #0x20 */
    r3 = r0 + (0x10); /* 0x31ca6: add.w r3, r0, #0x10 */
    s1 = (s26 * s0); /* 0x31caa: vmul.f32 s1, s26, s0 */
    s0 = *(float *)(r5 + (4)); /* 0x31cae: vldr s0, [r5, #4] */
    r1 = r0 - (0x10); /* 0x31cb2: sub.w r1, r0, #0x10 */
    *(float *)(r5 + (8)) = s0; /* 0x31cb6: vstr s0, [r5, #8] */
    *(float *)(r0 + (0)) = s1; /* 0x31cba: vstr s1, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x31cbe: vldr s0, [r2] */
    s14 = *(float *)(r2 + (4)); /* 0x31cc2: vldr s14, [r2, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x31cc6: vldr s2, [r0, #4] */
    s0 = (s1 * s0); /* 0x31cca: vmul.f32 s0, s1, s0 */
    s13 = *(float *)(r2 + (8)); /* 0x31cce: vldr s13, [r2, #8] */
    s3 = *(float *)(r0 + (8)); /* 0x31cd2: vldr s3, [r0, #8] */
    s12 = *(float *)(r2 + (12)); /* 0x31cd6: vldr s12, [r2, #12] */
    s0 = s0 + (s2 * s14); /* 0x31cda: vmla.f32 s0, s2, s14 */
    s11 = *(float *)(r0 + (12)); /* 0x31cde: vldr s11, [r0, #12] */
    s10 = *(float *)(r1 + (4)); /* 0x31ce2: vldr s10, [r1, #4] */
    s5 = *(float *)(r3 + (4)); /* 0x31ce6: vldr s5, [r3, #4] */
    s9 = *(float *)(r1 + (8)); /* 0x31cea: vldr s9, [r1, #8] */
    s4 = *(float *)(r3 + (8)); /* 0x31cee: vldr s4, [r3, #8] */
    s0 = s0 + (s3 * s13); /* 0x31cf2: vmla.f32 s0, s3, s13 */
    s7 = *(float *)(r3 + (12)); /* 0x31cf6: vldr s7, [r3, #12] */
    s8 = *(float *)(r1 + (12)); /* 0x31cfa: vldr s8, [r1, #12] */
    s6 = *(float *)(r1 + (0)); /* 0x31cfe: vldr s6, [r1] */
    s0 = s0 + (s11 * s12); /* 0x31d02: vmla.f32 s0, s11, s12 */
    s0 = s0 - (s5 * s10); /* 0x31d06: vmls.f32 s0, s5, s10 */
    s0 = s0 - (s4 * s9); /* 0x31d0a: vmls.f32 s0, s4, s9 */
    s0 = s0 - (s7 * s8); /* 0x31d0e: vmls.f32 s0, s7, s8 */
    s28 = (s0 / s6); /* 0x31d12: vdiv.f32 s28, s0, s6 */
    *(float *)(r3 + (0)) = s28; /* 0x31d16: vstr s28, [r3] */
    *(float *)(r0 + (12)) = s3; /* 0x31d1a: vstr s3, [r0, #12] */
    *(float *)(r0 + (8)) = s2; /* 0x31d1e: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31d22: vstr s1, [r0, #4] */
    *(float *)(r3 + (12)) = s4; /* 0x31d26: vstr s4, [r3, #12] */
    *(float *)(r3 + (8)) = s5; /* 0x31d2a: vstr s5, [r3, #8] */
    *(float *)(r3 + (4)) = s28; /* 0x31d2e: vstr s28, [r3, #4] */
    goto L31d5c; /* 0x31d32: b 0x31d5c */
L31d5c: *(float *)(r5 + (12)) = s28; /* 0x31d5c: vstr s28, [r5, #12] */
    r12 = 0xbfc00000u; /* 0x31d60: ldr.w r12, [pc, #0x390] */
    r2 = sp + (0x8); /* 0x31d64: add r2, sp, #0x8 */
    s3 = *(float *)(r5 + (16)); /* 0x31d66: vldr s3, [r5, #16] */
    s0 = 3.000000e+00f; /* 0x31d6a: vmov.f32 s0, #3.000000e+00 */
    s8 = 2.000000e+00f; /* 0x31d6e: vmov.f32 s8, #2.000000e+00 */
    s2 = 1.500000e+00f; /* 0x31d72: vmov.f32 s2, #1.500000e+00 */
    s6 = -1.500000e+00f; /* 0x31d76: vmov.f32 s6, #-1.500000e+00 */
    s4 = -7.000000e+00f; /* 0x31d7a: vmov.f32 s4, #-7.000000e+00 */
    r3 = sp + (0x20); /* 0x31d7e: add r3, sp, #0x20 */
    s5 = 0x1.0000000000000p-10f; /* 0x31d80: vldr s5, [pc, #884] */
    s7 = (s28 - s3); /* 0x31d84: vsub.f32 s7, s28, s3 */
    *(float *)(sp + (8)) = s3; /* 0x31d88: vstr s3, [sp, #8] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x31d8c: movs r0, #0x0 */
    s1 = (s7 / s0); /* 0x31d8e: vdiv.f32 s1, s7, s0 */
    s7 = s3; /* 0x31d92: vmov.f32 s7, s3 */
    s7 = s7 + (s1 * s8); /* 0x31d96: vmla.f32 s7, s1, s8 */
    s8 = s3; /* 0x31d9a: vmov.f32 s8, s3 */
    s8 = s8 + (s1 * s0); /* 0x31d9e: vmla.f32 s8, s1, s0 */
    s0 = (s3 + s1); /* 0x31da2: vadd.f32 s0, s3, s1 */
    *(float *)(sp + (12)) = s0; /* 0x31da6: vstr s0, [sp, #12] */
    *(float *)(sp + (16)) = s7; /* 0x31daa: vstr s7, [sp, #16] */
    *(float *)(sp + (20)) = s8; /* 0x31dae: vstr s8, [sp, #20] */
    ; /* 0x31db2: nop  */
L31db4: r1 = r2 + (((uint32_t)r0 << 2)); /* 0x31db4: add.w r1, r2, r0, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x31db8: vldr s0, [r1] */
    r1 = to_bits(s0); /* 0x31dbc: vmov r1, s0 */
    fn = (s16 < s0); fz = (s16 == s0); fv = (s16 != s16 || s0 != s0); fc = !fn; /* 0x31dc0: vcmpe.f32 s16, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31dc4: vmrs APSR_nzcv, fpscr */
    s1 = -(s0); /* 0x31dc8: vneg.f32 s1, s0 */
    s1 = (!z && n == v) ? s1 : s0; /* 0x31dcc: vselgt.f32 s1, s1, s0 */
    flags_sub(r1, 0x3fc00000, &n, &z, &c, &v); /* 0x31dd0: cmp.w r1, #0x3fc00000 */
    ; /* 0x31dd4: itt ge */
    if (n == v) { r1 = r3 + (((uint32_t)r0 << 2)); } /* 0x31dd6: addge.w r1, r3, r0, lsl #2 */
    if (n == v) { *(float *)(r1 + (0)) = s2; } /* 0x31dda: vstrge s2, [r1] */
    if (n == v) { goto L31e7a; } /* 0x31dde: bge 0x31e7a */
    r1 = to_bits(s0); /* 0x31de0: vmov r1, s0 */
    flags_sub(r1, r12, &n, &z, &c, &v); /* 0x31de4: cmp r1, r12 */
    ; /* 0x31de6: itt hs */
    if (c) { r1 = r3 + (((uint32_t)r0 << 2)); } /* 0x31de8: addhs.w r1, r3, r0, lsl #2 */
    if (c) { *(float *)(r1 + (0)) = s6; } /* 0x31dec: vstrhs s6, [r1] */
    if (c) { goto L31e7a; } /* 0x31df0: bhs 0x31e7a */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x31df2: vcmpe.f32 s0, #0 */
    r1 = r3 + (((uint32_t)r0 << 2)); /* 0x31df6: add.w r1, r3, r0, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31dfa: vmrs APSR_nzcv, fpscr */
    s0 = (s1 * s4); /* 0x31dfe: vmul.f32 s0, s1, s4 */
    if (z || n != v) { goto L31e3e; } /* 0x31e02: ble 0x31e3e */
    s1 = s27; /* 0x31e04: vmov.f32 s1, s27 */
    s1 = s1 + (s0 * s5); /* 0x31e08: vmla.f32 s1, s0, s5 */
    s0 = (s1 * s1); /* 0x31e0c: vmul.f32 s0, s1, s1 */
    s0 = (s0 * s0); /* 0x31e10: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31e14: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31e18: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31e1c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31e20: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31e24: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31e28: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31e2c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31e30: vmul.f32 s0, s0, s0 */
    s0 = (s27 - s0); /* 0x31e34: vsub.f32 s0, s27, s0 */
    s0 = (s0 * s2); /* 0x31e38: vmul.f32 s0, s0, s2 */
    goto L31e76; /* 0x31e3c: b 0x31e76 */
L31e3e: s3 = s27; /* 0x31e3e: vmov.f32 s3, s27 */
    s3 = s3 + (s0 * s5); /* 0x31e42: vmla.f32 s3, s0, s5 */
    s0 = (s3 * s3); /* 0x31e46: vmul.f32 s0, s3, s3 */
    s0 = (s0 * s0); /* 0x31e4a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31e4e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31e52: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31e56: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31e5a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31e5e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31e62: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31e66: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31e6a: vmul.f32 s0, s0, s0 */
    s0 = (s27 - s0); /* 0x31e6e: vsub.f32 s0, s27, s0 */
    s0 = (s0 * s6); /* 0x31e72: vmul.f32 s0, s0, s6 */
L31e76: *(float *)(r1 + (0)) = s0; /* 0x31e76: vstr s0, [r1] */
L31e7a: flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x31e7a: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x31e7c: cmp r0, #0x4 */
    if (n != v) { goto L31db4; } /* 0x31e7e: blt 0x31db4 */
    s17 = fir_push(&fir_output, (const float *)(sp + 32), knob_curve + 513, s16); goto L31edc;
L31edc: r11 = (uintptr_t)((uint8_t *)state + 552); /* 0x31edc: ldr.w r11, [pc, #0x220] */
    *(float *)(r5 + (16)) = s28; /* 0x31ee0: vstr s28, [r5, #16] */
    r1 = r11 - (0x18); /* 0x31ee4: sub.w r1, r11, #0x18 */
    *(float *)(r11 + (0)) = s17; /* 0x31ee8: vstr s17, [r11] */
    s0 = *(float *)(r1 + (0)); /* 0x31eec: vldr s0, [r1] */
    s8 = *(float *)(r1 + (4)); /* 0x31ef0: vldr s8, [r1, #4] */
    s2 = *(float *)(r11 + (4)); /* 0x31ef4: vldr s2, [r11, #4] */
    s1 = (s17 * s0); /* 0x31ef8: vmul.f32 s1, s17, s0 */
    s9 = *(float *)(r1 + (8)); /* 0x31efc: vldr s9, [r1, #8] */
    s7 = *(float *)(r11 + (8)); /* 0x31f00: vldr s7, [r11, #8] */
    r12 = r1 + (0x24); /* 0x31f04: add.w r12, r1, #0x24 */
    s1 = s1 + (s2 * s8); /* 0x31f08: vmla.f32 s1, s2, s8 */
    r9 = r1 + (0x30); /* 0x31f0c: add.w r9, r1, #0x30 */
    r0 = r1 + (0x48); /* 0x31f10: add.w r0, r1, #0x48 */
    r1 = r0 - (0x3c); /* 0x31f14: sub.w r1, r0, #0x3c */
    s3 = *(float *)(r12 + (4)); /* 0x31f18: vldr s3, [r12, #4] */
    s6 = *(float *)(r1 + (4)); /* 0x31f1c: vldr s6, [r1, #4] */
    s1 = s1 + (s7 * s9); /* 0x31f20: vmla.f32 s1, s7, s9 */
    s5 = *(float *)(r12 + (8)); /* 0x31f24: vldr s5, [r12, #8] */
    s0 = *(float *)(r1 + (8)); /* 0x31f28: vldr s0, [r1, #8] */
    s4 = *(float *)(r1 + (0)); /* 0x31f2c: vldr s4, [r1] */
    lr = r0 - (0xc); /* 0x31f30: sub.w lr, r0, #0xc */
    r2 = r0 + (0x18); /* 0x31f34: add.w r2, r0, #0x18 */
    s1 = s1 - (s3 * s6); /* 0x31f38: vmls.f32 s1, s3, s6 */
    r10 = r0 + (0xc); /* 0x31f3c: add.w r10, r0, #0xc */
    r3 = r0 + (0x24); /* 0x31f40: add.w r3, r0, #0x24 */
    r1 = r0 + (0x3c); /* 0x31f44: add.w r1, r0, #0x3c */
    s1 = s1 - (s5 * s0); /* 0x31f48: vmls.f32 s1, s5, s0 */
    s0 = (s1 / s4); /* 0x31f4c: vdiv.f32 s0, s1, s4 */
    *(float *)(r12 + (0)) = s0; /* 0x31f50: vstr s0, [r12] */
    *(float *)(r11 + (8)) = s2; /* 0x31f54: vstr s2, [r11, #8] */
    *(float *)(r11 + (4)) = s17; /* 0x31f58: vstr s17, [r11, #4] */
    *(float *)(r12 + (8)) = s3; /* 0x31f5c: vstr s3, [r12, #8] */
    *(float *)(r12 + (4)) = s0; /* 0x31f60: vstr s0, [r12, #4] */
    r12 = r0 - (0xc); /* 0x31f64: sub.w r12, r0, #0xc */
    r11 = r0 + (0x30); /* 0x31f68: add.w r11, r0, #0x30 */
    *(float *)(r12 + (0)) = s0; /* 0x31f6c: vstr s0, [r12] */
    s1 = *(float *)(r9 + (0)); /* 0x31f70: vldr s1, [r9] */
    s8 = *(float *)(r9 + (4)); /* 0x31f74: vldr s8, [r9, #4] */
    s9 = *(float *)(r9 + (8)); /* 0x31f78: vldr s9, [r9, #8] */
    r9 = r0 - (0xc); /* 0x31f7c: sub.w r9, r0, #0xc */
    s1 = (s0 * s1); /* 0x31f80: vmul.f32 s1, s0, s1 */
    s3 = *(float *)(r9 + (4)); /* 0x31f84: vldr s3, [r9, #4] */
    s7 = *(float *)(r9 + (8)); /* 0x31f88: vldr s7, [r9, #8] */
    r9 = (uintptr_t)((uint8_t *)state + 140); /* 0x31f8c: ldr.w r9, [pc, #0x174] */
    r12 = r0 + (0x48); /* 0x31f90: add.w r12, r0, #0x48 */
    s1 = s1 + (s3 * s8); /* 0x31f94: vmla.f32 s1, s3, s8 */
    s2 = *(float *)(r0 + (4)); /* 0x31f98: vldr s2, [r0, #4] */
    s6 = *(float *)(r9 + (0)); /* 0x31f9c: vldr s6, [r9] */
    s4 = *(float *)(r0 + (8)); /* 0x31fa0: vldr s4, [r0, #8] */
    s5 = *(float *)(r9 + (4)); /* 0x31fa4: vldr s5, [r9, #4] */
    r9 = r0 + (0x60); /* 0x31fa8: add.w r9, r0, #0x60 */
    s1 = s1 + (s7 * s9); /* 0x31fac: vmla.f32 s1, s7, s9 */
    s1 = s1 - (s2 * s6); /* 0x31fb0: vmls.f32 s1, s2, s6 */
    s1 = s1 - (s4 * s5); /* 0x31fb4: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31fb8: vstr s1, [r0] */
    *(float *)(lr + (8)) = s3; /* 0x31fbc: vstr s3, [lr, #8] */
    *(float *)(lr + (4)) = s0; /* 0x31fc0: vstr s0, [lr, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x31fc4: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31fc8: vstr s1, [r0, #4] */
    *(float *)(r2 + (0)) = s1; /* 0x31fcc: vstr s1, [r2] */
    s0 = *(float *)(r10 + (0)); /* 0x31fd0: vldr s0, [r10] */
    s8 = *(float *)(r10 + (4)); /* 0x31fd4: vldr s8, [r10, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x31fd8: vldr s3, [r2, #4] */
    s0 = (s1 * s0); /* 0x31fdc: vmul.f32 s0, s1, s0 */
    s9 = *(float *)(r10 + (8)); /* 0x31fe0: vldr s9, [r10, #8] */
    r10 = (uintptr_t)((uint8_t *)state + 148); /* 0x31fe4: ldr.w r10, [pc, #0x120] */
    flags_add(r0, 0x54, &n, &z, &c, &v); r0 = r0 + (0x54); /* 0x31fe8: adds r0, #0x54 */
    s7 = *(float *)(r2 + (8)); /* 0x31fea: vldr s7, [r2, #8] */
    s0 = s0 + (s3 * s8); /* 0x31fee: vmla.f32 s0, s3, s8 */
    s6 = *(float *)(r10 + (0)); /* 0x31ff2: vldr s6, [r10] */
    s2 = *(float *)(r3 + (4)); /* 0x31ff6: vldr s2, [r3, #4] */
    s4 = *(float *)(r3 + (8)); /* 0x31ffa: vldr s4, [r3, #8] */
    s5 = *(float *)(r10 + (4)); /* 0x31ffe: vldr s5, [r10, #4] */
    r10 = r0 + (0x18); /* 0x32002: add.w r10, r0, #0x18 */
    s0 = s0 + (s7 * s9); /* 0x32006: vmla.f32 s0, s7, s9 */
    s0 = s0 - (s2 * s6); /* 0x3200a: vmls.f32 s0, s2, s6 */
    s0 = s0 - (s4 * s5); /* 0x3200e: vmls.f32 s0, s4, s5 */
    *(float *)(r3 + (0)) = s0; /* 0x32012: vstr s0, [r3] */
    *(float *)(r2 + (8)) = s3; /* 0x32016: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x3201a: vstr s1, [r2, #4] */
    *(float *)(r3 + (8)) = s2; /* 0x3201e: vstr s2, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x32022: vstr s0, [r3, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x32026: vstr s0, [r1] */
    s1 = *(float *)(r11 + (0)); /* 0x3202a: vldr s1, [r11] */
    s9 = *(float *)(r11 + (4)); /* 0x3202e: vldr s9, [r11, #4] */
    s5 = *(float *)(r1 + (4)); /* 0x32032: vldr s5, [r1, #4] */
    s1 = (s0 * s1); /* 0x32036: vmul.f32 s1, s0, s1 */
    s8 = *(float *)(r11 + (8)); /* 0x3203a: vldr s8, [r11, #8] */
    s7 = *(float *)(r1 + (8)); /* 0x3203e: vldr s7, [r1, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 164); /* 0x32042: ldr r2, [pc, #0xc8] */
    s1 = s1 + (s5 * s9); /* 0x32044: vmla.f32 s1, s5, s9 */
    r3 = r2 - (0x8); /* 0x32048: sub.w r3, r2, #0x8 */
    s2 = *(float *)(r12 + (4)); /* 0x3204c: vldr s2, [r12, #4] */
    s6 = *(float *)(r3 + (0)); /* 0x32050: vldr s6, [r3] */
    s3 = *(float *)(r12 + (8)); /* 0x32054: vldr s3, [r12, #8] */
    s4 = *(float *)(r3 + (4)); /* 0x32058: vldr s4, [r3, #4] */
    s1 = s1 + (s7 * s8); /* 0x3205c: vmla.f32 s1, s7, s8 */
    s1 = s1 - (s2 * s6); /* 0x32060: vmls.f32 s1, s2, s6 */
    s1 = s1 - (s3 * s4); /* 0x32064: vmls.f32 s1, s3, s4 */
    *(float *)(r12 + (0)) = s1; /* 0x32068: vstr s1, [r12] */
    *(float *)(r1 + (8)) = s5; /* 0x3206c: vstr s5, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x32070: vstr s0, [r1, #4] */
    *(float *)(r12 + (8)) = s2; /* 0x32074: vstr s2, [r12, #8] */
    *(float *)(r12 + (4)) = s1; /* 0x32078: vstr s1, [r12, #4] */
    *(float *)(r9 + (0)) = s1; /* 0x3207c: vstr s1, [r9] */
    s0 = *(float *)(r0 + (0)); /* 0x32080: vldr s0, [r0] */
    s9 = *(float *)(r0 + (4)); /* 0x32084: vldr s9, [r0, #4] */
    s2 = *(float *)(r9 + (4)); /* 0x32088: vldr s2, [r9, #4] */
    s0 = (s1 * s0); /* 0x3208c: vmul.f32 s0, s1, s0 */
    s8 = *(float *)(r0 + (8)); /* 0x32090: vldr s8, [r0, #8] */
    s7 = *(float *)(r9 + (8)); /* 0x32094: vldr s7, [r9, #8] */
    s6 = *(float *)(r2 + (0)); /* 0x32098: vldr s6, [r2] */
    s0 = s0 + (s2 * s9); /* 0x3209c: vmla.f32 s0, s2, s9 */
    s3 = *(float *)(r10 + (4)); /* 0x320a0: vldr s3, [r10, #4] */
    s4 = *(float *)(r2 + (4)); /* 0x320a4: vldr s4, [r2, #4] */
    s5 = *(float *)(r10 + (8)); /* 0x320a8: vldr s5, [r10, #8] */
    s0 = s0 + (s7 * s8); /* 0x320ac: vmla.f32 s0, s7, s8 */
    s0 = s0 - (s3 * s6); /* 0x320b0: vmls.f32 s0, s3, s6 */
    s0 = s0 - (s5 * s4); /* 0x320b4: vmls.f32 s0, s5, s4 */
    *(float *)(r10 + (0)) = s0; /* 0x320b8: vstr s0, [r10] */
    *(float *)(r9 + (8)) = s2; /* 0x320bc: vstr s2, [r9, #8] */
    *(float *)(r9 + (4)) = s1; /* 0x320c0: vstr s1, [r9, #4] */
    *(float *)(r10 + (8)) = s3; /* 0x320c4: vstr s3, [r10, #8] */
    *(float *)(r10 + (4)) = s0; /* 0x320c8: vstr s0, [r10, #4] */
    s0 = (s0 * s19); /* 0x320cc: vmul.f32 s0, s0, s19 */
    s1 = *(float *)(r5 + (72)); /* 0x320d0: vldr s1, [r5, #72] */
    s0 = (s0 * s1); /* 0x320d4: vmul.f32 s0, s0, s1 */
    *(float *)(r6 + (0)) = s0; /* 0x320d8: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x320dc: vstr s0, [r6, #4] */
L320e0: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x320e0: adds r4, r4, #0x2 */
    flags_sub(r4, r7, &n, &z, &c, &v); /* 0x320e2: cmp r4, r7 */
    if (n != v) { goto L31564; } /* 0x320e4: blt.w 0x31564 */
    ; /* 0x320ea: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x320f0: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
