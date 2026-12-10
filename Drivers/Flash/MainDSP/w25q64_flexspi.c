/*
 * 配置 DSP 的 FlexSPI 控制器，读取、写入和擦除 W25Q64 闪存。
 * Configures the DSP FlexSPI controller to read, program and erase W25Q64 flash.
 */

#include "w25q64_flexspi.h"

#define EXAMPLE_FLEXSPI FLEXSPI
#define FLASH_SIZE 0x2000
#define EXAMPLE_FLEXSPI_AMBA_BASE FlexSPI_AMBA_BASE
#define FLASH_PAGE_SIZE 256
#define EXAMPLE_SECTOR 0
#define SECTOR_SIZE 0x1000
#define EXAMPLE_FLEXSPI_CLOCK kCLOCK_FlexSpi

#define NOR_CMD_LUT_SEQ_IDX_READ_NORMAL 0
#define NOR_CMD_LUT_SEQ_IDX_READ_FAST 1
#define NOR_CMD_LUT_SEQ_IDX_READ_FAST_QUAD 2
#define NOR_CMD_LUT_SEQ_IDX_WRITEENABLE 3
#define NOR_CMD_LUT_SEQ_IDX_ERASESECTOR 4
#define NOR_CMD_LUT_SEQ_IDX_PAGEPROGRAM_SINGLE 5
#define NOR_CMD_LUT_SEQ_IDX_PAGEPROGRAM_QUAD 6
#define NOR_CMD_LUT_SEQ_IDX_READID 7
#define NOR_CMD_LUT_SEQ_IDX_WRITESTATUSREG 8
#define NOR_CMD_LUT_SEQ_IDX_READSTATUSREG 9
#define NOR_CMD_LUT_SEQ_IDX_UNIQUE_ID 10

#define CUSTOM_LUT_LENGTH 60
#define FLASH_BUSY_STATUS_POL 1
#define FLASH_BUSY_STATUS_OFFSET 0
#define FLASH_ERROR_STATUS_MASK 0x00

flexspi_device_config_t deviceconfig = {
    .flexspiRootClk = 120000000, 
    .flashSize = FLASH_SIZE,
    .CSIntervalUnit = kFLEXSPI_CsIntervalUnit1SckCycle,
    .CSInterval = 2,
    .CSHoldTime = 3,
    .CSSetupTime = 3,
    .dataValidTime = 0,
    .columnspace = 0,
    .enableWordAddress = 0,
    .AWRSeqIndex = 0,
    .AWRSeqNumber = 0,
    .ARDSeqIndex = NOR_CMD_LUT_SEQ_IDX_READ_FAST,
    .ARDSeqNumber = 1,
    .AHBWriteWaitUnit = kFLEXSPI_AhbWriteWaitUnit2AhbCycle,
    .AHBWriteWaitInterval = 0,
};

