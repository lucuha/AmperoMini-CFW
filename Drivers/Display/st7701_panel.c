/*
 * 通过 GPIO 模拟串行总线，向 ST7701 显示面板发送初始化命令和数据。
 * Sends initialization commands and data to the ST7701 display panel over a GPIO-driven serial bus.
 */

#include "st7701_panel.h"

void LcdDelay(void)
{
	for (int i = 1000; i > 0; i--)
		__NOP();
}

void LCD_SPIwriteInit(void)
{
	SPI_CS_SET();
	SPI_CLK_REST();
	LcdDelay();
}

void SPI_write(uint32_t CmdOrData, uint8_t Val)
{
	SPI_CS_REST();
	SPI_CLK_REST();
	LcdDelay();

	if(CmdOrData == 1)
	{
		SPI_SDI_REST();
	}
	else
	{
		SPI_SDI_SET();
	}

	LcdDelay();
	SPI_CLK_SET();

	LcdDelay();
	for(int bit_offset=0;bit_offset<8;bit_offset++)
	{
		SPI_CLK_REST();
		LcdDelay();
		if(((Val<<bit_offset)&0x80) == 0x00)
		{
			SPI_SDI_REST();
		}
		else
		{
			SPI_SDI_SET();
		}
		LcdDelay();
		SPI_CLK_SET();

		LcdDelay();
	}

	SPI_CS_SET();
	SPI_CLK_REST();
	LcdDelay();
}

void SPI_WriteComm(uint8_t Comm)
{
	SPI_write(1, Comm);
}

void SPI_WriteData(uint8_t Data)
{
	SPI_write(0, Data);
}

