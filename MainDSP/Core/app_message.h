/*
 * 定义 DSP 应用事件的消息字段与打包格式。
 * Defines the fields and packed format of DSP application events.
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

#endif
