/* C transcription of PreciseAttack. Stock FX1 SHA-256: 21459f919dce371115d08d755ce1a661e0da4e80a80f3051b07d4c010202a6d5 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[268];

#include "precise_attack_math.h"
static const float gain_curve[] = {
    0x0.0p+0f, 0x1.8476f20000000p-3f, 0x1.de44fa0000000p-3f, 0x1.0e0f3c0000000p-2f,
    0x1.2669060000000p-2f, 0x1.3ac9b00000000p-2f, 0x1.4c7e280000000p-2f, 0x1.5c38b00000000p-2f,
    0x1.6a747e0000000p-2f, 0x1.777d960000000p-2f, 0x1.838da40000000p-2f, 0x1.8ecbfc0000000p-2f,
    0x1.9958100000000p-2f, 0x1.a3497c0000000p-2f, 0x1.acb7d40000000p-2f, 0x1.b5b0360000000p-2f,
    0x1.be3d1c0000000p-2f, 0x1.c66e440000000p-2f, 0x1.ce4b880000000p-2f, 0x1.d5da280000000p-2f,
    0x1.dd22000000000p-2f, 0x1.e42aee0000000p-2f, 0x1.eafa300000000p-2f, 0x1.f192640000000p-2f,
    0x1.f7f62c0000000p-2f, 0x1.fe2ac40000000p-2f, 0x1.021ab40000000p-1f, 0x1.050b100000000p-1f,
    0x1.07e7c00000000p-1f, 0x1.0ab3680000000p-1f, 0x1.0d6cb60000000p-1f, 0x1.1017980000000p-1f,
    0x1.12b1700000000p-1f, 0x1.153e2e0000000p-1f, 0x1.17bc800000000p-1f, 0x1.1a2db60000000p-1f,
    0x1.1c93200000000p-1f, 0x1.1eecc00000000p-1f, 0x1.213a920000000p-1f, 0x1.237dea0000000p-1f,
    0x1.25b6c40000000p-1f, 0x1.27e5220000000p-1f, 0x1.2a0ba20000000p-1f, 0x1.2c27a60000000p-1f,
    0x1.2e3bce0000000p-1f, 0x1.3046c80000000p-1f, 0x1.3249e40000000p-1f, 0x1.3445240000000p-1f,
    0x1.3639d60000000p-1f, 0x1.3826aa0000000p-1f, 0x1.3a0ba20000000p-1f, 0x1.3beb5c0000000p-1f,
    0x1.3dc3380000000p-1f, 0x1.3f95d40000000p-1f, 0x1.4161e40000000p-1f, 0x1.4328b60000000p-1f,
    0x1.44e8fc0000000p-1f, 0x1.46a4000000000p-1f, 0x1.48587a0000000p-1f, 0x1.4a09020000000p-1f,
    0x1.4bb44e0000000p-1f, 0x1.4d5a5c0000000p-1f, 0x1.4efb2a0000000p-1f, 0x1.50980c0000000p-1f,
    0x1.522fae0000000p-1f, 0x1.53c3620000000p-1f, 0x1.5553260000000p-1f, 0x1.56ddac0000000p-1f,
    0x1.5865940000000p-1f, 0x1.59e83e0000000p-1f, 0x1.5b66fa0000000p-1f, 0x1.5ce3160000000p-1f,
    0x1.5e59f20000000p-1f, 0x1.5fce320000000p-1f, 0x1.613e820000000p-1f, 0x1.62aae20000000p-1f,
    0x1.6414a40000000p-1f, 0x1.657a780000000p-1f, 0x1.66ddac0000000p-1f, 0x1.683e420000000p-1f,
    0x1.699aea0000000p-1f, 0x1.6af3a20000000p-1f, 0x1.6c4b0a0000000p-1f, 0x1.6d9e840000000p-1f,
    0x1.6eef5e0000000p-1f, 0x1.703d9a0000000p-1f, 0x1.7189380000000p-1f, 0x1.72d0e60000000p-1f,
    0x1.7417440000000p-1f, 0x1.755b040000000p-1f, 0x1.769c240000000p-1f, 0x1.77daa40000000p-1f,
    0x1.7916880000000p-1f, 0x1.7a4fca0000000p-1f, 0x1.7b866e0000000p-1f, 0x1.7cbbc20000000p-1f,
    0x1.7dee780000000p-1f, 0x1.7f1e8e0000000p-1f, 0x1.804d560000000p-1f, 0x1.81797c0000000p-1f,
    0x1.82a3060000000p-1f, 0x1.83cb3e0000000p-1f, 0x1.84f0d80000000p-1f, 0x1.8615220000000p-1f,
    0x1.8736ce0000000p-1f, 0x1.88572a0000000p-1f, 0x1.8974e60000000p-1f, 0x1.8a91540000000p-1f,
    0x1.8bab220000000p-1f, 0x1.8cc3a00000000p-1f, 0x1.8ddace0000000p-1f, 0x1.8eef5e0000000p-1f,
    0x1.9002a00000000p-1f, 0x1.9114900000000p-1f, 0x1.9223e20000000p-1f, 0x1.9331e40000000p-1f,
    0x1.943e960000000p-1f, 0x1.9548aa0000000p-1f, 0x1.9652be0000000p-1f, 0x1.975a320000000p-1f,
    0x1.9860560000000p-1f, 0x1.99652c0000000p-1f, 0x1.9a67620000000p-1f, 0x1.9b69980000000p-1f,
    0x1.9c69300000000p-1f, 0x1.9d68c60000000p-1f, 0x1.9e65be0000000p-1f, 0x1.9f61680000000p-1f,
    0x1.a05bc00000000p-1f, 0x1.a154ca0000000p-1f, 0x1.a24c840000000p-1f, 0x1.a342ee0000000p-1f,
    0x1.a438080000000p-1f, 0x1.a52bd40000000p-1f, 0x1.a61e500000000p-1f, 0x1.a710cc0000000p-1f,
    0x1.a800a80000000p-1f, 0x1.a8ef340000000p-1f, 0x1.a9dc720000000p-1f, 0x1.aac9b00000000p-1f,
    0x1.abb44e0000000p-1f, 0x1.ac9eec0000000p-1f, 0x1.ad86ec0000000p-1f, 0x1.ae6eec0000000p-1f,
    0x1.af559c0000000p-1f, 0x1.b03afc0000000p-1f, 0x1.b11f0c0000000p-1f, 0x1.b2031c0000000p-1f,
    0x1.b2e48e0000000p-1f, 0x1.b3c6000000000p-1f, 0x1.b4a6220000000p-1f, 0x1.b584f40000000p-1f,
    0x1.b663c80000000p-1f, 0x1.b73ffa0000000p-1f, 0x1.b81c2e0000000p-1f, 0x1.b8f7120000000p-1f,
    0x1.b9d0a60000000p-1f, 0x1.baaa3a0000000p-1f, 0x1.bb82800000000p-1f, 0x1.bc59740000000p-1f,
    0x1.bd2f1a0000000p-1f, 0x1.be04c00000000p-1f, 0x1.bed9160000000p-1f, 0x1.bfac1e0000000p-1f,
    0x1.c07f240000000p-1f, 0x1.c150da0000000p-1f, 0x1.c221420000000p-1f, 0x1.c2f1aa0000000p-1f,
    0x1.c3bf720000000p-1f, 0x1.c48e8a0000000p-1f, 0x1.c55b040000000p-1f, 0x1.c6277c0000000p-1f,
    0x1.c6f2a60000000p-1f, 0x1.c7bdd00000000p-1f, 0x1.c887a80000000p-1f, 0x1.c951820000000p-1f,
    0x1.ca18be0000000p-1f, 0x1.cae1480000000p-1f, 0x1.cba7320000000p-1f, 0x1.cc6d1e0000000p-1f,
    0x1.cd330a0000000p-1f, 0x1.cdf7a40000000p-1f, 0x1.cebaf20000000p-1f, 0x1.cf7cee0000000p-1f,
    0x1.d0403a0000000p-1f, 0x1.d100e60000000p-1f, 0x1.d1c1940000000p-1f, 0x1.d282400000000p-1f,
    0x1.d3419e0000000p-1f, 0x1.d3ffac0000000p-1f, 0x1.d4bdba0000000p-1f, 0x1.d57a780000000p-1f,
    0x1.d637360000000p-1f, 0x1.d6f2a60000000p-1f, 0x1.d7ae140000000p-1f, 0x1.d868340000000p-1f,
    0x1.d922540000000p-1f, 0x1.d9db220000000p-1f, 0x1.da92a40000000p-1f, 0x1.db4b720000000p-1f,
    0x1.dc01a40000000p-1f, 0x1.dcb9240000000p-1f, 0x1.dd6e040000000p-1f, 0x1.de24360000000p-1f,
    0x1.ded7c60000000p-1f, 0x1.df8ca80000000p-1f, 0x1.e03eea0000000p-1f, 0x1.e0f27c0000000p-1f,
    0x1.e1a4be0000000p-1f, 0x1.e255b00000000p-1f, 0x1.e306a20000000p-1f, 0x1.e3b7960000000p-1f,
    0x1.e467380000000p-1f, 0x1.e516dc0000000p-1f, 0x1.e5c52e0000000p-1f, 0x1.e673820000000p-1f,
    0x1.e720860000000p-1f, 0x1.e7cd8a0000000p-1f, 0x1.e8793e0000000p-1f, 0x1.e924f20000000p-1f,
    0x1.e9d0a60000000p-1f, 0x1.ea7b0c0000000p-1f, 0x1.eb25700000000p-1f, 0x1.ebcfd40000000p-1f,
    0x1.ec78ea0000000p-1f, 0x1.ed20b00000000p-1f, 0x1.edc8760000000p-1f, 0x1.ee703a0000000p-1f,
    0x1.ef18000000000p-1f, 0x1.efbe760000000p-1f, 0x1.f0639e0000000p-1f, 0x1.f10a140000000p-1f,
    0x1.f1af3a0000000p-1f, 0x1.f253120000000p-1f, 0x1.f2f6e80000000p-1f, 0x1.f39ac00000000p-1f,
    0x1.f43d460000000p-1f, 0x1.f4dfce0000000p-1f, 0x1.f582560000000p-1f, 0x1.f6238e0000000p-1f,
    0x1.f6c4c60000000p-1f, 0x1.f765fe0000000p-1f, 0x1.f805e60000000p-1f, 0x1.f8a5ce0000000p-1f,
    0x1.f944680000000p-1f, 0x1.f9e4500000000p-1f, 0x1.fa81980000000p-1f, 0x1.fb20320000000p-1f,
    0x1.fbbd7c0000000p-1f, 0x1.fc5ac40000000p-1f, 0x1.fcf6be0000000p-1f, 0x1.fd92b80000000p-1f,
    0x1.fe2eb20000000p-1f, 0x1.fecaac0000000p-1f, 0x1.ff65560000000p-1f, 0x1.0000000000000p+0f,
};
static const float tone_curve[] = {
    0x0.0p+0f, 0x1.52a8440000000p-6f, 0x1.13165e0000000p-5f, 0x1.6d5cfa0000000p-5f,
    0x1.bedfa40000000p-5f, 0x1.053e2e0000000p-4f, 0x1.28cbd20000000p-4f, 0x1.4aa10e0000000p-4f,
    0x1.6b074a0000000p-4f, 0x1.8a32f40000000p-4f, 0x1.a862f60000000p-4f, 0x1.c5ac480000000p-4f,
    0x1.e223e20000000p-4f, 0x1.fdf3b60000000p-4f, 0x1.0c8de20000000p-3f, 0x1.19d8840000000p-3f,
    0x1.26defc0000000p-3f, 0x1.33a68c0000000p-3f, 0x1.40346e0000000p-3f, 0x1.4c8de20000000p-3f,
    0x1.58b8280000000p-3f, 0x1.64b33e0000000p-3f, 0x1.707f240000000p-3f, 0x1.7c26560000000p-3f,
    0x1.87a3980000000p-3f, 0x1.92fc260000000p-3f, 0x1.9e35400000000p-3f, 0x1.a94ee40000000p-3f,
    0x1.b443d40000000p-3f, 0x1.bf1e8e0000000p-3f, 0x1.c9d9d40000000p-3f, 0x1.d47ae20000000p-3f,
    0x1.df01b80000000p-3f, 0x1.e973960000000p-3f, 0x1.f3c6000000000p-3f, 0x1.fe08ae0000000p-3f,
    0x1.0415f40000000p-2f, 0x1.091fb40000000p-2f, 0x1.0e1ef80000000p-2f, 0x1.1313be0000000p-2f,
    0x1.1800a80000000p-2f, 0x1.1ce0760000000p-2f, 0x1.21bb060000000p-2f, 0x1.268b1a0000000p-2f,
    0x1.2b50b00000000p-2f, 0x1.30110a0000000p-2f, 0x1.34c6e60000000p-2f, 0x1.3974e60000000p-2f,
    0x1.3e1da80000000p-2f, 0x1.42be8c0000000p-2f, 0x1.4754f40000000p-2f, 0x1.4be8bc0000000p-2f,
    0x1.5072080000000p-2f, 0x1.54f6160000000p-2f, 0x1.5974e60000000p-2f, 0x1.5debda0000000p-2f,
    0x1.625d8e0000000p-2f, 0x1.66c7640000000p-2f, 0x1.6b2bfe0000000p-2f, 0x1.6f8b580000000p-2f,
    0x1.73e5760000000p-2f, 0x1.783a540000000p-2f, 0x1.7c87540000000p-2f, 0x1.80d1b80000000p-2f,
    0x1.85143c0000000p-2f, 0x1.8954220000000p-2f, 0x1.8d8eca0000000p-2f, 0x1.91c4320000000p-2f,
    0x1.95f45e0000000p-2f, 0x1.9a1f4c0000000p-2f, 0x1.9e44fa0000000p-2f, 0x1.a2680a0000000p-2f,
    0x1.a685dc0000000p-2f, 0x1.aa9e6e0000000p-2f, 0x1.aeb4640000000p-2f, 0x1.b2c51a0000000p-2f,
    0x1.b6d3300000000p-2f, 0x1.bad96a0000000p-2f, 0x1.bedfa40000000p-2f, 0x1.c2e0a00000000p-2f,
    0x1.c6dc5e0000000p-2f, 0x1.cad57c0000000p-2f, 0x1.cecbfc0000000p-2f, 0x1.d2bd3c0000000p-2f,
    0x1.d6a9400000000p-2f, 0x1.da95420000000p-2f, 0x1.de7c060000000p-2f, 0x1.e25d8e0000000p-2f,
    0x1.e63f140000000p-2f, 0x1.ea1b5c0000000p-2f, 0x1.edf5060000000p-2f, 0x1.f1c9700000000p-2f,
    0x1.f59ddc0000000p-2f, 0x1.f96d0a0000000p-2f, 0x1.fd39960000000p-2f, 0x1.0080740000000p-1f,
    0x1.02641c0000000p-1f, 0x1.0445240000000p-1f, 0x1.06262c0000000p-1f, 0x1.0804960000000p-1f,
    0x1.09e1b00000000p-1f, 0x1.0bbd7c0000000p-1f, 0x1.0d97f60000000p-1f, 0x1.0f71220000000p-1f,
    0x1.1147ae0000000p-1f, 0x1.131e3a0000000p-1f, 0x1.14f3780000000p-1f, 0x1.16c7640000000p-1f,
    0x1.1898b20000000p-1f, 0x1.1a6a020000000p-1f, 0x1.1c3a000000000p-1f, 0x1.1e08ae0000000p-1f,
    0x1.1fd4c00000000p-1f, 0x1.21a0d00000000p-1f, 0x1.236b900000000p-1f, 0x1.2535000000000p-1f,
    0x1.26fd220000000p-1f, 0x1.28c5440000000p-1f, 0x1.2a8ac60000000p-1f, 0x1.2c4ef80000000p-1f,
    0x1.2e132c0000000p-1f, 0x1.2fd60e0000000p-1f, 0x1.3197a20000000p-1f, 0x1.3357e60000000p-1f,
    0x1.3516dc0000000p-1f, 0x1.36d4800000000p-1f, 0x1.3892260000000p-1f, 0x1.3a4e7a0000000p-1f,
    0x1.3c09800000000p-1f, 0x1.3dc3380000000p-1f, 0x1.3f7b9e0000000p-1f, 0x1.4134040000000p-1f,
    0x1.42eb1c0000000p-1f, 0x1.44a0e40000000p-1f, 0x1.46555c0000000p-1f, 0x1.4809d40000000p-1f,
    0x1.49bbae0000000p-1f, 0x1.4b6ed60000000p-1f, 0x1.4d1f600000000p-1f, 0x1.4ecfea0000000p-1f,
    0x1.507f240000000p-1f, 0x1.522d0e0000000p-1f, 0x1.53d9aa0000000p-1f, 0x1.5586440000000p-1f,
    0x1.5731900000000p-1f, 0x1.58dcdc0000000p-1f, 0x1.5a86d80000000p-1f, 0x1.5c2f840000000p-1f,
    0x1.5dd8300000000p-1f, 0x1.5f7e3e0000000p-1f, 0x1.61259a0000000p-1f, 0x1.62ca580000000p-1f,
    0x1.646f160000000p-1f, 0x1.6612840000000p-1f, 0x1.67b5f20000000p-1f, 0x1.6958100000000p-1f,
    0x1.6af8e00000000p-1f, 0x1.6c99ae0000000p-1f, 0x1.6e392e0000000p-1f, 0x1.6fd8ae0000000p-1f,
    0x1.7176de0000000p-1f, 0x1.7313be0000000p-1f, 0x1.74b09e0000000p-1f, 0x1.764d800000000p-1f,
    0x1.77e7c00000000p-1f, 0x1.7982020000000p-1f, 0x1.7b1c440000000p-1f, 0x1.7cb5360000000p-1f,
    0x1.7e4cd80000000p-1f, 0x1.7fe47a0000000p-1f, 0x1.817acc0000000p-1f, 0x1.8311200000000p-1f,
    0x1.84a6220000000p-1f, 0x1.863b260000000p-1f, 0x1.87ceda0000000p-1f, 0x1.89628c0000000p-1f,
    0x1.8af4f00000000p-1f, 0x1.8c86060000000p-1f, 0x1.8e171a0000000p-1f, 0x1.8fa82e0000000p-1f,
    0x1.9137f40000000p-1f, 0x1.92c66a0000000p-1f, 0x1.9454de0000000p-1f, 0x1.95e3540000000p-1f,
    0x1.97707a0000000p-1f, 0x1.98fc500000000p-1f, 0x1.9a88260000000p-1f, 0x1.9c13fe0000000p-1f,
    0x1.9d9e840000000p-1f, 0x1.9f27bc0000000p-1f, 0x1.a0b0f20000000p-1f, 0x1.a23a2a0000000p-1f,
    0x1.a3c2120000000p-1f, 0x1.a549fa0000000p-1f, 0x1.a6d0920000000p-1f, 0x1.a8572a0000000p-1f,
    0x1.a9dc720000000p-1f, 0x1.ab61bc0000000p-1f, 0x1.ace5b40000000p-1f, 0x1.ae69ae0000000p-1f,
    0x1.afeda60000000p-1f, 0x1.b170500000000p-1f, 0x1.b2f1aa0000000p-1f, 0x1.b474540000000p-1f,
    0x1.b5f45e0000000p-1f, 0x1.b775b80000000p-1f, 0x1.b8f4740000000p-1f, 0x1.ba747e0000000p-1f,
    0x1.bbf3380000000p-1f, 0x1.bd71f40000000p-1f, 0x1.beef5e0000000p-1f, 0x1.c06b7a0000000p-1f,
    0x1.c1e8e60000000p-1f, 0x1.c365020000000p-1f, 0x1.c4dfce0000000p-1f, 0x1.c65a9a0000000p-1f,
    0x1.c7d5660000000p-1f, 0x1.c94ee40000000p-1f, 0x1.cac8600000000p-1f, 0x1.cc41de0000000p-1f,
    0x1.cdba0a0000000p-1f, 0x1.cf32380000000p-1f, 0x1.d0a9160000000p-1f, 0x1.d21ff20000000p-1f,
    0x1.d396d00000000p-1f, 0x1.d50c5e0000000p-1f, 0x1.d681ec0000000p-1f, 0x1.d7f62c0000000p-1f,
    0x1.d96a6a0000000p-1f, 0x1.dadea80000000p-1f, 0x1.dc51980000000p-1f, 0x1.ddc4860000000p-1f,
    0x1.df37760000000p-1f, 0x1.e0a9160000000p-1f, 0x1.e21ab40000000p-1f, 0x1.e38b040000000p-1f,
    0x1.e4fca40000000p-1f, 0x1.e66ba40000000p-1f, 0x1.e7dbf40000000p-1f, 0x1.e94af40000000p-1f,
    0x1.eab9f60000000p-1f, 0x1.ec27a60000000p-1f, 0x1.ed95580000000p-1f, 0x1.ef03080000000p-1f,
    0x1.f06f6a0000000p-1f, 0x1.f1dbca0000000p-1f, 0x1.f3482c0000000p-1f, 0x1.f4b33e0000000p-1f,
    0x1.f61e500000000p-1f, 0x1.f789620000000p-1f, 0x1.f8f3240000000p-1f, 0x1.fa5ce60000000p-1f,
    0x1.fbc6a80000000p-1f, 0x1.fd2f1a0000000p-1f, 0x1.fe978e0000000p-1f, 0x1.0000000000000p+0f,
};
static const float control_scale[] = {
    0x1.0101020000000p-8f,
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

static void update_attack_filters(void)
{
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r3 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x260e0: ldr r2, [pc, #0x31c] */
    s2 = 0x1.0142c40000000p-1f; /* 0x260e2: vldr s2, [pc, #800] */
    r3 = r2; /* 0x260e6: mov r3, r2 */
    r0 = (uintptr_t)((uint8_t *)state + 212); /* 0x260e8: ldr r0, [pc, #0x31c] */
    s1 = *(float *)(r2 + (28)); /* 0x260ea: vldr s1, [r2, #28] */
    s3 = *(float *)(r3 + (4)); /* 0x260ee: vldr s3, [r3, #4] */
    s0 = *(float *)(r2 + (4)); /* 0x260f2: vldr s0, [r2, #4] */
    fn = (s1 < 0.0f); fz = (s1 == 0.0f); fv = (s1 != s1 || 0.0f != 0.0f); fc = !fn; /* 0x260f6: vcmpe.f32 s1, #0 */
    s2 = (s3 + s2); /* 0x260fa: vadd.f32 s2, s3, s2 */
    r1 = r0 + (0x10); /* 0x260fe: add.w r1, r0, #0x10 */
    n = fn; z = fz; c = fc; v = fv; /* 0x26102: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L2617e; } /* 0x26106: bne 0x2617e */
    s15 = 0x1.d88ffa0000000p+7f; /* 0x26108: vldr s15, [pc, #768] */
    s1 = 0x1.4d48560000000p+2f; /* 0x2610c: vldr s1, [pc, #768] */
    s14 = 0x1.d4a9380000000p+7f; /* 0x26110: vldr s14, [pc, #768] */
    s6 = 0x1.49552a0000000p+2f; /* 0x26114: vldr s6, [pc, #768] */
    s13 = 0x1.e6c6540000000p-1f; /* 0x26118: vldr s13, [pc, #768] */
    s8 = 0x1.c23ae60000000p-2f; /* 0x2611c: vldr s8, [pc, #768] */
    s12 = -0x1.dc76bc0000000p+7f; /* 0x26120: vldr s12, [pc, #768] */
    s3 = 0x1.4e538e0000000p+2f; /* 0x26124: vldr s3, [pc, #768] */
    s11 = -0x1.d0c2760000000p+7f; /* 0x26128: vldr s11, [pc, #768] */
    s4 = 0x1.4849ec0000000p+2f; /* 0x2612c: vldr s4, [pc, #768] */
    s10 = -0x1.79ae140000000p+1f; /* 0x26130: vldr s10, [pc, #768] */
    s5 = 0x1.0909e20000000p-1f; /* 0x26134: vldr s5, [pc, #768] */
    s9 = 0x1.735faa0000000p+1f; /* 0x26138: vldr s9, [pc, #768] */
    s7 = 0x1.b291b20000000p-2f; /* 0x2613c: vldr s7, [pc, #768] */
    s1 = s1 + (s0 * s15); /* 0x26140: vmla.f32 s1, s0, s15 */
    s3 = -s3 + (s0 * s12); /* 0x26144: vnmls.f32 s3, s0, s12 */
    s4 = -s4 + (s0 * s11); /* 0x26148: vnmls.f32 s4, s0, s11 */
    s6 = s6 + (s0 * s14); /* 0x2614c: vmla.f32 s6, s0, s14 */
    s5 = -s5 + (s0 * s10); /* 0x26150: vnmls.f32 s5, s0, s10 */
    *(float *)(r0 + (0)) = s1; /* 0x26154: vstr s1, [r0] */
    s7 = -s7 + (s0 * s9); /* 0x26158: vnmls.f32 s7, s0, s9 */
    *(float *)(r0 + (4)) = s3; /* 0x2615c: vstr s3, [r0, #4] */
    s8 = s8 - (s0 * s13); /* 0x26160: vmls.f32 s8, s0, s13 */
    *(float *)(r0 + (8)) = s4; /* 0x26164: vstr s4, [r0, #8] */
    *(float *)(r0 + (12)) = s6; /* 0x26168: vstr s6, [r0, #12] */
    *(float *)(r1 + (0)) = s2; /* 0x2616c: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x26170: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x26174: vstr s7, [r1, #8] */
    *(float *)(r1 + (12)) = s8; /* 0x26178: vstr s8, [r1, #12] */
    return; /* 0x2617c: bx lr */
