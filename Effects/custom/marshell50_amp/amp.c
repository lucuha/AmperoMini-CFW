/* C transcription of Marshell50. Stock AMP SHA-256: 89a6a5f8413a62b3403f58219b1f3d88e95fa7b054643a3b49267fd2c1b3fd22 */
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
    ; /* 0x31ee8: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    s1 = 0x1.3333340000000p-4f; /* 0x31eec: vldr s1, [pc, #436] */
    s5 = 0x1.5ca20c0000000p-6f; /* 0x31ef0: vldr s5, [pc, #436] */
    s7 = 0x1.2a33100000000p-6f; /* 0x31ef4: vldr s7, [pc, #436] */
    s2 = 0x1.fc18c60000000p-5f; /* 0x31ef8: vldr s2, [pc, #436] */
    s17 = 0x1.84dbc80000000p-6f; /* 0x31efc: vldr s17, [pc, #436] */
    s19 = 0x1.10899a0000000p-4f; /* 0x31f00: vldr s19, [pc, #436] */
    s22 = 0x1.3ae6e60000000p-6f; /* 0x31f04: vldr s22, [pc, #436] */
    s18 = 0x1.aa9e7a0000000p-6f; /* 0x31f08: vldr s18, [pc, #436] */
    s20 = 0x1.37638c0000000p-4f; /* 0x31f0c: vldr s20, [pc, #436] */
    s21 = 0x1.2ef1fc0000000p-4f; /* 0x31f10: vldr s21, [pc, #436] */
    s23 = 0x1.88d8360000000p-6f; /* 0x31f14: vldr s23, [pc, #436] */
    s11 = 0x1.dd4e460000000p-1f; /* 0x31f18: vldr s11, [pc, #436] */
    s13 = 0x1.52dda40000000p+1f; /* 0x31f1c: vldr s13, [pc, #436] */
    s15 = 0x1.3fc0980000000p+1f; /* 0x31f20: vldr s15, [pc, #436] */
    s16 = 0x1.90da100000000p-1f; /* 0x31f24: vldr s16, [pc, #436] */
    s14 = 3.000000e+00f; /* 0x31f28: vmov.f32 s14, #3.000000e+00 */
    s24 = 0x1.1e263e0000000p+0f; /* 0x31f2c: vldr s24, [pc, #432] */
    s3 = 0x1.6458b00000000p-7f; /* 0x31f30: vldr s3, [pc, #432] */
    s27 = 0x1.70ece20000000p+1f; /* 0x31f34: vldr s27, [pc, #432] */
    s4 = 0x1.b965bc0000000p-9f; /* 0x31f38: vldr s4, [pc, #432] */
    s25 = 0x1.e21e540000000p-9f; /* 0x31f3c: vldr s25, [pc, #432] */
    s26 = 0x1.8eae420000000p+1f; /* 0x31f40: vldr s26, [pc, #432] */
    s28 = 0x1.5a2a840000000p-7f; /* 0x31f44: vldr s28, [pc, #432] */
    s29 = 0x1.c546ee0000000p-1f; /* 0x31f48: vldr s29, [pc, #432] */
    s12 = 0x1.99999a0000000p-6f; /* 0x31f4c: vldr s12, [pc, #432] */
    s6 = 0x1.7dd83e0000000p-6f; /* 0x31f50: vldr s6, [pc, #432] */
    s8 = 0x1.0f17b80000000p-4f; /* 0x31f54: vldr s8, [pc, #432] */
    s9 = 0x1.ff9a900000000p-5f; /* 0x31f58: vldr s9, [pc, #432] */
    s30 = 0x1.40ae700000000p-6f; /* 0x31f5c: vldr s30, [pc, #432] */
    s31 = 0x1.16e8080000000p-11f; /* 0x31f60: vldr s31, [pc, #432] */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x31f64: ldr r0, [pc, #0x1b0] */
    s0 = *(float *)(r0 + (40)); /* 0x31f66: vldr s0, [r0, #40] */
    s10 = (s0 * s1); /* 0x31f6a: vmul.f32 s10, s0, s1 */
    s1 = *(float *)(r0 + (32)); /* 0x31f6e: vldr s1, [r0, #32] */
    s3 = (s0 * s3); /* 0x31f72: vmul.f32 s3, s0, s3 */
    s2 = (s0 * s2); /* 0x31f76: vmul.f32 s2, s0, s2 */
    s24 = (s1 * s24); /* 0x31f7a: vmul.f32 s24, s1, s24 */
    s27 = (s1 * s27); /* 0x31f7e: vmul.f32 s27, s1, s27 */
    s3 = s3 - (s1 * s26); /* 0x31f82: vmls.f32 s3, s1, s26 */
    s2 = s2 - (s1 * s5); /* 0x31f86: vmls.f32 s2, s1, s5 */
    s24 = s24 - (s0 * s25); /* 0x31f8a: vmls.f32 s24, s0, s25 */
    s25 = *(float *)(r0 + (48)); /* 0x31f8e: vldr s25, [r0, #48] */
    s27 = s27 - (s0 * s28); /* 0x31f92: vmls.f32 s27, s0, s28 */
    s4 = (s0 * s4); /* 0x31f96: vmul.f32 s4, s0, s4 */
    s26 = (s10 * s25); /* 0x31f9a: vmul.f32 s26, s10, s25 */
    s11 = (s1 * s11); /* 0x31f9e: vmul.f32 s11, s1, s11 */
    s2 = s2 + (s25 * s21); /* 0x31fa2: vmla.f32 s2, s25, s21 */
    s4 = s4 - (s1 * s29); /* 0x31fa6: vmls.f32 s4, s1, s29 */
    s26 = s26 - (s0 * s19); /* 0x31faa: vmls.f32 s26, s0, s19 */
    s19 = (s1 * s7); /* 0x31fae: vmul.f32 s19, s1, s7 */
    s24 = s24 + (s11 * s0); /* 0x31fb2: vmla.f32 s24, s11, s0 */
    s14 = (s1 * s14); /* 0x31fb6: vmul.f32 s14, s1, s14 */
    s12 = (s0 * s12); /* 0x31fba: vmul.f32 s12, s0, s12 */
    s19 = s19 - (s0 * s22); /* 0x31fbe: vmls.f32 s19, s0, s22 */
    s26 = s26 - (s25 * s20); /* 0x31fc2: vmls.f32 s26, s25, s20 */
    s20 = (s1 * s5); /* 0x31fc6: vmul.f32 s20, s1, s5 */
    s5 = (s1 * s13); /* 0x31fca: vmul.f32 s5, s1, s13 */
    s13 = (s1 * s15); /* 0x31fce: vmul.f32 s13, s1, s15 */
    s15 = (s1 * s16); /* 0x31fd2: vmul.f32 s15, s1, s16 */
    s20 = s20 + (s0 * s17); /* 0x31fd6: vmla.f32 s20, s0, s17 */
    s26 = s26 - (s5 * s0); /* 0x31fda: vmls.f32 s26, s5, s0 */
    s3 = s3 - (s5 * s0); /* 0x31fde: vmls.f32 s3, s5, s0 */
    s19 = s19 - (s25 * s23); /* 0x31fe2: vmls.f32 s19, s25, s23 */
    s27 = s27 + (s13 * s0); /* 0x31fe6: vmla.f32 s27, s13, s0 */
    s5 = (s0 * s0); /* 0x31fea: vmul.f32 s5, s0, s0 */
    s20 = s20 + (s25 * s18); /* 0x31fee: vmla.f32 s20, s25, s18 */
    s4 = s4 - (s15 * s0); /* 0x31ff2: vmls.f32 s4, s15, s0 */
    s2 = s2 + (s13 * s0); /* 0x31ff6: vmla.f32 s2, s13, s0 */
    s19 = s19 - (s15 * s0); /* 0x31ffa: vmls.f32 s19, s15, s0 */
    s26 = s26 - (s14 * s25); /* 0x31ffe: vmls.f32 s26, s14, s25 */
    s24 = s24 - (s5 * s6); /* 0x32002: vmls.f32 s24, s5, s6 */
    s20 = s20 + (s11 * s0); /* 0x32006: vmla.f32 s20, s11, s0 */
    s3 = s3 + (s5 * s8); /* 0x3200a: vmla.f32 s3, s5, s8 */
    s27 = s27 - (s5 * s9); /* 0x3200e: vmls.f32 s27, s5, s9 */
    s2 = s2 + (s14 * s25); /* 0x32012: vmla.f32 s2, s14, s25 */
    s19 = s19 - (s1 * s25); /* 0x32016: vmls.f32 s19, s1, s25 */
    s26 = s26 - (s1 * s7); /* 0x3201a: vmls.f32 s26, s1, s7 */
    s20 = s20 + (s1 * s25); /* 0x3201e: vmla.f32 s20, s1, s25 */
    s0 = 0x1.dd1e820000000p-12f; /* 0x32022: vldr s0, [pc, #248] */
    r0 = (uintptr_t)((uint8_t *)state + 292); /* 0x32026: ldr r0, [pc, #0x108] */
    s2 = s2 - (s10 * s25); /* 0x32028: vmls.f32 s2, s10, s25 */
    s19 = s19 + (s12 * s25); /* 0x3202c: vmla.f32 s19, s12, s25 */
    s26 = s26 + (s5 * s8); /* 0x32030: vmla.f32 s26, s5, s8 */
    s20 = s20 - (s12 * s25); /* 0x32034: vmls.f32 s20, s12, s25 */
    s4 = s4 + (s5 * s30); /* 0x32038: vmla.f32 s4, s5, s30 */
    s13 = 0x1.dc801e0000000p-6f; /* 0x3203c: vldr s13, [pc, #224] */
    s2 = s2 - (s5 * s9); /* 0x32040: vmls.f32 s2, s5, s9 */
    s19 = s19 + (s5 * s30); /* 0x32044: vmla.f32 s19, s5, s30 */
    r1 = r0 - (0x10); /* 0x32048: sub.w r1, r0, #0x10 */
    s20 = s20 - (s5 * s6); /* 0x3204c: vmls.f32 s20, s5, s6 */
    s5 = (s26 - s0); /* 0x32050: vsub.f32 s5, s26, s0 */
    s15 = 0x1.42b76e0000000p-4f; /* 0x32054: vldr s15, [pc, #204] */
    s2 = (s2 - s31); /* 0x32058: vsub.f32 s2, s2, s31 */
    s16 = 0x1.227cd40000000p-4f; /* 0x3205c: vldr s16, [pc, #200] */
    s0 = (s19 + s0); /* 0x32060: vadd.f32 s0, s19, s0 */
    s6 = (s20 + s31); /* 0x32064: vadd.f32 s6, s20, s31 */
    s11 = 0x1.5b7ba60000000p-6f; /* 0x32068: vldr s11, [pc, #192] */
    s1 = (s24 + s13); /* 0x3206c: vadd.f32 s1, s24, s13 */
    *(float *)(r1 + (0)) = s6; /* 0x32070: vstr s6, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x32074: vstr s5, [r1, #4] */
    s3 = (s3 - s15); /* 0x32078: vsub.f32 s3, s3, s15 */
    *(float *)(r1 + (8)) = s2; /* 0x3207c: vstr s2, [r1, #8] */
    s7 = (s27 + s16); /* 0x32080: vadd.f32 s7, s27, s16 */
    *(float *)(r1 + (12)) = s0; /* 0x32084: vstr s0, [r1, #12] */
    s4 = (s4 - s11); /* 0x32088: vsub.f32 s4, s4, s11 */
    *(float *)(r0 + (0)) = s1; /* 0x3208c: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x32090: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x32094: vstr s7, [r0, #8] */
    *(float *)(r0 + (12)) = s4; /* 0x32098: vstr s4, [r0, #12] */
    ; /* 0x3209c: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x320a0: bx lr */
}

