/*
 * 声明全局设置界面的状态回调和输入处理接口。
 * Declares state callbacks and input handling interfaces for the global settings screen.
 */

#ifndef __GLOBAL_WORK_H
#define __GLOBAL_WORK_H

#include "GUI.h"
#include "DIALOG.h"
#include "stdint.h"
#include "app_message.h"
#include "audio.h"
#include "PROGBAR.h"
#include "FS_FunDef.h"
#include "config.h"
#include "IMAGE.h"
#ifndef NULL
	#define NULL 0
#endif

#include "app_state_machine.h"
#include "fs_process.h"
#include "exp_process.h"

void GlobalWork1ms(void);
void GlobalWorkInit(void);
void GlobalWorkDeInit(void);
uint32_t GlobalWorkProcess(void * Message, uint8_t flag);

#endif
