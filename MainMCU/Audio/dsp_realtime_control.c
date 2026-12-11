/*
 * 通过 SPI 与 DSP 交换控制数据，并管理复位、静音和鼓机同步引脚。
 * Exchanges control data with the DSP over SPI and manages reset, mute and drum synchronization pins.
 */

#include "dsp_realtime_control.h"
#include "fsl_edma.h"
#include "fsl_lpspi_cmsis.h"

#define ADSP_RST_SET()	    GPIO_PinWrite(ADSP_RST_PORT, ADSP_RST_PIN, 1U)
#define ADSP_RST_CLEAN()    GPIO_PinWrite(ADSP_RST_PORT, ADSP_RST_PIN, 0U)

#if(DEV_TYPE == DEV_TYPE_AMPERO_MINI)
#define DRUM_SYNC_PIN_MODE  IOMUXC_GPIO_AD_B0_10_GPIO1_IO10
#define DRUM_SYNC_PORT      GPIO1
#define DRUM_SYNC_PIN       10
#endif

#define DRIVER_MASTER_SPI Driver_SPI1
#define EXAMPLE_LPSPI_MASTER_IRQN (LPSPI1_IRQn)
#define EXAMPLE_LPSPI_DEALY_COUNT 0xfffffU
#define EXAMPLE_LPSPI_MASTER_DMA_MUX_BASEADDR DMAMUX
#define EXAMPLE_LPSPI_MASTER_DMA_BASEADDR DMA0

#define EXAMPLE_LPSPI_CLOCK_SOURCE_SELECT (1U)
#define EXAMPLE_LPSPI_CLOCK_SOURCE_DIVIDER (7U)

#define EXAMPLE_LPSPI_CLOCK_FREQ (CLOCK_GetFreq(kCLOCK_Usb1PllPfd0Clk) / (EXAMPLE_LPSPI_CLOCK_SOURCE_DIVIDER + 1U))
#define TRANSFER_SIZE 1U

#define LPSPI_TIMEOUT_MS 200U

#define SPI_BUFF_LEN 96
#define FW_DATA_LEN 8300

#define MIDI_HEAD_SIZE (17U)
#define MIDI_TAIL_SIZE (5U)

#define MIDI_REQUEST_DATA 0x11
#define MIDI_SEND_DATA 0x12
#define MIDI_ACK 0x13

typedef enum _SPI_CMD_ADDR
{
    ADDR_SET_WORK_STATE = 0x30010001,
    ADDR_GET_WORK_STATE,
    ADDR_SET_ALGOR,
    ADDR_GET_ALGOR,
    ADDR_LOAD_IR_DATA,
    ADDR_READ_IR_DATA,
    ADDR_LOAD_CLONE_DATA,
    ADDR_READ_CLONE_DATA,
    ADDR_GET_ALGOR_OFFON,
    ADDR_SET_PRESET_PARA,
    ADDR_GET_PRESET_PARA,
    ADDR_SET_PARA,
    ADDR_GET_PARA,
    ADDR_GET_TAMTEMPO,
    ADDR_SET_TAMTEMPO,
    ADDR_GET_PATCH_VOL,
    ADDR_SET_PATCH_VOL,
    ADDR_GET_GLOBAL_VOL,
    ADDR_SET_GLOBAL_VOL,
    ADDR_GET_DRUM_VOL,
    ADDR_SET_DRUM_VOL,
    ADDR_GET_BYPASS_TYPE,
    ADDR_SET_BYPASS_TYPE,
    ADDR_GET_TRAIL_OFFON,
    ADDR_SET_TRAIL_OFFON,
    ADDR_GET_EXT_PARA,
    ADDR_SET_ALGOR_PARAM,
    ADDR_GET_ALGOR_PARAM,
    ADDR_GET_PAL_VOL,
    ADDR_SET_PAL_VOL,
    ADDR_GET_USB_REC_SELECT,
    ADDR_SET_USB_REC_SELECT,
    ADDR_GET_AUDIO_PROCESS_TIME,
    ADDR_GET_INPUT_GAIN,
    ADDR_SET_INPUT_GAIN,
    ADDR_GET_ALGOR_SEQUENCE,
    ADDR_SET_ALGOR_SEQUENCE,
    ADDR_GET_CAB_ISOLATE,
    ADDR_SET_CAB_ISOLATE,
    ADDR_SET_DRUM_BPM,
    ADDR_SET_GLOBAL_EQ,
    ADDR_GET_GLOBAL_EQ,
    ADDR_SET_PAL_POSITION,

    ADDR_GET_LOOP_PLAY_VOL = 0x30020001,
    ADDR_SET_LOOP_PLAY_VOL,
    ADDR_GET_LOOP_REC_VOL,
    ADDR_SET_LOOP_REC_VOL,
    ADDR_GET_LOOP_PRE_POST,
    ADDR_SET_LOOP_PRE_POST,
    ADDR_GET_LOOP_STATE,
    ADDR_SET_LOOP_STATE,
    ADDR_GET_LOOP_PLAY_SPEED,
    ADDR_SET_LOOP_PLAY_SPEED,
    ADDR_GET_LOOP_PLAY_ORDER,
    ADDR_SET_LOOP_PLAY_ORDER,
    ADDR_GET_LOOP_REC_TIME,
    ADDR_GET_LOOP_PLAY_PROGRESS,
    ADDR_SET_DRUMLOOP_SYNC,
    ADDR_GET_DRUMLOOP_SYNC,
    ADDR_LOOP_UNDO,
    ADDR_LOOP_REDO,
    ADDR_CLEAR_LOOP_DATA,
    ADDR_GET_CAB_STATE,
    ADDR_SET_CAB_STATE,
    ADDR_GET_VERSIONS,

    ADDR_BOOT_SELECT = 0x30030001,
    ADDR_UPDATE_FW,
    ADDR_CHECK_RUN,
    ADDR_CHECK_DRUM_PIN,

    ADDR_MAX
}SPI_CMD_ADDR;

typedef struct _algorithm_list_struct
{
    uint16_t a_bank;
    uint16_t a_pach;
    uint16_t off_on;
    uint16_t bypass_type;
    uint16_t param_val[ALGOR_PARA_NUM];
    uint16_t ext_param_val[5];
}algorithm_list_struct; 

typedef struct _sys_param_struct
{
    uint8_t work_state;
    uint8_t algorithm_init_flag;
    uint16_t global_vol;
    uint16_t algorithm_vol;
    uint16_t drum_vol;
    uint16_t looper_vol;
    uint16_t looper_pre_post;
    uint16_t looper_state;
    uint16_t looper_play_speed;
    uint16_t looper_play_order;
    uint16_t looper_max_time;
    uint16_t looper_time;
    uint16_t cab_state;
    uint16_t tap_tempo[5];
    uint8_t firmware_versions[32];
}sys_param_struct;

void LPSPI_MasterSignalEvent_t(uint32_t event);

static void SPI_PackageData(uint8_t *pack, uint8_t cmd, uint32_t addr, const uint16_t size);
static uint8_t SPI_ParseData(uint8_t *ack, uint32_t addr, const uint16_t size);

volatile bool isTransferCompleted = false;
volatile bool isMasterOnTransmit = false;
volatile bool isMasterOnReceive = false;

volatile uint32_t lpspi_send_timer;
volatile uint32_t lpspi_rec_timer;

AT_NONCACHEABLE2_SECTION_INIT(uint8_t SPI_RecPack[SPI_BUFF_LEN]);
AT_NONCACHEABLE2_SECTION_INIT(uint8_t SPI_SendPack[SPI_BUFF_LEN]);

void AnalogPowerPinInit(void)
{
}

void AnalogPowerPinON(void)
{
}

void AnalogPowerPinOFF(void)
{
}

void MutePinInit(void)
{    
}

void MutePinOFF(void)
{
}

void MutePinON(void)
{
}

void SPI_FlagPinInit(void)
{
}

uint32_t ReadSPI_Flag(void)
{
	return 0;
}

void ADSP_RstPinInit(void)
{
}

void ADSP_Enable(void)
{
}

void ADSP_Disable(void)
{
}

void DrumSyncPinInit(void)
{    
    gpio_pin_config_t MUTE_CTL_config = {kGPIO_DigitalOutput, 0, kGPIO_NoIntmode};
    IOMUXC_SetPinMux(DRUM_SYNC_PIN_MODE, 0U);
    IOMUXC_SetPinConfig(DRUM_SYNC_PIN_MODE, 0x1090u);     
    GPIO_PinInit(DRUM_SYNC_PORT, DRUM_SYNC_PIN, &MUTE_CTL_config);
}

void DrumSyncPin(uint8_t SyncOutState)
{
    GPIO_PinWrite(DRUM_SYNC_PORT, DRUM_SYNC_PIN, SyncOutState);
}

void LPSPI1_InitPins(void) 
{
}

void LPSPI1_DeinitPins(void) 
{
}

uint32_t LPSPI1_GetFreq(void)
{
    return EXAMPLE_LPSPI_CLOCK_FREQ;
}

void LPSPI_MasterSignalEvent_t(uint32_t event)
{
}

void ControlSPI_Init(uint32_t SPI_Freq)
{
	MP100LpspiDMAInit();
}

static uint8_t SPI_SendData(uint8_t *data, uint32_t size, uint8_t flag)
{
	return SendData(data, size, flag);
}

int spi_error_cnt = 0;

