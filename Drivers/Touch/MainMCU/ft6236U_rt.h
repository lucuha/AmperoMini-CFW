/*
 * 声明 FT6236U 初始化、触点读取及界面事件处理接口。
 * Declares FT6236U initialization, touch point reading and UI event handling interfaces.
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

#ifndef _FT6236U_RT_H_
#define _FT6236U_RT_H_

#include "fsl_common.h"

extern uint8_t flag_xpos;
#define FT6236U_RT_MAX_TOUCHES (2U)

typedef __PACKED_STRUCT {
		uint8_t TouchXPos11_8:4;
		uint8_t ReservedBit2:2;
		uint8_t EventFlag:2;
		uint8_t TouchXPos7_0:8;
		uint8_t TouchYPos11_8:4;
		uint8_t TouchID:4;
		uint8_t TouchYPos7_0:8;
}Touch_t;

typedef __PACKED_STRUCT{
	Touch_t Touch1;
	uint8_t Reserved[2];
}TouchGroup_t;

typedef __PACKED_STRUCT {
	uint8_t DecideMode;
	uint8_t GestID;
	uint8_t NumTouchPoints:4;
	uint8_t ReservedBit1:4;
	TouchGroup_t TouchGroup[FT6236U_RT_MAX_TOUCHES];
}TouchData_t;

void ResetFT6236U(void);

void FT6236U_RT_ReInit(void);
status_t FT6236U_RT_Init(void);
status_t FT6236U_RT_Denit(void);
status_t FT6236U_RT_GetSingleTouch(uint16_t *touch_event, uint16_t *touch_x, uint16_t *touch_y);

void TouchGUIMasg_Time(void);

void HouchIsrProcess(void);

#endif
