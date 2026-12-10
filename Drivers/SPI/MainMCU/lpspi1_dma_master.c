/*
 * 将 MCU 的 LPSPI1 配置为主机，使用 DMA 与 DSP 交换数据包。
 * Configures MCU LPSPI1 as a master and exchanges packets with the DSP using DMA.
 */

#include "lpspi1_dma_master.h"

static __IO uint32_t lpspiState=0;

#define PINMUX_SPI1_FLAG IOMUXC_GPIO_AD_B0_11_GPIO1_IO11
#define PINGROUP_SPI1_FLAG GPIO1
#define PININDEX_SPI1_FLAG (11)

#define PINMUX_SPI1_CS IOMUXC_GPIO_SD_B0_01_GPIO3_IO13
#define PINGROUP_SPI1_CS GPIO3
#define PININDEX_SPI1_CS (13)

#define LPSPI_IO_SLAVE_FLAG_READ()	GPIO_PinRead(PINGROUP_SPI1_FLAG, PININDEX_SPI1_FLAG)

#define LPSPI_CS_SET()	GPIO_PinWrite(PINGROUP_SPI1_CS, PININDEX_SPI1_CS, 1U)
#define LPSPI_CS_RESET()	GPIO_PinWrite(PINGROUP_SPI1_CS, PININDEX_SPI1_CS, 0U)

static void lpspiGPIO_Init(void)
{
	gpio_pin_config_t output_config = {kGPIO_DigitalOutput, 1, kGPIO_NoIntmode};

	gpio_pin_config_t input_config = {kGPIO_DigitalInput, 1, kGPIO_NoIntmode};

	#if(DEV_TYPE == DEV_TYPE_AMPERO_MINI)
	IOMUXC_SetPinMux(PINMUX_SPI1_FLAG, 0U);
	IOMUXC_SetPinConfig(PINMUX_SPI1_FLAG, 0x1090u);
	GPIO_PinInit(PINGROUP_SPI1_FLAG, PININDEX_SPI1_FLAG, &input_config);
	#endif

	IOMUXC_SetPinMux(PINMUX_SPI1_CS, 0U);
	IOMUXC_SetPinConfig(PINMUX_SPI1_CS, 0x10C9u);
	GPIO_PinInit(PINGROUP_SPI1_CS, PININDEX_SPI1_CS, &output_config);

	IOMUXC_SetPinMux(IOMUXC_GPIO_SD_B0_00_LPSPI1_SCK, 0U);
	IOMUXC_SetPinConfig(IOMUXC_GPIO_SD_B0_00_LPSPI1_SCK, 0x10C9u);

	IOMUXC_SetPinMux(IOMUXC_GPIO_SD_B0_02_LPSPI1_SDO, 0U);
	IOMUXC_SetPinConfig(IOMUXC_GPIO_SD_B0_02_LPSPI1_SDO, 0x10C9u);

	IOMUXC_SetPinMux(IOMUXC_GPIO_SD_B0_03_LPSPI1_SDI, 0U);
	IOMUXC_SetPinConfig(IOMUXC_GPIO_SD_B0_03_LPSPI1_SDI, 0x1F0C9u);
}

edma_tcd_t TcdPing_Tx_CH2={
	.SADDR = (uint32_t)(NULL),
	.SOFF = 1,

	.ATTR = (0<<11) | \
			(0<<8) | \
			(0<<3) | \
			(0<<0) ,

	.NBYTES = 1,
	.SLAST = 0,
	.DADDR = (uint32_t)(&(LPSPI1->TDR)),
	.DOFF = 0,

	.CITER = (0<<15) |
			 (1<<0) ,

	.DLAST_SGA = 0,

	.CSR = 	(0<<14) |\
			(16<<8) |\
			(0<<7) |\
			(0<<6) |\
			(0<<5) |\
			(0<<4) |\
			(1<<3) |\
			(0<<2) |\
			(1<<1) |\
			(0<<0)  ,

	.BITER = (0<<15) |
			 (1<<0)
};
static void LPSPI_TcdInit_Tx(DMA_Type *Txbase, 
							 uint32_t channel, 
							 uint8_t *data, 
							 uint32_t Size)
{
	Txbase->TCD[channel].SADDR 		 	= (uint32_t)data;
	Txbase->TCD[channel].SOFF 		 	= TcdPing_Tx_CH2.SOFF;
	Txbase->TCD[channel].ATTR 		 	= TcdPing_Tx_CH2.ATTR;

	Txbase->TCD[channel].NBYTES_MLNO 	 	= TcdPing_Tx_CH2.NBYTES;

	Txbase->TCD[channel].SLAST		 	= TcdPing_Tx_CH2.SLAST;

	Txbase->TCD[channel].DADDR 		 	= (uint32_t)(&(LPSPI1->TDR));
	Txbase->TCD[channel].DOFF 		 	= TcdPing_Tx_CH2.DOFF;

	TcdPing_Tx_CH2.CITER = 0;
	TcdPing_Tx_CH2.CITER &= (~((uint16_t)0x7FFF));
	TcdPing_Tx_CH2.CITER |= (((Size)<<0)&((uint16_t)0x7FFF));
	Txbase->TCD[channel].CITER_ELINKNO 	= TcdPing_Tx_CH2.CITER;

	Txbase->TCD[channel].DLAST_SGA 		= TcdPing_Tx_CH2.DLAST_SGA;

	Txbase->TCD[channel].CSR			 	= 0;
	Txbase->TCD[channel].CSR			 	= TcdPing_Tx_CH2.CSR;

	TcdPing_Tx_CH2.BITER = 0;
	TcdPing_Tx_CH2.BITER &= (~((uint16_t)0x7FFF));
	TcdPing_Tx_CH2.BITER |= (((Size)<<0)&((uint16_t)0x7FFF));
	Txbase->TCD[channel].BITER_ELINKNO 	= TcdPing_Tx_CH2.BITER;
}

