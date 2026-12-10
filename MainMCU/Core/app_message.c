/*
 * 管理 MCU 的按键和触摸消息队列。
 * Manages the MCU key and touch message queues.
 */

#include "app_message.h"
#include <string.h>

uint64_t MsgBuff[MSGBUFF_SIZE];
uint16_t Writew;
uint16_t Readw;

void MsgInit(void)
{
	memset(MsgBuff, 0, MSGBUFF_SIZE);
	Writew  = Readw = 0;
}

#define APP_MESSAGE_FREE_SLOTS(rd,wr,len)   ((len)-((wr)>=(rd)?(wr)-(rd):(wr)+(len)-(rd)))
void WriteMsg(uint64_t msg)
{
	if(APP_MESSAGE_FREE_SLOTS(Readw,Writew,MSGBUFF_SIZE) >= 1)
	{
		MsgBuff[Writew++]=msg;
		if(Writew>=MSGBUFF_SIZE)
			Writew=0;
	}
}

uint64_t ReadMsg(void)
{
  uint64_t msg=0;

	if(Writew!=Readw)
		msg = MsgBuff[Readw++];
	if(Readw>=MSGBUFF_SIZE)
		Readw=0;

	return msg;
}

void ClearMsg(void)
{
	Writew=0;Readw=0;
}

uint64_t TouchProcMsgBuff[MSGBUFF_SIZE];
uint16_t TouchProcWritew;
uint16_t TouchProcReadw;

void TouchProcMsgInit(void)
{
	memset(TouchProcMsgBuff, 0, MSGBUFF_SIZE);
	TouchProcWritew  = TouchProcReadw = 0;
}

void TouchProcWriteMsg(uint64_t msg)
{
	TouchProcMsgBuff[TouchProcWritew++]=msg;
	if(TouchProcWritew>=MSGBUFF_SIZE)
		TouchProcWritew=0;
}

uint64_t TouchProcReadMsg(void)
{
  uint64_t msg=0;

	if(TouchProcWritew!=TouchProcReadw)
		msg = TouchProcMsgBuff[TouchProcReadw++];
	if(TouchProcReadw>=MSGBUFF_SIZE)
		TouchProcReadw=0;

	return msg;
}

void TouchProcClearMsg(void)
{
	TouchProcWritew=0;TouchProcReadw=0;
}
