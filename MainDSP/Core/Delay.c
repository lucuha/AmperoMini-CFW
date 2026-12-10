/*
 * 维护 DSP 的系统节拍计数，并基于该计数实现阻塞延时。
 * Maintains the DSP system tick count and uses it to implement blocking delays.
 */

#include "config.h"

static __IO uint32_t uwTick;

void H_IncTick(void)
{	
  uwTick++;
}

uint32_t GetTick(void)
{
  return uwTick;
}

void H_Delay(__IO uint32_t Delay)
{
  uint32_t tickstart = 0U;
  tickstart = GetTick();
  while((GetTick() - tickstart) < Delay)
  {
  }
}
