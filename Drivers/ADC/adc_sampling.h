/*
 * 定义 ADC 通道与踏板阈值，并声明采样和读值接口。
 * Defines ADC channels and pedal thresholds and declares the sampling and readout interfaces.
 */

#ifndef __ADC_H
#define __ADC_H

#include "fsl_device_registers.h"
#include "fsl_adc.h"
#include "fsl_adc_etc.h"
#include "fsl_pit.h"
#include "fsl_xbara.h"

#include "fsl_dmamux.h"
#include "fsl_edma.h"

#include "board.h"
#include "fsl_iomuxc.h"
#include "app_message.h"
#include "config.h"
#include "adc_filter.h"
#include "audio.h"

#define AD_THRESHOLD 2
#define AD_MIN 3
#define AD_THRESHOLD_INTERNAL_PEDAL 5
#define AD_MIN_INTERNAL_PEDAL 4
#define AD_VAL_NUM 4
#define AD_VAL_CNT (2 << AD_VAL_NUM)
#define AD_CNT 3

#define TUNEREVN_1 0
#define ADC0_3 1
#define EXPADC2 2

#define TUNEREVN_1_GPIO GPIO1
#define TUNEREVN_1_PIN (20U)
#define TUNEREVN_1_IOMUXC IOMUXC_GPIO_AD_B1_04_GPIO1_IO20
#define TUNEREVN_1_CHANNEL (9U)

#define ADC0_3_GPIO GPIO1
#define ADC0_3_PIN (16U)
#define ADC0_3_IOMUXC IOMUXC_GPIO_AD_B1_00_GPIO1_IO16
#define ADC0_3_CHANNEL (5U)

#define EXPADC2_4_GPIO GPIO1
#define EXPADC2_4_PIN (18U)
#define EXPADC2_4_IOMUXC IOMUXC_GPIO_AD_B1_02_GPIO1_IO18
#define EXPADC2_4_CHANNEL (7U)

extern uint16_t ADSampVal[AD_CNT];

uint8_t ADCInit(void);
uint16_t GetADVal(uint8_t Num);
void SetPDLADThreshold(uint16_t minV, uint16_t maxV, uint16_t triggerV);
void ADC1_IRQHandlerPrc(uint32_t ADC_Val);
void StartADC(void);

void ADC_ETC_DMA0_CH0_IRQ(void);

#endif