L2617e: r2 = to_bits(s1); /* 0x2617e: vmov r2, s1 */
    flags_sub(r2, 0x3f800000, &n, &z, &c, &v); /* 0x26182: cmp.w r2, #0x3f800000 */
    if (z) { goto L26284; } /* 0x26186: beq 0x26284 */
    r2 = to_bits(s1); /* 0x26188: vmov r2, s1 */
    flags_sub(r2, 0x40000000, &n, &z, &c, &v); /* 0x2618c: cmp.w r2, #0x40000000 */
    if (z) { goto L26286; } /* 0x26190: beq 0x26286 */
    r2 = to_bits(s1); /* 0x26192: vmov r2, s1 */
    r3 = r2 - (0x40000000); /* 0x26196: sub.w r3, r2, #0x40000000 */
    flags_sub(r3, 0x400000, &n, &z, &c, &v); r3 = r3 - (0x400000); /* 0x2619a: subs.w r3, r3, #0x400000 */
    if (z) { goto L26222; } /* 0x2619e: beq 0x26222 */
    r2 = to_bits(s1); /* 0x261a0: vmov r2, s1 */
    flags_sub(r2, 0x40800000, &n, &z, &c, &v); /* 0x261a4: cmp.w r2, #0x40800000 */
    if (z) { goto L26288; } /* 0x261a8: beq 0x26288 */
    s15 = 0x1.5fbcba0000000p+7f; /* 0x261aa: vldr s15, [pc, #664] */
    s1 = 0x1.ffe8ac0000000p+1f; /* 0x261ae: vldr s1, [pc, #664] */
    s14 = 0x1.5cd66c0000000p+7f; /* 0x261b2: vldr s14, [pc, #664] */
    s4 = 0x1.da5c2e0000000p+1f; /* 0x261b6: vldr s4, [pc, #664] */
    s13 = 0x1.cd3dd00000000p-2f; /* 0x261ba: vldr s13, [pc, #664] */
    s7 = 0x1.aa9d200000000p-3f; /* 0x261be: vldr s7, [pc, #664] */
    s12 = -0x1.62a3060000000p+7f; /* 0x261c2: vldr s12, [pc, #664] */
    s8 = 0x1.e1c87e0000000p+1f; /* 0x261c6: vldr s8, [pc, #664] */
    s11 = -0x1.59f0200000000p+7f; /* 0x261ca: vldr s11, [pc, #664] */
    s6 = 0x1.f87c5a0000000p+1f; /* 0x261ce: vldr s6, [pc, #664] */
    s10 = -0x1.397f060000000p+1f; /* 0x261d2: vldr s10, [pc, #664] */
    s3 = 0x1.1013c40000000p-2f; /* 0x261d6: vldr s3, [pc, #664] */
    s9 = 0x1.e64d800000000p+0f; /* 0x261da: vldr s9, [pc, #664] */
    s5 = 0x1.c6860a0000000p-2f; /* 0x261de: vldr s5, [pc, #664] */
    s1 = s1 + (s0 * s15); /* 0x261e2: vmla.f32 s1, s0, s15 */
    s8 = -s8 + (s0 * s12); /* 0x261e6: vnmls.f32 s8, s0, s12 */
    s6 = -s6 + (s0 * s11); /* 0x261ea: vnmls.f32 s6, s0, s11 */
    s4 = s4 + (s0 * s14); /* 0x261ee: vmla.f32 s4, s0, s14 */
    s3 = -s3 + (s0 * s10); /* 0x261f2: vnmls.f32 s3, s0, s10 */
    *(float *)(r0 + (0)) = s1; /* 0x261f6: vstr s1, [r0] */
    s5 = -s5 + (s0 * s9); /* 0x261fa: vnmls.f32 s5, s0, s9 */
    *(float *)(r0 + (4)) = s8; /* 0x261fe: vstr s8, [r0, #4] */
    s7 = s7 - (s0 * s13); /* 0x26202: vmls.f32 s7, s0, s13 */
    *(float *)(r0 + (8)) = s6; /* 0x26206: vstr s6, [r0, #8] */
    *(float *)(r0 + (12)) = s4; /* 0x2620a: vstr s4, [r0, #12] */
    *(float *)(r1 + (0)) = s2; /* 0x2620e: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s3; /* 0x26212: vstr s3, [r1, #4] */
    *(float *)(r1 + (8)) = s5; /* 0x26216: vstr s5, [r1, #8] */
    ; /* 0x2621a: nop  */
L2621c: *(float *)(r1 + (12)) = s7; /* 0x2621c: vstr s7, [r1, #12] */
    return; /* 0x26220: bx lr */
L26222: s15 = 0x1.9f0b860000000p+7f; /* 0x26222: vldr s15, [pc, #600] */
    s1 = 0x1.2878b40000000p+2f; /* 0x26226: vldr s1, [pc, #600] */
    s14 = 0x1.9b9ee00000000p+7f; /* 0x2622a: vldr s14, [pc, #600] */
    s4 = 0x1.1d76ee0000000p+2f; /* 0x2622e: vldr s4, [pc, #600] */
    s13 = 0x1.6cd5fc0000000p-1f; /* 0x26232: vldr s13, [pc, #600] */
    s7 = 0x1.5172200000000p-2f; /* 0x26236: vldr s7, [pc, #600] */
    s12 = -0x1.a278380000000p+7f; /* 0x2623a: vldr s12, [pc, #600] */
    s3 = 0x1.21d9120000000p+2f; /* 0x2623e: vldr s3, [pc, #600] */
    s11 = -0x1.98322e0000000p+7f; /* 0x26242: vldr s11, [pc, #600] */
    s8 = 0x1.2416900000000p+2f; /* 0x26246: vldr s8, [pc, #600] */
    s10 = -0x1.5b204a0000000p+1f; /* 0x2624a: vldr s10, [pc, #600] */
    s5 = 0x1.9742780000000p-2f; /* 0x2624e: vldr s5, [pc, #600] */
    s9 = 0x1.3655ca0000000p+1f; /* 0x26252: vldr s9, [pc, #600] */
    s6 = 0x1.bc11720000000p-2f; /* 0x26256: vldr s6, [pc, #600] */
    s1 = s1 + (s0 * s15); /* 0x2625a: vmla.f32 s1, s0, s15 */
    s3 = -s3 + (s0 * s12); /* 0x2625e: vnmls.f32 s3, s0, s12 */
    s8 = -s8 + (s0 * s11); /* 0x26262: vnmls.f32 s8, s0, s11 */
    s4 = s4 + (s0 * s14); /* 0x26266: vmla.f32 s4, s0, s14 */
    s7 = s7 - (s0 * s13); /* 0x2626a: vmls.f32 s7, s0, s13 */
    s5 = -s5 + (s0 * s10); /* 0x2626e: vnmls.f32 s5, s0, s10 */
    s6 = -s6 + (s0 * s9); /* 0x26272: vnmls.f32 s6, s0, s9 */
    *(float *)(r0 + (0)) = s1; /* 0x26276: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x2627a: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s8; /* 0x2627e: vstr s8, [r0, #8] */
    goto L2628a; /* 0x26282: b 0x2628a */
L26284: goto L2629c; /* 0x26284: b 0x2629c */
L26286: goto L26312; /* 0x26286: b 0x26312 */
L26288: goto L26388; /* 0x26288: b 0x26388 */
L2628a: *(float *)(r0 + (12)) = s4; /* 0x2628a: vstr s4, [r0, #12] */
    *(float *)(r1 + (0)) = s2; /* 0x2628e: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x26292: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s6; /* 0x26296: vstr s6, [r1, #8] */
    goto L2621c; /* 0x2629a: b 0x2621c */
L2629c: s15 = 0x1.d3e8160000000p+7f; /* 0x2629c: vldr s15, [pc, #532] */
    s3 = 0x1.4a4d840000000p+2f; /* 0x262a0: vldr s3, [pc, #532] */
    s14 = 0x1.d00b360000000p+7f; /* 0x262a4: vldr s14, [pc, #532] */
    s1 = 0x1.45c7f80000000p+2f; /* 0x262a8: vldr s1, [pc, #532] */
    s13 = 0x1.dce77a0000000p-1f; /* 0x262ac: vldr s13, [pc, #532] */
    s8 = 0x1.b919c00000000p-2f; /* 0x262b0: vldr s8, [pc, #532] */
    s12 = -0x1.d7c4ea0000000p+7f; /* 0x262b4: vldr s12, [pc, #532] */
    s4 = 0x1.4ab9dc0000000p+2f; /* 0x262b8: vldr s4, [pc, #532] */
    s11 = -0x1.cc2e560000000p+7f; /* 0x262bc: vldr s11, [pc, #532] */
    s6 = 0x1.455bc40000000p+2f; /* 0x262c0: vldr s6, [pc, #532] */
    s10 = -0x1.7734f00000000p+1f; /* 0x262c4: vldr s10, [pc, #532] */
    s5 = 0x1.04115a0000000p-1f; /* 0x262c8: vldr s5, [pc, #532] */
    s9 = 0x1.6e6ed20000000p+1f; /* 0x262cc: vldr s9, [pc, #532] */
    s7 = 0x1.b3568a0000000p-2f; /* 0x262d0: vldr s7, [pc, #532] */
    s3 = s3 + (s0 * s15); /* 0x262d4: vmla.f32 s3, s0, s15 */
    s4 = -s4 + (s0 * s12); /* 0x262d8: vnmls.f32 s4, s0, s12 */
    s6 = -s6 + (s0 * s11); /* 0x262dc: vnmls.f32 s6, s0, s11 */
    s1 = s1 + (s0 * s14); /* 0x262e0: vmla.f32 s1, s0, s14 */
    s5 = -s5 + (s0 * s10); /* 0x262e4: vnmls.f32 s5, s0, s10 */
    *(float *)(r0 + (0)) = s3; /* 0x262e8: vstr s3, [r0] */
    s7 = -s7 + (s0 * s9); /* 0x262ec: vnmls.f32 s7, s0, s9 */
    *(float *)(r0 + (4)) = s4; /* 0x262f0: vstr s4, [r0, #4] */
    s8 = s8 - (s0 * s13); /* 0x262f4: vmls.f32 s8, s0, s13 */
    *(float *)(r0 + (8)) = s6; /* 0x262f8: vstr s6, [r0, #8] */
    *(float *)(r0 + (12)) = s1; /* 0x262fc: vstr s1, [r0, #12] */
    *(float *)(r1 + (0)) = s2; /* 0x26300: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x26304: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x26308: vstr s7, [r1, #8] */
    *(float *)(r1 + (12)) = s8; /* 0x2630c: vstr s8, [r1, #12] */
    return; /* 0x26310: bx lr */
L26312: s15 = 0x1.b2d6bc0000000p+7f; /* 0x26312: vldr s15, [pc, #472] */
    s3 = 0x1.3523b80000000p+2f; /* 0x26316: vldr s3, [pc, #472] */
    s14 = 0x1.af400e0000000p+7f; /* 0x2631a: vldr s14, [pc, #472] */
    s6 = 0x1.2c8fac0000000p+2f; /* 0x2631e: vldr s6, [pc, #472] */
    s13 = 0x1.96ccac0000000p-1f; /* 0x26322: vldr s13, [pc, #472] */
    s8 = 0x1.7842520000000p-2f; /* 0x26326: vldr s8, [pc, #472] */
    s12 = -0x1.b66d6a0000000p+7f; /* 0x2632a: vldr s12, [pc, #472] */
    s5 = 0x1.3127960000000p+2f; /* 0x2632e: vldr s5, [pc, #472] */
    s11 = -0x1.aba95e0000000p+7f; /* 0x26332: vldr s11, [pc, #472] */
    s1 = 0x1.308bce0000000p+2f; /* 0x26336: vldr s1, [pc, #472] */
    s10 = -0x1.65a40e0000000p+1f; /* 0x2633a: vldr s10, [pc, #472] */
    s4 = 0x1.c186920000000p-2f; /* 0x2633e: vldr s4, [pc, #472] */
    s9 = 0x1.4b57360000000p+1f; /* 0x26342: vldr s9, [pc, #472] */
    s7 = 0x1.b8cc940000000p-2f; /* 0x26346: vldr s7, [pc, #472] */
    s3 = s3 + (s0 * s15); /* 0x2634a: vmla.f32 s3, s0, s15 */
    s5 = -s5 + (s0 * s12); /* 0x2634e: vnmls.f32 s5, s0, s12 */
    s1 = -s1 + (s0 * s11); /* 0x26352: vnmls.f32 s1, s0, s11 */
    s6 = s6 + (s0 * s14); /* 0x26356: vmla.f32 s6, s0, s14 */
    s4 = -s4 + (s0 * s10); /* 0x2635a: vnmls.f32 s4, s0, s10 */
    *(float *)(r0 + (0)) = s3; /* 0x2635e: vstr s3, [r0] */
    s7 = -s7 + (s0 * s9); /* 0x26362: vnmls.f32 s7, s0, s9 */
    *(float *)(r0 + (4)) = s5; /* 0x26366: vstr s5, [r0, #4] */
    s8 = s8 - (s0 * s13); /* 0x2636a: vmls.f32 s8, s0, s13 */
    *(float *)(r0 + (8)) = s1; /* 0x2636e: vstr s1, [r0, #8] */
    *(float *)(r0 + (12)) = s6; /* 0x26372: vstr s6, [r0, #12] */
    *(float *)(r1 + (0)) = s2; /* 0x26376: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s4; /* 0x2637a: vstr s4, [r1, #4] */
    *(float *)(r1 + (8)) = s7; /* 0x2637e: vstr s7, [r1, #8] */
    *(float *)(r1 + (12)) = s8; /* 0x26382: vstr s8, [r1, #12] */
    return; /* 0x26386: bx lr */