void ST7701_PanelInitialCode(void)
{
	LCD_DISPLAY_CHIP_SET(1);
	H_Delay(10);
	LCD_DISPLAY_CHIP_SET(0);
	H_Delay(10);
	LCD_DISPLAY_CHIP_SET(1);
	H_Delay(120);

	SPI_WriteComm(0xFF);
	SPI_WriteData(0x77);
	SPI_WriteData(0x01);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x13);

	SPI_WriteComm(0xEF);
	SPI_WriteData(0x08);

	SPI_WriteComm(0xFF);
	SPI_WriteData(0x77);
	SPI_WriteData(0x01);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x10);

	SPI_WriteComm(0xC0);
	SPI_WriteData(0x63);
	SPI_WriteData(0x00);

	SPI_WriteComm(0xC1);
	SPI_WriteData(0x0A);
	SPI_WriteData(0x0c);

	SPI_WriteComm(0xC2);
	SPI_WriteData(0x01);
	SPI_WriteData(0x07);

	SPI_WriteComm(0xCC);
	SPI_WriteData(0x18);

	SPI_WriteComm(0xB0);
	SPI_WriteData(0x0A);
	SPI_WriteData(0x10);
	SPI_WriteData(0x96);
	SPI_WriteData(0x0E);
	SPI_WriteData(0x11);
	SPI_WriteData(0x06);
	SPI_WriteData(0x06);
	SPI_WriteData(0x0A);
	SPI_WriteData(0x08);
	SPI_WriteData(0x24);
	SPI_WriteData(0x07);
	SPI_WriteData(0x53);
	SPI_WriteData(0x11);
	SPI_WriteData(0x68);
	SPI_WriteData(0xAD);
	SPI_WriteData(0xD1);

	SPI_WriteComm(0xB1);
	SPI_WriteData(0x06);
	SPI_WriteData(0x8D);
	SPI_WriteData(0xD3);
	SPI_WriteData(0x09);
	SPI_WriteData(0x0D);
	SPI_WriteData(0x04);
	SPI_WriteData(0x04);
	SPI_WriteData(0x07);
	SPI_WriteData(0x07);
	SPI_WriteData(0x23);
	SPI_WriteData(0x05);
	SPI_WriteData(0x15);
	SPI_WriteData(0x14);
	SPI_WriteData(0xA7);
	SPI_WriteData(0xAC);
	SPI_WriteData(0x4F);

	SPI_WriteComm(0xFF);
	SPI_WriteData(0x77);
	SPI_WriteData(0x01);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x11);

	SPI_WriteComm(0xB0);
	SPI_WriteData(0x34);

	SPI_WriteComm(0xB1);
	SPI_WriteData(0x45);

	SPI_WriteComm(0xB2);
	SPI_WriteData(0x87);

	SPI_WriteComm(0xB3);
	SPI_WriteData(0x80);

	SPI_WriteComm(0xB5);
	SPI_WriteData(0x49);

	SPI_WriteComm(0xB7);
	SPI_WriteData(0x85);

	SPI_WriteComm(0xB8);
	SPI_WriteData(0x21);

	SPI_WriteComm(0xB9);
	SPI_WriteData(0x10);
	SPI_WriteData(0x1F);

	SPI_WriteComm(0xBB);
	SPI_WriteData(0x03);

	SPI_WriteComm(0xBC);
	SPI_WriteData(0x3E);

	SPI_WriteComm(0xC1);
	SPI_WriteData(0x78);

	SPI_WriteComm(0xC2);
	SPI_WriteData(0x78);

	SPI_WriteComm(0xD0);
	SPI_WriteData(0x88);

	SPI_WriteComm(0xE0);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x02);

	SPI_WriteComm(0xE1);
	SPI_WriteData(0x04);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x05);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x20);
	SPI_WriteData(0x20);

	SPI_WriteComm(0xE2);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);

	SPI_WriteComm(0xE3);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x33);
	SPI_WriteData(0x00);

	SPI_WriteComm(0xE4);
	SPI_WriteData(0x22);
	SPI_WriteData(0x00);

	SPI_WriteComm(0xE5);
	SPI_WriteData(0x04);
	SPI_WriteData(0x34);
	SPI_WriteData(0x9A);
	SPI_WriteData(0xA0);
	SPI_WriteData(0x06);
	SPI_WriteData(0x34);
	SPI_WriteData(0x9A);
	SPI_WriteData(0xA0);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);

	SPI_WriteComm(0xE6);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x33);
	SPI_WriteData(0x00);

	SPI_WriteComm(0xE7);
	SPI_WriteData(0x22);
	SPI_WriteData(0x00);

	SPI_WriteComm(0xE8);
	SPI_WriteData(0x05);
	SPI_WriteData(0x34);
	SPI_WriteData(0x9A);
	SPI_WriteData(0xA0);
	SPI_WriteData(0x07);
	SPI_WriteData(0x34);
	SPI_WriteData(0x9A);
	SPI_WriteData(0xA0);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);

	SPI_WriteComm(0xEB);
	SPI_WriteData(0x02);
	SPI_WriteData(0x00);
	SPI_WriteData(0x40);
	SPI_WriteData(0x40);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteComm(0xEC);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);

	SPI_WriteComm(0xED);
	SPI_WriteData(0xFA);
	SPI_WriteData(0x45);
	SPI_WriteData(0x0B);
	SPI_WriteData(0xFF);
	SPI_WriteData(0xFF);
	SPI_WriteData(0xFF);
	SPI_WriteData(0xFF);
	SPI_WriteData(0xFF);
	SPI_WriteData(0xFF);
	SPI_WriteData(0xFF);
	SPI_WriteData(0xFF);
	SPI_WriteData(0xFF);
	SPI_WriteData(0xFF);
	SPI_WriteData(0xB0);
	SPI_WriteData(0x54);
	SPI_WriteData(0xAF);

	SPI_WriteComm(0xEF);
	SPI_WriteData(0x08);
	SPI_WriteData(0x08);
	SPI_WriteData(0x08);
	SPI_WriteData(0x45);
	SPI_WriteData(0x3F);
	SPI_WriteData(0x54);

	SPI_WriteComm(0xFF);
	SPI_WriteData(0x77);
	SPI_WriteData(0x01);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x13);

	SPI_WriteComm(0xE8);
	SPI_WriteData(0x00);
	SPI_WriteData(0x0E);

	SPI_WriteComm(0x11);

	H_Delay(120);

	SPI_WriteComm(0xE8);
	SPI_WriteData(0x00);
	SPI_WriteData(0x0C);

	H_Delay(10);

	SPI_WriteComm(0xE8);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);

	SPI_WriteComm(0xFF);
	SPI_WriteData(0x77);
	SPI_WriteData(0x01);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);
	SPI_WriteData(0x00);

	SPI_WriteComm(0x3a);
	SPI_WriteData(0x50);

	SPI_WriteComm(0x29);
	H_Delay(20);
}
