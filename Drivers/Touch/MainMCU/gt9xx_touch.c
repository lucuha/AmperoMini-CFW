/*
 * 通过 I2C 初始化 GT9xx 触摸控制器，读取触点并发送界面事件。
 * Initializes the GT9xx touch controller over I2C, reads touch points and sends UI events.
 */

#include "gt9xx_touch.h"
#include "pin_mux.h"

static lpi2c_master_config_t masterConfigTest = {0};

static gt9xx_TouchData_t gt9xx_TouchData;
static GUI_PID_STATE gt9xx_pid_state;
uint8_t err_times;

void Lpi2cInit(void)
{
    CLOCK_SetMux(kCLOCK_Lpi2cMux, LPI2C_CLOCK_SOURCE_SELECT);
	CLOCK_SetDiv(kCLOCK_Lpi2cDiv, LPI2C_CLOCK_SOURCE_DIVIDER_GT9XX);
	LPI2C_MasterGetDefaultConfig(&masterConfigTest);
	masterConfigTest.baudRate_Hz = 200000U;
	masterConfigTest.debugEnable = true;
	LPI2C_MasterInit(BOARD_TOUCH_I2C, &masterConfigTest, BOARD_TOUCH_I2C_CLOCK_FREQ_GT9XX);
}

void Lpi2cReinit(void)
{
	LPI2C_MasterGetDefaultConfig(&masterConfigTest);
	masterConfigTest.baudRate_Hz = 200000U;
	masterConfigTest.debugEnable = true;
	LPI2C_MasterInit(BOARD_TOUCH_I2C, &masterConfigTest, BOARD_TOUCH_I2C_CLOCK_FREQ_GT9XX);
}

void CtpRstSeq(void)
{
	GPIO_PinWrite(PINGROUP_LCD_CTP_INT, PININDEX_LCD_CTP_INT, 1); 
	GPIO_PinWrite(PINGROUP_LCD_CTP_RST, PININDEX_LCD_CTP_RST, 0);
	H_Delay(1);
	GPIO_PinWrite(PINGROUP_LCD_CTP_RST, PININDEX_LCD_CTP_RST, 1); 
	H_Delay(70);
}

void CtpIntPinInit(void)
{
	gpio_pin_config_t interrupt_pin_config = {kGPIO_DigitalInput, 0, kGPIO_IntRisingEdge};

    IOMUXC_SetPinMux(PINMUX_LCD_CTP_INT, 0U);
	IOMUXC_SetPinConfig(PINMUX_LCD_CTP_INT, 0x50B0u);
    GPIO_PinInit(PINGROUP_LCD_CTP_INT, PININDEX_LCD_CTP_INT, &interrupt_pin_config);
	GPIO_PortEnableInterrupts(PINGROUP_LCD_CTP_INT, 1U << PININDEX_LCD_CTP_INT);

	NVIC_SetPriority(GPIO3_Combined_0_15_IRQn, NVIC_EncodePriority(__NVIC_GetPriorityGrouping(), 4, 0));
	EnableIRQ(GPIO3_Combined_0_15_IRQn);
}

status_t i2c_read(uint8_t dev_addr, uint32_t reg_addr, uint8_t reg_addr_size, uint8_t *data_buf, uint32_t data_size)
{
    lpi2c_master_transfer_t transfer_cmd = {0};
    status_t status;

    transfer_cmd.slaveAddress = dev_addr;
    transfer_cmd.direction = kLPI2C_Read;
    transfer_cmd.subaddress = reg_addr;
    transfer_cmd.subaddressSize = reg_addr_size;
    transfer_cmd.data = data_buf;
    transfer_cmd.dataSize = data_size;
    transfer_cmd.flags = kLPI2C_TransferDefaultFlag;

    status = LPI2C_MasterTransferBlocking(BOARD_TOUCH_I2C, &transfer_cmd);
    if (status != kStatus_Success)
    {
        if (err_times++ > 4)
        {
            err_times = 0;
            BOARD_Init_Touch_Codec_Pins();
            Lpi2cInit();
            CtpRstSeq();
            CtpIntPinInit();
        }
    }

    return status;
}

