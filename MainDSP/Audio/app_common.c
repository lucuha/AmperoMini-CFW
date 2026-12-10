/*
 * 初始化 DSP 应用的算法、消息队列和运行参数。
 * Initializes algorithms, the message queue and runtime parameters for the DSP application.
 */

#include "app.h"
void sys_init(void)
{   
	gpio_pin_config_t drum_sync_pin_config = 
		{kGPIO_DigitalInput, 1, kGPIO_NoIntmode};

	IOMUXC_SetPinMux(DRUM_SYNC_PIN_MODE, 0U);
	IOMUXC_SetPinConfig(DRUM_SYNC_PIN_MODE, 0x1090u);
	GPIO_PinInit(DRUM_SYNC_PORT, DRUM_SYNC_PIN, &drum_sync_pin_config);

    init_algorithm();

    init_msg();

    init_param();

    GainDetectorInit(44100);
}
