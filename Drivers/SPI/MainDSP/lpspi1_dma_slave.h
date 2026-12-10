/*
 * 声明 DSP 侧 LPSPI1 从机的 DMA 收发、初始化和复位接口。
 * Declares DMA transmit and receive, initialization and reset functions for the DSP LPSPI1 slave.
 */

#ifndef __MP100_LPSPI_DMA_SLAVE_H
#define __MP100_LPSPI_DMA_SLAVE_H

#include "fsl_device_registers.h"
#include "fsl_gpio.h"
#include "fsl_lpspi.h"
#include "fsl_iomuxc.h"

#include "fsl_lpspi_edma.h"
#include "fsl_dmamux.h"

#include "config.h"

#define SPI_DATA_PACK_LEN	96

void MP100LpspiSlaveDMAInit(void);
void MP100LpspiSlaveReset(void);

uint32_t SlaveReceiveData(uint8_t *Rxdata, uint32_t len);

uint8_t SlaveSendData(uint8_t *Txdata, uint32_t len);

void CompleteIsrProcess(void);

#endif