L26388: s15 = 0x1.82edee0000000p+7f; /* 0x26388: vldr s15, [pc, #408] */
    s7 = 0x1.167a360000000p+2f; /* 0x2638c: vldr s7, [pc, #408] */
    s14 = 0x1.7fbcee0000000p+7f; /* 0x26390: vldr s14, [pc, #408] */
    s4 = 0x1.0805580000000p+2f; /* 0x26394: vldr s4, [pc, #408] */
    s13 = 0x1.313aba0000000p-1f; /* 0x26398: vldr s13, [pc, #408] */
    s1 = 0x1.1a50780000000p-2f; /* 0x2639c: vldr s1, [pc, #408] */
    s12 = -0x1.861eec0000000p+7f; /* 0x263a0: vldr s12, [pc, #408] */
    s3 = 0x1.0c1b1a0000000p+2f; /* 0x263a4: vldr s3, [pc, #408] */
    s11 = -0x1.7c8bee0000000p+7f; /* 0x263a8: vldr s11, [pc, #408] */
    s8 = 0x1.1264740000000p+2f; /* 0x263ac: vldr s8, [pc, #408] */
    s10 = -0x1.4c30d40000000p+1f; /* 0x263b0: vldr s10, [pc, #408] */
    s5 = 0x1.5b393a0000000p-2f; /* 0x263b4: vldr s5, [pc, #408] */
    s9 = 0x1.187f800000000p+1f; /* 0x263b8: vldr s9, [pc, #408] */
    s6 = 0x1.c0b6240000000p-2f; /* 0x263bc: vldr s6, [pc, #408] */
    s7 = s7 + (s0 * s15); /* 0x263c0: vmla.f32 s7, s0, s15 */
    s3 = -s3 + (s0 * s12); /* 0x263c4: vnmls.f32 s3, s0, s12 */
    s8 = -s8 + (s0 * s11); /* 0x263c8: vnmls.f32 s8, s0, s11 */
    s4 = s4 + (s0 * s14); /* 0x263cc: vmla.f32 s4, s0, s14 */
    s5 = -s5 + (s0 * s10); /* 0x263d0: vnmls.f32 s5, s0, s10 */
    *(float *)(r0 + (0)) = s7; /* 0x263d4: vstr s7, [r0] */
    s6 = -s6 + (s0 * s9); /* 0x263d8: vnmls.f32 s6, s0, s9 */
    *(float *)(r0 + (4)) = s3; /* 0x263dc: vstr s3, [r0, #4] */
    s1 = s1 - (s0 * s13); /* 0x263e0: vmls.f32 s1, s0, s13 */
    *(float *)(r0 + (8)) = s8; /* 0x263e4: vstr s8, [r0, #8] */
    *(float *)(r0 + (12)) = s4; /* 0x263e8: vstr s4, [r0, #12] */
    *(float *)(r1 + (0)) = s2; /* 0x263ec: vstr s2, [r1] */
    *(float *)(r1 + (4)) = s5; /* 0x263f0: vstr s5, [r1, #4] */
    *(float *)(r1 + (8)) = s6; /* 0x263f4: vstr s6, [r1, #8] */
    *(float *)(r1 + (12)) = s1; /* 0x263f8: vstr s1, [r1, #12] */
    return; /* 0x263fc: bx lr */
}

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x24af8: push.w {r4, r5, r6, r7, r8, r9, r10, lr} */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x24afc: ldr r4, [pc, #0x3f8] */
    r1 = (uintptr_t)((const uint8_t *)control_scale + 0); /* 0x24afe: ldr r1, [pc, #0x3fc] */
    ; /* 0x24b00: vpush {d8, d9, d10, d11, d12} */
    r2 = *(uint16_t *)(r0 + (0)); /* 0x24b04: ldrh r2, [r0] */
    s4 = 0x1.19999a0000000p-1f; /* 0x24b06: vldr s4, [pc, #1016] */
    s3 = 0x1.3333340000000p-3f; /* 0x24b0a: vldr s3, [pc, #1016] */
    s0 = 0x0.0p+0f; /* 0x24b0e: vldr s0, [pc, #1016] */
    s1 = 0x1.99999a0000000p-4f; /* 0x24b12: vldr s1, [pc, #1016] */
    r3 = (uintptr_t)((const uint8_t *)gain_curve + 0); /* 0x24b16: ldr r3, [pc, #0x3f8] */
    r2 = r3 + (((uint32_t)r2 << 2)); /* 0x24b18: add.w r2, r3, r2, lsl #2 */
    r3 = (uintptr_t)((const uint8_t *)tone_curve + 0); /* 0x24b1c: ldr r3, [pc, #0x3f4] */
    s2 = *(float *)(r2 + (0)); /* 0x24b1e: vldr s2, [r2] */
    *(float *)(r4 + (4)) = s2; /* 0x24b22: vstr s2, [r4, #4] */
    r2 = *(uint16_t *)(r0 + (0x2)); /* 0x24b26: ldrh r2, [r0, #0x2] */
    fn = (s2 < 0.0f); fz = (s2 == 0.0f); fv = (s2 != s2 || 0.0f != 0.0f); fc = !fn; /* 0x24b28: vcmpe.f32 s2, #0 */
    r2 = r3 + (((uint32_t)r2 << 2)); /* 0x24b2c: add.w r2, r3, r2, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24b30: vmrs APSR_nzcv, fpscr */
    s2 = *(float *)(r2 + (0)); /* 0x24b34: vldr s2, [r2] */
    *(float *)(r4 + (12)) = s2; /* 0x24b38: vstr s2, [r4, #12] */
    r2 = *(uint16_t *)(r0 + (0x4)); /* 0x24b3c: ldrh r2, [r0, #0x4] */
    s5 = *(float *)(r1 + (0)); /* 0x24b3e: vldr s5, [r1] */
    s2 = from_bits(r2); /* 0x24b42: vmov s2, r2 */
    s2 = (float)to_bits(s2); /* 0x24b46: vcvt.f32.u32 s2, s2 */
    s2 = (s2 * s5); /* 0x24b4a: vmul.f32 s2, s2, s5 */
    *(float *)(r4 + (20)) = s2; /* 0x24b4e: vstr s2, [r4, #20] */
    r2 = *(uint16_t *)(r0 + (0x6)); /* 0x24b52: ldrh r2, [r0, #0x6] */
    s2 = from_bits(r2); /* 0x24b54: vmov s2, r2 */
    s2 = (float)to_bits(s2); /* 0x24b58: vcvt.f32.u32 s2, s2 */
    *(float *)(r4 + (28)) = s2; /* 0x24b5c: vstr s2, [r4, #28] */
    r0 = *(uint16_t *)(r0 + (0x8)); /* 0x24b60: ldrh r0, [r0, #0x8] */
    s2 = from_bits(r0); /* 0x24b62: vmov s2, r0 */
    s2 = (float)to_bits(s2); /* 0x24b66: vcvt.f32.u32 s2, s2 */
    s2 = (s2 * s5); /* 0x24b6a: vmul.f32 s2, s2, s5 */
    s3 = s3 + (s2 * s4); /* 0x24b6e: vmla.f32 s3, s2, s4 */
    *(float *)(r4 + (44)) = s3; /* 0x24b72: vstr s3, [r4, #44] */
    *(float *)(r4 + (32)) = s0; /* 0x24b76: vstr s0, [r4, #32] */
    *(float *)(r4 + (36)) = s0; /* 0x24b7a: vstr s0, [r4, #36] */
    ; /* 0x24b7e: it eq */
    if (z) { *(float *)(r4 + (4)) = s1; } /* 0x24b80: vstreq s1, [r4, #4] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x24b84: movs r1, #0x0 */
    s2 = 0x1.89374c0000000p-9f; /* 0x24b86: vldr s2, [pc, #912] */
    s3 = 0x1.f78d500000000p-1f; /* 0x24b8a: vldr s3, [pc, #912] */
    s4 = 0x1.ffbe760000000p-1f; /* 0x24b8e: vldr s4, [pc, #912] */
    *(float *)(r4 + (80)) = s0; /* 0x24b92: vstr s0, [r4, #80] */
    *(float *)(r4 + (84)) = s0; /* 0x24b96: vstr s0, [r4, #84] */
    *(float *)(r4 + (88)) = s0; /* 0x24b9a: vstr s0, [r4, #88] */
    *(float *)(r4 + (76)) = s0; /* 0x24b9e: vstr s0, [r4, #76] */
    *(float *)(r4 + (56)) = s2; /* 0x24ba2: vstr s2, [r4, #56] */
    r0 = (uintptr_t)((uint8_t *)state + 212); /* 0x24ba6: ldr r0, [pc, #0x37c] */
    *(float *)(r4 + (60)) = s3; /* 0x24ba8: vstr s3, [r4, #60] */
    *(float *)(r4 + (64)) = s1; /* 0x24bac: vstr s1, [r4, #64] */
    *(float *)(r4 + (68)) = s4; /* 0x24bb0: vstr s4, [r4, #68] */
    *(float *)(r4 + (72)) = s0; /* 0x24bb4: vstr s0, [r4, #72] */
    *(AliasWord *)(r0 + (0x20)) = r1; /* 0x24bb8: str r1, [r0, #0x20] */
    *(AliasWord *)(r0 + (0x24)) = r1; /* 0x24bba: str r1, [r0, #0x24] */
    *(AliasWord *)(r0 + (0x28)) = r1; /* 0x24bbc: str r1, [r0, #0x28] */
    *(AliasWord *)(r0 + (0x2c)) = r1; /* 0x24bbe: str r1, [r0, #0x2c] */
    *(AliasWord *)(r0 + (0x30)) = r1; /* 0x24bc0: str r1, [r0, #0x30] */
    *(AliasWord *)(r0 + (0x34)) = r1; /* 0x24bc2: str r1, [r0, #0x34] */
    *(AliasWord *)(r0 + (0x38)) = r1; /* 0x24bc4: str r1, [r0, #0x38] */
    *(AliasWord *)(r0 + (0x3c)) = r1; /* 0x24bc6: str r1, [r0, #0x3c] */
    *(AliasWord *)(r0 + (0x58)) = r1; /* 0x24bc8: str r1, [r0, #0x58] */
    *(AliasWord *)(r0 + (0x5c)) = r1; /* 0x24bca: str r1, [r0, #0x5c] */
    *(AliasWord *)(r0 + (0x60)) = r1; /* 0x24bcc: str r1, [r0, #0x60] */
    *(AliasWord *)(r0 + (0x64)) = r1; /* 0x24bce: str r1, [r0, #0x64] */
    *(AliasWord *)(r0 + (0x68)) = r1; /* 0x24bd0: str r1, [r0, #0x68] */
    *(AliasWord *)(r0 + (0x6c)) = r1; /* 0x24bd2: str r1, [r0, #0x6c] */
    *(AliasWord *)(r0 + (0x88)) = r1; /* 0x24bd4: str.w r1, [r0, #0x88] */
    *(AliasWord *)(r0 + (0x8c)) = r1; /* 0x24bd8: str.w r1, [r0, #0x8c] */
    *(AliasWord *)(r0 + (0x90)) = r1; /* 0x24bdc: str.w r1, [r0, #0x90] */
    *(AliasWord *)(r0 + (0x94)) = r1; /* 0x24be0: str.w r1, [r0, #0x94] */
    *(AliasWord *)(r0 + (0x98)) = r1; /* 0x24be4: str.w r1, [r0, #0x98] */
    *(AliasWord *)(r0 + (0x9c)) = r1; /* 0x24be8: str.w r1, [r0, #0x9c] */
    *(AliasWord *)(r0 + (0xac)) = r1; /* 0x24bec: str.w r1, [r0, #0xac] */
    *(AliasWord *)(r0 + (0xb0)) = r1; /* 0x24bf0: str.w r1, [r0, #0xb0] */
    *(AliasWord *)(r0 + (0xb4)) = r1; /* 0x24bf4: str.w r1, [r0, #0xb4] */
    *(AliasWord *)(r0 + (0xb8)) = r1; /* 0x24bf8: str.w r1, [r0, #0xb8] */
    *(AliasWord *)(r0 + (0xbc)) = r1; /* 0x24bfc: str.w r1, [r0, #0xbc] */
    *(AliasWord *)(r0 + (0xc0)) = r1; /* 0x24c00: str.w r1, [r0, #0xc0] */
    *(AliasWord *)(r0 + (0xd0)) = r1; /* 0x24c04: str.w r1, [r0, #0xd0] */
    *(AliasWord *)(r0 + (0xd4)) = r1; /* 0x24c08: str.w r1, [r0, #0xd4] */
    *(AliasWord *)(r0 + (0xd8)) = r1; /* 0x24c0c: str.w r1, [r0, #0xd8] */
    *(AliasWord *)(r0 + (0xdc)) = r1; /* 0x24c10: str.w r1, [r0, #0xdc] */
    *(AliasWord *)(r0 + (0xe0)) = r1; /* 0x24c14: str.w r1, [r0, #0xe0] */
    *(AliasWord *)(r0 + (0xe4)) = r1; /* 0x24c18: str.w r1, [r0, #0xe4] */
    *(AliasWord *)(r0 + (0xf4)) = r1; /* 0x24c1c: str.w r1, [r0, #0xf4] */
    *(AliasWord *)(r0 + (0xf8)) = r1; /* 0x24c20: str.w r1, [r0, #0xf8] */
    *(AliasWord *)(r0 + (0xfc)) = r1; /* 0x24c24: str.w r1, [r0, #0xfc] */
    *(AliasWord *)(r0 + (0x100)) = r1; /* 0x24c28: str.w r1, [r0, #0x100] */
    *(AliasWord *)(r0 + (0x104)) = r1; /* 0x24c2c: str.w r1, [r0, #0x104] */
    *(AliasWord *)(r0 + (0x108)) = r1; /* 0x24c30: str.w r1, [r0, #0x108] */
    *(AliasWord *)(r0 + (0x118)) = r1; /* 0x24c34: str.w r1, [r0, #0x118] */
    *(AliasWord *)(r0 + (0x11c)) = r1; /* 0x24c38: str.w r1, [r0, #0x11c] */
    *(AliasWord *)(r0 + (0x120)) = r1; /* 0x24c3c: str.w r1, [r0, #0x120] */
    *(AliasWord *)(r0 + (0x124)) = r1; /* 0x24c40: str.w r1, [r0, #0x124] */
    *(AliasWord *)(r0 + (0x128)) = r1; /* 0x24c44: str.w r1, [r0, #0x128] */
    *(AliasWord *)(r0 + (0x12c)) = r1; /* 0x24c48: str.w r1, [r0, #0x12c] */
    *(AliasWord *)(r0 + (0x13c)) = r1; /* 0x24c4c: str.w r1, [r0, #0x13c] */
    *(AliasWord *)(r0 + (0x140)) = r1; /* 0x24c50: str.w r1, [r0, #0x140] */
    *(AliasWord *)(r0 + (0x144)) = r1; /* 0x24c54: str.w r1, [r0, #0x144] */
    *(AliasWord *)(r0 + (0x148)) = r1; /* 0x24c58: str.w r1, [r0, #0x148] */
    *(AliasWord *)(r0 + (0x14c)) = r1; /* 0x24c5c: str.w r1, [r0, #0x14c] */
    *(AliasWord *)(r0 + (0x150)) = r1; /* 0x24c60: str.w r1, [r0, #0x150] */
    *(AliasWord *)(r0 + (0x160)) = r1; /* 0x24c64: str.w r1, [r0, #0x160] */
    *(AliasWord *)(r0 + (0x164)) = r1; /* 0x24c68: str.w r1, [r0, #0x164] */
    *(AliasWord *)(r0 + (0x168)) = r1; /* 0x24c6c: str.w r1, [r0, #0x168] */
    *(AliasWord *)(r0 + (0x16c)) = r1; /* 0x24c70: str.w r1, [r0, #0x16c] */
    *(AliasWord *)(r0 + (0x170)) = r1; /* 0x24c74: str.w r1, [r0, #0x170] */
    *(AliasWord *)(r0 + (0x174)) = r1; /* 0x24c78: str.w r1, [r0, #0x174] */
    *(AliasWord *)(r0 + (0x184)) = r1; /* 0x24c7c: str.w r1, [r0, #0x184] */
    *(AliasWord *)(r0 + (0x188)) = r1; /* 0x24c80: str.w r1, [r0, #0x188] */
    *(AliasWord *)(r0 + (0x18c)) = r1; /* 0x24c84: str.w r1, [r0, #0x18c] */
    *(AliasWord *)(r0 + (0x190)) = r1; /* 0x24c88: str.w r1, [r0, #0x190] */
    *(AliasWord *)(r0 + (0x194)) = r1; /* 0x24c8c: str.w r1, [r0, #0x194] */
    *(AliasWord *)(r0 + (0x198)) = r1; /* 0x24c90: str.w r1, [r0, #0x198] */
    *(AliasWord *)(r0 + (0x1a8)) = r1; /* 0x24c94: str.w r1, [r0, #0x1a8] */
    *(AliasWord *)(r0 + (0x1ac)) = r1; /* 0x24c98: str.w r1, [r0, #0x1ac] */
    *(AliasWord *)(r0 + (0x1b0)) = r1; /* 0x24c9c: str.w r1, [r0, #0x1b0] */
    *(AliasWord *)(r0 + (0x1b4)) = r1; /* 0x24ca0: str.w r1, [r0, #0x1b4] */
    *(AliasWord *)(r0 + (0x1b8)) = r1; /* 0x24ca4: str.w r1, [r0, #0x1b8] */
    *(AliasWord *)(r0 + (0x1bc)) = r1; /* 0x24ca8: str.w r1, [r0, #0x1bc] */
    *(AliasWord *)(r0 + (0x1cc)) = r1; /* 0x24cac: str.w r1, [r0, #0x1cc] */
    *(AliasWord *)(r0 + (0x1d0)) = r1; /* 0x24cb0: str.w r1, [r0, #0x1d0] */
    *(AliasWord *)(r0 + (0x1d4)) = r1; /* 0x24cb4: str.w r1, [r0, #0x1d4] */
    *(AliasWord *)(r0 + (0x1d8)) = r1; /* 0x24cb8: str.w r1, [r0, #0x1d8] */
    *(AliasWord *)(r0 + (0x1dc)) = r1; /* 0x24cbc: str.w r1, [r0, #0x1dc] */
    *(AliasWord *)(r0 + (0x1e0)) = r1; /* 0x24cc0: str.w r1, [r0, #0x1e0] */
    *(AliasWord *)(r0 + (0x1f0)) = r1; /* 0x24cc4: str.w r1, [r0, #0x1f0] */
    *(AliasWord *)(r0 + (0x1f4)) = r1; /* 0x24cc8: str.w r1, [r0, #0x1f4] */
    *(AliasWord *)(r0 + (0x1f8)) = r1; /* 0x24ccc: str.w r1, [r0, #0x1f8] */
    *(AliasWord *)(r0 + (0x1fc)) = r1; /* 0x24cd0: str.w r1, [r0, #0x1fc] */
    *(AliasWord *)(r0 + (0x200)) = r1; /* 0x24cd4: str.w r1, [r0, #0x200] */
    *(AliasWord *)(r0 + (0x204)) = r1; /* 0x24cd8: str.w r1, [r0, #0x204] */
    *(AliasWord *)(r0 + (0x214)) = r1; /* 0x24cdc: str.w r1, [r0, #0x214] */
    *(AliasWord *)(r0 + (0x218)) = r1; /* 0x24ce0: str.w r1, [r0, #0x218] */
    *(AliasWord *)(r0 + (0x21c)) = r1; /* 0x24ce4: str.w r1, [r0, #0x21c] */
    *(AliasWord *)(r0 + (0x220)) = r1; /* 0x24ce8: str.w r1, [r0, #0x220] */
    *(AliasWord *)(r0 + (0x224)) = r1; /* 0x24cec: str.w r1, [r0, #0x224] */
    *(AliasWord *)(r0 + (0x228)) = r1; /* 0x24cf0: str.w r1, [r0, #0x228] */
    *(AliasWord *)(r0 + (0x238)) = r1; /* 0x24cf4: str.w r1, [r0, #0x238] */
    *(AliasWord *)(r0 + (0x23c)) = r1; /* 0x24cf8: str.w r1, [r0, #0x23c] */
    *(AliasWord *)(r0 + (0x240)) = r1; /* 0x24cfc: str.w r1, [r0, #0x240] */
    *(AliasWord *)(r0 + (0x244)) = r1; /* 0x24d00: str.w r1, [r0, #0x244] */
    *(AliasWord *)(r0 + (0x248)) = r1; /* 0x24d04: str.w r1, [r0, #0x248] */
    *(AliasWord *)(r0 + (0x24c)) = r1; /* 0x24d08: str.w r1, [r0, #0x24c] */
    *(AliasWord *)(r0 + (0x25c)) = r1; /* 0x24d0c: str.w r1, [r0, #0x25c] */
    *(AliasWord *)(r0 + (0x260)) = r1; /* 0x24d10: str.w r1, [r0, #0x260] */
    *(AliasWord *)(r0 + (0x264)) = r1; /* 0x24d14: str.w r1, [r0, #0x264] */
    *(AliasWord *)(r0 + (0x268)) = r1; /* 0x24d18: str.w r1, [r0, #0x268] */
    *(AliasWord *)(r0 + (0x26c)) = r1; /* 0x24d1c: str.w r1, [r0, #0x26c] */
    *(AliasWord *)(r0 + (0x270)) = r1; /* 0x24d20: str.w r1, [r0, #0x270] */
    *(AliasWord *)(r0 + (0x280)) = r1; /* 0x24d24: str.w r1, [r0, #0x280] */
    *(AliasWord *)(r0 + (0x284)) = r1; /* 0x24d28: str.w r1, [r0, #0x284] */
    *(AliasWord *)(r0 + (0x288)) = r1; /* 0x24d2c: str.w r1, [r0, #0x288] */
    *(AliasWord *)(r0 + (0x28c)) = r1; /* 0x24d30: str.w r1, [r0, #0x28c] */
    *(AliasWord *)(r0 + (0x290)) = r1; /* 0x24d34: str.w r1, [r0, #0x290] */
    *(AliasWord *)(r0 + (0x294)) = r1; /* 0x24d38: str.w r1, [r0, #0x294] */
    *(AliasWord *)(r0 + (0x2a4)) = r1; /* 0x24d3c: str.w r1, [r0, #0x2a4] */
    *(AliasWord *)(r0 + (0x2a8)) = r1; /* 0x24d40: str.w r1, [r0, #0x2a8] */
    *(AliasWord *)(r0 + (0x2ac)) = r1; /* 0x24d44: str.w r1, [r0, #0x2ac] */
    *(AliasWord *)(r0 + (0x2b0)) = r1; /* 0x24d48: str.w r1, [r0, #0x2b0] */
    *(AliasWord *)(r0 + (0x2b4)) = r1; /* 0x24d4c: str.w r1, [r0, #0x2b4] */
    *(AliasWord *)(r0 + (0x2b8)) = r1; /* 0x24d50: str.w r1, [r0, #0x2b8] */
    r1 = 0xa0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x24d54: movs r1, #0xa0 */
    r0 = r0 + (0x2bc); /* 0x24d56: add.w r0, r0, #0x2bc */
    memset((void*)r0, 0, r1); /* 0x24d5a: bl 0x2392c */
    update_attack_filters(); /* 0x24d5e: bl 0x260e0 */
    s2 = 0x1.8f88240000000p-5f; /* 0x24d62: vldr s2, [pc, #452] */
    s3 = -0x1.8f88240000000p-5f; /* 0x24d66: vldr s3, [pc, #452] */
    s4 = -0x1.e488400000000p+0f; /* 0x24d6a: vldr s4, [pc, #452] */
    s1 = 0x1.c9107c0000000p-1f; /* 0x24d6e: vldr s1, [pc, #452] */
    s0 = *(float *)(r4 + (12)); /* 0x24d72: vldr s0, [r4, #12] */
    s2 = (s0 * s2); /* 0x24d76: vmul.f32 s2, s0, s2 */
    s3 = (s0 * s3); /* 0x24d7a: vmul.f32 s3, s0, s3 */
    s4 = (s0 * s4); /* 0x24d7e: vmul.f32 s4, s0, s4 */
    s5 = (s0 * s1); /* 0x24d82: vmul.f32 s5, s0, s1 */
    s15 = 0x1.6395540000000p-4f; /* 0x24d86: vldr s15, [pc, #432] */
    s8 = 0x1.6395540000000p-4f; /* 0x24d8a: vldr s8, [pc, #428] */
    s11 = 0x1.fb01800000000p-1f; /* 0x24d8e: vldr s11, [pc, #428] */
    s7 = 0x1.e488400000000p+0f; /* 0x24d92: vldr s7, [pc, #428] */
    s6 = 0x1.ce0efc0000000p-1f; /* 0x24d96: vldr s6, [pc, #428] */
    s1 = (s0 * s0); /* 0x24d9a: vmul.f32 s1, s0, s0 */
    s2 = (s2 * s0); /* 0x24d9e: vmul.f32 s2, s2, s0 */
    s3 = (s3 * s0); /* 0x24da2: vmul.f32 s3, s3, s0 */
    s4 = (s4 * s0); /* 0x24da6: vmul.f32 s4, s4, s0 */
    s5 = (s5 * s0); /* 0x24daa: vmul.f32 s5, s5, s0 */
    s9 = 0x1.5b28b40000000p-9f; /* 0x24dae: vldr s9, [pc, #408] */
    s10 = 0x1.aec3800000000p-10f; /* 0x24db2: vldr s10, [pc, #408] */
    s12 = 0x1.0665320000000p-4f; /* 0x24db6: vldr s12, [pc, #408] */
    s13 = 0x1.5094b00000000p-4f; /* 0x24dba: vldr s13, [pc, #408] */
    s14 = 0x1.4cfb1a0000000p-6f; /* 0x24dbe: vldr s14, [pc, #408] */
    s1 = s1 - (s0 * s11); /* 0x24dc2: vmls.f32 s1, s0, s11 */
    s2 = s2 - (s0 * s15); /* 0x24dc6: vmls.f32 s2, s0, s15 */
    s3 = s3 + (s0 * s8); /* 0x24dca: vmla.f32 s3, s0, s8 */
    s4 = s4 + (s0 * s7); /* 0x24dce: vmla.f32 s4, s0, s7 */
    s5 = s5 - (s0 * s6); /* 0x24dd2: vmls.f32 s5, s0, s6 */
    s0 = -0x1.078de80000000p-10f; /* 0x24dd6: vldr s0, [pc, #388] */
    r0 = (uintptr_t)((uint8_t *)state + 276); /* 0x24dda: ldr r0, [pc, #0x184] */
    s2 = (s2 - s9); /* 0x24ddc: vsub.f32 s2, s2, s9 */
    s3 = (s3 + s10); /* 0x24de0: vadd.f32 s3, s3, s10 */
    s1 = (s1 - s12); /* 0x24de4: vsub.f32 s1, s1, s12 */
    *(float *)(r0 + (0)) = s2; /* 0x24de8: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s0; /* 0x24dec: vstr s0, [r0, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x24df0: vstr s3, [r0, #8] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x24df4: adds r0, #0xc */
    s4 = (s4 + s13); /* 0x24df6: vadd.f32 s4, s4, s13 */
    s5 = (s5 - s14); /* 0x24dfa: vsub.f32 s5, s5, s14 */
    *(float *)(r0 + (0)) = s1; /* 0x24dfe: vstr s1, [r0] */
    *(float *)(r0 + (4)) = s4; /* 0x24e02: vstr s4, [r0, #4] */
    *(float *)(r0 + (8)) = s5; /* 0x24e06: vstr s5, [r0, #8] */
    s0 = *(float *)(r4 + (20)); /* 0x24e0a: vldr s0, [r4, #20] */
    s1 = -2.000000e+00f; /* 0x24e0e: vmov.f32 s1, #-2.000000e+00 */
    s3 = (s0 * s1); /* 0x24e12: vmul.f32 s3, s0, s1 */
    s2 = -0x1.91b91a0000000p-4f; /* 0x24e16: vldr s2, [pc, #332] */
    s4 = 0x1.91b9160000000p-3f; /* 0x24e1a: vldr s4, [pc, #332] */
    s11 = 0x1.0296c40000000p+0f; /* 0x24e1e: vldr s11, [pc, #332] */
    s5 = 0x1.028f5c0000000p+1f; /* 0x24e22: vldr s5, [pc, #332] */
    s7 = 0x1.0287f40000000p+0f; /* 0x24e26: vldr s7, [pc, #332] */
    s1 = (s0 * s0); /* 0x24e2a: vmul.f32 s1, s0, s0 */
    s3 = (s3 * s0); /* 0x24e2e: vmul.f32 s3, s3, s0 */
    s6 = 0x1.9a7a1a0000000p-4f; /* 0x24e32: vldr s6, [pc, #324] */
    s8 = 0x1.95bd5e0000000p-3f; /* 0x24e36: vldr s8, [pc, #324] */
    s9 = 0x1.9101400000000p-4f; /* 0x24e3a: vldr s9, [pc, #324] */
    s10 = (s0 * s4); /* 0x24e3e: vmul.f32 s10, s0, s4 */
    s4 = s1; /* 0x24e42: vmov.f32 s4, s1 */
    s2 = (s0 * s2); /* 0x24e46: vmul.f32 s2, s0, s2 */
    s4 = s4 - (s0 * s11); /* 0x24e4a: vmls.f32 s4, s0, s11 */
    s3 = s3 + (s0 * s5); /* 0x24e4e: vmla.f32 s3, s0, s5 */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x24e52: adds r0, #0x24 */
    s1 = s1 - (s0 * s7); /* 0x24e54: vmls.f32 s1, s0, s7 */
    *(float *)(r0 + (0)) = s2; /* 0x24e58: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s10; /* 0x24e5c: vstr s10, [r0, #4] */
    s0 = (s4 - s6); /* 0x24e60: vsub.f32 s0, s4, s6 */
    *(float *)(r0 + (8)) = s2; /* 0x24e64: vstr s2, [r0, #8] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x24e68: adds r0, #0xc */
    s3 = (s3 + s8); /* 0x24e6a: vadd.f32 s3, s3, s8 */
    s1 = (s1 - s9); /* 0x24e6e: vsub.f32 s1, s1, s9 */
    *(float *)(r0 + (0)) = s0; /* 0x24e72: vstr s0, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x24e76: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s1; /* 0x24e7a: vstr s1, [r0, #8] */
    s17 = 0x1.e85e740000000p-3f; /* 0x24e7e: vldr s17, [pc, #260] */
    s19 = -0x1.52f97a0000000p-2f; /* 0x24e82: vldr s19, [pc, #260] */
    s20 = 0x1.84ae000000000p-4f; /* 0x24e86: vldr s20, [pc, #260] */
    s21 = -0x1.1fbc4e0000000p-1f; /* 0x24e8a: vldr s21, [pc, #260] */
    s7 = 0x1.fec9d40000000p-5f; /* 0x24e8e: vldr s7, [pc, #260] */
    s8 = 0x1.60e4320000000p-1f; /* 0x24e92: vldr s8, [pc, #260] */
    s9 = -0x1.ef86d00000000p-2f; /* 0x24e96: vldr s9, [pc, #260] */
    s22 = 0x1.3328fa0000000p-3f; /* 0x24e9a: vldr s22, [pc, #260] */
    s10 = -0x1.1259b00000000p+0f; /* 0x24e9e: vldr s10, [pc, #260] */
    s11 = 0x1.34f7c40000000p-4f; /* 0x24ea2: vldr s11, [pc, #260] */
    s12 = 0x1.d6e82a0000000p-4f; /* 0x24ea6: vldr s12, [pc, #260] */
    s18 = 0x1.4f4a700000000p-4f; /* 0x24eaa: vldr s18, [pc, #260] */
    s0 = 0x1.67cf1c0000000p-5f; /* 0x24eae: vldr s0, [pc, #260] */
    s16 = 0x1.1a97860000000p+0f; /* 0x24eb2: vldr s16, [pc, #260] */
    s1 = 0x1.f705860000000p-2f; /* 0x24eb6: vldr s1, [pc, #260] */
    s14 = 0x1.abc78c0000000p-2f; /* 0x24eba: vldr s14, [pc, #260] */
    s3 = -0x1.9cda7c0000000p-1f; /* 0x24ebe: vldr s3, [pc, #260] */
    s4 = 0x1.9381520000000p-2f; /* 0x24ec2: vldr s4, [pc, #260] */
    s5 = -0x1.ec41f80000000p+0f; /* 0x24ec6: vldr s5, [pc, #260] */
    s23 = 0x1.df5b420000000p-1f; /* 0x24eca: vldr s23, [pc, #260] */
    s24 = 0x1.0616dc0000000p+0f; /* 0x24ece: vldr s24, [pc, #260] */
    s25 = -0x1.05a04c0000000p+1f; /* 0x24ed2: vldr s25, [pc, #260] */
    s6 = 0x1.053bbe0000000p+0f; /* 0x24ed6: vldr s6, [pc, #260] */
    s13 = -0x1.b16e4a0000000p+0f; /* 0x24eda: vldr s13, [pc, #260] */
    s2 = 0x1.6454020000000p-1f; /* 0x24ede: vldr s2, [pc, #260] */
    s15 = 0x1.66343a0000000p-2f; /* 0x24ee2: vldr s15, [pc, #260] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x24ee6: adds r0, #0x24 */
    *(float *)(r0 + (0)) = s17; /* 0x24ee8: vstr s17, [r0] */
    s17 = -0x1.be7a020000000p-2f; /* 0x24eec: vldr s17, [pc, #252] */
    *(float *)(r0 + (4)) = s19; /* 0x24ef0: vstr s19, [r0, #4] */
    goto L24ff0; /* 0x24ef4: b 0x24ff0 */
L24ff0: s19 = 0x1.df3f460000000p-4f; /* 0x24ff0: vldr s19, [pc, #652] */
    *(float *)(r0 + (8)) = s20; /* 0x24ff4: vstr s20, [r0, #8] */
    s20 = -0x1.ff07780000000p+0f; /* 0x24ff8: vldr s20, [pc, #648] */
    r0 = (uintptr_t)((uint8_t *)state + 92); /* 0x24ffc: ldr r0, [pc, #0x288] */
    *(float *)(r0 + (0)) = s21; /* 0x24ffe: vstr s21, [r0] */
    s21 = 0x1.fe3f5a0000000p-1f; /* 0x25002: vldr s21, [pc, #648] */
    *(float *)(r0 + (4)) = s7; /* 0x25006: vstr s7, [r0, #4] */
    s7 = 0x1.0ba79e0000000p-5f; /* 0x2500a: vldr s7, [pc, #644] */
    r0 = (uintptr_t)((uint8_t *)state + 408); /* 0x2500e: ldr r0, [pc, #0x284] */
    *(float *)(r0 + (0)) = s8; /* 0x25010: vstr s8, [r0] */
    s8 = -0x1.ed3ce40000000p-5f; /* 0x25014: vldr s8, [pc, #640] */
    *(float *)(r0 + (4)) = s9; /* 0x25018: vstr s9, [r0, #4] */
    s9 = 0x1.c470720000000p-6f; /* 0x2501c: vldr s9, [pc, #636] */
    *(float *)(r0 + (8)) = s22; /* 0x25020: vstr s22, [r0, #8] */
    s22 = -0x1.648f320000000p+0f; /* 0x25024: vldr s22, [pc, #632] */
    r0 = (uintptr_t)((uint8_t *)state + 100); /* 0x25028: ldr r0, [pc, #0x278] */
    *(float *)(r0 + (0)) = s10; /* 0x2502a: vstr s10, [r0] */
    s10 = 0x1.aa4a720000000p-2f; /* 0x2502e: vldr s10, [pc, #632] */
    *(float *)(r0 + (4)) = s11; /* 0x25032: vstr s11, [r0, #4] */
    s11 = 0x1.0637f20000000p+0f; /* 0x25036: vldr s11, [pc, #628] */
    r0 = (uintptr_t)((uint8_t *)state + 444); /* 0x2503a: ldr r0, [pc, #0x274] */
    *(float *)(r0 + (0)) = s12; /* 0x2503c: vstr s12, [r0] */
    s12 = -0x1.05a04c0000000p+1f; /* 0x25040: vldr s12, [pc, #-108] */
    *(float *)(r0 + (4)) = s18; /* 0x25044: vstr s18, [r0, #4] */
    s18 = 0x1.0521cc0000000p+0f; /* 0x25048: vldr s18, [pc, #616] */
    *(float *)(r0 + (8)) = s0; /* 0x2504c: vstr s0, [r0, #8] */
    s0 = -0x1.ff38d40000000p+0f; /* 0x25050: vldr s0, [pc, #612] */
    r0 = (uintptr_t)((uint8_t *)state + 108); /* 0x25054: ldr r0, [pc, #0x264] */
    *(float *)(r0 + (0)) = s16; /* 0x25056: vstr s16, [r0] */
    s16 = 0x1.fe95420000000p-1f; /* 0x2505a: vldr s16, [pc, #612] */
    *(float *)(r0 + (4)) = s1; /* 0x2505e: vstr s1, [r0, #4] */
    s1 = 0x1.41b85c0000000p+0f; /* 0x25062: vldr s1, [pc, #608] */
    r12 = (uintptr_t)((uint8_t *)state + 660); /* 0x25066: ldr.w r12, [pc, #0x260] */
    r0 = r12 - (0xb4); /* 0x2506a: sub.w r0, r12, #0xb4 */
    *(float *)(r0 + (0)) = s14; /* 0x2506e: vstr s14, [r0] */
    s14 = -0x1.05a04c0000000p+1f; /* 0x25072: vldr s14, [pc, #-156] */
    *(float *)(r0 + (4)) = s3; /* 0x25076: vstr s3, [r0, #4] */
    s3 = 0x1.9616140000000p-1f; /* 0x2507a: vldr s3, [pc, #592] */
    *(float *)(r0 + (8)) = s4; /* 0x2507e: vstr s4, [r0, #8] */
    s4 = -0x1.addd480000000p+0f; /* 0x25082: vldr s4, [pc, #588] */
    r0 = (uintptr_t)((uint8_t *)state + 116); /* 0x25086: ldr r0, [pc, #0x24c] */
    *(float *)(r0 + (0)) = s5; /* 0x25088: vstr s5, [r0] */
    s5 = 0x1.6680780000000p-1f; /* 0x2508c: vldr s5, [pc, #584] */
    *(float *)(r0 + (4)) = s23; /* 0x25090: vstr s23, [r0, #4] */
    s23 = 0x1.05a04c0000000p+1f; /* 0x25094: vldr s23, [pc, #580] */
    r5 = r12 + (0x24); /* 0x25098: add.w r5, r12, #0x24 */
    r0 = r5 - (0xb4); /* 0x2509c: sub.w r0, r5, #0xb4 */
    *(float *)(r0 + (0)) = s24; /* 0x250a0: vstr s24, [r0] */
    s24 = -0x1.6399620000000p-5f; /* 0x250a4: vldr s24, [pc, #568] */
    *(float *)(r0 + (4)) = s25; /* 0x250a8: vstr s25, [r0, #4] */
    s25 = 0x1.867d5e0000000p-10f; /* 0x250ac: vldr s25, [pc, #564] */
    *(float *)(r0 + (8)) = s6; /* 0x250b0: vstr s6, [r0, #8] */
    s6 = -0x1.a9ffe40000000p-4f; /* 0x250b4: vldr s6, [pc, #560] */
    r0 = (uintptr_t)((uint8_t *)state + 124); /* 0x250b8: ldr r0, [pc, #0x230] */
    *(float *)(r0 + (0)) = s13; /* 0x250ba: vstr s13, [r0] */
    s13 = 0x1.0cc8660000000p-4f; /* 0x250be: vldr s13, [pc, #560] */
    *(float *)(r0 + (4)) = s2; /* 0x250c2: vstr s2, [r0, #4] */
    s2 = 0x1.05a04c0000000p+1f; /* 0x250c6: vldr s2, [pc, #532] */
    r0 = r5 + (0x24); /* 0x250ca: add.w r0, r5, #0x24 */
    r1 = r0 - (0xb4); /* 0x250ce: sub.w r1, r0, #0xb4 */
    *(float *)(r1 + (0)) = s15; /* 0x250d2: vstr s15, [r1] */
    s15 = -0x1.e064820000000p-3f; /* 0x250d6: vldr s15, [pc, #540] */
    *(float *)(r1 + (4)) = s17; /* 0x250da: vstr s17, [r1, #4] */
    s17 = 0x1.7cd8040000000p+0f; /* 0x250de: vldr s17, [pc, #536] */
    *(float *)(r1 + (8)) = s19; /* 0x250e2: vstr s19, [r1, #8] */
    s19 = 0x1.c7483c0000000p-1f; /* 0x250e6: vldr s19, [pc, #532] */
    r6 = (uintptr_t)((uint8_t *)state + 172); /* 0x250ea: ldr r6, [pc, #0x214] */
    r1 = r6 - (0x28); /* 0x250ec: sub.w r1, r6, #0x28 */
    *(float *)(r1 + (0)) = s20; /* 0x250f0: vstr s20, [r1] */
    s20 = 0x1.98b51e0000000p-2f; /* 0x250f4: vldr s20, [pc, #524] */
    *(float *)(r1 + (4)) = s21; /* 0x250f8: vstr s21, [r1, #4] */
    s21 = 0x1.05a04c0000000p+1f; /* 0x250fc: vldr s21, [pc, #476] */
    r2 = r0 - (0x90); /* 0x25100: sub.w r2, r0, #0x90 */
    r1 = r0 + (0x24); /* 0x25104: add.w r1, r0, #0x24 */
    *(float *)(r2 + (0)) = s7; /* 0x25108: vstr s7, [r2] */
    s7 = -0x1.da2cd60000000p-1f; /* 0x2510c: vldr s7, [pc, #504] */
    *(float *)(r2 + (4)) = s8; /* 0x25110: vstr s8, [r2, #4] */
    s8 = 0x1.c604260000000p-4f; /* 0x25114: vldr s8, [pc, #500] */
    *(float *)(r2 + (8)) = s9; /* 0x25118: vstr s9, [r2, #8] */
    s9 = 0x1.8c3c6a0000000p-4f; /* 0x2511c: vldr s9, [pc, #496] */
    r2 = r6 - (0x20); /* 0x25120: sub.w r2, r6, #0x20 */
    r7 = r6 + (0x8); /* 0x25124: add.w r7, r6, #0x8 */
    *(float *)(r2 + (0)) = s22; /* 0x25128: vstr s22, [r2] */
    s22 = 0x1.4b56400000000p-9f; /* 0x2512c: vldr s22, [pc, #484] */
    *(float *)(r2 + (4)) = s10; /* 0x25130: vstr s10, [r2, #4] */
    s10 = 0x1.05a04c0000000p+1f; /* 0x25134: vldr s10, [pc, #420] */
    r3 = r0 - (0x6c); /* 0x25138: sub.w r3, r0, #0x6c */
    r2 = r0 + (0x48); /* 0x2513c: add.w r2, r0, #0x48 */
    *(float *)(r3 + (0)) = s11; /* 0x25140: vstr s11, [r3] */
    s11 = 0x1.d912ce0000000p-1f; /* 0x25144: vldr s11, [pc, #464] */
    *(float *)(r3 + (4)) = s12; /* 0x25148: vstr s12, [r3, #4] */
    s12 = 0x1.009d240000000p-1f; /* 0x2514c: vldr s12, [pc, #460] */
    *(float *)(r3 + (8)) = s18; /* 0x25150: vstr s18, [r3, #8] */
    s18 = -0x1.e75da80000000p-4f; /* 0x25154: vldr s18, [pc, #456] */
    r3 = r6 - (0x18); /* 0x25158: sub.w r3, r6, #0x18 */
    r8 = r6 + (0x10); /* 0x2515c: add.w r8, r6, #0x10 */
    *(float *)(r3 + (0)) = s0; /* 0x25160: vstr s0, [r3] */
    s0 = 0x1.6fee520000000p-1f; /* 0x25164: vldr s0, [pc, #444] */
    *(float *)(r3 + (4)) = s16; /* 0x25168: vstr s16, [r3, #4] */
    s16 = 0x1.05a04c0000000p+1f; /* 0x2516c: vldr s16, [pc, #364] */
    *(float *)(r12 + (0)) = s1; /* 0x25170: vstr s1, [r12] */
    *(float *)(r12 + (4)) = s14; /* 0x25174: vstr s14, [r12, #4] */
    r3 = r0 + (0x6c); /* 0x25178: add.w r3, r0, #0x6c */
    s1 = 0x1.c8b5380000000p+0f; /* 0x2517c: vldr s1, [pc, #424] */
    s14 = 0x1.69c28c0000000p-1f; /* 0x25180: vldr s14, [pc, #424] */
    *(float *)(r12 + (8)) = s3; /* 0x25184: vstr s3, [r12, #8] */
    s3 = 0x1.3d8e140000000p-1f; /* 0x25188: vldr s3, [pc, #420] */
    r12 = r6 - (0x10); /* 0x2518c: sub.w r12, r6, #0x10 */
    r9 = r6 + (0x18); /* 0x25190: add.w r9, r6, #0x18 */
    *(float *)(r12 + (0)) = s4; /* 0x25194: vstr s4, [r12] */
    *(float *)(r12 + (4)) = s5; /* 0x25198: vstr s5, [r12, #4] */
    *(float *)(r5 + (0)) = s23; /* 0x2519c: vstr s23, [r5] */
    *(float *)(r5 + (4)) = s24; /* 0x251a0: vstr s24, [r5, #4] */
    s5 = 0x1.69dc3c0000000p-6f; /* 0x251a4: vldr s5, [pc, #396] */
    s4 = 0x1.f517b40000000p+0f; /* 0x251a8: vldr s4, [pc, #396] */
    r12 = r6 - (0x8); /* 0x251ac: sub.w r12, r6, #0x8 */
    *(float *)(r5 + (8)) = s25; /* 0x251b0: vstr s25, [r5, #8] */
    *(float *)(r12 + (0)) = s6; /* 0x251b4: vstr s6, [r12] */
    *(float *)(r12 + (4)) = s13; /* 0x251b8: vstr s13, [r12, #4] */
    *(float *)(r0 + (0)) = s2; /* 0x251bc: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s15; /* 0x251c0: vstr s15, [r0, #4] */
    r12 = r0 + (0x90); /* 0x251c4: add.w r12, r0, #0x90 */
    s2 = 0x1.05a04c0000000p+1f; /* 0x251c8: vldr s2, [pc, #272] */
    s6 = 0x1.9652f20000000p-3f; /* 0x251cc: vldr s6, [pc, #364] */
    s13 = 0x1.2f01320000000p+0f; /* 0x251d0: vldr s13, [pc, #364] */
    *(float *)(r0 + (8)) = s17; /* 0x251d4: vstr s17, [r0, #8] */
    *(float *)(r6 + (0)) = s19; /* 0x251d8: vstr s19, [r6] */
    r0 = r6 + (0x20); /* 0x251dc: add.w r0, r6, #0x20 */
    s15 = 0x1.d5c97c0000000p-3f; /* 0x251e0: vldr s15, [pc, #352] */
    *(float *)(r6 + (4)) = s20; /* 0x251e4: vstr s20, [r6, #4] */
    *(float *)(r1 + (0)) = s21; /* 0x251e8: vstr s21, [r1] */
    *(float *)(r1 + (4)) = s7; /* 0x251ec: vstr s7, [r1, #4] */
    *(float *)(r1 + (8)) = s8; /* 0x251f0: vstr s8, [r1, #8] */
    *(float *)(r7 + (0)) = s9; /* 0x251f4: vstr s9, [r7] */
    *(float *)(r7 + (4)) = s22; /* 0x251f8: vstr s22, [r7, #4] */
    *(float *)(r2 + (0)) = s10; /* 0x251fc: vstr s10, [r2] */
    *(float *)(r2 + (4)) = s11; /* 0x25200: vstr s11, [r2, #4] */
    *(float *)(r2 + (8)) = s12; /* 0x25204: vstr s12, [r2, #8] */
    *(float *)(r8 + (0)) = s18; /* 0x25208: vstr s18, [r8] */
    *(float *)(r8 + (4)) = s0; /* 0x2520c: vstr s0, [r8, #4] */
    *(float *)(r3 + (0)) = s16; /* 0x25210: vstr s16, [r3] */
    *(float *)(r3 + (4)) = s1; /* 0x25214: vstr s1, [r3, #4] */
    *(float *)(r3 + (8)) = s14; /* 0x25218: vstr s14, [r3, #8] */
    *(float *)(r9 + (0)) = s3; /* 0x2521c: vstr s3, [r9] */
    *(float *)(r9 + (4)) = s5; /* 0x25220: vstr s5, [r9, #4] */
    *(float *)(r12 + (0)) = s4; /* 0x25224: vstr s4, [r12] */
    *(float *)(r12 + (4)) = s2; /* 0x25228: vstr s2, [r12, #4] */
    *(float *)(r12 + (8)) = s6; /* 0x2522c: vstr s6, [r12, #8] */
    *(float *)(r0 + (0)) = s13; /* 0x25230: vstr s13, [r0] */
    *(float *)(r0 + (4)) = s15; /* 0x25234: vstr s15, [r0, #4] */
    s1 = *(float *)(r4 + (44)); /* 0x25238: vldr s1, [r4, #44] */
    s2 = 1.000000e+00f; /* 0x2523c: vmov.f32 s2, #1.000000e+00 */
    s0 = -0x1.9000000000000p+6f; /* 0x25240: vldr s0, [pc, #260] */
    s1 = (s2 - s1); /* 0x25244: vsub.f32 s1, s2, s1 */
    s2 = 2.000000e+01f; /* 0x25248: vmov.f32 s2, #2.000000e+01 */
    s0 = (s1 * s0); /* 0x2524c: vmul.f32 s0, s1, s0 */
    *(float *)(r4 + (52)) = s0; /* 0x25250: vstr s0, [r4, #52] */
    s1 = (s0 / s2); /* 0x25254: vdiv.f32 s1, s0, s2 */
    r0 = to_bits(gate_level(s1)); goto L25274;
L25274: *(AliasWord *)(r4 + (0x30)) = r0; /* 0x25274: str r0, [r4, #0x30] */
    ; /* 0x25276: vpop {d8, d9, d10, d11, d12} */
    return; /* 0x2527a: pop.w {r4, r5, r6, r7, r8, r9, r10, pc} */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t r0 = 0, r1 = 0, r10 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x25358: push.w {r4, r5, r6, r7, r8, r9, r10, lr} */
    r7 = (uintptr_t)((uint8_t *)state + 0); /* 0x2535c: ldr r7, [pc, #0x3f8] */
    r8 = r1; /* 0x2535e: mov r8, r1 */
    r9 = r0; /* 0x25360: mov r9, r0 */
    r0 = (uintptr_t)((const uint8_t *)control_scale + 0); /* 0x25362: ldr r0, [pc, #0x3f8] */
    ; /* 0x25364: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x25368: ldrh r1, [r2] */
    s1 = 0x1.19999a0000000p-1f; /* 0x2536a: vldr s1, [pc, #1012] */
    s2 = 0x1.3333340000000p-3f; /* 0x2536e: vldr s2, [pc, #1012] */
    s18 = 0x0.0p+0f; /* 0x25372: vldr s18, [pc, #1012] */
    s27 = 0x1.99999a0000000p-4f; /* 0x25376: vldr s27, [pc, #1012] */
    r3 = (uintptr_t)((const uint8_t *)gain_curve + 0); /* 0x2537a: ldr r3, [pc, #0x3f4] */
    r10 = (uintptr_t)on;
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x25380: add.w r1, r3, r1, lsl #2 */
    r3 = (uintptr_t)((const uint8_t *)tone_curve + 0); /* 0x25384: ldr r3, [pc, #0x3ec] */
    s0 = *(float *)(r1 + (0)); /* 0x25386: vldr s0, [r1] */
    *(float *)(r7 + (0)) = s0; /* 0x2538a: vstr s0, [r7] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x2538e: ldrh r1, [r2, #0x2] */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x25390: vcmpe.f32 s0, #0 */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x25394: add.w r1, r3, r1, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25398: vmrs APSR_nzcv, fpscr */
    s0 = *(float *)(r1 + (0)); /* 0x2539c: vldr s0, [r1] */
    *(float *)(r7 + (8)) = s0; /* 0x253a0: vstr s0, [r7, #8] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x253a4: ldrh r1, [r2, #0x4] */
    s3 = *(float *)(r0 + (0)); /* 0x253a6: vldr s3, [r0] */
    s0 = from_bits(r1); /* 0x253aa: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x253ae: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s3); /* 0x253b2: vmul.f32 s0, s0, s3 */
    *(float *)(r7 + (16)) = s0; /* 0x253b6: vstr s0, [r7, #16] */
    r1 = *(uint16_t *)(r2 + (0x6)); /* 0x253ba: ldrh r1, [r2, #0x6] */
    s0 = from_bits(r1); /* 0x253bc: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x253c0: vcvt.f32.u32 s0, s0 */
    *(float *)(r7 + (24)) = s0; /* 0x253c4: vstr s0, [r7, #24] */
    r1 = *(uint16_t *)(r2 + (0x8)); /* 0x253c8: ldrh r1, [r2, #0x8] */
    s0 = from_bits(r1); /* 0x253ca: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x253ce: vcvt.f32.u32 s0, s0 */
    s0 = (s0 * s3); /* 0x253d2: vmul.f32 s0, s0, s3 */
    s2 = s2 + (s0 * s1); /* 0x253d6: vmla.f32 s2, s0, s1 */
    *(float *)(r7 + (40)) = s2; /* 0x253da: vstr s2, [r7, #40] */
    ; /* 0x253de: it eq */
    if (z) { *(float *)(r7 + (0)) = s27; } /* 0x253e0: vstreq s27, [r7] */
    flags_sub(r8, 0x0, &n, &z, &c, &v); /* 0x253e4: cmp.w r8, #0x0 */
    r5 = 0x0; /* 0x253e8: mov.w r5, #0x0 */
    ; /* 0x253ec: itt le */
    ; /* 0x253ee: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x253f2: pople.w {r4, r5, r6, r7, r8, r9, r10, pc} */
    s25 = 0x1.0624de0000000p-11f; /* 0x253f6: vldr s25, [pc, #896] */
    s29 = 0x1.8f88240000000p-5f; /* 0x253fa: vldr s29, [pc, #896] */
    s26 = 0x1.6395540000000p-4f; /* 0x253fe: vldr s26, [pc, #896] */
    s30 = 0x1.5b28b40000000p-9f; /* 0x25402: vldr s30, [pc, #896] */
    s31 = -0x1.078de80000000p-10f; /* 0x25406: vldr s31, [pc, #896] */
    s28 = -0x1.91b91a0000000p-4f; /* 0x2540a: vldr s28, [pc, #896] */
    ; /* 0x2540e: nop  */
L25410: r0 = *(uint8_t *)(r10 + (0)); /* 0x25410: ldrb.w r0, [r10] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x25414: cmp r0, #0x0 */
    if (z) { goto L260b4; } /* 0x25416: beq.w 0x260b4 */
    s0 = *(float *)(r7 + (4)); /* 0x2541a: vldr s0, [r7, #4] */
    s1 = *(float *)(r7 + (0)); /* 0x2541e: vldr s1, [r7] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x25422: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25426: vmrs APSR_nzcv, fpscr */
    if (z) { goto L25454; } /* 0x2542a: beq 0x25454 */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x2542c: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25430: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L25446; } /* 0x25434: ble 0x25446 */
    s0 = (s0 + s25); /* 0x25436: vadd.f32 s0, s0, s25 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x2543a: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2543e: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L25458; } /* 0x25442: ble 0x25458 */
    goto L25454; /* 0x25444: b 0x25454 */
