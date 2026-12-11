#include "app.h"
#include "audio_profile.h"
#include "flexible_overlay.h"
#include "flexible_runtime.h"
#include "flexible_controls.h"
#include "memory_layout.h"
#include "cabinet_ir.h"
#include "noise_profile_store.h"
#ifdef AMPERO_FLEX_NAM
#include "device_rate.h"
#include "nam_bank_wire.h"
#ifdef AMPERO_NAM_BANK
_Static_assert((int)NAM_BANK_WORDS == (int)NAM_A2_WEIGHTS, "NAM coefficient count mismatch");
static float nam_draft[NAM_BANK_WORDS] __attribute__((section(".nam_bulk_bss")));
#ifdef AMPERO_NAM_FAST_DATA
static float nam_active[NAM_BANK_WORDS] __attribute__((aligned(32)));
#else
static float nam_active[NAM_BANK_WORDS] __attribute__((section(".nam_bulk_bss")));
#endif
/* Compute the same reflected CRC32 a nibble at a time, without rescaling
 * or changing the on-wire coefficient bytes. */
static uint32_t nam_crc_update(uint32_t crc, uint32_t word)
{
    static const uint32_t step[16] = {
        0x00000000,0x1db71064,0x3b6e20c8,0x26d930ac,0x76dc4190,0x6b6b51f4,0x4db26158,0x5005713c,
        0xedb88320,0xf00f9344,0xd6d6a3e8,0xcb61b38c,0x9b64c2b0,0x86d3d2d4,0xa00ae278,0xbdbdf21c
    };
    /* DSP/USB weight encoding is little-endian. */
    crc^=word;
    for (unsigned i=0;i<8;++i)
        crc=(crc>>4)^step[crc&15u];
    return crc;
}
static unsigned nam_model, nam_next;
static uint32_t nam_draft_crc;
#endif
static FlexOverlay nam_storage;
static NamA2Device *nam_slots[FLEX_WIRE_SLOTS];
#endif

/*
 * Keep the published looper maximum unchanged. Give it all samples at
 * LOOPER_MAX_RECORD_SAMPLES plus 64 KiB for gradual/sync handling before
 * the flex arena. No legacy overlay or package is moved.
 */
#define FLEX_CODE_BYTES (320u * 1024u)
#define FLEX_STATE_BYTES (96u * 1024u)
#define FLEX_HISTORY_BYTES (6u * 1024u * 1024u + 256u * 1024u)
#define FLEX_BYTES (FLEX_CODE_BYTES + FLEX_STATE_BYTES + FLEX_HISTORY_BYTES)
#define FLEX_BASE (LOOP_MEMORY_start + LOOP_MEMORY_size - FLEX_BYTES)
#define FLEX_IR_BYTES (FLEX_WIRE_SLOTS * FLEX_IR_WORDS * sizeof(int32_t))
#define FLEX_IR_BASE (FLEX_BASE - FLEX_IR_BYTES)
#define FLEX_IR_CACHE_BASE (FLEX_IR_BASE - FLEX_IR_BYTES)
_Static_assert(LOOP_MEMORY_size >= FLEX_BYTES + 2 * FLEX_IR_BYTES + LOOPER_MAX_RECORD_BYTES + (64u * 1024u),
               "flexible chain overlaps recording storage");
_Static_assert((FLEX_BASE & 31u) == 0, "unaligned flex arenas");
_Static_assert(FLEX_WIRE_BASE_KNOBS == ALGOR_PARA_NUM, "wire knob mismatch");

static const FlexRegion arenas[FLEX_REGION_COUNT] = {
    { NULL, FLEX_BASE, FLEX_CODE_BYTES },
    { NULL, FLEX_BASE + FLEX_CODE_BYTES, FLEX_STATE_BYTES },
    { NULL, FLEX_BASE + FLEX_CODE_BYTES + FLEX_STATE_BYTES, FLEX_HISTORY_BYTES }
};
static FlexWireChain draft, candidate, current;
static FlexOverlay cab_storage;
static uint32_t ir_seen[FLEX_WIRE_SLOTS][FLEX_IR_CHUNKS / 32];
static struct CabinetIRState *cabinets[FLEX_WIRE_SLOTS];
typedef struct { uint32_t crc; uint8_t model, valid; } AssetKey;
static volatile AssetKey ir_cache[FLEX_WIRE_SLOTS], nam_cache;
static uint8_t ir_reuse[FLEX_WIRE_SLOTS], nam_reuse;
static int32_t *cached_ir(unsigned slot)
{
    return (int32_t *)(uintptr_t)(FLEX_IR_CACHE_BASE + slot * FLEX_IR_WORDS * sizeof(int32_t));
}

static int32_t *ir_words(unsigned slot)
{
    return (int32_t *)(uintptr_t)(FLEX_IR_BASE + slot * FLEX_IR_WORDS * sizeof(int32_t));
}

