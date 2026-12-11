#ifndef AMPERO_FLEXIBLE_PRESET_H
#define AMPERO_FLEXIBLE_PRESET_H
#include "flexible_wire.h"

enum { FLEX_LEGACY_MEMORY_COUNT = 8, FLEX_PRESET_COUNT = 64 };
unsigned FlexPresetModelCount(unsigned category);
unsigned FlexPresetKnobCount(const FlexWireSlot *slot);
const char *FlexPresetKnobName(const FlexWireSlot *slot,unsigned knob);
unsigned FlexPresetKnobMin(const FlexWireSlot *slot,unsigned knob);
int FlexPresetModelAvailable(unsigned category, unsigned model);
uint8_t FlexPresetSetModel(FlexWireSlot *slot, unsigned category, unsigned model);
uint32_t FlexPresetParamMax(const FlexWireSlot *slot, unsigned knob);
void FlexPresetInit(FlexWireChain *draft, unsigned example);
uint8_t FlexPresetLoad(unsigned index, FlexWireChain *out);
uint8_t FlexPresetSave(unsigned index, const FlexWireChain *draft);
uint8_t FlexPresetApply(const FlexWireChain *draft);
uint8_t FlexPresetExit(void);
#ifdef AMPERO_FLEX_PRIMARY
void FlexPrimaryPollLearn(uint32_t now);
uint8_t FlexPrimaryRunCtrl(unsigned control);
uint8_t FlexPrimarySetAssignments(const FlexAssignments *assign);
void FlexPrimaryExpressionQueue(unsigned position);
void FlexPrimaryExpressionPoll(uint32_t now);
void FlexPrimaryExpressionReset(void);
void FlexAssignmentsSlotChanged(FlexAssignments *a,unsigned from,unsigned to);
int FlexIsExpressionKnob(const FlexWireSlot *s,unsigned knob);
unsigned FlexPrimaryLearnUpdate(FlexWireChain *draft,uint16_t seen[FLEX_WIRE_SLOTS]);
uint8_t FlexPrimaryGetDraft(FlexWireChain *out);
unsigned FlexQuickKnobCount(const FlexWireSlot *slot);
int FlexQuickResolve(const FlexWireChain *chain,unsigned control,unsigned *slot,unsigned *knob);
int FlexPrimaryLiveTarget(const FlexWireChain *draft,unsigned slot);
uint8_t FlexPrimaryLiveSlot(const FlexWireChain *draft,unsigned slot);
unsigned FlexPresetChangeValue(FlexWireSlot *s,unsigned knob,int32_t value);
uint8_t FlexPrimaryApplyQuick(const FlexWireChain *draft);
int FlexPrimaryDraftIsApplied(const FlexWireChain *draft);
uint8_t FlexPrimarySaveCurrent(const FlexWireChain *draft);
uint16_t FlexPrimaryOmissions(void);
int FlexPrimaryCurrentWritable(void);
#endif
/* Called by the legacy GetPara only inside a scoped metadata query. */
int FlexPresetQueryValue(unsigned c, unsigned m, unsigned k, uint16_t *v);
#endif
