/*
 * 配置 MCU 的 SAI1 和 eDMA，并处理 I2S 音频收发缓冲区。
 * Configures SAI1 and eDMA on the MCU and handles I2S audio transmit and receive buffers.
 */

#include "sai1_edma.h"

#define AUDIO_IN_OUT_CNT	2

AT_NONCACHEABLE2_SECTION_INIT(int32_t I2SAudioOUTBuff[PLAY_CHANNELS*MAX_AUDIO_BUFF*AUDIO_IN_OUT_CNT]);
AT_NONCACHEABLE2_SECTION_INIT(int32_t I2SAudioINBuff[REC_CHANNELS*MAX_AUDIO_BUFF*AUDIO_IN_OUT_CNT]);

int32_t audiobufftemp[PLAY_CHANNELS*MAX_AUDIO_BUFF*3];

float audiobuff_PerPost[PLAY_CHANNELS*MAX_AUDIO_BUFF];

volatile int32_t I2S_DataBuff[PLAY_CHANNELS*MAX_AUDIO_BUFF*3];
volatile uint32_t Write_I2S_DataBuffw=0, Read_I2S_DataBuffr=0;

AudioConfig AudioConfigStatic;

void I2SGPIO_Init(void)
{
	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B1_12_SAI1_RX_DATA00, 1U);

	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B1_14_SAI1_TX_BCLK, 1U);
	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B1_13_SAI1_TX_DATA00, 1U);
	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B1_15_SAI1_TX_SYNC, 1U);

	#if 0
	IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_12_SAI1_RX_DATA00, 0x10B0u);
	IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_14_SAI1_TX_BCLK, 0x10B0u);
	IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_13_SAI1_TX_DATA00, 0x10B0u);
	IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_15_SAI1_TX_SYNC, 0x10B0u);
	#else
	IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_12_SAI1_RX_DATA00, 0x1F0C9u);
	IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_14_SAI1_TX_BCLK, 0x1F0C9u);
	IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_13_SAI1_TX_DATA00, 0x10C9u);
	IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_15_SAI1_TX_SYNC, 0x1F0C9u);
	#endif
}

edma_tcd_t TcdPing_Tx_CH3={
	.SADDR = (uint32_t)(&I2SAudioOUTBuff[0]),
	.SOFF = 4,

	.ATTR = (0<<11) | \
			(2<<8) | \
			(0<<3) | \
			(2<<0) ,

	.NBYTES = 4,
	.SLAST = 0,
	.DADDR = (uint32_t)(&(SAI1->TDR[0])),
	.DOFF = 0,

	.CITER = (0<<15) |
			 (1<<0) ,

	.DLAST_SGA = 0,

	.CSR = 	(0<<14) |\
			(16<<8) |\
			(0<<7) |\
			(0<<6) |\
			(0<<5) |\
			(0<<4) |\
			(0<<3) |\
			(1<<2) |\
			(1<<1) |\
			(0<<0)  ,

	.BITER = (0<<15) |
			 (1<<0)
};

