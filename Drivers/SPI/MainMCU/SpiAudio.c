/*
 * 在 MCU 侧协调 SPI 从机音频传输，并通过 PendSV 调度音频处理。
 * Coordinates SPI slave audio transfers on the MCU and schedules audio processing through PendSV.
 */

#include "SpiAudio.h"

#define AUDIO_IN_OUT_CNT	2

AT_NONCACHEABLE2_SECTION_INIT(int32_t SPIAudioOUTBuff[PLAY_CHANNELS*MAX_AUDIO_BUFF*AUDIO_IN_OUT_CNT]);
AT_NONCACHEABLE2_SECTION_INIT(int32_t SPIAudioINBuff[REC_CHANNELS*MAX_AUDIO_BUFF*AUDIO_IN_OUT_CNT]);

int32_t spiaudiobufftemp_IN[PLAY_CHANNELS*MAX_AUDIO_BUFF*3];
int32_t spiaudiobufftemp_OUT[PLAY_CHANNELS*MAX_AUDIO_BUFF*3];

float spiaudiobuff_PerPost[PLAY_CHANNELS*MAX_AUDIO_BUFF];
float spiaudiobuff_PerPost1[PLAY_CHANNELS*MAX_AUDIO_BUFF];

volatile int32_t SPI_DataBuff[PLAY_CHANNELS*MAX_AUDIO_BUFF*3];
volatile uint32_t Write_SPI_DataBuffw=0, Read_SPI_DataBuffr=0;

#define SAMPLING_FREQUENCY   SAMP_FREQ_44_1KHZ

#define FRAME_SIZE          64

SpiAudioInit_Flag AudioInitState = false;
#define SPI_AUDIO_PACKAGE_SIZE  (512u)

SECTION_UNINIT_ALIGN(uint8_t SpiAudioSlaveTxBuf[2][SPI_AUDIO_PACKAGE_SIZE], "NoCacheRam.LSPI", 4);
SECTION_UNINIT_ALIGN(uint8_t SpiAudioSlaveRxBuf[2][SPI_AUDIO_PACKAGE_SIZE], "NoCacheRam.LSPI", 4);

volatile uint8_t SpiAudioSlaveTxStart = 0;
volatile uint8_t SpiAudioSlaveRxStart = 0;

#define SPI_AUDIO_SLAVE_DEV                         LPSPI3
#define SPI_AUDIO_SLAVE_DMA_REQUEST_SOURCE_RX       kDmaRequestMuxLPSPI3Rx
#define SPI_AUDIO_SLAVE_DMA_REQUEST_SOURCE_TX       kDmaRequestMuxLPSPI3Tx
#define SPI_AUDIO_SLAVE_DMA_CHANNEL_RX              7U
#define SPI_AUDIO_SLAVE_DMA_CHANNEL_TX              (SPI_AUDIO_SLAVE_DMA_CHANNEL_RX + 16U)

SECTION_UNINIT_ALIGN(int32_t spiAudioRx[AUDIO_FRAME_SIZE*2], "NoCacheRam.LSPI", 4);
SECTION_UNINIT_ALIGN(int32_t spiAudioTx[AUDIO_FRAME_SIZE*2], "NoCacheRam.LSPI", 4);

SECTION_UNINIT_ALIGN(spi_audio_slave_handle_t SpiAudioSlave, "NoCacheRam.LSPI", 4);
SECTION_UNINIT_ALIGN(lpspi_slave_edma_handle_t audio_s_edma_handle, "NoCacheRam.LSPI", 4);

void SpiAudioSlaveRec(LPSPI_Type *base, lpspi_slave_edma_handle_t *handle, status_t status, void *userData)
{
    SCB->ICSR = SCB_ICSR_PENDSVSET_Msk;
}

void SpiAudioSlaveTransferData(spi_audio_slave_handle_t *handle, int32_t *txBuf, int32_t *rxBuf, uint32_t size)
{
    SpiAudioSlaveTxStart = ( SpiAudioSlaveTxStart + 1 ) & 0x01;
    SpiAudioSlaveRxStart = ( SpiAudioSlaveRxStart + 1 ) & 0x01;

    memcpy(SpiAudioSlaveTxBuf[SpiAudioSlaveTxStart], txBuf, size);
    memcpy(rxBuf, SpiAudioSlaveRxBuf[SpiAudioSlaveRxStart], size);

    SPI_SlaveTransferData(  &handle->dev,
                            SpiAudioSlaveTxBuf[SpiAudioSlaveTxStart],
                            SpiAudioSlaveRxBuf[SpiAudioSlaveRxStart],
                            size);
}

