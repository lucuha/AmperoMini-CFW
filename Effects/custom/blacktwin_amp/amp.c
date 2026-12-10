/* C transcription of BlackTwin. Stock AMP SHA-256: 833a2c9aa6012a3d0f3b42f2141f13ac2916cd3f859f62713c7309447466e858 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[148];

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
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    ; /* 0x318e4: vpush {d8, d9, d10} */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x318e8: ldr r0, [pc, #0x12c] */
    s2 = 0x1.9b75280000000p-2f; /* 0x318ea: vldr s2, [pc, #304] */
    s9 = 0x1.17cd8e0000000p-8f; /* 0x318ee: vldr s9, [pc, #304] */
    s1 = *(float *)(r0 + (36)); /* 0x318f2: vldr s1, [r0, #36] */
    s3 = 0x1.d682960000000p-13f; /* 0x318f6: vldr s3, [pc, #300] */
    s4 = -0x1.bc9a500000000p-9f; /* 0x318fa: vldr s4, [pc, #300] */
    s6 = 0x1.6a66c80000000p-13f; /* 0x318fe: vldr s6, [pc, #300] */
    s5 = 0x1.bc9a500000000p-9f; /* 0x31902: vldr s5, [pc, #300] */
    s10 = (s1 * s2); /* 0x31906: vmul.f32 s10, s1, s2 */
    s0 = *(float *)(r0 + (44)); /* 0x3190a: vldr s0, [r0, #44] */
    s11 = 0x1.741f500000000p-10f; /* 0x3190e: vldr s11, [pc, #292] */
    s17 = 0x1.43f6f80000000p-3f; /* 0x31912: vldr s17, [pc, #292] */
    s15 = 0x1.738c7a0000000p-10f; /* 0x31916: vldr s15, [pc, #292] */
    s18 = 0x1.c0b3ce0000000p-2f; /* 0x3191a: vldr s18, [pc, #292] */
    s19 = 0x1.f2f3580000000p-4f; /* 0x3191e: vldr s19, [pc, #292] */
    s12 = 0x1.2f88660000000p+0f; /* 0x31922: vldr s12, [pc, #292] */
    s13 = -0x1.97a7760000000p+1f; /* 0x31926: vldr s13, [pc, #292] */
    s14 = 0x1.683bce0000000p+1f; /* 0x3192a: vldr s14, [pc, #292] */
    s8 = (s1 * s9); /* 0x3192e: vmul.f32 s8, s1, s9 */
    s4 = (s1 * s4); /* 0x31932: vmul.f32 s4, s1, s4 */
    s7 = (s10 * s0); /* 0x31936: vmul.f32 s7, s10, s0 */
    s5 = (s1 * s5); /* 0x3193a: vmul.f32 s5, s1, s5 */
    s8 = s8 + (s0 * s3); /* 0x3193e: vmla.f32 s8, s0, s3 */
    s4 = s4 - (s0 * s6); /* 0x31942: vmls.f32 s4, s0, s6 */
    s2 = *(float *)(r0 + (52)); /* 0x31946: vldr s2, [r0, #52] */
    s7 = s7 - (s0 * s3); /* 0x3194a: vmls.f32 s7, s0, s3 */
    s5 = s5 + (s0 * s6); /* 0x3194e: vmla.f32 s5, s0, s6 */
    s12 = (s1 * s12); /* 0x31952: vmul.f32 s12, s1, s12 */
    s8 = s8 + (s2 * s11); /* 0x31956: vmla.f32 s8, s2, s11 */
    s4 = s4 - (s2 * s15); /* 0x3195a: vmls.f32 s4, s2, s15 */
    s14 = (s1 * s14); /* 0x3195e: vmul.f32 s14, s1, s14 */
    s17 = (s1 * s17); /* 0x31962: vmul.f32 s17, s1, s17 */
    s7 = s7 - (s2 * s11); /* 0x31966: vmls.f32 s7, s2, s11 */
    s13 = (s1 * s13); /* 0x3196a: vmul.f32 s13, s1, s13 */
    s18 = (s1 * s18); /* 0x3196e: vmul.f32 s18, s1, s18 */
    s5 = s5 + (s2 * s15); /* 0x31972: vmla.f32 s5, s2, s15 */
    s16 = (s0 * s6); /* 0x31976: vmul.f32 s16, s0, s6 */
    s19 = (s1 * s19); /* 0x3197a: vmul.f32 s19, s1, s19 */
    s12 = s12 + (s0 * s3); /* 0x3197e: vmla.f32 s12, s0, s3 */
    s21 = 0x1.a1622c0000000p-1f; /* 0x31982: vldr s21, [pc, #208] */
    s14 = s14 - (s0 * s3); /* 0x31986: vmls.f32 s14, s0, s3 */
    s8 = s8 + (s17 * s0); /* 0x3198a: vmla.f32 s8, s17, s0 */
    s20 = 3.000000e+00f; /* 0x3198e: vmov.f32 s20, #3.000000e+00 */
    s13 = s13 - (s0 * s6); /* 0x31992: vmls.f32 s13, s0, s6 */
    s4 = s4 - (s18 * s0); /* 0x31996: vmls.f32 s4, s18, s0 */
    s7 = s7 - (s1 * s9); /* 0x3199a: vmls.f32 s7, s1, s9 */
    s16 = s16 - (s1 * s21); /* 0x3199e: vmls.f32 s16, s1, s21 */
    s3 = (s1 * s20); /* 0x319a2: vmul.f32 s3, s1, s20 */
    s5 = s5 - (s19 * s0); /* 0x319a6: vmls.f32 s5, s19, s0 */
    s12 = s12 + (s17 * s0); /* 0x319aa: vmla.f32 s12, s17, s0 */
    s8 = s8 + (s1 * s2); /* 0x319ae: vmla.f32 s8, s1, s2 */
    s13 = s13 - (s18 * s0); /* 0x319b2: vmls.f32 s13, s18, s0 */
    s4 = s4 - (s3 * s2); /* 0x319b6: vmls.f32 s4, s3, s2 */
    r0 = (uintptr_t)((uint8_t *)state + 244); /* 0x319ba: ldr r0, [pc, #0xac] */
    s14 = s14 + (s10 * s0); /* 0x319bc: vmla.f32 s14, s10, s0 */
    s7 = s7 + (s3 * s2); /* 0x319c0: vmla.f32 s7, s3, s2 */
    s6 = 0x1.b7a0a60000000p-10f; /* 0x319c4: vldr s6, [pc, #144] */
    s16 = s16 - (s19 * s0); /* 0x319c8: vmls.f32 s16, s19, s0 */
    s5 = s5 - (s1 * s2); /* 0x319cc: vmls.f32 s5, s1, s2 */
    s11 = 0x1.2ff0800000000p-10f; /* 0x319d0: vldr s11, [pc, #136] */
    s15 = 0x1.b76b5e0000000p-10f; /* 0x319d4: vldr s15, [pc, #136] */
    *(float *)(r0 + (0)) = s8; /* 0x319d8: vstr s8, [r0] */
    s21 = 0x1.3025c80000000p-10f; /* 0x319dc: vldr s21, [pc, #132] */
    s0 = (s12 + s6); /* 0x319e0: vadd.f32 s0, s12, s6 */
    *(float *)(r0 + (4)) = s4; /* 0x319e4: vstr s4, [r0, #4] */
    s6 = (s13 - s11); /* 0x319e8: vsub.f32 s6, s13, s11 */
    *(float *)(r0 + (8)) = s7; /* 0x319ec: vstr s7, [r0, #8] */
    r1 = r0 + (0x10); /* 0x319f0: add.w r1, r0, #0x10 */
    s9 = (s14 - s15); /* 0x319f4: vsub.f32 s9, s14, s15 */
    *(float *)(r0 + (12)) = s5; /* 0x319f8: vstr s5, [r0, #12] */
    s10 = (s16 + s21); /* 0x319fc: vadd.f32 s10, s16, s21 */
    *(float *)(r1 + (0)) = s0; /* 0x31a00: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s6; /* 0x31a04: vstr s6, [r1, #4] */
    *(float *)(r1 + (8)) = s9; /* 0x31a08: vstr s9, [r1, #8] */
    *(float *)(r1 + (12)) = s10; /* 0x31a0c: vstr s10, [r1, #12] */
    ; /* 0x31a10: vpop {d8, d9, d10} */
    return; /* 0x31a14: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s16 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x30dc8: push {r4, lr} */
    r2 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x30dca: ldr r2, [pc, #0x2bc] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x30dcc: ldr r4, [pc, #0x2bc] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x30dce: ldr r3, [pc, #0x2c4] */
    ; /* 0x30dd0: vpush {d8, d9} */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x30dd4: ldrh r1, [r0] */
    r1 = r2 + (((uint32_t)r1 << 2)); /* 0x30dd6: add.w r1, r2, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30dda: vldr s0, [r1] */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x30dde: ldr r1, [pc, #0x2b0] */
    *(float *)(r4 + (12)) = s0; /* 0x30de0: vstr s0, [r4, #12] */
    r2 = *(uint16_t *)(r0 + (0x2)); /* 0x30de4: ldrh r2, [r0, #0x2] */
    s1 = *(float *)(r1 + (0)); /* 0x30de6: vldr s1, [r1] */
    s0 = from_bits(r2); /* 0x30dea: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x30dee: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30df2: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (28)) = s0; /* 0x30df6: vstr s0, [r4, #28] */
    r2 = *(uint16_t *)(r0 + (0x4)); /* 0x30dfa: ldrh r2, [r0, #0x4] */
    r2 = r3 + (((uint32_t)r2 << 2)); /* 0x30dfc: add.w r2, r3, r2, lsl #2 */
    s0 = *(float *)(r2 + (0)); /* 0x30e00: vldr s0, [r2] */
    *(float *)(r4 + (36)) = s0; /* 0x30e04: vstr s0, [r4, #36] */
    r2 = *(uint16_t *)(r0 + (0x6)); /* 0x30e08: ldrh r2, [r0, #0x6] */
    s0 = from_bits(r2); /* 0x30e0a: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x30e0e: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30e12: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (44)) = s0; /* 0x30e16: vstr s0, [r4, #44] */
    r2 = *(uint16_t *)(r0 + (0x8)); /* 0x30e1a: ldrh r2, [r0, #0x8] */
    s0 = from_bits(r2); /* 0x30e1c: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x30e20: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x30e24: vmul.f32 s0, s0, s1 */
    *(float *)(r4 + (52)) = s0; /* 0x30e28: vstr s0, [r4, #52] */
    s16 = 0x0.0p+0f; /* 0x30e2c: vldr s16, [pc, #616] */
    r2 = *(uint16_t *)(r0 + (0xa)); /* 0x30e30: ldrh r2, [r0, #0xa] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x30e32: movs r1, #0x0 */
    r0 = (uintptr_t)((uint8_t *)state + 136); /* 0x30e34: ldr r0, [pc, #0x264] */
    s0 = from_bits(r2); /* 0x30e36: vmov s0, r2 */
    s0 = (float)to_bits(s0); /* 0x30e3a: vcvt.f32.u32 s0, s0 */
    *(float *)(r4 + (20)) = s0; /* 0x30e3e: vstr s0, [r4, #20] */
    *(float *)(r4 + (4)) = s16; /* 0x30e42: vstr s16, [r4, #4] */
    *(float *)(r4 + (0)) = s16; /* 0x30e46: vstr s16, [r4] */
    *(AliasWord *)(r0 + (0xc)) = r1; /* 0x30e4a: str r1, [r0, #0xc] */
    *(AliasWord *)(r0 + (0x10)) = r1; /* 0x30e4c: str r1, [r0, #0x10] */
    *(AliasWord *)(r0 + (0x14)) = r1; /* 0x30e4e: str r1, [r0, #0x14] */
    *(AliasWord *)(r0 + (0x18)) = r1; /* 0x30e50: str r1, [r0, #0x18] */
    *(AliasWord *)(r0 + (0x1c)) = r1; /* 0x30e52: str r1, [r0, #0x1c] */
    *(AliasWord *)(r0 + (0x20)) = r1; /* 0x30e54: str r1, [r0, #0x20] */
    *(AliasWord *)(r0 + (0x30)) = r1; /* 0x30e56: str r1, [r0, #0x30] */
    *(AliasWord *)(r0 + (0x34)) = r1; /* 0x30e58: str r1, [r0, #0x34] */
    *(AliasWord *)(r0 + (0x38)) = r1; /* 0x30e5a: str r1, [r0, #0x38] */
    *(AliasWord *)(r0 + (0x3c)) = r1; /* 0x30e5c: str r1, [r0, #0x3c] */
    *(AliasWord *)(r0 + (0x40)) = r1; /* 0x30e5e: str r1, [r0, #0x40] */
    *(AliasWord *)(r0 + (0x44)) = r1; /* 0x30e60: str r1, [r0, #0x44] */
    *(AliasWord *)(r0 + (0x54)) = r1; /* 0x30e62: str r1, [r0, #0x54] */
    *(AliasWord *)(r0 + (0x58)) = r1; /* 0x30e64: str r1, [r0, #0x58] */
    *(AliasWord *)(r0 + (0x5c)) = r1; /* 0x30e66: str r1, [r0, #0x5c] */
    *(AliasWord *)(r0 + (0x60)) = r1; /* 0x30e68: str r1, [r0, #0x60] */
    *(AliasWord *)(r0 + (0x64)) = r1; /* 0x30e6a: str r1, [r0, #0x64] */
    *(AliasWord *)(r0 + (0x68)) = r1; /* 0x30e6c: str r1, [r0, #0x68] */
    *(AliasWord *)(r0 + (0x8c)) = r1; /* 0x30e6e: str.w r1, [r0, #0x8c] */
    *(AliasWord *)(r0 + (0x90)) = r1; /* 0x30e72: str.w r1, [r0, #0x90] */
    *(AliasWord *)(r0 + (0x94)) = r1; /* 0x30e76: str.w r1, [r0, #0x94] */
    *(AliasWord *)(r0 + (0x98)) = r1; /* 0x30e7a: str.w r1, [r0, #0x98] */
    *(AliasWord *)(r0 + (0x9c)) = r1; /* 0x30e7e: str.w r1, [r0, #0x9c] */
    *(AliasWord *)(r0 + (0xa0)) = r1; /* 0x30e82: str.w r1, [r0, #0xa0] */
    *(AliasWord *)(r0 + (0xa4)) = r1; /* 0x30e86: str.w r1, [r0, #0xa4] */
    *(AliasWord *)(r0 + (0xa8)) = r1; /* 0x30e8a: str.w r1, [r0, #0xa8] */
    *(AliasWord *)(r4 + (0x60)) = r1; /* 0x30e8e: str r1, [r4, #0x60] */
    *(AliasWord *)(r4 + (0x64)) = r1; /* 0x30e90: str r1, [r4, #0x64] */
    *(AliasWord *)(r4 + (0x68)) = r1; /* 0x30e92: str r1, [r4, #0x68] */
    *(AliasWord *)(r4 + (0x6c)) = r1; /* 0x30e94: str r1, [r4, #0x6c] */
    *(AliasWord *)(r0 + (0xb8)) = r1; /* 0x30e96: str.w r1, [r0, #0xb8] */
    *(AliasWord *)(r0 + (0xbc)) = r1; /* 0x30e9a: str.w r1, [r0, #0xbc] */
    *(AliasWord *)(r0 + (0xc0)) = r1; /* 0x30e9e: str.w r1, [r0, #0xc0] */
    *(AliasWord *)(r0 + (0xc4)) = r1; /* 0x30ea2: str.w r1, [r0, #0xc4] */
    *(AliasWord *)(r0 + (0xc8)) = r1; /* 0x30ea6: str.w r1, [r0, #0xc8] */
    *(AliasWord *)(r0 + (0xcc)) = r1; /* 0x30eaa: str.w r1, [r0, #0xcc] */
    *(AliasWord *)(r0 + (0xdc)) = r1; /* 0x30eae: str.w r1, [r0, #0xdc] */
    *(AliasWord *)(r0 + (0xe0)) = r1; /* 0x30eb2: str.w r1, [r0, #0xe0] */
    *(AliasWord *)(r0 + (0xe4)) = r1; /* 0x30eb6: str.w r1, [r0, #0xe4] */
    *(AliasWord *)(r0 + (0xe8)) = r1; /* 0x30eba: str.w r1, [r0, #0xe8] */
    *(AliasWord *)(r0 + (0xec)) = r1; /* 0x30ebe: str.w r1, [r0, #0xec] */
    *(AliasWord *)(r0 + (0xf0)) = r1; /* 0x30ec2: str.w r1, [r0, #0xf0] */
    *(AliasWord *)(r0 + (0x100)) = r1; /* 0x30ec6: str.w r1, [r0, #0x100] */
    *(AliasWord *)(r0 + (0x104)) = r1; /* 0x30eca: str.w r1, [r0, #0x104] */
    *(AliasWord *)(r0 + (0x108)) = r1; /* 0x30ece: str.w r1, [r0, #0x108] */
    *(AliasWord *)(r0 + (0x10c)) = r1; /* 0x30ed2: str.w r1, [r0, #0x10c] */
    *(AliasWord *)(r0 + (0x110)) = r1; /* 0x30ed6: str.w r1, [r0, #0x110] */
    *(AliasWord *)(r0 + (0x114)) = r1; /* 0x30eda: str.w r1, [r0, #0x114] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x30ede: movs r1, #0xa0 */
    r0 = r0 + (0x118); /* 0x30ee0: add.w r0, r0, #0x118 */
    memset((void *)r0, 0, r1); /* 0x30ee4: bl 0x3012c */
    s0 = 0x1.44c5180000000p+1f; /* 0x30ee8: vldr s0, [pc, #436] */
    s1 = -0x1.3172900000000p+2f; /* 0x30eec: vldr s1, [pc, #436] */
    s2 = 0x1.1e28860000000p+1f; /* 0x30ef0: vldr s2, [pc, #436] */
    s3 = -0x1.e176cc0000000p+0f; /* 0x30ef4: vldr s3, [pc, #436] */
    s4 = 0x1.c307220000000p-1f; /* 0x30ef8: vldr s4, [pc, #436] */
    s5 = 0x1.3172900000000p+2f; /* 0x30efc: vldr s5, [pc, #436] */
    r0 = (uintptr_t)((uint8_t *)state + 172); /* 0x30f00: ldr r0, [pc, #0x1b4] */
    s6 = 0x1.e4dd500000000p-1f; /* 0x30f02: vldr s6, [pc, #440] */
    s7 = 0x1.3412560000000p-9f; /* 0x30f06: vldr s7, [pc, #440] */
    s8 = 0x1.b17d1a0000000p-4f; /* 0x30f0a: vldr s8, [pc, #440] */
    s9 = 0x1.7093100000000p-12f; /* 0x30f0e: vldr s9, [pc, #440] */
    s10 = 0x1.3172900000000p+2f; /* 0x30f12: vldr s10, [pc, #416] */
    r1 = r0 + (0x24); /* 0x30f16: add.w r1, r0, #0x24 */
    s11 = 0x1.e8752a0000000p+1f; /* 0x30f1a: vldr s11, [pc, #432] */
    s12 = 0x1.495b940000000p-12f; /* 0x30f1e: vldr s12, [pc, #432] */
    s13 = 0x1.957c880000000p-1f; /* 0x30f22: vldr s13, [pc, #432] */
    s14 = 0x1.9008200000000p-12f; /* 0x30f26: vldr s14, [pc, #432] */
    r2 = r0 - (0x24); /* 0x30f2a: sub.w r2, r0, #0x24 */
    *(float *)(r2 + (0)) = s0; /* 0x30f2e: vstr s0, [r2] */
    *(float *)(r2 + (4)) = s1; /* 0x30f32: vstr s1, [r2, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x30f36: vstr s2, [r2, #8] */
    r2 = r4 + (0x38); /* 0x30f3a: add.w r2, r4, #0x38 */
    *(float *)(r2 + (0)) = s3; /* 0x30f3e: vstr s3, [r2] */
    *(float *)(r2 + (4)) = s4; /* 0x30f42: vstr s4, [r2, #4] */
    *(float *)(r0 + (0)) = s5; /* 0x30f46: vstr s5, [r0] */
    *(float *)(r0 + (4)) = s6; /* 0x30f4a: vstr s6, [r0, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x30f4e: vstr s7, [r0, #8] */
    r0 = r2 + (0x8); /* 0x30f52: add.w r0, r2, #0x8 */
    *(float *)(r0 + (0)) = s8; /* 0x30f56: vstr s8, [r0] */
    *(float *)(r0 + (4)) = s9; /* 0x30f5a: vstr s9, [r0, #4] */
    *(float *)(r1 + (0)) = s10; /* 0x30f5e: vstr s10, [r1] */
    flags_add(r0, 0x8, &n, &z, &c, &v); r0 = r0 + (0x8); /* 0x30f62: adds r0, #0x8 */
    *(float *)(r1 + (4)) = s11; /* 0x30f64: vstr s11, [r1, #4] */
    *(float *)(r1 + (8)) = s12; /* 0x30f68: vstr s12, [r1, #8] */
    *(float *)(r0 + (0)) = s13; /* 0x30f6c: vstr s13, [r0] */
    *(float *)(r0 + (4)) = s14; /* 0x30f70: vstr s14, [r0, #4] */
    update_tone(); /* 0x30f74: bl 0x318e4 */
    s1 = *(float *)(r4 + (12)); /* 0x30f78: vldr s1, [r4, #12] */
    s4 = 0x1.182ff80000000p+0f; /* 0x30f7c: vldr s4, [pc, #348] */
    s0 = (s1 * s1); /* 0x30f80: vmul.f32 s0, s1, s1 */
    s2 = 0x1.82ffd00000000p-4f; /* 0x30f84: vldr s2, [pc, #344] */
    s3 = s0; /* 0x30f88: vmov.f32 s3, s0 */
    s3 = s3 - (s1 * s4); /* 0x30f8c: vmls.f32 s3, s1, s4 */
    s4 = 0x1.cfa0080000000p-1f; /* 0x30f90: vldr s4, [pc, #336] */
    s5 = (s0 - s1); /* 0x30f94: vsub.f32 s5, s0, s1 */
    s6 = (s1 - s0); /* 0x30f98: vsub.f32 s6, s1, s0 */
    s0 = -s0 + (s1 * s4); /* 0x30f9c: vnmls.f32 s0, s1, s4 */
    r0 = r4 + (0x50); /* 0x30fa0: add.w r0, r4, #0x50 */
    s1 = (s5 - s2); /* 0x30fa4: vsub.f32 s1, s5, s2 */
    s2 = (s6 - s2); /* 0x30fa8: vsub.f32 s2, s6, s2 */
    *(float *)(r0 + (0)) = s3; /* 0x30fac: vstr s3, [r0] */
    r1 = r0 + (0x8); /* 0x30fb0: add.w r1, r0, #0x8 */
    *(float *)(r0 + (4)) = s0; /* 0x30fb4: vstr s0, [r0, #4] */
    *(float *)(r1 + (0)) = s1; /* 0x30fb8: vstr s1, [r1] */
    *(float *)(r1 + (4)) = s2; /* 0x30fbc: vstr s2, [r1, #4] */
    s0 = 0x1.7c56740000000p-1f; /* 0x30fc0: vldr s0, [pc, #292] */
    r0 = (uintptr_t)((uint8_t *)state + 308); /* 0x30fc4: ldr r0, [pc, #0x124] */
    s1 = -0x1.60240c0000000p+0f; /* 0x30fc6: vldr s1, [pc, #296] */
    s2 = 0x1.4572840000000p-1f; /* 0x30fca: vldr s2, [pc, #296] */
    s3 = -0x1.f566a60000000p+0f; /* 0x30fce: vldr s3, [pc, #296] */
    r3 = r1 + (0x18); /* 0x30fd2: add.w r3, r1, #0x18 */
    s4 = 0x1.eba8e40000000p-1f; /* 0x30fd6: vldr s4, [pc, #292] */
    s5 = 0x1.60240c0000000p+0f; /* 0x30fda: vldr s5, [pc, #292] */
    r1 = r0 + (0x24); /* 0x30fde: add.w r1, r0, #0x24 */
    s6 = -0x1.557f800000000p+0f; /* 0x30fe2: vldr s6, [pc, #288] */
    s7 = 0x1.b2f47e0000000p-5f; /* 0x30fe6: vldr s7, [pc, #288] */
    s8 = -0x1.d831020000000p-1f; /* 0x30fea: vldr s8, [pc, #288] */
    r2 = r3 + (0x8); /* 0x30fee: add.w r2, r3, #0x8 */
    s9 = 0x1.70239a0000000p-4f; /* 0x30ff2: vldr s9, [pc, #284] */
    *(float *)(r0 + (0)) = s0; /* 0x30ff6: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s1; /* 0x30ffa: vstr s1, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x30ffe: vstr s2, [r0, #8] */
    *(float *)(r3 + (0)) = s3; /* 0x31002: vstr s3, [r3] */
    *(float *)(r3 + (4)) = s4; /* 0x31006: vstr s4, [r3, #4] */
    *(float *)(r1 + (0)) = s5; /* 0x3100a: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s6; /* 0x3100e: vstr s6, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x31012: vstr s7, [r1, #8] */
    *(float *)(r2 + (0)) = s8; /* 0x31016: vstr s8, [r2] */
    *(float *)(r2 + (4)) = s9; /* 0x3101a: vstr s9, [r2, #4] */
    r0 = 0x3f7eba4au; goto L3104a;
L3104a: s0 = from_bits(r0); /* 0x3104a: vmov s0, r0 */
    s1 = 1.000000e+00f; /* 0x3104e: vmov.f32 s1, #1.000000e+00 */
    r0 = (uintptr_t)((uint8_t *)state + 380); /* 0x31052: ldr r0, [pc, #0xd4] */
    r1 = r4 + (0x80); /* 0x31054: add.w r1, r4, #0x80 */
    s1 = (s1 - s0); /* 0x31058: vsub.f32 s1, s1, s0 */
    s2 = -2.000000e+00f; /* 0x3105c: vmov.f32 s2, #-2.000000e+00 */
    s2 = (s0 * s2); /* 0x31060: vmul.f32 s2, s0, s2 */
    s1 = (s1 * s1); /* 0x31064: vmul.f32 s1, s1, s1 */
    s0 = (s0 * s0); /* 0x31068: vmul.f32 s0, s0, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x3106c: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s16; /* 0x31070: vstr s16, [r0, #4] */
    *(float *)(r0 + (8)) = s16; /* 0x31074: vstr s16, [r0, #8] */
    *(float *)(r1 + (0)) = s2; /* 0x31078: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x3107c: vstr s0, [r1, #4] */
    ; /* 0x31080: vpop {d8, d9} */
    return; /* 0x31084: pop {r4, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x3112c: push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, lr} */
    flags_sub(r1, 0x0, &n, &z, &c, &v); r8 = r1 - (0x0); /* 0x31130: subs.w r8, r1, #0x0 */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x31134: ldr r1, [pc, #0x3fc] */
    ; /* 0x31136: vpush {d8, d9, d10, d11, d12, d13, d14} */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x3113a: ldrh r0, [r2] */
    s19 = 0x0.0p+0f; /* 0x3113c: vldr s19, [pc, #1016] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x31140: ldr r3, [pc, #0x3f8] */
    r6 = 0x0; /* 0x31142: mov.w r6, #0x0 */
    r9 = (uintptr_t)on;
    r3 = r3 + (((uint32_t)r0 << 2)); /* 0x3114a: add.w r3, r3, r0, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x3114e: ldr r0, [pc, #0x3f0] */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x31150: ldr.w r12, [pc, #0x3f0] */
    s0 = *(float *)(r3 + (0)); /* 0x31154: vldr s0, [r3] */
    *(float *)(r0 + (8)) = s0; /* 0x31158: vstr s0, [r0, #8] */
    r3 = *(uint16_t *)(r2 + (0x2)); /* 0x3115c: ldrh r3, [r2, #0x2] */
    s1 = *(float *)(r1 + (0)); /* 0x3115e: vldr s1, [r1] */
    s0 = from_bits(r3); /* 0x31162: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x31166: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x3116a: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (24)) = s0; /* 0x3116e: vstr s0, [r0, #24] */
    r3 = *(uint16_t *)(r2 + (0x4)); /* 0x31172: ldrh r3, [r2, #0x4] */
    r3 = r12 + (((uint32_t)r3 << 2)); /* 0x31174: add.w r3, r12, r3, lsl #2 */
    s0 = *(float *)(r3 + (0)); /* 0x31178: vldr s0, [r3] */
    *(float *)(r0 + (32)) = s0; /* 0x3117c: vstr s0, [r0, #32] */
    r3 = *(uint16_t *)(r2 + (0x6)); /* 0x31180: ldrh r3, [r2, #0x6] */
    s0 = from_bits(r3); /* 0x31182: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x31186: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x3118a: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (40)) = s0; /* 0x3118e: vstr s0, [r0, #40] */
    r3 = *(uint16_t *)(r2 + (0x8)); /* 0x31192: ldrh r3, [r2, #0x8] */
    s0 = from_bits(r3); /* 0x31194: vmov s0, r3 */
    s0 = (float)to_bits(s0); /* 0x31198: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s1); /* 0x3119c: vmul.f32 s0, s0, s1 */
    *(float *)(r0 + (48)) = s0; /* 0x311a0: vstr s0, [r0, #48] */
    r1 = *(uint16_t *)(r2 + (0xa)); /* 0x311a4: ldrh r1, [r2, #0xa] */
    s0 = from_bits(r1); /* 0x311a6: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x311aa: vcvt.f32.u32 s0, s0 */
    *(float *)(r0 + (16)) = s0; /* 0x311ae: vstr s0, [r0, #16] */
    ; /* 0x311b2: ittt le */
    ; /* 0x311b4: vpople {d8, d9, d10, d11, d12, d13, d14} */
    if (z || n != v) { return; } /* 0x311ba: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
    s17 = 0x1.a36e2e0000000p-14f; /* 0x311be: vldr s17, [pc, #904] */
    s21 = 0x1.182ff80000000p+0f; /* 0x311c2: vldr s21, [pc, #904] */
    s22 = 0x1.cfa0080000000p-1f; /* 0x311c6: vldr s22, [pc, #904] */
    s18 = 0x1.82ffd00000000p-4f; /* 0x311ca: vldr s18, [pc, #904] */
    s20 = 0x1.19999a0000000p+0f; /* 0x311ce: vldr s20, [pc, #904] */
L311d2: r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x311d2: ldr r0, [pc, #0x36c] */
    s0 = *(float *)(r0 + (12)); /* 0x311d4: vldr s0, [r0, #12] */
    s5 = *(float *)(r0 + (8)); /* 0x311d8: vldr s5, [r0, #8] */
    fn = (s0 < s5); fz = (s0 == s5); fv = (s0 != s0 || s5 != s5); fc = !fn; /* 0x311dc: vcmp.f32 s0, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x311e0: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3120e; } /* 0x311e4: beq 0x3120e */
    fn = (s5 < s0); fz = (s5 == s0); fv = (s5 != s5 || s0 != s0); fc = !fn; /* 0x311e6: vcmpe.f32 s5, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x311ea: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31200; } /* 0x311ee: ble 0x31200 */
    s1 = (s0 + s17); /* 0x311f0: vadd.f32 s1, s0, s17 */
    fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x311f4: vcmpe.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x311f8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31212; } /* 0x311fc: ble 0x31212 */
    goto L3120e; /* 0x311fe: b 0x3120e */
L31200: s1 = (s0 - s17); /* 0x31200: vsub.f32 s1, s0, s17 */
    fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x31204: vcmpe.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31208: vmrs APSR_nzcv, fpscr */
    if (c) { goto L31212; } /* 0x3120c: bhs 0x31212 */
L3120e: s1 = s5; /* 0x3120e: vmov.f32 s1, s5 */
L31212: *(float *)(r0 + (12)) = s1; /* 0x31212: vstr s1, [r0, #12] */
    s0 = *(float *)(r0 + (16)); /* 0x31216: vldr s0, [r0, #16] */
    *(float *)(r0 + (20)) = s0; /* 0x3121a: vstr s0, [r0, #20] */
    s0 = *(float *)(r0 + (28)); /* 0x3121e: vldr s0, [r0, #28] */
    s2 = *(float *)(r0 + (24)); /* 0x31222: vldr s2, [r0, #24] */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x31226: vcmp.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3122a: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31258; } /* 0x3122e: beq 0x31258 */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x31230: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31234: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3124a; } /* 0x31238: ble 0x3124a */
    s0 = (s0 + s17); /* 0x3123a: vadd.f32 s0, s0, s17 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x3123e: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31242: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3125c; } /* 0x31246: ble 0x3125c */
    goto L31258; /* 0x31248: b 0x31258 */
L3124a: s0 = (s0 - s17); /* 0x3124a: vsub.f32 s0, s0, s17 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x3124e: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31252: vmrs APSR_nzcv, fpscr */
    if (c) { goto L3125c; } /* 0x31256: bhs 0x3125c */
L31258: s0 = s2; /* 0x31258: vmov.f32 s0, s2 */
L3125c: *(float *)(r0 + (28)) = s0; /* 0x3125c: vstr s0, [r0, #28] */
    s0 = *(float *)(r0 + (36)); /* 0x31260: vldr s0, [r0, #36] */
    s4 = *(float *)(r0 + (32)); /* 0x31264: vldr s4, [r0, #32] */
    fn = (s0 < s4); fz = (s0 == s4); fv = (s0 != s0 || s4 != s4); fc = !fn; /* 0x31268: vcmp.f32 s0, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3126c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3129a; } /* 0x31270: beq 0x3129a */
    fn = (s4 < s0); fz = (s4 == s0); fv = (s4 != s4 || s0 != s0); fc = !fn; /* 0x31272: vcmpe.f32 s4, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31276: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3128c; } /* 0x3127a: ble 0x3128c */
    s2 = (s0 + s17); /* 0x3127c: vadd.f32 s2, s0, s17 */
    fn = (s2 < s4); fz = (s2 == s4); fv = (s2 != s2 || s4 != s4); fc = !fn; /* 0x31280: vcmpe.f32 s2, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31284: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3129e; } /* 0x31288: ble 0x3129e */
    goto L3129a; /* 0x3128a: b 0x3129a */
L3128c: s2 = (s0 - s17); /* 0x3128c: vsub.f32 s2, s0, s17 */
    fn = (s2 < s4); fz = (s2 == s4); fv = (s2 != s2 || s4 != s4); fc = !fn; /* 0x31290: vcmpe.f32 s2, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31294: vmrs APSR_nzcv, fpscr */
    if (c) { goto L3129e; } /* 0x31298: bhs 0x3129e */
L3129a: s2 = s4; /* 0x3129a: vmov.f32 s2, s4 */
L3129e: s6 = s2; /* 0x3129e: vmov.f32 s6, s2 */
    *(float *)(r0 + (36)) = s6; /* 0x312a2: vstr s6, [r0, #36] */
    s0 = *(float *)(r0 + (44)); /* 0x312a6: vldr s0, [r0, #44] */
    s2 = *(float *)(r0 + (40)); /* 0x312aa: vldr s2, [r0, #40] */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x312ae: vcmp.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x312b2: vmrs APSR_nzcv, fpscr */
    if (z) { goto L312e0; } /* 0x312b6: beq 0x312e0 */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x312b8: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x312bc: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L312d2; } /* 0x312c0: ble 0x312d2 */
    s0 = (s0 + s17); /* 0x312c2: vadd.f32 s0, s0, s17 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x312c6: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x312ca: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L312e4; } /* 0x312ce: ble 0x312e4 */
    goto L312e0; /* 0x312d0: b 0x312e0 */
L312d2: s0 = (s0 - s17); /* 0x312d2: vsub.f32 s0, s0, s17 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x312d6: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x312da: vmrs APSR_nzcv, fpscr */
    if (c) { goto L312e4; } /* 0x312de: bhs 0x312e4 */
L312e0: s0 = s2; /* 0x312e0: vmov.f32 s0, s2 */
L312e4: *(float *)(r0 + (44)) = s0; /* 0x312e4: vstr s0, [r0, #44] */
    s8 = s0; /* 0x312e8: vmov.f32 s8, s0 */
    s3 = *(float *)(r0 + (52)); /* 0x312ec: vldr s3, [r0, #52] */
    s0 = *(float *)(r0 + (48)); /* 0x312f0: vldr s0, [r0, #48] */
    fn = (s3 < s0); fz = (s3 == s0); fv = (s3 != s3 || s0 != s0); fc = !fn; /* 0x312f4: vcmp.f32 s3, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x312f8: vmrs APSR_nzcv, fpscr */
    if (z) { goto L31326; } /* 0x312fc: beq 0x31326 */
    fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x312fe: vcmpe.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31302: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31318; } /* 0x31306: ble 0x31318 */
    s3 = (s3 + s17); /* 0x31308: vadd.f32 s3, s3, s17 */
    fn = (s3 < s0); fz = (s3 == s0); fv = (s3 != s3 || s0 != s0); fc = !fn; /* 0x3130c: vcmpe.f32 s3, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31310: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3132a; } /* 0x31314: ble 0x3132a */
    goto L31326; /* 0x31316: b 0x31326 */
L31318: s3 = (s3 - s17); /* 0x31318: vsub.f32 s3, s3, s17 */
    fn = (s3 < s0); fz = (s3 == s0); fv = (s3 != s3 || s0 != s0); fc = !fn; /* 0x3131c: vcmpe.f32 s3, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31320: vmrs APSR_nzcv, fpscr */
    if (c) { goto L3132a; } /* 0x31324: bhs 0x3132a */
L31326: s3 = s0; /* 0x31326: vmov.f32 s3, s0 */
L3132a: s7 = s3; /* 0x3132a: vmov.f32 s7, s3 */
    *(float *)(r0 + (52)) = s7; /* 0x3132e: vstr s7, [r0, #52] */
    r1 = *(uint8_t *)(r9 + (0)); /* 0x31332: ldrb.w r1, [r9] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); /* 0x31336: cmp r1, #0x0 */
    if (z) { goto L318ac; } /* 0x31338: beq.w 0x318ac */
    r1 = (uintptr_t)data;
    fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x3133e: vcmp.f32 s1, s5 */
    r7 = r1 + (((uint32_t)r6 << 2)); /* 0x31342: add.w r7, r1, r6, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31346: vmrs APSR_nzcv, fpscr */
    s16 = *(float *)(r7 + (0)); /* 0x3134a: vldr s16, [r7] */
    if (z) { goto L31386; } /* 0x3134e: beq 0x31386 */
    s3 = (s1 * s1); /* 0x31350: vmul.f32 s3, s1, s1 */
    r1 = (uintptr_t)((uint8_t *)state + 80); /* 0x31354: ldr r1, [pc, #0x204] */
    r2 = r1 + (0x8); /* 0x31356: add.w r2, r1, #0x8 */
    s5 = s3; /* 0x3135a: vmov.f32 s5, s3 */
    s9 = (s3 - s1); /* 0x3135e: vsub.f32 s9, s3, s1 */
    s5 = s5 - (s1 * s21); /* 0x31362: vmls.f32 s5, s1, s21 */
    s10 = (s1 - s3); /* 0x31366: vsub.f32 s10, s1, s3 */
    s3 = -s3 + (s1 * s22); /* 0x3136a: vnmls.f32 s3, s1, s22 */
    s1 = (s9 - s18); /* 0x3136e: vsub.f32 s1, s9, s18 */
    s9 = (s10 - s18); /* 0x31372: vsub.f32 s9, s10, s18 */
    *(float *)(r1 + (0)) = s5; /* 0x31376: vstr s5, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x3137a: vstr s3, [r1, #4] */
    *(float *)(r2 + (0)) = s1; /* 0x3137e: vstr s1, [r2] */
    *(float *)(r2 + (4)) = s9; /* 0x31382: vstr s9, [r2, #4] */
L31386: fn = (s6 < s4); fz = (s6 == s4); fv = (s6 != s6 || s4 != s4); fc = !fn; /* 0x31386: vcmp.f32 s6, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3138a: vmrs APSR_nzcv, fpscr */
    ; /* 0x3138e: itttt eq */
    if (z) { fn = (s8 < s2); fz = (s8 == s2); fv = (s8 != s8 || s2 != s2); fc = !fn; } /* 0x31390: vcmpeq.f32 s8, s2 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x31394: vmrseq APSR_nzcv, fpscr */
    if (z) { fn = (s7 < s0); fz = (s7 == s0); fv = (s7 != s7 || s0 != s0); fc = !fn; } /* 0x31398: vcmpeq.f32 s7, s0 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x3139c: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L313a6; } /* 0x313a0: beq 0x313a6 */
    update_tone(); /* 0x313a2: bl 0x318e4 */
L313a6: r12 = (uintptr_t)((uint8_t *)state + 160); /* 0x313a6: ldr.w r12, [pc, #0x1b8] */
    s0 = (s16 * s20); /* 0x313aa: vmul.f32 s0, s16, s20 */
    r2 = r12 + (0x18); /* 0x313ae: add.w r2, r12, #0x18 */
    r5 = (uintptr_t)((uint8_t *)state + 56); /* 0x313b2: ldr r5, [pc, #0x1b0] */
    r1 = r2 + (0x24); /* 0x313b4: add.w r1, r2, #0x24 */
    r0 = r1 + (0xc); /* 0x313b8: add.w r0, r1, #0xc */
    lr = r0 - (0x54); /* 0x313bc: sub.w lr, r0, #0x54 */
    r11 = r5 + (0x8); /* 0x313c0: add.w r11, r5, #0x8 */
    *(float *)(lr + (0)) = s0; /* 0x313c4: vstr s0, [lr] */
    lr = r0 - (0x60); /* 0x313c8: sub.w lr, r0, #0x60 */
    s4 = *(float *)(r5 + (0)); /* 0x313cc: vldr s4, [r5] */
    s1 = *(float *)(lr + (0)); /* 0x313d0: vldr s1, [lr] */
    s6 = *(float *)(r5 + (4)); /* 0x313d4: vldr s6, [r5, #4] */
    r5 = r0 - (0x54); /* 0x313d8: sub.w r5, r0, #0x54 */
    s1 = (s0 * s1); /* 0x313dc: vmul.f32 s1, s0, s1 */
    s9 = *(float *)(lr + (4)); /* 0x313e0: vldr s9, [lr, #4] */
    s3 = *(float *)(r5 + (4)); /* 0x313e4: vldr s3, [r5, #4] */
    lr = r0 - (0x54); /* 0x313e8: sub.w lr, r0, #0x54 */
    s2 = *(float *)(r12 + (4)); /* 0x313ec: vldr s2, [r12, #4] */
    s7 = *(float *)(lr + (8)); /* 0x313f0: vldr s7, [lr, #8] */
    s1 = s1 + (s3 * s9); /* 0x313f4: vmla.f32 s1, s3, s9 */
    lr = r0 - (0x60); /* 0x313f8: sub.w lr, r0, #0x60 */
    s5 = *(float *)(r12 + (8)); /* 0x313fc: vldr s5, [r12, #8] */
    s8 = *(float *)(lr + (8)); /* 0x31400: vldr s8, [lr, #8] */
    lr = r0 - (0x54); /* 0x31404: sub.w lr, r0, #0x54 */
    r4 = r2 - (0xc); /* 0x31408: sub.w r4, r2, #0xc */
    s1 = s1 + (s7 * s8); /* 0x3140c: vmla.f32 s1, s7, s8 */
    r3 = r2 + (0xc); /* 0x31410: add.w r3, r2, #0xc */
    r10 = r1 - (0xc); /* 0x31414: sub.w r10, r1, #0xc */
    r5 = r0 + (0x2c); /* 0x31418: add.w r5, r0, #0x2c */
    s1 = s1 - (s2 * s4); /* 0x3141c: vmls.f32 s1, s2, s4 */
    s1 = s1 - (s5 * s6); /* 0x31420: vmls.f32 s1, s5, s6 */
    *(float *)(r12 + (0)) = s1; /* 0x31424: vstr s1, [r12] */
    *(float *)(lr + (8)) = s3; /* 0x31428: vstr s3, [lr, #8] */
    *(float *)(lr + (4)) = s0; /* 0x3142c: vstr s0, [lr, #4] */
    *(float *)(r12 + (8)) = s2; /* 0x31430: vstr s2, [r12, #8] */
    *(float *)(r12 + (4)) = s1; /* 0x31434: vstr s1, [r12, #4] */
    *(float *)(r2 + (0)) = s1; /* 0x31438: vstr s1, [r2] */
    s0 = *(float *)(r4 + (0)); /* 0x3143c: vldr s0, [r4] */
    s4 = *(float *)(r4 + (4)); /* 0x31440: vldr s4, [r4, #4] */
    s3 = *(float *)(r2 + (4)); /* 0x31444: vldr s3, [r2, #4] */
    s0 = (s1 * s0); /* 0x31448: vmul.f32 s0, s1, s0 */
    s9 = *(float *)(r4 + (8)); /* 0x3144c: vldr s9, [r4, #8] */
    s8 = *(float *)(r2 + (8)); /* 0x31450: vldr s8, [r2, #8] */
    s7 = *(float *)(r11 + (0)); /* 0x31454: vldr s7, [r11] */
    s0 = s0 + (s3 * s4); /* 0x31458: vmla.f32 s0, s3, s4 */
    s2 = *(float *)(r3 + (4)); /* 0x3145c: vldr s2, [r3, #4] */
    s6 = *(float *)(r11 + (4)); /* 0x31460: vldr s6, [r11, #4] */
    s5 = *(float *)(r3 + (8)); /* 0x31464: vldr s5, [r3, #8] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x31468: ldr r4, [pc, #0xd4] */
    lr = r0 + (0xc); /* 0x3146a: add.w lr, r0, #0xc */
    r12 = r0 + (0x3c); /* 0x3146e: add.w r12, r0, #0x3c */
    s0 = s0 + (s8 * s9); /* 0x31472: vmla.f32 s0, s8, s9 */
    r11 = r0 + (0x1c); /* 0x31476: add.w r11, r0, #0x1c */
    s0 = s0 - (s2 * s7); /* 0x3147a: vmls.f32 s0, s2, s7 */
    s0 = s0 - (s5 * s6); /* 0x3147e: vmls.f32 s0, s5, s6 */
    *(float *)(r3 + (0)) = s0; /* 0x31482: vstr s0, [r3] */
    *(float *)(r2 + (8)) = s3; /* 0x31486: vstr s3, [r2, #8] */
    *(float *)(r2 + (4)) = s1; /* 0x3148a: vstr s1, [r2, #4] */
    *(float *)(r3 + (8)) = s2; /* 0x3148e: vstr s2, [r3, #8] */
    *(float *)(r3 + (4)) = s0; /* 0x31492: vstr s0, [r3, #4] */
    *(float *)(r1 + (0)) = s0; /* 0x31496: vstr s0, [r1] */
    s1 = *(float *)(r10 + (0)); /* 0x3149a: vldr s1, [r10] */
    s9 = *(float *)(r10 + (4)); /* 0x3149e: vldr s9, [r10, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x314a2: vldr s3, [r1, #4] */
    s1 = (s0 * s1); /* 0x314a6: vmul.f32 s1, s0, s1 */
    s8 = *(float *)(r10 + (8)); /* 0x314aa: vldr s8, [r10, #8] */
    s7 = *(float *)(r1 + (8)); /* 0x314ae: vldr s7, [r1, #8] */
    r2 = r4 + (0x48); /* 0x314b2: add.w r2, r4, #0x48 */
    s1 = s1 + (s3 * s9); /* 0x314b6: vmla.f32 s1, s3, s9 */
    s6 = *(float *)(r2 + (0)); /* 0x314ba: vldr s6, [r2] */
    s2 = *(float *)(r0 + (4)); /* 0x314be: vldr s2, [r0, #4] */
    s5 = *(float *)(r2 + (4)); /* 0x314c2: vldr s5, [r2, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x314c6: vldr s4, [r0, #8] */
    s1 = s1 + (s7 * s8); /* 0x314ca: vmla.f32 s1, s7, s8 */
    s1 = s1 - (s2 * s6); /* 0x314ce: vmls.f32 s1, s2, s6 */
    s1 = s1 - (s4 * s5); /* 0x314d2: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x314d6: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x314da: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x314de: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x314e2: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x314e6: vstr s1, [r0, #4] */
    *(float *)(r5 + (0)) = s1; /* 0x314ea: vstr s1, [r5] */
    s0 = *(float *)(lr + (0)); /* 0x314ee: vldr s0, [lr] */
    s2 = *(float *)(lr + (4)); /* 0x314f2: vldr s2, [lr, #4] */
    s6 = *(float *)(r5 + (4)); /* 0x314f6: vldr s6, [r5, #4] */
    s0 = (s1 * s0); /* 0x314fa: vmul.f32 s0, s1, s0 */
    s14 = *(float *)(lr + (8)); /* 0x314fe: vldr s14, [lr, #8] */
    s4 = *(float *)(r5 + (8)); /* 0x31502: vldr s4, [r5, #8] */
    s13 = *(float *)(lr + (12)); /* 0x31506: vldr s13, [lr, #12] */
    s0 = s0 + (s6 * s2); /* 0x3150a: vmla.f32 s0, s6, s2 */
    s12 = *(float *)(r5 + (12)); /* 0x3150e: vldr s12, [r5, #12] */
    s11 = *(float *)(r11 + (4)); /* 0x31512: vldr s11, [r11, #4] */
    s5 = *(float *)(r12 + (4)); /* 0x31516: vldr s5, [r12, #4] */
    s10 = *(float *)(r11 + (8)); /* 0x3151a: vldr s10, [r11, #8] */
    s3 = *(float *)(r12 + (8)); /* 0x3151e: vldr s3, [r12, #8] */
    s0 = s0 + (s4 * s14); /* 0x31522: vmla.f32 s0, s4, s14 */
    s8 = *(float *)(r12 + (12)); /* 0x31526: vldr s8, [r12, #12] */
    s9 = *(float *)(r11 + (12)); /* 0x3152a: vldr s9, [r11, #12] */
    s7 = *(float *)(r11 + (0)); /* 0x3152e: vldr s7, [r11] */
    goto L31568; /* 0x31532: b 0x31568 */
L31568: s0 = s0 + (s12 * s13); /* 0x31568: vmla.f32 s0, s12, s13 */
    s0 = s0 - (s5 * s11); /* 0x3156c: vmls.f32 s0, s5, s11 */
    s0 = s0 - (s3 * s10); /* 0x31570: vmls.f32 s0, s3, s10 */
    s0 = s0 - (s8 * s9); /* 0x31574: vmls.f32 s0, s8, s9 */
    s2 = (s0 / s7); /* 0x31578: vdiv.f32 s2, s0, s7 */
    *(float *)(r12 + (0)) = s2; /* 0x3157c: vstr s2, [r12] */
    *(float *)(r5 + (12)) = s4; /* 0x31580: vstr s4, [r5, #12] */
    *(float *)(r5 + (8)) = s6; /* 0x31584: vstr s6, [r5, #8] */
    *(float *)(r5 + (4)) = s1; /* 0x31588: vstr s1, [r5, #4] */
    *(float *)(r12 + (12)) = s3; /* 0x3158c: vstr s3, [r12, #12] */
    *(float *)(r12 + (8)) = s5; /* 0x31590: vstr s5, [r12, #8] */
    *(float *)(r12 + (4)) = s2; /* 0x31594: vstr s2, [r12, #4] */
    s0 = *(float *)(r4 + (20)); /* 0x31598: vldr s0, [r4, #20] */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x3159c: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x315a0: vmrs APSR_nzcv, fpscr */
    ; /* 0x315a4: itt eq */
    if (z) { s0 = *(float *)(r4 + (12)); } /* 0x315a6: vldreq s0, [r4, #12] */
    if (z) { s0 = (s2 * s0); } /* 0x315aa: vmuleq.f32 s0, s2, s0 */
    if (z) { goto L315f6; } /* 0x315ae: beq 0x315f6 */
    r0 = (uintptr_t)((uint8_t *)state + 96); /* 0x315b0: ldr r0, [pc, #0x30c] */
    r2 = r0 - (0x10); /* 0x315b2: sub.w r2, r0, #0x10 */
    *(float *)(r0 + (0)) = s2; /* 0x315b6: vstr s2, [r0] */
    s1 = *(float *)(r2 + (0)); /* 0x315ba: vldr s1, [r2] */
    s6 = *(float *)(r2 + (4)); /* 0x315be: vldr s6, [r2, #4] */
    s5 = *(float *)(r0 + (4)); /* 0x315c2: vldr s5, [r0, #4] */
    s1 = (s2 * s1); /* 0x315c6: vmul.f32 s1, s2, s1 */
    r1 = r0 + (0x8); /* 0x315ca: add.w r1, r0, #0x8 */
    r3 = r0 - (0x8); /* 0x315ce: sub.w r3, r0, #0x8 */
    s0 = *(float *)(r1 + (4)); /* 0x315d2: vldr s0, [r1, #4] */
    s1 = s1 + (s5 * s6); /* 0x315d6: vmla.f32 s1, s5, s6 */
    s4 = *(float *)(r3 + (4)); /* 0x315da: vldr s4, [r3, #4] */
    s3 = *(float *)(r3 + (0)); /* 0x315de: vldr s3, [r3] */
    s1 = s1 - (s0 * s4); /* 0x315e2: vmls.f32 s1, s0, s4 */
    s0 = (s1 / s3); /* 0x315e6: vdiv.f32 s0, s1, s3 */
    *(float *)(r1 + (0)) = s0; /* 0x315ea: vstr s0, [r1] */
    *(float *)(r0 + (4)) = s2; /* 0x315ee: vstr s2, [r0, #4] */
    *(float *)(r1 + (4)) = s0; /* 0x315f2: vstr s0, [r1, #4] */
L315f6: r0 = (uintptr_t)((uint8_t *)state + 320); /* 0x315f6: ldr r0, [pc, #0x2cc] */
    r11 = (uintptr_t)((uint8_t *)state + 112); /* 0x315f8: ldr.w r11, [pc, #0x2cc] */
    lr = r0 - (0xc); /* 0x315fc: sub.w lr, r0, #0xc */
    *(float *)(r0 + (0)) = s0; /* 0x31600: vstr s0, [r0] */
    s1 = *(float *)(lr + (0)); /* 0x31604: vldr s1, [lr] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x31608: adds r0, #0xc */
    s8 = *(float *)(lr + (4)); /* 0x3160a: vldr s8, [lr, #4] */
    s9 = *(float *)(lr + (8)); /* 0x3160e: vldr s9, [lr, #8] */
    lr = r0 - (0xc); /* 0x31612: sub.w lr, r0, #0xc */
    s1 = (s0 * s1); /* 0x31616: vmul.f32 s1, s0, s1 */
    s2 = *(float *)(lr + (4)); /* 0x3161a: vldr s2, [lr, #4] */
    s7 = *(float *)(lr + (8)); /* 0x3161e: vldr s7, [lr, #8] */
    s6 = *(float *)(r11 + (0)); /* 0x31622: vldr s6, [r11] */
    s1 = s1 + (s2 * s8); /* 0x31626: vmla.f32 s1, s2, s8 */
    s3 = *(float *)(r0 + (4)); /* 0x3162a: vldr s3, [r0, #4] */
    s5 = *(float *)(r11 + (4)); /* 0x3162e: vldr s5, [r11, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x31632: vldr s4, [r0, #8] */
    r1 = r0 + (0x18); /* 0x31636: add.w r1, r0, #0x18 */
    r5 = r0 + (0xc); /* 0x3163a: add.w r5, r0, #0xc */
    s1 = s1 + (s7 * s9); /* 0x3163e: vmla.f32 s1, s7, s9 */
    r2 = r0 + (0x24); /* 0x31642: add.w r2, r0, #0x24 */
    r3 = r0 + (0x3c); /* 0x31646: add.w r3, r0, #0x3c */
    r10 = r0 + (0x30); /* 0x3164a: add.w r10, r0, #0x30 */
    r12 = r0 + (0x48); /* 0x3164e: add.w r12, r0, #0x48 */
    r11 = r11 + (0x10); /* 0x31652: add.w r11, r11, #0x10 */
    s1 = s1 - (s3 * s6); /* 0x31656: vmls.f32 s1, s3, s6 */
    s1 = s1 - (s4 * s5); /* 0x3165a: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x3165e: vstr s1, [r0] */
    *(float *)(lr + (8)) = s2; /* 0x31662: vstr s2, [lr, #8] */
    *(float *)(lr + (4)) = s0; /* 0x31666: vstr s0, [lr, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x3166a: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x3166e: vstr s1, [r0, #4] */
    *(float *)(r1 + (0)) = s1; /* 0x31672: vstr s1, [r1] */
    s0 = *(float *)(r5 + (0)); /* 0x31676: vldr s0, [r5] */
    s9 = *(float *)(r5 + (4)); /* 0x3167a: vldr s9, [r5, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x3167e: vldr s3, [r1, #4] */
    s0 = (s1 * s0); /* 0x31682: vmul.f32 s0, s1, s0 */
    s8 = *(float *)(r5 + (8)); /* 0x31686: vldr s8, [r5, #8] */
    s7 = *(float *)(r1 + (8)); /* 0x3168a: vldr s7, [r1, #8] */
    r0 = r11 - (0x8); /* 0x3168e: sub.w r0, r11, #0x8 */
    s0 = s0 + (s3 * s9); /* 0x31692: vmla.f32 s0, s3, s9 */
    s6 = *(float *)(r0 + (0)); /* 0x31696: vldr s6, [r0] */
    s2 = *(float *)(r2 + (4)); /* 0x3169a: vldr s2, [r2, #4] */
    s5 = *(float *)(r0 + (4)); /* 0x3169e: vldr s5, [r0, #4] */
    s4 = *(float *)(r2 + (8)); /* 0x316a2: vldr s4, [r2, #8] */
    s0 = s0 + (s7 * s8); /* 0x316a6: vmla.f32 s0, s7, s8 */
    s0 = s0 - (s2 * s6); /* 0x316aa: vmls.f32 s0, s2, s6 */
    s0 = s0 - (s4 * s5); /* 0x316ae: vmls.f32 s0, s4, s5 */
    *(float *)(r2 + (0)) = s0; /* 0x316b2: vstr s0, [r2] */
    *(float *)(r1 + (8)) = s3; /* 0x316b6: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x316ba: vstr s1, [r1, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x316be: vstr s2, [r2, #8] */
    s4 = __builtin_fabsf(s0); /* 0x316c2: vabs.f32 s4, s0 */
    *(float *)(r2 + (4)) = s0; /* 0x316c6: vstr s0, [r2, #4] */
    *(float *)(r3 + (0)) = s4; /* 0x316ca: vstr s4, [r3] */
    s2 = *(float *)(r10 + (0)); /* 0x316ce: vldr s2, [r10] */
    s10 = *(float *)(r10 + (4)); /* 0x316d2: vldr s10, [r10, #4] */
    s1 = *(float *)(r3 + (4)); /* 0x316d6: vldr s1, [r3, #4] */
    s2 = (s4 * s2); /* 0x316da: vmul.f32 s2, s4, s2 */
    s9 = *(float *)(r10 + (8)); /* 0x316de: vldr s9, [r10, #8] */
    s8 = *(float *)(r3 + (8)); /* 0x316e2: vldr s8, [r3, #8] */
    s7 = *(float *)(r11 + (0)); /* 0x316e6: vldr s7, [r11] */
    s2 = s2 + (s1 * s10); /* 0x316ea: vmla.f32 s2, s1, s10 */
    s3 = *(float *)(r12 + (4)); /* 0x316ee: vldr s3, [r12, #4] */
    s6 = *(float *)(r11 + (4)); /* 0x316f2: vldr s6, [r11, #4] */
    s5 = *(float *)(r12 + (8)); /* 0x316f6: vldr s5, [r12, #8] */
    s2 = s2 + (s8 * s9); /* 0x316fa: vmla.f32 s2, s8, s9 */
    s2 = s2 - (s3 * s7); /* 0x316fe: vmls.f32 s2, s3, s7 */
    s2 = s2 - (s5 * s6); /* 0x31702: vmls.f32 s2, s5, s6 */
    *(float *)(r12 + (0)) = s2; /* 0x31706: vstr s2, [r12] */
    *(float *)(r3 + (8)) = s1; /* 0x3170a: vstr s1, [r3, #8] */
    *(float *)(r3 + (4)) = s4; /* 0x3170e: vstr s4, [r3, #4] */
    *(float *)(r12 + (8)) = s3; /* 0x31712: vstr s3, [r12, #8] */
    *(float *)(r12 + (4)) = s2; /* 0x31716: vstr s2, [r12, #4] */
    *(float *)(r4 + (0)) = s0; /* 0x3171a: vstr s0, [r4] */
    s5 = 3.500000e+00f; /* 0x3171e: vmov.f32 s5, #3.500000e+00 */
    s24 = 5.000000e-01f; /* 0x31722: vmov.f32 s24, #5.000000e-01 */
    s1 = *(float *)(r4 + (4)); /* 0x31726: vldr s1, [r4, #4] */
    s24 = s24 + (s2 * s5); /* 0x3172a: vmla.f32 s24, s2, s5 */
    r1 = 0x3e051eb8u; /* 0x3172e: ldr r1, [pc, #0x19c] */
    s5 = (s0 - s1); /* 0x31730: vsub.f32 s5, s0, s1 */
    s23 = 1.000000e+00f; /* 0x31734: vmov.f32 s23, #1.000000e+00 */
    s3 = 3.000000e+00f; /* 0x31738: vmov.f32 s3, #3.000000e+00 */
    s4 = 2.000000e+00f; /* 0x3173c: vmov.f32 s4, #2.000000e+00 */
    s25 = 0x1.3333340000000p-3f; /* 0x31740: vldr s25, [pc, #396] */
    s2 = s23; /* 0x31744: vmov.f32 s2, s23 */
    s16 = s1; /* 0x31748: vmov.f32 s16, s1 */
    s2 = s2 + (s24 * s3); /* 0x3174c: vmla.f32 s2, s24, s3 */
    s0 = s1; /* 0x31750: vmov.f32 s0, s1 */
    s26 = (s23 / s2); /* 0x31754: vdiv.f32 s26, s23, s2 */
    s2 = (s5 / s3); /* 0x31758: vdiv.f32 s2, s5, s3 */
    r0 = to_bits(s26); /* 0x3175c: vmov r0, s26 */
    flags_sub(r0, r1, &n, &z, &c, &v); /* 0x31760: cmp r0, r1 */
    s16 = s16 + (s2 * s4); /* 0x31762: vmla.f32 s16, s2, s4 */
    s29 = (s1 + s2); /* 0x31766: vadd.f32 s29, s1, s2 */
    s27 = s16; /* 0x3176a: vmov.f32 s27, s16 */
    s16 = s0; /* 0x3176e: vmov.f32 s16, s0 */
    s16 = s16 + (s2 * s3); /* 0x31772: vmla.f32 s16, s2, s3 */
    ; /* 0x31776: it le */
    if (z || n != v) { s26 = 0x1.0a3d700000000p-3f; } /* 0x31778: vldrle s26, [pc, #344] */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x3177c: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x31780: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L31798; } /* 0x31784: ble 0x31798 */
    s0 = -(s24 * s0); /* 0x31786: vnmul.f32 s0, s24, s0 */
    s0 = stock_drive_exp(s0); /* 0x3178a: bl 0x30650 */
    s0 = (s23 - s0); /* 0x3178e: vsub.f32 s0, s23, s0 */
    s0 = (s0 * s25); /* 0x31792: vmul.f32 s0, s0, s25 */
    goto L317a8; /* 0x31796: b 0x317a8 */
