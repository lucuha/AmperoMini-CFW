#ifndef AMPERO_NAM_A2_DEVICE_RATE_H
#define AMPERO_NAM_A2_DEVICE_RATE_H
#include "nam_a2.h"
enum { NAM_SRC_TAPS = 32, NAM_SRC_INPUT_RING = 32, NAM_SRC_OUTPUT_RING = 64,
       NAM_SRC_MIRROR = NAM_SRC_TAPS - 1 };
typedef struct {
    NamA2Lite model;
    float input[NAM_SRC_INPUT_RING + NAM_SRC_MIRROR];
    float output[NAM_SRC_OUTPUT_RING + NAM_SRC_MIRROR];
    unsigned in_pos, out_pos, up_phase, next_in, down_phase;
} NamA2Device;
int nam_a2_device_init(NamA2Device *state, const float *weights, size_t count);
void nam_a2_device_stereo(NamA2Device *state, float *samples, unsigned frames);
float nam_a2_device_tick(NamA2Device *state, float input);
#endif
