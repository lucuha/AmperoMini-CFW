/*
 * 声明 MCU 侧的 W25Q64 闪存初始化、读写、擦除与标识查询接口。
 * Declares MCU-side W25Q64 flash initialization, read, program, erase and identification functions.
 */

#ifndef __FLEXSPI_W25Q64_H
#define __FLEXSPI_W25Q64_H

#include "fsl_device_registers.h"
#include "fsl_gpio.h"
#include "fsl_flexspi.h"
#include "fsl_iomuxc.h"
#include "config.h"

uint8_t FlashAnyWrite(const uint8_t *data, uint32_t Adder, uint32_t Num);
void FlashWrite(const uint8_t *data, uint32_t Adder, uint32_t Num);
uint8_t PageRead(uint32_t adr, uint32_t sz, uint8_t *buf);
uint8_t EraseSectorRT(uint32_t adr);
uint8_t InitFlexSpiFlash(void);

uint8_t GET_FLASH_UNIQUE_ID(uint32_t *vendorId);

#endif
