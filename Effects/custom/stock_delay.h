#ifndef AMPERO_STOCK_DELAY_H
#define AMPERO_STOCK_DELAY_H

#include <stdbool.h>
#include <stdint.h>

static const float delay_knob_scale = 0x1.010102p-8f;
static const float delay_smoothing_rate = 0x1.db8cdap-13f;
static const float delay_fade_step = 0x1.0624dep-11f;

typedef struct {
    float input[2];
    float output[2];
} DelayLowPass;

typedef struct {
    float end;
    float middle;
    float feedback1;
    float feedback2;
} DelayLowPassCoefficients;

static inline float stock_delay_low_pass(DelayLowPass *filter, float input,
                                         const DelayLowPassCoefficients *coefficients)
{
    float output = input * coefficients->end;
    output = output + filter->input[0] * coefficients->middle;
    output = output + filter->input[1] * coefficients->end;
    output = output - filter->output[0] * coefficients->feedback1;
    output = output - filter->output[1] * coefficients->feedback2;
    filter->input[1] = filter->input[0];
    filter->input[0] = input;
    filter->output[1] = filter->output[0];
    filter->output[0] = output;
    return output;
}

typedef struct {
    float input[3];
    float output[3];
} ThirdOrderFilter;

typedef struct {
    float b[4];
    float a[3];
} ThirdOrderCoefficients;

typedef struct {
    float b[3];
    float a[2];
} BiquadCoefficients;

static inline float stock_delay_biquad(float input, DelayLowPass *filter, const BiquadCoefficients *coeff)
{
    float value = input * coeff->b[0];
    value = value + filter->input[0] * coeff->b[1];
    value = value + filter->input[1] * coeff->b[2];
    value = value - filter->output[0] * coeff->a[0];
    value = value - filter->output[1] * coeff->a[1];
    filter->input[1] = filter->input[0];
    filter->input[0] = input;
    filter->output[1] = filter->output[0];
    filter->output[0] = value;
    return value;
}

static inline float stock_delay_third_order(float input, ThirdOrderFilter *filter,
                         const ThirdOrderCoefficients *coeff)
{
    float value = input * coeff->b[0];
    value = value + filter->input[0] * coeff->b[1];
    value = value + filter->input[1] * coeff->b[2];
    value = value + filter->input[2] * coeff->b[3];
    value = value - filter->output[0] * coeff->a[0];
    value = value - filter->output[1] * coeff->a[1];
    value = value - filter->output[2] * coeff->a[2];
    filter->input[2] = filter->input[1];
    filter->input[1] = filter->input[0];
    filter->input[0] = input;
    filter->output[2] = filter->output[1];
    filter->output[1] = filter->output[0];
    filter->output[0] = value;
    return value;
}

static inline float stock_delay_sync_ratio(uint16_t division)
{
    static const float ratios[] = {
        4.0f, 2.0f, 3.0f, 0x1.555554p+0f, 1.0f, 1.5f,
        0x1.555556p-1f, 0.5f, 0.75f, 0x1.555554p-2f, 0.25f
    };
    return division < sizeof ratios / sizeof ratios[0] ? ratios[division] : 1.0f;
}

static inline float stock_delay_frames(uint16_t time, bool sync, uint16_t tap,
                                       float max_frames)
{
    const float samples_per_ms = 0x1.60ccccp+5f;
    float frames = (float)(sync ? tap : time) * samples_per_ms;
    if (sync)
        frames *= stock_delay_sync_ratio(time);
    if (frames > max_frames)
        return max_frames;
    return frames < 882.0f ? 882.0f : frames;
}

static inline float stock_delay_fade(float current, float target)
{
    if (current < target) {
        current += delay_fade_step;
        return current <= target ? current : target;
    }
    if (current > target) {
        current -= delay_fade_step;
        return current >= target ? current : target;
    }
    return target;
}

static inline float stock_delay_tick(float *history, unsigned length,
                                    unsigned *write, float frames, float input)
{
    history[*write] = input;
    if (++*write == length)
        *write = 0;
    unsigned whole = (unsigned)frames;
    float fraction = frames - (float)whole;
    unsigned read = *write + length - whole;
    if (read >= length)
        read -= length;
    unsigned earlier = read ? read - 1 : length - 1;
    float wet = history[earlier] * fraction;
    return wet + history[read] * (1.0f - fraction);
}

static inline float stock_delay_mix(float dry, float wet, float mix, bool enabled)
{
    if (mix < 0.5f)
        return dry + (wet * mix) * 2.0f;
    if (enabled)
        return wet + ((1.0f - mix) * dry) * 2.0f;
    return wet + dry;
}

#endif
