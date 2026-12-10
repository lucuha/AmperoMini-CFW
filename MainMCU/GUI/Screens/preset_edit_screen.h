/*
 * 声明预设编辑界面的状态回调和输入处理接口。
 * Declares state callbacks and input handling interfaces for the preset editor screen.
 */

#ifndef __EDAT_WORK_H
#define __EDAT_WORK_H

#include "GUI.h"
#include "DIALOG.h"
#include "config.h"

#include "app_message.h"
#include "audio.h"
#include "algorithmParaNameConstData.h"
#include "FS_FunDef.h"
#include "PROGBAR.h"
#ifndef NULL
	#define NULL 0
#endif

#include <stddef.h>
#include "BUTTON.h"
#include "fs_process.h"
#include "drum_screen.h"

enum EDIT_BUTTON{
	BACK_BUTTON = 0,
	SAVE_BUTTON,
	MODULE_BUTTON1,
	MODULE_BUTTON2,
	MODULE_BUTTON3,
	MODULE_BUTTON4,
	MODULE_BUTTON5,
	MODULE_BUTTON6,
	MODULE_BUTTON7,
	MODULE_BUTTON8,
	MODULE_BUTTON9,
	TEMPO_VOLUME_BUTTON,
	TEMPO_BUTTON,
	VOLUME_EXP_POSITION,
	VOLUME_BUTTON,
};

void EdatWork1ms(void);
void EdatWorkInit(void);
void EdatWorkDeInit(void);
uint32_t EdatWorkProcess(void * Message, uint8_t flag);

#endif
