/* An independent, versioned bank: never change a legacy PresetPara_t. */
#include "flexible_preset.h"
#include "algorithmParaNameConstData.h"
#include "algorithm_id_map.h"
#include "effect_parameter_defaults.h"
#include "FlashSpaceConfig.h"
#include "w25q64_flexspi.h"
#include <string.h>
#include "flexible_primary_store.h"
#include "flexible_controls.h"
#ifdef AMPERO_FLEX_PRIMARY
extern uint8_t UiRedrawFlag;
#endif
#ifdef AMPERO_FLEX_PRIMARY
static FlexWireChain primary_chain;
static uint8_t primary_ready;
static unsigned primary_uncertain;
static uint16_t learn_generation[FLEX_WIRE_SLOTS];
static uint32_t learn_poll;

#endif
#ifdef AMPERO_NAM_BANK
#include "nam_bank.h"
#endif

enum { SECTOR = 4096, SLOT_BYTES = 3 + 2*FLEX_WIRE_BASE_KNOBS,
       PAYLOAD = SLOT_BYTES*FLEX_WIRE_SLOTS, RECORD = 12+PAYLOAD+4 };
#define STORE_OFFSET (FLASH_RSER_BANK_DATA_SIZE - 2u*FLEX_LEGACY_MEMORY_COUNT*SECTOR)
#define STORE_BASE (FLASH_RSER_BANK_DATA_START_ADDER + STORE_OFFSET)
_Static_assert(STORE_OFFSET >= (USER_BANK_NUM_MAX-USER_BANK_NUM_MIN+1u)*sizeof(PresetPara_t),
               "flex records overlap stock bank");
_Static_assert(STORE_BASE % SECTOR == 0 && RECORD < SECTOR, "bad journal layout");
static uint8_t active;
static const FlexWireSlot *query;

int FlexPresetQueryValue(unsigned c,unsigned m,unsigned k,uint16_t *v)
{
    if (!query || query->category!=c || query->model!=m || k>=FLEX_WIRE_KNOBS) return 0;
    *v=query->knobs[k]; return 1;
}
/* Extra user IRs use the same stock parameter schema. Never index stock
 * metadata arrays with new Free-chain-only model IDs. */
static unsigned metadata_model(unsigned c,unsigned m)
{
    return c==FLEX_IR_CATEGORY && m>=FLEX_IR_LEGACY_MODELS?FLEX_IR_LEGACY_MODELS-1:m;
}
unsigned FlexPresetModelCount(unsigned c)
{
#ifdef AMPERO_IR_USB
    if(c==FLEX_IR_CATEGORY) return FLEX_IR_MODELS;
#endif
    return c<FLEX_WIRE_SLOTS?Encode_AlgorCun[c]:0;
}
unsigned FlexPresetKnobCount(const FlexWireSlot *s)
{
    if(s->category>=FLEX_WIRE_SLOTS || !FlexPresetModelAvailable(s->category,s->model)) return 0;
    const FlexControls *controls=FlexControlsFind(s->category,s->model);
    return controls?controls->count:GetPareNum(s->category,metadata_model(s->category,s->model));
}
const char *FlexPresetKnobName(const FlexWireSlot *s,unsigned k)
{
    const FlexControls *controls=FlexControlsFind(s->category,s->model);
    if(controls && k>=FLEX_WIRE_BASE_KNOBS && k<controls->count)
        return controls->extra[k-FLEX_WIRE_BASE_KNOBS].label;
    return k<FlexPresetKnobCount(s)?
           (const char *)GetParaName(s->category,metadata_model(s->category,s->model),k):"";
}
unsigned FlexPresetKnobMin(const FlexWireSlot *s,unsigned k)
{
    return k<FLEX_WIRE_BASE_KNOBS && k<FlexPresetKnobCount(s)?
           GetParaMainVal(s->category,metadata_model(s->category,s->model),k):0;
}
int FlexPresetModelAvailable(unsigned c,unsigned m)
{
#ifdef AMPERO_FLEX_NAM
    if (c == FLEX_NAM_CATEGORY) {
#ifdef AMPERO_NAM_BANK
        char name[NAM_BANK_NAME];
        return NamBankName(m,name);
#else
        return 0;
#endif
    }
#endif
    if (c>=FLEX_WIRE_SLOTS || m>=FlexPresetModelCount(c)) return 0;
#ifdef AMPERO_CHLORINE_PREVIEW
    /* The public catalog leaves stable gaps for undistributed effects. */
    if((c==6 && (m==34 || m==38 || m==41 || m==42 || m==45)) ||
       (c==8 && (m==16 || m==17))) return 0;
#endif
    /* SoundClone is populated by a separate shared upload, not a C overlay. */
    if (c<=AMP_ALGOR_NUM && m+AMP_CLONE_NUM_MIN>=Encode_AlgorCun[c]) return 0;
    return 1;
}
uint8_t FlexPresetSetModel(FlexWireSlot *slot,unsigned c,unsigned m)
{
    if (!slot || (c!=FLEX_WIRE_EMPTY && !FlexPresetModelAvailable(c,m))) return FLEX_WIRE_UNSUPPORTED;
    unsigned n=(c==FLEX_WIRE_EMPTY || c==FLEX_NAM_CATEGORY)?0:GetPareNum(c,metadata_model(c,m));
    if(n>FLEX_WIRE_KNOBS) return FLEX_WIRE_UNSUPPORTED;
    memset(slot,0,sizeof *slot);
    slot->category=c;
    if(c!=FLEX_WIRE_EMPTY) {
        slot->model=m; slot->on=1;
        for(unsigned i=0;i<n;i++) slot->knobs[i]=GetParaDefaultValue(c,metadata_model(c,m),i);
        const FlexControls *controls=FlexControlsFind(c,m);
        if(controls) for(unsigned i=FLEX_WIRE_BASE_KNOBS;i<controls->count;i++)
            slot->knobs[i]=controls->extra[i-FLEX_WIRE_BASE_KNOBS].def;
    }
    return FLEX_WIRE_OK;
}
/* Some stock metadata functions call GetPara() to consult the time-sync
 * parameter. Scope those reads to this instance, not the active legacy bank.
 * Interrupts must never observe the temporary lookup context. */