static int ir_complete(unsigned slot)
{
    for (unsigned i = 0; i < FLEX_IR_CHUNKS / 32; ++i)
        if (ir_seen[slot][i] != UINT32_MAX)
            return 0;
    return 1;
}
static const FlexOverlay *models[FLEX_WIRE_SLOTS];
static FlexAllocation placement[FLEX_WIRE_SLOTS];
static algorithmProcess_t process[FLEX_WIRE_SLOTS];
#ifdef AMPERO_DENOISE_ITCM
enum { DENOISE_ITCM_BYTES = 20u * 1024u };
/* One optional fast copy. Keep the original planner and its SDRAM allocation
 * as a fallback, including the full cost if another instance is present. */
static uint8_t denoise_code[DENOISE_ITCM_BYTES]
    __attribute__((section(".denoise_itcm"), aligned(32)));
static uint8_t *denoise_fast_code(unsigned slot)
{
    const FlexWireSlot *s = &current.slots[slot];
    if (!s->on || s->category != 6 || s->model != 43 ||
        models[slot]->size[FLEX_CODE] > sizeof denoise_code)
        return NULL;
    for (unsigned prior = 0; prior < slot; ++prior)
        if (models[prior] && current.slots[prior].on &&
            current.slots[prior].category == 6 && current.slots[prior].model == 43 &&
            models[prior]->size[FLEX_CODE] <= sizeof denoise_code)
            return NULL;
    return denoise_code;
}
#endif

static NrProfileHook profiles[FLEX_WIRE_SLOTS];
static uint8_t profile_kinds[FLEX_WIRE_SLOTS];
#ifdef FLEX_DENOISE_WORKER
/* PendSV is the sole scheduler and overlay owner.  No callback from the
 * lower-priority foreground, and no deferred calls after a chain reload. */
static uint16_t denoise_worker_want, denoise_worker_supported, denoise_worker_relearn;
static uint16_t denoise_worker_age[FLEX_WIRE_SLOTS];
static uint8_t denoise_worker_cursor;
static void denoise_worker_arm(unsigned slot)
{
    if(!(denoise_worker_supported & (1u<<slot)))return;
    const unsigned arm=profiles[slot](NULL,NR_DEN_BG_ARMABLE);
    if(arm==NR_DEN_BG_SUPPORTED || arm==NR_DEN_BG_RELEARN) {
        if(arm==NR_DEN_BG_RELEARN) denoise_worker_relearn |= 1u<<slot;
        else denoise_worker_relearn &= ~(1u<<slot);
        denoise_worker_age[slot]=0;
        denoise_worker_want |= 1u<<slot;
    }
}
#endif
_Static_assert((int)FLEX_WIRE_SLOTS==(int)NR_PROFILE_SLOTS,"noise profile slot count");
/* Aligned, atomic view for the SPI IRQ. Zero means no active Free Chain. */
static volatile uint32_t arena_usage;
extern volatile uint32_t flex_last_audio_cycles;

static void publish_arena_usage(void)
{
    uint32_t packed = 1u;
    for (unsigned region = 0; region < FLEX_REGION_COUNT; ++region) {
        uint32_t end = 0;
        for (unsigned slot = 0; slot < FLEX_WIRE_SLOTS; ++slot) {
            if (placement[slot].used[region])
                end = placement[slot].address[region] - arenas[region].address
                    + placement[slot].used[region];
        }
        /* Round allocated nonzero bytes up to 1% rather than showing 0%. */
        uint32_t capacity = arenas[region].capacity;
        _Static_assert(FLEX_HISTORY_BYTES <= UINT32_MAX / 101u, "arena usage overflow");
        packed |= ((end * 100u + capacity - 1u) / capacity) << (1 + 7 * region);
    }
    arena_usage = packed;
}

#ifdef AMPERO_AUDIO_PROFILE
static void usage_word(volatile uint8_t *data, uint32_t value)
{
    if(value>UINT16_MAX) value=UINT16_MAX;
    for(unsigned i=0;i<4;++i) data[i]=(value>>(4*i))&15u;
}
#endif

void flex_dsp_usage(volatile uint8_t *data)
{
    uint32_t cycles = flex_last_audio_cycles;
    uint32_t period = ((uint64_t)SystemCoreClock * AUDIO_HALF_FRAME_LEN) / 44100u;
    uint32_t packed = arena_usage;
    data[0] = FLEX_USAGE_VERSION;
    data[1] = FLEX_USAGE_UNAVAILABLE;
    if (period && cycles != UINT32_MAX && (DWT->CTRL & DWT_CTRL_CYCCNTENA_Msk))
        data[1] = cycles >= period ? 100u : (cycles * 100ull + period / 2u) / period;
    for (unsigned region = 0; region < FLEX_REGION_COUNT; ++region)
        data[2 + region] = packed ? (packed >> (1 + 7 * region)) & 127u : FLEX_USAGE_UNAVAILABLE;
#ifdef AMPERO_AUDIO_PROFILE
    if (audio_profile.enabled) {
        _Static_assert(AUDIO_STAGE_OTHER+1 == FLEX_TRIP_OTHER &&
                       AUDIO_STAGE_LOAD+1 == FLEX_TRIP_LOAD &&
                       AUDIO_STAGE_NAM+1 == FLEX_TRIP_NAM &&
                       AUDIO_STAGE_DENOISE+1 == FLEX_TRIP_DENOISE &&
                       AUDIO_STAGE_MSG+1 == FLEX_TRIP_MSG &&
                       AUDIO_STAGE_PRE+1 == FLEX_TRIP_PRE &&
                       AUDIO_STAGE_POST+1 == FLEX_TRIP_POST &&
                       AUDIO_STAGE_CAPTURE+1 == FLEX_TRIP_CAPTURE,
                       "Diagnostic stage IDs must match the wire format");
        data[0] = FLEX_USAGE_PHASE_VERSION;
        data[FLEX_USAGE_TRIP_CAPABILITY] = FLEX_TRIP_TIMING_VERSION;
        data[FLEX_USAGE_LEARN_WINDOW] = FLEX_LEARN_WINDOW_VERSION;
        data[17] = (uint8_t)audio_profile_trip;
        if (data[17])
            audio_trip_write_word(data + FLEX_USAGE_TRIP_GENERATION, audio_trip_generation);
        uint32_t load, nam, total, verify;
        /* Codec ISR owns all three counters. Retry on preemption so a
         * single overlap cannot move between categories in the reply. */
        do {
            total=audio_profile_overlapping_irqs;
            load=audio_profile_load_overlaps;
            nam=audio_profile_nam_overlaps;
            verify=audio_profile_overlapping_irqs;
        } while (total!=verify);
        usage_word(data+5,load);
        usage_word(data+9,nam);
        usage_word(data+13,total>=load && total-load>=nam ? total-load-nam : 0);
    }
#endif
}