const uint32_t customLUT[CUSTOM_LUT_LENGTH] = {
	[4 * NOR_CMD_LUT_SEQ_IDX_READ_NORMAL] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_SDR, kFLEXSPI_1PAD, 0x03, kFLEXSPI_Command_RADDR_SDR, kFLEXSPI_1PAD, 0x18),
	[4 * NOR_CMD_LUT_SEQ_IDX_READ_NORMAL + 1] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_READ_SDR, kFLEXSPI_1PAD, 0x04, kFLEXSPI_Command_STOP, kFLEXSPI_1PAD, 0),

	[4 * NOR_CMD_LUT_SEQ_IDX_READ_FAST] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_SDR, kFLEXSPI_1PAD, 0x0B, kFLEXSPI_Command_RADDR_SDR, kFLEXSPI_1PAD, 0x18),
	[4 * NOR_CMD_LUT_SEQ_IDX_READ_FAST + 1] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_DUMMY_SDR, kFLEXSPI_1PAD, 0x08, kFLEXSPI_Command_READ_SDR, kFLEXSPI_1PAD, 0x04),

	[4 * NOR_CMD_LUT_SEQ_IDX_READ_FAST_QUAD] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_SDR, kFLEXSPI_1PAD, 0x6B, kFLEXSPI_Command_RADDR_SDR, kFLEXSPI_1PAD, 0x18),
	[4 * NOR_CMD_LUT_SEQ_IDX_READ_FAST_QUAD + 1] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_DUMMY_SDR, kFLEXSPI_4PAD, 0x08, kFLEXSPI_Command_READ_SDR, kFLEXSPI_4PAD, 0x04),

	[4 * NOR_CMD_LUT_SEQ_IDX_WRITEENABLE] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_SDR, kFLEXSPI_1PAD, 0x06, kFLEXSPI_Command_STOP, kFLEXSPI_1PAD, 0),

	[4 * NOR_CMD_LUT_SEQ_IDX_ERASESECTOR] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_SDR, kFLEXSPI_1PAD, 0x20, kFLEXSPI_Command_RADDR_SDR, kFLEXSPI_1PAD, 0x18),

	[4 * NOR_CMD_LUT_SEQ_IDX_PAGEPROGRAM_SINGLE] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_SDR, kFLEXSPI_1PAD, 0x02, kFLEXSPI_Command_RADDR_SDR, kFLEXSPI_1PAD, 0x18),
	[4 * NOR_CMD_LUT_SEQ_IDX_PAGEPROGRAM_SINGLE + 1] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_WRITE_SDR, kFLEXSPI_1PAD, 0x04, kFLEXSPI_Command_STOP, kFLEXSPI_1PAD, 0),

	[4 * NOR_CMD_LUT_SEQ_IDX_PAGEPROGRAM_QUAD] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_SDR, kFLEXSPI_1PAD, 0x32, kFLEXSPI_Command_RADDR_SDR, kFLEXSPI_1PAD, 0x18),
	[4 * NOR_CMD_LUT_SEQ_IDX_PAGEPROGRAM_QUAD + 1] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_WRITE_SDR, kFLEXSPI_4PAD, 0x04, kFLEXSPI_Command_STOP, kFLEXSPI_1PAD, 0),

	[4 * NOR_CMD_LUT_SEQ_IDX_READID] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_SDR, kFLEXSPI_1PAD, 0xAB, kFLEXSPI_Command_DUMMY_SDR, kFLEXSPI_1PAD, 0x18),
	[4 * NOR_CMD_LUT_SEQ_IDX_READID + 1] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_READ_SDR, kFLEXSPI_1PAD, 0x04, kFLEXSPI_Command_STOP, kFLEXSPI_1PAD, 0),

	[4 * NOR_CMD_LUT_SEQ_IDX_WRITESTATUSREG] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_SDR, kFLEXSPI_1PAD, 0x31, kFLEXSPI_Command_WRITE_SDR, kFLEXSPI_1PAD, 0x04),

	[4 * NOR_CMD_LUT_SEQ_IDX_READSTATUSREG] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_SDR, kFLEXSPI_1PAD, 0x05, kFLEXSPI_Command_READ_SDR, kFLEXSPI_1PAD, 0x04),

	[4 * NOR_CMD_LUT_SEQ_IDX_UNIQUE_ID] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_SDR, kFLEXSPI_1PAD, 0x4B, kFLEXSPI_Command_DUMMY_SDR, kFLEXSPI_1PAD, 0x20),
	[4 * NOR_CMD_LUT_SEQ_IDX_UNIQUE_ID + 1] = FLEXSPI_LUT_SEQ(kFLEXSPI_Command_READ_SDR, kFLEXSPI_1PAD, 0x04, kFLEXSPI_Command_STOP, kFLEXSPI_1PAD, 0),
};

status_t flexspi_nor_write_enable(FLEXSPI_Type *base, uint32_t baseAddr)
{
    flexspi_transfer_t flashXfer;
    status_t status;

    flashXfer.deviceAddress = baseAddr;
    flashXfer.port = kFLEXSPI_PortA1;
    flashXfer.cmdType = kFLEXSPI_Command;
    flashXfer.SeqNumber = 1;
    flashXfer.seqIndex = NOR_CMD_LUT_SEQ_IDX_WRITEENABLE;

    status = FLEXSPI_TransferBlocking(base, &flashXfer);

    return status;
}

status_t flexspi_nor_wait_bus_busy(FLEXSPI_Type *base)
{
    bool isBusy;
    uint32_t readValue;
    status_t status;
    flexspi_transfer_t flashXfer;

    flashXfer.deviceAddress = 0;
    flashXfer.port = kFLEXSPI_PortA1;
    flashXfer.cmdType = kFLEXSPI_Read;
    flashXfer.SeqNumber = 1;
    flashXfer.seqIndex = NOR_CMD_LUT_SEQ_IDX_READSTATUSREG;
    flashXfer.data = &readValue;
    flashXfer.dataSize = 1;

    unsigned remaining = 1000000u;
    do
    {
        if (!remaining--) return kStatus_Timeout;
        status = FLEXSPI_TransferBlocking(base, &flashXfer);

        if (status != kStatus_Success)
        {
            return status;
        }
        if (FLASH_BUSY_STATUS_POL)
        {
            if (readValue & (1U << FLASH_BUSY_STATUS_OFFSET))
            {
                isBusy = true;
            }
            else
            {
                isBusy = false;
            }
        }
        else
        {
            if (readValue & (1U << FLASH_BUSY_STATUS_OFFSET))
            {
                isBusy = false;
            }
            else
            {
                isBusy = true;
            }
        }

        if (readValue & FLASH_ERROR_STATUS_MASK)
        {
            status = kStatus_Fail;
            break;
        }
    } while (isBusy);

    return status;
}

