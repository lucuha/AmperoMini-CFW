/* GNU C reset and exception entry for both Ampero Mini processors. */
#include <stdint.h>

typedef void (*init_func_t)(void);

extern uint8_t __stack_top;
extern const uint32_t __copy_table_start[], __copy_table_end[];
extern const uint32_t __zero_table_start[], __zero_table_end[];
extern init_func_t __preinit_array_start[], __preinit_array_end[];
extern init_func_t __init_array_start[], __init_array_end[];

extern void SystemInit(void);
extern int main(void);
void Reset_Handler(void);

void DefaultISR(void);
void DefaultISR(void)
{
    for (;;) {
        __asm__ volatile ("wfi");
    }
}

#define VECTOR_VALUE(value)
#define VECTOR_DEFAULT_RANGE(first, last)
#define VECTOR_IRQ(name) void name(void) __attribute__((weak, alias("DefaultISR")));
#define VECTOR_DRIVER(name, driver)                                              \
    VECTOR_IRQ(driver)                                                           \
    void name(void) __attribute__((weak));                                       \
    void name(void) { driver(); }
#include "vectors.inc"
#undef VECTOR_DRIVER
#undef VECTOR_IRQ
#undef VECTOR_DEFAULT_RANGE
#undef VECTOR_VALUE

#define VECTOR_VALUE(value) (uintptr_t)(value),
#define VECTOR_DEFAULT_RANGE(first, last) [first ... last] = (uintptr_t)DefaultISR,
#define VECTOR_IRQ(name) VECTOR_VALUE(name)
#define VECTOR_DRIVER(name, driver) VECTOR_VALUE(name)
__attribute__((used, section(".vectors"), aligned(1024)))
const uintptr_t __Vectors[] = {
#include "vectors.inc"
};
#undef VECTOR_DRIVER
#undef VECTOR_IRQ
#undef VECTOR_DEFAULT_RANGE
#undef VECTOR_VALUE

_Static_assert(sizeof __Vectors == 1024, "incorrect MIMXRT1052 vector table size");

__attribute__((used, noinline, noreturn))
static void reset_c(void)
{
    SystemInit(); /* Configure FPU, watchdog and caches before the C runtime. */
    __asm__ volatile ("dsb sy\n\tisb sy" ::: "memory");

    for (const uint32_t *table = __copy_table_start; table != __copy_table_end; table += 3) {
        const uint8_t *src = (const uint8_t *)(uintptr_t)table[0];
        volatile uint8_t *dst = (volatile uint8_t *)(uintptr_t)table[1];
        for (uint32_t i = 0; i < table[2]; ++i) {
            dst[i] = src[i];
        }
    }
    for (const uint32_t *table = __zero_table_start; table != __zero_table_end; table += 2) {
        volatile uint32_t *dst = (volatile uint32_t *)(uintptr_t)table[0];
        for (uint32_t i = 0; i < table[1] / sizeof *dst; ++i) {
            dst[i] = 0;
        }
    }
    __asm__ volatile ("dsb sy\n\tisb sy" ::: "memory");
    for (init_func_t *p = __preinit_array_start; p != __preinit_array_end; ++p) {
        (*p)();
    }
    for (init_func_t *p = __init_array_start; p != __init_array_end; ++p) {
        (*p)();
    }
    __asm__ volatile ("cpsie i" ::: "memory");
    (void)main();
    DefaultISR();
    __builtin_unreachable();
}

/* The device bootloader enters by branching to vector[1]. Do not use
 * the incoming stack before reinstating this application's MSP and VTOR. */
__attribute__((naked, section(".text.reset")))
void Reset_Handler(void)
{
    __asm__(
        "cpsid i\n"
        "ldr r0, =0xe000ed08\n"
        "ldr r1, =__Vectors\n"
        "str r1, [r0]\n"
        "ldr r2, [r1]\n"
        "msr msp, r2\n"
        "dsb sy\n"
        "isb sy\n"
        "b reset_c\n"
    );
}
