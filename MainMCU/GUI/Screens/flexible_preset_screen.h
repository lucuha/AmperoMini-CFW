#ifndef AMPERO_FLEXIBLE_PRESET_SCREEN_H
#define AMPERO_FLEXIBLE_PRESET_SCREEN_H

#include "WM.h"
#include <stdint.h>
#include "flexible_wire.h"

void FlexScreenStyleButton(WM_HWIN button);
void FlexScreenModelLabel(const FlexWireSlot *s,char *out,unsigned cap);
void FlexScreenOpen(void);
#ifdef AMPERO_FLEX_PRIMARY
void FlexScreenRequestHome(unsigned control,int bind);
int FlexScreenTouch(int x,int y,int pressed,uint32_t now);
void FlexScreenTick(uint32_t now);
#endif
void FlexScreenClose(void);
int FlexScreenIsOpen(void);

#endif