static uint8_t bypass[FLEX_WIRE_SLOTS];
static uint16_t extension[FLEX_WIRE_SLOTS][FLEX_WIRE_KNOBS];
static uint16_t seen, ext_seen, draft_token, pending_token;
static uint8_t pending, active;
static uint16_t current_token;
static uint16_t live_knobs[FLEX_WIRE_KNOBS];
static unsigned live_slot;
static volatile uint32_t reply;
static volatile uint32_t learn_status; /* Active chain token plus per-slot completion bits. */

void flex_dsp_learn_status(volatile uint8_t *data)
{
    const uint32_t snapshot=learn_status;
    const uint16_t token=snapshot>>16;
    for(unsigned n=0;n<4;++n) data[n]=(token>>(4*n))&15u;
    for(unsigned n=0;n<3;++n) data[4+n]=(snapshot>>(4*n))&15u;
}

static uint16_t word(const volatile uint8_t *data)
{
    return (uint16_t)(data[0] & 15u) | (uint16_t)(data[1] & 15u) << 4 |
           (uint16_t)(data[2] & 15u) << 8 | (uint16_t)(data[3] & 15u) << 12;
}

uint8_t flex_dsp_cache_hit(const volatile uint8_t *data)
{
    const volatile AssetKey *key;
    if (data[4] == FLEX_CACHE_NAM)
        key = &nam_cache;
    else if (data[4] < FLEX_WIRE_SLOTS)
        key = &ir_cache[data[4]];
    else
        return 0;
    uint32_t crc = word(data+6) | (uint32_t)word(data+10) << 16;
    return key->valid && key->model == data[5] && key->crc == crc;
}

void flex_dsp_reply(volatile uint8_t *data)
{
    const uint32_t snapshot = reply;
    const uint16_t token = snapshot >> 8;
    data[0] = snapshot & 0xffu;
    for (unsigned n = 0; n < 4; ++n)
        data[n + 1] = (token >> (n * 4)) & 15u;
}

static void report(uint16_t token, uint8_t status)
{
    /* Publish token and status as one aligned store for the SPI IRQ. */
    reply = ((uint32_t)token << 8) | status;
}

/* Control-only Apply retains DSP history and learned noise profiles.
 * An enabled CAB/NAM must explicitly reuse the existing cached bytes. */
#ifdef AMPERO_CHLORINE_PREVIEW
static int live_preview_slot(const FlexWireSlot *s)
{
    return (s->category==3 && s->model==2) ||
           (s->category==5 && s->model==7) ||
           (s->category==6 && s->model>=30 && s->model<=45) ||
           (s->category==7 && s->model>=17 && s->model<=18) ||
           (s->category==8 && s->model>=11 && s->model<=18);
}

static int same_overlay_layout(void)
{
    if(!active) return 0;
    int live=0;
    for(unsigned i=0;i<FLEX_WIRE_SLOTS;++i){
        const FlexWireSlot *old=&current.slots[i], *next=&draft.slots[i];
        live |= live_preview_slot(next);
        if(!live_preview_slot(next) && next->category!=FLEX_WIRE_EMPTY &&
           (old->on!=next->on || memcmp(old->knobs,next->knobs,sizeof old->knobs))) return 0;
        if(old->category!=next->category || old->model!=next->model)
            return 0;
        if(next->on && next->category==FLEX_IR_CATEGORY && !ir_reuse[i])
            return 0;
#ifdef AMPERO_NAM_BANK
        if(next->on && next->category==FLEX_NAM_CATEGORY && (!nam_reuse || nam_model!=next->model))
            return 0;
#else
        if(next->category==FLEX_NAM_CATEGORY)
            return 0;
#endif
    }
    return live;
}

#endif