status_t flexspi_nor_flash_erase_sector(FLEXSPI_Type *base, uint32_t address)
{
    status_t status;
    flexspi_transfer_t flashXfer;

    flashXfer.deviceAddress = address;
    flashXfer.port = kFLEXSPI_PortA1;
    flashXfer.cmdType = kFLEXSPI_Command;
    flashXfer.SeqNumber = 1;
    flashXfer.seqIndex = NOR_CMD_LUT_SEQ_IDX_WRITEENABLE;

    status = FLEXSPI_TransferBlocking(base, &flashXfer);

    if (status != kStatus_Success)
    {
        return status;
    }

    flashXfer.deviceAddress = address;
    flashXfer.port = kFLEXSPI_PortA1;
    flashXfer.cmdType = kFLEXSPI_Command;
    flashXfer.SeqNumber = 1;
    flashXfer.seqIndex = NOR_CMD_LUT_SEQ_IDX_ERASESECTOR;
    status = FLEXSPI_TransferBlocking(base, &flashXfer);

    if (status != kStatus_Success)
    {
        return status;
    }

    status = flexspi_nor_wait_bus_busy(base);

    return status;
}

status_t flexspi_nor_flash_single_page_program(FLEXSPI_Type *base, uint32_t dstAddr, const uint32_t *src)
{
    status_t status;
    flexspi_transfer_t flashXfer;

    status = flexspi_nor_write_enable(base, dstAddr);

    if (status != kStatus_Success)
    {
        return status;
    }

    flashXfer.deviceAddress = dstAddr;
    flashXfer.port = kFLEXSPI_PortA1;
    flashXfer.cmdType = kFLEXSPI_Write;
    flashXfer.SeqNumber = 1;
    flashXfer.seqIndex = NOR_CMD_LUT_SEQ_IDX_PAGEPROGRAM_SINGLE;
    flashXfer.data = (uint32_t *)src;
    flashXfer.dataSize = FLASH_PAGE_SIZE;
    status = FLEXSPI_TransferBlocking(base, &flashXfer);

    if (status != kStatus_Success)
    {
        return status;
    }

    status = flexspi_nor_wait_bus_busy(base);

    return status;
}

status_t flexspi_nor_get_unique_id(FLEXSPI_Type *base, uint32_t *vendorId)
{
    flexspi_transfer_t flashXfer;
    flashXfer.deviceAddress = 0;
    flashXfer.port = kFLEXSPI_PortA1;
    flashXfer.cmdType = kFLEXSPI_Read;
    flashXfer.SeqNumber = 1;
    flashXfer.seqIndex = NOR_CMD_LUT_SEQ_IDX_UNIQUE_ID;
    flashXfer.data = (uint32_t *)vendorId;
    flashXfer.dataSize = 8;

    status_t status = FLEXSPI_TransferBlocking(base, &flashXfer);

    return status;
}

uint8_t GET_FLASH_UNIQUE_ID(uint32_t *vendorId)
{
	status_t status;

	status = flexspi_nor_get_unique_id(EXAMPLE_FLEXSPI, vendorId);
	if (status != kStatus_Success)
	{
			return status;
	}
	return status;
}

status_t flexspi_nor_get_vendor_id(FLEXSPI_Type *base, uint8_t *vendorId)
{
    uint32_t temp;
    flexspi_transfer_t flashXfer;
    flashXfer.deviceAddress = 0;
    flashXfer.port = kFLEXSPI_PortA1;
    flashXfer.cmdType = kFLEXSPI_Read;
    flashXfer.SeqNumber = 1;
    flashXfer.seqIndex = NOR_CMD_LUT_SEQ_IDX_READID;
    flashXfer.data = &temp;
    flashXfer.dataSize = 1;

    status_t status = FLEXSPI_TransferBlocking(base, &flashXfer);

    *vendorId = temp;

    return status;
}

