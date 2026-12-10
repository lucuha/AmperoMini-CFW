/*
 * 配置 DSP 的 SAI2 和 eDMA，并处理 I2S 音频收发缓冲区。
 * Configures SAI2 and eDMA on the DSP and handles I2S audio transmit and receive buffers.
 */

#include "sai2_edma.h"

#define AUDIO_IN_OUT_CNT	2
AT_NONCACHEABLE_SECTION_INIT(int32_t I2SAudioOUTBuff_SAI2[PLAY_CHANNELS*MAX_AUDIO_BUFF*AUDIO_IN_OUT_CNT]) = {0};
AT_NONCACHEABLE_SECTION_INIT(int32_t I2SAudioINBuff_SAI2[REC_CHANNELS*MAX_AUDIO_BUFF*AUDIO_IN_OUT_CNT]) = {0};

int32_t audiobufftemp_SAI2[PLAY_CHANNELS*MAX_AUDIO_BUFF*3];

volatile int32_t I2S_DataBuff_OUT_SAI2[PLAY_CHANNELS*MAX_AUDIO_BUFF*3];
volatile uint32_t Write_OUT_SAI2=0, Read_OUT_SAI2=0;

volatile int32_t I2S_DataBuff_IN_SAI2[PLAY_CHANNELS*MAX_AUDIO_BUFF*3];
volatile uint32_t Write_IN_SAI2=0, Read_IN_SAI2=0;

AudioConfig_SAI2 AudioConfigStatic_SAI2;

static void I2SGPIO_Init(void)
{
	CLOCK_EnableClock(kCLOCK_Iomuxc);

	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B0_08_SAI2_RX_DATA, 1U);

	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B0_05_SAI2_TX_BCLK, 1U);
	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B0_09_SAI2_TX_DATA, 1U);
	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B0_04_SAI2_TX_SYNC, 1U);

	IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B0_08_SAI2_RX_DATA, 0x1F0C9u);

	IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B0_05_SAI2_TX_BCLK, 0x1F0C9u);
	IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B0_09_SAI2_TX_DATA, 0x10C9u);
	IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B0_04_SAI2_TX_SYNC, 0x1F0C9u);
}