void flex_dsp_message(uint32_t address, const uint8_t *data, uint16_t size)
{
    if (size < 5)
        return;
    uint16_t token = word(data);
    if (!token)
        return;
    if (pending) {
        /* Do not replace an accepted transaction while its result is pending. */
        return;
    }
    if(address==FLEX_WIRE_LIVE) {
        if(size<FLEX_WIRE_LIVE_PAYLOAD || !active || data[8]>=FLEX_WIRE_SLOTS ||
           word(data+4)!=current_token) { report(token,FLEX_WIRE_UNSUPPORTED); return; }
        unsigned i=data[8], model=(data[9]&15u) | (data[10]&15u)<<4;
        const FlexWireSlot *s=&current.slots[i];
        if(s->model!=model || (!process[i] && !cabinets[i] && s->category!=FLEX_IR_CATEGORY) ||
           s->category==FLEX_NAM_CATEGORY) { report(token,FLEX_WIRE_UNSUPPORTED); return; }
        const FlexControls *controls=FlexControlsFind(s->category,s->model);
        for(unsigned k=0;k<FLEX_WIRE_KNOBS;k++) {
            const uint8_t *p=data+FLEX_WIRE_LIVE_HEADER+3*k;
            unsigned v=(p[0]&63u) | (p[1]&63u)<<6 | (p[2]&15u)<<12;
            if(k>=FLEX_WIRE_BASE_KNOBS &&
               ((!controls && v) || (controls && v>controls->extra[k-FLEX_WIRE_BASE_KNOBS].max))) {
                report(token,FLEX_WIRE_UNSUPPORTED); return;
            }
            live_knobs[k]=v;
        }
        live_slot=i;
        pending_token=token;
        pending=4;
        report(token,FLEX_WIRE_BUSY);
        return;
    }
    if(address==FLEX_WIRE_SLOT_EXT) {
        if(size<FLEX_WIRE_EXT_PAYLOAD || token!=draft_token || data[4]>=FLEX_WIRE_SLOTS ||
           !(seen&(1u<<data[4]))) return;
        FlexWireSlot *s=&draft.slots[data[4]];
        if(!FlexControlsFind(s->category,s->model)) return;
        for(unsigned k=FLEX_WIRE_BASE_KNOBS;k<FLEX_WIRE_KNOBS;k++)
            s->knobs[k]=word(data+5+4*(k-FLEX_WIRE_BASE_KNOBS));
        ext_seen|=1u<<data[4];
        return;
    }
    if (address == FLEX_WIRE_SLOT) {
        if (size < FLEX_WIRE_SLOT_PAYLOAD || data[4] >= FLEX_WIRE_SLOTS || data[8] > 1)
            return;
        if (draft_token != token) {
            draft_token = token;
            seen = ext_seen = 0;
            memset(ir_seen, 0, sizeof ir_seen);
            memset(ir_reuse, 0, sizeof ir_reuse);
            nam_reuse=0;
#ifdef AMPERO_NAM_BANK
            nam_model=0; nam_next=0;
#endif
        }
        unsigned index = data[4];
        FlexWireSlot *slot = &draft.slots[index];
        memset(ir_seen[index], 0, sizeof ir_seen[index]);
        ir_reuse[index]=0;
        slot->category = data[5];
        slot->model = (data[6] & 15u) | (data[7] & 15u) << 4;
        slot->on = data[8];
        ext_seen&=~(1u<<index);
        memset(slot->knobs,0,sizeof slot->knobs);
        for (unsigned k = 0; k < FLEX_WIRE_BASE_KNOBS; ++k)
            slot->knobs[k] = word(data + 9 + k * 4);
        seen |= (uint16_t)(1u << index);
        return;
    }
    if (address == FLEX_WIRE_CACHE_USE) {
        if (size < FLEX_CACHE_PAYLOAD || token != draft_token || seen != 0x1ffu ||
            !flex_dsp_cache_hit(data)) return;
        if (data[4] == FLEX_CACHE_NAM) {
#ifdef AMPERO_NAM_BANK
            nam_reuse=1;
            nam_model=data[5];
#endif
        } else if (draft.slots[data[4]].category == FLEX_IR_CATEGORY &&
                   draft.slots[data[4]].model == data[5] && draft.slots[data[4]].on)
            ir_reuse[data[4]]=1;
        return;
    }
#ifdef AMPERO_NAM_BANK
    if (address == NAM_SPI_DATA) {
        if (size<7+8*NAM_SPI_WORDS || token!=draft_token ||
            seen!=0x1ffu || data[4]<1 || data[4]>NAM_BANK_SLOTS ||
            data[5]>15 || data[6]>15) return;
        unsigned chunk=data[5]|(unsigned)data[6]<<4;
        if (chunk!=nam_next || chunk>=NAM_SPI_CHUNKS ||
            (chunk && nam_model!=data[4])) return;
        uint32_t crc=chunk ? nam_draft_crc : UINT32_MAX;
        for (unsigned n=0;n<NAM_SPI_WORDS;++n) {
            unsigned i=chunk*NAM_SPI_WORDS+n;
            if(i>=NAM_BANK_WORDS) break;
            const uint8_t *p=data+7+n*8;
            uint32_t bits=word(p)|(uint32_t)word(p+4)<<16;
            if(!nam_bank_word_valid(bits)) return;
            memcpy(&nam_draft[i],&bits,4);
            crc=nam_crc_update(crc,bits);
        }
        /* Do not advance the fingerprint when a chunk is only partly valid. */
        nam_draft_crc=crc;
        nam_reuse=0; nam_model=data[4]; ++nam_next;
        return;
    }
#endif
    if (address == FLEX_WIRE_IR) {
        if (size < FLEX_IR_PAYLOAD || token != draft_token ||
            data[4] >= FLEX_WIRE_SLOTS || data[5] > 15 || data[6] > 15)
            return;
        unsigned slot = data[4], chunk = data[5] | (unsigned)data[6] << 4;
        if (chunk >= FLEX_IR_CHUNKS || !(seen & (1u << slot)) ||
            draft.slots[slot].category != FLEX_IR_CATEGORY || !draft.slots[slot].on)
            return;
        int32_t *dest = ir_words(slot) + chunk * FLEX_IR_WORDS_PER_PACKET;
        for (unsigned i = 0; i < FLEX_IR_WORDS_PER_PACKET; ++i) {
            const uint8_t *in = data + 7 + i * 8;
            uint32_t bits = word(in) | (uint32_t)word(in + 4) << 16;
            memcpy(&dest[i], &bits, sizeof bits);
        }
        ir_reuse[slot]=0;
        ir_seen[slot][chunk / 32] |= UINT32_C(1) << (chunk % 32);
        return;
    }
    if (address != FLEX_WIRE_COMMIT)
        return;
    if (data[4] > 2 || (data[4] && (seen != 0x1ffu || token != draft_token))) {
        report(token, FLEX_WIRE_IO);
        return;
    }
    if(data[4]) {
        unsigned needed=0;
        for(unsigned i=0;i<FLEX_WIRE_SLOTS;i++){
            const FlexWireSlot *s=&draft.slots[i];
            const FlexControls *controls=FlexControlsFind(s->category,s->model);
            if(!controls) continue;
            needed|=1u<<i;
            for(unsigned k=FLEX_WIRE_BASE_KNOBS;k<FLEX_WIRE_KNOBS;k++){
                if(s->knobs[k]>controls->extra[k-FLEX_WIRE_BASE_KNOBS].max){
                    report(token,FLEX_WIRE_UNSUPPORTED);return;
                }
            }
        }
        if(needed!=ext_seen || (data[4]==2)!=!!needed){report(token,FLEX_WIRE_IO);return;}
    }
#ifdef AMPERO_CHLORINE_PREVIEW
    if(data[4] && same_overlay_layout()) {
        candidate=draft;
        pending_token=token;
        pending=3;
        seen=0;
        report(token,FLEX_WIRE_BUSY);
        return;
    }
#endif
    memset(models, 0, sizeof models);
    if (data[4]) {
#ifdef AMPERO_FLEX_NAM
        unsigned nam_count = 0;
        nam_storage.size[FLEX_STATE] = sizeof(NamA2Device);
#endif
        cab_storage.size[FLEX_STATE] = CabinetIRStateSize();
        for (unsigned i = 0; i < FLEX_WIRE_SLOTS; ++i) {
            FlexWireSlot *slot = &draft.slots[i];
            if (slot->category == FLEX_WIRE_EMPTY)
                continue;
#ifdef AMPERO_FLEX_NAM
            if (slot->category == FLEX_NAM_CATEGORY) {
                unsigned supported=0;
#ifdef AMPERO_NAM_BANK
                if (slot->model && slot->model<=NAM_BANK_SLOTS)
                    supported=!slot->on || (nam_model==slot->model && (nam_reuse || nam_next==NAM_SPI_CHUNKS));
#endif
                if (!supported || (slot->on && ++nam_count > 1)) {
                    report(token, FLEX_WIRE_UNSUPPORTED);
                    return;
                }
                if (slot->on)
                    models[i] = &nam_storage;
                continue;
            }
#endif
            if (slot->category == FLEX_IR_CATEGORY) {
                if (slot->model >= FLEX_IR_MODELS || (slot->on && !ir_reuse[i] && !ir_complete(i))) {
                    report(token, slot->model >= FLEX_IR_MODELS ? FLEX_WIRE_UNSUPPORTED : FLEX_WIRE_IO);
                    return;
                }
                if (slot->on)
                    models[i] = &cab_storage;
                continue;
            }
            models[i] = flex_catalog_lookup(slot->category, slot->model);
            if (!models[i]) {
                report(token, FLEX_WIRE_UNSUPPORTED);
                return;
            }
        }
        if (!flex_chain_plan(models, arenas, placement)) {
            report(token, FLEX_WIRE_MEMORY);
            return;
        }
        candidate = draft;
    }
    pending_token = token;
    pending = data[4] ? 1 : 2;
    seen = 0;
    report(token, FLEX_WIRE_BUSY);
    _param.algorithm_init_flag = 1;
    /* Do not restart a fade already in flight; a pending load only runs
       while muted. Legacy commands may still signal their own refresh. */
    if (_param.output_gradual_step == GRADUAL_STEP_NORMAL ||
        _param.output_gradual_step >= GRADUAL_STEP_POST_MUTE)
        gradual_check();
}

