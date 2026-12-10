/* C transcription of GlacianClean. Stock AMP SHA-256: 00fa09b5a7c61fe3c311cea4d7821f3e082615e09e1749656b20922e05329b11 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[193];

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

static void update_tone(void)
{
    uintptr_t r0 = 0, r1 = 0, r2 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    ; /* 0x327c0: vpush {d8, d9} */
    s10 = 3.000000e+00f; /* 0x327c4: vmov.f32 s10, #3.000000e+00 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x327c8: ldr r2, [pc, #0xc8] */
    s3 = 0x1.e952fa0000000p-4f; /* 0x327ca: vldr s3, [pc, #208] */
    s5 = -0x1.43bcac0000000p-2f; /* 0x327ce: vldr s5, [pc, #208] */
    s0 = *(float *)(r2 + (36)); /* 0x327d2: vldr s0, [r2, #36] */
    s6 = 0x1.1accf60000000p-2f; /* 0x327d6: vldr s6, [pc, #204] */
    s1 = *(float *)(r2 + (44)); /* 0x327da: vldr s1, [r2, #44] */
    s2 = 0x1.a636e00000000p-10f; /* 0x327de: vldr s2, [pc, #184] */
    s3 = (s0 * s3); /* 0x327e2: vmul.f32 s3, s0, s3 */
    s8 = 0x1.a6ddc80000000p-10f; /* 0x327e6: vldr s8, [pc, #192] */
    s5 = (s0 * s5); /* 0x327ea: vmul.f32 s5, s0, s5 */
    s6 = (s0 * s6); /* 0x327ee: vmul.f32 s6, s0, s6 */
    s9 = (s1 * s2); /* 0x327f2: vmul.f32 s9, s1, s2 */
    s15 = 0x1.4594220000000p-4f; /* 0x327f6: vldr s15, [pc, #180] */
    s3 = s3 + (s1 * s8); /* 0x327fa: vmla.f32 s3, s1, s8 */
    s5 = s5 - (s1 * s2); /* 0x327fe: vmls.f32 s5, s1, s2 */
    s6 = s6 - (s1 * s8); /* 0x32802: vmls.f32 s6, s1, s8 */
    s10 = (s0 * s10); /* 0x32806: vmul.f32 s10, s0, s10 */
    s9 = s9 - (s0 * s15); /* 0x3280a: vmls.f32 s9, s0, s15 */
    s19 = 0x1.5a8d320000000p+0f; /* 0x3280e: vldr s19, [pc, #160] */
    s3 = s3 + (s0 * s1); /* 0x32812: vmla.f32 s3, s0, s1 */
    s5 = s5 - (s10 * s1); /* 0x32816: vmls.f32 s5, s10, s1 */
    s14 = 0x1.1d3a9a0000000p-9f; /* 0x3281a: vldr s14, [pc, #152] */
    s18 = 0x1.b0c2720000000p-1f; /* 0x3281e: vldr s18, [pc, #152] */
    s13 = 0x1.665c800000000p-10f; /* 0x32822: vldr s13, [pc, #152] */
    s17 = -0x1.c6739c0000000p+1f; /* 0x32826: vldr s17, [pc, #160] */
    s12 = 0x1.660e640000000p-10f; /* 0x3282a: vldr s12, [pc, #160] */
    s16 = 0x1.855d9a0000000p+1f; /* 0x3282e: vldr s16, [pc, #160] */
    s11 = 0x1.1d138c0000000p-9f; /* 0x32832: vldr s11, [pc, #160] */
    s6 = s6 + (s10 * s1); /* 0x32836: vmla.f32 s6, s10, s1 */
    s4 = 0x1.8445680000000p-13f; /* 0x3283a: vldr s4, [pc, #132] */
    s9 = s9 - (s0 * s1); /* 0x3283e: vmls.f32 s9, s0, s1 */
    s7 = 0x1.186b0c0000000p-13f; /* 0x32842: vldr s7, [pc, #128] */
    s14 = s14 + (s0 * s19); /* 0x32846: vmla.f32 s14, s0, s19 */
    s13 = s13 - (s0 * s18); /* 0x3284a: vmls.f32 s13, s0, s18 */
    s12 = -s12 + (s0 * s17); /* 0x3284e: vnmls.f32 s12, s0, s17 */
    s11 = -s11 + (s0 * s16); /* 0x32852: vnmls.f32 s11, s0, s16 */
    r0 = (uintptr_t)((uint8_t *)state + 232); /* 0x32856: ldr r0, [pc, #0x80] */
    s0 = (s3 + s4); /* 0x32858: vadd.f32 s0, s3, s4 */
    s1 = (s5 - s7); /* 0x3285c: vsub.f32 s1, s5, s7 */
    s2 = (s6 - s4); /* 0x32860: vsub.f32 s2, s6, s4 */
    s3 = (s9 + s7); /* 0x32864: vadd.f32 s3, s9, s7 */
    *(float *)(r0 + (0)) = s0; /* 0x32868: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x3286c: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x32870: vstr s2, [r0, #8] */
    r1 = r0 + (0x10); /* 0x32874: add.w r1, r0, #0x10 */
    *(float *)(r0 + (12)) = s3; /* 0x32878: vstr s3, [r0, #12] */
    *(float *)(r1 + (0)) = s14; /* 0x3287c: vstr s14, [r1] */
    *(float *)(r1 + (4)) = s12; /* 0x32880: vstr s12, [r1, #4] */
    *(float *)(r1 + (8)) = s11; /* 0x32884: vstr s11, [r1, #8] */
    *(float *)(r1 + (12)) = s13; /* 0x32888: vstr s13, [r1, #12] */
    ; /* 0x3288c: vpop {d8, d9} */
    return; /* 0x32890: bx lr */
}