static uint8_t SPI_StartRxData(uint8_t *data, uint32_t size, uint8_t flag)
{       
    if(ReceiveData(data, size, flag))
    {
		spi_error_cnt++;
        H_Delay(50);
    }

	return 0;
}

static void SPI_PackageData(uint8_t *pack, uint8_t cmd, uint32_t addr, const uint16_t size)
{
    uint16_t check = 0;
    pack[0] = 0xF0;
    pack[1] = 0x21;
    pack[2] = 0x25;
    pack[3] = 0x00;
    pack[4] = 0x4D;
    pack[5] = 0x50;
    pack[6] = 0x2D;
    pack[7] = 0x64;
    pack[8] = cmd;
    pack[9] = addr & 0x000000ff; 
    pack[10] = (addr >> 8) & 0x000000ff; 
    pack[11] = (addr >> 16) & 0x000000ff; 
    pack[12] = (addr >> 24) & 0x000000ff;
    pack[13] = (uint8_t)((size - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE) & 0x000f);
    pack[14] = (uint8_t)(((size - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE) >> 4) & 0x000f);  
    pack[15] = (uint8_t)(((size - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE) >> 8) & 0x000f);  
    pack[16] = (uint8_t)(((size - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE) >> 12) & 0x000f);

    for(int i = 0 ; i < (size  - MIDI_TAIL_SIZE) ; i++)
    {
        check += pack[i];
    }
    check = check & 0x0000ffff;
    pack[size - 5] = (uint8_t )(check & 0x000f);
    pack[size - 4] = (uint8_t )(check >> 4) & 0x000f;  
    pack[size - 3] = (uint8_t )(check >> 8) & 0x000f;  
    pack[size - 2] = (uint8_t )(check >> 12) & 0x000f;  
    pack[size - 1] = 0xF7;
}

uint8_t error_id = 0;

static uint8_t SPI_ParseData(uint8_t *rec_data, uint32_t addr, const uint16_t size)
{
    uint8_t error = 1;
    uint32_t tmp_addr = 0;
    uint16_t check = 0;
    uint16_t check_tmp = 0;

    if(rec_data[0] != 0xF0)
    {
        error_id = 1;
        goto _ERROR;
    }
    if(rec_data[1] != 0x21 || rec_data[2] != 0x25)
    {
        error_id = 2;
        goto _ERROR;
    }
    if(rec_data[3] != 0x00)
    {
        error_id = 3;
        goto _ERROR;
    }
    if(rec_data[4] != 0x4D || rec_data[5] != 0x50 || rec_data[6] != 0x2D || rec_data[7] != 0x64)
    {
        error_id = 4;
        goto _ERROR;
    }

    tmp_addr = (uint32_t)rec_data[9] & 0x000000ff;  
    tmp_addr |= ((uint32_t)rec_data[10] << 8) & 0x0000ff00; 
    tmp_addr |= ((uint32_t)rec_data[11] << 16) & 0x00ff0000; 
    tmp_addr |= ((uint32_t)rec_data[12] << 24) & 0xff000000;   
    if(tmp_addr != addr)
    {
        error_id = 5;
        goto _ERROR;
    }

    for(int i = 0 ; i < (size - MIDI_TAIL_SIZE) ; i++)
    {
        check = (check + (uint16_t)rec_data[i]) & 0xffff;
    }
    check_tmp = (uint16_t)rec_data[size - 5] & 0x000f;
    check_tmp |= (uint16_t)(rec_data[size - 4] << 4) & 0x00f0;
    check_tmp |= (uint16_t)(rec_data[size - 3] << 8) & 0x0f00;
    check_tmp |= (uint16_t)(rec_data[size - 2] << 12) & 0xf000;
    if(check_tmp != check)
    {
        error_id = 6;
        goto _ERROR;
    }

    if(rec_data[size - 1] != 0xF7)
    {
        error_id = 7;
        goto _ERROR;
    }

    return error;

_ERROR: 
    error = 0;
    return error;
}

void SPI_delay(int time)
{
}

uint8_t ADSP_SetWorkState(uint8_t State)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = State & 0x0f;
    SPI_SendPack[count++] = (State >> 4) & 0x0f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_WORK_STATE, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0; 

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_WORK_STATE, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }

    return ack;
}

uint8_t ADSP_GetWorkState(uint8_t *State)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_WORK_STATE, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_WORK_STATE, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *State = SPI_RecPack[count++] & 0x0f;
        *State |= (SPI_RecPack[count++] << 4) & 0xf0;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetAlgorParam(uint16_t AlgorType, uint16_t Algor, uint16_t OFFON, uint16_t *Param)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)AlgorType & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 12) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)Algor & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 12) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)OFFON & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(OFFON >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(OFFON >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(OFFON >> 12) & 0x000f;
    for(int i = 0 ; i < ALGOR_PARA_NUM ; i++)
    {
        SPI_SendPack[count++] = (uint8_t)Param[i] & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(Param[i] >> 4) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(Param[i] >> 8) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(Param[i] >> 12) & 0x000f;
    }
    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_ALGOR_PARAM, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_ALGOR_PARAM, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetAlgorParam(uint16_t AlgorType, uint16_t Algor, __IO uint16_t *OFFON, uint16_t *Param)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)AlgorType & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 12) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)Algor & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_ALGOR_PARAM, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_ALGOR_PARAM, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *OFFON = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *OFFON |= (uint16_t)SPI_RecPack[count++] <<4 & 0x00f0; 
        *OFFON |= (uint16_t)SPI_RecPack[count++] <<8 & 0x0f00; 
        *OFFON |= (uint16_t)SPI_RecPack[count++] <<12 & 0xf000; 
        for(int i = 0 ; i < ALGOR_PARA_NUM ; i++)
        {
            Param[i] = (uint16_t)SPI_RecPack[count++] & 0x000f;
            Param[i] |= (uint16_t)SPI_RecPack[count++] <<4 & 0x00f0; 
            Param[i] |= (uint16_t)SPI_RecPack[count++] <<8 & 0x0f00; 
            Param[i] |= (uint16_t)SPI_RecPack[count++] <<12 & 0xf000; 
        }
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetAlgor(uint16_t AlgorType, uint16_t Algor, uint16_t OFFON)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)AlgorType & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 12) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)Algor & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 12) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)OFFON & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(OFFON >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(OFFON >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(OFFON >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_ALGOR, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_ALGOR, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetAlgor(uint16_t AlgorType, uint16_t Algor, __IO uint16_t *OFFON)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)AlgorType & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 12) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)Algor & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_ALGOR, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_ALGOR, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *OFFON = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *OFFON |= (uint16_t)SPI_RecPack[count++] <<4 & 0x00f0; 
        *OFFON |= (uint16_t)SPI_RecPack[count++] <<8 & 0x0f00; 
        *OFFON |= (uint16_t)SPI_RecPack[count++] <<12 & 0xf000; 
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_LoadIRData(uint8_t *IRData, uint32_t Size)
{
    uint8_t ack = 0;
    uint16_t count = 0;
    uint8_t IR_package_id = 0;
	uint8_t cnt = 0;
	StopTouchRead();

    for(int i = 0 ; i < 128 ; i++)
    {
        cnt = 10;
        while(cnt)
        {
            cnt--;
            memset(SPI_SendPack, 0, SPI_BUFF_LEN);
            memset(SPI_RecPack, 0, SPI_BUFF_LEN);

            count = MIDI_HEAD_SIZE;
            IR_package_id++;
            SPI_SendPack[count++] = IR_package_id & 0x0f;
            SPI_SendPack[count++] = (IR_package_id >> 4) & 0x0f;
            for(int j = 0 ; j < 32 ; j++)
            {
                SPI_SendPack[count++] = IRData[i*32+j] & 0x0f;
                SPI_SendPack[count++] = (IRData[i*32+j] >> 4) & 0x0f;
            }

            SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_LOAD_IR_DATA, SPI_BUFF_LEN);

            if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

            SPI_delay(100);
            if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

            ack = SPI_RecPack[MIDI_HEAD_SIZE];
            if(!SPI_ParseData(SPI_RecPack, ADDR_LOAD_IR_DATA, SPI_BUFF_LEN) || !ack)
            {
                IR_package_id--;
                ack = 0;
                SPI_delay(1000); 
            }  
            else
            {
                break;  
            }
        }
        if(cnt == 0)
        {
            ack = 0;
            break;
        }
        SPI_delay(100);
    }

	StartTouchRead();

    return ack;
}

uint8_t ADSP_ReadIRData(uint8_t *IRData, uint32_t *Size)
{
    uint8_t ack = 0;
    uint16_t count = 0;
    uint8_t IR_package_id = 0;
    uint8_t tmp_id = 0;

	StopTouchRead();

    for(int i = 0 ; i < 128 ;)
    {
        memset(SPI_SendPack, 0, SPI_BUFF_LEN);
        memset(SPI_RecPack, 0, SPI_BUFF_LEN);

        count = MIDI_HEAD_SIZE;
        IR_package_id++;
        SPI_SendPack[count++] = IR_package_id & 0x0f;
        SPI_SendPack[count++] = (IR_package_id >> 4) & 0x0f;

        SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_READ_IR_DATA, SPI_BUFF_LEN);

        if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

        SPI_delay(100);
        if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

        if(SPI_ParseData(SPI_RecPack, ADDR_READ_IR_DATA, SPI_BUFF_LEN))
        {
            count = MIDI_HEAD_SIZE;
            tmp_id = SPI_RecPack[count++] & 0x0f;
            tmp_id |= (SPI_RecPack[count++] << 4) & 0xf0;
            tmp_id-=1;
            for(int i = 0 ; i < 32 ; i++)
            {
                IRData[tmp_id*32+i] = SPI_RecPack[count++] & 0x0f;
                IRData[tmp_id*32+i] |= (SPI_RecPack[count++] << 4) & 0xf0;  
            }
            i++;
            ack = 1;
        }
        else
        {
            IR_package_id--;
            ack = 0;
        }
        SPI_delay(100);
    }

	StartTouchRead();

    return ack;
}

