#include "nam_bank.h"
#include "flexible_preset.h"
#include "FlashSpaceConfig.h"
#include "w25q64_flexspi.h"
#include "MIDIOrder_Proc.h"
#include <stddef.h>
#include <string.h>

enum { SECTOR=4096, COPY_BYTES=2*SECTOR, CHUNK=48, BEGIN=1, DATA=2,
       COMMIT=3, INFO=4, OK=0, BAD=1, IO=2, EMPTY=3 };
#define PRESET_START (FLASH_RSER_BANK_DATA_SIZE-2u*FLEX_LEGACY_MEMORY_COUNT*SECTOR)
#define NAM_ORIGINAL_SLOTS 4u
#define ORIGINAL_OFFSET (PRESET_START-2u*NAM_ORIGINAL_SLOTS*COPY_BYTES)
#define BANK_OFFSET (PRESET_START-2u*NAM_BANK_SLOTS*COPY_BYTES)
#define BANK_BASE (FLASH_RSER_BANK_DATA_START_ADDER+BANK_OFFSET)
#define ORIGINAL_BASE (FLASH_RSER_BANK_DATA_START_ADDER+ORIGINAL_OFFSET)
_Static_assert(BANK_OFFSET >= (USER_BANK_NUM_MAX-USER_BANK_NUM_MIN+1u)*sizeof(PresetPara_t),
               "NAM bank overlaps legacy presets");
_Static_assert(BANK_BASE % SECTOR == 0, "unaligned bank");
#define MAGIC UINT32_C(0x314d414e)
typedef struct { uint32_t magic, seq, slot, crc; char name[NAM_BANK_NAME]; } Header;
typedef struct { Header h; uint32_t words[NAM_BANK_WORDS]; } Record;
_Static_assert(sizeof(Record) == sizeof(Header)+NAM_BANK_BYTES && sizeof(Record)<COPY_BYTES,
               "bad NAM record layout");
static Record incoming __attribute__((section(".nam_bulk_bss")));
static Record scratch __attribute__((section(".nam_bulk_bss")));
static unsigned received, session_slot;
static uint8_t session_tag;
static int uploading;
static uint8_t name_known[NAM_BANK_SLOTS];
static char names[NAM_BANK_SLOTS][NAM_BANK_NAME];

