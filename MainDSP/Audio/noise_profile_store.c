#include "noise_profile_store.h"
#include "FlashSpaceConfig.h"
#include <stddef.h>
#include <float.h>
#include <string.h>

/* DSP-local NOR. Reserve only the end of its unused user-bank partition;
 * this does not touch MCU presets/NAM/IR or DSP app/IR/global/boot areas. */
enum { SECTOR = 4096, PAGE = 256, COPIES = 2, KINDS = 2, CELLS = KINDS*NR_PROFILE_SLOTS };
#define END (FLASH_USER_BANK_DATA_START_ADDER+FLASH_RSER_BANK_DATA_SIZE)
#define BASE (END-CELLS*COPIES*SECTOR)
#define MAGIC UINT32_C(0x3152504e) /* NPR1, 44.1 kHz schema v1 */
_Static_assert(BASE>=FLASH_USER_BANK_DATA_START_ADDER && BASE%SECTOR==0 &&
               END<=FLASH_GLOAB_DATA_START_ADDER && END<=8u*1024u*1024u,
               "noise profile flash extent");
typedef struct { uint32_t magic, key, generation, crc; float data[NR_PROFILE_WORDS]; } Record;
_Static_assert(sizeof(Record)<SECTOR,"record exceeds sector");

extern uint8_t NrFlashRead(uint32_t, uint32_t, uint8_t *);
extern uint8_t EraseSectorRT(uint32_t);
extern uint8_t NrFlashProgramPage(uint32_t, const uint32_t *);

enum { CLEAN, DIRTY, WRITING, FAILED };
/* One buffer per cell plus the existing capture scratch, with no extra
 * profile allocation. A validated capture exchanges indices, not payloads.
 * A zero token means the geometry's original buffer, even if flash init
 * failed and NrProfileBoot() was not called. A nonzero token is row+1. */
typedef struct { uint8_t row, present, state; } Cell;
_Static_assert(CELLS+1 <= UINT8_MAX,"profile buffer token");
static Cell cells[CELLS] __attribute__((section(".nam_bulk_bss")));
static float profile_buffers[CELLS+1][NR_PROFILE_WORDS] __attribute__((section(".nam_bulk_bss")));
static union { Record r; uint32_t words[SECTOR/4]; } scratch __attribute__((section(".nam_bulk_bss")));
static uint8_t spare_row;
static unsigned next;

static inline unsigned row(unsigned token,unsigned initial)
{
    return token ? token-1u : initial;
}

static unsigned index_for(unsigned slot, unsigned kind)
{
    return (kind-1u)*NR_PROFILE_SLOTS+slot;
}
/* Keep flash-only code compact; the capture/restore paths below retain
 * the tuned DSP optimization level and never invoke these routines. */
#if defined(__GNUC__) && !defined(__clang__) && defined(__ARM_ARCH_7EM__)
#pragma GCC push_options
#pragma GCC optimize ("Os")
#endif
static unsigned kind_for(unsigned index) { return index/NR_PROFILE_SLOTS+1u; }
static uint32_t address(unsigned index, unsigned copy)
{
    return BASE + (index*COPIES+copy)*SECTOR;
}
static uint32_t crc(const Record *r, unsigned size)
{
    const uint8_t *bytes=(const void *)r;
    uint32_t c=UINT32_MAX;
    for (unsigned i=0;i<offsetof(Record,data)+size;++i) {
        if (i>=offsetof(Record,crc) && i<offsetof(Record,data)) continue;
        c^=bytes[i];
        for(unsigned j=0;j<8;++j) c=(c>>1)^((0u-(c&1u))&UINT32_C(0xedb88320));
    }
    return ~c;
}
static int blank(unsigned first, unsigned last)
{
    for(unsigned i=first/4;i<last/4;++i)
        if(scratch.words[i]!=UINT32_MAX) return 0;
    return 1;
}
static int scan(unsigned index, unsigned *safe, uint32_t *generation)
{
    int latest=-1;
    unsigned kind=kind_for(index), bytes=NrProfileWords(kind)*sizeof(float);
    *safe=0;
    for(unsigned copy=0;copy<COPIES;++copy) {
        if(NrFlashRead(address(index,copy),SECTOR,(uint8_t *)scratch.words)) return -2;
        const Record *r=&scratch.r;
        unsigned end=(offsetof(Record,data)+bytes+PAGE-1)/PAGE*PAGE;
        if(!blank(end,SECTOR)) continue;
        if(r->magic!=MAGIC || r->key!=index) {
            if(blank(0,end)) *safe|=1u<<copy;
            continue;
        }
        *safe|=1u<<copy;
        if(r->crc==crc(r,bytes) && NrProfileValid(kind,r->data) &&
           (latest<0 || r->generation==*generation+1u)) {
            latest=(int)copy;
            *generation=r->generation;
        }
    }
    return latest;
}

