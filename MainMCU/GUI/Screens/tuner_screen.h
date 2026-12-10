/*
 * 声明调音器界面的状态回调和输入处理接口。
 * Declares state callbacks and input handling interfaces for the tuner screen.
 */

#ifndef __TUNER_WORK_H
#define __TUNER_WORK_H

#include "GUI.h"
#include "DIALOG.h"
#include "stdint.h"
#include "app_message.h"
#include "audio.h"
#include "app_state_machine.h"
#ifndef NULL
	#define NULL 0
#endif

void TunerWork1ms(void);
void TunerWorkInit(void);
void TunerWorkDeInit(void);
uint32_t TunerWorkProcess(void * Message, uint8_t flag);

#endif
