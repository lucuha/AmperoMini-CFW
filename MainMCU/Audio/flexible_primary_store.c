#include "flexible_primary_store.h"
#include "flexible_controls.h"
#include "FlashSpaceConfig.h"
#include "w25q64_flexspi.h"
#include "config.h"
#include <stddef.h>
#include <string.h>

/* Ten dual-sector journals, each containing up to ten whole presets.
 * Keep fixed reservations for legacy, AFX1, ten NAMs and prospective AFX2. */
enum { SECTOR=4096, GROUP_SIZE=10, GROUPS=(USER_BANK_NUM_MAX+1+GROUP_SIZE-1)/GROUP_SIZE,
       OLD_CHAIN_BYTES=FLEX_WIRE_SLOTS*(3+2*FLEX_WIRE_BASE_KNOBS),
       CHAIN_BYTES=FLEX_WIRE_SLOTS*(3+2*FLEX_WIRE_KNOBS), QUICK_CHAIN_BYTES=CHAIN_BYTES+FLEX_QUICK_BYTES, ASSIGN_CHAIN_BYTES=QUICK_CHAIN_BYTES+sizeof(FlexAssignments) };
#define BANK_END (FLASH_RSER_BANK_DATA_SIZE-2u*FLEX_LEGACY_MEMORY_COUNT*SECTOR-40u*SECTOR-2u*FLEX_LEGACY_MEMORY_COUNT*SECTOR)
#define BASE (FLASH_RSER_BANK_DATA_START_ADDER+BANK_END-2u*GROUPS*SECTOR)
#define MAGIC UINT32_C(0x31504246)
#define LIB_MAGIC UINT32_C(0x314c4346)
enum { LIB_GROUPS=(FLEX_PRESET_COUNT-FLEX_LEGACY_MEMORY_COUNT+GROUP_SIZE-1)/GROUP_SIZE };
#define LIB_BASE (BASE-2u*LIB_GROUPS*SECTOR)
typedef struct {
    uint32_t magic, group, generation, present;
    uint8_t data[GROUP_SIZE*ASSIGN_CHAIN_BYTES];
    uint32_t crc;
} Journal;
_Static_assert(USER_BANK_NUM_MIN==0 && USER_BANK_NUM_MAX<100,"patch index layout");
_Static_assert(BANK_END-2u*GROUPS*SECTOR >= (USER_BANK_NUM_MAX+1u)*sizeof(PresetPara_t),
               "Free primary storage overlaps stock");
_Static_assert(BANK_END-2u*(GROUPS+LIB_GROUPS)*SECTOR >= (USER_BANK_NUM_MAX+1u)*sizeof(PresetPara_t),
               "Free library overlaps stock");
_Static_assert(BASE%SECTOR==0 && sizeof(Journal) < SECTOR,"bad journal layout");
static Journal records[2] __attribute__((section(".nam_bulk_bss")));

static uint32_t address(uint32_t base,unsigned g,unsigned c){return base+(2*g+c)*SECTOR;}
static unsigned payload_bytes(unsigned stride){return offsetof(Journal,data)+GROUP_SIZE*stride;}
static unsigned crc_offset(unsigned stride){return (payload_bytes(stride)+3u)&~3u;}
static unsigned record_bytes(unsigned stride){return crc_offset(stride)+4u;}
static uint32_t crc(const Journal *p,unsigned stride){return flex_asset_crc(p,crc_offset(stride));}
static uint32_t magic_v2(uint32_t v){return (v&~UINT32_C(0xff000000))|UINT32_C(0x32000000);}
static uint32_t magic_v3(uint32_t v){return (v&~UINT32_C(0xff000000))|UINT32_C(0x33000000);}
static uint32_t magic_v4(uint32_t v){return (v&~UINT32_C(0xff000000))|UINT32_C(0x34000000);}
static unsigned wire_stride(const Journal *p)
{
    return p->magic>>24=='4'?ASSIGN_CHAIN_BYTES:p->magic>>24=='3'?QUICK_CHAIN_BYTES:p->magic>>24=='2'?CHAIN_BYTES:OLD_CHAIN_BYTES;
}