void TcdInit_Tx(DMA_Type *base, uint32_t channel, uint32_t FrameSize)
{
	base->TCD[channel].SADDR 		 	= TcdPing_Tx_CH3.SADDR;
	base->TCD[channel].SOFF 		 	= TcdPing_Tx_CH3.SOFF;
	base->TCD[channel].ATTR 		 	= TcdPing_Tx_CH3.ATTR;

	TcdPing_Tx_CH3.NBYTES = 4;
	base->TCD[channel].NBYTES_MLNO 	 	= TcdPing_Tx_CH3.NBYTES;

	TcdPing_Tx_CH3.SLAST = (int32_t)((int32_t)(0)-(int32_t)(REC_CHANNELS*FrameSize*2*4));
	base->TCD[channel].SLAST		 	= TcdPing_Tx_CH3.SLAST;

	base->TCD[channel].DADDR 		 	= TcdPing_Tx_CH3.DADDR;
	base->TCD[channel].DOFF 		 	= TcdPing_Tx_CH3.DOFF;

	TcdPing_Tx_CH3.CITER = 0;
	TcdPing_Tx_CH3.CITER &= (~((uint16_t)0x7FFF));
	TcdPing_Tx_CH3.CITER |= (((REC_CHANNELS*FrameSize*2)<<0)&((uint16_t)0x7FFF));
	base->TCD[channel].CITER_ELINKNO 	= TcdPing_Tx_CH3.CITER;

	base->TCD[channel].DLAST_SGA 		= TcdPing_Tx_CH3.DLAST_SGA;

	base->TCD[channel].CSR			 	= 0;
	base->TCD[channel].CSR			 	= TcdPing_Tx_CH3.CSR;

	TcdPing_Tx_CH3.BITER = 0;
	TcdPing_Tx_CH3.BITER &= (~((uint16_t)0x7FFF));
	TcdPing_Tx_CH3.BITER |= (((REC_CHANNELS*FrameSize*2)<<0)&((uint16_t)0x7FFF));
	base->TCD[channel].BITER_ELINKNO 	= TcdPing_Tx_CH3.BITER;
}

edma_tcd_t TcdPong_Rx_CH19={
	.SADDR = (uint32_t)(&(SAI1->RDR[0])),
	.SOFF = 0,

	.ATTR = (0<<11) | \
			(2<<8) | \
			(0<<3) | \
			(2<<0) ,

	.NBYTES = 4,
	.SLAST = 0,
	.DADDR = (uint32_t)(&I2SAudioINBuff[0]),
	.DOFF = 4,

	.CITER = (0<<15) |
			 (1<<0) ,

	.DLAST_SGA = 0,

	.CSR = 	(0<<14) |\
			(0<<8) |\
			(0<<7) |\
			(0<<6) |\
			(0<<5) |\
			(0<<4) |\
			(0<<3) |\
			(1<<2) |\
			(1<<1) |\
			(0<<0)  ,

	.BITER = (0<<15) |
			 (1<<0)
};

void TcdInit_Rx(DMA_Type *base, uint32_t channel, uint32_t FrameSize)
{
	base->TCD[channel].SADDR 		 	= TcdPong_Rx_CH19.SADDR;
	base->TCD[channel].SOFF 		 	= TcdPong_Rx_CH19.SOFF;
	base->TCD[channel].ATTR 		 	= TcdPong_Rx_CH19.ATTR;

	TcdPong_Rx_CH19.NBYTES = 4;
	base->TCD[channel].NBYTES_MLNO 	 	= TcdPong_Rx_CH19.NBYTES;

	base->TCD[channel].SLAST		 	= TcdPong_Rx_CH19.SLAST;

	base->TCD[channel].DADDR 		 	= TcdPong_Rx_CH19.DADDR;
	base->TCD[channel].DOFF 		 	= TcdPong_Rx_CH19.DOFF;

	TcdPong_Rx_CH19.CITER = 0;
	TcdPong_Rx_CH19.CITER &= (~((uint16_t)0x7FFF));
	TcdPong_Rx_CH19.CITER |= (((REC_CHANNELS*FrameSize*2)<<0)&((uint16_t)0x7FFF));
	base->TCD[channel].CITER_ELINKNO 	= TcdPong_Rx_CH19.CITER;

	TcdPong_Rx_CH19.DLAST_SGA = (int32_t)((int32_t)(0)-(int32_t)(REC_CHANNELS*FrameSize*2*4));
	base->TCD[channel].DLAST_SGA 		= TcdPong_Rx_CH19.DLAST_SGA;

	base->TCD[channel].CSR			 	= 0;
	base->TCD[channel].CSR			 	= TcdPong_Rx_CH19.CSR;

	TcdPong_Rx_CH19.BITER = 0;
	TcdPong_Rx_CH19.BITER &= (~((uint16_t)0x7FFF));
	TcdPong_Rx_CH19.BITER |= (((REC_CHANNELS*FrameSize*2)<<0)&((uint16_t)0x7FFF));
	base->TCD[channel].BITER_ELINKNO 	= TcdPong_Rx_CH19.BITER;
}

