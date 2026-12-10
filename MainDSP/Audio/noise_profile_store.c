#include "noise_profile_store.h"
#include "FlashSpaceConfig.h"
#include <stddef.h>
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
typedef struct { float data[NR_PROFILE_WORDS]; uint8_t present, state; } Cell;
static Cell cells[CELLS] __attribute__((section(".nam_bulk_bss")));
static union { Record r; uint32_t words[SECTOR/4]; } scratch __attribute__((section(".nam_bulk_bss")));
static float profile_capture[NR_PROFILE_WORDS] __attribute__((section(".nam_bulk_bss")));
static unsigned next;

static unsigned index_for(unsigned slot, unsigned kind)
{
    return (kind-1u)*NR_PROFILE_SLOTS+slot;
}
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
    next=0;
    for(unsigned index=0;index<CELLS;++index) {
        unsigned safe;
        uint32_t gen;
        int copy=scan(index,&safe,&gen);
        if(copy<0 || NrFlashRead(address(index,(unsigned)copy),sizeof(Record),(uint8_t *)scratch.words))
            continue;
        Cell *c=&cells[index];
        unsigned kind=kind_for(index), size=NrProfileWords(kind)*sizeof(float);
        memcpy(c->data,scratch.r.data,size);
        c->present=1;
    }
}
static int save(unsigned index, const Cell *cell)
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
    memcpy(scratch.r.data,cell->data,size);
    scratch.r.crc=crc(&scratch.r,size);
    /* Program the ownership header first. A later interrupted page fails
       CRC while the previously verified peer remains untouched. */
    for(unsigned i=0;i<offsetof(Record,data)+size;i+=PAGE)
        if(NrFlashProgramPage(a+i,scratch.words+i/4)) return 0;
    return scan(index,&safe,&gen)==(int)copy;
}

void NrProfileRestore(unsigned slot,unsigned kind,NrProfileHook hook)
{
    if(slot>=NR_PROFILE_SLOTS || !NrProfileWords(kind) || !hook) return;
    Cell *c=&cells[index_for(slot,kind)];
    if(c->present) hook(c->data,1);
}
int NrProfileCapture(unsigned slot,unsigned kind,NrProfileHook hook)
{
    if(slot>=NR_PROFILE_SLOTS || !NrProfileWords(kind) || !hook) return 0;
    Cell *c=&cells[index_for(slot,kind)];
    /* Single audio producer, single foreground consumer. Audio cannot be
       preempted by the foreground; WRITING pins the payload for the consumer. */
    if(__atomic_load_n(&c->state,__ATOMIC_ACQUIRE)==WRITING) return 0;
    if(!hook(profile_capture,0)) return 0;
    if(NrProfileValid(kind,profile_capture)) {
        memcpy(c->data,profile_capture,NrProfileWords(kind)*sizeof(float));
        c->present=1;
        __atomic_store_n(&c->state,DIRTY,__ATOMIC_RELEASE);
    }
    return 1; /* Learn completed; the UI reset is independent of flash I/O. */
}
void NrProfileService(void)
{
    for(unsigned n=0;n<CELLS;++n) {
        unsigned i=(next+n)%CELLS;
        Cell *c=&cells[i];
        uint8_t expected=DIRTY;
        if(!__atomic_compare_exchange_n(&c->state,&expected,WRITING,0,
                                        __ATOMIC_ACQ_REL,__ATOMIC_RELAXED)) continue;
        next=(i+1)%CELLS;
        int ok=save(i,c);
        __atomic_store_n(&c->state,ok?CLEAN:FAILED,__ATOMIC_RELEASE);
        return;
    }
}
