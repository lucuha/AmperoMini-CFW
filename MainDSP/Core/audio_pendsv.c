/*
 * 配置并触发 PendSV 中断，在其中执行 DSP 音频处理。
 * Configures and triggers the PendSV interrupt that runs DSP audio processing.
 */

#include "app.h"
#include "audio_pendsv.h"
#include "audio_profile.h"

#define  NVIC_INT_CTRL      0xE000ED04
#define  NVIC_PENDSV_SET    0x10000000
#define  NVIC_SYSPRI2       0xE000ED20
#define  NVIC_PENDSV_PRI    0x000000FF
#define  MEM32(addr)        *(volatile unsigned long *)(addr)
#define  MEM8(addr)         *(volatile unsigned char *)(addr)

#ifdef AMPERO_AUDIO_PROFILE
volatile AudioProfileSnapshot audio_profile;
volatile uint32_t audio_profile_ready_cycle;
volatile uint32_t audio_profile_overlapping_irqs;
volatile uint32_t audio_profile_stage, audio_profile_load_overlaps, audio_profile_nam_overlaps;
volatile uint32_t audio_profile_trip;

#ifdef AMPERO_FLEX_CHAIN
volatile AudioTripPoint audio_trip_trace[AUDIO_TRIP_TRACE_CAP];
volatile uint32_t audio_trip_count;
volatile FlexTripTiming audio_trip_timing;
volatile uint32_t audio_trip_generation;

/* Called once by the codec callback, before publishing the legacy Trip byte.
 * CYCCNT unsigned deltas are valid across wrap for intervals < 2^32 cycles.
 * Trip is published after the timing. A foreground SPI read rechecks the
 * generation and stage at the end in case PendSV cleared/replaced a latch. */
void audio_trip_capture(uint32_t irq_cycle)
{
    const uint32_t ready = audio_profile_ready_cycle;
    const uint32_t elapsed = irq_cycle - ready;
    unsigned category = FLEX_TIME_WAIT;
    uint32_t previous = 0;
    uint32_t cycles[FLEX_TIME_COUNT] = {0};
    const unsigned count = audio_trip_count;
    for (unsigned n = 0; n < count; ++n) {
        const uint32_t checkpoint = audio_trip_trace[n].cycle - ready;
        if (checkpoint > elapsed || checkpoint < previous)
            break;
        cycles[category] += checkpoint - previous;
        category = audio_trip_trace[n].phase;
        previous = checkpoint;
    }
    cycles[category] += elapsed - previous;
    cycles[FLEX_TIME_TOTAL] = elapsed;
    for (unsigned i = 0; i < FLEX_TIME_COUNT; ++i)
        audio_trip_timing.cycles[i] = cycles[i];
    audio_trip_timing.period = audio_profile.period_cycles;
    ++audio_trip_generation;
}

void audio_trip_write_word(volatile uint8_t *data, uint32_t value)
{
    for (unsigned n = 0; n < 8; ++n)
        data[n] = (value >> (n * 4u)) & 15u;
}

void audio_trip_reply(volatile uint8_t *data)
{
    const uint32_t generation = audio_trip_generation;
    const uint32_t stage = audio_profile_trip;
    if (!audio_profile.enabled || !stage)
        return;
    data[1] = (uint8_t)stage;
    for (unsigned i = 0; i < FLEX_TIME_COUNT; ++i)
        audio_trip_write_word(data + 2 + 8 * i, audio_trip_timing.cycles[i]);
    audio_trip_write_word(data + 2 + 8 * FLEX_TIME_COUNT, audio_trip_timing.period);
    audio_trip_write_word(data + 2 + 8 * (FLEX_TIME_COUNT + 1), generation);
    if (audio_profile_trip == stage && audio_trip_generation == generation)
        data[0] = FLEX_TRIP_TIMING_VERSION;
}
/* PendSV is the sole state writer. The codec IRQ only increments Busy and
 * notes where the already-existing guard tripped. Foreground reads a
 * versioned copy and retries if audio preempted it, without masking IRQs. */
enum { LEARN_TAIL_BLOCKS = 200, LEARN_LIMIT_BLOCKS = 4096 };
volatile uint32_t audio_learn_active;
volatile uint32_t audio_learn_busy;
volatile uint32_t audio_learn_trip_at_irq;
static volatile uint32_t audio_learn_revision;
static volatile FlexLearnWindow audio_learn;

