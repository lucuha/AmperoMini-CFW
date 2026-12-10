/*
 * 通过寄存器访问配置 PCM3168 多通道音频编解码器。
 * Configures the PCM3168 multichannel audio codec through its registers.
 */

#include "pcm3168_codec.h"

#include "fsl_gpio.h"
#include "fsl_lpi2c.h"
#include "fsl_iomuxc.h"

#include "board_gpio.h"

#define PCM3168_LPI2C_BASE_ADDR (LPI2C1_BASE)

#define PCM3168_LPI2C_CLOCK_SOURCE_SELECT (0U)
#define PCM3168_LPI2C_CLOCK_SOURCE_DIVIDER (5U)
#define PCM3168_LPI2C_CLOCK_FREQUENCY ((CLOCK_GetFreq(kCLOCK_Usb1PllClk) / 8) / (PCM3168_LPI2C_CLOCK_SOURCE_DIVIDER + 1U))

#define PCM3168_LPI2C_MASTER_CLOCK_FREQUENCY PCM3168_LPI2C_CLOCK_FREQUENCY
#define WAIT_TIME                    10U

#define PCM3168_LPI2C_MASTER ((LPI2C_Type *)PCM3168_LPI2C_BASE_ADDR)

#define PCM3168_LPI2C_MASTER_SLAVE_ADDR_7BIT 0x44U
#define PCM3168_LPI2C_BAUDRATE               100000U
#define PCM3168_LPI2C_DATA_LENGTH            60U

#if(DEV_TYPE == DEV_TYPE_AMPERO_MINI)
#define CODEC_PCM3168_RST_PORT	GPIO1
#define CODEC_PCM3168_RST_PIN	19
#endif

#if(DEV_TYPE == DEV_TYPE_AMPERO_MINI)
#define CODEC_PCM3168_RST_SET()	GPIO_PinWrite(CODEC_PCM3168_RST_PORT, CODEC_PCM3168_RST_PIN, 1U)
#define CODEC_PCM3168_RST()		GPIO_PinWrite(CODEC_PCM3168_RST_PORT, CODEC_PCM3168_RST_PIN, 0U)
#endif
uint8_t g_master_rxBuff[PCM3168_LPI2C_DATA_LENGTH];

status_t pcm3168WriteReg(uint8_t reg,uint8_t data);
status_t pcm3168ReadReg(uint8_t reg,uint8_t *data);

const uint8_t pcm3168_registers[][2]=
{
{0x40, 0xC1},
{0x41, 0xA0},
{0x42, 0x00},
{0x43, 0x00},
{0x44, 0x00},
{0x46, 0x00},
{0x48, 0xFF},
{0x49, 0xFF},
{0x4A, 0xFF},
{0x4B, 0xFF},
{0x4C, 0xFF},
{0x4D, 0xFF},
{0x4E, 0xFF},
{0x4F, 0xFF},
{0x50, 0x01},
{0x51, 0x00},
{0x52, 0x00},
{0x53, 0x00},
{0x54, 0x00},
{0x55, 0x00},
{0x57, 0x00},
{0x59, 0xD7},
{0x5A, 0xD7},
{0x5B, 0xD7},
{0x5C, 0xD7},
{0x5D, 0xD7},
{0x5E, 0xD7},
};

