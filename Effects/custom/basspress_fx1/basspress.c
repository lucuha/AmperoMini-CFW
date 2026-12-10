#include "../stock_pedal_wah.h"

static const struct wah_model model = {
    .prefilter_phase = 0x1.757deep-7f,
    .minimum_frequency = 200.0f,
    .frequency_span = 1300.0f,
    .filter_gain = 0x1.fc5f06p+2f,
    .resonance_shape = 0.83f,
    .dry_gain = 0.72f,
    .slew_range_knob = false,
};