static void initialize_presence(void)
{
    uintptr_t r0 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0;
    ; /* 0x328dc: push {r4, r5, r6, lr} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x328de: ldr r0, [pc, #0x98] */
    s1 = 1.300000e+01f; /* 0x328e0: vmov.f32 s1, #1.300000e+01 */
    s2 = 0x1.4000000000000p+5f; /* 0x328e4: vldr s2, [pc, #148] */
    ; /* 0x328e8: vpush {d8, d9, d10} */
    s0 = *(float *)(r0 + (20)); /* 0x328ec: vldr s0, [r0, #20] */
    s0 = (s0 * s1); /* 0x328f0: vmul.f32 s0, s0, s1 */
    s1 = (s0 / s2); /* 0x328f4: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x328f8: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x328fc: bl 0x30d4c */
    s19 = 0x1.6cbcfa0000000p+0f; /* 0x32900: vldr s19, [pc, #124] */
    s17 = s0; /* 0x32904: vmov.f32 s17, s0 */
    s0 = s19; /* 0x32908: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, false); /* 0x3290c: bl 0x313b0 */
    s1 = 0x1.d70a3e0000000p-2f; /* 0x32910: vldr s1, [pc, #112] */
    s16 = 1.000000e+00f; /* 0x32914: vmov.f32 s16, #1.000000e+00 */
    r4 = (uintptr_t)((uint8_t *)state + 404); /* 0x32918: ldr r4, [pc, #0x6c] */
    s18 = (s0 / s1); /* 0x3291a: vdiv.f32 s18, s0, s1 */
    s0 = s16; /* 0x3291e: vmov.f32 s0, s16 */
    s0 = s0 + (s18 * s17); /* 0x32922: vmla.f32 s0, s18, s17 */
    *(float *)(r4 + (0)) = s0; /* 0x32926: vstr s0, [r4] */
    s0 = s19; /* 0x3292a: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, true); /* 0x3292e: bl 0x302f8 */
    s21 = (s18 / s17); /* 0x32932: vdiv.f32 s21, s18, s17 */
    s20 = -2.000000e+00f; /* 0x32936: vmov.f32 s20, #-2.000000e+00 */
    s1 = s16; /* 0x3293a: vmov.f32 s1, s16 */
    s0 = (s0 * s20); /* 0x3293e: vmul.f32 s0, s0, s20 */
    s1 = s1 - (s18 * s17); /* 0x32942: vmls.f32 s1, s18, s17 */
    r5 = r4 + (0xc); /* 0x32946: add.w r5, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x3294a: vstr s0, [r4, #4] */
    s0 = s19; /* 0x3294e: vmov.f32 s0, s19 */
    *(float *)(r4 + (8)) = s1; /* 0x32952: vstr s1, [r4, #8] */
    s2 = (s21 + s16); /* 0x32956: vadd.f32 s2, s21, s16 */
    *(float *)(r5 + (0)) = s2; /* 0x3295a: vstr s2, [r5] */
    s0 = stock_lfo(s0, true); /* 0x3295e: bl 0x302f8 */
    s0 = (s0 * s20); /* 0x32962: vmul.f32 s0, s0, s20 */
    s1 = (s16 - s21); /* 0x32966: vsub.f32 s1, s16, s21 */
    *(float *)(r5 + (4)) = s0; /* 0x3296a: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x3296e: vstr s1, [r5, #8] */
    ; /* 0x32972: vpop {d8, d9, d10} */
    return; /* 0x32976: pop {r4, r5, r6, pc} */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s16 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x31888: push {r4, r5, r6, lr} */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x3188a: ldr r4, [pc, #0x3ac] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x3188c: ldr r3, [pc, #0x3ac] */
    ; /* 0x3188e: vpush {d8, d9} */
    r12 = *(uint16_t *)(r0 + (0)); /* 0x31892: ldrh.w r12, [r0] */
    s16 = 0x0.0p+0f; /* 0x31896: vldr s16, [pc, #936] */
    r5 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x3189a: ldr r5, [pc, #0x3ac] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x3189c: movs r1, #0x0 */
    r2 = (uintptr_t)((uint8_t *)state + 160); /* 0x3189e: ldr r2, [pc, #0x3a4] */
    r12 = r5 + (((uint32_t)r12 << 2)); /* 0x318a0: add.w r12, r5, r12, lsl #2 */
    s0 = *(float *)(r12 + (0)); /* 0x318a4: vldr s0, [r12] */
    *(float *)(r4 + (12)) = s0; /* 0x318a8: vstr s0, [r4, #12] */
    r12 = *(uint16_t *)(r0 + (0x2)); /* 0x318ac: ldrh.w r12, [r0, #0x2] */
    r12 = r3 + (((uint32_t)r12 << 2)); /* 0x318b0: add.w r12, r3, r12, lsl #2 */
    s0 = *(float *)(r12 + (0)); /* 0x318b4: vldr s0, [r12] */
    *(float *)(r4 + (20)) = s0; /* 0x318b8: vstr s0, [r4, #20] */
    r12 = *(uint16_t *)(r0 + (0x4)); /* 0x318bc: ldrh.w r12, [r0, #0x4] */
    s0 = from_bits(r12); /* 0x318c0: vmov s0, r12 */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x318c4: ldr.w r12, [pc, #0x384] */
    s0 = (float)to_bits(s0); /* 0x318c8: vcvt.f32.u32 s0, s0 */
    s1 = *(float *)(r12 + (0)); /* 0x318cc: vldr s1, [r12] */
    s0 = (s0 * s1); /* 0x318d0: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (28)) = s0; /* 0x318d4: vstr s0, [r4, #28] */
    r12 = *(uint16_t *)(r0 + (0x6)); /* 0x318d8: ldrh.w r12, [r0, #0x6] */
    r12 = r3 + (((uint32_t)r12 << 2)); /* 0x318dc: add.w r12, r3, r12, lsl #2 */
    s0 = *(float *)(r12 + (0)); /* 0x318e0: vldr s0, [r12] */
    *(float *)(r4 + (36)) = s0; /* 0x318e4: vstr s0, [r4, #36] */
    r12 = *(uint16_t *)(r0 + (0x8)); /* 0x318e8: ldrh.w r12, [r0, #0x8] */
    r3 = r3 + (((uint32_t)r12 << 2)); /* 0x318ec: add.w r3, r3, r12, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x318f0: vldr s0, [r3] */
    *(float *)(r4 + (44)) = s0; /* 0x318f4: vstr s0, [r4, #44] */
    r0 = *(uint16_t *)(r0 + (0xa)); /* 0x318f8: ldrh r0, [r0, #0xa] */
    s0 = from_bits(r0); /* 0x318fa: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x318fe: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (52)) = s0; /* 0x31902: vstr s0, [r4, #52] */
    *(float *)(r4 + (0)) = s16; /* 0x31906: vstr s16, [r4] */
    *(float *)(r4 + (4)) = s16; /* 0x3190a: vstr s16, [r4, #4] */
    *(AliasWord *)(r2 + (0xc)) = r1; /* 0x3190e: str r1, [r2, #0xc] */
    *(AliasWord *)(r2 + (0x10)) = r1; /* 0x31910: str r1, [r2, #0x10] */
    *(AliasWord *)(r2 + (0x14)) = r1; /* 0x31912: str r1, [r2, #0x14] */
    *(AliasWord *)(r2 + (0x18)) = r1; /* 0x31914: str r1, [r2, #0x18] */
    *(AliasWord *)(r2 + (0x1c)) = r1; /* 0x31916: str r1, [r2, #0x1c] */
    *(AliasWord *)(r2 + (0x20)) = r1; /* 0x31918: str r1, [r2, #0x20] */
    *(AliasWord *)(r2 + (0x30)) = r1; /* 0x3191a: str r1, [r2, #0x30] */
    *(AliasWord *)(r2 + (0x34)) = r1; /* 0x3191c: str r1, [r2, #0x34] */
    *(AliasWord *)(r2 + (0x38)) = r1; /* 0x3191e: str r1, [r2, #0x38] */
    *(AliasWord *)(r2 + (0x3c)) = r1; /* 0x31920: str r1, [r2, #0x3c] */
    *(AliasWord *)(r2 + (0x40)) = r1; /* 0x31922: str r1, [r2, #0x40] */
    *(AliasWord *)(r2 + (0x44)) = r1; /* 0x31924: str r1, [r2, #0x44] */
    *(AliasWord *)(r2 + (0x68)) = r1; /* 0x31926: str r1, [r2, #0x68] */
    *(AliasWord *)(r2 + (0x6c)) = r1; /* 0x31928: str r1, [r2, #0x6c] */
    *(AliasWord *)(r2 + (0x70)) = r1; /* 0x3192a: str r1, [r2, #0x70] */
    *(AliasWord *)(r2 + (0x74)) = r1; /* 0x3192c: str r1, [r2, #0x74] */
    *(AliasWord *)(r2 + (0x78)) = r1; /* 0x3192e: str r1, [r2, #0x78] */
    *(AliasWord *)(r2 + (0x7c)) = r1; /* 0x31930: str r1, [r2, #0x7c] */
    *(AliasWord *)(r2 + (0x80)) = r1; /* 0x31932: str.w r1, [r2, #0x80] */
    *(AliasWord *)(r2 + (0x84)) = r1; /* 0x31936: str.w r1, [r2, #0x84] */
    *(AliasWord *)(r4 + (0x58)) = r1; /* 0x3193a: str r1, [r4, #0x58] */
    *(AliasWord *)(r4 + (0x5c)) = r1; /* 0x3193c: str r1, [r4, #0x5c] */
    *(AliasWord *)(r4 + (0x60)) = r1; /* 0x3193e: str r1, [r4, #0x60] */
    *(AliasWord *)(r4 + (0x64)) = r1; /* 0x31940: str r1, [r4, #0x64] */
    *(AliasWord *)(r2 + (0x94)) = r1; /* 0x31942: str.w r1, [r2, #0x94] */
    *(AliasWord *)(r2 + (0x98)) = r1; /* 0x31946: str.w r1, [r2, #0x98] */
    *(AliasWord *)(r2 + (0x9c)) = r1; /* 0x3194a: str.w r1, [r2, #0x9c] */
    *(AliasWord *)(r2 + (0xa0)) = r1; /* 0x3194e: str.w r1, [r2, #0xa0] */
    *(AliasWord *)(r2 + (0xa4)) = r1; /* 0x31952: str.w r1, [r2, #0xa4] */
    *(AliasWord *)(r2 + (0xa8)) = r1; /* 0x31956: str.w r1, [r2, #0xa8] */
    *(AliasWord *)(r2 + (0xb8)) = r1; /* 0x3195a: str.w r1, [r2, #0xb8] */
    *(AliasWord *)(r2 + (0xbc)) = r1; /* 0x3195e: str.w r1, [r2, #0xbc] */
    *(AliasWord *)(r2 + (0xc0)) = r1; /* 0x31962: str.w r1, [r2, #0xc0] */
    *(AliasWord *)(r2 + (0xc4)) = r1; /* 0x31966: str.w r1, [r2, #0xc4] */
    *(AliasWord *)(r2 + (0xc8)) = r1; /* 0x3196a: str.w r1, [r2, #0xc8] */
    *(AliasWord *)(r2 + (0xcc)) = r1; /* 0x3196e: str.w r1, [r2, #0xcc] */
    *(AliasWord *)(r2 + (0xdc)) = r1; /* 0x31972: str.w r1, [r2, #0xdc] */
    *(AliasWord *)(r2 + (0xe0)) = r1; /* 0x31976: str.w r1, [r2, #0xe0] */
    r0 = r2 + (0x1b4); /* 0x3197a: add.w r0, r2, #0x1b4 */
    *(AliasWord *)(r2 + (0xe4)) = r1; /* 0x3197e: str.w r1, [r2, #0xe4] */
    *(AliasWord *)(r2 + (0xe8)) = r1; /* 0x31982: str.w r1, [r2, #0xe8] */
    *(AliasWord *)(r2 + (0xec)) = r1; /* 0x31986: str.w r1, [r2, #0xec] */
    *(AliasWord *)(r2 + (0xf0)) = r1; /* 0x3198a: str.w r1, [r2, #0xf0] */
    *(AliasWord *)(r2 + (0x10c)) = r1; /* 0x3198e: str.w r1, [r2, #0x10c] */
    *(AliasWord *)(r2 + (0x110)) = r1; /* 0x31992: str.w r1, [r2, #0x110] */
    *(AliasWord *)(r2 + (0x114)) = r1; /* 0x31996: str.w r1, [r2, #0x114] */
    *(AliasWord *)(r2 + (0x118)) = r1; /* 0x3199a: str.w r1, [r2, #0x118] */
    *(AliasWord *)(r2 + (0x11c)) = r1; /* 0x3199e: str.w r1, [r2, #0x11c] */
    *(AliasWord *)(r2 + (0x120)) = r1; /* 0x319a2: str.w r1, [r2, #0x120] */
    *(AliasWord *)(r2 + (0x130)) = r1; /* 0x319a6: str.w r1, [r2, #0x130] */
    *(AliasWord *)(r2 + (0x134)) = r1; /* 0x319aa: str.w r1, [r2, #0x134] */
    *(AliasWord *)(r2 + (0x138)) = r1; /* 0x319ae: str.w r1, [r2, #0x138] */
    *(AliasWord *)(r2 + (0x13c)) = r1; /* 0x319b2: str.w r1, [r2, #0x13c] */
    *(AliasWord *)(r2 + (0x140)) = r1; /* 0x319b6: str.w r1, [r2, #0x140] */
    *(AliasWord *)(r2 + (0x144)) = r1; /* 0x319ba: str.w r1, [r2, #0x144] */
    *(AliasWord *)(r2 + (0x154)) = r1; /* 0x319be: str.w r1, [r2, #0x154] */
    *(AliasWord *)(r2 + (0x158)) = r1; /* 0x319c2: str.w r1, [r2, #0x158] */
    *(AliasWord *)(r2 + (0x15c)) = r1; /* 0x319c6: str.w r1, [r2, #0x15c] */
    *(AliasWord *)(r2 + (0x160)) = r1; /* 0x319ca: str.w r1, [r2, #0x160] */
    *(AliasWord *)(r2 + (0x164)) = r1; /* 0x319ce: str.w r1, [r2, #0x164] */
    *(AliasWord *)(r2 + (0x168)) = r1; /* 0x319d2: str.w r1, [r2, #0x168] */
    *(AliasWord *)(r2 + (0x178)) = r1; /* 0x319d6: str.w r1, [r2, #0x178] */
    *(AliasWord *)(r2 + (0x17c)) = r1; /* 0x319da: str.w r1, [r2, #0x17c] */
    *(AliasWord *)(r2 + (0x180)) = r1; /* 0x319de: str.w r1, [r2, #0x180] */
    *(AliasWord *)(r2 + (0x184)) = r1; /* 0x319e2: str.w r1, [r2, #0x184] */
    *(AliasWord *)(r2 + (0x188)) = r1; /* 0x319e6: str.w r1, [r2, #0x188] */
    *(AliasWord *)(r2 + (0x18c)) = r1; /* 0x319ea: str.w r1, [r2, #0x18c] */
    *(AliasWord *)(r2 + (0x19c)) = r1; /* 0x319ee: str.w r1, [r2, #0x19c] */
    *(AliasWord *)(r2 + (0x1a0)) = r1; /* 0x319f2: str.w r1, [r2, #0x1a0] */
    *(AliasWord *)(r2 + (0x1a4)) = r1; /* 0x319f6: str.w r1, [r2, #0x1a4] */
    *(AliasWord *)(r2 + (0x1a8)) = r1; /* 0x319fa: str.w r1, [r2, #0x1a8] */
    *(AliasWord *)(r2 + (0x1ac)) = r1; /* 0x319fe: str.w r1, [r2, #0x1ac] */
    *(AliasWord *)(r2 + (0x1b0)) = r1; /* 0x31a02: str.w r1, [r2, #0x1b0] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x31a06: movs r1, #0xa0 */
    memset((void *)r0, 0, r1); /* 0x31a08: bl 0x3012c */
    s0 = 0x1.eb20b20000000p+2f; /* 0x31a0c: vldr s0, [pc, #576] */
    s1 = -0x1.082f3a0000000p+3f; /* 0x31a10: vldr s1, [pc, #576] */
    s2 = 0x1.69ba6c0000000p-1f; /* 0x31a14: vldr s2, [pc, #576] */
    s3 = -0x1.2170740000000p+0f; /* 0x31a18: vldr s3, [pc, #576] */
    s4 = 0x1.3c31aa0000000p-3f; /* 0x31a1c: vldr s4, [pc, #576] */
    s5 = 0x1.082f3a0000000p+3f; /* 0x31a20: vldr s5, [pc, #576] */
    s6 = 0x1.16b3900000000p+2f; /* 0x31a24: vldr s6, [pc, #576] */
    s7 = 0x1.48d55c0000000p-17f; /* 0x31a28: vldr s7, [pc, #576] */
    s8 = 0x1.e25acc0000000p-2f; /* 0x31a2c: vldr s8, [pc, #576] */
    s9 = 0x1.b435260000000p-17f; /* 0x31a30: vldr s9, [pc, #576] */
    r0 = (uintptr_t)((uint8_t *)state + 160); /* 0x31a34: ldr r0, [pc, #0x20c] */
    *(float *)(r0 + (0)) = s0; /* 0x31a36: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x31a3a: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x31a3e: vstr s2, [r0, #8] */
    r0 = r4 + (0x38); /* 0x31a42: add.w r0, r4, #0x38 */
    *(float *)(r0 + (0)) = s3; /* 0x31a46: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x31a4a: vstr s4, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 196); /* 0x31a4e: ldr r0, [pc, #0x228] */
    *(float *)(r0 + (0)) = s5; /* 0x31a50: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x31a54: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x31a58: vstr s7, [r0, #8] */
    r0 = r4 + (0x40); /* 0x31a5c: add.w r0, r4, #0x40 */
    *(float *)(r0 + (0)) = s8; /* 0x31a60: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x31a64: vstr s9, [r0, #4] */
    update_tone(); /* 0x31a68: bl 0x327c0 */
    s6 = 0x1.1d06680000000p+0f; /* 0x31a6c: vldr s6, [pc, #524] */
    s3 = 0x1.c5f33a0000000p-1f; /* 0x31a70: vldr s3, [pc, #524] */
    s4 = 0x1.d066300000000p-4f; /* 0x31a74: vldr s4, [pc, #524] */
    s5 = 0x1.d066300000000p-4f; /* 0x31a78: vldr s5, [pc, #520] */
    s1 = *(float *)(r4 + (12)); /* 0x31a7c: vldr s1, [r4, #12] */
    r0 = r4 + (0x48); /* 0x31a80: add.w r0, r4, #0x48 */
    s0 = (s1 * s1); /* 0x31a84: vmul.f32 s0, s1, s1 */
    s2 = s0; /* 0x31a88: vmov.f32 s2, s0 */
    s7 = (s1 - s0); /* 0x31a8c: vsub.f32 s7, s1, s0 */
    s2 = s2 - (s1 * s6); /* 0x31a90: vmls.f32 s2, s1, s6 */
    s6 = (s0 - s1); /* 0x31a94: vsub.f32 s6, s0, s1 */
    s0 = -s0 + (s1 * s3); /* 0x31a98: vnmls.f32 s0, s1, s3 */
    s3 = (s7 - s5); /* 0x31a9c: vsub.f32 s3, s7, s5 */
    *(float *)(r0 + (0)) = s2; /* 0x31aa0: vstr s2, [r0] */
    s1 = (s6 - s4); /* 0x31aa4: vsub.f32 s1, s6, s4 */
    *(float *)(r0 + (4)) = s0; /* 0x31aa8: vstr s0, [r0, #4] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x31aac: adds r0, #0x8 */
    *(float *)(r0 + (0)) = s1; /* 0x31aae: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x31ab2: vstr s3, [r0, #4] */
    s0 = 0x1.b2e36a0000000p-1f; /* 0x31ab6: vldr s0, [pc, #464] */
    s1 = -0x1.27c0840000000p+0f; /* 0x31aba: vldr s1, [pc, #464] */
    s2 = 0x1.3957f60000000p-2f; /* 0x31abe: vldr s2, [pc, #464] */
    s3 = -0x1.47d6700000000p+0f; /* 0x31ac2: vldr s3, [pc, #464] */
    s4 = 0x1.2503fc0000000p-2f; /* 0x31ac6: vldr s4, [pc, #464] */
    s5 = 0x1.27c0840000000p+0f; /* 0x31aca: vldr s5, [pc, #464] */
    r0 = (uintptr_t)((uint8_t *)state + 332); /* 0x31ace: ldr r0, [pc, #0x1d0] */
    s6 = -0x1.e60f140000000p-2f; /* 0x31ad0: vldr s6, [pc, #464] */
    s7 = 0x1.2914100000000p-4f; /* 0x31ad4: vldr s7, [pc, #464] */
    s8 = -0x1.57ffdc0000000p-1f; /* 0x31ad8: vldr s8, [pc, #464] */
    s9 = 0x1.2a39cc0000000p-2f; /* 0x31adc: vldr s9, [pc, #464] */
    s10 = 0x1.27c0840000000p+0f; /* 0x31ae0: vldr s10, [pc, #440] */
    r1 = r0 + (0x24); /* 0x31ae4: add.w r1, r0, #0x24 */
    s11 = 0x1.df4b180000000p-1f; /* 0x31ae8: vldr s11, [pc, #456] */
    s12 = 0x1.4bf09a0000000p-6f; /* 0x31aec: vldr s12, [pc, #456] */
    s13 = 0x1.e100c80000000p-1f; /* 0x31af0: vldr s13, [pc, #456] */
    s14 = 0x1.211ebc0000000p-3f; /* 0x31af4: vldr s14, [pc, #456] */
    r2 = r0 - (0x24); /* 0x31af8: sub.w r2, r0, #0x24 */
    *(float *)(r2 + (0)) = s0; /* 0x31afc: vstr s0, [r2] */
    *(float *)(r2 + (4)) = s1; /* 0x31b00: vstr s1, [r2, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x31b04: vstr s2, [r2, #8] */
    r2 = r4 + (0x68); /* 0x31b08: add.w r2, r4, #0x68 */
    *(float *)(r2 + (0)) = s3; /* 0x31b0c: vstr s3, [r2] */
    *(float *)(r2 + (4)) = s4; /* 0x31b10: vstr s4, [r2, #4] */
    *(float *)(r0 + (0)) = s5; /* 0x31b14: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x31b18: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x31b1c: vstr s7, [r0, #8] */
    r0 = r2 + (0x8); /* 0x31b20: add.w r0, r2, #0x8 */
    *(float *)(r0 + (0)) = s8; /* 0x31b24: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x31b28: vstr s9, [r0, #4] */
    *(float *)(r1 + (0)) = s10; /* 0x31b2c: vstr s10, [r1] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x31b30: adds r0, #0x8 */
    *(float *)(r1 + (4)) = s11; /* 0x31b32: vstr s11, [r1, #4] */
    *(float *)(r1 + (8)) = s12; /* 0x31b36: vstr s12, [r1, #8] */
    *(float *)(r0 + (0)) = s13; /* 0x31b3a: vstr s13, [r0] */
    *(float *)(r0 + (4)) = s14; /* 0x31b3e: vstr s14, [r0, #4] */
    initialize_presence(); /* 0x31b42: bl 0x328dc */
    s0 = 0x1.843bc40000000p+0f; /* 0x31b46: vldr s0, [pc, #380] */
    s1 = 0x1.888c500000000p-1f; /* 0x31b4a: vldr s1, [pc, #380] */
    r0 = (uintptr_t)((uint8_t *)state + 452); /* 0x31b4e: ldr r0, [pc, #0x17c] */
    s2 = -0x1.843bc40000000p+0f; /* 0x31b50: vldr s2, [pc, #380] */
    s3 = 0x1.800e400000000p-1f; /* 0x31b54: vldr s3, [pc, #380] */
    s4 = -0x1.fc81dc0000000p+0f; /* 0x31b58: vldr s4, [pc, #380] */
    r3 = r4 + (0x80); /* 0x31b5c: add.w r3, r4, #0x80 */
    s5 = 0x1.f92a4e0000000p-1f; /* 0x31b60: vldr s5, [pc, #376] */
    r1 = r0 + (0x24); /* 0x31b64: add.w r1, r0, #0x24 */
    s6 = -0x1.77a2e40000000p+0f; /* 0x31b68: vldr s6, [pc, #372] */
    s7 = 0x1.0f80ea0000000p-3f; /* 0x31b6c: vldr s7, [pc, #372] */
    s8 = -0x1.1173a00000000p+0f; /* 0x31b70: vldr s8, [pc, #372] */
    r12 = r3 + (0x8); /* 0x31b74: add.w r12, r3, #0x8 */
    s9 = 0x1.dd47da0000000p-3f; /* 0x31b78: vldr s9, [pc, #368] */
    r2 = r0 + (0x48); /* 0x31b7c: add.w r2, r0, #0x48 */
    s10 = -0x1.770af20000000p-1f; /* 0x31b80: vldr s10, [pc, #364] */
    s11 = 0x1.5bf06a0000000p-2f; /* 0x31b84: vldr s11, [pc, #364] */
    s12 = 0x1.1623220000000p-5f; /* 0x31b88: vldr s12, [pc, #364] */
    r4 = r3 + (0x10); /* 0x31b8c: add.w r4, r3, #0x10 */
    s13 = 0x1.0f3ff40000000p-2f; /* 0x31b90: vldr s13, [pc, #360] */
    *(float *)(r0 + (0)) = s1; /* 0x31b94: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s2; /* 0x31b98: vstr s2, [r0, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x31b9c: vstr s3, [r0, #8] */
    *(float *)(r3 + (0)) = s4; /* 0x31ba0: vstr s4, [r3] */
    *(float *)(r3 + (4)) = s5; /* 0x31ba4: vstr s5, [r3, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x31ba8: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s6; /* 0x31bac: vstr s6, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x31bb0: vstr s7, [r1, #8] */
    *(float *)(r12 + (0)) = s8; /* 0x31bb4: vstr s8, [r12] */
    *(float *)(r12 + (4)) = s9; /* 0x31bb8: vstr s9, [r12, #4] */
    *(float *)(r2 + (0)) = s0; /* 0x31bbc: vstr s0, [r2] */
    *(float *)(r2 + (4)) = s10; /* 0x31bc0: vstr s10, [r2, #4] */
    *(float *)(r2 + (8)) = s11; /* 0x31bc4: vstr s11, [r2, #8] */
    *(float *)(r4 + (0)) = s12; /* 0x31bc8: vstr s12, [r4] */
    *(float *)(r4 + (4)) = s13; /* 0x31bcc: vstr s13, [r4, #4] */
    r0 = 0x3f7fbebau; goto L31bfc;
L31bfc: s0 = from_bits(r0); /* 0x31bfc: vmov s0, r0 */
    s2 = 1.000000e+00f; /* 0x31c00: vmov.f32 s2, #1.000000e+00 */
    r1 = (uintptr_t)((uint8_t *)state + 560); /* 0x31c04: ldr r1, [pc, #0x108] */
    r0 = r4 + (0x8); /* 0x31c06: add.w r0, r4, #0x8 */
    s2 = (s2 - s0); /* 0x31c0a: vsub.f32 s2, s2, s0 */
    s1 = -2.000000e+00f; /* 0x31c0e: vmov.f32 s1, #-2.000000e+00 */
    s1 = (s0 * s1); /* 0x31c12: vmul.f32 s1, s0, s1 */
    s2 = (s2 * s2); /* 0x31c16: vmul.f32 s2, s2, s2 */
    s0 = (s0 * s0); /* 0x31c1a: vmul.f32 s0, s0, s0 */
    *(float *)(r1 + (0)) = s2; /* 0x31c1e: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s16; /* 0x31c22: vstr s16, [r1, #4] */
    *(float *)(r1 + (8)) = s16; /* 0x31c26: vstr s16, [r1, #8] */
    *(float *)(r0 + (0)) = s1; /* 0x31c2a: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x31c2e: vstr s0, [r0, #4] */
    ; /* 0x31c32: vpop {d8, d9} */
    return; /* 0x31c36: pop {r4, r5, r6, pc} */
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
    ; /* 0x31d14: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x31d18: subs r7, r1, #0x0 */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x31d1a: ldr r1, [pc, #0x3fc] */
    ; /* 0x31d1c: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x31d20: ldrh r0, [r2] */
    s17 = 0x0.0p+0f; /* 0x31d22: vldr s17, [pc, #1016] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x31d26: ldr r3, [pc, #0x3f8] */
    r5 = 0x0; /* 0x31d28: mov.w r5, #0x0 */
    r8 = (uintptr_t)on;
    r3 = r3 + (((uint32_t)r0 << 2)); /* 0x31d30: add.w r3, r3, r0, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31d34: ldr r0, [pc, #0x3ec] */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x31d36: ldr.w r12, [pc, #0x3f0] */
    s0 = *(float *)(r3 + (0)); /* 0x31d3a: vldr s0, [r3] */
    *(float *)(r0 + (8)) = s0; /* 0x31d3e: vstr s0, [r0, #8] */
    r3 = *(uint16_t *)(r2 + (0x2)); /* 0x31d42: ldrh r3, [r2, #0x2] */
    r3 = r1 + (((uint32_t)r3 << 2)); /* 0x31d44: add.w r3, r1, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x31d48: vldr s0, [r3] */
    *(float *)(r0 + (16)) = s0; /* 0x31d4c: vstr s0, [r0, #16] */
    r3 = *(uint16_t *)(r2 + (0x4)); /* 0x31d50: ldrh r3, [r2, #0x4] */
    s1 = *(float *)(r12 + (0)); /* 0x31d52: vldr s1, [r12] */
    s0 = from_bits(r3); /* 0x31d56: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x31d5a: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31d5e: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (24)) = s0; /* 0x31d62: vstr s0, [r0, #24] */
    r3 = *(uint16_t *)(r2 + (0x6)); /* 0x31d66: ldrh r3, [r2, #0x6] */
    r3 = r1 + (((uint32_t)r3 << 2)); /* 0x31d68: add.w r3, r1, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x31d6c: vldr s0, [r3] */
    *(float *)(r0 + (32)) = s0; /* 0x31d70: vstr s0, [r0, #32] */
    r3 = *(uint16_t *)(r2 + (0x8)); /* 0x31d74: ldrh r3, [r2, #0x8] */
    r1 = r1 + (((uint32_t)r3 << 2)); /* 0x31d76: add.w r1, r1, r3, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x31d7a: vldr s0, [r1] */
    *(float *)(r0 + (40)) = s0; /* 0x31d7e: vstr s0, [r0, #40] */
    r1 = *(uint16_t *)(r2 + (0xa)); /* 0x31d82: ldrh r1, [r2, #0xa] */
    s0 = from_bits(r1); /* 0x31d84: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x31d88: vcvt.f32.u32 s0, s0 */
    *(float *)(r0 + (48)) = s0; /* 0x31d8c: vstr s0, [r0, #48] */
    ; /* 0x31d90: ittt le */
    ; /* 0x31d92: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x31d98: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s18 = 0x1.a36e2e0000000p-14f; /* 0x31d9c: vldr s18, [pc, #908] */
    s23 = 0x1.e952fa0000000p-4f; /* 0x31da0: vldr s23, [pc, #908] */
    s19 = 0x1.a6ddc80000000p-10f; /* 0x31da4: vldr s19, [pc, #908] */
    s20 = 0x1.8445680000000p-13f; /* 0x31da8: vldr s20, [pc, #908] */
    s24 = -0x1.43bcac0000000p-2f; /* 0x31dac: vldr s24, [pc, #908] */
    s21 = 0x1.a636e00000000p-10f; /* 0x31db0: vldr s21, [pc, #908] */
    s22 = 0x1.186b0c0000000p-13f; /* 0x31db4: vldr s22, [pc, #908] */
L31db8: r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x31db8: ldr r4, [pc, #0x368] */
    s0 = *(float *)(r4 + (12)); /* 0x31dba: vldr s0, [r4, #12] */
    s3 = *(float *)(r4 + (8)); /* 0x31dbe: vldr s3, [r4, #8] */
    fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x31dc2: vcmp.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31dc6: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31df4; } /* 0x31dca: beq 0x31df4 */
    fn = (s3 < s0); fz = (s3 == s0); fv = (s3 != s3 || s0 != s0); fc = !fn; /* 0x31dcc: vcmpe.f32 s3, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31dd0: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31de6; } /* 0x31dd4: ble 0x31de6 */
    s2 = (s0 + s18); /* 0x31dd6: vadd.f32 s2, s0, s18 */
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x31dda: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31dde: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31df8; } /* 0x31de2: ble 0x31df8 */
    goto L31df4; /* 0x31de4: b 0x31df4 */
L31de6: s2 = (s0 - s18); /* 0x31de6: vsub.f32 s2, s0, s18 */
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x31dea: vcmpe.f32 s2, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31dee: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31df8; } /* 0x31df2: bhs 0x31df8 */
L31df4: s2 = s3; /* 0x31df4: vmov.f32 s2, s3 */
L31df8: *(float *)(r4 + (12)) = s2; /* 0x31df8: vstr s2, [r4, #12] */
    s0 = *(float *)(r4 + (28)); /* 0x31dfc: vldr s0, [r4, #28] */
    s1 = *(float *)(r4 + (24)); /* 0x31e00: vldr s1, [r4, #24] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x31e04: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31e08: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31e36; } /* 0x31e0c: beq 0x31e36 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x31e0e: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31e12: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31e28; } /* 0x31e16: ble 0x31e28 */
    s0 = (s0 + s18); /* 0x31e18: vadd.f32 s0, s0, s18 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x31e1c: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31e20: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31e3a; } /* 0x31e24: ble 0x31e3a */
    goto L31e36; /* 0x31e26: b 0x31e36 */
L31e28: s0 = (s0 - s18); /* 0x31e28: vsub.f32 s0, s0, s18 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x31e2c: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31e30: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31e3a; } /* 0x31e34: bhs 0x31e3a */
L31e36: s0 = s1; /* 0x31e36: vmov.f32 s0, s1 */
L31e3a: *(float *)(r4 + (28)) = s0; /* 0x31e3a: vstr s0, [r4, #28] */
    s0 = *(float *)(r4 + (36)); /* 0x31e3e: vldr s0, [r4, #36] */
    s4 = *(float *)(r4 + (32)); /* 0x31e42: vldr s4, [r4, #32] */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x31e46: vcmp.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31e4a: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31e78; } /* 0x31e4e: beq 0x31e78 */
    fn = (s4 < s0); fz = (s4 == s0); fv = (s4 != s4 || s0 != s0); fc = !fn; /* 0x31e50: vcmpe.f32 s4, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31e54: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31e6a; } /* 0x31e58: ble 0x31e6a */
    s0 = (s0 + s18); /* 0x31e5a: vadd.f32 s0, s0, s18 */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x31e5e: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31e62: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31e7c; } /* 0x31e66: ble 0x31e7c */
    goto L31e78; /* 0x31e68: b 0x31e78 */
L31e6a: s0 = (s0 - s18); /* 0x31e6a: vsub.f32 s0, s0, s18 */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x31e6e: vcmpe.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31e72: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31e7c; } /* 0x31e76: bhs 0x31e7c */
L31e78: s0 = s4; /* 0x31e78: vmov.f32 s0, s4 */
L31e7c: *(float *)(r4 + (36)) = s0; /* 0x31e7c: vstr s0, [r4, #36] */
    s1 = *(float *)(r4 + (44)); /* 0x31e80: vldr s1, [r4, #44] */
    s5 = *(float *)(r4 + (40)); /* 0x31e84: vldr s5, [r4, #40] */
    fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x31e88: vcmp.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31e8c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31eba; } /* 0x31e90: beq 0x31eba */
    fn = (s5 < s1); fz = (s5 == s1); fv = (s5 != s5 || s1 != s1); fc = !fn; /* 0x31e92: vcmpe.f32 s5, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31e96: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31eac; } /* 0x31e9a: ble 0x31eac */
    s1 = (s1 + s18); /* 0x31e9c: vadd.f32 s1, s1, s18 */
    fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x31ea0: vcmpe.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31ea4: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31ebe; } /* 0x31ea8: ble 0x31ebe */
    goto L31eba; /* 0x31eaa: b 0x31eba */