L31798: s0 = (s0 * s24); /* 0x31798: vmul.f32 s0, s0, s24 */
    s0 = stock_drive_exp(s0); /* 0x3179c: bl 0x30650 */
    s0 = (s23 - s0); /* 0x317a0: vsub.f32 s0, s23, s0 */
    s0 = -(s25 * s0); /* 0x317a4: vnmul.f32 s0, s25, s0 */
L317a8: fn = (s29 < 0.0f); fz = (s29 == 0.0f); fv = (s29 != s29 || 0.0f != 0.0f); fc = !fn; /* 0x317a8: vcmpe.f32 s29, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x317ac: vmrs APSR_nzcv, fpscr */
    s28 = (s0 * s26); /* 0x317b0: vmul.f32 s28, s0, s26 */
    if (z || n != v) { goto L317c8; } /* 0x317b4: ble 0x317c8 */
    s0 = -(s24 * s29); /* 0x317b6: vnmul.f32 s0, s24, s29 */
    s0 = stock_drive_exp(s0); /* 0x317ba: bl 0x30650 */
    s0 = (s23 - s0); /* 0x317be: vsub.f32 s0, s23, s0 */
    s0 = (s0 * s25); /* 0x317c2: vmul.f32 s0, s0, s25 */
    goto L317d8; /* 0x317c6: b 0x317d8 */
