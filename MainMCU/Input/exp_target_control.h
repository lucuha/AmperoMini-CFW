/*
 * 声明表情踏板位置到预设参数的映射接口。
 * Declares interfaces for mapping expression pedal positions to preset parameters.
 */

#ifndef __EXP_TARGET_CONTROL_H
#define __EXP_TARGET_CONTROL_H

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

void EXPProcess(uint16_t AD_Val, uint16_t EXP_Num);

uint16_t ParaOfPedalSetInPreset(uint16_t AD_Val, uint16_t *PedalPara, uint16_t *ADSPPara);

#endif
