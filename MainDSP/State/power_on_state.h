/*
 * 声明 DSP 开机状态的进入、退出及事件回调。
 * Declares entry, exit and event callbacks for the DSP startup state.
 */

#ifndef __POWER_ON_H
#define __POWER_ON_H

#include "config.h"

#include "app_message.h"

#include "lpspi1_dma_slave.h"

#ifndef NULL
	#define NULL 0
#endif

void PowerOn1ms(void);
void PowerOnInit(void);
void PowerOnDeInit(void);
uint32_t PowerOnProcess(void * Message, uint8_t flag);

#endif
