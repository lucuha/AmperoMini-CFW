/*
 * 初始化 FT6236U 触摸控制器，读取触点并将触摸事件送往界面。
 * Initializes the FT6236U touch controller, reads touch points and forwards touch events to the UI.
 *
 * Copyright (c) 2016, Freescale Semiconductor, Inc.
 * Copyright 2016-2017 NXP
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * o Redistributions of source code must retain the above copyright notice, this list
 * of conditions and the following disclaimer.
 *
 * o Redistributions in binary form must reproduce the above copyright notice, this
 * list of conditions and the following disclaimer in the documentation and/or
 * other materials provided with the distribution.
 *
 * o Neither the name of the copyright holder nor the names of its
 * contributors may be used to endorse or promote products derived from this
 * software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
 * ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "fsl_common.h"
#include "fsl_debug_console.h"
#include "fsl_lpi2c.h"
#include "ft6236U_rt.h"
#include "fsl_gpio.h"
#include "emwin_support.h"
#include "GUI.h"
#include "fsl_iomuxc.h"

#include "Message.h"

TouchData_t TouchData;
lpi2c_master_transfer_t xfer;

static GUI_PID_STATE pid_stateBack;
GUI_PID_STATE pid_state;

lpi2c_master_config_t masterConfigTest = {0};
uint8_t mode = 0;

__IO uint32_t I2C_InitSuccess = 0xAAAAAAAA;

void ResetFT6236U(void)
{
	I2C_InitSuccess = 0xAAAAAAAA;
}

status_t FT6236U_RT_Init(void)
{
    return 0;
}

void FT6236U_RT_ReInit(void)
{
}

status_t FT6236U_RT_Denit(void)
{
    return kStatus_Success;
}

status_t FT6236U_RT_ReadTouchData(TouchData_t *TouchData)
{
	status_t status;

	status = LPI2C_MasterTransferBlocking(LPI2C1, &xfer);
	if(status != kStatus_Success)
	{
		__NOP();
		I2C_InitSuccess = 0xAAAAAAAA;
	}

    return status;
}

status_t FT6236U_RT_GetSingleTouch(uint16_t *touch_event, uint16_t *touch_x, uint16_t *touch_y)
{
    status_t status;

	status = FT6236U_RT_ReadTouchData(&TouchData);
	if(status!= kStatus_Success)
		__NOP();	

	*touch_event = TouchData.TouchGroup[0].Touch1.EventFlag;
	*touch_x = 480 - ((TouchData.TouchGroup[0].Touch1.TouchXPos11_8<<8) | 
					  (TouchData.TouchGroup[0].Touch1.TouchXPos7_0));
	*touch_y = 800 - ((TouchData.TouchGroup[0].Touch1.TouchYPos11_8<<8) | 
					  (TouchData.TouchGroup[0].Touch1.TouchYPos7_0));
    return status;
}

void HouchIsrProcess(void)
{
	TouchGUIMasg_Time();
}

#include "Message.h"

#define fabs_w(a) (((a)<0)?(0-(a)):(a))
#define Direc(a) (((a)<0)?(1):(0))

uint16_t touch_event;
uint16_t touch_x;
uint16_t touch_y;	
extern uint32_t PEAKTIME[32];

void TouchGUIMasg_Time(void)
{
	if(I2C_InitSuccess == 0x55555555)
	{
		uint32_t XY_Por=0;
		uint64_t msg = 0;
		if (kStatus_Success != 
			FT6236U_RT_GetSingleTouch(&touch_event, &touch_x, &touch_y))
		{
			__NOP();
		}
		if (touch_event != 3)
		{
			pid_state.x = 480 - touch_x;
			pid_state.y = 800 - touch_y;
			pid_state.Pressed = ((touch_event == 0) || (touch_event == 2));
			pid_state.Layer = 0;

			if((pid_stateBack.x != pid_state.x)||
				(pid_stateBack.y != pid_state.y)||
				(pid_stateBack.Pressed != pid_state.Pressed))
			{
				XY_Por = ((uint32_t)(((uint32_t)(pid_state.x<<16))|((uint32_t)(pid_state.y))));
				msg = drv_packed(TOUCH_TYPE, TOUCH_ID, pid_state.Pressed, pid_state.Layer, XY_Por);
				TouchProcWriteMsg(msg);

				pid_stateBack = pid_state;
			}
		}
	}
}
