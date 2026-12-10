/*
 * 声明单脚踏与组合脚踏动作的分派入口和自定义控制处理接口。
 * Declares the dispatchers for individual and combined footswitch actions and the assignable control handler.
 */

#ifndef __FS_FUN_DEF_H
#define __FS_FUN_DEF_H

#include "fsl_device_registers.h"
#include "config.h"
#include "app_message.h"
#include "adc_sampling.h"
#include "GUI.h"
#include "fsl_debug_console.h"
#include "w25q64_flexspi.h"
#include "ft6236U_rt.h"
#include "time.h" 
#include "app_state_machine.h"
#include "audio.h"

typedef void (*FS_t)(uint16_t Flag, uint32_t tick);

extern FS_t FS1_Fun_Click[FS_MAX_FUN];

void CTRL_FUNC(uint16_t index);

void FS_FUN_Proces(uint16_t HoldFlag, uint16_t FS_Num, uint32_t tick);

void FS_L_R_FUN_Proces(uint16_t HoldFlag, uint16_t FS_Num, uint32_t tick);
#endif
