/*
 * 声明用于延后执行 DSP 音频处理的 PendSV 初始化与触发接口。
 * Declares the PendSV setup and trigger functions for deferred DSP audio processing.
 */

#ifndef __PENDSV_H
#define __PENDSV_H

void Init_PendSV(void);
void trigger_PendSV(void);

#endif
