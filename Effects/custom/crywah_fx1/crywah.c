#include "../stock_pedal_wah.h"

static const struct wah_model model = {
    .prefilter_phase = 0x1.bb858ap-6f,
    .minimum_frequency = 420.0f,
    .frequency_span = 1680.0f,
    .filter_gain = 0x1.c51688p+2f,
    .resonance_shape = 0.79f,
    .dry_gain = 0.75f,
    .slew_range_knob = false,
};
