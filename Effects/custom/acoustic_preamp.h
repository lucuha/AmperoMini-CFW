/* Shared signal path for AcousticPreamp1 and AcousticPreamp2. */
#include "ampero_effect.h"
#pragma clang fp contract(off)
#include "stock_thumb_math.h"
#include "gatedboost_fx1/gated_boost_math.h"
#include "acoustic_preamp_curves.h"

typedef struct {
    float b0, b1, b2;
    float a0, a1, a2;
} Coefficients;

typedef struct {
    float x1, x2, y1, y2;
} History;

typedef struct {
    float volume, tone, balance, frequency, q, gain;
} Controls;

static Controls current;
static Coefficients low, high, parametric;
static History history[4];

/* The stock initializer computes this fourth stage from a fixed shelving gain. */
static const Coefficients shelf = {
    0x1.50676ep+1f, -0x1.3839e6p+2f, 0x1.21c934p+1f,
    0x1.151df2p+1f, -0x1.fe587ap+1f, 0x1.d5eec2p+0f
};

static Controls read_controls(volatile uint16_t *knob)
{
    const float scale = 1.0f / 255.0f;
    return (Controls) {
        .volume = ampero_bound_knob8(knob[0]) * scale,
        .tone = tone_curve[ampero_bound_knob8(knob[1])],
        .balance = ampero_bound_knob8(knob[2]) * scale,
        .frequency = frequency_curve[ampero_bound_knob8(knob[3])],
        .q = q_curve[ampero_bound_knob8(knob[4])],
        .gain = ampero_bound_knob8(knob[5]) * scale
    };
}

static float slew(float setting, float target)
{
    if (target > setting) {
        setting += 0.0001f;
        return setting > target ? target : setting;
    }
    if (target < setting) {
        setting -= 0.0001f;
        return setting < target ? target : setting;
    }
    return target;
}

static float radians(float hz)
{
    return (hz / 44100.0f) * 0x1.921fb6p+2f;
}

static Coefficients peak(float phase, float twice_q, float gain_db)
{
    float gain = stock_gain_pow10(gain_db / 40.0f);
    float alpha = stock_lfo(phase, false) / twice_q;
    float middle = -2.0f * stock_lfo(phase, true);
    return (Coefficients) {
        1.0f + alpha * gain, middle, 1.0f - alpha * gain,
        1.0f + alpha / gain, middle, 1.0f - alpha / gain
    };
}

static void update_balance(void)
{
    float balance = current.balance;
    float low_gain = -5.0f + (1.0f - balance * balance * balance * balance) * 25.0f;
    low = peak(from_bits(0x3b1ebbecu), 0.626f, low_gain);
    float high_gain = balance * 22.0f;
    if (high_gain > 12.0f)
        high_gain = 12.0f;
    high = peak(radians(12000.0f - balance * 2000.0f), 0.68f, high_gain);
}

static void update_eq(void)
{
    float hz = EQ_MIN_HZ + current.frequency * EQ_SPAN_HZ;
    float q = 0.6f + (1.0f - current.q) * EQ_Q_SPAN;
    parametric = peak(radians(hz), q * 2.0f, -15.0f + current.gain * 30.0f);
}

static float filter(const Coefficients *c, History *h, float x)
{
    float y = x * c->b0 + h->x1 * c->b1;
    y += h->x2 * c->b2;
    y -= h->y1 * c->a1;
    y -= h->y2 * c->a2;
    y /= c->a0;
    h->x2 = h->x1;
    h->x1 = x;
    h->y2 = h->y1;
    h->y1 = y;
    return y;
}

static void init(uint16_t *knob, uint16_t *tap)
{
    current = read_controls(knob);
    memset(history, 0, sizeof(history));
    update_balance();
    update_eq();
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    Controls target = read_controls(knob);
    for (unsigned i = 0; i < count; i += 2) {
        current.volume = slew(current.volume, target.volume);
        current.tone = slew(current.tone, target.tone);
        current.gain = slew(current.gain, target.gain);
        current.q = slew(current.q, target.q);
        current.frequency = slew(current.frequency, target.frequency);
        if (!*on)
            continue;

        if (current.balance != target.balance) {
            current.balance = slew(current.balance, target.balance);
            update_balance();
        }
        /* The stock EQ tests its controls after slewing, including the final step. */
        if (current.gain != target.gain || current.q != target.q ||
            current.frequency != target.frequency)
            update_eq();

        float input = data[i];
        float wet = filter(&high, &history[1], filter(&low, &history[0], input));
        float mixed = wet * current.tone + input * (1.0f - current.tone);
        float eq = filter(&parametric, &history[2], mixed);
        float output = (filter(&shelf, &history[3], eq) * 2.0f) * current.volume;
        data[i] = data[i + 1] = output;
    }
}

AMPERO_EFFECT(init, process);
