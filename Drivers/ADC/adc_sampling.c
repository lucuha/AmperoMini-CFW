/*
 * 用硬件触发和 DMA 采集 ADC 通道，并处理调音与踏板输入。
 * Samples ADC channels using hardware triggers and DMA and processes tuner and pedal inputs.
 */

#include "adc_sampling.h"

uint32_t ADValSum[AD_CNT];
uint16_t ADVal[AD_CNT][AD_VAL_CNT];
uint16_t ADBankVal[AD_CNT];

uint16_t ADSampVal[AD_CNT]={0};

adc_config_t adcConfigStrcut;

uint16_t lowVThreshold;
uint16_t highVThreshold;
uint16_t havenPressThreshold;

#define HIGH_ANG 1.35f
#define LOW_ANG 0.174f
#define AVL_VALUE (highVThreshold-lowVThreshold)

float low_h;
float dLen;

uint8_t adc_channelNum[] = {
TUNEREVN_1_CHANNEL,
ADC0_3_CHANNEL,
EXPADC2_4_CHANNEL
};

void ADValHandler(uint16_t *ADValw);

static void ADC_Configuration(void)
{
    adc_config_t k_adcConfig;
    adc_channel_config_t adcChannelConfigStruct;

    ADC_GetDefaultConfig(&k_adcConfig);
    ADC_Init(ADC1, &k_adcConfig);
    ADC_EnableHardwareTrigger(ADC1, true);

    adcChannelConfigStruct.channelNumber = 16U;
    adcChannelConfigStruct.enableInterruptOnConversionCompleted = false;
    ADC_SetChannelConfig(ADC1, 0, &adcChannelConfigStruct);
    ADC_SetChannelConfig(ADC1, 1, &adcChannelConfigStruct);
	ADC_SetChannelConfig(ADC1, 2, &adcChannelConfigStruct);
    ADC_SetChannelConfig(ADC1, 3, &adcChannelConfigStruct);

    if (kStatus_Success == ADC_DoAutoCalibration(ADC1))
    {
        __NOP();
    }
    else
    {
        __NOP();
    }
}

static void XBARA_Configuration(void)
{
    XBARA_Init(XBARA1);

    XBARA_SetSignalsConnection(XBARA1, 
								kXBARA1_InputPitTrigger0, 
								kXBARA1_OutputAdcEtcXbar0Trig0);
}

static void PIT_Configuration(void)
{
    pit_config_t pitConfig;

    PIT_GetDefaultConfig(&pitConfig);
    PIT_Init(PIT, &pitConfig);

    PIT_SetTimerPeriod(PIT, kPIT_Chnl_0, USEC_TO_COUNT(100U, CLOCK_GetFreq(kCLOCK_OscClk)));
}

