#ifndef AMPERO_AUDIO_PROFILE_H
#define AMPERO_AUDIO_PROFILE_H

#include <stdint.h>

#ifdef AMPERO_AUDIO_PROFILE
typedef struct {
    uint32_t version, enabled, core_hz, period_cycles;
    uint32_t blocks, last_audio_cycles, max_audio_cycles;
    uint32_t last_response_cycles, max_response_cycles, deadline_misses;
    uint32_t nam_blocks, max_nam_cycles;
} AudioProfileSnapshot;

/* Debugger readout. Fields may advance independently during live inspection. */
extern volatile AudioProfileSnapshot audio_profile;
extern volatile uint32_t audio_profile_ready_cycle;
extern volatile uint32_t audio_profile_overlapping_irqs;

static inline void audio_profile_max(volatile uint32_t *max, uint32_t value)
{
    if (value > *max)
        *max = value;
}

static inline void audio_profile_count(volatile uint32_t *count)
{
    if (*count != UINT32_MAX)
        ++*count;
}
#endif
#endif
