/*
 * 将 DSP 的 LPSPI1 配置为从机，使用 DMA 与 MCU 交换数据包。
 * Configures DSP LPSPI1 as a slave and exchanges packets with the MCU using DMA.
 */

#include "lpspi1_dma_slave.h"

#define LPSPI_IO_SLAVE_FLAG_SET()	GPIO_PinWrite(GPIO3, 16, 1U)
#define LPSPI_IO_SLAVE_FLAG_RESET()	GPIO_PinWrite(GPIO3, 16, 0U)
static void lpspiGPIO_Init(void)
{
	gpio_pin_config_t IO_config = {kGPIO_DigitalOutput, 0, kGPIO_NoIntmode};

	IOMUXC_SetPinMux(IOMUXC_GPIO_SD_B0_04_GPIO3_IO16, 0U);
	IOMUXC_SetPinConfig(IOMUXC_GPIO_SD_B0_04_GPIO3_IO16, 0x1090u);
	GPIO_PinInit(GPIO3, 16, &IO_config);

	IOMUXC_SetPinMux(IOMUXC_GPIO_SD_B0_00_LPSPI1_SCK, 0U);
	IOMUXC_SetPinConfig(IOMUXC_GPIO_SD_B0_00_LPSPI1_SCK, 0x1F0C9u);

	IOMUXC_SetPinMux(IOMUXC_GPIO_SD_B0_01_LPSPI1_PCS0, 0U);
	IOMUXC_SetPinConfig(IOMUXC_GPIO_SD_B0_01_LPSPI1_PCS0, 0x1F0C9u);

	IOMUXC_SetPinMux(IOMUXC_GPIO_SD_B0_02_LPSPI1_SDO, 0U);
	IOMUXC_SetPinConfig(IOMUXC_GPIO_SD_B0_02_LPSPI1_SDO, 0x1F0C9u);

	IOMUXC_SetPinMux(IOMUXC_GPIO_SD_B0_03_LPSPI1_SDI, 0U);
	IOMUXC_SetPinConfig(IOMUXC_GPIO_SD_B0_03_LPSPI1_SDI, 0x10C9u);

	LPSPI_IO_SLAVE_FLAG_RESET();
}

