/*
 * 声明降噪效果的参数名称、范围和显示值查询接口。
 * Declares accessors for parameter names, ranges and display values for noise reduction effects.
 */

#ifndef __ALGORITHM_NAME_CONST_DATA_NR_H
#define __ALGORITHM_NAME_CONST_DATA_NR_H

#include "fsl_device_registers.h"
#include "algorithm.h"
#include "config.h"

#include "algorithmParaNameConstData.h"

const uint8_t *GetParaNameNR(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint8_t GetPareNumNR(uint16_t algorType, uint16_t algor);
uint8_t *GetParaValDisplayNR(uint16_t algorType, uint16_t algor, uint8_t ParaNum, uint32_t val);
uint32_t GetParaMainValNR(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint32_t GetParaMaxValNR(uint16_t algorType, uint16_t algor, uint8_t ParaNum);

const uint8_t *GetAlgorNameNR(uint16_t algorType, uint16_t algor);

#endif