L25446: s0 = (s0 - s25); /* 0x25446: vsub.f32 s0, s0, s25 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x2544a: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2544e: vmrs APSR_nzcv, fpscr */
    if (c) { goto L25458; } /* 0x25452: bhs 0x25458 */
L25454: s0 = s1; /* 0x25454: vmov.f32 s0, s1 */
L25458: *(float *)(r7 + (4)) = s0; /* 0x25458: vstr s0, [r7, #4] */
    s3 = s0; /* 0x2545c: vmov.f32 s3, s0 */
    s0 = *(float *)(r7 + (12)); /* 0x25460: vldr s0, [r7, #12] */
    s2 = *(float *)(r7 + (8)); /* 0x25464: vldr s2, [r7, #8] */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x25468: vcmp.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2546c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L2549a; } /* 0x25470: beq 0x2549a */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x25472: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25476: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L2548c; } /* 0x2547a: ble 0x2548c */
    s0 = (s0 + s25); /* 0x2547c: vadd.f32 s0, s0, s25 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x25480: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25484: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L2549e; } /* 0x25488: ble 0x2549e */
    goto L2549a; /* 0x2548a: b 0x2549a */
L2548c: s0 = (s0 - s25); /* 0x2548c: vsub.f32 s0, s0, s25 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x25490: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25494: vmrs APSR_nzcv, fpscr */
    if (c) { goto L2549e; } /* 0x25498: bhs 0x2549e */
