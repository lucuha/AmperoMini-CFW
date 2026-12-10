/* DSP kernels for the Marshell50Jump transcription. */
#ifndef MARSHELL50JUMP_DSP_H
#define MARSHELL50JUMP_DSP_H

#define FIR_TAPS 40
#define FIR_STEP 4

/* Mirror the history so all 40 taps are contiguous across the wrap. The
 * extra stores happen once per input, and the tap loop needs no wrap checks. */
typedef struct {
    float samples[2 * FIR_TAPS];
    unsigned next;
} FirHistory;

static FirHistory fir_input;
static FirHistory fir_output;

static void fir_reset(FirHistory *history)
{
    memset(history->samples, 0, sizeof history->samples);
    history->next = 0;
}

static float fir_push(FirHistory *history, const float input[FIR_STEP])
{
    const unsigned next = history->next;
    for (unsigned i = 0; i < FIR_STEP; ++i) {
        history->samples[next + i] = input[i];
        history->samples[next + FIR_TAPS + i] = input[i];
    }
    history->next = next + FIR_STEP == FIR_TAPS ? 0 : next + FIR_STEP;

    const float *oldest = history->samples + next + FIR_STEP;
    const float *coefficients = stock_constants + (0x32f20 - 0x3271c) / sizeof(float);
    float sum = 0.0f;
    /* Oldest to newest with a separate round after each multiplication.
     * Unroll for fixed offsets on TCM loads and no per-tap branch on M7. */
    #pragma clang loop unroll(full)
    for (unsigned i = 0; i < FIR_TAPS; ++i)
        sum += coefficients[FIR_TAPS - 1 - i] * oldest[i];
    return sum;
}
#endif