const clock_audio_pll_config_t audioPllConfig = {
    .loopDivider = 32,
    .postDivider = 1,
    .numerator = 77,
    .denominator = 100,
};

uint8_t music[256]={0};

edma_handle_t dmaHandleTx = {0};
edma_handle_t dmaHandleRx = {0};
sai_edma_handle_t txHandle = {0};

#define DEMO_SAI1_CLOCK_SOURCE_PRE_DIVIDER (0U)
#define DEMO_SAI1_CLOCK_SOURCE_DIVIDER (63U)
#define DEMO_SAI_CLK_FREQ (CLOCK_GetFreq(kCLOCK_AudioPllClk) / (DEMO_SAI1_CLOCK_SOURCE_DIVIDER + 1U) / (DEMO_SAI1_CLOCK_SOURCE_PRE_DIVIDER + 1U))

static uint8_t AudioI2SInit(uint32_t SamplingFrequency, uint16_t FrameSize)
{
	sai_config_t config;
	sai_transfer_format_t format;
	uint32_t mclkSourceClockHz = 0U;

	CLOCK_InitAudioPll(&audioPllConfig);

	I2SGPIO_Init();	

    CLOCK_SetMux(kCLOCK_Sai1Mux, 2);
    CLOCK_SetDiv(kCLOCK_Sai1PreDiv, DEMO_SAI1_CLOCK_SOURCE_PRE_DIVIDER);  
    CLOCK_SetDiv(kCLOCK_Sai1Div, DEMO_SAI1_CLOCK_SOURCE_DIVIDER);    

    EDMA_CreateHandle(&dmaHandleTx, DMA0, 3);
	EDMA_CreateHandle(&dmaHandleRx, DMA0, 19);

    DMAMUX_SetSource(DMAMUX, 3, kDmaRequestMuxSai1Tx);
    DMAMUX_EnableChannel(DMAMUX, 3);

	DMAMUX_SetSource(DMAMUX, 19, kDmaRequestMuxSai1Rx);
	DMAMUX_EnableChannel(DMAMUX, 19);

	SAI_Deinit(SAI1);
    SAI_TxGetDefaultConfig(&config);

    config.protocol = kSAI_BusI2S;
    config.syncMode = kSAI_ModeAsync;
    config.mclkSource = kSAI_MclkSourceSysclk;
    config.bclkSource = kSAI_BclkSourceOtherSai0;
    config.masterSlave = kSAI_Slave;

	SAI_TxInit(SAI1, &config);

	config.syncMode = kSAI_ModeSync;
	SAI_RxInit(SAI1, &config);

    format.bitWidth = kSAI_WordWidth32bits;
    format.channel = 0U;
    format.sampleRate_Hz = kSAI_SampleRate44100Hz;
	format.masterClockHz = DEMO_SAI_CLK_FREQ;
    format.protocol = config.protocol;
    format.stereo = kSAI_Stereo;
    format.isFrameSyncCompact = false;
	format.watermark = FSL_FEATURE_SAI_FIFO_COUNT;

	EnableIRQ(SAI1_IRQn);

	mclkSourceClockHz = DEMO_SAI_CLK_FREQ;
	SAI_TxSetFormat(SAI1, &format, mclkSourceClockHz, format.masterClockHz);
	SAI_RxSetFormat(SAI1, &format, mclkSourceClockHz, format.masterClockHz);

	SAI1->RCR4 |= I2S_RCR4_FCONT(1);
	SAI1->TCR4 |= I2S_TCR4_FCONT(1);

	SAI_TxEnableDMA(SAI1, kSAI_FIFORequestDMAEnable, true);
	SAI_TxEnable(SAI1, true);

	SAI_RxEnableDMA(SAI1, kSAI_FIFORequestDMAEnable, true);
	SAI_RxEnable(SAI1, true);

	TcdInit_Tx(DMA0, 3, FrameSize);
	TcdInit_Rx(DMA0, 19, FrameSize);

	NVIC_SetPriority(DMA3_DMA19_IRQn, NVIC_EncodePriority(__NVIC_GetPriorityGrouping(), 3, 0));

	DMA0->CINT = 3;
	DMA0->CERR = 3;
	DMA0->CDNE = 3;

	DMA0->CINT = 19;
	DMA0->CERR = 19;
	DMA0->CDNE = 19;
	return 0;
}