L2549a: s0 = s2; /* 0x2549a: vmov.f32 s0, s2 */
L2549e: *(float *)(r7 + (12)) = s0; /* 0x2549e: vstr s0, [r7, #12] */
    s0 = *(float *)(r7 + (20)); /* 0x254a2: vldr s0, [r7, #20] */
    s2 = *(float *)(r7 + (16)); /* 0x254a6: vldr s2, [r7, #16] */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x254aa: vcmp.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x254ae: vmrs APSR_nzcv, fpscr */
    if (z) { goto L254dc; } /* 0x254b2: beq 0x254dc */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x254b4: vcmpe.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x254b8: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L254ce; } /* 0x254bc: ble 0x254ce */
    s0 = (s0 + s25); /* 0x254be: vadd.f32 s0, s0, s25 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x254c2: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x254c6: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L254e0; } /* 0x254ca: ble 0x254e0 */
    goto L254dc; /* 0x254cc: b 0x254dc */
L254ce: s0 = (s0 - s25); /* 0x254ce: vsub.f32 s0, s0, s25 */
    fn = (s0 < s2); fz = (s0 == s2); fv = (s0 != s0 || s2 != s2); fc = !fn; /* 0x254d2: vcmpe.f32 s0, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x254d6: vmrs APSR_nzcv, fpscr */
    if (c) { goto L254e0; } /* 0x254da: bhs 0x254e0 */
L254dc: s0 = s2; /* 0x254dc: vmov.f32 s0, s2 */
L254e0: fn = (s3 < s1); fz = (s3 == s1); fv = (s3 != s3 || s1 != s1); fc = !fn; /* 0x254e0: vcmp.f32 s3, s1 */
    r6 = r9 + (((uint32_t)r5 << 2)); /* 0x254e4: add.w r6, r9, r5, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x254e8: vmrs APSR_nzcv, fpscr */
    *(float *)(r7 + (20)) = s0; /* 0x254ec: vstr s0, [r7, #20] */
    s24 = *(float *)(r6 + (0)); /* 0x254f0: vldr s24, [r6] */
    if (!z) { goto L25508; } /* 0x254f4: bne 0x25508 */
    s1 = *(float *)(r7 + (28)); /* 0x254f6: vldr s1, [r7, #28] */
    s0 = *(float *)(r7 + (24)); /* 0x254fa: vldr s0, [r7, #24] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x254fe: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25502: vmrs APSR_nzcv, fpscr */
    if (z) { goto L25514; } /* 0x25506: beq 0x25514 */
