/*
 * 控制 CS4272 复位并配置其音频接口和工作模式。
 * Controls the CS4272 reset and configures its audio interface and operating mode.
 */

#include "cs4272_codec.h"
#include "gt9xx_touch.h"

#define CODEC_RST_MUX IOMUXC_GPIO_AD_B1_03_GPIO1_IO19
#define CODEC_RST_PORT GPIO1
#define CODEC_RST_PIN 19

#define CODEC_RST_SET()	GPIO_PinWrite(CODEC_RST_PORT, CODEC_RST_PIN, 1U)
#define CODEC_RST()		GPIO_PinWrite(CODEC_RST_PORT, CODEC_RST_PIN, 0U)

uint8_t CS4272Config_44KHz1_48KHz[8][2]={
		{0x07, 0x03},
		{0x01, 0x49},
		{0x02, 0x8C},
		{0x03, 0x29},
		{0x04, 0x00},
		{0x05, 0x00},
		{0x06, 0x10},
		{0x07, 0x02}
};

uint8_t CS4272Config_88KHz2_96KHz[8][2]={
		{0x07, 0x03},
		{0x01, 0xA9},
		{0x02, 0x8C},
		{0x03, 0x26},
		{0x04, 0x00},
		{0x05, 0x00},
		{0x06, 0x10},
		{0x07, 0x02}
};

uint8_t CS4272Config_176KHz4_192KHz[8][2]={
		{0x07, 0x03},
		{0x01, 0xE9},
		{0x02, 0x8C},
		{0x03, 0x26},
		{0x04, 0x00},
		{0x05, 0x00},
		{0x06, 0x10},
		{0x07, 0x02}
};

uint8_t AudioCS4272Init(uint32_t SamplingFrequency, uint16_t FrameSize)
{
	uint8_t i, ret;
	static uint8_t flag=0;

	if(flag==0)
	{
		flag=1;
		gpio_pin_config_t CODEC_RST_config = {kGPIO_DigitalOutput, 0, kGPIO_NoIntmode};

		IOMUXC_SetPinMux(CODEC_RST_MUX, 0U);
		IOMUXC_SetPinConfig(CODEC_RST_MUX, 0x1090u); 	
		GPIO_PinInit(CODEC_RST_PORT, CODEC_RST_PIN, &CODEC_RST_config);

		CODEC_RST();

		H_Delay(50);
		CODEC_RST_SET();

		i2c_CfgGpio();

		switch(SamplingFrequency)
		{
		case SAMP_FREQ_48_0KHZ:
		case SAMP_FREQ_44_1KHZ:

			ret = CS4272_WriteReg(CS4272Config_44KHz1_48KHz[0][0], 
								  CS4272Config_44KHz1_48KHz[0][1]);

			if(ret==0)
				return 1;
			H_Delay(1);
			for(i=0;i<7;i++)
			{
				ret = CS4272_WriteReg(CS4272Config_44KHz1_48KHz[i+1][0], 
									  CS4272Config_44KHz1_48KHz[i+1][1]);
				if(ret==0)
					return 1;
				H_Delay(1);
			}
			H_Delay(3);
			break;
		case SAMP_FREQ_96_0KHZ:
		case SAMP_FREQ_88_2KHZ:
			ret = CS4272_WriteReg(CS4272Config_88KHz2_96KHz[0][0], 
							CS4272Config_88KHz2_96KHz[0][1]);
			if(ret==0)
				return 1;
			H_Delay(1);
			for(i=0;i<7;i++)
			{
				ret = CS4272_WriteReg(CS4272Config_88KHz2_96KHz[i+1][0], 
									  CS4272Config_88KHz2_96KHz[i+1][1]);
				if(ret==0)
					return 1;
				H_Delay(1);
			}
			H_Delay(9);
			break;
		case SAMP_FREQ_192_0KHZ:
		case SAMP_FREQ_176_4KHZ:
			ret = CS4272_WriteReg(CS4272Config_176KHz4_192KHz[0][0], 
								  CS4272Config_176KHz4_192KHz[0][1]);
			if(ret==0)
				return 1;
			H_Delay(1);
			for(i=0;i<7;i++)
			{
				ret = CS4272_WriteReg(CS4272Config_176KHz4_192KHz[i+1][0], 
									  CS4272Config_176KHz4_192KHz[i+1][1]);
				if(ret==0)
					return 1;
				H_Delay(1);
			}
			H_Delay(10);
			break;
		default:
			return 1;
		}
	}
	else
	{
		switch(SamplingFrequency)
		{
		case SAMP_FREQ_48_0KHZ:
		case SAMP_FREQ_44_1KHZ:
			ret = CS4272_WriteReg(CS4272Config_44KHz1_48KHz[1][0], 
								  CS4272Config_44KHz1_48KHz[1][1]);
			if(ret==0)
				return 1;
			break;
		case SAMP_FREQ_96_0KHZ:
		case SAMP_FREQ_88_2KHZ:
			ret = CS4272_WriteReg(CS4272Config_88KHz2_96KHz[1][0], 
								  CS4272Config_88KHz2_96KHz[1][1]);
			if(ret==0)
				return 1;

			break;
		case SAMP_FREQ_192_0KHZ:
		case SAMP_FREQ_176_4KHZ:
			ret = CS4272_WriteReg(CS4272Config_176KHz4_192KHz[1][0], 
								  CS4272Config_176KHz4_192KHz[1][1]);
			if(ret==0)
				return 1;

			break;
		default:
			return 1;
		}
	}
	return 0;
}