status_t flexspi_nor_fast_read_data(FLEXSPI_Type *base, uint32_t dstAddr, uint32_t *pdata, uint32_t size)
{
    flexspi_transfer_t flashXfer;

    flashXfer.deviceAddress = dstAddr;
    flashXfer.port = kFLEXSPI_PortA1;
    flashXfer.cmdType = kFLEXSPI_Read;
    flashXfer.SeqNumber = 1;
    flashXfer.seqIndex = NOR_CMD_LUT_SEQ_IDX_READ_FAST;
    flashXfer.data = pdata;
    flashXfer.dataSize = size;
DisableIRQ(GPIO3_Combined_0_15_IRQn);		
DisableIRQ(DMA2_DMA18_IRQn);
DisableIRQ(LCDIF_IRQn);
DisableIRQ(SAI1_IRQn);
DisableIRQ(TMR2_IRQn);
DisableIRQ(TMR3_IRQn);
DisableIRQ(TMR4_IRQn);
DisableIRQ(ADC1_IRQn);
DisableIRQ(GPIO1_Combined_16_31_IRQn);

    status_t status = FLEXSPI_TransferBlocking(base, &flashXfer);

EnableIRQ(GPIO3_Combined_0_15_IRQn);		
NVIC_EnableIRQ(DMA2_DMA18_IRQn);
NVIC_EnableIRQ(LCDIF_IRQn);
EnableIRQ(SAI1_IRQn);
EnableIRQ(TMR2_IRQn);
EnableIRQ(TMR3_IRQn);
EnableIRQ(TMR4_IRQn);
EnableIRQ(ADC1_IRQn);
EnableIRQ(GPIO1_Combined_16_31_IRQn);
    return status;
}

uint32_t readBuff[256>>2];

void FlashWrite(const uint8_t *data, uint32_t Adder, uint32_t Num)
{
	uint32_t secpos;
	uint16_t secoff;
	uint16_t secremain;	   
 	uint16_t i;  
	uint8_t *j;  

    secpos=Adder/FLASH_PAGE_SIZE;
	secoff=Adder%FLASH_PAGE_SIZE;
	secremain=FLASH_PAGE_SIZE-secoff;

	if(Num<=secremain)
		secremain = Num;

	while(1)
	{
		flexspi_nor_fast_read_data(EXAMPLE_FLEXSPI, 
									secpos*256, 
									readBuff, 
									sizeof(readBuff));
		j = (uint8_t *)readBuff;
		for(i=0;i<secremain;i++)
			j[secoff+i] = data[i];

		flexspi_nor_flash_single_page_program(EXAMPLE_FLEXSPI, secpos*256, (const uint32_t*)readBuff);
		if(Num==secremain)
			break;
		else
		{
			secpos++;
			secoff=0;

			data+=secremain;
			Num-=secremain;
			if(Num>256)
				secremain=256;
			else 
				secremain=Num;
		}
	}
}
uint32_t W25QXX_BUFFER[4096>>2];

uint8_t FlashAnyWrite(const uint8_t *data, uint32_t Adder, uint32_t Num)
{
	uint8_t *j;
	uint32_t i;
	uint8_t needread_flag = 1;
	status_t status;
	uint32_t Sector_start = Adder/SECTOR_SIZE;
	uint32_t Sector_offset = Adder%SECTOR_SIZE;
	uint32_t Sector_remain = SECTOR_SIZE - Sector_offset;
	if(Num <= Sector_remain)
		Sector_remain = Num;
	while(1)
	{
		if(needread_flag)
		{	
			status = flexspi_nor_fast_read_data(EXAMPLE_FLEXSPI,Sector_start*SECTOR_SIZE,W25QXX_BUFFER,SECTOR_SIZE);
			if(status != kStatus_Success)
				return 1;
		}	
		j = (uint8_t *)W25QXX_BUFFER;
		for(i=0;i<Sector_remain;i++)
			j[Sector_offset+i] = data[i];
		status = flexspi_nor_flash_erase_sector(EXAMPLE_FLEXSPI, Sector_start*SECTOR_SIZE);
		if(status != kStatus_Success)
			return 1;
		j = (uint8_t *)W25QXX_BUFFER;
		for(i=0;i<16;i++)
		{
			status = flexspi_nor_flash_single_page_program(EXAMPLE_FLEXSPI, Sector_start*SECTOR_SIZE + i*256, (const uint32_t*)&j[i*256]);
			if(status != kStatus_Success)
				return 1;
		}
		if(Sector_remain == Num)
			return 0;
		else
		{
			Sector_start++;
			Sector_offset = 0;

			data += Sector_remain;
			Num -= Sector_remain;
			if(Num>SECTOR_SIZE)
			{	
				Sector_remain = SECTOR_SIZE;
				needread_flag = 0;
			}	
			else
			{
				Sector_remain = Num;
				needread_flag = 1;
			}	
		}	
	}	
}