static void update_presence(void)
{
    uintptr_t r0 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0;
    ; /* 0x32134: push {r4, r5, r6, lr} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x32136: ldr r0, [pc, #0x98] */
    s1 = 0x1.928f5c0000000p+2f; /* 0x32138: vldr s1, [pc, #152] */
    s2 = 0x1.4000000000000p+5f; /* 0x3213c: vldr s2, [pc, #152] */
    ; /* 0x32140: vpush {d8, d9, d10} */
    s0 = *(float *)(r0 + (56)); /* 0x32144: vldr s0, [r0, #56] */
    s0 = (s0 * s1); /* 0x32148: vmul.f32 s0, s0, s1 */
    s1 = (s0 / s2); /* 0x3214c: vdiv.f32 s1, s0, s2 */
    s0 = 1.000000e+01f; /* 0x32150: vmov.f32 s0, #1.000000e+01 */
    s0 = presence_power(s1); /* 0x32154: bl 0x30600 */
    s19 = 0x1.da28e00000000p+0f; /* 0x32158: vldr s19, [pc, #128] */
    s17 = s0; /* 0x3215c: vmov.f32 s17, s0 */
    s0 = s19; /* 0x32160: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, false); /* 0x32164: bl 0x30c64 */
    s1 = 0x1.4dd2f20000000p-1f; /* 0x32168: vldr s1, [pc, #116] */
    s16 = 1.000000e+00f; /* 0x3216c: vmov.f32 s16, #1.000000e+00 */
    r4 = (uintptr_t)((uint8_t *)state + 340); /* 0x32170: ldr r4, [pc, #0x70] */
    s18 = (s0 / s1); /* 0x32172: vdiv.f32 s18, s0, s1 */
    s0 = s16; /* 0x32176: vmov.f32 s0, s16 */
    s0 = s0 + (s18 * s17); /* 0x3217a: vmla.f32 s0, s18, s17 */
    *(float *)(r4 + (0)) = s0; /* 0x3217e: vstr s0, [r4] */
    s0 = s19; /* 0x32182: vmov.f32 s0, s19 */
    s0 = stock_lfo(s0, true); /* 0x32186: bl 0x302c8 */
    s21 = (s18 / s17); /* 0x3218a: vdiv.f32 s21, s18, s17 */
    s20 = -2.000000e+00f; /* 0x3218e: vmov.f32 s20, #-2.000000e+00 */
    s1 = s16; /* 0x32192: vmov.f32 s1, s16 */
    s0 = (s0 * s20); /* 0x32196: vmul.f32 s0, s0, s20 */
    s1 = s1 - (s18 * s17); /* 0x3219a: vmls.f32 s1, s18, s17 */
    r5 = r4 + (0xc); /* 0x3219e: add.w r5, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x321a2: vstr s0, [r4, #4] */
    s0 = s19; /* 0x321a6: vmov.f32 s0, s19 */
    *(float *)(r4 + (8)) = s1; /* 0x321aa: vstr s1, [r4, #8] */
    s2 = (s21 + s16); /* 0x321ae: vadd.f32 s2, s21, s16 */
    *(float *)(r5 + (0)) = s2; /* 0x321b2: vstr s2, [r5] */
    s0 = stock_lfo(s0, true); /* 0x321b6: bl 0x302c8 */
    s0 = (s0 * s20); /* 0x321ba: vmul.f32 s0, s0, s20 */
    s1 = (s16 - s21); /* 0x321be: vsub.f32 s1, s16, s21 */
    *(float *)(r5 + (4)) = s0; /* 0x321c2: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x321c6: vstr s1, [r5, #8] */
    ; /* 0x321ca: vpop {d8, d9, d10} */
    return; /* 0x321ce: pop {r4, r5, r6, pc} */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x30f98: push.w {r4, r5, r6, r7, r8, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x30f9c: ldr r2, [pc, #0x3ac] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x30f9e: ldr r3, [pc, #0x3b4] */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x30fa0: ldr.w r12, [pc, #0x3b0] */
    ; /* 0x30fa4: vpush {d8, d9, d10, d11} */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 0)); /* 0x30fa8: ldrh r1, [r0] */
    r1 = r2 + (((uint32_t)r1 << 2)); /* 0x30faa: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x30fae: ldr r2, [pc, #0x3a0] */
    s16 = *(float *)(r1 + (0)); /* 0x30fb0: vldr s16, [r1] */
    *(float *)(r2 + (24)) = s16; /* 0x30fb4: vstr s16, [r2, #24] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 2)); /* 0x30fb8: ldrh r1, [r0, #0x2] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x30fba: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30fbe: vldr s0, [r1] */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x30fc2: ldr r1, [pc, #0x394] */
    *(float *)(r2 + (56)) = s0; /* 0x30fc4: vstr s0, [r2, #56] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 4)); /* 0x30fc8: ldrh r3, [r0, #0x4] */
    s1 = *(float *)(r1 + (0)); /* 0x30fca: vldr s1, [r1] */
    s0 = from_bits(r3); /* 0x30fce: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30fd2: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30fd6: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (64)) = s0; /* 0x30fda: vstr s0, [r2, #64] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 6)); /* 0x30fde: ldrh r3, [r0, #0x6] */
    r3 = r12 + (((uint32_t)r3 << 2)); /* 0x30fe0: add.w r3, r12, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x30fe4: vldr s0, [r3] */
    *(float *)(r2 + (32)) = s0; /* 0x30fe8: vstr s0, [r2, #32] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 8)); /* 0x30fec: ldrh r3, [r0, #0x8] */
    s0 = from_bits(r3); /* 0x30fee: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x30ff2: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30ff6: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (40)) = s0; /* 0x30ffa: vstr s0, [r2, #40] */
    r0 = ampero_bound_knob8(*(const volatile uint16_t *)(r0 + 10)); /* 0x30ffe: ldrh r0, [r0, #0xa] */
    s0 = 0x0.0p+0f; /* 0x31000: vldr s0, [pc, #856] */
    s2 = s1; /* 0x31004: vmov.f32 s2, s1 */
    s1 = from_bits(r0); /* 0x31008: vmov s1, r0 */
    r1 = (uintptr_t)((uint8_t *)state + 156); /* 0x3100c: ldr r1, [pc, #0x350] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x3100e: movs r0, #0x0 */
    s1 = (float)to_bits(s1); /* 0x31010: vcvt.f32.u32 s1, s1 */
    s1 = (s1 * s2); /* 0x31014: vmul.f32 s1, s1, s2 */
    *(float *)(r2 + (48)) = s1; /* 0x31018: vstr s1, [r2, #48] */
    *(float *)(r2 + (4)) = s0; /* 0x3101c: vstr s0, [r2, #4] */
    *(float *)(r2 + (8)) = s0; /* 0x31020: vstr s0, [r2, #8] */
    *(float *)(r2 + (12)) = s0; /* 0x31024: vstr s0, [r2, #12] */
    *(float *)(r2 + (16)) = s0; /* 0x31028: vstr s0, [r2, #16] */
    *(AliasWord *)(r1 + (0xc)) = r0; /* 0x3102c: str r0, [r1, #0xc] */
    *(AliasWord *)(r1 + (0x10)) = r0; /* 0x3102e: str r0, [r1, #0x10] */
    *(AliasWord *)(r1 + (0x14)) = r0; /* 0x31030: str r0, [r1, #0x14] */
    *(AliasWord *)(r1 + (0x18)) = r0; /* 0x31032: str r0, [r1, #0x18] */
    *(AliasWord *)(r1 + (0x1c)) = r0; /* 0x31034: str r0, [r1, #0x1c] */
    *(AliasWord *)(r1 + (0x20)) = r0; /* 0x31036: str r0, [r1, #0x20] */
    *(AliasWord *)(r1 + (0x30)) = r0; /* 0x31038: str r0, [r1, #0x30] */
    *(AliasWord *)(r1 + (0x34)) = r0; /* 0x3103a: str r0, [r1, #0x34] */
    *(AliasWord *)(r1 + (0x38)) = r0; /* 0x3103c: str r0, [r1, #0x38] */
    *(AliasWord *)(r1 + (0x3c)) = r0; /* 0x3103e: str r0, [r1, #0x3c] */
    *(AliasWord *)(r1 + (0x40)) = r0; /* 0x31040: str r0, [r1, #0x40] */
    *(AliasWord *)(r1 + (0x44)) = r0; /* 0x31042: str r0, [r1, #0x44] */
    *(AliasWord *)(r2 + (0x5c)) = r0; /* 0x31044: str r0, [r2, #0x5c] */
    *(AliasWord *)(r2 + (0x60)) = r0; /* 0x31046: str r0, [r2, #0x60] */
    *(AliasWord *)(r2 + (0x64)) = r0; /* 0x31048: str r0, [r2, #0x64] */
    *(AliasWord *)(r2 + (0x68)) = r0; /* 0x3104a: str r0, [r2, #0x68] */
    *(AliasWord *)(r1 + (0x60)) = r0; /* 0x3104c: str r0, [r1, #0x60] */
    *(AliasWord *)(r1 + (0x64)) = r0; /* 0x3104e: str r0, [r1, #0x64] */
    *(AliasWord *)(r1 + (0x68)) = r0; /* 0x31050: str r0, [r1, #0x68] */
    *(AliasWord *)(r1 + (0x6c)) = r0; /* 0x31052: str r0, [r1, #0x6c] */
    *(AliasWord *)(r1 + (0x70)) = r0; /* 0x31054: str r0, [r1, #0x70] */
    *(AliasWord *)(r1 + (0x74)) = r0; /* 0x31056: str r0, [r1, #0x74] */
    *(AliasWord *)(r1 + (0x98)) = r0; /* 0x31058: str.w r0, [r1, #0x98] */
    *(AliasWord *)(r1 + (0x9c)) = r0; /* 0x3105c: str.w r0, [r1, #0x9c] */
    *(AliasWord *)(r1 + (0xa0)) = r0; /* 0x31060: str.w r0, [r1, #0xa0] */
    *(AliasWord *)(r1 + (0xa4)) = r0; /* 0x31064: str.w r0, [r1, #0xa4] */
    *(AliasWord *)(r1 + (0xa8)) = r0; /* 0x31068: str.w r0, [r1, #0xa8] */
    *(AliasWord *)(r1 + (0xac)) = r0; /* 0x3106c: str.w r0, [r1, #0xac] */
    *(AliasWord *)(r1 + (0xb0)) = r0; /* 0x31070: str.w r0, [r1, #0xb0] */
    *(AliasWord *)(r1 + (0xb4)) = r0; /* 0x31074: str.w r0, [r1, #0xb4] */
    *(AliasWord *)(r1 + (0xd0)) = r0; /* 0x31078: str.w r0, [r1, #0xd0] */
    *(AliasWord *)(r1 + (0xd4)) = r0; /* 0x3107c: str.w r0, [r1, #0xd4] */
    *(AliasWord *)(r1 + (0xd8)) = r0; /* 0x31080: str.w r0, [r1, #0xd8] */
    *(AliasWord *)(r1 + (0xdc)) = r0; /* 0x31084: str.w r0, [r1, #0xdc] */
    *(AliasWord *)(r1 + (0xe0)) = r0; /* 0x31088: str.w r0, [r1, #0xe0] */
    *(AliasWord *)(r1 + (0xe4)) = r0; /* 0x3108c: str.w r0, [r1, #0xe4] */
    *(AliasWord *)(r1 + (0xf4)) = r0; /* 0x31090: str.w r0, [r1, #0xf4] */
    *(AliasWord *)(r1 + (0xf8)) = r0; /* 0x31094: str.w r0, [r1, #0xf8] */
    *(AliasWord *)(r1 + (0xfc)) = r0; /* 0x31098: str.w r0, [r1, #0xfc] */
    *(AliasWord *)(r1 + (0x100)) = r0; /* 0x3109c: str.w r0, [r1, #0x100] */
    *(AliasWord *)(r1 + (0x104)) = r0; /* 0x310a0: str.w r0, [r1, #0x104] */
    *(AliasWord *)(r1 + (0x108)) = r0; /* 0x310a4: str.w r0, [r1, #0x108] */
    *(AliasWord *)(r1 + (0x118)) = r0; /* 0x310a8: str.w r0, [r1, #0x118] */
    *(AliasWord *)(r1 + (0x11c)) = r0; /* 0x310ac: str.w r0, [r1, #0x11c] */
    *(AliasWord *)(r1 + (0x120)) = r0; /* 0x310b0: str.w r0, [r1, #0x120] */
    *(AliasWord *)(r1 + (0x124)) = r0; /* 0x310b4: str.w r0, [r1, #0x124] */
    *(AliasWord *)(r1 + (0x128)) = r0; /* 0x310b8: str.w r0, [r1, #0x128] */
    *(AliasWord *)(r1 + (0x12c)) = r0; /* 0x310bc: str.w r0, [r1, #0x12c] */
    *(AliasWord *)(r1 + (0x13c)) = r0; /* 0x310c0: str.w r0, [r1, #0x13c] */
    *(AliasWord *)(r1 + (0x140)) = r0; /* 0x310c4: str.w r0, [r1, #0x140] */
    *(AliasWord *)(r1 + (0x144)) = r0; /* 0x310c8: str.w r0, [r1, #0x144] */
    *(AliasWord *)(r1 + (0x148)) = r0; /* 0x310cc: str.w r0, [r1, #0x148] */
    *(AliasWord *)(r1 + (0x14c)) = r0; /* 0x310d0: str.w r0, [r1, #0x14c] */
    *(AliasWord *)(r1 + (0x150)) = r0; /* 0x310d4: str.w r0, [r1, #0x150] */
    *(AliasWord *)(r1 + (0x160)) = r0; /* 0x310d8: str.w r0, [r1, #0x160] */
    *(AliasWord *)(r1 + (0x164)) = r0; /* 0x310dc: str.w r0, [r1, #0x164] */
    *(AliasWord *)(r1 + (0x168)) = r0; /* 0x310e0: str.w r0, [r1, #0x168] */
    *(AliasWord *)(r1 + (0x16c)) = r0; /* 0x310e4: str.w r0, [r1, #0x16c] */
    *(AliasWord *)(r1 + (0x170)) = r0; /* 0x310e8: str.w r0, [r1, #0x170] */
    *(AliasWord *)(r1 + (0x174)) = r0; /* 0x310ec: str.w r0, [r1, #0x174] */
    *(AliasWord *)(r1 + (0x184)) = r0; /* 0x310f0: str.w r0, [r1, #0x184] */
    *(AliasWord *)(r1 + (0x188)) = r0; /* 0x310f4: str.w r0, [r1, #0x188] */
    *(AliasWord *)(r1 + (0x18c)) = r0; /* 0x310f8: str.w r0, [r1, #0x18c] */
    *(AliasWord *)(r1 + (0x190)) = r0; /* 0x310fc: str.w r0, [r1, #0x190] */
    *(AliasWord *)(r1 + (0x194)) = r0; /* 0x31100: str.w r0, [r1, #0x194] */
    *(AliasWord *)(r1 + (0x198)) = r0; /* 0x31104: str.w r0, [r1, #0x198] */
    *(AliasWord *)(r1 + (0x1a8)) = r0; /* 0x31108: str.w r0, [r1, #0x1a8] */
    *(AliasWord *)(r1 + (0x1ac)) = r0; /* 0x3110c: str.w r0, [r1, #0x1ac] */
    *(AliasWord *)(r1 + (0x1b0)) = r0; /* 0x31110: str.w r0, [r1, #0x1b0] */
    *(AliasWord *)(r1 + (0x1b4)) = r0; /* 0x31114: str.w r0, [r1, #0x1b4] */
    *(AliasWord *)(r1 + (0x1b8)) = r0; /* 0x31118: str.w r0, [r1, #0x1b8] */
    *(AliasWord *)(r1 + (0x1bc)) = r0; /* 0x3111c: str.w r0, [r1, #0x1bc] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x31120: movs r1, #0xa0 */
    r0 = (uintptr_t)((uint8_t *)state + 604); /* 0x31122: ldr r0, [pc, #0x240] */
    fir_reset(&fir_input); goto L31128;
L31128: r0 = (uintptr_t)((uint8_t *)state + 764); /* 0x31128: ldr r0, [pc, #0x23c] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x3112a: movs r1, #0xa0 */
    fir_reset(&fir_output); goto L31130;
L31130: s0 = 0x1.32b49e0000000p+4f; /* 0x31130: vldr s0, [pc, #568] */
    s1 = -0x1.1d5a440000000p+5f; /* 0x31134: vldr s1, [pc, #568] */
    s2 = 0x1.08024e0000000p+4f; /* 0x31138: vldr s2, [pc, #568] */
    s3 = -0x1.ddb7ca0000000p+0f; /* 0x3113c: vldr s3, [pc, #568] */
    s4 = 0x1.bb79f00000000p-1f; /* 0x31140: vldr s4, [pc, #568] */
    s5 = 0x1.1d5a440000000p+5f; /* 0x31144: vldr s5, [pc, #568] */
    s6 = 0x1.27a3160000000p+4f; /* 0x31148: vldr s6, [pc, #568] */
    s7 = 0x1.9172840000000p-11f; /* 0x3114c: vldr s7, [pc, #568] */
    s8 = -0x1.9786ea0000000p-4f; /* 0x31150: vldr s8, [pc, #568] */
    s9 = 0x1.0c6f7a0000000p-21f; /* 0x31154: vldr s9, [pc, #568] */
    r0 = (uintptr_t)((uint8_t *)state + 156); /* 0x31158: ldr r0, [pc, #0x204] */
    *(float *)(r0 + (0)) = s0; /* 0x3115a: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x3115e: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x31162: vstr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x31166: ldr r0, [pc, #0x22c] */
    *(float *)(r0 + (0)) = s3; /* 0x31168: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x3116c: vstr s4, [r0, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 192); /* 0x31170: ldr r0, [pc, #0x224] */
    *(float *)(r0 + (0)) = s5; /* 0x31172: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x31176: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x3117a: vstr s7, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 76); /* 0x3117e: ldr r0, [pc, #0x21c] */
    *(float *)(r0 + (0)) = s8; /* 0x31180: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x31184: vstr s9, [r0, #4] */
    s1 = 0x1.ffbc7c0000000p-1f; /* 0x31188: vldr s1, [pc, #532] */
    s0 = -0x1.ffbc7c0000000p-1f; /* 0x3118c: vldr s0, [pc, #532] */
    s2 = -0x1.ff78f80000000p-1f; /* 0x31190: vldr s2, [pc, #532] */
    s1 = (s16 * s1); /* 0x31194: vmul.f32 s1, s16, s1 */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x31198: adds r0, #0x8 */
    s0 = (s16 * s0); /* 0x3119a: vmul.f32 s0, s16, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x3119e: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x311a2: vstr s0, [r0, #4] */
    flags_sub(r0, 0x54, &n, &z, &c, &v); r0 = r0 - (0x54); /* 0x311a6: subs r0, #0x54 */
    *(float *)(r0 + (0)) = s2; /* 0x311a8: vstr s2, [r0] */
    s17 = 0x1.b5af940000000p-3f; /* 0x311ac: vldr s17, [pc, #508] */
    s0 = s17; /* 0x311b0: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, false); /* 0x311b4: bl 0x30c64 */
    s1 = 0x1.69fbe80000000p+0f; /* 0x311b8: vldr s1, [pc, #500] */
    s16 = (s0 / s1); /* 0x311bc: vdiv.f32 s16, s0, s1 */
    s0 = s17; /* 0x311c0: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x311c4: bl 0x302c8 */
    s2 = 1.000000e+00f; /* 0x311c8: vmov.f32 s2, #1.000000e+00 */
    s1 = 5.000000e-01f; /* 0x311cc: vmov.f32 s1, #5.000000e-01 */
    s0 = (s2 - s0); /* 0x311d0: vsub.f32 s0, s2, s0 */
    r0 = (uintptr_t)((uint8_t *)state + 228); /* 0x311d4: ldr r0, [pc, #0x1dc] */
    s0 = (s0 * s1); /* 0x311d6: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (0)) = s0; /* 0x311da: vstr s0, [r0] */
    s0 = s17; /* 0x311de: vmov.f32 s0, s17 */
    s0 = stock_lfo(s0, true); /* 0x311e2: bl 0x302c8 */
    s1 = 1.000000e+00f; /* 0x311e6: vmov.f32 s1, #1.000000e+00 */
    r0 = (uintptr_t)((uint8_t *)state + 228); /* 0x311ea: ldr r0, [pc, #0x1c8] */
    s0 = (s1 - s0); /* 0x311ec: vsub.f32 s0, s1, s0 */
    s1 = 1.000000e+00f; /* 0x311f0: vmov.f32 s1, #1.000000e+00 */
    r4 = r0 + (0xc); /* 0x311f4: add.w r4, r0, #0xc */
    *(float *)(r0 + (4)) = s0; /* 0x311f8: vstr s0, [r0, #4] */
    s0 = *(float *)(r0 + (0)); /* 0x311fc: vldr s0, [r0] */
    s1 = (s16 + s1); /* 0x31200: vadd.f32 s1, s16, s1 */
    *(float *)(r0 + (8)) = s0; /* 0x31204: vstr s0, [r0, #8] */
    s0 = s17; /* 0x31208: vmov.f32 s0, s17 */
    *(float *)(r4 + (0)) = s1; /* 0x3120c: vstr s1, [r4] */
    s0 = stock_lfo(s0, true); /* 0x31210: bl 0x302c8 */
    s2 = -2.000000e+00f; /* 0x31214: vmov.f32 s2, #-2.000000e+00 */
    s1 = 1.000000e+00f; /* 0x31218: vmov.f32 s1, #1.000000e+00 */
    s0 = (s0 * s2); /* 0x3121c: vmul.f32 s0, s0, s2 */
    s1 = (s1 - s16); /* 0x31220: vsub.f32 s1, s1, s16 */
    *(float *)(r4 + (4)) = s0; /* 0x31224: vstr s0, [r4, #4] */
    *(float *)(r4 + (8)) = s1; /* 0x31228: vstr s1, [r4, #8] */
    update_tone(); /* 0x3122c: bl 0x31ee8 */
    update_presence(); /* 0x31230: bl 0x32134 */
    s0 = -0x1.3a7cea0000000p+0f; /* 0x31234: vldr s0, [pc, #384] */
    s22 = 0x1.9187b80000000p-1f; /* 0x31238: vldr s22, [pc, #384] */
    flags_add(r4, 0x94, &n, &z, &c, &v); r4 = r4 + (0x94); /* 0x3123c: adds r4, #0x94 */
    s13 = 0x1.c6ec040000000p-2f; /* 0x3123e: vldr s13, [pc, #384] */
    s11 = -0x1.fedcc20000000p+0f; /* 0x31242: vldr s11, [pc, #384] */
    s1 = 0x1.fde0420000000p-1f; /* 0x31246: vldr s1, [pc, #384] */
    s2 = 0x1.3bb2900000000p-1f; /* 0x3124a: vldr s2, [pc, #384] */
    r3 = r4 + (0x24); /* 0x3124e: add.w r3, r4, #0x24 */
    s3 = 0x1.395e680000000p-1f; /* 0x31252: vldr s3, [pc, #380] */
    s4 = -0x1.7182f60000000p+0f; /* 0x31256: vldr s4, [pc, #380] */
    s5 = 0x1.cadccc0000000p-2f; /* 0x3125a: vldr s5, [pc, #380] */
    s6 = 0x1.d563380000000p-1f; /* 0x3125e: vldr s6, [pc, #380] */
    r12 = r3 + (0x24); /* 0x31262: add.w r12, r3, #0x24 */
    s7 = 0x1.4c229e0000000p-2f; /* 0x31266: vldr s7, [pc, #376] */
    s12 = -0x1.5b22800000000p+0f; /* 0x3126a: vldr s12, [pc, #376] */
    s8 = 0x1.72226a0000000p-2f; /* 0x3126e: vldr s8, [pc, #376] */
    s9 = 0x1.3a7cea0000000p+0f; /* 0x31272: vldr s9, [pc, #376] */
    r2 = r3 + (0x48); /* 0x31276: add.w r2, r3, #0x48 */
    s10 = -0x1.7872e60000000p-3f; /* 0x3127a: vldr s10, [pc, #372] */
    s14 = 0x1.044a440000000p+0f; /* 0x3127e: vldr s14, [pc, #372] */
    s15 = -0x1.05f17c0000000p-3f; /* 0x31282: vldr s15, [pc, #372] */
    r5 = (uintptr_t)((uint8_t *)state + 132); /* 0x31286: ldr r5, [pc, #0x174] */
    s16 = 0x1.acd3ac0000000p-1f; /* 0x31288: vldr s16, [pc, #372] */
    s17 = 0x1.bddbe80000000p-1f; /* 0x3128c: vldr s17, [pc, #372] */
    r1 = r2 + (0x24); /* 0x31290: add.w r1, r2, #0x24 */
    s18 = 0x1.f4ba660000000p-2f; /* 0x31294: vldr s18, [pc, #368] */
    s19 = 0x1.116e440000000p+0f; /* 0x31298: vldr s19, [pc, #368] */
    r6 = r5 + (0x8); /* 0x3129c: add.w r6, r5, #0x8 */
    s20 = 0x1.b27cda0000000p-2f; /* 0x312a0: vldr s20, [pc, #364] */
    s21 = 0x1.3a7cea0000000p+0f; /* 0x312a4: vldr s21, [pc, #324] */
    *(float *)(r4 + (0)) = s22; /* 0x312a8: vstr s22, [r4] */
    r0 = r1 + (0x24); /* 0x312ac: add.w r0, r1, #0x24 */
    s22 = 0x1.ea4f8a0000000p-1f; /* 0x312b0: vldr s22, [pc, #352] */
    *(float *)(r4 + (4)) = s0; /* 0x312b4: vstr s0, [r4, #4] */
    s23 = 0x1.131f980000000p-4f; /* 0x312b8: vldr s23, [pc, #348] */
    *(float *)(r4 + (8)) = s13; /* 0x312bc: vstr s13, [r4, #8] */
    s13 = -0x1.7d7ec80000000p+0f; /* 0x312c0: vldr s13, [pc, #344] */
    r4 = r5 + (0x10); /* 0x312c4: add.w r4, r5, #0x10 */
    r7 = r4 - (0x28); /* 0x312c8: sub.w r7, r4, #0x28 */
    *(float *)(r7 + (0)) = s11; /* 0x312cc: vstr s11, [r7] */
    s11 = 0x1.5038c20000000p-1f; /* 0x312d0: vldr s11, [pc, #332] */
    *(float *)(r7 + (4)) = s1; /* 0x312d4: vstr s1, [r7, #4] */
    *(float *)(r3 + (0)) = s2; /* 0x312d8: vstr s2, [r3] */
    *(float *)(r3 + (4)) = s0; /* 0x312dc: vstr s0, [r3, #4] */
    *(float *)(r3 + (8)) = s3; /* 0x312e0: vstr s3, [r3, #8] */
    r3 = r4 - (0x20); /* 0x312e4: sub.w r3, r4, #0x20 */
    *(float *)(r3 + (0)) = s4; /* 0x312e8: vstr s4, [r3] */
    *(float *)(r3 + (4)) = s5; /* 0x312ec: vstr s5, [r3, #4] */
    *(float *)(r12 + (0)) = s6; /* 0x312f0: vstr s6, [r12] */
    flags_add(r3, 0x8, &n, &z, &c, &v); r3 = r3 + (0x8); /* 0x312f4: adds r3, #0x8 */
    *(float *)(r12 + (4)) = s0; /* 0x312f6: vstr s0, [r12, #4] */
    *(float *)(r12 + (8)) = s7; /* 0x312fa: vstr s7, [r12, #8] */
    *(float *)(r3 + (0)) = s12; /* 0x312fe: vstr s12, [r3] */
    *(float *)(r3 + (4)) = s8; /* 0x31302: vstr s8, [r3, #4] */
    *(float *)(r2 + (0)) = s9; /* 0x31306: vstr s9, [r2] */
    *(float *)(r2 + (4)) = s10; /* 0x3130a: vstr s10, [r2, #4] */
    *(float *)(r2 + (8)) = s14; /* 0x3130e: vstr s14, [r2, #8] */
    *(float *)(r5 + (0)) = s15; /* 0x31312: vstr s15, [r5] */
    *(float *)(r5 + (4)) = s16; /* 0x31316: vstr s16, [r5, #4] */
    *(float *)(r1 + (0)) = s17; /* 0x3131a: vstr s17, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x3131e: vstr s0, [r1, #4] */
    *(float *)(r1 + (8)) = s18; /* 0x31322: vstr s18, [r1, #8] */
    *(float *)(r6 + (0)) = s19; /* 0x31326: vstr s19, [r6] */
    *(float *)(r6 + (4)) = s20; /* 0x3132a: vstr s20, [r6, #4] */
    *(float *)(r0 + (0)) = s21; /* 0x3132e: vstr s21, [r0] */
    *(float *)(r0 + (4)) = s22; /* 0x31332: vstr s22, [r0, #4] */
    *(float *)(r0 + (8)) = s23; /* 0x31336: vstr s23, [r0, #8] */
    *(float *)(r4 + (0)) = s13; /* 0x3133a: vstr s13, [r4] */
    *(float *)(r4 + (4)) = s11; /* 0x3133e: vstr s11, [r4, #4] */
    ; /* 0x31342: vpop {d8, d9, d10, d11} */
    return; /* 0x31346: pop.w {r4, r5, r6, r7, r8, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    float scratch[23];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x31424: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r8 = (uintptr_t)((uint8_t *)state + 0); /* 0x31428: ldr.w r8, [pc, #0x400] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r10 = r1 - (0x0); /* 0x3142c: subs.w r10, r1, #0x0 */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x31430: ldr r1, [pc, #0x3fc] */
    ; /* 0x31432: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 0)); /* 0x31438: ldrh r3, [r2] */
    r0 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x3143a: ldr r0, [pc, #0x3f8] */
    s16 = 0x0.0p+0f; /* 0x3143c: vldr s16, [pc, #1016] */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x31440: ldr.w r12, [pc, #0x3f8] */
    r7 = 0x0; /* 0x31444: mov.w r7, #0x0 */
    r11 = (uintptr_t)on;
    r3 = r12 + (((uint32_t)r3 << 2)); /* 0x3144c: add.w r3, r12, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x31450: vldr s0, [r3] */
    *(float *)(r8 + (20)) = s0; /* 0x31454: vstr s0, [r8, #20] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 2)); /* 0x31458: ldrh r3, [r2, #0x2] */
    r3 = r1 + (((uint32_t)r3 << 2)); /* 0x3145a: add.w r3, r1, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x3145e: vldr s0, [r3] */
    *(float *)(r8 + (52)) = s0; /* 0x31462: vstr s0, [r8, #52] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 4)); /* 0x31466: ldrh r3, [r2, #0x4] */
    s1 = *(float *)(r0 + (0)); /* 0x31468: vldr s1, [r0] */
    s0 = from_bits(r3); /* 0x3146c: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x31470: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31474: vmul.f32 s0, s0, s1 */
    *(float *)(r8 + (60)) = s0; /* 0x31478: vstr s0, [r8, #60] */
    r3 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 6)); /* 0x3147c: ldrh r3, [r2, #0x6] */
    r1 = r1 + (((uint32_t)r3 << 2)); /* 0x3147e: add.w r1, r1, r3, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x31482: vldr s0, [r1] */
    *(float *)(r8 + (28)) = s0; /* 0x31486: vstr s0, [r8, #28] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 8)); /* 0x3148a: ldrh r1, [r2, #0x8] */
    s0 = from_bits(r1); /* 0x3148c: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x31490: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x31494: vmul.f32 s0, s0, s1 */
    *(float *)(r8 + (36)) = s0; /* 0x31498: vstr s0, [r8, #36] */
    r1 = ampero_bound_knob8(*(const volatile uint16_t *)(r2 + 10)); /* 0x3149c: ldrh r1, [r2, #0xa] */
    s0 = from_bits(r1); /* 0x3149e: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x314a2: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x314a6: vmul.f32 s0, s0, s1 */
    *(float *)(r8 + (44)) = s0; /* 0x314aa: vstr s0, [r8, #44] */
    ; /* 0x314ae: itttt le */
    ; /* 0x314b2: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x314b8: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s19 = 0x1.a36e2e0000000p-14f; /* 0x314bc: vldr s19, [pc, #896] */
    s23 = 0x1.ffbc7c0000000p-1f; /* 0x314c0: vldr s23, [pc, #896] */
    s24 = -0x1.ffbc7c0000000p-1f; /* 0x314c4: vldr s24, [pc, #896] */
    s25 = -0x1.ff78f80000000p-1f; /* 0x314c8: vldr s25, [pc, #896] */
    s26 = 0x1.928f5c0000000p+2f; /* 0x314cc: vldr s26, [pc, #896] */
    s27 = 0x1.4000000000000p+5f; /* 0x314d0: vldr s27, [pc, #896] */
    s22 = 0x1.da28e00000000p+0f; /* 0x314d4: vldr s22, [pc, #896] */
    s28 = 0x1.4dd2f20000000p-1f; /* 0x314d8: vldr s28, [pc, #896] */
L314dc: s0 = *(float *)(r8 + (24)); /* 0x314dc: vldr s0, [r8, #24] */
    s3 = *(float *)(r8 + (20)); /* 0x314e0: vldr s3, [r8, #20] */
    fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x314e4: vcmp.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314e8: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31516; } /* 0x314ec: beq 0x31516 */
    fn = (s3 < s0); fz = (s3 == s0); fv = (s3 != s3 || s0 != s0); fc = !fn; /* 0x314ee: vcmpe.f32 s3, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x314f2: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31508; } /* 0x314f6: ble 0x31508 */
    s0 = (s0 + s19); /* 0x314f8: vadd.f32 s0, s0, s19 */
    fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x314fc: vcmpe.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31500: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3151a; } /* 0x31504: ble 0x3151a */
    goto L31516; /* 0x31506: b 0x31516 */
L31508: s0 = (s0 - s19); /* 0x31508: vsub.f32 s0, s0, s19 */
    fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x3150c: vcmpe.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31510: vmrs APSR_nzcv, fpscr */
    if (c) { goto L3151a; } /* 0x31514: bhs 0x3151a */
L31516: s0 = s3; /* 0x31516: vmov.f32 s0, s3 */
L3151a: s4 = s0; /* 0x3151a: vmov.f32 s4, s0 */
    *(float *)(r8 + (24)) = s4; /* 0x3151e: vstr s4, [r8, #24] */
    s1 = *(float *)(r8 + (64)); /* 0x31522: vldr s1, [r8, #64] */
    s0 = *(float *)(r8 + (60)); /* 0x31526: vldr s0, [r8, #60] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x3152a: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3152e: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3155c; } /* 0x31532: beq 0x3155c */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x31534: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31538: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3154e; } /* 0x3153c: ble 0x3154e */
    s1 = (s1 + s19); /* 0x3153e: vadd.f32 s1, s1, s19 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x31542: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31546: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31560; } /* 0x3154a: ble 0x31560 */
    goto L3155c; /* 0x3154c: b 0x3155c */
