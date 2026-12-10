/*
 * 管理 DSP 侧的 SPI 音频缓冲区，并以主机模式交换音频帧。
 * Manages DSP-side SPI audio buffers and exchanges audio frames in master mode.
 */

#include "spi_audio_master.h"

int32_t audiobufftemp_SPI[PLAY_CHANNELS*MAX_AUDIO_BUFF*3];

volatile int32_t SPI_DataBuff_OUT[PLAY_CHANNELS*MAX_AUDIO_BUFF*3];
volatile uint32_t Write_OUT_SPI=0, Read_OUT_SPI=0;

volatile int32_t SPI_DataBuff_IN[PLAY_CHANNELS*MAX_AUDIO_BUFF*3];
volatile uint32_t Write_IN_SPI=0, Read_IN_SPI=0;

#define FRAME_SIZE  64

#define SPI_AUDIO_PACKAGE_SIZE  (512u)

SECTION_UNINIT_ALIGN(uint8_t SpiAudioMasterTxBuf[2][SPI_AUDIO_PACKAGE_SIZE], "NoCacheRam.LSPI", 4);
SECTION_UNINIT_ALIGN(uint8_t SpiAudioMasterRxBuf[2][SPI_AUDIO_PACKAGE_SIZE], "NoCacheRam.LSPI", 4);

volatile uint8_t SpiAudioMasterTxStart = 0;
volatile uint8_t SpiAudioMasterRxStart = 0;

#define SPI_AUDIO_MASTER_DEV                        LPSPI3
#define SPI_AUDIO_BAUDRATE                          30000000
#define SPI_AUDIO_MASTER_DMA_REQUEST_SOURCE_RX      kDmaRequestMuxLPSPI3Rx
#define SPI_AUDIO_MASTER_DMA_REQUEST_SOURCE_TX      kDmaRequestMuxLPSPI3Tx
#define SPI_AUDIO_MASTER_DMA_CHANNEL_RX             (SPI_AUDIO_MASTER_DMA_CHANNEL_TX + 16U)
#define SPI_AUDIO_MASTER_DMA_CHANNEL_TX             7U

SECTION_UNINIT_ALIGN(lpspi_master_edma_handle_t audio_m_edma_handle, "NoCacheRam.LSPI", 4);
SECTION_UNINIT_ALIGN(spi_audio_master_handle_t SpiAudioMaster, "NoCacheRam.LSPI", 4);

void SpiAudioMasterSend(LPSPI_Type *base, lpspi_master_edma_handle_t *handle, status_t status, void *userData)
{
	static status_t S ;
	S = status;
}

void SpiAudioMasterTransferData(spi_audio_master_handle_t *handle, int32_t *txBuf, int32_t *rxBuf, uint32_t size)
{
    SpiAudioMasterTxStart = ( SpiAudioMasterTxStart + 1 ) & 0x01;
    SpiAudioMasterRxStart = ( SpiAudioMasterRxStart + 1 ) & 0x01;
    memcpy(SpiAudioMasterTxBuf[SpiAudioMasterRxStart], txBuf, size);
    memcpy(rxBuf, SpiAudioMasterRxBuf[SpiAudioMasterRxStart], size);

    SPI_MasterTransferData( &handle->dev,
                            SpiAudioMasterTxBuf[SpiAudioMasterRxStart],
                            SpiAudioMasterRxBuf[SpiAudioMasterRxStart],
                            size);
}

void SPITEST (uint8_t *txBuf,uint8_t *rxBuf, uint32_t size)
{
	SPI_MasterTransferData(&SpiAudioMaster.dev,txBuf,rxBuf,size);
}

void SpiAudioMasterInit(spi_audio_master_handle_t *handle)
{
    SpiAudioMasterTxStart = 0;
    SpiAudioMasterRxStart = 0;
    SPI_MasterInit(&handle->dev);
}

void AudioSPI_Init(void)
{
	SpiAudioMaster.dev.devPort              = SPI_AUDIO_MASTER_DEV;
    SpiAudioMaster.dev.baudRate             = SPI_AUDIO_BAUDRATE;
    SpiAudioMaster.dev.whichPcs             = kLPSPI_Pcs0;
    SpiAudioMaster.dev.pcsFlag              = kLPSPI_MasterPcs0;
    SpiAudioMaster.dev.PreemptPriority      = 0;
    SpiAudioMaster.dev.SubPriority          = 0;
    SpiAudioMaster.dev.pinCfg               = kLPSPI_SdiInSdoOut;
    SpiAudioMaster.dev.dmaReqSrcRx          = SPI_AUDIO_MASTER_DMA_REQUEST_SOURCE_RX;
    SpiAudioMaster.dev.dmaReqSrcTx          = SPI_AUDIO_MASTER_DMA_REQUEST_SOURCE_TX;
    SpiAudioMaster.dev.dmaChannelRx         = SPI_AUDIO_MASTER_DMA_CHANNEL_RX;
    SpiAudioMaster.dev.dmaChannelTx         = SPI_AUDIO_MASTER_DMA_CHANNEL_TX;
    SpiAudioMaster.dev.txEnd                = true;
    SpiAudioMaster.dev.g_m_edma_handle      = &audio_m_edma_handle;
    SpiAudioMaster.dev.callback             = SpiAudioMasterSend;
    SpiAudioMasterInit(&SpiAudioMaster);
}

void SpiAudioTransferData(int32_t *txBuf, int32_t *rxBuf, uint32_t size)
{
		SpiAudioMasterTransferData(&SpiAudioMaster, txBuf, rxBuf, size);
}