static uint32_t parameter(const FlexWireSlot *s,unsigned k,int convert)
{
    if(k>=FLEX_WIRE_BASE_KNOBS){
        const FlexControls *controls=FlexControlsFind(s->category,s->model);
        if(!controls || k>=controls->count) return 0;
        return convert?s->knobs[k]:controls->extra[k-FLEX_WIRE_BASE_KNOBS].max;
    }
    uint32_t irq=__get_PRIMASK(); __disable_irq();
    query=s;
    unsigned model=metadata_model(s->category,s->model);
    uint32_t v=convert?MCUParaValToADSPParaVal(s->category,model,k,s->knobs[k]):
                       GetParaMaxVal(s->category,model,k);
    query=NULL; __set_PRIMASK(irq);
    return v;
}
uint32_t FlexPresetParamMax(const FlexWireSlot *s,unsigned k)
{
    if(!s || s->category==FLEX_NAM_CATEGORY || !FlexPresetModelAvailable(s->category,s->model) ||
       k>=FLEX_WIRE_KNOBS || k>=FlexPresetKnobCount(s)) return 0;
    return parameter(s,k,0);
}
void FlexPresetInit(FlexWireChain *draft,unsigned example)
{
    if(!draft) return;
    memset(draft->quick,0,sizeof draft->quick);
    memset(&draft->assign,0,sizeof draft->assign);
    for(unsigned i=0;i<FLEX_WIRE_SLOTS;i++) FlexPresetSetModel(&draft->slots[i],FLEX_WIRE_EMPTY,0);
    if(example==1 || example==2){
        unsigned c=example==1?DLY_ALGOR_NUM:FX2_DRV_ALGOR_NUM;
        FlexPresetSetModel(&draft->slots[0],c,0);
        FlexPresetSetModel(&draft->slots[1],c,example==1?7:1);
    }
}
/* Validate in the source slot's context (e.g. delay subdivisions) and
 * send only the controls the selected model declares. Padding from an older
 * preset must never become live DSP input. */
static int valid_control(const FlexWireSlot *s,unsigned k)
{
    return s->knobs[k]>=FlexPresetKnobMin(s,k) && s->knobs[k]<=FlexPresetParamMax(s,k);
}