edma_tcd_t TcdPong_Rx_CH18={
	.SADDR = (uint32_t)(&(LPSPI1->RDR)),
	.SOFF = 0,

	.ATTR = (0<<11) | \
			(0<<8) | \
			(0<<3) | \
			(0<<0) ,

	.NBYTES = 1,
	.SLAST = 0,
	.DADDR = (uint32_t)(NULL),
	.DOFF = 1,

	.CITER = (0<<15) |
			 (1<<0) ,

	.DLAST_SGA = 0,

	.CSR = 	(0<<14) |\
			(0<<8) |\
			(0<<7) |\
			(0<<6) |\
			(0<<5) |\
			(0<<4) |\
			(1<<3) |\
			(0<<2) |\
			(1<<1) |\
			(0<<0)  ,

	.BITER = (0<<15) |
			 (1<<0)
};
static void LPSPI_TcdInit_Rx(DMA_Type *Rxbase, 
							 uint32_t channel, 
							 uint8_t *data, 
							 uint32_t Size,
							 uint8_t flag)
{
	Rxbase->TCD[channel].SADDR 		 	= (uint32_t)(&(LPSPI1->RDR));
	Rxbase->TCD[channel].SOFF 		 	= TcdPong_Rx_CH18.SOFF;
	Rxbase->TCD[channel].ATTR 		 	= TcdPong_Rx_CH18.ATTR;

	Rxbase->TCD[channel].NBYTES_MLNO 	 	= TcdPong_Rx_CH18.NBYTES;

	Rxbase->TCD[channel].SLAST		 	= TcdPong_Rx_CH18.SLAST;

	Rxbase->TCD[channel].DADDR 		 	= (uint32_t)data;
	TcdPong_Rx_CH18.DOFF = (flag==0?0:1);
	Rxbase->TCD[channel].DOFF 		 	= TcdPong_Rx_CH18.DOFF;

	TcdPong_Rx_CH18.CITER = 0;
	TcdPong_Rx_CH18.CITER &= (~((uint16_t)0x7FFF));
	TcdPong_Rx_CH18.CITER |= (((Size)<<0)&((uint16_t)0x7FFF));
	Rxbase->TCD[channel].CITER_ELINKNO 	= TcdPong_Rx_CH18.CITER;

	Rxbase->TCD[channel].DLAST_SGA 		= TcdPong_Rx_CH18.DLAST_SGA;

	Rxbase->TCD[channel].CSR			 	= 0;
	Rxbase->TCD[channel].CSR			 	= TcdPong_Rx_CH18.CSR;

	TcdPong_Rx_CH18.BITER = 0;
	TcdPong_Rx_CH18.BITER &= (~((uint16_t)0x7FFF));
	TcdPong_Rx_CH18.BITER |= (((Size)<<0)&((uint16_t)0x7FFF));
	Rxbase->TCD[channel].BITER_ELINKNO 	= TcdPong_Rx_CH18.BITER;
}

void delay1(void)
{
    volatile uint32_t i = 0;
    for (i = 0; i < 1000000; ++i)
    {
        __asm("NOP");
    }
}

edma_handle_t dmaHandleTxlpspi = {0};
edma_handle_t dmaHandleRxlpspi = {0};

__IO uint8_t TastData[10*1024] = {
	0x55,0x55,0x55,0x55,
	0x55,0x55,0x55,0x55,
};