L3154e: s1 = (s1 - s19); /* 0x3154e: vsub.f32 s1, s1, s19 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x31552: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31556: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31560; } /* 0x3155a: bhs 0x31560 */
L3155c: s1 = s0; /* 0x3155c: vmov.f32 s1, s0 */
L31560: *(float *)(r8 + (64)) = s1; /* 0x31560: vstr s1, [r8, #64] */
    s1 = *(float *)(r8 + (40)); /* 0x31564: vldr s1, [r8, #40] */
    s0 = *(float *)(r8 + (36)); /* 0x31568: vldr s0, [r8, #36] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x3156c: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31570: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3159e; } /* 0x31574: beq 0x3159e */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x31576: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3157a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31590; } /* 0x3157e: ble 0x31590 */
    s2 = (s1 + s19); /* 0x31580: vadd.f32 s2, s1, s19 */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x31584: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31588: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L315a2; } /* 0x3158c: ble 0x315a2 */
    goto L3159e; /* 0x3158e: b 0x3159e */
L31590: s2 = (s1 - s19); /* 0x31590: vsub.f32 s2, s1, s19 */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x31594: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31598: vmrs APSR_nzcv, fpscr */
    if (c) { goto L315a2; } /* 0x3159c: bhs 0x315a2 */
L3159e: s2 = s0; /* 0x3159e: vmov.f32 s2, s0 */
L315a2: *(float *)(r8 + (40)) = s2; /* 0x315a2: vstr s2, [r8, #40] */
    s1 = *(float *)(r8 + (48)); /* 0x315a6: vldr s1, [r8, #48] */
    s5 = *(float *)(r8 + (44)); /* 0x315aa: vldr s5, [r8, #44] */
    fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x315ae: vcmp.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315b2: vmrs APSR_nzcv, fpscr */
    if (z) { goto L315e0; } /* 0x315b6: beq 0x315e0 */
    fn = (s5 < s1); fz = (s5 == s1); fv = (s5 != s5 || s1 != s1); fc = !fn; /* 0x315b8: vcmpe.f32 s5, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315bc: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L315d2; } /* 0x315c0: ble 0x315d2 */
    s1 = (s1 + s19); /* 0x315c2: vadd.f32 s1, s1, s19 */
    fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x315c6: vcmpe.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315ca: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L315e4; } /* 0x315ce: ble 0x315e4 */
    goto L315e0; /* 0x315d0: b 0x315e0 */