void SPITEST (uint8_t *txBuf ,uint8_t *rxBuf, uint32_t size)
{
	SPI_SlaveTransferData(&SpiAudioSlave.dev,txBuf,rxBuf,size);
}

void SpiAudioSlaveInit(spi_audio_slave_handle_t *handle)
{
    SpiAudioSlaveTxStart = 0;    
    SpiAudioSlaveRxStart = 0;

    SPI_SlaveInit(&handle->dev);      

    SPI_SlaveTransferData(  &handle->dev,
                            SpiAudioSlaveTxBuf[SpiAudioSlaveTxStart],
                            SpiAudioSlaveRxBuf[SpiAudioSlaveRxStart],
                            SPI_AUDIO_PACKAGE_SIZE);
}

void AudioSPI_Init(void)
{
	NVIC_SetPriority(PendSV_IRQn, NVIC_EncodePriority(__NVIC_GetPriorityGrouping(), 2, 0) );

    SpiAudioSlave.dev.devPort                       = SPI_AUDIO_SLAVE_DEV;
    SpiAudioSlave.dev.whichPcs                      = kLPSPI_Pcs0;
    SpiAudioSlave.dev.pcsFlag                       = kLPSPI_SlavePcs0;
    SpiAudioSlave.dev.pinCfg                        = kLPSPI_SdoInSdiOut;
    SpiAudioSlave.dev.PreemptPriority               = 0;
    SpiAudioSlave.dev.SubPriority                   = 0;
    SpiAudioSlave.dev.dmaReqSrcRx                   = SPI_AUDIO_SLAVE_DMA_REQUEST_SOURCE_RX;
    SpiAudioSlave.dev.dmaReqSrcTx                   = SPI_AUDIO_SLAVE_DMA_REQUEST_SOURCE_TX;
    SpiAudioSlave.dev.dmaChannelRx                  = SPI_AUDIO_SLAVE_DMA_CHANNEL_RX;
    SpiAudioSlave.dev.dmaChannelTx                  = SPI_AUDIO_SLAVE_DMA_CHANNEL_TX;
    SpiAudioSlave.dev.rxEnd                         = true;
    SpiAudioSlave.dev.g_s_edma_handle               = &audio_s_edma_handle;
    SpiAudioSlave.dev.callback                      = SpiAudioSlaveRec;
	preProcessInit();
	postProcessInit();

	SpiAudioSlaveInit(&SpiAudioSlave);
}

void AudioDeveiveInit(void)
{
    AudioSPI_Init();
}

void AudioProcessInit(void)
{
	AudioInitState = true;
}

void SpiAudioTransferData(int32_t *txBuf, int32_t *rxBuf, uint32_t size)
{
    SpiAudioSlaveTransferData(&SpiAudioSlave, txBuf, rxBuf, size);
}

int32_t DrumAudioBuff_SPI[FRAME_SIZE];
int32_t *wOUTtemp=NULL,spitemp;
int32_t *wINtemp=NULL;
uint32_t ActualLen_spi;
int32_t *wINtemp;