static edma_tcd_t TcdPing_Tx_CH2={
	.SADDR = (uint32_t)(&I2SAudioOUTBuff_SAI2[0]),
	.SOFF = 4,

	.ATTR = (0<<11) | \
			(2<<8) | \
			(0<<3) | \
			(2<<0) ,

	.NBYTES = 4,
	.SLAST = 0,
	.DADDR = (uint32_t)(&(SAI2->TDR[0])),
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

static void TcdInit_Tx(DMA_Type *base, uint32_t channel, uint32_t FrameSize)
{
	base->TCD[channel].SADDR 		 	= TcdPing_Tx_CH2.SADDR;
	base->TCD[channel].SOFF 		 	= TcdPing_Tx_CH2.SOFF;
	base->TCD[channel].ATTR 		 	= TcdPing_Tx_CH2.ATTR;

	TcdPing_Tx_CH2.NBYTES = 4;
	base->TCD[channel].NBYTES_MLNO 	 	= TcdPing_Tx_CH2.NBYTES;

	TcdPing_Tx_CH2.SLAST = (int32_t)((int32_t)(0)-(int32_t)(REC_CHANNELS*FrameSize*2*4));
	base->TCD[channel].SLAST		 	= TcdPing_Tx_CH2.SLAST;

	base->TCD[channel].DADDR 		 	= TcdPing_Tx_CH2.DADDR;
	base->TCD[channel].DOFF 		 	= TcdPing_Tx_CH2.DOFF;

	TcdPing_Tx_CH2.CITER = 0;
	TcdPing_Tx_CH2.CITER &= (~((uint16_t)0x7FFF));
	TcdPing_Tx_CH2.CITER |= (((REC_CHANNELS*FrameSize*2)<<0)&((uint16_t)0x7FFF));
	base->TCD[channel].CITER_ELINKNO 	= TcdPing_Tx_CH2.CITER;

	base->TCD[channel].DLAST_SGA 		= TcdPing_Tx_CH2.DLAST_SGA;

	base->TCD[channel].CSR			 	= 0;
	base->TCD[channel].CSR			 	= TcdPing_Tx_CH2.CSR;

	TcdPing_Tx_CH2.BITER = 0;
	TcdPing_Tx_CH2.BITER &= (~((uint16_t)0x7FFF));
	TcdPing_Tx_CH2.BITER |= (((REC_CHANNELS*FrameSize*2)<<0)&((uint16_t)0x7FFF));
	base->TCD[channel].BITER_ELINKNO 	= TcdPing_Tx_CH2.BITER;
}

static edma_tcd_t TcdPong_Rx_CH18={
	.SADDR = (uint32_t)(&(SAI2->RDR[0])),
	.SOFF = 0,

	.ATTR = (0<<11) | \
			(2<<8) | \
			(0<<3) | \
			(2<<0) ,

	.NBYTES = 4,
	.SLAST = 0,
	.DADDR = (uint32_t)(&I2SAudioINBuff_SAI2[0]),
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

static void TcdInit_Rx(DMA_Type *base, uint32_t channel, uint32_t FrameSize)
{
	base->TCD[channel].SADDR 		 	= TcdPong_Rx_CH18.SADDR;
	base->TCD[channel].SOFF 		 	= TcdPong_Rx_CH18.SOFF;
	base->TCD[channel].ATTR 		 	= TcdPong_Rx_CH18.ATTR;

	TcdPong_Rx_CH18.NBYTES = 4;
	base->TCD[channel].NBYTES_MLNO 	 	= TcdPong_Rx_CH18.NBYTES;

	base->TCD[channel].SLAST		 	= TcdPong_Rx_CH18.SLAST;

	base->TCD[channel].DADDR 		 	= TcdPong_Rx_CH18.DADDR;
	base->TCD[channel].DOFF 		 	= TcdPong_Rx_CH18.DOFF;

	TcdPong_Rx_CH18.CITER = 0;
	TcdPong_Rx_CH18.CITER &= (~((uint16_t)0x7FFF));
	TcdPong_Rx_CH18.CITER |= (((REC_CHANNELS*FrameSize*2)<<0)&((uint16_t)0x7FFF));
	base->TCD[channel].CITER_ELINKNO 	= TcdPong_Rx_CH18.CITER;

	TcdPong_Rx_CH18.DLAST_SGA = (int32_t)((int32_t)(0)-(int32_t)(REC_CHANNELS*FrameSize*2*4));
	base->TCD[channel].DLAST_SGA 		= TcdPong_Rx_CH18.DLAST_SGA;

	base->TCD[channel].CSR			 	= 0;
	base->TCD[channel].CSR			 	= TcdPong_Rx_CH18.CSR;

	TcdPong_Rx_CH18.BITER = 0;
	TcdPong_Rx_CH18.BITER &= (~((uint16_t)0x7FFF));
	TcdPong_Rx_CH18.BITER |= (((REC_CHANNELS*FrameSize*2)<<0)&((uint16_t)0x7FFF));
	base->TCD[channel].BITER_ELINKNO 	= TcdPong_Rx_CH18.BITER;
}

static const clock_audio_pll_config_t audioPllConfig = {
    .loopDivider = 32,
    .postDivider = 1,
    .numerator = 77,
    .denominator = 100,
};

static edma_handle_t dmaHandleTx = {0};
static edma_handle_t dmaHandleRx = {0};
static sai_edma_handle_t txHandle = {0};

#define DEMO_SAI2_CLOCK_SOURCE_PRE_DIVIDER (0U)
#define DEMO_SAI2_CLOCK_SOURCE_DIVIDER (63U)
#define DEMO_SAI_CLK_FREQ (CLOCK_GetFreq(kCLOCK_AudioPllClk) / (DEMO_SAI2_CLOCK_SOURCE_DIVIDER + 1U) / (DEMO_SAI2_CLOCK_SOURCE_PRE_DIVIDER + 1U))

static uint8_t AudioI2SInit_SAI2(uint32_t SamplingFrequency, uint16_t FrameSize)
{
	edma_config_t dmaConfig = {0};
	sai_config_t config;
	sai_transfer_format_t format;
	uint32_t mclkSourceClockHz = 0U;

	CLOCK_InitAudioPll(&audioPllConfig);

	I2SGPIO_Init();	

    CLOCK_SetMux(kCLOCK_Sai2Mux, 2);
    CLOCK_SetDiv(kCLOCK_Sai2PreDiv, DEMO_SAI2_CLOCK_SOURCE_PRE_DIVIDER);  
    CLOCK_SetDiv(kCLOCK_Sai2Div, DEMO_SAI2_CLOCK_SOURCE_DIVIDER);    

	EDMA_Deinit(DMA0);
    EDMA_GetDefaultConfig(&dmaConfig);
    EDMA_Init(DMA0, &dmaConfig);
    EDMA_CreateHandle(&dmaHandleTx, DMA0, 2);
	EDMA_CreateHandle(&dmaHandleRx, DMA0, 18);

    DMAMUX_Init(DMAMUX);
    DMAMUX_SetSource(DMAMUX, 2, kDmaRequestMuxSai2Tx);
    DMAMUX_EnableChannel(DMAMUX, 2);

	DMAMUX_SetSource(DMAMUX, 18, kDmaRequestMuxSai2Rx);
	DMAMUX_EnableChannel(DMAMUX, 18);

	SAI_Deinit(SAI2);
    SAI_TxGetDefaultConfig(&config);

    config.protocol = kSAI_BusI2S;
    config.syncMode = kSAI_ModeAsync;
    config.mclkSource = kSAI_MclkSourceSysclk;
    config.bclkSource = kSAI_BclkSourceOtherSai0;
    config.masterSlave = kSAI_Slave;

	SAI_TxInit(SAI2, &config);

	config.syncMode = kSAI_ModeSync;
	SAI_RxInit(SAI2, &config);

    format.bitWidth = kSAI_WordWidth32bits;
    format.channel = 0U;
    format.sampleRate_Hz = kSAI_SampleRate44100Hz;
	format.masterClockHz = DEMO_SAI_CLK_FREQ;
    format.protocol = config.protocol;
    format.stereo = kSAI_Stereo;
    format.isFrameSyncCompact = false;
	format.watermark = FSL_FEATURE_SAI_FIFO_COUNT;

	EnableIRQ(SAI2_IRQn);

	mclkSourceClockHz = DEMO_SAI_CLK_FREQ;
	SAI_TxSetFormat(SAI2, &format, mclkSourceClockHz, format.masterClockHz);
	SAI_RxSetFormat(SAI2, &format, mclkSourceClockHz, format.masterClockHz);

	SAI2->RCR4 |= I2S_RCR4_FCONT(1);
	SAI2->TCR4 |= I2S_TCR4_FCONT(1);

	SAI_TxEnableDMA(SAI2, kSAI_FIFORequestDMAEnable, true);
	SAI_TxEnable(SAI2, true);

	SAI_RxEnableDMA(SAI2, kSAI_FIFORequestDMAEnable, true);
	SAI_RxEnable(SAI2, true);

	TcdInit_Tx(DMA0, 2, FrameSize);
	TcdInit_Rx(DMA0, 18, FrameSize);

	NVIC_SetPriority(DMA2_DMA18_IRQn, 3);

	DMA0->CINT = 2;
	DMA0->CERR = 2;
	DMA0->CDNE = 2;

	DMA0->CINT = 18;
	DMA0->CERR = 18;
	DMA0->CDNE = 18;
	return 0;
}

void Audio_Stop_SAI2(void)
{
}

uint8_t Audio_I2S1_Init_SAI2(uint32_t SamplingFrequency, uint16_t FrameSize)
{
	if(AudioConfigStatic_SAI2.AudioInitState == AUDIO_INIT_SAI2)
	{
		if(AudioI2SInit_SAI2(SamplingFrequency, FrameSize)==1)
			return 1;

		AudioConfigStatic_SAI2.SamplingFrequency = SamplingFrequency;
		AudioConfigStatic_SAI2.FrameSize	= FrameSize;
		AudioConfigStatic_SAI2.AudioInitState = AUDIO_INIT_FINISH_SAI2;

		H_Delay(1);
		DMA0->SERQ = DMA_SERQ_SERQ(2);
		H_Delay(1);
		DMA0->SERQ = DMA_SERQ_SERQ(18);

		Write_OUT_SAI2=0; Read_OUT_SAI2=0;
		Write_IN_SAI2=0; Read_IN_SAI2=0;
	}
	return 0;
}

void Write_SAI2_IN_Data(int32_t *Data, uint32_t len)
{
	for(uint32_t i=0;i<((AudioConfigStatic_SAI2.FrameSize));i++)
	{
		I2S_DataBuff_IN_SAI2[Write_IN_SAI2++] = Data[i*2];
		if(Write_IN_SAI2>=(sizeof(I2S_DataBuff_IN_SAI2)>>2))
			Write_IN_SAI2=0;

		I2S_DataBuff_IN_SAI2[Write_IN_SAI2++] = Data[i*2+1];
		if(Write_IN_SAI2>=(sizeof(I2S_DataBuff_IN_SAI2)>>2))
			Write_IN_SAI2=0;
	}	
}

void Read_SAI2_IN_Data(int32_t *Data, uint32_t len)
{
	int32_t temp;
	if(((Write_IN_SAI2>=Read_IN_SAI2)?
		(Write_IN_SAI2-Read_IN_SAI2):
		(Write_IN_SAI2+(sizeof(I2S_DataBuff_IN_SAI2)>>2)-Read_IN_SAI2))>=
		(REC_CHANNELS*(AudioConfigStatic_SAI2.FrameSize)))
	{
		for(uint32_t i=0;i<((AudioConfigStatic_SAI2.FrameSize));i++)
		{
			temp = I2S_DataBuff_IN_SAI2[Read_IN_SAI2++];
			*(Data++) = ((int32_t)(temp));
			if(Read_IN_SAI2>=(sizeof(I2S_DataBuff_IN_SAI2)>>2))
				Read_IN_SAI2=0;

			temp = I2S_DataBuff_IN_SAI2[Read_IN_SAI2++];
			*(Data++) = ((int32_t)(temp));
			if(Read_IN_SAI2>=(sizeof(I2S_DataBuff_IN_SAI2)>>2))
				Read_IN_SAI2=0;
		}
	}
	else
	{
		for(uint32_t i=0;i<((AudioConfigStatic_SAI2.FrameSize));i++)
		{
			*(Data++) = (int32_t)(0);
			if(Read_IN_SAI2>=(sizeof(I2S_DataBuff_IN_SAI2)>>2))
				Read_IN_SAI2=0;

			*(Data++) = (int32_t)(0);
			if(Read_IN_SAI2>=(sizeof(I2S_DataBuff_IN_SAI2)>>2))
				Read_IN_SAI2=0;
		}
	}
}

uint8_t channel_inversion_flag = 0;
uint32_t channel_inversion_cnt = 0;
int32_t tmp1_old = 0,tmp2_old = 0;

void AudioINHandler_SAI2(uint8_t Flag)
{
	int32_t *wINtemp;
	int32_t tmp1 = 0,tmp2 = 0;
	wINtemp = Flag?(int32_t *)(&I2SAudioINBuff_SAI2[REC_CHANNELS*(AudioConfigStatic_SAI2.FrameSize)]):
				  (int32_t *)(&I2SAudioINBuff_SAI2[0]);

	for(uint32_t i=0;i<((AudioConfigStatic_SAI2.FrameSize));i++)
	{
		tmp1 = wINtemp[i*2];
		tmp2 = wINtemp[(i*2)+1];
		if((tmp1 & 0x00000001) != 0x00000001 || (tmp2 & 0x00000001) != 0x00000000)
		{
			audiobufftemp_SAI2[(i*2)+1] = (int32_t)(((int32_t)tmp1)>>8);
			audiobufftemp_SAI2[(i*2)] = (int32_t)(((int32_t)tmp2)>>8);
            if(channel_inversion_flag == 0)
            {
                channel_inversion_flag = 1;
                channel_inversion_cnt++;
                audiobufftemp_SAI2[(i*2)] = tmp1_old;
                audiobufftemp_SAI2[(i*2)+1] = tmp2_old;
            }
		}
		else
		{            
            channel_inversion_flag = 0;
			audiobufftemp_SAI2[(i*2)] = (int32_t)(((int32_t)tmp1)>>8);
			audiobufftemp_SAI2[(i*2)+1] = (int32_t)(((int32_t)tmp2)>>8);
            tmp1_old = audiobufftemp_SAI2[(i*2)];
            tmp2_old = audiobufftemp_SAI2[(i*2)+1];
		}
	}

	Write_SAI2_IN_Data(audiobufftemp_SAI2, AudioConfigStatic_SAI2.FrameSize);
}

void Write_SAI2_OUT_Data(int32_t *Data, uint32_t len)
{
	for(uint32_t i=0;i<((AudioConfigStatic_SAI2.FrameSize));i++)
	{
		I2S_DataBuff_OUT_SAI2[Write_OUT_SAI2++] = Data[i*2];
		if(Write_OUT_SAI2>=(sizeof(I2S_DataBuff_OUT_SAI2)>>2))
			Write_OUT_SAI2=0;

		I2S_DataBuff_OUT_SAI2[Write_OUT_SAI2++] = Data[i*2+1];
		if(Write_OUT_SAI2>=(sizeof(I2S_DataBuff_OUT_SAI2)>>2))
			Write_OUT_SAI2=0;
	}	
}

void Read_SAI2_OUT_Data(int32_t *Data, uint32_t len)
{
	int32_t temp;
	if(((Write_OUT_SAI2>=Read_OUT_SAI2)?
		(Write_OUT_SAI2-Read_OUT_SAI2):
		(Write_OUT_SAI2+(sizeof(I2S_DataBuff_OUT_SAI2)>>2)-Read_OUT_SAI2))>=
		(REC_CHANNELS*(AudioConfigStatic_SAI2.FrameSize)))
	{
		for(uint32_t i=0;i<((AudioConfigStatic_SAI2.FrameSize));i++)
		{
			temp = I2S_DataBuff_OUT_SAI2[Read_OUT_SAI2++];
			*(Data++) = ((int32_t)(temp));
			if(Read_OUT_SAI2>=(sizeof(I2S_DataBuff_OUT_SAI2)>>2))
				Read_OUT_SAI2=0;

			temp = I2S_DataBuff_OUT_SAI2[Read_OUT_SAI2++];
			*(Data++) = ((int32_t)(temp));
			if(Read_OUT_SAI2>=(sizeof(I2S_DataBuff_OUT_SAI2)>>2))
				Read_OUT_SAI2=0;
		}
	}
	else
	{
		for(uint32_t i=0;i<((AudioConfigStatic_SAI2.FrameSize));i++)
		{
			*(Data++) = (int32_t)(0);
			if(Read_OUT_SAI2>=(sizeof(I2S_DataBuff_OUT_SAI2)>>2))
				Read_OUT_SAI2=0;

			*(Data++) = (int32_t)(0);
			if(Read_OUT_SAI2>=(sizeof(I2S_DataBuff_OUT_SAI2)>>2))
				Read_OUT_SAI2=0;
		}
	}
}

void AudioOUTHandler_SAI2(uint8_t Flag)
{
	int32_t *wOUTtemp, temp;
	uint32_t ActualLen = AudioConfigStatic_SAI2.FrameSize;

	wOUTtemp = Flag?(int32_t *)(&I2SAudioOUTBuff_SAI2[PLAY_CHANNELS*(AudioConfigStatic_SAI2.FrameSize)]):
				  (int32_t *)(&I2SAudioOUTBuff_SAI2[0]);

	if(1)
	{
		Read_SAI2_OUT_Data(audiobufftemp_SAI2, AudioConfigStatic_SAI2.FrameSize);

		uint32_t i;
		for(i=0;i<(AudioConfigStatic_SAI2.FrameSize);i++)
		{
			*(wOUTtemp++) = (int32_t)(((int32_t)(audiobufftemp_SAI2[i*2])));	

			*(wOUTtemp++) = (int32_t)(((int32_t)(audiobufftemp_SAI2[(i*2)+1])));
		}
		if(ActualLen<AudioConfigStatic_SAI2.FrameSize)
		{
			for(i=ActualLen;i<(AudioConfigStatic_SAI2.FrameSize);i++)
			{
				*(wOUTtemp++) = 0;			
				*(wOUTtemp++) = 0;
			}
		}
	}
	else
	{
		Read_SAI2_OUT_Data(audiobufftemp_SAI2, AudioConfigStatic_SAI2.FrameSize);
		for(uint32_t i=0;i<((AudioConfigStatic_SAI2.FrameSize));i++)
		{
			temp = audiobufftemp_SAI2[i*2+0];
			*(wOUTtemp++) = (int32_t)(((int32_t)(temp))<<8);

			temp = audiobufftemp_SAI2[i*2+1];
			*(wOUTtemp++) = (int32_t)(((int32_t)(temp))<<8);
		}
	}
}
