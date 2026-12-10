/*
 * 声明锁屏界面的状态回调和输入处理接口。
 * Declares state callbacks and input handling interfaces for the lock screen.
 */

#ifndef __LOCKED_H
#define __LOCKED_H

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
extern WM_HWIN LOCKED;

void Locked1ms(void);
void LockedInit(void);
void LockedDeInit(void);
uint32_t LockedProcess(void * Message, uint8_t flag);

#endif
