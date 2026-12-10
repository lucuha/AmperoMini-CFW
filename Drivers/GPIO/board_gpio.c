/*
 * 配置板级 GPIO，驱动移位寄存器并更新 LED 的常亮与闪烁状态。
 * Configures board GPIO, drives the shift register and updates steady and flashing LED states.
 */

#include "board_gpio.h"
#include "tuner_processing.h"

#define BOARD_GPIO_LED_COUNT 6

static uint8_t LEDState[BOARD_GPIO_LED_COUNT] = {
	LED_STATE_OFF, LED_STATE_OFF, LED_STATE_OFF, LED_STATE_OFF,
	LED_STATE_OFF, LED_STATE_OFF, 
};

static uint32_t flash_ctrl_time_cnt[BOARD_GPIO_LED_COUNT] = {0};
static uint32_t flash_ctrl_time[BOARD_GPIO_LED_COUNT] = {0};
static uint8_t flash_state[BOARD_GPIO_LED_COUNT] = {0};

void IOInit(void)
{
	gpio_pin_config_t shift_register_pin_config[] = {
									 {kGPIO_DigitalOutput, 0, kGPIO_NoIntmode},
									};

	IOMUXC_SetPinMux(PINMUX_LED_595_SRCLK, 0U);
	IOMUXC_SetPinConfig(PINMUX_LED_595_SRCLK, 0x1090u);
	GPIO_PinInit(PINGROUP_LED_595_SRCLK, PININDEX_LED_595_SRCLK, &shift_register_pin_config[0]);

	IOMUXC_SetPinMux(PINMUX_LED_595_RCLK, 0U);
	IOMUXC_SetPinConfig(PINMUX_LED_595_RCLK, 0x1090u);
	GPIO_PinInit(PINGROUP_LED_595_RCLK, PININDEX_LED_595_RCLK, &shift_register_pin_config[0]);

	IOMUXC_SetPinMux(PINMUX_LED_595_SI, 0U);
	IOMUXC_SetPinConfig(PINMUX_LED_595_SI, 0x1090u);
	GPIO_PinInit(PINGROUP_LED_595_SI, PININDEX_LED_595_SI, &shift_register_pin_config[0]);

	gpio_pin_config_t tuner_input_config[] = {{kGPIO_DigitalInput, 0, kGPIO_IntFallingEdge}};

	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B1_05_GPIO1_IO21, 0U);

	GPIO_PinInit(GPIO1, 21, &tuner_input_config[0]);

	GPIO_PortEnableInterrupts(GPIO1, 1U << 21);

	NVIC_SetPriority(GPIO1_Combined_16_31_IRQn, NVIC_EncodePriority(__NVIC_GetPriorityGrouping(), 2, 0));
	EnableIRQ(GPIO1_Combined_16_31_IRQn);
}

void GPIO1_Exter_IRQHandler(void)
{
    static uint32_t previous_tick, previous_ms;
    uint32_t tick=Gettime0_31Bit(), now=GetSysTime();
    /* Unsigned subtraction handles rollover without clearing the timer.
     * The zero period after silence must not be mistaken for a note. */
    uint32_t period=(uint32_t)(now-previous_ms)<=130u ? tick-previous_tick : 0;
    previous_tick=tick;
    previous_ms=now;
    TunerCaptureEdge(period,now);
}

static void IODelay(uint16_t time)
{
	uint16_t i;
	for (i = 0; i < time; i++)
	{
		__asm("nop");
		__asm("nop");
		__asm("nop");
	}
}

