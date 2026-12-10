/*
 * 初始化 DSP 应用并调度消息处理与音频处理任务。
 * Initializes the DSP application and dispatches its message and audio processing tasks.
 */

#include "app.h"

#define CHECK_BUTTON()  ((*pDPI_PIN_STAT)& DPI_PB07)

void ProcessmainInit(void)
{
    sys_init();
}

void Processmain(void)
{              
    {                   
        msg_process_task();

        audio_process_task();
    }
}
