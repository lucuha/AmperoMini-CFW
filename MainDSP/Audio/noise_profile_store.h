#ifndef AMPERO_NR_PROFILE_STORE_H
#define AMPERO_NR_PROFILE_STORE_H
#include "noise_profile.h"
void NrProfileBoot(void);
void NrProfileService(void);
void NrProfileRestore(unsigned slot, unsigned kind, NrProfileHook hook);
int NrProfileCapture(unsigned slot, unsigned kind, NrProfileHook hook);
#endif