L25508: s0 = *(float *)(r7 + (24)); /* 0x25508: vldr s0, [r7, #24] */
    *(float *)(r7 + (28)) = s0; /* 0x2550c: vstr s0, [r7, #28] */
    update_attack_filters(); /* 0x25510: bl 0x260e0 */
L25514: s0 = *(float *)(r7 + (12)); /* 0x25514: vldr s0, [r7, #12] */
    s1 = *(float *)(r7 + (8)); /* 0x25518: vldr s1, [r7, #8] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x2551c: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25520: vmrs APSR_nzcv, fpscr */
    if (z) { goto L255b8; } /* 0x25524: beq 0x255b8 */
    s4 = -0x1.8f88240000000p-5f; /* 0x25526: vldr s4, [pc, #616] */
    s3 = -0x1.e488400000000p+0f; /* 0x2552a: vldr s3, [pc, #616] */
    s2 = 0x1.c9107c0000000p-1f; /* 0x2552e: vldr s2, [pc, #616] */
    s5 = (s0 * s0); /* 0x25532: vmul.f32 s5, s0, s0 */
    s1 = 0x1.fb01800000000p-1f; /* 0x25536: vldr s1, [pc, #612] */
    s9 = 0x1.e488400000000p+0f; /* 0x2553a: vldr s9, [pc, #612] */
    s7 = 0x1.ce0efc0000000p-1f; /* 0x2553e: vldr s7, [pc, #612] */
    s11 = 0x1.aec3800000000p-10f; /* 0x25542: vldr s11, [pc, #612] */
    s10 = 0x1.0665320000000p-4f; /* 0x25546: vldr s10, [pc, #612] */
    s8 = 0x1.5094b00000000p-4f; /* 0x2554a: vldr s8, [pc, #612] */
    s6 = 0x1.4cfb1a0000000p-6f; /* 0x2554e: vldr s6, [pc, #612] */
    s12 = (s0 * s29); /* 0x25552: vmul.f32 s12, s0, s29 */
    s4 = (s0 * s4); /* 0x25556: vmul.f32 s4, s0, s4 */
    s3 = (s0 * s3); /* 0x2555a: vmul.f32 s3, s0, s3 */
    s2 = (s0 * s2); /* 0x2555e: vmul.f32 s2, s0, s2 */
    s12 = (s12 * s0); /* 0x25562: vmul.f32 s12, s12, s0 */
    s4 = (s4 * s0); /* 0x25566: vmul.f32 s4, s4, s0 */
    s3 = (s3 * s0); /* 0x2556a: vmul.f32 s3, s3, s0 */
    s2 = (s2 * s0); /* 0x2556e: vmul.f32 s2, s2, s0 */
    s12 = s12 - (s0 * s26); /* 0x25572: vmls.f32 s12, s0, s26 */
    s4 = s4 + (s0 * s26); /* 0x25576: vmla.f32 s4, s0, s26 */
    s5 = s5 - (s0 * s1); /* 0x2557a: vmls.f32 s5, s0, s1 */
    s3 = s3 + (s0 * s9); /* 0x2557e: vmla.f32 s3, s0, s9 */
    s2 = s2 - (s0 * s7); /* 0x25582: vmls.f32 s2, s0, s7 */
    r1 = (uintptr_t)((uint8_t *)state + 276); /* 0x25586: ldr r1, [pc, #0x230] */
    s1 = (s12 - s30); /* 0x25588: vsub.f32 s1, s12, s30 */
    s0 = (s4 + s11); /* 0x2558c: vadd.f32 s0, s4, s11 */
    s4 = (s5 - s10); /* 0x25590: vsub.f32 s4, s5, s10 */
    *(float *)(r1 + (0)) = s1; /* 0x25594: vstr s1, [r1] */
    s3 = (s3 + s8); /* 0x25598: vadd.f32 s3, s3, s8 */
    *(float *)(r1 + (4)) = s31; /* 0x2559c: vstr s31, [r1, #4] */
    r0 = r1 + (0xc); /* 0x255a0: add.w r0, r1, #0xc */
    s2 = (s2 - s6); /* 0x255a4: vsub.f32 s2, s2, s6 */
    *(float *)(r1 + (8)) = s0; /* 0x255a8: vstr s0, [r1, #8] */
    *(float *)(r0 + (0)) = s4; /* 0x255ac: vstr s4, [r0] */
    *(float *)(r0 + (4)) = s3; /* 0x255b0: vstr s3, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x255b4: vstr s2, [r0, #8] */
L255b8: s0 = *(float *)(r7 + (20)); /* 0x255b8: vldr s0, [r7, #20] */
    s1 = *(float *)(r7 + (16)); /* 0x255bc: vldr s1, [r7, #16] */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x255c0: vcmp.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x255c4: vmrs APSR_nzcv, fpscr */
    if (z) { goto L25638; } /* 0x255c8: beq 0x25638 */
    s2 = -2.000000e+00f; /* 0x255ca: vmov.f32 s2, #-2.000000e+00 */
    s3 = 0x1.0296c40000000p+0f; /* 0x255ce: vldr s3, [pc, #492] */
    s10 = 0x1.028f5c0000000p+1f; /* 0x255d2: vldr s10, [pc, #492] */
    s9 = 0x1.0287f40000000p+0f; /* 0x255d6: vldr s9, [pc, #492] */
    s1 = 0x1.91b9160000000p-3f; /* 0x255da: vldr s1, [pc, #492] */
    s6 = 0x1.9a7a1a0000000p-4f; /* 0x255de: vldr s6, [pc, #492] */
    s7 = 0x1.95bd5e0000000p-3f; /* 0x255e2: vldr s7, [pc, #492] */
    s8 = 0x1.9101400000000p-4f; /* 0x255e6: vldr s8, [pc, #492] */
    s2 = (s0 * s2); /* 0x255ea: vmul.f32 s2, s0, s2 */
    s11 = (s0 * s1); /* 0x255ee: vmul.f32 s11, s0, s1 */
    s1 = (s0 * s0); /* 0x255f2: vmul.f32 s1, s0, s0 */
    r0 = (uintptr_t)((uint8_t *)state + 324); /* 0x255f6: ldr r0, [pc, #0x1e0] */
    s5 = (s2 * s0); /* 0x255f8: vmul.f32 s5, s2, s0 */
    s2 = (s0 * s28); /* 0x255fc: vmul.f32 s2, s0, s28 */
    s4 = s1; /* 0x25600: vmov.f32 s4, s1 */
    s1 = s1 - (s0 * s9); /* 0x25604: vmls.f32 s1, s0, s9 */
    s4 = s4 - (s0 * s3); /* 0x25608: vmls.f32 s4, s0, s3 */
    s5 = s5 + (s0 * s10); /* 0x2560c: vmla.f32 s5, s0, s10 */
    *(float *)(r0 + (0)) = s2; /* 0x25610: vstr s2, [r0] */
    *(float *)(r0 + (4)) = s11; /* 0x25614: vstr s11, [r0, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x25618: vstr s2, [r0, #8] */
    r1 = r0 + (0xc); /* 0x2561c: add.w r1, r0, #0xc */
    s0 = (s4 - s6); /* 0x25620: vsub.f32 s0, s4, s6 */
    s2 = (s5 + s7); /* 0x25624: vadd.f32 s2, s5, s7 */
    s1 = (s1 - s8); /* 0x25628: vsub.f32 s1, s1, s8 */
    *(float *)(r1 + (0)) = s0; /* 0x2562c: vstr s0, [r1] */
    *(float *)(r1 + (4)) = s2; /* 0x25630: vstr s2, [r1, #4] */
    *(float *)(r1 + (8)) = s1; /* 0x25634: vstr s1, [r1, #8] */
L25638: s1 = *(float *)(r7 + (44)); /* 0x25638: vldr s1, [r7, #44] */
    s0 = *(float *)(r7 + (40)); /* 0x2563c: vldr s0, [r7, #40] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x25640: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25644: vmrs APSR_nzcv, fpscr */
    if (z) { goto L25688; } /* 0x25648: beq 0x25688 */
    s2 = 1.000000e+00f; /* 0x2564a: vmov.f32 s2, #1.000000e+00 */
    s1 = -0x1.9000000000000p+6f; /* 0x2564e: vldr s1, [pc, #396] */
    *(float *)(r7 + (44)) = s0; /* 0x25652: vstr s0, [r7, #44] */
    s0 = (s2 - s0); /* 0x25656: vsub.f32 s0, s2, s0 */
    s2 = 2.000000e+01f; /* 0x2565a: vmov.f32 s2, #2.000000e+01 */
    s1 = (s0 * s1); /* 0x2565e: vmul.f32 s1, s0, s1 */
    *(float *)(r7 + (52)) = s1; /* 0x25662: vstr s1, [r7, #52] */
    s0 = (s1 / s2); /* 0x25666: vdiv.f32 s0, s1, s2 */
    r0 = to_bits(gate_level(s0)); goto L25686;
L25686: *(AliasWord *)(r7 + (0x30)) = r0; /* 0x25686: str r0, [r7, #0x30] */
L25688: s1 = *(float *)(r7 + (48)); /* 0x25688: vldr s1, [r7, #48] */
    s0 = __builtin_fabsf(s24); /* 0x2568c: vabs.f32 s0, s24 */
    s2 = (s24 * s27); /* 0x25690: vmul.f32 s2, s24, s27 */
    fn = (s0 < s1); fz = (s0 == s1); fv = (s0 != s0 || s1 != s1); fc = !fn; /* 0x25694: vcmpe.f32 s0, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25698: vmrs APSR_nzcv, fpscr */
    ; /* 0x2569c: itee lo */
    if (!c) { *(float *)(r7 + (80)) = s18; } /* 0x2569e: vstrlo s18, [r7, #80] */
    if (c) { s0 = 1.000000e+00f; } /* 0x256a2: vmovhs.f32 s0, #1.000000e+00 */
    if (c) { *(float *)(r7 + (80)) = s0; } /* 0x256a6: vstrhs s0, [r7, #80] */
    s1 = *(float *)(r7 + (80)); /* 0x256aa: vldr s1, [r7, #80] */
    s0 = *(float *)(r7 + (88)); /* 0x256ae: vldr s0, [r7, #88] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x256b2: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x256b6: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L256da; } /* 0x256ba: ble 0x256da */
    s3 = *(float *)(r7 + (60)); /* 0x256bc: vldr s3, [r7, #60] */
    s4 = 1.000000e+00f; /* 0x256c0: vmov.f32 s4, #1.000000e+00 */
    s0 = (s3 * s0); /* 0x256c4: vmul.f32 s0, s3, s0 */
    s3 = (s4 - s3); /* 0x256c8: vsub.f32 s3, s4, s3 */
    s0 = s0 + (s3 * s1); /* 0x256cc: vmla.f32 s0, s3, s1 */
    *(float *)(r7 + (84)) = s0; /* 0x256d0: vstr s0, [r7, #84] */
    *(float *)(r7 + (76)) = s18; /* 0x256d4: vstr s18, [r7, #76] */
    goto L2572a; /* 0x256d8: b 0x2572a */
L256da: s3 = *(float *)(r7 + (76)); /* 0x256da: vldr s3, [r7, #76] */
    s4 = *(float *)(r7 + (72)); /* 0x256de: vldr s4, [r7, #72] */
    fn = (s3 < s4); fz = (s3 == s4); fv = (s3 != s3 || s4 != s4); fc = !fn; /* 0x256e2: vcmpe.f32 s3, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x256e6: vmrs APSR_nzcv, fpscr */
    if (c && !z) { goto L256fe; } /* 0x256ea: bhi 0x256fe */
    s1 = 1.000000e+00f; /* 0x256ec: vmov.f32 s1, #1.000000e+00 */
    *(float *)(r7 + (84)) = s0; /* 0x256f0: vstr s0, [r7, #84] */
    s1 = (s3 + s1); /* 0x256f4: vadd.f32 s1, s3, s1 */
    *(float *)(r7 + (76)) = s1; /* 0x256f8: vstr s1, [r7, #76] */
    goto L2572a; /* 0x256fc: b 0x2572a */
L256fe: fn = (s3 < s4); fz = (s3 == s4); fv = (s3 != s3 || s4 != s4); fc = !fn; /* 0x256fe: vcmpe.f32 s3, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25702: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L2572a; } /* 0x25706: ble 0x2572a */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x25708: vcmpe.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x2570c: vmrs APSR_nzcv, fpscr */
    if (c && !z) { goto L2572a; } /* 0x25710: bhi 0x2572a */
    s3 = *(float *)(r7 + (68)); /* 0x25712: vldr s3, [r7, #68] */
    s4 = 1.000000e+00f; /* 0x25716: vmov.f32 s4, #1.000000e+00 */
    s0 = (s3 * s0); /* 0x2571a: vmul.f32 s0, s3, s0 */
    s3 = (s4 - s3); /* 0x2571e: vsub.f32 s3, s4, s3 */
    s0 = s0 + (s3 * s1); /* 0x25722: vmla.f32 s0, s3, s1 */
    *(float *)(r7 + (84)) = s0; /* 0x25726: vstr s0, [r7, #84] */
L2572a: s0 = *(float *)(r7 + (84)); /* 0x2572a: vldr s0, [r7, #84] */
    r0 = (uintptr_t)((uint8_t *)state + 244); /* 0x2572e: ldr r0, [pc, #0xb8] */
    *(float *)(r7 + (88)) = s0; /* 0x25730: vstr s0, [r7, #88] */
    s2 = (s2 * s0); /* 0x25734: vmul.f32 s2, s2, s0 */
    r2 = r0 - (0x20); /* 0x25738: sub.w r2, r0, #0x20 */
    r1 = r0 + (0x10); /* 0x2573c: add.w r1, r0, #0x10 */
    *(float *)(r0 + (0)) = s2; /* 0x25740: vstr s2, [r0] */
    s0 = *(float *)(r2 + (0)); /* 0x25744: vldr s0, [r2] */
    s14 = *(float *)(r2 + (4)); /* 0x25748: vldr s14, [r2, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x2574c: vldr s3, [r0, #4] */
    r3 = r0 - (0x10); /* 0x25750: sub.w r3, r0, #0x10 */
    goto L257ec; /* 0x25754: b 0x257ec */
L257ec: s0 = (s2 * s0); /* 0x257ec: vmul.f32 s0, s2, s0 */
    s13 = *(float *)(r2 + (8)); /* 0x257f0: vldr s13, [r2, #8] */
    s4 = *(float *)(r0 + (8)); /* 0x257f4: vldr s4, [r0, #8] */
    s9 = *(float *)(r2 + (12)); /* 0x257f8: vldr s9, [r2, #12] */
    s0 = s0 + (s3 * s14); /* 0x257fc: vmla.f32 s0, s3, s14 */
    s12 = *(float *)(r0 + (12)); /* 0x25800: vldr s12, [r0, #12] */
    s8 = *(float *)(r3 + (4)); /* 0x25804: vldr s8, [r3, #4] */
    s5 = *(float *)(r1 + (4)); /* 0x25808: vldr s5, [r1, #4] */
    s1 = *(float *)(r3 + (8)); /* 0x2580c: vldr s1, [r3, #8] */
    s6 = *(float *)(r1 + (8)); /* 0x25810: vldr s6, [r1, #8] */
    s0 = s0 + (s4 * s13); /* 0x25814: vmla.f32 s0, s4, s13 */
    s11 = *(float *)(r1 + (12)); /* 0x25818: vldr s11, [r1, #12] */
    s10 = *(float *)(r3 + (12)); /* 0x2581c: vldr s10, [r3, #12] */
    s7 = *(float *)(r3 + (0)); /* 0x25820: vldr s7, [r3] */
    s20 = 2.000000e+00f; /* 0x25824: vmov.f32 s20, #2.000000e+00 */
    s19 = 1.000000e+00f; /* 0x25828: vmov.f32 s19, #1.000000e+00 */
    s0 = s0 + (s12 * s9); /* 0x2582c: vmla.f32 s0, s12, s9 */
    s16 = 5.000000e-01f; /* 0x25830: vmov.f32 s16, #5.000000e-01 */
    s0 = s0 - (s5 * s8); /* 0x25834: vmls.f32 s0, s5, s8 */
    s0 = s0 - (s6 * s1); /* 0x25838: vmls.f32 s0, s6, s1 */
    s0 = s0 - (s11 * s10); /* 0x2583c: vmls.f32 s0, s11, s10 */
    s1 = (s0 / s7); /* 0x25840: vdiv.f32 s1, s0, s7 */
    *(float *)(r1 + (0)) = s1; /* 0x25844: vstr s1, [r1] */
    *(float *)(r0 + (12)) = s4; /* 0x25848: vstr s4, [r0, #12] */
    *(float *)(r0 + (8)) = s3; /* 0x2584c: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x25850: vstr s2, [r0, #4] */
    *(float *)(r1 + (12)) = s6; /* 0x25854: vstr s6, [r1, #12] */
    *(float *)(r1 + (8)) = s5; /* 0x25858: vstr s5, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x2585c: vstr s1, [r1, #4] */
    *(float *)(r7 + (36)) = s1; /* 0x25860: vstr s1, [r7, #36] */
    s0 = *(float *)(r7 + (32)); /* 0x25864: vldr s0, [r7, #32] */
    s2 = 3.000000e+00f; /* 0x25868: vmov.f32 s2, #3.000000e+00 */
    s3 = (s1 - s0); /* 0x2586c: vsub.f32 s3, s1, s0 */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x25870: vcmpe.f32 s0, #0 */
    s1 = (s3 / s2); /* 0x25874: vdiv.f32 s1, s3, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25878: vmrs APSR_nzcv, fpscr */
    s23 = s0; /* 0x2587c: vmov.f32 s23, s0 */
    s17 = s0; /* 0x25880: vmov.f32 s17, s0 */
    s23 = s23 + (s1 * s20); /* 0x25884: vmla.f32 s23, s1, s20 */
    s17 = s17 + (s1 * s2); /* 0x25888: vmla.f32 s17, s1, s2 */
    s22 = (s0 + s1); /* 0x2588c: vadd.f32 s22, s0, s1 */
    if (z || n != v) { goto L258a8; } /* 0x25890: ble 0x258a8 */
    s1 = -2.000000e+00f; /* 0x25892: vmov.f32 s1, #-2.000000e+00 */
    s0 = (s0 * s1); /* 0x25896: vmul.f32 s0, s0, s1 */
    s0 = stock_drive_exp(s0); /* 0x2589a: bl 0x23af8 */
    s0 = (s19 - s0); /* 0x2589e: vsub.f32 s0, s19, s0 */
    s21 = (s0 * s16); /* 0x258a2: vmul.f32 s21, s0, s16 */
    goto L258bc; /* 0x258a6: b 0x258bc */
L258a8: s0 = (s0 * s20); /* 0x258a8: vmul.f32 s0, s0, s20 */
    s0 = stock_drive_exp(s0); /* 0x258ac: bl 0x23af8 */
    s0 = (s19 - s0); /* 0x258b0: vsub.f32 s0, s19, s0 */
    s1 = -5.000000e-01f; /* 0x258b4: vmov.f32 s1, #-5.000000e-01 */
    s21 = (s0 * s1); /* 0x258b8: vmul.f32 s21, s0, s1 */