status_t i2c_write(uint8_t dev_addr, uint32_t reg_addr, uint8_t reg_addr_size, uint8_t *data_buf, uint32_t data_size)
{
    lpi2c_master_transfer_t transfer_cmd = {0};
    status_t status;

    transfer_cmd.slaveAddress = dev_addr;
    transfer_cmd.direction = kLPI2C_Write;
    transfer_cmd.subaddress = reg_addr;
    transfer_cmd.subaddressSize = reg_addr_size;
    transfer_cmd.data = data_buf;
    transfer_cmd.dataSize = data_size;
    transfer_cmd.flags = kLPI2C_TransferDefaultFlag;

	status = LPI2C_MasterTransferBlocking(BOARD_TOUCH_I2C, &transfer_cmd);
    if (status != kStatus_Success)
    {
        if (err_times++ > 4)
        {
            err_times = 0;
            BOARD_Init_Touch_Codec_Pins();
            Lpi2cInit();
            CtpRstSeq();
            CtpIntPinInit();
        }
    }

    return status;
}

static int CtpClearStatus(void)
{
	uint8_t status_clear_data[1] = {0};
	int8_t write_status = 1;

	write_status = i2c_write(0x14, 0x814e, 2, status_clear_data, 1);
	if(write_status != 0)
	{
		return write_status;
	}
	return 0;
}

uint8_t Product_ID[4] = {0};
uint16_t Max_XY[2] = {0};
uint8_t trigger_type = 0;
uint8_t max_point = 0;

status_t gt9xx_RT_Init(void)
{
	status_t status = 0;

	Lpi2cInit();

	CtpRstSeq();

	for (int i = 0; i < sizeof(gt9xx_TouchData); i++)
		((uint8_t *)&gt9xx_TouchData)[i] = 0;

	i2c_read(0x14, 0x8140, 2, Product_ID, 4);

	CtpIntPinInit();

	uint8_t config_bytes[4] = {0};
	i2c_read(0x14, 0x8051, 2, config_bytes, 4);
	Max_XY[0] = (config_bytes[1] << 8) + config_bytes[0];
	Max_XY[1] = (config_bytes[3] << 8) + config_bytes[2];

	i2c_read(0x14, 0x8056, 2, config_bytes, 1);
	trigger_type = config_bytes[0] & 0x03;

	i2c_read(0x14, 0x8055, 2, config_bytes, 1);
	max_point = config_bytes[0] & 0x0f;

	return status;
}

touch_chip_status_t touch_point_state;

void gt9xx_TouchGUIMasg_Time(void)
{
	status_t status;
    uint8_t touch_report[6] = {0};

	status = i2c_read(0x14, 0x814e, 2, touch_report, sizeof(touch_report));
	if(status != kStatus_Success)
	{
		return;
	}

	touch_point_state.data = touch_report[0];

	if(touch_point_state.point.is_ready)
	{
		if (touch_point_state.point.touch_point_num)
		{
			gt9xx_pid_state.Pressed = 1;
			gt9xx_pid_state.x = (touch_report[2] | (touch_report[3] << 8));
			gt9xx_pid_state.y = touch_report[4] | (touch_report[5] << 8);
		}
		else
		{
			gt9xx_pid_state.Pressed = 0;
		}
	}
	CtpClearStatus();
}

void gt9xx_touch_msg_send(void)
{
	uint64_t msg = 0;
	uint32_t packed_coordinates = 0;

	packed_coordinates = ((uint32_t)(((uint32_t)(gt9xx_pid_state.x << 16)) | ((uint32_t)(gt9xx_pid_state.y))));
	msg = drv_packed(TOUCH_TYPE, TOUCH_ID, gt9xx_pid_state.Pressed, gt9xx_pid_state.Layer, packed_coordinates);
	TouchProcWriteMsg(msg);
}
