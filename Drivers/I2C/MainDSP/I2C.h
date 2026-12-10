/*
 * 声明 DSP 侧软件 I2C 总线操作及 CS4272 寄存器写入接口。
 * Declares DSP-side operations for the software I2C bus and CS4272 register writes.
 */

#ifndef __I2C_H
#define __I2C_H

#include "fsl_device_registers.h"
#include "fsl_gpio.h"
#include "fsl_flexspi.h"
#include "fsl_iomuxc.h"
#include "config.h"

#define I2C_WR	0
#define I2C_RD	1

#define CS4272_ADDR1		 (0x20)
#define CS4272_ADDR2		 (0x22)

void i2c_Start(void);
void i2c_Stop(void);
void i2c_SendByte(uint8_t _ucByte);
uint8_t i2c_ReadByte(void);
uint8_t i2c_WaitAck(void);
void i2c_Ack(void);
void i2c_NAck(void);

void i2c_CfgGpio(void);
uint8_t CS4272_WriteReg(uint8_t chipAddr,uint8_t _ucRegAddr, uint8_t _usValue);
uint8_t i2c_CheckDevice(uint8_t _Address);

#endif
