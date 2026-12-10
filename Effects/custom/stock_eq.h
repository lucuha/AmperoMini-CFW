/* Direct-form I section for the stock mono EQ cascade. */
#ifndef AMPERO_STOCK_EQ_H
#define AMPERO_STOCK_EQ_H

typedef struct {
    float input_1;
    float input_2;
    float output_1;
    float output_2;
} EqHistory;

typedef struct {
    float b0;
    float b1;
    float b2;
    float a0;
    float a1;
    float a2;
} EqCoefficients;

static inline float eq_section(float input, EqHistory *history, const EqCoefficients *c)
{
    float output = input * c->b0;
    output = output + history->input_1 * c->b1;
    output = output + history->input_2 * c->b2;
    output = output - history->output_1 * c->a1;
    output = output - history->output_2 * c->a2;
    output = output / c->a0;

    history->input_2 = history->input_1;
    history->input_1 = input;
    history->output_2 = history->output_1;
    history->output_1 = output;
    return output;
}

static inline float eq_smooth_volume(float current, float target)
{
    const float step = 0x1.47ae14p-8f;
    if (current < target) {
        current += step;
        return current > target ? target : current;
    }
    if (current > target) {
        current -= step;
        return current < target ? target : current;
    }
    return current;
}

#endif
