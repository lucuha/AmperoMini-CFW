/*
 * 声明鼓机界面的状态回调和输入处理接口。
 * Declares state callbacks and input handling interfaces for the drum machine screen.
 */

#ifndef __DRUM_WORK_H
#define __DRUM_WORK_H

#include "GUI.h"
#include "DIALOG.h"
#include "stdint.h"
#include "app_message.h"
#include "audio.h"
#include "algorithmParaNameConstData.h"
#include "app_state_machine.h"
#include "fs_process.h"
#include "screen_touch_input.h"
#ifndef NULL
	#define NULL 0
#endif

void DrumWork1ms(void);
void DrumWorkInit(void);
void DrumWorkDeInit(void);
uint32_t DrumWorkProcess(void * Message, uint8_t flag);
uint8_t Str34(uint32_t val, uint8_t *buff);

#endif
