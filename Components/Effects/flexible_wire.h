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
#define FLEX_WIRE_USAGE UINT32_C(0x3004000c)
#define FLEX_WIRE_TRIP UINT32_C(0x3004000d)
#define FLEX_WIRE_LEARN_WINDOW UINT32_C(0x3004000e)
#define FLEX_WIRE_LEARN_PEAK UINT32_C(0x3004000f)
#define FLEX_WIRE_LEARN_CAPTURE UINT32_C(0x30040010)
/* Experimental R32 read-only diagnostic; unsupported by standard firmware. */
#define FLEX_WIRE_LEARN_DETAIL UINT32_C(0x30040011)
enum { FLEX_LEARN_PEAK_VERSION=1, FLEX_LEARN_RUN_ID=52, FLEX_LEARN_PEAK_CAP=60 };
enum { FLEX_LEARN_CAPTURE_VERSION=1, FLEX_LEARN_CAPTURE_CAP=61 };
enum { FLEX_LEARN_WINDOW_VERSION = 1, FLEX_USAGE_LEARN_WINDOW = 27 };
enum { FLEX_LEARN_IDLE, FLEX_LEARN_RUNNING, FLEX_LEARN_TAIL,
       FLEX_LEARN_FINISHED, FLEX_LEARN_TRIPPED, FLEX_LEARN_STOPPED };
enum { FLEX_LEARN_WINDOW_PAYLOAD = 4 + 6 * 8 };
typedef struct {
    uint32_t peak, period, blocks, busy, trip_at, learned_at;
    uint8_t state, slot, capture_available;
    uint32_t peak_run; /* 0 if a companion peak packet is unsupported */
} FlexLearnWindow;
uint8_t ADSP_FlexLearnWindow(FlexLearnWindow *window);
enum { FLEX_TRIP_TIMING_VERSION = 1, FLEX_USAGE_TRIP_CAPABILITY = 18, FLEX_USAGE_TRIP_GENERATION = 19 };
/* Elapsed CYCCNT, including IRQ preemption in the interrupted stage. */
enum { FLEX_TIME_WAIT, FLEX_TIME_NAM, FLEX_TIME_DEN, FLEX_TIME_POST,
       FLEX_TIME_OUT, FLEX_TIME_OTHER, FLEX_TIME_TOTAL, FLEX_TIME_COUNT };
enum { FLEX_TRIP_TIMING_PAYLOAD = 2 + 8 * (FLEX_TIME_COUNT + 2) };
typedef struct {
    uint32_t cycles[FLEX_TIME_COUNT], period;
} FlexTripTiming;
uint8_t ADSP_FlexTripTiming(uint8_t stage, uint32_t generation, FlexTripTiming *timing);
enum { FLEX_LEARN_PEAK_PAYLOAD = 2 + 8 * (3 + FLEX_TIME_TOTAL) };
typedef struct {
    uint32_t block, done, cycles[FLEX_TIME_COUNT];
} FlexLearnPeak;
uint8_t ADSP_FlexLearnPeak(const FlexLearnWindow *window, FlexLearnPeak *peak);
/* Pair order: completion block, then the immediately previous audio block.
 * Capture is the monitored slot's NrProfileCapture wall time, within OTHER. */
enum { FLEX_LEARN_CAPTURE_VALUES=6, FLEX_LEARN_CAPTURE_PAYLOAD=2+8*(2+FLEX_LEARN_CAPTURE_VALUES) };
typedef struct {
    uint32_t capture, previous_capture, other, previous_other, total, previous_total;
} FlexLearnCapture;
uint8_t ADSP_FlexLearnCapture(const FlexLearnWindow *window, FlexLearnCapture *capture);
enum { FLEX_USAGE_VERSION=1, FLEX_USAGE_UNAVAILABLE=127 };
enum { FLEX_USAGE_DIAG_VERSION=2, FLEX_USAGE_LATCH_VERSION=3, FLEX_USAGE_PHASE_VERSION=4 };
enum { FLEX_TRIP_NONE, FLEX_TRIP_OTHER, FLEX_TRIP_LOAD, FLEX_TRIP_NAM, FLEX_TRIP_DENOISE,
       FLEX_TRIP_MSG, FLEX_TRIP_PRE, FLEX_TRIP_POST, FLEX_TRIP_CAPTURE };
typedef struct {
    uint8_t audio, code, state, history, diagnostics, trip, trip_timing, learn_window;
    uint16_t load, nam, other;
    uint32_t trip_generation;
} FlexUsage;
uint8_t ADSP_FlexUsage(FlexUsage *usage);
#define FLEX_WIRE_LEARN_STATUS UINT32_C(0x3004000b)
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
enum { FLEX_CTRL_LEARN=16, FLEX_EXP_VOLUME=10, FLEX_EXP_COUNT=3 };
/* MCU-only, seven bytes on disk. CTRL: 1..9 switch, 17..25 Learn.
 * EXP: lower nibble = target (0=None, 1..9 slot, 10=volume);
 * upper nibble = curve (0 linear, 1 exponential, 2 logarithmic). */
typedef struct {
    uint8_t ctrl[FLEX_QUICK_COUNT], exp_target, exp_knob, heel, toe;
} FlexAssignments;
_Static_assert(sizeof(FlexAssignments)==7,"assignment layout");
typedef struct {
    FlexWireSlot slots[FLEX_WIRE_SLOTS];
    FlexQuick quick[FLEX_QUICK_COUNT];
#ifndef AMPERO_FLEX_DSP
    FlexAssignments assign;
#endif
} FlexWireChain;
_Static_assert(sizeof(FlexQuick)*FLEX_QUICK_COUNT==FLEX_QUICK_BYTES,"quick layout");
/* Internal preview overlay IDs, independent of the UI's NR grouping. */
enum { FLEX_LEARN_NONE=FLEX_WIRE_KNOBS };
static inline unsigned FlexLearnKnob(unsigned category,unsigned model)
{
#ifdef AMPERO_CHLORINE_PREVIEW
    if (category==6 && model==43) return 5; /* CHR Denoise */
    if (category==6 && model==44) return 11; /* CHR Noise Red */
#else
    (void)category; (void)model;
#endif
    return FLEX_LEARN_NONE;
}
uint16_t ADSP_FlexLearnDone(void);
uint8_t ADSP_FlexLive(unsigned index,const FlexWireSlot *slot);
uint8_t ADSP_FlexApply(const FlexWireChain *chain);

#endif
