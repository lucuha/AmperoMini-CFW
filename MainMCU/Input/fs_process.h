/*
 * 声明脚踏开关事件处理接口。
 * Declares the footswitch event handling interface.
 */

#ifndef __FS_PROCESS_H
#define __FS_PROCESS_H

#include "fsl_device_registers.h"
#include "fsl_gpio.h"
#include "config.h"
#include "app_message.h"

#include "GUI.h"
#include "DIALOG.h"
#include "stdint.h"

#include "exp_target_control.h"
#include "app_state_machine.h"
#include "FS_FunDef.h"
#include "audio.h"

uint32_t FS_Process(void * Message);

#endif
