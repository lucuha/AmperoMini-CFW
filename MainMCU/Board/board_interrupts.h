/*
 * 声明读取和清除 MCU 触摸中断标志的接口。
 * Declares functions to read and clear the MCU touch interrupt flag.
 */

#ifndef __IRQ_PROCESS_H__
#define __IRQ_PROCESS_H__

void clear_touched_flag(void);
uint8_t is_touched(void);

#endif