L317c8: s0 = (s29 * s24); /* 0x317c8: vmul.f32 s0, s29, s24 */
    s0 = stock_drive_exp(s0); /* 0x317cc: bl 0x30650 */
    s0 = (s23 - s0); /* 0x317d0: vsub.f32 s0, s23, s0 */
    s0 = -(s25 * s0); /* 0x317d4: vnmul.f32 s0, s25, s0 */
L317d8: fn = (s27 < 0.0f); fz = (s27 == 0.0f); fv = (s27 != s27 || 0.0f != 0.0f); fc = !fn; /* 0x317d8: vcmpe.f32 s27, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x317dc: vmrs APSR_nzcv, fpscr */
    s29 = (s0 * s26); /* 0x317e0: vmul.f32 s29, s0, s26 */
    if (z || n != v) { goto L317f8; } /* 0x317e4: ble 0x317f8 */
    s0 = -(s24 * s27); /* 0x317e6: vnmul.f32 s0, s24, s27 */
    s0 = stock_drive_exp(s0); /* 0x317ea: bl 0x30650 */
    s0 = (s23 - s0); /* 0x317ee: vsub.f32 s0, s23, s0 */
    s0 = (s0 * s25); /* 0x317f2: vmul.f32 s0, s0, s25 */
    goto L31808; /* 0x317f6: b 0x31808 */
