/* The stock waveshaper calls expf only with a bounded, nonpositive argument. */
#ifndef AMPERO_STOCK_MARSHELL_MATH_H
#define AMPERO_STOCK_MARSHELL_MATH_H

static float marshell_exp(float x)
{
    const uint32_t bits = to_bits(x);
    if ((bits << 1) < 0x67000000u)
        return 1.0f;
    float y = x * 0x1.715476p+2f;
    y = (bits >> 31 ? -0.5f : 0.5f) + y;
    const int n = (int)y;
    const float nearest = (float)n;
    x = x - nearest * 0x1.62ep-3f;
    x = x - nearest * 0x1.0bfbep-17f;
    float p = 0x1.557624p-3f + x * 0x1.557624p-5f;
    p = 0x1.fffffep-2f + x * p;
    p = 0x1.fffffep-1f + x * p;
    p = p * x;
    const unsigned i = (unsigned)n & 3u;
    float q = exp_coefficients[4 + i] + exp_coefficients[8 + i] * p;
    q = q + exp_coefficients[i];
    const int exponent = n >> 2;
    const float scale = from_bits((uint32_t)(0x1.fcp+29f + (float)exponent * 8388608.0f));
    return scale * q;
}

#endif