L258bc: fn = (s22 < 0.0f); fz = (s22 == 0.0f); fv = (s22 != s22 || 0.0f != 0.0f); fc = !fn; /* 0x258bc: vcmpe.f32 s22, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x258c0: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L258dc; } /* 0x258c4: ble 0x258dc */
    s0 = -2.000000e+00f; /* 0x258c6: vmov.f32 s0, #-2.000000e+00 */
    s0 = (s22 * s0); /* 0x258ca: vmul.f32 s0, s22, s0 */
    s0 = stock_drive_exp(s0); /* 0x258ce: bl 0x23af8 */
    s0 = (s19 - s0); /* 0x258d2: vsub.f32 s0, s19, s0 */
    s22 = (s0 * s16); /* 0x258d6: vmul.f32 s22, s0, s16 */
    goto L258f0; /* 0x258da: b 0x258f0 */
L258dc: s0 = (s22 * s20); /* 0x258dc: vmul.f32 s0, s22, s20 */
    s0 = stock_drive_exp(s0); /* 0x258e0: bl 0x23af8 */
    s0 = (s19 - s0); /* 0x258e4: vsub.f32 s0, s19, s0 */
    s1 = -5.000000e-01f; /* 0x258e8: vmov.f32 s1, #-5.000000e-01 */
    s22 = (s0 * s1); /* 0x258ec: vmul.f32 s22, s0, s1 */
L258f0: fn = (s23 < 0.0f); fz = (s23 == 0.0f); fv = (s23 != s23 || 0.0f != 0.0f); fc = !fn; /* 0x258f0: vcmpe.f32 s23, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x258f4: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L25910; } /* 0x258f8: ble 0x25910 */
    s0 = -2.000000e+00f; /* 0x258fa: vmov.f32 s0, #-2.000000e+00 */
    s0 = (s23 * s0); /* 0x258fe: vmul.f32 s0, s23, s0 */
    s0 = stock_drive_exp(s0); /* 0x25902: bl 0x23af8 */
    s0 = (s19 - s0); /* 0x25906: vsub.f32 s0, s19, s0 */
    s23 = (s0 * s16); /* 0x2590a: vmul.f32 s23, s0, s16 */
    goto L25924; /* 0x2590e: b 0x25924 */
L25910: s0 = (s23 * s20); /* 0x25910: vmul.f32 s0, s23, s20 */
    s0 = stock_drive_exp(s0); /* 0x25914: bl 0x23af8 */
    s0 = (s19 - s0); /* 0x25918: vsub.f32 s0, s19, s0 */
    s1 = -5.000000e-01f; /* 0x2591c: vmov.f32 s1, #-5.000000e-01 */
    s23 = (s0 * s1); /* 0x25920: vmul.f32 s23, s0, s1 */
L25924: fn = (s17 < 0.0f); fz = (s17 == 0.0f); fv = (s17 != s17 || 0.0f != 0.0f); fc = !fn; /* 0x25924: vcmpe.f32 s17, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x25928: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L25944; } /* 0x2592c: ble 0x25944 */
    s0 = -2.000000e+00f; /* 0x2592e: vmov.f32 s0, #-2.000000e+00 */
    s0 = (s17 * s0); /* 0x25932: vmul.f32 s0, s17, s0 */
    s0 = stock_drive_exp(s0); /* 0x25936: bl 0x23af8 */
    s0 = (s19 - s0); /* 0x2593a: vsub.f32 s0, s19, s0 */
    s17 = (s0 * s16); /* 0x2593e: vmul.f32 s17, s0, s16 */
    goto L25958; /* 0x25942: b 0x25958 */
L25944: s0 = (s17 * s20); /* 0x25944: vmul.f32 s0, s17, s20 */
    s0 = stock_drive_exp(s0); /* 0x25948: bl 0x23af8 */
    s0 = (s19 - s0); /* 0x2594c: vsub.f32 s0, s19, s0 */
    s1 = -5.000000e-01f; /* 0x25950: vmov.f32 s1, #-5.000000e-01 */
    s17 = (s0 * s1); /* 0x25954: vmul.f32 s17, s0, s1 */
L25958: r1 = (uintptr_t)((uint8_t *)state + 912); /* 0x25958: ldr r1, [pc, #0x3fc] */
    r2 = 0x90; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x2595a: movs r2, #0x90 */
    s16 = s18; /* 0x2595c: vmov.f32 s16, s18 */
    r4 = r1; /* 0x25960: mov r4, r1 */
    r0 = r4 + (0x10); /* 0x25962: add.w r0, r4, #0x10 */
    memmove((void*)r0, (const void*)r1, r2); /* 0x25966: bl 0x238b2 */
    *(float *)(r4 + (12)) = s21; /* 0x2596a: vstr s21, [r4, #12] */
    *(float *)(r4 + (8)) = s22; /* 0x2596e: vstr s22, [r4, #8] */
    r3 = (uintptr_t)((const uint8_t *)fir_coefficients + 0); /* 0x25972: ldr r3, [pc, #0x3e8] */
    r2 = 0x27; z = (r2 == 0); n = ((int32_t)r2 < 0); /* 0x25974: movs r2, #0x27 */
    *(float *)(r4 + (4)) = s23; /* 0x25976: vstr s23, [r4, #4] */
    *(float *)(r4 + (0)) = s17; /* 0x2597a: vstr s17, [r4] */
    ; /* 0x2597e: nop  */
L25980: r0 = r3 + (((uint32_t)r2 << 2)); /* 0x25980: add.w r0, r3, r2, lsl #2 */
    r1 = r4 + (((uint32_t)r2 << 2)); /* 0x25984: add.w r1, r4, r2, lsl #2 */
    s2 = *(float *)(r0 + (0)); /* 0x25988: vldr s2, [r0] */
    s3 = *(float *)(r1 + (0)); /* 0x2598c: vldr s3, [r1] */
    s0 = *(float *)(r0 + (-4)); /* 0x25990: vldr s0, [r0, #-4] */
    s1 = *(float *)(r1 + (-4)); /* 0x25994: vldr s1, [r1, #-4] */
    s16 = s16 + (s2 * s3); /* 0x25998: vmla.f32 s16, s2, s3 */
    flags_sub(r2, 0x2, &n, &z, &c, &v); r2 = r2 - (0x2); /* 0x2599c: subs r2, r2, #0x2 */
    flags_sub(r2, 0xffffffff, &n, &z, &c, &v); /* 0x2599e: cmp.w r2, #0xffffffff */
    s16 = s16 + (s0 * s1); /* 0x259a2: vmla.f32 s16, s0, s1 */
    if (!z && n == v) { goto L25980; } /* 0x259a6: bgt 0x25980 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x259a8: ldr r0, [pc, #0x3b8] */
    s0 = *(float *)(r7 + (36)); /* 0x259aa: vldr s0, [r7, #36] */
    r1 = (uintptr_t)((uint8_t *)state + 300); /* 0x259ae: ldr r1, [pc, #0x3b0] */
    s16 = s16 + (s24 * s20); /* 0x259b0: vmla.f32 s16, s24, s20 */
    *(float *)(r0 + (32)) = s0; /* 0x259b4: vstr s0, [r0, #32] */
    r0 = r1 - (0x18); /* 0x259b8: sub.w r0, r1, #0x18 */
    *(float *)(r1 + (0)) = s16; /* 0x259bc: vstr s16, [r1] */
    s0 = *(float *)(r0 + (0)); /* 0x259c0: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x259c4: vldr s2, [r0, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x259c8: vldr s3, [r1, #4] */
    s1 = (s16 * s0); /* 0x259cc: vmul.f32 s1, s16, s0 */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x259d0: adds r0, #0x24 */
    r2 = r0 - (0x24); /* 0x259d2: sub.w r2, r0, #0x24 */
    s0 = *(float *)(r1 + (8)); /* 0x259d6: vldr s0, [r1, #8] */
    s1 = s1 + (s3 * s2); /* 0x259da: vmla.f32 s1, s3, s2 */
    s4 = *(float *)(r2 + (8)); /* 0x259de: vldr s4, [r2, #8] */
    r2 = r0 - (0x18); /* 0x259e2: sub.w r2, r0, #0x18 */
    s2 = *(float *)(r0 + (4)); /* 0x259e6: vldr s2, [r0, #4] */
    s5 = *(float *)(r2 + (4)); /* 0x259ea: vldr s5, [r2, #4] */
    r3 = r0 + (0xc); /* 0x259ee: add.w r3, r0, #0xc */
    s1 = s1 + (s0 * s4); /* 0x259f2: vmla.f32 s1, s0, s4 */
    s0 = *(float *)(r0 + (8)); /* 0x259f6: vldr s0, [r0, #8] */
    s4 = *(float *)(r2 + (8)); /* 0x259fa: vldr s4, [r2, #8] */
    s1 = s1 - (s2 * s5); /* 0x259fe: vmls.f32 s1, s2, s5 */
    s5 = *(float *)(r2 + (0)); /* 0x25a02: vldr s5, [r2] */
    r2 = r0 + (0x24); /* 0x25a06: add.w r2, r0, #0x24 */
    s1 = s1 - (s0 * s4); /* 0x25a0a: vmls.f32 s1, s0, s4 */
    s0 = (s1 / s5); /* 0x25a0e: vdiv.f32 s0, s1, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x25a12: vstr s0, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x25a16: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s16; /* 0x25a1a: vstr s16, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x25a1e: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x25a22: vstr s0, [r0, #4] */
    *(float *)(r2 + (0)) = s0; /* 0x25a26: vstr s0, [r2] */
    s2 = *(float *)(r3 + (0)); /* 0x25a2a: vldr s2, [r3] */
    s3 = *(float *)(r3 + (4)); /* 0x25a2e: vldr s3, [r3, #4] */
    s1 = *(float *)(r2 + (4)); /* 0x25a32: vldr s1, [r2, #4] */
    s2 = (s0 * s2); /* 0x25a36: vmul.f32 s2, s0, s2 */
    s5 = *(float *)(r3 + (8)); /* 0x25a3a: vldr s5, [r3, #8] */
    s4 = *(float *)(r2 + (8)); /* 0x25a3e: vldr s4, [r2, #8] */
    r1 = r0 + (0x30); /* 0x25a42: add.w r1, r0, #0x30 */
    s2 = s2 + (s1 * s3); /* 0x25a46: vmla.f32 s2, s1, s3 */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x25a4a: adds r0, #0x18 */
    s3 = *(float *)(r1 + (4)); /* 0x25a4c: vldr s3, [r1, #4] */
    s6 = *(float *)(r0 + (4)); /* 0x25a50: vldr s6, [r0, #4] */
    s2 = s2 + (s4 * s5); /* 0x25a54: vmla.f32 s2, s4, s5 */
    s4 = *(float *)(r1 + (8)); /* 0x25a58: vldr s4, [r1, #8] */
    s5 = *(float *)(r0 + (8)); /* 0x25a5c: vldr s5, [r0, #8] */
    s2 = s2 - (s3 * s6); /* 0x25a60: vmls.f32 s2, s3, s6 */
    s6 = *(float *)(r0 + (0)); /* 0x25a64: vldr s6, [r0] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x25a68: adds r0, #0x30 */
    s2 = s2 - (s4 * s5); /* 0x25a6a: vmls.f32 s2, s4, s5 */
    s5 = 3.500000e+00f; /* 0x25a6e: vmov.f32 s5, #3.500000e+00 */
    s4 = (s2 / s6); /* 0x25a72: vdiv.f32 s4, s2, s6 */
    *(float *)(r1 + (0)) = s4; /* 0x25a76: vstr s4, [r1] */
    *(float *)(r2 + (8)) = s1; /* 0x25a7a: vstr s1, [r2, #8] */
    s2 = (s4 * s5); /* 0x25a7e: vmul.f32 s2, s4, s5 */
    *(float *)(r2 + (4)) = s0; /* 0x25a82: vstr s0, [r2, #4] */
    *(float *)(r1 + (8)) = s3; /* 0x25a86: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s4; /* 0x25a8a: vstr s4, [r1, #4] */
    *(float *)(r0 + (0)) = s2; /* 0x25a8e: vstr s2, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25a92: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x25a94: vldr s1, [r0] */
    s0 = *(float *)(r0 + (4)); /* 0x25a98: vldr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25a9c: adds r0, #0xc */
    s1 = (s2 * s1); /* 0x25a9e: vmul.f32 s1, s2, s1 */
    s3 = *(float *)(r0 + (4)); /* 0x25aa2: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x25aa6: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25aaa: subs r0, #0xc */
    s1 = s1 + (s3 * s0); /* 0x25aac: vmla.f32 s1, s3, s0 */
    s5 = *(float *)(r0 + (8)); /* 0x25ab0: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 92); /* 0x25ab4: ldr r0, [pc, #0x2b0] */
    s6 = *(float *)(r0 + (0)); /* 0x25ab6: vldr s6, [r0] */
    r0 = r1 + (0x24); /* 0x25aba: add.w r0, r1, #0x24 */
    s0 = *(float *)(r0 + (4)); /* 0x25abe: vldr s0, [r0, #4] */
    s1 = s1 + (s4 * s5); /* 0x25ac2: vmla.f32 s1, s4, s5 */
    s4 = *(float *)(r0 + (8)); /* 0x25ac6: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 92); /* 0x25aca: ldr r0, [pc, #0x29c] */
    s5 = *(float *)(r0 + (4)); /* 0x25acc: vldr s5, [r0, #4] */
    s1 = s1 - (s0 * s6); /* 0x25ad0: vmls.f32 s1, s0, s6 */
    r0 = r1 + (0x24); /* 0x25ad4: add.w r0, r1, #0x24 */
    s1 = s1 - (s4 * s5); /* 0x25ad8: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x25adc: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25ae0: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x25ae2: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x25ae6: vstr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25aea: adds r0, #0xc */
    *(float *)(r0 + (8)) = s0; /* 0x25aec: vstr s0, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x25af0: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x25af4: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x25af6: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25afa: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x25afc: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x25b00: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25b04: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x25b06: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x25b0a: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x25b0e: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25b12: subs r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x25b14: vmla.f32 s0, s3, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x25b18: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 100); /* 0x25b1c: ldr r0, [pc, #0x24c] */
    s6 = *(float *)(r0 + (0)); /* 0x25b1e: vldr s6, [r0] */
    s0 = s0 + (s4 * s5); /* 0x25b22: vmla.f32 s0, s4, s5 */
    r0 = r1 + (0x48); /* 0x25b26: add.w r0, r1, #0x48 */
    s2 = *(float *)(r0 + (4)); /* 0x25b2a: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x25b2e: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 100); /* 0x25b32: ldr r0, [pc, #0x238] */
    s0 = s0 - (s2 * s6); /* 0x25b34: vmls.f32 s0, s2, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x25b38: vldr s5, [r0, #4] */
    r0 = r1 + (0x48); /* 0x25b3c: add.w r0, r1, #0x48 */
    s0 = s0 - (s4 * s5); /* 0x25b40: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x25b44: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25b48: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x25b4a: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x25b4e: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25b52: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x25b54: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x25b58: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x25b5c: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x25b5e: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25b62: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x25b64: vldr s1, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x25b68: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25b6c: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x25b6e: vmul.f32 s1, s0, s1 */
    s3 = *(float *)(r0 + (4)); /* 0x25b72: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x25b76: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25b7a: subs r0, #0xc */
    s1 = s1 + (s3 * s2); /* 0x25b7c: vmla.f32 s1, s3, s2 */
    s5 = *(float *)(r0 + (8)); /* 0x25b80: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 108); /* 0x25b84: ldr r0, [pc, #0x1e8] */
    s6 = *(float *)(r0 + (0)); /* 0x25b86: vldr s6, [r0] */
    s1 = s1 + (s4 * s5); /* 0x25b8a: vmla.f32 s1, s4, s5 */
    r0 = r1 + (0x6c); /* 0x25b8e: add.w r0, r1, #0x6c */
    s2 = *(float *)(r0 + (4)); /* 0x25b92: vldr s2, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x25b96: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 108); /* 0x25b9a: ldr r0, [pc, #0x1d4] */
    s1 = s1 - (s2 * s6); /* 0x25b9c: vmls.f32 s1, s2, s6 */
    s5 = *(float *)(r0 + (4)); /* 0x25ba0: vldr s5, [r0, #4] */
    r0 = r1 + (0x6c); /* 0x25ba4: add.w r0, r1, #0x6c */
    s1 = s1 - (s4 * s5); /* 0x25ba8: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x25bac: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25bb0: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x25bb2: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x25bb6: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25bba: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x25bbc: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x25bc0: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x25bc4: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x25bc6: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25bca: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x25bcc: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x25bd0: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25bd4: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x25bd6: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x25bda: vldr s3, [r0, #4] */
    s0 = s0 + (s3 * s2); /* 0x25bde: vmla.f32 s0, s3, s2 */
    s2 = *(float *)(r0 + (8)); /* 0x25be2: vldr s2, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25be6: subs r0, #0xc */
    s4 = *(float *)(r0 + (8)); /* 0x25be8: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 116); /* 0x25bec: ldr r0, [pc, #0x184] */
    s0 = s0 + (s2 * s4); /* 0x25bee: vmla.f32 s0, s2, s4 */
    s4 = *(float *)(r0 + (0)); /* 0x25bf2: vldr s4, [r0] */
    r0 = r1 + (0x90); /* 0x25bf6: add.w r0, r1, #0x90 */
    s2 = *(float *)(r0 + (4)); /* 0x25bfa: vldr s2, [r0, #4] */
    s0 = s0 - (s2 * s4); /* 0x25bfe: vmls.f32 s0, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x25c02: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 116); /* 0x25c06: ldr r0, [pc, #0x16c] */
    s5 = *(float *)(r0 + (4)); /* 0x25c08: vldr s5, [r0, #4] */
    r0 = r1 + (0x90); /* 0x25c0c: add.w r0, r1, #0x90 */
    s0 = s0 - (s4 * s5); /* 0x25c10: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x25c14: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25c18: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x25c1a: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x25c1e: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25c22: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x25c24: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x25c28: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x25c2c: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x25c2e: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25c32: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x25c34: vldr s1, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x25c38: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25c3c: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x25c3e: vmul.f32 s1, s0, s1 */
    s3 = *(float *)(r0 + (4)); /* 0x25c42: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x25c46: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25c4a: subs r0, #0xc */
    s1 = s1 + (s3 * s2); /* 0x25c4c: vmla.f32 s1, s3, s2 */
    s2 = *(float *)(r0 + (8)); /* 0x25c50: vldr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 124); /* 0x25c54: ldr r0, [pc, #0x120] */
    s1 = s1 + (s4 * s2); /* 0x25c56: vmla.f32 s1, s4, s2 */
    s4 = *(float *)(r0 + (0)); /* 0x25c5a: vldr s4, [r0] */
    r0 = r1 + (0xb4); /* 0x25c5e: add.w r0, r1, #0xb4 */
    s2 = *(float *)(r0 + (4)); /* 0x25c62: vldr s2, [r0, #4] */
    s1 = s1 - (s2 * s4); /* 0x25c66: vmls.f32 s1, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x25c6a: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 124); /* 0x25c6e: ldr r0, [pc, #0x108] */
    s5 = *(float *)(r0 + (4)); /* 0x25c70: vldr s5, [r0, #4] */
    r0 = r1 + (0xb4); /* 0x25c74: add.w r0, r1, #0xb4 */
    s1 = s1 - (s4 * s5); /* 0x25c78: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x25c7c: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25c80: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x25c82: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x25c86: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25c8a: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x25c8c: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x25c90: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x25c94: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x25c96: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25c9a: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x25c9c: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x25ca0: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25ca4: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x25ca6: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x25caa: vldr s3, [r0, #4] */
    s0 = s0 + (s3 * s2); /* 0x25cae: vmla.f32 s0, s3, s2 */
    s2 = *(float *)(r0 + (8)); /* 0x25cb2: vldr s2, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25cb6: subs r0, #0xc */
    s4 = *(float *)(r0 + (8)); /* 0x25cb8: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 132); /* 0x25cbc: ldr r0, [pc, #0xbc] */
    s0 = s0 + (s2 * s4); /* 0x25cbe: vmla.f32 s0, s2, s4 */
    s4 = *(float *)(r0 + (0)); /* 0x25cc2: vldr s4, [r0] */
    r0 = r1 + (0xd8); /* 0x25cc6: add.w r0, r1, #0xd8 */
    s2 = *(float *)(r0 + (4)); /* 0x25cca: vldr s2, [r0, #4] */
    s0 = s0 - (s2 * s4); /* 0x25cce: vmls.f32 s0, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x25cd2: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 132); /* 0x25cd6: ldr r0, [pc, #0xa4] */
    s5 = *(float *)(r0 + (4)); /* 0x25cd8: vldr s5, [r0, #4] */
    r0 = r1 + (0xd8); /* 0x25cdc: add.w r0, r1, #0xd8 */
    s0 = s0 - (s4 * s5); /* 0x25ce0: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x25ce4: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25ce8: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x25cea: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x25cee: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25cf2: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x25cf4: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x25cf8: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x25cfc: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x25cfe: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25d02: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x25d04: vldr s1, [r0] */
    s2 = (s0 * s1); /* 0x25d08: vmul.f32 s2, s0, s1 */
    s1 = *(float *)(r0 + (4)); /* 0x25d0c: vldr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25d10: adds r0, #0xc */
    s3 = *(float *)(r0 + (4)); /* 0x25d12: vldr s3, [r0, #4] */
    s2 = s2 + (s3 * s1); /* 0x25d16: vmla.f32 s2, s3, s1 */
    s1 = *(float *)(r0 + (8)); /* 0x25d1a: vldr s1, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25d1e: subs r0, #0xc */
    s4 = *(float *)(r0 + (8)); /* 0x25d20: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 140); /* 0x25d24: ldr r0, [pc, #0x58] */
    s2 = s2 + (s1 * s4); /* 0x25d26: vmla.f32 s2, s1, s4 */
    s4 = *(float *)(r0 + (0)); /* 0x25d2a: vldr s4, [r0] */
    r0 = r1 + (0xfc); /* 0x25d2e: add.w r0, r1, #0xfc */
    s1 = *(float *)(r0 + (4)); /* 0x25d32: vldr s1, [r0, #4] */
    s2 = s2 - (s1 * s4); /* 0x25d36: vmls.f32 s2, s1, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x25d3a: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 140); /* 0x25d3e: ldr r0, [pc, #0x40] */
    s5 = *(float *)(r0 + (4)); /* 0x25d40: vldr s5, [r0, #4] */
    r0 = r1 + (0xfc); /* 0x25d44: add.w r0, r1, #0xfc */
    s2 = s2 - (s4 * s5); /* 0x25d48: vmls.f32 s2, s4, s5 */
    *(float *)(r0 + (0)) = s2; /* 0x25d4c: vstr s2, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25d50: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x25d52: vstr s3, [r0, #8] */
    goto L25d84; /* 0x25d56: b 0x25d84 */
