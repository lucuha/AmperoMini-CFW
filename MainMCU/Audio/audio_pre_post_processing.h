/*
 * 声明 MCU 音频前级和后级滤波器的初始化与处理接口。
 * Declares initialization and processing interfaces for the MCU audio prefilters and postfilters.
 */

#include "fsl_device_registers.h"
#include "fsl_gpio.h"
#include "fsl_flexspi.h"
#include "fsl_iomuxc.h"
#include "config.h"

#define RCPUNIT     (3.2840720e-7f)
#define UNIT		(3045000.f)

void preProcessInit(void);
void postProcessInit(void);
void preProcess(float *data, uint16_t frameSize);
void postProcess(float *data, uint16_t frameSize);
