#ifndef AMPERO_NAM_BANK_WIRE_H
#define AMPERO_NAM_BANK_WIRE_H
#include <stdint.h>
/* Model 0 is reserved and unsupported (formerly embedded). */
enum { NAM_BANK_SLOTS=10, NAM_BANK_WORDS=1871, NAM_BANK_NAME=24,
       NAM_BANK_BYTES=4*NAM_BANK_WORDS, NAM_SPI_WORDS=8,
       NAM_SPI_CHUNKS=(NAM_BANK_WORDS+NAM_SPI_WORDS-1)/NAM_SPI_WORDS };
#define NAM_SPI_DATA UINT32_C(0x30040005)
static inline int nam_bank_word_valid(uint32_t bits)
{
    return (bits & UINT32_C(0x7f800000)) != UINT32_C(0x7f800000);
}
#endif