L31eac: s1 = (s1 - s18); /* 0x31eac: vsub.f32 s1, s1, s18 */
    fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x31eb0: vcmpe.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31eb4: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31ebe; } /* 0x31eb8: bhs 0x31ebe */
L31eba: s1 = s5; /* 0x31eba: vmov.f32 s1, s5 */
L31ebe: *(float *)(r4 + (44)) = s1; /* 0x31ebe: vstr s1, [r4, #44] */
    s6 = *(float *)(r4 + (48)); /* 0x31ec2: vldr s6, [r4, #48] */
    *(float *)(r4 + (52)) = s6; /* 0x31ec6: vstr s6, [r4, #52] */
    r0 = *(uint8_t *)(r8 + (0)); /* 0x31eca: ldrb.w r0, [r8] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x31ece: cmp r0, #0x0 */
    if (z) { goto L327aa; } /* 0x31ed0: beq.w 0x327aa */
    r0 = (uintptr_t)data;
    fn = (s2 < s3); fz = (s2 == s3); fv = (s2 != s2 || s3 != s3); fc = !fn; /* 0x31ed6: vcmp.f32 s2, s3 */
    r6 = r0 + (((uint32_t)r5 << 2)); /* 0x31eda: add.w r6, r0, r5, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31ede: vmrs APSR_nzcv, fpscr */
    s16 = *(float *)(r6 + (0)); /* 0x31ee2: vldr s16, [r6] */
    if (z) { goto L31f2a; } /* 0x31ee6: beq 0x31f2a */
    s9 = 0x1.1d06680000000p+0f; /* 0x31ee8: vldr s9, [pc, #604] */
    s6 = 0x1.d066300000000p-4f; /* 0x31eec: vldr s6, [pc, #604] */
    s7 = 0x1.c5f33a0000000p-1f; /* 0x31ef0: vldr s7, [pc, #604] */
    s3 = (s2 * s2); /* 0x31ef4: vmul.f32 s3, s2, s2 */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x31ef8: ldr r0, [pc, #0x258] */
    r1 = r0 + (0x8); /* 0x31efa: add.w r1, r0, #0x8 */
    s8 = s3; /* 0x31efe: vmov.f32 s8, s3 */
    s10 = (s2 - s3); /* 0x31f02: vsub.f32 s10, s2, s3 */
    s8 = s8 - (s2 * s9); /* 0x31f06: vmls.f32 s8, s2, s9 */
    s9 = (s3 - s2); /* 0x31f0a: vsub.f32 s9, s3, s2 */
    s3 = -s3 + (s2 * s7); /* 0x31f0e: vnmls.f32 s3, s2, s7 */
    s2 = (s9 - s6); /* 0x31f12: vsub.f32 s2, s9, s6 */
    s6 = (s10 - s6); /* 0x31f16: vsub.f32 s6, s10, s6 */
    *(float *)(r0 + (0)) = s8; /* 0x31f1a: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x31f1e: vstr s3, [r0, #4] */
    *(float *)(r1 + (0)) = s2; /* 0x31f22: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s6; /* 0x31f26: vstr s6, [r1, #4] */
L31f2a: fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x31f2a: vcmp.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31f2e: vmrs APSR_nzcv, fpscr */
    ; /* 0x31f32: itt eq */
    if (z) { fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; } /* 0x31f34: vcmpeq.f32 s0, s4 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x31f38: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L31fe4; } /* 0x31f3c: beq 0x31fe4 */
    s4 = 0x1.1accf60000000p-2f; /* 0x31f3e: vldr s4, [pc, #536] */
    s8 = 0x1.4594220000000p-4f; /* 0x31f42: vldr s8, [pc, #536] */
    s7 = 3.000000e+00f; /* 0x31f46: vmov.f32 s7, #3.000000e+00 */
    s9 = 0x1.5a8d320000000p+0f; /* 0x31f4a: vldr s9, [pc, #532] */
    s5 = 0x1.1d3a9a0000000p-9f; /* 0x31f4e: vldr s5, [pc, #532] */
    s14 = 0x1.b0c2720000000p-1f; /* 0x31f52: vldr s14, [pc, #532] */
    s12 = 0x1.665c800000000p-10f; /* 0x31f56: vldr s12, [pc, #532] */
    s10 = -0x1.c6739c0000000p+1f; /* 0x31f5a: vldr s10, [pc, #532] */
    s6 = 0x1.660e640000000p-10f; /* 0x31f5e: vldr s6, [pc, #532] */
    s13 = 0x1.855d9a0000000p+1f; /* 0x31f62: vldr s13, [pc, #532] */
    s11 = 0x1.1d138c0000000p-9f; /* 0x31f66: vldr s11, [pc, #532] */
    s2 = (s0 * s23); /* 0x31f6a: vmul.f32 s2, s0, s23 */
    s3 = (s0 * s24); /* 0x31f6e: vmul.f32 s3, s0, s24 */
    s4 = (s0 * s4); /* 0x31f72: vmul.f32 s4, s0, s4 */
    s5 = s5 + (s0 * s9); /* 0x31f76: vmla.f32 s5, s0, s9 */
    s9 = (s1 * s21); /* 0x31f7a: vmul.f32 s9, s1, s21 */
    s2 = s2 + (s1 * s19); /* 0x31f7e: vmla.f32 s2, s1, s19 */
    s3 = s3 - (s1 * s21); /* 0x31f82: vmls.f32 s3, s1, s21 */
    s4 = s4 - (s1 * s19); /* 0x31f86: vmls.f32 s4, s1, s19 */
    s7 = (s0 * s7); /* 0x31f8a: vmul.f32 s7, s0, s7 */
    s9 = s9 - (s0 * s8); /* 0x31f8e: vmls.f32 s9, s0, s8 */
    s12 = s12 - (s0 * s14); /* 0x31f92: vmls.f32 s12, s0, s14 */
    s2 = s2 + (s0 * s1); /* 0x31f96: vmla.f32 s2, s0, s1 */
    s3 = s3 - (s7 * s1); /* 0x31f9a: vmls.f32 s3, s7, s1 */
    s4 = s4 + (s7 * s1); /* 0x31f9e: vmla.f32 s4, s7, s1 */
    s6 = -s6 + (s0 * s10); /* 0x31fa2: vnmls.f32 s6, s0, s10 */
    s9 = s9 - (s0 * s1); /* 0x31fa6: vmls.f32 s9, s0, s1 */
    s11 = -s11 + (s0 * s13); /* 0x31faa: vnmls.f32 s11, s0, s13 */
    r1 = (uintptr_t)((uint8_t *)state + 232); /* 0x31fae: ldr r1, [pc, #0x1d0] */
    s0 = (s2 + s20); /* 0x31fb0: vadd.f32 s0, s2, s20 */
    s1 = (s3 - s22); /* 0x31fb4: vsub.f32 s1, s3, s22 */
    s2 = (s4 - s20); /* 0x31fb8: vsub.f32 s2, s4, s20 */
    s3 = (s9 + s22); /* 0x31fbc: vadd.f32 s3, s9, s22 */
    *(float *)(r1 + (0)) = s0; /* 0x31fc0: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x31fc4: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x31fc8: vstr s2, [r1, #8] */
    r0 = r1 + (0x10); /* 0x31fcc: add.w r0, r1, #0x10 */
    *(float *)(r1 + (12)) = s3; /* 0x31fd0: vstr s3, [r1, #12] */
    *(float *)(r0 + (0)) = s5; /* 0x31fd4: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x31fd8: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s11; /* 0x31fdc: vstr s11, [r0, #8] */
    *(float *)(r0 + (12)) = s12; /* 0x31fe0: vstr s12, [r0, #12] */
L31fe4: s1 = *(float *)(r4 + (20)); /* 0x31fe4: vldr s1, [r4, #20] */
    s0 = *(float *)(r4 + (16)); /* 0x31fe8: vldr s0, [r4, #16] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x31fec: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31ff0: vmrs APSR_nzcv, fpscr */
    if (z) { goto L32086; } /* 0x31ff4: beq 0x32086 */
    s1 = 1.300000e+01f; /* 0x31ff6: vmov.f32 s1, #1.300000e+01 */
    *(float *)(r4 + (20)) = s0; /* 0x31ffa: vstr s0, [r4, #20] */
    s0 = (s0 * s1); /* 0x31ffe: vmul.f32 s0, s0, s1 */
    s2 = 0x1.4000000000000p+5f; /* 0x32002: vldr s2, [pc, #384] */
    s1 = (s0 / s2); /* 0x32006: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x3200a: vmov.f32 s0, #1.000000e+01 */
    s0 = stock_gain_pow10(s1); /* 0x3200e: bl 0x30d4c */
    s28 = 0x1.6cbcfa0000000p+0f; /* 0x32012: vldr s28, [pc, #372] */
    s27 = s0; /* 0x32016: vmov.f32 s27, s0 */
    s0 = s28; /* 0x3201a: vmov.f32 s0, s28 */
    s0 = stock_lfo(s0, false); /* 0x3201e: bl 0x313b0 */
    s1 = 0x1.d70a3e0000000p-2f; /* 0x32022: vldr s1, [pc, #360] */
    s25 = 1.000000e+00f; /* 0x32026: vmov.f32 s25, #1.000000e+00 */
    r9 = (uintptr_t)((uint8_t *)state + 404); /* 0x3202a: ldr.w r9, [pc, #0x164] */
    s26 = (s0 / s1); /* 0x3202e: vdiv.f32 s26, s0, s1 */
    s0 = s25; /* 0x32032: vmov.f32 s0, s25 */
    s0 = s0 + (s26 * s27); /* 0x32036: vmla.f32 s0, s26, s27 */
    *(float *)(r9 + (0)) = s0; /* 0x3203a: vstr s0, [r9] */
    s0 = s28; /* 0x3203e: vmov.f32 s0, s28 */
    s0 = stock_lfo(s0, true); /* 0x32042: bl 0x302f8 */
    s29 = (s26 / s27); /* 0x32046: vdiv.f32 s29, s26, s27 */
    s30 = -2.000000e+00f; /* 0x3204a: vmov.f32 s30, #-2.000000e+00 */
    s1 = s25; /* 0x3204e: vmov.f32 s1, s25 */
    s0 = (s0 * s30); /* 0x32052: vmul.f32 s0, s0, s30 */
    s1 = s1 - (s26 * s27); /* 0x32056: vmls.f32 s1, s26, s27 */
    r10 = r9 + (0xc); /* 0x3205a: add.w r10, r9, #0xc */
    *(float *)(r9 + (4)) = s0; /* 0x3205e: vstr s0, [r9, #4] */
    s0 = s28; /* 0x32062: vmov.f32 s0, s28 */
    *(float *)(r9 + (8)) = s1; /* 0x32066: vstr s1, [r9, #8] */
    s2 = (s29 + s25); /* 0x3206a: vadd.f32 s2, s29, s25 */
    *(float *)(r10 + (0)) = s2; /* 0x3206e: vstr s2, [r10] */
    s0 = stock_lfo(s0, true); /* 0x32072: bl 0x302f8 */
    s0 = (s0 * s30); /* 0x32076: vmul.f32 s0, s0, s30 */
    s1 = (s25 - s29); /* 0x3207a: vsub.f32 s1, s25, s29 */
    *(float *)(r10 + (4)) = s0; /* 0x3207e: vstr s0, [r10, #4] */
    *(float *)(r10 + (8)) = s1; /* 0x32082: vstr s1, [r10, #8] */
L32086: s0 = 0x1.19999a0000000p+0f; /* 0x32086: vldr s0, [pc, #268] */
    r12 = (uintptr_t)((uint8_t *)state + 172); /* 0x3208a: ldr.w r12, [pc, #0x10c] */
    r0 = (uintptr_t)((uint8_t *)state + 56); /* 0x3208e: ldr r0, [pc, #0x10c] */
    s0 = (s16 * s0); /* 0x32090: vmul.f32 s0, s16, s0 */
    r10 = r12 - (0xc); /* 0x32094: sub.w r10, r12, #0xc */
    lr = r10 + (0x18); /* 0x32098: add.w lr, r10, #0x18 */
    *(float *)(r12 + (0)) = s0; /* 0x3209c: vstr s0, [r12] */
    s1 = *(float *)(r10 + (0)); /* 0x320a0: vldr s1, [r10] */
    s9 = *(float *)(r10 + (4)); /* 0x320a4: vldr s9, [r10, #4] */
    s2 = *(float *)(r12 + (4)); /* 0x320a8: vldr s2, [r12, #4] */
    s1 = (s0 * s1); /* 0x320ac: vmul.f32 s1, s0, s1 */
    s5 = *(float *)(r10 + (8)); /* 0x320b0: vldr s5, [r10, #8] */
    s4 = *(float *)(r12 + (8)); /* 0x320b4: vldr s4, [r12, #8] */
    s8 = *(float *)(r0 + (0)); /* 0x320b8: vldr s8, [r0] */
    s1 = s1 + (s2 * s9); /* 0x320bc: vmla.f32 s1, s2, s9 */
    s3 = *(float *)(lr + (4)); /* 0x320c0: vldr s3, [lr, #4] */
    s7 = *(float *)(r0 + (4)); /* 0x320c4: vldr s7, [r0, #4] */
    s6 = *(float *)(lr + (8)); /* 0x320c8: vldr s6, [lr, #8] */
    r2 = r10 + (0x30); /* 0x320cc: add.w r2, r10, #0x30 */
    r11 = r2 - (0xc); /* 0x320d0: sub.w r11, r2, #0xc */
    s1 = s1 + (s4 * s5); /* 0x320d4: vmla.f32 s1, s4, s5 */
    r1 = r2 + (0x38); /* 0x320d8: add.w r1, r2, #0x38 */
    r0 = r1 + (0x10); /* 0x320dc: add.w r0, r1, #0x10 */
    r3 = r2 + (0xc); /* 0x320e0: add.w r3, r2, #0xc */
    r9 = r1 - (0x20); /* 0x320e4: sub.w r9, r1, #0x20 */
    r10 = r0 - (0x20); /* 0x320e8: sub.w r10, r0, #0x20 */
    s1 = s1 - (s3 * s8); /* 0x320ec: vmls.f32 s1, s3, s8 */
    s1 = s1 - (s6 * s7); /* 0x320f0: vmls.f32 s1, s6, s7 */
    *(float *)(lr + (0)) = s1; /* 0x320f4: vstr s1, [lr] */
    *(float *)(r12 + (8)) = s2; /* 0x320f8: vstr s2, [r12, #8] */
    *(float *)(r12 + (4)) = s0; /* 0x320fc: vstr s0, [r12, #4] */
    *(float *)(lr + (8)) = s3; /* 0x32100: vstr s3, [lr, #8] */
    *(float *)(lr + (4)) = s1; /* 0x32104: vstr s1, [lr, #4] */
    *(float *)(r2 + (0)) = s1; /* 0x32108: vstr s1, [r2] */
    s0 = *(float *)(r11 + (0)); /* 0x3210c: vldr s0, [r11] */
    s9 = *(float *)(r11 + (4)); /* 0x32110: vldr s9, [r11, #4] */
    goto L321a0; /* 0x32114: b 0x321a0 */
L321a0: s0 = (s1 * s0); /* 0x321a0: vmul.f32 s0, s1, s0 */
    s2 = *(float *)(r2 + (4)); /* 0x321a4: vldr s2, [r2, #4] */
    s7 = *(float *)(r11 + (8)); /* 0x321a8: vldr s7, [r11, #8] */
    s6 = *(float *)(r2 + (8)); /* 0x321ac: vldr s6, [r2, #8] */
    s0 = s0 + (s2 * s9); /* 0x321b0: vmla.f32 s0, s2, s9 */
    r12 = (uintptr_t)((uint8_t *)state + 64); /* 0x321b4: ldr.w r12, [pc, #0x4b8] */
    s3 = *(float *)(r3 + (4)); /* 0x321b8: vldr s3, [r3, #4] */
    s4 = *(float *)(r3 + (8)); /* 0x321bc: vldr s4, [r3, #8] */
    s8 = *(float *)(r12 + (0)); /* 0x321c0: vldr s8, [r12] */
    s5 = *(float *)(r12 + (4)); /* 0x321c4: vldr s5, [r12, #4] */
    s0 = s0 + (s6 * s7); /* 0x321c8: vmla.f32 s0, s6, s7 */
    s0 = s0 - (s3 * s8); /* 0x321cc: vmls.f32 s0, s3, s8 */
    s0 = s0 - (s4 * s5); /* 0x321d0: vmls.f32 s0, s4, s5 */
    *(float *)(r3 + (0)) = s0; /* 0x321d4: vstr s0, [r3] */
    *(float *)(r2 + (8)) = s2; /* 0x321d8: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x321dc: vstr s1, [r2, #4] */
    *(float *)(r3 + (8)) = s3; /* 0x321e0: vstr s3, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x321e4: vstr s0, [r3, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x321e8: vstr s0, [r1] */
    s1 = *(float *)(r9 + (0)); /* 0x321ec: vldr s1, [r9] */
    s14 = *(float *)(r9 + (4)); /* 0x321f0: vldr s14, [r9, #4] */
    s4 = *(float *)(r1 + (4)); /* 0x321f4: vldr s4, [r1, #4] */
    s1 = (s0 * s1); /* 0x321f8: vmul.f32 s1, s0, s1 */
    s13 = *(float *)(r9 + (8)); /* 0x321fc: vldr s13, [r9, #8] */
    s6 = *(float *)(r1 + (8)); /* 0x32200: vldr s6, [r1, #8] */
    s12 = *(float *)(r9 + (12)); /* 0x32204: vldr s12, [r9, #12] */
    s1 = s1 + (s4 * s14); /* 0x32208: vmla.f32 s1, s4, s14 */
    s11 = *(float *)(r1 + (12)); /* 0x3220c: vldr s11, [r1, #12] */
    s10 = *(float *)(r10 + (4)); /* 0x32210: vldr s10, [r10, #4] */
    s5 = *(float *)(r0 + (4)); /* 0x32214: vldr s5, [r0, #4] */
    s9 = *(float *)(r10 + (8)); /* 0x32218: vldr s9, [r10, #8] */
    s3 = *(float *)(r0 + (8)); /* 0x3221c: vldr s3, [r0, #8] */
    s1 = s1 + (s6 * s13); /* 0x32220: vmla.f32 s1, s6, s13 */
    s2 = *(float *)(r0 + (12)); /* 0x32224: vldr s2, [r0, #12] */
    s8 = *(float *)(r10 + (12)); /* 0x32228: vldr s8, [r10, #12] */
    s7 = *(float *)(r10 + (0)); /* 0x3222c: vldr s7, [r10] */
    s1 = s1 + (s11 * s12); /* 0x32230: vmla.f32 s1, s11, s12 */
    s1 = s1 - (s5 * s10); /* 0x32234: vmls.f32 s1, s5, s10 */
    s1 = s1 - (s3 * s9); /* 0x32238: vmls.f32 s1, s3, s9 */
    s1 = s1 - (s2 * s8); /* 0x3223c: vmls.f32 s1, s2, s8 */
    s2 = (s1 / s7); /* 0x32240: vdiv.f32 s2, s1, s7 */
    *(float *)(r0 + (0)) = s2; /* 0x32244: vstr s2, [r0] */
    *(float *)(r1 + (12)) = s6; /* 0x32248: vstr s6, [r1, #12] */
    *(float *)(r1 + (8)) = s4; /* 0x3224c: vstr s4, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x32250: vstr s0, [r1, #4] */
    *(float *)(r0 + (12)) = s3; /* 0x32254: vstr s3, [r0, #12] */
    *(float *)(r0 + (8)) = s5; /* 0x32258: vstr s5, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x3225c: vstr s2, [r0, #4] */
    s0 = *(float *)(r4 + (52)); /* 0x32260: vldr s0, [r4, #52] */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x32264: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32268: vmrs APSR_nzcv, fpscr */
    ; /* 0x3226c: itt eq */
    if (z) { s0 = *(float *)(r4 + (12)); } /* 0x3226e: vldreq s0, [r4, #12] */
    if (z) { s0 = (s2 * s0); } /* 0x32272: vmuleq.f32 s0, s2, s0 */
    if (z) { goto L322be; } /* 0x32276: beq 0x322be */
    r0 = (uintptr_t)((uint8_t *)state + 88); /* 0x32278: ldr r0, [pc, #0x3f8] */
    r2 = r0 - (0x10); /* 0x3227a: sub.w r2, r0, #0x10 */
    *(float *)(r0 + (0)) = s2; /* 0x3227e: vstr s2, [r0] */
    s1 = *(float *)(r2 + (0)); /* 0x32282: vldr s1, [r2] */
    s6 = *(float *)(r2 + (4)); /* 0x32286: vldr s6, [r2, #4] */
    s5 = *(float *)(r0 + (4)); /* 0x3228a: vldr s5, [r0, #4] */
    s1 = (s2 * s1); /* 0x3228e: vmul.f32 s1, s2, s1 */
    r1 = r0 + (0x8); /* 0x32292: add.w r1, r0, #0x8 */
    r3 = r0 - (0x8); /* 0x32296: sub.w r3, r0, #0x8 */
    s0 = *(float *)(r1 + (4)); /* 0x3229a: vldr s0, [r1, #4] */
    s1 = s1 + (s5 * s6); /* 0x3229e: vmla.f32 s1, s5, s6 */
    s4 = *(float *)(r3 + (4)); /* 0x322a2: vldr s4, [r3, #4] */
    s3 = *(float *)(r3 + (0)); /* 0x322a6: vldr s3, [r3] */
    s1 = s1 - (s0 * s4); /* 0x322aa: vmls.f32 s1, s0, s4 */
    s0 = (s1 / s3); /* 0x322ae: vdiv.f32 s0, s1, s3 */
    *(float *)(r1 + (0)) = s0; /* 0x322b2: vstr s0, [r1] */
    *(float *)(r0 + (4)) = s2; /* 0x322b6: vstr s2, [r0, #4] */
    *(float *)(r1 + (4)) = s0; /* 0x322ba: vstr s0, [r1, #4] */
L322be: r9 = (uintptr_t)((uint8_t *)state + 332); /* 0x322be: ldr.w r9, [pc, #0x3b8] */
    s1 = 5.000000e+00f; /* 0x322c2: vmov.f32 s1, #5.000000e+00 */
    r0 = r9 + (0x18); /* 0x322c6: add.w r0, r9, #0x18 */
    s1 = (s0 * s1); /* 0x322ca: vmul.f32 s1, s0, s1 */
    r12 = r0 - (0x30); /* 0x322ce: sub.w r12, r0, #0x30 */
    lr = r0 - (0x30); /* 0x322d2: sub.w lr, r0, #0x30 */
    *(float *)(r12 + (0)) = s1; /* 0x322d6: vstr s1, [r12] */
    r12 = r0 - (0x3c); /* 0x322da: sub.w r12, r0, #0x3c */
    s2 = *(float *)(lr + (4)); /* 0x322de: vldr s2, [lr, #4] */
    s0 = *(float *)(r12 + (0)); /* 0x322e2: vldr s0, [r12] */
    s8 = *(float *)(r12 + (4)); /* 0x322e6: vldr s8, [r12, #4] */
    r12 = r0 - (0x30); /* 0x322ea: sub.w r12, r0, #0x30 */
    s0 = (s1 * s0); /* 0x322ee: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r12 + (8)); /* 0x322f2: vldr s3, [r12, #8] */
    r12 = r0 - (0x3c); /* 0x322f6: sub.w r12, r0, #0x3c */
    lr = r0 - (0x24); /* 0x322fa: sub.w lr, r0, #0x24 */
    s0 = s0 + (s2 * s8); /* 0x322fe: vmla.f32 s0, s2, s8 */
    s7 = *(float *)(r12 + (8)); /* 0x32302: vldr s7, [r12, #8] */
    r12 = (uintptr_t)((uint8_t *)state + 104); /* 0x32306: ldr.w r12, [pc, #0x374] */
    r2 = r0 + (0x18); /* 0x3230a: add.w r2, r0, #0x18 */
    r10 = r0 + (0xc); /* 0x3230e: add.w r10, r0, #0xc */
    r3 = r0 + (0x24); /* 0x32312: add.w r3, r0, #0x24 */
    s6 = *(float *)(r12 + (0)); /* 0x32316: vldr s6, [r12] */
    s0 = s0 + (s3 * s7); /* 0x3231a: vmla.f32 s0, s3, s7 */
    s3 = *(float *)(lr + (4)); /* 0x3231e: vldr s3, [lr, #4] */
    r12 = r0 - (0x24); /* 0x32322: sub.w r12, r0, #0x24 */
    r1 = r0 + (0xd8); /* 0x32326: add.w r1, r0, #0xd8 */
    s4 = *(float *)(r12 + (8)); /* 0x3232a: vldr s4, [r12, #8] */
    r12 = (uintptr_t)((uint8_t *)state + 104); /* 0x3232e: ldr.w r12, [pc, #0x34c] */
    r11 = r0 + (0xcc); /* 0x32332: add.w r11, r0, #0xcc */
    s0 = s0 - (s3 * s6); /* 0x32336: vmls.f32 s0, s3, s6 */
    s5 = *(float *)(r12 + (4)); /* 0x3233a: vldr s5, [r12, #4] */
    r12 = r0 + (0xe4); /* 0x3233e: add.w r12, r0, #0xe4 */
    s0 = s0 - (s4 * s5); /* 0x32342: vmls.f32 s0, s4, s5 */
    *(float *)(lr + (0)) = s0; /* 0x32346: vstr s0, [lr] */
    lr = r0 - (0x30); /* 0x3234a: sub.w lr, r0, #0x30 */
    *(float *)(lr + (8)) = s2; /* 0x3234e: vstr s2, [lr, #8] */
    *(float *)(lr + (4)) = s1; /* 0x32352: vstr s1, [lr, #4] */
    lr = r0 - (0x24); /* 0x32356: sub.w lr, r0, #0x24 */
    *(float *)(lr + (8)) = s3; /* 0x3235a: vstr s3, [lr, #8] */
    *(float *)(lr + (4)) = s0; /* 0x3235e: vstr s0, [lr, #4] */
    lr = r0 - (0xc); /* 0x32362: sub.w lr, r0, #0xc */
    *(float *)(lr + (0)) = s0; /* 0x32366: vstr s0, [lr] */
    s1 = *(float *)(r9 + (0)); /* 0x3236a: vldr s1, [r9] */
    s7 = *(float *)(r9 + (4)); /* 0x3236e: vldr s7, [r9, #4] */
    s8 = *(float *)(r9 + (8)); /* 0x32372: vldr s8, [r9, #8] */
    r9 = r0 - (0xc); /* 0x32376: sub.w r9, r0, #0xc */
    s1 = (s0 * s1); /* 0x3237a: vmul.f32 s1, s0, s1 */
    s2 = *(float *)(r9 + (8)); /* 0x3237e: vldr s2, [r9, #8] */
    r9 = (uintptr_t)((uint8_t *)state + 112); /* 0x32382: ldr.w r9, [pc, #0x2fc] */
    s5 = *(float *)(r0 + (8)); /* 0x32386: vldr s5, [r0, #8] */
    s6 = *(float *)(r9 + (0)); /* 0x3238a: vldr s6, [r9] */
    s4 = *(float *)(r9 + (4)); /* 0x3238e: vldr s4, [r9, #4] */
    r9 = r0 - (0xc); /* 0x32392: sub.w r9, r0, #0xc */
    s3 = *(float *)(r9 + (4)); /* 0x32396: vldr s3, [r9, #4] */
    s1 = s1 + (s3 * s7); /* 0x3239a: vmla.f32 s1, s3, s7 */
    s1 = s1 + (s2 * s8); /* 0x3239e: vmla.f32 s1, s2, s8 */
    s2 = *(float *)(r0 + (4)); /* 0x323a2: vldr s2, [r0, #4] */
    s1 = s1 - (s2 * s6); /* 0x323a6: vmls.f32 s1, s2, s6 */
    s1 = s1 - (s5 * s4); /* 0x323aa: vmls.f32 s1, s5, s4 */
    *(float *)(r0 + (0)) = s1; /* 0x323ae: vstr s1, [r0] */
    *(float *)(r9 + (8)) = s3; /* 0x323b2: vstr s3, [r9, #8] */
    *(float *)(r9 + (4)) = s0; /* 0x323b6: vstr s0, [r9, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x323ba: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x323be: vstr s1, [r0, #4] */
    *(float *)(r2 + (0)) = s1; /* 0x323c2: vstr s1, [r2] */
    r0 = (uintptr_t)((uint8_t *)state + 120); /* 0x323c6: ldr r0, [pc, #0x2bc] */
    s0 = *(float *)(r10 + (0)); /* 0x323c8: vldr s0, [r10] */
    s9 = *(float *)(r10 + (4)); /* 0x323cc: vldr s9, [r10, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x323d0: vldr s3, [r2, #4] */
    s7 = *(float *)(r10 + (8)); /* 0x323d4: vldr s7, [r10, #8] */
    s6 = *(float *)(r2 + (8)); /* 0x323d8: vldr s6, [r2, #8] */
    s8 = *(float *)(r0 + (0)); /* 0x323dc: vldr s8, [r0] */
    s2 = *(float *)(r3 + (4)); /* 0x323e0: vldr s2, [r3, #4] */
    s5 = *(float *)(r0 + (4)); /* 0x323e4: vldr s5, [r0, #4] */
    s0 = (s1 * s0); /* 0x323e8: vmul.f32 s0, s1, s0 */
    s4 = *(float *)(r3 + (8)); /* 0x323ec: vldr s4, [r3, #8] */
    flags_add(r0, 0x20, &n, &z, &c, &v); r0 = r0 + (0x20); /* 0x323f0: adds r0, #0x20 */
    s25 = 1.000000e+00f; /* 0x323f2: vmov.f32 s25, #1.000000e+00 */
    s0 = s0 + (s3 * s9); /* 0x323f6: vmla.f32 s0, s3, s9 */
    s0 = s0 + (s6 * s7); /* 0x323fa: vmla.f32 s0, s6, s7 */
    s0 = s0 - (s2 * s8); /* 0x323fe: vmls.f32 s0, s2, s8 */
    s0 = s0 - (s4 * s5); /* 0x32402: vmls.f32 s0, s4, s5 */
    *(float *)(r3 + (0)) = s0; /* 0x32406: vstr s0, [r3] */
    *(float *)(r2 + (8)) = s3; /* 0x3240a: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x3240e: vstr s1, [r2, #4] */
    *(float *)(r3 + (8)) = s2; /* 0x32412: vstr s2, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x32416: vstr s0, [r3, #4] */
    s1 = *(float *)(r4 + (28)); /* 0x3241a: vldr s1, [r4, #28] */
    s2 = (s0 * s1); /* 0x3241e: vmul.f32 s2, s0, s1 */
    s3 = __builtin_fabsf(s2); /* 0x32422: vabs.f32 s3, s2 */
    *(float *)(r1 + (0)) = s3; /* 0x32426: vstr s3, [r1] */
    s1 = *(float *)(r11 + (0)); /* 0x3242a: vldr s1, [r11] */
    s6 = *(float *)(r11 + (4)); /* 0x3242e: vldr s6, [r11, #4] */
    s4 = *(float *)(r1 + (4)); /* 0x32432: vldr s4, [r1, #4] */
    s1 = (s3 * s1); /* 0x32436: vmul.f32 s1, s3, s1 */
    s10 = *(float *)(r11 + (8)); /* 0x3243a: vldr s10, [r11, #8] */
    s9 = *(float *)(r1 + (8)); /* 0x3243e: vldr s9, [r1, #8] */
    s5 = *(float *)(r0 + (0)); /* 0x32442: vldr s5, [r0] */
    s1 = s1 + (s4 * s6); /* 0x32446: vmla.f32 s1, s4, s6 */
    s0 = *(float *)(r12 + (4)); /* 0x3244a: vldr s0, [r12, #4] */
    s8 = *(float *)(r0 + (4)); /* 0x3244e: vldr s8, [r0, #4] */
    s7 = *(float *)(r12 + (8)); /* 0x32452: vldr s7, [r12, #8] */
    s1 = s1 + (s9 * s10); /* 0x32456: vmla.f32 s1, s9, s10 */
    s1 = s1 - (s0 * s5); /* 0x3245a: vmls.f32 s1, s0, s5 */
    s1 = s1 - (s7 * s8); /* 0x3245e: vmls.f32 s1, s7, s8 */
    *(float *)(r12 + (0)) = s1; /* 0x32462: vstr s1, [r12] */
    *(float *)(r1 + (8)) = s4; /* 0x32466: vstr s4, [r1, #8] */
    *(float *)(r1 + (4)) = s3; /* 0x3246a: vstr s3, [r1, #4] */
    *(float *)(r12 + (8)) = s0; /* 0x3246e: vstr s0, [r12, #8] */
    *(float *)(r12 + (4)) = s1; /* 0x32472: vstr s1, [r12, #4] */
    *(float *)(r4 + (0)) = s2; /* 0x32476: vstr s2, [r4] */
    r1 = 0x3dcccccdu; /* 0x3247a: ldr r1, [pc, #0x20c] */
    s0 = *(float *)(r4 + (4)); /* 0x3247c: vldr s0, [r4, #4] */
    s3 = 3.000000e+00f; /* 0x32480: vmov.f32 s3, #3.000000e+00 */
    s4 = 2.000000e+00f; /* 0x32484: vmov.f32 s4, #2.000000e+00 */
    s30 = 0x1.99999a0000000p-5f; /* 0x32488: vldr s30, [pc, #512] */
    s26 = (s1 + s25); /* 0x3248c: vadd.f32 s26, s1, s25 */
    s1 = s25; /* 0x32490: vmov.f32 s1, s25 */
    s2 = (s2 - s0); /* 0x32494: vsub.f32 s2, s2, s0 */
    s29 = s0; /* 0x32498: vmov.f32 s29, s0 */
    s1 = s1 + (s26 * s3); /* 0x3249c: vmla.f32 s1, s26, s3 */
    s16 = s0; /* 0x324a0: vmov.f32 s16, s0 */
    s31 = (s25 / s1); /* 0x324a4: vdiv.f32 s31, s25, s1 */
    s1 = (s2 / s3); /* 0x324a8: vdiv.f32 s1, s2, s3 */
    r0 = to_bits(s31); /* 0x324ac: vmov r0, s31 */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x324b0: cmp r0, r1 */
    s29 = s29 + (s1 * s4); /* 0x324b2: vmla.f32 s29, s1, s4 */
    s16 = s16 + (s1 * s3); /* 0x324b6: vmla.f32 s16, s1, s3 */
    s28 = (s0 + s1); /* 0x324ba: vadd.f32 s28, s0, s1 */
    ; /* 0x324be: it lt */
    if (n != v) { s31 = 0x1.99999a0000000p-4f; } /* 0x324c0: vldrlt s31, [pc, #460] */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x324c4: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x324c8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L324e0; } /* 0x324cc: ble 0x324e0 */
    s0 = -(s26 * s0); /* 0x324ce: vnmul.f32 s0, s26, s0 */
    s0 = stock_drive_exp(s0); /* 0x324d2: bl 0x307a0 */
    s0 = (s25 - s0); /* 0x324d6: vsub.f32 s0, s25, s0 */
    s0 = (s0 * s30); /* 0x324da: vmul.f32 s0, s0, s30 */
    goto L324f0; /* 0x324de: b 0x324f0 */
