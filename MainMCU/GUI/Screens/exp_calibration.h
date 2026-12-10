/*
 * 声明表情踏板校准界面的状态回调和输入处理接口。
 * Declares state callbacks and input handling interfaces for the expression pedal calibration screen.
 */

#ifndef __EXP_CALIBRATION_H
#define __EXP_CALIBRATION_H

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

#include "GUI.h"
#include "DIALOG.h"
#include "stdint.h"

#ifndef NULL
	#define NULL 0
#endif

void EXP_Calibration1ms(void);
void EXP_CalibrationInit(void);
void EXP_CalibrationDeInit(void);
uint32_t EXP_CalibrationProcess(void * Message, uint8_t flag);

#endif
