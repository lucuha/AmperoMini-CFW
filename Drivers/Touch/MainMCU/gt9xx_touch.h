/*
 * 声明 GT9xx 触摸控制器的初始化、I2C 写入和界面事件接口。
 * Declares GT9xx touch controller initialization, I2C writes and UI event interfaces.
 */

#ifndef _GT9XX_TOUCH_H_
#define _GT9XX_TOUCH_H_

#include "fsl_common.h"
#include "fsl_lpi2c.h"
#include "fsl_gpio.h"
#include "emwin_support.h"
#include "fsl_iomuxc.h"
#include "app_message.h"

#define gt9xx_RT_MAX_TOUCHES (1U)

typedef __PACKED_STRUCT {
	uint8_t NumberTouchPoints:4;
	uint8_t HaveKey:1;
	uint8_t Rsvd:1;
	uint8_t LargeDetect:1;
	uint8_t BufferStatus:1;
}gt9xx_Touch_t;

typedef __PACKED_STRUCT{
	uint8_t track_id:4;
	uint8_t Reserved:3;
	uint8_t TouchSta:1;
	uint8_t point_x_lowByte;
	uint8_t point_x_highByte;
	uint8_t point_y_lowByte;
	uint8_t point_y_highByte;
	uint8_t PointSize;
	uint8_t pointSize;
	uint8_t Reserved1;	
}gt9xx_TouchGroup_t;

typedef __PACKED_STRUCT {
	gt9xx_Touch_t Touch1;
	gt9xx_TouchGroup_t TouchGroup[gt9xx_RT_MAX_TOUCHES];
}gt9xx_TouchData_t;

typedef union
{
	uint8_t data;
	struct
	{
		uint8_t touch_point_num:4;
		uint8_t have_key:1;
		uint8_t revd:1;
		uint8_t large_detect:1;
		uint8_t is_ready:1;
	}point;
}touch_chip_status_t;

status_t i2c_write(uint8_t dev_addr, uint32_t reg_addr, uint8_t reg_addr_size, uint8_t *data_buf, uint32_t data_size);

status_t gt9xx_RT_Init(void);
void gt9xx_TouchGUIMasg_Time(void);
void gt9xx_touch_msg_send(void);

#endif