L315d2: s1 = (s1 - s19); /* 0x315d2: vsub.f32 s1, s1, s19 */
    fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x315d6: vcmpe.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315da: vmrs APSR_nzcv, fpscr */
    if (c) { goto L315e4; } /* 0x315de: bhs 0x315e4 */
L315e0: s1 = s5; /* 0x315e0: vmov.f32 s1, s5 */
L315e4: *(float *)(r8 + (48)) = s1; /* 0x315e4: vstr s1, [r8, #48] */
    r0 = *(uint8_t *)(r11 + (0)); /* 0x315e8: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x315ec: cmp r0, #0x0 */
    if (z) { goto L31ebc; } /* 0x315ee: beq.w 0x31ebc */
    r0 = (uintptr_t)data;
    fn = (s4 < s3); fz = (s4 == s3); fv = (s4 != s4 || s3 != s3); fc = !fn; /* 0x315f4: vcmp.f32 s4, s3 */
    r9 = r0 + (((uint32_t)r7 << 2)); /* 0x315f8: add.w r9, r0, r7, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315fc: vmrs APSR_nzcv, fpscr */
    s17 = *(float *)(r9 + (0)); /* 0x31600: vldr s17, [r9] */
    if (z) { goto L3161e; } /* 0x31604: beq 0x3161e */
    r0 = (uintptr_t)((uint8_t *)state + 84); /* 0x31606: ldr r0, [pc, #0x258] */
    s3 = (s4 * s23); /* 0x31608: vmul.f32 s3, s4, s23 */
    s4 = (s4 * s24); /* 0x3160c: vmul.f32 s4, s4, s24 */
    *(float *)(r0 + (0)) = s3; /* 0x31610: vstr s3, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x31614: vstr s4, [r0, #4] */
    flags_sub(r0, 0x54, &n, &z, &c, &v); r0 = r0 - (0x54); /* 0x31618: subs r0, #0x54 */
    *(float *)(r0 + (0)) = s25; /* 0x3161a: vstr s25, [r0] */
