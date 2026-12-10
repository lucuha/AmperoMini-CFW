/*
 * 声明开机界面的状态回调和输入处理接口。
 * Declares state callbacks and input handling interfaces for the startup screen.
 */

#ifndef __POWER_ON_H
#define __POWER_ON_H

#include "GUI.h"
#include "DIALOG.h"
#include "config.h"

#include "DIALOG.h"
#include "audio.h"
#include "app_message.h"

#ifndef NULL
	#define NULL 0
#endif

void PowerOn1ms(void);
void PowerOnInit(void);
void PowerOnDeInit(void);
uint32_t PowerOnProcess(void * Message, uint8_t flag);

#endif
