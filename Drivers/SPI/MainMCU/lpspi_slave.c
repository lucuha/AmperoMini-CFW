/*
 * 配置 MCU 的 LPSPI 从机，执行接收与双向传输并记录传输状态。
 * Configures the MCU LPSPI slave, performs receive and full-duplex transfers and tracks transfer status.
 */

#include "fsl_device_registers.h"
#include "fsl_dmamux.h"
#include "fsl_common.h"
#include "lpspi_slave.h"
#include "SpiAudio.h"
#include "fsl_iomuxc.h"
#if ((defined FSL_FEATURE_SOC_INTMUX_COUNT) && (FSL_FEATURE_SOC_INTMUX_COUNT))
#include "fsl_intmux.h"
#endif
#define LPSPI_SLAVE_DMA_MUX_BASE          (DMAMUX)
#define LPSPI_SLAVE_DMA_BASE              (DMA0)

void LPSPIGPIO_INIT(void) {
	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B0_00_LPSPI3_SCK, 0U); 
	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B0_01_LPSPI3_SDO, 0U); 
	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B0_02_LPSPI3_SDI, 0U); 
	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B0_03_LPSPI3_PCS0, 0U); 

	IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B0_02_LPSPI3_SDI, 0x10C9u);
}

void SPI_SlaveInit(spi_slave_handle_t *handle)
{
    lpspi_slave_config_t slaveConfig;
	LPSPIGPIO_INIT();
#if defined(FSL_FEATURE_SOC_DMAMUX_COUNT) && FSL_FEATURE_SOC_DMAMUX_COUNT

    DMAMUX_SetSource(LPSPI_SLAVE_DMA_MUX_BASE, handle->dmaChannelRx,
                     handle->dmaReqSrcRx);
    DMAMUX_EnableChannel(LPSPI_SLAVE_DMA_MUX_BASE, handle->dmaChannelRx);

    DMAMUX_SetSource(LPSPI_SLAVE_DMA_MUX_BASE, handle->dmaChannelTx,
                     handle->dmaReqSrcTx);
    DMAMUX_EnableChannel(LPSPI_SLAVE_DMA_MUX_BASE, handle->dmaChannelTx);
#endif

    LPSPI_SlaveGetDefaultConfig(&slaveConfig);
    slaveConfig.bitsPerFrame = 8;
    slaveConfig.cpol = kLPSPI_ClockPolarityActiveHigh;
    slaveConfig.cpha = kLPSPI_ClockPhaseSecondEdge;
    slaveConfig.whichPcs = handle->whichPcs;
    slaveConfig.pinCfg = handle->pinCfg;

    LPSPI_SlaveInit(handle->devPort, &slaveConfig);

    memset(&(handle->RxRegToRxDataHandle), 0, sizeof(handle->RxRegToRxDataHandle));
    memset(&(handle->TxDataToTxRegHandle), 0, sizeof(handle->TxDataToTxRegHandle));

    EDMA_CreateHandle(&(handle->RxRegToRxDataHandle), LPSPI_SLAVE_DMA_BASE,
                      handle->dmaChannelRx);
    EDMA_CreateHandle(&(handle->TxDataToTxRegHandle), LPSPI_SLAVE_DMA_BASE,
                      handle->dmaChannelTx);
#if defined(FSL_FEATURE_EDMA_HAS_CHANNEL_MUX) && FSL_FEATURE_EDMA_HAS_CHANNEL_MUX
    EDMA_SetChannelMux(LPSPI_SLAVE_DMA_BASE, LPSPI_SLAVE_DMA_TX_CHANNEL,
                       DEMO_LPSPI_TRANSMIT_EDMA_CHANNEL);
    EDMA_SetChannelMux(LPSPI_SLAVE_DMA_BASE, LPSPI_SLAVE_DMA_RX_CHANNEL,
                       DEMO_LPSPI_RECEIVE_EDMA_CHANNEL);
#endif

	NVIC_SetPriority( (IRQn_Type)(handle->dmaChannelRx%16),  
                        NVIC_EncodePriority(__NVIC_GetPriorityGrouping(), handle->PreemptPriority, handle->SubPriority) );

    LPSPI_SlaveTransferCreateHandleEDMA(handle->devPort, handle->g_s_edma_handle, handle->callback, handle,
                                        &handle->RxRegToRxDataHandle, &handle->TxDataToTxRegHandle);
}

void SPI_SlaveReceiveData(spi_slave_handle_t *handle, uint8_t *buf, uint32_t size)
{
    lpspi_transfer_t slaveXfer;

    slaveXfer.txData      = NULL;
    slaveXfer.rxData      = buf;
    slaveXfer.dataSize    = size;
    slaveXfer.configFlags = handle->pcsFlag | kLPSPI_SlaveByteSwap;

    handle->rxEnd = false;
    LPSPI_SlaveTransferEDMA(handle->devPort, handle->g_s_edma_handle, &slaveXfer);
}

void SPI_SlaveTransferData(spi_slave_handle_t *handle, uint8_t *txBuf, uint8_t *rxBuf, uint32_t size)
{
    lpspi_transfer_t slaveXfer;

    slaveXfer.txData      = txBuf;
    slaveXfer.rxData      = rxBuf;
    slaveXfer.dataSize    = size;
    slaveXfer.configFlags = handle->pcsFlag | kLPSPI_SlaveByteSwap;

    handle->rxEnd = false;

    LPSPI_SlaveTransferEDMA(handle->devPort, handle->g_s_edma_handle, &slaveXfer);
}

bool SPI_SlaveIdleStateGet(spi_slave_handle_t *handle)
{
    return handle->rxEnd;
}

void SPI_SlaveIdleStateSet(spi_slave_handle_t *handle, bool idle)
{
    handle->rxEnd = idle;
}