enum { EMPTY, VALID, TORN, FOREIGN };
static unsigned classify(const Journal *p,unsigned g,uint32_t magic)
{
    if((p->magic==magic || p->magic==magic_v2(magic) || p->magic==magic_v3(magic) || p->magic==magic_v4(magic)) && p->group==g) {
        unsigned stride=wire_stride(p);
        uint32_t expected;
        memcpy(&expected,(const uint8_t *)p+crc_offset(stride),4);
        return p->present<(1u<<GROUP_SIZE) && expected==crc(p,stride)?VALID:TORN;
    }
    const uint8_t *bytes=(const uint8_t *)p;
    for(unsigned i=0;i<sizeof *p;i++) if(bytes[i]!=255) return FOREIGN;
    return EMPTY;
}
static int scan(uint32_t base,uint32_t magic,unsigned group,unsigned state[2])
{
    int best=-1;
    for(unsigned c=0;c<2;c++) {
        Journal *p=&records[c];
        if(PageRead(address(base,group,c),sizeof *p,(uint8_t *)p)) return -2;
        state[c]=classify(p,group,magic);
        if(state[c]==VALID && (best<0 || p->generation==records[best].generation+1u)) best=(int)c;
    }
    if(best<0 && (state[0]==FOREIGN || state[1]==FOREIGN)) return -2;
    return best;
}
static void unpack(FlexWireChain *out,const uint8_t *p,unsigned stride)
{
    const unsigned knobs=stride==OLD_CHAIN_BYTES?FLEX_WIRE_BASE_KNOBS:FLEX_WIRE_KNOBS;
    for(unsigned i=0;i<FLEX_WIRE_SLOTS;i++){
        FlexWireSlot *s=&out->slots[i];
        s->category=*p++;s->model=*p++;s->on=*p++;
        memset(s->knobs,0,sizeof s->knobs);
        for(unsigned k=0;k<knobs;k++,p+=2)
            s->knobs[k]=p[0]|(uint16_t)p[1]<<8;
    }
    if(stride>=QUICK_CHAIN_BYTES) memcpy(out->quick,p,sizeof out->quick);
    else memset(out->quick,0,sizeof out->quick);
    memset(&out->assign,0,sizeof out->assign);
    if(stride==ASSIGN_CHAIN_BYTES) memcpy(&out->assign,p+sizeof out->quick,sizeof out->assign);
}
static void pack(uint8_t *p,const FlexWireChain *in,unsigned stride)
{
    const unsigned knobs=stride==OLD_CHAIN_BYTES?FLEX_WIRE_BASE_KNOBS:FLEX_WIRE_KNOBS;
    for(unsigned i=0;i<FLEX_WIRE_SLOTS;i++){
        const FlexWireSlot *s=&in->slots[i];
        *p++=s->category;*p++=s->model;*p++=s->on;
        for(unsigned k=0;k<knobs;k++,p+=2){
            p[0]=(uint8_t)s->knobs[k];p[1]=(uint8_t)(s->knobs[k]>>8);
        }
    }
    if(stride>=QUICK_CHAIN_BYTES) memcpy(p,in->quick,sizeof in->quick);
    if(stride==ASSIGN_CHAIN_BYTES) memcpy(p+sizeof in->quick,&in->assign,sizeof in->assign);
}
static unsigned bank_read(uint32_t base,uint32_t magic,unsigned patch,FlexWireChain *out)
{
    if(!out) return FLEX_PRIMARY_STORAGE_ERROR;
    unsigned group=patch/GROUP_SIZE,i=patch%GROUP_SIZE,state[2];
    int best=scan(base,magic,group,state);
    if(best==-2) return FLEX_PRIMARY_STORAGE_ERROR;
    if(best<0 || !(records[best].present&(1u<<i))) return FLEX_PRIMARY_ABSENT;
    unsigned stride=wire_stride(&records[best]);
    unpack(out,records[best].data+i*stride,stride);
    return FLEX_PRIMARY_FOUND;
}
static uint8_t bank_write(uint32_t base,uint32_t magic,unsigned patch,const FlexWireChain *chain)
{
    if(!chain) return FLEX_WIRE_UNSUPPORTED;
    unsigned group=patch/GROUP_SIZE,i=patch%GROUP_SIZE,state[2];
    int best=scan(base,magic,group,state);
    if(best==-2) return FLEX_WIRE_IO;
    unsigned dest=best>=0?1u-(unsigned)best:state[0]==EMPTY?0u:1u;
    if(state[dest]==FOREIGN) return FLEX_WIRE_IO;
    uint32_t addr=address(base,group,dest), tail[32];
    unsigned old_bytes=state[dest]==EMPTY?0:record_bytes(wire_stride(&records[dest]));
    for(unsigned off=old_bytes;off<SECTOR;){
        unsigned bytes=SECTOR-off;
        if(bytes>sizeof tail) bytes=sizeof tail;
        if(PageRead(addr+off,bytes,(uint8_t *)tail)) return FLEX_WIRE_IO;
        for(unsigned k=0;k<bytes/4;k++) if(tail[k]!=UINT32_MAX) return FLEX_WIRE_IO;
        off+=bytes;
    }
    Journal *p=&records[dest],*other=&records[1-dest];
    unsigned use_v2=best>=0 && wire_stride(other)>=CHAIN_BYTES;
    unsigned use_v3=best>=0 && wire_stride(other)>=QUICK_CHAIN_BYTES;
    const FlexAssignments unset={0};
    unsigned use_v4=(best>=0 && wire_stride(other)==ASSIGN_CHAIN_BYTES) ||
                    memcmp(&chain->assign,&unset,sizeof unset)!=0;
    for(unsigned k=0;k<FLEX_QUICK_COUNT;k++) use_v3 |= chain->quick[k].slot!=0;
    for(unsigned k=0;k<FLEX_WIRE_SLOTS;k++)
        use_v2 |= FlexControlsFind(chain->slots[k].category,chain->slots[k].model)!=NULL;
    unsigned stride=use_v4?ASSIGN_CHAIN_BYTES:use_v3?QUICK_CHAIN_BYTES:use_v2?CHAIN_BYTES:OLD_CHAIN_BYTES;
    memset(p,0,sizeof *p);
    p->magic=use_v4?magic_v4(magic):use_v3?magic_v3(magic):use_v2?magic_v2(magic):magic;
    p->group=group;
    if(best>=0) {
        unsigned prev=wire_stride(other);
        p->generation=other->generation;
        p->present=other->present;
        for(unsigned n=0;n<GROUP_SIZE;n++) if(p->present&(1u<<n)) {
            FlexWireChain prior={0};
            unpack(&prior,other->data+n*prev,prev);
            pack(p->data+n*stride,&prior,stride);
        }
    }
    ++p->generation;
    p->present|=1u<<i;
    pack(p->data+i*stride,chain,stride);
    uint32_t sum=crc(p,stride);
    memcpy((uint8_t *)p+crc_offset(stride),&sum,4);
    unsigned bytes=record_bytes(stride);
    if(FlashAnyWrite((const uint8_t *)p,addr,bytes) ||
       PageRead(addr,bytes,(uint8_t *)other) || memcmp(p,other,bytes)) return FLEX_WIRE_IO;
    return FLEX_WIRE_OK;
}