void flex_dsp_load_pending(void)
{
    if (!pending)
        return;
    if (pending == 4) {
        FlexWireSlot *s=&current.slots[live_slot];
        unsigned k=FlexLearnKnob(s->category,s->model);
        /* Keep completion visible through a failed/lost falling-edge ACK.
         * Only the next rising edge consumes the old completion. */
        if(k<FLEX_WIRE_KNOBS && !s->knobs[k] && live_knobs[k]) {
            learn_status &= ~(1u<<live_slot);
#ifdef FLEX_DENOISE_WORKER
            denoise_worker_arm(live_slot);
#endif
#ifdef AMPERO_AUDIO_PROFILE
            if (s->on && s->category == 6 && s->model == 43)
                audio_learn_begin(live_slot);
#endif
        }
        memcpy(s->knobs,live_knobs,sizeof live_knobs);
        pending=0;
        report(pending_token,FLEX_WIRE_OK);
        return;
    }
    if (pending == 3) {
#if defined(AMPERO_AUDIO_PROFILE) || defined(FLEX_DENOISE_WORKER)
        for (unsigned i = 0; i < FLEX_WIRE_SLOTS; ++i) {
            if (candidate.slots[i].category != 6 || candidate.slots[i].model != 43)
                continue;
            const unsigned key = FlexLearnKnob(6, 43);
            if (!current.slots[i].knobs[key] && candidate.slots[i].knobs[key]) {
#ifdef AMPERO_AUDIO_PROFILE
                if(candidate.slots[i].on) audio_learn_begin(i);
#endif
#ifdef FLEX_DENOISE_WORKER
                denoise_worker_arm(i);
#endif
            }
        }
#endif
        current=candidate;
        current_token=pending_token;
        learn_status=(uint32_t)current_token<<16;
        pending=0;
        report(pending_token,FLEX_WIRE_OK);
        return;
    }
#ifdef AMPERO_AUDIO_PROFILE
    audio_learn_stop();
#endif
#ifdef FLEX_DENOISE_WORKER
    denoise_worker_want=denoise_worker_supported=denoise_worker_relearn=0;
    denoise_worker_cursor=0;
#endif
    if (pending == 1) {
        arena_usage = 0;
        memset(process, 0, sizeof process);
        memset(profiles, 0, sizeof profiles);
        memset(profile_kinds, 0, sizeof profile_kinds);
        memset(cabinets, 0, sizeof cabinets);
#ifdef AMPERO_FLEX_NAM
        memset(nam_slots, 0, sizeof nam_slots);
#endif
        memset(bypass, 0, sizeof bypass);
        memset(extension, 0, sizeof extension);
        current = candidate;
        for (unsigned slot = 0; slot < FLEX_WIRE_SLOTS; ++slot) {
            if (!models[slot])
                continue;
#ifdef AMPERO_FLEX_NAM
            if (models[slot] == &nam_storage) {
                NamA2Device *state = (void *)(uintptr_t)placement[slot].address[FLEX_STATE];
                const float *weights=NULL;
#ifdef AMPERO_NAM_BANK
                if(current.slots[slot].model) {
                    if (!nam_reuse) {
                        nam_cache.valid=0;
                        memcpy(nam_active,nam_draft,sizeof nam_active);
                        nam_cache.crc=~nam_draft_crc;
                        nam_cache.model=current.slots[slot].model;
                        nam_cache.valid=1;
                    }
                    weights=nam_active;
                }
#endif
                if (!nam_a2_device_init(state, weights, NAM_A2_WEIGHTS)) {
                    active=0;
                    pending=0;
                    report(pending_token,FLEX_WIRE_IO);
                    return;
                }
                nam_slots[slot] = state;
                continue;
            }
#endif
            if (models[slot] == &cab_storage) {
                cabinets[slot] = (void *)(uintptr_t)placement[slot].address[FLEX_STATE];
                if (!ir_reuse[slot]) {
                    ir_cache[slot].valid=0;
                    memcpy(cached_ir(slot),ir_words(slot),FLEX_IR_WORDS*sizeof(int32_t));
                    ir_cache[slot].crc=flex_asset_crc(cached_ir(slot),FLEX_IR_WORDS*sizeof(int32_t));
                    ir_cache[slot].model=current.slots[slot].model;
                    ir_cache[slot].valid=1;
                }
                CabinetIRInit(cabinets[slot], current.slots[slot].knobs, cached_ir(slot));
                continue;
            }
            FlexRegion dest[FLEX_REGION_COUNT];
            for (unsigned i = 0; i < FLEX_REGION_COUNT; ++i) {
                dest[i].address = placement[slot].address[i];
                dest[i].bytes = (uint8_t *)(uintptr_t)dest[i].address;
                dest[i].capacity = placement[slot].used[i];
            }
#ifdef AMPERO_DENOISE_ITCM
            uint8_t *const fast_code = denoise_fast_code(slot);
            if (fast_code) {
                dest[FLEX_CODE].address = (uint32_t)(uintptr_t)fast_code;
                dest[FLEX_CODE].bytes = fast_code;
                dest[FLEX_CODE].capacity = sizeof denoise_code;
            }
#endif
            if (!flex_overlay_load(models[slot], dest)) {
                active = 0;
                learn_status = 0;
                pending = 0;
                report(pending_token, FLEX_WIRE_IO);
                return;
            }
#ifdef AMPERO_DENOISE_ITCM
            if (!fast_code)
#endif
            SCB_CleanDCache_by_Addr((uint32_t *)dest[FLEX_CODE].bytes, dest[FLEX_CODE].capacity);
        }
        SCB_InvalidateICache();
        for (unsigned slot = 0; slot < FLEX_WIRE_SLOTS; ++slot) {
            if (!models[slot] || models[slot] == &cab_storage)
                continue;
#ifdef AMPERO_FLEX_NAM
            if (models[slot] == &nam_storage)
                continue;
#endif
            const ALGOR_LIST_t *entries = (const void *)(uintptr_t)placement[slot].address[FLEX_CODE];
#ifdef AMPERO_DENOISE_ITCM
            const uint8_t *const fast_code = denoise_fast_code(slot);
            if (fast_code)
                entries = (const void *)fast_code;
#endif
            process[slot] = entries->AlgorFun;
            entries->AlgorFunInit(current.slots[slot].knobs, &_param.tap_tempo);
            /* Offset 16 is the optional, loader-validated Thumb callback. */
            uint32_t hook_word;
            memcpy(&hook_word,(const uint8_t *)entries+16,sizeof hook_word);
            if (hook_word) {
                profiles[slot]=(NrProfileHook)(uintptr_t)hook_word;
                profile_kinds[slot]=profiles[slot](NULL,0);
                NrProfileRestore(slot,profile_kinds[slot],profiles[slot]);
#ifdef FLEX_DENOISE_WORKER
                /* The particular loaded hook opts in. Older overlays return
                 * their kind, which is deliberately not a capability token. */
                if(current.slots[slot].category==6 && current.slots[slot].model==43 &&
                   audio_learn_period_cycles &&
                   profiles[slot](NULL,NR_DEN_BG_ENABLE)==NR_DEN_BG_SUPPORTED)
                    denoise_worker_supported |= 1u<<slot;
#endif
            }
        }
        current_token=pending_token;
        learn_status=(uint32_t)current_token<<16;
        publish_arena_usage();
        active = 1;
    } else {
        active = 0;
        arena_usage = 0;
        learn_status=0;
    }
    pending = 0;
    report(pending_token, FLEX_WIRE_OK);
}