uint8_t ADSP_LoadCloneData(uint8_t *CloneData, uint32_t Size)
{
    uint8_t ack = 0;
    uint16_t count = 0;
    uint8_t Clone_package_id = 0;
	uint8_t cnt = 0;
	StopTouchRead();

    for(int i = 0 ; i < 256 ; i++)
    {
        cnt = 10;
        while(cnt)
        {
            cnt--;
            memset(SPI_SendPack, 0, SPI_BUFF_LEN);
            memset(SPI_RecPack, 0, SPI_BUFF_LEN);

            count = MIDI_HEAD_SIZE;
            Clone_package_id++;
            SPI_SendPack[count++] = Clone_package_id & 0x0f;
            SPI_SendPack[count++] = (Clone_package_id >> 4) & 0x0f;
            for(int j = 0 ; j < 32 ; j++)
            {
                SPI_SendPack[count++] = CloneData[i*32+j] & 0x0f;
                SPI_SendPack[count++] = (CloneData[i*32+j] >> 4) & 0x0f;
            }

            SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_LOAD_CLONE_DATA, SPI_BUFF_LEN);

            if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

            SPI_delay(100);
            if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

            ack = SPI_RecPack[MIDI_HEAD_SIZE];
            if(!SPI_ParseData(SPI_RecPack, ADDR_LOAD_CLONE_DATA, SPI_BUFF_LEN) || !ack)
            {
                Clone_package_id--;
                ack = 0;
                SPI_delay(1000); 
            }  
            else
            {
                break;  
            }
        }
        if(cnt == 0)
        {
            ack = 0;
            break;
        }
        SPI_delay(100);
    }

	StartTouchRead();

    return ack;
}

uint8_t ADSP_ReadCloneData(uint8_t *CloneData, uint32_t *Size)
{
    uint8_t ack = 0;
    uint16_t count = 0;
    uint8_t Clone_package_id = 0;
    uint8_t tmp_id = 0;

	StopTouchRead();

    for(int i = 0 ; i < 256 ;)
    {
        memset(SPI_SendPack, 0, SPI_BUFF_LEN);
        memset(SPI_RecPack, 0, SPI_BUFF_LEN);

        count = MIDI_HEAD_SIZE;
        Clone_package_id++;
        SPI_SendPack[count++] = Clone_package_id & 0x0f;
        SPI_SendPack[count++] = (Clone_package_id >> 4) & 0x0f;

        SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_READ_CLONE_DATA, SPI_BUFF_LEN);

        if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

        SPI_delay(100);
        if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

        if(SPI_ParseData(SPI_RecPack, ADDR_READ_CLONE_DATA, SPI_BUFF_LEN))
        {
            count = MIDI_HEAD_SIZE;
            tmp_id = SPI_RecPack[count++] & 0x0f;
            tmp_id |= (SPI_RecPack[count++] << 4) & 0xf0;
            tmp_id-=1;  
            for(int i = 0 ; i < 32 ; i++)
            {
                CloneData[tmp_id*32+i] = SPI_RecPack[count++] & 0x0f;
                CloneData[tmp_id*32+i] |= (SPI_RecPack[count++] << 4) & 0xf0;  
            }
            i++;
            ack = 1;
        }
        else
        {
            Clone_package_id--;
            ack = 0;
        }
        SPI_delay(100);
    }

	StartTouchRead();

    return ack;
}

uint8_t ADSP_GetAlgorOFFON(__IO uint16_t *ModelOFFON)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_ALGOR_OFFON, SPI_BUFF_LEN);
	StopTouchRead();

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    count = MIDI_HEAD_SIZE;
    if(SPI_ParseData(SPI_RecPack, ADDR_GET_ALGOR_OFFON, SPI_BUFF_LEN))
    {
        for(int i = 0 ; i < ALGOR_TYPE_NUM ; i++)
        {
            ModelOFFON[i] = (uint16_t)SPI_RecPack[count++] & 0x000f;
            ModelOFFON[i] |= ((uint16_t)SPI_RecPack[count++] <<4) & 0x00f0; 
            ModelOFFON[i] |= ((uint16_t)SPI_RecPack[count++] <<8) & 0x0f00; 
            ModelOFFON[i] |= ((uint16_t)SPI_RecPack[count++] <<12) & 0xf000; 
        }
        ack = 1;

		StartTouchRead();		
        return ack;
    }

	StartTouchRead();

    return ack;
}

uint8_t ADSP_SetPresetPara(ADSPSharePara_t PresetData)
{
    uint8_t ack = 0;
    uint16_t count = 0;
    uint8_t package_id = 0;
    uint8_t cnt = 0;
	StopTouchRead();

    cnt = 10;
    while(cnt)
    {
        cnt--;
        memset(SPI_SendPack, 0, SPI_BUFF_LEN);
        memset(SPI_RecPack, 0, SPI_BUFF_LEN);

        count = MIDI_HEAD_SIZE;
        package_id++; 
        SPI_SendPack[count++] = package_id;
        SPI_SendPack[count++] = (uint8_t)PresetData.ALgorVol & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.ALgorVol>> 4) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.ALgorVol>> 8) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.ALgorVol>> 12) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)PresetData.PedalVol & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.PedalVol>> 4) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.PedalVol>> 8) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.PedalVol>> 12) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)PresetData.LoopState & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.LoopState >> 4) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.LoopState >> 8) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.LoopState >> 12) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)PresetData.LoopPRE_POST & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.LoopPRE_POST >> 4) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.LoopPRE_POST >> 8) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.LoopPRE_POST >> 12) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)PresetData.LoopSPD & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.LoopSPD >> 4) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.LoopSPD >> 8) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.LoopSPD >> 12) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)PresetData.LoopRVE & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.LoopRVE >> 4) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.LoopRVE >> 8) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.LoopRVE >> 12) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)PresetData.LoopTime & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.LoopTime >> 4) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.LoopTime >> 8) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(PresetData.LoopTime >> 12) & 0x000f;

        SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_PRESET_PARA, SPI_BUFF_LEN);

        if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

        SPI_delay(100);
        if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

        if(SPI_ParseData(SPI_RecPack, ADDR_SET_PRESET_PARA, SPI_BUFF_LEN))
        {
            count = MIDI_HEAD_SIZE;
            ack = SPI_RecPack[count];
            SPI_delay(1000);
            break;
        }
        else
        {
            ack = 0;
            package_id--;
            SPI_delay(1000);            
        }
    }    

    if(cnt > 0)
    {        
        cnt = 10;
    }
    while(cnt)
    {
        cnt--;
        memset(SPI_SendPack, 0, SPI_BUFF_LEN);
        memset(SPI_RecPack, 0, SPI_BUFF_LEN);

        count = MIDI_HEAD_SIZE;
        package_id++; 
        SPI_SendPack[count++] = package_id;
        for(int i = 0 ; i < ALGOR_TYPE_NUM ; i++)
        {
            SPI_SendPack[count++] = (uint8_t)PresetData.AlgorOFFON[i] & 0x000f;
            SPI_SendPack[count++] = (uint8_t)(PresetData.AlgorOFFON[i] >> 4) & 0x000f;
            SPI_SendPack[count++] = (uint8_t)(PresetData.AlgorOFFON[i] >> 8) & 0x000f;
            SPI_SendPack[count++] = (uint8_t)(PresetData.AlgorOFFON[i] >> 12) & 0x000f;
        }

        SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_PRESET_PARA, SPI_BUFF_LEN);

        if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

        SPI_delay(100);
        if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

        if(SPI_ParseData(SPI_RecPack, ADDR_SET_PRESET_PARA, SPI_BUFF_LEN))
        {
            count = MIDI_HEAD_SIZE;
            ack = SPI_RecPack[count];
            SPI_delay(1000);
            break;
        }
        else
        {
            ack = 0;
            package_id--;
            SPI_delay(1000);            
        }
    }

    if(cnt > 0)
    {        
        cnt = 10;
    }
    while(cnt)
    {
        cnt--;
        memset(SPI_SendPack, 0, SPI_BUFF_LEN);
        memset(SPI_RecPack, 0, SPI_BUFF_LEN);

        count = MIDI_HEAD_SIZE;
        package_id++; 
        SPI_SendPack[count++] = package_id;
        for(int i = 0 ; i < ALGOR_TYPE_NUM ; i++)
        {
            SPI_SendPack[count++] = (uint8_t)PresetData.AlgorFunction[i] & 0x000f;
            SPI_SendPack[count++] = (uint8_t)(PresetData.AlgorFunction[i]>> 4) & 0x000f;
            SPI_SendPack[count++] = (uint8_t)(PresetData.AlgorFunction[i]>> 8) & 0x000f;
            SPI_SendPack[count++] = (uint8_t)(PresetData.AlgorFunction[i]>> 12) & 0x000f;
        }

        SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_PRESET_PARA, SPI_BUFF_LEN);

        if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

        SPI_delay(100);
        if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

        if(SPI_ParseData(SPI_RecPack, ADDR_SET_PRESET_PARA, SPI_BUFF_LEN))
        {
            count = MIDI_HEAD_SIZE;
            ack = SPI_RecPack[count];
            SPI_delay(1000);
            break;
        }
        else
        {
            ack = 0;
            package_id--;
            SPI_delay(1000);            
        }
    }

    if(cnt > 0)
    {        
        cnt = 10;
    }
    while(cnt)
    {
        cnt--;
        memset(SPI_SendPack, 0, SPI_BUFF_LEN);
        memset(SPI_RecPack, 0, SPI_BUFF_LEN);

        count = MIDI_HEAD_SIZE;
        package_id++; 
        SPI_SendPack[count++] = package_id;
        for(int i = 0 ; i < ALGOR_TYPE_NUM ; i++)
        {
            SPI_SendPack[count++] = (uint8_t)PresetData.AlgorProcessSequence[i] & 0x000f;
            SPI_SendPack[count++] = (uint8_t)(PresetData.AlgorProcessSequence[i]>> 4) & 0x000f;
            SPI_SendPack[count++] = (uint8_t)(PresetData.AlgorProcessSequence[i]>> 8) & 0x000f;
            SPI_SendPack[count++] = (uint8_t)(PresetData.AlgorProcessSequence[i]>> 12) & 0x000f;
        }

        SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_PRESET_PARA, SPI_BUFF_LEN);

        if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

        SPI_delay(100);
        if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

        if(SPI_ParseData(SPI_RecPack, ADDR_SET_PRESET_PARA, SPI_BUFF_LEN))
        {
            count = MIDI_HEAD_SIZE;
            ack = SPI_RecPack[count];
            SPI_delay(1000);
            break;
        }
        else
        {
            ack = 0;
            package_id--;
            SPI_delay(1000);            
        }
    }

    for(int i = 0 ; i < ALGOR_TYPE_NUM ; i++)
    {        
        if(cnt > 0)
        {        
            cnt = 10;
        }
        else
        {
			ack = 0;
            break;
        }
        while(cnt)
        {
            cnt--;
            memset(SPI_SendPack, 0, SPI_BUFF_LEN);
            memset(SPI_RecPack, 0, SPI_BUFF_LEN);

            count = MIDI_HEAD_SIZE;
            package_id++; 
            SPI_SendPack[count++] = package_id;
            for(int j = 0 ; j < ALGOR_PARA_NUM ; j++)
            {
                SPI_SendPack[count++] = (uint8_t)PresetData.AlgorPara[i][j] & 0x000f;
                SPI_SendPack[count++] = (uint8_t)(PresetData.AlgorPara[i][j] >> 4) & 0x000f;
                SPI_SendPack[count++] = (uint8_t)(PresetData.AlgorPara[i][j] >> 8) & 0x000f;
                SPI_SendPack[count++] = (uint8_t)(PresetData.AlgorPara[i][j] >> 12) & 0x000f;
            }

            SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_PRESET_PARA, SPI_BUFF_LEN);

            if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

            SPI_delay(100);
            if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

            if(SPI_ParseData(SPI_RecPack, ADDR_SET_PRESET_PARA, SPI_BUFF_LEN))
            {
                count = MIDI_HEAD_SIZE;
                ack = SPI_RecPack[count];
                SPI_delay(1000);
                break;
            }
            else
            {
                ack = 0;
                package_id--;
                SPI_delay(1000);            
            }
        }
    }

	StartTouchRead();
    return ack;
}

