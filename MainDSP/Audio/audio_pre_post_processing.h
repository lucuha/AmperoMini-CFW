/*
 * 声明效果链和 USB 输入使用的音频预处理与后处理接口。
 * Declares audio preprocessing and postprocessing interfaces for the effects chain and USB input.
 */

#ifndef __FXPROCESS_H
#define __FXPROCESS_H

#include "global.h"

void preProcessInit(void);
void postProcessInit(void);
/* If drum is NULL, process USB dry only; leave input and meters untouched. */
void preProcessPcm(int32_t *input, int32_t *usbDry, const int32_t *drum);
void postProcess(float *data, uint16_t frameSize);

#endif