status_t pcm3168Init(void)
{
	status_t transfer_status = kStatus_Fail;
	lpi2c_master_config_t masterConfig;

	CLOCK_SetMux(kCLOCK_Lpi2cMux, PCM3168_LPI2C_CLOCK_SOURCE_SELECT);
	CLOCK_SetDiv(kCLOCK_Lpi2cDiv, PCM3168_LPI2C_CLOCK_SOURCE_DIVIDER);

	CODEC_PCM3168_RST();
    H_Delay(50);

	CODEC_PCM3168_RST_SET();
    H_Delay(50);

	for (uint32_t i = 0U; i < PCM3168_LPI2C_DATA_LENGTH - 1U; i++)
    {
        g_master_rxBuff[i] = 0;
    }

    LPI2C_MasterGetDefaultConfig(&masterConfig);

    masterConfig.baudRate_Hz = PCM3168_LPI2C_BAUDRATE;

    LPI2C_MasterInit(PCM3168_LPI2C_MASTER, &masterConfig, PCM3168_LPI2C_MASTER_CLOCK_FREQUENCY);

	for(uint8_t register_index=0;register_index<sizeof(pcm3168_registers)/2;register_index++)
	{
		transfer_status = pcm3168WriteReg(pcm3168_registers[register_index][0],pcm3168_registers[register_index][1]);
		if (transfer_status != kStatus_Success)
		{
			while(1);
		}
	}

    H_Delay(50);

	for(uint8_t register_index=0;register_index<sizeof(pcm3168_registers)/2;register_index++)
	{
		transfer_status = pcm3168ReadReg(pcm3168_registers[register_index][0],(uint8_t *)&g_master_rxBuff[register_index]);
		if (transfer_status != kStatus_Success)
		{
			while(1);
		}
	}

	return 0;
}

status_t pcm3168WriteReg(uint8_t reg,uint8_t data)
{
	status_t transfer_status        = kStatus_Fail;
	size_t tx_fifo_count        = 0xFFU;
	if (kStatus_Success == LPI2C_MasterStart(PCM3168_LPI2C_MASTER, PCM3168_LPI2C_MASTER_SLAVE_ADDR_7BIT, kLPI2C_Write))
	{
		LPI2C_MasterGetFifoCounts(PCM3168_LPI2C_MASTER, NULL, &tx_fifo_count);
		while (tx_fifo_count)
		{
			LPI2C_MasterGetFifoCounts(PCM3168_LPI2C_MASTER, NULL, &tx_fifo_count);
		}
		if (LPI2C_MasterGetStatusFlags(PCM3168_LPI2C_MASTER) & kLPI2C_MasterNackDetectFlag)
		{
			return kStatus_LPI2C_Nak;
		}

		transfer_status = LPI2C_MasterSend(PCM3168_LPI2C_MASTER, &reg, 1);
		if (transfer_status != kStatus_Success)
		{
			return -1;
		}

		transfer_status = LPI2C_MasterSend(PCM3168_LPI2C_MASTER, &data, 1);
		if (transfer_status != kStatus_Success)
		{
			return -1;
		}

		transfer_status = LPI2C_MasterStop(PCM3168_LPI2C_MASTER);
		if (transfer_status != kStatus_Success)
		{
			return -1;
		}
	}
	return 0;
}

status_t pcm3168ReadReg(uint8_t reg,uint8_t *data)
{
	status_t transfer_status        = kStatus_Fail;
	size_t tx_fifo_count        = 0xFFU;

	if (kStatus_Success == LPI2C_MasterStart(PCM3168_LPI2C_MASTER, PCM3168_LPI2C_MASTER_SLAVE_ADDR_7BIT, kLPI2C_Write))
	{
		LPI2C_MasterGetFifoCounts(PCM3168_LPI2C_MASTER, NULL, &tx_fifo_count);
		while (tx_fifo_count)
		{
			LPI2C_MasterGetFifoCounts(PCM3168_LPI2C_MASTER, NULL, &tx_fifo_count);
		}
		while (LPI2C_MasterGetStatusFlags(PCM3168_LPI2C_MASTER) & kLPI2C_MasterNackDetectFlag)
		{
		}

		transfer_status = LPI2C_MasterSend(PCM3168_LPI2C_MASTER, &reg, 1);
		if (transfer_status != kStatus_Success)
		{
			return -1;
		}

		transfer_status = LPI2C_MasterRepeatedStart(PCM3168_LPI2C_MASTER, PCM3168_LPI2C_MASTER_SLAVE_ADDR_7BIT, kLPI2C_Read);
		if (transfer_status != kStatus_Success)
		{
			return -1;
		}

		transfer_status = LPI2C_MasterReceive(PCM3168_LPI2C_MASTER, data, 1);
		if (transfer_status != kStatus_Success)
		{
			return -1;
		}

		transfer_status = LPI2C_MasterStop(PCM3168_LPI2C_MASTER);
		if (transfer_status != kStatus_Success)
		{
			return -1;
		}
	}
	return 0;
}