void NrProfileBoot(void)
{
    memset(cells,0,sizeof cells);
    spare_row=0;
    next=0;
    for(unsigned index=0;index<CELLS;++index) {
        unsigned safe;
        uint32_t gen;
        int copy=scan(index,&safe,&gen);
        if(copy<0 || NrFlashRead(address(index,(unsigned)copy),sizeof(Record),(uint8_t *)scratch.words))
            continue;
        Cell *c=&cells[index];
        unsigned kind=kind_for(index), size=NrProfileWords(kind)*sizeof(float);
        memcpy(profile_buffers[index],scratch.r.data,size);
        c->present=1;
    }
}
static int save(unsigned index, const float *profile)
{
    unsigned safe;
    uint32_t gen;
    int prev=scan(index,&safe,&gen);
    if(prev==-2) return 0;
    unsigned copy=prev>=0 ? (unsigned)prev^1u : (safe&1u ? 0u : 1u);
    if(!(safe&(1u<<copy))) return 0;
    unsigned size=NrProfileWords(kind_for(index))*sizeof(float);
    uint32_t a=address(index,copy);
    /* Blank destinations do not need an erase. A recognized occupied
       destination can be reclaimed without touching the active peer. */
    if(NrFlashRead(a,SECTOR,(uint8_t *)scratch.words)) return 0;
    int erased=blank(0,SECTOR);
    if(!erased && EraseSectorRT(a)) return 0;
    memset(scratch.words,255,SECTOR);
    scratch.r.magic=MAGIC;
    scratch.r.key=index;
    scratch.r.generation=prev<0?0u:gen+1u;
    memcpy(scratch.r.data,profile,size);
    scratch.r.crc=crc(&scratch.r,size);
    /* Program the ownership header first. A later interrupted page fails
       CRC while the previously verified peer remains untouched. */
    for(unsigned i=0;i<offsetof(Record,data)+size;i+=PAGE)
        if(NrFlashProgramPage(a+i,scratch.words+i/4)) return 0;
    return scan(index,&safe,&gen)==(int)copy;
}

#if defined(__GNUC__) && !defined(__clang__) && defined(__ARM_ARCH_7EM__)
#pragma GCC pop_options
#endif

void NrProfileRestore(unsigned slot,unsigned kind,NrProfileHook hook)
{
    if(slot>=NR_PROFILE_SLOTS || !NrProfileWords(kind) || !hook) return;
    const unsigned index=index_for(slot,kind);
    const Cell *c=&cells[index];
    if(c->present) hook(profile_buffers[row(c->row,index)],1);
}
/* Ranges in Denoise capture have only finite positive values. Binary32
 * unsigned encoding preserves their order and excludes all invalid bit
 * patterns. Use memcpy for alias safety; keep validation on other targets
 * and for other profile kinds exactly as before. */
#if defined(__ARM_ARCH_7EM__) && FLT_RADIX == 2 && FLT_MANT_DIG == 24 && FLT_MAX_EXP == 128 && \
    defined(__SIZEOF_FLOAT__) && __SIZEOF_FLOAT__ == 4 && defined(__GNUC__)
static inline unsigned within(const float *v, uint32_t lo, uint32_t hi)
{
    uint32_t word;
    __builtin_memcpy(&word,v,sizeof word);
    return word-lo<=hi-lo;
}
#endif
static inline int capture_valid(unsigned kind,const float *profile)
{
#if defined(__ARM_ARCH_7EM__) && FLT_RADIX == 2 && FLT_MANT_DIG == 24 && FLT_MAX_EXP == 128 && \
    defined(__SIZEOF_FLOAT__) && __SIZEOF_FLOAT__ == 4 && defined(__GNUC__)
    if (kind==NR_PROFILE_DENOISE) {
        for (unsigned i=0;i<NR_DENOISE_BINS;++i)
            if (!within(profile+i,0x24e69595u,0x4e6e6b28u)) return 0;
        for (unsigned i=NR_DENOISE_BINS;i<NR_PROFILE_WORDS;++i)
            if (!within(profile+i,0x3f000000u,0x3fc00000u)) return 0;
        return 1;
    }
#endif
    return NrProfileValid(kind,profile);
}
int NrProfileCapture(unsigned slot,unsigned kind,NrProfileHook hook)
{
    if(slot>=NR_PROFILE_SLOTS || !NrProfileWords(kind) || !hook) return 0;
    const unsigned index=index_for(slot,kind);
    Cell *c=&cells[index];
    /* Single audio producer (PendSV), foreground consumer. WRITING pins this
     * row across preemptions during flash service. The spare never aliases
     * any pinned or current row. A rejected record can't displace old data. */
    if(__atomic_load_n(&c->state,__ATOMIC_ACQUIRE)==WRITING) return 0;
    const unsigned fresh=row(spare_row,CELLS);
    float *profile=profile_buffers[fresh];
    if(!hook(profile,0)) return 0;
    if(capture_valid(kind,profile)) {
        spare_row=(uint8_t)(row(c->row,index)+1u);
        c->row=(uint8_t)(fresh+1u);
        c->present=1;
        __atomic_store_n(&c->state,DIRTY,__ATOMIC_RELEASE);
    }
    return 1; /* Learn completed; the UI reset is independent of flash I/O. */
}
/* Keep flash-only code compact; the capture/restore paths below retain
 * the tuned DSP optimization level and never invoke these routines. */
#if defined(__GNUC__) && !defined(__clang__) && defined(__ARM_ARCH_7EM__)
#pragma GCC push_options
#pragma GCC optimize ("Os")
#endif
void NrProfileService(void)
{
    for(unsigned n=0;n<CELLS;++n) {
        unsigned i=(next+n)%CELLS;
        Cell *c=&cells[i];
        uint8_t expected=DIRTY;
        if(!__atomic_compare_exchange_n(&c->state,&expected,WRITING,0,
                                        __ATOMIC_ACQ_REL,__ATOMIC_RELAXED)) continue;
        next=(i+1)%CELLS;
        /* The acquire/pin above observes audio's row and all 531 values.
         * Audio can still restore this row read-only while it is pinned. */
        int ok=save(i,profile_buffers[row(c->row,i)]);
        __atomic_store_n(&c->state,ok?CLEAN:FAILED,__ATOMIC_RELEASE);
        return;
    }
}

#if defined(__GNUC__) && !defined(__clang__) && defined(__ARM_ARCH_7EM__)
#pragma GCC pop_options
#endif

