#ifndef AMPERO_NAM_A2_H
#define AMPERO_NAM_A2_H
#include <stddef.h>
#include <stdint.h>

enum { NAM_A2_RATE = 48000, NAM_A2_WEIGHTS = 1871, NAM_A2_LAYERS = 23,
       NAM_A2_HISTORY = (5*409*3 + 14*(1+13) + NAM_A2_LAYERS + 16)*3 };
typedef struct {
    const float *weights;
    uint16_t pos[NAM_A2_LAYERS], head_pos;
    float history[NAM_A2_HISTORY];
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
