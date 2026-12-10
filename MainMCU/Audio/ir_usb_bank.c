#include "ir_usb_bank.h"
#include "flexible_wire.h"
#include "w25q64_flexspi.h"
#include "MIDIOrder_Proc.h"
#include <string.h>
#include <stddef.h>

enum { SECTOR=4096, OLD=10, TOTAL=25, NAMES=24, BYTES=4096, CHUNK=48,
       BEGIN=1, DATA=2, COMMIT=3, INFO=4, OK=0, BAD=1, IO=2, EMPTY=3 };
#define BASE FLASH_RSER_IR_WAV_DATA_START_ADDER
#define EXTRA (11u*SECTOR)
#define JOURNAL (FLASH_RSER_IR_WAV_DATA_SIZE-3u*SECTOR)
#define MAGIC UINT32_C(0x314a5249)
#define RECORD_MAGIC UINT32_C(0x31525249)
typedef struct { uint32_t magic, slot, crc; IRWav_t ir; uint32_t reserved[5]; } Record;
typedef struct { uint32_t magic, slot, payload_crc, crc; } Redo;
_Static_assert(sizeof(IRWav_t)==4128 && sizeof(Record)==4160,"IR flash record layout");
_Static_assert(OLD*sizeof(IRWav_t)<=EXTRA && EXTRA+(TOTAL-OLD)*sizeof(Record)<=JOURNAL,
               "IR flash regions overlap");
_Static_assert(FLEX_IR_MODELS==60+TOTAL,"IR DSP model count");
static uint32_t image[2*SECTOR/sizeof(uint32_t)] __attribute__((section(".nam_bulk_bss")));
static uint32_t verify[SECTOR/sizeof(uint32_t)] __attribute__((section(".nam_bulk_bss")));
static Record staged __attribute__((section(".nam_bulk_bss")));
static Record read_buf __attribute__((section(".nam_bulk_bss")));
static uint8_t session_slot, session_tag, writing;
static unsigned received;
static int recovery_needed=1;