uint8_t ADSP_GetPresetPara(ADSPSharePara_t *PresetData)
{
    uint8_t ack = 0;
    uint16_t count = 0;
    uint8_t package_id = 0;

	StopTouchRead();

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);    

    count = MIDI_HEAD_SIZE;
    package_id++; 
    SPI_SendPack[count++] = package_id;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_PRESET_PARA, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_PRESET_PARA, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        PresetData->ALgorVol = (uint16_t)SPI_RecPack[count++] & 0x000f;
        PresetData->ALgorVol |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        PresetData->ALgorVol |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        PresetData->ALgorVol |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        PresetData->PedalVol = (uint16_t)SPI_RecPack[count++] & 0x000f;
        PresetData->PedalVol |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        PresetData->PedalVol |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        PresetData->PedalVol |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        PresetData->LoopState = (uint16_t)SPI_RecPack[count++] & 0x000f;
        PresetData->LoopState |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        PresetData->LoopState |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        PresetData->LoopState |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        PresetData->LoopPRE_POST = (uint16_t)SPI_RecPack[count++] & 0x000f;
        PresetData->LoopPRE_POST |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        PresetData->LoopPRE_POST |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        PresetData->LoopPRE_POST |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        PresetData->LoopSPD = (uint16_t)SPI_RecPack[count++] & 0x000f;
        PresetData->LoopSPD |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        PresetData->LoopSPD |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        PresetData->LoopSPD |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        PresetData->LoopRVE = (uint16_t)SPI_RecPack[count++] & 0x000f;
        PresetData->LoopRVE |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        PresetData->LoopRVE |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        PresetData->LoopRVE |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        PresetData->LoopTime = (uint16_t)SPI_RecPack[count++] & 0x000f;
        PresetData->LoopTime |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        PresetData->LoopTime |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        PresetData->LoopTime |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
    }
    else
    {
        ack = 0;

		StartTouchRead();
        return ack;
    }   
    SPI_delay(100);

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);    

    count = MIDI_HEAD_SIZE;
    package_id++; 
    SPI_SendPack[count++] = package_id;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_PRESET_PARA, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_PRESET_PARA, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        for(int i = 0 ; i < ALGOR_TYPE_NUM ; i++)
        {
            PresetData->AlgorOFFON[i] = (uint16_t)SPI_RecPack[count++] & 0x000f;
            PresetData->AlgorOFFON[i] |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
            PresetData->AlgorOFFON[i] |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
            PresetData->AlgorOFFON[i] |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        }
        ack = 1;
    }
    else
    {
        ack = 0;

		StartTouchRead();
        return ack;
    }   
    SPI_delay(100);

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);    

    count = MIDI_HEAD_SIZE;
    package_id++; 
    SPI_SendPack[count++] = package_id;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_PRESET_PARA, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_PRESET_PARA, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        for(int i = 0 ; i < ALGOR_TYPE_NUM ; i++)
        {
            PresetData->AlgorFunction[i] = (uint16_t)SPI_RecPack[count++] & 0x000f;
            PresetData->AlgorFunction[i] |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
            PresetData->AlgorFunction[i] |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
            PresetData->AlgorFunction[i] |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        }
        ack = 1;
    }
    else
    {
        ack = 0;

		StartTouchRead();
        return ack;
    }  
    SPI_delay(100);    

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);    

    count = MIDI_HEAD_SIZE;
    package_id++; 
    SPI_SendPack[count++] = package_id;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_PRESET_PARA, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_PRESET_PARA, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        for(int i = 0 ; i < ALGOR_TYPE_NUM ; i++)
        {
            PresetData->AlgorProcessSequence[i] = (uint16_t)SPI_RecPack[count++] & 0x000f;
            PresetData->AlgorProcessSequence[i] |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
            PresetData->AlgorProcessSequence[i] |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
            PresetData->AlgorProcessSequence[i] |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        }
        ack = 1;
    }
    else
    {
        ack = 0;

		StartTouchRead();
        return ack;
    }  
    SPI_delay(100);   

    for(int i = 0 ; i < ALGOR_TYPE_NUM ; i++)
    {
        memset(SPI_SendPack, 0, SPI_BUFF_LEN);
        memset(SPI_RecPack, 0, SPI_BUFF_LEN);    

        count = MIDI_HEAD_SIZE;
        package_id++; 
        SPI_SendPack[count++] = package_id;

        SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_PRESET_PARA, SPI_BUFF_LEN);

        if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

        SPI_delay(100);
        if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

        if(SPI_ParseData(SPI_RecPack, ADDR_GET_PRESET_PARA, SPI_BUFF_LEN))
        {
            count = MIDI_HEAD_SIZE;
            for(int j = 0 ; j < ALGOR_PARA_NUM ; j++)
            {
                PresetData->AlgorPara[i][j] = (uint16_t)SPI_RecPack[count++] & 0x000f;
                PresetData->AlgorPara[i][j] |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
                PresetData->AlgorPara[i][j] |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
                PresetData->AlgorPara[i][j] |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
            }
            ack = 1;
        }
        else
        {
            ack = 0;

			StartTouchRead();
            return ack;
        }
    }
    SPI_delay(100);

	StartTouchRead();
    return ack;
}

