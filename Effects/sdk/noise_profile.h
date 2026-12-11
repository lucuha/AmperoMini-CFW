#ifndef AMPERO_NOISE_PROFILE_H
#define AMPERO_NOISE_PROFILE_H
#include <stdint.h>

/* Persistent baseline only; filter history and adaptive state are transient. */
enum {
    NR_PROFILE_DENOISE = 1, NR_PROFILE_NOISE_RED = 2,
    NR_PROFILE_SLOTS = 9, NR_DENOISE_BINS = 513, NR_DENOISE_BANDS = 18,
    NR_NOISE_RED_BANDS = 8,
    NR_PROFILE_WORDS = NR_DENOISE_BINS + NR_DENOISE_BANDS
};
/* NULL means identify. A non-NULL buffer means import (restore!=0) or
 * consume a newly learned profile (restore==0). Invalid import is ignored. */
typedef unsigned (*NrProfileHook)(float *data, unsigned restore);
/* Optional CHR Denoise worker protocol. NULL-only; non-NR effects never
 * receive these commands. Keeps descriptors and profile format unchanged. */
enum {
    NR_DEN_BG_ENABLE=0xDE01, NR_DEN_BG_STEP, NR_DEN_BG_CANCEL, NR_DEN_BG_ARMABLE,
    NR_DEN_BG_SUPPORTED=0xDEA1, NR_DEN_BG_WAIT, NR_DEN_BG_MORE, NR_DEN_BG_FINISHED, NR_DEN_BG_RELEARN
};

static inline unsigned NrProfileWords(unsigned kind)
{
    if (kind == NR_PROFILE_DENOISE) return NR_PROFILE_WORDS;
    if (kind == NR_PROFILE_NOISE_RED) return 4 * NR_NOISE_RED_BANDS;
    return 0;
}

static inline int NrProfileValid(unsigned kind, const float *v)
{
    if (kind == NR_PROFILE_DENOISE) {
        for (unsigned i = 0; i < NR_DENOISE_BINS; ++i)
            if (!(v[i] >= 1.e-16f && v[i] <= 1.e9f)) return 0;
        for (unsigned i = NR_DENOISE_BINS; i < NR_PROFILE_WORDS; ++i)
            if (!(v[i] >= .5f && v[i] <= 1.5f)) return 0;
        return 1;
    }
    if (kind == NR_PROFILE_NOISE_RED) {
        for (unsigned i = 0; i < NR_NOISE_RED_BANDS; ++i)
            if (!(v[i] >= 1.e-12f && v[i] <= 1.e6f &&
                  v[i+8] >= 1 && v[i+8] <= 8 &&
                  (v[i+16] == 0 || (v[i+16] >= 1.e-20f && v[i+16] <= 1.e6f)) &&
                  v[i+24] >= 0 && v[i+24] <= 1.e26f)) return 0;
        return 1;
    }
    return 0;
}
#endif