L317f8: s0 = (s27 * s24); /* 0x317f8: vmul.f32 s0, s27, s24 */
    s0 = stock_drive_exp(s0); /* 0x317fc: bl 0x30650 */
    s0 = (s23 - s0); /* 0x31800: vsub.f32 s0, s23, s0 */
    s0 = -(s25 * s0); /* 0x31804: vnmul.f32 s0, s25, s0 */
L31808: fn = (s16 < 0.0f); fz = (s16 == 0.0f); fv = (s16 != s16 || 0.0f != 0.0f); fc = !fn; /* 0x31808: vcmpe.f32 s16, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3180c: vmrs APSR_nzcv, fpscr */
    s27 = (s0 * s26); /* 0x31810: vmul.f32 s27, s0, s26 */
    if (z || n != v) { goto L31828; } /* 0x31814: ble 0x31828 */
    s0 = -(s24 * s16); /* 0x31816: vnmul.f32 s0, s24, s16 */
    s0 = stock_drive_exp(s0); /* 0x3181a: bl 0x30650 */
    s0 = (s23 - s0); /* 0x3181e: vsub.f32 s0, s23, s0 */
    s0 = (s0 * s25); /* 0x31822: vmul.f32 s0, s0, s25 */
    goto L31838; /* 0x31826: b 0x31838 */
