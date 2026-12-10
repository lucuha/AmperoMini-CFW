#ifndef AMPERO_FLEXIBLE_PRESET_SCREEN_H
#define AMPERO_FLEXIBLE_PRESET_SCREEN_H

#include "WM.h"
#include <stdint.h>

void FlexScreenStyleButton(WM_HWIN button);
void FlexScreenOpen(void);
#ifdef AMPERO_FLEX_PRIMARY
void FlexScreenRequestHome(unsigned control,int bind);
int FlexScreenTouch(int x,int y,int pressed,uint32_t now);
void FlexScreenTick(uint32_t now);
#endif
void FlexScreenClose(void);
int FlexScreenIsOpen(void);

#endif