static int valid(const FlexWireChain *chain)
{
    if(!chain) return 0;
    unsigned nam_count=0;
    for(unsigned i=0;i<FLEX_WIRE_SLOTS;i++){
        const FlexWireSlot *s=&chain->slots[i];
        if(s->category==FLEX_NAM_CATEGORY && s->on && ++nam_count>1) return 0;
        if(s->category==FLEX_WIRE_EMPTY){if(s->on) return 0; continue;}
        if(!FlexPresetModelAvailable(s->category,s->model)||s->on>1) return 0;
        unsigned n=FlexPresetKnobCount(s);
        if(n>FLEX_WIRE_KNOBS) return 0;
        for(unsigned k=0;k<n;k++) if(!valid_control(s,k)) return 0;
    }
    return 1;
}
uint8_t FlexPresetApply(const FlexWireChain *draft)
{
    if(!valid(draft)) return FLEX_WIRE_UNSUPPORTED;
    FlexWireChain clean=*draft;
#ifdef AMPERO_FLEX_PRIMARY
    for(unsigned i=0;i<FLEX_WIRE_SLOTS;++i) {
        FlexWireSlot *s=&clean.slots[i];
        unsigned k=FlexLearnKnob(s->category,s->model);
        if(k<FLEX_WIRE_KNOBS) s->knobs[k]=0;
    }
#endif
    FlexWireChain wire=clean;
    for(unsigned i=0;i<FLEX_WIRE_SLOTS;i++){
        const FlexWireSlot *s=&clean.slots[i];
        memset(wire.slots[i].knobs,0,sizeof wire.slots[i].knobs);
        if(s->category!=FLEX_WIRE_EMPTY && s->category!=FLEX_NAM_CATEGORY)
            for(unsigned k=0,n=FlexPresetKnobCount(s);k<n;k++)
                wire.slots[i].knobs[k]=parameter(s,k,1);
    }
    uint8_t rc=ADSP_FlexApply(&wire);
    /* Lost replies leave mode uncertain: always deactivate on next stock recall. */
    if(rc==FLEX_WIRE_OK || rc==FLEX_WIRE_IO || rc==FLEX_WIRE_BUSY) active=1;
#ifdef AMPERO_FLEX_PRIMARY
    if(rc==FLEX_WIRE_OK){
        primary_chain=clean;primary_ready=1;primary_uncertain=0;FlexPrimaryExpressionReset();
    }
    else if(rc==FLEX_WIRE_IO || rc==FLEX_WIRE_BUSY) primary_ready=0;
#endif
    return rc;
}
uint8_t FlexPresetExit(void)
{
    if(!active) return FLEX_WIRE_OK;
    uint8_t rc=ADSP_FlexApply(NULL);
    if(rc==FLEX_WIRE_OK) active=0;
#ifdef AMPERO_FLEX_PRIMARY
    if(rc==FLEX_WIRE_OK || rc==FLEX_WIRE_IO || rc==FLEX_WIRE_BUSY) primary_ready=0;
#endif
    return rc;
}
static uint32_t u32(const uint8_t *p)
{
    return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;
}
static void put32(uint8_t *p,uint32_t n){for(unsigned i=0;i<4;i++) p[i]=(uint8_t)(n>>(8*i));}
static uint32_t crc(const uint8_t *p,unsigned n)
{
    uint32_t v=UINT32_MAX;
    while(n--){v^=*p++; for(unsigned i=0;i<8;i++) v=(v>>1)^((0u-(v&1u))&UINT32_C(0xedb88320));}
    return ~v;
}
static void encode(uint8_t *p,const FlexWireChain *chain)
{
    for(unsigned i=0;i<FLEX_WIRE_SLOTS;i++){
        const FlexWireSlot *s=&chain->slots[i];
        *p++=s->category; *p++=s->model; *p++=s->on;
        for(unsigned k=0;k<FLEX_WIRE_BASE_KNOBS;k++){*p++=(uint8_t)s->knobs[k]; *p++=s->knobs[k]>>8;}
    }
}
static void decode(FlexWireChain *chain,const uint8_t *p)
{
    for(unsigned i=0;i<FLEX_WIRE_SLOTS;i++){
        FlexWireSlot *s=&chain->slots[i];
        s->category=*p++; s->model=*p++; s->on=*p++;
        for(unsigned k=0;k<FLEX_WIRE_BASE_KNOBS;k++){s->knobs[k]=p[0]|(uint16_t)p[1]<<8;p+=2;}
    }
}
typedef struct { uint32_t words[(RECORD+3)/4]; } AlignedRecord;
enum { BLANK, GOOD, DAMAGED, FOREIGN };
/* Two independently erased sectors per memory. Refuse foreign/newer formats;
 * a damaged v1 sector is reusable only when the other copy survived. */
