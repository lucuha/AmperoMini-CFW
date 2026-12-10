#include "../stock_delay_tone.h"

/* Engine RAM uses separate feedforward and feedback coefficients. */
static inline void update_high_cut(void)
{
    const float cutoff = 500.0f + state[11] * 4500.0f;
    const float angle = (cutoff * 0x1.921fb6p+1f) / 44100.0f;
    const DelayLowPassCoefficients coefficients = stock_delay_tone(angle);
    state[0x110 / 4] = coefficients.end;
    state[0x114 / 4] = coefficients.middle;
    state[0x118 / 4] = coefficients.end;
    state[0x68 / 4] = coefficients.feedback1;
    state[0x6c / 4] = coefficients.feedback2;
}

/* Four reverb lines follow the echo history in SDRAM. */
static inline float reverb_line(unsigned line, float input, float frames)
{
    enum { ECHO_LENGTH = 176400, REVERB_LENGTH = 3200 };
    float *const history = (float *)AMPERO_SDRAM + ECHO_LENGTH + line * REVERB_LENGTH;
    AliasWord *const cursors = (AliasWord *)(state + 0x70 / 4);
    const float limit = 0x1.b33334p+0f;
    if (input >= limit)
        input = limit;
    else if (input < -limit)
        input = -limit;

    unsigned write = cursors[line];
    history[write] = input * state[18];
    if (++write == REVERB_LENGTH)
        write = 0;
    cursors[line] = write;

    const unsigned whole = (unsigned)frames;
    const float fraction = frames - (float)whole;
    unsigned read = write + REVERB_LENGTH - whole;
    if (read >= REVERB_LENGTH)
        read -= REVERB_LENGTH;
    const unsigned previous = read ? read - 1 : REVERB_LENGTH - 1;
    const float recent = history[read];
    const float older = history[previous];
    cursors[4 + line] = previous;
    state[0x90 / 4 + line] = recent;
    state[0xa0 / 4 + line] = older;
    return recent * (1.0f - fraction) + older * fraction;
}
