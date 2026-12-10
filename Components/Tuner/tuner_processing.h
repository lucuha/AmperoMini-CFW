#ifndef AMPERO_TUNER_PROCESSING_H
#define AMPERO_TUNER_PROCESSING_H

#include <stdint.h>
#include "config.h"

void TunerCaptureEdge(uint32_t ticks,uint32_t now);
void TunerReset(void);
void TunerUpdate(uint32_t now);
int TunerDisplayCents(void);

#endif
