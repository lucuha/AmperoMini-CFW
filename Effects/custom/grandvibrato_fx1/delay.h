#ifndef AMPERO_GRAND_VIBRATO_DELAY_H
#define AMPERO_GRAND_VIBRATO_DELAY_H

#include "../stock_lfo.h"
#include "../stock_soft_double.h"

static inline float vibrato_delay(float modulation)
{
    return stock_demote_sample(2.0 + stock_promote_sample(modulation) * 0.5);
}

#endif
