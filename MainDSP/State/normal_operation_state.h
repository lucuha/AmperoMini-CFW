/*
 * 声明 DSP 正常工作状态的进入、退出及事件回调。
 * Declares entry, exit and event callbacks for the normal DSP operating state.
 */

#ifndef __NORMAL_WORKING_H
#define __NORMAL_WORKING_H

#include "stdint.h"
#include "app_message.h"
#include "config.h"
#include "app_state_machine.h"
#ifndef NULL
	#define NULL 0
#endif

void NormalWorking1ms(void);
void NormalWorkingInit(void);
void NormalWorkingDeInit(void);
uint32_t NormalWorkingProcess(void * Message, uint8_t flag);

#endif
