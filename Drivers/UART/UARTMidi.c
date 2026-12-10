/*
 * 配置串口 MIDI 收发，并借助缓冲区和中断传输 MIDI 字节。
 * Configures serial MIDI I/O and transfers MIDI bytes using buffers and interrupts.
 */

#include "UARTMidi.h"
#include "fsl_lpuart.h"

static lpuart_config_t lpuart1_config;
static lpuart_edma_handle_t g_lpuartEdmaHandle;
static edma_handle_t lpuart1_txdmahandle;
static edma_handle_t lpuart1_rxdmahandle;

uint8_t USART_MIDI_OUTBuff[MIDI_IN_OUTBUFF_SIZE];
uint16_t USART_MIDI_OUTw=0,USART_MIDI_OUTr=0;

uint8_t USART_MIDI_INBuff[MIDI_IN_OUTBUFF_SIZE];
uint16_t USART_MIDI_INw=0,USART_MIDI_INr=0;

AT_NONCACHEABLE2_SECTION_INIT(uint8_t USART_ReceiveBuff[1]);
AT_NONCACHEABLE2_SECTION_INIT(uint8_t USART_TransferBuff[LPUART_REC_LEN]);

void StartUARTIN_MIDI(uint8_t *buff, uint16_t DataLength);

uint16_t LPUART_RX_STA=0;

struct __FILE 
{ 
	int handle; 
}; 

FILE __stdout;       

void _sys_exit(int x) 
{ 
	x = x; 
} 

int fputc(int ch, FILE *f)
{
	while((LPUART1->STAT&LPUART_STAT_TDRE_MASK)==0);
	LPUART1->DATA=(uint8_t)ch;	

	return ch;
}

edma_tcd_t TcdPong_Rx_CH17={
	.SADDR = (uint32_t)((void *)&LPUART1->DATA),
	.SOFF = 0,

	.ATTR = (0<<11) | \
			(0<<8) | \
			(0<<3) | \
			(0<<0) ,

	.NBYTES = 1,
	.SLAST = 0,
	.DADDR = (uint32_t)(&USART_ReceiveBuff[0]),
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
			(0<<3) |\
			(1<<2) |\
			(1<<1) |\
			(0<<0)  ,

	.BITER = (0<<15) |
			 (1<<0)
};

void UartTcdInit_Rx(DMA_Type *base, uint32_t channel, uint32_t FrameSize)
{
	base->TCD[channel].SADDR 		 	= TcdPong_Rx_CH17.SADDR;
	base->TCD[channel].SOFF 		 	= TcdPong_Rx_CH17.SOFF;
	base->TCD[channel].ATTR 		 	= TcdPong_Rx_CH17.ATTR;

	TcdPong_Rx_CH17.NBYTES = 1;
	base->TCD[channel].NBYTES_MLNO 	 	= TcdPong_Rx_CH17.NBYTES;

	base->TCD[channel].SLAST		 	= TcdPong_Rx_CH17.SLAST;

	base->TCD[channel].DADDR 		 	= TcdPong_Rx_CH17.DADDR;
	base->TCD[channel].DOFF 		 	= TcdPong_Rx_CH17.DOFF;

	TcdPong_Rx_CH17.CITER = 0;
	TcdPong_Rx_CH17.CITER &= (~((uint16_t)0x7FFF));
	TcdPong_Rx_CH17.CITER |= (((FrameSize)<<0)&((uint16_t)0x7FFF));
	base->TCD[channel].CITER_ELINKNO 	= TcdPong_Rx_CH17.CITER;

	TcdPong_Rx_CH17.DLAST_SGA = (int32_t)((int32_t)(0)-(int32_t)(FrameSize));
	base->TCD[channel].DLAST_SGA 		= TcdPong_Rx_CH17.DLAST_SGA;

	base->TCD[channel].CSR			 	= 0;
	base->TCD[channel].CSR			 	= TcdPong_Rx_CH17.CSR;

	TcdPong_Rx_CH17.BITER = 0;
	TcdPong_Rx_CH17.BITER &= (~((uint16_t)0x7FFF));
	TcdPong_Rx_CH17.BITER |= (((FrameSize)<<0)&((uint16_t)0x7FFF));
	base->TCD[channel].BITER_ELINKNO 	= TcdPong_Rx_CH17.BITER;
}