static int classify(const uint8_t *p,unsigned index)
{
    if(!memcmp(p,"AFX1",4) && p[4]==1 && p[5]==index && p[6]==(PAYLOAD&255) && p[7]==(PAYLOAD>>8))
        return crc(p,RECORD-4)==u32(p+RECORD-4)?GOOD:DAMAGED;
    for(unsigned i=0;i<RECORD;i++) if(p[i]!=255) return FOREIGN;
    return BLANK;
}
static uint32_t addr(unsigned index,unsigned copy){return STORE_BASE+(index*2+copy)*SECTOR;}
static int scan(unsigned index,AlignedRecord records[2],int state[2],int *newest)
{
    *newest=-1;
    for(unsigned i=0;i<2;i++){
        uint8_t *p=(uint8_t *)&records[i];
        if(PageRead(addr(index,i),sizeof(AlignedRecord),p)) return 0;
        state[i]=classify(p,index);
        if(state[i]==GOOD && (*newest<0 || (uint32_t)(u32(p+8)-u32((uint8_t *)&records[*newest]+8))==1u)) *newest=i;
    }
    return 1;
}
uint8_t FlexPresetLoad(unsigned index,FlexWireChain *out)
{
    if(index>=FLEX_LEGACY_MEMORY_COUNT){
        FlexWireChain tmp={0};
        if(!out || FlexLibraryRead(index,&tmp)!=FLEX_PRIMARY_FOUND) return FLEX_WIRE_IO;
        if(!valid(&tmp)) return FLEX_WIRE_UNSUPPORTED;
        *out=tmp;
        return FLEX_WIRE_OK;
    }
    AlignedRecord r[2]; int state[2],n;
    if(!out || index>=FLEX_PRESET_COUNT || !scan(index,r,state,&n) || n<0) return FLEX_WIRE_IO;
    FlexWireChain tmp={0}; decode(&tmp,(uint8_t *)&r[n]+12);
    if(!valid(&tmp)) return FLEX_WIRE_UNSUPPORTED;
    *out=tmp; return FLEX_WIRE_OK;
}
uint8_t FlexPresetSave(unsigned index,const FlexWireChain *draft)
{
    AlignedRecord r[2]; int state[2],n;
    if(index>=FLEX_PRESET_COUNT || !valid(draft)) return FLEX_WIRE_UNSUPPORTED;
    if(index>=FLEX_LEGACY_MEMORY_COUNT) return FlexLibraryWrite(index,draft);
    const FlexAssignments unset={0};
    if(memcmp(&draft->assign,&unset,sizeof unset)) return FLEX_WIRE_UNSUPPORTED;
    for(unsigned i=0;i<FLEX_WIRE_SLOTS;i++)
        if(FlexControlsFind(draft->slots[i].category,draft->slots[i].model)) return FLEX_WIRE_UNSUPPORTED;
    if(!scan(index,r,state,&n)) return FLEX_WIRE_IO;
    /* The very first save may lose power before a valid generation exists.
     * If one half still has a recognizable torn v1 header, write the blank
     * peer rather than overwriting uncertain contents. */
    unsigned dest;
    if(n<0){
        if(state[0]==FOREIGN || state[1]==FOREIGN) return FLEX_WIRE_IO;
        if(state[0]==BLANK) dest=0;
        else if(state[1]==BLANK) dest=1;
        else return FLEX_WIRE_IO;
    } else dest=1-(unsigned)n;
    if(state[dest]==FOREIGN) return FLEX_WIRE_IO;
    uint32_t seq=n<0?0:u32((uint8_t *)&r[n]+8)+1u;
    uint8_t *p=(uint8_t *)&r[dest]; memcpy(p,"AFX1",4); p[4]=1; p[5]=index;
    p[6]=PAYLOAD&255; p[7]=PAYLOAD>>8; put32(p+8,seq); encode(p+12,draft);
    put32(p+RECORD-4,crc(p,RECORD-4));
    uint32_t a=addr(index,dest);
    /* FlashAnyWrite erases the entire sector. Never erase unrecognized tail
     * bytes, even when the header is all FF or a valid older record. */
    uint32_t tail[32];
    for(unsigned off=sizeof(AlignedRecord);off<SECTOR;){
        unsigned bytes=SECTOR-off;
        if(bytes>sizeof tail) bytes=sizeof tail;
        if(PageRead(a+off,bytes,(uint8_t *)tail)) return FLEX_WIRE_IO;
        for(unsigned j=0;j<bytes/4;j++) if(tail[j]!=UINT32_MAX) return FLEX_WIRE_IO;
        off+=bytes;
    }
    /* The rounded input buffer has up to three preserved bytes outside RECORD. */
    for(unsigned j=RECORD;j<sizeof(AlignedRecord);j++) if(p[j]!=255) return FLEX_WIRE_IO;
    if(FlashAnyWrite(p,a,RECORD) || PageRead(a,sizeof(AlignedRecord),(uint8_t *)&r[1-dest]) ||
       memcmp(p,&r[1-dest],RECORD)) return FLEX_WIRE_IO;
    return FLEX_WIRE_OK;
}

