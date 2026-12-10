/*
 * 声明效果参数查询、数值转换和显示格式接口。
 * Declares interfaces for effect parameter lookup, value conversion and display formatting.
 */

#ifndef __ALGORITHM_NAME_CONST_DATA_H
#define __ALGORITHM_NAME_CONST_DATA_H

#include "fsl_device_registers.h"
#include "algorithm.h"
#include "config.h"

#include "amp_parameters.h"
#include "delay_parameters.h"
#include "eq_parameters.h"
#include "fx1_parameters.h"
#include "fx2_parameters.h"
#include "fx3_mod_parameters.h"
#include "ir_cab_parameters.h"
#include "noise_reduction_parameters.h"
#include "reverb_parameters.h"

#include "assert_handler.h"

extern const uint8_t * Subdivision[];
const uint8_t *GetParaName(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint8_t GetPareNum(uint16_t algorType, uint16_t algor);
const uint8_t *GetParaValDisplay(uint16_t algorType, uint16_t algor, uint8_t ParaNum, uint32_t val);
uint32_t GetParaMainVal(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint32_t GetParaMaxVal(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
const uint8_t *GetAlgorName(uint16_t algorType, uint16_t algor);
const uint8_t *GetDrumName(uint16_t DrumType);
uint16_t MCUParaValToADSPParaVal(uint16_t algorType, 
								uint16_t algor, 
								uint8_t ParaNum, 
								uint16_t val);

uint8_t JudgeSync(uint16_t algorType, uint16_t algor);

void StrCopy(uint8_t *TargetStr, uint8_t* sourceStr);

void ValToStr1(uint32_t val, uint8_t *buff);
void ValToStr2(uint32_t val, uint8_t *buff);

void ValToStr3(uint32_t val, uint8_t *buff);
void ValToStr4(uint32_t val, uint8_t *buff);
void ValToStr5(uint32_t val, uint8_t *buff);

void ValToStr6(uint32_t val, uint8_t *buff);

void ValtoStr7(uint32_t val, uint8_t *buff);
void ValtoStr8(uint32_t val, uint8_t *buff);
void ValtoStr9(uint32_t val, uint8_t *buff);
void ValtoStr10(uint32_t val, uint8_t *buff);
void ValtoStr11(uint32_t val, uint8_t *buff);
void ValtoStr12(uint32_t val, uint8_t *buff);

void ValtoStr13(uint32_t val, uint8_t *buff);
void ValtoStr14(uint32_t val, uint8_t *buff);

void ValtoStr15(uint32_t val, uint8_t *buff);
void ValtoStr16(uint32_t val, uint8_t *buff);
void ValtoStr17(uint32_t val, uint8_t *buff);
void ValtoStr18(uint32_t val, uint8_t *buff);
void ValtoStr19(uint32_t val, uint8_t *buff);
void ValtoStr20(uint32_t val, uint8_t *buff);
void ValtoStr21(uint32_t val, uint8_t *buff);
void ValToStr22(uint32_t val, uint8_t *buff);
void ValtoStr23(uint32_t val, uint8_t *buff);
void ValtoStr24(uint32_t val, uint8_t *buff);
char *myitoa(int num, char *str, int radix);

uint8_t * get_argument_name(uint8_t argument_type, uint8_t num);

#endif