uint32_t LPUART_SrcFreqGet(void)
{
    uint32_t freq;

    if(CLOCK_GetMux(kCLOCK_UartMux)==0)
    {
        freq=(CLOCK_GetPllFreq(kCLOCK_PllUsb1)/6U)/(CLOCK_GetDiv(kCLOCK_UartDiv)+1U);
    }
    else
    {
        freq=CLOCK_GetOscFreq()/(CLOCK_GetDiv(kCLOCK_UartDiv)+1U);
    }
    return freq;
}

extern uint32_t LPUART_GetInstance(LPUART_Type *base);
static const clock_ip_name_t new_s_lpuartClock[] = LPUART_CLOCKS;

status_t new_LPUART_Init(LPUART_Type *base, const lpuart_config_t *config, uint32_t srcClock_Hz)
{
#line 139
    assert(config);
    assert(config->baudRate_Bps);
#line 136
#if defined(FSL_FEATURE_LPUART_HAS_FIFO) && FSL_FEATURE_LPUART_HAS_FIFO
#line 142
    assert(FSL_FEATURE_LPUART_FIFO_SIZEn(base) >= config->txFifoWatermark);
    assert(FSL_FEATURE_LPUART_FIFO_SIZEn(base) >= config->rxFifoWatermark);
#line 141
#endif

    uint32_t temp;
    uint16_t sbr, sbrTemp;
    uint32_t osr, osrTemp, tempDiff, calculatedBaud, baudDiff;

    baudDiff = config->baudRate_Bps;
    osr = 0;
    sbr = 0;
    for (osrTemp = 4; osrTemp <= 8; osrTemp++)
    {
        sbrTemp = (srcClock_Hz / (config->baudRate_Bps * osrTemp));
        if (sbrTemp == 0)
        {
            sbrTemp = 1;
        }
        calculatedBaud = (srcClock_Hz / (osrTemp * sbrTemp));

        tempDiff = calculatedBaud - config->baudRate_Bps;

        if (tempDiff > (config->baudRate_Bps - (srcClock_Hz / (osrTemp * (sbrTemp + 1)))))
        {
            tempDiff = config->baudRate_Bps - (srcClock_Hz / (osrTemp * (sbrTemp + 1)));
            sbrTemp++;
        }

        if (tempDiff <= baudDiff)
        {
            baudDiff = tempDiff;
            osr = osrTemp;
            sbr = sbrTemp;
        }
    }

    if (baudDiff > ((config->baudRate_Bps / 100) * 3))
    {
        return kStatus_LPUART_BaudrateNotSupport;
    }

#if !(defined(FSL_SDK_DISABLE_DRIVER_CLOCK_CONTROL) && FSL_SDK_DISABLE_DRIVER_CLOCK_CONTROL)

    uint32_t instance = LPUART_GetInstance(base);

    CLOCK_EnableClock(new_s_lpuartClock[instance]);
#if defined(LPUART_PERIPH_CLOCKS)
    CLOCK_EnableClock(s_lpuartPeriphClocks[instance]);
#endif

#endif

#if defined(FSL_FEATURE_LPUART_HAS_GLOBAL) && FSL_FEATURE_LPUART_HAS_GLOBAL
    LPUART_SoftwareReset(base);
#else
    base->CTRL &= ~(LPUART_CTRL_TE_MASK | LPUART_CTRL_RE_MASK);
#endif

    temp = base->BAUD;

    if ((osr > 3) && (osr < 8))
    {
        temp |= LPUART_BAUD_BOTHEDGE_MASK;
    }

    temp &= ~LPUART_BAUD_OSR_MASK;
    temp |= LPUART_BAUD_OSR(osr - 1);

    temp &= ~LPUART_BAUD_SBR_MASK;
    base->BAUD = temp | LPUART_BAUD_SBR(sbr);

    base->BAUD &= ~LPUART_BAUD_M10_MASK;

    temp = base->CTRL &
           ~(LPUART_CTRL_PE_MASK | LPUART_CTRL_PT_MASK | LPUART_CTRL_M_MASK | LPUART_CTRL_ILT_MASK |
             LPUART_CTRL_IDLECFG_MASK);

    temp |=
        (uint8_t)config->parityMode | LPUART_CTRL_IDLECFG(config->rxIdleConfig) | LPUART_CTRL_ILT(config->rxIdleType);

#if defined(FSL_FEATURE_LPUART_HAS_7BIT_DATA_SUPPORT) && FSL_FEATURE_LPUART_HAS_7BIT_DATA_SUPPORT
    if (kLPUART_SevenDataBits == config->dataBitsCount)
    {
        if (kLPUART_ParityDisabled != config->parityMode)
        {
            temp &= ~LPUART_CTRL_M7_MASK;
        }
        else
        {
            temp |= LPUART_CTRL_M7_MASK;
        }
    }
    else
#endif
    {
        if (kLPUART_ParityDisabled != config->parityMode)
        {
            temp |= LPUART_CTRL_M_MASK;
        }
    }

    base->CTRL = temp;

#if defined(FSL_FEATURE_LPUART_HAS_STOP_BIT_CONFIG_SUPPORT) && FSL_FEATURE_LPUART_HAS_STOP_BIT_CONFIG_SUPPORT
    temp = base->BAUD & ~LPUART_BAUD_SBNS_MASK;
    base->BAUD = temp | LPUART_BAUD_SBNS((uint8_t)config->stopBitCount);
#endif

#if defined(FSL_FEATURE_LPUART_HAS_FIFO) && FSL_FEATURE_LPUART_HAS_FIFO
    base->WATER = (((uint32_t)(config->rxFifoWatermark) << 16) | config->txFifoWatermark);

    base->FIFO |= (LPUART_FIFO_TXFE_MASK | LPUART_FIFO_RXFE_MASK);

    base->FIFO |= (LPUART_FIFO_TXFLUSH_MASK | LPUART_FIFO_RXFLUSH_MASK);
#endif

    temp = (LPUART_STAT_RXEDGIF_MASK | LPUART_STAT_IDLE_MASK | LPUART_STAT_OR_MASK | LPUART_STAT_NF_MASK |
            LPUART_STAT_FE_MASK | LPUART_STAT_PF_MASK);

#if defined(FSL_FEATURE_LPUART_HAS_LIN_BREAK_DETECT) && FSL_FEATURE_LPUART_HAS_LIN_BREAK_DETECT
    temp |= LPUART_STAT_LBKDIF_MASK;
#endif

#if defined(FSL_FEATURE_LPUART_HAS_ADDRESS_MATCHING) && FSL_FEATURE_LPUART_HAS_ADDRESS_MATCHING
    temp |= (LPUART_STAT_MA1F_MASK | LPUART_STAT_MA2F_MASK);
#endif

#if defined(FSL_FEATURE_LPUART_HAS_MODEM_SUPPORT) && FSL_FEATURE_LPUART_HAS_MODEM_SUPPORT
    base->MODIR |= LPUART_MODIR_TXCTSC(config->txCtsConfig) | LPUART_MODIR_TXCTSSRC(config->txCtsSource);
    if (config->enableRxRTS)
    {
        base->MODIR |= LPUART_MODIR_RXRTSE_MASK;
    }
    if (config->enableTxCTS)
    {
        base->MODIR |= LPUART_MODIR_TXCTSE_MASK;
    }
#endif

    if (config->isMsb)
    {
        temp |= LPUART_STAT_MSBF_MASK;
    }
    else
    {
        temp &= ~LPUART_STAT_MSBF_MASK;
    }

    base->STAT |= temp;

    temp = base->CTRL;
    if (config->enableTx)
    {
        temp |= LPUART_CTRL_TE_MASK;
    }

    if (config->enableRx)
    {
        temp |= LPUART_CTRL_RE_MASK;
    }

    base->CTRL = temp;

    return kStatus_Success;
}