#ifdef AMPERO_FLEX_PRIMARY
uint8_t FlexPrimaryGetDraft(FlexWireChain *out)
{
    if(!out) return FLEX_WIRE_UNSUPPORTED;
    if(!primary_ready) return FLEX_WIRE_UNSUPPORTED;
    *out=primary_chain;
    return FLEX_WIRE_OK;
}
int FlexPrimaryCurrentWritable(void)
{
    return GetBankNum()<=USER_BANK_NUM_MAX;
}
static int sound_matches(const FlexWireChain *draft)
{
    if(!primary_ready || primary_uncertain || !draft) return 0;
    /* Compare logical fields, not padding in slots read from flash. */
    for(unsigned i=0;i<FLEX_WIRE_SLOTS;i++){
        const FlexWireSlot *a=&primary_chain.slots[i],*b=&draft->slots[i];
        if(a->category!=b->category || a->model!=b->model || a->on!=b->on ||
           memcmp(a->knobs,b->knobs,sizeof a->knobs)) return 0;
    }
    return 1;
}
int FlexPrimaryDraftIsApplied(const FlexWireChain *draft)
{
    return sound_matches(draft) && !memcmp(primary_chain.quick,draft->quick,sizeof draft->quick) &&
           !memcmp(&primary_chain.assign,&draft->assign,sizeof draft->assign);
}

unsigned FlexQuickKnobCount(const FlexWireSlot *s)
{
    if (!s || s->category==FLEX_NAM_CATEGORY) return 0;
    unsigned n=FlexPresetKnobCount(s);
    return n>FLEX_WIRE_KNOBS?0:n;
}

static int quick_target(const FlexWireChain *chain,const FlexQuick *q)
{
    if(!q->slot || q->slot>FLEX_WIRE_SLOTS) return 0;
    const FlexWireSlot *s=&chain->slots[q->slot-1];
    return s->category==q->category && s->model==q->model && q->knob<FlexQuickKnobCount(s);
}

int FlexQuickResolve(const FlexWireChain *chain,unsigned control,unsigned *slot,unsigned *knob)
{
    if(!chain || control>=FLEX_QUICK_COUNT || !slot || !knob) return 0;
    const FlexQuick *q=&chain->quick[control];
    if(q->slot) {
        if(!quick_target(chain,q)) return 0;
        *slot=q->slot-1; *knob=q->knob; return 1;
    }
    unsigned rank=0, sizes[FLEX_WIRE_SLOTS];
    for(unsigned i=0;i<control;++i) rank+=chain->quick[i].slot==0;
    for(unsigned i=0;i<FLEX_WIRE_SLOTS;++i)
        sizes[i]=chain->slots[i].on?FlexQuickKnobCount(&chain->slots[i]):0;
    /* Prefer one control per enabled slot, then fill from remaining knobs.
     * Auto controls don't duplicate explicitly assigned controls. */
    for(unsigned k=0;k<FLEX_WIRE_KNOBS;++k)
        for(unsigned i=0;i<FLEX_WIRE_SLOTS;++i) {
            if(k>=sizes[i]) continue;
            unsigned assigned=0;
            for(unsigned j=0;j<FLEX_QUICK_COUNT;++j) {
                const FlexQuick *other=&chain->quick[j];
                assigned |= other->slot==i+1 && other->knob==k && quick_target(chain,other);
            }
            if(!assigned && !rank--) { *slot=i; *knob=k; return 1; }
        }
    return 0;
}

