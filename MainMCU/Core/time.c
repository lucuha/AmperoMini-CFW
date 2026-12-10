/*
 * 配置 MCU 硬件定时器，用于系统计时、输入扫描和鼓机节拍。
 * Configures MCU hardware timers for timekeeping, input scanning and drum timing.
 */

#include "time.h" 
#include "board_interrupts.h"

#define TIME_QTMR3_COUNT_LOW (TMR3->CHANNEL[kQTMR_Channel_0].CNTR)
#define TIME_QTMR3_COUNT_HIGH (TMR3->CHANNEL[kQTMR_Channel_1].CNTR)

uint32_t Gettime0_31Bit(void)
{
    uint32_t high, low;
    do {
        high=TIME_QTMR3_COUNT_HIGH;
        low=TIME_QTMR3_COUNT_LOW;
    } while(high!=TIME_QTMR3_COUNT_HIGH);
    return (high<<16)|low;
}

void SetTimeCunClear(void)
{
	TMR3->CHANNEL[kQTMR_Channel_1].CNTR=0;
	TMR3->CHANNEL[kQTMR_Channel_0].CNTR=0;
}

uint32_t TimerInit(void)
{
	qtmr_config_t qtmrConfig;
	uint32_t ipg_clock_hz=0;
	ipg_clock_hz = CLOCK_GetFreq(kCLOCK_IpgClk);

	QTMR_Deinit(TMR3, kQTMR_Channel_1);

    QTMR_GetDefaultConfig(&qtmrConfig);
    qtmrConfig.primarySource = kQTMR_ClockDivide_4;
    QTMR_Init(TMR3, kQTMR_Channel_0, &qtmrConfig);

    qtmrConfig.primarySource = kQTMR_ClockCounter0Output;
    QTMR_Init(TMR3, kQTMR_Channel_1, &qtmrConfig);

   QTMR_SetTimerPeriod(TMR3, 
					   kQTMR_Channel_0, 
					   0xffff);

    QTMR_SetTimerPeriod(TMR3, kQTMR_Channel_1, 0xffff);

    QTMR_EnableInterrupts(TMR3, kQTMR_Channel_1, kQTMR_CompareInterruptEnable);

    QTMR_StartTimer(TMR3, kQTMR_Channel_1, kQTMR_CascadeCount);

    QTMR_StartTimer(TMR3, kQTMR_Channel_0, kQTMR_PriSrcRiseEdge);

	NVIC_SetPriority(TMR3_IRQn, NVIC_EncodePriority(__NVIC_GetPriorityGrouping(), 5, 0));
    EnableIRQ(TMR3_IRQn);

	return ipg_clock_hz/4;
}

void TMR3_IRQHandlerProcess(void)
{
    QTMR_ClearStatusFlags(TMR3, kQTMR_Channel_1, kQTMR_CompareFlag);
}

#include "adc_sampling.h"
#include "key.h"
#include "encoder.h"

#include "ft6236U_rt.h"
uint32_t timeUnit = 0;

__IO uint32_t TouchReadFlag;

uint32_t Timer2TaskInit(uint16_t StartTime_us)
{
	qtmr_config_t qtmrConfig;
	uint32_t ipg_clock_hz=0;
	ipg_clock_hz = CLOCK_GetFreq(kCLOCK_IpgClk);

	QTMR_Deinit(TMR2, kQTMR_Channel_0);

    QTMR_GetDefaultConfig(&qtmrConfig);
    qtmrConfig.primarySource = kQTMR_ClockDivide_128;
    QTMR_Init(TMR2, kQTMR_Channel_0, &qtmrConfig);

   QTMR_SetTimerPeriod(TMR2, 
					   kQTMR_Channel_0, 
	  USEC_TO_COUNT(StartTime_us, (CLOCK_GetFreq(kCLOCK_IpgClk) / 128)));

    QTMR_EnableInterrupts(TMR2, kQTMR_Channel_0, kQTMR_CompareInterruptEnable);

    QTMR_StartTimer(TMR2, kQTMR_Channel_0, kQTMR_PriSrcRiseEdge);

	timeUnit = StartTime_us;

	TouchReadFlag = 0;

	NVIC_SetPriority(TMR2_IRQn, NVIC_EncodePriority(__NVIC_GetPriorityGrouping(), 5, 0));
    EnableIRQ(TMR2_IRQn);
	return ipg_clock_hz/128;
}