void USART_MIDIInit(uint32_t  BaudRate)
{
	uint32_t freq=0;

	CLOCK_EnableClock(kCLOCK_Lpuart1);

	CLOCK_SetMux(kCLOCK_UartMux, 0);
	CLOCK_SetDiv(kCLOCK_UartDiv, 0);

	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B0_12_LPUART1_TX,0U);	
	IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B0_13_LPUART1_RX,0U);	

	IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B0_12_LPUART1_TX,0x1090u); 

	IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B0_13_LPUART1_RX,0xf0b0u);

	freq=LPUART_SrcFreqGet();	

	lpuart1_config.baudRate_Bps=BaudRate;
	lpuart1_config.dataBitsCount=kLPUART_EightDataBits;
	lpuart1_config.stopBitCount=kLPUART_OneStopBit;
	lpuart1_config.parityMode=kLPUART_ParityDisabled;
	lpuart1_config.enableRx=true;
	lpuart1_config.enableTx=true;

	new_LPUART_Init(LPUART1,&lpuart1_config,freq);

	DMAMUX_SetSource(DMAMUX,1,kDmaRequestMuxLPUART1Tx);
	DMAMUX_SetSource(DMAMUX,17,kDmaRequestMuxLPUART1Rx);
	DMAMUX_EnableChannel(DMAMUX,1);
	DMAMUX_EnableChannel(DMAMUX,17);

	EDMA_CreateHandle(&lpuart1_txdmahandle,DMA0,1);
	EDMA_CreateHandle(&lpuart1_rxdmahandle,DMA0,17);

	LPUART_EnableTxDMA(LPUART1,true);
	LPUART_EnableTx(LPUART1, true);

	LPUART_EnableRxDMA(LPUART1,true);
	LPUART_EnableRx(LPUART1, true);

	UartTcdInit_Rx(DMA0, 17, 1);	
	DMA0->CINT = 17;
	DMA0->CERR = 17;
	DMA0->CDNE = 17;	

	DMA0->CINT = 1;
	DMA0->CERR = 1;

	for(USART_MIDI_OUTw=0;USART_MIDI_OUTw<MIDI_IN_OUTBUFF_SIZE;USART_MIDI_OUTw++)
	{
		USART_MIDI_OUTBuff[USART_MIDI_OUTw]=\
		USART_MIDI_INBuff[USART_MIDI_OUTw]=0;
	}
	USART_MIDI_OUTw=0,USART_MIDI_OUTr=0;
	USART_MIDI_INw=0,USART_MIDI_INr=0;

	HardwareParamter.USART_TransferState = STATE_IDE;

	StartUARTIN_MIDI(USART_ReceiveBuff, 1);
}

