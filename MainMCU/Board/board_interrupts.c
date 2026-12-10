/*
 * 处理 MCU 的系统节拍、触摸、定时器及音频传输中断。
 * Handles MCU system tick, touch, timer and audio transfer interrupts.
 */

#include "fsl_device_registers.h"
#include "emwin_support.h"
#include "board.h"
#include "config.h"
#include "memory_layout.h"
#include "time.h" 
#include "fsl_adc.h"
#include "adc_sampling.h"

#include "board_gpio.h"
#include "fsl_edma.h"
#include "sai1_edma.h"

#include "dsp_realtime_control.h"

#include "UARTMidi.h"

#include "ft6236U_rt.h"

#include "lpspi1_dma_master.h"

#include "board_interrupts.h"

void SysTick_Handler(void)
{
    HardwareParamter.CPU_UserFlag++;
    H_IncTick();

	HardwareParamter.SysTime++;
	HardwareParamter.sleep_time_cnt++;
}

void GPIO1_Combined_16_31_IRQHandler(void)
{
	uint32_t mask=0;

	mask = GPIO_PortGetInterruptFlags(GPIO1);
	if(mask&(1U<<21))
	{
		GPIO_PortClearInterruptFlags(GPIO1, 1U << 21);
		if(GPIO_PinRead(GPIO1, 21) == 0)
		{
			GPIO1_Exter_IRQHandler();
		}
	}
	else
	{
		__NOP();
	}
}

static uint8_t touched_flag = 0;

void GPIO3_Combined_0_15_IRQHandler(void)
{
	uint32_t mask=0;

	mask = GPIO_PortGetInterruptFlags(GPIO3);
	if(mask&(1U<<3))
	{
		GPIO_PortClearInterruptFlags(GPIO3, 1U << 3);
		if(GPIO_PinRead(GPIO3, 3)==1)
		{
			touched_flag = 1;

			gt9xx_TouchGUIMasg_Time();
		}
	}
}

void clear_touched_flag(void)
{
	touched_flag = 0;
}

uint8_t is_touched(void)
{
	return touched_flag;
}

void TMR3_IRQHandler(void)
{
    QTMR_ClearStatusFlags(TMR3, kQTMR_Channel_1, kQTMR_CompareFlag);

	 TMR3_IRQHandlerProcess();
}

void TMR4_IRQHandler(void)
{
    QTMR_ClearStatusFlags(TMR4, kQTMR_Channel_0, kQTMR_CompareFlag);

	TMR4_IRQHandlerProcess();
}

void TMR2_IRQHandler(void)
{
    QTMR_ClearStatusFlags(TMR2, kQTMR_Channel_0, kQTMR_CompareFlag);

	TMR2_IRQHandlerProcess();
}

void DMA1_DMA17_IRQHandler(void)
{
	if ((EDMA_GetChannelStatusFlags(DMA0,1)&kEDMA_DoneFlag)==kEDMA_DoneFlag)
	{
		DMA0->CINT = 1;
		DMA0->CERR = 1;
		UARTOUT_MIDI_IRQn();
	}

	if((EDMA_GetChannelStatusFlags(DMA0,17)&kEDMA_DoneFlag)==kEDMA_DoneFlag)
	{
		DMA0->CINT = 17;
		DMA0->CERR = 17;
		DMA0->CDNE = 17;
		UARTIN_MIDI_IRQn(0);
	}
}

void DMA2_DMA18_IRQHandler(void)
{
    if ((EDMA_GetChannelStatusFlags(DMA0, 2U) & kEDMA_InterruptFlag) != 0U)
    {
		DMA0->CINT = 2;
		DMA0->CERR = 2;
		DMA0->CDNE = 2;

		SendIsrProcess();
    }
	if((EDMA_GetChannelStatusFlags(DMA0, 18U) & kEDMA_InterruptFlag) != 0U)
	{
		DMA0->CINT = 18;
		DMA0->CERR = 18;
		DMA0->CDNE = 18;

		ReceiveIsrProcess();
	}
}

void DMA0_DMA16_IRQHandler(void)
{
    if ((EDMA_GetChannelStatusFlags(DMA0, 0U) & kEDMA_InterruptFlag) != 0U)
    {
		DMA0->CINT = 0;
		DMA0->CERR = 0;
		DMA0->CDNE = 0;

		ADC_ETC_DMA0_CH0_IRQ();
    }
	if((EDMA_GetChannelStatusFlags(DMA0, 16U) & kEDMA_InterruptFlag) != 0U)
	{
		DMA0->CINT = 16;
		DMA0->CERR = 16;
		DMA0->CDNE = 16;
	}
}

uint32_t SAI1_TCSR_FRF=0, SAI1_TCSR_FWF_=0;

void SAI1_IRQHandler(void)
{
    if (SAI1->TCSR & I2S_TCSR_FEF_MASK)
    {
        SAI_TxClearStatusFlags(SAI1, kSAI_FIFOErrorFlag);

        SAI_TxSoftwareReset(SAI1, kSAI_ResetTypeFIFO);
    }

    if (SAI1->TCSR & I2S_TCSR_FRF_MASK)
    {
		SAI1_TCSR_FRF++;
    }

    if (SAI1->TCSR & I2S_TCSR_FWF_MASK)
    {
		SAI1_TCSR_FWF_++;
    }
	__NOP();
}