edma_tcd_t TcdPing_ADC_ETC_CH0={
	.SADDR = (uint32_t)(&(ADC_ETC->TRIG[0].TRIGn_RESULT_1_0)),
	.SOFF = 2,

	.ATTR = (0<<11) | \
			(1<<8) | \
			(0<<3) | \
			(1<<0) ,

	.NBYTES = 2,
	.SLAST = 0,
	.DADDR = (uint32_t)(NULL),
	.DOFF = 2,

	.CITER = (0<<15) |
			 (1<<0) ,

	.DLAST_SGA = 0,

	.CSR = 	(3<<14) |\
			(0<<8) |\
			(0<<7) |\
			(0<<6) |\
			(0<<5) |\
			(0<<4) |\
			(0<<3) |\
			(0<<2) |\
			(1<<1) |\
			(0<<0)  ,

	.BITER = (0<<15) |
			 (1<<0)
};
static void ADC_TcdInit_ADC_ETC(DMA_Type *Txbase, 
							 uint32_t channel, 
							 uint8_t *data, 
							 uint32_t Size)
{
	Txbase->TCD[channel].SADDR 		 	= (uint32_t)(&(ADC_ETC->TRIG[0].TRIGn_RESULT_1_0));
	Txbase->TCD[channel].SOFF 		 	= TcdPing_ADC_ETC_CH0.SOFF;
	Txbase->TCD[channel].ATTR 		 	= TcdPing_ADC_ETC_CH0.ATTR;

	Txbase->TCD[channel].NBYTES_MLNO 	 	= TcdPing_ADC_ETC_CH0.NBYTES;

	TcdPing_ADC_ETC_CH0.SLAST = (int32_t)((int32_t)(0)-(int32_t)(Size));
	Txbase->TCD[channel].SLAST		 	= TcdPing_ADC_ETC_CH0.SLAST;

	Txbase->TCD[channel].DADDR 		 	= (uint32_t)data;
	Txbase->TCD[channel].DOFF 		 	= TcdPing_ADC_ETC_CH0.DOFF;

	TcdPing_ADC_ETC_CH0.CITER = 0;
	TcdPing_ADC_ETC_CH0.CITER &= (~((uint16_t)0x7FFF));
	TcdPing_ADC_ETC_CH0.CITER |= (((Size/2)<<0)&((uint16_t)0x7FFF));
	Txbase->TCD[channel].CITER_ELINKNO 	= TcdPing_ADC_ETC_CH0.CITER;

	TcdPing_ADC_ETC_CH0.DLAST_SGA = (int32_t)((int32_t)(0)-(int32_t)(Size));
	Txbase->TCD[channel].DLAST_SGA 		= TcdPing_ADC_ETC_CH0.DLAST_SGA;

	Txbase->TCD[channel].CSR			 	= 0;
	Txbase->TCD[channel].CSR			 	= TcdPing_ADC_ETC_CH0.CSR;

	TcdPing_ADC_ETC_CH0.BITER = 0;
	TcdPing_ADC_ETC_CH0.BITER &= (~((uint16_t)0x7FFF));
	TcdPing_ADC_ETC_CH0.BITER |= (((Size/2)<<0)&((uint16_t)0x7FFF));
	Txbase->TCD[channel].BITER_ELINKNO 	= TcdPing_ADC_ETC_CH0.BITER;
}

edma_handle_t dmaHandleADC_ETC = {0};

float b;
float c;
float n1;
float n2;

__attribute__((section("i.HardwareSamplingInit")))
uint8_t ADCInit(void)
{
    adc_etc_config_t adcEtcConfig;
    adc_etc_trigger_config_t adcEtcTriggerConfig;
    adc_etc_trigger_chain_config_t adcEtcTriggerChainConfig;

	IOMUXC_SetPinMux(TUNEREVN_1_IOMUXC, 0U);
	IOMUXC_SetPinConfig(TUNEREVN_1_IOMUXC, 0x1090u);
	IOMUXC_SetPinMux(ADC0_3_IOMUXC, 0U);
	IOMUXC_SetPinConfig(ADC0_3_IOMUXC, 0x1090u);
	IOMUXC_SetPinMux(EXPADC2_4_IOMUXC, 0U);
	IOMUXC_SetPinConfig(EXPADC2_4_IOMUXC, 0x1090u);

	ADC_Configuration();
	XBARA_Configuration();
    PIT_Configuration();

    ADC_ETC_GetDefaultConfig(&adcEtcConfig);
    adcEtcConfig.XBARtriggerMask = 1U;
    ADC_ETC_Init(ADC_ETC, &adcEtcConfig);

    adcEtcTriggerConfig.enableSyncMode = false;
    adcEtcTriggerConfig.enableSWTriggerMode = false;
	adcEtcTriggerConfig.triggerChainLength = 2;

    adcEtcTriggerConfig.triggerPriority = 0U;
    adcEtcTriggerConfig.sampleIntervalDelay = 0U;
    adcEtcTriggerConfig.initialDelay = 0U;
    ADC_ETC_SetTriggerConfig(ADC_ETC, 0U, &adcEtcTriggerConfig);

	for(int chain_index=0;chain_index<sizeof(adc_channelNum)/sizeof(adc_channelNum[0]);chain_index++)
	{
		adcEtcTriggerChainConfig.enableB2BMode = true;
		adcEtcTriggerChainConfig.ADCHCRegisterSelect = 1U << chain_index; 
		adcEtcTriggerChainConfig.ADCChannelSelect = adc_channelNum[chain_index]; 
		adcEtcTriggerChainConfig.InterruptEnable = kADC_ETC_InterruptDisable;
		ADC_ETC_SetTriggerChainConfig(ADC_ETC, 0U, chain_index, &adcEtcTriggerChainConfig); 		
	}

    EDMA_CreateHandle(&dmaHandleADC_ETC, DMA0, 0);

    DMAMUX_SetSource(DMAMUX, 0, kDmaRequestMuxADC_ETC);
    DMAMUX_EnableChannel(DMAMUX, 0);

	ADC_TcdInit_ADC_ETC(DMA0, 0, (uint8_t *)(ADSampVal), sizeof(ADSampVal));

	DMA0->CINT = 0; DMA0->CERR = 0; DMA0->CDNE = 0;

	ADC_ETC_EnableDMA(ADC_ETC, 0);

	DMA0->SERQ = DMA_SERQ_SERQ(0);

	NVIC_SetPriority(DMA0_DMA16_IRQn, NVIC_EncodePriority(__NVIC_GetPriorityGrouping(), 4, 0));
	EnableIRQ(DMA0_DMA16_IRQn);

	b = 0.7;
	c = 1 - b;
	n1 = 0.4;
	n2 = 0.5;

    PIT_StartTimer(PIT, kPIT_Chnl_0);

	ADCalgorithmInit_16(10);
	return 0;
}

