/*
 * 声明 DSP 侧 LPSPI 主机初始化、数据传输和空闲状态访问接口。
 * Declares initialization, data transfer and idle state access for the DSP LPSPI master.
 */

#ifndef __LPSPI_MASTER_H__
#define __LPSPI_MASTER_H__

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "MIMXRT1052.h"
#include "fsl_lpspi_edma.h"

#include "fsl_lpspi.h"

typedef struct _spi_master_handle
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
    void                (*callback)(LPSPI_Type *base, lpspi_master_edma_handle_t *handle, status_t status, void *userData);
    edma_handle_t       RxRegToRxDataHandle;
    edma_handle_t       TxDataToTxRegHandle;
    lpspi_master_edma_handle_t *g_m_edma_handle;
    bool                txEnd;
} spi_master_handle_t;

void SPI_MasterInit(spi_master_handle_t *handle);
void SPI_MasterSendData(spi_master_handle_t *handle , uint8_t *buf, uint32_t size);
void SPI_MasterTransferData(spi_master_handle_t *handle, uint8_t *txBuf, uint8_t *rxBuf, uint32_t size);
bool SPI_MasterIdleStateGet(spi_master_handle_t *handle);
void SPI_MasterIdleStateSet(spi_master_handle_t *handle, bool idle);

#endif