void flex_dsp_apply_live_controls(void)
{
    if (pending == 3 || pending == 4) flex_dsp_load_pending();
}

static __attribute__((noinline)) int process_chain(float *samples, uint16_t count, const float *input)
{
#ifdef AMPERO_AUDIO_PROFILE
    const uint32_t parent_stage = audio_profile_stage;
#endif
    for (unsigned i = 0; i < FLEX_WIRE_SLOTS; ++i) {
        FlexWireSlot *slot = &current.slots[i];
#ifdef AMPERO_FLEX_NAM
        if (nam_slots[i]) {
#ifdef AMPERO_AUDIO_PROFILE
            audio_profile_stage = AUDIO_STAGE_NAM;
            const uint32_t nam_start = DWT->CYCCNT;
            audio_trip_mark(nam_start, FLEX_TIME_NAM);
#endif
            nam_a2_device_stereo(nam_slots[i], samples, count / 2u);
#ifdef AMPERO_AUDIO_PROFILE
            audio_profile_stage = parent_stage;
            const uint32_t nam_end = DWT->CYCCNT;
            audio_trip_mark(nam_end, FLEX_TIME_OTHER);
            if (audio_profile.enabled) {
                audio_profile_max(&audio_profile.max_nam_cycles, nam_end - nam_start);
                audio_profile_count(&audio_profile.nam_blocks);
            }
#endif
            continue;
        }
#endif
        if (cabinets[i]) {
            /* Match the stock cabinet's mono routing; stock output isolation
               is not applied because a flexible chain can have several CABs. */
            for (unsigned n = 0; n < count / 2u; ++n)
                samples[2u * n] = samples[2u * n + 1u];
            CabinetIRProcess(cabinets[i], samples, count, slot->knobs, slot->on);
            continue;
        }
        if (!process[i])
            continue;
        /* The two fixed stock NR models use the dry signal as a sidechain. */
        if (input && slot->category == ALG_NR && slot->model < STOCK_NR_SIDECHAIN_MODELS && slot->on)
            for (unsigned n = 0; n < count / 2u; ++n)
                samples[2u * n + 1u] = input[n];
#if defined(AMPERO_AUDIO_PROFILE) && defined(AMPERO_CHLORINE_PREVIEW)
        const unsigned denoise = slot->category == 6 && slot->model == 43;
        if (denoise) {
            audio_profile_stage = AUDIO_STAGE_DENOISE;
            AUDIO_TRIP_MARK(FLEX_TIME_DEN);
        }
#endif
        process[i](samples, count, slot->knobs, &bypass[i], &slot->on,
                   &_param.tap_tempo, extension[i]);
#if defined(AMPERO_AUDIO_PROFILE) && defined(AMPERO_CHLORINE_PREVIEW)
        if (denoise) {
            AUDIO_TRIP_MARK(FLEX_TIME_OTHER);
            audio_profile_stage = parent_stage;
        }
#endif
        if (profiles[i]) {
#ifdef AMPERO_AUDIO_PROFILE
            audio_profile_stage = AUDIO_STAGE_CAPTURE;
#endif
            int captured;
#if defined(AMPERO_AUDIO_PROFILE) && defined(AMPERO_CHLORINE_PREVIEW)
            if (denoise && audio_learn_capture_slot==i+1) {
                const uint32_t before=DWT->CYCCNT;
                captured=NrProfileCapture(i,profile_kinds[i],profiles[i]);
                audio_learn_capture_cycles=DWT->CYCCNT-before;
                audio_learn_capture_seen=1;
            } else
#endif
                captured=NrProfileCapture(i,profile_kinds[i],profiles[i]);
            if (captured) {
                unsigned k=FlexLearnKnob(slot->category,slot->model);
                if(k<FLEX_WIRE_KNOBS && slot->knobs[k]) learn_status |= 1u<<i;
#ifdef AMPERO_AUDIO_PROFILE
                if (slot->category == 6 && slot->model == 43)
                    audio_learn_done(i);
#endif
            }
#ifdef AMPERO_AUDIO_PROFILE
            audio_profile_stage = parent_stage;
#endif
        }
    }
    return 1;
}

