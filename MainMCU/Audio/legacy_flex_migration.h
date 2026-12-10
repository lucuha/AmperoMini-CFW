#ifndef AMPERO_LEGACY_FLEX_MIGRATION_H
#define AMPERO_LEGACY_FLEX_MIGRATION_H
#include "config.h"
#include "flexible_preset.h"
uint8_t FlexPresetImportLegacy(const PresetPara_t *source, FlexWireChain *draft, uint16_t *omitted);
#endif