static uint32_t logical(unsigned slot)
{
    return slot<=OLD?(slot-1)*sizeof(IRWav_t):EXTRA+(slot-OLD-1)*sizeof(Record);
}
static uint32_t sector(unsigned slot){return logical(slot)&~(SECTOR-1u);}
static int write_verify(uint32_t address,const void *data,unsigned bytes)
{
    return FlashAnyWrite(data,address,bytes) || PageRead(address,bytes,(uint8_t *)verify) ||
           memcmp(data,verify,bytes);
}
static int replay(const Redo *r)
{
    uint32_t target=BASE+sector(r->slot);
    /* Reapplying two verified images is safe after a power loss in either erase. */
    for(unsigned i=0;i<2;++i) {
        const uint8_t *p=(const uint8_t *)image+i*SECTOR;
        if(PageRead(target+i*SECTOR, SECTOR,(uint8_t *)verify)) return 1;
        if(memcmp(p,verify,SECTOR) && write_verify(target+i*SECTOR,p,SECTOR)) return 1;
    }
    return EraseSectorRT(BASE+JOURNAL+2*SECTOR);
}
static int blank_or_torn_header(void)
{
    /* Protocol writes only a 16-byte header here. An incomplete header is
     * safe to erase: data sectors are not touched until it verifies. */
    if(PageRead(BASE+JOURNAL+2*SECTOR,SECTOR,(uint8_t *)verify)) return 0;
    for(unsigned i=sizeof(Redo)/4;i<SECTOR/4;i++) if(verify[i]!=UINT32_MAX) return 0;
    return 1;
}
int IrUsbRecover(void)
{
    if(!recovery_needed) return 0;
    Redo r;
    if(PageRead(BASE+JOURNAL+2*SECTOR,sizeof r,(uint8_t *)&r)) return 1;
    if(r.magic==MAGIC && r.slot>=1 && r.slot<=TOTAL &&
       r.crc==flex_asset_crc(&r,offsetof(Redo,crc))) {
        if(PageRead(BASE+JOURNAL,sizeof image,(uint8_t *)image) ||
           r.payload_crc!=flex_asset_crc(image,sizeof image) || replay(&r)) return 1;
    } else if(r.magic!=UINT32_MAX || r.slot!=UINT32_MAX ||
              r.payload_crc!=UINT32_MAX || r.crc!=UINT32_MAX) {
        if((r.magic & MAGIC)!=MAGIC || !blank_or_torn_header() || EraseSectorRT(BASE+JOURNAL+2*SECTOR)) return 1;
    }
    recovery_needed=0;
    return 0;
}
static unsigned read_slot(unsigned slot,IRWav_t *out)
{
    if(IrUsbRecover()) return IO;
    if(slot<=OLD) {
        if(PageRead(BASE+logical(slot),sizeof *out,(uint8_t *)out)) return IO;
        return ((const uint8_t *)out->IRName)[0]==0xffu?EMPTY:OK;
    }
    if(PageRead(BASE+logical(slot),sizeof read_buf,(uint8_t *)&read_buf)) return IO;
    if(read_buf.magic==UINT32_MAX) {
        const uint8_t *p=(const uint8_t *)&read_buf;
        for(unsigned i=0;i<sizeof read_buf;i++) if(p[i]!=255) return IO;
        return EMPTY;
    }
    if(read_buf.magic!=RECORD_MAGIC || read_buf.slot!=slot ||
       read_buf.crc!=flex_asset_crc(&read_buf.ir,sizeof read_buf.ir)) return IO;
    *out=read_buf.ir;
    return OK;
}
int IrUsbReadExtra(unsigned model,IRWav_t *out)
{
    if(!out || model<60+OLD || model>=60+TOTAL) return 2;
    unsigned rc=read_slot(model-59,out);
    return rc==OK?0:rc==EMPTY?2:1;
}
int IrUsbName(unsigned model,char name[25])
{
    static IRWav_t tmp __attribute__((section(".nam_bulk_bss")));
    if(model<60 || model>=60+TOTAL || read_slot(model-59,&tmp)!=OK) return 0;
    memcpy(name,tmp.IRName,24);
    name[23]=0;
    if(!name[0]) memcpy(name,"User IR",8);
    for(unsigned i=0;name[i];i++) if((unsigned char)name[i]<32 || (unsigned char)name[i]>126) name[i]='?';
    return 1;
}
static unsigned save(unsigned slot)
{
    if(IrUsbRecover()) return IO;
    uint32_t off=logical(slot),start=sector(slot);
    if(PageRead(BASE+start,sizeof image,(uint8_t *)image)) return IO;
    uint8_t *dest=(uint8_t *)image+(off-start);
    if(slot>OLD) {
        /* Do not replace unrecognized data in a slot, even on explicit overwrite. */
        if(PageRead(BASE+off,sizeof read_buf,(uint8_t *)&read_buf)) return IO;
        if(read_buf.magic!=RECORD_MAGIC || read_buf.slot!=slot ||
           read_buf.crc!=flex_asset_crc(&read_buf.ir,sizeof read_buf.ir))
            for(unsigned i=0;i<sizeof read_buf;i++) if(dest[i]!=255) return IO;
    }
    if(slot<=OLD) memcpy(dest,&staged.ir,sizeof staged.ir);
    else {
        staged.magic=RECORD_MAGIC;
        staged.slot=slot;
        staged.crc=flex_asset_crc(&staged.ir,sizeof staged.ir);
        memcpy(dest,&staged,sizeof staged);
    }
    if(!blank_or_torn_header()) return IO;
    if(write_verify(BASE+JOURNAL,image,SECTOR) ||
       write_verify(BASE+JOURNAL+SECTOR,(uint8_t *)image+SECTOR,SECTOR)) return IO;
    Redo r={.magic=MAGIC,.slot=slot,.payload_crc=flex_asset_crc(image,sizeof image)};
    r.crc=flex_asset_crc(&r,offsetof(Redo,crc));
    recovery_needed=1;
    if(write_verify(BASE+JOURNAL+2*SECTOR,&r,sizeof r) || replay(&r)) return IO;
    recovery_needed=0;
    return OK;
}
static const uint8_t prefix[]={0xf0,0x7d,'A','I','R',1};
static int decode(uint8_t *out,const uint8_t *p,unsigned n)
{
    for(unsigned i=0;i<n;i++) {
        if(p[2*i]>15 || p[2*i+1]>15) return 0;
        out[i]=(uint8_t)(p[2*i]|p[2*i+1]<<4);
    }
    return 1;
}
int IrUsbSysEx(const uint8_t *data,unsigned length)
{
    if(length<sizeof prefix || memcmp(data,prefix,sizeof prefix)) return 0;
    if(length<12 || data[length-1]!=0xf7) return 1;
    unsigned cmd=data[6],slot=data[7],tag=data[8],offset=data[9]|(unsigned)data[10]<<7;
    if(cmd<BEGIN || cmd>INFO || slot>127 || tag>127 || data[9]>127 || data[10]>127) return 1;
    const uint8_t *p=data+11;
    unsigned size=length-12, status=BAD;
    uint32_t crc=0;
    char name[NAMES+1]={0};
    if(slot>=1 && slot<=TOTAL) {
        if(cmd==INFO && !size && !offset) {
            static IRWav_t info __attribute__((section(".nam_bulk_bss")));
            status=read_slot(slot,&info);
            if(status==OK) {
                crc=flex_asset_crc(info.IR_WavData,BYTES);
                memcpy(name,info.IRName,NAMES-1);
                if(!name[0]) memcpy(name,"User IR",8);
                for(unsigned i=0;name[i];i++)
                    if((unsigned char)name[i]<32 || (unsigned char)name[i]>126) name[i]='?';
            }
        } else if(cmd==BEGIN && size==NAMES && !offset) {
            writing=0;
            if(p[0] && !p[NAMES-1]) {
                unsigned n=0;
                while(n<NAMES && p[n]>=32 && p[n]<=126) ++n;
                if(p[n]==0) {
                    memset(&staged,0,sizeof staged);
                    memcpy(staged.ir.IRName,p,n);
                    writing=1; session_slot=slot; session_tag=tag; received=0; status=OK;
                }
            }
        } else if(writing && slot==session_slot && tag==session_tag) {
            if(cmd==DATA && offset==received && size && !(size%8) && size<=2*CHUNK &&
               size/2<=BYTES-received &&
               decode((uint8_t *)staged.ir.IR_WavData+received,p,size/2)) {
                received+=size/2;status=OK;
            } else if(cmd==COMMIT && !offset && size==8 && received==BYTES) {
                uint32_t expected;
                writing=0;
                if(decode((uint8_t *)&expected,p,4) && expected==flex_asset_crc(staged.ir.IR_WavData,BYTES)) {
                    status=OK;
                    for(unsigned i=0;i<BYTES/4;i++) {
                        uint32_t value=staged.ir.IR_WavData[i];
                        if(value>0x7fffffu && value<0xff800000u){status=BAD;break;}
                    }
                    if(status==OK) status=save(slot);
                }
            }
        }
    }
    uint8_t frame[13+NAMES+8];
    memcpy(frame,prefix,sizeof prefix); memcpy(frame+6,data+6,5); frame[6]|=0x40;frame[11]=status;
    unsigned n=12;
    if(cmd==INFO && status==OK){
        for(unsigned i=0;i<8;i++) frame[n++]=(crc>>(4*i))&15u;
        memcpy(frame+n,name,strlen(name));n+=strlen(name);
    }
    frame[n++]=0xf7;
    MidiCmd_t response={.MidiCmdLen=n,.MidiCmdData_p=frame};
    MIDI_DrivesToHost(response);
    return 1;
}
