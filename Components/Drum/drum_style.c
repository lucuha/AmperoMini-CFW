/*
 * 按选定的节奏型和速度解码节奏数据，产生鼓音触发事件。
 * Decodes the selected drum pattern at the requested tempo and emits note events.
 */

#include "audio.h"
#include "config.h"
#include "drum.h"
#include "string.h"
#include "dsp_realtime_control.h"

uint32_t 	style_tick;
uint32_t 	midi_tick;
uint16_t 	style_buff[STYLE_BUFFLEN];
uint16_t 	style_id;
uint16_t 	style_status;
uint16_t 	style_tempo;
uint16_t 	style_pt;

uint8_t SyncOutState;
uint32_t Beat_tick;
uint32_t Beat;

uint32_t 	style_addr[STYLE_TYPE];

void drum_style_init(uint32_t addr)
{
	unsigned int style_index;
	unsigned long stored_style_count,loaded_style_count;
	SyncOutState = 0;
	Beat_tick = 0;
	Beat = 0;

	style_tick = 0;
	midi_tick = 0;
	style_id = 0xffff;
	style_tempo = 0xffff;
	style_pt =0;
	style_status = STOP;
	User_memset(style_buff,0,sizeof(style_buff)>>1);
	stored_style_count = *((uint32_t *)Big_Edian(addr));
	loaded_style_count = (min(stored_style_count,STYLE_TYPE));
	for(style_index=0;style_index<loaded_style_count;style_index++)
	{
		style_addr[style_index] = addr + ((uint32_t *)addr)[style_index+1];
	}
}

static inline uint8_t drum_decode(void)
{
	uint16_t style_event;
decode__start:
	style_event = style_buff[style_pt++];
	if(style_pt > STYLE_BUFFLEN)
	{
		style_pt = 0;
		goto decode__start;
	}
	else if(style_event<0xf000&&style_event>0x7fff)
	{
		midi_send(style_event&0x7fff);
		goto decode__start;
	}
	else if(style_event<=0x7fff)
	{
		style_tick = style_event;
	}
	else if(style_event==0xffff)
	{
		style_pt = 0;
		return 1;
	}
	return 0;
}

static inline uint16_t tempo_to_prd(uint16_t tempo)
{
	uint32_t tick_period_us = (60000.0f/((float)tempo*120.0f))*1000.0f;
	return tick_period_us;
}

void drum_style(uint16_t id,uint16_t status,uint16_t tempo)
{
	static uint32_t BeatOld = 0xffffffff;
	if(status != style_status)
	{
		style_status = status;
		if(style_status == PLAY)
		{
			Tick_start();
			BeatOld = 0xffffffff;
			Beat_tick = 0;

			SyncOutState = !SyncOutState;
			DrumSyncPin(SyncOutState);
		}
		else
		{
			Tick_stop();
			midi_tick = 0;
			style_tick = 0;
			style_pt = 0;
		}
	}
	if(id!=style_id)
	{
		Tick_stop();

		Beat_tick = 0;
		Beat = 0;

		midi_tick = 0;
		style_tick = 0;
		style_pt = 0;
		style_status = STOP;
		user_memorycopy(style_buff,(uint16_t *)style_addr[id],STYLE_BUFFLEN);
		style_id = id;
		return;
	}

	if(style_tempo != tempo)
	{
		style_tempo = tempo;
		Tick_prdset(tempo_to_prd(style_tempo));
	}
	if(style_status == PLAY)
	{
		uint32_t elapsed_ticks = Tick_get();
		midi_tick += elapsed_ticks;
		Beat_tick += elapsed_ticks;

		if( Beat_tick<(120*1))
			Beat = 1;
		else if(Beat_tick>=(120*1) && Beat_tick<(120*2))
			Beat = 2;
		else if(Beat_tick>=(120*2) && Beat_tick<(120*3))
			Beat = 3;
		else if(Beat_tick>=(120*3) && Beat_tick<(120*4))
			Beat = 4;
		else
		{
			Beat_tick -= (120*4);
			Beat = 1;
		}

		if(Beat != BeatOld)
		{
			BeatOld = Beat;

			SyncOutState = !SyncOutState;
			DrumSyncPin(SyncOutState);
		}

		if(style_tick>midi_tick)
		{
			style_tick-=midi_tick;
			midi_tick = 0;
		}
		else
		{
			midi_tick -= style_tick;
			style_tick = 0;
			if(drum_decode() == 1)
			{
				Tick_stop();
				midi_tick = 0;
				style_tick = 0;
				style_pt = 0;

				style_status = STOP;
			}
		}
	}
}