int FlexPrimaryLiveTarget(const FlexWireChain *draft,unsigned slot)
{
    if(!primary_ready || !draft || slot>=FLEX_WIRE_SLOTS ||
       !FlexQuickKnobCount(&draft->slots[slot])) return 0;
    for(unsigned i=0;i<FLEX_WIRE_SLOTS;++i) {
        const FlexWireSlot *a=&primary_chain.slots[i], *b=&draft->slots[i];
        if(a->category!=b->category || a->model!=b->model || a->on!=b->on) return 0;
    }
    return 1;
}

uint8_t FlexPrimaryLiveSlot(const FlexWireChain *draft,unsigned slot)
{
    if(!FlexPrimaryLiveTarget(draft,slot)) return FLEX_WIRE_UNSUPPORTED;
    const FlexWireSlot *s=&draft->slots[slot];
    unsigned mask=1u<<slot, n=FlexQuickKnobCount(s);
    FlexWireSlot *active_slot=&primary_chain.slots[slot];
    if(!(primary_uncertain&mask) && !memcmp(s->knobs,active_slot->knobs,sizeof s->knobs))
        return FLEX_WIRE_OK;
    FlexWireSlot wire=*s;
    memset(wire.knobs,0,sizeof wire.knobs);
    for(unsigned k=0;k<n;++k) {
        if(!valid_control(s,k)) return FLEX_WIRE_UNSUPPORTED;
        wire.knobs[k]=parameter(s,k,1);
    }
    uint8_t rc=ADSP_FlexLive(slot,&wire);
    if(rc==FLEX_WIRE_OK) {
        memcpy(active_slot->knobs,s->knobs,sizeof s->knobs);
        primary_uncertain&=~mask;
    } else if(rc==FLEX_WIRE_IO) primary_uncertain|=mask;
    return rc;
}

void FlexAssignmentsSlotChanged(FlexAssignments *a,unsigned from,unsigned to)
{
    for(unsigned i=0;i<FLEX_QUICK_COUNT;++i) {
        unsigned v=a->ctrl[i], slot=v&15u;
        if(slot==from) a->ctrl[i]=to?(v&0xf0u)|to:0;
        else if(to && slot==to) a->ctrl[i]=(v&0xf0u)|from;
    }
    unsigned slot=a->exp_target&15u;
    if(slot==from) {
        if(to) a->exp_target=(a->exp_target&0xf0u)|to;
        else a->exp_target=a->exp_knob=a->heel=a->toe=0;
    } else if(to && slot==to) a->exp_target=(a->exp_target&0xf0u)|from;
}

int FlexIsExpressionKnob(const FlexWireSlot *s,unsigned k)
{
    return k<FlexQuickKnobCount(s) && k!=FlexLearnKnob(s->category,s->model) &&
           FlexPresetParamMax(s,k)>FlexPresetKnobMin(s,k);
}

static unsigned exp_position,exp_pending;
static uint32_t exp_last;

void FlexPrimaryExpressionReset(void)
{
    exp_pending=0;
}

