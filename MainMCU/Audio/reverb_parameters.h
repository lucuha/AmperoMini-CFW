/*
 * 声明混响效果的参数名称、范围和显示值查询接口。
 * Declares accessors for parameter names, ranges and display values for reverb effects.
 */

#ifndef __ALGORITHM_NAME_CONST_DATA_REVB_H
#define __ALGORITHM_NAME_CONST_DATA_REVB_H

#include "fsl_device_registers.h"
#include "algorithm.h"
#include "config.h"

#include "algorithmParaNameConstData.h"

const uint8_t *GetParaNameREVB(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint8_t GetPareNumREVB(uint16_t algorType, uint16_t algor);
uint8_t *GetParaValDisplayREVB(uint16_t algorType, uint16_t algor, uint8_t ParaNum, uint32_t val);
uint32_t GetParaMainValREVB(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint32_t GetParaMaxValREVB(uint16_t algorType, uint16_t algor, uint8_t ParaNum);

const uint8_t *GetAlgorNameREVB(uint16_t algorType, uint16_t algor);

#endif