L324e0: s0 = (s0 * s26); /* 0x324e0: vmul.f32 s0, s0, s26 */
    s0 = stock_drive_exp(s0); /* 0x324e4: bl 0x307a0 */
    s0 = (s25 - s0); /* 0x324e8: vsub.f32 s0, s25, s0 */
    s0 = -(s30 * s0); /* 0x324ec: vnmul.f32 s0, s30, s0 */
L324f0: fn = (s28 < 0.0f); fz = (s28 == 0.0f); fv = (s28 != s28 || 0.0f != 0.0f); fc = !fn; /* 0x324f0: vcmpe.f32 s28, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x324f4: vmrs APSR_nzcv, fpscr */
    s27 = (s0 * s31); /* 0x324f8: vmul.f32 s27, s0, s31 */
    if (z || n != v) { goto L32510; } /* 0x324fc: ble 0x32510 */
    s0 = -(s26 * s28); /* 0x324fe: vnmul.f32 s0, s26, s28 */
    s0 = stock_drive_exp(s0); /* 0x32502: bl 0x307a0 */
    s0 = (s25 - s0); /* 0x32506: vsub.f32 s0, s25, s0 */
    s0 = (s0 * s30); /* 0x3250a: vmul.f32 s0, s0, s30 */
    goto L32520; /* 0x3250e: b 0x32520 */
