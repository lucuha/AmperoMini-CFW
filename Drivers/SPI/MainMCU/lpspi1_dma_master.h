/*
 * 声明 MCU 侧 LPSPI1 主机的 DMA 初始化、数据传输和中断处理接口。
 * Declares DMA initialization, data transfers and interrupt handling for the MCU LPSPI1 master.
 */

#ifndef __MP100_LPSPI_DMA_H
#define __MP100_LPSPI_DMA_H

#include "fsl_device_registers.h"
#include "fsl_gpio.h"
#include "fsl_lpspi.h"
#include "fsl_iomuxc.h"

#include "fsl_lpspi_edma.h"
#include "fsl_dmamux.h"

#include "config.h"

void MP100LpspiDMAInit(void);
uint8_t SendData(uint8_t *data, uint32_t len, uint8_t flag);
uint8_t ReceiveData(uint8_t *data, uint32_t len, uint8_t flag);

void SendIsrProcess(void);

void ReceiveIsrProcess(void);

#endif
