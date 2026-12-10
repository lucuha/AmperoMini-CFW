#include "legacy_flex_migration.h"

uint8_t FlexPresetImportLegacy(const PresetPara_t *source, FlexWireChain *draft, uint16_t *omitted)
{
    if (!source || !draft) return FLEX_WIRE_UNSUPPORTED;
    FlexWireChain tmp={0};
    FlexPresetInit(&tmp,0);
    unsigned seen=0;
    uint16_t skipped=0;
    for (unsigned c=0;c<FLEX_WIRE_SLOTS;c++) {
        unsigned i=source->AlgorProcessSequence[c], model=source->LoadAlgorNum[c];
        unsigned on=source->AlgorOFFON[c];
        if (i>=FLEX_WIRE_SLOTS || (seen&(1u<<i)) || on>1) return FLEX_WIRE_UNSUPPORTED;
        seen|=1u<<i;
        /* The legacy loader normalizes the CAB FileNum to the decoded model.
         * FileNum can also contain a SoundClone selector, so never trust it. */
        FlexWireSlot *slot=&tmp.slots[i];
        if (FlexPresetSetModel(slot,c,model)!=FLEX_WIRE_OK) {
            if (on) skipped|=1u<<c;
            continue;
        }
        slot->on=on;
        for(unsigned k=0;k<ALGOR_PARA_NUM;k++) slot->knobs[k]=source->AlgorPresetPara[c][k];
        for(unsigned k=0;k<ALGOR_PARA_NUM;k++) {
            unsigned max=FlexPresetParamMax(slot,k);
            if (slot->knobs[k]>max) slot->knobs[k]=max;
        }
    }
#ifdef AMPERO_FLEX_PRIMARY
    for (unsigned q=0;q<FLEX_QUICK_COUNT;++q) {
        unsigned c=source->QuickAccessKnobTargetMode[q];
        unsigned k=source->QuickAccessKnobTargetAlgorParaNum[q];
        if(c>=FLEX_WIRE_SLOTS) continue;
        unsigned i=source->AlgorProcessSequence[c];
        const FlexWireSlot *s=&tmp.slots[i];
        if(s->category==c && k<FlexQuickKnobCount(s))
            tmp.quick[q]=(FlexQuick){i+1,c,s->model,k};
    }
#endif
    *draft=tmp;
    if (omitted) *omitted=skipped;
    return FLEX_WIRE_OK;
}