L3161e: fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x3161e: vcmp.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31622: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L31644; } /* 0x31626: bne 0x31644 */
    s1 = *(float *)(r8 + (32)); /* 0x31628: vldr s1, [r8, #32] */
    s3 = *(float *)(r8 + (28)); /* 0x3162c: vldr s3, [r8, #28] */
    fn = (s1 < s3); fz = (s1 == s3); fv = (s1 != s1 || s3 != s3); fc = !fn; /* 0x31630: vcmp.f32 s1, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31634: vmrs APSR_nzcv, fpscr */
    ; /* 0x31638: itt eq */
    if (z) { fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; } /* 0x3163a: vcmpeq.f32 s2, s0 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x3163e: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L31650; } /* 0x31642: beq 0x31650 */
L31644: s0 = *(float *)(r8 + (28)); /* 0x31644: vldr s0, [r8, #28] */
    *(float *)(r8 + (32)) = s0; /* 0x31648: vstr s0, [r8, #32] */
    update_tone(); /* 0x3164c: bl 0x31ee8 */
L31650: s1 = *(float *)(r8 + (56)); /* 0x31650: vldr s1, [r8, #56] */
    s0 = *(float *)(r8 + (52)); /* 0x31654: vldr s0, [r8, #52] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x31658: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3165c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L316e0; } /* 0x31660: beq 0x316e0 */
    *(float *)(r8 + (56)) = s0; /* 0x31662: vstr s0, [r8, #56] */
    s0 = (s0 * s26); /* 0x31666: vmul.f32 s0, s0, s26 */
    s1 = (s0 / s27); /* 0x3166a: vdiv.f32 s1, s0, s27 */
    s0 = 1.000000e+01f; /* 0x3166e: vmov.f32 s0, #1.000000e+01 */
    s0 = presence_power(s1); /* 0x31672: bl 0x30600 */
    s21 = s0; /* 0x31676: vmov.f32 s21, s0 */
    s0 = s22; /* 0x3167a: vmov.f32 s0, s22 */
    s0 = stock_lfo(s0, false); /* 0x3167e: bl 0x30c64 */
    s20 = (s0 / s28); /* 0x31682: vdiv.f32 s20, s0, s28 */
    s18 = 1.000000e+00f; /* 0x31686: vmov.f32 s18, #1.000000e+00 */
    r4 = (uintptr_t)((uint8_t *)state + 340); /* 0x3168a: ldr r4, [pc, #0x1d8] */
    s0 = s18; /* 0x3168c: vmov.f32 s0, s18 */
    s0 = s0 + (s20 * s21); /* 0x31690: vmla.f32 s0, s20, s21 */
    *(float *)(r4 + (0)) = s0; /* 0x31694: vstr s0, [r4] */
    s0 = s22; /* 0x31698: vmov.f32 s0, s22 */
    s0 = stock_lfo(s0, true); /* 0x3169c: bl 0x302c8 */
    s29 = (s20 / s21); /* 0x316a0: vdiv.f32 s29, s20, s21 */
    s1 = s18; /* 0x316a4: vmov.f32 s1, s18 */
    s30 = -2.000000e+00f; /* 0x316a8: vmov.f32 s30, #-2.000000e+00 */
    s1 = s1 - (s20 * s21); /* 0x316ac: vmls.f32 s1, s20, s21 */
    s0 = (s0 * s30); /* 0x316b0: vmul.f32 s0, s0, s30 */
    r5 = r4 + (0xc); /* 0x316b4: add.w r5, r4, #0xc */
    *(float *)(r4 + (4)) = s0; /* 0x316b8: vstr s0, [r4, #4] */
    *(float *)(r4 + (8)) = s1; /* 0x316bc: vstr s1, [r4, #8] */
    s0 = s22; /* 0x316c0: vmov.f32 s0, s22 */
    s2 = (s29 + s18); /* 0x316c4: vadd.f32 s2, s29, s18 */
    *(float *)(r5 + (0)) = s2; /* 0x316c8: vstr s2, [r5] */
    s0 = stock_lfo(s0, true); /* 0x316cc: bl 0x302c8 */
    s0 = (s0 * s30); /* 0x316d0: vmul.f32 s0, s0, s30 */
    s1 = (s18 - s29); /* 0x316d4: vsub.f32 s1, s18, s29 */
    *(float *)(r5 + (4)) = s0; /* 0x316d8: vstr s0, [r5, #4] */
    *(float *)(r5 + (8)) = s1; /* 0x316dc: vstr s1, [r5, #8] */
