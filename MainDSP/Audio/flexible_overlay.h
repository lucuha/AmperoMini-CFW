#ifndef AMPERO_FLEXIBLE_OVERLAY_H
#define AMPERO_FLEXIBLE_OVERLAY_H

#include <stddef.h>
#include <stdint.h>

/* The generated fixup list contains only aligned ABS32 words. */
enum { FLEX_CODE, FLEX_STATE, FLEX_HISTORY, FLEX_REGION_COUNT };
enum { FLEX_CHAIN_SLOTS = 9, FLEX_ALIGNMENT = 32 };
typedef struct {
    uint16_t offset;
    uint8_t region;
} FlexFixup;

typedef struct {
    const uint8_t *code;
    const FlexFixup *fixups;
    uint32_t size[FLEX_REGION_COUNT];
    uint32_t origin[FLEX_REGION_COUNT];
    uint16_t fixup_count;
} FlexOverlay;

typedef struct {
    uint8_t *bytes;
    uint32_t address;
    size_t capacity;
} FlexRegion;

/*
 * Load an overlay into caller-assigned, nonoverlapping RAM. This does not
 * invoke effect callbacks or synchronize the instruction cache. Firmware
 * must do both at a muted block boundary before publishing the new chain.
 * An invalid model or insufficient storage leaves all destinations intact.
 */
int flex_overlay_load(const FlexOverlay *model, const FlexRegion dest[FLEX_REGION_COUNT]);

/* Generated catalog entry; NULL means not available in flexible mode. */
const FlexOverlay *flex_catalog_lookup(uint16_t group, uint16_t slot);

typedef struct {
    uint32_t address[FLEX_REGION_COUNT];
    uint32_t used[FLEX_REGION_COUNT];
} FlexAllocation;

/*
 * Plan all nine slots without writing to the arenas or changing an active
 * chain. NULL models are empty slots. Arena bases must be cache-line aligned.
 * A failed plan leaves allocations untouched. Callers own the memory map and
 * must pass only ranges outside the running firmware, stack and looper.
 */
int flex_chain_plan(const FlexOverlay *const models[FLEX_CHAIN_SLOTS],
                    const FlexRegion arenas[FLEX_REGION_COUNT],
                    FlexAllocation allocations[FLEX_CHAIN_SLOTS]);

#endif