static edma_tcd_t TcdPing_Tx_CH2={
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
void LPSPI_TcdInit_Tx(DMA_Type *Txbase, 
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

static edma_tcd_t TcdPong_Rx_CH18={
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

static edma_handle_t dmaHandleTxlpspi = {0};
static edma_handle_t dmaHandleRxlpspi = {0};
static lpspi_slave_config_t slaveConfig;
__IO uint32_t lpspiState=0;
static __IO uint32_t TransferCompleteFlag=0xffffffff;

static uint8_t SlaveDataBuff[SPI_DATA_PACK_LEN];

uint8_t SlaveSendData(uint8_t *Txdata, uint32_t len);
uint32_t SlaveReceiveData(uint8_t *Rxdata, uint32_t len);

void MP100LpspiSlaveDMAInit(void)
{
	edma_config_t dmaConfig = {0};

	lpspiGPIO_Init();

	CLOCK_SetMux(kCLOCK_LpspiMux, 2);
	CLOCK_SetDiv(kCLOCK_LpspiDiv, 7);

	EDMA_CreateHandle(&dmaHandleTxlpspi, DMA0, 20);
	EDMA_CreateHandle(&dmaHandleRxlpspi, DMA0, 4);

	DMAMUX_SetSource(DMAMUX, 20, kDmaRequestMuxLPSPI1Tx);
	DMAMUX_EnableChannel(DMAMUX, 20);

	DMAMUX_SetSource(DMAMUX, 4, kDmaRequestMuxLPSPI1Rx);
	DMAMUX_EnableChannel(DMAMUX, 4);

	LPSPI_Reset(LPSPI1);
	LPSPI_Deinit(LPSPI1);

	LPSPI_SlaveGetDefaultConfig(&slaveConfig);
	slaveConfig.bitsPerFrame = 8;
	slaveConfig.cpol = kLPSPI_ClockPolarityActiveHigh;
	slaveConfig.cpha = kLPSPI_ClockPhaseSecondEdge;
	slaveConfig.direction = kLPSPI_MsbFirst;
	slaveConfig.dataOutConfig = kLpspiDataOutRetained;
	slaveConfig.pcsActiveHighOrLow = kLPSPI_PcsActiveLow;
	slaveConfig.pinCfg = kLPSPI_SdoInSdiOut;
	slaveConfig.whichPcs = kLPSPI_Pcs0;

	LPSPI_SlaveInit(LPSPI1, &slaveConfig);

	lpspiState = 0;

	NVIC_SetPriority(DMA4_DMA20_IRQn, 1);
	NVIC_EnableIRQ(DMA4_DMA20_IRQn);

	uint32_t len = SPI_DATA_PACK_LEN;
	uint8_t cunTemp = 0;
}

void CompleteIsrProcess(void)
{
	lpspiState = 0;
}

uint32_t SlaveReceiveData(uint8_t *Rxdata, uint32_t len)
{
	if(lpspiState == 0)
	{
		if(SPI_DATA_PACK_LEN < len)
			return 1;

		TransferCompleteFlag = 1;

		LPSPI_TcdInit_Tx(DMA0, 20, Rxdata, SPI_DATA_PACK_LEN);
		LPSPI_TcdInit_Rx(DMA0, 4, Rxdata, SPI_DATA_PACK_LEN, 1);

		LPSPI_EnableDMA(LPSPI1, kLPSPI_RxDmaEnable | kLPSPI_TxDmaEnable);

		LPSPI_ClearStatusFlags(LPSPI1, kLPSPI_AllStatusFlag);
		LPSPI_FlushFifo(LPSPI1, true, true);

		DMA0->CINT = 20; DMA0->CERR = 20; DMA0->CDNE = 20;
		DMA0->CINT = 4; DMA0->CERR = 4; DMA0->CDNE = 4;

		LPSPI_Enable(LPSPI1, true);	

		lpspiState = 1;

		DMA0->SERQ = DMA_SERQ_SERQ(4);
		DMA0->SERQ = DMA_SERQ_SERQ(20);

        LPSPI_IO_SLAVE_FLAG_SET();

		while(lpspiState == 1)
		{
			__NOP();
		}

		LPSPI_DisableDMA(LPSPI1, kLPSPI_RxDmaEnable | kLPSPI_TxDmaEnable);
		LPSPI_Enable(LPSPI1, false);

		return 0;
	}
	return 1;
}

uint8_t SlaveSendData(uint8_t *Txdata, uint32_t len)
{
	static uint16_t DummyVal = 0;

	if(lpspiState == 0)
	{
		if(SPI_DATA_PACK_LEN < len)
			return 1;

		TransferCompleteFlag = 1;

		LPSPI_TcdInit_Tx(DMA0, 20, Txdata, SPI_DATA_PACK_LEN);
		LPSPI_TcdInit_Rx(DMA0, 4, (uint8_t *)&DummyVal, SPI_DATA_PACK_LEN, 0);

		LPSPI_EnableDMA(LPSPI1, kLPSPI_RxDmaEnable | kLPSPI_TxDmaEnable);

		DMA0->CINT = 20; DMA0->CERR = 20; DMA0->CDNE = 20;
		DMA0->CINT = 4; DMA0->CERR = 4; DMA0->CDNE = 4;

		LPSPI_Enable(LPSPI1, true);	

		lpspiState = 1;

		DMA0->SERQ = DMA_SERQ_SERQ(4);
		DMA0->SERQ = DMA_SERQ_SERQ(20);

        LPSPI_IO_SLAVE_FLAG_RESET();

		uint32_t Time1 = GetSysTime();
		while(lpspiState == 1)
		{
			if((GetSysTime() - Time1) > 50)
			{
                lpspiState = 0;
				return 1;
			}
			__NOP();
		}

		LPSPI_DisableDMA(LPSPI1, kLPSPI_RxDmaEnable | kLPSPI_TxDmaEnable);
		LPSPI_Enable(LPSPI1, false);	

		return 0;
	}
	return 1;
}

int SPI_error_cnt;

void MP100LpspiSlaveReset(void)
{
	SPI_error_cnt++;
	LPSPI_DisableDMA(LPSPI1, kLPSPI_RxDmaEnable | kLPSPI_TxDmaEnable);
	LPSPI_Enable(LPSPI1, false);	
	MP100LpspiSlaveDMAInit();				
	lpspiState = 0;
}
