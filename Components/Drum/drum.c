/*
 * 初始化鼓机并按播放状态合成鼓音，应用鼓机音量。
 * Initializes the drum machine, renders playback and applies the drum volume.
 */

#include "audio.h"
#include "config.h"
#include "drum.h"
#include "dsp_realtime_control.h"

static int32_t drumvol;
static uint8_t drum_style_init_done_flag;

void drum_init(void)
{
	drumvol = 0;
	uint32_t style_addr;
	uint32_t tone_addr;

	DrumSyncPinInit();

	style_addr = ((uint32_t)_acstyle);
	tone_addr = ((uint32_t)_actone);
	drum_style_init(style_addr);
	drum_tone_init(tone_addr);
	drum_style_init_done_flag = 1;
}

void drum_process(int32_t *dat)
{
	int i;

	if(drum_style_init_done_flag != 1)
	{
		return;
	}

	drum_style(HardwareParamter.GlobalPara.DrumStyle,
				HardwareParamter.DrumState,
				HardwareParamter.GlobalPara.DrumBpm);

	drum_tone_process(dat);
	for(i=0;i<AUDIO_BUFF;i++)
	{
		if(HardwareParamter.GlobalPara.DrumVol>drumvol)
			drumvol++;
		else if(HardwareParamter.GlobalPara.DrumVol<drumvol)
			drumvol--;
		dat[i]=((dat[i])*drumvol)>>8;
	}
}