void ADC_ETC_DMA0_CH0_IRQ(void)
{
	uint32_t dma_status_flags = 0;
	dma_status_flags = ADC_ETC_GetDMAStatusFlags(ADC_ETC);
	if(dma_status_flags)
	{
		ADC_ETC_ClearDMAStatusFlags(ADC_ETC, 1);

		ADValHandler(ADSampVal);
	}
}

#include "math.h"
void ADValHandler(uint16_t *ADValw)
{
	uint16_t channel_index;
	uint16_t filtered_sample;
	static uint16_t history_index = 0;

	static int volume_change_count = 0;
	static int pedal_change_count = 0;
	static int volume_sample = 0;
	static int pedal_sample = 0;

	for (channel_index = 0; channel_index < AD_CNT; channel_index++)
	{
		ADValSum[channel_index] -= ADVal[channel_index][history_index];

		ADVal[channel_index][history_index] = ADValw[channel_index];

		ADValSum[channel_index] += ADVal[channel_index][history_index];
	}
	++history_index;
	if (history_index >= AD_VAL_CNT)
		history_index = 0;

	for (channel_index = 0; channel_index < AD_CNT; channel_index++)
	{
		int32_t average_sample = (ADValSum[channel_index] / AD_VAL_CNT);

		if (channel_index == VOL_ADC0_3)
		{
			volume_sample = average_sample >> 4;
			if (abs(ADBankVal[channel_index] - volume_sample) > 1)
			{
				volume_change_count++;
			}
			else
			{
				volume_change_count = 0;
			}

			if (volume_change_count > 49)
			{
				filtered_sample = volume_sample;
				volume_change_count = 0;
			}
			else
			{
				filtered_sample = ADBankVal[channel_index];
			}
		}
		else if (channel_index == EXPADC2)
		{
			pedal_sample = average_sample >> 4;
			if (abs(ADBankVal[channel_index] - pedal_sample) > 1)
			{
				pedal_change_count++;
			}
			else
			{
				pedal_change_count = 0;
			}

			if (pedal_change_count > 255)
			{
				filtered_sample = pedal_sample;
				pedal_change_count = 0;
			}
			else
			{
				filtered_sample = ADBankVal[channel_index];
			}
		}
		if (filtered_sample < AD_MIN)
			filtered_sample = 0;
		ADBankVal[channel_index] = filtered_sample;
	}
}

uint16_t GetADVal(uint8_t Num)
{
	if(Num==0)
		return ADSampVal[0];
	else
		return ADBankVal[Num];
}

void SetPDLADThreshold(uint16_t minV, uint16_t maxV, uint16_t triggerV)
{
}
