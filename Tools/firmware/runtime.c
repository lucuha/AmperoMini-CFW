/* GNU/newlib compatibility for the Ampero Mini firmware applications. */
#include <errno.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <unistd.h>

extern char __heap_start[];
extern char __heap_end[];

/*
 * The boot/runtime map reserves a fixed DTCM heap before the stack.
 * Do not let the libnosys implementation grow past this partition.
 */
void *_sbrk(ptrdiff_t increment)
{
    static uintptr_t current;
    const uintptr_t start = (uintptr_t)__heap_start;
    const uintptr_t limit = (uintptr_t)__heap_end;
    uintptr_t previous = current ? current : start;

    if (increment >= 0) {
        const uintptr_t growth = (uintptr_t)increment;
        if (growth <= limit - previous) {
            current = previous + growth;
            return (void *)previous;
        }
    } else {
        /* Avoid signed overflow for PTRDIFF_MIN. */
        const uintptr_t shrink = (uintptr_t)(-(increment + 1)) + 1u;
        if (shrink <= previous - start) {
            current = previous - shrink;
            return (void *)previous;
        }
    }
    errno = ENOMEM;
    return (void *)-1;
}

/* Arm Compiler 5 hard-float math entry points used by some emWin objects.
 * GNU has the same VFP parameter/result convention for these double calls. */
double __hardfp_ceil(double value) { return ceil(value); }
double __hardfp_floor(double value) { return floor(value); }
double __hardfp_sqrt(double value) { return sqrt(value); }

/*
 * Newlib uses _SC_PAGESIZE to round malloc's arena growth. Libnosys reports
 * 4096 bytes, larger than our entire 2048-byte heap. DTCM is not paged;
 * report a small allocation quantum so independent allocations can coexist.
 */
long sysconf(int name)
{
    if (name == _SC_PAGESIZE)
        return 64;
    errno = EINVAL;
    return -1;
}
