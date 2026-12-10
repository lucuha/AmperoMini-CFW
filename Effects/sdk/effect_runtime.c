/*
 * 自制效果所需的最小运行库（编译器可能生成对这些函数的调用）。
 * Minimal runtime for custom effects: the compiler may emit calls to these.
 */

#include "ampero_effect.h"

void *memset(void *dst, int value, size_t count)
{
    volatile uint8_t *d = dst; /* volatile: keep clang from turning this loop into memset */
    while (count--)
        *d++ = (uint8_t)value;
    return dst;
}

void *memcpy(void *dst, const void *src, size_t count)
{
    volatile uint8_t *d = dst;
    const uint8_t *s = src;
    while (count--)
        *d++ = *s++;
    return dst;
}

void *memmove(void *dst, const void *src, size_t count)
{
    volatile uint8_t *d = dst;
    const uint8_t *s = src;
    if (d < s) {
        while (count--)
            *d++ = *s++;
    } else {
        while (count--)
            d[count] = s[count];
    }
    return dst;
}

/* AEABI aliases some code paths use. */
void __aeabi_memset(void *dst, size_t count, int value) { memset(dst, value, count); }
void __aeabi_memset4(void *dst, size_t count, int value) { memset(dst, value, count); }
void __aeabi_memset8(void *dst, size_t count, int value) { memset(dst, value, count); }
void __aeabi_memclr(void *dst, size_t count) { memset(dst, 0, count); }
void __aeabi_memclr4(void *dst, size_t count) { memset(dst, 0, count); }
void __aeabi_memclr8(void *dst, size_t count) { memset(dst, 0, count); }
void __aeabi_memcpy(void *dst, const void *src, size_t count) { memcpy(dst, src, count); }
void __aeabi_memcpy4(void *dst, const void *src, size_t count) { memcpy(dst, src, count); }
void __aeabi_memcpy8(void *dst, const void *src, size_t count) { memcpy(dst, src, count); }
void __aeabi_memmove(void *dst, const void *src, size_t count) { memmove(dst, src, count); }
void __aeabi_memmove4(void *dst, const void *src, size_t count) { memmove(dst, src, count); }
void __aeabi_memmove8(void *dst, const void *src, size_t count) { memmove(dst, src, count); }