L32510: s0 = (s28 * s26); /* 0x32510: vmul.f32 s0, s28, s26 */
    s0 = stock_drive_exp(s0); /* 0x32514: bl 0x307a0 */
    s0 = (s25 - s0); /* 0x32518: vsub.f32 s0, s25, s0 */
    s0 = -(s30 * s0); /* 0x3251c: vnmul.f32 s0, s30, s0 */
L32520: fn = (s29 < 0.0f); fz = (s29 == 0.0f); fv = (s29 != s29 || 0.0f != 0.0f); fc = !fn; /* 0x32520: vcmpe.f32 s29, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32524: vmrs APSR_nzcv, fpscr */
    s28 = (s0 * s31); /* 0x32528: vmul.f32 s28, s0, s31 */
    if (z || n != v) { goto L32540; } /* 0x3252c: ble 0x32540 */
    s0 = -(s26 * s29); /* 0x3252e: vnmul.f32 s0, s26, s29 */
    s0 = stock_drive_exp(s0); /* 0x32532: bl 0x307a0 */
    s0 = (s25 - s0); /* 0x32536: vsub.f32 s0, s25, s0 */
    s0 = (s0 * s30); /* 0x3253a: vmul.f32 s0, s0, s30 */
    goto L32550; /* 0x3253e: b 0x32550 */
