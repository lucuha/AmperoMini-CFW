/*
 * 声明查询算法节拍同步参数及其取值上限的接口。
 * Declares the interface for querying an algorithm's tempo-synchronized parameters and their value limits.
 */

#ifndef __SYNCTAB_H
#define __SYNCTAB_H

#include "fsl_device_registers.h"
#include "algorithm.h"
#include "config.h"
#include "assert_handler.h"

uint8_t JudgeSyncProc(uint16_t algorType, uint16_t algor, uint16_t *SyncFlag);

#endif
