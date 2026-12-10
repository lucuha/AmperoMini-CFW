#ifndef AMPERO_REVERB_ARITHMETIC_H
#define AMPERO_REVERB_ARITHMETIC_H

/* C arithmetic used by the stock reverb transcription. */
typedef uint32_t Word __attribute__((__may_alias__));
typedef float Sample __attribute__((__may_alias__));

typedef struct {
    uint32_t integer[16];
    float sample[32];
    unsigned negative, zero, carry, overflow;
    unsigned fp_negative, fp_zero, fp_carry, fp_overflow;
} Registers;

static inline uint32_t to_bits(float input)
{
    union { float sample; uint32_t bits; } cast = {.sample = input};
    return cast.bits;
}

static inline float from_bits(uint32_t input)
{
    union { float sample; uint32_t bits; } cast = {.bits = input};
    return cast.sample;
}

static inline uint32_t as_signed_word(float input)
{
    if (input != input)
        return 0;
    if (input >= 0x1p31f)
        return INT32_MAX;
    if (input <= -0x1p31f)
        return (uint32_t)INT32_MIN;
    return (uint32_t)(int32_t)input;
}

static inline uint32_t as_unsigned_word(float input)
{
    if (!(input > 0))
        return 0;
    if (input >= 0x1p32f)
        return UINT32_MAX;
    return (uint32_t)input;
}

static inline void set_nz(Registers *regs, uint32_t result)
{
    regs->negative = result >> 31;
    regs->zero = result == 0;
}

static inline uint32_t add(Registers *regs, uint32_t a, uint32_t b)
{
    const uint32_t result = a + b;
    set_nz(regs, result);
    regs->carry = result < a;
    regs->overflow = (~(a ^ b) & (result ^ a)) >> 31;
    return result;
}

static inline uint32_t subtract(Registers *regs, uint32_t a, uint32_t b)
{
    const uint32_t result = a - b;
    set_nz(regs, result);
    regs->carry = a >= b;
    regs->overflow = ((a ^ b) & (result ^ a)) >> 31;
    return result;
}

static inline uint32_t lsl(uint32_t bits, unsigned count)
{
    count &= 255;
    return count >= 32 ? 0 : bits << count;
}

static inline uint32_t lsr(uint32_t bits, unsigned count)
{
    count &= 255;
    return count >= 32 ? 0 : bits >> count;
}

static inline uint32_t asr(uint32_t bits, unsigned count)
{
    count &= 255;
    if (count >= 32)
        count = 31;
    return (uint32_t)((int32_t)bits >> count);
}

static inline uint32_t shift_flags(Registers *regs, uint32_t bits, unsigned count, unsigned direction)
{
    count &= 255;
    uint32_t result;
    if (direction == 0) {
        result = lsl(bits, count);
        if (count)
            regs->carry = count <= 32 && ((bits >> (32 - count)) & 1);
    } else {
        result = direction == 1 ? lsr(bits, count) : asr(bits, count);
        if (count)
            regs->carry = (count <= 32 && ((bits >> (count - 1)) & 1)) ||
                          (count > 32 && direction == 2 && (bits >> 31));
    }
    set_nz(regs, result);
    return result;
}

#define n (regs->negative)
#define z (regs->zero)
#define c (regs->carry)
#define v (regs->overflow)
#define fn (regs->fp_negative)
#define fz (regs->fp_zero)
#define fc (regs->fp_carry)
#define fv (regs->fp_overflow)
#define r0 (regs->integer[0])
#define r1 (regs->integer[1])
#define r2 (regs->integer[2])
#define r3 (regs->integer[3])
#define r4 (regs->integer[4])
#define r5 (regs->integer[5])
#define r6 (regs->integer[6])
#define r7 (regs->integer[7])
#define r8 (regs->integer[8])
#define r9 (regs->integer[9])
#define r10 (regs->integer[10])
#define r11 (regs->integer[11])
#define r12 (regs->integer[12])
#define r13 (regs->integer[13])
#define r14 (regs->integer[14])
#define r15 (regs->integer[15])
#define s0 (regs->sample[0])
#define s1 (regs->sample[1])
#define s2 (regs->sample[2])
#define s3 (regs->sample[3])
#define s4 (regs->sample[4])
#define s5 (regs->sample[5])
#define s6 (regs->sample[6])
#define s7 (regs->sample[7])
#define s8 (regs->sample[8])
#define s9 (regs->sample[9])
#define s10 (regs->sample[10])
#define s11 (regs->sample[11])
#define s12 (regs->sample[12])
#define s13 (regs->sample[13])
#define s14 (regs->sample[14])
#define s15 (regs->sample[15])
#define s16 (regs->sample[16])
#define s17 (regs->sample[17])
#define s18 (regs->sample[18])
#define s19 (regs->sample[19])
#define s20 (regs->sample[20])
#define s21 (regs->sample[21])
#define s22 (regs->sample[22])
#define s23 (regs->sample[23])
#define s24 (regs->sample[24])
#define s25 (regs->sample[25])
#define s26 (regs->sample[26])
#define s27 (regs->sample[27])
#define s28 (regs->sample[28])
#define s29 (regs->sample[29])
#define s30 (regs->sample[30])
#define s31 (regs->sample[31])

#endif