L31828: s0 = (s16 * s24); /* 0x31828: vmul.f32 s0, s16, s24 */
    s0 = stock_drive_exp(s0); /* 0x3182c: bl 0x30650 */
    s0 = (s23 - s0); /* 0x31830: vsub.f32 s0, s23, s0 */
    s0 = -(s25 * s0); /* 0x31834: vnmul.f32 s0, s25, s0 */
L31838: r1 = (uintptr_t)((uint8_t *)state + 416); /* 0x31838: ldr r1, [pc, #0x9c] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x3183a: movs r2, #0x90 */
    s16 = s19; /* 0x3183c: vmov.f32 s16, s19 */
    r5 = r1; /* 0x31840: mov r5, r1 */
    s23 = (s0 * s26); /* 0x31842: vmul.f32 s23, s0, s26 */
    r0 = r5 + (0x10); /* 0x31846: add.w r0, r5, #0x10 */
    memmove((void *)r0, (const void *)r1, r2); /* 0x3184a: bl 0x300b2 */
    *(float *)(r5 + (12)) = s28; /* 0x3184e: vstr s28, [r5, #12] */
    *(float *)(r5 + (8)) = s29; /* 0x31852: vstr s29, [r5, #8] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 2052); /* 0x31856: ldr r3, [pc, #0x84] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x31858: movs r0, #0x27 */
    *(float *)(r5 + (4)) = s27; /* 0x3185a: vstr s27, [r5, #4] */
    *(float *)(r5 + (0)) = s23; /* 0x3185e: vstr s23, [r5] */
    ; /* 0x31862: nop  */
