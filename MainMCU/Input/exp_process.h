/*
 * 声明表情踏板事件处理和哇音开关控制接口。
 * Declares interfaces for expression pedal events and wah switching.
 */

#ifndef __EXP_PROCESS_H
#define __EXP_PROCESS_H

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

uint32_t EXP_Process(void * Message);
uint32_t Wah_ONOFF(void);

#endif