void SerialIOProc(uint32_t SIO_Pin, uint8_t IOState, uint8_t UpdateFlag)
{
	uint8_t bit_offset;
	if (UpdateFlag == 0)
	{
		SRCLK_LED_RESET();
		RCLK_LED_RESET();

		HardwareParamter.SerialIOState = SIO_Pin;
		for (bit_offset = 0; bit_offset < 32; bit_offset++)
		{
			if (((HardwareParamter.SerialIOState << bit_offset) & 0x80000000))
			{
				SI_LED_SET();
			}
			else
			{
				SI_LED_RESET();
			}
			IODelay(1);
			SRCLK_LED_SET();
			IODelay(1);
			SRCLK_LED_RESET();
			IODelay(1);
		}
		IODelay(1);
		RCLK_LED_SET();
		IODelay(1);
		RCLK_LED_RESET();
		IODelay(1);
	}
	else if (UpdateFlag == 1)
	{
		SRCLK_LED_RESET();
		RCLK_LED_RESET();

		for (bit_offset = 0; bit_offset < 32; bit_offset++)
		{
			if (((SIO_Pin << bit_offset) & 0x80000000) == 0x80000000)
			{
				if (IOState == 1)
					HardwareParamter.SerialIOState |= (0x80000000 >> bit_offset);
				else
					HardwareParamter.SerialIOState &= (~(0x80000000 >> bit_offset));
			}

			if (((HardwareParamter.SerialIOState << bit_offset) & 0x80000000))
			{
				SI_LED_SET();
			}
			else
			{
				SI_LED_RESET();
			}
			IODelay(1);
			SRCLK_LED_SET();
			IODelay(1);
			SRCLK_LED_RESET();
			IODelay(1);
		}
		IODelay(1);
		RCLK_LED_SET();
		IODelay(1);
		RCLK_LED_RESET();
		IODelay(1);
	}
}

static uint8_t LEDStateON[BOARD_GPIO_LED_COUNT] = {
	0,	0,	0,	0,	0,	0,
};

void LEDProcess1ms(void)
{
	uint8_t led_index, requested_state = 0;
	uint32_t SIO_Pin = 0x00;
	static uint8_t previous_led_state[BOARD_GPIO_LED_COUNT] = {
		0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 
	};
	static uint32_t previous_update_ms = 0;

	uint32_t now_ms = GetSysTime();

	for (led_index = 0; led_index < BOARD_GPIO_LED_COUNT; led_index++)
	{
		requested_state = LEDState[led_index];

		switch (requested_state)
		{
		case LED_STATE_FLASH:
			previous_led_state[led_index] = LEDState[led_index];

			flash_ctrl_time_cnt[led_index] += (now_ms - previous_update_ms);

			if (flash_ctrl_time_cnt[led_index] >= flash_ctrl_time[led_index])
			{
				flash_ctrl_time_cnt[led_index] = 0;

				flash_state[led_index] = !flash_state[led_index];

				SerialIOProc((0x01 << led_index), flash_state[led_index], 1);
			}
			break;
		case LED_STATE_OFF:
			SIO_Pin = 0x00;
			SIO_Pin = (SIO_Pin | (0x01 << led_index));

			if (previous_led_state[led_index] != LEDState[led_index])
			{
				previous_led_state[led_index] = LEDState[led_index];

				SerialIOProc(SIO_Pin, (!LEDStateON[led_index]), 1);
			}
			break;
		case LED_STATE_ON:
			SIO_Pin = 0x00;
			SIO_Pin = (SIO_Pin | (0x01 << led_index));

			if (previous_led_state[led_index] != LEDState[led_index])
			{
				previous_led_state[led_index] = LEDState[led_index];

				SerialIOProc(SIO_Pin, (LEDStateON[led_index]), 1);
			}
			break;
		}
	}
	previous_update_ms = now_ms;
}

void SetLEDState(uint32_t SIO_Pin, uint8_t IOState, uint32_t FlashTime)
{
	for (int led_index = 0; led_index < BOARD_GPIO_LED_COUNT; led_index++)
	{
		if ((SIO_Pin >> led_index) & 0x0001)
		{
			LEDState[led_index] = IOState;
			if (LEDState[led_index] == LED_STATE_FLASH)
			{
				if (flash_ctrl_time[led_index] != FlashTime)
					flash_ctrl_time[led_index] = FlashTime;
				else
					continue;
				flash_state[led_index] = 0;
				flash_ctrl_time_cnt[led_index] = 0;
			}
		}
	}
}
