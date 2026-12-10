/*
 * 声明按效果模块、算法和参数编号查询默认值的接口。
 * Declares the lookup interface for defaults by effect module, algorithm and parameter number.
 */

#ifndef __ParaDefaultValue_h__
#define __ParaDefaultValue_h__

#include "fsl_device_registers.h"
#include "algorithm.h"
#include "config.h"
#include "assert_handler.h"

uint16_t GetParaDefaultValue(uint16_t algorType, uint16_t algor, uint8_t ParaNum);

#endif