void StartUARTOUT_MIDI(uint8_t *buff, uint16_t DataLength)
{
	edma_transfer_config_t trans_config;

	HardwareParamter.USART_TransferState = STATE_BUS;

	EDMA_PrepareTransfer(&trans_config,
						USART_TransferBuff,
						1,
						(void *)&LPUART1->DATA,
						1,
						1,
						DataLength,
						kEDMA_MemoryToPeripheral);
	EDMA_SubmitTransfer(&lpuart1_txdmahandle,&trans_config);
	EDMA_StartTransfer(&lpuart1_txdmahandle);
}

void WriteMIDI_OUT_Buff(uint8_t *buff, uint16_t len)
{
	uint16_t i;

	for(i=0;i<len;i++)
	{
		USART_MIDI_OUTBuff[USART_MIDI_OUTw++]= *buff++;
		if(USART_MIDI_OUTw>=MIDI_IN_OUTBUFF_SIZE)
			USART_MIDI_OUTw=0;
	}
	if(HardwareParamter.USART_TransferState == STATE_IDE)
	{
		if(USART_MIDI_OUTw != USART_MIDI_OUTr)
		{
			len = USART_MIDI_OUTw>USART_MIDI_OUTr?
				  (USART_MIDI_OUTw-USART_MIDI_OUTr):
				  ((USART_MIDI_OUTw+MIDI_IN_OUTBUFF_SIZE)-USART_MIDI_OUTr);
			if(len>=64)
				len=64;
			for(i=0;i<len;i++)
			{
				USART_TransferBuff[i]=USART_MIDI_OUTBuff[USART_MIDI_OUTr++];
				if(USART_MIDI_OUTr>=MIDI_IN_OUTBUFF_SIZE)
					USART_MIDI_OUTr=0;
			}
			StartUARTOUT_MIDI(USART_TransferBuff, len);
		}
	}
}

