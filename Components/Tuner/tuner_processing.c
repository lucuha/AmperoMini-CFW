/* Single-note tuner from the board's comparator edges. */
#include "tuner_processing.h"
#include "tuner_estimator.h"
#include <math.h>

/* Single producer in the GPIO ISR. Publish the sequence only after
 * the slot and time have been written. The reader runs on this same
 * core and retries if an interrupt changed the snapshot. */
static volatile uint32_t edge_periods[TUNER_EDGE_HISTORY];
static volatile uint32_t edge_count, last_edge;
enum { EDGE_TIMEOUT_MS=130, DISPLAY_HOLD_MS=480, UPDATE_MS=12 };
static uint32_t used_count, first_edge, updated_at, last_valid_at;
static int shown_cents;
static uint16_t last_reference;
static int last_midi=-1;
static float smoothed;

void TunerCaptureEdge(uint32_t ticks,uint32_t now)
{
    uint32_t index=edge_count;
    edge_periods[index%TUNER_EDGE_HISTORY]=ticks;
    last_edge=now;
    edge_count=index+1;
}

static void clear_reading(void)
{
    HardwareParamter.Tuner.Flag=0;
    HardwareParamter.Tuner.PitchName=255;
    HardwareParamter.Tuner.Sharp=0;
    HardwareParamter.Tuner.OffsetTarget=0;
    shown_cents=0;
    last_midi=-1;
}

void TunerReset(void)
{
    first_edge=used_count=edge_count;
    last_reference=0;
    clear_reading();
}

static void hold_or_clear(uint32_t now)
{
    if(last_midi>=0 && (uint32_t)(now-last_valid_at)>=DISPLAY_HOLD_MS)
        clear_reading();
}

/* Hold briefly on the last valid note, but never put stale or rejected
 * edges into a new estimate after a full capture gap. */
void TunerUpdate(uint32_t now)
{
    uint32_t count=edge_count;
    if ((uint32_t)(now-last_edge)>EDGE_TIMEOUT_MS) {
        first_edge=used_count=count;
        hold_or_clear(now);
        return;
    }
    uint16_t reference=HardwareParamter.GlobalPara.TunerPitchVal;
    if(reference<432 || reference>447) {clear_reading();return;}
    if(last_midi>=0 && reference!=last_reference) clear_reading();
    if(count==used_count && reference==last_reference) {hold_or_clear(now);return;}
    uint32_t elapsed=now-updated_at;
    if(elapsed<UPDATE_MS) return;
    uint32_t n=count-first_edge;
    if(n>TUNER_EDGE_HISTORY) n=TUNER_EDGE_HISTORY;
    uint32_t edges[TUNER_EDGE_HISTORY];
    for(unsigned i=0;i<n;++i) edges[i]=edge_periods[(count-1-i)%TUNER_EDGE_HISTORY];
    if(count!=edge_count) return;
    used_count=count;
    updated_at=now;

    uint32_t clock=HardwareParamter.Tuner.CunFreq;
    float period=tuner_period(edges,n,clock);
    if(!(period>0)) {hold_or_clear(now);return;}
    float pitch=69.f+12.f*log2f((float)clock/(period*(float)reference));
    int midi=(int)(pitch+0.5f);
    if(midi<20 || midi>103) {hold_or_clear(now);return;}
    float target=(pitch-midi)*200.f; /* existing meter uses half-cent units */
    if(midi!=last_midi || reference!=last_reference ||
       (uint32_t)(now-last_valid_at)>EDGE_TIMEOUT_MS) {
        smoothed=target;
        shown_cents=(int)(target*0.5f+(target<0?-0.5f:0.5f));
    } else {
        /* Time-based filtering: fast for meaningful tuning changes and
         * slower for the small flutter of a sustained string. */
        if(elapsed>EDGE_TIMEOUT_MS) elapsed=EDGE_TIMEOUT_MS;
        float error=target-smoothed;
        float tau=fabsf(error)>=12.f?48.f:115.f;
        smoothed+=error*((float)elapsed/((float)elapsed+tau));
        float cents=smoothed*0.5f;
        if(fabsf(cents-(float)shown_cents)>=0.8f)
            shown_cents=(int)(cents+(cents<0?-0.5f:0.5f));
    }
    static const char notes[]="CCDDEFFGGAAB";
    static const unsigned sharps=(1u<<1)|(1u<<3)|(1u<<6)|(1u<<8)|(1u<<10);
    unsigned pc=(unsigned)midi%12;
    HardwareParamter.Tuner.OffsetTarget=smoothed;
    HardwareParamter.Tuner.PitchName=notes[pc];
    HardwareParamter.Tuner.Sharp=(sharps>>pc)&1u;
    HardwareParamter.Tuner.pitch=(uint8_t)midi;
    HardwareParamter.Tuner.Flag=1;
    last_valid_at=now;
    last_midi=midi;
    last_reference=reference;
}

int TunerDisplayCents(void)
{
    return shown_cents;
}
