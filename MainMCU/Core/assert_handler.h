/*
 * 定义记录表达式、文件名和行号的 MCU 断言宏。
 * Defines the MCU assertion macro that records the expression, source file and line number.
 */

#ifndef __ERRORPROCESS_H
#define __ERRORPROCESS_H

#include "fsl_device_registers.h"
#include "config.h"
#include "app_message.h"
#include "adc_sampling.h"
#include "GUI.h"
#include "fsl_debug_console.h"
#include "w25q64_flexspi.h"
#include "ft6236U_rt.h"
#include "time.h" 
#include <assert.h>

void aeabi_assert(uint32_t error, const char *failedExpr, const char *file, int line);

#ifndef APP_ASSERT_FILE
#define APP_ASSERT_FILE __FILE__
#endif
#if defined(__CC_ARM)
#define _assert_(e) ((e) ? (void)0 : __CLIBNS __aeabi_assert(#e, APP_ASSERT_FILE, __LINE__), (__ARM_PROMISE)((e)?1:0))
#else
/* Call the same on-device handler without Arm's assert.h internals. */
__NO_RETURN void __aeabi_assert(const char *failedExpr, const char *file, int line);
#define _assert_(e) ((e) ? (void)0 : __aeabi_assert(#e, APP_ASSERT_FILE, __LINE__))
#endif

#endif