uint32_t UartTimeOutOld,UartTimeOut; 

void UART_MIDI_IN_wr(uint8_t *dat, uint16_t len)
{
	UartTimeOutOld = 0;
	for(int i=0;i<len;i++)
	{
		USART_MIDI_INBuff[USART_MIDI_INw++] = dat[i];
		if(USART_MIDI_INw>=MIDI_IN_OUTBUFF_SIZE)
			USART_MIDI_INw = 0;	
	}
}

uint8_t UART_MIDI_IN_rd(uint8_t *dat, uint16_t *len)
{
    uint8_t i;
    uint16_t coun=0;
	uint32_t TimeOutCount = 0;	
    if(USART_MIDI_INr != USART_MIDI_INw)
    {
			if(USART_MIDI_INBuff[USART_MIDI_INr] < 0x80)
			{
				*len=0;
				USART_MIDI_INr += 1;
				if(USART_MIDI_INr>=MIDI_IN_OUTBUFF_SIZE)
							USART_MIDI_INr=0;

				return 0;
			}

			if(USART_MIDI_INBuff[USART_MIDI_INr]>=0x80 && 
				 USART_MIDI_INBuff[USART_MIDI_INr] < 0xf0)
			{
				switch(USART_MIDI_INBuff[USART_MIDI_INr]&0xf0)
				{
					case 0xB0:
						if((USART_MIDI_INw > USART_MIDI_INr)?
								((USART_MIDI_INw - USART_MIDI_INr) >= 3):
								((USART_MIDI_INw + MIDI_IN_OUTBUFF_SIZE - USART_MIDI_INr)>=3))
							{
								for(i=0;i<3;i++)
								{
										dat[i]=USART_MIDI_INBuff[USART_MIDI_INr++];
										if(USART_MIDI_INr>=MIDI_IN_OUTBUFF_SIZE)
												USART_MIDI_INr=0;
								}
								*len=3;
							}
							break;
					case 0x80:
					case 0x90:   
					case 0xA0:
					case 0xE0:
						*len=0;
						USART_MIDI_INr += 1;
						if(USART_MIDI_INr>=MIDI_IN_OUTBUFF_SIZE)
									USART_MIDI_INr=0;
							break;
					case 0xc0:
					case 0xD0:
							{
								if((USART_MIDI_INw > USART_MIDI_INr)?
									((USART_MIDI_INw - USART_MIDI_INr) >= 2):
									((USART_MIDI_INw + MIDI_IN_OUTBUFF_SIZE - USART_MIDI_INr)>=2))
								{
									for(i=0;i<2;i++)
									{
											dat[i]=USART_MIDI_INBuff[USART_MIDI_INr++];
											if(USART_MIDI_INr>=MIDI_IN_OUTBUFF_SIZE)
													USART_MIDI_INr=0;
									}
									*len=2;
								}
							}
							break;
					default:
							*len=0;
					    USART_MIDI_INr += 1;
							if(USART_MIDI_INr>=MIDI_IN_OUTBUFF_SIZE)
										USART_MIDI_INr=0;
							return 0;
					}
					return 1;
        }
        else if(USART_MIDI_INBuff[USART_MIDI_INr] == 0xf0)
        {
            coun=0;
			uint32_t addr = 0;
			addr = USART_MIDI_INr;
			while(USART_MIDI_INBuff[addr]!=0xf7)
			{
				addr++;
				if(addr == USART_MIDI_INw)
				{
					UartTimeOut = GetSysTime();
					TimeOutCount =  UartTimeOut > UartTimeOutOld?
									UartTimeOut - UartTimeOutOld : UartTimeOutOld - UartTimeOut;
					if(TimeOutCount > 100)
					{
						*len=0;
						USART_MIDI_INr += 1;
						return 0;
					}
					return 0;
				}
			}
            while(USART_MIDI_INBuff[USART_MIDI_INr]!=0xf7)
            {
                dat[coun]=USART_MIDI_INBuff[USART_MIDI_INr++];
                coun++;
								if(USART_MIDI_INr == USART_MIDI_INw)
								{
									break;
								}
                if(USART_MIDI_INr>=MIDI_IN_OUTBUFF_SIZE)
                    USART_MIDI_INr=0;
            }
            dat[coun]=USART_MIDI_INBuff[USART_MIDI_INr++];
            if(USART_MIDI_INr>=MIDI_IN_OUTBUFF_SIZE)
                USART_MIDI_INr=0;

            coun++;
            *len=coun;  

            return 1;
        }
        else if(USART_MIDI_INBuff[USART_MIDI_INr] == 0xff)
        {
            *len = 2 + 1 + USART_MIDI_INBuff[USART_MIDI_INr+2];
            for(i=0;i<*len;i++)
            {
                dat[i]=USART_MIDI_INBuff[USART_MIDI_INr++];
                if(USART_MIDI_INr>=MIDI_IN_OUTBUFF_SIZE)
                    USART_MIDI_INr=0;
            }
            return 1;
        }
        else
        {
            return 0;
        }
    }
    else
    {
        *len=0;
        return 0;
    }
}