static uint32_t crc_more(uint32_t v,const void *data,unsigned size)
{
    const uint8_t *p=data;
    while(size--) {
        v^=*p++;
        for(unsigned n=0;n<8;++n) v=(v>>1)^((0u-(v&1u))&UINT32_C(0xedb88320));
    }
    return v;
}
static uint32_t record_crc(const Record *r)
{
    uint32_t v=crc_more(UINT32_MAX,&r->h,offsetof(Header,crc));
    v=crc_more(v,r->h.name,NAM_BANK_NAME);
    return ~crc_more(v,r->words,NAM_BANK_BYTES);
}
static unsigned address(unsigned slot,unsigned copy)
{
    /* Keep NAM model IDs 1–4 at their original flash addresses. */
    if(slot<=NAM_ORIGINAL_SLOTS) return ORIGINAL_BASE+((slot-1)*2+copy)*COPY_BYTES;
    return ORIGINAL_BASE-2u*(slot-NAM_ORIGINAL_SLOTS)*COPY_BYTES+copy*COPY_BYTES;
}
static int header_ok(const Header *h,unsigned slot)
{
    if(h->magic!=MAGIC || h->slot!=slot || !h->name[0] || h->name[NAM_BANK_NAME-1]) return 0;
    for(unsigned i=0;i<NAM_BANK_NAME-1 && h->name[i];++i)
        if((unsigned char)h->name[i]<32 || (unsigned char)h->name[i]>126) return 0;
    return 1;
}
/* -2 is a read error, -1 is empty/unrecognized; a good copy has a complete CRC. */
static int read_best(unsigned slot,Header *best)
{
    int found=-1;
    for(unsigned i=0;i<2;++i) {
        if(PageRead(address(slot,i),sizeof scratch,(uint8_t *)&scratch)) return -2;
        if(header_ok(&scratch.h,slot) && scratch.h.crc==record_crc(&scratch) &&
           (found<0 || scratch.h.seq==best->seq+1u)) {
            *best=scratch.h;
            found=(int)i;
        }
    }
    return found;
}
int NamBankName(unsigned slot,char name[NAM_BANK_NAME])
{
    if(slot<1 || slot>NAM_BANK_SLOTS) return 0;
    unsigned i=slot-1;
    if(!name_known[i]) {
        Header h;
        int found=read_best(slot,&h);
        if(found==-2) return 0;
        if(found>=0) memcpy(names[i],h.name,NAM_BANK_NAME);
        else names[i][0]='\0';
        name_known[i]=1;
    }
    if(!names[i][0]) return 0;
    memcpy(name,names[i],NAM_BANK_NAME);
    return 1;
}
const uint32_t *NamBankRead(unsigned slot)
{
    if(slot<1 || slot>NAM_BANK_SLOTS) return NULL;
    Header h;
    int i=read_best(slot,&h);
    if(i<0 || PageRead(address(slot,i),sizeof scratch,(uint8_t *)&scratch) ||
       !header_ok(&scratch.h,slot) || scratch.h.crc!=record_crc(&scratch)) return NULL;
    return scratch.words;
}
static int write_model(unsigned slot)
{
    Header h;
    int prev=read_best(slot,&h);
    if(prev==-2) return IO;
    unsigned dest=2;
    for(unsigned i=0;i<2;++i) {
        if((int)i==prev) continue;
        uint32_t a=address(slot,i), words[32];
        /* Never erase foreign data. A recognized partial header can be reused,
         * but bytes outside our record must still be erased. */
        if(PageRead(a,sizeof scratch,(uint8_t *)&scratch)) return IO;
        if(!header_ok(&scratch.h,slot)) {
            const uint8_t *p=(const uint8_t *)&scratch;
            unsigned k=0;
            for(;k<sizeof scratch && p[k]==255;++k) {}

            /* With a good peer, accept only blank or recognizable records. */
            if(k!=sizeof scratch) continue;
        }
        int clean=1;
        for(unsigned off=sizeof scratch;off<COPY_BYTES && clean;) {
            unsigned n=COPY_BYTES-off;
            if(n>sizeof words) n=sizeof words;
            if(PageRead(a+off,n,(uint8_t *)words)) return IO;
            for(unsigned k=0;k<n/4;++k) if(words[k]!=UINT32_MAX) {clean=0; break;}
            off+=n;
        }
        if(clean){dest=i;break;}
    }
    if(dest>=2) return IO;
    incoming.h.seq=prev<0?0:h.seq+1u;
    incoming.h.magic=MAGIC;
    incoming.h.slot=slot;
    incoming.h.crc=record_crc(&incoming);
    uint32_t a=address(slot,dest);
    name_known[slot-1]=0;
    if(FlashAnyWrite((const uint8_t *)&incoming,a,sizeof incoming) ||
       PageRead(a,sizeof scratch,(uint8_t *)&scratch) ||
       memcmp(&incoming,&scratch,sizeof incoming)) return IO;
    return OK;
}
/* Private experimental USB MIDI protocol (non-commercial SysEx ID). */
static const uint8_t prefix[]={0xf0,0x7d,'A','M','N',1};
static int decoded(uint8_t *out,const uint8_t *p,unsigned n)
{
    for(unsigned i=0;i<n;++i) {
        if(p[2*i]>15 || p[2*i+1]>15) return 0;
        out[i]=(uint8_t)(p[2*i]|p[2*i+1]<<4);
    }
    return 1;
}
int NamBankSysEx(const uint8_t *data,unsigned length)
{
    if(length<sizeof prefix || memcmp(data,prefix,sizeof prefix)) return 0;
    if(length<12 || data[length-1]!=0xf7) return 1;
    unsigned cmd=data[6],slot=data[7],tag=data[8],offset=data[9]|(unsigned)data[10]<<7;
    unsigned size=length-12, status=BAD;
    const uint8_t *p=data+11;
    char name[NAM_BANK_NAME]={0};
    uint32_t fingerprint=0;
    if(tag>127 || data[9]>127 || data[10]>127 || cmd<BEGIN || cmd>INFO) return 1;
    if(slot<1 || slot>NAM_BANK_SLOTS) goto reply;
    if(cmd==INFO && !size && !offset) {
        Header h;
        int i=read_best(slot,&h);
        status=i==-2?IO:i<0?EMPTY:OK;
        if(i>=0) {
            if(PageRead(address(slot,i),sizeof scratch,(uint8_t *)&scratch) ||
               memcmp(&scratch.h,&h,sizeof h) || record_crc(&scratch)!=h.crc) status=IO;
            else {
                memcpy(name,h.name,sizeof name);
                fingerprint=~crc_more(UINT32_MAX,scratch.words,NAM_BANK_BYTES);
            }
        }
    } else if(cmd==BEGIN && size==NAM_BANK_NAME && !offset) {
        uploading=0;
        if(!p[0] || p[NAM_BANK_NAME-1]) goto reply;
        for(unsigned i=0;i<NAM_BANK_NAME && p[i];++i)
            if(p[i]<32 || p[i]>126) goto reply;
        memset(&incoming.h,0,sizeof incoming.h);
        for(unsigned i=0;i<NAM_BANK_NAME && p[i];++i) incoming.h.name[i]=(char)p[i];
        received=0; session_slot=slot; session_tag=(uint8_t)tag; uploading=1; status=OK;
    } else if(uploading && slot==session_slot && tag==session_tag) {
        if(cmd==DATA && offset==received && size && !(size%8) && size<=2*CHUNK &&
           size/2<=NAM_BANK_BYTES-received &&
           decoded((uint8_t *)incoming.words+received,p,size/2)) {
            received+=size/2; status=OK;
        } else if(cmd==COMMIT && !offset && size==8 && received==NAM_BANK_BYTES) {
            uint32_t wanted;
            uploading=0;
            if(!decoded((uint8_t *)&wanted,p,4) ||
               wanted!=~crc_more(UINT32_MAX,incoming.words,NAM_BANK_BYTES)) goto reply;
            for(unsigned i=0;i<NAM_BANK_WORDS;++i)
                if(!nam_bank_word_valid(incoming.words[i])) goto reply;
            status=write_model(slot);
        }
    }
reply:;
    uint8_t frame[13+NAM_BANK_NAME+8];
    memcpy(frame,prefix,sizeof prefix);
    memcpy(frame+6,data+6,5);
    frame[7]&=127;
    frame[6]|=0x40; frame[11]=(uint8_t)status;
    unsigned n=12;
    if(cmd==INFO && status==OK) {
        for(unsigned j=0;j<8;++j) frame[n++]=(fingerprint>>(4*j))&15u;
        memcpy(frame+n,name,strlen(name));
        n+=strlen(name);
    }
    frame[n++]=0xf7;
    MidiCmd_t message={.MidiCmdLen=n,.MidiCmdData_p=frame};
    MIDI_DrivesToHost(message);
    return 1;
}
