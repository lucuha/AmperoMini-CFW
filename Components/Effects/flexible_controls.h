#ifndef AMPERO_FLEXIBLE_CONTROLS_H
#define AMPERO_FLEXIBLE_CONTROLS_H
#include "flexible_wire.h"

/* Expansion registry: stable (category, model), full control count,
 * followed by five {label, max, default} descriptors for controls 16–20.
 * Trailing unused descriptors may be zero. These knobs are native unsigned
 * integers both on-screen and on the DSP; stock metadata stays at 15.
 */
typedef struct {
    uint8_t category, model, count;
    struct { const char *label; uint16_t max, def; } extra[FLEX_WIRE_KNOBS-FLEX_WIRE_BASE_KNOBS];
} FlexControls;

static inline const FlexControls *FlexControlsFind(unsigned category, unsigned model)
{
    static const FlexControls registry[] = {
        /* Add fully tested extended model identities here, never by position. */
#ifdef AMPERO_CHLORINE_PREVIEW
        { 6, 41, 16, {{"AUTOREL", 1, 0}} }, /* FX3_MOD: CHR PumpComp */
        { 6, 42, 16, {{"QUALITY", 1, 0}} }, /* FX3_MOD: CHR OTT */
        { 8, 16, 19, {{"WINDOW", 4, 2}, {"SPAWN",100,50}, {"WIDTH",100,70}, {"TRAIL",1,1}} },
        { 8, 17, 19, {{"WINDOW", 4, 2}, {"SPAWN",100,50}, {"WIDTH",100,70}, {"TRAIL",1,1}} },
        { 8, 18, 16, {{"VOL +60",72,60}} }, /* CHR Aether */
#endif
        { FLEX_WIRE_EMPTY, 0, 0, {{0}} }
    };
    for (unsigned i = 0; registry[i].count; ++i)
        if (registry[i].category == category && registry[i].model == model)
            return &registry[i];
    return 0;
}
#endif
