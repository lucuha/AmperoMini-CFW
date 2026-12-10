/*
 * 声明控制与表情踏板设置界面的状态回调和输入处理接口。
 * Declares state callbacks and input handling interfaces for the controller and expression pedal settings screen.
 */

#ifndef __CTRL_EXP_SET_H
#define __CTRL_EXP_SET_H

#include "GUI.h"
#include "DIALOG.h"
#include "stdint.h"

#include "config.h"

#include "DIALOG.h"
#include "stdint.h"
#include "app_message.h"

#include "IMAGE.h"
#include "PROGBAR.h"
#include "FS_FunDef.h"

#ifndef NULL
	#define NULL 0
#endif

#include "fs_process.h"

void CTRL_EXP_Set1ms(void);
void CTRL_EXP_SetInit(void);
void CTRL_EXP_SetDeInit(void);
uint32_t CTRL_EXP_SetProcess(void * Message, uint8_t flag);

#endif
