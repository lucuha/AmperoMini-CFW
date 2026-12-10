/*
 * 声明界面共用的触摸状态转换和快调控件输入接口。
 * Declares shared touch state conversion and quick adjustment input interfaces.
 */

#ifndef __COMMONPROCESS_H
#define __COMMONPROCESS_H

#include "GUI.h"
#include "DIALOG.h"
#include "stdint.h"
#include "app_message.h"
#include "config.h"
#include "IMAGE.h"
#include "PROGBAR.h"
#include "exp_target_control.h"
#include "app_state_machine.h"
#include "FS_FunDef.h"
#include "audio.h"
#include "fs_process.h"
#include "exp_process.h"
#ifndef NULL
	#define NULL 0
#endif

typedef struct {
  int curPlaceX;
  int leftPointX;
  uint16_t touchLength;
  uint16_t curValue;
  uint16_t maxSetValue;
  uint16_t minSetValue;
} TouchClickMessage;

void TouchTypeProcess(void *Message, GUI_PID_STATE *touchState);
uint8_t  CommonTouchUserFunc(const GUI_PID_STATE * pState, WM_HWIN *hWinWork, const uint16_t (*RectXY)[4], uint8_t offset);
uint16_t TouchClickChangeQAKvalueFunc(TouchClickMessage touchClickMsg);

#endif