L32540: s0 = (s29 * s26); /* 0x32540: vmul.f32 s0, s29, s26 */
    s0 = stock_drive_exp(s0); /* 0x32544: bl 0x307a0 */
    s0 = (s25 - s0); /* 0x32548: vsub.f32 s0, s25, s0 */
    s0 = -(s30 * s0); /* 0x3254c: vnmul.f32 s0, s30, s0 */
L32550: fn = (s16 < 0.0f); fz = (s16 == 0.0f); fv = (s16 != s16 || 0.0f != 0.0f); fc = !fn; /* 0x32550: vcmpe.f32 s16, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x32554: vmrs APSR_nzcv, fpscr */
    s29 = (s0 * s31); /* 0x32558: vmul.f32 s29, s0, s31 */
    if (z || n != v) { goto L32570; } /* 0x3255c: ble 0x32570 */
    s0 = -(s26 * s16); /* 0x3255e: vnmul.f32 s0, s26, s16 */
    s0 = stock_drive_exp(s0); /* 0x32562: bl 0x307a0 */
    s0 = (s25 - s0); /* 0x32566: vsub.f32 s0, s25, s0 */
    s0 = (s0 * s30); /* 0x3256a: vmul.f32 s0, s0, s30 */
    goto L32580; /* 0x3256e: b 0x32580 */
