#include "flexible_overlay.h"

#include <string.h>

#define DESCRIPTOR_BYTES 20u
#define DESCRIPTOR_MAGIC UINT32_C(0x5555aaaa)

static uint32_t read32(const uint8_t *bytes)
{
    return (uint32_t)bytes[0] | (uint32_t)bytes[1] << 8 |
           (uint32_t)bytes[2] << 16 | (uint32_t)bytes[3] << 24;
}

static void write32(uint8_t *bytes, uint32_t value)
{
    for (unsigned i = 0; i < 4; ++i)
        bytes[i] = (uint8_t)(value >> (8 * i));
}

int flex_overlay_load(const FlexOverlay *model, const FlexRegion dest[FLEX_REGION_COUNT])
{
    if (!model || !dest || !model->code || !model->fixups ||
        model->size[FLEX_CODE] < DESCRIPTOR_BYTES || model->fixup_count < 3 ||
        read32(model->code + 12) != DESCRIPTOR_MAGIC)
        return 0;

    /* Flash/catalog data is immutable and doesn't alias the output buffers. */
    for (unsigned i = 0; i < FLEX_REGION_COUNT; ++i) {
        uint32_t size = model->size[i];
        if (!size)
            continue;
        if (!dest[i].bytes || (dest[i].address & (FLEX_ALIGNMENT - 1u)) || size > dest[i].capacity ||
            size > UINT32_MAX - dest[i].address || size > UINT32_MAX - model->origin[i])
            return 0;
        for (unsigned j = 0; j < i; ++j) {
            if (model->size[j] && dest[i].address < dest[j].address + model->size[j] &&
                dest[j].address < dest[i].address + size)
                return 0;
        }
    }

    int profile_fixed = 0;
    for (unsigned i = 0; i < model->fixup_count; ++i) {
        FlexFixup f = model->fixups[i];
        if (f.region >= FLEX_REGION_COUNT || !model->size[f.region] ||
            (f.offset & 3u) || f.offset > model->size[FLEX_CODE] - 4u ||
            (i && model->fixups[i - 1].offset >= f.offset))
            return 0;
        if (i < 3 && (f.offset != 4u * i || f.region != FLEX_CODE))
            return 0;
        if (f.offset == 12u)
            return 0;
        uint32_t addr = read32(model->code + f.offset);
        uint32_t base = model->origin[f.region];
        if (addr < base || addr - base > model->size[f.region])
            return 0;
        if (f.offset == 16u) {
            if (f.region != FLEX_CODE) return 0;
            profile_fixed = 1;
        }
        if (i < 3 || f.offset == 16u) {
            if (i && !(addr & 1u))
                return 0;
            uint32_t target = i ? addr & ~UINT32_C(1) : addr;
            if (target < base || target - base >= model->size[FLEX_CODE])
                return 0;
        }
    }

    if (read32(model->code + 16u) && !profile_fixed) return 0;

    memcpy(dest[FLEX_CODE].bytes, model->code, model->size[FLEX_CODE]);
    for (unsigned i = 0; i < model->fixup_count; ++i) {
        FlexFixup f = model->fixups[i];
        uint32_t offset = read32(model->code + f.offset) - model->origin[f.region];
        write32(dest[FLEX_CODE].bytes + f.offset, dest[f.region].address + offset);
    }
    for (unsigned i = FLEX_STATE; i < FLEX_REGION_COUNT; ++i)
        if (model->size[i])
            memset(dest[i].bytes, 0, model->size[i]);
    return 1;
}

int flex_chain_plan(const FlexOverlay *const models[FLEX_CHAIN_SLOTS],
                    const FlexRegion arenas[FLEX_REGION_COUNT],
                    FlexAllocation allocations[FLEX_CHAIN_SLOTS])
{
    if (!models || !arenas || !allocations)
        return 0;
    for (unsigned i = 0; i < FLEX_REGION_COUNT; ++i) {
        uint32_t start = arenas[i].address;
        size_t size = arenas[i].capacity;
        if (!size)
            continue;
        if ((start & (FLEX_ALIGNMENT - 1u)) || size > UINT32_MAX - start)
            return 0;
        for (unsigned j = 0; j < i; ++j)
            if (arenas[j].capacity && start < arenas[j].address + arenas[j].capacity &&
                arenas[j].address < start + size)
                return 0;
    }

    uint32_t offsets[FLEX_REGION_COUNT] = {0};
    FlexAllocation plan[FLEX_CHAIN_SLOTS] = {0};
    for (unsigned slot = 0; slot < FLEX_CHAIN_SLOTS; ++slot) {
        const FlexOverlay *model = models[slot];
        if (!model)
            continue;
        for (unsigned i = 0; i < FLEX_REGION_COUNT; ++i) {
            uint32_t size = model->size[i];
            if (!size)
                continue;
            if (offsets[i] > UINT32_MAX - (FLEX_ALIGNMENT - 1u))
                return 0;
            uint32_t aligned = (offsets[i] + FLEX_ALIGNMENT - 1u) & ~(FLEX_ALIGNMENT - 1u);
            if (aligned > arenas[i].capacity || size > arenas[i].capacity - aligned)
                return 0;
            plan[slot].address[i] = arenas[i].address + aligned;
            plan[slot].used[i] = size;
            offsets[i] = aligned + size;
        }
    }
    memcpy(allocations, plan, sizeof plan);
    return 1;
}
