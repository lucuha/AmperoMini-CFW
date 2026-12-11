#ifndef AMPERO_AUDIO_PROFILE_H
#define AMPERO_AUDIO_PROFILE_H

#include <stdint.h>

/* The tuned Learn scheduler needs a deadline clock even without optional
 * debugger/About instrumentation. One codec timestamp, one fixed budget. */
#if defined(AMPERO_AUDIO_PROFILE) || defined(AMPERO_NR_BACKGROUND)
extern volatile uint32_t audio_profile_ready_cycle;
#endif
#ifdef AMPERO_NR_BACKGROUND
extern uint32_t audio_learn_period_cycles;
#endif

#ifdef AMPERO_AUDIO_PROFILE
typedef struct {
    uint32_t version, enabled, core_hz, period_cycles;
    uint32_t blocks, last_audio_cycles, max_audio_cycles;
    uint32_t last_response_cycles, max_response_cycles, deadline_misses;
    uint32_t nam_blocks, max_nam_cycles;
} AudioProfileSnapshot;

/* Debugger readout. Fields may advance independently during live inspection. */
extern volatile AudioProfileSnapshot audio_profile;
extern volatile uint32_t audio_profile_overlapping_irqs;
enum { AUDIO_STAGE_OTHER, AUDIO_STAGE_LOAD, AUDIO_STAGE_NAM, AUDIO_STAGE_DENOISE,
       AUDIO_STAGE_MSG, AUDIO_STAGE_PRE, AUDIO_STAGE_POST, AUDIO_STAGE_CAPTURE };
extern volatile uint32_t audio_profile_trip;
extern volatile uint32_t audio_profile_stage, audio_profile_load_overlaps, audio_profile_nam_overlaps;

#ifdef AMPERO_FLEX_CHAIN
#include "flexible_wire.h"

/* Up to two entries for each of nine DSP slots, plus processing boundaries.
 * A codec IRQ can see the old or new count, never a half-published entry.
 * No locks or IRQ masking: the logged prefix is written by PendSV only, and
 * stays immutable through any preempting codec IRQ. */
enum { AUDIO_TRIP_TRACE_CAP = 32 };
typedef struct {
    uint32_t cycle;
    uint32_t phase;
} AudioTripPoint;
extern volatile AudioTripPoint audio_trip_trace[AUDIO_TRIP_TRACE_CAP];
extern volatile uint32_t audio_trip_count;
extern volatile FlexTripTiming audio_trip_timing;
extern volatile uint32_t audio_trip_generation;

static inline void audio_trip_mark(uint32_t cycle, unsigned phase)
{
    unsigned n = audio_trip_count;
    if (n < AUDIO_TRIP_TRACE_CAP) {
        audio_trip_trace[n].cycle = cycle;
        audio_trip_trace[n].phase = phase;
        audio_trip_count = n + 1u;
    }
}
#define AUDIO_TRIP_MARK(phase) audio_trip_mark(DWT->CYCCNT, phase)
void audio_trip_capture(uint32_t irq_cycle);
void audio_trip_reply(volatile uint8_t *data);
void audio_trip_write_word(volatile uint8_t *data, uint32_t value);

extern volatile uint32_t audio_learn_active;
extern volatile uint32_t audio_learn_busy;
extern volatile uint32_t audio_learn_trip_at_irq;
void audio_learn_begin(unsigned slot);
void audio_learn_done(unsigned slot);
void audio_learn_stop(void);
void audio_learn_stop_slot(unsigned slot);
int audio_learn_capture_peak(uint32_t ready, uint32_t response);
void audio_learn_peak_reply(volatile uint8_t *data);
/* PendSV-owned timing of NrProfileCapture; zero slot disables measurement. */
extern uint32_t audio_learn_capture_slot, audio_learn_capture_cycles;
extern uint32_t audio_learn_capture_seen;
void audio_learn_capture_reply(volatile uint8_t *data);
void audio_learn_update(uint32_t response);
void audio_learn_reply(volatile uint8_t *data);
#else
#define AUDIO_TRIP_MARK(phase) ((void)0)
#endif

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