L32570: s0 = (s16 * s26); /* 0x32570: vmul.f32 s0, s16, s26 */
    s0 = stock_drive_exp(s0); /* 0x32574: bl 0x307a0 */
    s0 = (s25 - s0); /* 0x32578: vsub.f32 s0, s25, s0 */
    s0 = -(s30 * s0); /* 0x3257c: vnmul.f32 s0, s30, s0 */
L32580: r1 = (uintptr_t)((uint8_t *)state + 596); /* 0x32580: ldr r1, [pc, #0x110] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x32582: movs r2, #0x90 */
    s16 = s17; /* 0x32584: vmov.f32 s16, s17 */
    r9 = r1; /* 0x32588: mov r9, r1 */
    s25 = (s0 * s31); /* 0x3258a: vmul.f32 s25, s0, s31 */
    r0 = r9 + (0x10); /* 0x3258e: add.w r0, r9, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x32592: bl 0x300b2 */
    *(float *)(r9 + (12)) = s27; /* 0x32596: vstr s27, [r9, #12] */
    *(float *)(r9 + (8)) = s28; /* 0x3259a: vstr s28, [r9, #8] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 2052); /* 0x3259e: ldr r3, [pc, #0xf8] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x325a0: movs r0, #0x27 */
    *(float *)(r9 + (4)) = s29; /* 0x325a2: vstr s29, [r9, #4] */
    *(float *)(r9 + (0)) = s25; /* 0x325a6: vstr s25, [r9] */
    ; /* 0x325aa: nop  */
