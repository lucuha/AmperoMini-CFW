/* C transcription of BlackTail. Stock FX1 SHA-256: 52bf426d0ce454735db18a21fe35b3364569572bdf08d69073424856b4a2329f */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[192];

#include "drive_filter.h"
static const float knob_curve[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.cb46ba0000000p-11f,
    0x1.cb89d60000000p-10f, 0x1.58969a0000000p-9f, 0x1.cb89d60000000p-9f, 0x1.1f2dc20000000p-8f,
    0x1.58a7620000000p-8f, 0x1.9210380000000p-8f, 0x1.cb89d60000000p-8f, 0x1.0279580000000p-7f,
    0x1.1f36260000000p-7f, 0x1.3bea920000000p-7f, 0x1.58a7620000000p-7f, 0x1.755bcc0000000p-7f,
    0x1.92189c0000000p-7f, 0x1.aecd080000000p-7f, 0x1.cb89d60000000p-7f, 0x1.e83e420000000p-7f,
    0x1.027d880000000p-6f, 0x1.10d7be0000000p-6f, 0x1.1f36260000000p-6f, 0x1.2d905c0000000p-6f,
    0x1.3beec40000000p-6f, 0x1.4a48fa0000000p-6f, 0x1.58a7620000000p-6f, 0x1.6701960000000p-6f,
    0x1.755ffe0000000p-6f, 0x1.83ba340000000p-6f, 0x1.92189c0000000p-6f, 0x1.a077040000000p-6f,
    0x1.aed13a0000000p-6f, 0x1.bd2fa00000000p-6f, 0x1.cb89d60000000p-6f, 0x1.d9e83e0000000p-6f,
    0x1.e842740000000p-6f, 0x1.f6a0dc0000000p-6f, 0x1.027fa20000000p-5f, 0x1.09acbc0000000p-5f,
    0x1.10dbf00000000p-5f, 0x1.180b240000000p-5f, 0x1.1f3a580000000p-5f, 0x1.26698c0000000p-5f,
    0x1.2d98c00000000p-5f, 0x1.34c7f40000000p-5f, 0x1.3bf7280000000p-5f, 0x1.43265a0000000p-5f,
    0x1.4a558e0000000p-5f, 0x1.5186dc0000000p-5f, 0x1.58b6100000000p-5f, 0x1.5fe75c0000000p-5f,
    0x1.6716900000000p-5f, 0x1.6e47dc0000000p-5f, 0x1.7579280000000p-5f, 0x1.7cac8e0000000p-5f,
    0x1.83dddc0000000p-5f, 0x1.8b11400000000p-5f, 0x1.9244a60000000p-5f, 0x1.99780c0000000p-5f,
    0x1.a0ad8a0000000p-5f, 0x1.a7e3080000000p-5f, 0x1.af18860000000p-5f, 0x1.b6501e0000000p-5f,
    0x1.bd87b60000000p-5f, 0x1.c4c1660000000p-5f, 0x1.cbfb160000000p-5f, 0x1.d336de0000000p-5f,
    0x1.da72a80000000p-5f, 0x1.e1b08a0000000p-5f, 0x1.e8f0840000000p-5f, 0x1.f032980000000p-5f,
    0x1.f774ac0000000p-5f, 0x1.feb8d80000000p-5f, 0x1.02ff8e0000000p-4f, 0x1.06a3be0000000p-4f,
    0x1.0a4a060000000p-4f, 0x1.0df04e0000000p-4f, 0x1.1198ae0000000p-4f, 0x1.1541100000000p-4f,
    0x1.18ec960000000p-4f, 0x1.1c99280000000p-4f, 0x1.2046c80000000p-4f, 0x1.23f6800000000p-4f,
    0x1.27a8500000000p-4f, 0x1.2b5c3a0000000p-4f, 0x1.2f123c0000000p-4f, 0x1.32ca580000000p-4f,
    0x1.3685980000000p-4f, 0x1.3a42f20000000p-4f, 0x1.3e02640000000p-4f, 0x1.41c6080000000p-4f,
    0x1.458bc60000000p-4f, 0x1.4954a80000000p-4f, 0x1.4d21bc0000000p-4f, 0x1.50f1f60000000p-4f,
    0x1.54c5540000000p-4f, 0x1.589df20000000p-4f, 0x1.5c79b40000000p-4f, 0x1.605ab40000000p-4f,
    0x1.643fe60000000p-4f, 0x1.682a560000000p-4f, 0x1.6c1a040000000p-4f, 0x1.700ef20000000p-4f,
    0x1.740a280000000p-4f, 0x1.780a9e0000000p-4f, 0x1.7c126a0000000p-4f, 0x1.8020820000000p-4f,
    0x1.8434e40000000p-4f, 0x1.88509c0000000p-4f, 0x1.8c74b80000000p-4f, 0x1.90a1380000000p-4f,
    0x1.94d50e0000000p-4f, 0x1.9912560000000p-4f, 0x1.9d590c0000000p-4f, 0x1.a1a8260000000p-4f,
    0x1.a602ca0000000p-4f, 0x1.aa67e80000000p-4f, 0x1.aed7840000000p-4f, 0x1.b352a80000000p-4f,
    0x1.b7d9560000000p-4f, 0x1.bc6c980000000p-4f, 0x1.c10d7c0000000p-4f, 0x1.c5bc020000000p-4f,
    0x1.ca782a0000000p-4f, 0x1.cf440a0000000p-4f, 0x1.d41e9a0000000p-4f, 0x1.d909f20000000p-4f,
    0x1.de05040000000p-4f, 0x1.e311e80000000p-4f, 0x1.e830a00000000p-4f, 0x1.ed62380000000p-4f,
    0x1.f2a7be0000000p-4f, 0x1.f8012e0000000p-4f, 0x1.fd70a40000000p-4f, 0x1.017a8a0000000p-3f,
    0x1.04484a0000000p-3f, 0x1.0722180000000p-3f, 0x1.0a07700000000p-3f, 0x1.0cfa6a0000000p-3f,
    0x1.0ff9f80000000p-3f, 0x1.1307b00000000p-3f, 0x1.1623080000000p-3f, 0x1.194d940000000p-3f,
    0x1.1c87540000000p-3f, 0x1.1fd0d00000000p-3f, 0x1.232a8c0000000p-3f, 0x1.2695100000000p-3f,
    0x1.2a11660000000p-3f, 0x1.2da0160000000p-3f, 0x1.3141200000000p-3f, 0x1.34f6160000000p-3f,
    0x1.38be720000000p-3f, 0x1.3c9c4e0000000p-3f, 0x1.408f220000000p-3f, 0x1.4498800000000p-3f,
    0x1.48b86c0000000p-3f, 0x1.4cf0740000000p-3f, 0x1.5141200000000p-3f, 0x1.55aa720000000p-3f,
    0x1.5a2e800000000p-3f, 0x1.5ecd4a0000000p-3f, 0x1.63875a0000000p-3f, 0x1.685ec40000000p-3f,
    0x1.6d538a0000000p-3f, 0x1.7266ba0000000p-3f, 0x1.7799e60000000p-3f, 0x1.7ced0c0000000p-3f,
    0x1.8261c00000000p-3f, 0x1.87f90e0000000p-3f, 0x1.8db4020000000p-3f, 0x1.9393ac0000000p-3f,
    0x1.99988e0000000p-3f, 0x1.9fc4c20000000p-3f, 0x1.a618ce0000000p-3f, 0x1.ac95c00000000p-3f,
    0x1.b33db00000000p-3f, 0x1.ba11240000000p-3f, 0x1.c111280000000p-3f, 0x1.c83fd60000000p-3f,
    0x1.cf9db20000000p-3f, 0x1.d72c520000000p-3f, 0x1.deedcc0000000p-3f, 0x1.e6e2a80000000p-3f,
    0x1.ef0c780000000p-3f, 0x1.f76d540000000p-3f, 0x1.0003260000000p-2f, 0x1.046c340000000p-2f,
    0x1.08f3240000000p-2f, 0x1.0d98c00000000p-2f, 0x1.125d4a0000000p-2f, 0x1.1742140000000p-2f,
    0x1.1c47e40000000p-2f, 0x1.216fca0000000p-2f, 0x1.26ba4a0000000p-2f, 0x1.2c28700000000p-2f,
    0x1.31bb4a0000000p-2f, 0x1.3773a00000000p-2f, 0x1.3d52c20000000p-2f, 0x1.4359360000000p-2f,
    0x1.4988900000000p-2f, 0x1.4fe1540000000p-2f, 0x1.5664d40000000p-2f, 0x1.5d141a0000000p-2f,
    0x1.63f0340000000p-2f, 0x1.6afa720000000p-2f, 0x1.7233e00000000p-2f, 0x1.799dcc0000000p-2f,
    0x1.8139000000000p-2f, 0x1.8907100000000p-2f, 0x1.9109080000000p-2f, 0x1.9940780000000p-2f,
    0x1.a1ae2e0000000p-2f, 0x1.aa53fc0000000p-2f, 0x1.b332f00000000p-2f, 0x1.bc4c9c0000000p-2f,
    0x1.c5a2500000000p-2f, 0x1.cf351a0000000p-2f, 0x1.d907100000000p-2f, 0x1.e319400000000p-2f,
    0x1.ed6d3c0000000p-2f, 0x1.f804960000000p-2f, 0x1.0170720000000p-1f, 0x1.0701da0000000p-1f,
    0x1.0cb7700000000p-1f, 0x1.1291b80000000p-1f, 0x1.1891e20000000p-1f, 0x1.1eb8960000000p-1f,
    0x1.2506bc0000000p-1f, 0x1.2b7d200000000p-1f, 0x1.321cf00000000p-1f, 0x1.38e6d20000000p-1f,
    0x1.3fdbb20000000p-1f, 0x1.46fcbe0000000p-1f, 0x1.4e4abe0000000p-1f, 0x1.55c6a00000000p-1f,
    0x1.5d718e0000000p-1f, 0x1.654c980000000p-1f, 0x1.6d58860000000p-1f, 0x1.7596a60000000p-1f,
    0x1.7e07e60000000p-1f, 0x1.86ad500000000p-1f, 0x1.8f88120000000p-1f, 0x1.98997c0000000p-1f,
    0x1.a1e2580000000p-1f, 0x1.ab64180000000p-1f, 0x1.b51fc40000000p-1f, 0x1.bf16900000000p-1f,
    0x1.c949c60000000p-1f, 0x1.d3ba980000000p-1f, 0x1.de6a560000000p-1f, 0x1.e95a4a0000000p-1f,
    0x1.f48bca0000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.3986340000000p-11f,
    0x1.3943180000000p-10f, 0x1.d606320000000p-10f, 0x1.3943180000000p-9f, 0x1.87a4a40000000p-9f,
    0x1.d606320000000p-9f, 0x1.1223180000000p-8f, 0x1.3953de0000000p-8f, 0x1.6073de0000000p-8f,
    0x1.87a4a40000000p-8f, 0x1.aed56c0000000p-8f, 0x1.d5f56a0000000p-8f, 0x1.fd26300000000p-8f,
    0x1.122b7c0000000p-7f, 0x1.25bb7c0000000p-7f, 0x1.3953de0000000p-7f, 0x1.4ce3de0000000p-7f,
    0x1.607c420000000p-7f, 0x1.7414a40000000p-7f, 0x1.87a4a40000000p-7f, 0x1.9b3d080000000p-7f,
    0x1.aecd080000000p-7f, 0x1.c2656a0000000p-7f, 0x1.d5fdce0000000p-7f, 0x1.e98dce0000000p-7f,
    0x1.fd26300000000p-7f, 0x1.085f4a0000000p-6f, 0x1.12274a0000000p-6f, 0x1.1bf37c0000000p-6f,
    0x1.25bfae0000000p-6f, 0x1.2f87ae0000000p-6f, 0x1.3953de0000000p-6f, 0x1.4320100000000p-6f,
    0x1.4ce8100000000p-6f, 0x1.56b4420000000p-6f, 0x1.6080740000000p-6f, 0x1.6a4ca40000000p-6f,
    0x1.7418d60000000p-6f, 0x1.7de5080000000p-6f, 0x1.87b13a0000000p-6f, 0x1.917d6c0000000p-6f,
    0x1.9b499e0000000p-6f, 0x1.a515ce0000000p-6f, 0x1.aee2000000000p-6f, 0x1.b8ae320000000p-6f,
    0x1.c27e960000000p-6f, 0x1.cc4ef80000000p-6f, 0x1.d61b2a0000000p-6f, 0x1.dfeb8e0000000p-6f,
    0x1.e9bbf00000000p-6f, 0x1.f38c540000000p-6f, 0x1.fd60ea0000000p-6f, 0x1.0398a60000000p-5f,
    0x1.0882f00000000p-5f, 0x1.0d6d3c0000000p-5f, 0x1.12599e0000000p-5f, 0x1.1743ea0000000p-5f,
    0x1.1c304c0000000p-5f, 0x1.211eca0000000p-5f, 0x1.260b2c0000000p-5f, 0x1.2afbc20000000p-5f,
    0x1.2fea3e0000000p-5f, 0x1.34dcec0000000p-5f, 0x1.39cf9a0000000p-5f, 0x1.3ec2480000000p-5f,
    0x1.43b70e0000000p-5f, 0x1.48adee0000000p-5f, 0x1.4da4ce0000000p-5f, 0x1.529fe00000000p-5f,
    0x1.579af20000000p-5f, 0x1.5c981c0000000p-5f, 0x1.6199780000000p-5f, 0x1.669ad40000000p-5f,
    0x1.6ba0620000000p-5f, 0x1.70a5f00000000p-5f, 0x1.75b1c80000000p-5f, 0x1.7abda00000000p-5f,
    0x1.7fcdac0000000p-5f, 0x1.84e1e80000000p-5f, 0x1.89fa540000000p-5f, 0x1.8f14dc0000000p-5f,
    0x1.9435ac0000000p-5f, 0x1.9958960000000p-5f, 0x1.9e81cc0000000p-5f, 0x1.a3af320000000p-5f,
    0x1.a8e2e20000000p-5f, 0x1.ae1ac60000000p-5f, 0x1.b358f20000000p-5f, 0x1.b89d6a0000000p-5f,
    0x1.bdea460000000p-5f, 0x1.c33b540000000p-5f, 0x1.c896de0000000p-5f, 0x1.cdf8b20000000p-5f,
    0x1.d362ea0000000p-5f, 0x1.d8d5840000000p-5f, 0x1.de50820000000p-5f, 0x1.e3d5fe0000000p-5f,
    0x1.e965f60000000p-5f, 0x1.ef02820000000p-5f, 0x1.f4a7720000000p-5f, 0x1.fa5b100000000p-5f,
    0x1.000c960000000p-4f, 0x1.02f1ee0000000p-4f, 0x1.05dfa80000000p-4f, 0x1.08d3ae0000000p-4f,
    0x1.0bcf0c0000000p-4f, 0x1.0ed2cc0000000p-4f, 0x1.11def00000000p-4f, 0x1.14f3780000000p-4f,
    0x1.18116e0000000p-4f, 0x1.1b38d60000000p-4f, 0x1.1e6aba0000000p-4f, 0x1.21a71a0000000p-4f,
    0x1.24edf60000000p-4f, 0x1.28405c0000000p-4f, 0x1.2b9f560000000p-4f, 0x1.2f0ae60000000p-4f,
    0x1.32830a0000000p-4f, 0x1.3608d00000000p-4f, 0x1.399d460000000p-4f, 0x1.3d40680000000p-4f,
    0x1.40f2380000000p-4f, 0x1.44b4d00000000p-4f, 0x1.4888300000000p-4f, 0x1.4c6d620000000p-4f,
    0x1.5064660000000p-4f, 0x1.546e4c0000000p-4f, 0x1.588c1e0000000p-4f, 0x1.5cbddc0000000p-4f,
    0x1.61059e0000000p-4f, 0x1.6563660000000p-4f, 0x1.69d8400000000p-4f, 0x1.6e642c0000000p-4f,
    0x1.730a4e0000000p-4f, 0x1.77c99a0000000p-4f, 0x1.7ca31e0000000p-4f, 0x1.8198f20000000p-4f,
    0x1.86ab140000000p-4f, 0x1.8bdba00000000p-4f, 0x1.912a940000000p-4f, 0x1.969a0a0000000p-4f,
    0x1.9c2b0e0000000p-4f, 0x1.a1dda00000000p-4f, 0x1.a7b3d80000000p-4f, 0x1.adafd20000000p-4f,
    0x1.b3d1880000000p-4f, 0x1.ba1b1a0000000p-4f, 0x1.c08d8e0000000p-4f, 0x1.c729f60000000p-4f,
    0x1.cdf2660000000p-4f, 0x1.d4e8fc0000000p-4f, 0x1.dc0ca60000000p-4f, 0x1.e362a60000000p-4f,
    0x1.eae8e20000000p-4f, 0x1.f2a38c0000000p-4f, 0x1.fa93b00000000p-4f, 0x1.015db40000000p-3f,
    0x1.058d580000000p-3f, 0x1.09dae00000000p-3f, 0x1.0e46d00000000p-3f, 0x1.12d1ae0000000p-3f,
    0x1.177d100000000p-3f, 0x1.1c49780000000p-3f, 0x1.21387a0000000p-3f, 0x1.264a9c0000000p-3f,
    0x1.2b80ec0000000p-3f, 0x1.30dd820000000p-3f, 0x1.36605e0000000p-3f, 0x1.3c0b140000000p-3f,
    0x1.41df340000000p-3f, 0x1.47ddca0000000p-3f, 0x1.4e07e60000000p-3f, 0x1.545e920000000p-3f,
    0x1.5ae3e60000000p-3f, 0x1.61986c0000000p-3f, 0x1.687db20000000p-3f, 0x1.6f95d40000000p-3f,
    0x1.76e1de0000000p-3f, 0x1.7e62dc0000000p-3f, 0x1.861a600000000p-3f, 0x1.8e0b0a0000000p-3f,
    0x1.9634da0000000p-3f, 0x1.9e9a700000000p-3f, 0x1.a73d5c0000000p-3f, 0x1.b01f320000000p-3f,
    0x1.b9420c0000000p-3f, 0x1.c2a66e0000000p-3f, 0x1.cc4f7e0000000p-3f, 0x1.d63ed00000000p-3f,
    0x1.e075f60000000p-3f, 0x1.eaf6840000000p-3f, 0x1.f5c3160000000p-3f, 0x1.006ee40000000p-2f,
    0x1.0624140000000p-2f, 0x1.0c022a0000000p-2f, 0x1.120a300000000p-2f, 0x1.183d7a0000000p-2f,
    0x1.1e9d0e0000000p-2f, 0x1.2529fe0000000p-2f, 0x1.2be5960000000p-2f, 0x1.32d0a20000000p-2f,
    0x1.39ecb40000000p-2f, 0x1.413ad60000000p-2f, 0x1.48bc9c0000000p-2f, 0x1.5072d20000000p-2f,
    0x1.585f4a0000000p-2f, 0x1.6082d00000000p-2f, 0x1.68df380000000p-2f, 0x1.71758e0000000p-2f,
    0x1.7a47660000000p-2f, 0x1.8356100000000p-2f, 0x1.8ca31e0000000p-2f, 0x1.9630220000000p-2f,
    0x1.9ffe6e0000000p-2f, 0x1.aa0f900000000p-2f, 0x1.b465620000000p-2f, 0x1.bf01320000000p-2f,
    0x1.c9e4920000000p-2f, 0x1.d5119c0000000p-2f, 0x1.e089e40000000p-2f, 0x1.ec4eb60000000p-2f,
    0x1.f862700000000p-2f, 0x1.0263300000000p-1f, 0x1.08be300000000p-1f, 0x1.0f43640000000p-1f,
    0x1.15f3940000000p-1f, 0x1.1ccfae0000000p-1f, 0x1.23d89c0000000p-1f, 0x1.2b0fae0000000p-1f,
    0x1.32758a0000000p-1f, 0x1.3a0b800000000p-1f, 0x1.41d25a0000000p-1f, 0x1.49cb680000000p-1f,
    0x1.51f7b60000000p-1f, 0x1.5a582e0000000p-1f, 0x1.62ee420000000p-1f, 0x1.6bbadc0000000p-1f,
    0x1.74bf2c0000000p-1f, 0x1.7dfc5c0000000p-1f, 0x1.8773c00000000p-1f, 0x1.9126840000000p-1f,
    0x1.9b15d80000000p-1f, 0x1.a543280000000p-1f, 0x1.afaf860000000p-1f, 0x1.ba5c600000000p-1f,
    0x1.c54b280000000p-1f, 0x1.d07d0a0000000p-1f, 0x1.dbf35a0000000p-1f, 0x1.e7afc80000000p-1f,
    0x1.f3b3840000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.3986340000000p-11f,
    0x1.3943180000000p-10f, 0x1.d606320000000p-10f, 0x1.3943180000000p-9f, 0x1.87a4a40000000p-9f,
    0x1.d606320000000p-9f, 0x1.1223180000000p-8f, 0x1.3953de0000000p-8f, 0x1.6073de0000000p-8f,
    0x1.87a4a40000000p-8f, 0x1.aed56c0000000p-8f, 0x1.d5f56a0000000p-8f, 0x1.fd26300000000p-8f,
    0x1.122b7c0000000p-7f, 0x1.25bb7c0000000p-7f, 0x1.3953de0000000p-7f, 0x1.4ce3de0000000p-7f,
    0x1.607c420000000p-7f, 0x1.7414a40000000p-7f, 0x1.87a4a40000000p-7f, 0x1.9b3d080000000p-7f,
    0x1.aecd080000000p-7f, 0x1.c2656a0000000p-7f, 0x1.d5fdce0000000p-7f, 0x1.e98dce0000000p-7f,
    0x1.fd26300000000p-7f, 0x1.085f4a0000000p-6f, 0x1.12274a0000000p-6f, 0x1.1bf37c0000000p-6f,
    0x1.25bfae0000000p-6f, 0x1.2f87ae0000000p-6f, 0x1.3953de0000000p-6f, 0x1.4320100000000p-6f,
    0x1.4ce8100000000p-6f, 0x1.56b4420000000p-6f, 0x1.6080740000000p-6f, 0x1.6a4ca40000000p-6f,
    0x1.7418d60000000p-6f, 0x1.7de5080000000p-6f, 0x1.87b13a0000000p-6f, 0x1.917d6c0000000p-6f,
    0x1.9b499e0000000p-6f, 0x1.a515ce0000000p-6f, 0x1.aee2000000000p-6f, 0x1.b8ae320000000p-6f,
    0x1.c27e960000000p-6f, 0x1.cc4ef80000000p-6f, 0x1.d61b2a0000000p-6f, 0x1.dfeb8e0000000p-6f,
    0x1.e9bbf00000000p-6f, 0x1.f38c540000000p-6f, 0x1.fd60ea0000000p-6f, 0x1.0398a60000000p-5f,
    0x1.0882f00000000p-5f, 0x1.0d6d3c0000000p-5f, 0x1.12599e0000000p-5f, 0x1.1743ea0000000p-5f,
    0x1.1c304c0000000p-5f, 0x1.211eca0000000p-5f, 0x1.260b2c0000000p-5f, 0x1.2afbc20000000p-5f,
    0x1.2fea3e0000000p-5f, 0x1.34dcec0000000p-5f, 0x1.39cf9a0000000p-5f, 0x1.3ec2480000000p-5f,
    0x1.43b70e0000000p-5f, 0x1.48adee0000000p-5f, 0x1.4da4ce0000000p-5f, 0x1.529fe00000000p-5f,
    0x1.579af20000000p-5f, 0x1.5c981c0000000p-5f, 0x1.6199780000000p-5f, 0x1.669ad40000000p-5f,
    0x1.6ba0620000000p-5f, 0x1.70a5f00000000p-5f, 0x1.75b1c80000000p-5f, 0x1.7abda00000000p-5f,
    0x1.7fcdac0000000p-5f, 0x1.84e1e80000000p-5f, 0x1.89fa540000000p-5f, 0x1.8f14dc0000000p-5f,
    0x1.9435ac0000000p-5f, 0x1.9958960000000p-5f, 0x1.9e81cc0000000p-5f, 0x1.a3af320000000p-5f,
    0x1.a8e2e20000000p-5f, 0x1.ae1ac60000000p-5f, 0x1.b358f20000000p-5f, 0x1.b89d6a0000000p-5f,
    0x1.bdea460000000p-5f, 0x1.c33b540000000p-5f, 0x1.c896de0000000p-5f, 0x1.cdf8b20000000p-5f,
    0x1.d362ea0000000p-5f, 0x1.d8d5840000000p-5f, 0x1.de50820000000p-5f, 0x1.e3d5fe0000000p-5f,
    0x1.e965f60000000p-5f, 0x1.ef02820000000p-5f, 0x1.f4a7720000000p-5f, 0x1.fa5b100000000p-5f,
    0x1.000c960000000p-4f, 0x1.02f1ee0000000p-4f, 0x1.05dfa80000000p-4f, 0x1.08d3ae0000000p-4f,
    0x1.0bcf0c0000000p-4f, 0x1.0ed2cc0000000p-4f, 0x1.11def00000000p-4f, 0x1.14f3780000000p-4f,
    0x1.18116e0000000p-4f, 0x1.1b38d60000000p-4f, 0x1.1e6aba0000000p-4f, 0x1.21a71a0000000p-4f,
    0x1.24edf60000000p-4f, 0x1.28405c0000000p-4f, 0x1.2b9f560000000p-4f, 0x1.2f0ae60000000p-4f,
    0x1.32830a0000000p-4f, 0x1.3608d00000000p-4f, 0x1.399d460000000p-4f, 0x1.3d40680000000p-4f,
    0x1.40f2380000000p-4f, 0x1.44b4d00000000p-4f, 0x1.4888300000000p-4f, 0x1.4c6d620000000p-4f,
    0x1.5064660000000p-4f, 0x1.546e4c0000000p-4f, 0x1.588c1e0000000p-4f, 0x1.5cbddc0000000p-4f,
    0x1.61059e0000000p-4f, 0x1.6563660000000p-4f, 0x1.69d8400000000p-4f, 0x1.6e642c0000000p-4f,
    0x1.730a4e0000000p-4f, 0x1.77c99a0000000p-4f, 0x1.7ca31e0000000p-4f, 0x1.8198f20000000p-4f,
    0x1.86ab140000000p-4f, 0x1.8bdba00000000p-4f, 0x1.912a940000000p-4f, 0x1.969a0a0000000p-4f,
    0x1.9c2b0e0000000p-4f, 0x1.a1dda00000000p-4f, 0x1.a7b3d80000000p-4f, 0x1.adafd20000000p-4f,
    0x1.b3d1880000000p-4f, 0x1.ba1b1a0000000p-4f, 0x1.c08d8e0000000p-4f, 0x1.c729f60000000p-4f,
    0x1.cdf2660000000p-4f, 0x1.d4e8fc0000000p-4f, 0x1.dc0ca60000000p-4f, 0x1.e362a60000000p-4f,
    0x1.eae8e20000000p-4f, 0x1.f2a38c0000000p-4f, 0x1.fa93b00000000p-4f, 0x1.015db40000000p-3f,
    0x1.058d580000000p-3f, 0x1.09dae00000000p-3f, 0x1.0e46d00000000p-3f, 0x1.12d1ae0000000p-3f,
    0x1.177d100000000p-3f, 0x1.1c49780000000p-3f, 0x1.21387a0000000p-3f, 0x1.264a9c0000000p-3f,
    0x1.2b80ec0000000p-3f, 0x1.30dd820000000p-3f, 0x1.36605e0000000p-3f, 0x1.3c0b140000000p-3f,
    0x1.41df340000000p-3f, 0x1.47ddca0000000p-3f, 0x1.4e07e60000000p-3f, 0x1.545e920000000p-3f,
    0x1.5ae3e60000000p-3f, 0x1.61986c0000000p-3f, 0x1.687db20000000p-3f, 0x1.6f95d40000000p-3f,
    0x1.76e1de0000000p-3f, 0x1.7e62dc0000000p-3f, 0x1.861a600000000p-3f, 0x1.8e0b0a0000000p-3f,
    0x1.9634da0000000p-3f, 0x1.9e9a700000000p-3f, 0x1.a73d5c0000000p-3f, 0x1.b01f320000000p-3f,
    0x1.b9420c0000000p-3f, 0x1.c2a66e0000000p-3f, 0x1.cc4f7e0000000p-3f, 0x1.d63ed00000000p-3f,
    0x1.e075f60000000p-3f, 0x1.eaf6840000000p-3f, 0x1.f5c3160000000p-3f, 0x1.006ee40000000p-2f,
    0x1.0624140000000p-2f, 0x1.0c022a0000000p-2f, 0x1.120a300000000p-2f, 0x1.183d7a0000000p-2f,
    0x1.1e9d0e0000000p-2f, 0x1.2529fe0000000p-2f, 0x1.2be5960000000p-2f, 0x1.32d0a20000000p-2f,
    0x1.39ecb40000000p-2f, 0x1.413ad60000000p-2f, 0x1.48bc9c0000000p-2f, 0x1.5072d20000000p-2f,
    0x1.585f4a0000000p-2f, 0x1.6082d00000000p-2f, 0x1.68df380000000p-2f, 0x1.71758e0000000p-2f,
    0x1.7a47660000000p-2f, 0x1.8356100000000p-2f, 0x1.8ca31e0000000p-2f, 0x1.9630220000000p-2f,
    0x1.9ffe6e0000000p-2f, 0x1.aa0f900000000p-2f, 0x1.b465620000000p-2f, 0x1.bf01320000000p-2f,
    0x1.c9e4920000000p-2f, 0x1.d5119c0000000p-2f, 0x1.e089e40000000p-2f, 0x1.ec4eb60000000p-2f,
    0x1.f862700000000p-2f, 0x1.0263300000000p-1f, 0x1.08be300000000p-1f, 0x1.0f43640000000p-1f,
    0x1.15f3940000000p-1f, 0x1.1ccfae0000000p-1f, 0x1.23d89c0000000p-1f, 0x1.2b0fae0000000p-1f,
    0x1.32758a0000000p-1f, 0x1.3a0b800000000p-1f, 0x1.41d25a0000000p-1f, 0x1.49cb680000000p-1f,
    0x1.51f7b60000000p-1f, 0x1.5a582e0000000p-1f, 0x1.62ee420000000p-1f, 0x1.6bbadc0000000p-1f,
    0x1.74bf2c0000000p-1f, 0x1.7dfc5c0000000p-1f, 0x1.8773c00000000p-1f, 0x1.9126840000000p-1f,
    0x1.9b15d80000000p-1f, 0x1.a543280000000p-1f, 0x1.afaf860000000p-1f, 0x1.ba5c600000000p-1f,
    0x1.c54b280000000p-1f, 0x1.d07d0a0000000p-1f, 0x1.dbf35a0000000p-1f, 0x1.e7afc80000000p-1f,
    0x1.f3b3840000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
};
static const float fir_coefficients[] = {
    -0x1.205bc00000000p-10f, -0x1.6f00680000000p-11f, 0x1.a36e2e0000000p-14f, 0x1.89374c0000000p-10f,
    0x1.a36e2e0000000p-9f, 0x1.3a92a40000000p-8f, 0x1.5b573e0000000p-8f, 0x1.bda5120000000p-9f,
    -0x1.a36e2e0000000p-10f, -0x1.2d77320000000p-7f, -0x1.1eb8520000000p-6f, -0x1.7dbf480000000p-6f,
    -0x1.73eab40000000p-6f, -0x1.930be00000000p-7f, 0x1.3dd9800000000p-7f, 0x1.58e21a0000000p-5f,
    0x1.4a8c160000000p-4f, 0x1.e8a71e0000000p-4f, 0x1.3404ea0000000p-3f, 0x1.57a7860000000p-3f,
    0x1.57a7860000000p-3f, 0x1.3404ea0000000p-3f, 0x1.e8a71e0000000p-4f, 0x1.4a8c160000000p-4f,
    0x1.58e21a0000000p-5f, 0x1.3dd9800000000p-7f, -0x1.930be00000000p-7f, -0x1.73eab40000000p-6f,
    -0x1.7dbf480000000p-6f, -0x1.1eb8520000000p-6f, -0x1.2d77320000000p-7f, -0x1.a36e2e0000000p-10f,
    0x1.bda5120000000p-9f, 0x1.5b573e0000000p-8f, 0x1.3a92a40000000p-8f, 0x1.a36e2e0000000p-9f,
    0x1.89374c0000000p-10f, 0x1.a36e2e0000000p-14f, -0x1.6f00680000000p-11f, -0x1.205bc00000000p-10f,
};
static const float output_filter_coefficients[] = {
    0x1.0000000000000p+0f, -0x1.0000000000000p+1f, 0x1.0000000000000p+0f, -0x1.fef7e60000000p+0f,
    0x1.fdf0de0000000p-1f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x23a84: push {r4, lr} */
    r3 = *(uint16_t *)(r0 + (0)); /* 0x23a86: ldrh r3, [r0] */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x23a88: ldr r4, [pc, #0x12c] */
    s0 = 0x0.0p+0f; /* 0x23a8a: vldr s0, [pc, #304] */
    r12 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23a8e: ldr.w r12, [pc, #0x134] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23a92: movs r1, #0x0 */
    r2 = (uintptr_t)((uint8_t *)state + 84); /* 0x23a94: ldr r2, [pc, #0x128] */
    r3 = r12 + (((uint32_t)r3 << 2)); /* 0x23a96: add.w r3, r12, r3, lsl #2 */
    r12 = r12 + (0x800); /* 0x23a9a: add.w r12, r12, #0x800 */
    s1 = *(float *)(r3 + (0)); /* 0x23a9e: vldr s1, [r3] */
    *(float *)(r4 + (32)) = s1; /* 0x23aa2: vstr s1, [r4, #32] */
    r3 = *(uint16_t *)(r0 + (0x2)); /* 0x23aa6: ldrh r3, [r0, #0x2] */
    r3 = r12 + (((uint32_t)r3 << 2)); /* 0x23aa8: add.w r3, r12, r3, lsl #2 */
    s1 = *(float *)(r3 + (0)); /* 0x23aac: vldr s1, [r3] */
    r3 = r12 - (0x400); /* 0x23ab0: sub.w r3, r12, #0x400 */
    *(float *)(r4 + (40)) = s1; /* 0x23ab4: vstr s1, [r4, #40] */
    r0 = *(uint16_t *)(r0 + (0x4)); /* 0x23ab8: ldrh r0, [r0, #0x4] */
    r0 = r3 + (((uint32_t)r0 << 2)); /* 0x23aba: add.w r0, r3, r0, lsl #2 */
    s1 = *(float *)(r0 + (0)); /* 0x23abe: vldr s1, [r0] */
    r0 = r2 + (0x98); /* 0x23ac2: add.w r0, r2, #0x98 */
    *(float *)(r4 + (48)) = s1; /* 0x23ac6: vstr s1, [r4, #48] */
    *(float *)(r4 + (4)) = s0; /* 0x23aca: vstr s0, [r4, #4] */
    *(float *)(r4 + (8)) = s0; /* 0x23ace: vstr s0, [r4, #8] */
    *(float *)(r4 + (12)) = s0; /* 0x23ad2: vstr s0, [r4, #12] */
    *(float *)(r4 + (16)) = s0; /* 0x23ad6: vstr s0, [r4, #16] */
    *(float *)(r4 + (20)) = s0; /* 0x23ada: vstr s0, [r4, #20] */
    *(float *)(r4 + (24)) = s0; /* 0x23ade: vstr s0, [r4, #24] */
    *(float *)(r4 + (0)) = s0; /* 0x23ae2: vstr s0, [r4] */
    *(AliasWord *)(r2 + (0x20)) = r1; /* 0x23ae6: str r1, [r2, #0x20] */
    *(AliasWord *)(r2 + (0x24)) = r1; /* 0x23ae8: str r1, [r2, #0x24] */
    *(AliasWord *)(r2 + (0x28)) = r1; /* 0x23aea: str r1, [r2, #0x28] */
    *(AliasWord *)(r2 + (0x2c)) = r1; /* 0x23aec: str r1, [r2, #0x2c] */
    *(AliasWord *)(r2 + (0x30)) = r1; /* 0x23aee: str r1, [r2, #0x30] */
    *(AliasWord *)(r2 + (0x34)) = r1; /* 0x23af0: str r1, [r2, #0x34] */
    *(AliasWord *)(r2 + (0x38)) = r1; /* 0x23af2: str r1, [r2, #0x38] */
    *(AliasWord *)(r2 + (0x3c)) = r1; /* 0x23af4: str r1, [r2, #0x3c] */
    *(AliasWord *)(r2 + (0x60)) = r1; /* 0x23af6: str r1, [r2, #0x60] */
    *(AliasWord *)(r2 + (0x64)) = r1; /* 0x23af8: str r1, [r2, #0x64] */
    *(AliasWord *)(r2 + (0x68)) = r1; /* 0x23afa: str r1, [r2, #0x68] */
    *(AliasWord *)(r2 + (0x6c)) = r1; /* 0x23afc: str r1, [r2, #0x6c] */
    *(AliasWord *)(r2 + (0x70)) = r1; /* 0x23afe: str r1, [r2, #0x70] */
    *(AliasWord *)(r2 + (0x74)) = r1; /* 0x23b00: str r1, [r2, #0x74] */
    *(AliasWord *)(r2 + (0x78)) = r1; /* 0x23b02: str r1, [r2, #0x78] */
    *(AliasWord *)(r2 + (0x7c)) = r1; /* 0x23b04: str r1, [r2, #0x7c] */
    *(AliasWord *)(r2 + (0x80)) = r1; /* 0x23b06: str.w r1, [r2, #0x80] */
    *(AliasWord *)(r2 + (0x84)) = r1; /* 0x23b0a: str.w r1, [r2, #0x84] */
    *(AliasWord *)(r2 + (0x88)) = r1; /* 0x23b0e: str.w r1, [r2, #0x88] */
    *(AliasWord *)(r2 + (0x8c)) = r1; /* 0x23b12: str.w r1, [r2, #0x8c] */
    *(AliasWord *)(r2 + (0x90)) = r1; /* 0x23b16: str.w r1, [r2, #0x90] */
    *(AliasWord *)(r2 + (0x94)) = r1; /* 0x23b1a: str.w r1, [r2, #0x94] */
    *(AliasWord *)(r4 + (0x44)) = r1; /* 0x23b1e: str r1, [r4, #0x44] */
    *(AliasWord *)(r4 + (0x48)) = r1; /* 0x23b20: str r1, [r4, #0x48] */
    *(AliasWord *)(r4 + (0x4c)) = r1; /* 0x23b22: str r1, [r4, #0x4c] */
    *(AliasWord *)(r4 + (0x50)) = r1; /* 0x23b24: str r1, [r4, #0x50] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23b26: movs r1, #0xa0 */
    memset((void*)r0, 0, r1); /* 0x23b28: bl 0x2392c */
    r0 = (uintptr_t)((uint8_t *)state + 396); /* 0x23b2c: ldr r0, [pc, #0x98] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23b2e: movs r1, #0xa0 */
    memset((void*)r0, 0, r1); /* 0x23b30: bl 0x2392c */
    r0 = (uintptr_t)((uint8_t *)state + 556); /* 0x23b34: ldr r0, [pc, #0x94] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x23b36: movs r1, #0xa0 */
    memset((void*)r0, 0, r1); /* 0x23b38: bl 0x2392c */
    update_drive_filter(state[8]); /* 0x23b3c: bl 0x24568 */
    r0 = (uintptr_t)((uint8_t *)state + 84); /* 0x23b40: ldr r0, [pc, #0x7c] */
    s0 = 0x1.8006d80000000p+0f; /* 0x23b42: vldr s0, [pc, #140] */
    s1 = -0x1.76d4f20000000p+0f; /* 0x23b46: vldr s1, [pc, #140] */
    *(float *)(r0 + (0)) = s0; /* 0x23b4a: vstr s0, [r0] */
    s2 = -0x1.7f72620000000p+0f; /* 0x23b4e: vldr s2, [pc, #136] */
    *(float *)(r0 + (4)) = s1; /* 0x23b52: vstr s1, [r0, #4] */
    s3 = 0x1.7640960000000p+0f; /* 0x23b56: vldr s3, [pc, #132] */
    *(float *)(r0 + (8)) = s2; /* 0x23b5a: vstr s2, [r0, #8] */
    *(float *)(r0 + (12)) = s3; /* 0x23b5e: vstr s3, [r0, #12] */
    s4 = 0x1.111ff00000000p+1f; /* 0x23b62: vldr s4, [pc, #124] */
    r1 = r0 + (0x10); /* 0x23b66: add.w r1, r0, #0x10 */
    s5 = -0x1.d8cdcc0000000p+1f; /* 0x23b6a: vldr s5, [pc, #120] */
    s6 = 0x1.7518f40000000p+0f; /* 0x23b6e: vldr s6, [pc, #120] */
    *(float *)(r1 + (0)) = s4; /* 0x23b72: vstr s4, [r1] */
    s7 = 0x1.b3eb500000000p-4f; /* 0x23b76: vldr s7, [pc, #116] */
    *(float *)(r1 + (4)) = s5; /* 0x23b7a: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s6; /* 0x23b7e: vstr s6, [r1, #8] */
    *(float *)(r1 + (12)) = s7; /* 0x23b82: vstr s7, [r1, #12] */
    s3 = 0x1.9c86aa0000000p-5f; /* 0x23b86: vldr s3, [pc, #108] */
    s0 = *(float *)(r4 + (40)); /* 0x23b8a: vldr s0, [r4, #40] */
    s2 = 0x1.2cc3980000000p-6f; /* 0x23b8e: vldr s2, [pc, #104] */
    s1 = 0x1.19743a0000000p-5f; /* 0x23b92: vldr s1, [pc, #92] */
    r0 = r4 + (0x34); /* 0x23b96: add.w r0, r4, #0x34 */
    s3 = (s0 + s3); /* 0x23b9a: vadd.f32 s3, s0, s3 */
    s0 = (s2 - s0); /* 0x23b9e: vsub.f32 s0, s2, s0 */
    *(float *)(r0 + (0)) = s1; /* 0x23ba2: vstr s1, [r0] */
    r1 = r0 + (0x8); /* 0x23ba6: add.w r1, r0, #0x8 */
    *(float *)(r0 + (4)) = s1; /* 0x23baa: vstr s1, [r0, #4] */
    *(float *)(r1 + (0)) = s3; /* 0x23bae: vstr s3, [r1] */
    *(float *)(r1 + (4)) = s0; /* 0x23bb2: vstr s0, [r1, #4] */
    return; /* 0x23bb6: pop {r4, pc} */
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
    float scratch[39];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23c00: push.w {r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r10 = r0; /* 0x23c04: mov r10, r0 */
    r9 = r1; /* 0x23c06: mov r9, r1 */
    ; /* 0x23c08: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r0 = *(uint16_t *)(r2 + (0)); /* 0x23c0e: ldrh r0, [r2] */
    r5 = (uintptr_t)((uint8_t *)state + 0); /* 0x23c10: ldr r5, [pc, #0x3f4] */
    r1 = (uintptr_t)((const uint8_t *)knob_curve + 0); /* 0x23c12: ldr r1, [pc, #0x3f8] */
    r7 = 0x0; z = (r7 == 0); n = ((int32_t)r7 < 0); /* 0x23c14: movs r7, #0x0 */
    r11 = (uintptr_t)on;
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x23c1a: add.w r0, r1, r0, lsl #2 */
    r1 = r1 + (0x800); /* 0x23c1e: add.w r1, r1, #0x800 */
    s22 = *(float *)(r0 + (0)); /* 0x23c22: vldr s22, [r0] */
    *(float *)(r5 + (28)) = s22; /* 0x23c26: vstr s22, [r5, #28] */
    r0 = *(uint16_t *)(r2 + (0x2)); /* 0x23c2a: ldrh r0, [r2, #0x2] */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x23c2c: add.w r0, r1, r0, lsl #2 */
    r1 = r1 - (0x400); /* 0x23c30: sub.w r1, r1, #0x400 */
    s20 = *(float *)(r0 + (0)); /* 0x23c34: vldr s20, [r0] */
    *(float *)(r5 + (36)) = s20; /* 0x23c38: vstr s20, [r5, #36] */
    r0 = *(uint16_t *)(r2 + (0x4)); /* 0x23c3c: ldrh r0, [r2, #0x4] */
    r0 = r1 + (((uint32_t)r0 << 2)); /* 0x23c3e: add.w r0, r1, r0, lsl #2 */
    s0 = *(float *)(r0 + (0)); /* 0x23c42: vldr s0, [r0] */
    *(float *)(r5 + (44)) = s0; /* 0x23c46: vstr s0, [r5, #44] */
    s1 = *(float *)(r5 + (48)); /* 0x23c4a: vldr s1, [r5, #48] */
    s2 = 0x1.47ae140000000p-8f; /* 0x23c4e: vldr s2, [pc, #960] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x23c52: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23c56: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23c84; } /* 0x23c5a: beq 0x23c84 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x23c5c: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23c60: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23c76; } /* 0x23c64: ble 0x23c76 */
    s18 = (s1 + s2); /* 0x23c66: vadd.f32 s18, s1, s2 */
    fn = (s18 < s0); fz = (s18 == s0); fv = (s18 != s18 || s0 != s0); fc = !fn; /* 0x23c6a: vcmpe.f32 s18, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23c6e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23c88; } /* 0x23c72: ble 0x23c88 */
    goto L23c84; /* 0x23c74: b 0x23c84 */
L23c76: s18 = (s1 - s2); /* 0x23c76: vsub.f32 s18, s1, s2 */
    fn = (s18 < s0); fz = (s18 == s0); fv = (s18 != s18 || s0 != s0); fc = !fn; /* 0x23c7a: vcmpe.f32 s18, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23c7e: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23c88; } /* 0x23c82: bhs 0x23c88 */
L23c84: s18 = s0; /* 0x23c84: vmov.f32 s18, s0 */
L23c88: flags_sub(r9, 0x0, &n, &z, &c, &v); /* 0x23c88: cmp.w r9, #0x0 */
    *(float *)(r5 + (48)) = s18; /* 0x23c8c: vstr s18, [r5, #48] */
    ; /* 0x23c90: ittt le */
    ; /* 0x23c94: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x23c98: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    s0 = 0x1.fff2e40000000p-1f; /* 0x23c9c: vldr s0, [pc, #884] */
    s1 = -3.000000e+00f; /* 0x23ca0: vmov.f32 s1, #-3.000000e+00 */
    s2 = 0x1.9c86aa0000000p-5f; /* 0x23ca4: vldr s2, [pc, #880] */
    s3 = 0x1.2cc3980000000p-6f; /* 0x23ca8: vldr s3, [pc, #880] */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x23cac: ldr r2, [pc, #0x358] */
    s2 = (s20 + s2); /* 0x23cae: vadd.f32 s2, s20, s2 */
    r0 = (uintptr_t)((uint8_t *)state + 84); /* 0x23cb2: ldr r0, [pc, #0x36c] */
    s21 = *(float *)(r2 + (0)); /* 0x23cb4: vldr s21, [r2] */
    *(float *)(sp + (132)) = s2; /* 0x23cb8: vstr s2, [sp, #132] */
    s2 = (s3 - s20); /* 0x23cbc: vsub.f32 s2, s3, s20 */
    s17 = (s22 * s0); /* 0x23cc0: vmul.f32 s17, s22, s0 */
    r1 = r0 + (0x10); /* 0x23cc4: add.w r1, r0, #0x10 */
    *(float *)(sp + (128)) = s2; /* 0x23cc8: vstr s2, [sp, #128] */
    s2 = *(float *)(r0 + (0)); /* 0x23ccc: vldr s2, [r0] */
    s19 = (s17 * s17); /* 0x23cd0: vmul.f32 s19, s17, s17 */
    *(float *)(sp + (76)) = s2; /* 0x23cd4: vstr s2, [sp, #76] */
    s2 = *(float *)(r0 + (4)); /* 0x23cd8: vldr s2, [r0, #4] */
    s0 = 3.000000e+00f; /* 0x23cdc: vmov.f32 s0, #3.000000e+00 */
    *(float *)(sp + (124)) = s2; /* 0x23ce0: vstr s2, [sp, #124] */
    s2 = *(float *)(r0 + (8)); /* 0x23ce4: vldr s2, [r0, #8] */
    s1 = (s19 * s1); /* 0x23ce8: vmul.f32 s1, s19, s1 */
    *(float *)(sp + (120)) = s2; /* 0x23cec: vstr s2, [sp, #120] */
    s2 = *(float *)(r0 + (12)); /* 0x23cf0: vldr s2, [r0, #12] */
    s0 = (s19 * s0); /* 0x23cf4: vmul.f32 s0, s19, s0 */
    *(float *)(sp + (116)) = s2; /* 0x23cf8: vstr s2, [sp, #116] */
    s2 = *(float *)(r1 + (4)); /* 0x23cfc: vldr s2, [r1, #4] */
    *(float *)(sp + (112)) = s2; /* 0x23d00: vstr s2, [sp, #112] */
    s2 = *(float *)(r1 + (8)); /* 0x23d04: vldr s2, [r1, #8] */
    *(float *)(sp + (108)) = s2; /* 0x23d08: vstr s2, [sp, #108] */
    s2 = *(float *)(r1 + (0)); /* 0x23d0c: vldr s2, [r1] */
    s27 = *(float *)(r1 + (12)); /* 0x23d10: vldr s27, [r1, #12] */
    *(float *)(sp + (72)) = s2; /* 0x23d14: vstr s2, [sp, #72] */
    *(float *)(sp + (60)) = s1; /* 0x23d18: vstr s1, [sp, #60] */
    *(float *)(sp + (24)) = s0; /* 0x23d1c: vstr s0, [sp, #24] */
L23d20: r0 = *(uint8_t *)(r11 + (0)); /* 0x23d20: ldrb.w r0, [r11] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23d24: cmp r0, #0x0 */
    if (z) { goto L24548; } /* 0x23d26: beq.w 0x24548 */
    s0 = *(float *)(r5 + (32)); /* 0x23d2a: vldr s0, [r5, #32] */
    r8 = r10 + (((uint32_t)r7 << 2)); /* 0x23d2e: add.w r8, r10, r7, lsl #2 */
    s16 = *(float *)(r8 + (0)); /* 0x23d32: vldr s16, [r8] */
    fn = (s0 < s22); fz = (s0 == s22); fv = (s0 != s0 || s22 != s22); fc = !fn; /* 0x23d36: vcmp.f32 s0, s22 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23d3a: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23e38; } /* 0x23d3e: beq 0x23e38 */
    state[8] = s22; update_drive_filter(s22); goto L23e6a;
L23e38: goto L23e6a; /* 0x23e38: b 0x23e6a */
L23e6a: s0 = *(float *)(r5 + (40)); /* 0x23e6a: vldr s0, [r5, #40] */
    fn = (s0 < s20); fz = (s0 == s20); fv = (s0 != s0 || s20 != s20); fc = !fn; /* 0x23e6e: vcmp.f32 s0, s20 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23e72: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23e9e; } /* 0x23e76: beq 0x23e9e */
    *(float *)(r5 + (40)) = s20; /* 0x23e78: vstr s20, [r5, #40] */
    s0 = 0x1.19743a0000000p-5f; /* 0x23e7c: vldr s0, [pc, #496] */
    r0 = (uintptr_t)((uint8_t *)state + 52); /* 0x23e80: ldr r0, [pc, #0x1f0] */
    r1 = r0 + (0x8); /* 0x23e82: add.w r1, r0, #0x8 */
    *(float *)(r0 + (0)) = s0; /* 0x23e86: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x23e8a: vstr s0, [r0, #4] */
    s0 = *(float *)(sp + (132)); /* 0x23e8e: vldr s0, [sp, #132] */
    *(float *)(r1 + (0)) = s0; /* 0x23e92: vstr s0, [r1] */
    s0 = *(float *)(sp + (128)); /* 0x23e96: vldr s0, [sp, #128] */
    *(float *)(r1 + (4)) = s0; /* 0x23e9a: vstr s0, [r1, #4] */
L23e9e: r1 = (uintptr_t)((uint8_t *)state + 180); /* 0x23e9e: ldr r1, [pc, #0x1d8] */
    s0 = 9.000000e+00f; /* 0x23ea0: vmov.f32 s0, #9.000000e+00 */
    r2 = r1 - (0x20); /* 0x23ea4: sub.w r2, r1, #0x20 */
    *(float *)(r1 + (0)) = s16; /* 0x23ea8: vstr s16, [r1] */
    s2 = *(float *)(r2 + (0)); /* 0x23eac: vldr s2, [r2] */
    s7 = *(float *)(r2 + (4)); /* 0x23eb0: vldr s7, [r2, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x23eb4: vldr s3, [r1, #4] */
    s2 = (s16 * s2); /* 0x23eb8: vmul.f32 s2, s16, s2 */
    s8 = *(float *)(r2 + (8)); /* 0x23ebc: vldr s8, [r2, #8] */
    s4 = *(float *)(r1 + (8)); /* 0x23ec0: vldr s4, [r1, #8] */
    s10 = *(float *)(r2 + (12)); /* 0x23ec4: vldr s10, [r2, #12] */
    s2 = s2 + (s3 * s7); /* 0x23ec8: vmla.f32 s2, s3, s7 */
    s9 = *(float *)(r1 + (12)); /* 0x23ecc: vldr s9, [r1, #12] */
    r0 = r1 + (0x10); /* 0x23ed0: add.w r0, r1, #0x10 */
    r3 = r0 - (0x20); /* 0x23ed4: sub.w r3, r0, #0x20 */
    s5 = *(float *)(r0 + (4)); /* 0x23ed8: vldr s5, [r0, #4] */
    s11 = *(float *)(r3 + (4)); /* 0x23edc: vldr s11, [r3, #4] */
    s2 = s2 + (s4 * s8); /* 0x23ee0: vmla.f32 s2, s4, s8 */
    s12 = *(float *)(r3 + (8)); /* 0x23ee4: vldr s12, [r3, #8] */
    s6 = *(float *)(r0 + (8)); /* 0x23ee8: vldr s6, [r0, #8] */
    s13 = *(float *)(r0 + (12)); /* 0x23eec: vldr s13, [r0, #12] */
    s14 = *(float *)(r3 + (12)); /* 0x23ef0: vldr s14, [r3, #12] */
    s15 = *(float *)(r3 + (0)); /* 0x23ef4: vldr s15, [r3] */
    s2 = s2 + (s9 * s10); /* 0x23ef8: vmla.f32 s2, s9, s10 */
    s23 = 3.000000e+00f; /* 0x23efc: vmov.f32 s23, #3.000000e+00 */
    s25 = 2.000000e+00f; /* 0x23f00: vmov.f32 s25, #2.000000e+00 */
    s1 = -9.000000e+00f; /* 0x23f04: vmov.f32 s1, #-9.000000e+00 */
    s2 = s2 - (s5 * s11); /* 0x23f08: vmls.f32 s2, s5, s11 */
    s2 = s2 - (s6 * s12); /* 0x23f0c: vmls.f32 s2, s6, s12 */
    s2 = s2 - (s13 * s14); /* 0x23f10: vmls.f32 s2, s13, s14 */
    s26 = (s2 / s15); /* 0x23f14: vdiv.f32 s26, s2, s15 */
    *(float *)(r0 + (0)) = s26; /* 0x23f18: vstr s26, [r0] */
    *(float *)(r1 + (12)) = s4; /* 0x23f1c: vstr s4, [r1, #12] */
    *(float *)(r1 + (8)) = s3; /* 0x23f20: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s16; /* 0x23f24: vstr s16, [r1, #4] */
    *(float *)(r0 + (12)) = s6; /* 0x23f28: vstr s6, [r0, #12] */
    *(float *)(r0 + (8)) = s5; /* 0x23f2c: vstr s5, [r0, #8] */
    *(float *)(r0 + (4)) = s26; /* 0x23f30: vstr s26, [r0, #4] */
    *(float *)(r5 + (4)) = s26; /* 0x23f34: vstr s26, [r5, #4] */
    s28 = *(float *)(r5 + (8)); /* 0x23f38: vldr s28, [r5, #8] */
    s3 = (s26 - s28); /* 0x23f3c: vsub.f32 s3, s26, s28 */
    fn = (s28 < s0); fz = (s28 == s0); fv = (s28 != s28 || s0 != s0); fc = !fn; /* 0x23f40: vcmpe.f32 s28, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f44: vmrs APSR_nzcv, fpscr */
    s2 = (s3 / s23); /* 0x23f48: vdiv.f32 s2, s3, s23 */
    s29 = s28; /* 0x23f4c: vmov.f32 s29, s28 */
    s31 = s28; /* 0x23f50: vmov.f32 s31, s28 */
    s29 = s29 + (s2 * s25); /* 0x23f54: vmla.f32 s29, s2, s25 */
    s31 = s31 + (s2 * s23); /* 0x23f58: vmla.f32 s31, s2, s23 */
    s30 = (s28 + s2); /* 0x23f5c: vadd.f32 s30, s28, s2 */
    ; /* 0x23f60: it gt */
    if (!z && n == v) { s28 = s0; } /* 0x23f62: vmovgt.f32 s28, s0 */
    if (!z && n == v) { goto L23f76; } /* 0x23f66: bgt 0x23f76 */
    fn = (s28 < s1); fz = (s28 == s1); fv = (s28 != s28 || s1 != s1); fc = !fn; /* 0x23f68: vcmpe.f32 s28, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f6c: vmrs APSR_nzcv, fpscr */
    ; /* 0x23f70: it lo */
    if (!c) { s28 = s1; } /* 0x23f72: vmovlo.f32 s28, s1 */
L23f76: fn = (s30 < s0); fz = (s30 == s0); fv = (s30 != s30 || s0 != s0); fc = !fn; /* 0x23f76: vcmpe.f32 s30, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f7a: vmrs APSR_nzcv, fpscr */
    ; /* 0x23f7e: it gt */
    if (!z && n == v) { s30 = s0; } /* 0x23f80: vmovgt.f32 s30, s0 */
    if (!z && n == v) { goto L23f94; } /* 0x23f84: bgt 0x23f94 */
    fn = (s30 < s1); fz = (s30 == s1); fv = (s30 != s30 || s1 != s1); fc = !fn; /* 0x23f86: vcmpe.f32 s30, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f8a: vmrs APSR_nzcv, fpscr */
    ; /* 0x23f8e: it lo */
    if (!c) { s30 = s1; } /* 0x23f90: vmovlo.f32 s30, s1 */
L23f94: fn = (s29 < s0); fz = (s29 == s0); fv = (s29 != s29 || s0 != s0); fc = !fn; /* 0x23f94: vcmpe.f32 s29, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f98: vmrs APSR_nzcv, fpscr */
    ; /* 0x23f9c: it gt */
    if (!z && n == v) { s29 = s0; } /* 0x23f9e: vmovgt.f32 s29, s0 */
    if (!z && n == v) { goto L23fb2; } /* 0x23fa2: bgt 0x23fb2 */
    fn = (s29 < s1); fz = (s29 == s1); fv = (s29 != s29 || s1 != s1); fc = !fn; /* 0x23fa4: vcmpe.f32 s29, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fa8: vmrs APSR_nzcv, fpscr */
    ; /* 0x23fac: it lo */
    if (!c) { s29 = s1; } /* 0x23fae: vmovlo.f32 s29, s1 */
L23fb2: fn = (s31 < s0); fz = (s31 == s0); fv = (s31 != s31 || s0 != s0); fc = !fn; /* 0x23fb2: vcmpe.f32 s31, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fb6: vmrs APSR_nzcv, fpscr */
    ; /* 0x23fba: it gt */
    if (!z && n == v) { s31 = s0; } /* 0x23fbc: vmovgt.f32 s31, s0 */
    if (!z && n == v) { goto L23fd0; } /* 0x23fc0: bgt 0x23fd0 */
    fn = (s31 < s1); fz = (s31 == s1); fv = (s31 != s31 || s1 != s1); fc = !fn; /* 0x23fc2: vcmpe.f32 s31, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23fc6: vmrs APSR_nzcv, fpscr */
    ; /* 0x23fca: it lo */
    if (!c) { s31 = s1; } /* 0x23fcc: vmovlo.f32 s31, s1 */
L23fd0: s16 = 0x0.0p+0f; /* 0x23fd0: vldr s16, [pc, #168] */
    r1 = (uintptr_t)((uint8_t *)state + 556); /* 0x23fd4: ldr r1, [pc, #0xa8] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x23fd6: movs r2, #0x90 */
    r6 = r1; /* 0x23fd8: mov r6, r1 */
    s24 = s16; /* 0x23fda: vmov.f32 s24, s16 */
    r0 = r6 + (0x10); /* 0x23fde: add.w r0, r6, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x23fe2: bl 0x238b2 */
    *(float *)(r6 + (12)) = s28; /* 0x23fe6: vstr s28, [r6, #12] */
    *(float *)(r6 + (8)) = s30; /* 0x23fea: vstr s30, [r6, #8] */
    r4 = (uintptr_t)((const uint8_t *)fir_coefficients + 0); /* 0x23fee: ldr r4, [pc, #0x94] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x23ff0: movs r0, #0x27 */
    *(float *)(r6 + (4)) = s29; /* 0x23ff2: vstr s29, [r6, #4] */
    *(float *)(r6 + (0)) = s31; /* 0x23ff6: vstr s31, [r6] */
    ; /* 0x23ffa: nop  */
L23ffc: r1 = r6 + (((uint32_t)r0 << 2)); /* 0x23ffc: add.w r1, r6, r0, lsl #2 */
    r2 = r4 + (((uint32_t)r0 << 2)); /* 0x24000: add.w r2, r4, r0, lsl #2 */
    goto L24088; /* 0x24004: b 0x24088 */
L24088: s3 = *(float *)(r1 + (0)); /* 0x24088: vldr s3, [r1] */
    s2 = *(float *)(r2 + (0)); /* 0x2408c: vldr s2, [r2] */
    s1 = *(float *)(r1 + (-4)); /* 0x24090: vldr s1, [r1, #-4] */
    s0 = *(float *)(r2 + (-4)); /* 0x24094: vldr s0, [r2, #-4] */
    s24 = s24 + (s2 * s3); /* 0x24098: vmla.f32 s24, s2, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x2409c: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x2409e: cmp.w r0, #0xffffffff */
    s24 = s24 + (s0 * s1); /* 0x240a2: vmla.f32 s24, s0, s1 */
    if (!z && n == v) { goto L23ffc; } /* 0x240a6: bgt 0x23ffc */
    s0 = 0x1.223fda0000000p+0f; /* 0x240a8: vldr s0, [pc, #1016] */
    *(float *)(r5 + (8)) = s26; /* 0x240ac: vstr s26, [r5, #8] */
    *(float *)(r5 + (12)) = s24; /* 0x240b0: vstr s24, [r5, #12] */
    s26 = *(float *)(r5 + (16)); /* 0x240b4: vldr s26, [r5, #16] */
    s3 = (s24 - s26); /* 0x240b8: vsub.f32 s3, s24, s26 */
    s1 = (s26 - s21); /* 0x240bc: vsub.f32 s1, s26, s21 */
    s2 = (s3 / s23); /* 0x240c0: vdiv.f32 s2, s3, s23 */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x240c4: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240c8: vmrs APSR_nzcv, fpscr */
    s3 = s26; /* 0x240cc: vmov.f32 s3, s26 */
    s29 = s26; /* 0x240d0: vmov.f32 s29, s26 */
    s3 = s3 + (s2 * s25); /* 0x240d4: vmla.f32 s3, s2, s25 */
    s29 = s29 + (s2 * s23); /* 0x240d8: vmla.f32 s29, s2, s23 */
    s30 = (s26 + s2); /* 0x240dc: vadd.f32 s30, s26, s2 */
    ; /* 0x240e0: ite lo */
    if (!c) { r0 = 0xffffffff; } /* 0x240e2: movlo.w r0, #0xffffffff */
    if (c) { r0 = 0x1; } /* 0x240e6: movhs r0, #0x1 */
    s4 = -(s1); /* 0x240e8: vneg.f32 s4, s1 */
    s2 = from_bits(r0); /* 0x240ec: vmov s2, r0 */
    fn = (s16 < s1); fz = (s16 == s1); fv = (s16 != s16 || s1 != s1); fc = !fn; /* 0x240f0: vcmpe.f32 s16, s1 */
    s2 = (float)(int32_t)to_bits(s2); /* 0x240f4: vcvt.f32.s32 s2, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x240f8: vmrs APSR_nzcv, fpscr */
    s1 = (!z && n == v) ? s4 : s1; /* 0x240fc: vselgt.f32 s1, s4, s1 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24100: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24104: vmrs APSR_nzcv, fpscr */
    ; /* 0x24108: itte gt */
    if (!z && n == v) { s28 = s21; } /* 0x2410a: vmovgt.f32 s28, s21 */
    if (!z && n == v) { s28 = s28 + (s2 * s0); } /* 0x2410e: vmlagt.f32 s28, s2, s0 */
    if (z || n != v) { s28 = s26; } /* 0x24112: vmovle.f32 s28, s26 */
    s1 = (s30 - s28); /* 0x24116: vsub.f32 s1, s30, s28 */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x2411a: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2411e: vmrs APSR_nzcv, fpscr */
    ; /* 0x24122: ite lo */
    if (!c) { r0 = 0xffffffff; } /* 0x24124: movlo.w r0, #0xffffffff */
    if (c) { r0 = 0x1; } /* 0x24128: movhs r0, #0x1 */
    s4 = -(s1); /* 0x2412a: vneg.f32 s4, s1 */
    s2 = from_bits(r0); /* 0x2412e: vmov s2, r0 */
    fn = (s16 < s1); fz = (s16 == s1); fv = (s16 != s16 || s1 != s1); fc = !fn; /* 0x24132: vcmpe.f32 s16, s1 */
    s2 = (float)(int32_t)to_bits(s2); /* 0x24136: vcvt.f32.s32 s2, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2413a: vmrs APSR_nzcv, fpscr */
    s1 = (!z && n == v) ? s4 : s1; /* 0x2413e: vselgt.f32 s1, s4, s1 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24142: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24146: vmrs APSR_nzcv, fpscr */
    ; /* 0x2414a: itt gt */
    if (!z && n == v) { s30 = s28; } /* 0x2414c: vmovgt.f32 s30, s28 */
    if (!z && n == v) { s30 = s30 + (s2 * s0); } /* 0x24150: vmlagt.f32 s30, s2, s0 */
    s26 = s30; /* 0x24154: vmov.f32 s26, s30 */
    s1 = (s3 - s26); /* 0x24158: vsub.f32 s1, s3, s26 */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x2415c: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24160: vmrs APSR_nzcv, fpscr */
    ; /* 0x24164: ite lo */
    if (!c) { r0 = 0xffffffff; } /* 0x24166: movlo.w r0, #0xffffffff */
    if (c) { r0 = 0x1; } /* 0x2416a: movhs r0, #0x1 */
    s4 = -(s1); /* 0x2416c: vneg.f32 s4, s1 */
    s2 = from_bits(r0); /* 0x24170: vmov s2, r0 */
    fn = (s16 < s1); fz = (s16 == s1); fv = (s16 != s16 || s1 != s1); fc = !fn; /* 0x24174: vcmpe.f32 s16, s1 */
    s2 = (float)(int32_t)to_bits(s2); /* 0x24178: vcvt.f32.s32 s2, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2417c: vmrs APSR_nzcv, fpscr */
    s1 = (!z && n == v) ? s4 : s1; /* 0x24180: vselgt.f32 s1, s4, s1 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x24184: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24188: vmrs APSR_nzcv, fpscr */
    ; /* 0x2418c: ite gt */
    if (!z && n == v) { s26 = s26 + (s2 * s0); } /* 0x2418e: vmlagt.f32 s26, s2, s0 */
    if (z || n != v) { s26 = s3; } /* 0x24192: vmovle.f32 s26, s3 */
    s1 = (s29 - s26); /* 0x24196: vsub.f32 s1, s29, s26 */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x2419a: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2419e: vmrs APSR_nzcv, fpscr */
    ; /* 0x241a2: ite lo */
    if (!c) { r0 = 0xffffffff; } /* 0x241a4: movlo.w r0, #0xffffffff */
    if (c) { r0 = 0x1; } /* 0x241a8: movhs r0, #0x1 */
    s3 = -(s1); /* 0x241aa: vneg.f32 s3, s1 */
    s2 = from_bits(r0); /* 0x241ae: vmov s2, r0 */
    fn = (s16 < s1); fz = (s16 == s1); fv = (s16 != s16 || s1 != s1); fc = !fn; /* 0x241b2: vcmpe.f32 s16, s1 */
    s2 = (float)(int32_t)to_bits(s2); /* 0x241b6: vcvt.f32.s32 s2, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x241ba: vmrs APSR_nzcv, fpscr */
    s1 = (!z && n == v) ? s3 : s1; /* 0x241be: vselgt.f32 s1, s3, s1 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x241c2: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x241c6: vmrs APSR_nzcv, fpscr */
    ; /* 0x241ca: itt gt */
    if (!z && n == v) { s29 = s26; } /* 0x241cc: vmovgt.f32 s29, s26 */
    if (!z && n == v) { s29 = s29 + (s2 * s0); } /* 0x241d0: vmlagt.f32 s29, s2, s0 */
    s31 = s16; /* 0x241d4: vmov.f32 s31, s16 */
    r1 = (uintptr_t)((uint8_t *)state + 396); /* 0x241d8: ldr r1, [pc, #0x2cc] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x241da: movs r2, #0x90 */
    r6 = r1; /* 0x241dc: mov r6, r1 */
    r0 = r6 + (0x10); /* 0x241de: add.w r0, r6, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x241e2: bl 0x238b2 */
    *(float *)(r6 + (12)) = s28; /* 0x241e6: vstr s28, [r6, #12] */
    *(float *)(r6 + (8)) = s30; /* 0x241ea: vstr s30, [r6, #8] */
    *(float *)(r6 + (4)) = s26; /* 0x241ee: vstr s26, [r6, #4] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x241f2: movs r0, #0x27 */
    *(float *)(r6 + (0)) = s29; /* 0x241f4: vstr s29, [r6] */
L241f8: r2 = r6 + (((uint32_t)r0 << 2)); /* 0x241f8: add.w r2, r6, r0, lsl #2 */
    r1 = r4 + (((uint32_t)r0 << 2)); /* 0x241fc: add.w r1, r4, r0, lsl #2 */
    s3 = *(float *)(r2 + (0)); /* 0x24200: vldr s3, [r2] */
    s1 = *(float *)(r1 + (0)); /* 0x24204: vldr s1, [r1] */
    s2 = *(float *)(r2 + (-4)); /* 0x24208: vldr s2, [r2, #-4] */
    s0 = *(float *)(r1 + (-4)); /* 0x2420c: vldr s0, [r1, #-4] */
    s31 = s31 + (s1 * s3); /* 0x24210: vmla.f32 s31, s1, s3 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x24214: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x24216: cmp.w r0, #0xffffffff */
    s31 = s31 + (s0 * s2); /* 0x2421a: vmla.f32 s31, s0, s2 */
    if (!z && n == v) { goto L241f8; } /* 0x2421e: bgt 0x241f8 */
    r0 = (uintptr_t)((uint8_t *)state + 116); /* 0x24220: ldr r0, [pc, #0x288] */
    r1 = r0 + (0x10); /* 0x24222: add.w r1, r0, #0x10 */
    s12 = 0x1.e49ba60000000p-1f; /* 0x24226: vldr s12, [pc, #648] */
    s11 = -0x1.33404e0000000p-1f; /* 0x2422a: vldr s11, [pc, #648] */
    s10 = 0x1.3717580000000p-2f; /* 0x2422e: vldr s10, [pc, #648] */
    s9 = -0x1.4a233a0000000p-3f; /* 0x24232: vldr s9, [pc, #648] */
    s8 = -0x1.ce703a0000000p-3f; /* 0x24236: vldr s8, [pc, #648] */
    s7 = 0x1.10b0f20000000p-2f; /* 0x2423a: vldr s7, [pc, #648] */
    *(float *)(r5 + (16)) = s24; /* 0x2423e: vstr s24, [r5, #16] */
    *(float *)(r0 + (0)) = s31; /* 0x24242: vstr s31, [r0] */
    s0 = *(float *)(sp + (76)); /* 0x24246: vldr s0, [sp, #76] */
    s1 = *(float *)(r0 + (4)); /* 0x2424a: vldr s1, [r0, #4] */
    s3 = *(float *)(sp + (124)); /* 0x2424e: vldr s3, [sp, #124] */
    s0 = (s31 * s0); /* 0x24252: vmul.f32 s0, s31, s0 */
    s5 = *(float *)(r0 + (8)); /* 0x24256: vldr s5, [r0, #8] */
    s13 = *(float *)(r0 + (12)); /* 0x2425a: vldr s13, [r0, #12] */
    s2 = *(float *)(r1 + (4)); /* 0x2425e: vldr s2, [r1, #4] */
    s0 = s0 + (s1 * s3); /* 0x24262: vmla.f32 s0, s1, s3 */
    s3 = *(float *)(sp + (120)); /* 0x24266: vldr s3, [sp, #120] */
    s4 = *(float *)(r1 + (8)); /* 0x2426a: vldr s4, [r1, #8] */
    s6 = *(float *)(r1 + (12)); /* 0x2426e: vldr s6, [r1, #12] */
    s0 = s0 + (s5 * s3); /* 0x24272: vmla.f32 s0, s5, s3 */
    s3 = *(float *)(sp + (116)); /* 0x24276: vldr s3, [sp, #116] */
    s0 = s0 + (s13 * s3); /* 0x2427a: vmla.f32 s0, s13, s3 */
    s3 = *(float *)(sp + (112)); /* 0x2427e: vldr s3, [sp, #112] */
    s0 = s0 - (s2 * s3); /* 0x24282: vmls.f32 s0, s2, s3 */
    s3 = *(float *)(sp + (108)); /* 0x24286: vldr s3, [sp, #108] */
    s0 = s0 - (s4 * s3); /* 0x2428a: vmls.f32 s0, s4, s3 */
    s3 = *(float *)(sp + (72)); /* 0x2428e: vldr s3, [sp, #72] */
    s0 = s0 - (s6 * s27); /* 0x24292: vmls.f32 s0, s6, s27 */
    s24 = (s0 / s3); /* 0x24296: vdiv.f32 s24, s0, s3 */
    *(float *)(r1 + (0)) = s24; /* 0x2429a: vstr s24, [r1] */
    *(float *)(r0 + (12)) = s5; /* 0x2429e: vstr s5, [r0, #12] */
    *(float *)(r0 + (8)) = s1; /* 0x242a2: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s31; /* 0x242a6: vstr s31, [r0, #4] */
    *(float *)(r1 + (12)) = s4; /* 0x242aa: vstr s4, [r1, #12] */
    *(float *)(r1 + (8)) = s2; /* 0x242ae: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s24; /* 0x242b2: vstr s24, [r1, #4] */
    *(float *)(r5 + (20)) = s24; /* 0x242b6: vstr s24, [r5, #20] */
    s1 = *(float *)(r5 + (24)); /* 0x242ba: vldr s1, [r5, #24] */
    s0 = (s24 - s1); /* 0x242be: vsub.f32 s0, s24, s1 */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x242c2: vcmpe.f32 s1, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x242c6: vmrs APSR_nzcv, fpscr */
    s3 = (s0 / s23); /* 0x242ca: vdiv.f32 s3, s0, s23 */
    s2 = s1; /* 0x242ce: vmov.f32 s2, s1 */
    s0 = s1; /* 0x242d2: vmov.f32 s0, s1 */
    s2 = s2 + (s3 * s25); /* 0x242d6: vmla.f32 s2, s3, s25 */
    s0 = s0 + (s3 * s23); /* 0x242da: vmla.f32 s0, s3, s23 */
    s3 = (s1 + s3); /* 0x242de: vadd.f32 s3, s1, s3 */
    ; /* 0x242e2: ite lo */
    if (!c) { s4 = -(s1); } /* 0x242e4: vneglo.f32 s4, s1 */
    if (c) { s4 = s1; } /* 0x242e8: vmovhs.f32 s4, s1 */
    s14 = (s4 * s4); /* 0x242ec: vmul.f32 s14, s4, s4 */
    fn = (s16 < s1); fz = (s16 == s1); fv = (s16 != s16 || s1 != s1); fc = !fn; /* 0x242f0: vcmpe.f32 s16, s1 */
    s5 = -1.000000e+00f; /* 0x242f4: vmov.f32 s5, #-1.000000e+00 */
    s6 = 1.000000e+00f; /* 0x242f8: vmov.f32 s6, #1.000000e+00 */
    s13 = (s14 * s4); /* 0x242fc: vmul.f32 s13, s14, s4 */
    s15 = (s12 * s13); /* 0x24300: vmul.f32 s15, s12, s13 */
    s13 = s13 + (s9 * s14); /* 0x24304: vmla.f32 s13, s9, s14 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24308: vmrs APSR_nzcv, fpscr */
    s15 = s15 + (s11 * s14); /* 0x2430c: vmla.f32 s15, s11, s14 */
    s14 = s3; /* 0x24310: vmov.f32 s14, s3 */
    s1 = (!z && n == v) ? s5 : s6; /* 0x24314: vselgt.f32 s1, s5, s6 */
    fn = (s14 < 0.0f); fz = (s14 == 0.0f); fv = (s14 != s14 || 0.0f != 0.0f); fc = !fn; /* 0x24318: vcmpe.f32 s14, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2431c: vmrs APSR_nzcv, fpscr */
    s15 = s15 + (s10 * s4); /* 0x24320: vmla.f32 s15, s10, s4 */
    s13 = s13 + (s8 * s4); /* 0x24324: vmla.f32 s13, s8, s4 */
    s1 = (s15 * s1); /* 0x24328: vmul.f32 s1, s15, s1 */
    s4 = (s13 + s7); /* 0x2432c: vadd.f32 s4, s13, s7 */
    s23 = (s1 / s4); /* 0x24330: vdiv.f32 s23, s1, s4 */
    ; /* 0x24334: ite lo */
    if (!c) { s1 = -(s3); } /* 0x24336: vneglo.f32 s1, s3 */
    if (c) { s1 = s3; } /* 0x2433a: vmovhs.f32 s1, s3 */
    s4 = (s1 * s1); /* 0x2433e: vmul.f32 s4, s1, s1 */
    fn = (s16 < s3); fz = (s16 == s3); fv = (s16 != s16 || s3 != s3); fc = !fn; /* 0x24342: vcmpe.f32 s16, s3 */
    s13 = (s4 * s1); /* 0x24346: vmul.f32 s13, s4, s1 */
    s14 = (s12 * s13); /* 0x2434a: vmul.f32 s14, s12, s13 */
    s13 = s13 + (s9 * s4); /* 0x2434e: vmla.f32 s13, s9, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24352: vmrs APSR_nzcv, fpscr */
    s14 = s14 + (s11 * s4); /* 0x24356: vmla.f32 s14, s11, s4 */
    s4 = s2; /* 0x2435a: vmov.f32 s4, s2 */
    s3 = (!z && n == v) ? s5 : s6; /* 0x2435e: vselgt.f32 s3, s5, s6 */
    fn = (s4 < 0.0f); fz = (s4 == 0.0f); fv = (s4 != s4 || 0.0f != 0.0f); fc = !fn; /* 0x24362: vcmpe.f32 s4, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24366: vmrs APSR_nzcv, fpscr */
    s14 = s14 + (s10 * s1); /* 0x2436a: vmla.f32 s14, s10, s1 */
    s13 = s13 + (s8 * s1); /* 0x2436e: vmla.f32 s13, s8, s1 */
    s1 = (s14 * s3); /* 0x24372: vmul.f32 s1, s14, s3 */
    s3 = (s13 + s7); /* 0x24376: vadd.f32 s3, s13, s7 */
    s25 = (s1 / s3); /* 0x2437a: vdiv.f32 s25, s1, s3 */
    ; /* 0x2437e: ite lo */
    if (!c) { s1 = -(s2); } /* 0x24380: vneglo.f32 s1, s2 */
    if (c) { s1 = s2; } /* 0x24384: vmovhs.f32 s1, s2 */
    s4 = (s1 * s1); /* 0x24388: vmul.f32 s4, s1, s1 */
    fn = (s16 < s2); fz = (s16 == s2); fv = (s16 != s16 || s2 != s2); fc = !fn; /* 0x2438c: vcmpe.f32 s16, s2 */
    s3 = (s4 * s1); /* 0x24390: vmul.f32 s3, s4, s1 */
    s13 = (s12 * s3); /* 0x24394: vmul.f32 s13, s12, s3 */
    s3 = s3 + (s9 * s4); /* 0x24398: vmla.f32 s3, s9, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2439c: vmrs APSR_nzcv, fpscr */
    s13 = s13 + (s11 * s4); /* 0x243a0: vmla.f32 s13, s11, s4 */
    s4 = s0; /* 0x243a4: vmov.f32 s4, s0 */
    s2 = (!z && n == v) ? s5 : s6; /* 0x243a8: vselgt.f32 s2, s5, s6 */
    fn = (s4 < 0.0f); fz = (s4 == 0.0f); fv = (s4 != s4 || 0.0f != 0.0f); fc = !fn; /* 0x243ac: vcmpe.f32 s4, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x243b0: vmrs APSR_nzcv, fpscr */
    s13 = s13 + (s10 * s1); /* 0x243b4: vmla.f32 s13, s10, s1 */
    s3 = s3 + (s8 * s1); /* 0x243b8: vmla.f32 s3, s8, s1 */
    s1 = (s13 * s2); /* 0x243bc: vmul.f32 s1, s13, s2 */
    s2 = (s3 + s7); /* 0x243c0: vadd.f32 s2, s3, s7 */
    s26 = (s1 / s2); /* 0x243c4: vdiv.f32 s26, s1, s2 */
    ; /* 0x243c8: ite lo */
    if (!c) { s1 = -(s0); } /* 0x243ca: vneglo.f32 s1, s0 */
    if (c) { s1 = s0; } /* 0x243ce: vmovhs.f32 s1, s0 */
    s3 = (s1 * s1); /* 0x243d2: vmul.f32 s3, s1, s1 */
    fn = (s16 < s0); fz = (s16 == s0); fv = (s16 != s16 || s0 != s0); fc = !fn; /* 0x243d6: vcmpe.f32 s16, s0 */
    r1 = (uintptr_t)((uint8_t *)state + 236); /* 0x243da: ldr r1, [pc, #0xec] */
    r2 = 0x90; /* 0x243dc: mov.w r2, #0x90 */
    s2 = (s3 * s1); /* 0x243e0: vmul.f32 s2, s3, s1 */
    r6 = r1; /* 0x243e4: mov r6, r1 */
    r0 = r6 + (0x10); /* 0x243e6: add.w r0, r6, #0x10 */
    s4 = (s12 * s2); /* 0x243ea: vmul.f32 s4, s12, s2 */
    s2 = s2 + (s9 * s3); /* 0x243ee: vmla.f32 s2, s9, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x243f2: vmrs APSR_nzcv, fpscr */
    s4 = s4 + (s11 * s3); /* 0x243f6: vmla.f32 s4, s11, s3 */
    s2 = s2 + (s8 * s1); /* 0x243fa: vmla.f32 s2, s8, s1 */
    s0 = (!z && n == v) ? s5 : s6; /* 0x243fe: vselgt.f32 s0, s5, s6 */
    s4 = s4 + (s10 * s1); /* 0x24402: vmla.f32 s4, s10, s1 */
    s1 = (s2 + s7); /* 0x24406: vadd.f32 s1, s2, s7 */
    s0 = (s4 * s0); /* 0x2440a: vmul.f32 s0, s4, s0 */
    s28 = (s0 / s1); /* 0x2440e: vdiv.f32 s28, s0, s1 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x24412: bl 0x238b2 */
    *(float *)(r6 + (12)) = s23; /* 0x24416: vstr s23, [r6, #12] */
    *(float *)(r6 + (8)) = s25; /* 0x2441a: vstr s25, [r6, #8] */
    *(float *)(r6 + (4)) = s26; /* 0x2441e: vstr s26, [r6, #4] */
    r0 = 0x27; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x24422: movs r0, #0x27 */
    *(float *)(r6 + (0)) = s28; /* 0x24424: vstr s28, [r6] */
L24428: r2 = r4 + (((uint32_t)r0 << 2)); /* 0x24428: add.w r2, r4, r0, lsl #2 */
    r1 = r6 + (((uint32_t)r0 << 2)); /* 0x2442c: add.w r1, r6, r0, lsl #2 */
    s3 = *(float *)(r2 + (0)); /* 0x24430: vldr s3, [r2] */
    s1 = *(float *)(r1 + (0)); /* 0x24434: vldr s1, [r1] */
    s2 = *(float *)(r2 + (-4)); /* 0x24438: vldr s2, [r2, #-4] */
    s0 = *(float *)(r1 + (-4)); /* 0x2443c: vldr s0, [r1, #-4] */
    s16 = s16 + (s3 * s1); /* 0x24440: vmla.f32 s16, s3, s1 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); r0 = r0 - (0x2); /* 0x24444: subs r0, r0, #0x2 */
    flags_sub(r0, 0xffffffff, &n, &z, &c, &v); /* 0x24446: cmp.w r0, #0xffffffff */
    s16 = s16 + (s2 * s0); /* 0x2444a: vmla.f32 s16, s2, s0 */
    if (!z && n == v) { goto L24428; } /* 0x2444e: bgt 0x24428 */
    r0 = (uintptr_t)((uint8_t *)state + 212); /* 0x24450: ldr r0, [pc, #0x78] */
    r2 = (uintptr_t)((const uint8_t *)output_filter_coefficients + 0); /* 0x24452: ldr r2, [pc, #0x7c] */
    *(float *)(r5 + (24)) = s24; /* 0x24454: vstr s24, [r5, #24] */
    *(float *)(r0 + (0)) = s16; /* 0x24458: vstr s16, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x2445c: vldr s0, [r2] */
    s5 = *(float *)(r2 + (4)); /* 0x24460: vldr s5, [r2, #4] */
    s2 = *(float *)(r0 + (4)); /* 0x24464: vldr s2, [r0, #4] */
    s0 = (s16 * s0); /* 0x24468: vmul.f32 s0, s16, s0 */
    lr = (uintptr_t)((const uint8_t *)output_filter_coefficients + 12); /* 0x2446c: ldr.w lr, [pc, #0x64] */
    r1 = r0 + (0xc); /* 0x24470: add.w r1, r0, #0xc */
    r3 = (uintptr_t)((uint8_t *)state + 68); /* 0x24474: ldr r3, [pc, #0x60] */
    s3 = 0x1.99999a0000000p-1f; /* 0x24476: vldr s3, [pc, #100] */
    s0 = s0 + (s2 * s5); /* 0x2447a: vmla.f32 s0, s2, s5 */
    s9 = *(float *)(r2 + (8)); /* 0x2447e: vldr s9, [r2, #8] */
    s8 = *(float *)(r0 + (8)); /* 0x24482: vldr s8, [r0, #8] */
    s4 = *(float *)(lr + (0)); /* 0x24486: vldr s4, [lr] */
    s1 = *(float *)(r1 + (4)); /* 0x2448a: vldr s1, [r1, #4] */
    s7 = *(float *)(lr + (4)); /* 0x2448e: vldr s7, [lr, #4] */
    s6 = *(float *)(r1 + (8)); /* 0x24492: vldr s6, [r1, #8] */
    r4 = r3 - (0x10); /* 0x24496: sub.w r4, r3, #0x10 */
    r12 = r3 + (0x8); /* 0x2449a: add.w r12, r3, #0x8 */
    r6 = r3 - (0x8); /* 0x2449e: sub.w r6, r3, #0x8 */
    goto L244e0; /* 0x244a2: b 0x244e0 */
L244e0: s0 = s0 + (s8 * s9); /* 0x244e0: vmla.f32 s0, s8, s9 */
    s0 = s0 - (s1 * s4); /* 0x244e4: vmls.f32 s0, s1, s4 */
    s0 = s0 - (s6 * s7); /* 0x244e8: vmls.f32 s0, s6, s7 */
    *(float *)(r1 + (0)) = s0; /* 0x244ec: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s2; /* 0x244f0: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s16; /* 0x244f4: vstr s16, [r0, #4] */
    *(float *)(r1 + (8)) = s1; /* 0x244f8: vstr s1, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x244fc: vstr s0, [r1, #4] */
    *(float *)(r3 + (0)) = s0; /* 0x24500: vstr s0, [r3] */
    s1 = *(float *)(r4 + (0)); /* 0x24504: vldr s1, [r4] */
    s7 = *(float *)(r4 + (4)); /* 0x24508: vldr s7, [r4, #4] */
    s6 = *(float *)(r3 + (4)); /* 0x2450c: vldr s6, [r3, #4] */
    s1 = (s0 * s1); /* 0x24510: vmul.f32 s1, s0, s1 */
    s2 = *(float *)(r12 + (4)); /* 0x24514: vldr s2, [r12, #4] */
    s5 = *(float *)(r6 + (4)); /* 0x24518: vldr s5, [r6, #4] */
    s4 = *(float *)(r6 + (0)); /* 0x2451c: vldr s4, [r6] */
    s1 = s1 + (s6 * s7); /* 0x24520: vmla.f32 s1, s6, s7 */
    s1 = s1 - (s2 * s5); /* 0x24524: vmls.f32 s1, s2, s5 */
    s2 = (s1 / s4); /* 0x24528: vdiv.f32 s2, s1, s4 */
    *(float *)(r12 + (0)) = s2; /* 0x2452c: vstr s2, [r12] */
    s1 = (s2 * s18); /* 0x24530: vmul.f32 s1, s2, s18 */
    *(float *)(r3 + (4)) = s0; /* 0x24534: vstr s0, [r3, #4] */
    *(float *)(r12 + (4)) = s2; /* 0x24538: vstr s2, [r12, #4] */
    s0 = (s1 * s3); /* 0x2453c: vmul.f32 s0, s1, s3 */
    *(float *)(r8 + (0)) = s0; /* 0x24540: vstr s0, [r8] */
    *(float *)(r8 + (4)) = s0; /* 0x24544: vstr s0, [r8, #4] */
L24548: flags_add(r7, 0x2, &n, &z, &c, &v); r7 = r7 + (0x2); /* 0x24548: adds r7, r7, #0x2 */
    flags_sub(r7, r9, &n, &z, &c, &v); /* 0x2454a: cmp r7, r9 */
    if (n != v) { goto L23d20; } /* 0x2454c: blt.w 0x23d20 */
    ; /* 0x24552: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x24556: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
