/*
 * 定义鼓机播放数据及节奏解码、音色合成和混音接口。
 * Defines drum playback data and declares interfaces for pattern decoding, sample playback and mixing.
 */

#ifndef DRUM_H_
#define DRUM_H_

#include "config.h"
#include "time.h" 

extern const unsigned char _actone[603700UL + 1];
extern const unsigned char _acstyle[20824UL + 1];

#define AUDIO_BUFF 64

#define DRUM_ADDR _acdrum
#define DRUM_TONE 13
#define DRUM_PRONUNCIATION 32
#define STYLE_TYPE 100
#define STYLE_BUFFLEN 400

#ifndef NULL
#define NULL			(0)
#endif

#ifndef bit
#define bit(x)        	(1<<x)
#endif

#ifndef min
#define min(a,b)		(a>b?b:a)
#endif

#ifndef max
#define max(a,b)		(a<b?a:b)
#endif

#ifndef Big_Edian
#define Big_Edian(addr) (addr)
#endif

#define STOP 0
#define PLAY 1

#define TICK 		(120)

#define TIMECLK 	(HardwareParamter.Timer4CunFreq)

void drum_style_init(uint32_t addr);
void drum_tone_init(uint32_t addr);
void midi_send(uint16_t data);
void drum_style(uint16_t id,uint16_t status,uint16_t tempo);
void drum_tone_process(int32_t *dat);

void drum_init(void);
void drum_process(int32_t *dat);

static inline unsigned int sdram_cpy(uint32_t dst,
									uint32_t src,
									uint32_t size)
{
	uint32_t i;
	for(i=0;i<size;i++)
	{
	  *((uint16_t*)dst+i) = *((uint16_t*)src+i);
	}
	return 0;
}

static inline void User_memset(uint16_t *dist,uint32_t data,uint32_t len)
{
	uint32_t i;
	for(i = 0;i<len;i++)
	{
		*dist++ = data;
	}
}	
static inline void user_memorycopy(uint16_t *dst,uint16_t *src,uint16_t size)
{
	uint16_t i;
	for(i=0;i<size;i++)
	{
		*dst++ = *src++;
	}
}	

static inline int32_t limter24(int32_t dat) 
{
	if (dat > 8388600)
		dat = 8388600;
	else if (dat < -8388600)
		dat = -8388600;
	return dat;
}

#endif