uint8_t ADSP_SetPara(uint16_t AlgorType, uint16_t Algor, uint16_t ParaNum, uint16_t para)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)AlgorType & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 12) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)Algor & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 12) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)ParaNum & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(ParaNum >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(ParaNum >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(ParaNum >> 12) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)para & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(para >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(para >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(para >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_PARA, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_PARA, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetPara(uint16_t AlgorType, uint16_t Algor, uint16_t ParaNum, uint16_t *para)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)AlgorType & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 12) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)Algor & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 12) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)ParaNum & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(ParaNum >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(ParaNum >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(ParaNum >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_PARA, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_PARA, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *para = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *para |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *para |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *para |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetTapTempo(uint32_t *TapTempo)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_TAMTEMPO, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_TAMTEMPO, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *TapTempo = (uint32_t)SPI_RecPack[count++] & 0x0000000f;
        *TapTempo |= (uint32_t)(SPI_RecPack[count++] << 4) & 0x000000f0;
        *TapTempo |= (uint32_t)(SPI_RecPack[count++] << 8) & 0x00000f00;
        *TapTempo |= (uint32_t)(SPI_RecPack[count++] << 12) & 0x0000f000;
        *TapTempo |= (uint32_t)(SPI_RecPack[count++] << 16) & 0x000f0000;
        *TapTempo |= (uint32_t)(SPI_RecPack[count++] << 20) & 0x00f00000;
        *TapTempo |= (uint32_t)(SPI_RecPack[count++] << 24) & 0x0f000000;
        *TapTempo |= (uint32_t)(SPI_RecPack[count++] << 28) & 0xf0000000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetTapTempo(uint32_t TapTempo)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)(TapTempo & 0x0000000f);
    SPI_SendPack[count++] = (uint8_t)((TapTempo >> 4) & 0x0000000f);
    SPI_SendPack[count++] = (uint8_t)((TapTempo >> 8) & 0x0000000f);
    SPI_SendPack[count++] = (uint8_t)((TapTempo >> 12) & 0x0000000f);
    SPI_SendPack[count++] = (uint8_t)((TapTempo >> 16) & 0x0000000f);
    SPI_SendPack[count++] = (uint8_t)((TapTempo >> 20) & 0x0000000f);
    SPI_SendPack[count++] = (uint8_t)((TapTempo >> 24) & 0x0000000f);
    SPI_SendPack[count++] = (uint8_t)((TapTempo >> 28) & 0x0000000f);

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_TAMTEMPO, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_TAMTEMPO, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetPalVol(uint16_t *Vol)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_PAL_VOL, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_PAL_VOL, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *Vol = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *Vol |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *Vol |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *Vol |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetPalVol(uint16_t Vol)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)Vol & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Vol >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Vol >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Vol >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_PAL_VOL, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_PAL_VOL, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetPatchVol(uint16_t *Vol)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_PATCH_VOL, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_PATCH_VOL, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *Vol = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *Vol |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *Vol |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *Vol |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetPatchVol(uint16_t Vol)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)Vol & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Vol >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Vol >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Vol >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_PATCH_VOL, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_PATCH_VOL, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetGlobalVol(uint16_t *Vol)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_GLOBAL_VOL, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_GLOBAL_VOL, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *Vol = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *Vol |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *Vol |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *Vol |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetGlobalVol(uint16_t Vol)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)Vol & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Vol >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Vol >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Vol >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_GLOBAL_VOL, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_GLOBAL_VOL, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
		__NOP();
    return ack = 0;
}

