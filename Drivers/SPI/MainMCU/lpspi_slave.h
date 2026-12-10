/*
 * 声明 MCU 侧 LPSPI 从机初始化、数据传输和空闲状态访问接口。
 * Declares initialization, data transfer and idle state access for the MCU LPSPI slave.
 */

#ifndef __LPSPI_SLAVE_H__
#define __LPSPI_SLAVE_H__

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "MIMXRT1052.h"
#include "fsl_lpspi_edma.h"

#include "fsl_lpspi.h"

typedef struct _spi_slave_handle
{
    LPSPI_Type          *devPort;
    uint32_t            baudRate;
    lpspi_which_pcs_t   whichPcs;
    lpspi_pin_config_t  pinCfg;
    uint32_t            PreemptPriority;
    uint32_t            SubPriority;
    uint32_t            pcsFlag;
    uint32_t            dmaReqSrcRx;
    uint32_t            dmaReqSrcTx;
    uint32_t            dmaChannelRx;
    uint32_t            dmaChannelTx;
    void                (*callback)(LPSPI_Type *base, lpspi_slave_edma_handle_t *handle, status_t status, void *userData);
    edma_handle_t       RxRegToRxDataHandle;
    edma_handle_t       TxDataToTxRegHandle;
    lpspi_slave_edma_handle_t *g_s_edma_handle;
    bool                rxEnd;
} spi_slave_handle_t;

void SPI_SlaveInit(spi_slave_handle_t *handle);
void SPI_SlaveReceiveData(spi_slave_handle_t *handle, uint8_t *buf, uint32_t size);
void SPI_SlaveTransferData(spi_slave_handle_t *handle, uint8_t *txBuf, uint8_t *rxBuf, uint32_t size);
bool SPI_SlaveIdleStateGet(spi_slave_handle_t *handle);
void SPI_SlaveIdleStateSet(spi_slave_handle_t *handle, bool idle);
#endif
