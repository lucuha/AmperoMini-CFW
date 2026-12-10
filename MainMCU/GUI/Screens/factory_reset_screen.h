/*
 * 声明恢复出厂设置界面的状态回调和输入处理接口。
 * Declares state callbacks and input handling interfaces for the factory reset screen.
 */

#ifndef __FACTORY_RESET_H
#define __FACTORY_RESET_H

#include "GUI.h"
#include "DIALOG.h"
#include "stdint.h"

#include"config.h"

#include "DIALOG.h"
#include "app_message.h"

#include "IMAGE.h"
#include "PROGBAR.h"
#include "FS_FunDef.h"

#ifndef NULL
	#define NULL 0
#endif

extern WM_HWIN hWin_FacRes;

void FactoryReset1ms(void);
void FactoryResetInit(void);
void FactoryResetDeInit(void);
uint32_t FactoryResetProcess(void * Message, uint8_t flag);

#endif