void audio_learn_begin(unsigned slot)
{
    if (!audio_profile.enabled || audio_profile_trip)
        return;
    audio_learn_active = 0;
    audio_learn_busy = 0;
    audio_learn_trip_at_irq = 0;
    audio_learn = (FlexLearnWindow){.period=audio_profile.period_cycles,
                                  .state=FLEX_LEARN_RUNNING, .slot=slot};
    ++audio_learn_revision;
    audio_learn_active = 1;
}

void audio_learn_done(unsigned slot)
{
    if (audio_learn_active && audio_learn.slot == slot &&
        audio_learn.state == FLEX_LEARN_RUNNING) {
        /* An IRQ may trip before or after profile completion on this block.
         * Retain a completed flag only if the IRQ has not occurred yet. */
        if (!audio_learn_trip_at_irq) {
            audio_learn.learned_at = audio_learn.blocks + 1u;
            audio_learn.state = FLEX_LEARN_TAIL;
            ++audio_learn_revision;
        }
    }
}

void audio_learn_stop(void)
{
    if (audio_learn_active) {
        audio_learn_active = 0;
        audio_learn.busy = audio_learn_busy;
        if (audio_learn_trip_at_irq) {
            audio_learn.trip_at = audio_learn.blocks + 1u;
            audio_learn.state = FLEX_LEARN_TRIPPED;
        } else {
            audio_learn.state = FLEX_LEARN_STOPPED;
        }
        ++audio_learn_revision;
    }
}

#ifdef AMPERO_NR_BACKGROUND
void audio_learn_stop_slot(unsigned slot)
{
    if(audio_learn_active && audio_learn.slot==slot)
        audio_learn_stop();
}
#endif
void audio_learn_update(uint32_t response)
{
    if (!audio_learn_active)
        return;
    const uint32_t blocks = ++audio_learn.blocks;
    const uint32_t state = audio_learn.state;
    if (response > audio_learn.peak)
        audio_learn.peak = response;
    if (audio_learn_trip_at_irq) {
        audio_learn_active = 0;
        audio_learn.trip_at = blocks;
        audio_learn.state = FLEX_LEARN_TRIPPED;
    } else if (state == FLEX_LEARN_TAIL &&
               blocks - audio_learn.learned_at >= LEARN_TAIL_BLOCKS) {
        audio_learn_active = 0;
        audio_learn.state = FLEX_LEARN_FINISHED;
    } else if (blocks >= LEARN_LIMIT_BLOCKS) {
        audio_learn_active = 0;
        audio_learn.state = FLEX_LEARN_STOPPED;
    }
    audio_learn.busy = audio_learn_busy;
    ++audio_learn_revision;
}

void audio_learn_reply(volatile uint8_t *data)
{
    FlexLearnWindow snapshot;
    uint32_t start;
    do {
        start = audio_learn_revision;
        snapshot = audio_learn;
    } while (start != audio_learn_revision);
    if (!audio_profile.enabled)
        return;
    data[0] = FLEX_LEARN_WINDOW_VERSION;
    data[1] = snapshot.state;
    data[2] = snapshot.slot;
    data[3] = 0; /* reserved */
    const uint32_t fields[] = {snapshot.peak, snapshot.period, snapshot.blocks,
                               snapshot.busy, snapshot.trip_at, snapshot.learned_at};
    for (unsigned i = 0; i < sizeof fields / sizeof *fields; ++i)
        audio_trip_write_word(data + 4 + 8 * i, fields[i]);
}
#endif
#endif

void Init_PendSV(void)
{
#if defined(AMPERO_FLEX_CHAIN) || defined(AMPERO_AUDIO_PROFILE)
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    if (!(DWT->CTRL & DWT_CTRL_NOCYCCNT_Msk))
        DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
#endif
#ifdef AMPERO_AUDIO_PROFILE
    audio_profile.version = 1;
    audio_profile.core_hz = SystemCoreClock;
    audio_profile.period_cycles = (uint32_t)((uint64_t)SystemCoreClock * AUDIO_HALF_FRAME_LEN / 44100u);
    audio_profile.enabled = (DWT->CTRL & DWT_CTRL_CYCCNTENA_Msk) != 0;
#endif
	NVIC_SetPriority(PendSV_IRQn, 5);
}

void trigger_PendSV(void)
{
    SCB->ICSR = SCB_ICSR_PENDSVSET_Msk;
}

void PendSV_Handler(void)
{
    Processmain();
}
