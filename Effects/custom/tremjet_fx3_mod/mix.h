#ifndef AMPERO_TREM_JET_MIX_H
#define AMPERO_TREM_JET_MIX_H

#include "../stock_lfo.h"
#include "../stock_soft_double.h"

static inline float mix_trem_jet(float dry, float delayed)
{
    const double wet = stock_promote_sample(delayed) * 0x1.6666666666666p-1;
    return stock_demote_sample(stock_promote_sample(dry) + wet);
}

#endif
