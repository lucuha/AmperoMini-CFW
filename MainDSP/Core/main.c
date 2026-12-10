/*
 * 初始化 DSP 硬件和音频链路，并在主循环中解析控制消息。
 * Initializes the DSP hardware and audio links and parses control messages in the main loop.
 */

#include "fsl_device_registers.h"
#include "board.h"
#include "pin_mux.h"
#include "fsl_gpio.h"
#include "clock_config.h"
#include "config.h"
#include "MemoryAllocationFunDeclar.h"

#include "time.h" 
#include "fsl_debug_console.h"
#include "app_message.h"
#include "math.h"
#include "w25q64_flexspi.h"
#include "app_state_machine.h"
#include "arm_math.h"
#include "sai1_edma.h"
#include "sai2_edma.h"
#include "fsl_src.h"

#include "audio_pendsv.h"
#ifdef AMPERO_FLEX_CHAIN
#include "noise_profile_store.h"
#endif

#include "lpspi1_dma_slave.h"
#include "spi_audio_master.h"

volatile HardwareParamter_t HardwareParamter;

void HardwareParamterInit(void)
{
	HardwareParamter.SystemCoreClock_MHz = SystemCoreClock;

	SysTick_Config((SystemCoreClock/1000U));
	NVIC_SetPriority(SysTick_IRQn, 0);

	MemoryAllocationInit();

	HardwareParamter.ByPassFlag = 0;
	HardwareParamter.SysTime = 0;
}

int main(void)
{
	BOARD_ConfigMPU();
	BOARD_InitPins();
	BOARD_InitI2C1Pins();
	BOARD_BootClockRUN();

	HardwareParamterInit();	

	ProcessInit();
	uint8_t flash_status = InitFlexSpi();
#ifdef AMPERO_FLEX_CHAIN
	if (!flash_status) NrProfileBoot();
#endif
	Init_PendSV();
	sys_init();

	AudioConfigStatic.AudioInitState = AUDIO_INIT;
	AudioConfigStatic.InitSamplingFrequency = SAMP_FREQ_44_1KHZ;
	AudioConfigStatic.InitFrameSize	= 64;
	Audio_I2S1_Init(AudioConfigStatic.InitSamplingFrequency, 
					AudioConfigStatic.InitFrameSize);

	AudioSPI_Init();
	MP100LpspiSlaveDMAInit();	
	__NOP();

	while(1)
	{
		MIDI_parse();
#ifdef AMPERO_FLEX_CHAIN
		if (!flash_status) NrProfileService();
#else
		(void)flash_status;
#endif
	}
}
