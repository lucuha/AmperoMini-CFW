/*
 * 初始化 MCU 板载外设与应用，并在主循环中处理界面和通信任务。
 * Initializes the MCU peripherals and application and services interface and communication tasks in the main loop.
 */

#include "fsl_device_registers.h"
#include "emwin_support.h"
#include "board.h"
#include "pin_mux.h"
#include "fsl_gpio.h"
#include "clock_config.h"
#include "config.h"
#include "MemoryAllocationFunDeclar.h"

#include "UARTMidi.h"
#include "adc_sampling.h"
#include "key.h"
#include "encoder.h"
#include "time.h" 
#include "board_gpio.h"
#include "fsl_debug_console.h"
#include "tuner_processing.h"
#include "GUI.h"
#include "app_message.h"
#include "math.h"
#include "w25q64_flexspi.h"
#include "app_state_machine.h"
#include "arm_math.h"
#include "sai1_edma.h"
#include "USBD_MIDI.h"
#include "pcm3168_codec.h"

#include "fsl_src.h"

#include "dsp_overload_warning.h"
#include "diagnostic_dialog.h"

#include "SpiAudio.h"
#ifdef AMPERO_FLEX_PRIMARY
#include "flexible_preset.h"
#endif

wchar_t *temp = (wchar_t *)"中文";

volatile HardwareParamter_t HardwareParamter;
IRWav_t IRWav;
CloneNam_t CloneNam;

void HardwareParamterInit(void)
{
	HardwareParamter.SystemCoreClock_MHz = SystemCoreClock;

	SysTick_Config((SystemCoreClock/1000U));
	NVIC_SetPriority(SysTick_IRQn, NVIC_EncodePriority(__NVIC_GetPriorityGrouping(), 0, 0));

	HardwareParamter.ByPassFlag = 0;
	HardwareParamter.TimeTaskFlag = 0;
	HardwareParamter.SysTime = 0;
}

static void DMA_global_init(DMA_Type *DMA_buf[], uint8_t DMA_number)
{
	edma_config_t dmaConfig = {0};
	EDMA_GetDefaultConfig(&dmaConfig);

	for(int i = 0; i < DMA_number; i++)
	{
		EDMA_Deinit(DMA_buf[i]);
		EDMA_Init(DMA_buf[i], &dmaConfig);
	}

	DMAMUX_Init(DMAMUX);
}

uint32_t PresetParaSize = sizeof(PresetPara_t);
uint32_t GlobalParaSize = sizeof(GlobalPara_t);
uint8_t ReturnVal=0;
uint8_t sleeptime[9] = {0,1,5,10,20,30,40,50,60};

int main(void)
{
    NVIC_SetPriorityGrouping(4);

	uint16_t Backlight = 0;
    BOARD_ConfigMPU();
    BOARD_BootClockRUN();
    BOARD_Init_Lcd_Pins();

	DMA_Type *DMA_buf[1] = {DMA0};
	DMA_global_init(DMA_buf, 1);

	HardwareParamterInit();

	InitFlexSpiFlash();
	LanguageDisplayInit();

	HardwareParamter.TouchConfig = 0;

	MainLCDInit();

	KEY_Init();

	ADCInit();
	IOInit();

	HardwareParamter.Tuner.CunFreq = TimerInit();
	Timer2TaskInit(100);
	Timer4DrumInit(500);

	USBMIDI_Init();
	USB_APPInit();

	AudioCS4272Init(SAMP_FREQ_44_1KHZ, 0);

	BOARD_Init_Touch_Codec_Pins();

    gt9xx_RT_Init();

    AudioDeveiveInit();

	ProcessInit();

    AudioProcessInit();

	SetSleepTime(HardwareParamter.GlobalPara.Reserve[DISPLAY_SLEEP_TIME]);
	HardwareParamter.sleep_time_cnt = 0;

	ADC_Porcess_Data_Init();
	SetGlobalVol(GetADVal(ADC0_3));
	while(1)
	{
		StateMsgProcess();
#ifdef AMPERO_FLEX_PRIMARY
        FlexPrimaryPollLearn(HardwareParamter.SysTime);
        FlexPrimaryExpressionPoll(HardwareParamter.SysTime);
#endif

		USB_Volume_GainCalculate();
		MIDI_IN_EncodingSend();
		MIDI_OUT_Process();
		if(HardwareParamter.SleepTime != 0)
		{
			if((HardwareParamter.sleep_time_cnt >= HardwareParamter.SleepTime))
			{
				GetLCDBacklight(&Backlight);
				if(Backlight == 1)
				{
					SetLCDBacklight(0);
				}
				HardwareParamter.sleep_time_cnt = 0;
			}
		}
		else
		{
			HardwareParamter.sleep_time_cnt = 0;
		}
		MIDIOrder1ms();

		GuiProc1ms();

		if(HardwareParamter.TimeTaskFlag>=1)
		{
			ResourcesWarning1ms();

			AlogParaPro_1ms();

			DisableIRQ(TMR2_IRQn);
			HardwareParamter.TimeTaskFlag = 0;
			EnableIRQ(TMR2_IRQn);
		}
	}
}