void Audio_Stop(void)
{
}

uint8_t Audio_I2S1_Init(uint32_t SamplingFrequency, uint16_t FrameSize)
{
	if(AudioConfigStatic.AudioInitState == AUDIO_INIT)
	{
		if(AudioI2SInit(SamplingFrequency, FrameSize)==1)
			return 1;

		AudioConfigStatic.SamplingFrequency = SamplingFrequency;
		AudioConfigStatic.FrameSize	= FrameSize;
		AudioConfigStatic.AudioInitState = AUDIO_INIT_FINISH;

		preProcessInit();
		postProcessInit();

		H_Delay(1);
		DMA0->SERQ = DMA_SERQ_SERQ(3);
		H_Delay(1);
		DMA0->SERQ = DMA_SERQ_SERQ(19);

		Write_I2S_DataBuffw=0; Read_I2S_DataBuffr=0;
	}
	return 0;
}

void AudioINHandler(uint8_t Flag)
{
	int32_t *wINtemp;

	wINtemp = Flag?(int32_t *)(&I2SAudioINBuff[REC_CHANNELS*(AudioConfigStatic.FrameSize)]):
				  (int32_t *)(&I2SAudioINBuff[0]);

	for(uint32_t i=0;i<((AudioConfigStatic.FrameSize));i++)
	{
		audiobufftemp[(i*2)] = (int32_t)(((int32_t)wINtemp[i*2])>>8);
		audiobuff_PerPost[(i*2)] = (float)(audiobufftemp[(i*2)]*RCPUNIT);

		audiobufftemp[(i*2)+1] = (int32_t)(((int32_t)wINtemp[i*2+1])>>8);
		audiobuff_PerPost[(i*2)+1] = (float)(audiobufftemp[(i*2)+1]*RCPUNIT);
	}

	preProcess(audiobuff_PerPost, AudioConfigStatic.FrameSize*2);

	for(int i=0;i<(AudioConfigStatic.FrameSize);i++)
	{
		audiobufftemp[(i*2)] = (int32_t)(audiobuff_PerPost[(i*2)]*UNIT);
		audiobufftemp[(i*2)+1] = (int32_t)(audiobuff_PerPost[(i*2)+1]*UNIT);
	}
	if(HardwareParamter.ByPassFlag == 0)
	{
		WriteRecData(audiobufftemp, AudioConfigStatic.FrameSize, AudioConfigStatic.SamplingFrequency);
	}
	else
	{
		for(uint32_t i=0;i<((AudioConfigStatic.FrameSize));i++)
		{
			I2S_DataBuff[Write_I2S_DataBuffw++] = audiobufftemp[i*2]*2;
			if(Write_I2S_DataBuffw>=(sizeof(I2S_DataBuff)>>2))
				Write_I2S_DataBuffw=0;

			I2S_DataBuff[Write_I2S_DataBuffw++] = audiobufftemp[i*2+1]*2;
			if(Write_I2S_DataBuffw>=(sizeof(I2S_DataBuff)>>2))
				Write_I2S_DataBuffw=0;
		}	
	}
}
#include "time.h"
float SampFreqwen = 0;
int32_t DrumAudioBuff[((SAMP_FREQ_44_1KHZ/1000)/4)];
uint32_t usb_audio_cnt = 0;

