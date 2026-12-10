/*
 * 声明预设保存界面的状态回调和输入处理接口。
 * Declares state callbacks and input handling interfaces for the preset save screen.
 */

#ifndef __SAVE_WORK_H
#define __SAVE_WORK_H

#include "GUI.h"
#include "DIALOG.h"
#include "config.h"

#include "app_message.h"
#include "audio.h"
#include "FS_FunDef.h"
#ifndef NULL
	#define NULL 0
#endif

void SaveWork1ms(void);
void SaveWorkInit(void);
void SaveWorkDeInit(void);
uint32_t SaveWorkProcess(void * Message, uint8_t flag);

#endif
