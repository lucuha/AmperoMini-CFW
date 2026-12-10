/*
 * 使用 GPIO 实现 I2C 总线时序，并提供设备探测和 CS4272 寄存器写入操作。
 * Implements I2C transactions using GPIO and provides device probing and CS4272 register writes.
 *
 * Based on bsp_i2c_gpio.c V1.0.
 * Copyright (C), 2010-2011, 安富莱电子 www.armfly.com
 */

#include "I2C.h"
#include "config.h"

#define PINMUX_I2C_SCL	IOMUXC_GPIO_SD_B1_04_GPIO3_IO04
#define PINMUX_I2C_SDA	IOMUXC_GPIO_SD_B1_05_GPIO3_IO05
#define GPIO_PORT_I2C	GPIO3
#define I2C_SCL_PIN		4
#define I2C_SDA_PIN		5

#define I2C_SCL_1()  GPIO_PinWrite(GPIO_PORT_I2C, I2C_SCL_PIN, 1U)
#define I2C_SCL_0()  GPIO_PinWrite(GPIO_PORT_I2C, I2C_SCL_PIN, 0U)

#define I2C_SDA_1()  GPIO_PinWrite(GPIO_PORT_I2C, I2C_SDA_PIN, 1U)
#define I2C_SDA_0()  GPIO_PinWrite(GPIO_PORT_I2C, I2C_SDA_PIN, 0U)

#define I2C_SDA_READ()  GetGPIOPin()

inline static void i2c_Delay(void)
{
	uint16_t i;

    for (i = 0; i < (1000*10); i++)
    {
		__asm("nop");
		__asm("nop");
		__asm("nop");
		__asm("nop");
		__asm("nop");
		__asm("nop");
		__asm("nop");
		__asm("nop");
		__asm("nop");
		__asm("nop");
		__asm("nop");
		__asm("nop");
		__asm("nop");
		__asm("nop");
		__asm("nop");
    }
}

uint8_t GetGPIOPin(void)
{
	uint8_t temp=0;

	gpio_pin_config_t in_config = {kGPIO_DigitalInput, 0, kGPIO_NoIntmode};
	GPIO_PinInit(GPIO_PORT_I2C, I2C_SDA_PIN, &in_config);

	temp = GPIO_PinRead(GPIO_PORT_I2C, I2C_SDA_PIN);

	gpio_pin_config_t out_config = {kGPIO_DigitalOutput, 0, kGPIO_NoIntmode};
	GPIO_PinInit(GPIO_PORT_I2C, I2C_SDA_PIN, &out_config);

	return temp;
}

uint8_t CS4272_WriteReg(uint8_t _ucRegAddr, uint8_t _usValue)
{
	uint8_t ucAck;

	i2c_Start();

	i2c_SendByte(CS4272_ADDR | I2C_WR);

	ucAck = i2c_WaitAck();
	if (ucAck == 1)
		return 0;

	i2c_SendByte(_ucRegAddr);

	ucAck = i2c_WaitAck();
	if (ucAck == 1)
		return 0;

	i2c_SendByte(_usValue);

	ucAck = i2c_WaitAck();
	if (ucAck == 1)
		return 0;

	i2c_Stop();

	return 1;
}

void i2c_Start(void)
{
	I2C_SDA_1();
	I2C_SCL_1();
	i2c_Delay();
	I2C_SDA_0();
	i2c_Delay();
	i2c_Delay();
	I2C_SCL_0();
	i2c_Delay();
}

void i2c_Stop(void)
{
	I2C_SDA_0();
	I2C_SCL_1();
	i2c_Delay();
	I2C_SDA_1();
}

void i2c_SendByte(uint8_t _ucByte)
{
	uint8_t i;

	for (i = 0; i < 8; i++)
	{		
		if (_ucByte & 0x80)
		{
			I2C_SDA_1();
		}
		else
		{
			I2C_SDA_0();
		}
		i2c_Delay();
		I2C_SCL_1();
		i2c_Delay();	
		i2c_Delay();	
		I2C_SCL_0();
		if (i == 7)
		{
			 I2C_SDA_1();
		}
		_ucByte <<= 1;
		i2c_Delay();
	}
}

uint8_t i2c_ReadByte(void)
{
	uint8_t i;
	uint8_t value;

	value = 0;
	for (i = 0; i < 8; i++)
	{
		value <<= 1;
		I2C_SCL_1();
		i2c_Delay();
		if (I2C_SDA_READ())
		{
			value++;
		}
		I2C_SCL_0();
		i2c_Delay();
	}
	return value;
}

uint8_t i2c_WaitAck(void)
{
	uint8_t re;

	I2C_SDA_1();

	i2c_Delay();
	I2C_SCL_1();
	i2c_Delay();
	i2c_Delay();
	if (I2C_SDA_READ())
	{
		re = 1;
	}
	else
	{
		re = 0;
	}
	I2C_SCL_0();
	i2c_Delay();

	return re;
}

void i2c_Ack(void)
{
	I2C_SDA_0();
	i2c_Delay();
	I2C_SCL_1();
	i2c_Delay();
	I2C_SCL_0();
	i2c_Delay();
	I2C_SDA_1();
}

void i2c_NAck(void)
{
	I2C_SDA_1();
	i2c_Delay();
	I2C_SCL_1();
	i2c_Delay();
	I2C_SCL_0();
	i2c_Delay();	
}

void i2c_CfgGpio(void)
{
	gpio_pin_config_t out_config = {kGPIO_DigitalOutput, 0, kGPIO_NoIntmode};

	IOMUXC_SetPinMux(PINMUX_I2C_SCL, 0U);
	IOMUXC_SetPinConfig(PINMUX_I2C_SCL, 0x58B0u);
	IOMUXC_SetPinMux(PINMUX_I2C_SDA, 0U);
	IOMUXC_SetPinConfig(PINMUX_I2C_SDA, 0x58B0u);

	GPIO_PinInit(GPIO_PORT_I2C, I2C_SCL_PIN, &out_config);
	GPIO_PinInit(GPIO_PORT_I2C, I2C_SDA_PIN, &out_config);

	i2c_Stop();
}

uint8_t i2c_CheckDevice(uint8_t _Address)
{
	uint8_t ucAck;

	i2c_CfgGpio();
	i2c_Delay();

	i2c_Start();

	i2c_SendByte(_Address | I2C_RD);
	ucAck = i2c_WaitAck();

	i2c_Stop();

	return ucAck;
}
