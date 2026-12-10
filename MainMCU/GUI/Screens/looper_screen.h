/*
 * 声明循环录音界面的状态回调和输入处理接口。
 * Declares state callbacks and input handling interfaces for the looper screen.
 */

#ifndef __LOOP_WORK_H
#define __LOOP_WORK_H

#include "GUI.h"
#include "DIALOG.h"
#include "stdint.h"
#include "app_message.h"
#include "config.h"
#include "IMAGE.h"
#include "PROGBAR.h"
#include "app_state_machine.h"
#include "FS_FunDef.h"
#include "audio.h"

#include "GUI.h"
#include "DIALOG.h"
#include "config.h"

#include <stdio.h>

#include "algorithmParaNameConstData.h"

#ifndef NULL
	#define NULL 0
#endif

#define LOOPSTATE_OFF 		0
#define LOOPSTATE_REC 		1
#define LOOPSTATE_PLAY 		2
#define LOOPSTATE_SUP 		3
#define LOOPSTATE_STOP 		4
#define LOOPSTATE_CLEAR 	5

extern GUI_CONST_STORAGE GUI_FONT GUI_Fontmp100ENCNRegular30;
extern GUI_CONST_STORAGE GUI_FONT GUI_Fontmp100ENCNRegular34;
extern GUI_CONST_STORAGE GUI_BITMAP bm1_2spdpressed;
extern GUI_CONST_STORAGE GUI_BITMAP bm1_2spdunpressed;
extern GUI_CONST_STORAGE GUI_BITMAP bmcircle;
extern GUI_CONST_STORAGE GUI_BITMAP bmdiamonds;
extern GUI_CONST_STORAGE GUI_BITMAP bmplay;
extern GUI_CONST_STORAGE GUI_BITMAP bmstop;
extern GUI_CONST_STORAGE GUI_BITMAP bmrevpressed;
extern GUI_CONST_STORAGE GUI_BITMAP bmrevunpressed;

void LoopWork1ms(void);
void LoopWorkInit(void);
void LoopWorkDeInit(void);
uint32_t LoopWorkProcess(void * Message, uint8_t flag);
typedef void (*LOOPERFS_t)(void);
#endif
