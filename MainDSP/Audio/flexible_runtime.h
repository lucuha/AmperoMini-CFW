#ifndef AMPERO_FLEXIBLE_RUNTIME_H
#define AMPERO_FLEXIBLE_RUNTIME_H
#include "flexible_wire.h"
void flex_dsp_message(uint32_t address, const uint8_t *packet, uint16_t size);
void flex_dsp_usage(volatile uint8_t *packet);
void flex_dsp_learn_status(volatile uint8_t *packet);
void flex_dsp_reply(volatile uint8_t *packet);
uint8_t flex_dsp_cache_hit(const volatile uint8_t *data);
void flex_dsp_load_pending(void);
void flex_dsp_apply_live_controls(void);
int flex_dsp_process(float *samples, uint16_t count);
#if defined(AMPERO_NR_BACKGROUND) && defined(AMPERO_AUDIO_PROFILE) && defined(AMPERO_CHLORINE_PREVIEW)
#define FLEX_DENOISE_WORKER 1
void flex_dsp_learn_worker(uint32_t codec_cycle, uint32_t period_cycles);
#endif
#endif