L31864: r2 = r3 + (((uint32_t)r0 << 2)); /* 0x31864: add.w r2, r3, r0, lsl #2 */
    r1 = r5 + (((uint32_t)r0 << 2)); /* 0x31868: add.w r1, r5, r0, lsl #2 */
    s2 = *(float *)(r2 + (0)); /* 0x3186c: vldr s2, [r2] */
    s3 = *(float *)(r1 + (0)); /* 0x31870: vldr s3, [r1] */
    s0 = *(float *)(r2 + (-4)); /* 0x31874: vldr s0, [r2, #-4] */
    s1 = *(float *)(r1 + (-4)); /* 0x31878: vldr s1, [r1, #-4] */
    s16 = s16 + (s2 * s3); /* 0x3187c: vmla.f32 s16, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x31880: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x31882: cmp.w r0, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x31886: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L31864; } /* 0x3188a: bgt 0x31864 */
    s1 = *(float *)(r4 + (0)); /* 0x3188c: vldr s1, [r4] */
    s0 = 0x1.b800000000000p+6f; /* 0x31890: vldr s0, [pc, #76] */
    *(float *)(r4 + (4)) = s1; /* 0x31894: vstr s1, [r4, #4] */
    s1 = *(float *)(r4 + (28)); /* 0x31898: vldr s1, [r4, #28] */
    s0 = (s16 * s0); /* 0x3189c: vmul.f32 s0, s16, s0 */
    s0 = (s0 * s1); /* 0x318a0: vmul.f32 s0, s0, s1 */
    *(float *)(r7 + (0)) = s0; /* 0x318a4: vstr s0, [r7] */
    *(float *)(r7 + (4)) = s0; /* 0x318a8: vstr s0, [r7, #4] */
L318ac: flags_add(r6, 0x2, &n, &z, &c, &v); r6 = r6 + (0x2); /* 0x318ac: adds r6, r6, #0x2 */
    flags_sub(r6, r8, &n, &z, &c, &v); /* 0x318ae: cmp r6, r8 */
    if (n != v) { goto L311d2; } /* 0x318b0: blt.w 0x311d2 */
    ; /* 0x318b4: vpop {d8, d9, d10, d11, d12, d13, d14} */
    return; /* 0x318ba: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, r12, pc} */
}

AMPERO_EFFECT(init, process);