uint8_t FlexPrimarySetAssignments(const FlexAssignments *assign)
{
    if(!primary_ready || !assign) return FLEX_WIRE_UNSUPPORTED;
    for(unsigned i=0;i<FLEX_QUICK_COUNT;++i) {
        unsigned v=assign->ctrl[i], slot=v&15u;
        if(!v) continue;
        if(!slot || slot>FLEX_WIRE_SLOTS || v>=2*FLEX_CTRL_LEARN) return FLEX_WIRE_UNSUPPORTED;
        const FlexWireSlot *s=&primary_chain.slots[slot-1];
        if(s->category==FLEX_WIRE_EMPTY ||
           (v>=FLEX_CTRL_LEARN && FlexLearnKnob(s->category,s->model)>=FlexQuickKnobCount(s)))
            return FLEX_WIRE_UNSUPPORTED;
    }
    unsigned t=assign->exp_target&15u;
    if(t>FLEX_EXP_VOLUME || assign->exp_target>>4>=FLEX_EXP_COUNT ||
       assign->heel>100 || assign->toe>100 ||
       (t && t!=FLEX_EXP_VOLUME && !FlexIsExpressionKnob(&primary_chain.slots[t-1],assign->exp_knob)))
        return FLEX_WIRE_UNSUPPORTED;
    if(primary_chain.assign.exp_target!=assign->exp_target ||
       primary_chain.assign.exp_knob!=assign->exp_knob ||
       primary_chain.assign.heel!=assign->heel || primary_chain.assign.toe!=assign->toe) {
        FlexPrimaryExpressionReset();
        if(t!=FLEX_EXP_VOLUME) {uint16_t v; GetPalVol(&v); if(v!=255) SetPalVol(255);}
    }
    primary_chain.assign=*assign;
    return FLEX_WIRE_OK;
}

uint8_t FlexPrimaryRunCtrl(unsigned control)
{
    if(!primary_ready || control>=FLEX_QUICK_COUNT) return FLEX_WIRE_UNSUPPORTED;
    const unsigned v=primary_chain.assign.ctrl[control], slot=v&15u;
    if(!slot || slot>FLEX_WIRE_SLOTS || v>=2*FLEX_CTRL_LEARN) return FLEX_WIRE_UNSUPPORTED;
    FlexWireChain d=primary_chain;
    FlexWireSlot *s=&d.slots[slot-1];
    if(s->category==FLEX_WIRE_EMPTY) return FLEX_WIRE_UNSUPPORTED;
    unsigned k=FlexLearnKnob(s->category,s->model);
    if(v>=FLEX_CTRL_LEARN) {
        if(!s->on || k>=FlexQuickKnobCount(s)) return FLEX_WIRE_UNSUPPORTED;
        if(s->knobs[k]) return FLEX_WIRE_BUSY;
        if(!FlexPresetChangeValue(s,k,1)) return FLEX_WIRE_UNSUPPORTED;
        unsigned rc=FlexPrimaryLiveSlot(&d,slot-1);
        if(rc==FLEX_WIRE_OK) UiRedrawFlag=0xff;
        return rc;
    }
    /* Full Apply may reload overlays. Do not interrupt a Learn elsewhere. */
    for(unsigned i=0;i<FLEX_WIRE_SLOTS;++i) {
        const FlexWireSlot *a=&d.slots[i];
        k=FlexLearnKnob(a->category,a->model);
        if(k<FLEX_WIRE_KNOBS && a->knobs[k]) return FLEX_WIRE_BUSY;
    }
    s->on=!s->on;
    return FlexPresetApply(&d);
}

void FlexPrimaryExpressionQueue(unsigned position)
{
    if(position<=255 && primary_ready && (primary_chain.assign.exp_target&15u)) {
        exp_position=position;
        exp_pending=1;
    }
}

void FlexPrimaryExpressionPoll(uint32_t now)
{
    if(!exp_pending || (uint32_t)(now-exp_last)<30) return;
    exp_last=now; exp_pending=0;
    uint16_t connection;
    GetEXP2ConnectType(&connection);
    if(!primary_ready || connection!=0) return;
    const FlexAssignments *a=&primary_chain.assign;
    const unsigned t=a->exp_target&15u, shape=a->exp_target>>4;
    if(!t || t>FLEX_EXP_VOLUME || shape>=FLEX_EXP_COUNT || a->heel>100 || a->toe>100) return;
    extern uint8_t CurveExp[256],CurveLog[256];
    int pos=shape==1?CurveExp[exp_position]:shape==2?CurveLog[exp_position]:exp_position;
    int32_t ratio=(int32_t)a->heel*255+((int32_t)a->toe-a->heel)*pos;
    if(t==FLEX_EXP_VOLUME) {
        uint16_t old,value=(uint16_t)((ratio+50)/100);
        GetPalVol(&old); if(old!=value) SetPalVol(value);
        return;
    }
    FlexWireChain d=primary_chain;
    FlexWireSlot *s=&d.slots[t-1];
    unsigned k=a->exp_knob;
    if(!s->on || !FlexIsExpressionKnob(s,k)) return;
    unsigned lo=FlexPresetKnobMin(s,k),hi=FlexPresetParamMax(s,k);
    if(hi>UINT16_MAX) hi=UINT16_MAX;
    if(hi<=lo) return;
    if(FlexPresetChangeValue(s,k,lo+((uint32_t)ratio*(hi-lo)+12750u)/25500u) &&
       FlexPrimaryLiveSlot(&d,t-1)==FLEX_WIRE_OK) UiRedrawFlag=0xff;
}

