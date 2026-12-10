#ifndef AMPERO_MCU_NAM_BANK_H
#define AMPERO_MCU_NAM_BANK_H
#include "nam_bank_wire.h"
int NamBankName(unsigned slot, char name[NAM_BANK_NAME]);
/* Returned words are borrowed until the next bank read/write. */
const uint32_t *NamBankRead(unsigned slot);
int NamBankSysEx(const uint8_t *data, unsigned length);
#endif
