#ifndef AMPERO_IR_USB_BANK_H
#define AMPERO_IR_USB_BANK_H
#include "config.h"
int IrUsbReadExtra(unsigned model, IRWav_t *out);
int IrUsbName(unsigned model, char name[25]);
int IrUsbRecover(void);
int IrUsbSysEx(const uint8_t *data, unsigned length);
#endif