unsigned FlexPrimaryRead(unsigned patch,FlexWireChain *out)
{
    return patch<=USER_BANK_NUM_MAX?bank_read(BASE,MAGIC,patch,out):FLEX_PRIMARY_ABSENT;
}
uint8_t FlexPrimaryWrite(unsigned patch,const FlexWireChain *chain)
{
    return patch<=USER_BANK_NUM_MAX?bank_write(BASE,MAGIC,patch,chain):FLEX_WIRE_UNSUPPORTED;
}
unsigned FlexLibraryRead(unsigned memory,FlexWireChain *out)
{
    if(memory<FLEX_LEGACY_MEMORY_COUNT || memory>=FLEX_PRESET_COUNT) return FLEX_PRIMARY_STORAGE_ERROR;
    return bank_read(LIB_BASE,LIB_MAGIC,memory-FLEX_LEGACY_MEMORY_COUNT,out);
}
uint8_t FlexLibraryWrite(unsigned memory,const FlexWireChain *chain)
{
    if(memory<FLEX_LEGACY_MEMORY_COUNT || memory>=FLEX_PRESET_COUNT) return FLEX_WIRE_UNSUPPORTED;
    return bank_write(LIB_BASE,LIB_MAGIC,memory-FLEX_LEGACY_MEMORY_COUNT,chain);
}