uint8_t PageRead(uint32_t adr, uint32_t sz, uint8_t *buf)
{
	status_t status;

	status = flexspi_nor_fast_read_data(EXAMPLE_FLEXSPI, adr, (uint32_t *)buf, sz);
	if(status != kStatus_Success)
    {
        return 1;
    }
	return 0;
}

/* Noise profile I/O uses only the foreground DSP task. The application,
 * overlays and audio assets are RAM-resident; no audio IRQ uses FlexSPI IP. */
uint8_t NrFlashRead(uint32_t adr, uint32_t size, uint8_t *bytes)
{
    flexspi_transfer_t read = {
        .deviceAddress=adr, .port=kFLEXSPI_PortA1, .cmdType=kFLEXSPI_Read,
        .SeqNumber=1, .seqIndex=NOR_CMD_LUT_SEQ_IDX_READ_FAST,
        .data=(uint32_t *)bytes, .dataSize=size
    };
    return FLEXSPI_TransferBlocking(EXAMPLE_FLEXSPI,&read) != kStatus_Success;
}

uint8_t NrFlashProgramPage(uint32_t adr, const uint32_t *words)
{
    return flexspi_nor_flash_single_page_program(EXAMPLE_FLEXSPI, adr, words) != kStatus_Success;
}

uint8_t EraseSectorRT(uint32_t adr)
{
	status_t status;

	status = flexspi_nor_flash_erase_sector(EXAMPLE_FLEXSPI, adr);
    if (status != kStatus_Success)
    {
        return 1;
    }
	return 0;
}

void FlexSPI_InitPins(void) {
	CLOCK_EnableClock(kCLOCK_Iomuxc);

	IOMUXC_SetPinMux(IOMUXC_GPIO_SD_B1_06_FLEXSPIA_SS0_B, 0U); 
	IOMUXC_SetPinMux(IOMUXC_GPIO_SD_B1_07_FLEXSPIA_SCLK, 0U);            
	IOMUXC_SetPinMux(IOMUXC_GPIO_SD_B1_08_FLEXSPIA_DATA00, 0U); 
	IOMUXC_SetPinMux(IOMUXC_GPIO_SD_B1_09_FLEXSPIA_DATA01, 0U); 
	IOMUXC_SetPinMux(IOMUXC_GPIO_SD_B1_10_FLEXSPIA_DATA02, 0U); 
	IOMUXC_SetPinMux(IOMUXC_GPIO_SD_B1_11_FLEXSPIA_DATA03, 0U);       
	IOMUXC_SetPinConfig(IOMUXC_GPIO_SD_B1_06_FLEXSPIA_SS0_B, 0x10F1u); 
	IOMUXC_SetPinConfig(IOMUXC_GPIO_SD_B1_07_FLEXSPIA_SCLK, 0x10F1u);       
	IOMUXC_SetPinConfig(IOMUXC_GPIO_SD_B1_08_FLEXSPIA_DATA00, 0x10F1u); 
	IOMUXC_SetPinConfig(IOMUXC_GPIO_SD_B1_09_FLEXSPIA_DATA01, 0x10F1u); 
	IOMUXC_SetPinConfig(IOMUXC_GPIO_SD_B1_10_FLEXSPIA_DATA02, 0x10F1u); 
	IOMUXC_SetPinConfig(IOMUXC_GPIO_SD_B1_11_FLEXSPIA_DATA03, 0x10F1u);   
}

uint8_t InitFlexSpi(void)
{
    flexspi_config_t config;
    status_t status;
    uint8_t vendorID = 0;

    FlexSPI_InitPins();

    const clock_usb_pll_config_t g_ccmConfigUsbPll = {.loopDivider = 0U};

    CLOCK_InitUsb1Pll(&g_ccmConfigUsbPll);
    CLOCK_InitUsb1Pfd(kCLOCK_Pfd0, 24);
    CLOCK_SetMux(kCLOCK_FlexspiMux, 0x3);
    CLOCK_SetDiv(kCLOCK_FlexspiDiv, 3);

    FLEXSPI_GetDefaultConfig(&config);

    config.ahbConfig.enableAHBPrefetch = true;
    FLEXSPI_Init(EXAMPLE_FLEXSPI, &config);

    FLEXSPI_SetFlashConfig(EXAMPLE_FLEXSPI, &deviceconfig, kFLEXSPI_PortA1);

    FLEXSPI_UpdateLUT(EXAMPLE_FLEXSPI, 0, customLUT, CUSTOM_LUT_LENGTH);

    status = flexspi_nor_get_vendor_id(EXAMPLE_FLEXSPI, &vendorID);

    if (status != kStatus_Success)
    {
        return status;
    }

	return 0;
}
