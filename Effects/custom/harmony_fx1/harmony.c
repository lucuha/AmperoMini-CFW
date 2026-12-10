/* Stock Harmony FX1 SHA-256: 63faba93fa52c294742f733acdb84e31ad29e7622b898352cd1e7b6ee7a10cb3 */
#pragma clang fp contract(off)

#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#include "../stock_lfo.h"

enum {
    VOICE_COUNT = 2,
    DELAY_LENGTH = 4096,
    MIN_DELAY = 12,
    MAX_DELAY = DELAY_LENGTH - MIN_DELAY,
    DELAY_SPAN = MAX_DELAY - MIN_DELAY,
};

typedef struct {
    unsigned write_index;
    float delay;
    float previous_mix;
    float previous_output;
} Voice;

static Voice voices[VOICE_COUNT];

/* Stock pitch ratios from -24 through +24 semitones. */
static const float pitch_ratios[] = {
    0x1.000000p-2f, 0x1.0f3908p-2f, 0x1.1f59ccp-2f, 0x1.306ff0p-2f,
    0x1.428a1ep-2f, 0x1.55b814p-2f, 0x1.6a09ccp-2f, 0x1.7f911cp-2f,
    0x1.965fd8p-2f, 0x1.ae89ecp-2f, 0x1.c823c8p-2f, 0x1.e34374p-2f,
    0x1.000000p-1f, 0x1.0f3908p-1f, 0x1.1f59acp-1f, 0x1.306ff0p-1f,
    0x1.428a40p-1f, 0x1.55b814p-1f, 0x1.6a09eep-1f, 0x1.7f911cp-1f,
    0x1.965ffap-1f, 0x1.ae89ecp-1f, 0x1.c823eap-1f, 0x1.e34374p-1f,
    0x1.000000p+0f, 0x1.0f38c6p+0f, 0x1.1f598ap+0f, 0x1.307012p+0f,
    0x1.428a1ep+0f, 0x1.55b814p+0f, 0x1.6a09aap+0f, 0x1.7f913ep+0f,
    0x1.965fd8p+0f, 0x1.ae89cap+0f, 0x1.c8240cp+0f, 0x1.e34396p+0f,
    0x1.000000p+1f, 0x1.0f391ap+1f, 0x1.1f598ap+1f, 0x1.306fbep+1f,
    0x1.428a1ep+1f, 0x1.55b814p+1f, 0x1.6a09fep+1f, 0x1.7f90eap+1f,
    0x1.965fd8p+1f, 0x1.ae8a1ep+1f, 0x1.c823b8p+1f, 0x1.e34396p+1f,
    0x1.000000p+2f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)knob;
    (void)tap;
    memset(voices, 0, sizeof(voices));
    memset(AMPERO_SDRAM, 0, 2 * VOICE_COUNT * DELAY_LENGTH * sizeof(float));
}

static float wrap_delay(float delay)
{
    if (delay > MAX_DELAY)
        delay -= DELAY_SPAN;
    if (delay < MIN_DELAY)
        delay += DELAY_SPAN;
    return delay;
}

static float read_head(const float *buffer, unsigned write_index, float delay)
{
    const unsigned offset = (unsigned)delay;
    const float fraction = delay - (float)offset;
    const unsigned index = (write_index - offset) & (DELAY_LENGTH - 1);
    const unsigned older = (index - 1) & (DELAY_LENGTH - 1);
    return buffer[index] * (1.0f - fraction) + buffer[older] * fraction;
}

static float shift_voice(unsigned voice_index, float sample, float ratio)
{
    Voice *voice = &voices[voice_index];
    float (*buffer)[VOICE_COUNT][DELAY_LENGTH] = AMPERO_SDRAM;

    /* The two read heads are half a sweep apart and share one write counter. */
    if (ratio == 1.0f)
        voice->delay = 2048.0f;
    else
        voice->delay = wrap_delay(voice->delay + (1.0f - ratio));
    const float other_delay = wrap_delay(voice->delay + DELAY_SPAN / 2);

    buffer[0][voice_index][voice->write_index] = sample;
    buffer[1][voice_index][voice->write_index] = sample;
    const unsigned next_write = voice->write_index + 1;
    const float first = read_head(buffer[0][voice_index], next_write, voice->delay);
    const float second = read_head(buffer[1][voice_index], next_write, other_delay);
    voice->write_index = next_write & (DELAY_LENGTH - 1);

    const float phase = ((voice->delay - MIN_DELAY) * 0x1.921fb6p+1f) * 0x1.018244p-12f;
    const float second_weight = __builtin_fabsf(stock_lfo(phase, true));
    const float mix = (1.0f - second_weight) * first + second_weight * second;

    const float feedforward = 0x1.11cf44p-1f;
    const float feedback = 0x1.1cf444p-4f;
    float output = mix * feedforward + voice->previous_mix * feedforward;
    output -= voice->previous_output * feedback;
    voice->previous_mix = mix;
    voice->previous_output = output;
    return output;
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;

    const float knob_scale = 0x1.010102p-8f;
    const unsigned high_pitch = knob[0];
    const unsigned low_pitch = knob[1];
    const float dry_gain = knob[2] * knob_scale;
    const float high_gain = knob[3] * knob_scale;
    const float low_gain = knob[4] * knob_scale;
    const float high_ratio = pitch_ratios[24 + high_pitch];
    const float low_ratio = pitch_ratios[24 - low_pitch];

    for (unsigned i = 0; i < count; i += 2) {
        if (!*on)
            continue;
        const float dry = data[i];
        const float high = shift_voice(0, dry, high_ratio) * high_gain;
        const float low = shift_voice(1, dry, low_ratio) * low_gain;
        float output = high * 0.7f + low * 0.7f;
        output += dry * dry_gain;
        data[i] = output;
        data[i + 1] = output;
    }
}

AMPERO_EFFECT(init, process);