void FlexPrimaryPollLearn(uint32_t now)
{
    if(!primary_ready || (uint32_t)(now-learn_poll)<200) return;
    learn_poll=now;
    unsigned want=0;
    for(unsigned i=0;i<FLEX_WIRE_SLOTS;++i) {
        const FlexWireSlot *s=&primary_chain.slots[i];
        unsigned k=FlexLearnKnob(s->category,s->model);
        if(k<FLEX_WIRE_KNOBS && s->knobs[k]) want|=1u<<i;
    }
    if(!want) return;
    unsigned done=ADSP_FlexLearnDone()&want;
    if(!done) return;
    FlexWireChain clean=primary_chain;
    for(unsigned i=0;i<FLEX_WIRE_SLOTS;++i) {
        if(!(done&(1u<<i))) continue;
        FlexWireSlot *s=&clean.slots[i];
        s->knobs[FlexLearnKnob(s->category,s->model)]=0;
        /* Reuse the live control path: this sends the falling edge without
         * reloading the chain, and is retried if its acknowledgement is lost. */
        if(FlexPrimaryLiveSlot(&clean,i)==FLEX_WIRE_OK) ++learn_generation[i];
    }
}

unsigned FlexPrimaryLearnUpdate(FlexWireChain *draft,uint16_t seen[FLEX_WIRE_SLOTS])
{
    unsigned updates=0;
    for(unsigned i=0;i<FLEX_WIRE_SLOTS;++i) {
        if(seen[i]==learn_generation[i]) continue;
        seen[i]=learn_generation[i];
        updates|=1u<<i;
        if(!draft || !primary_ready) continue;
        const FlexWireSlot *a=&primary_chain.slots[i];
        FlexWireSlot *s=&draft->slots[i];
        unsigned k=FlexLearnKnob(s->category,s->model);
        if(k<FLEX_WIRE_KNOBS && s->category==a->category && s->model==a->model && !a->knobs[k])
            s->knobs[k]=0;
    }
    return updates;
}

unsigned FlexPresetChangeValue(FlexWireSlot *s,unsigned k,int32_t value)
{
    if(k>=FlexQuickKnobCount(s)) return 0;
    unsigned lo=FlexPresetKnobMin(s,k), hi=FlexPresetParamMax(s,k);
    if(hi>UINT16_MAX) hi=UINT16_MAX;
    if(hi<lo) return 0;
    unsigned v=value<(int32_t)lo ? lo : (uint32_t)value>hi ? hi : (unsigned)value;
    if(v==s->knobs[k]) return 0;
    s->knobs[k]=v;
    for(unsigned j=0,n=FlexQuickKnobCount(s);j<n;++j) {
        unsigned limit=FlexPresetParamMax(s,j);
        if(s->knobs[j]>limit) s->knobs[j]=limit;
    }
    return 1;
}

uint8_t FlexPrimaryApplyQuick(const FlexWireChain *draft)
{
    if (!draft || !primary_ready) return FLEX_WIRE_UNSUPPORTED;
    if (sound_matches(draft)) {
        memcpy(primary_chain.quick,draft->quick,sizeof primary_chain.quick);
        return FLEX_WIRE_OK;
    }
    return FlexPresetApply(draft);
}

uint8_t FlexPrimarySaveCurrent(const FlexWireChain *draft)
{
    if(!FlexPrimaryDraftIsApplied(draft) || !FlexPrimaryCurrentWritable() || !valid(draft))
        return FLEX_WIRE_UNSUPPORTED;
    return FlexPrimaryWrite(GetBankNum(),draft);
}
#endif
