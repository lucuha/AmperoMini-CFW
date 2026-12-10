#ifndef AMPERO_NAM_A2_H
#define AMPERO_NAM_A2_H
#include <stddef.h>
#include <stdint.h>

enum { NAM_A2_RATE = 48000, NAM_A2_WEIGHTS = 1871, NAM_A2_LAYERS = 23,
       NAM_A2_HISTORY = (5*409*3 + 14*(1+13) + NAM_A2_LAYERS + 16)*3 };
enum { NAM_BATCH = 16, NAM_LAYER_EXTRA = 2 * (NAM_BATCH - 1) * 3 };
#if defined(AMPERO_NAM_BATCH) && defined(AMPERO_NAM_FAST_DATA)
enum { NAM_FAST_HISTORY = 3150, NAM_FAST_MAX_DILATION = 17 };
#endif
typedef struct {
    const float *weights;
    uint16_t pos[NAM_A2_LAYERS], head_pos;
#ifdef AMPERO_NAM_BATCH
#ifdef AMPERO_NAM_FAST_DATA
    float history[NAM_A2_HISTORY + NAM_A2_LAYERS * NAM_LAYER_EXTRA - NAM_FAST_HISTORY - 3 * 16];
#else
    float history[NAM_A2_HISTORY + NAM_A2_LAYERS * NAM_LAYER_EXTRA - 3 * 16];
    float head_history[3][32];
#endif
#ifndef AMPERO_NAM_FAST_DATA
    float condition[NAM_BATCH], residual[NAM_BATCH * 3], sum[NAM_BATCH * 3], conv[NAM_BATCH * 3];
#endif
#else
    float history[NAM_A2_HISTORY];
#endif
#ifndef AMPERO_FLEX_NAM
    float packed[NAM_A2_WEIGHTS];
#endif
} NamA2Lite;

/* State is caller-allocated. Init copies weights into the instance; the
 * initialized state must not be moved because it holds an internal pointer.
 * Init zeros the state. Warm with at least 6347 zero samples before comparing
 * with a prewarmed processor. Audio is mono, 48 kHz; no resampling. */
int nam_a2_init(NamA2Lite *state, const float *weights, size_t count);
/* Packed weights are borrowed from the firmware's read-only catalog and
 * must outlive the state. Firmware builds only accept this packed format. */
int nam_a2_init_packed(NamA2Lite *state, const float *weights, size_t count);
void nam_a2_process(NamA2Lite *state, const float *in, float *out, size_t frames);
#endif
