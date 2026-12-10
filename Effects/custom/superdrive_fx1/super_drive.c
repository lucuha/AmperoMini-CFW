/* C transcription of SuperDrive. Stock FX1 SHA-256: e1311cf1fbb361ea8c46363d1b2dd71d2843cc2ee5ccfafbbce2dcfb718fdf3c */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[192];

#include "../stock_drive_exp.h"
static const float knob_curve[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.0624de0000000p-12f,
    0x1.743e960000000p-11f, 0x1.57689c0000000p-10f, 0x1.0774680000000p-9f, 0x1.704ff40000000p-9f,
    0x1.e4f7660000000p-9f, 0x1.3165d40000000p-8f, 0x1.74e65c0000000p-8f, 0x1.bcfd4c0000000p-8f,
    0x1.0481700000000p-7f, 0x1.2c7b8a0000000p-7f, 0x1.566cf40000000p-7f, 0x1.8255b00000000p-7f,
    0x1.af8df80000000p-7f, 0x1.debd900000000p-7f, 0x1.079e5a0000000p-6f, 0x1.20d9940000000p-6f,
    0x1.3a92a40000000p-6f, 0x1.55475a0000000p-6f, 0x1.7079e60000000p-6f, 0x1.8c7e280000000p-6f,
    0x1.a92a300000000p-6f, 0x1.c67dfe0000000p-6f, 0x1.e479920000000p-6f, 0x1.01797c0000000p-5f,
    0x1.111f0c0000000p-5f, 0x1.2103860000000p-5f, 0x1.313be20000000p-5f, 0x1.41b3280000000p-5f,
    0x1.527e520000000p-5f, 0x1.6388660000000p-5f, 0x1.74e65c0000000p-5f, 0x1.86833c0000000p-5f,
    0x1.985f060000000p-5f, 0x1.aa8eb40000000p-5f, 0x1.bcfd4c0000000p-5f, 0x1.cfaace0000000p-5f,
    0x1.e2973a0000000p-5f, 0x1.f5c2900000000p-5f, 0x1.0496680000000p-4f, 0x1.0e6afc0000000p-4f,
    0x1.185f060000000p-4f, 0x1.2272860000000p-4f, 0x1.2ca57a0000000p-4f, 0x1.36ed680000000p-4f,
    0x1.415f460000000p-4f, 0x1.4be61c0000000p-4f, 0x1.568c6a0000000p-4f, 0x1.6147ae0000000p-4f,
    0x1.6c2ce40000000p-4f, 0x1.7727140000000p-4f, 0x1.8240b80000000p-4f, 0x1.8d6f540000000p-4f,
    0x1.98bd660000000p-4f, 0x1.a420700000000p-4f, 0x1.afa2f00000000p-4f, 0x1.bb44e60000000p-4f,
    0x1.c6fbd20000000p-4f, 0x1.d2c7b80000000p-4f, 0x1.deb3140000000p-4f, 0x1.eabde40000000p-4f,
    0x1.f6ddac0000000p-4f, 0x1.0189380000000p-3f, 0x1.07ae140000000p-3f, 0x1.0de2ac0000000p-3f,
    0x1.1426fe0000000p-3f, 0x1.1a708e0000000p-3f, 0x1.20c9da0000000p-3f, 0x1.272da20000000p-3f,
    0x1.2da1220000000p-3f, 0x1.3419e40000000p-3f, 0x1.3aa25e0000000p-3f, 0x1.413a920000000p-3f,
    0x1.47d8060000000p-3f, 0x1.4e85340000000p-3f, 0x1.5537a00000000p-3f, 0x1.5bf9c60000000p-3f,
    0x1.62c66a0000000p-3f, 0x1.69a2c60000000p-3f, 0x1.7084620000000p-3f, 0x1.77707a0000000p-3f,
    0x1.7e6c4c0000000p-3f, 0x1.856d5c0000000p-3f, 0x1.8c7e280000000p-3f, 0x1.9399700000000p-3f,
    0x1.9abf340000000p-3f, 0x1.a1ea360000000p-3f, 0x1.a924f20000000p-3f, 0x1.b06a2c0000000p-3f,
    0x1.b7b9e00000000p-3f, 0x1.bf14120000000p-3f, 0x1.c678c00000000p-3f, 0x1.cde2ac0000000p-3f,
    0x1.d55c520000000p-3f, 0x1.dce0760000000p-3f, 0x1.e46f160000000p-3f, 0x1.ec02f20000000p-3f,
    0x1.f3a68c0000000p-3f, 0x1.fb4f620000000p-3f, 0x1.01815a0000000p-2f, 0x1.0560420000000p-2f,
    0x1.0944680000000p-2f, 0x1.0d2dcc0000000p-2f, 0x1.111c6e0000000p-2f, 0x1.15104e0000000p-2f,
    0x1.1906cc0000000p-2f, 0x1.1d028a0000000p-2f, 0x1.2103860000000p-2f, 0x1.2509c00000000p-2f,
    0x1.2915380000000p-2f, 0x1.2d25ee0000000p-2f, 0x1.3139440000000p-2f, 0x1.3551d60000000p-2f,
    0x1.396fa80000000p-2f, 0x1.3d90180000000p-2f, 0x1.41b8660000000p-2f, 0x1.45e3540000000p-2f,
    0x1.4a13800000000p-2f, 0x1.4e464a0000000p-2f, 0x1.5280f20000000p-2f, 0x1.56be380000000p-2f,
    0x1.5b00bc0000000p-2f, 0x1.5f45e00000000p-2f, 0x1.6390420000000p-2f, 0x1.67dfe40000000p-2f,
    0x1.6c34c20000000p-2f, 0x1.708c400000000p-2f, 0x1.74e8fc0000000p-2f, 0x1.794af40000000p-2f,
    0x1.7daf8e0000000p-2f, 0x1.8219660000000p-2f, 0x1.8685dc0000000p-2f, 0x1.8afa300000000p-2f,
    0x1.8f6e820000000p-2f, 0x1.93eab40000000p-2f, 0x1.9869840000000p-2f, 0x1.9ced920000000p-2f,
    0x1.a1743e0000000p-2f, 0x1.a6002a0000000p-2f, 0x1.aa8eb40000000p-2f, 0x1.af227e0000000p-2f,
    0x1.b3bb840000000p-2f, 0x1.b8572a0000000p-2f, 0x1.bcf80e0000000p-2f, 0x1.c19e300000000p-2f,
    0x1.c646f20000000p-2f, 0x1.caf2520000000p-2f, 0x1.cfa2f00000000p-2f, 0x1.d458ce0000000p-2f,
    0x1.d911480000000p-2f, 0x1.ddcf040000000p-2f, 0x1.e28f5c0000000p-2f, 0x1.e754f40000000p-2f,
    0x1.ec1fc80000000p-2f, 0x1.f0ea9e0000000p-2f, 0x1.f5bd520000000p-2f, 0x1.fa92a40000000p-2f,
    0x1.ff6a940000000p-2f, 0x1.0223e20000000p-1f, 0x1.0493c80000000p-1f, 0x1.07064e0000000p-1f,
    0x1.097b740000000p-1f, 0x1.0bf09a0000000p-1f, 0x1.0e69ae0000000p-1f, 0x1.10e4100000000p-1f,
    0x1.135fc40000000p-1f, 0x1.15de160000000p-1f, 0x1.185db80000000p-1f, 0x1.1adea80000000p-1f,
    0x1.1d62380000000p-1f, 0x1.1fe8680000000p-1f, 0x1.226fe80000000p-1f, 0x1.24f8b60000000p-1f,
    0x1.2784240000000p-1f, 0x1.2a12300000000p-1f, 0x1.2ca03c0000000p-1f, 0x1.2f30e80000000p-1f,
    0x1.31c4320000000p-1f, 0x1.3458ce0000000p-1f, 0x1.36eeb80000000p-1f, 0x1.3987400000000p-1f,
    0x1.3c21180000000p-1f, 0x1.3ebd900000000p-1f, 0x1.415b580000000p-1f, 0x1.43fa6e0000000p-1f,
    0x1.469c240000000p-1f, 0x1.493f2a0000000p-1f, 0x1.4be4ce0000000p-1f, 0x1.4e8a720000000p-1f,
    0x1.5134040000000p-1f, 0x1.53dd980000000p-1f, 0x1.5689ca0000000p-1f, 0x1.59389c0000000p-1f,
    0x1.5be76c0000000p-1f, 0x1.5e98dc0000000p-1f, 0x1.614cec0000000p-1f, 0x1.64024c0000000p-1f,
    0x1.66b8fa0000000p-1f, 0x1.6970f80000000p-1f, 0x1.6c2b940000000p-1f, 0x1.6ee7820000000p-1f,
    0x1.71a60e0000000p-1f, 0x1.74649a0000000p-1f, 0x1.7725c40000000p-1f, 0x1.79e98e0000000p-1f,
    0x1.7caea80000000p-1f, 0x1.7f75100000000p-1f, 0x1.823cc80000000p-1f, 0x1.8507200000000p-1f,
    0x1.87d2c80000000p-1f, 0x1.8a9fbe0000000p-1f, 0x1.8d6e040000000p-1f, 0x1.903eea0000000p-1f,
    0x1.93126e0000000p-1f, 0x1.95e5f40000000p-1f, 0x1.98bc160000000p-1f, 0x1.9b938a0000000p-1f,
    0x1.9e6c4c0000000p-1f, 0x1.a147ae0000000p-1f, 0x1.a423100000000p-1f, 0x1.a702600000000p-1f,
    0x1.a9e1b00000000p-1f, 0x1.acc3a00000000p-1f, 0x1.afa6de0000000p-1f, 0x1.b28b6e0000000p-1f,
    0x1.b5714c0000000p-1f, 0x1.b859c80000000p-1f, 0x1.bb43960000000p-1f, 0x1.be2eb20000000p-1f,
    0x1.c11b1e0000000p-1f, 0x1.c40a280000000p-1f, 0x1.c6fa820000000p-1f, 0x1.c9ec2c0000000p-1f,
    0x1.cce0760000000p-1f, 0x1.cfd4c00000000p-1f, 0x1.d2cba80000000p-1f, 0x1.d5c3de0000000p-1f,
    0x1.d8beb60000000p-1f, 0x1.dbb98c0000000p-1f, 0x1.deb7020000000p-1f, 0x1.e1b5c80000000p-1f,
    0x1.e4b5dc0000000p-1f, 0x1.e7b7420000000p-1f, 0x1.eabb440000000p-1f, 0x1.edc0980000000p-1f,
    0x1.f0c73a0000000p-1f, 0x1.f3cf2c0000000p-1f, 0x1.f6d9be0000000p-1f, 0x1.f9e4500000000p-1f,
    0x1.fcf1800000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
};
static const float tone_curve[] = {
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

static void init_tone(void)
{
    uintptr_t r0 = 0, r1 = 0, r2 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    ; /* 0x24660: vpush {d8, d9, d10, d11} */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x24664: ldr r2, [pc, #0x13c] */
    s4 = 0x1.e56c500000000p-5f; /* 0x24666: vldr s4, [pc, #228] */
    s5 = -0x1.828f160000000p-5f; /* 0x2466a: vldr s5, [pc, #228] */
    s1 = *(float *)(r2 + (24)); /* 0x2466e: vldr s1, [r2, #24] */
    s18 = -0x1.e56c500000000p-5f; /* 0x24672: vldr s18, [pc, #224] */
    s22 = 0x1.828f160000000p-5f; /* 0x24676: vldr s22, [pc, #224] */
    s0 = (s1 * s1); /* 0x2467a: vmul.f32 s0, s1, s1 */
    s21 = -0x1.56c2e80000000p+1f; /* 0x2467e: vldr s21, [pc, #220] */
    s19 = -0x1.6767360000000p-1f; /* 0x24682: vldr s19, [pc, #224] */
    s2 = 0x1.fe239c0000000p-5f; /* 0x24686: vldr s2, [pc, #224] */
    s4 = (s0 * s4); /* 0x2468a: vmul.f32 s4, s0, s4 */
    s5 = (s0 * s5); /* 0x2468e: vmul.f32 s5, s0, s5 */
    s18 = (s0 * s18); /* 0x24692: vmul.f32 s18, s0, s18 */
    s20 = 0x1.309cb20000000p+1f; /* 0x24696: vldr s20, [pc, #200] */
    s3 = 0x1.69d7c60000000p-5f; /* 0x2469a: vldr s3, [pc, #208] */
    s22 = (s0 * s22); /* 0x2469e: vmul.f32 s22, s0, s22 */
    s21 = (s0 * s21); /* 0x246a2: vmul.f32 s21, s0, s21 */
    s19 = (s0 * s19); /* 0x246a6: vmul.f32 s19, s0, s19 */
    s20 = (s0 * s20); /* 0x246aa: vmul.f32 s20, s0, s20 */
    s4 = s4 - (s1 * s2); /* 0x246ae: vmls.f32 s4, s1, s2 */
    s17 = 0x1.f0d49c0000000p-1f; /* 0x246b2: vldr s17, [pc, #188] */
    s11 = 0x1.53bdc60000000p+1f; /* 0x246b6: vldr s11, [pc, #188] */
    s13 = 0x1.34678c0000000p+1f; /* 0x246ba: vldr s13, [pc, #188] */
    s15 = 0x1.737bae0000000p-1f; /* 0x246be: vldr s15, [pc, #188] */
    s5 = s5 + (s1 * s3); /* 0x246c2: vmla.f32 s5, s1, s3 */
    s18 = s18 + (s1 * s2); /* 0x246c6: vmla.f32 s18, s1, s2 */
    s6 = 0x1.5997320000000p-9f; /* 0x246ca: vldr s6, [pc, #180] */
    s22 = s22 - (s1 * s3); /* 0x246ce: vmls.f32 s22, s1, s3 */
    s7 = 0x1.977fec0000000p-12f; /* 0x246d2: vldr s7, [pc, #176] */
    s0 = s0 - (s1 * s17); /* 0x246d6: vmls.f32 s0, s1, s17 */
    s21 = s21 + (s1 * s11); /* 0x246da: vmla.f32 s21, s1, s11 */
    s20 = s20 - (s1 * s13); /* 0x246de: vmls.f32 s20, s1, s13 */
    s19 = s19 + (s1 * s15); /* 0x246e2: vmla.f32 s19, s1, s15 */
    s8 = 0x1.172a940000000p-9f; /* 0x246e6: vldr s8, [pc, #160] */
    r0 = (uintptr_t)((uint8_t *)state + 136); /* 0x246ea: ldr r0, [pc, #0xb4] */
    s9 = 0x1.ef93a40000000p-14f; /* 0x246ec: vldr s9, [pc, #156] */
    s1 = (s4 - s6); /* 0x246f0: vsub.f32 s1, s4, s6 */
    s10 = 0x1.2f9c920000000p-4f; /* 0x246f4: vldr s10, [pc, #152] */
    s2 = (s5 - s7); /* 0x246f8: vsub.f32 s2, s5, s7 */
    s12 = 0x1.9cb0540000000p-4f; /* 0x246fc: vldr s12, [pc, #148] */
    s3 = (s18 + s8); /* 0x24700: vadd.f32 s3, s18, s8 */
    s14 = 0x1.7c9d680000000p-8f; /* 0x24704: vldr s14, [pc, #144] */
    s4 = (s22 - s9); /* 0x24708: vsub.f32 s4, s22, s9 */
    *(float *)(r0 + (0)) = s1; /* 0x2470c: vstr s1, [r0] */
    s16 = 0x1.65c2de0000000p-6f; /* 0x24710: vldr s16, [pc, #136] */
    s0 = (s0 - s10); /* 0x24714: vsub.f32 s0, s0, s10 */
    *(float *)(r0 + (4)) = s2; /* 0x24718: vstr s2, [r0, #4] */
    s5 = (s21 + s12); /* 0x2471c: vadd.f32 s5, s21, s12 */
    *(float *)(r0 + (8)) = s3; /* 0x24720: vstr s3, [r0, #8] */
    r1 = r0 + (0x10); /* 0x24724: add.w r1, r0, #0x10 */
    s6 = (s20 - s14); /* 0x24728: vsub.f32 s6, s20, s14 */
    *(float *)(r0 + (12)) = s4; /* 0x2472c: vstr s4, [r0, #12] */
    s7 = (s19 - s16); /* 0x24730: vsub.f32 s7, s19, s16 */
    *(float *)(r1 + (0)) = s0; /* 0x24734: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x24738: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s6; /* 0x2473c: vstr s6, [r1, #8] */
    *(float *)(r1 + (12)) = s7; /* 0x24740: vstr s7, [r1, #12] */
    ; /* 0x24744: vpop {d8, d9, d10, d11} */
    return; /* 0x24748: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23cd8: push {r4, r5, r6, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23cda: ldr r2, [pc, #0x1f0] */
    r3 = (uintptr_t)((const uint8_t *)tone_curve + 0); /* 0x23cdc: ldr r3, [pc, #0x1f4] */
    ; /* 0x23cde: vpush {d8, d9} */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x23ce2: ldrh r1, [r0] */
    r1 = r2 + (((uint32_t)r1 << 2)); /* 0x23ce4: add.w r1, r2, r1, lsl #2 */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x23ce8: ldr r2, [pc, #0x1e4] */
    s16 = *(float *)(r1 + (0)); /* 0x23cea: vldr s16, [r1] */
    *(float *)(r2 + (16)) = s16; /* 0x23cee: vstr s16, [r2, #16] */
    r1 = *(uint16_t *)(r0 + (0x2)); /* 0x23cf2: ldrh r1, [r0, #0x2] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x23cf4: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x23cf8: vldr s0, [r1] */
    *(float *)(r2 + (24)) = s0; /* 0x23cfc: vstr s0, [r2, #24] */
    r0 = *(uint16_t *)(r0 + (0x4)); /* 0x23d00: ldrh r0, [r0, #0x4] */
    s0 = 0x0.0p+0f; /* 0x23d02: vldr s0, [pc, #468] */
    s1 = from_bits(r0); /* 0x23d06: vmov s1, r0 */
    r1 = (uintptr_t)((const uint8_t *)volume_scale_and_fir + 0); /* 0x23d0a: ldr r1, [pc, #0x1d0] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x23d0c: movs r0, #0x0 */
    s1 = (float)to_bits(s1); /* 0x23d0e: vcvt.f32.u32 s1, s1 */
    s2 = *(float *)(r1 + (0)); /* 0x23d12: vldr s2, [r1] */
    r1 = (uintptr_t)((uint8_t *)state + 100); /* 0x23d16: ldr r1, [pc, #0x1c8] */
    s1 = (s1 * s2); /* 0x23d18: vmul.f32 s1, s1, s2 */
    *(float *)(r2 + (32)) = s1; /* 0x23d1c: vstr s1, [r2, #32] */
    *(float *)(r2 + (4)) = s0; /* 0x23d20: vstr s0, [r2, #4] */
    *(float *)(r2 + (8)) = s0; /* 0x23d24: vstr s0, [r2, #8] */
    *(AliasWord *)(r1 + (0xc)) = r0; /* 0x23d28: str r0, [r1, #0xc] */
    *(AliasWord *)(r1 + (0x10)) = r0; /* 0x23d2a: str r0, [r1, #0x10] */
    *(AliasWord *)(r1 + (0x14)) = r0; /* 0x23d2c: str r0, [r1, #0x14] */
    *(AliasWord *)(r1 + (0x18)) = r0; /* 0x23d2e: str r0, [r1, #0x18] */
    *(AliasWord *)(r1 + (0x1c)) = r0; /* 0x23d30: str r0, [r1, #0x1c] */
    *(AliasWord *)(r1 + (0x20)) = r0; /* 0x23d32: str r0, [r1, #0x20] */
    *(AliasWord *)(r2 + (0x34)) = r0; /* 0x23d34: str r0, [r2, #0x34] */
    *(AliasWord *)(r2 + (0x38)) = r0; /* 0x23d36: str r0, [r2, #0x38] */
    *(AliasWord *)(r2 + (0x3c)) = r0; /* 0x23d38: str r0, [r2, #0x3c] */
    *(AliasWord *)(r2 + (0x40)) = r0; /* 0x23d3a: str r0, [r2, #0x40] */
    *(AliasWord *)(r1 + (0x44)) = r0; /* 0x23d3c: str r0, [r1, #0x44] */
    *(AliasWord *)(r1 + (0x48)) = r0; /* 0x23d3e: str r0, [r1, #0x48] */
    *(AliasWord *)(r1 + (0x4c)) = r0; /* 0x23d40: str r0, [r1, #0x4c] */
    *(AliasWord *)(r1 + (0x50)) = r0; /* 0x23d42: str r0, [r1, #0x50] */
    *(AliasWord *)(r1 + (0x54)) = r0; /* 0x23d44: str r0, [r1, #0x54] */
    *(AliasWord *)(r1 + (0x58)) = r0; /* 0x23d46: str r0, [r1, #0x58] */
    *(AliasWord *)(r1 + (0x5c)) = r0; /* 0x23d48: str r0, [r1, #0x5c] */
    *(AliasWord *)(r1 + (0x60)) = r0; /* 0x23d4a: str r0, [r1, #0x60] */
    *(AliasWord *)(r1 + (0x70)) = r0; /* 0x23d4c: str r0, [r1, #0x70] */
    *(AliasWord *)(r1 + (0x74)) = r0; /* 0x23d4e: str r0, [r1, #0x74] */
    *(AliasWord *)(r1 + (0x78)) = r0; /* 0x23d50: str r0, [r1, #0x78] */
    *(AliasWord *)(r1 + (0x7c)) = r0; /* 0x23d52: str r0, [r1, #0x7c] */
    *(AliasWord *)(r1 + (0x80)) = r0; /* 0x23d54: str.w r0, [r1, #0x80] */
    *(AliasWord *)(r1 + (0x84)) = r0; /* 0x23d58: str.w r0, [r1, #0x84] */
    *(AliasWord *)(r1 + (0x94)) = r0; /* 0x23d5c: str.w r0, [r1, #0x94] */
    *(AliasWord *)(r1 + (0x98)) = r0; /* 0x23d60: str.w r0, [r1, #0x98] */
    *(AliasWord *)(r1 + (0x9c)) = r0; /* 0x23d64: str.w r0, [r1, #0x9c] */
    *(AliasWord *)(r1 + (0xa0)) = r0; /* 0x23d68: str.w r0, [r1, #0xa0] */
    *(AliasWord *)(r1 + (0xa4)) = r0; /* 0x23d6c: str.w r0, [r1, #0xa4] */
    *(AliasWord *)(r1 + (0xa8)) = r0; /* 0x23d70: str.w r0, [r1, #0xa8] */
    *(AliasWord *)(r1 + (0xb8)) = r0; /* 0x23d74: str.w r0, [r1, #0xb8] */
    *(AliasWord *)(r1 + (0xbc)) = r0; /* 0x23d78: str.w r0, [r1, #0xbc] */
    *(AliasWord *)(r1 + (0xc0)) = r0; /* 0x23d7c: str.w r0, [r1, #0xc0] */
    *(AliasWord *)(r1 + (0xc4)) = r0; /* 0x23d80: str.w r0, [r1, #0xc4] */
    *(AliasWord *)(r1 + (0xc8)) = r0; /* 0x23d84: str.w r0, [r1, #0xc8] */
    *(AliasWord *)(r1 + (0xcc)) = r0; /* 0x23d88: str.w r0, [r1, #0xcc] */
    *(AliasWord *)(r1 + (0xdc)) = r0; /* 0x23d8c: str.w r0, [r1, #0xdc] */
    *(AliasWord *)(r1 + (0xe0)) = r0; /* 0x23d90: str.w r0, [r1, #0xe0] */
    *(AliasWord *)(r1 + (0xe4)) = r0; /* 0x23d94: str.w r0, [r1, #0xe4] */
    *(AliasWord *)(r1 + (0xe8)) = r0; /* 0x23d98: str.w r0, [r1, #0xe8] */
    *(AliasWord *)(r1 + (0xec)) = r0; /* 0x23d9c: str.w r0, [r1, #0xec] */
    *(AliasWord *)(r1 + (0xf0)) = r0; /* 0x23da0: str.w r0, [r1, #0xf0] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23da4: movs r1, #0xa0 */
    r0 = (uintptr_t)((uint8_t *)state + 344); /* 0x23da6: ldr r0, [pc, #0x13c] */
    memset((void*)r0, 0, r1); /* 0x23da8: bl 0x2392c */
    s0 = 0x1.e516800000000p-1f; /* 0x23dac: vldr s0, [pc, #312] */
    r0 = (uintptr_t)((uint8_t *)state + 100); /* 0x23db0: ldr r0, [pc, #0x12c] */
    s1 = -0x1.a7647e0000000p+0f; /* 0x23db2: vldr s1, [pc, #312] */
    s2 = 0x1.69b27e0000000p-1f; /* 0x23db6: vldr s2, [pc, #312] */
    s3 = -0x1.bb39620000000p+0f; /* 0x23dba: vldr s3, [pc, #312] */
    r1 = (uintptr_t)((uint8_t *)state + 36); /* 0x23dbe: ldr r1, [pc, #0x138] */
    s4 = 0x1.78b82c0000000p-1f; /* 0x23dc0: vldr s4, [pc, #312] */
    *(float *)(r0 + (0)) = s0; /* 0x23dc4: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23dc8: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x23dcc: vstr s2, [r0, #8] */
    *(float *)(r1 + (0)) = s3; /* 0x23dd0: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s4; /* 0x23dd4: vstr s4, [r1, #4] */
    s3 = 0x1.94c1e40000000p+7f; /* 0x23dd8: vldr s3, [pc, #292] */
    s0 = 0x1.eb6c7e0000000p+2f; /* 0x23ddc: vldr s0, [pc, #292] */
    s2 = -0x1.94c1e40000000p+7f; /* 0x23de0: vldr s2, [pc, #292] */
    s1 = 0x1.e52cc20000000p+2f; /* 0x23de4: vldr s1, [pc, #292] */
    s0 = s0 + (s16 * s3); /* 0x23de8: vmla.f32 s0, s16, s3 */
    r0 = r1 + (0x8); /* 0x23dec: add.w r0, r1, #0x8 */
    s3 = -0x1.ce021e0000000p-1f; /* 0x23df0: vldr s3, [pc, #284] */
    s1 = -s1 + (s16 * s2); /* 0x23df4: vnmls.f32 s1, s16, s2 */
    *(float *)(r0 + (0)) = s0; /* 0x23df8: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x23dfc: vstr s1, [r0, #4] */
    flags_sub(r0, 0x2c, &n, &z, &c, &v); r0 = r0 - (0x2c); /* 0x23e00: subs r0, #0x2c */
    *(float *)(r0 + (0)) = s3; /* 0x23e02: vstr s3, [r0] */
    init_tone(); /* 0x23e06: bl 0x24660 */
    s0 = 0x1.7a99780000000p+0f; /* 0x23e0a: vldr s0, [pc, #264] */
    s1 = 0x1.48e7980000000p-1f; /* 0x23e0e: vldr s1, [pc, #264] */
    r0 = (uintptr_t)((uint8_t *)state + 200); /* 0x23e12: ldr r0, [pc, #0x108] */
    s2 = -0x1.2d8eb00000000p+0f; /* 0x23e14: vldr s2, [pc, #264] */
    s3 = 0x1.1254860000000p-1f; /* 0x23e18: vldr s3, [pc, #264] */
    r12 = (uintptr_t)((uint8_t *)state + 68); /* 0x23e1c: ldr.w r12, [pc, #0x10c] */
    r1 = r0 + (0x24); /* 0x23e20: add.w r1, r0, #0x24 */
    *(float *)(r0 + (0)) = s1; /* 0x23e24: vstr s1, [r0] */
    s4 = -0x1.e67ad80000000p+0f; /* 0x23e28: vldr s4, [pc, #252] */
    *(float *)(r0 + (4)) = s2; /* 0x23e2c: vstr s2, [r0, #4] */
    s5 = 0x1.cd89fe0000000p-1f; /* 0x23e30: vldr s5, [pc, #252] */
    *(float *)(r0 + (8)) = s3; /* 0x23e34: vstr s3, [r0, #8] */
    s6 = 0x1.82c3ac0000000p-1f; /* 0x23e38: vldr s6, [pc, #248] */
    *(float *)(r12 + (0)) = s4; /* 0x23e3c: vstr s4, [r12] */
    s7 = -0x1.7a99780000000p+0f; /* 0x23e40: vldr s7, [pc, #244] */
    *(float *)(r12 + (4)) = s5; /* 0x23e44: vstr s5, [r12, #4] */
    s8 = 0x1.72c69e0000000p-1f; /* 0x23e48: vldr s8, [pc, #240] */
    *(float *)(r1 + (0)) = s6; /* 0x23e4c: vstr s6, [r1] */
    r4 = r12 + (0x8); /* 0x23e50: add.w r4, r12, #0x8 */
    s9 = -0x1.ea13de0000000p+0f; /* 0x23e54: vldr s9, [pc, #232] */
    *(float *)(r1 + (4)) = s7; /* 0x23e58: vstr s7, [r1, #4] */
    s10 = 0x1.d49eb00000000p-1f; /* 0x23e5c: vldr s10, [pc, #228] */
    *(float *)(r1 + (8)) = s8; /* 0x23e60: vstr s8, [r1, #8] */
    *(float *)(r4 + (0)) = s9; /* 0x23e64: vstr s9, [r4] */
    r2 = r0 + (0x48); /* 0x23e68: add.w r2, r0, #0x48 */
    s11 = -0x1.5caf540000000p+0f; /* 0x23e6c: vldr s11, [pc, #216] */
    *(float *)(r4 + (4)) = s10; /* 0x23e70: vstr s10, [r4, #4] */
    s12 = 0x1.c939a80000000p-3f; /* 0x23e74: vldr s12, [pc, #212] */
    *(float *)(r2 + (0)) = s0; /* 0x23e78: vstr s0, [r2] */
    s13 = -0x1.771e6a0000000p-1f; /* 0x23e7c: vldr s13, [pc, #208] */
    *(float *)(r2 + (4)) = s11; /* 0x23e80: vstr s11, [r2, #4] */
    r5 = r4 + (0x8); /* 0x23e84: add.w r5, r4, #0x8 */
    s14 = 0x1.fff5f00000000p-5f; /* 0x23e88: vldr s14, [pc, #200] */
    *(float *)(r2 + (8)) = s12; /* 0x23e8c: vstr s12, [r2, #8] */
    *(float *)(r5 + (0)) = s13; /* 0x23e90: vstr s13, [r5] */
    r3 = r0 + (0x6c); /* 0x23e94: add.w r3, r0, #0x6c */
    s15 = -0x1.7c774a0000000p-6f; /* 0x23e98: vldr s15, [pc, #188] */
    *(float *)(r5 + (4)) = s14; /* 0x23e9c: vstr s14, [r5, #4] */
    s16 = 0x1.b6ef140000000p-13f; /* 0x23ea0: vldr s16, [pc, #184] */
    *(float *)(r3 + (0)) = s0; /* 0x23ea4: vstr s0, [r3] */
    s17 = -0x1.15b8ce0000000p-3f; /* 0x23ea8: vldr s17, [pc, #180] */
    *(float *)(r3 + (4)) = s15; /* 0x23eac: vstr s15, [r3, #4] */
    r6 = r4 + (0x10); /* 0x23eb0: add.w r6, r4, #0x10 */
    s18 = 0x1.c9aada0000000p-7f; /* 0x23eb4: vldr s18, [pc, #172] */
    *(float *)(r3 + (8)) = s16; /* 0x23eb8: vstr s16, [r3, #8] */
    *(float *)(r6 + (0)) = s17; /* 0x23ebc: vstr s17, [r6] */
    *(float *)(r6 + (4)) = s18; /* 0x23ec0: vstr s18, [r6, #4] */
    ; /* 0x23ec4: vpop {d8, d9} */
    return; /* 0x23ec8: pop {r4, r5, r6, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r11 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23f68: push.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    r10 = r0; /* 0x23f6c: mov r10, r0 */
    r9 = r1; /* 0x23f6e: mov r9, r1 */
    ; /* 0x23f70: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x23f74: ldrh r0, [r2] */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x23f76: ldr r5, [pc, #0x3f8] */
    s16 = 0x0.0p+0f; /* 0x23f78: vldr s16, [pc, #1016] */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23f7c: ldr r1, [pc, #0x3f8] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23f7e: movs r4, #0x0 */
    r11 = (uintptr_t)on;
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x23f84: add.w r0, r1, r0, lsl #2 */
    r1 = (uintptr_t)((const uint8_t *)tone_curve + 0); /* 0x23f88: ldr r1, [pc, #0x3f0] */
    s0 = *(float *)(r0 + (0)); /* 0x23f8a: vldr s0, [r0] */
    *(float *)(r5 + (12)) = s0; /* 0x23f8e: vstr s0, [r5, #12] */
    r0 = *(uint16_t *)(r2 + (0x2)); /* 0x23f92: ldrh r0, [r2, #0x2] */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x23f94: add.w r0, r1, r0, lsl #2 */
    r1 = (uintptr_t)((const uint8_t *)volume_scale_and_fir + 0); /* 0x23f98: ldr r1, [pc, #0x3e4] */
    s0 = *(float *)(r0 + (0)); /* 0x23f9a: vldr s0, [r0] */
    *(float *)(r5 + (20)) = s0; /* 0x23f9e: vstr s0, [r5, #20] */
    r0 = *(uint16_t *)(r2 + (0x4)); /* 0x23fa2: ldrh r0, [r2, #0x4] */
    s1 = *(float *)(r1 + (0)); /* 0x23fa4: vldr s1, [r1] */
    s0 = from_bits(r0); /* 0x23fa8: vmov s0, r0 */
    s0 = (float)to_bits(s0); /* 0x23fac: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x23fb0: vmul.f32 s0, s0, s1 */
    *(float *)(r5 + (28)) = s0; /* 0x23fb4: vstr s0, [r5, #28] */
    s1 = *(float *)(r5 + (32)); /* 0x23fb8: vldr s1, [r5, #32] */
    s2 = 0x1.47ae140000000p-8f; /* 0x23fbc: vldr s2, [pc, #964] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23fc0: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fc4: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23ff2; } /* 0x23fc8: beq 0x23ff2 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23fca: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fce: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23fe4; } /* 0x23fd2: ble 0x23fe4 */
    s1 = (s1 + s2); /* 0x23fd4: vadd.f32 s1, s1, s2 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23fd8: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fdc: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23ff6; } /* 0x23fe0: ble 0x23ff6 */
    goto L23ff2; /* 0x23fe2: b 0x23ff2 */
L23fe4: s1 = (s1 - s2); /* 0x23fe4: vsub.f32 s1, s1, s2 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23fe8: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fec: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23ff6; } /* 0x23ff0: bhs 0x23ff6 */
L23ff2: s1 = s0; /* 0x23ff2: vmov.f32 s1, s0 */
L23ff6: flags_sub(r9, 0x0, &n, &z, &c, &v); /* 0x23ff6: cmp.w r9, #0x0 */
    *(float *)(r5 + (32)) = s1; /* 0x23ffa: vstr s1, [r5, #32] */
    ; /* 0x23ffe: itt le */
    ; /* 0x24000: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x24004: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s19 = 0x1.e56c500000000p-5f; /* 0x24008: vldr s19, [pc, #892] */
    s18 = 0x1.fe239c0000000p-5f; /* 0x2400c: vldr s18, [pc, #892] */
    s20 = 0x1.5997320000000p-9f; /* 0x24010: vldr s20, [pc, #892] */
    s21 = -0x1.828f160000000p-5f; /* 0x24014: vldr s21, [pc, #892] */
    s17 = 0x1.69d7c60000000p-5f; /* 0x24018: vldr s17, [pc, #892] */
L2401c: r0 = *(uint8_t *)(r11 + (0)); /* 0x2401c: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x24020: cmp r0, #0x0 */
    if (z) { goto L2463a; } /* 0x24022: beq.w 0x2463a */
    s1 = *(float *)(r5 + (16)); /* 0x24026: vldr s1, [r5, #16] */
    s0 = *(float *)(r5 + (12)); /* 0x2402a: vldr s0, [r5, #12] */
    r8 = r10 + (((uint32_t)r4 << 2)); /* 0x2402e: add.w r8, r10, r4, lsl #2 */
    s2 = *(float *)(r8 + (0)); /* 0x24032: vldr s2, [r8] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24036: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2403a: vmrs APSR_nzcv, fpscr */
    if (z) { goto L24070; } /* 0x2403e: beq 0x24070 */
    *(float *)(r5 + (16)) = s0; /* 0x24040: vstr s0, [r5, #16] */
    s5 = 0x1.94c1e40000000p+7f; /* 0x24044: vldr s5, [pc, #852] */
    s1 = 0x1.eb6c7e0000000p+2f; /* 0x24048: vldr s1, [pc, #852] */
    s6 = -0x1.94c1e40000000p+7f; /* 0x2404c: vldr s6, [pc, #852] */
    s4 = 0x1.e52cc20000000p+2f; /* 0x24050: vldr s4, [pc, #852] */
    r0 = (uintptr_t)((uint8_t *)state + 44); /* 0x24054: ldr r0, [pc, #0x354] */
    s3 = -0x1.ce021e0000000p-1f; /* 0x24056: vldr s3, [pc, #856] */
    s1 = s1 + (s0 * s5); /* 0x2405a: vmla.f32 s1, s0, s5 */
    s4 = -s4 + (s0 * s6); /* 0x2405e: vnmls.f32 s4, s0, s6 */
    *(float *)(r0 + (0)) = s1; /* 0x24062: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x24066: vstr s4, [r0, #4] */
    flags_sub(r0, 0x2c, &n, &z, &c, &v); r0 = r0 - (0x2c); /* 0x2406a: subs r0, #0x2c */
    *(float *)(r0 + (0)) = s3; /* 0x2406c: vstr s3, [r0] */
L24070: s1 = *(float *)(r5 + (24)); /* 0x24070: vldr s1, [r5, #24] */
    s0 = *(float *)(r5 + (20)); /* 0x24074: vldr s0, [r5, #20] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24078: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2407c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L2414c; } /* 0x24080: beq 0x2414c */
    *(float *)(r5 + (24)) = s0; /* 0x24082: vstr s0, [r5, #24] */
    s6 = -0x1.e56c500000000p-5f; /* 0x24086: vldr s6, [pc, #812] */
    s8 = 0x1.828f160000000p-5f; /* 0x2408a: vldr s8, [pc, #812] */
    s11 = -0x1.56c2e80000000p+1f; /* 0x2408e: vldr s11, [pc, #812] */
    s12 = 0x1.309cb20000000p+1f; /* 0x24092: vldr s12, [pc, #812] */
    s13 = -0x1.6767360000000p-1f; /* 0x24096: vldr s13, [pc, #812] */
    s10 = 0x1.f0d49c0000000p-1f; /* 0x2409a: vldr s10, [pc, #812] */
    s15 = 0x1.53bdc60000000p+1f; /* 0x2409e: vldr s15, [pc, #812] */
    s23 = 0x1.34678c0000000p+1f; /* 0x240a2: vldr s23, [pc, #812] */
    s25 = 0x1.737bae0000000p-1f; /* 0x240a6: vldr s25, [pc, #812] */
    s5 = 0x1.977fec0000000p-12f; /* 0x240aa: vldr s5, [pc, #812] */
    s7 = 0x1.172a940000000p-9f; /* 0x240ae: vldr s7, [pc, #812] */
    s9 = 0x1.ef93a40000000p-14f; /* 0x240b2: vldr s9, [pc, #812] */
    s14 = 0x1.2f9c920000000p-4f; /* 0x240b6: vldr s14, [pc, #812] */
    s22 = 0x1.9cb0540000000p-4f; /* 0x240ba: vldr s22, [pc, #812] */
    s24 = 0x1.7c9d680000000p-8f; /* 0x240be: vldr s24, [pc, #812] */
    s26 = 0x1.65c2de0000000p-6f; /* 0x240c2: vldr s26, [pc, #812] */
    s1 = (s0 * s0); /* 0x240c6: vmul.f32 s1, s0, s0 */
    r0 = (uintptr_t)((uint8_t *)state + 136); /* 0x240ca: ldr r0, [pc, #0x328] */
    r1 = r0 + (0x10); /* 0x240cc: add.w r1, r0, #0x10 */
    s3 = (s1 * s19); /* 0x240d0: vmul.f32 s3, s1, s19 */
    s4 = (s1 * s21); /* 0x240d4: vmul.f32 s4, s1, s21 */
    s8 = (s1 * s8); /* 0x240d8: vmul.f32 s8, s1, s8 */
    s6 = (s1 * s6); /* 0x240dc: vmul.f32 s6, s1, s6 */
    s13 = (s1 * s13); /* 0x240e0: vmul.f32 s13, s1, s13 */
    s11 = (s1 * s11); /* 0x240e4: vmul.f32 s11, s1, s11 */
    s12 = (s1 * s12); /* 0x240e8: vmul.f32 s12, s1, s12 */
    s3 = s3 - (s0 * s18); /* 0x240ec: vmls.f32 s3, s0, s18 */
    s4 = s4 + (s0 * s17); /* 0x240f0: vmla.f32 s4, s0, s17 */
    s6 = s6 + (s0 * s18); /* 0x240f4: vmla.f32 s6, s0, s18 */
    s8 = s8 - (s0 * s17); /* 0x240f8: vmls.f32 s8, s0, s17 */
    s1 = s1 - (s0 * s10); /* 0x240fc: vmls.f32 s1, s0, s10 */
    s13 = s13 + (s0 * s25); /* 0x24100: vmla.f32 s13, s0, s25 */
    s11 = s11 + (s0 * s15); /* 0x24104: vmla.f32 s11, s0, s15 */
    s12 = s12 - (s0 * s23); /* 0x24108: vmls.f32 s12, s0, s23 */
    s0 = (s3 - s20); /* 0x2410c: vsub.f32 s0, s3, s20 */
    s5 = (s4 - s5); /* 0x24110: vsub.f32 s5, s4, s5 */
    s3 = (s6 + s7); /* 0x24114: vadd.f32 s3, s6, s7 */
    s4 = (s8 - s9); /* 0x24118: vsub.f32 s4, s8, s9 */
    *(float *)(r0 + (0)) = s0; /* 0x2411c: vstr s0, [r0] */
    s1 = (s1 - s14); /* 0x24120: vsub.f32 s1, s1, s14 */
    *(float *)(r0 + (4)) = s5; /* 0x24124: vstr s5, [r0, #4] */
    s6 = (s11 + s22); /* 0x24128: vadd.f32 s6, s11, s22 */
    *(float *)(r0 + (8)) = s3; /* 0x2412c: vstr s3, [r0, #8] */
    s7 = (s12 - s24); /* 0x24130: vsub.f32 s7, s12, s24 */
    *(float *)(r0 + (12)) = s4; /* 0x24134: vstr s4, [r0, #12] */
    s8 = (s13 - s26); /* 0x24138: vsub.f32 s8, s13, s26 */
    *(float *)(r1 + (0)) = s1; /* 0x2413c: vstr s1, [r1] */
    *(float *)(r1 + (4)) = s6; /* 0x24140: vstr s6, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x24144: vstr s7, [r1, #8] */
    *(float *)(r1 + (12)) = s8; /* 0x24148: vstr s8, [r1, #12] */
L2414c: r0 = (uintptr_t)((uint8_t *)state + 112); /* 0x2414c: ldr r0, [pc, #0x2a8] */
    r2 = (uintptr_t)((uint8_t *)state + 36); /* 0x2414e: ldr r2, [pc, #0x2ac] */
    r1 = r0 - (0xc); /* 0x24150: sub.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s2; /* 0x24154: vstr s2, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x24158: vldr s0, [r1] */
    s9 = *(float *)(r1 + (4)); /* 0x2415c: vldr s9, [r1, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x24160: vldr s3, [r0, #4] */
    s0 = (s2 * s0); /* 0x24164: vmul.f32 s0, s2, s0 */
    s7 = *(float *)(r1 + (8)); /* 0x24168: vldr s7, [r1, #8] */
    s6 = *(float *)(r0 + (8)); /* 0x2416c: vldr s6, [r0, #8] */
    r7 = r0 + (0xc); /* 0x24170: add.w r7, r0, #0xc */
    s0 = s0 + (s3 * s9); /* 0x24174: vmla.f32 s0, s3, s9 */
    s4 = *(float *)(r2 + (0)); /* 0x24178: vldr s4, [r2] */
    s1 = *(float *)(r7 + (4)); /* 0x2417c: vldr s1, [r7, #4] */
    s5 = *(float *)(r2 + (4)); /* 0x24180: vldr s5, [r2, #4] */
    s8 = *(float *)(r7 + (8)); /* 0x24184: vldr s8, [r7, #8] */
    s31 = 2.000000e+00f; /* 0x24188: vmov.f32 s31, #2.000000e+00 */
    s0 = s0 + (s6 * s7); /* 0x2418c: vmla.f32 s0, s6, s7 */
    s0 = s0 - (s1 * s4); /* 0x24190: vmls.f32 s0, s1, s4 */
    s0 = s0 - (s8 * s5); /* 0x24194: vmls.f32 s0, s8, s5 */
    *(float *)(r7 + (0)) = s0; /* 0x24198: vstr s0, [r7] */
    *(float *)(r0 + (8)) = s3; /* 0x2419c: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x241a0: vstr s2, [r0, #4] */
    r0 = r2 + (0x10); /* 0x241a4: add.w r0, r2, #0x10 */
    *(float *)(r7 + (8)) = s1; /* 0x241a8: vstr s1, [r7, #8] */
    *(float *)(r7 + (4)) = s0; /* 0x241ac: vstr s0, [r7, #4] */
    *(float *)(r0 + (0)) = s0; /* 0x241b0: vstr s0, [r0] */
    r1 = r0 - (0x8); /* 0x241b4: sub.w r1, r0, #0x8 */
    r2 = r0 + (0x8); /* 0x241b8: add.w r2, r0, #0x8 */
    s4 = *(float *)(r1 + (0)); /* 0x241bc: vldr s4, [r1] */
    s5 = *(float *)(r1 + (4)); /* 0x241c0: vldr s5, [r1, #4] */
    r1 = r0 - (0x34); /* 0x241c4: sub.w r1, r0, #0x34 */
    s3 = *(float *)(r0 + (4)); /* 0x241c8: vldr s3, [r0, #4] */
    s1 = *(float *)(r2 + (4)); /* 0x241cc: vldr s1, [r2, #4] */
    s2 = *(float *)(r1 + (0)); /* 0x241d0: vldr s2, [r1] */
    *(float *)(r0 + (4)) = s0; /* 0x241d4: vstr s0, [r0, #4] */
    s0 = (s0 * s4); /* 0x241d8: vmul.f32 s0, s0, s4 */
    s0 = s0 + (s3 * s5); /* 0x241dc: vmla.f32 s0, s3, s5 */
    s0 = s0 - (s1 * s2); /* 0x241e0: vmls.f32 s0, s1, s2 */
    s1 = 3.000000e+00f; /* 0x241e4: vmov.f32 s1, #3.000000e+00 */
    *(float *)(r2 + (4)) = s0; /* 0x241e8: vstr s0, [r2, #4] */
    s0 = (s0 * s1); /* 0x241ec: vmul.f32 s0, s0, s1 */
    *(float *)(r2 + (0)) = s0; /* 0x241f0: vstr s0, [r2] */
    *(float *)(r5 + (4)) = s0; /* 0x241f4: vstr s0, [r5, #4] */
    s28 = *(float *)(r5 + (8)); /* 0x241f8: vldr s28, [r5, #8] */
    s4 = 0x1.3333340000000p-2f; /* 0x241fc: vldr s4, [pc, #512] */
    s27 = 0x1.6666660000000p+0f; /* 0x24200: vldr s27, [pc, #512] */
    s3 = 0x1.3333340000000p-3f; /* 0x24204: vldr s3, [pc, #512] */
    s26 = 0x1.4ccccc0000000p-1f; /* 0x24208: vldr s26, [pc, #512] */
    s24 = 0x1.fd70a40000000p-1f; /* 0x2420c: vldr s24, [pc, #512] */
    s5 = (s0 - s28); /* 0x24210: vsub.f32 s5, s0, s28 */
    s2 = *(float *)(r5 + (16)); /* 0x24214: vldr s2, [r5, #16] */
    fn = (s28 < 0.0f); fz = (s28 == 0.0f); fv = (s28 != s28 || 0.0f != 0.0f); fc = !fn; /* 0x24218: vcmpe.f32 s28, #0 */
    s22 = 1.000000e+00f; /* 0x2421c: vmov.f32 s22, #1.000000e+00 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24220: vmrs APSR_nzcv, fpscr */
    s0 = (s5 / s1); /* 0x24224: vdiv.f32 s0, s5, s1 */
    s30 = s28; /* 0x24228: vmov.f32 s30, s28 */
    s23 = s28; /* 0x2422c: vmov.f32 s23, s28 */
    s27 = s27 - (s2 * s4); /* 0x24230: vmls.f32 s27, s2, s4 */
    s26 = s26 - (s2 * s3); /* 0x24234: vmls.f32 s26, s2, s3 */
    s30 = s30 + (s0 * s31); /* 0x24238: vmla.f32 s30, s0, s31 */
    s23 = s23 + (s0 * s1); /* 0x2423c: vmla.f32 s23, s0, s1 */
    s29 = (s28 + s0); /* 0x24240: vadd.f32 s29, s28, s0 */
    if (z || n != v) { goto L24258; } /* 0x24244: ble 0x24258 */
    s0 = -(s28); /* 0x24246: vneg.f32 s0, s28 */
    s0 = stock_drive_exp(s0); /* 0x2424a: bl 0x23ac8 */
    s0 = (s22 - s0); /* 0x2424e: vsub.f32 s0, s22, s0 */
    s0 = (s0 * s27); /* 0x24252: vmul.f32 s0, s0, s27 */
    goto L24268; /* 0x24256: b 0x24268 */
L24258: s0 = (s28 * s31); /* 0x24258: vmul.f32 s0, s28, s31 */
    s0 = stock_drive_exp(s0); /* 0x2425c: bl 0x23ac8 */
    s0 = (s22 - s0); /* 0x24260: vsub.f32 s0, s22, s0 */
    s0 = -(s26 * s0); /* 0x24264: vnmul.f32 s0, s26, s0 */
L24268: s25 = 0x1.47ae000000000p-8f; /* 0x24268: vldr s25, [pc, #424] */
    fn = (s29 < 0.0f); fz = (s29 == 0.0f); fv = (s29 != s29 || 0.0f != 0.0f); fc = !fn; /* 0x2426c: vcmpe.f32 s29, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24270: vmrs APSR_nzcv, fpscr */
    s28 = (s28 * s25); /* 0x24274: vmul.f32 s28, s28, s25 */
    s28 = s28 + (s0 * s24); /* 0x24278: vmla.f32 s28, s0, s24 */
    if (z || n != v) { goto L24290; } /* 0x2427c: ble 0x24290 */
    s0 = -(s29); /* 0x2427e: vneg.f32 s0, s29 */
    s0 = stock_drive_exp(s0); /* 0x24282: bl 0x23ac8 */
    s0 = (s22 - s0); /* 0x24286: vsub.f32 s0, s22, s0 */
    s0 = (s0 * s27); /* 0x2428a: vmul.f32 s0, s0, s27 */
    goto L242a0; /* 0x2428e: b 0x242a0 */
L24290: s0 = (s29 * s31); /* 0x24290: vmul.f32 s0, s29, s31 */
    s0 = stock_drive_exp(s0); /* 0x24294: bl 0x23ac8 */
    s0 = (s22 - s0); /* 0x24298: vsub.f32 s0, s22, s0 */
    s0 = -(s26 * s0); /* 0x2429c: vnmul.f32 s0, s26, s0 */
L242a0: fn = (s30 < 0.0f); fz = (s30 == 0.0f); fv = (s30 != s30 || 0.0f != 0.0f); fc = !fn; /* 0x242a0: vcmpe.f32 s30, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x242a4: vmrs APSR_nzcv, fpscr */
    s29 = (s29 * s25); /* 0x242a8: vmul.f32 s29, s29, s25 */
    s29 = s29 + (s0 * s24); /* 0x242ac: vmla.f32 s29, s0, s24 */
    if (z || n != v) { goto L242c4; } /* 0x242b0: ble 0x242c4 */
    s0 = -(s30); /* 0x242b2: vneg.f32 s0, s30 */
    s0 = stock_drive_exp(s0); /* 0x242b6: bl 0x23ac8 */
    s0 = (s22 - s0); /* 0x242ba: vsub.f32 s0, s22, s0 */
    s0 = (s0 * s27); /* 0x242be: vmul.f32 s0, s0, s27 */
    goto L242d4; /* 0x242c2: b 0x242d4 */
L242c4: s0 = (s30 * s31); /* 0x242c4: vmul.f32 s0, s30, s31 */
    s0 = stock_drive_exp(s0); /* 0x242c8: bl 0x23ac8 */
    s0 = (s22 - s0); /* 0x242cc: vsub.f32 s0, s22, s0 */
    s0 = -(s26 * s0); /* 0x242d0: vnmul.f32 s0, s26, s0 */
L242d4: fn = (s23 < 0.0f); fz = (s23 == 0.0f); fv = (s23 != s23 || 0.0f != 0.0f); fc = !fn; /* 0x242d4: vcmpe.f32 s23, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x242d8: vmrs APSR_nzcv, fpscr */
    s30 = (s30 * s25); /* 0x242dc: vmul.f32 s30, s30, s25 */
    s30 = s30 + (s0 * s24); /* 0x242e0: vmla.f32 s30, s0, s24 */
    if (z || n != v) { goto L242f8; } /* 0x242e4: ble 0x242f8 */
    s0 = -(s23); /* 0x242e6: vneg.f32 s0, s23 */
    s0 = stock_drive_exp(s0); /* 0x242ea: bl 0x23ac8 */
    s0 = (s22 - s0); /* 0x242ee: vsub.f32 s0, s22, s0 */
    s0 = (s0 * s27); /* 0x242f2: vmul.f32 s0, s0, s27 */
    goto L24308; /* 0x242f6: b 0x24308 */
L242f8: s0 = (s23 * s31); /* 0x242f8: vmul.f32 s0, s23, s31 */
    s0 = stock_drive_exp(s0); /* 0x242fc: bl 0x23ac8 */
    s0 = (s22 - s0); /* 0x24300: vsub.f32 s0, s22, s0 */
    s0 = -(s26 * s0); /* 0x24304: vnmul.f32 s0, s26, s0 */
L24308: s23 = (s23 * s25); /* 0x24308: vmul.f32 s23, s23, s25 */
    r1 = (uintptr_t)((uint8_t *)state + 344); /* 0x2430c: ldr r1, [pc, #0x108] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x2430e: movs r2, #0x90 */
    s22 = s16; /* 0x24310: vmov.f32 s22, s16 */
    r6 = r1; /* 0x24314: mov r6, r1 */
    s23 = s23 + (s0 * s24); /* 0x24316: vmla.f32 s23, s0, s24 */
    r0 = r6 + (0x10); /* 0x2431a: add.w r0, r6, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x2431e: bl 0x238b2 */
    *(float *)(r6 + (12)) = s28; /* 0x24322: vstr s28, [r6, #12] */
    *(float *)(r6 + (8)) = s29; /* 0x24326: vstr s29, [r6, #8] */
    r3 = (uintptr_t)((const uint8_t *)volume_scale_and_fir + 4); /* 0x2432a: ldr r3, [pc, #0xf0] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x2432c: movs r0, #0x27 */
    *(float *)(r6 + (4)) = s30; /* 0x2432e: vstr s30, [r6, #4] */
    *(float *)(r6 + (0)) = s23; /* 0x24332: vstr s23, [r6] */
    ; /* 0x24336: nop  */
L24338: r1 = r3 + (((uint32_t)r0 << 2)); /* 0x24338: add.w r1, r3, r0, lsl #2 */
    r2 = r6 + (((uint32_t)r0 << 2)); /* 0x2433c: add.w r2, r6, r0, lsl #2 */
    s2 = *(float *)(r1 + (0)); /* 0x24340: vldr s2, [r1] */
    s3 = *(float *)(r2 + (0)); /* 0x24344: vldr s3, [r2] */
    s0 = *(float *)(r1 + (-4)); /* 0x24348: vldr s0, [r1, #-4] */
    s1 = *(float *)(r2 + (-4)); /* 0x2434c: vldr s1, [r2, #-4] */
    s22 = s22 + (s2 * s3); /* 0x24350: vmla.f32 s22, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x24354: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x24356: cmp.w r0, #0xffffffff */
    s22 = s22 + (s0 * s1); /* 0x2435a: vmla.f32 s22, s0, s1 */
    if (!z && n == v) { goto L24338; } /* 0x2435e: bgt 0x24338 */
    s0 = *(float *)(r5 + (4)); /* 0x24360: vldr s0, [r5, #4] */
    r0 = (uintptr_t)((uint8_t *)state + 168); /* 0x24364: ldr r0, [pc, #0xb8] */
    *(float *)(r5 + (8)) = s0; /* 0x24366: vstr s0, [r5, #8] */
    s0 = *(float *)(r7 + (0)); /* 0x2436a: vldr s0, [r7] */
    goto L24424; /* 0x2436e: b 0x24424 */
L24424: s1 = (s0 + s22); /* 0x24424: vadd.f32 s1, s0, s22 */
    r2 = r0 - (0x20); /* 0x24428: sub.w r2, r0, #0x20 */
    r1 = r0 + (0x10); /* 0x2442c: add.w r1, r0, #0x10 */
    *(float *)(r0 + (0)) = s1; /* 0x24430: vstr s1, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x24434: vldr s0, [r2] */
    s14 = *(float *)(r2 + (4)); /* 0x24438: vldr s14, [r2, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x2443c: vldr s3, [r0, #4] */
    s0 = (s1 * s0); /* 0x24440: vmul.f32 s0, s1, s0 */
    s13 = *(float *)(r2 + (8)); /* 0x24444: vldr s13, [r2, #8] */
    s6 = *(float *)(r0 + (8)); /* 0x24448: vldr s6, [r0, #8] */
    s12 = *(float *)(r2 + (12)); /* 0x2444c: vldr s12, [r2, #12] */
    s0 = s0 + (s3 * s14); /* 0x24450: vmla.f32 s0, s3, s14 */
    s11 = *(float *)(r0 + (12)); /* 0x24454: vldr s11, [r0, #12] */
    r2 = r0 - (0x10); /* 0x24458: sub.w r2, r0, #0x10 */
    s4 = *(float *)(r1 + (4)); /* 0x2445c: vldr s4, [r1, #4] */
    s10 = *(float *)(r2 + (4)); /* 0x24460: vldr s10, [r2, #4] */
    s2 = *(float *)(r2 + (8)); /* 0x24464: vldr s2, [r2, #8] */
    s0 = s0 + (s6 * s13); /* 0x24468: vmla.f32 s0, s6, s13 */
    s5 = *(float *)(r1 + (8)); /* 0x2446c: vldr s5, [r1, #8] */
    s8 = *(float *)(r1 + (12)); /* 0x24470: vldr s8, [r1, #12] */
    s9 = *(float *)(r2 + (12)); /* 0x24474: vldr s9, [r2, #12] */
    s7 = *(float *)(r2 + (0)); /* 0x24478: vldr s7, [r2] */
    s0 = s0 + (s11 * s12); /* 0x2447c: vmla.f32 s0, s11, s12 */
    s0 = s0 - (s4 * s10); /* 0x24480: vmls.f32 s0, s4, s10 */
    s0 = s0 - (s5 * s2); /* 0x24484: vmls.f32 s0, s5, s2 */
    s0 = s0 - (s8 * s9); /* 0x24488: vmls.f32 s0, s8, s9 */
    s2 = (s0 / s7); /* 0x2448c: vdiv.f32 s2, s0, s7 */
    *(float *)(r1 + (0)) = s2; /* 0x24490: vstr s2, [r1] */
    *(float *)(r0 + (12)) = s6; /* 0x24494: vstr s6, [r0, #12] */
    *(float *)(r0 + (8)) = s3; /* 0x24498: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x2449c: vstr s1, [r0, #4] */
    *(float *)(r1 + (12)) = s5; /* 0x244a0: vstr s5, [r1, #12] */
    *(float *)(r1 + (8)) = s4; /* 0x244a4: vstr s4, [r1, #8] */
    *(float *)(r1 + (4)) = s2; /* 0x244a8: vstr s2, [r1, #4] */
    s0 = 0x1.99999a0000000p-1f; /* 0x244ac: vldr s0, [pc, #412] */
    s1 = *(float *)(r5 + (32)); /* 0x244b0: vldr s1, [r5, #32] */
    flags_add(r0, 0x2c, &n, &z, &c, &v); r0 = r0 + (0x2c); /* 0x244b4: adds r0, #0x2c */
    s0 = (s2 * s0); /* 0x244b6: vmul.f32 s0, s2, s0 */
    r1 = r0 - (0xc); /* 0x244ba: sub.w r1, r0, #0xc */
    s0 = (s0 * s1); /* 0x244be: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (0)) = s0; /* 0x244c2: vstr s0, [r0] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x244c6: adds r0, #0xc */
    s1 = *(float *)(r1 + (0)); /* 0x244c8: vldr s1, [r1] */
    s9 = *(float *)(r1 + (4)); /* 0x244cc: vldr s9, [r1, #4] */
    s8 = *(float *)(r1 + (8)); /* 0x244d0: vldr s8, [r1, #8] */
    r1 = r0 - (0xc); /* 0x244d4: sub.w r1, r0, #0xc */
    s1 = (s0 * s1); /* 0x244d8: vmul.f32 s1, s0, s1 */
    s7 = *(float *)(r1 + (8)); /* 0x244dc: vldr s7, [r1, #8] */
    r1 = (uintptr_t)((uint8_t *)state + 68); /* 0x244e0: ldr r1, [pc, #0x16c] */
    s2 = *(float *)(r0 + (4)); /* 0x244e2: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x244e6: vldr s4, [r0, #8] */
    s6 = *(float *)(r1 + (0)); /* 0x244ea: vldr s6, [r1] */
    s5 = *(float *)(r1 + (4)); /* 0x244ee: vldr s5, [r1, #4] */
    r1 = r0 - (0xc); /* 0x244f2: sub.w r1, r0, #0xc */
    s3 = *(float *)(r1 + (4)); /* 0x244f6: vldr s3, [r1, #4] */
    s1 = s1 + (s3 * s9); /* 0x244fa: vmla.f32 s1, s3, s9 */
    s1 = s1 + (s7 * s8); /* 0x244fe: vmla.f32 s1, s7, s8 */
    s1 = s1 - (s2 * s6); /* 0x24502: vmls.f32 s1, s2, s6 */
    s1 = s1 - (s4 * s5); /* 0x24506: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x2450a: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x2450e: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x24512: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x24516: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x2451a: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x2451e: adds r0, #0x18 */
    r2 = r0 - (0xc); /* 0x24520: sub.w r2, r0, #0xc */
    *(float *)(r0 + (0)) = s1; /* 0x24524: vstr s1, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x24528: vldr s0, [r2] */
    s6 = *(float *)(r2 + (4)); /* 0x2452c: vldr s6, [r2, #4] */
    s5 = *(float *)(r2 + (8)); /* 0x24530: vldr s5, [r2, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 76); /* 0x24534: ldr r2, [pc, #0x11c] */
    r1 = r0 + (0xc); /* 0x24536: add.w r1, r0, #0xc */
    s4 = *(float *)(r0 + (8)); /* 0x2453a: vldr s4, [r0, #8] */
    s7 = *(float *)(r1 + (8)); /* 0x2453e: vldr s7, [r1, #8] */
    s9 = *(float *)(r2 + (0)); /* 0x24542: vldr s9, [r2] */
    s0 = (s1 * s0); /* 0x24546: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x2454a: vldr s3, [r0, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x2454e: vldr s2, [r1, #4] */
    s8 = *(float *)(r2 + (4)); /* 0x24552: vldr s8, [r2, #4] */
    s0 = s0 + (s3 * s6); /* 0x24556: vmla.f32 s0, s3, s6 */
    r2 = r0 + (0x18); /* 0x2455a: add.w r2, r0, #0x18 */
    r3 = (uintptr_t)((uint8_t *)state + 92); /* 0x2455e: ldr r3, [pc, #0xfc] */
    s0 = s0 + (s4 * s5); /* 0x24560: vmla.f32 s0, s4, s5 */
    s0 = s0 - (s2 * s9); /* 0x24564: vmls.f32 s0, s2, s9 */
    s0 = s0 - (s7 * s8); /* 0x24568: vmls.f32 s0, s7, s8 */
    *(float *)(r1 + (0)) = s0; /* 0x2456c: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x24570: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x24574: vstr s1, [r0, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x24578: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x2457c: vstr s0, [r1, #4] */
    r1 = r0 + (0x24); /* 0x24580: add.w r1, r0, #0x24 */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x24584: adds r0, #0x30 */
    *(float *)(r1 + (0)) = s0; /* 0x24586: vstr s0, [r1] */
    s1 = *(float *)(r2 + (0)); /* 0x2458a: vldr s1, [r2] */
    s9 = *(float *)(r2 + (4)); /* 0x2458e: vldr s9, [r2, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x24592: vldr s3, [r1, #4] */
    s1 = (s0 * s1); /* 0x24596: vmul.f32 s1, s0, s1 */
    s8 = *(float *)(r2 + (8)); /* 0x2459a: vldr s8, [r2, #8] */
    s7 = *(float *)(r1 + (8)); /* 0x2459e: vldr s7, [r1, #8] */
    r2 = (uintptr_t)((uint8_t *)state + 84); /* 0x245a2: ldr r2, [pc, #0xb4] */
    s1 = s1 + (s3 * s9); /* 0x245a4: vmla.f32 s1, s3, s9 */
    s2 = *(float *)(r0 + (4)); /* 0x245a8: vldr s2, [r0, #4] */
    s6 = *(float *)(r2 + (0)); /* 0x245ac: vldr s6, [r2] */
    s4 = *(float *)(r0 + (8)); /* 0x245b0: vldr s4, [r0, #8] */
    s5 = *(float *)(r2 + (4)); /* 0x245b4: vldr s5, [r2, #4] */
    s1 = s1 + (s7 * s8); /* 0x245b8: vmla.f32 s1, s7, s8 */
    s1 = s1 - (s2 * s6); /* 0x245bc: vmls.f32 s1, s2, s6 */
    s1 = s1 - (s4 * s5); /* 0x245c0: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x245c4: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x245c8: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x245cc: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x245d0: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x245d4: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x245d8: adds r0, #0x18 */
    r2 = r0 - (0xc); /* 0x245da: sub.w r2, r0, #0xc */
    *(float *)(r0 + (0)) = s1; /* 0x245de: vstr s1, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x245e2: vldr s0, [r2] */
    s9 = *(float *)(r2 + (4)); /* 0x245e6: vldr s9, [r2, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x245ea: vldr s3, [r0, #4] */
    s0 = (s1 * s0); /* 0x245ee: vmul.f32 s0, s1, s0 */
    s8 = *(float *)(r2 + (8)); /* 0x245f2: vldr s8, [r2, #8] */
    s7 = *(float *)(r0 + (8)); /* 0x245f6: vldr s7, [r0, #8] */
    r1 = r0 + (0xc); /* 0x245fa: add.w r1, r0, #0xc */
    s0 = s0 + (s3 * s9); /* 0x245fe: vmla.f32 s0, s3, s9 */
    s5 = *(float *)(r3 + (0)); /* 0x24602: vldr s5, [r3] */
    s2 = *(float *)(r1 + (4)); /* 0x24606: vldr s2, [r1, #4] */
    s6 = *(float *)(r3 + (4)); /* 0x2460a: vldr s6, [r3, #4] */
    s4 = *(float *)(r1 + (8)); /* 0x2460e: vldr s4, [r1, #8] */
    s0 = s0 + (s7 * s8); /* 0x24612: vmla.f32 s0, s7, s8 */
    s0 = s0 - (s2 * s5); /* 0x24616: vmls.f32 s0, s2, s5 */
    s0 = s0 - (s4 * s6); /* 0x2461a: vmls.f32 s0, s4, s6 */
    *(float *)(r1 + (0)) = s0; /* 0x2461e: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x24622: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x24626: vstr s1, [r0, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x2462a: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x2462e: vstr s0, [r1, #4] */
    *(float *)(r8 + (0)) = s0; /* 0x24632: vstr s0, [r8] */
    *(float *)(r8 + (4)) = s0; /* 0x24636: vstr s0, [r8, #4] */
L2463a: flags_add(r4, 0x2, &n, &z, &c, &v); r4 = r4 + (0x2); /* 0x2463a: adds r4, r4, #0x2 */
    flags_sub(r4, r9, &n, &z, &c, &v); /* 0x2463c: cmp r4, r9 */
    if (n != v) { goto L2401c; } /* 0x2463e: blt.w 0x2401c */
    ; /* 0x24642: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x24646: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
