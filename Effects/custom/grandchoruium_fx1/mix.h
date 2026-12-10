/* Grand Choruium's last mixing stage uses double intermediates. */
#ifndef AMPERO_GRAND_CHORUIUM_MIX_H
#define AMPERO_GRAND_CHORUIUM_MIX_H

#include "../stock_lfo.h"
#include "../stock_soft_double.h"

static inline float mix_chorus(float modulation, float filtered, float wet_level, float dry_level)
{
    double wet = stock_promote_sample(modulation) * 0x1.3333333333333p-3;
    wet += 0x1.b333340000000p-1;
    wet *= stock_promote_sample(filtered);
    wet *= 0x1.5c28f60000000p-1;
    wet *= stock_promote_sample(wet_level);
    return stock_demote_sample(wet + stock_promote_sample(dry_level));
}

#endif