L316e0: r0 = (uintptr_t)((uint8_t *)state + 168); /* 0x316e0: ldr r0, [pc, #0x184] */
    r1 = (uintptr_t)((uint8_t *)state + 204); /* 0x316e2: ldr r1, [pc, #0x190] */
    r3 = (uintptr_t)((uint8_t *)state + 76); /* 0x316e4: ldr r3, [pc, #0x190] */
    *(float *)(r0 + (0)) = s17; /* 0x316e6: vstr s17, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x316ea: subs r0, #0xc */
    r2 = r1 - (0xc); /* 0x316ec: sub.w r2, r1, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x316f0: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x316f4: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x316f8: adds r0, #0xc */
    s0 = (s17 * s0); /* 0x316fa: vmul.f32 s0, s17, s0 */
    s1 = *(float *)(r0 + (4)); /* 0x316fe: vldr s1, [r0, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x31702: vldr s3, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31706: subs r0, #0xc */
    s0 = s0 + (s1 * s2); /* 0x31708: vmla.f32 s0, s1, s2 */
    s4 = *(float *)(r0 + (8)); /* 0x3170c: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x31710: ldr r0, [pc, #0x158] */
    s5 = *(float *)(r0 + (0)); /* 0x31712: vldr s5, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 180); /* 0x31716: ldr r0, [pc, #0x158] */
    s0 = s0 + (s3 * s4); /* 0x31718: vmla.f32 s0, s3, s4 */
    s2 = *(float *)(r0 + (4)); /* 0x3171c: vldr s2, [r0, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x31720: vldr s3, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 68); /* 0x31724: ldr r0, [pc, #0x144] */
    s0 = s0 - (s2 * s5); /* 0x31726: vmls.f32 s0, s2, s5 */
    s4 = *(float *)(r0 + (4)); /* 0x3172a: vldr s4, [r0, #4] */
    r0 = r1 - (0x18); /* 0x3172e: sub.w r0, r1, #0x18 */
    s0 = s0 - (s3 * s4); /* 0x31732: vmls.f32 s0, s3, s4 */
    *(float *)(r0 + (0)) = s0; /* 0x31736: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x3173a: subs r0, #0xc */
    *(float *)(r0 + (8)) = s1; /* 0x3173c: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s17; /* 0x31740: vstr s17, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31744: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31746: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x3174a: vstr s0, [r0, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x3174e: vstr s0, [r1] */
    s1 = *(float *)(r2 + (0)); /* 0x31752: vldr s1, [r2] */
    s4 = *(float *)(r2 + (4)); /* 0x31756: vldr s4, [r2, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x3175a: vldr s2, [r1, #4] */
    s1 = (s0 * s1); /* 0x3175e: vmul.f32 s1, s0, s1 */
    s5 = *(float *)(r2 + (8)); /* 0x31762: vldr s5, [r2, #8] */
    s3 = *(float *)(r1 + (8)); /* 0x31766: vldr s3, [r1, #8] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x3176a: adds r0, #0x24 */
    s1 = s1 + (s2 * s4); /* 0x3176c: vmla.f32 s1, s2, s4 */
    s6 = *(float *)(r3 + (0)); /* 0x31770: vldr s6, [r3] */
    s4 = *(float *)(r0 + (4)); /* 0x31774: vldr s4, [r0, #4] */
    s1 = s1 + (s3 * s5); /* 0x31778: vmla.f32 s1, s3, s5 */
    s5 = *(float *)(r3 + (4)); /* 0x3177c: vldr s5, [r3, #4] */
    s3 = *(float *)(r0 + (8)); /* 0x31780: vldr s3, [r0, #8] */
    flags_add(r3, 0x10, &n, &z, &c, &v); r3 = r3 + (0x10); /* 0x31784: adds r3, #0x10 */
    r2 = r3 - (0x8); /* 0x31786: sub.w r2, r3, #0x8 */
    s1 = s1 - (s4 * s6); /* 0x3178a: vmls.f32 s1, s4, s6 */
    s6 = 0x1.3333340000000p-3f; /* 0x3178e: vldr s6, [pc, #236] */
    s1 = s1 - (s3 * s5); /* 0x31792: vmls.f32 s1, s3, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31796: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s2; /* 0x3179a: vstr s2, [r1, #8] */
    s3 = (s1 * s6); /* 0x3179e: vmul.f32 s3, s1, s6 */
    *(float *)(r1 + (4)) = s0; /* 0x317a2: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s4; /* 0x317a6: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x317aa: vstr s1, [r0, #4] */
    *(float *)(r3 + (0)) = s3; /* 0x317ae: vstr s3, [r3] */
    s1 = *(float *)(r2 + (0)); /* 0x317b2: vldr s1, [r2] */
    s2 = *(float *)(r2 + (4)); /* 0x317b6: vldr s2, [r2, #4] */
    s0 = *(float *)(r3 + (4)); /* 0x317ba: vldr s0, [r3, #4] */
    s1 = (s3 * s1); /* 0x317be: vmul.f32 s1, s3, s1 */
    r1 = r2 + (0x10); /* 0x317c2: add.w r1, r2, #0x10 */
    r0 = r1 - (0x64); /* 0x317c6: sub.w r0, r1, #0x64 */
    s4 = *(float *)(r1 + (4)); /* 0x317ca: vldr s4, [r1, #4] */
    s1 = s1 + (s0 * s2); /* 0x317ce: vmla.f32 s1, s0, s2 */
    s5 = *(float *)(r0 + (0)); /* 0x317d2: vldr s5, [r0] */
    r0 = (uintptr_t)((uint8_t *)state + 252); /* 0x317d6: ldr r0, [pc, #0xa8] */
    r2 = r0 - (0xc); /* 0x317d8: sub.w r2, r0, #0xc */
    s1 = s1 - (s4 * s5); /* 0x317dc: vmls.f32 s1, s4, s5 */
    *(float *)(r1 + (0)) = s1; /* 0x317e0: vstr s1, [r1] */
    *(float *)(r3 + (4)) = s3; /* 0x317e4: vstr s3, [r3, #4] */
    *(float *)(r1 + (4)) = s1; /* 0x317e8: vstr s1, [r1, #4] */
    *(float *)(r0 + (0)) = s1; /* 0x317ec: vstr s1, [r0] */
    s5 = *(float *)(r2 + (0)); /* 0x317f0: vldr s5, [r2] */
    s3 = *(float *)(r0 + (4)); /* 0x317f4: vldr s3, [r0, #4] */
    s6 = *(float *)(r2 + (4)); /* 0x317f8: vldr s6, [r2, #4] */
    s0 = (s1 * s5); /* 0x317fc: vmul.f32 s0, s1, s5 */
    s7 = *(float *)(r0 + (8)); /* 0x31800: vldr s7, [r0, #8] */
    s2 = *(float *)(r2 + (8)); /* 0x31804: vldr s2, [r2, #8] */
    r1 = r0 + (0xc); /* 0x31808: add.w r1, r0, #0xc */
    s0 = s0 + (s3 * s6); /* 0x3180c: vmla.f32 s0, s3, s6 */
    s4 = *(float *)(r1 + (4)); /* 0x31810: vldr s4, [r1, #4] */
    s0 = s0 + (s7 * s2); /* 0x31814: vmla.f32 s0, s7, s2 */
    s7 = *(float *)(r1 + (8)); /* 0x31818: vldr s7, [r1, #8] */
    s0 = s0 - (s4 * s6); /* 0x3181c: vmls.f32 s0, s4, s6 */
    s0 = s0 - (s7 * s2); /* 0x31820: vmls.f32 s0, s7, s2 */
    s2 = (s0 / s5); /* 0x31824: vdiv.f32 s2, s0, s5 */
    goto L31884; /* 0x31828: b 0x31884 */
L31884: *(float *)(r1 + (0)) = s2; /* 0x31884: vstr s2, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x31888: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x3188c: vstr s1, [r0, #4] */
    *(float *)(r1 + (8)) = s4; /* 0x31890: vstr s4, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x31894: vstr s2, [r1, #4] */
    *(float *)(r8 + (4)) = s2; /* 0x31898: vstr s2, [r8, #4] */
    s0 = *(float *)(r8 + (8)); /* 0x3189c: vldr s0, [r8, #8] */
    s21 = 3.000000e+00f; /* 0x318a0: vmov.f32 s21, #3.000000e+00 */
    s20 = 2.000000e+00f; /* 0x318a4: vmov.f32 s20, #2.000000e+00 */
    s2 = (s2 - s0); /* 0x318a8: vsub.f32 s2, s2, s0 */
    s3 = s0; /* 0x318ac: vmov.f32 s3, s0 */
    s1 = (s2 / s21); /* 0x318b0: vdiv.f32 s1, s2, s21 */
    s2 = s0; /* 0x318b4: vmov.f32 s2, s0 */
    s2 = s2 + (s1 * s20); /* 0x318b8: vmla.f32 s2, s1, s20 */
    s3 = s3 + (s1 * s21); /* 0x318bc: vmla.f32 s3, s1, s21 */
    s30 = 0x1.3333340000000p-2f; /* 0x318c0: vldr s30, [pc, #1016] */
    s1 = (s0 + s1); /* 0x318c4: vadd.f32 s1, s0, s1 */
    r5 = sp + (0x10); /* 0x318c8: add r5, sp, #0x10 */
    r4 = sp + (0x38); /* 0x318ca: add r4, sp, #0x38 */
    s18 = 0x1.9000000000000p+5f; /* 0x318cc: vldr s18, [pc, #1008] */
    s29 = -0x1.9000000000000p+5f; /* 0x318d0: vldr s29, [pc, #1008] */
    *(float *)(sp + (16)) = s0; /* 0x318d4: vstr s0, [sp, #16] */
    *(float *)(sp + (20)) = s1; /* 0x318d8: vstr s1, [sp, #20] */
    *(float *)(sp + (24)) = s2; /* 0x318dc: vstr s2, [sp, #24] */
    r6 = 0x4; z = (r6 == 0); n = ((int32_t)r6 < 0); /* 0x318e0: movs r6, #0x4 */
    s17 = 1.000000e+00f; /* 0x318e2: vmov.f32 s17, #1.000000e+00 */
    *(float *)(sp + (28)) = s3; /* 0x318e6: vstr s3, [sp, #28] */
    ; /* 0x318ea: nop  */
L318ec: s0 = *(float *)(r5 + (0)); /* 0x318ec: vldr s0, [r5] */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x318f0: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x318f4: vmrs APSR_nzcv, fpscr */
    ; /* 0x318f8: ite lo */
    if (!c) { s1 = -(s0); } /* 0x318fa: vneglo.f32 s1, s0 */
    if (c) { s1 = s0; } /* 0x318fe: vmovhs.f32 s1, s0 */
    fn = (s0 < s18); fz = (s0 == s18); fv = (s0 != s0 || s18 != s18); fc = !fn; /* 0x31902: vcmpe.f32 s0, s18 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31906: vmrs APSR_nzcv, fpscr */
    ; /* 0x3190a: it ge */
    if (n == v) { s0 = s18; } /* 0x3190c: vmovge.f32 s0, s18 */
    if (n == v) { goto L3194e; } /* 0x31910: bge 0x3194e */
    fn = (s0 < s29); fz = (s0 == s29); fv = (s0 != s0 || s29 != s29); fc = !fn; /* 0x31912: vcmpe.f32 s0, s29 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31916: vmrs APSR_nzcv, fpscr */
    ; /* 0x3191a: it ls */
    if (!c || z) { s0 = s29; } /* 0x3191c: vmovls.f32 s0, s29 */
    if (!c || z) { goto L3194e; } /* 0x31920: bls 0x3194e */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x31922: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31926: vmrs APSR_nzcv, fpscr */
    s0 = s30; /* 0x3192a: vmov.f32 s0, s30 */
    s0 = -(s0 * s1); /* 0x3192e: vnmul.f32 s0, s0, s1 */
    if (z || n != v) { goto L31942; } /* 0x31932: ble 0x31942 */
    s0 = marshell_exp(s0); /* 0x31934: bl 0x30418 */
    s0 = (s17 - s0); /* 0x31938: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s18); /* 0x3193c: vmul.f32 s0, s0, s18 */
    goto L3194e; /* 0x31940: b 0x3194e */
L31942: s0 = marshell_exp(s0); /* 0x31942: bl 0x30418 */
    s0 = (s17 - s0); /* 0x31946: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s29); /* 0x3194a: vmul.f32 s0, s0, s29 */
L3194e: flags_add(r5, 0x4, &n, &z, &c, &v); r5 = r5 + (0x4); /* 0x3194e: adds r5, r5, #0x4 */
    flags_sub(r6, 0x1, &n, &z, &c, &v); r6 = r6 - (0x1); /* 0x31950: subs r6, r6, #0x1 */
    *(float *)r4 = s0; r4 += 4; /* 0x31952: vstmia r4!, {s0} */
    if (!z) { goto L318ec; } /* 0x31956: bne 0x318ec */
    s18 = fir_push(&fir_input, (const float *)(sp + 56), knob_curve + 513, s16); goto L319b8;
