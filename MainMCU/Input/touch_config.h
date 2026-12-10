/*
 * 声明读写触摸配置选择标志的接口。
 * Declares functions to read and write the touch configuration selection flag.
 */

#ifndef __TOUCHCONFIG_H
#define __TOUCHCONFIG_H

#include "fsl_device_registers.h"
#include "config.h"

#include "w25q64_flexspi.h"

uint32_t GetTouchConfig(void);

void SetTouchConfig(uint32_t OldOrNew);

#endif