L325ac: r2 = r3 + (((uint32_t)r0 << 2)); /* 0x325ac: add.w r2, r3, r0, lsl #2 */
    r1 = r9 + (((uint32_t)r0 << 2)); /* 0x325b0: add.w r1, r9, r0, lsl #2 */
    s2 = *(float *)(r2 + (0)); /* 0x325b4: vldr s2, [r2] */
    s3 = *(float *)(r1 + (0)); /* 0x325b8: vldr s3, [r1] */
    s0 = *(float *)(r2 + (-4)); /* 0x325bc: vldr s0, [r2, #-4] */
    s1 = *(float *)(r1 + (-4)); /* 0x325c0: vldr s1, [r1, #-4] */
    s16 = s16 + (s2 * s3); /* 0x325c4: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x325c8: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x325ca: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x325ce: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L325ac; } /* 0x325d2: bgt 0x325ac */
    r11 = (uintptr_t)((uint8_t *)state + 128); /* 0x325d4: ldr.w r11, [pc, #0xc8] */
    s0 = *(float *)(r4 + (0)); /* 0x325d8: vldr s0, [r4] */
    r0 = (uintptr_t)((uint8_t *)state + 428); /* 0x325dc: ldr r0, [pc, #0xbc] */
    r4 = r11 - (0x80); /* 0x325de: sub.w r4, r11, #0x80 */
    *(float *)(r4 + (4)) = s0; /* 0x325e2: vstr s0, [r4, #4] */
    r2 = r0 - (0x18); /* 0x325e6: sub.w r2, r0, #0x18 */
    *(float *)(r0 + (0)) = s16; /* 0x325ea: vstr s16, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x325ee: vldr s0, [r2] */
    s8 = *(float *)(r2 + (4)); /* 0x325f2: vldr s8, [r2, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x325f6: vldr s3, [r0, #4] */
    s1 = (s16 * s0); /* 0x325fa: vmul.f32 s1, s16, s0 */
    s9 = *(float *)(r2 + (8)); /* 0x325fe: vldr s9, [r2, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x32602: vldr s7, [r0, #8] */
    r9 = r0 + (0xc); /* 0x32606: add.w r9, r0, #0xc */
    s1 = s1 + (s3 * s8); /* 0x3260a: vmla.f32 s1, s3, s8 */
    lr = r0 - (0xc); /* 0x3260e: sub.w lr, r0, #0xc */
    s2 = *(float *)(r9 + (4)); /* 0x32612: vldr s2, [r9, #4] */
    s0 = *(float *)(lr + (4)); /* 0x32616: vldr s0, [lr, #4] */
    s5 = *(float *)(r9 + (8)); /* 0x3261a: vldr s5, [r9, #8] */
    s6 = *(float *)(lr + (8)); /* 0x3261e: vldr s6, [lr, #8] */
    s1 = s1 + (s7 * s9); /* 0x32622: vmla.f32 s1, s7, s9 */
    s4 = *(float *)(lr + (0)); /* 0x32626: vldr s4, [lr] */
    r3 = r0 + (0x24); /* 0x3262a: add.w r3, r0, #0x24 */
    r10 = r0 + (0x18); /* 0x3262e: add.w r10, r0, #0x18 */
    r12 = r0 + (0x30); /* 0x32632: add.w r12, r0, #0x30 */
    r1 = r0 + (0x48); /* 0x32636: add.w r1, r0, #0x48 */
    s1 = s1 - (s2 * s0); /* 0x3263a: vmls.f32 s1, s2, s0 */
    r4 = r0 + (0x3c); /* 0x3263e: add.w r4, r0, #0x3c */
    r2 = r0 + (0x54); /* 0x32642: add.w r2, r0, #0x54 */
    lr = r11 + (0x8); /* 0x32646: add.w lr, r11, #0x8 */
    s1 = s1 - (s5 * s6); /* 0x3264a: vmls.f32 s1, s5, s6 */
    s0 = (s1 / s4); /* 0x3264e: vdiv.f32 s0, s1, s4 */
    *(float *)(r9 + (0)) = s0; /* 0x32652: vstr s0, [r9] */
    *(float *)(r0 + (8)) = s3; /* 0x32656: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s16; /* 0x3265a: vstr s16, [r0, #4] */
    *(float *)(r9 + (8)) = s2; /* 0x3265e: vstr s2, [r9, #8] */
    *(float *)(r9 + (4)) = s0; /* 0x32662: vstr s0, [r9, #4] */
    *(float *)(r3 + (0)) = s0; /* 0x32666: vstr s0, [r3] */
    r9 = r0 + (0x6c); /* 0x3266a: add.w r9, r0, #0x6c */
    goto L326a4; /* 0x3266e: b 0x326a4 */
L326a4: s1 = *(float *)(r10 + (0)); /* 0x326a4: vldr s1, [r10] */
    s6 = *(float *)(r10 + (4)); /* 0x326a8: vldr s6, [r10, #4] */
    s2 = *(float *)(r3 + (4)); /* 0x326ac: vldr s2, [r3, #4] */
    s1 = (s0 * s1); /* 0x326b0: vmul.f32 s1, s0, s1 */
    s9 = *(float *)(r10 + (8)); /* 0x326b4: vldr s9, [r10, #8] */
    s8 = *(float *)(r3 + (8)); /* 0x326b8: vldr s8, [r3, #8] */
    s7 = *(float *)(r11 + (0)); /* 0x326bc: vldr s7, [r11] */
    s1 = s1 + (s2 * s6); /* 0x326c0: vmla.f32 s1, s2, s6 */
    s3 = *(float *)(r12 + (4)); /* 0x326c4: vldr s3, [r12, #4] */
    s5 = *(float *)(r11 + (4)); /* 0x326c8: vldr s5, [r11, #4] */
    s4 = *(float *)(r12 + (8)); /* 0x326cc: vldr s4, [r12, #8] */
    r10 = r0 + (0x60); /* 0x326d0: add.w r10, r0, #0x60 */
    flags_add(r0, 0x78, &n, &z, &c, &v); r0 = r0 + (0x78); /* 0x326d4: adds r0, #0x78 */
    s1 = s1 + (s8 * s9); /* 0x326d6: vmla.f32 s1, s8, s9 */
    s1 = s1 - (s3 * s7); /* 0x326da: vmls.f32 s1, s3, s7 */
    s1 = s1 - (s4 * s5); /* 0x326de: vmls.f32 s1, s4, s5 */
    s5 = 0x1.9000000000000p+7f; /* 0x326e2: vldr s5, [pc, #216] */
    *(float *)(r12 + (0)) = s1; /* 0x326e6: vstr s1, [r12] */
    *(float *)(r3 + (8)) = s2; /* 0x326ea: vstr s2, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x326ee: vstr s0, [r3, #4] */
    *(float *)(r12 + (8)) = s3; /* 0x326f2: vstr s3, [r12, #8] */
    *(float *)(r12 + (4)) = s1; /* 0x326f6: vstr s1, [r12, #4] */
    *(float *)(r1 + (0)) = s1; /* 0x326fa: vstr s1, [r1] */
    s0 = *(float *)(r4 + (0)); /* 0x326fe: vldr s0, [r4] */
    s10 = *(float *)(r4 + (4)); /* 0x32702: vldr s10, [r4, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x32706: vldr s2, [r1, #4] */
    s0 = (s1 * s0); /* 0x3270a: vmul.f32 s0, s1, s0 */
    s9 = *(float *)(r4 + (8)); /* 0x3270e: vldr s9, [r4, #8] */
    s8 = *(float *)(r1 + (8)); /* 0x32712: vldr s8, [r1, #8] */
    s4 = *(float *)(lr + (0)); /* 0x32716: vldr s4, [lr] */
    s0 = s0 + (s2 * s10); /* 0x3271a: vmla.f32 s0, s2, s10 */
    s3 = *(float *)(r2 + (4)); /* 0x3271e: vldr s3, [r2, #4] */
    s7 = *(float *)(lr + (4)); /* 0x32722: vldr s7, [lr, #4] */
    s6 = *(float *)(r2 + (8)); /* 0x32726: vldr s6, [r2, #8] */
    r3 = r11 + (0x10); /* 0x3272a: add.w r3, r11, #0x10 */
    s0 = s0 + (s8 * s9); /* 0x3272e: vmla.f32 s0, s8, s9 */
    s0 = s0 - (s3 * s4); /* 0x32732: vmls.f32 s0, s3, s4 */
    s0 = s0 - (s6 * s7); /* 0x32736: vmls.f32 s0, s6, s7 */
    *(float *)(r2 + (0)) = s0; /* 0x3273a: vstr s0, [r2] */
    *(float *)(r1 + (8)) = s2; /* 0x3273e: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x32742: vstr s1, [r1, #4] */
    *(float *)(r2 + (8)) = s3; /* 0x32746: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x3274a: vstr s0, [r2, #4] */
    *(float *)(r9 + (0)) = s0; /* 0x3274e: vstr s0, [r9] */
    s1 = *(float *)(r10 + (0)); /* 0x32752: vldr s1, [r10] */
    s10 = *(float *)(r10 + (4)); /* 0x32756: vldr s10, [r10, #4] */
    s3 = *(float *)(r9 + (4)); /* 0x3275a: vldr s3, [r9, #4] */
    s1 = (s0 * s1); /* 0x3275e: vmul.f32 s1, s0, s1 */
    s9 = *(float *)(r10 + (8)); /* 0x32762: vldr s9, [r10, #8] */
    s8 = *(float *)(r9 + (8)); /* 0x32766: vldr s8, [r9, #8] */
    s7 = *(float *)(r3 + (0)); /* 0x3276a: vldr s7, [r3] */
    s1 = s1 + (s3 * s10); /* 0x3276e: vmla.f32 s1, s3, s10 */
    s4 = *(float *)(r0 + (4)); /* 0x32772: vldr s4, [r0, #4] */
    s6 = *(float *)(r3 + (4)); /* 0x32776: vldr s6, [r3, #4] */
    s2 = *(float *)(r0 + (8)); /* 0x3277a: vldr s2, [r0, #8] */
    s1 = s1 + (s8 * s9); /* 0x3277e: vmla.f32 s1, s8, s9 */
    s1 = s1 - (s4 * s7); /* 0x32782: vmls.f32 s1, s4, s7 */
    s1 = s1 - (s2 * s6); /* 0x32786: vmls.f32 s1, s2, s6 */
    *(float *)(r0 + (0)) = s1; /* 0x3278a: vstr s1, [r0] */
    *(float *)(r9 + (8)) = s3; /* 0x3278e: vstr s3, [r9, #8] */
    s2 = (s1 * s5); /* 0x32792: vmul.f32 s2, s1, s5 */
    *(float *)(r9 + (4)) = s0; /* 0x32796: vstr s0, [r9, #4] */
    *(float *)(r0 + (8)) = s4; /* 0x3279a: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x3279e: vstr s1, [r0, #4] */
    *(float *)(r6 + (0)) = s2; /* 0x327a2: vstr s2, [r6] */
    *(float *)(r6 + (4)) = s2; /* 0x327a6: vstr s2, [r6, #4] */
L327aa: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x327aa: adds r5, r5, #0x2 */
    flags_sub(r5, r7, &n, &z, &c, &v); /* 0x327ac: cmp r5, r7 */
    if (n != v) { goto L31db8; } /* 0x327ae: blt.w 0x31db8 */
    ; /* 0x327b2: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x327b8: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