L319b8: s0 = 0x1.47ae140000000p-6f; /* 0x319b8: vldr s0, [pc, #788] */
    r0 = (uintptr_t)((uint8_t *)state + 308); /* 0x319bc: ldr r0, [pc, #0x314] */
    s2 = (s18 * s0); /* 0x319be: vmul.f32 s2, s18, s0 */
    s0 = *(float *)(r8 + (4)); /* 0x319c2: vldr s0, [r8, #4] */
    r2 = r0 - (0x20); /* 0x319c6: sub.w r2, r0, #0x20 */
    *(float *)(r8 + (8)) = s0; /* 0x319ca: vstr s0, [r8, #8] */
    *(float *)(r0 + (0)) = s2; /* 0x319ce: vstr s2, [r0] */
    s1 = *(float *)(r2 + (0)); /* 0x319d2: vldr s1, [r2] */
    s9 = *(float *)(r2 + (4)); /* 0x319d6: vldr s9, [r2, #4] */
    s5 = *(float *)(r0 + (4)); /* 0x319da: vldr s5, [r0, #4] */
    s1 = (s2 * s1); /* 0x319de: vmul.f32 s1, s2, s1 */
    s10 = *(float *)(r2 + (8)); /* 0x319e2: vldr s10, [r2, #8] */
    s4 = *(float *)(r0 + (8)); /* 0x319e6: vldr s4, [r0, #8] */
    s12 = *(float *)(r2 + (12)); /* 0x319ea: vldr s12, [r2, #12] */
    s1 = s1 + (s5 * s9); /* 0x319ee: vmla.f32 s1, s5, s9 */
    s11 = *(float *)(r0 + (12)); /* 0x319f2: vldr s11, [r0, #12] */
    r1 = r0 + (0x10); /* 0x319f6: add.w r1, r0, #0x10 */
    r3 = r0 - (0x10); /* 0x319fa: sub.w r3, r0, #0x10 */
    s0 = *(float *)(r1 + (4)); /* 0x319fe: vldr s0, [r1, #4] */
    s13 = *(float *)(r3 + (4)); /* 0x31a02: vldr s13, [r3, #4] */
    s1 = s1 + (s4 * s10); /* 0x31a06: vmla.f32 s1, s4, s10 */
    s14 = *(float *)(r3 + (8)); /* 0x31a0a: vldr s14, [r3, #8] */
    s3 = *(float *)(r1 + (8)); /* 0x31a0e: vldr s3, [r1, #8] */
    s7 = *(float *)(r1 + (12)); /* 0x31a12: vldr s7, [r1, #12] */
    s8 = *(float *)(r3 + (12)); /* 0x31a16: vldr s8, [r3, #12] */
    s6 = *(float *)(r3 + (0)); /* 0x31a1a: vldr s6, [r3] */
    s1 = s1 + (s11 * s12); /* 0x31a1e: vmla.f32 s1, s11, s12 */
    r2 = sp + (0x48); /* 0x31a22: add r2, sp, #0x48 */
    r3 = sp + (0x20); /* 0x31a24: add r3, sp, #0x20 */
    s1 = s1 - (s0 * s13); /* 0x31a26: vmls.f32 s1, s0, s13 */
    s1 = s1 - (s3 * s14); /* 0x31a2a: vmls.f32 s1, s3, s14 */
    s1 = s1 - (s7 * s8); /* 0x31a2e: vmls.f32 s1, s7, s8 */
    s18 = (s1 / s6); /* 0x31a32: vdiv.f32 s18, s1, s6 */
    *(float *)(r1 + (0)) = s18; /* 0x31a36: vstr s18, [r1] */
    *(float *)(r0 + (12)) = s4; /* 0x31a3a: vstr s4, [r0, #12] */
    *(float *)(r0 + (8)) = s5; /* 0x31a3e: vstr s5, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x31a42: vstr s2, [r0, #4] */
    *(float *)(r1 + (12)) = s3; /* 0x31a46: vstr s3, [r1, #12] */
    *(float *)(r1 + (8)) = s0; /* 0x31a4a: vstr s0, [r1, #8] */
    *(float *)(r1 + (4)) = s18; /* 0x31a4e: vstr s18, [r1, #4] */
    *(float *)(r8 + (12)) = s18; /* 0x31a52: vstr s18, [r8, #12] */
    s0 = *(float *)(r8 + (16)); /* 0x31a56: vldr s0, [r8, #16] */
    s2 = -2.000000e+00f; /* 0x31a5a: vmov.f32 s2, #-2.000000e+00 */
    s3 = -2.500000e+01f; /* 0x31a5e: vmov.f32 s3, #-2.500000e+01 */
    s4 = 0x1.0000000000000p-10f; /* 0x31a62: vldr s4, [pc, #628] */
    s5 = (s18 - s0); /* 0x31a66: vsub.f32 s5, s18, s0 */
    s6 = s0; /* 0x31a6a: vmov.f32 s6, s0 */
    *(float *)(sp + (72)) = s0; /* 0x31a6e: vstr s0, [sp, #72] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x31a72: movs r0, #0x0 */
    s1 = (s5 / s21); /* 0x31a74: vdiv.f32 s1, s5, s21 */
    s5 = s0; /* 0x31a78: vmov.f32 s5, s0 */
    s5 = s5 + (s1 * s20); /* 0x31a7c: vmla.f32 s5, s1, s20 */
    s6 = s6 + (s1 * s21); /* 0x31a80: vmla.f32 s6, s1, s21 */
    s0 = (s0 + s1); /* 0x31a84: vadd.f32 s0, s0, s1 */
    *(float *)(sp + (76)) = s0; /* 0x31a88: vstr s0, [sp, #76] */
    *(float *)(sp + (80)) = s5; /* 0x31a8c: vstr s5, [sp, #80] */
    *(float *)(sp + (84)) = s6; /* 0x31a90: vstr s6, [sp, #84] */
L31a94: r1 = r2 + (((uint32_t)r0 << 2)); /* 0x31a94: add.w r1, r2, r0, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x31a98: vldr s0, [r1] */
    r1 = to_bits(s0); /* 0x31a9c: vmov r1, s0 */
    fn = (s16 < s0); fz = (s16 == s0); fv = (s16 != s16 || s0 != s0); fc = !fn; /* 0x31aa0: vcmpe.f32 s16, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31aa4: vmrs APSR_nzcv, fpscr */
    s1 = -(s0); /* 0x31aa8: vneg.f32 s1, s0 */
    s1 = (!z && n == v) ? s1 : s0; /* 0x31aac: vselgt.f32 s1, s1, s0 */
    flags_sub(r1, 0x40000000, &n, &z, &c, &v); /* 0x31ab0: cmp.w r1, #0x40000000 */
    ; /* 0x31ab4: itt ge */
    if (n == v) { r1 = r3 + (((uint32_t)r0 << 2)); } /* 0x31ab6: addge.w r1, r3, r0, lsl #2 */
    if (n == v) { *(float *)(r1 + (0)) = s20; } /* 0x31aba: vstrge s20, [r1] */
    if (n == v) { goto L31b60; } /* 0x31abe: bge 0x31b60 */
    r1 = to_bits(s0); /* 0x31ac0: vmov r1, s0 */
    flags_sub(r1, 0xc0000000, &n, &z, &c, &v); /* 0x31ac4: cmp.w r1, #0xc0000000 */
    ; /* 0x31ac8: itt hs */
    if (c) { r1 = r3 + (((uint32_t)r0 << 2)); } /* 0x31aca: addhs.w r1, r3, r0, lsl #2 */
    if (c) { *(float *)(r1 + (0)) = s2; } /* 0x31ace: vstrhs s2, [r1] */
    if (c) { goto L31b60; } /* 0x31ad2: bhs 0x31b60 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x31ad4: vcmpe.f32 s0, #0 */
    r1 = r3 + (((uint32_t)r0 << 2)); /* 0x31ad8: add.w r1, r3, r0, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31adc: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31b20; } /* 0x31ae0: ble 0x31b20 */
    s0 = (s1 * s3); /* 0x31ae2: vmul.f32 s0, s1, s3 */
    s1 = s17; /* 0x31ae6: vmov.f32 s1, s17 */
    s1 = s1 + (s0 * s4); /* 0x31aea: vmla.f32 s1, s0, s4 */
    s0 = (s1 * s1); /* 0x31aee: vmul.f32 s0, s1, s1 */
    s0 = (s0 * s0); /* 0x31af2: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31af6: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31afa: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31afe: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b02: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b06: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b0a: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b0e: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b12: vmul.f32 s0, s0, s0 */
    s0 = (s17 - s0); /* 0x31b16: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s20); /* 0x31b1a: vmul.f32 s0, s0, s20 */
    goto L31b5c; /* 0x31b1e: b 0x31b5c */
L31b20: s1 = (s1 * s3); /* 0x31b20: vmul.f32 s1, s1, s3 */
    s0 = s17; /* 0x31b24: vmov.f32 s0, s17 */
    s0 = s0 + (s1 * s4); /* 0x31b28: vmla.f32 s0, s1, s4 */
    s0 = (s0 * s0); /* 0x31b2c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b30: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b34: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b38: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b3c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b40: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b44: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b48: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b4c: vmul.f32 s0, s0, s0 */
    s0 = (s0 * s0); /* 0x31b50: vmul.f32 s0, s0, s0 */
    s0 = (s17 - s0); /* 0x31b54: vsub.f32 s0, s17, s0 */
    s0 = (s0 * s2); /* 0x31b58: vmul.f32 s0, s0, s2 */
L31b5c: *(float *)(r1 + (0)) = s0; /* 0x31b5c: vstr s0, [r1] */
L31b60: flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x31b60: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x31b62: cmp r0, #0x4 */
    if (n != v) { goto L31a94; } /* 0x31b64: blt 0x31a94 */
    s29 = fir_push(&fir_output, (const float *)(sp + 32), knob_curve + 513, s16); goto L31bc4;
L31bc4: r1 = (uintptr_t)((uint8_t *)state + 364); /* 0x31bc4: ldr r1, [pc, #0x118] */
    *(float *)(r8 + (16)) = s18; /* 0x31bc6: vstr s18, [r8, #16] */
    r0 = r1 - (0x18); /* 0x31bca: sub.w r0, r1, #0x18 */
    *(float *)(r1 + (0)) = s29; /* 0x31bce: vstr s29, [r1] */
    s0 = *(float *)(r0 + (0)); /* 0x31bd2: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31bd6: vldr s2, [r0, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x31bda: vldr s3, [r1, #4] */
    s0 = (s29 * s0); /* 0x31bde: vmul.f32 s0, s29, s0 */
    s1 = *(float *)(r0 + (8)); /* 0x31be2: vldr s1, [r0, #8] */
    s5 = *(float *)(r1 + (8)); /* 0x31be6: vldr s5, [r1, #8] */
    r2 = r0 + (0x24); /* 0x31bea: add.w r2, r0, #0x24 */
    s0 = s0 + (s3 * s2); /* 0x31bee: vmla.f32 s0, s3, s2 */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31bf2: adds r0, #0xc */
    s2 = *(float *)(r2 + (4)); /* 0x31bf4: vldr s2, [r2, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x31bf8: vldr s4, [r0, #4] */
    s0 = s0 + (s5 * s1); /* 0x31bfc: vmla.f32 s0, s5, s1 */
    s1 = *(float *)(r2 + (8)); /* 0x31c00: vldr s1, [r2, #8] */
    s5 = *(float *)(r0 + (8)); /* 0x31c04: vldr s5, [r0, #8] */
    s0 = s0 - (s2 * s4); /* 0x31c08: vmls.f32 s0, s2, s4 */
    s4 = *(float *)(r0 + (0)); /* 0x31c0c: vldr s4, [r0] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x31c10: adds r0, #0x30 */
    s0 = s0 - (s1 * s5); /* 0x31c12: vmls.f32 s0, s1, s5 */
    s1 = (s0 / s4); /* 0x31c16: vdiv.f32 s1, s0, s4 */
    *(float *)(r2 + (0)) = s1; /* 0x31c1a: vstr s1, [r2] */
    *(float *)(r1 + (8)) = s3; /* 0x31c1e: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s29; /* 0x31c22: vstr s29, [r1, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x31c26: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x31c2a: vstr s1, [r2, #4] */
    *(float *)(r0 + (0)) = s1; /* 0x31c2e: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31c32: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x31c34: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x31c38: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31c3c: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x31c3e: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x31c42: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31c46: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31c4a: subs r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x31c4c: vmla.f32 s0, s3, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x31c50: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 108); /* 0x31c54: ldr r0, [pc, #0x8c] */
    s6 = *(float *)(r0 + (0)); /* 0x31c56: vldr s6, [r0] */
    s0 = s0 + (s4 * s5); /* 0x31c5a: vmla.f32 s0, s4, s5 */
    r0 = r1 + (0x30); /* 0x31c5e: add.w r0, r1, #0x30 */
    s2 = *(float *)(r0 + (4)); /* 0x31c62: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31c66: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 108); /* 0x31c6a: ldr r0, [pc, #0x78] */
    s0 = s0 - (s2 * s6); /* 0x31c6c: vmls.f32 s0, s2, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31c70: vldr s5, [r0, #4] */
    r0 = r1 + (0x30); /* 0x31c74: add.w r0, r1, #0x30 */
    s0 = s0 - (s4 * s5); /* 0x31c78: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x31c7c: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31c80: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31c82: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31c86: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31c8a: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31c8c: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31c90: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31c94: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x31c96: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31c9a: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x31c9c: vldr s1, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x31ca0: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31ca4: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x31ca6: vmul.f32 s1, s0, s1 */
    s2 = *(float *)(r0 + (4)); /* 0x31caa: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31cae: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31cb2: subs r0, #0xc */
    s5 = *(float *)(r0 + (8)); /* 0x31cb4: vldr s5, [r0, #8] */
    goto L31ce8; /* 0x31cb8: b 0x31ce8 */
