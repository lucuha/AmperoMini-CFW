/*
 * 声明延迟效果的参数名称、范围和显示值查询接口。
 * Declares accessors for parameter names, ranges and display values for delay effects.
 */

#ifndef __ALGORITHM_NAME_CONST_DATA_DLY_H
#define __ALGORITHM_NAME_CONST_DATA_DLY_H

#include "fsl_device_registers.h"
#include "algorithm.h"
#include "config.h"

#include "algorithmParaNameConstData.h"

const uint8_t *GetParaNameDLY(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint8_t GetPareNumDLY(uint16_t algorType, uint16_t algor);
uint8_t *GetParaValDisplayDLY(uint16_t algorType, uint16_t algor, uint8_t ParaNum, uint32_t val);
uint32_t GetParaMainValDLY(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint32_t GetParaMaxValDLY(uint16_t algorType, uint16_t algor, uint8_t ParaNum);

const uint8_t *GetAlgorNameDLY(uint16_t algorType, uint16_t algor);

#endif