L25d84: *(float *)(r0 + (4)) = s0; /* 0x25d84: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25d88: adds r0, #0xc */
    *(float *)(r0 + (8)) = s1; /* 0x25d8a: vstr s1, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x25d8e: vstr s2, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x25d92: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s2; /* 0x25d94: vstr s2, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25d98: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x25d9a: vldr s0, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x25d9e: vldr s3, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25da2: adds r0, #0xc */
    s1 = (s2 * s0); /* 0x25da4: vmul.f32 s1, s2, s0 */
    s0 = *(float *)(r0 + (4)); /* 0x25da8: vldr s0, [r0, #4] */
    s1 = s1 + (s0 * s3); /* 0x25dac: vmla.f32 s1, s0, s3 */
    s3 = *(float *)(r0 + (8)); /* 0x25db0: vldr s3, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25db4: subs r0, #0xc */
    s4 = *(float *)(r0 + (8)); /* 0x25db6: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 148); /* 0x25dba: ldr r0, [pc, #0x308] */
    s1 = s1 + (s3 * s4); /* 0x25dbc: vmla.f32 s1, s3, s4 */
    s4 = *(float *)(r0 + (0)); /* 0x25dc0: vldr s4, [r0] */
    r0 = r1 + (0x120); /* 0x25dc4: add.w r0, r1, #0x120 */
    s3 = *(float *)(r0 + (4)); /* 0x25dc8: vldr s3, [r0, #4] */
    s1 = s1 - (s3 * s4); /* 0x25dcc: vmls.f32 s1, s3, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x25dd0: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 148); /* 0x25dd4: ldr r0, [pc, #0x2ec] */
    s5 = *(float *)(r0 + (4)); /* 0x25dd6: vldr s5, [r0, #4] */
    r0 = r1 + (0x120); /* 0x25dda: add.w r0, r1, #0x120 */
    s1 = s1 - (s4 * s5); /* 0x25dde: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x25de2: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25de6: subs r0, #0xc */
    *(float *)(r0 + (8)) = s0; /* 0x25de8: vstr s0, [r0, #8] */
    *(float *)(r0 + (4)) = s2; /* 0x25dec: vstr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25df0: adds r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x25df2: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x25df6: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x25dfa: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x25dfc: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25e00: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x25e02: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x25e06: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25e0a: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x25e0c: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x25e10: vldr s3, [r0, #4] */
    s4 = *(float *)(r0 + (8)); /* 0x25e14: vldr s4, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25e18: subs r0, #0xc */
    s0 = s0 + (s3 * s2); /* 0x25e1a: vmla.f32 s0, s3, s2 */
    s2 = *(float *)(r0 + (8)); /* 0x25e1e: vldr s2, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 156); /* 0x25e22: ldr r0, [pc, #0x2a4] */
    s0 = s0 + (s4 * s2); /* 0x25e24: vmla.f32 s0, s4, s2 */
    s4 = *(float *)(r0 + (0)); /* 0x25e28: vldr s4, [r0] */
    r0 = r1 + (0x144); /* 0x25e2c: add.w r0, r1, #0x144 */
    s2 = *(float *)(r0 + (4)); /* 0x25e30: vldr s2, [r0, #4] */
    s0 = s0 - (s2 * s4); /* 0x25e34: vmls.f32 s0, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x25e38: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 156); /* 0x25e3c: ldr r0, [pc, #0x288] */
    s5 = *(float *)(r0 + (4)); /* 0x25e3e: vldr s5, [r0, #4] */
    r0 = r1 + (0x144); /* 0x25e42: add.w r0, r1, #0x144 */
    s0 = s0 - (s4 * s5); /* 0x25e46: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x25e4a: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25e4e: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x25e50: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x25e54: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25e58: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x25e5a: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x25e5e: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x25e62: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x25e64: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25e68: subs r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x25e6a: vldr s1, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x25e6e: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25e72: adds r0, #0xc */
    s1 = (s0 * s1); /* 0x25e74: vmul.f32 s1, s0, s1 */
    s3 = *(float *)(r0 + (4)); /* 0x25e78: vldr s3, [r0, #4] */
    s1 = s1 + (s3 * s2); /* 0x25e7c: vmla.f32 s1, s3, s2 */
    s2 = *(float *)(r0 + (8)); /* 0x25e80: vldr s2, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25e84: subs r0, #0xc */
    s4 = *(float *)(r0 + (8)); /* 0x25e86: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 164); /* 0x25e8a: ldr r0, [pc, #0x240] */
    s1 = s1 + (s2 * s4); /* 0x25e8c: vmla.f32 s1, s2, s4 */
    s4 = *(float *)(r0 + (0)); /* 0x25e90: vldr s4, [r0] */
    r0 = r1 + (0x168); /* 0x25e94: add.w r0, r1, #0x168 */
    s2 = *(float *)(r0 + (4)); /* 0x25e98: vldr s2, [r0, #4] */
    s1 = s1 - (s2 * s4); /* 0x25e9c: vmls.f32 s1, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x25ea0: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 164); /* 0x25ea4: ldr r0, [pc, #0x224] */
    s5 = *(float *)(r0 + (4)); /* 0x25ea6: vldr s5, [r0, #4] */
    r0 = r1 + (0x168); /* 0x25eaa: add.w r0, r1, #0x168 */
    s1 = s1 - (s4 * s5); /* 0x25eae: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x25eb2: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25eb6: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x25eb8: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x25ebc: vstr s0, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25ec0: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x25ec2: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x25ec6: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x25eca: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s1; /* 0x25ecc: vstr s1, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25ed0: subs r0, #0xc */
    s0 = *(float *)(r0 + (0)); /* 0x25ed2: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x25ed6: vldr s2, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25eda: adds r0, #0xc */
    s0 = (s1 * s0); /* 0x25edc: vmul.f32 s0, s1, s0 */
    s3 = *(float *)(r0 + (4)); /* 0x25ee0: vldr s3, [r0, #4] */
    s0 = s0 + (s3 * s2); /* 0x25ee4: vmla.f32 s0, s3, s2 */
    s2 = *(float *)(r0 + (8)); /* 0x25ee8: vldr s2, [r0, #8] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25eec: subs r0, #0xc */
    s4 = *(float *)(r0 + (8)); /* 0x25eee: vldr s4, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 172); /* 0x25ef2: ldr r0, [pc, #0x1dc] */
    s0 = s0 + (s2 * s4); /* 0x25ef4: vmla.f32 s0, s2, s4 */
    s4 = *(float *)(r0 + (0)); /* 0x25ef8: vldr s4, [r0] */
    r0 = r1 + (0x18c); /* 0x25efc: add.w r0, r1, #0x18c */
    s2 = *(float *)(r0 + (4)); /* 0x25f00: vldr s2, [r0, #4] */
    s5 = *(float *)(r0 + (8)); /* 0x25f04: vldr s5, [r0, #8] */
    r0 = (uintptr_t)((uint8_t *)state + 172); /* 0x25f08: ldr r0, [pc, #0x1c4] */
    s0 = s0 - (s2 * s4); /* 0x25f0a: vmls.f32 s0, s2, s4 */
    s4 = *(float *)(r0 + (4)); /* 0x25f0e: vldr s4, [r0, #4] */
    r0 = r1 + (0x18c); /* 0x25f12: add.w r0, r1, #0x18c */
    s0 = s0 - (s5 * s4); /* 0x25f16: vmls.f32 s0, s5, s4 */
    *(float *)(r0 + (0)) = s0; /* 0x25f1a: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25f1e: subs r0, #0xc */
    *(float *)(r0 + (8)) = s3; /* 0x25f20: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x25f24: vstr s1, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25f28: adds r0, #0xc */
    *(float *)(r0 + (8)) = s2; /* 0x25f2a: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x25f2e: vstr s0, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x25f32: adds r0, #0x18 */
    *(float *)(r0 + (0)) = s0; /* 0x25f34: vstr s0, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x25f38: subs r0, #0xc */
    r1 = r0 + (0xc); /* 0x25f3a: add.w r1, r0, #0xc */
    s1 = *(float *)(r0 + (0)); /* 0x25f3e: vldr s1, [r0] */
    s3 = *(float *)(r0 + (4)); /* 0x25f42: vldr s3, [r0, #4] */
    s2 = *(float *)(r1 + (4)); /* 0x25f46: vldr s2, [r1, #4] */
    s1 = (s0 * s1); /* 0x25f4a: vmul.f32 s1, s0, s1 */
    s4 = *(float *)(r0 + (8)); /* 0x25f4e: vldr s4, [r0, #8] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25f52: adds r0, #0xc */
    r1 = (uintptr_t)((uint8_t *)state + 180); /* 0x25f54: ldr r1, [pc, #0x17c] */
    s1 = s1 + (s2 * s3); /* 0x25f56: vmla.f32 s1, s2, s3 */
    s3 = *(float *)(r0 + (8)); /* 0x25f5a: vldr s3, [r0, #8] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x25f5e: adds r0, #0xc */
    s5 = *(float *)(r1 + (4)); /* 0x25f60: vldr s5, [r1, #4] */
    s1 = s1 + (s3 * s4); /* 0x25f64: vmla.f32 s1, s3, s4 */
    s4 = *(float *)(r1 + (0)); /* 0x25f68: vldr s4, [r1] */
    s3 = *(float *)(r0 + (4)); /* 0x25f6c: vldr s3, [r0, #4] */
    r1 = r0 - (0xc); /* 0x25f70: sub.w r1, r0, #0xc */
    s1 = s1 - (s3 * s4); /* 0x25f74: vmls.f32 s1, s3, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x25f78: vldr s4, [r0, #8] */
    s1 = s1 - (s4 * s5); /* 0x25f7c: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x25f80: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s2; /* 0x25f84: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x25f88: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s3; /* 0x25f8c: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x25f90: vstr s1, [r0, #4] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x25f94: adds r0, #0x18 */
    r2 = (uintptr_t)((uint8_t *)state + 188); /* 0x25f96: ldr r2, [pc, #0x140] */
    r1 = r0 - (0xc); /* 0x25f98: sub.w r1, r0, #0xc */
    *(float *)(r0 + (0)) = s1; /* 0x25f9c: vstr s1, [r0] */
    s0 = *(float *)(r1 + (0)); /* 0x25fa0: vldr s0, [r1] */
    s2 = *(float *)(r1 + (4)); /* 0x25fa4: vldr s2, [r1, #4] */
    s3 = *(float *)(r0 + (4)); /* 0x25fa8: vldr s3, [r0, #4] */
    s0 = (s1 * s0); /* 0x25fac: vmul.f32 s0, s1, s0 */
    s4 = *(float *)(r1 + (8)); /* 0x25fb0: vldr s4, [r1, #8] */
    r1 = r0 + (0xc); /* 0x25fb4: add.w r1, r0, #0xc */
    s5 = *(float *)(r2 + (4)); /* 0x25fb8: vldr s5, [r2, #4] */
    s0 = s0 + (s3 * s2); /* 0x25fbc: vmla.f32 s0, s3, s2 */
    s2 = *(float *)(r0 + (8)); /* 0x25fc0: vldr s2, [r0, #8] */
    s0 = s0 + (s2 * s4); /* 0x25fc4: vmla.f32 s0, s2, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x25fc8: vldr s4, [r2] */
    s2 = *(float *)(r1 + (4)); /* 0x25fcc: vldr s2, [r1, #4] */
    flags_add(r2, 0x8, &n, &z, &c, &v); r2 = r2 + (0x8); /* 0x25fd0: adds r2, #0x8 */
    s0 = s0 - (s2 * s4); /* 0x25fd2: vmls.f32 s0, s2, s4 */
    s4 = *(float *)(r1 + (8)); /* 0x25fd6: vldr s4, [r1, #8] */
    s0 = s0 - (s4 * s5); /* 0x25fda: vmls.f32 s0, s4, s5 */
    *(float *)(r1 + (0)) = s0; /* 0x25fde: vstr s0, [r1] */
    *(float *)(r0 + (8)) = s3; /* 0x25fe2: vstr s3, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x25fe6: vstr s1, [r0, #4] */
    *(float *)(r1 + (8)) = s2; /* 0x25fea: vstr s2, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x25fee: vstr s0, [r1, #4] */
    r1 = r0 + (0x24); /* 0x25ff2: add.w r1, r0, #0x24 */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x25ff6: adds r0, #0x18 */
    *(float *)(r1 + (0)) = s0; /* 0x25ff8: vstr s0, [r1] */
    s1 = *(float *)(r0 + (0)); /* 0x25ffc: vldr s1, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x26000: vldr s2, [r0, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x26004: vldr s3, [r1, #4] */
    s1 = (s0 * s1); /* 0x26008: vmul.f32 s1, s0, s1 */
    s4 = *(float *)(r0 + (8)); /* 0x2600c: vldr s4, [r0, #8] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x26010: adds r0, #0x18 */
    s5 = *(float *)(r2 + (4)); /* 0x26012: vldr s5, [r2, #4] */
    s1 = s1 + (s3 * s2); /* 0x26016: vmla.f32 s1, s3, s2 */
    s2 = *(float *)(r1 + (8)); /* 0x2601a: vldr s2, [r1, #8] */
    s1 = s1 + (s2 * s4); /* 0x2601e: vmla.f32 s1, s2, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x26022: vldr s4, [r2] */
    s2 = *(float *)(r0 + (4)); /* 0x26026: vldr s2, [r0, #4] */
    s1 = s1 - (s2 * s4); /* 0x2602a: vmls.f32 s1, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x2602e: vldr s4, [r0, #8] */
    s1 = s1 - (s4 * s5); /* 0x26032: vmls.f32 s1, s4, s5 */
    *(float *)(r0 + (0)) = s1; /* 0x26036: vstr s1, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x2603a: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s0; /* 0x2603e: vstr s0, [r1, #4] */
    *(float *)(r0 + (8)) = s2; /* 0x26042: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s1; /* 0x26046: vstr s1, [r0, #4] */
    r1 = r0 + (0x18); /* 0x2604a: add.w r1, r0, #0x18 */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x2604e: adds r0, #0xc */
    *(float *)(r1 + (0)) = s1; /* 0x26050: vstr s1, [r1] */
    s0 = *(float *)(r0 + (0)); /* 0x26054: vldr s0, [r0] */
    s2 = *(float *)(r0 + (4)); /* 0x26058: vldr s2, [r0, #4] */
    s3 = *(float *)(r1 + (4)); /* 0x2605c: vldr s3, [r1, #4] */
    s0 = (s1 * s0); /* 0x26060: vmul.f32 s0, s1, s0 */
    s4 = *(float *)(r0 + (8)); /* 0x26064: vldr s4, [r0, #8] */
    flags_add(r0, 0x18, &n, &z, &c, &v); r0 = r0 + (0x18); /* 0x26068: adds r0, #0x18 */
    flags_add(r2, 0x8, &n, &z, &c, &v); r2 = r2 + (0x8); /* 0x2606a: adds r2, #0x8 */
    s0 = s0 + (s3 * s2); /* 0x2606c: vmla.f32 s0, s3, s2 */
    s2 = *(float *)(r1 + (8)); /* 0x26070: vldr s2, [r1, #8] */
    s5 = *(float *)(r2 + (4)); /* 0x26074: vldr s5, [r2, #4] */
    s0 = s0 + (s2 * s4); /* 0x26078: vmla.f32 s0, s2, s4 */
    s4 = *(float *)(r2 + (0)); /* 0x2607c: vldr s4, [r2] */
    s2 = *(float *)(r0 + (4)); /* 0x26080: vldr s2, [r0, #4] */
    s0 = s0 - (s2 * s4); /* 0x26084: vmls.f32 s0, s2, s4 */
    s4 = *(float *)(r0 + (8)); /* 0x26088: vldr s4, [r0, #8] */
    s0 = s0 - (s4 * s5); /* 0x2608c: vmls.f32 s0, s4, s5 */
    *(float *)(r0 + (0)) = s0; /* 0x26090: vstr s0, [r0] */
    *(float *)(r1 + (8)) = s3; /* 0x26094: vstr s3, [r1, #8] */
    *(float *)(r1 + (4)) = s1; /* 0x26098: vstr s1, [r1, #4] */
    s1 = 0x1.9000000000000p+8f; /* 0x2609c: vldr s1, [pc, #60] */
    *(float *)(r0 + (8)) = s2; /* 0x260a0: vstr s2, [r0, #8] */
    *(float *)(r0 + (4)) = s0; /* 0x260a4: vstr s0, [r0, #4] */
    s0 = (s0 * s1); /* 0x260a8: vmul.f32 s0, s0, s1 */
    *(float *)(r6 + (0)) = s0; /* 0x260ac: vstr s0, [r6] */
    *(float *)(r6 + (4)) = s0; /* 0x260b0: vstr s0, [r6, #4] */
L260b4: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x260b4: adds r5, r5, #0x2 */
    flags_sub(r5, r8, &n, &z, &c, &v); /* 0x260b6: cmp r5, r8 */
    if (n != v) { goto L25410; } /* 0x260b8: blt.w 0x25410 */
    ; /* 0x260bc: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x260c0: pop.w {r4, r5, r6, r7, r8, r9, r10, pc} */
}

AMPERO_EFFECT(init, process);