void TMR2_IRQHandlerProcess(void)
{
	static uint16_t ADCTimeFlag=0;
	static uint16_t TouchTimeFlag=1;
	static uint16_t KeyTimeFlag=0;
	static uint16_t LEDTimeFlag=0;

	ADCTimeFlag++;
	TouchTimeFlag++;
	if(ADCTimeFlag>=(10000/timeUnit))
	{
		ADCTimeFlag = 0;
		ADC_SendMsg();
	}

	if(TouchTimeFlag>=(5000/timeUnit))
	{
		TouchTimeFlag = 0;
			if(is_touched() && TouchReadFlag == 0)
			{
				clear_touched_flag();
				gt9xx_touch_msg_send();
			}
	}

	LEDTimeFlag++;
	if(LEDTimeFlag>=(1000/timeUnit))
	{
		LEDTimeFlag = 0;
		LEDProcess1ms();
	}

	KeyTimeFlag++;
	if(KeyTimeFlag >= (20000/timeUnit))
	{
		KeyTimeFlag = 0;
		KEY_Scan();
	}

	HardwareParamter.TimeTaskFlag++;
}

void StopTouchRead(void)
{
	TouchReadFlag = 1;
}

void StartTouchRead(void)
{
	TouchReadFlag = 0;
}

__IO uint32_t time_tick = 0;

uint32_t Timer4DrumInit(uint32_t StartTime_us)
{
	qtmr_config_t qtmrConfig;
	uint32_t ipg_clock_hz=0;
	ipg_clock_hz = CLOCK_GetFreq(kCLOCK_IpgClk);

	QTMR_Deinit(TMR4, kQTMR_Channel_0);

    QTMR_GetDefaultConfig(&qtmrConfig);
    qtmrConfig.primarySource = kQTMR_ClockDivide_128;
    QTMR_Init(TMR4, kQTMR_Channel_0, &qtmrConfig);

   QTMR_SetTimerPeriod(TMR4, 
					   kQTMR_Channel_0, 
	  USEC_TO_COUNT(StartTime_us, (CLOCK_GetFreq(kCLOCK_IpgClk) / 128)));

    QTMR_EnableInterrupts(TMR4, kQTMR_Channel_0, kQTMR_CompareInterruptEnable);

	NVIC_SetPriority(TMR4_IRQn, NVIC_EncodePriority(__NVIC_GetPriorityGrouping(), 1, 0));
    EnableIRQ(TMR4_IRQn);
	time_tick = 0;
	HardwareParamter.Timer4CunFreq = ipg_clock_hz/128;
	return HardwareParamter.Timer4CunFreq;
}

void TMR4_IRQHandlerProcess(void)
{
	time_tick ++;
}

uint32_t Tick_get(void)
{
	uint32_t elapsed_ticks;

	DisableIRQ(TMR4_IRQn);

	elapsed_ticks = time_tick;
	time_tick = 0;

	EnableIRQ(TMR4_IRQn);

	return elapsed_ticks;
}

void Tick_prdset(uint32_t prd_us)
{
   QTMR_SetTimerPeriod(TMR4, kQTMR_Channel_0, 
						USEC_TO_COUNT(prd_us, (HardwareParamter.Timer4CunFreq)));
}

void Tick_start(void)
{
    QTMR_StartTimer(TMR4, kQTMR_Channel_0, kQTMR_PriSrcRiseEdge);
	time_tick = 0;
}

void Tick_stop(void)
{
    QTMR_StopTimer(TMR4, kQTMR_Channel_0);
	time_tick = 0;
}