void UART_MIDI_IN_BuffRest(void)
{
	USART_MIDI_INw = USART_MIDI_INr = 0;
}

void UARTOUT_MIDI_IRQn(void)
{
	uint16_t len,i;
	if(USART_MIDI_OUTw != USART_MIDI_OUTr)
	{
		len = USART_MIDI_OUTw>USART_MIDI_OUTr?
			  (USART_MIDI_OUTw-USART_MIDI_OUTr):
			  ((USART_MIDI_OUTw+MIDI_IN_OUTBUFF_SIZE)-USART_MIDI_OUTr);
		if(len>=64)
			len=64;
		for(i=0;i<len;i++)
		{
			USART_TransferBuff[i]=USART_MIDI_OUTBuff[USART_MIDI_OUTr++];
			if(USART_MIDI_OUTr>=MIDI_IN_OUTBUFF_SIZE)
				USART_MIDI_OUTr=0;
		}
		StartUARTOUT_MIDI(USART_TransferBuff, len);
	}
	else
	{
		HardwareParamter.USART_TransferState = STATE_IDE;
	}
}

void StartUARTIN_MIDI(uint8_t *buff, uint16_t DataLength)
{
	DMA0->SERQ = DMA_SERQ_SERQ(17);
}

void StopUARTIN_MIDI(void)
{
		DMA0->CERQ = DMA_CERQ_CERQ(17);
}

void UARTIN_MIDI_IRQn(uint8_t IRQnFlag)
{
	if(USART_ReceiveBuff[IRQnFlag]!=0xF8)
	{
		UART_MIDI_IN_wr(&USART_ReceiveBuff[IRQnFlag], 1);
	}
	else
	{
		;
	}
}
