/* Reconstruct a power of two from a split exponent measured in sixteenths. */
#ifndef AMPERO_STOCK_EXP2_H
#define AMPERO_STOCK_EXP2_H

static inline float stock_exp2_sixteenths(float high, float low)
{
    const float sum = high + low;
    const int32_t nearest = (int32_t)(sum + (sum < 0.0f ? -0.5f : 0.5f));
    const float fraction = (high - (float)nearest) + low;

    static const float coarse[16] = {
        0x1p+0f, 0x1.0b4p+0f, 0x1.172p+0f, 0x1.238p+0f,
        0x1.306p+0f, 0x1.3dep+0f, 0x1.4bep+0f, 0x1.5aap+0f,
        0x1.6ap+0f, 0x1.7ap+0f, 0x1.8acp+0f, 0x1.9c4p+0f,
        0x1.ae8p+0f, 0x1.c18p+0f, 0x1.d58p+0f, 0x1.ea4p+0f,
    };
    static const float residual[16] = {
        0x0p+0f, 0x1.586cfap-12f, 0x1.7078fap-13f, 0x1.e9b9d6p-14f,
        0x1.fc1464p-13f, 0x1.4c9824p-13f, 0x1.dad536p-12f, 0x1.07dd48p-12f,
        0x1.3cccfep-13f, 0x1.1473ecp-12f, 0x1.ca8456p-13f, 0x1.230548p-13f,
        0x1.3f32b6p-13f, 0x1.9bdd86p-12f, 0x1.8dcfbap-16f, 0x1.5f454ap-13f,
    };
    static const float slope[16] = {
        0x1p+0f, 0x1.0b5586p+0f, 0x1.172b84p+0f, 0x1.2387a6p+0f,
        0x1.306fep+0f, 0x1.3dea64p+0f, 0x1.4bfdaep+0f, 0x1.5ab07ep+0f,
        0x1.6a09e6p+0f, 0x1.7a1148p+0f, 0x1.8ace54p+0f, 0x1.9c4918p+0f,
        0x1.ae89fap+0f, 0x1.c199bep+0f, 0x1.d5818ep+0f, 0x1.ea4afap+0f,
    };

    float p = from_bits(0x3a75ffc9u) + fraction * from_bits(0x376359fcu);
    p = from_bits(0x3d317218u) + fraction * p;
    p = p * fraction;
    const unsigned index = (unsigned)nearest & 15u;
    float value = residual[index] + slope[index] * p;
    value = value + coarse[index];
    const float scale = from_bits((uint32_t)((nearest >> 4) + 127) << 23);
    return scale * value;
}
#endif
