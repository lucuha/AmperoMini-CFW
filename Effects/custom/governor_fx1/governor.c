/* C transcription of Governor. Stock FX1 SHA-256: cd75cf293740e846757a51c9bc4f60f090922c4882dca7eff7e213bafef82e29 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[224];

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
};
static const float volume_scale_and_fir[] = {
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
static const float gain_curve[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.05186e0000000p-9f,
    0x1.05186e0000000p-8f, 0x1.87a4a40000000p-8f, 0x1.05186e0000000p-7f, 0x1.465e8a0000000p-7f,
    0x1.87a4a40000000p-7f, 0x1.c8eac00000000p-7f, 0x1.05186e0000000p-6f, 0x1.25bb7c0000000p-6f,
    0x1.465e8a0000000p-6f, 0x1.6701960000000p-6f, 0x1.87a4a40000000p-6f, 0x1.a847b20000000p-6f,
    0x1.c8eac00000000p-6f, 0x1.e98dce0000000p-6f, 0x1.051a860000000p-5f, 0x1.156c0e0000000p-5f,
    0x1.25bd940000000p-5f, 0x1.360f1c0000000p-5f, 0x1.4660a20000000p-5f, 0x1.56b2280000000p-5f,
    0x1.6703b00000000p-5f, 0x1.7755360000000p-5f, 0x1.87a6be0000000p-5f, 0x1.97f8440000000p-5f,
    0x1.a849cc0000000p-5f, 0x1.b89b520000000p-5f, 0x1.c8ecd80000000p-5f, 0x1.d93e600000000p-5f,
    0x1.e98fe60000000p-5f, 0x1.f9e16e0000000p-5f, 0x1.05197a0000000p-4f, 0x1.0d423e0000000p-4f,
    0x1.156c0e0000000p-4f, 0x1.1d94d00000000p-4f, 0x1.25bd940000000p-4f, 0x1.2de6580000000p-4f,
    0x1.360f1c0000000p-4f, 0x1.3e37de0000000p-4f, 0x1.4661ae0000000p-4f, 0x1.4e8a720000000p-4f,
    0x1.56b3360000000p-4f, 0x1.5edd060000000p-4f, 0x1.6705c80000000p-4f, 0x1.6f2e8c0000000p-4f,
    0x1.77585c0000000p-4f, 0x1.7f822c0000000p-4f, 0x1.87aaf00000000p-4f, 0x1.8fd4c00000000p-4f,
    0x1.97fe8e0000000p-4f, 0x1.a0285e0000000p-4f, 0x1.a8522e0000000p-4f, 0x1.b07bfe0000000p-4f,
    0x1.b8a5ce0000000p-4f, 0x1.c0d0aa0000000p-4f, 0x1.c8fb860000000p-4f, 0x1.d125560000000p-4f,
    0x1.d950340000000p-4f, 0x1.e17c1c0000000p-4f, 0x1.e9a6f80000000p-4f, 0x1.f1d2e00000000p-4f,
    0x1.f9feca0000000p-4f, 0x1.01155a0000000p-3f, 0x1.052bd40000000p-3f, 0x1.09424e0000000p-3f,
    0x1.0d59500000000p-3f, 0x1.116fca0000000p-3f, 0x1.1587500000000p-3f, 0x1.199ed80000000p-3f,
    0x1.1db65e0000000p-3f, 0x1.21ce6c0000000p-3f, 0x1.25e67a0000000p-3f, 0x1.29ff0c0000000p-3f,
    0x1.2e18260000000p-3f, 0x1.3231c60000000p-3f, 0x1.364b660000000p-3f, 0x1.3a658c0000000p-3f,
    0x1.3e80380000000p-3f, 0x1.429bf20000000p-3f, 0x1.46b7aa0000000p-3f, 0x1.4ad3ea0000000p-3f,
    0x1.4ef0ae0000000p-3f, 0x1.530e800000000p-3f, 0x1.572cd80000000p-3f, 0x1.5b4bb60000000p-3f,
    0x1.5f6ba00000000p-3f, 0x1.638c120000000p-3f, 0x1.67ad8e0000000p-3f, 0x1.6bd0180000000p-3f,
    0x1.6ff3ae0000000p-3f, 0x1.7418500000000p-3f, 0x1.783d7a0000000p-3f, 0x1.7c64340000000p-3f,
    0x1.808c820000000p-3f, 0x1.84b5560000000p-3f, 0x1.88e0440000000p-3f, 0x1.8d0c3e0000000p-3f,
    0x1.9139ca0000000p-3f, 0x1.9568e80000000p-3f, 0x1.99999a0000000p-3f, 0x1.9dcbde0000000p-3f,
    0x1.a2003a0000000p-3f, 0x1.a636b00000000p-3f, 0x1.aa6f400000000p-3f, 0x1.aea9600000000p-3f,
    0x1.b2e6220000000p-3f, 0x1.b725800000000p-3f, 0x1.bb66fa0000000p-3f, 0x1.bfab100000000p-3f,
    0x1.c3f1c80000000p-3f, 0x1.c83b1e0000000p-3f, 0x1.cc881e0000000p-3f, 0x1.d0d7be0000000p-3f,
    0x1.d52a840000000p-3f, 0x1.d980f60000000p-3f, 0x1.ddda8c0000000p-3f, 0x1.e238540000000p-3f,
    0x1.e699420000000p-3f, 0x1.eafee60000000p-3f, 0x1.ef68380000000p-3f, 0x1.f3d6400000000p-3f,
    0x1.f8487c0000000p-3f, 0x1.fcbff40000000p-3f, 0x1.009e120000000p-2f, 0x1.02deca0000000p-2f,
    0x1.0522200000000p-2f, 0x1.0768160000000p-2f, 0x1.09b1320000000p-2f, 0x1.0bfd2e0000000p-2f,
    0x1.0e4c520000000p-2f, 0x1.109e980000000p-2f, 0x1.12f48c0000000p-2f, 0x1.154de80000000p-2f,
    0x1.17aaac0000000p-2f, 0x1.1a0b5e0000000p-2f, 0x1.1c70440000000p-2f, 0x1.1ed8d40000000p-2f,
    0x1.2145d80000000p-2f, 0x1.23b7520000000p-2f, 0x1.262d400000000p-2f, 0x1.28a7e80000000p-2f,
    0x1.2b27880000000p-2f, 0x1.2dac260000000p-2f, 0x1.3036000000000p-2f, 0x1.32c51a0000000p-2f,
    0x1.3559f60000000p-2f, 0x1.37f4dc0000000p-2f, 0x1.3a95860000000p-2f, 0x1.3d3c7a0000000p-2f,
    0x1.3fe9fa0000000p-2f, 0x1.429e0a0000000p-2f, 0x1.4558ea0000000p-2f, 0x1.481b220000000p-2f,
    0x1.4ae46c0000000p-2f, 0x1.4db5960000000p-2f, 0x1.508e580000000p-2f, 0x1.536f7e0000000p-2f,
    0x1.5658c40000000p-2f, 0x1.594ab20000000p-2f, 0x1.5c45880000000p-2f, 0x1.5f49d00000000p-2f,
    0x1.6257420000000p-2f, 0x1.656eac0000000p-2f, 0x1.68900c0000000p-2f, 0x1.6bbbe80000000p-2f,
    0x1.6ef2840000000p-2f, 0x1.7234660000000p-2f, 0x1.75814a0000000p-2f, 0x1.78da3c0000000p-2f,
    0x1.7c3efa0000000p-2f, 0x1.7fb04e0000000p-2f, 0x1.832e7c0000000p-2f, 0x1.86b9c40000000p-2f,
    0x1.8a52ac0000000p-2f, 0x1.8df9be0000000p-2f, 0x1.91aef60000000p-2f, 0x1.9573220000000p-2f,
    0x1.9946800000000p-2f, 0x1.9d299a0000000p-2f, 0x1.a11cf40000000p-2f, 0x1.a5208e0000000p-2f,
    0x1.a935760000000p-2f, 0x1.ad5bac0000000p-2f, 0x1.b193f60000000p-2f, 0x1.b5dee00000000p-2f,
    0x1.ba3ca80000000p-2f, 0x1.beae180000000p-2f, 0x1.c333760000000p-2f, 0x1.c7cd8a0000000p-2f,
    0x1.cc7c960000000p-2f, 0x1.d141640000000p-2f, 0x1.d61cbc0000000p-2f, 0x1.db0ea20000000p-2f,
    0x1.e018620000000p-2f, 0x1.e539fc0000000p-2f, 0x1.ea743a0000000p-2f, 0x1.efc82a0000000p-2f,
    0x1.f535ca0000000p-2f, 0x1.fabe6a0000000p-2f, 0x1.0031060000000p-1f, 0x1.0310fe0000000p-1f,
    0x1.05ff600000000p-1f, 0x1.08fc720000000p-1f, 0x1.0c08b80000000p-1f, 0x1.0f24520000000p-1f,
    0x1.124fec0000000p-1f, 0x1.158bc60000000p-1f, 0x1.18d8660000000p-1f, 0x1.1c35f00000000p-1f,
    0x1.1fa50a0000000p-1f, 0x1.2325f60000000p-1f, 0x1.26b95e0000000p-1f, 0x1.2a5f840000000p-1f,
    0x1.2e18ce0000000p-1f, 0x1.31e5e20000000p-1f, 0x1.35c7040000000p-1f, 0x1.39bcdc0000000p-1f,
    0x1.3dc7ac0000000p-1f, 0x1.41e83e0000000p-1f, 0x1.461ed60000000p-1f, 0x1.4a6bf80000000p-1f,
    0x1.4ed04e0000000p-1f, 0x1.534c3c0000000p-1f, 0x1.57e06a0000000p-1f, 0x1.5c8d3a0000000p-1f,
    0x1.61537a0000000p-1f, 0x1.66336a0000000p-1f, 0x1.6b2df60000000p-1f, 0x1.70435e0000000p-1f,
    0x1.7574700000000p-1f, 0x1.7ac1d20000000p-1f, 0x1.802be80000000p-1f, 0x1.85b39e0000000p-1f,
    0x1.8b59580000000p-1f, 0x1.911dde0000000p-1f, 0x1.9701da0000000p-1f, 0x1.9d05f20000000p-1f,
    0x1.a32ad00000000p-1f, 0x1.a9711a0000000p-1f, 0x1.afd9980000000p-1f, 0x1.b665160000000p-1f,
    0x1.bd143c0000000p-1f, 0x1.c3e7d20000000p-1f, 0x1.cae07e0000000p-1f, 0x1.d1ff0c0000000p-1f,
    0x1.d944680000000p-1f, 0x1.e0b1360000000p-1f, 0x1.e846620000000p-1f, 0x1.f004960000000p-1f,
    0x1.f7ecde0000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
};

static void update_tone(void)
{
    uintptr_t r0 = 0, r1 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    ; /* 0x24444: vpush {d8, d9, d10, d11, d12, d13, d14} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x24448: ldr r0, [pc, #0x3a0] */
    s5 = 0x1.2202b80000000p+0f; /* 0x2444a: vldr s5, [pc, #932] */
    s6 = 0x1.d649b80000000p-7f; /* 0x2444e: vldr s6, [pc, #932] */
    s3 = 0x1.6efebe0000000p+1f; /* 0x24452: vldr s3, [pc, #932] */
    s0 = 0x1.1638140000000p-8f; /* 0x24456: vldr s0, [pc, #932] */
    s2 = *(float *)(r0 + (32)); /* 0x2445a: vldr s2, [r0, #32] */
    s1 = *(float *)(r0 + (40)); /* 0x2445e: vldr s1, [r0, #40] */
    s17 = 0x1.4621c00000000p-8f; /* 0x24462: vldr s17, [pc, #924] */
    s16 = 0x1.9086b60000000p+1f; /* 0x24466: vldr s16, [pc, #924] */
    s10 = 0x1.be54e40000000p-7f; /* 0x2446a: vldr s10, [pc, #924] */
    s4 = 0x1.bde4c20000000p-1f; /* 0x2446e: vldr s4, [pc, #924] */
    s5 = (s2 * s5); /* 0x24472: vmul.f32 s5, s2, s5 */
    s6 = (s1 * s6); /* 0x24476: vmul.f32 s6, s1, s6 */
    s7 = (s2 * s3); /* 0x2447a: vmul.f32 s7, s2, s3 */
    s8 = (s1 * s0); /* 0x2447e: vmul.f32 s8, s1, s0 */
    s18 = 0x1.7497c60000000p-8f; /* 0x24482: vldr s18, [pc, #908] */
    s14 = 0x1.bb74620000000p-1f; /* 0x24486: vldr s14, [pc, #908] */
    s15 = 0x1.f5302e0000000p-7f; /* 0x2448a: vldr s15, [pc, #908] */
    s13 = 0x1.38c0ae0000000p+1f; /* 0x2448e: vldr s13, [pc, #908] */
    s11 = 0x1.c01e120000000p-7f; /* 0x24492: vldr s11, [pc, #908] */
    s12 = 0x1.24ef020000000p+1f; /* 0x24496: vldr s12, [pc, #908] */
    s9 = 0x1.0a598a0000000p-8f; /* 0x2449a: vldr s9, [pc, #908] */
    s3 = 0x1.6c2dbc0000000p-1f; /* 0x2449e: vldr s3, [pc, #908] */
    s5 = s5 - (s1 * s17); /* 0x244a2: vmls.f32 s5, s1, s17 */
    s6 = s6 - (s2 * s16); /* 0x244a6: vmls.f32 s6, s2, s16 */
    s7 = s7 - (s1 * s10); /* 0x244aa: vmls.f32 s7, s1, s10 */
    s8 = s8 - (s2 * s4); /* 0x244ae: vmls.f32 s8, s2, s4 */
    s0 = *(float *)(r0 + (48)); /* 0x244b2: vldr s0, [r0, #48] */
    s17 = 0x1.f9a5080000000p-3f; /* 0x244b6: vldr s17, [pc, #888] */
    s16 = 0x1.5f50480000000p-1f; /* 0x244ba: vldr s16, [pc, #888] */
    s10 = 0x1.44261a0000000p-1f; /* 0x244be: vldr s10, [pc, #888] */
    s4 = 0x1.8cfc4c0000000p-3f; /* 0x244c2: vldr s4, [pc, #888] */
    s5 = s5 + (s0 * s18); /* 0x244c6: vmla.f32 s5, s0, s18 */
    s6 = s6 - (s0 * s15); /* 0x244ca: vmls.f32 s6, s0, s15 */
    s7 = s7 + (s0 * s11); /* 0x244ce: vmla.f32 s7, s0, s11 */
    s8 = s8 - (s0 * s9); /* 0x244d2: vmls.f32 s8, s0, s9 */
    s14 = (s2 * s14); /* 0x244d6: vmul.f32 s14, s2, s14 */
    s13 = (s2 * s13); /* 0x244da: vmul.f32 s13, s2, s13 */
    s12 = (s2 * s12); /* 0x244de: vmul.f32 s12, s2, s12 */
    s3 = (s2 * s3); /* 0x244e2: vmul.f32 s3, s2, s3 */
    s15 = 0x1.2015fe0000000p-9f; /* 0x244e6: vldr s15, [pc, #856] */
    s11 = 0x1.a407ee0000000p-8f; /* 0x244ea: vldr s11, [pc, #856] */
    s9 = 0x1.95c2a80000000p-8f; /* 0x244ee: vldr s9, [pc, #856] */
    s19 = 0x1.038b7a0000000p-9f; /* 0x244f2: vldr s19, [pc, #856] */
    s5 = s5 + (s14 * s1); /* 0x244f6: vmla.f32 s5, s14, s1 */
    s6 = s6 - (s13 * s1); /* 0x244fa: vmls.f32 s6, s13, s1 */
    s7 = s7 + (s12 * s1); /* 0x244fe: vmla.f32 s7, s12, s1 */
    s8 = s8 - (s3 * s1); /* 0x24502: vmls.f32 s8, s3, s1 */
    s21 = (s2 * s17); /* 0x24506: vmul.f32 s21, s2, s17 */
    s20 = (s2 * s16); /* 0x2450a: vmul.f32 s20, s2, s16 */
    s10 = (s2 * s10); /* 0x2450e: vmul.f32 s10, s2, s10 */
    s4 = (s2 * s4); /* 0x24512: vmul.f32 s4, s2, s4 */
    s12 = 0x1.6948640000000p-6f; /* 0x24516: vldr s12, [pc, #824] */
    s14 = 0x1.0e56040000000p-4f; /* 0x2451a: vldr s14, [pc, #824] */
    s13 = 0x1.2ff8d60000000p-6f; /* 0x2451e: vldr s13, [pc, #824] */
    s18 = 0x1.c998a80000000p-3f; /* 0x24522: vldr s18, [pc, #824] */
    s17 = 0x1.53add80000000p-1f; /* 0x24526: vldr s17, [pc, #824] */
    s16 = 0x1.5029320000000p-1f; /* 0x2452a: vldr s16, [pc, #824] */
    s3 = 0x1.bb86100000000p-3f; /* 0x2452e: vldr s3, [pc, #824] */
    s5 = s5 + (s21 * s0); /* 0x24532: vmla.f32 s5, s21, s0 */
    s6 = s6 - (s20 * s0); /* 0x24536: vmls.f32 s6, s20, s0 */
    s7 = s7 + (s10 * s0); /* 0x2453a: vmla.f32 s7, s10, s0 */
    s8 = s8 - (s4 * s0); /* 0x2453e: vmls.f32 s8, s4, s0 */
    s15 = (s1 * s15); /* 0x24542: vmul.f32 s15, s1, s15 */
    s11 = (s1 * s11); /* 0x24546: vmul.f32 s11, s1, s11 */
    s9 = (s1 * s9); /* 0x2454a: vmul.f32 s9, s1, s9 */
    s19 = (s1 * s19); /* 0x2454e: vmul.f32 s19, s1, s19 */
    s10 = 0x1.8defa80000000p-5f; /* 0x24552: vldr s10, [pc, #792] */
    s21 = 0x1.931c860000000p-10f; /* 0x24556: vldr s21, [pc, #792] */
    s23 = 0x1.383d9a0000000p-8f; /* 0x2455a: vldr s23, [pc, #792] */
    s25 = 0x1.4225da0000000p-8f; /* 0x2455e: vldr s25, [pc, #792] */
    s4 = 0x1.babd700000000p-10f; /* 0x24562: vldr s4, [pc, #792] */
    s20 = (s2 * s18); /* 0x24566: vmul.f32 s20, s2, s18 */
    s18 = (s2 * s17); /* 0x2456a: vmul.f32 s18, s2, s17 */
    s17 = (s2 * s16); /* 0x2456e: vmul.f32 s17, s2, s16 */
    s5 = s5 - (s15 * s0); /* 0x24572: vmls.f32 s5, s15, s0 */
    s6 = s6 + (s11 * s0); /* 0x24576: vmla.f32 s6, s11, s0 */
    s7 = s7 - (s9 * s0); /* 0x2457a: vmls.f32 s7, s9, s0 */
    s8 = s8 + (s19 * s0); /* 0x2457e: vmla.f32 s8, s19, s0 */
    s16 = (s2 * s3); /* 0x24582: vmul.f32 s16, s2, s3 */
    s3 = (s0 * s0); /* 0x24586: vmul.f32 s3, s0, s0 */
    s15 = 0x1.35806a0000000p-6f; /* 0x2458a: vldr s15, [pc, #756] */
    s19 = 0x1.e8d6ee0000000p-7f; /* 0x2458e: vldr s19, [pc, #756] */
    s22 = 0x1.94dec20000000p-9f; /* 0x24592: vldr s22, [pc, #756] */
    s24 = 0x1.18f6000000000p-7f; /* 0x24596: vldr s24, [pc, #756] */
    s26 = 0x1.0244f00000000p-7f; /* 0x2459a: vldr s26, [pc, #756] */
    s28 = 0x1.3a1a7a0000000p-9f; /* 0x2459e: vldr s28, [pc, #756] */
    s5 = s5 - (s20 * s3); /* 0x245a2: vmls.f32 s5, s20, s3 */
    s6 = s6 + (s18 * s3); /* 0x245a6: vmla.f32 s6, s18, s3 */
    s7 = s7 - (s17 * s3); /* 0x245aa: vmls.f32 s7, s17, s3 */
    s8 = s8 + (s16 * s3); /* 0x245ae: vmla.f32 s8, s16, s3 */
    s27 = (s1 * s4); /* 0x245b2: vmul.f32 s27, s1, s4 */
    s9 = (s2 * s12); /* 0x245b6: vmul.f32 s9, s2, s12 */
    s10 = (s1 * s10); /* 0x245ba: vmul.f32 s10, s1, s10 */
    s11 = (s2 * s13); /* 0x245be: vmul.f32 s11, s2, s13 */
    s21 = (s1 * s21); /* 0x245c2: vmul.f32 s21, s1, s21 */
    s23 = (s1 * s23); /* 0x245c6: vmul.f32 s23, s1, s23 */
    s25 = (s1 * s25); /* 0x245ca: vmul.f32 s25, s1, s25 */
    s4 = (s1 * s1); /* 0x245ce: vmul.f32 s4, s1, s1 */
    s14 = (s1 * s14); /* 0x245d2: vmul.f32 s14, s1, s14 */
    s16 = 0x1.7977900000000p-6f; /* 0x245d6: vldr s16, [pc, #704] */
    s17 = 0x1.ae7a1c0000000p-5f; /* 0x245da: vldr s17, [pc, #704] */
    s18 = 0x1.0a14cc0000000p-4f; /* 0x245de: vldr s18, [pc, #704] */
    s20 = 0x1.57b14c0000000p-6f; /* 0x245e2: vldr s20, [pc, #704] */
    s9 = s9 + (s1 * s15); /* 0x245e6: vmla.f32 s9, s1, s15 */
    s10 = s10 - (s2 * s12); /* 0x245ea: vmls.f32 s10, s2, s12 */
    s11 = s11 - (s1 * s19); /* 0x245ee: vmls.f32 s11, s1, s19 */
    s5 = s5 + (s21 * s3); /* 0x245f2: vmla.f32 s5, s21, s3 */
    s6 = s6 - (s23 * s3); /* 0x245f6: vmls.f32 s6, s23, s3 */
    s7 = s7 + (s25 * s3); /* 0x245fa: vmla.f32 s7, s25, s3 */
    s8 = s8 - (s27 * s3); /* 0x245fe: vmls.f32 s8, s27, s3 */
    s15 = (s4 * s22); /* 0x24602: vmul.f32 s15, s4, s22 */
    s19 = (s4 * s24); /* 0x24606: vmul.f32 s19, s4, s24 */
    s12 = (s14 * s0); /* 0x2460a: vmul.f32 s12, s14, s0 */
    s22 = (s4 * s26); /* 0x2460e: vmul.f32 s22, s4, s26 */
    s24 = (s4 * s28); /* 0x24612: vmul.f32 s24, s4, s28 */
    s25 = 0x1.aec2a20000000p-1f; /* 0x24616: vldr s25, [pc, #656] */
    s26 = 0x1.12865c0000000p-4f; /* 0x2461a: vldr s26, [pc, #656] */
    s27 = 0x1.2ff4ec0000000p+1f; /* 0x2461e: vldr s27, [pc, #656] */
    s28 = 0x1.1cd7e00000000p+1f; /* 0x24622: vldr s28, [pc, #656] */
    s29 = 0x1.624e6e0000000p-1f; /* 0x24626: vldr s29, [pc, #656] */
    s21 = 0x1.38312a0000000p-6f; /* 0x2462a: vldr s21, [pc, #656] */
    s23 = 0x1.b85b160000000p-5f; /* 0x2462e: vldr s23, [pc, #656] */
    s12 = s12 - (s1 * s17); /* 0x24632: vmls.f32 s12, s1, s17 */
    s17 = 0x1.9c735e0000000p-5f; /* 0x24636: vldr s17, [pc, #652] */
    s9 = s9 + (s0 * s16); /* 0x2463a: vmla.f32 s9, s0, s16 */
    s16 = 0x1.0061ba0000000p-6f; /* 0x2463e: vldr s16, [pc, #648] */
    s10 = s10 + (s0 * s18); /* 0x24642: vmla.f32 s10, s0, s18 */
    s11 = s11 - (s0 * s20); /* 0x24646: vmls.f32 s11, s0, s20 */
    s5 = s5 - (s15 * s0); /* 0x2464a: vmls.f32 s5, s15, s0 */
    s6 = s6 + (s19 * s0); /* 0x2464e: vmla.f32 s6, s19, s0 */
    s7 = s7 - (s22 * s0); /* 0x24652: vmls.f32 s7, s22, s0 */
    s8 = s8 + (s24 * s0); /* 0x24656: vmla.f32 s8, s24, s0 */
    s15 = 0x1.6872b00000000p-6f; /* 0x2465a: vldr s15, [pc, #624] */
    s20 = 3.000000e+00f; /* 0x2465e: vmov.f32 s20, #3.000000e+00 */
    s18 = 0x1.a6ecfa0000000p-9f; /* 0x24662: vldr s18, [pc, #620] */
    s22 = 0x1.1f8cc20000000p-3f; /* 0x24666: vldr s22, [pc, #620] */
    s19 = 0x1.2c5f980000000p-3f; /* 0x2466a: vldr s19, [pc, #620] */
    s25 = (s2 * s25); /* 0x2466e: vmul.f32 s25, s2, s25 */
    s27 = (s2 * s27); /* 0x24672: vmul.f32 s27, s2, s27 */
    s28 = (s2 * s28); /* 0x24676: vmul.f32 s28, s2, s28 */
    s29 = (s2 * s29); /* 0x2467a: vmul.f32 s29, s2, s29 */
    s24 = 0x1.3d31ba0000000p-7f; /* 0x2467e: vldr s24, [pc, #604] */
    s12 = s12 - (s0 * s26); /* 0x24682: vmls.f32 s12, s0, s26 */
    s26 = 0x1.8f179c0000000p-2f; /* 0x24686: vldr s26, [pc, #600] */
    s5 = s5 - (s4 * s21); /* 0x2468a: vmls.f32 s5, s4, s21 */
    s21 = 0x1.c28f5c0000000p-2f; /* 0x2468e: vldr s21, [pc, #596] */
    s6 = s6 + (s4 * s23); /* 0x24692: vmla.f32 s6, s4, s23 */
    s23 = 0x1.6edc1a0000000p-2f; /* 0x24696: vldr s23, [pc, #592] */
    s7 = s7 - (s4 * s17); /* 0x2469a: vmls.f32 s7, s4, s17 */
    s17 = 0x1.be2b800000000p-4f; /* 0x2469e: vldr s17, [pc, #588] */
    s8 = s8 + (s4 * s16); /* 0x246a2: vmla.f32 s8, s4, s16 */
    s16 = (s2 * s22); /* 0x246a6: vmul.f32 s16, s2, s22 */
    s22 = (s2 * s26); /* 0x246aa: vmul.f32 s22, s2, s26 */
    s23 = (s2 * s23); /* 0x246ae: vmul.f32 s23, s2, s23 */
    s17 = (s2 * s17); /* 0x246b2: vmul.f32 s17, s2, s17 */
    s26 = 0x1.511fea0000000p-8f; /* 0x246b6: vldr s26, [pc, #568] */
    s9 = s9 + (s25 * s1); /* 0x246ba: vmla.f32 s9, s25, s1 */
    s25 = 0x1.e5a3f40000000p-7f; /* 0x246be: vldr s25, [pc, #564] */
    s10 = s10 + (s28 * s1); /* 0x246c2: vmla.f32 s10, s28, s1 */
    s28 = 0x1.d1d3880000000p-7f; /* 0x246c6: vldr s28, [pc, #560] */
    s11 = s11 - (s29 * s1); /* 0x246ca: vmls.f32 s11, s29, s1 */
    s29 = 0x1.297ef20000000p-8f; /* 0x246ce: vldr s29, [pc, #556] */
    s12 = s12 - (s27 * s1); /* 0x246d2: vmls.f32 s12, s27, s1 */
    s5 = s5 - (s3 * s26); /* 0x246d6: vmls.f32 s5, s3, s26 */
    s6 = s6 + (s3 * s25); /* 0x246da: vmla.f32 s6, s3, s25 */
    s7 = s7 - (s3 * s28); /* 0x246de: vmls.f32 s7, s3, s28 */
    s8 = s8 + (s3 * s29); /* 0x246e2: vmla.f32 s8, s3, s29 */
    s20 = (s2 * s20); /* 0x246e6: vmul.f32 s20, s2, s20 */
    s18 = (s4 * s18); /* 0x246ea: vmul.f32 s18, s4, s18 */
    s24 = (s4 * s24); /* 0x246ee: vmul.f32 s24, s4, s24 */
    s9 = s9 + (s2 * s0); /* 0x246f2: vmla.f32 s9, s2, s0 */
    s10 = s10 + (s20 * s0); /* 0x246f6: vmla.f32 s10, s20, s0 */
    s11 = s11 - (s2 * s0); /* 0x246fa: vmls.f32 s11, s2, s0 */
    s12 = s12 - (s20 * s0); /* 0x246fe: vmls.f32 s12, s20, s0 */
    s5 = s5 + (s18 * s3); /* 0x24702: vmla.f32 s5, s18, s3 */
    s6 = s6 - (s24 * s3); /* 0x24706: vmls.f32 s6, s24, s3 */
    s7 = s7 + (s24 * s3); /* 0x2470a: vmla.f32 s7, s24, s3 */
    s8 = s8 - (s18 * s3); /* 0x2470e: vmls.f32 s8, s18, s3 */
    s19 = (s2 * s19); /* 0x24712: vmul.f32 s19, s2, s19 */
    s21 = (s2 * s21); /* 0x24716: vmul.f32 s21, s2, s21 */
    s15 = (s1 * s15); /* 0x2471a: vmul.f32 s15, s1, s15 */
    s16 = (s16 * s1); /* 0x2471e: vmul.f32 s16, s16, s1 */
    s22 = (s22 * s1); /* 0x24722: vmul.f32 s22, s22, s1 */
    s23 = (s23 * s1); /* 0x24726: vmul.f32 s23, s23, s1 */
    s17 = (s17 * s1); /* 0x2472a: vmul.f32 s17, s17, s1 */
    s18 = 0x1.fcafae0000000p-12f; /* 0x2472e: vldr s18, [pc, #464] */
    s20 = 0x1.abfe1e0000000p-12f; /* 0x24732: vldr s20, [pc, #464] */
    s9 = s9 - (s15 * s0); /* 0x24736: vmls.f32 s9, s15, s0 */
    s10 = s10 - (s14 * s0); /* 0x2473a: vmls.f32 s10, s14, s0 */
    s11 = s11 + (s15 * s0); /* 0x2473e: vmla.f32 s11, s15, s0 */
    s12 = s12 - (s2 * s13); /* 0x24742: vmls.f32 s12, s2, s13 */
    s5 = s5 + (s16 * s0); /* 0x24746: vmla.f32 s5, s16, s0 */
    s6 = s6 - (s22 * s0); /* 0x2474a: vmls.f32 s6, s22, s0 */
    s7 = s7 + (s23 * s0); /* 0x2474e: vmla.f32 s7, s23, s0 */
    s8 = s8 - (s17 * s0); /* 0x24752: vmls.f32 s8, s17, s0 */
    s15 = 0x1.2f41560000000p-6f; /* 0x24756: vldr s15, [pc, #432] */
    s2 = 0x1.abf89c0000000p-5f; /* 0x2475a: vldr s2, [pc, #432] */
    s14 = 0x1.910f2c0000000p-5f; /* 0x2475e: vldr s14, [pc, #432] */
    s13 = 0x1.f2dd020000000p-7f; /* 0x24762: vldr s13, [pc, #432] */
    s9 = s9 - (s4 * s15); /* 0x24766: vmls.f32 s9, s4, s15 */
    s0 = (s19 * s1); /* 0x2476a: vmul.f32 s0, s19, s1 */
    s1 = (s21 * s1); /* 0x2476e: vmul.f32 s1, s21, s1 */
    s15 = 0x1.ab38680000000p-6f; /* 0x24772: vldr s15, [pc, #420] */
    s10 = s10 - (s4 * s14); /* 0x24776: vmls.f32 s10, s4, s14 */
    s14 = 0x1.1daf7c0000000p-4f; /* 0x2477a: vldr s14, [pc, #416] */
    s11 = s11 + (s4 * s13); /* 0x2477e: vmla.f32 s11, s4, s13 */
    s13 = 0x1.fb50be0000000p-5f; /* 0x24782: vldr s13, [pc, #412] */
    s12 = s12 + (s4 * s2); /* 0x24786: vmla.f32 s12, s4, s2 */
    s2 = 0x1.2afdb00000000p-6f; /* 0x2478a: vldr s2, [pc, #408] */
    s5 = s5 - (s0 * s3); /* 0x2478e: vmls.f32 s5, s0, s3 */
    s6 = s6 + (s1 * s3); /* 0x24792: vmla.f32 s6, s1, s3 */
    s7 = s7 - (s1 * s3); /* 0x24796: vmls.f32 s7, s1, s3 */
    s8 = s8 + (s0 * s3); /* 0x2479a: vmla.f32 s8, s0, s3 */
    r0 = (uintptr_t)((uint8_t *)state + 268); /* 0x2479e: ldr r0, [pc, #0x188] */
    s0 = (s9 + s18); /* 0x247a0: vadd.f32 s0, s9, s18 */
    s1 = (s10 - s18); /* 0x247a4: vsub.f32 s1, s10, s18 */
    s3 = (s11 + s20); /* 0x247a8: vadd.f32 s3, s11, s20 */
    s4 = (s12 - s20); /* 0x247ac: vsub.f32 s4, s12, s20 */
    s5 = (s5 + s15); /* 0x247b0: vadd.f32 s5, s5, s15 */
    s6 = (s6 - s14); /* 0x247b4: vsub.f32 s6, s6, s14 */
    s7 = (s7 + s13); /* 0x247b8: vadd.f32 s7, s7, s13 */
    s2 = (s8 - s2); /* 0x247bc: vsub.f32 s2, s8, s2 */
    r1 = r0 + (0x10); /* 0x247c0: add.w r1, r0, #0x10 */
    *(float *)(r0 + (0)) = s0; /* 0x247c4: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x247c8: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x247cc: vstr s1, [r0, #8] */
    *(float *)(r0 + (12)) = s3; /* 0x247d0: vstr s3, [r0, #12] */
    *(float *)(r1 + (0)) = s5; /* 0x247d4: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s6; /* 0x247d8: vstr s6, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x247dc: vstr s7, [r1, #8] */
    *(float *)(r1 + (12)) = s2; /* 0x247e0: vstr s2, [r1, #12] */
    ; /* 0x247e4: vpop {d8, d9, d10, d11, d12, d13, d14} */
    return; /* 0x247e8: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0;
    float s0 = 0, s1 = 0, s16 = 0, s17 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23a84: push {r4, r5, r6, lr} */
    r3 = (uintptr_t)((const uint8_t *)gain_curve + 0); /* 0x23a86: ldr r3, [pc, #0x1cc] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x23a88: ldr r1, [pc, #0x1cc] */
    r2 = (uintptr_t)((const uint8_t *)volume_scale_and_fir + 0); /* 0x23a8a: ldr r2, [pc, #0x1d0] */
    ; /* 0x23a8c: vpush {d8} */
    r12 = *(uint16_t *)(r0 + (0)); /* 0x23a90: ldrh.w r12, [r0] */
    s17 = 0x0.0p+0f; /* 0x23a94: vldr s17, [pc, #456] */
    r5 = (uintptr_t)((uint8_t *)state + 76); /* 0x23a98: ldr r5, [pc, #0x1c8] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23a9a: movs r4, #0x0 */
    r12 = r3 + (((uint32_t)r12 << 2)); /* 0x23a9c: add.w r12, r3, r12, lsl #2 */
    s16 = *(float *)(r12 + (0)); /* 0x23aa0: vldr s16, [r12] */
    *(float *)(r1 + (16)) = s16; /* 0x23aa4: vstr s16, [r1, #16] */
    r12 = *(uint16_t *)(r0 + (0x2)); /* 0x23aa8: ldrh.w r12, [r0, #0x2] */
    r3 = r3 + (((uint32_t)r12 << 2)); /* 0x23aac: add.w r3, r3, r12, lsl #2 */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23ab0: ldr.w r12, [pc, #0x1b4] */
    s0 = *(float *)(r3 + (0)); /* 0x23ab4: vldr s0, [r3] */
    *(float *)(r1 + (24)) = s0; /* 0x23ab8: vstr s0, [r1, #24] */
    r3 = *(uint16_t *)(r0 + (0x4)); /* 0x23abc: ldrh r3, [r0, #0x4] */
    r3 = r12 + (((uint32_t)r3 << 2)); /* 0x23abe: add.w r3, r12, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x23ac2: vldr s0, [r3] */
    *(float *)(r1 + (32)) = s0; /* 0x23ac6: vstr s0, [r1, #32] */
    r3 = *(uint16_t *)(r0 + (0x6)); /* 0x23aca: ldrh r3, [r0, #0x6] */
    s1 = *(float *)(r2 + (0)); /* 0x23acc: vldr s1, [r2] */
    s0 = from_bits(r3); /* 0x23ad0: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x23ad4: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23ad8: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (40)) = s0; /* 0x23adc: vstr s0, [r1, #40] */
    r0 = *(uint16_t *)(r0 + (0x8)); /* 0x23ae0: ldrh r0, [r0, #0x8] */
    s0 = from_bits(r0); /* 0x23ae2: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x23ae6: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23aea: vmul.f32 s0, s0, s1 */
    *(float *)(r1 + (48)) = s0; /* 0x23aee: vstr s0, [r1, #48] */
    *(float *)(r1 + (4)) = s17; /* 0x23af2: vstr s17, [r1, #4] */
    *(float *)(r1 + (8)) = s17; /* 0x23af6: vstr s17, [r1, #8] */
    *(AliasWord *)(r5 + (0x18)) = r4; /* 0x23afa: str r4, [r5, #0x18] */
    *(AliasWord *)(r5 + (0x1c)) = r4; /* 0x23afc: str r4, [r5, #0x1c] */
    *(AliasWord *)(r5 + (0x20)) = r4; /* 0x23afe: str r4, [r5, #0x20] */
    *(AliasWord *)(r5 + (0x24)) = r4; /* 0x23b00: str r4, [r5, #0x24] */
    *(AliasWord *)(r5 + (0x28)) = r4; /* 0x23b02: str r4, [r5, #0x28] */
    *(AliasWord *)(r5 + (0x2c)) = r4; /* 0x23b04: str r4, [r5, #0x2c] */
    *(AliasWord *)(r5 + (0x48)) = r4; /* 0x23b06: str r4, [r5, #0x48] */
    *(AliasWord *)(r5 + (0x4c)) = r4; /* 0x23b08: str r4, [r5, #0x4c] */
    *(AliasWord *)(r5 + (0x50)) = r4; /* 0x23b0a: str r4, [r5, #0x50] */
    *(AliasWord *)(r5 + (0x54)) = r4; /* 0x23b0c: str r4, [r5, #0x54] */
    *(AliasWord *)(r5 + (0x58)) = r4; /* 0x23b0e: str r4, [r5, #0x58] */
    *(AliasWord *)(r5 + (0x5c)) = r4; /* 0x23b10: str r4, [r5, #0x5c] */
    *(AliasWord *)(r5 + (0x60)) = r4; /* 0x23b12: str r4, [r5, #0x60] */
    *(AliasWord *)(r5 + (0x64)) = r4; /* 0x23b14: str r4, [r5, #0x64] */
    *(AliasWord *)(r5 + (0x68)) = r4; /* 0x23b16: str r4, [r5, #0x68] */
    *(AliasWord *)(r5 + (0x6c)) = r4; /* 0x23b18: str r4, [r5, #0x6c] */
    *(AliasWord *)(r5 + (0x70)) = r4; /* 0x23b1a: str r4, [r5, #0x70] */
    *(AliasWord *)(r5 + (0x74)) = r4; /* 0x23b1c: str r4, [r5, #0x74] */
    *(AliasWord *)(r5 + (0x78)) = r4; /* 0x23b1e: str r4, [r5, #0x78] */
    *(AliasWord *)(r5 + (0x7c)) = r4; /* 0x23b20: str r4, [r5, #0x7c] */
    *(AliasWord *)(r5 + (0x80)) = r4; /* 0x23b22: str.w r4, [r5, #0x80] */
    *(AliasWord *)(r5 + (0x84)) = r4; /* 0x23b26: str.w r4, [r5, #0x84] */
    *(AliasWord *)(r5 + (0x88)) = r4; /* 0x23b2a: str.w r4, [r5, #0x88] */
    *(AliasWord *)(r5 + (0x8c)) = r4; /* 0x23b2e: str.w r4, [r5, #0x8c] */
    *(AliasWord *)(r5 + (0x90)) = r4; /* 0x23b32: str.w r4, [r5, #0x90] */
    *(AliasWord *)(r5 + (0x94)) = r4; /* 0x23b36: str.w r4, [r5, #0x94] */
    *(AliasWord *)(r5 + (0x98)) = r4; /* 0x23b3a: str.w r4, [r5, #0x98] */
    *(AliasWord *)(r5 + (0x9c)) = r4; /* 0x23b3e: str.w r4, [r5, #0x9c] */
    *(AliasWord *)(r5 + (0xa0)) = r4; /* 0x23b42: str.w r4, [r5, #0xa0] */
    *(AliasWord *)(r5 + (0xa4)) = r4; /* 0x23b46: str.w r4, [r5, #0xa4] */
    *(AliasWord *)(r5 + (0xa8)) = r4; /* 0x23b4a: str.w r4, [r5, #0xa8] */
    *(AliasWord *)(r5 + (0xac)) = r4; /* 0x23b4e: str.w r4, [r5, #0xac] */
    *(AliasWord *)(r5 + (0xb0)) = r4; /* 0x23b52: str.w r4, [r5, #0xb0] */
    *(AliasWord *)(r5 + (0xb4)) = r4; /* 0x23b56: str.w r4, [r5, #0xb4] */
    *(AliasWord *)(r5 + (0xb8)) = r4; /* 0x23b5a: str.w r4, [r5, #0xb8] */
    *(AliasWord *)(r5 + (0xbc)) = r4; /* 0x23b5e: str.w r4, [r5, #0xbc] */
    *(AliasWord *)(r1 + (0x3c)) = r4; /* 0x23b62: str r4, [r1, #0x3c] */
    *(AliasWord *)(r1 + (0x40)) = r4; /* 0x23b64: str r4, [r1, #0x40] */
    *(AliasWord *)(r1 + (0x44)) = r4; /* 0x23b66: str r4, [r1, #0x44] */
    *(AliasWord *)(r1 + (0x48)) = r4; /* 0x23b68: str r4, [r1, #0x48] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23b6a: movs r1, #0xa0 */
    r0 = r5 + (0x100); /* 0x23b6c: add.w r0, r5, #0x100 */
    memset((void*)r0, 0, r1); /* 0x23b70: bl 0x2392c */
    s2 = 0x1.e3bfc20000000p-1f; /* 0x23b74: vldr s2, [pc, #244] */
    s3 = 0x1.4ebbba0000000p+5f; /* 0x23b78: vldr s3, [pc, #252] */
    *(AliasWord *)(r5 + (0xe0)) = r4; /* 0x23b7c: str.w r4, [r5, #0xe0] */
    r0 = r5; /* 0x23b80: mov r0, r5 */
    s0 = 0x1.b454fc0000000p-1f; /* 0x23b82: vldr s0, [pc, #248] */
    s5 = s2; /* 0x23b86: vmov.f32 s5, s2 */
    *(AliasWord *)(r5 + (0xe4)) = r4; /* 0x23b8a: str.w r4, [r5, #0xe4] */
    r1 = r0 + (0xc); /* 0x23b8e: add.w r1, r0, #0xc */
    s4 = 0x1.e6e82a0000000p+0f; /* 0x23b92: vldr s4, [pc, #220] */
    s1 = 0x1.7b562e0000000p-4f; /* 0x23b96: vldr s1, [pc, #220] */
    *(AliasWord *)(r5 + (0xe8)) = r4; /* 0x23b9a: str.w r4, [r5, #0xe8] */
    s7 = -0x1.3f847a0000000p+5f; /* 0x23b9e: vldr s7, [pc, #224] */
    s5 = s5 + (s16 * s3); /* 0x23ba2: vmla.f32 s5, s16, s3 */
    *(AliasWord *)(r5 + (0xec)) = r4; /* 0x23ba6: str.w r4, [r5, #0xec] */
    s3 = s0; /* 0x23baa: vmov.f32 s3, s0 */
    *(AliasWord *)(r5 + (0xf0)) = r4; /* 0x23bae: str.w r4, [r5, #0xf0] */
    s1 = s1 - (s16 * s4); /* 0x23bb2: vmls.f32 s1, s16, s4 */
    *(AliasWord *)(r5 + (0xf4)) = r4; /* 0x23bb6: str.w r4, [r5, #0xf4] */
    s3 = -s3 + (s16 * s7); /* 0x23bba: vnmls.f32 s3, s16, s7 */
    *(AliasWord *)(r5 + (0xf8)) = r4; /* 0x23bbe: str.w r4, [r5, #0xf8] */
    *(AliasWord *)(r5 + (0xfc)) = r4; /* 0x23bc2: str.w r4, [r5, #0xfc] */
    *(float *)(r0 + (0)) = s5; /* 0x23bc6: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23bca: vstr s1, [r0, #4] */
    s6 = 0x1.cdd0520000000p-1f; /* 0x23bce: vldr s6, [pc, #180] */
    s2 = (s16 + s2); /* 0x23bd2: vadd.f32 s2, s16, s2 */
    *(float *)(r0 + (8)) = s3; /* 0x23bd6: vstr s3, [r0, #8] */
    s0 = -s0 + (s16 * s6); /* 0x23bda: vnmls.f32 s0, s16, s6 */
    *(float *)(r1 + (0)) = s2; /* 0x23bde: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x23be2: vstr s1, [r1, #4] */
    s5 = 0x1.dbee240000000p+0f; /* 0x23be6: vldr s5, [pc, #160] */
    s1 = 0x1.05bb5e0000000p+1f; /* 0x23bea: vldr s1, [pc, #160] */
    *(float *)(r1 + (8)) = s0; /* 0x23bee: vstr s0, [r1, #8] */
    s4 = 0x1.1a05ae0000000p+0f; /* 0x23bf2: vldr s4, [pc, #156] */
    s6 = 0x1.b7dc4a0000000p-1f; /* 0x23bf6: vldr s6, [pc, #156] */
    s0 = 0x1.e31f040000000p-1f; /* 0x23bfa: vldr s0, [pc, #156] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x23bfe: adds r0, #0x30 */
    s2 = 0x1.ea8c700000000p-2f; /* 0x23c00: vldr s2, [pc, #152] */
    s1 = s1 - (s16 * s5); /* 0x23c04: vmls.f32 s1, s16, s5 */
    s3 = -0x1.ea8c700000000p-2f; /* 0x23c08: vldr s3, [pc, #148] */
    s0 = -s0 + (s16 * s6); /* 0x23c0c: vnmls.f32 s0, s16, s6 */
    s4 = (s16 - s4); /* 0x23c10: vsub.f32 s4, s16, s4 */
    *(float *)(r0 + (0)) = s2; /* 0x23c14: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s17; /* 0x23c18: vstr s17, [r0, #4] */
    r1 = r0 + (0xc); /* 0x23c1c: add.w r1, r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x23c20: vstr s3, [r0, #8] */
    *(float *)(r1 + (0)) = s4; /* 0x23c24: vstr s4, [r1] */
    *(float *)(r1 + (4)) = s1; /* 0x23c28: vstr s1, [r1, #4] */
    *(float *)(r1 + (8)) = s0; /* 0x23c2c: vstr s0, [r1, #8] */
    update_tone(); /* 0x23c30: bl 0x24444 */
    r0 = (uintptr_t)((uint8_t *)state + 52); /* 0x23c34: ldr r0, [pc, #0x6c] */
    s0 = 0x1.c75f700000000p-1f; /* 0x23c36: vldr s0, [pc, #112] */
    s1 = -0x1.c504820000000p-4f; /* 0x23c3a: vldr s1, [pc, #112] */
    *(float *)(r0 + (0)) = s17; /* 0x23c3e: vstr s17, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x23c42: vstr s0, [r0, #4] */
    flags_sub(r0, 0x34, &n, &z, &c, &v); r0 = r0 - (0x34); /* 0x23c46: subs r0, #0x34 */
    *(float *)(r0 + (0)) = s1; /* 0x23c48: vstr s1, [r0] */
    ; /* 0x23c4c: vpop {d8} */
    return; /* 0x23c50: pop {r4, r5, r6, pc} */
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
    float scratch[9];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23cb0: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r7 = r1 - (0x0); /* 0x23cb4: subs r7, r1, #0x0 */
    r1 = (uintptr_t)((const uint8_t *)gain_curve + 0); /* 0x23cb6: ldr r1, [pc, #0x3fc] */
    ; /* 0x23cb8: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x23cbe: ldrh r0, [r2] */
    r3 = (uintptr_t)((const uint8_t *)volume_scale_and_fir + 0); /* 0x23cc0: ldr r3, [pc, #0x3f4] */
    s16 = 0x0.0p+0f; /* 0x23cc2: vldr s16, [pc, #1016] */
    r12 = r1 + (((uint32_t)r0 << 2)); /* 0x23cc6: add.w r12, r1, r0, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x23cca: ldr r0, [pc, #0x3f4] */
    r8 = (uintptr_t)on;
    r5 = 0x0; /* 0x23cd0: mov.w r5, #0x0 */
    s0 = *(float *)(r12 + (0)); /* 0x23cd4: vldr s0, [r12] */
    *(float *)(r0 + (12)) = s0; /* 0x23cd8: vstr s0, [r0, #12] */
    r12 = *(uint16_t *)(r2 + (0x2)); /* 0x23cdc: ldrh.w r12, [r2, #0x2] */
    r1 = r1 + (((uint32_t)r12 << 2)); /* 0x23ce0: add.w r1, r1, r12, lsl #2 */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23ce4: ldr.w r12, [pc, #0x3dc] */
    s0 = *(float *)(r1 + (0)); /* 0x23ce8: vldr s0, [r1] */
    *(float *)(r0 + (20)) = s0; /* 0x23cec: vstr s0, [r0, #20] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x23cf0: ldrh r1, [r2, #0x4] */
    r1 = r12 + (((uint32_t)r1 << 2)); /* 0x23cf2: add.w r1, r12, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x23cf6: vldr s0, [r1] */
    *(float *)(r0 + (28)) = s0; /* 0x23cfa: vstr s0, [r0, #28] */
    r1 = *(uint16_t *)(r2 + (0x6)); /* 0x23cfe: ldrh r1, [r2, #0x6] */
    s1 = *(float *)(r3 + (0)); /* 0x23d00: vldr s1, [r3] */
    s0 = from_bits(r1); /* 0x23d04: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x23d08: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23d0c: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (36)) = s0; /* 0x23d10: vstr s0, [r0, #36] */
    r1 = *(uint16_t *)(r2 + (0x8)); /* 0x23d14: ldrh r1, [r2, #0x8] */
    s0 = from_bits(r1); /* 0x23d16: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x23d1a: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23d1e: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (44)) = s0; /* 0x23d22: vstr s0, [r0, #44] */
    ; /* 0x23d26: itttt le */
    ; /* 0x23d2a: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x23d30: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s17 = 0x1.a36e2e0000000p-14f; /* 0x23d34: vldr s17, [pc, #912] */
    s30 = 0x1.e6e82a0000000p+0f; /* 0x23d38: vldr s30, [pc, #912] */
    s31 = 0x1.7b562e0000000p-4f; /* 0x23d3c: vldr s31, [pc, #912] */
    s29 = 0x1.b454fc0000000p-1f; /* 0x23d40: vldr s29, [pc, #912] */
    r4 = (uintptr_t)((uint8_t *)state + 76); /* 0x23d44: ldr r4, [pc, #0x390] */
L23d46: r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x23d46: ldr r0, [pc, #0x378] */
    s0 = *(float *)(r0 + (16)); /* 0x23d48: vldr s0, [r0, #16] */
    s2 = *(float *)(r0 + (12)); /* 0x23d4c: vldr s2, [r0, #12] */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x23d50: vcmp.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23d54: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23d82; } /* 0x23d58: beq 0x23d82 */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x23d5a: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23d5e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23d74; } /* 0x23d62: ble 0x23d74 */
    s3 = (s0 + s17); /* 0x23d64: vadd.f32 s3, s0, s17 */
    fn = (s3 < s2); fz = (s3 == s2); fv = (s3 != s3 || s2 != s2); fc = !fn; /* 0x23d68: vcmpe.f32 s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23d6c: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23d86; } /* 0x23d70: ble 0x23d86 */
    goto L23d82; /* 0x23d72: b 0x23d82 */
L23d74: s3 = (s0 - s17); /* 0x23d74: vsub.f32 s3, s0, s17 */
    fn = (s3 < s2); fz = (s3 == s2); fv = (s3 != s3 || s2 != s2); fc = !fn; /* 0x23d78: vcmpe.f32 s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23d7c: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23d86; } /* 0x23d80: bhs 0x23d86 */
L23d82: s3 = s2; /* 0x23d82: vmov.f32 s3, s2 */
L23d86: *(float *)(r0 + (16)) = s3; /* 0x23d86: vstr s3, [r0, #16] */
    s0 = *(float *)(r0 + (24)); /* 0x23d8a: vldr s0, [r0, #24] */
    s1 = *(float *)(r0 + (20)); /* 0x23d8e: vldr s1, [r0, #20] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23d92: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23d96: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23dc4; } /* 0x23d9a: beq 0x23dc4 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23d9c: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23da0: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23db6; } /* 0x23da4: ble 0x23db6 */
    s0 = (s0 + s17); /* 0x23da6: vadd.f32 s0, s0, s17 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23daa: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23dae: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23dc8; } /* 0x23db2: ble 0x23dc8 */
    goto L23dc4; /* 0x23db4: b 0x23dc4 */
L23db6: s0 = (s0 - s17); /* 0x23db6: vsub.f32 s0, s0, s17 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23dba: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23dbe: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23dc8; } /* 0x23dc2: bhs 0x23dc8 */
L23dc4: s0 = s1; /* 0x23dc4: vmov.f32 s0, s1 */
L23dc8: *(float *)(r0 + (24)) = s0; /* 0x23dc8: vstr s0, [r0, #24] */
    s0 = *(float *)(r0 + (32)); /* 0x23dcc: vldr s0, [r0, #32] */
    s5 = *(float *)(r0 + (28)); /* 0x23dd0: vldr s5, [r0, #28] */
    fn = (s0 < s5); fz = (s0 == s5); fv = (s0 != s0 || s5 != s5); fc = !fn; /* 0x23dd4: vcmp.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23dd8: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23e06; } /* 0x23ddc: beq 0x23e06 */
    fn = (s5 < s0); fz = (s5 == s0); fv = (s5 != s5 || s0 != s0); fc = !fn; /* 0x23dde: vcmpe.f32 s5, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23de2: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23df8; } /* 0x23de6: ble 0x23df8 */
    s0 = (s0 + s17); /* 0x23de8: vadd.f32 s0, s0, s17 */
    fn = (s0 < s5); fz = (s0 == s5); fv = (s0 != s0 || s5 != s5); fc = !fn; /* 0x23dec: vcmpe.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23df0: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23e0a; } /* 0x23df4: ble 0x23e0a */
    goto L23e06; /* 0x23df6: b 0x23e06 */
L23df8: s0 = (s0 - s17); /* 0x23df8: vsub.f32 s0, s0, s17 */
    fn = (s0 < s5); fz = (s0 == s5); fv = (s0 != s0 || s5 != s5); fc = !fn; /* 0x23dfc: vcmpe.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e00: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23e0a; } /* 0x23e04: bhs 0x23e0a */
L23e06: s0 = s5; /* 0x23e06: vmov.f32 s0, s5 */
L23e0a: *(float *)(r0 + (32)) = s0; /* 0x23e0a: vstr s0, [r0, #32] */
    s1 = *(float *)(r0 + (40)); /* 0x23e0e: vldr s1, [r0, #40] */
    s7 = *(float *)(r0 + (36)); /* 0x23e12: vldr s7, [r0, #36] */
    fn = (s1 < s7); fz = (s1 == s7); fv = (s1 != s1 || s7 != s7); fc = !fn; /* 0x23e16: vcmp.f32 s1, s7 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e1a: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23e48; } /* 0x23e1e: beq 0x23e48 */
    fn = (s7 < s1); fz = (s7 == s1); fv = (s7 != s7 || s1 != s1); fc = !fn; /* 0x23e20: vcmpe.f32 s7, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e24: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23e3a; } /* 0x23e28: ble 0x23e3a */
    s1 = (s1 + s17); /* 0x23e2a: vadd.f32 s1, s1, s17 */
    fn = (s1 < s7); fz = (s1 == s7); fv = (s1 != s1 || s7 != s7); fc = !fn; /* 0x23e2e: vcmpe.f32 s1, s7 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e32: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23e4c; } /* 0x23e36: ble 0x23e4c */
    goto L23e48; /* 0x23e38: b 0x23e48 */
L23e3a: s1 = (s1 - s17); /* 0x23e3a: vsub.f32 s1, s1, s17 */
    fn = (s1 < s7); fz = (s1 == s7); fv = (s1 != s1 || s7 != s7); fc = !fn; /* 0x23e3e: vcmpe.f32 s1, s7 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e42: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23e4c; } /* 0x23e46: bhs 0x23e4c */
L23e48: s1 = s7; /* 0x23e48: vmov.f32 s1, s7 */
L23e4c: *(float *)(r0 + (40)) = s1; /* 0x23e4c: vstr s1, [r0, #40] */
    s4 = *(float *)(r0 + (48)); /* 0x23e50: vldr s4, [r0, #48] */
    s6 = *(float *)(r0 + (44)); /* 0x23e54: vldr s6, [r0, #44] */
    fn = (s4 < s6); fz = (s4 == s6); fv = (s4 != s4 || s6 != s6); fc = !fn; /* 0x23e58: vcmp.f32 s4, s6 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e5c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23e8a; } /* 0x23e60: beq 0x23e8a */
    fn = (s6 < s4); fz = (s6 == s4); fv = (s6 != s6 || s4 != s4); fc = !fn; /* 0x23e62: vcmpe.f32 s6, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e66: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23e7c; } /* 0x23e6a: ble 0x23e7c */
    s4 = (s4 + s17); /* 0x23e6c: vadd.f32 s4, s4, s17 */
    fn = (s4 < s6); fz = (s4 == s6); fv = (s4 != s4 || s6 != s6); fc = !fn; /* 0x23e70: vcmpe.f32 s4, s6 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e74: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23e8e; } /* 0x23e78: ble 0x23e8e */
    goto L23e8a; /* 0x23e7a: b 0x23e8a */
L23e7c: s4 = (s4 - s17); /* 0x23e7c: vsub.f32 s4, s4, s17 */
    fn = (s4 < s6); fz = (s4 == s6); fv = (s4 != s4 || s6 != s6); fc = !fn; /* 0x23e80: vcmpe.f32 s4, s6 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e84: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23e8e; } /* 0x23e88: bhs 0x23e8e */
L23e8a: s4 = s6; /* 0x23e8a: vmov.f32 s4, s6 */
L23e8e: *(float *)(r0 + (48)) = s4; /* 0x23e8e: vstr s4, [r0, #48] */
    r1 = *(uint8_t *)(r8 + (0)); /* 0x23e92: ldrb.w r1, [r8] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); /* 0x23e96: cmp r1, #0x0 */
    if (z) { goto L24402; } /* 0x23e98: beq.w 0x24402 */
    r1 = (uintptr_t)data;
    fn = (s3 < s2); fz = (s3 == s2); fv = (s3 != s3 || s2 != s2); fc = !fn; /* 0x23e9e: vcmp.f32 s3, s2 */
    r6 = r1 + (((uint32_t)r5 << 2)); /* 0x23ea2: add.w r6, r1, r5, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23ea6: vmrs APSR_nzcv, fpscr */
    s18 = *(float *)(r6 + (0)); /* 0x23eaa: vldr s18, [r6] */
    if (z) { goto L23f44; } /* 0x23eae: beq 0x23f44 */
    s8 = 0x1.e3bfc20000000p-1f; /* 0x23eb0: vldr s8, [pc, #552] */
    s11 = 0x1.4ebbba0000000p+5f; /* 0x23eb4: vldr s11, [pc, #552] */
    s2 = s29; /* 0x23eb8: vmov.f32 s2, s29 */
    s12 = -0x1.3f847a0000000p+5f; /* 0x23ebc: vldr s12, [pc, #548] */
    s9 = 0x1.cdd0520000000p-1f; /* 0x23ec0: vldr s9, [pc, #548] */
    s10 = s8; /* 0x23ec4: vmov.f32 s10, s8 */
    r1 = (uintptr_t)((uint8_t *)state + 88); /* 0x23ec8: ldr r1, [pc, #0x220] */
    s10 = s10 + (s3 * s11); /* 0x23eca: vmla.f32 s10, s3, s11 */
    s11 = s2; /* 0x23ece: vmov.f32 s11, s2 */
    s2 = -s2 + (s3 * s9); /* 0x23ed2: vnmls.f32 s2, s3, s9 */
    s9 = (s3 + s8); /* 0x23ed6: vadd.f32 s9, s3, s8 */
    s8 = s31; /* 0x23eda: vmov.f32 s8, s31 */
    s11 = -s11 + (s3 * s12); /* 0x23ede: vnmls.f32 s11, s3, s12 */
    s8 = s8 - (s3 * s30); /* 0x23ee2: vmls.f32 s8, s3, s30 */
    *(float *)(r4 + (0)) = s10; /* 0x23ee6: vstr s10, [r4] */
    *(float *)(r4 + (4)) = s8; /* 0x23eea: vstr s8, [r4, #4] */
    *(float *)(r4 + (8)) = s11; /* 0x23eee: vstr s11, [r4, #8] */
    *(float *)(r1 + (0)) = s9; /* 0x23ef2: vstr s9, [r1] */
    *(float *)(r1 + (4)) = s8; /* 0x23ef6: vstr s8, [r1, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x23efa: vstr s2, [r1, #8] */
    s12 = 0x1.dbee240000000p+0f; /* 0x23efe: vldr s12, [pc, #496] */
    s2 = 0x1.05bb5e0000000p+1f; /* 0x23f02: vldr s2, [pc, #496] */
    s11 = 0x1.1a05ae0000000p+0f; /* 0x23f06: vldr s11, [pc, #496] */
    s13 = 0x1.b7dc4a0000000p-1f; /* 0x23f0a: vldr s13, [pc, #496] */
    s8 = 0x1.e31f040000000p-1f; /* 0x23f0e: vldr s8, [pc, #496] */
    s9 = 0x1.ea8c700000000p-2f; /* 0x23f12: vldr s9, [pc, #496] */
    r2 = r1 + (0x24); /* 0x23f16: add.w r2, r1, #0x24 */
    s10 = -0x1.ea8c700000000p-2f; /* 0x23f1a: vldr s10, [pc, #492] */
    s2 = s2 - (s3 * s12); /* 0x23f1e: vmls.f32 s2, s3, s12 */
    s8 = -s8 + (s3 * s13); /* 0x23f22: vnmls.f32 s8, s3, s13 */
    s3 = (s3 - s11); /* 0x23f26: vsub.f32 s3, s3, s11 */
    *(float *)(r2 + (0)) = s9; /* 0x23f2a: vstr s9, [r2] */
    flags_add(r1, 0x30, &n, &z, &c, &v); r1 = r1 + (0x30); /* 0x23f2e: adds r1, #0x30 */
    *(float *)(r2 + (4)) = s16; /* 0x23f30: vstr s16, [r2, #4] */
    *(float *)(r2 + (8)) = s10; /* 0x23f34: vstr s10, [r2, #8] */
    *(float *)(r1 + (0)) = s3; /* 0x23f38: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s2; /* 0x23f3c: vstr s2, [r1, #4] */
    *(float *)(r1 + (8)) = s8; /* 0x23f40: vstr s8, [r1, #8] */
L23f44: fn = (s0 < s5); fz = (s0 == s5); fv = (s0 != s0 || s5 != s5); fc = !fn; /* 0x23f44: vcmp.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f48: vmrs APSR_nzcv, fpscr */
    ; /* 0x23f4c: itttt eq */
    if (z) { fn = (s1 < s7); fz = (s1 == s7); fv = (s1 != s1 || s7 != s7); fc = !fn; } /* 0x23f4e: vcmpeq.f32 s1, s7 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x23f52: vmrseq APSR_nzcv, fpscr */
    if (z) { fn = (s4 < s6); fz = (s4 == s6); fv = (s4 != s4 || s6 != s6); fc = !fn; } /* 0x23f56: vcmpeq.f32 s4, s6 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x23f5a: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L23f64; } /* 0x23f5e: beq 0x23f64 */
    update_tone(); /* 0x23f60: bl 0x24444 */
L23f64: r2 = (uintptr_t)((uint8_t *)state + 100); /* 0x23f64: ldr r2, [pc, #0x1a4] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x23f66: movs r0, #0x0 */
    s15 = 3.000000e+00f; /* 0x23f68: vmov.f32 s15, #3.000000e+00 */
    r1 = r2 + (0x30); /* 0x23f6c: add.w r1, r2, #0x30 */
    lr = sp; /* 0x23f70: mov lr, sp */
    s3 = 2.000000e+00f; /* 0x23f72: vmov.f32 s3, #2.000000e+00 */
    r3 = r2 + (0xc); /* 0x23f76: add.w r3, r2, #0xc */
    r9 = r2 - (0xc); /* 0x23f7a: sub.w r9, r2, #0xc */
    r10 = r1 - (0x18); /* 0x23f7e: sub.w r10, r1, #0x18 */
    r12 = r1 + (0xc); /* 0x23f82: add.w r12, r1, #0xc */
    r11 = r1 - (0xc); /* 0x23f86: sub.w r11, r1, #0xc */
    s4 = 0x1.178d500000000p+1f; /* 0x23f8a: vldr s4, [pc, #388] */
    s5 = 0x1.8158b80000000p-1f; /* 0x23f8e: vldr s5, [pc, #388] */
    s6 = 0x1.3ed9160000000p+0f; /* 0x23f92: vldr s6, [pc, #388] */
    s7 = 0x1.26872c0000000p+1f; /* 0x23f96: vldr s7, [pc, #388] */
    s1 = 1.000000e+00f; /* 0x23f9a: vmov.f32 s1, #1.000000e+00 */
    s8 = 0x1.0000000000000p-4f; /* 0x23f9e: vldr s8, [pc, #384] */
    s9 = 1.000000e+01f; /* 0x23fa2: vmov.f32 s9, #1.000000e+01 */
    s10 = 0x1.80b4e20000000p-2f; /* 0x23fa6: vldr s10, [pc, #380] */
    s0 = 0x1.3670e20000000p-1f; /* 0x23faa: vldr s0, [pc, #380] */
    s11 = 0x1.6cbfb20000000p-2f; /* 0x23fae: vldr s11, [pc, #380] */
    s12 = 0x1.d209aa0000000p-1f; /* 0x23fb2: vldr s12, [pc, #380] */
    s13 = 0x1.3b18fc0000000p+2f; /* 0x23fb6: vldr s13, [pc, #380] */
    *(float *)(r2 + (0)) = s18; /* 0x23fba: vstr s18, [r2] */
    s20 = -0x1.bd07c80000000p-5f; /* 0x23fbe: vldr s20, [pc, #376] */
    s14 = *(float *)(r4 + (0)); /* 0x23fc2: vldr s14, [r4] */
    s2 = *(float *)(r4 + (4)); /* 0x23fc6: vldr s2, [r4, #4] */
    s19 = *(float *)(r2 + (4)); /* 0x23fca: vldr s19, [r2, #4] */
    s14 = (s18 * s14); /* 0x23fce: vmul.f32 s14, s18, s14 */
    s24 = *(float *)(r4 + (8)); /* 0x23fd2: vldr s24, [r4, #8] */
    s23 = *(float *)(r2 + (8)); /* 0x23fd6: vldr s23, [r2, #8] */
    s25 = *(float *)(r9 + (4)); /* 0x23fda: vldr s25, [r9, #4] */
    s14 = s14 + (s19 * s2); /* 0x23fde: vmla.f32 s14, s19, s2 */
    s21 = *(float *)(r3 + (4)); /* 0x23fe2: vldr s21, [r3, #4] */
    s26 = *(float *)(r3 + (8)); /* 0x23fe6: vldr s26, [r3, #8] */
    s27 = *(float *)(r9 + (8)); /* 0x23fea: vldr s27, [r9, #8] */
    s22 = *(float *)(r9 + (0)); /* 0x23fee: vldr s22, [r9] */
    s14 = s14 + (s23 * s24); /* 0x23ff2: vmla.f32 s14, s23, s24 */
    s14 = s14 - (s21 * s25); /* 0x23ff6: vmls.f32 s14, s21, s25 */
    s14 = s14 - (s26 * s27); /* 0x23ffa: vmls.f32 s14, s26, s27 */
    s2 = (s14 / s22); /* 0x23ffe: vdiv.f32 s2, s14, s22 */
    *(float *)(r3 + (0)) = s2; /* 0x24002: vstr s2, [r3] */
    *(float *)(r2 + (8)) = s19; /* 0x24006: vstr s19, [r2, #8] */
    *(float *)(r2 + (4)) = s18; /* 0x2400a: vstr s18, [r2, #4] */
    *(float *)(r3 + (8)) = s21; /* 0x2400e: vstr s21, [r3, #8] */
    *(float *)(r3 + (4)) = s2; /* 0x24012: vstr s2, [r3, #4] */
    *(float *)(r1 + (0)) = s2; /* 0x24016: vstr s2, [r1] */
    s18 = *(float *)(r10 + (0)); /* 0x2401a: vldr s18, [r10] */
    s22 = *(float *)(r10 + (4)); /* 0x2401e: vldr s22, [r10, #4] */
    s14 = *(float *)(r1 + (4)); /* 0x24022: vldr s14, [r1, #4] */
    s28 = (s2 * s18); /* 0x24026: vmul.f32 s28, s2, s18 */
    s24 = *(float *)(r10 + (8)); /* 0x2402a: vldr s24, [r10, #8] */
    s23 = *(float *)(r1 + (8)); /* 0x2402e: vldr s23, [r1, #8] */
    s25 = *(float *)(r11 + (4)); /* 0x24032: vldr s25, [r11, #4] */
    s28 = s28 + (s14 * s22); /* 0x24036: vmla.f32 s28, s14, s22 */
    s19 = *(float *)(r12 + (4)); /* 0x2403a: vldr s19, [r12, #4] */
    s26 = *(float *)(r12 + (8)); /* 0x2403e: vldr s26, [r12, #8] */
    s27 = *(float *)(r11 + (8)); /* 0x24042: vldr s27, [r11, #8] */
    s21 = *(float *)(r11 + (0)); /* 0x24046: vldr s21, [r11] */
    s28 = s28 + (s23 * s24); /* 0x2404a: vmla.f32 s28, s23, s24 */
    s28 = s28 - (s19 * s25); /* 0x2404e: vmls.f32 s28, s19, s25 */
    s28 = s28 - (s26 * s27); /* 0x24052: vmls.f32 s28, s26, s27 */
    s18 = (s28 / s21); /* 0x24056: vdiv.f32 s18, s28, s21 */
    *(float *)(r12 + (0)) = s18; /* 0x2405a: vstr s18, [r12] */
    *(float *)(r1 + (8)) = s14; /* 0x2405e: vstr s14, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x24062: vstr s2, [r1, #4] */
    r1 = (uintptr_t)((uint8_t *)state + 0); /* 0x24066: ldr r1, [pc, #0x58] */
    *(float *)(r12 + (8)) = s19; /* 0x24068: vstr s19, [r12, #8] */
    *(float *)(r12 + (4)) = s18; /* 0x2406c: vstr s18, [r12, #4] */
    *(float *)(r1 + (4)) = s18; /* 0x24070: vstr s18, [r1, #4] */
    s2 = *(float *)(r1 + (8)); /* 0x24074: vldr s2, [r1, #8] */
    *(float *)(sp + (0)) = s2; /* 0x24078: vstr s2, [sp] */
    s19 = (s18 - s2); /* 0x2407c: vsub.f32 s19, s18, s2 */
    s14 = (s19 / s15); /* 0x24080: vdiv.f32 s14, s19, s15 */
    s19 = s2; /* 0x24084: vmov.f32 s19, s2 */
    s21 = s2; /* 0x24088: vmov.f32 s21, s2 */
    s19 = s19 + (s14 * s3); /* 0x2408c: vmla.f32 s19, s14, s3 */
    s21 = s21 + (s14 * s15); /* 0x24090: vmla.f32 s21, s14, s15 */
    s2 = (s2 + s14); /* 0x24094: vadd.f32 s2, s2, s14 */
    *(float *)(sp + (4)) = s2; /* 0x24098: vstr s2, [sp, #4] */
    *(float *)(sp + (8)) = s19; /* 0x2409c: vstr s19, [sp, #8] */
    *(float *)(sp + (12)) = s21; /* 0x240a0: vstr s21, [sp, #12] */
L240a4: r1 = lr + (((uint32_t)r0 << 2)); /* 0x240a4: add.w r1, lr, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x240a8: vldr s2, [r1] */
    fn = (s16 < s2); fz = (s16 == s2); fv = (s16 != s16 || s2 != s2); fc = !fn; /* 0x240ac: vcmpe.f32 s16, s2 */
    goto L2413c; /* 0x240b0: b 0x2413c */
L2413c: n = fn; z = fz; c = fc; v = fv; /* 0x2413c: vmrs APSR_nzcv, fpscr */
    r1 = to_bits(s2); /* 0x24140: vmov r1, s2 */
    s14 = -(s2); /* 0x24144: vneg.f32 s14, s2 */
    s14 = (!z && n == v) ? s14 : s2; /* 0x24148: vselgt.f32 s14, s14, s2 */
    flags_sub(r1, 0xbf000000, &n, &z, &c, &v); /* 0x2414c: cmp.w r1, #0xbf000000 */
    ; /* 0x24150: itt lo */
    if (!c) { fn = (s2 < 0.0f); fz = (s2 == 0.0f); fv = (s2 != s2 || 0.0f != 0.0f); fc = !fn; } /* 0x24152: vcmpelo.f32 s2, #0 */
    if (!c) { n = fn; z = fz; c = fc; v = fv; } /* 0x24156: vmrslo APSR_nzcv, fpscr */
    if (c) { goto L2417e; } /* 0x2415a: bhs 0x2417e */
    s19 = s1; /* 0x2415c: vmov.f32 s19, s1 */
    s2 = (s14 * s4); /* 0x24160: vmul.f32 s2, s14, s4 */
    s19 = s19 + (s14 * s3); /* 0x24164: vmla.f32 s19, s14, s3 */
    s21 = (s14 * s5); /* 0x24168: vmul.f32 s21, s14, s5 */
    s2 = s2 - (s21 * s14); /* 0x2416c: vmls.f32 s2, s21, s14 */
    s15 = (s14 / s19); /* 0x24170: vdiv.f32 s15, s14, s19 */
    s2 = s2 - (s15 * s6); /* 0x24174: vmls.f32 s2, s15, s6 */
    s14 = (s15 * s7); /* 0x24178: vmul.f32 s14, s15, s7 */
    goto L242b0; /* 0x2417c: b 0x242b0 */
L2417e: fn = (s2 < 0.0f); fz = (s2 == 0.0f); fv = (s2 != s2 || 0.0f != 0.0f); fc = !fn; /* 0x2417e: vcmpe.f32 s2, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24182: vmrs APSR_nzcv, fpscr */
    if (n != v) { goto L241b4; } /* 0x24186: blt 0x241b4 */
    r1 = to_bits(s2); /* 0x24188: vmov r1, s2 */
    flags_sub(r1, 0x3f000000, &n, &z, &c, &v); /* 0x2418c: cmp.w r1, #0x3f000000 */
    if (n == v) { goto L241b4; } /* 0x24190: bge 0x241b4 */
    s21 = s1; /* 0x24192: vmov.f32 s21, s1 */
    s2 = (s14 * s4); /* 0x24196: vmul.f32 s2, s14, s4 */
    s21 = s21 + (s14 * s3); /* 0x2419a: vmla.f32 s21, s14, s3 */
    s19 = (s14 * s5); /* 0x2419e: vmul.f32 s19, s14, s5 */
    s2 = s2 - (s19 * s14); /* 0x241a2: vmls.f32 s2, s19, s14 */
    s15 = (s14 / s21); /* 0x241a6: vdiv.f32 s15, s14, s21 */
    s2 = s2 - (s15 * s6); /* 0x241aa: vmls.f32 s2, s15, s6 */
    s14 = (s15 * s7); /* 0x241ae: vmul.f32 s14, s15, s7 */
    goto L241ea; /* 0x241b2: b 0x241ea */
L241b4: r1 = to_bits(s2); /* 0x241b4: vmov r1, s2 */
    r1 = r1 - (0x3f000000); /* 0x241b8: sub.w r1, r1, #0x3f000000 */
    flags_sub(r1, 0x1c00000, &n, &z, &c, &v); /* 0x241bc: cmp.w r1, #0x1c00000 */
    if (c) { goto L241f0; } /* 0x241c0: bhs 0x241f0 */
    s2 = (s14 * s9); /* 0x241c2: vmul.f32 s2, s14, s9 */
    s19 = (s14 + s1); /* 0x241c6: vadd.f32 s19, s14, s1 */
    s14 = (s14 * s8); /* 0x241ca: vmul.f32 s14, s14, s8 */
    s15 = (s19 / s2); /* 0x241ce: vdiv.f32 s15, s19, s2 */
    s2 = s0; /* 0x241d2: vmov.f32 s2, s0 */
    s19 = (s14 * s11); /* 0x241d6: vmul.f32 s19, s14, s11 */
    s2 = s2 + (s14 * s10); /* 0x241da: vmla.f32 s2, s14, s10 */
    s2 = s2 - (s19 * s14); /* 0x241de: vmls.f32 s2, s19, s14 */
    s2 = s2 + (s15 * s12); /* 0x241e2: vmla.f32 s2, s15, s12 */
    s14 = (s15 * s13); /* 0x241e6: vmul.f32 s14, s15, s13 */
L241ea: s2 = s2 - (s14 * s15); /* 0x241ea: vmls.f32 s2, s14, s15 */
    goto L242b4; /* 0x241ee: b 0x242b4 */
L241f0: r1 = to_bits(s2); /* 0x241f0: vmov r1, s2 */
    r1 = r1 + (0x41000000); /* 0x241f4: add.w r1, r1, #0x41000000 */
    flags_sub(r1, 0x1c00000, &n, &z, &c, &v); /* 0x241f8: cmp.w r1, #0x1c00000 */
    if (c) { goto L2422c; } /* 0x241fc: bhs 0x2422c */
    s2 = (s14 * s9); /* 0x241fe: vmul.f32 s2, s14, s9 */
    s19 = (s14 + s1); /* 0x24202: vadd.f32 s19, s14, s1 */
    s15 = (s14 * s8); /* 0x24206: vmul.f32 s15, s14, s8 */
    s14 = (s19 / s2); /* 0x2420a: vdiv.f32 s14, s19, s2 */
    s2 = s0; /* 0x2420e: vmov.f32 s2, s0 */
    s19 = (s15 * s11); /* 0x24212: vmul.f32 s19, s15, s11 */
    s2 = s2 + (s15 * s10); /* 0x24216: vmla.f32 s2, s15, s10 */
    s2 = s2 - (s19 * s15); /* 0x2421a: vmls.f32 s2, s19, s15 */
    s2 = s2 + (s14 * s12); /* 0x2421e: vmla.f32 s2, s14, s12 */
    s15 = (s14 * s13); /* 0x24222: vmul.f32 s15, s14, s13 */
    s2 = -s2 + (s15 * s14); /* 0x24226: vnmls.f32 s2, s15, s14 */
    goto L242b4; /* 0x2422a: b 0x242b4 */
L2422c: r1 = to_bits(s2); /* 0x2422c: vmov r1, s2 */
    r2 = 0x40c00000u; /* 0x24230: ldr r2, [pc, #0x1e4] */
    flags_sub(r1, r2, &n, &z, &c, &v); /* 0x24232: cmp r1, r2 */
    if (n != v) { goto L24274; } /* 0x24234: blt 0x24274 */
    s24 = 0x1.9000000000000p+6f; /* 0x24236: vldr s24, [pc, #484] */
    s19 = 2.000000e+01f; /* 0x2423a: vmov.f32 s19, #2.000000e+01 */
    s23 = 0x1.a862f60000000p-5f; /* 0x2423e: vldr s23, [pc, #480] */
    s2 = 0x1.5da9000000000p-1f; /* 0x24242: vldr s2, [pc, #480] */
    s22 = -0x1.bfc14c0000000p-9f; /* 0x24246: vldr s22, [pc, #480] */
    s21 = 0x1.d7cc3a0000000p-3f; /* 0x2424a: vldr s21, [pc, #480] */
    s15 = (s14 / s24); /* 0x2424e: vdiv.f32 s15, s14, s24 */
    s24 = (s14 + s19); /* 0x24252: vadd.f32 s24, s14, s19 */
    s19 = (s14 / s24); /* 0x24256: vdiv.f32 s19, s14, s24 */
    s2 = s2 + (s15 * s23); /* 0x2425a: vmla.f32 s2, s15, s23 */
    s14 = (s15 * s22); /* 0x2425e: vmul.f32 s14, s15, s22 */
    s2 = s2 + (s14 * s15); /* 0x24262: vmla.f32 s2, s14, s15 */
    s2 = s2 + (s19 * s21); /* 0x24266: vmla.f32 s2, s19, s21 */
    s14 = (s19 * s20); /* 0x2426a: vmul.f32 s14, s19, s20 */
    s2 = s2 + (s14 * s19); /* 0x2426e: vmla.f32 s2, s14, s19 */
    goto L242b4; /* 0x24272: b 0x242b4 */
L24274: s25 = 0x1.9000000000000p+6f; /* 0x24274: vldr s25, [pc, #420] */
    s15 = 2.000000e+01f; /* 0x24278: vmov.f32 s15, #2.000000e+01 */
    s24 = 0x1.a862f60000000p-5f; /* 0x2427c: vldr s24, [pc, #416] */
    s2 = 0x1.5da9000000000p-1f; /* 0x24280: vldr s2, [pc, #416] */
    s23 = -0x1.bfc14c0000000p-9f; /* 0x24284: vldr s23, [pc, #416] */
    s21 = 0x1.d7cc3a0000000p-3f; /* 0x24288: vldr s21, [pc, #416] */
    s22 = 0x1.bd07c80000000p-5f; /* 0x2428c: vldr s22, [pc, #416] */
    s19 = (s14 / s25); /* 0x24290: vdiv.f32 s19, s14, s25 */
    s25 = (s14 + s15); /* 0x24294: vadd.f32 s25, s14, s15 */
    s15 = (s14 / s25); /* 0x24298: vdiv.f32 s15, s14, s25 */
    s2 = s2 + (s19 * s24); /* 0x2429c: vmla.f32 s2, s19, s24 */
    s14 = (s19 * s23); /* 0x242a0: vmul.f32 s14, s19, s23 */
    s2 = s2 + (s14 * s19); /* 0x242a4: vmla.f32 s2, s14, s19 */
    s2 = s2 + (s15 * s21); /* 0x242a8: vmla.f32 s2, s15, s21 */
    s14 = (s15 * s22); /* 0x242ac: vmul.f32 s14, s15, s22 */
L242b0: s2 = -s2 + (s14 * s15); /* 0x242b0: vnmls.f32 s2, s14, s15 */
L242b4: r1 = sp + (0x10); /* 0x242b4: add r1, sp, #0x10 */
    r1 = r1 + (((uint32_t)r0 << 2)); /* 0x242b6: add.w r1, r1, r0, lsl #2 */
    flags_add(r0, 0x1, &n, &z, &c, &v); r0 = r0 + (0x1); /* 0x242ba: adds r0, r0, #0x1 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x242bc: cmp r0, #0x4 */
    *(float *)(r1 + (0)) = s2; /* 0x242be: vstr s2, [r1] */
    if (n != v) { goto L240a4; } /* 0x242c2: blt.w 0x240a4 */
    r1 = (uintptr_t)((uint8_t *)state + 332); /* 0x242c6: ldr r1, [pc, #0x16c] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x242c8: movs r2, #0x90 */
    s19 = s16; /* 0x242ca: vmov.f32 s19, s16 */
    r9 = r1; /* 0x242ce: mov r9, r1 */
    r0 = r9 + (0x10); /* 0x242d0: add.w r0, r9, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x242d4: bl 0x238b2 */
    s0 = *(float *)(sp + (16)); /* 0x242d8: vldr s0, [sp, #16] */
    r3 = (uintptr_t)((const uint8_t *)volume_scale_and_fir + 4); /* 0x242dc: ldr r3, [pc, #0x158] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x242de: movs r0, #0x27 */
    *(float *)(r9 + (12)) = s0; /* 0x242e0: vstr s0, [r9, #12] */
    s0 = *(float *)(sp + (20)); /* 0x242e4: vldr s0, [sp, #20] */
    *(float *)(r9 + (8)) = s0; /* 0x242e8: vstr s0, [r9, #8] */
    s0 = *(float *)(sp + (24)); /* 0x242ec: vldr s0, [sp, #24] */
    *(float *)(r9 + (4)) = s0; /* 0x242f0: vstr s0, [r9, #4] */
    s0 = *(float *)(sp + (28)); /* 0x242f4: vldr s0, [sp, #28] */
    *(float *)(r9 + (0)) = s0; /* 0x242f8: vstr s0, [r9] */
L242fc: r2 = r3 + (((uint32_t)r0 << 2)); /* 0x242fc: add.w r2, r3, r0, lsl #2 */
    r1 = r9 + (((uint32_t)r0 << 2)); /* 0x24300: add.w r1, r9, r0, lsl #2 */
    s3 = *(float *)(r2 + (0)); /* 0x24304: vldr s3, [r2] */
    s1 = *(float *)(r1 + (0)); /* 0x24308: vldr s1, [r1] */
    s2 = *(float *)(r2 + (-4)); /* 0x2430c: vldr s2, [r2, #-4] */
    s0 = *(float *)(r1 + (-4)); /* 0x24310: vldr s0, [r1, #-4] */
    s19 = s19 + (s3 * s1); /* 0x24314: vmla.f32 s19, s3, s1 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x24318: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x2431a: cmp.w r0, #0xffffffff */
    s19 = s19 + (s2 * s0); /* 0x2431e: vmla.f32 s19, s2, s0 */
    if (!z && n == v) { goto L242fc; } /* 0x24322: bgt 0x242fc */
    r9 = (uintptr_t)((uint8_t *)state + 0); /* 0x24324: ldr.w r9, [pc, #0x114] */
    r0 = (uintptr_t)((uint8_t *)state + 300); /* 0x24328: ldr r0, [pc, #0x114] */
    r10 = r9 + (0x3c); /* 0x2432a: add.w r10, r9, #0x3c */
    *(float *)(r9 + (8)) = s18; /* 0x2432e: vstr s18, [r9, #8] */
    r1 = r0 - (0x20); /* 0x24332: sub.w r1, r0, #0x20 */
    *(float *)(r0 + (0)) = s19; /* 0x24336: vstr s19, [r0] */
    s1 = *(float *)(r1 + (0)); /* 0x2433a: vldr s1, [r1] */
    s13 = *(float *)(r1 + (4)); /* 0x2433e: vldr s13, [r1, #4] */
    s4 = *(float *)(r0 + (4)); /* 0x24342: vldr s4, [r0, #4] */
    s1 = (s19 * s1); /* 0x24346: vmul.f32 s1, s19, s1 */
    s12 = *(float *)(r1 + (8)); /* 0x2434a: vldr s12, [r1, #8] */
    s3 = *(float *)(r0 + (8)); /* 0x2434e: vldr s3, [r0, #8] */
    s11 = *(float *)(r1 + (12)); /* 0x24352: vldr s11, [r1, #12] */
    s1 = s1 + (s4 * s13); /* 0x24356: vmla.f32 s1, s4, s13 */
    s10 = *(float *)(r0 + (12)); /* 0x2435a: vldr s10, [r0, #12] */
    r12 = r0 + (0x10); /* 0x2435e: add.w r12, r0, #0x10 */
    r2 = r0 - (0x10); /* 0x24362: sub.w r2, r0, #0x10 */
    s2 = *(float *)(r12 + (4)); /* 0x24366: vldr s2, [r12, #4] */
    s9 = *(float *)(r2 + (4)); /* 0x2436a: vldr s9, [r2, #4] */
    s1 = s1 + (s3 * s12); /* 0x2436e: vmla.f32 s1, s3, s12 */
    s8 = *(float *)(r2 + (8)); /* 0x24372: vldr s8, [r2, #8] */
    s5 = *(float *)(r12 + (8)); /* 0x24376: vldr s5, [r12, #8] */
    s0 = *(float *)(r12 + (12)); /* 0x2437a: vldr s0, [r12, #12] */
    s7 = *(float *)(r2 + (12)); /* 0x2437e: vldr s7, [r2, #12] */
    s6 = *(float *)(r2 + (0)); /* 0x24382: vldr s6, [r2] */
    s1 = s1 + (s10 * s11); /* 0x24386: vmla.f32 s1, s10, s11 */
    r3 = r9 + (0x34); /* 0x2438a: add.w r3, r9, #0x34 */
    r11 = r3 + (0x10); /* 0x2438e: add.w r11, r3, #0x10 */
    s1 = s1 - (s2 * s9); /* 0x24392: vmls.f32 s1, s2, s9 */
    s1 = s1 - (s5 * s8); /* 0x24396: vmls.f32 s1, s5, s8 */
    s1 = s1 - (s0 * s7); /* 0x2439a: vmls.f32 s1, s0, s7 */
    s0 = (s1 / s6); /* 0x2439e: vdiv.f32 s0, s1, s6 */
    *(float *)(r12 + (0)) = s0; /* 0x243a2: vstr s0, [r12] */
    *(float *)(r0 + (12)) = s3; /* 0x243a6: vstr s3, [r0, #12] */
    *(float *)(r0 + (8)) = s4; /* 0x243aa: vstr s4, [r0, #8] */
    *(float *)(r0 + (4)) = s19; /* 0x243ae: vstr s19, [r0, #4] */
    *(float *)(r12 + (12)) = s5; /* 0x243b2: vstr s5, [r12, #12] */
    *(float *)(r12 + (8)) = s2; /* 0x243b6: vstr s2, [r12, #8] */
    *(float *)(r12 + (4)) = s0; /* 0x243ba: vstr s0, [r12, #4] */
    *(float *)(r10 + (0)) = s0; /* 0x243be: vstr s0, [r10] */
    s1 = *(float *)(r3 + (0)); /* 0x243c2: vldr s1, [r3] */
    s5 = *(float *)(r3 + (4)); /* 0x243c6: vldr s5, [r3, #4] */
    s3 = *(float *)(r10 + (4)); /* 0x243ca: vldr s3, [r10, #4] */
    s1 = (s0 * s1); /* 0x243ce: vmul.f32 s1, s0, s1 */
    r0 = r3 - (0x34); /* 0x243d2: sub.w r0, r3, #0x34 */
    s4 = *(float *)(r11 + (4)); /* 0x243d6: vldr s4, [r11, #4] */
    s2 = *(float *)(r0 + (0)); /* 0x243da: vldr s2, [r0] */
    s1 = s1 + (s3 * s5); /* 0x243de: vmla.f32 s1, s3, s5 */
    s1 = s1 - (s4 * s2); /* 0x243e2: vmls.f32 s1, s4, s2 */
    *(float *)(r11 + (0)) = s1; /* 0x243e6: vstr s1, [r11] */
    *(float *)(r10 + (4)) = s0; /* 0x243ea: vstr s0, [r10, #4] */
    *(float *)(r11 + (4)) = s1; /* 0x243ee: vstr s1, [r11, #4] */
    s0 = *(float *)(r9 + (24)); /* 0x243f2: vldr s0, [r9, #24] */
    s0 = (s1 * s0); /* 0x243f6: vmul.f32 s0, s1, s0 */
    *(float *)(r6 + (0)) = s0; /* 0x243fa: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x243fe: vstr s0, [r6, #4] */
L24402: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x24402: adds r5, r5, #0x2 */
    flags_sub(r5, r7, &n, &z, &c, &v); /* 0x24404: cmp r5, r7 */
    if (n != v) { goto L23d46; } /* 0x24406: blt.w 0x23d46 */
    ; /* 0x2440c: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x24412: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