void AudioOUTHandler(uint8_t Flag)
{
	int32_t *wOUTtemp, temp;
	uint32_t ActualLen;

	wOUTtemp = Flag?(int32_t *)(&I2SAudioOUTBuff[PLAY_CHANNELS*(AudioConfigStatic.FrameSize)]):
				  (int32_t *)(&I2SAudioOUTBuff[0]);

	if(HardwareParamter.ByPassFlag == 0)
	{
		ReadPlayData(audiobufftemp, 
					&ActualLen, 
					AudioConfigStatic.FrameSize, 
					AudioConfigStatic.SamplingFrequency);

		drum_process(DrumAudioBuff);
		for(int i=0;i<(AudioConfigStatic.FrameSize);i++)
		{
			audiobufftemp[i*2] = audiobufftemp[i*2]+DrumAudioBuff[i];
			audiobufftemp[i*2] = limter24(audiobufftemp[i*2]);	
			audiobuff_PerPost[(i*2)] = (float)(audiobufftemp[(i*2)]*RCPUNIT);

			audiobufftemp[(i*2)+1] = audiobufftemp[(i*2)+1]+DrumAudioBuff[i];
			audiobufftemp[(i*2)+1] = limter24(audiobufftemp[(i*2)+1]);		
			audiobuff_PerPost[(i*2)+1] = (float)(audiobufftemp[(i*2)+1]*RCPUNIT);
		}

		postProcess(audiobuff_PerPost, AudioConfigStatic.FrameSize*2);

		for(int i=0;i<(AudioConfigStatic.FrameSize);i++)
		{
			audiobufftemp[(i*2)] = (int32_t)(audiobuff_PerPost[(i*2)]*UNIT);
			audiobufftemp[(i*2)+1] = (int32_t)(audiobuff_PerPost[(i*2)+1]*UNIT);
		}

		uint32_t i;
		for(i=0;i<((ActualLen));i++)
		{
			*(wOUTtemp++) = (int32_t)(((int32_t)(audiobufftemp[i*2])));	

			*(wOUTtemp++) = (int32_t)(((int32_t)(audiobufftemp[(i*2)+1])));
		}
		if(ActualLen<AudioConfigStatic.FrameSize)
		{
			for(i=ActualLen;i<(AudioConfigStatic.FrameSize);i++)
			{
				*(wOUTtemp++) = 0;			
				*(wOUTtemp++) = 0;
			}
		}
	}
	else
	{
		if(((Write_I2S_DataBuffw>=Read_I2S_DataBuffr)?
			(Write_I2S_DataBuffw-Read_I2S_DataBuffr):
			(Write_I2S_DataBuffw+(sizeof(I2S_DataBuff)>>2)-Read_I2S_DataBuffr))>=
			(REC_CHANNELS*(AudioConfigStatic.FrameSize)))
		{
			for(uint32_t i=0;i<((AudioConfigStatic.FrameSize));i++)
			{
				temp = I2S_DataBuff[Read_I2S_DataBuffr++];
				*(wOUTtemp++) = (int32_t)(((int32_t)(temp))<<8);
				if(Read_I2S_DataBuffr>=(sizeof(I2S_DataBuff)>>2))
					Read_I2S_DataBuffr=0;

				temp = I2S_DataBuff[Read_I2S_DataBuffr++];
				*(wOUTtemp++) = (int32_t)(((int32_t)(temp))<<8);
				if(Read_I2S_DataBuffr>=(sizeof(I2S_DataBuff)>>2))
					Read_I2S_DataBuffr=0;
			}
		}
		else
		{
			for(uint32_t i=0;i<((AudioConfigStatic.FrameSize));i++)
			{
				*(wOUTtemp++) = (int32_t)(0);
				if(Read_I2S_DataBuffr>=(sizeof(I2S_DataBuff)>>2))
					Read_I2S_DataBuffr=0;

				*(wOUTtemp++) = (int32_t)(0);
				if(Read_I2S_DataBuffr>=(sizeof(I2S_DataBuff)>>2))
					Read_I2S_DataBuffr=0;
			}
		}
	}
}