uint8_t ADSP_GetDrumVol(uint16_t *Vol)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_DRUM_VOL, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_DRUM_VOL, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *Vol = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *Vol |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *Vol |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *Vol |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetDrumVol(uint16_t Vol)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)Vol & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Vol >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Vol >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Vol >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_DRUM_VOL, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_DRUM_VOL, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetBypassType(uint16_t AlgorType, uint16_t Algor, uint16_t *BypassType)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)AlgorType & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 12) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)Algor & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_BYPASS_TYPE, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_BYPASS_TYPE, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *BypassType = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *BypassType |= (uint16_t)SPI_RecPack[count++] <<4 & 0x00f0;
        *BypassType |= (uint16_t)SPI_RecPack[count++] <<8 & 0x0f00;
        *BypassType |= (uint16_t)SPI_RecPack[count++] <<12 & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetBypassType(uint16_t AlgorType, uint16_t Algor, uint16_t BypassType)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)AlgorType & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 12) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)Algor & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 12) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)BypassType & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(BypassType >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(BypassType >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(BypassType >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_ALGOR, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_ALGOR, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetTrailOFFON(uint16_t *OFFON)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_TRAIL_OFFON, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_TRAIL_OFFON, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *OFFON = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *OFFON |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *OFFON |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *OFFON |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetTrailOFFON(uint16_t OFFON)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)OFFON & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(OFFON >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(OFFON >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(OFFON >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_TRAIL_OFFON, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_TRAIL_OFFON, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetExtPara(uint16_t AlgorType, uint16_t Algor, uint16_t *ExtPara)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)AlgorType & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(AlgorType >> 12) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)Algor & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Algor >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_EXT_PARA, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_EXT_PARA, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        for(int i = 0 ; i < ALGOR_PARA_NUM ; i++)
        {
            ExtPara[i] = (uint16_t)SPI_RecPack[count++] & 0x000f;
            ExtPara[i] |= (uint16_t)SPI_RecPack[count++] <<4 & 0x00f0;
            ExtPara[i] |= (uint16_t)SPI_RecPack[count++] <<8 & 0x0f00;
            ExtPara[i] |= (uint16_t)SPI_RecPack[count++] <<12 & 0xf000;
        }
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetUSBAudioRecSelect(uint16_t *RecSelect)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_USB_REC_SELECT, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_USB_REC_SELECT, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        RecSelect[0] = (uint16_t)SPI_RecPack[count++] & 0x000f;
        RecSelect[0] |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        RecSelect[0] |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        RecSelect[0] |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        RecSelect[1] = (uint16_t)SPI_RecPack[count++] & 0x000f;
        RecSelect[1] |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        RecSelect[1] |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        RecSelect[1] |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetUSBAudioRecSelect(uint16_t *RecSelect)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)RecSelect[0] & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(RecSelect[0] >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(RecSelect[0] >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(RecSelect[0] >> 12) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)RecSelect[1] & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(RecSelect[1] >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(RecSelect[1] >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(RecSelect[1] >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_USB_REC_SELECT, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_USB_REC_SELECT, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetAudioProcessTime(dsp_monitor_t *dsp_monitor)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_AUDIO_PROCESS_TIME, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_AUDIO_PROCESS_TIME, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        dsp_monitor->process_time = (uint32_t)SPI_RecPack[count++] & 0x0000000f;
        dsp_monitor->process_time |= (uint32_t)(SPI_RecPack[count++] << 4) & 0x000000f0;
        dsp_monitor->process_time |= (uint32_t)(SPI_RecPack[count++] << 8) & 0x00000f00;
        dsp_monitor->process_time |= (uint32_t)(SPI_RecPack[count++] << 12) & 0x0000f000;
        dsp_monitor->process_time |= (uint32_t)(SPI_RecPack[count++] << 16) & 0x000f0000;
        dsp_monitor->process_time |= (uint32_t)(SPI_RecPack[count++] << 20) & 0x00f00000;
        dsp_monitor->process_time |= (uint32_t)(SPI_RecPack[count++] << 24) & 0x0f000000;
        dsp_monitor->process_time |= (uint32_t)(SPI_RecPack[count++] << 28) & 0xf0000000;
        dsp_monitor->gain[0] =  (uint32_t)SPI_RecPack[count++] & 0x0000000f;
        dsp_monitor->gain[0] |= (uint32_t)(SPI_RecPack[count++] << 4) & 0x000000f0;
        dsp_monitor->gain[1] =  (uint32_t)SPI_RecPack[count++] & 0x0000000f;
        dsp_monitor->gain[1] |= (uint32_t)(SPI_RecPack[count++] << 4) & 0x000000f0;
        dsp_monitor->gain[2] =  (uint32_t)SPI_RecPack[count++] & 0x0000000f;
        dsp_monitor->gain[2] |= (uint32_t)(SPI_RecPack[count++] << 4) & 0x000000f0;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetInputGain(uint16_t *Gain)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_INPUT_GAIN, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_INPUT_GAIN, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *Gain = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *Gain |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *Gain |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *Gain |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetInputGain(uint16_t Gain)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)Gain & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Gain >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Gain >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Gain >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_INPUT_GAIN, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_INPUT_GAIN, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetAlgorProcessSequence(uint16_t *Sequence)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_ALGOR_SEQUENCE, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_ALGOR_SEQUENCE, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        for(int i = 0 ; i < DRUM_ALGOR_NUM ; i++)
        {
            Sequence[i] = (uint16_t)SPI_RecPack[count++] & 0x000f;
            Sequence[i] |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
            Sequence[i] |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
            Sequence[i] |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        }
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetAlgorProcessSequence(uint16_t *Sequence)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    for(int i = 0 ; i < DRUM_ALGOR_NUM ; i++)
    {
        SPI_SendPack[count++] = (uint8_t)Sequence[i] & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(Sequence[i] >> 4) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(Sequence[i] >> 8) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(Sequence[i] >> 12) & 0x000f;
    }

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_ALGOR_SEQUENCE, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_ALGOR_SEQUENCE, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetCABIsolate(uint16_t *Isolate)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_CAB_ISOLATE, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_CAB_ISOLATE, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *Isolate = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *Isolate |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *Isolate |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *Isolate |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetCABIsolate(uint16_t Isolate)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)Isolate & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Isolate >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Isolate >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Isolate >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_CAB_ISOLATE, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_CAB_ISOLATE, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetDrumBPM(uint16_t bpm)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)bpm & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(bpm >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(bpm >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(bpm >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_DRUM_BPM, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_DRUM_BPM, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetGlobalEQ(uint16_t OFFON, uint16_t *Param)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)OFFON & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(OFFON >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(OFFON >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(OFFON >> 12) & 0x000f;
    for (int i = 0; i < ALGOR_PARA_NUM; i++)
    {
        SPI_SendPack[count++] = (uint8_t)Param[i] & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(Param[i] >> 4) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(Param[i] >> 8) & 0x000f;
        SPI_SendPack[count++] = (uint8_t)(Param[i] >> 12) & 0x000f;
    }
    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_GLOBAL_EQ, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if (SPI_ParseData(SPI_RecPack, ADDR_SET_GLOBAL_EQ, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetGlobalEQ(uint16_t *OFFON, uint16_t *Param)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_GLOBAL_EQ, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if (SPI_ParseData(SPI_RecPack, ADDR_GET_GLOBAL_EQ, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *OFFON = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *OFFON |= (uint16_t)SPI_RecPack[count++] << 4 & 0x00f0;
        *OFFON |= (uint16_t)SPI_RecPack[count++] << 8 & 0x0f00;
        *OFFON |= (uint16_t)SPI_RecPack[count++] << 12 & 0xf000;
        for (int i = 0; i < ALGOR_PARA_NUM; i++)
        {
            Param[i] = (uint16_t)SPI_RecPack[count++] & 0x000f;
            Param[i] |= (uint16_t)SPI_RecPack[count++] << 4 & 0x00f0;
            Param[i] |= (uint16_t)SPI_RecPack[count++] << 8 & 0x0f00;
            Param[i] |= (uint16_t)SPI_RecPack[count++] << 12 & 0xf000;
        }
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetPalPosition(uint16_t palPosition)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)palPosition & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(palPosition >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(palPosition >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(palPosition >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_PAL_POSITION, SPI_BUFF_LEN);

    if (SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if (SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_PAL_POSITION, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack = 0;
}

uint8_t ADSP_GetLoopPlayVol(uint16_t *LoopVol)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_LOOP_PLAY_VOL, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_LOOP_PLAY_VOL, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *LoopVol = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *LoopVol |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *LoopVol |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *LoopVol |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetLoopPlayVol(uint16_t LoopVol)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)LoopVol & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(LoopVol >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(LoopVol >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(LoopVol >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_LOOP_PLAY_VOL, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_LOOP_PLAY_VOL, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetLoopRecVol(uint16_t *RecVol)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_LOOP_REC_VOL, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_LOOP_REC_VOL, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *RecVol = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *RecVol |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *RecVol |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *RecVol |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetLoopRecVol(uint16_t RecVol)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)RecVol & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(RecVol >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(RecVol >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(RecVol >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_LOOP_REC_VOL, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_LOOP_REC_VOL, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetLoopPRE_POST(uint16_t *PRE_POST)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_LOOP_PRE_POST, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_LOOP_PRE_POST, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *PRE_POST = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *PRE_POST |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *PRE_POST |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *PRE_POST |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack = 0;
}

uint8_t ADSP_SetLoopPRE_POST(uint16_t PRE_POST)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)PRE_POST & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(PRE_POST >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(PRE_POST >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(PRE_POST >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_LOOP_PRE_POST, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_LOOP_PRE_POST, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetLoopState(uint16_t *State)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_LOOP_STATE, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_LOOP_STATE, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *State = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *State |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *State |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *State |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetLoopState(uint16_t State)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)State & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(State >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(State >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(State >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_LOOP_STATE, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_LOOP_STATE, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetLoopPlaySpeed(uint16_t *Speed)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_LOOP_PLAY_SPEED, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_LOOP_PLAY_SPEED, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *Speed = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *Speed |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *Speed |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *Speed |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetLoopPlaySpeed(uint16_t Speed)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)Speed & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Speed >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Speed >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Speed >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_LOOP_PLAY_SPEED, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_LOOP_PLAY_SPEED, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetLoopPlayOrder(uint16_t *Order)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_LOOP_PLAY_ORDER, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_LOOP_PLAY_ORDER, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *Order = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *Order |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *Order |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *Order |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetLoopPlayOrder(uint16_t Order)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)Order & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Order >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Order >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(Order >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_LOOP_PLAY_ORDER, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_LOOP_PLAY_ORDER, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetLoopRecTime(uint16_t *time)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_LOOP_REC_TIME, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_LOOP_REC_TIME, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *time = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *time |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *time |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *time |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetLoopPlayProgress(uint16_t *Progress)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_LOOP_PLAY_PROGRESS, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_LOOP_PLAY_PROGRESS, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *Progress = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *Progress |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *Progress |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *Progress |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetDrumLoopSync(uint16_t DrumLoopSync)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)DrumLoopSync & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(DrumLoopSync >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(DrumLoopSync >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(DrumLoopSync >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_DRUMLOOP_SYNC, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_DRUMLOOP_SYNC, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetDrumLoopSync(uint16_t *DrumLoopSync)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_DRUMLOOP_SYNC, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_DRUMLOOP_SYNC, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *DrumLoopSync = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *DrumLoopSync |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *DrumLoopSync |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *DrumLoopSync |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetUnbalOutputCABState(uint16_t *CABState)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_CAB_STATE, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_CAB_STATE, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        *CABState = (uint16_t)SPI_RecPack[count++] & 0x000f;
        *CABState |= (uint16_t)(SPI_RecPack[count++] << 4) & 0x00f0;
        *CABState |= (uint16_t)(SPI_RecPack[count++] << 8) & 0x0f00;
        *CABState |= (uint16_t)(SPI_RecPack[count++] << 12) & 0xf000;
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_SetUnbalOutputCABState(uint16_t CABState)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)CABState & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(CABState >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(CABState >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(CABState >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_SET_CAB_STATE, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_SET_CAB_STATE, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_GetVersions(uint8_t *Versions)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_GET_VERSIONS, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_GET_VERSIONS, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        for(int i = 0 ; i < 32 ; i++)
        {
            Versions[i] = SPI_RecPack[count++] & 0x0f;
            Versions[i] = (SPI_RecPack[count++] << 4) & 0x0f ;
        }
        ack = 1;
        return ack;
    }
    return ack;
}

uint8_t ADSP_BootSelect(uint8_t boot_select)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = boot_select & 0x0f;
    SPI_SendPack[count++] = (boot_select >> 4) & 0x0f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_BOOT_SELECT, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_BOOT_SELECT, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }

    return ack;
}

uint8_t ADSP_CheckRun(void)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_CHECK_RUN, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_CHECK_RUN, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

uint8_t ADSP_CheckDrumPin(uint16_t state)
{
    uint8_t ack = 0;
    uint16_t count = 0;

    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);

    count = MIDI_HEAD_SIZE;
    SPI_SendPack[count++] = (uint8_t)state & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(state >> 4) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(state >> 8) & 0x000f;
    SPI_SendPack[count++] = (uint8_t)(state >> 12) & 0x000f;

    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, ADDR_CHECK_DRUM_PIN, SPI_BUFF_LEN);

    if(SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    SPI_delay(100);
    if(SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1))
        return ack = 0;

    if(SPI_ParseData(SPI_RecPack, ADDR_CHECK_DRUM_PIN, SPI_BUFF_LEN))
    {
        count = MIDI_HEAD_SIZE;
        ack = SPI_RecPack[count];
        return ack;
    }
    return ack;
}

#ifdef AMPERO_FLEX_CHAIN
#include "flexible_wire.h"
#include "flexible_controls.h"
#include "FlashSpaceConfig.h"
#include "w25q64_flexspi.h"
#ifdef AMPERO_IR_USB
#include "ir_usb_bank.h"
#endif

static void flex_spi_word(uint8_t *out, uint16_t value)
{
    for (unsigned n = 0; n < 4; ++n)
        out[n] = (value >> (n * 4)) & 15u;
}

static uint16_t flex_spi_read(const uint8_t *in)
{
    uint16_t value = 0;
    for (unsigned n = 0; n < 4; ++n)
        value |= (uint16_t)(in[n] & 15u) << (n * 4);
    return value;
}

/* SPI ACK confirms receipt, not that the DSP has applied the chain. */
static uint8_t flex_spi_transfer(uint32_t command, const uint8_t *payload, unsigned length)
{
    memset(SPI_SendPack, 0, SPI_BUFF_LEN);
    memset(SPI_RecPack, 0, SPI_BUFF_LEN);
    if (length)
        memcpy(SPI_SendPack + MIDI_HEAD_SIZE, payload, length);
    SPI_PackageData(SPI_SendPack, MIDI_REQUEST_DATA, command, SPI_BUFF_LEN);
    if (SPI_SendData(SPI_SendPack, SPI_BUFF_LEN, 1))
        return 0;
    SPI_delay(100);
    return !SPI_StartRxData(SPI_RecPack, SPI_BUFF_LEN, 1) &&
           SPI_ParseData(SPI_RecPack, command, SPI_BUFF_LEN);
}

/* A zero ACK for a staged packet means the DSP receive queue is full.
 * Retry only a confirmed refusal; do not guess whether a lost ACK applied. */
static uint8_t flex_spi_stage(uint32_t command, const uint8_t *payload, unsigned length)
{
    for (unsigned tries = 0; tries < 4; ++tries) {
        if (!flex_spi_transfer(command, payload, length))
            return 0;
        if (SPI_RecPack[MIDI_HEAD_SIZE] == 1)
            return 1;
        H_Delay(2);
    }
    return 0;
}

/* Query the DSP itself: a reset, lost reply or changed bytes cannot cause
 * an MCU-side cached assumption to skip a required transfer. */
static int flex_spi_cached(uint16_t token,unsigned slot,unsigned model,uint32_t crc)
{
    uint8_t p[FLEX_CACHE_PAYLOAD];
    flex_spi_word(p,token);
    p[4]=slot; p[5]=model;
    flex_spi_word(p+6,(uint16_t)crc);
    flex_spi_word(p+10,(uint16_t)(crc>>16));
    return flex_spi_transfer(FLEX_WIRE_CACHE_QUERY,p,sizeof p) &&
           SPI_RecPack[MIDI_HEAD_SIZE]==1 &&
           flex_spi_stage(FLEX_WIRE_CACHE_USE,p,sizeof p);
}

/* Keep CAB uploads separate from IRWav and the legacy global IR selection.
 * ReadFlashIRData ignores PageRead errors, so perform the same range-checked
 * address calculation but propagate the actual flash transfer result. */
static uint8_t flex_spi_ir(uint16_t token, unsigned slot, unsigned model)
{
    static IRWav_t ir __attribute__((aligned(4)));
    uint32_t address;
#ifdef AMPERO_IR_USB
    if (model >= FLEX_IR_LEGACY_MODELS) {
        int rc=IrUsbReadExtra(model,&ir);
        if(rc) return rc==2?FLEX_WIRE_UNSUPPORTED:FLEX_WIRE_IO;
    } else {
        if(model>=USER_IR_NUM_MIN && IrUsbRecover()) return FLEX_WIRE_IO;
#endif
    if (model <= SYS_IR_NUM_MAX)
        address = FLASH_SYS_IR_WAV_DATA_START_ADDER + (model-SYS_IR_NUM_MIN)*sizeof ir;
    else if (model >= USER_IR_NUM_MIN && model <= USER_IR_NUM_MAX)
        address = FLASH_RSER_IR_WAV_DATA_START_ADDER + (model-USER_IR_NUM_MIN)*sizeof ir;
    else
        return FLEX_WIRE_UNSUPPORTED;
    if (PageRead(address, sizeof ir, (uint8_t *)&ir))
        return FLEX_WIRE_IO;
#ifdef AMPERO_IR_USB
    }
#endif
    if (((const uint8_t *)ir.IRName)[0] == 0xffu)
        return FLEX_WIRE_UNSUPPORTED;

    if (flex_spi_cached(token,slot,model,flex_asset_crc(ir.IR_WavData,sizeof ir.IR_WavData)))
        return FLEX_WIRE_OK;
    uint8_t payload[FLEX_IR_PAYLOAD];
    flex_spi_word(payload, token);
    payload[4] = slot;
    for (unsigned chunk = 0; chunk < FLEX_IR_CHUNKS; ++chunk) {
        payload[5] = chunk & 15u;
        payload[6] = chunk >> 4;
        for (unsigned n = 0; n < FLEX_IR_WORDS_PER_PACKET; ++n) {
            uint32_t sample = ir.IR_WavData[chunk * FLEX_IR_WORDS_PER_PACKET + n];
            flex_spi_word(payload + 7 + n*8, (uint16_t)sample);
            flex_spi_word(payload + 11 + n*8, (uint16_t)(sample >> 16));
        }
        if (!flex_spi_stage(FLEX_WIRE_IR, payload, sizeof payload))
            return FLEX_WIRE_IO;
    }
    return FLEX_WIRE_OK;
}

#ifdef AMPERO_NAM_BANK
#include "nam_bank.h"
static uint8_t flex_spi_nam(uint16_t token,unsigned model)
{
    const uint32_t *words=NamBankRead(model);
    if (!words) return FLEX_WIRE_IO;
    if (flex_spi_cached(token,FLEX_CACHE_NAM,model,flex_asset_crc(words,NAM_BANK_BYTES)))
        return FLEX_WIRE_OK;
    uint8_t payload[7+8*NAM_SPI_WORDS];
    flex_spi_word(payload,token);
    payload[4]=model;
    for(unsigned chunk=0;chunk<NAM_SPI_CHUNKS;++chunk) {
        payload[5]=chunk&15u; payload[6]=chunk>>4;
        for(unsigned n=0;n<NAM_SPI_WORDS;++n) {
            unsigned i=chunk*NAM_SPI_WORDS+n;
            uint32_t v=i<NAM_BANK_WORDS?words[i]:0;
            flex_spi_word(payload+7+n*8,(uint16_t)v);
            flex_spi_word(payload+11+n*8,(uint16_t)(v>>16));
        }
        if(!flex_spi_stage(NAM_SPI_DATA,payload,sizeof payload)) return FLEX_WIRE_IO;
    }
    return FLEX_WIRE_OK;
}
#endif

static uint8_t flex_spi_read32(const uint8_t *in, uint32_t *out)
{
    uint32_t value = 0;
    for (unsigned n = 0; n < 8; ++n) {
        if (in[n] > 15u)
            return 0;
        value |= (uint32_t)in[n] << (4 * n);
    }
    *out = value;
    return 1;
}

uint8_t ADSP_FlexUsage(FlexUsage *usage)
{
    if (!flex_spi_transfer(FLEX_WIRE_USAGE,NULL,0)) return 0;
    const uint8_t *p = SPI_RecPack + MIDI_HEAD_SIZE;
    if (p[0] < FLEX_USAGE_VERSION || p[0] > FLEX_USAGE_PHASE_VERSION) return 0;
    for (unsigned n = 1; n <= 4; ++n)
        if (p[n] > 100u && p[n] != FLEX_USAGE_UNAVAILABLE) return 0;
    *usage = (FlexUsage){.audio=p[1], .code=p[2], .state=p[3], .history=p[4]};
    if (p[0] >= FLEX_USAGE_DIAG_VERSION) {
        usage->learn_window = p[0] == FLEX_USAGE_PHASE_VERSION &&
            p[FLEX_USAGE_LEARN_WINDOW] == FLEX_LEARN_WINDOW_VERSION;
        if (p[0] == FLEX_USAGE_PHASE_VERSION && p[FLEX_USAGE_TRIP_CAPABILITY] == FLEX_TRIP_TIMING_VERSION)
            usage->trip_timing = flex_spi_read32(p + FLEX_USAGE_TRIP_GENERATION, &usage->trip_generation);
        if ((p[0] == FLEX_USAGE_LATCH_VERSION && p[17] <= FLEX_TRIP_DENOISE) ||
            (p[0] == FLEX_USAGE_PHASE_VERSION && p[17] <= FLEX_TRIP_CAPTURE))
            usage->trip = p[17];
        usage->diagnostics = 1;
        usage->load = flex_spi_read(p+5);
        usage->nam = flex_spi_read(p+9);
        usage->other = flex_spi_read(p+13);
    }
    return 1;
}

uint8_t ADSP_FlexTripTiming(uint8_t stage, uint32_t generation, FlexTripTiming *timing)
{
    _Static_assert(FLEX_TRIP_TIMING_PAYLOAD <= SPI_BUFF_LEN - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE,
                   "Trip reply does not fit in SPI payload");
    if (stage == FLEX_TRIP_NONE || stage > FLEX_TRIP_CAPTURE ||
        !flex_spi_transfer(FLEX_WIRE_TRIP, NULL, 0))
        return 0;
    const uint8_t *p = SPI_RecPack + MIDI_HEAD_SIZE;
    uint32_t echoed;
    if (p[0] != FLEX_TRIP_TIMING_VERSION || p[1] != stage ||
        !flex_spi_read32(p + 2 + 8 * (FLEX_TIME_COUNT + 1), &echoed) ||
        echoed != generation)
        return 0;
    uint32_t values[FLEX_TIME_COUNT + 1];
    for (unsigned i = 0; i <= FLEX_TIME_COUNT; ++i)
        if (!flex_spi_read32(p + 2 + 8 * i, &values[i]))
            return 0;
    uint32_t remaining = values[FLEX_TIME_TOTAL];
    for (unsigned i = 0; i < FLEX_TIME_TOTAL; ++i) {
        if (values[i] > remaining)
            return 0;
        remaining -= values[i];
    }
    if (remaining || !values[FLEX_TIME_COUNT])
        return 0;
    for (unsigned i = 0; i < FLEX_TIME_COUNT; ++i)
        timing->cycles[i] = values[i];
    timing->period = values[FLEX_TIME_COUNT];
    return 1;
}

uint8_t ADSP_FlexLearnWindow(FlexLearnWindow *window)
{
    _Static_assert(FLEX_LEARN_WINDOW_PAYLOAD <= SPI_BUFF_LEN - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE,
                   "Learn window reply does not fit in SPI payload");
    if (!flex_spi_transfer(FLEX_WIRE_LEARN_WINDOW, NULL, 0))
        return 0;
    const uint8_t *p = SPI_RecPack + MIDI_HEAD_SIZE;
    if (p[0] != FLEX_LEARN_WINDOW_VERSION || p[1] > FLEX_LEARN_STOPPED ||
        p[2] >= FLEX_WIRE_SLOTS || p[3])
        return 0;
    uint32_t fields[6];
    for (unsigned i = 0; i < 6; ++i)
        if (!flex_spi_read32(p + 4 + 8 * i, &fields[i]))
            return 0;
    if ((p[1] && !fields[1]) || fields[4] > fields[2] + (fields[2] != UINT32_MAX) ||
        fields[5] > fields[2] + (fields[2] != UINT32_MAX) ||
        (p[1] == FLEX_LEARN_TRIPPED) != (fields[4] != 0) ||
        ((p[1] == FLEX_LEARN_TAIL || p[1] == FLEX_LEARN_FINISHED) && !fields[5]))
        return 0;
    uint32_t run = 0;
    if (p[FLEX_LEARN_PEAK_CAP] == FLEX_LEARN_PEAK_VERSION)
        (void)flex_spi_read32(p + FLEX_LEARN_RUN_ID, &run);
    *window = (FlexLearnWindow){.state=p[1], .slot=p[2], .peak=fields[0], .period=fields[1],
                               .blocks=fields[2], .busy=fields[3], .trip_at=fields[4],
                               .learned_at=fields[5], .peak_run=run,
                               .capture_available=p[FLEX_LEARN_CAPTURE_CAP]==FLEX_LEARN_CAPTURE_VERSION};
    return 1;
}

uint8_t ADSP_FlexLearnPeak(const FlexLearnWindow *window, FlexLearnPeak *peak)
{
    _Static_assert(FLEX_LEARN_PEAK_PAYLOAD <= SPI_BUFF_LEN - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE,
                   "Learn peak reply does not fit in SPI payload");
    if (!window->peak_run || !window->peak || !flex_spi_transfer(FLEX_WIRE_LEARN_PEAK,NULL,0))
        return 0;
    const uint8_t *p = SPI_RecPack + MIDI_HEAD_SIZE;
    uint32_t run, block, done;
    if (p[0]!=FLEX_LEARN_PEAK_VERSION || p[1]!=window->slot ||
        !flex_spi_read32(p+2,&run) || run!=window->peak_run ||
        !flex_spi_read32(p+10,&block) || block==0 || block>window->blocks ||
        !flex_spi_read32(p+18,&done) || done!=window->learned_at)
        return 0;
    uint32_t remaining=window->peak;
    FlexLearnPeak parsed={.block=block, .done=done};
    for (unsigned i=0; i<FLEX_TIME_TOTAL; ++i) {
        if (!flex_spi_read32(p+26+8*i,&parsed.cycles[i]) || parsed.cycles[i]>remaining)
            return 0;
        remaining-=parsed.cycles[i];
    }
    if (remaining) return 0;
    parsed.cycles[FLEX_TIME_TOTAL]=window->peak;
    *peak=parsed;
    return 1;
}

uint8_t ADSP_FlexLearnCapture(const FlexLearnWindow *window, FlexLearnCapture *capture)
{
    _Static_assert(sizeof *capture==4*FLEX_LEARN_CAPTURE_VALUES &&
                   FLEX_LEARN_CAPTURE_PAYLOAD <= SPI_BUFF_LEN - MIDI_HEAD_SIZE - MIDI_TAIL_SIZE,
                   "Capture comparison layout/transport mismatch");
    if (!window->peak_run || !window->capture_available || window->learned_at<2 ||
        window->learned_at>window->blocks || window->trip_at ||
        !flex_spi_transfer(FLEX_WIRE_LEARN_CAPTURE,NULL,0))
        return 0;
    const uint8_t *p = SPI_RecPack + MIDI_HEAD_SIZE;
    uint32_t run, done, v[FLEX_LEARN_CAPTURE_VALUES];
    if (p[0]!=FLEX_LEARN_CAPTURE_VERSION || p[1]!=window->slot ||
        !flex_spi_read32(p+2,&run) || run!=window->peak_run ||
        !flex_spi_read32(p+10,&done) || done!=window->learned_at)
        return 0;
    for (unsigned i=0;i<FLEX_LEARN_CAPTURE_VALUES;++i)
        if (!flex_spi_read32(p+18+8*i,&v[i]))
            return 0;
    if (!v[4] || !v[5] || v[0]>v[2] || v[2]>v[4] ||
                          v[1]>v[3] || v[3]>v[5] || v[4]>window->peak || v[5]>window->peak)
        return 0;
    memcpy(capture,v,sizeof v);
    return 1;
}

static uint16_t flex_token, flex_active_token;

uint16_t ADSP_FlexLearnDone(void)
{
    if(!flex_active_token || !flex_spi_transfer(FLEX_WIRE_LEARN_STATUS,NULL,0)) return 0;
    const uint8_t *p=SPI_RecPack+MIDI_HEAD_SIZE;
    if(flex_spi_read(p)!=flex_active_token) return 0;
    return (p[4]&15u) | ((p[5]&15u)<<4) | ((p[6]&1u)<<8);
}

static uint16_t flex_next_token(void)
{
    if(!++flex_token) ++flex_token;
    return flex_token;
}

uint8_t ADSP_FlexLive(unsigned index,const FlexWireSlot *slot)
{
    _Static_assert(FLEX_WIRE_LIVE_PAYLOAD <= SPI_BUFF_LEN-MIDI_HEAD_SIZE-MIDI_TAIL_SIZE,
                   "live control packet fits SPI");
    if(!flex_active_token || !slot || index>=FLEX_WIRE_SLOTS) return FLEX_WIRE_UNSUPPORTED;
    uint16_t token=flex_next_token();
    uint8_t p[FLEX_WIRE_LIVE_PAYLOAD];
    flex_spi_word(p,token);
    flex_spi_word(p+4,flex_active_token);
    p[8]=index; p[9]=slot->model & 15u; p[10]=slot->model >> 4;
    for(unsigned k=0;k<FLEX_WIRE_KNOBS;k++) {
        unsigned v=slot->knobs[k];
        p[FLEX_WIRE_LIVE_HEADER+3*k]=v&63u;
        p[FLEX_WIRE_LIVE_HEADER+3*k+1]=v>>6&63u;
        p[FLEX_WIRE_LIVE_HEADER+3*k+2]=v>>12;
    }
    /* A missing receive ACK is ambiguous: query the token rather than resending. */
    flex_spi_stage(FLEX_WIRE_LIVE,p,sizeof p);
    for(unsigned i=0;i<8;++i) {
        H_Delay(2);
        if(flex_spi_transfer(FLEX_WIRE_STATUS,NULL,0) &&
           flex_spi_read(SPI_RecPack+MIDI_HEAD_SIZE+1)==token) {
            uint8_t rc=SPI_RecPack[MIDI_HEAD_SIZE];
            if(rc!=FLEX_WIRE_BUSY && rc>=FLEX_WIRE_OK && rc<=FLEX_WIRE_IO) return rc;
        }
    }
    return FLEX_WIRE_IO;
}

uint8_t ADSP_FlexApply(const FlexWireChain *chain)
{
    uint16_t token=flex_next_token();
    uint8_t payload[FLEX_WIRE_SLOT_PAYLOAD] = {0};
    unsigned extended=0;
    flex_spi_word(payload, token);
    if (chain) {
        for (unsigned n = 0; n < FLEX_WIRE_SLOTS; ++n) {
            const FlexWireSlot *slot = &chain->slots[n];
            payload[4] = n;
            payload[5] = slot->category;
            payload[6] = slot->model & 15u;
            payload[7] = slot->model >> 4;
            payload[8] = slot->on;
            for (unsigned k = 0; k < FLEX_WIRE_BASE_KNOBS; ++k)
                flex_spi_word(payload + 9 + k * 4, slot->knobs[k]);
            if (!flex_spi_stage(FLEX_WIRE_SLOT, payload, sizeof payload))
                return FLEX_WIRE_IO;
            if(FlexControlsFind(slot->category,slot->model)) {
                uint8_t ext[FLEX_WIRE_EXT_PAYLOAD];
                flex_spi_word(ext,token);
                ext[4]=n;
                for(unsigned k=FLEX_WIRE_BASE_KNOBS;k<FLEX_WIRE_KNOBS;k++)
                    flex_spi_word(ext+5+4*(k-FLEX_WIRE_BASE_KNOBS),slot->knobs[k]);
                if(!flex_spi_stage(FLEX_WIRE_SLOT_EXT,ext,sizeof ext)) return FLEX_WIRE_IO;
                extended=1;
            }
        }
        for (unsigned n = 0; n < FLEX_WIRE_SLOTS; ++n) {
            const FlexWireSlot *slot = &chain->slots[n];
#ifdef AMPERO_NAM_BANK
            if (slot->category==FLEX_NAM_CATEGORY && slot->on && slot->model) {
                uint8_t status=flex_spi_nam(token,slot->model);
                if(status!=FLEX_WIRE_OK) return status;
            }
#endif
            if (slot->category == IR_CAB_ALGOR_NUM && slot->on) {
                uint8_t status = flex_spi_ir(token, n, slot->model);
                if (status != FLEX_WIRE_OK)
                    return status;
            }
        }
    }
    payload[4] = chain ? 1+extended : 0;
    /* Query even after a missing ACK: the DSP may still have received it. */
    flex_spi_stage(FLEX_WIRE_COMMIT, payload, 5);
    /* Bound retry count: a broken SPI read can itself take much longer. */
    for (unsigned attempt = 0; attempt < 12; ++attempt) {
        H_Delay(25);
        if (!flex_spi_transfer(FLEX_WIRE_STATUS, NULL, 0))
            continue;
        if (flex_spi_read(SPI_RecPack + MIDI_HEAD_SIZE + 1) == token) {
            uint8_t status = SPI_RecPack[MIDI_HEAD_SIZE];
            if (status != FLEX_WIRE_BUSY && status >= FLEX_WIRE_OK && status <= FLEX_WIRE_IO) {
                if(status==FLEX_WIRE_OK) flex_active_token=chain?token:0;
                return status;
            }
        }
    }
    return FLEX_WIRE_IO;
}
#endif
