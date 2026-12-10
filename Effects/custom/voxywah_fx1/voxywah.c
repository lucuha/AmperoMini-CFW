#include "../stock_pedal_wah.h"

static const struct wah_model model = {
    .prefilter_phase = 0x1.a1d818p-6f,
    .minimum_frequency = 440.0f,
    .frequency_span = 1840.0f,
    .filter_gain = 0x1.dfedfap+2f,
    .resonance_shape = 0.8f,
    .dry_gain = 0.68f,
    .slew_range_knob = true,
};