L31ce8: s1 = s1 + (s2 * s3); /* 0x31ce8: vmla.f32 s1, s2, s3 */
    r0 = (uintptr_t)((uint8_t *)state + 116); /* 0x31cec: ldr r0, [pc, #0x1e0] */
    s6 = *(float *)(r0 + (0)); /* 0x31cee: vldr s6, [r0] */
    r0 = r1 + (0x54); /* 0x31cf2: add.w r0, r1, #0x54 */
    s1 = s1 + (s4 * s5); /* 0x31cf6: vmla.f32 s1, s4, s5 */
    s3 = *(float *)(r0 + (4)); /* 0x31cfa: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31cfe: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 116); /* 0x31d02: ldr r0, [pc, #0x1cc] */
    flags_add(r1, 0x60, &n, &z, &c, &v); r1 = r1 + (0x60); /* 0x31d04: adds r1, #0x60 */
    s1 = s1 - (s3 * s6); /* 0x31d06: vmls.f32 s1, s3, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x31d0a: vldr s5, [r0, #4] */
    r0 = r1 - (0xc); /* 0x31d0e: sub.w r0, r1, #0xc */
    s1 = s1 - (s4 * s5); /* 0x31d12: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31d16: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x31d1a: subs r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x31d1c: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31d20: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31d24: adds r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x31d26: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31d2a: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x31d2e: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x31d30: vstr s1, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x31d34: vldr s0, [r1] */
    s2 = *(float *)(r1 + (4)); /* 0x31d38: vldr s2, [r1, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x31d3c: vldr s3, [r0, #4] */
    s0 = (s1 * s0); /* 0x31d40: vmul.f32 s0, s1, s0 */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31d44: adds r0, #0xc */
    s5 = *(float *)(r1 + (8)); /* 0x31d46: vldr s5, [r1, #8] */
    r1 = r0 - (0xc); /* 0x31d4a: sub.w r1, r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x31d4e: vmla.f32 s0, s3, s2 */
    s4 = *(float *)(r1 + (8)); /* 0x31d52: vldr s4, [r1, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 124); /* 0x31d56: ldr r1, [pc, #0x17c] */
    r2 = r0 + (0x18); /* 0x31d58: add.w r2, r0, #0x18 */
    s2 = *(float *)(r0 + (4)); /* 0x31d5c: vldr s2, [r0, #4] */
    r3 = r0 + (0xc); /* 0x31d60: add.w r3, r0, #0xc */
    s6 = *(float *)(r1 + (0)); /* 0x31d64: vldr s6, [r1] */
    s0 = s0 + (s4 * s5); /* 0x31d68: vmla.f32 s0, s4, s5 */
    s4 = *(float *)(r0 + (8)); /* 0x31d6c: vldr s4, [r0, #8] */
    s5 = *(float *)(r1 + (4)); /* 0x31d70: vldr s5, [r1, #4] */
    r1 = r0 - (0xc); /* 0x31d74: sub.w r1, r0, #0xc */
    s0 = s0 - (s2 * s6); /* 0x31d78: vmls.f32 s0, s2, s6 */
    s0 = s0 - (s4 * s5); /* 0x31d7c: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x31d80: vstr s0, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x31d84: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31d88: vstr s1, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x31d8c: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x31d90: vstr s0, [r0, #4] */
    *(float *)(r2 + (0)) = s0; /* 0x31d94: vstr s0, [r2] */
    s1 = *(float *)(r3 + (0)); /* 0x31d98: vldr s1, [r3] */
    s3 = *(float *)(r3 + (4)); /* 0x31d9c: vldr s3, [r3, #4] */
    s2 = *(float *)(r2 + (4)); /* 0x31da0: vldr s2, [r2, #4] */
    s1 = (s0 * s1); /* 0x31da4: vmul.f32 s1, s0, s1 */
    s4 = *(float *)(r3 + (8)); /* 0x31da8: vldr s4, [r3, #8] */
    s6 = *(float *)(r2 + (8)); /* 0x31dac: vldr s6, [r2, #8] */
    r1 = r0 + (0x24); /* 0x31db0: add.w r1, r0, #0x24 */
    r0 = (uintptr_t)((uint8_t *)state + 132); /* 0x31db4: ldr r0, [pc, #0x120] */
    s1 = s1 + (s2 * s3); /* 0x31db6: vmla.f32 s1, s2, s3 */
    s3 = *(float *)(r1 + (4)); /* 0x31dba: vldr s3, [r1, #4] */
    s5 = *(float *)(r0 + (0)); /* 0x31dbe: vldr s5, [r0] */
    s1 = s1 + (s6 * s4); /* 0x31dc2: vmla.f32 s1, s6, s4 */
    s4 = *(float *)(r1 + (8)); /* 0x31dc6: vldr s4, [r1, #8] */
    s6 = *(float *)(r0 + (4)); /* 0x31dca: vldr s6, [r0, #4] */
    r0 = r1 + (0x18); /* 0x31dce: add.w r0, r1, #0x18 */
    r3 = r0 - (0xc); /* 0x31dd2: sub.w r3, r0, #0xc */
    s1 = s1 - (s3 * s5); /* 0x31dd6: vmls.f32 s1, s3, s5 */
    s1 = s1 - (s4 * s6); /* 0x31dda: vmls.f32 s1, s4, s6 */
    *(float *)(r1 + (0)) = s1; /* 0x31dde: vstr s1, [r1] */
    *(float *)(r2 + (8)) = s2; /* 0x31de2: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x31de6: vstr s0, [r2, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x31dea: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x31dee: vstr s1, [r1, #4] */
    *(float *)(r0 + (0)) = s1; /* 0x31df2: vstr s1, [r0] */
    s0 = *(float *)(r3 + (0)); /* 0x31df6: vldr s0, [r3] */
    s4 = *(float *)(r3 + (4)); /* 0x31dfa: vldr s4, [r3, #4] */
    s0 = (s1 * s0); /* 0x31dfe: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x31e02: vldr s3, [r0, #4] */
    s5 = *(float *)(r3 + (8)); /* 0x31e06: vldr s5, [r3, #8] */
    s2 = *(float *)(r0 + (8)); /* 0x31e0a: vldr s2, [r0, #8] */
    s0 = s0 + (s3 * s4); /* 0x31e0e: vmla.f32 s0, s3, s4 */
    r1 = (uintptr_t)((uint8_t *)state + 140); /* 0x31e12: ldr r1, [pc, #0xc8] */
    r2 = r0 + (0xc); /* 0x31e14: add.w r2, r0, #0xc */
    r3 = r0 + (0x18); /* 0x31e18: add.w r3, r0, #0x18 */
    s4 = *(float *)(r1 + (0)); /* 0x31e1c: vldr s4, [r1] */
    s0 = s0 + (s2 * s5); /* 0x31e20: vmla.f32 s0, s2, s5 */
    s2 = *(float *)(r2 + (4)); /* 0x31e24: vldr s2, [r2, #4] */
    s5 = *(float *)(r1 + (4)); /* 0x31e28: vldr s5, [r1, #4] */
    r1 = r0 + (0x24); /* 0x31e2c: add.w r1, r0, #0x24 */
    s0 = s0 - (s2 * s4); /* 0x31e30: vmls.f32 s0, s2, s4 */
    s4 = *(float *)(r2 + (8)); /* 0x31e34: vldr s4, [r2, #8] */
    s0 = s0 - (s4 * s5); /* 0x31e38: vmls.f32 s0, s4, s5 */
    *(float *)(r2 + (0)) = s0; /* 0x31e3c: vstr s0, [r2] */
    *(float *)(r0 + (8)) = s3; /* 0x31e40: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31e44: vstr s1, [r0, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x31e48: vstr s2, [r2, #8] */
    *(float *)(r2 + (4)) = s0; /* 0x31e4c: vstr s0, [r2, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x31e50: vstr s0, [r1] */
    s1 = *(float *)(r3 + (0)); /* 0x31e54: vldr s1, [r3] */
    s2 = *(float *)(r3 + (4)); /* 0x31e58: vldr s2, [r3, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x31e5c: vldr s3, [r1, #4] */
    s1 = (s0 * s1); /* 0x31e60: vmul.f32 s1, s0, s1 */
    s4 = *(float *)(r3 + (8)); /* 0x31e64: vldr s4, [r3, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 148); /* 0x31e68: ldr r2, [pc, #0x74] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x31e6a: adds r0, #0x30 */
    s1 = s1 + (s3 * s2); /* 0x31e6c: vmla.f32 s1, s3, s2 */
    s2 = *(float *)(r1 + (8)); /* 0x31e70: vldr s2, [r1, #8] */
    s5 = *(float *)(r2 + (4)); /* 0x31e74: vldr s5, [r2, #4] */
    s1 = s1 + (s2 * s4); /* 0x31e78: vmla.f32 s1, s2, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x31e7c: vldr s4, [r2] */
    s2 = *(float *)(r0 + (4)); /* 0x31e80: vldr s2, [r0, #4] */
    s1 = s1 - (s2 * s4); /* 0x31e84: vmls.f32 s1, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x31e88: vldr s4, [r0, #8] */
    s1 = s1 - (s4 * s5); /* 0x31e8c: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x31e90: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x31e94: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x31e98: vstr s0, [r1, #4] */
    s0 = 0x1.99999a0000000p-1f; /* 0x31e9c: vldr s0, [pc, #68] */
    *(float *)(r0 + (8)) = s2; /* 0x31ea0: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x31ea4: vstr s1, [r0, #4] */
    s0 = (s1 * s0); /* 0x31ea8: vmul.f32 s0, s1, s0 */
    s1 = *(float *)(r8 + (64)); /* 0x31eac: vldr s1, [r8, #64] */
    s0 = (s0 * s1); /* 0x31eb0: vmul.f32 s0, s0, s1 */
    *(float *)(r9 + (0)) = s0; /* 0x31eb4: vstr s0, [r9] */
    *(float *)(r9 + (4)) = s0; /* 0x31eb8: vstr s0, [r9, #4] */
L31ebc: flags_add(r7, 0x2, &n, &z, &c, &v); r7 = r7 + (0x2); /* 0x31ebc: adds r7, r7, #0x2 */
    flags_sub(r7, r10, &n, &z, &c, &v); /* 0x31ebe: cmp r7, r10 */
    if (n != v) { goto L314dc; } /* 0x31ec0: blt.w 0x314dc */
    ; /* 0x31ec6: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x31ecc: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
