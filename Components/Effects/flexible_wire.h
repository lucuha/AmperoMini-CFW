#ifndef AMPERO_FLEXIBLE_WIRE_H
#define AMPERO_FLEXIBLE_WIRE_H
#include <stdint.h>

enum { FLEX_WIRE_SLOTS = 9, FLEX_NAM_CATEGORY = 9, FLEX_WIRE_BASE_KNOBS = 15, FLEX_WIRE_KNOBS = 20, FLEX_WIRE_EMPTY = 0xff };
enum {
    FLEX_WIRE_OK = 1, FLEX_WIRE_UNSUPPORTED, FLEX_WIRE_MEMORY,
    FLEX_WIRE_BUSY, FLEX_WIRE_IO
};
#define FLEX_WIRE_SLOT UINT32_C(0x30040001)
#define FLEX_WIRE_COMMIT UINT32_C(0x30040002)
#define FLEX_WIRE_STATUS UINT32_C(0x30040003)
#define FLEX_WIRE_LIVE UINT32_C(0x3004000a)
enum { FLEX_WIRE_LIVE_HEADER=11, FLEX_WIRE_LIVE_PAYLOAD=FLEX_WIRE_LIVE_HEADER+3*FLEX_WIRE_KNOBS };
#define FLEX_WIRE_IR UINT32_C(0x30040004)
#define FLEX_WIRE_CACHE_QUERY UINT32_C(0x30040008)
#define FLEX_WIRE_CACHE_USE UINT32_C(0x30040009)
enum { FLEX_CACHE_NAM = 9, FLEX_CACHE_PAYLOAD = 14 };
enum { FLEX_IR_CATEGORY = 4, FLEX_IR_FACTORY = 60, FLEX_IR_LEGACY_MODELS = 70, FLEX_IR_MODELS = 85, FLEX_IR_WORDS = 1024,
       FLEX_IR_WORDS_PER_PACKET = 8, FLEX_IR_CHUNKS = FLEX_IR_WORDS / FLEX_IR_WORDS_PER_PACKET,
       FLEX_IR_PAYLOAD = 7 + 8 * FLEX_IR_WORDS_PER_PACKET };
#define FLEX_WIRE_SLOT_PAYLOAD (9 + 4 * FLEX_WIRE_BASE_KNOBS)
#define FLEX_WIRE_SLOT_EXT UINT32_C(0x30040006)
#define FLEX_WIRE_EXT_PAYLOAD (5 + 4 * (FLEX_WIRE_KNOBS-FLEX_WIRE_BASE_KNOBS))

/* Reflected CRC-32 of the exact little-endian DSP bytes. */
static inline uint32_t flex_asset_crc(const void *data, unsigned bytes)
{
    const uint8_t *p = data;
    uint32_t crc = UINT32_MAX;
    while (bytes--) {
        crc ^= *p++;
        for (unsigned bit = 0; bit < 8; ++bit)
            crc = (crc >> 1) ^ ((0u - (crc & 1u)) & UINT32_C(0xedb88320));
    }
    return ~crc;
}

typedef struct {
    uint8_t category, model, on;
    uint16_t knobs[FLEX_WIRE_KNOBS];
} FlexWireSlot;
enum { FLEX_QUICK_COUNT=3, FLEX_QUICK_BYTES=4*FLEX_QUICK_COUNT };
/* MCU-only preset metadata. Not sent over the MCU/DSP wire. A zero slot
 * means auto; 1..9 identify a specific instance; 255 means unassigned. */
typedef struct { uint8_t slot, category, model, knob; } FlexQuick;
typedef struct {
    FlexWireSlot slots[FLEX_WIRE_SLOTS];
    FlexQuick quick[FLEX_QUICK_COUNT];
} FlexWireChain;
_Static_assert(sizeof(FlexQuick)*FLEX_QUICK_COUNT==FLEX_QUICK_BYTES,"quick layout");
uint8_t ADSP_FlexLive(unsigned index,const FlexWireSlot *slot);
uint8_t ADSP_FlexApply(const FlexWireChain *chain);

#endif
