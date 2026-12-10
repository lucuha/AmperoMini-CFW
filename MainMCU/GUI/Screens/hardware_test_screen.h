/*
 * 声明硬件测试界面的状态回调和输入处理接口。
 * Declares state callbacks and input handling interfaces for the hardware test screen.
 */

#ifndef __MP100TEST_H
#define __MP100TEST_H

#include "GUI.h"
#include "DIALOG.h"
#include "config.h"

#include "app_message.h"

#include "algorithmParaNameConstData.h"
#include "board_gpio.h"
#include "touch_config.h"

#include "gt9xx_touch.h"
#include "ft6236U_rt.h"

#include "app_state_machine.h"

#ifndef NULL
	#define NULL 0
#endif

static void enter_normal_working(void);

void MP100Test1ms(void);
void MP100TestInit(void);
void MP100TestDeInit(void);
uint32_t MP100TestProcess(void * Message, uint8_t flag);

void SteMidiText(uint8_t *data, uint32_t Len);

#endif