void MP100LpspiDMAInit(void)
{
	static lpspi_master_config_t masterConfig;
	uint32_t srcClock_Hz;

	lpspiGPIO_Init();

    CLOCK_SetMux(kCLOCK_LpspiMux, 2);
    CLOCK_SetDiv(kCLOCK_LpspiDiv, 7);

	srcClock_Hz = ((CLOCK_GetFreq(kCLOCK_SysPllClk)) / (7 + 1U));

    EDMA_CreateHandle(&dmaHandleTxlpspi, DMA0, 2);
	EDMA_CreateHandle(&dmaHandleRxlpspi, DMA0, 18);

    DMAMUX_SetSource(DMAMUX, 2, kDmaRequestMuxLPSPI1Tx);
    DMAMUX_EnableChannel(DMAMUX, 2);

	DMAMUX_SetSource(DMAMUX, 18, kDmaRequestMuxLPSPI1Rx);
	DMAMUX_EnableChannel(DMAMUX, 18);

	LPSPI_Reset(LPSPI1);
	LPSPI_Deinit(LPSPI1);

	LPSPI_MasterGetDefaultConfig(&masterConfig);
	masterConfig.baudRate = 15000000;
	masterConfig.bitsPerFrame = 8;
	masterConfig.cpol = kLPSPI_ClockPolarityActiveHigh;
	masterConfig.cpha = kLPSPI_ClockPhaseSecondEdge;
	masterConfig.direction = kLPSPI_MsbFirst;

    masterConfig.pcsToSckDelayInNanoSec = 0;
    masterConfig.lastSckToPcsDelayInNanoSec = 0;
    masterConfig.betweenTransferDelayInNanoSec = 0;

    masterConfig.whichPcs = kLPSPI_Pcs0;
    masterConfig.pcsActiveHighOrLow = kLPSPI_PcsActiveLow;

    masterConfig.pinCfg = kLPSPI_SdiInSdoOut;
    masterConfig.dataOutConfig = kLpspiDataOutRetained;

	LPSPI_MasterInit(LPSPI1, &masterConfig, srcClock_Hz);

	lpspiState = 0;

	NVIC_SetPriority(DMA2_DMA18_IRQn, NVIC_EncodePriority(__NVIC_GetPriorityGrouping(), 1, 0));
	NVIC_EnableIRQ(DMA2_DMA18_IRQn);
}

void SendIsrProcess(void)
{
	__NOP();
}

void ReceiveIsrProcess(void)
{
	lpspiState = 0;
}

uint8_t SendData(uint8_t *data, uint32_t len, uint8_t flag)
{
	static uint16_t DummyVal;

	if(lpspiState == 0)
	{
		uint32_t Time1 = GetSysTime();
		while(1)
		{
			if((LPSPI_IO_SLAVE_FLAG_READ() == 1))
				break;
			if((GetSysTime() - Time1) > 50)
			{
				__NOP();
			  return 1;
			}
		}
		LPSPI_CS_RESET();

		LPSPI_TcdInit_Tx(DMA0, 2, data, len);
		LPSPI_TcdInit_Rx(DMA0, 18, (uint8_t *)&DummyVal, len, 0);

		LPSPI_EnableDMA(LPSPI1, kLPSPI_RxDmaEnable | kLPSPI_TxDmaEnable);

		LPSPI_FlushFifo(LPSPI1, true, true);

		DMA0->CINT = 2; DMA0->CERR = 2; DMA0->CDNE = 2;

		DMA0->CINT = 18; DMA0->CERR = 18; DMA0->CDNE = 18;

		LPSPI_Enable(LPSPI1, true);

		lpspiState = 1;

		DMA0->SERQ = DMA_SERQ_SERQ(18);
		DMA0->SERQ = DMA_SERQ_SERQ(2);

		if(flag == 1)
		{
			uint32_t Time1 = GetSysTime();
			while(lpspiState == 1)
			{
				if((GetSysTime() - Time1)>1000)
				{
					lpspiState = 0;
					return 1;
				}
				__NOP();
			}
		}

		LPSPI_DisableDMA(LPSPI1, kLPSPI_RxDmaEnable | kLPSPI_TxDmaEnable);
		LPSPI_Enable(LPSPI1, false);

		LPSPI_CS_SET();
		return 0;
	}
	else
		return 1;
}

uint8_t ReceiveData(uint8_t *data, uint32_t len, uint8_t flag)
{
	uint8_t _err = 0;
	if(lpspiState == 0)
	{
		uint32_t Time1 = GetSysTime();
		while(1)
		{
			if((LPSPI_IO_SLAVE_FLAG_READ() == 0))
				break;
			if((GetSysTime() - Time1) > 50)
			{
				__NOP();
			    _err = 1;
				break;
			}
		}
		LPSPI_CS_RESET();

		LPSPI_TcdInit_Tx(DMA0, 2, data, len);
		LPSPI_TcdInit_Rx(DMA0, 18, data, len, 1);

		LPSPI_EnableDMA(LPSPI1, kLPSPI_RxDmaEnable | kLPSPI_TxDmaEnable);

		DMA0->CINT = 2; DMA0->CERR = 2; DMA0->CDNE = 2;

		DMA0->CINT = 18; DMA0->CERR = 18; DMA0->CDNE = 18;

		LPSPI_Enable(LPSPI1, true);	

		lpspiState = 1;

		DMA0->SERQ = DMA_SERQ_SERQ(18);
		DMA0->SERQ = DMA_SERQ_SERQ(2);

		if(flag == 1)
		{
			uint32_t Time1 = GetSysTime();
			while(lpspiState == 1)
			{
				if((GetSysTime() - Time1)>1000)
				{
					lpspiState = 0;
					return 1;
				}
				__NOP();
			}
		}

		LPSPI_DisableDMA(LPSPI1, kLPSPI_RxDmaEnable | kLPSPI_TxDmaEnable);
		LPSPI_Enable(LPSPI1, false);

		LPSPI_CS_SET();

		return _err;
	}
	else
		return 1;
}
