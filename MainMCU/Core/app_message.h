/*
 * 定义 MCU 输入事件格式并声明按键和触摸消息队列接口。
 * Defines MCU input event formats and declares key and touch message queue interfaces.
 */

#ifndef __MESSAGE_H
#define __MESSAGE_H

#include "fsl_device_registers.h"
#include "config.h"

typedef union
{    
    uint64_t msg64;
    struct
    {
		uint32_t time;
		uint16_t spec;
		uint8_t val;
		uint8_t id:4;
		uint8_t type:4;
    }u64;
}t_msg;

#define drv_packed(type,id,val,spec,time)  ((((uint64_t)(((uint64_t)type)<<60))&0xf000000000000000LU)|\
											(((uint64_t)(((uint64_t)id)<<56))&  0x0f00000000000000LU)|\
											(((uint64_t)(((uint64_t)val)<<48))& 0x00ff000000000000LU)|\
											(((uint64_t)(((uint64_t)spec)<<32))&0x0000ffff00000000LU)|\
											(((uint64_t)(((uint64_t)time)))&    0x00000000ffffffffLU))

#define MSGBUFF_SIZE 128

void MsgInit(void);
void WriteMsg(uint64_t msg);
uint64_t ReadMsg(void);
void ClearMsg(void);

void TouchProcMsgInit(void);
void TouchProcWriteMsg(uint64_t msg);
uint64_t TouchProcReadMsg(void);
void TouchProcClearMsg(void);

#endif
