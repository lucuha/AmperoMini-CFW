#ifndef AMPERO_FLEX_PRIMARY_STORE_H
#define AMPERO_FLEX_PRIMARY_STORE_H
#include "flexible_preset.h"
enum { FLEX_PRIMARY_ABSENT=0, FLEX_PRIMARY_FOUND=1, FLEX_PRIMARY_STORAGE_ERROR=2 };
unsigned FlexPrimaryRead(unsigned patch, FlexWireChain *out);
uint8_t FlexPrimaryWrite(unsigned patch,const FlexWireChain *chain);
unsigned FlexLibraryRead(unsigned memory,FlexWireChain *out);
uint8_t FlexLibraryWrite(unsigned memory,const FlexWireChain *chain);
#endif
