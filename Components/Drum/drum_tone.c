/*
 * 根据鼓音事件播放采样，并将活动声部混入音频缓冲区。
 * Plays drum samples in response to note events and mixes the active voices into the audio buffer.
 */

#include <stdint.h>
#include "drum.h"

struct
{
	uint16_t   time[DRUM_TONE];
	uint32_t  addr[DRUM_TONE];
}s_tone;

uint16_t midi_buff[DRUM_PRONUNCIATION];
uint16_t midi_wr;
uint16_t midi_rd;
int16_t drum_style_buff[DRUM_PRONUNCIATION][AUDIO_BUFF];
uint16_t  drum_tone[DRUM_PRONUNCIATION];
uint16_t  drum_time[DRUM_PRONUNCIATION];
uint32_t drum_addr[DRUM_PRONUNCIATION];

void drum_tone_init(uint32_t addr)
{
	uint16_t  tone_index;
	uint32_t loaded_tone_count,stored_tone_count;
	volatile uint32_t  time;
	midi_wr = 0;
	midi_rd = 0;
	User_memset((uint16_t *)drum_style_buff,0,sizeof(drum_style_buff)>>1);
	User_memset(drum_tone,0,sizeof(drum_tone)>>1);
	User_memset(drum_time,0,sizeof(drum_time)>>1);
	User_memset((uint16_t *)drum_addr,0,sizeof(drum_addr)>>1);	
	stored_tone_count = *((uint32_t *)addr);
	loaded_tone_count = min(stored_tone_count,DRUM_TONE);
	for(tone_index=0;tone_index<loaded_tone_count;tone_index++)
	{
		s_tone.addr[tone_index] = *(uint32_t*)(addr + 4 + (tone_index<<2));
		s_tone.addr[tone_index] = s_tone.addr[tone_index] + addr;
	}
	for(tone_index=0;tone_index<loaded_tone_count;tone_index++)
	{
		time = *(uint32_t*)(addr + 4 + (stored_tone_count<<2)+(tone_index<<2));
		s_tone.time[tone_index] = ((uint16_t)time*44)/AUDIO_BUFF;
	}
}

void midi_send(uint16_t data)
{
	midi_buff[midi_wr++] = data;
	if(midi_wr==DRUM_PRONUNCIATION)
		midi_wr = 0;
}

static inline uint16_t midi_receive(void)
{
	uint16_t data = 0;
	if(midi_wr!=midi_rd)
	{
		data = midi_buff[midi_rd++];
		if(midi_rd==DRUM_PRONUNCIATION)
			midi_rd = 0;
	}
	return data;
}

void drum_tone_process(int32_t *dat)
{
    int32_t mixed_sample = 0;uint16_t note_event = 0;
	uint16_t i,j;

	while(1)
	{
        note_event = midi_receive();
        if(note_event == 0)
        {
            break;
        }
		for(i=0;i<DRUM_PRONUNCIATION;i++)
		{
			if(drum_time[i] == 0)
			{
				drum_tone[i] = note_event;
				drum_addr[i] = s_tone.addr[drum_tone[i]>>8];
				drum_time[i] = s_tone.time[drum_tone[i]>>8];
				break;
			}
		}
	}
	for(i=0;i<AUDIO_BUFF;i++)
	{
		mixed_sample = 0;
		for(j=0;j<DRUM_PRONUNCIATION;j++)
		{
			mixed_sample += (int32_t)(((int32_t)drum_style_buff[j][i])*((int32_t)(drum_tone[j]&0x7f)));

			mixed_sample = limter24(mixed_sample);
		}
		*dat++ = mixed_sample;
	}

	for(i=0;i<DRUM_PRONUNCIATION;i++)
	{
		if(drum_time[i])
		{
			user_memorycopy((uint16_t *)drum_style_buff[i],
							(uint16_t *)drum_addr[i],
							AUDIO_BUFF);
			drum_addr[i] += (AUDIO_BUFF*2);
			drum_time[i] --;
		}
		else
		{
			User_memset((uint16_t *)drum_style_buff[i],0,AUDIO_BUFF);
		}
	}
}
