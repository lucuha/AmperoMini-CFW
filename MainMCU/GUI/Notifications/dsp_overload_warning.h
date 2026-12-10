/*
 * 声明 DSP 过载警告的状态访问和界面更新接口。
 * Declares the status and display update interfaces for DSP overload warnings.
 */

#ifndef __RESOURCES_WARNING_H
#define __RESOURCES_WARNING_H

#include "fsl_device_registers.h"
#include "config.h"
#include "audio.h"
#include "DIALOG.h"

void ResourcesWarning1ms(void);
void ResourcesWarningProcess(void);

void SetWarningFlag(void);

uint8_t GetResourcesWarning(WM_HWIN *Warning);

#endif
