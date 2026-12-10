/*
 * 配置 DSP 的 LPSPI 主机，执行发送与双向传输并记录传输状态。
 * Configures the DSP LPSPI master, performs transmit and full-duplex transfers and tracks transfer status.
 */

#include "fsl_device_registers.h"
#include "fsl_dmamux.h"
#include "lpspi_master.h"
#include "spi_audio_master.h"
#include "fsl_iomuxc.h"

#define LPSPI_MASTER_DMA_MUX_BASE          (DMAMUX)
#define LPSPI_MASTER_DMA_BASE              (DMA0)

#define LPSPI_MASTER_CLK_FREQ (CLOCK_GetFreq(kCLOCK_SysPllClk) / (LPSPI_CLOCK_SOURCE_DIVIDER + 1U))

void LPSPIGPIO_INIT(void) {
  CLOCK_EnableClock(kCLOCK_Iomuxc);           

	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B0_00_LPSPI3_SCK, 0U); 
	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B0_01_LPSPI3_SDO, 0U); 
	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B0_02_LPSPI3_SDI, 0U); 
	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B0_03_LPSPI3_PCS0, 0U);
}

void SPI_MasterInit(spi_master_handle_t *handle)
{
    uint32_t srcClock_Hz;

    lpspi_master_config_t masterConfig;
    edma_config_t userConfig;

    LPSPIGPIO_INIT();
#if defined(FSL_FEATURE_SOC_DMAMUX_COUNT) && FSL_FEATURE_SOC_DMAMUX_COUNT
    DMAMUX_Init(LPSPI_MASTER_DMA_MUX_BASE);

    DMAMUX_SetSource(LPSPI_MASTER_DMA_MUX_BASE, handle->dmaChannelRx,
                     handle->dmaReqSrcRx);
    DMAMUX_EnableChannel(LPSPI_MASTER_DMA_MUX_BASE, handle->dmaChannelRx);

    DMAMUX_SetSource(LPSPI_MASTER_DMA_MUX_BASE, handle->dmaChannelTx,
                     handle->dmaReqSrcTx);
    DMAMUX_EnableChannel(LPSPI_MASTER_DMA_MUX_BASE, handle->dmaChannelTx);
#endif
     EDMA_GetDefaultConfig(&userConfig);
	 userConfig.enableRoundRobinArbitration = false;
     userConfig.enableHaltOnError = false;
     userConfig.enableContinuousLinkMode = false;
     userConfig.enableDebugMode = true;
     EDMA_Init(LPSPI_MASTER_DMA_BASE, &userConfig);

    LPSPI_MasterGetDefaultConfig(&masterConfig);
    masterConfig.baudRate = handle->baudRate;
    masterConfig.bitsPerFrame = 8;
    masterConfig.cpol = kLPSPI_ClockPolarityActiveHigh;
    masterConfig.cpha = kLPSPI_ClockPhaseSecondEdge;
    masterConfig.whichPcs = handle->whichPcs;
    masterConfig.pinCfg = handle->pinCfg;
    masterConfig.pcsToSckDelayInNanoSec = 100;
    masterConfig.lastSckToPcsDelayInNanoSec = 100;
    masterConfig.betweenTransferDelayInNanoSec = 100;

    srcClock_Hz = CLOCK_GetFreq(kCLOCK_SysPllClk) / (4 + 1U);
    LPSPI_MasterInit(handle->devPort, &masterConfig, srcClock_Hz);

    memset(&handle->RxRegToRxDataHandle, 0, sizeof(handle->RxRegToRxDataHandle));
    memset(&handle->TxDataToTxRegHandle, 0, sizeof(handle->TxDataToTxRegHandle));

    EDMA_CreateHandle(&handle->RxRegToRxDataHandle, LPSPI_MASTER_DMA_BASE,
                      handle->dmaChannelRx);
    EDMA_CreateHandle(&handle->TxDataToTxRegHandle, LPSPI_MASTER_DMA_BASE,
                      handle->dmaChannelTx);
#if defined(FSL_FEATURE_EDMA_HAS_CHANNEL_MUX) && FSL_FEATURE_EDMA_HAS_CHANNEL_MUX
    EDMA_SetChannelMux(LPSPI_MASTER_DMA_BASE, LPSPI_MASTER_DMA_TX_CHANNEL,
                       DEMO_LPSPI_TRANSMIT_EDMA_CHANNEL);
    EDMA_SetChannelMux(LPSPI_MASTER_DMA_BASE, LPSPI_MASTER_DMA_RX_CHANNEL,
                       DEMO_LPSPI_RECEIVE_EDMA_CHANNEL);
#endif

	NVIC_SetPriority( (IRQn_Type)(handle->dmaChannelRx%16),  
                        NVIC_EncodePriority(__NVIC_GetPriorityGrouping(), handle->PreemptPriority, handle->SubPriority) );

    LPSPI_MasterTransferCreateHandleEDMA(handle->devPort, handle->g_m_edma_handle, handle->callback,
                                         handle, &handle->RxRegToRxDataHandle,
                                         &handle->TxDataToTxRegHandle);
}

void SPI_MasterSendData(spi_master_handle_t *handle , uint8_t *buf, uint32_t size)
{
    lpspi_transfer_t masterXfer;

    masterXfer.txData   = buf;
    masterXfer.rxData   = NULL;
    masterXfer.dataSize = size;
    masterXfer.configFlags =
        handle->pcsFlag | kLPSPI_MasterByteSwap | kLPSPI_MasterPcsContinuous;
    handle->txEnd = false;
    LPSPI_MasterTransferEDMA(handle->devPort, handle->g_m_edma_handle, &masterXfer);
}

void SPI_MasterTransferData(spi_master_handle_t *handle, uint8_t *txBuf, uint8_t *rxBuf, uint32_t size)
{
    lpspi_transfer_t masterXfer;
	if(handle->g_m_edma_handle->state != kLPSPI_Busy)
	{
    masterXfer.txData   = txBuf;
    masterXfer.rxData   = rxBuf;
    masterXfer.dataSize = size;
    masterXfer.configFlags =
        handle->pcsFlag | kLPSPI_MasterByteSwap | kLPSPI_MasterPcsContinuous;

    handle->txEnd = false;
    LPSPI_MasterTransferEDMA(handle->devPort, handle->g_m_edma_handle, &masterXfer);
	}
}

bool SPI_MasterIdleStateGet(spi_master_handle_t *handle)
{
    return handle->txEnd;
}

void SPI_MasterIdleStateSet(spi_master_handle_t *handle, bool idle)
{
    handle->txEnd = idle;
}