/* Only stock NR models use the pre-chain left channel as their dry sidechain.
 * Keep its copy and stack frame away from normal Free Chain processing. */
static __attribute__((noinline)) int process_with_dry_nr(float *samples, uint16_t count)
{
    float dry[AUDIO_HALF_FRAME_LEN];
    for (unsigned i=0;i<count/2u;++i) dry[i] = samples[2u*i];
    return process_chain(samples,count,dry);
}

#ifdef FLEX_DENOISE_WORKER
extern volatile int audio_ready_flag;
#ifndef AMPERO_DEN_BG_GUARD
#define AMPERO_DEN_BG_GUARD 50000u
#endif
#ifndef AMPERO_DEN_BG_STEP_BUDGET
#define AMPERO_DEN_BG_STEP_BUDGET 18000u
#endif
enum { NR_WORKER_MAX_CALLS=16, NR_WORKER_TRIAL_LIMIT=4090 };
void flex_dsp_learn_worker(uint32_t codec_cycle, uint32_t period_cycles)
{
    if(!denoise_worker_want || !active || !period_cycles)
        return;
    /* Expiry housekeeping is O(number of active Learns), never waits for
     * headroom, and does not publish a profile or change the audio guard. */
    for(unsigned slots=denoise_worker_want;slots;slots&=slots-1u) {
        const unsigned i=__builtin_ctz(slots);
        if(++denoise_worker_age[i]>=NR_WORKER_TRIAL_LIMIT || _param.audio_process_time==1500) {
            profiles[i](NULL,NR_DEN_BG_CANCEL);
            denoise_worker_want&=~(1u<<i);
            /* ACK resets the UI knob to zero. About's Stop/Trip and lack of
             * Done distinguish a retry from successful on-flash completion. */
            if(current.slots[i].knobs[FlexLearnKnob(6,43)]) learn_status|=1u<<i;
#ifdef AMPERO_AUDIO_PROFILE
            audio_learn_stop_slot(i);
#endif
        }
    }
    uint16_t waiting=0;
    for(unsigned n=0;n<NR_WORKER_MAX_CALLS;++n) {
        const uint32_t ago=DWT->CYCCNT-codec_cycle;
        if(ago>=period_cycles || audio_ready_flag)
            return;
        const unsigned ready=denoise_worker_want & ~waiting;
        if(!ready)return;
        unsigned i=__builtin_ctz(ready);
        if(ready & (UINT16_MAX<<denoise_worker_cursor))
            i=__builtin_ctz(ready & (UINT16_MAX<<denoise_worker_cursor));
        denoise_worker_cursor=(uint8_t)((i+1u)%FLEX_WIRE_SLOTS);
        const unsigned guard = (denoise_worker_relearn&(1u<<i))?32000u:AMPERO_DEN_BG_GUARD;
        if(period_cycles-ago < guard+AMPERO_DEN_BG_STEP_BUDGET) {
            waiting|=1u<<i;
            continue;
        }
        if(audio_ready_flag)return;
        const unsigned result=profiles[i](NULL,NR_DEN_BG_STEP);
        if(result==NR_DEN_BG_WAIT) waiting |= 1u<<i;
        else if(result==NR_DEN_BG_FINISHED) denoise_worker_want &= ~(1u<<i);
    }
}
#endif

int flex_dsp_process(float *samples, uint16_t count)
{
    if (!active) return 0;
    if (count != AUDIO_FRAME_LEN) return 1;
    for (unsigned i=0;i<FLEX_WIRE_SLOTS;++i) {
        const FlexWireSlot *slot = &current.slots[i];
        if (slot->category==ALG_NR && slot->model<STOCK_NR_SIDECHAIN_MODELS && slot->on)
            return process_with_dry_nr(samples,count);
    }
    return process_chain(samples,count,NULL);
}
