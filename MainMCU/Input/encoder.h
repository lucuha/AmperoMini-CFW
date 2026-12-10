/*
 * 声明旋转编码器的初始化和扫描接口。
 * Declares initialization and scanning interfaces for the rotary encoders.
 */

#include "fsl_device_registers.h"
#include "fsl_gpio.h"
#include "config.h"
#include "app_message.h"
#include "fsl_iomuxc.h"

void Encoder_Init(void);
void Encoder_Scan(void);
