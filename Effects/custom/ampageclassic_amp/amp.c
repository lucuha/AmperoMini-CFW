/* C transcription of AmpageClassic. Stock AMP SHA-256: d4634942792400652a1b1269301a9a132089e4aa45fb2834da8632615f1c3546 */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[88];

#include "filters.h"
static const float gain_and_tone_curve[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x1.05186e0000000p-8f,
    0x1.05186e0000000p-7f, 0x1.87a4a40000000p-7f, 0x1.05186e0000000p-6f, 0x1.465e8a0000000p-6f,
    0x1.87a4a40000000p-6f, 0x1.c8eac00000000p-6f, 0x1.051a860000000p-5f, 0x1.25bd940000000p-5f,
    0x1.4660a20000000p-5f, 0x1.6703b00000000p-5f, 0x1.87a6be0000000p-5f, 0x1.a849cc0000000p-5f,
    0x1.c8ecd80000000p-5f, 0x1.e98fe60000000p-5f, 0x1.05197a0000000p-4f, 0x1.156b000000000p-4f,
    0x1.25bc880000000p-4f, 0x1.360e0e0000000p-4f, 0x1.465f960000000p-4f, 0x1.56b11c0000000p-4f,
    0x1.6702a40000000p-4f, 0x1.77542a0000000p-4f, 0x1.87a6be0000000p-4f, 0x1.97f8440000000p-4f,
    0x1.a849cc0000000p-4f, 0x1.b89b520000000p-4f, 0x1.c8ecd80000000p-4f, 0x1.d93e600000000p-4f,
    0x1.e98fe60000000p-4f, 0x1.f9e16e0000000p-4f, 0x1.05197a0000000p-3f, 0x1.0d423e0000000p-3f,
    0x1.156b000000000p-3f, 0x1.1d93c40000000p-3f, 0x1.25bc880000000p-3f, 0x1.2de54c0000000p-3f,
    0x1.360e0e0000000p-3f, 0x1.3e36d20000000p-3f, 0x1.46601c0000000p-3f, 0x1.4e88e00000000p-3f,
    0x1.56b1a20000000p-3f, 0x1.5eda660000000p-3f, 0x1.67032a0000000p-3f, 0x1.6f2bec0000000p-3f,
    0x1.7754b00000000p-3f, 0x1.7f7d740000000p-3f, 0x1.87a6380000000p-3f, 0x1.8fcefa0000000p-3f,
    0x1.97f7be0000000p-3f, 0x1.a020820000000p-3f, 0x1.a849440000000p-3f, 0x1.b072080000000p-3f,
    0x1.b89acc0000000p-3f, 0x1.c0c4160000000p-3f, 0x1.c8ecd80000000p-3f, 0x1.d1159c0000000p-3f,
    0x1.d93e600000000p-3f, 0x1.e167240000000p-3f, 0x1.e98fe60000000p-3f, 0x1.f1b8aa0000000p-3f,
    0x1.f9e16e0000000p-3f, 0x1.0105180000000p-2f, 0x1.05197a0000000p-2f, 0x1.092ddc0000000p-2f,
    0x1.0d423e0000000p-2f, 0x1.1156a00000000p-2f, 0x1.156b000000000p-2f, 0x1.197f620000000p-2f,
    0x1.1d93c40000000p-2f, 0x1.21a86a0000000p-2f, 0x1.25bcca0000000p-2f, 0x1.29d12c0000000p-2f,
    0x1.2de58e0000000p-2f, 0x1.31f9f00000000p-2f, 0x1.360e520000000p-2f, 0x1.3a22b40000000p-2f,
    0x1.3e37160000000p-2f, 0x1.424b760000000p-2f, 0x1.465fd80000000p-2f, 0x1.4a743a0000000p-2f,
    0x1.4e889c0000000p-2f, 0x1.529cfe0000000p-2f, 0x1.56b1600000000p-2f, 0x1.5ac5c20000000p-2f,
    0x1.5eda220000000p-2f, 0x1.62eec80000000p-2f, 0x1.67032a0000000p-2f, 0x1.6b178c0000000p-2f,
    0x1.6f2bec0000000p-2f, 0x1.73404e0000000p-2f, 0x1.7754b00000000p-2f, 0x1.7b69120000000p-2f,
    0x1.7f7d740000000p-2f, 0x1.8391d60000000p-2f, 0x1.87a6380000000p-2f, 0x1.8bba980000000p-2f,
    0x1.8fcefa0000000p-2f, 0x1.93e35c0000000p-2f, 0x1.97f7be0000000p-2f, 0x1.9c0c200000000p-2f,
    0x1.a020c40000000p-2f, 0x1.a435260000000p-2f, 0x1.a849880000000p-2f, 0x1.ac5dea0000000p-2f,
    0x1.b0724c0000000p-2f, 0x1.b486ae0000000p-2f, 0x1.b89b0e0000000p-2f, 0x1.bcaf700000000p-2f,
    0x1.c0c3d20000000p-2f, 0x1.c4d8340000000p-2f, 0x1.c8ec960000000p-2f, 0x1.cd00f80000000p-2f,
    0x1.d1155a0000000p-2f, 0x1.d529ba0000000p-2f, 0x1.d93e1c0000000p-2f, 0x1.dd527e0000000p-2f,
    0x1.e167240000000p-2f, 0x1.e57b840000000p-2f, 0x1.e98fe60000000p-2f, 0x1.eda4480000000p-2f,
    0x1.f1b8aa0000000p-2f, 0x1.f5cd0c0000000p-2f, 0x1.f9e16e0000000p-2f, 0x1.fdf5d00000000p-2f,
    0x1.0105180000000p-1f, 0x1.030f4a0000000p-1f, 0x1.05197a0000000p-1f, 0x1.0723aa0000000p-1f,
    0x1.092ddc0000000p-1f, 0x1.0b380c0000000p-1f, 0x1.0d423e0000000p-1f, 0x1.0f4c6e0000000p-1f,
    0x1.1156c00000000p-1f, 0x1.1360f20000000p-1f, 0x1.156b220000000p-1f, 0x1.1775540000000p-1f,
    0x1.197f840000000p-1f, 0x1.1b89b60000000p-1f, 0x1.1d93e60000000p-1f, 0x1.1f9e160000000p-1f,
    0x1.21a8480000000p-1f, 0x1.23b2780000000p-1f, 0x1.25bcaa0000000p-1f, 0x1.27c6da0000000p-1f,
    0x1.29d10c0000000p-1f, 0x1.2bdb3c0000000p-1f, 0x1.2de56c0000000p-1f, 0x1.2fef9e0000000p-1f,
    0x1.31f9f00000000p-1f, 0x1.3404200000000p-1f, 0x1.360e520000000p-1f, 0x1.3818820000000p-1f,
    0x1.3a22b40000000p-1f, 0x1.3c2ce40000000p-1f, 0x1.3e37160000000p-1f, 0x1.4041460000000p-1f,
    0x1.424b760000000p-1f, 0x1.4455a80000000p-1f, 0x1.465fd80000000p-1f, 0x1.486a0a0000000p-1f,
    0x1.4a743a0000000p-1f, 0x1.4c7e6c0000000p-1f, 0x1.4e889c0000000p-1f, 0x1.5092ee0000000p-1f,
    0x1.529d200000000p-1f, 0x1.54a7500000000p-1f, 0x1.56b1820000000p-1f, 0x1.58bbb20000000p-1f,
    0x1.5ac5e20000000p-1f, 0x1.5cd0140000000p-1f, 0x1.5eda440000000p-1f, 0x1.60e4760000000p-1f,
    0x1.62eea60000000p-1f, 0x1.64f8d80000000p-1f, 0x1.6703080000000p-1f, 0x1.690d380000000p-1f,
    0x1.6b176a0000000p-1f, 0x1.6d219a0000000p-1f, 0x1.6f2bcc0000000p-1f, 0x1.71361e0000000p-1f,
    0x1.73404e0000000p-1f, 0x1.754a800000000p-1f, 0x1.7754b00000000p-1f, 0x1.795ee20000000p-1f,
    0x1.7b69120000000p-1f, 0x1.7d73420000000p-1f, 0x1.7f7d740000000p-1f, 0x1.8187a40000000p-1f,
    0x1.8391d60000000p-1f, 0x1.859c060000000p-1f, 0x1.87a6380000000p-1f, 0x1.89b0680000000p-1f,
    0x1.8bba980000000p-1f, 0x1.8dc4ca0000000p-1f, 0x1.8fcefa0000000p-1f, 0x1.91d94e0000000p-1f,
    0x1.93e37e0000000p-1f, 0x1.95edae0000000p-1f, 0x1.97f7e00000000p-1f, 0x1.9a02100000000p-1f,
    0x1.9c0c420000000p-1f, 0x1.9e16720000000p-1f, 0x1.a020a40000000p-1f, 0x1.a22ad40000000p-1f,
    0x1.a435040000000p-1f, 0x1.a63f360000000p-1f, 0x1.a849660000000p-1f, 0x1.aa53980000000p-1f,
    0x1.ac5dc80000000p-1f, 0x1.ae67fa0000000p-1f, 0x1.b0724c0000000p-1f, 0x1.b27c7c0000000p-1f,
    0x1.b486ae0000000p-1f, 0x1.b690de0000000p-1f, 0x1.b89b0e0000000p-1f, 0x1.baa5400000000p-1f,
    0x1.bcaf700000000p-1f, 0x1.beb9a20000000p-1f, 0x1.c0c3d20000000p-1f, 0x1.c2ce040000000p-1f,
    0x1.c4d8340000000p-1f, 0x1.c6e2640000000p-1f, 0x1.c8ec960000000p-1f, 0x1.caf6c60000000p-1f,
    0x1.cd00f80000000p-1f, 0x1.cf0b280000000p-1f, 0x1.d1157a0000000p-1f, 0x1.d31fac0000000p-1f,
    0x1.d529dc0000000p-1f, 0x1.d7340e0000000p-1f, 0x1.d93e3e0000000p-1f, 0x1.db48700000000p-1f,
    0x1.dd52a00000000p-1f, 0x1.df5cd00000000p-1f, 0x1.e167020000000p-1f, 0x1.e371320000000p-1f,
    0x1.e57b640000000p-1f, 0x1.e785940000000p-1f, 0x1.e98fc60000000p-1f, 0x1.eb99f60000000p-1f,
    0x1.eda4260000000p-1f, 0x1.efae580000000p-1f, 0x1.f1b8aa0000000p-1f, 0x1.f3c2da0000000p-1f,
    0x1.f5cd0c0000000p-1f, 0x1.f7d73c0000000p-1f, 0x1.f9e16e0000000p-1f, 0x1.fbeb9e0000000p-1f,
    0x1.fdf5d00000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
};
static const float treble_curve[] = {
    0x1.3333340000000p-1f, 0x1.3400da0000000p-1f, 0x1.34ce600000000p-1f, 0x1.359c060000000p-1f,
    0x1.3669ae0000000p-1f, 0x1.3737320000000p-1f, 0x1.3804da0000000p-1f, 0x1.38d25e0000000p-1f,
    0x1.39a0060000000p-1f, 0x1.3a6dac0000000p-1f, 0x1.3b3b320000000p-1f, 0x1.3c08d80000000p-1f,
    0x1.3cd6800000000p-1f, 0x1.3da4060000000p-1f, 0x1.3e71ac0000000p-1f, 0x1.3f3f320000000p-1f,
    0x1.400cd80000000p-1f, 0x1.40da800000000p-1f, 0x1.41a8040000000p-1f, 0x1.4275ac0000000p-1f,
    0x1.4343520000000p-1f, 0x1.4410d80000000p-1f, 0x1.44de7e0000000p-1f, 0x1.45ac040000000p-1f,
    0x1.4679aa0000000p-1f, 0x1.4747520000000p-1f, 0x1.4814d80000000p-1f, 0x1.48e27e0000000p-1f,
    0x1.49b0240000000p-1f, 0x1.4a7daa0000000p-1f, 0x1.4b4b520000000p-1f, 0x1.4c18d60000000p-1f,
    0x1.4ce67e0000000p-1f, 0x1.4db4240000000p-1f, 0x1.4e81aa0000000p-1f, 0x1.4f4f500000000p-1f,
    0x1.501cf80000000p-1f, 0x1.50ea7c0000000p-1f, 0x1.51b8240000000p-1f, 0x1.5285aa0000000p-1f,
    0x1.5353500000000p-1f, 0x1.5420f60000000p-1f, 0x1.54ee7c0000000p-1f, 0x1.55bc240000000p-1f,
    0x1.5689ca0000000p-1f, 0x1.5757500000000p-1f, 0x1.5824f60000000p-1f, 0x1.58f27c0000000p-1f,
    0x1.59c0220000000p-1f, 0x1.5a8dca0000000p-1f, 0x1.5b5b4e0000000p-1f, 0x1.5c28f60000000p-1f,
    0x1.5cf69c0000000p-1f, 0x1.5dc4220000000p-1f, 0x1.5e91c80000000p-1f, 0x1.5f5f700000000p-1f,
    0x1.602cf60000000p-1f, 0x1.60fa9c0000000p-1f, 0x1.61c8220000000p-1f, 0x1.6295c80000000p-1f,
    0x1.6363700000000p-1f, 0x1.6430f40000000p-1f, 0x1.64fe9c0000000p-1f, 0x1.65cc420000000p-1f,
    0x1.6699c80000000p-1f, 0x1.67676e0000000p-1f, 0x1.6834f40000000p-1f, 0x1.69029a0000000p-1f,
    0x1.69d0420000000p-1f, 0x1.6a9dc80000000p-1f, 0x1.6b6b6e0000000p-1f, 0x1.6c39140000000p-1f,
    0x1.6d069a0000000p-1f, 0x1.6dd4420000000p-1f, 0x1.6ea1c60000000p-1f, 0x1.6f6f6e0000000p-1f,
    0x1.703d140000000p-1f, 0x1.710a9a0000000p-1f, 0x1.71d8400000000p-1f, 0x1.72a5e80000000p-1f,
    0x1.73736c0000000p-1f, 0x1.7441140000000p-1f, 0x1.750e9a0000000p-1f, 0x1.75dc400000000p-1f,
    0x1.76a9e60000000p-1f, 0x1.77776c0000000p-1f, 0x1.7845140000000p-1f, 0x1.7912ba0000000p-1f,
    0x1.79e0400000000p-1f, 0x1.7aade60000000p-1f, 0x1.7b7b6c0000000p-1f, 0x1.7c49120000000p-1f,
    0x1.7d16ba0000000p-1f, 0x1.7de43e0000000p-1f, 0x1.7eb1e60000000p-1f, 0x1.7f7f8c0000000p-1f,
    0x1.804d120000000p-1f, 0x1.811ab80000000p-1f, 0x1.81e83e0000000p-1f, 0x1.82b5e60000000p-1f,
    0x1.83838c0000000p-1f, 0x1.8451120000000p-1f, 0x1.851eb80000000p-1f, 0x1.85ec600000000p-1f,
    0x1.86b9e40000000p-1f, 0x1.87878c0000000p-1f, 0x1.8855320000000p-1f, 0x1.8922b80000000p-1f,
    0x1.89f05e0000000p-1f, 0x1.8abde40000000p-1f, 0x1.8b8b8a0000000p-1f, 0x1.8c59320000000p-1f,
    0x1.8d26b80000000p-1f, 0x1.8df45e0000000p-1f, 0x1.8ec2040000000p-1f, 0x1.8f8f8a0000000p-1f,
    0x1.905d320000000p-1f, 0x1.912ab60000000p-1f, 0x1.91f85e0000000p-1f, 0x1.92c6040000000p-1f,
    0x1.93938a0000000p-1f, 0x1.9461300000000p-1f, 0x1.952ed80000000p-1f, 0x1.95fc5c0000000p-1f,
    0x1.96ca040000000p-1f, 0x1.97978a0000000p-1f, 0x1.9865300000000p-1f, 0x1.9932d60000000p-1f,
    0x1.9a005c0000000p-1f, 0x1.9ace040000000p-1f, 0x1.9b9baa0000000p-1f, 0x1.9c69300000000p-1f,
    0x1.9d36d60000000p-1f, 0x1.9e045c0000000p-1f, 0x1.9ed2020000000p-1f, 0x1.9f9faa0000000p-1f,
    0x1.a06d2e0000000p-1f, 0x1.a13ad60000000p-1f, 0x1.a2087c0000000p-1f, 0x1.a2d6020000000p-1f,
    0x1.a3a3a80000000p-1f, 0x1.a4712e0000000p-1f, 0x1.a53ed60000000p-1f, 0x1.a60c7c0000000p-1f,
    0x1.a6da020000000p-1f, 0x1.a7a7a80000000p-1f, 0x1.a875500000000p-1f, 0x1.a942d40000000p-1f,
    0x1.aa107c0000000p-1f, 0x1.aade000000000p-1f, 0x1.ababa80000000p-1f, 0x1.ac794e0000000p-1f,
    0x1.ad46d40000000p-1f, 0x1.ae147a0000000p-1f, 0x1.aee2220000000p-1f, 0x1.afafa80000000p-1f,
    0x1.b07d4e0000000p-1f, 0x1.b14af40000000p-1f, 0x1.b2187a0000000p-1f, 0x1.b2e6220000000p-1f,
    0x1.b3b3a60000000p-1f, 0x1.b4814e0000000p-1f, 0x1.b54ef40000000p-1f, 0x1.b61c7a0000000p-1f,
    0x1.b6ea200000000p-1f, 0x1.b7b7c80000000p-1f, 0x1.b8854c0000000p-1f, 0x1.b952f40000000p-1f,
    0x1.ba207a0000000p-1f, 0x1.baee200000000p-1f, 0x1.bbbbc60000000p-1f, 0x1.bc894c0000000p-1f,
    0x1.bd56f40000000p-1f, 0x1.be249a0000000p-1f, 0x1.bef2200000000p-1f, 0x1.bfbfc60000000p-1f,
    0x1.c08d4c0000000p-1f, 0x1.c15af20000000p-1f, 0x1.c2289a0000000p-1f, 0x1.c2f61e0000000p-1f,
    0x1.c3c3c60000000p-1f, 0x1.c4916c0000000p-1f, 0x1.c55ef20000000p-1f, 0x1.c62c980000000p-1f,
    0x1.c6fa1e0000000p-1f, 0x1.c7c7c60000000p-1f, 0x1.c8956c0000000p-1f, 0x1.c962f20000000p-1f,
    0x1.ca30980000000p-1f, 0x1.cafe400000000p-1f, 0x1.cbcbc40000000p-1f, 0x1.cc996c0000000p-1f,
    0x1.cd66f00000000p-1f, 0x1.ce34980000000p-1f, 0x1.cf023e0000000p-1f, 0x1.cfcfc40000000p-1f,
    0x1.d09d6a0000000p-1f, 0x1.d16b120000000p-1f, 0x1.d238980000000p-1f, 0x1.d3063e0000000p-1f,
    0x1.d3d3c40000000p-1f, 0x1.d4a16a0000000p-1f, 0x1.d56f120000000p-1f, 0x1.d63c960000000p-1f,
    0x1.d70a3e0000000p-1f, 0x1.d7d7e40000000p-1f, 0x1.d8a56a0000000p-1f, 0x1.d973100000000p-1f,
    0x1.da40b80000000p-1f, 0x1.db0e3c0000000p-1f, 0x1.dbdbe40000000p-1f, 0x1.dca96a0000000p-1f,
    0x1.dd77100000000p-1f, 0x1.de44b60000000p-1f, 0x1.df123c0000000p-1f, 0x1.dfdfe40000000p-1f,
    0x1.e0ad8a0000000p-1f, 0x1.e17b100000000p-1f, 0x1.e248b60000000p-1f, 0x1.e3163c0000000p-1f,
    0x1.e3e3e20000000p-1f, 0x1.e4b18a0000000p-1f, 0x1.e57f0e0000000p-1f, 0x1.e64cb60000000p-1f,
    0x1.e71a5c0000000p-1f, 0x1.e7e7e20000000p-1f, 0x1.e8b5880000000p-1f, 0x1.e9830e0000000p-1f,
    0x1.ea50b60000000p-1f, 0x1.eb1e5c0000000p-1f, 0x1.ebebe20000000p-1f, 0x1.ecb9880000000p-1f,
    0x1.ed87300000000p-1f, 0x1.ee54b40000000p-1f, 0x1.ef225c0000000p-1f, 0x1.efefe00000000p-1f,
    0x1.f0bd880000000p-1f, 0x1.f18b2e0000000p-1f, 0x1.f258b40000000p-1f, 0x1.f3265a0000000p-1f,
    0x1.f3f4020000000p-1f, 0x1.f4c1880000000p-1f, 0x1.f58f2e0000000p-1f, 0x1.f65cb40000000p-1f,
    0x1.f72a5a0000000p-1f, 0x1.f7f8020000000p-1f, 0x1.f8c5860000000p-1f, 0x1.f9932e0000000p-1f,
    0x1.fa60d40000000p-1f, 0x1.fb2e5a0000000p-1f, 0x1.fbfc000000000p-1f, 0x1.fcc9860000000p-1f,
    0x1.fd972c0000000p-1f, 0x1.fe64d40000000p-1f, 0x1.ff325a0000000p-1f, 0x1.0000000000000p+0f,
};
static const float middle_curve[] = {
    0x1.99999a0000000p-3f, 0x1.9f38c60000000p-3f, 0x1.a4d7f00000000p-3f, 0x1.aa771c0000000p-3f,
    0x1.b016480000000p-3f, 0x1.b5b5740000000p-3f, 0x1.bb55260000000p-3f, 0x1.c0f4520000000p-3f,
    0x1.c6937e0000000p-3f, 0x1.cc32a80000000p-3f, 0x1.d1d1d40000000p-3f, 0x1.d771000000000p-3f,
    0x1.dd102c0000000p-3f, 0x1.e2af580000000p-3f, 0x1.e84e840000000p-3f, 0x1.ededae0000000p-3f,
    0x1.f38d600000000p-3f, 0x1.f92c8c0000000p-3f, 0x1.fecbb80000000p-3f, 0x1.0235720000000p-2f,
    0x1.0505080000000p-2f, 0x1.07d49e0000000p-2f, 0x1.0aa4340000000p-2f, 0x1.0d73ca0000000p-2f,
    0x1.10435e0000000p-2f, 0x1.1312f40000000p-2f, 0x1.15e2ce0000000p-2f, 0x1.18b2640000000p-2f,
    0x1.1b81fa0000000p-2f, 0x1.1e51900000000p-2f, 0x1.2121260000000p-2f, 0x1.23f0ba0000000p-2f,
    0x1.26c0500000000p-2f, 0x1.298fe60000000p-2f, 0x1.2c5f7c0000000p-2f, 0x1.2f2f120000000p-2f,
    0x1.31feec0000000p-2f, 0x1.34ce820000000p-2f, 0x1.379e160000000p-2f, 0x1.3a6dac0000000p-2f,
    0x1.3d3d420000000p-2f, 0x1.400cd80000000p-2f, 0x1.42dc6e0000000p-2f, 0x1.45ac040000000p-2f,
    0x1.487b9a0000000p-2f, 0x1.4b4b300000000p-2f, 0x1.4e1b080000000p-2f, 0x1.50ea9e0000000p-2f,
    0x1.53ba340000000p-2f, 0x1.5689ca0000000p-2f, 0x1.5959600000000p-2f, 0x1.5c28f60000000p-2f,
    0x1.5ef88c0000000p-2f, 0x1.61c8220000000p-2f, 0x1.6497b80000000p-2f, 0x1.67674e0000000p-2f,
    0x1.6a36e20000000p-2f, 0x1.6d06bc0000000p-2f, 0x1.6fd6520000000p-2f, 0x1.72a5e80000000p-2f,
    0x1.75757e0000000p-2f, 0x1.7845140000000p-2f, 0x1.7b14aa0000000p-2f, 0x1.7de43e0000000p-2f,
    0x1.80b3d40000000p-2f, 0x1.83836a0000000p-2f, 0x1.8653000000000p-2f, 0x1.8922da0000000p-2f,
    0x1.8bf2700000000p-2f, 0x1.8ec2040000000p-2f, 0x1.91919a0000000p-2f, 0x1.9461300000000p-2f,
    0x1.9730c60000000p-2f, 0x1.9a005c0000000p-2f, 0x1.9ccff20000000p-2f, 0x1.9f9f880000000p-2f,
    0x1.a26f1e0000000p-2f, 0x1.a53ef60000000p-2f, 0x1.a80e8c0000000p-2f, 0x1.aade220000000p-2f,
    0x1.adadb80000000p-2f, 0x1.b07d4e0000000p-2f, 0x1.b34ce40000000p-2f, 0x1.b61c7a0000000p-2f,
    0x1.b8ec100000000p-2f, 0x1.bbbba60000000p-2f, 0x1.be8b3c0000000p-2f, 0x1.c15b140000000p-2f,
    0x1.c42aaa0000000p-2f, 0x1.c6fa400000000p-2f, 0x1.c9c9d60000000p-2f, 0x1.cc996c0000000p-2f,
    0x1.cf69020000000p-2f, 0x1.d238980000000p-2f, 0x1.d5082c0000000p-2f, 0x1.d7d7c20000000p-2f,
    0x1.daa7580000000p-2f, 0x1.dd77320000000p-2f, 0x1.e046c80000000p-2f, 0x1.e3165e0000000p-2f,
    0x1.e5e5f40000000p-2f, 0x1.e8b5880000000p-2f, 0x1.eb851e0000000p-2f, 0x1.ee54b40000000p-2f,
    0x1.f1244a0000000p-2f, 0x1.f3f3e00000000p-2f, 0x1.f6c3760000000p-2f, 0x1.f9930c0000000p-2f,
    0x1.fc62e40000000p-2f, 0x1.ff327a0000000p-2f, 0x1.0101080000000p-1f, 0x1.0268d40000000p-1f,
    0x1.03d09e0000000p-1f, 0x1.0538680000000p-1f, 0x1.06a0340000000p-1f, 0x1.0807fe0000000p-1f,
    0x1.096fca0000000p-1f, 0x1.0ad7940000000p-1f, 0x1.0c3f820000000p-1f, 0x1.0da74c0000000p-1f,
    0x1.0f0f160000000p-1f, 0x1.1076e20000000p-1f, 0x1.11deac0000000p-1f, 0x1.1346780000000p-1f,
    0x1.14ae420000000p-1f, 0x1.16160e0000000p-1f, 0x1.177dd80000000p-1f, 0x1.18e5a40000000p-1f,
    0x1.1a4d900000000p-1f, 0x1.1bb55a0000000p-1f, 0x1.1d1d260000000p-1f, 0x1.1e84f00000000p-1f,
    0x1.1fecbc0000000p-1f, 0x1.2154860000000p-1f, 0x1.22bc520000000p-1f, 0x1.24241c0000000p-1f,
    0x1.258be80000000p-1f, 0x1.26f3b20000000p-1f, 0x1.285b9e0000000p-1f, 0x1.29c36a0000000p-1f,
    0x1.2b2b340000000p-1f, 0x1.2c93000000000p-1f, 0x1.2dfaca0000000p-1f, 0x1.2f62960000000p-1f,
    0x1.30ca600000000p-1f, 0x1.32322a0000000p-1f, 0x1.3399f60000000p-1f, 0x1.3501c00000000p-1f,
    0x1.3669ae0000000p-1f, 0x1.37d1780000000p-1f, 0x1.3939440000000p-1f, 0x1.3aa10e0000000p-1f,
    0x1.3c08d80000000p-1f, 0x1.3d70a40000000p-1f, 0x1.3ed86e0000000p-1f, 0x1.40403a0000000p-1f,
    0x1.41a8040000000p-1f, 0x1.430fd00000000p-1f, 0x1.44779a0000000p-1f, 0x1.45df860000000p-1f,
    0x1.4747520000000p-1f, 0x1.48af1c0000000p-1f, 0x1.4a16e80000000p-1f, 0x1.4b7eb20000000p-1f,
    0x1.4ce67e0000000p-1f, 0x1.4e4e480000000p-1f, 0x1.4fb6140000000p-1f, 0x1.511dde0000000p-1f,
    0x1.5285aa0000000p-1f, 0x1.53ed960000000p-1f, 0x1.5555600000000p-1f, 0x1.56bd2c0000000p-1f,
    0x1.5824f60000000p-1f, 0x1.598cc20000000p-1f, 0x1.5af48c0000000p-1f, 0x1.5c5c580000000p-1f,
    0x1.5dc4220000000p-1f, 0x1.5f2bec0000000p-1f, 0x1.6093b80000000p-1f, 0x1.61fba40000000p-1f,
    0x1.6363700000000p-1f, 0x1.64cb3a0000000p-1f, 0x1.6633060000000p-1f, 0x1.679ad00000000p-1f,
    0x1.69029a0000000p-1f, 0x1.6a6a660000000p-1f, 0x1.6bd2300000000p-1f, 0x1.6d39fc0000000p-1f,
    0x1.6ea1c60000000p-1f, 0x1.7009b40000000p-1f, 0x1.71717e0000000p-1f, 0x1.72d9480000000p-1f,
    0x1.7441140000000p-1f, 0x1.75a8de0000000p-1f, 0x1.7710aa0000000p-1f, 0x1.7878740000000p-1f,
    0x1.79e0400000000p-1f, 0x1.7b480a0000000p-1f, 0x1.7cafd60000000p-1f, 0x1.7e17c20000000p-1f,
    0x1.7f7f8c0000000p-1f, 0x1.80e7580000000p-1f, 0x1.824f220000000p-1f, 0x1.83b6ee0000000p-1f,
    0x1.851eb80000000p-1f, 0x1.8686840000000p-1f, 0x1.87ee4e0000000p-1f, 0x1.89561a0000000p-1f,
    0x1.8abde40000000p-1f, 0x1.8c25ae0000000p-1f, 0x1.8d8d9c0000000p-1f, 0x1.8ef5660000000p-1f,
    0x1.905d320000000p-1f, 0x1.91c4fc0000000p-1f, 0x1.932cc80000000p-1f, 0x1.9494920000000p-1f,
    0x1.95fc5c0000000p-1f, 0x1.9764280000000p-1f, 0x1.98cbf20000000p-1f, 0x1.9a33be0000000p-1f,
    0x1.9b9baa0000000p-1f, 0x1.9d03740000000p-1f, 0x1.9e6b400000000p-1f, 0x1.9fd30a0000000p-1f,
    0x1.a13ad60000000p-1f, 0x1.a2a2a00000000p-1f, 0x1.a40a6c0000000p-1f, 0x1.a572360000000p-1f,
    0x1.a6da020000000p-1f, 0x1.a841cc0000000p-1f, 0x1.a9a9b80000000p-1f, 0x1.ab11840000000p-1f,
    0x1.ac794e0000000p-1f, 0x1.ade11a0000000p-1f, 0x1.af48e40000000p-1f, 0x1.b0b0b00000000p-1f,
    0x1.b2187a0000000p-1f, 0x1.b380460000000p-1f, 0x1.b4e8100000000p-1f, 0x1.b64fdc0000000p-1f,
    0x1.b7b7c80000000p-1f, 0x1.b91f920000000p-1f, 0x1.ba875e0000000p-1f, 0x1.bbef280000000p-1f,
    0x1.bd56f40000000p-1f, 0x1.bebebe0000000p-1f, 0x1.c0268a0000000p-1f, 0x1.c18e540000000p-1f,
    0x1.c2f61e0000000p-1f, 0x1.c45dea0000000p-1f, 0x1.c5c5d60000000p-1f, 0x1.c72da20000000p-1f,
    0x1.c8956c0000000p-1f, 0x1.c9fd360000000p-1f, 0x1.cb65020000000p-1f, 0x1.cccccc0000000p-1f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0;
    float s0 = 0, s1 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0;
    int n = 0, z = 0;
    r0 = (uintptr_t)knob;
    ; /* 0x30158: push {r4, lr} */
    r1 = *(uint16_t *)(r0 + (0)); /* 0x3015a: ldrh r1, [r0] */
    r3 = (uintptr_t)((const uint8_t *)gain_and_tone_curve + 0); /* 0x3015c: ldr r3, [pc, #0x14c] */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x3015e: ldr r2, [pc, #0x150] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x30160: add.w r1, r3, r1, lsl #2 */
    r12 = (uintptr_t)((const uint8_t *)middle_curve + 0); /* 0x30164: ldr.w r12, [pc, #0x14c] */
    s0 = *(float *)(r1 + (0)); /* 0x30168: vldr s0, [r1] */
    *(float *)(r2 + (4)) = s0; /* 0x3016c: vstr s0, [r2, #4] */
    r1 = *(uint16_t *)(r0 + (0x2)); /* 0x30170: ldrh r1, [r0, #0x2] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x30172: add.w r1, r3, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30176: vldr s0, [r1] */
    *(float *)(r2 + (12)) = s0; /* 0x3017a: vstr s0, [r2, #12] */
    r1 = *(uint16_t *)(r0 + (0x4)); /* 0x3017e: ldrh r1, [r0, #0x4] */
    r1 = r12 + (((uint32_t)r1 << 2)); /* 0x30180: add.w r1, r12, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30184: vldr s0, [r1] */
    *(float *)(r2 + (20)) = s0; /* 0x30188: vstr s0, [r2, #20] */
    r1 = *(uint16_t *)(r0 + (0x6)); /* 0x3018c: ldrh r1, [r0, #0x6] */
    s0 = from_bits(r1); /* 0x3018e: vmov s0, r1 */
    s0 = (float)to_bits(s0); /* 0x30192: vcvt.f32.u32 s0, s0 */
    *(float *)(r2 + (28)) = s0; /* 0x30196: vstr s0, [r2, #28] */
    r1 = *(uint16_t *)(r0 + (0x8)); /* 0x3019a: ldrh r1, [r0, #0x8] */
    r12 = r3 + (((uint32_t)r1 << 2)); /* 0x3019c: add.w r12, r3, r1, lsl #2 */
    s0 = *(float *)(r12 + (0)); /* 0x301a0: vldr s0, [r12] */
    r12 = (uintptr_t)((const uint8_t *)treble_curve + 0); /* 0x301a4: ldr.w r12, [pc, #0x110] */
    *(float *)(r2 + (36)) = s0; /* 0x301a8: vstr s0, [r2, #36] */
    r1 = r12 + (((uint32_t)r1 << 2)); /* 0x301ac: add.w r1, r12, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x301b0: vldr s0, [r1] */
    r1 = 0x0; z = (r1 == 0); n = ((int32_t)r1 < 0); /* 0x301b4: movs r1, #0x0 */
    *(float *)(r2 + (44)) = s0; /* 0x301b6: vstr s0, [r2, #44] */
    r0 = *(uint16_t *)(r0 + (0xa)); /* 0x301ba: ldrh r0, [r0, #0xa] */
    r3 = r3 + (((uint32_t)r0 << 2)); /* 0x301bc: add.w r3, r3, r0, lsl #2 */
    r0 = (uintptr_t)((uint8_t *)state + 72); /* 0x301c0: ldr r0, [pc, #0xf8] */
    s0 = *(float *)(r3 + (0)); /* 0x301c2: vldr s0, [r3] */
    *(float *)(r2 + (52)) = s0; /* 0x301c6: vstr s0, [r2, #52] */
    *(AliasWord *)(r0 + (0xc)) = r1; /* 0x301ca: str r1, [r0, #0xc] */
    *(AliasWord *)(r0 + (0x10)) = r1; /* 0x301cc: str r1, [r0, #0x10] */
    *(AliasWord *)(r0 + (0x14)) = r1; /* 0x301ce: str r1, [r0, #0x14] */
    *(AliasWord *)(r0 + (0x18)) = r1; /* 0x301d0: str r1, [r0, #0x18] */
    *(AliasWord *)(r0 + (0x1c)) = r1; /* 0x301d2: str r1, [r0, #0x1c] */
    *(AliasWord *)(r0 + (0x20)) = r1; /* 0x301d4: str r1, [r0, #0x20] */
    *(AliasWord *)(r0 + (0x30)) = r1; /* 0x301d6: str r1, [r0, #0x30] */
    *(AliasWord *)(r0 + (0x34)) = r1; /* 0x301d8: str r1, [r0, #0x34] */
    *(AliasWord *)(r0 + (0x38)) = r1; /* 0x301da: str r1, [r0, #0x38] */
    *(AliasWord *)(r0 + (0x3c)) = r1; /* 0x301dc: str r1, [r0, #0x3c] */
    *(AliasWord *)(r0 + (0x40)) = r1; /* 0x301de: str r1, [r0, #0x40] */
    *(AliasWord *)(r0 + (0x44)) = r1; /* 0x301e0: str r1, [r0, #0x44] */
    *(AliasWord *)(r0 + (0x70)) = r1; /* 0x301e2: str r1, [r0, #0x70] */
    *(AliasWord *)(r0 + (0x74)) = r1; /* 0x301e4: str r1, [r0, #0x74] */
    *(AliasWord *)(r0 + (0x78)) = r1; /* 0x301e6: str r1, [r0, #0x78] */
    *(AliasWord *)(r0 + (0x7c)) = r1; /* 0x301e8: str r1, [r0, #0x7c] */
    *(AliasWord *)(r0 + (0x80)) = r1; /* 0x301ea: str.w r1, [r0, #0x80] */
    *(AliasWord *)(r0 + (0x84)) = r1; /* 0x301ee: str.w r1, [r0, #0x84] */
    *(AliasWord *)(r0 + (0x88)) = r1; /* 0x301f2: str.w r1, [r0, #0x88] */
    *(AliasWord *)(r0 + (0x8c)) = r1; /* 0x301f6: str.w r1, [r0, #0x8c] */
    *(AliasWord *)(r0 + (0x90)) = r1; /* 0x301fa: str.w r1, [r0, #0x90] */
    *(AliasWord *)(r0 + (0x94)) = r1; /* 0x301fe: str.w r1, [r0, #0x94] */
    *(AliasWord *)(r0 + (0xb8)) = r1; /* 0x30202: str.w r1, [r0, #0xb8] */
    *(AliasWord *)(r0 + (0xbc)) = r1; /* 0x30206: str.w r1, [r0, #0xbc] */
    *(AliasWord *)(r0 + (0xc0)) = r1; /* 0x3020a: str.w r1, [r0, #0xc0] */
    *(AliasWord *)(r0 + (0xc4)) = r1; /* 0x3020e: str.w r1, [r0, #0xc4] */
    *(AliasWord *)(r0 + (0xc8)) = r1; /* 0x30212: str.w r1, [r0, #0xc8] */
    *(AliasWord *)(r0 + (0xcc)) = r1; /* 0x30216: str.w r1, [r0, #0xcc] */
    *(AliasWord *)(r0 + (0xd0)) = r1; /* 0x3021a: str.w r1, [r0, #0xd0] */
    *(AliasWord *)(r0 + (0xd4)) = r1; /* 0x3021e: str.w r1, [r0, #0xd4] */
    *(AliasWord *)(r0 + (0xf8)) = r1; /* 0x30222: str.w r1, [r0, #0xf8] */
    *(AliasWord *)(r0 + (0xfc)) = r1; /* 0x30226: str.w r1, [r0, #0xfc] */
    s0 = -0x1.2bfd560000000p+0f; /* 0x3022a: vldr s0, [pc, #148] */
    *(AliasWord *)(r0 + (0x100)) = r1; /* 0x3022e: str.w r1, [r0, #0x100] */
    *(AliasWord *)(r0 + (0x104)) = r1; /* 0x30232: str.w r1, [r0, #0x104] */
    s1 = 0x1.76efe20000000p-1f; /* 0x30236: vldr s1, [pc, #140] */
    r12 = (uintptr_t)((uint8_t *)state + 56); /* 0x3023a: ldr.w r12, [pc, #0x94] */
    r2 = r0; /* 0x3023e: mov r2, r0 */
    s2 = 0x1.c322000000000p-2f; /* 0x30240: vldr s2, [pc, #132] */
    s3 = -0x1.d084a60000000p+0f; /* 0x30244: vldr s3, [pc, #132] */
    s4 = 0x1.a17bf60000000p-1f; /* 0x30248: vldr s4, [pc, #136] */
    *(AliasWord *)(r0 + (0x108)) = r1; /* 0x3024c: str.w r1, [r0, #0x108] */
    r3 = r0 + (0x24); /* 0x30250: add.w r3, r0, #0x24 */
    *(AliasWord *)(r0 + (0x10c)) = r1; /* 0x30254: str.w r1, [r0, #0x10c] */
    r4 = r12 + (0x8); /* 0x30258: add.w r4, r12, #0x8 */
    *(AliasWord *)(r0 + (0x110)) = r1; /* 0x3025c: str.w r1, [r0, #0x110] */
    *(AliasWord *)(r0 + (0x114)) = r1; /* 0x30260: str.w r1, [r0, #0x114] */
    *(float *)(r2 + (0)) = s1; /* 0x30264: vstr s1, [r2] */
    *(float *)(r2 + (4)) = s0; /* 0x30268: vstr s0, [r2, #4] */
    *(float *)(r2 + (8)) = s2; /* 0x3026c: vstr s2, [r2, #8] */
    s5 = 0x1.21f1fe0000000p+0f; /* 0x30270: vldr s5, [pc, #100] */
    *(float *)(r12 + (0)) = s3; /* 0x30274: vstr s3, [r12] */
    *(float *)(r12 + (4)) = s4; /* 0x30278: vstr s4, [r12, #4] */
    s6 = 0x1.d125560000000p-3f; /* 0x3027c: vldr s6, [pc, #92] */
    *(float *)(r3 + (0)) = s5; /* 0x30280: vstr s5, [r3] */
    s7 = -0x1.c4bb2c0000000p-1f; /* 0x30284: vldr s7, [pc, #88] */
    *(float *)(r3 + (4)) = s0; /* 0x30288: vstr s0, [r3, #4] */
    s8 = 0x1.72eea00000000p-3f; /* 0x3028c: vldr s8, [pc, #84] */
    *(float *)(r3 + (8)) = s6; /* 0x30290: vstr s6, [r3, #8] */
    *(float *)(r4 + (0)) = s7; /* 0x30294: vstr s7, [r4] */
    *(float *)(r4 + (4)) = s8; /* 0x30298: vstr s8, [r4, #4] */
    update_bass_treble(); /* 0x3029c: bl 0x307e8 */
    update_treble_filter(); /* 0x302a0: bl 0x32128 */
    ; /* 0x302a4: pop.w {r4, lr} */
    update_middle(); return;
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
    float scratch[42];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x302e8: push.w {r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r6 = r1; /* 0x302ec: mov r6, r1 */
    r7 = r0; /* 0x302ee: mov r7, r0 */
    r0 = (uintptr_t)((const uint8_t *)gain_and_tone_curve + 0); /* 0x302f0: ldr r0, [pc, #0x3fc] */
    r5 = 0x0; z = (r5 == 0); n = ((int32_t)r5 < 0); /* 0x302f2: movs r5, #0x0 */
    r4 = (uintptr_t)((uint8_t *)state + 0); /* 0x302f4: ldr r4, [pc, #0x3fc] */
    ; /* 0x302f6: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r1 = *(uint16_t *)(r2 + (0)); /* 0x302fc: ldrh r1, [r2] */
    r8 = (uintptr_t)on;
    r1 = r0 + (((uint32_t)r1 << 2)); /* 0x30302: add.w r1, r0, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30306: vldr s0, [r1] */
    *(float *)(r4 + (0)) = s0; /* 0x3030a: vstr s0, [r4] */
    r1 = *(uint16_t *)(r2 + (0x2)); /* 0x3030e: ldrh r1, [r2, #0x2] */
    r1 = r0 + (((uint32_t)r1 << 2)); /* 0x30310: add.w r1, r0, r1, lsl #2 */
    s0 = *(float *)(r1 + (0)); /* 0x30314: vldr s0, [r1] */
    *(float *)(r4 + (8)) = s0; /* 0x30318: vstr s0, [r4, #8] */
    r1 = *(uint16_t *)(r2 + (0x4)); /* 0x3031c: ldrh r1, [r2, #0x4] */
    r3 = (uintptr_t)((const uint8_t *)middle_curve + 0); /* 0x3031e: ldr r3, [pc, #0x3d8] */
    r12 = (uintptr_t)((const uint8_t *)treble_curve + 0); /* 0x30320: ldr.w r12, [pc, #0x3d8] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x30324: add.w r1, r3, r1, lsl #2 */
    s1 = *(float *)(r1 + (0)); /* 0x30328: vldr s1, [r1] */
    *(float *)(r4 + (16)) = s1; /* 0x3032c: vstr s1, [r4, #16] */
    r1 = *(uint16_t *)(r2 + (0x6)); /* 0x30330: ldrh r1, [r2, #0x6] */
    s1 = from_bits(r1); /* 0x30332: vmov s1, r1 */
    s1 = (float)to_bits(s1); /* 0x30336: vcvt.f32.u32 s1, s1 */
    *(float *)(r4 + (24)) = s1; /* 0x3033a: vstr s1, [r4, #24] */
    r1 = *(uint16_t *)(r2 + (0x8)); /* 0x3033e: ldrh r1, [r2, #0x8] */
    r3 = r0 + (((uint32_t)r1 << 2)); /* 0x30340: add.w r3, r0, r1, lsl #2 */
    r1 = r12 + (((uint32_t)r1 << 2)); /* 0x30344: add.w r1, r12, r1, lsl #2 */
    s1 = *(float *)(r3 + (0)); /* 0x30348: vldr s1, [r3] */
    *(float *)(r4 + (32)) = s1; /* 0x3034c: vstr s1, [r4, #32] */
    s2 = *(float *)(r1 + (0)); /* 0x30350: vldr s2, [r1] */
    *(float *)(r4 + (40)) = s2; /* 0x30354: vstr s2, [r4, #40] */
    r1 = *(uint16_t *)(r2 + (0xa)); /* 0x30358: ldrh r1, [r2, #0xa] */
    r0 = r0 + (((uint32_t)r1 << 2)); /* 0x3035a: add.w r0, r0, r1, lsl #2 */
    s2 = *(float *)(r0 + (0)); /* 0x3035e: vldr s2, [r0] */
    *(float *)(r4 + (48)) = s2; /* 0x30362: vstr s2, [r4, #48] */
    s2 = *(float *)(r4 + (12)); /* 0x30366: vldr s2, [r4, #12] */
    fn = (s2 < s0); fz = (s2 == s0); fv = (s2 != s2 || s0 != s0); fc = !fn; /* 0x3036a: vcmp.f32 s2, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3036e: vmrs APSR_nzcv, fpscr */
    ; /* 0x30372: ittt eq */
    if (z) { s2 = *(float *)(r4 + (36)); } /* 0x30374: vldreq s2, [r4, #36] */
    if (z) { fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; } /* 0x30378: vcmpeq.f32 s2, s1 */
    if (z) { n = fn; z = fz; c = fc; v = fv; } /* 0x3037c: vmrseq APSR_nzcv, fpscr */
    if (z) { goto L3038e; } /* 0x30380: beq 0x3038e */
    *(float *)(r4 + (12)) = s0; /* 0x30382: vstr s0, [r4, #12] */
    *(float *)(r4 + (36)) = s1; /* 0x30386: vstr s1, [r4, #36] */
    update_bass_treble(); /* 0x3038a: bl 0x307e8 */
L3038e: s1 = *(float *)(r4 + (44)); /* 0x3038e: vldr s1, [r4, #44] */
    s0 = *(float *)(r4 + (40)); /* 0x30392: vldr s0, [r4, #40] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x30396: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3039a: vmrs APSR_nzcv, fpscr */
    ; /* 0x3039e: itt ne */
    if (!z) { *(float *)(r4 + (44)) = s0; } /* 0x303a0: vstrne s0, [r4, #44] */
    if (!z) { update_treble_filter(); } /* 0x303a4: blne 0x32128 */
    s1 = *(float *)(r4 + (20)); /* 0x303a8: vldr s1, [r4, #20] */
    s0 = *(float *)(r4 + (16)); /* 0x303ac: vldr s0, [r4, #16] */
    fn = (s1 < s0); fz = (s1 == s0); fv = (s1 != s1 || s0 != s0); fc = !fn; /* 0x303b0: vcmp.f32 s1, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x303b4: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L303cc; } /* 0x303b8: bne 0x303cc */
    s2 = *(float *)(r4 + (28)); /* 0x303ba: vldr s2, [r4, #28] */
    s1 = *(float *)(r4 + (24)); /* 0x303be: vldr s1, [r4, #24] */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x303c2: vcmp.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x303c6: vmrs APSR_nzcv, fpscr */
    if (z) { goto L303dc; } /* 0x303ca: beq 0x303dc */
L303cc: *(float *)(r4 + (20)) = s0; /* 0x303cc: vstr s0, [r4, #20] */
    s0 = *(float *)(r4 + (24)); /* 0x303d0: vldr s0, [r4, #24] */
    *(float *)(r4 + (28)) = s0; /* 0x303d4: vstr s0, [r4, #28] */
    update_middle(); /* 0x303d8: bl 0x315d8 */
L303dc: flags_sub(r6, 0x0, &n, &z, &c, &v); /* 0x303dc: cmp r6, #0x0 */
    ; /* 0x303de: ittt le */
    ; /* 0x303e2: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x303e6: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    r9 = (uintptr_t)((uint8_t *)state + 72); /* 0x303ea: ldr.w r9, [pc, #0x314] */
    lr = (uintptr_t)((uint8_t *)state + 56); /* 0x303ee: ldr.w lr, [pc, #0x314] */
    r4 = r9 + (0x30); /* 0x303f2: add.w r4, r9, #0x30 */
    s0 = *(float *)(r9 + (0)); /* 0x303f6: vldr s0, [r9] */
    r2 = r4 + (0x40); /* 0x303fa: add.w r2, r4, #0x40 */
    *(float *)(sp + (40)) = s0; /* 0x303fe: vstr s0, [sp, #40] */
    s0 = *(float *)(r9 + (4)); /* 0x30402: vldr s0, [r9, #4] */
    r0 = r2 - (0x28); /* 0x30406: sub.w r0, r2, #0x28 */
    *(float *)(sp + (164)) = s0; /* 0x3040a: vstr s0, [sp, #164] */
    s0 = *(float *)(r9 + (8)); /* 0x3040e: vldr s0, [r9, #8] */
    r9 = lr - (0x38); /* 0x30412: sub.w r9, lr, #0x38 */
    *(float *)(sp + (160)) = s0; /* 0x30416: vstr s0, [sp, #160] */
    s0 = *(float *)(lr + (0)); /* 0x3041a: vldr s0, [lr] */
    r1 = r0 + (0x14); /* 0x3041e: add.w r1, r0, #0x14 */
    *(float *)(sp + (156)) = s0; /* 0x30422: vstr s0, [sp, #156] */
    s0 = *(float *)(lr + (4)); /* 0x30426: vldr s0, [lr, #4] */
    lr = r0 - (0x24); /* 0x3042a: sub.w lr, r0, #0x24 */
    *(float *)(sp + (152)) = s0; /* 0x3042e: vstr s0, [sp, #152] */
    s0 = *(float *)(lr + (0)); /* 0x30432: vldr s0, [lr] */
    r11 = r0 + (0x50); /* 0x30436: add.w r11, r0, #0x50 */
    *(float *)(sp + (36)) = s0; /* 0x3043a: vstr s0, [sp, #36] */
    s0 = *(float *)(lr + (4)); /* 0x3043e: vldr s0, [lr, #4] */
    r10 = r0 + (0x60); /* 0x30442: add.w r10, r0, #0x60 */
    *(float *)(sp + (148)) = s0; /* 0x30446: vstr s0, [sp, #148] */
    s0 = *(float *)(lr + (8)); /* 0x3044a: vldr s0, [lr, #8] */
    lr = r9 + (0x40); /* 0x3044e: add.w lr, r9, #0x40 */
    *(float *)(sp + (144)) = s0; /* 0x30452: vstr s0, [sp, #144] */
    s0 = *(float *)(lr + (0)); /* 0x30456: vldr s0, [lr] */
    r3 = r2 + (0x14); /* 0x3045a: add.w r3, r2, #0x14 */
    *(float *)(sp + (140)) = s0; /* 0x3045e: vstr s0, [sp, #140] */
    s0 = *(float *)(lr + (4)); /* 0x30462: vldr s0, [lr, #4] */
    r12 = r2 + (0x48); /* 0x30466: add.w r12, r2, #0x48 */
    *(float *)(sp + (136)) = s0; /* 0x3046a: vstr s0, [sp, #136] */
    s0 = *(float *)(r0 + (0)); /* 0x3046e: vldr s0, [r0] */
    *(float *)(sp + (32)) = s0; /* 0x30472: vstr s0, [sp, #32] */
    s0 = *(float *)(r0 + (4)); /* 0x30476: vldr s0, [r0, #4] */
    *(float *)(sp + (132)) = s0; /* 0x3047a: vstr s0, [sp, #132] */
    s0 = *(float *)(r0 + (8)); /* 0x3047e: vldr s0, [r0, #8] */
    *(float *)(sp + (128)) = s0; /* 0x30482: vstr s0, [sp, #128] */
    s0 = *(float *)(r0 + (12)); /* 0x30486: vldr s0, [r0, #12] */
    *(float *)(sp + (124)) = s0; /* 0x3048a: vstr s0, [sp, #124] */
    s0 = *(float *)(r0 + (16)); /* 0x3048e: vldr s0, [r0, #16] */
    flags_add(r0, 0x90, &n, &z, &c, &v); r0 = r0 + (0x90); /* 0x30492: adds r0, #0x90 */
    *(float *)(sp + (120)) = s0; /* 0x30494: vstr s0, [sp, #120] */
    s0 = *(float *)(r1 + (4)); /* 0x30498: vldr s0, [r1, #4] */
    *(float *)(sp + (116)) = s0; /* 0x3049c: vstr s0, [sp, #116] */
    s0 = *(float *)(r1 + (8)); /* 0x304a0: vldr s0, [r1, #8] */
    *(float *)(sp + (112)) = s0; /* 0x304a4: vstr s0, [sp, #112] */
    s18 = *(float *)(r0 + (0)); /* 0x304a8: vldr s18, [r0] */
    s17 = *(float *)(r0 + (4)); /* 0x304ac: vldr s17, [r0, #4] */
    s16 = *(float *)(r0 + (8)); /* 0x304b0: vldr s16, [r0, #8] */
    s15 = *(float *)(r0 + (12)); /* 0x304b4: vldr s15, [r0, #12] */
    flags_add(r0, 0x10, &n, &z, &c, &v); r0 = r0 + (0x10); /* 0x304b8: adds r0, #0x10 */
    s28 = *(float *)(r1 + (12)); /* 0x304ba: vldr s28, [r1, #12] */
    s27 = *(float *)(r1 + (16)); /* 0x304be: vldr s27, [r1, #16] */
    s31 = *(float *)(r1 + (0)); /* 0x304c2: vldr s31, [r1] */
    s26 = *(float *)(r11 + (0)); /* 0x304c6: vldr s26, [r11] */
    s25 = *(float *)(r11 + (4)); /* 0x304ca: vldr s25, [r11, #4] */
    s24 = *(float *)(r11 + (8)); /* 0x304ce: vldr s24, [r11, #8] */
    s23 = *(float *)(r11 + (12)); /* 0x304d2: vldr s23, [r11, #12] */
    s22 = *(float *)(r10 + (4)); /* 0x304d6: vldr s22, [r10, #4] */
    s21 = *(float *)(r10 + (8)); /* 0x304da: vldr s21, [r10, #8] */
    s20 = *(float *)(r10 + (12)); /* 0x304de: vldr s20, [r10, #12] */
    s19 = *(float *)(r10 + (0)); /* 0x304e2: vldr s19, [r10] */
    s14 = *(float *)(r0 + (4)); /* 0x304e6: vldr s14, [r0, #4] */
    s13 = *(float *)(r0 + (8)); /* 0x304ea: vldr s13, [r0, #8] */
    s12 = *(float *)(r0 + (12)); /* 0x304ee: vldr s12, [r0, #12] */
    s11 = *(float *)(r0 + (0)); /* 0x304f2: vldr s11, [r0] */
    s3 = *(float *)(r9 + (48)); /* 0x304f6: vldr s3, [r9, #48] */
    s2 = *(float *)(r9 + (0)); /* 0x304fa: vldr s2, [r9] */
    s1 = *(float *)(r9 + (4)); /* 0x304fe: vldr s1, [r9, #4] */
    s0 = *(float *)(r9 + (52)); /* 0x30502: vldr s0, [r9, #52] */
    ; /* 0x30506: nop  */
L30508: fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x30508: vcmp.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x3050c: vmrs APSR_nzcv, fpscr */
    if (z) { goto L3053e; } /* 0x30510: beq 0x3053e */
    fn = (s2 < s1); fz = (s2 == s1); fv = (s2 != s2 || s1 != s1); fc = !fn; /* 0x30512: vcmpe.f32 s2, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30516: vmrs APSR_nzcv, fpscr */
    s4 = 0x1.a36e2e0000000p-14f; /* 0x3051a: vldr s4, [pc, #492] */
    if (z || n != v) { goto L30530; } /* 0x3051e: ble 0x30530 */
    s1 = (s1 + s4); /* 0x30520: vadd.f32 s1, s1, s4 */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x30524: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30528: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L30542; } /* 0x3052c: ble 0x30542 */
    goto L3053e; /* 0x3052e: b 0x3053e */
L30530: s1 = (s1 - s4); /* 0x30530: vsub.f32 s1, s1, s4 */
    fn = (s1 < s2); fz = (s1 == s2); fv = (s1 != s1 || s2 != s2); fc = !fn; /* 0x30534: vcmpe.f32 s1, s2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30538: vmrs APSR_nzcv, fpscr */
    if (c) { goto L30542; } /* 0x3053c: bhs 0x30542 */
L3053e: s1 = s2; /* 0x3053e: vmov.f32 s1, s2 */
L30542: fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x30542: vcmp.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30546: vmrs APSR_nzcv, fpscr */
    if (z) { goto L30578; } /* 0x3054a: beq 0x30578 */
    fn = (s3 < s0); fz = (s3 == s0); fv = (s3 != s3 || s0 != s0); fc = !fn; /* 0x3054c: vcmpe.f32 s3, s0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30550: vmrs APSR_nzcv, fpscr */
    s4 = 0x1.a36e2e0000000p-14f; /* 0x30554: vldr s4, [pc, #432] */
    if (z || n != v) { goto L3056a; } /* 0x30558: ble 0x3056a */
    s0 = (s0 + s4); /* 0x3055a: vadd.f32 s0, s0, s4 */
    fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x3055e: vcmpe.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30562: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L3057c; } /* 0x30566: ble 0x3057c */
    goto L30578; /* 0x30568: b 0x30578 */
L3056a: s0 = (s0 - s4); /* 0x3056a: vsub.f32 s0, s0, s4 */
    fn = (s0 < s3); fz = (s0 == s3); fv = (s0 != s0 || s3 != s3); fc = !fn; /* 0x3056e: vcmpe.f32 s0, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x30572: vmrs APSR_nzcv, fpscr */
    if (c) { goto L3057c; } /* 0x30576: bhs 0x3057c */
L30578: s0 = s3; /* 0x30578: vmov.f32 s0, s3 */
L3057c: r0 = *(uint8_t *)(r8 + (0)); /* 0x3057c: ldrb.w r0, [r8] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x30580: cmp r0, #0x0 */
    if (z) { goto L30680; } /* 0x30582: beq 0x30680 */
    r1 = r7 + (((uint32_t)r5 << 2)); /* 0x30584: add.w r1, r7, r5, lsl #2 */
    s5 = 0x1.1800000000000p+6f; /* 0x30588: vldr s5, [pc, #384] */
    s4 = *(float *)(r1 + (0)); /* 0x3058c: vldr s4, [r1] */
    r0 = (uintptr_t)((uint8_t *)state + 84); /* 0x30590: ldr r0, [pc, #0x17c] */
    s4 = (s4 * s5); /* 0x30592: vmul.f32 s4, s4, s5 */
    s4 = (s4 * s1); /* 0x30596: vmul.f32 s4, s4, s1 */
    *(float *)(r0 + (0)) = s4; /* 0x3059a: vstr s4, [r0] */
    s5 = *(float *)(sp + (40)); /* 0x3059e: vldr s5, [sp, #40] */
    s7 = *(float *)(r0 + (4)); /* 0x305a2: vldr s7, [r0, #4] */
    s6 = *(float *)(sp + (164)); /* 0x305a6: vldr s6, [sp, #164] */
    s5 = (s4 * s5); /* 0x305aa: vmul.f32 s5, s4, s5 */
    s8 = *(float *)(r0 + (8)); /* 0x305ae: vldr s8, [r0, #8] */
    s9 = *(float *)(sp + (160)); /* 0x305b2: vldr s9, [sp, #160] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x305b6: adds r0, #0xc */
    s5 = s5 + (s7 * s6); /* 0x305b8: vmla.f32 s5, s7, s6 */
    s6 = *(float *)(r0 + (4)); /* 0x305bc: vldr s6, [r0, #4] */
    s5 = s5 + (s8 * s9); /* 0x305c0: vmla.f32 s5, s8, s9 */
    s8 = *(float *)(sp + (156)); /* 0x305c4: vldr s8, [sp, #156] */
    s9 = *(float *)(r0 + (8)); /* 0x305c8: vldr s9, [r0, #8] */
    s5 = s5 - (s6 * s8); /* 0x305cc: vmls.f32 s5, s6, s8 */
    s8 = *(float *)(sp + (152)); /* 0x305d0: vldr s8, [sp, #152] */
    s5 = s5 - (s9 * s8); /* 0x305d4: vmls.f32 s5, s9, s8 */
    *(float *)(r0 + (0)) = s5; /* 0x305d8: vstr s5, [r0] */
    flags_sub(r0, 0xc, &n, &z, &c, &v); r0 = r0 - (0xc); /* 0x305dc: subs r0, #0xc */
    *(float *)(r0 + (8)) = s7; /* 0x305de: vstr s7, [r0, #8] */
    *(float *)(r0 + (4)) = s4; /* 0x305e2: vstr s4, [r0, #4] */
    flags_add(r0, 0xc, &n, &z, &c, &v); r0 = r0 + (0xc); /* 0x305e6: adds r0, #0xc */
    *(float *)(r0 + (8)) = s6; /* 0x305e8: vstr s6, [r0, #8] */
    *(float *)(r0 + (4)) = s5; /* 0x305ec: vstr s5, [r0, #4] */
    *(float *)(r4 + (0)) = s5; /* 0x305f0: vstr s5, [r4] */
    s4 = *(float *)(sp + (36)); /* 0x305f4: vldr s4, [sp, #36] */
    s6 = *(float *)(r4 + (4)); /* 0x305f8: vldr s6, [r4, #4] */
    s7 = *(float *)(sp + (148)); /* 0x305fc: vldr s7, [sp, #148] */
    s4 = (s5 * s4); /* 0x30600: vmul.f32 s4, s5, s4 */
    s9 = *(float *)(r4 + (8)); /* 0x30604: vldr s9, [r4, #8] */
    s8 = *(float *)(sp + (144)); /* 0x30608: vldr s8, [sp, #144] */
    flags_add(r0, 0x24, &n, &z, &c, &v); r0 = r0 + (0x24); /* 0x3060c: adds r0, #0x24 */
    s4 = s4 + (s6 * s7); /* 0x3060e: vmla.f32 s4, s6, s7 */
    s7 = *(float *)(r0 + (4)); /* 0x30612: vldr s7, [r0, #4] */
    s4 = s4 + (s9 * s8); /* 0x30616: vmla.f32 s4, s9, s8 */
    s8 = *(float *)(sp + (140)); /* 0x3061a: vldr s8, [sp, #140] */
    s9 = *(float *)(r0 + (8)); /* 0x3061e: vldr s9, [r0, #8] */
    s4 = s4 - (s7 * s8); /* 0x30622: vmls.f32 s4, s7, s8 */
    s8 = *(float *)(sp + (136)); /* 0x30626: vldr s8, [sp, #136] */
    s4 = s4 - (s9 * s8); /* 0x3062a: vmls.f32 s4, s9, s8 */
    *(float *)(r0 + (0)) = s4; /* 0x3062e: vstr s4, [r0] */
    *(float *)(r4 + (8)) = s6; /* 0x30632: vstr s6, [r4, #8] */
    *(float *)(r4 + (4)) = s5; /* 0x30636: vstr s5, [r4, #4] */
    *(float *)(r0 + (8)) = s7; /* 0x3063a: vstr s7, [r0, #8] */
    *(float *)(r0 + (4)) = s4; /* 0x3063e: vstr s4, [r0, #4] */
    *(float *)(r2 + (0)) = s4; /* 0x30642: vstr s4, [r2] */
    s5 = *(float *)(sp + (32)); /* 0x30646: vldr s5, [sp, #32] */
    s10 = *(float *)(r2 + (4)); /* 0x3064a: vldr s10, [r2, #4] */
    s6 = *(float *)(sp + (132)); /* 0x3064e: vldr s6, [sp, #132] */
    s5 = (s4 * s5); /* 0x30652: vmul.f32 s5, s4, s5 */
    s9 = *(float *)(r2 + (8)); /* 0x30656: vldr s9, [r2, #8] */
    s8 = *(float *)(r2 + (12)); /* 0x3065a: vldr s8, [r2, #12] */
    s7 = *(float *)(r2 + (16)); /* 0x3065e: vldr s7, [r2, #16] */
    s5 = s5 + (s10 * s6); /* 0x30662: vmla.f32 s5, s10, s6 */
    s6 = *(float *)(sp + (128)); /* 0x30666: vldr s6, [sp, #128] */
    s5 = s5 + (s9 * s6); /* 0x3066a: vmla.f32 s5, s9, s6 */
    s6 = *(float *)(sp + (124)); /* 0x3066e: vldr s6, [sp, #124] */
    s5 = s5 + (s8 * s6); /* 0x30672: vmla.f32 s5, s8, s6 */
    s6 = *(float *)(sp + (120)); /* 0x30676: vldr s6, [sp, #120] */
    s5 = s5 + (s7 * s6); /* 0x3067a: vmla.f32 s5, s7, s6 */
    goto L30682; /* 0x3067e: b 0x30682 */
L30680: goto L307c4; /* 0x30680: b 0x307c4 */
L30682: s7 = *(float *)(r3 + (4)); /* 0x30682: vldr s7, [r3, #4] */
    s6 = *(float *)(sp + (116)); /* 0x30686: vldr s6, [sp, #116] */
    s29 = *(float *)(sp + (112)); /* 0x3068a: vldr s29, [sp, #112] */
    s30 = *(float *)(r3 + (16)); /* 0x3068e: vldr s30, [r3, #16] */
    s5 = s5 - (s7 * s6); /* 0x30692: vmls.f32 s5, s7, s6 */
    s6 = *(float *)(r3 + (8)); /* 0x30696: vldr s6, [r3, #8] */
    s5 = s5 - (s6 * s29); /* 0x3069a: vmls.f32 s5, s6, s29 */
    s29 = *(float *)(r3 + (12)); /* 0x3069e: vldr s29, [r3, #12] */
    s5 = s5 - (s29 * s28); /* 0x306a2: vmls.f32 s5, s29, s28 */
    s5 = s5 - (s30 * s27); /* 0x306a6: vmls.f32 s5, s30, s27 */
    s30 = (s5 / s31); /* 0x306aa: vdiv.f32 s30, s5, s31 */
    *(float *)(r3 + (0)) = s30; /* 0x306ae: vstr s30, [r3] */
    *(float *)(r2 + (16)) = s8; /* 0x306b2: vstr s8, [r2, #16] */
    *(float *)(r2 + (12)) = s9; /* 0x306b6: vstr s9, [r2, #12] */
    *(float *)(r2 + (8)) = s10; /* 0x306ba: vstr s10, [r2, #8] */
    *(float *)(r2 + (4)) = s4; /* 0x306be: vstr s4, [r2, #4] */
    *(float *)(r3 + (16)) = s29; /* 0x306c2: vstr s29, [r3, #16] */
    *(float *)(r3 + (12)) = s6; /* 0x306c6: vstr s6, [r3, #12] */
    *(float *)(r3 + (8)) = s7; /* 0x306ca: vstr s7, [r3, #8] */
    *(float *)(r3 + (4)) = s30; /* 0x306ce: vstr s30, [r3, #4] */
    *(float *)(r12 + (0)) = s30; /* 0x306d2: vstr s30, [r12] */
    s4 = (s30 * s26); /* 0x306d6: vmul.f32 s4, s30, s26 */
    s8 = *(float *)(r12 + (4)); /* 0x306da: vldr s8, [r12, #4] */
    s7 = *(float *)(r12 + (8)); /* 0x306de: vldr s7, [r12, #8] */
    s5 = *(float *)(r12 + (12)); /* 0x306e2: vldr s5, [r12, #12] */
    s4 = s4 + (s8 * s25); /* 0x306e6: vmla.f32 s4, s8, s25 */
    s4 = s4 + (s7 * s24); /* 0x306ea: vmla.f32 s4, s7, s24 */
    goto L30714; /* 0x306ee: b 0x30714 */
L30714: s4 = s4 + (s5 * s23); /* 0x30714: vmla.f32 s4, s5, s23 */
    flags_add(r0, 0x8c, &n, &z, &c, &v); r0 = r0 + (0x8c); /* 0x30718: adds r0, #0x8c */
    s6 = *(float *)(r0 + (4)); /* 0x3071a: vldr s6, [r0, #4] */
    s9 = *(float *)(r0 + (8)); /* 0x3071e: vldr s9, [r0, #8] */
    s5 = *(float *)(r0 + (12)); /* 0x30722: vldr s5, [r0, #12] */
    s4 = s4 - (s6 * s22); /* 0x30726: vmls.f32 s4, s6, s22 */
    s4 = s4 - (s9 * s21); /* 0x3072a: vmls.f32 s4, s9, s21 */
    s4 = s4 - (s5 * s20); /* 0x3072e: vmls.f32 s4, s5, s20 */
    s5 = (s4 / s19); /* 0x30732: vdiv.f32 s5, s4, s19 */
    *(float *)(r0 + (0)) = s5; /* 0x30736: vstr s5, [r0] */
    *(float *)(r12 + (12)) = s7; /* 0x3073a: vstr s7, [r12, #12] */
    *(float *)(r12 + (8)) = s8; /* 0x3073e: vstr s8, [r12, #8] */
    *(float *)(r12 + (4)) = s30; /* 0x30742: vstr s30, [r12, #4] */
    *(float *)(r0 + (12)) = s9; /* 0x30746: vstr s9, [r0, #12] */
    *(float *)(r0 + (8)) = s6; /* 0x3074a: vstr s6, [r0, #8] */
    *(float *)(r0 + (4)) = s5; /* 0x3074e: vstr s5, [r0, #4] */
    flags_add(r0, 0x30, &n, &z, &c, &v); r0 = r0 + (0x30); /* 0x30752: adds r0, #0x30 */
    s4 = (s5 * s18); /* 0x30754: vmul.f32 s4, s5, s18 */
    *(float *)(r0 + (0)) = s5; /* 0x30758: vstr s5, [r0] */
    s7 = *(float *)(r0 + (4)); /* 0x3075c: vldr s7, [r0, #4] */
    s6 = *(float *)(r0 + (8)); /* 0x30760: vldr s6, [r0, #8] */
    s8 = *(float *)(r0 + (12)); /* 0x30764: vldr s8, [r0, #12] */
    s4 = s4 + (s7 * s17); /* 0x30768: vmla.f32 s4, s7, s17 */
    r9 = r0 + (0x10); /* 0x3076c: add.w r9, r0, #0x10 */
    s9 = *(float *)(r9 + (8)); /* 0x30770: vldr s9, [r9, #8] */
    s10 = *(float *)(r9 + (12)); /* 0x30774: vldr s10, [r9, #12] */
    s4 = s4 + (s6 * s16); /* 0x30778: vmla.f32 s4, s6, s16 */
    s4 = s4 + (s8 * s15); /* 0x3077c: vmla.f32 s4, s8, s15 */
    s8 = *(float *)(r9 + (4)); /* 0x30780: vldr s8, [r9, #4] */
    s4 = s4 - (s8 * s14); /* 0x30784: vmls.f32 s4, s8, s14 */
    s4 = s4 - (s9 * s13); /* 0x30788: vmls.f32 s4, s9, s13 */
    s4 = s4 - (s10 * s12); /* 0x3078c: vmls.f32 s4, s10, s12 */
    s10 = (s4 / s11); /* 0x30790: vdiv.f32 s10, s4, s11 */
    s4 = 2.000000e+00f; /* 0x30794: vmov.f32 s4, #2.000000e+00 */
    *(float *)(r9 + (0)) = s10; /* 0x30798: vstr s10, [r9] */
    s4 = (s10 * s4); /* 0x3079c: vmul.f32 s4, s10, s4 */
    *(float *)(r0 + (12)) = s6; /* 0x307a0: vstr s6, [r0, #12] */
    *(float *)(r0 + (8)) = s7; /* 0x307a4: vstr s7, [r0, #8] */
    *(float *)(r0 + (4)) = s5; /* 0x307a8: vstr s5, [r0, #4] */
    *(float *)(r9 + (12)) = s9; /* 0x307ac: vstr s9, [r9, #12] */
    s4 = (s4 * s0); /* 0x307b0: vmul.f32 s4, s4, s0 */
    *(float *)(r9 + (8)) = s8; /* 0x307b4: vstr s8, [r9, #8] */
    *(float *)(r9 + (4)) = s10; /* 0x307b8: vstr s10, [r9, #4] */
    *(float *)(r1 + (0)) = s4; /* 0x307bc: vstr s4, [r1] */
    *(float *)(r1 + (4)) = s4; /* 0x307c0: vstr s4, [r1, #4] */
L307c4: flags_add(r5, 0x2, &n, &z, &c, &v); r5 = r5 + (0x2); /* 0x307c4: adds r5, r5, #0x2 */
    flags_sub(r5, r6, &n, &z, &c, &v); /* 0x307c6: cmp r5, r6 */
    if (n != v) { goto L30508; } /* 0x307c8: blt.w 0x30508 */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x307cc: ldr r0, [pc, #0x10] */
    *(float *)(r0 + (4)) = s1; /* 0x307ce: vstr s1, [r0, #4] */
    *(float *)(r0 + (52)) = s0; /* 0x307d2: vstr s0, [r0, #52] */
    ; /* 0x307d8: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x307dc: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
}

AMPERO_EFFECT(init, process);
