/*
 * 初始化 DSP 应用并调度消息处理与音频处理任务。
 * Initializes the DSP application and dispatches its message and audio processing tasks.
 */

#include "app.h"
#include "audio_profile.h"

#define CHECK_BUTTON()  ((*pDPI_PIN_STAT)& DPI_PB07)

void ProcessmainInit(void)
{
    sys_init();
}

void Processmain(void)
{              
    {                   
#ifdef AMPERO_AUDIO_PROFILE
        audio_profile_stage = AUDIO_STAGE_MSG;
#endif
        msg_process_task();
#ifdef AMPERO_AUDIO_PROFILE
        audio_profile_stage = AUDIO_STAGE_OTHER;
#endif

        audio_process_task();
    }
}