void PendSV_Handler(void)
{
	wINtemp = (int32_t *)(&SPIAudioINBuff);

	for(uint32_t i=0;i<((FRAME_SIZE));i++)
	{
		spiaudiobufftemp_IN[(i*2)] = (int32_t)(((int32_t)wINtemp[i*2])>>8);

		spiaudiobufftemp_IN[(i*2)+1] = (int32_t)(((int32_t)wINtemp[i*2+1])>>8);		
	}

	SpiAudioTransferData(SPIAudioOUTBuff,SPIAudioINBuff,SPI_AUDIO_PACKAGE_SIZE);

	if(HardwareParamter.ByPassFlag == 0)
	{
		WriteRecData(spiaudiobufftemp_IN, FRAME_SIZE, SAMPLING_FREQUENCY);
	}
	else
	{
		for(uint32_t i=0;i<((FRAME_SIZE));i++)
		{
			SPI_DataBuff[Write_SPI_DataBuffw++] = spiaudiobufftemp_IN[i*2]*2;
			if(Write_SPI_DataBuffw>=(sizeof(SPI_DataBuff)>>2))
				Write_SPI_DataBuffw=0;

			SPI_DataBuff[Write_SPI_DataBuffw++] = spiaudiobufftemp_IN[i*2+1]*2;
			if(Write_SPI_DataBuffw>=(sizeof(SPI_DataBuff)>>2))
				Write_SPI_DataBuffw=0;
		}	
	}

	wOUTtemp = (int32_t *)(&SPIAudioOUTBuff);
	if(HardwareParamter.ByPassFlag == 0)
	{
		ReadPlayData(spiaudiobufftemp_OUT, 
					&ActualLen_spi, 
					FRAME_SIZE, 
					SAMPLING_FREQUENCY);

		drum_process(DrumAudioBuff_SPI);

		for(int i=0;i<(FRAME_SIZE);i++)
		{
			spiaudiobufftemp_OUT[i*2] = spiaudiobufftemp_OUT[i*2]+DrumAudioBuff_SPI[i];
			spiaudiobufftemp_OUT[i*2] = limter24(spiaudiobufftemp_OUT[i*2]);	
			spiaudiobuff_PerPost1[(i*2)] = (float)(spiaudiobufftemp_OUT[(i*2)]*RCPUNIT);

			spiaudiobufftemp_OUT[(i*2)+1] = spiaudiobufftemp_OUT[(i*2)+1]+DrumAudioBuff_SPI[i];
			spiaudiobufftemp_OUT[(i*2)+1] = limter24(spiaudiobufftemp_OUT[(i*2)+1]);		
			spiaudiobuff_PerPost1[(i*2)+1] = (float)(spiaudiobufftemp_OUT[(i*2)+1]*RCPUNIT);
		}

		postProcess(spiaudiobuff_PerPost1, FRAME_SIZE*2);

		for(int i=0;i<(FRAME_SIZE);i++)
		{
			spiaudiobufftemp_OUT[(i<<1)] = (int32_t)(spiaudiobuff_PerPost1[(i<<1)]*UNIT);
			spiaudiobufftemp_OUT[(i<<1)+1] = (int32_t)(spiaudiobuff_PerPost1[(i<<1)+1]*UNIT);
		}

		uint32_t i;
		for(i=0;i<((ActualLen_spi));i++)
		{
			*(wOUTtemp++) = (int32_t)(((int32_t)(spiaudiobufftemp_OUT[i*2])));	

			*(wOUTtemp++) = (int32_t)(((int32_t)(spiaudiobufftemp_OUT[(i*2)+1])));
		}
		if(ActualLen_spi<FRAME_SIZE)
		{
			for(i=ActualLen_spi;i<FRAME_SIZE;i++)
			{
				*(wOUTtemp++) = 0;			
				*(wOUTtemp++) = 0;
			}
		}
	}
	else
	{
		if(((Write_SPI_DataBuffw>=Read_SPI_DataBuffr)?
			(Write_SPI_DataBuffw-Read_SPI_DataBuffr):
			(Write_SPI_DataBuffw+(sizeof(SPI_DataBuff)>>2)-Read_SPI_DataBuffr))>=
			(REC_CHANNELS*(FRAME_SIZE)))
		{
			for(uint32_t i=0;i<((FRAME_SIZE));i++)
			{
				spitemp = SPI_DataBuff[Read_SPI_DataBuffr++];
				*(wOUTtemp++) = (int32_t)(((int32_t)(spitemp))<<8);
				if(Read_SPI_DataBuffr>=(sizeof(SPI_DataBuff)>>2))
					Read_SPI_DataBuffr=0;

				spitemp = SPI_DataBuff[Read_SPI_DataBuffr++];
				*(wOUTtemp++) = (int32_t)(((int32_t)(spitemp))<<8);
				if(Read_SPI_DataBuffr>=(sizeof(SPI_DataBuff)>>2))
					Read_SPI_DataBuffr=0;
			}
		}
		else
		{
			for(uint32_t i=0;i<((FRAME_SIZE));i++)
			{
				*(wOUTtemp++) = (int32_t)(0);
				if(Read_SPI_DataBuffr>=(sizeof(SPI_DataBuff)>>2))
					Read_SPI_DataBuffr=0;

				*(wOUTtemp++) = (int32_t)(0);
				if(Read_SPI_DataBuffr>=(sizeof(SPI_DataBuff)>>2))
					Read_SPI_DataBuffr=0;
			}
		}
	}
}
