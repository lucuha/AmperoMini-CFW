/*
 * 载入箱体脉冲响应，并对音频帧执行卷积与滤波。
 * Loads cabinet impulse responses and applies convolution and filtering to audio frames.
 */

#include "cabinet_ir.h"
#include <math.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include "global.h"

#define CABINET_IR_FRAME_SAMPLES (64)
#define CABINET_IR_IMPULSE_SAMPLES (1024)
#define CABINET_IR_FFT_POINTS (CABINET_IR_FRAME_SAMPLES * 2)
#define CABINET_IR_PARTITION_COUNT (CABINET_IR_IMPULSE_SAMPLES / CABINET_IR_FRAME_SAMPLES)

#define CABINET_IR_Q23_SCALE 0.00000011920928955078125f
#define CABINET_IR_Q15_SCALE 0.000030517578125f

#define CABINET_IR_MIC_FILTER_STAGES 4

/*
 * 频域延迟线只保存实数 FFT 的半谱（CMSIS 打包格式：[DC, Nyquist, Re1, Im1, ... Re63, Im63]），
 * 并以环形缓冲区代替逐帧整体搬移。
 * The frequency-domain delay line stores only the half spectrum of the real FFT (CMSIS packed
 * format: [DC, Nyquist, Re1, Im1, ... Re63, Im63]) and uses a ring buffer instead of moving
 * every partition each frame.
 */
struct CabinetIRState {
    float input_spectrum_ring[CABINET_IR_PARTITION_COUNT][CABINET_IR_FFT_POINTS];
    float ir_spectrum[CABINET_IR_PARTITION_COUNT][CABINET_IR_FFT_POINTS];
    float spectrum_accumulator[CABINET_IR_FFT_POINTS];
    float time_frame[CABINET_IR_FFT_POINTS], time_output[CABINET_IR_FFT_POINTS];
    uint32_t ring_head;
    arm_rfft_fast_instance_f32 real_fft;
    uint8_t real_fft_ready;
    float ref_old[CABINET_IR_FRAME_SAMPLES];
    float knobGainOld;
    float micCoeffs[4*5], micState[4*4];
    arm_biquad_casd_df1_inst_f32 micBiquad;
    uint16_t micCoeffType;
    float eqCoeffs[3*5], eqState[3*4];
    arm_biquad_casd_df1_inst_f32 eqBiquad;
    float lpCoeffs[5], lpState[4], hpCoeffs[5], hpState[4];
    arm_biquad_casd_df1_inst_f32 lpBiquad, hpBiquad;
    float knobLowCutOld, knobHiCutOld;
    float gainBassOld, gainMiddleOld, gainTrebleOld;
};
#define CABINET_IR_EQ_STAGES 3
#define CABINET_IR_BIQUAD_COEFFS 5
#define CABINET_IR_MIC_TYPE_NONE 0xffffu

#ifdef AMPERO_NAM_FAST_DATA
/* Keep this fallback object out of DTCM in Free Chain builds. Free Chain
 * cabinets own their own storage and never access the legacy instance. */
static struct CabinetIRState legacy_cab __attribute__((section(".nam_bulk_bss")));
#else
static struct CabinetIRState legacy_cab;
#endif
static const float fs_1 = 2.267573696e-5f;
extern int32_t IR_wav_data[1024];

size_t CabinetIRStateSize(void)
{
    return sizeof(struct CabinetIRState);
}

const float numMicro_Cond67[4][3] = {
    1.0210062f, -1.2008714f, 0.1892380f,
    0.7374714f, -1.2008714f, 0.5984975f,
    1.0935224f, -1.2008714f, 0.5408020f,
    1.2008714f, -0.8212288f, 0.0262158f};
const float denMicro_Cond67[4][2] = {
    -1.2243946f, 0.2381389f,
    -1.5829013f, 0.7543795f,
    -1.3367280f, 0.5983306f,
    -0.5166118f, 0.0614591f};

const float numMicro_Cond87A[4][3] = {
    0.8146218f, -1.5721631f, 0.7582519f,
    1.0890852f, -1.5721631f, 0.7533941f,
    1.2461899f, -1.5721631f, 1.1153248f,
    1.5233570f, -1.5721631f, 0.0705011f};
const float denMicro_Cond87A[4][2] = {
    -1.9615849f, 0.9624643f,
    -1.4080650f, 0.6931924f,
    -1.2662317f, 0.9021364f,
    -0.8873898f, 0.0039114f};

const float numMicro_CondU87[4][3] = {
    0.6552625f, -1.2098854f, 0.5562642f,
    1.0770683f, -1.2098854f, 0.4202884f,
    1.2037525f, -1.2098854f, 0.5913925f,
    1.2098854f, -0.4995773f, 0.2764980f};
const float denMicro_CondU87[4][2] = {
    -1.8906077f, 0.8935994f,
    -1.1368523f, 0.4784928f,
    -1.0194253f, 0.4330779f,
    -0.3396001f, 0.2646976f};

const float numMicro_DynD112[4][3] = {
    0.6518847f, -0.8266906f, 0.2199069f,
    0.9839069f, -1.2451600f, 0.8856720f,
    0.6955836f, -0.8623112f, 0.1705619f,
    1.7613033f, -2.7116642f, 1.0201847f};
const float denMicro_DynD112[4][2] = {
    -1.4197773f, 0.6274217f,
    -1.2873446f, 0.8285174f,
    -1.0309382f, 0.0534718f,
    -1.7681070f, 0.7730353f};

const float numMicro_DynE609[4][3] = {
    0.8745776f, -1.3704029f, 0.7133904f,
    0.9831335f, -1.3704029f, 0.3971186f,
    1.1526248f, -1.3704029f, 0.9407673f,
    1.3672851f, -1.3704029f, 0.0258896f};
const float denMicro_DynE609[4][2] = {
    -1.9507365f, 0.9517362f,
    -1.2451080f, 0.8785122f,
    -1.4944218f, 0.7516922f,
    -0.3225491f, 0.0081177f};

const float numMicro_DynRe16[4][3] = {
    0.7504036f, -1.3386754f, 0.5896810f,
    0.9143059f, -1.3386754f, 0.8389351f,
    1.3386754f, -0.4272082f, 0.0538723f,
    1.3386754f, -0.0088404f, 0.0013820f};
const float denMicro_DynRe16[4][2] = {
    -1.7961911f, 0.8022595f,
    -1.4817965f, 0.9336634f,
    -0.7492433f, 0.2927190f,
    0.4685370f, 0.0898413f};

const float numMicro_DynDy57[4][3] = {
    0.8501609f, -1.3375209f, 0.4904164f,
    1.3375209f, -1.2596841f, 0.1660726f,
    1.1866300f, -1.3375209f, 0.5462669f,
    1.3375209f, -1.0826195f, 0.0066019f};
const float denMicro_DynDy57[4][2] = {
    -1.0045494f, 0.0572098f,
    -1.4168210f, 0.5701812f,
    -0.8511673f, 0.4180015f,
    -0.9509484f, 0.0067893f};

const float numMicro_DynDy58[4][3] = {
    0.1400387f, -0.1418982f, 0.0709289f,
    1.8485992f, -3.0782320f, 1.2387264f,
    2.5030704f, -3.0782320f, 2.3180212f,
    3.0782320f, -0.5276564f, 0.2220059f};
const float denMicro_DynDy58[4][2] = {
    -1.0978272f, 0.5851146f,
    -1.4683982f, 0.4950085f,
    -1.2314162f, 0.9292728f,
    -0.0983326f, 0.1055451f};

const float numMicro_DynDy421[4][3] = {
    0.8439389f, -1.4475458f, 0.6055236f,
    1.0682695f, -1.4475458f, 0.9350647f,
    1.4475458f, -1.4311754f, 0.9163232f,
    1.4475458f, 0.6203235f, 0.1093613f};
const float denMicro_DynDy421[4][2] = {
    -1.2232547f, 0.2346106f,
    -1.3190231f, 0.8229315f,
    -1.1685681f, 0.7255945f,
    0.2103892f, 0.0115391f};

const float numMicro_Invert[4][3] = {
    0.7955776f, -1.5839753f, 0.7888849f,
    0.8465730f, -1.5839753f, 0.7739854f,
    1.1818860f, -1.5839753f, 1.1805396f,
    1.2448861f, -1.5839753f, 1.1800475f};
const float denMicro_Invert[4][2] = {
    -1.9920678f, 0.9926665f,
    -1.8641524f, 0.9082836f,
    -1.3405739f, 0.9994546f,
    -1.2697567f, 0.9447368f};

const float numMicro_RibR121[4][3] = {
    0.7130110f, -1.2698513f, 0.5584054f,
    0.9756324f, -1.2698513f, 0.3707913f,
    1.2698513f, -1.2219998f, 0.8039985f,
    1.2698513f, 0.0004752f, 0.0052809f};
const float denMicro_RibR121[4][2] = {
    -1.8852193f, 0.8872563f,
    -1.3845202f, 0.5284825f,
    -0.8821101f, 0.6175422f,
    0.0562901f, 0.0088558f};

void calcPeakFilterCoeff(float dbGain, uint16_t f0, float *num, float *den)
{
    float A, w0, a;
    float aDivA;
    float aMultA;

    A = powf(10, (dbGain / 40.f));

    w0 = (float)1.308996938995746e-4 * f0;

    a = sinf(w0) * 0.25f;
    aDivA = a / A;
    aMultA = a * A;

    num[0] = 1 + aMultA;
    num[1] = -2.f * cosf(w0);
    num[2] = 1 - aMultA;

    den[0] = 1 + aDivA;
    den[1] = num[1];
    den[2] = 1 - aDivA;
}

void highpass(float f0, float Q, float *num, float *den) {
  float w0 = 2 * PI * (f0 * fs_1);
  float a = sinf(w0) / (2 * Q);

  num[0] = (1 + cosf(w0)) * 0.5f;
  num[1] = -(1 + cosf(w0));
  num[2] = num[0];
  den[0] = 1 + a;
  den[1] = -2 * cosf(w0);
  den[2] = 1 - a;
}

void lowpass(float f0, float Q, float *num, float *den) {
  float w0 = 2 * PI * (f0 * fs_1);
  float a = sinf(w0) / (2 * Q);

  num[0] = (1 - cosf(w0)) * 0.5f;
  num[1] = 1 - cosf(w0);
  num[2] = num[0];
  den[0] = 1 + a;
  den[1] = -2 * cosf(w0);
  den[2] = 1 - a;
}

/*
 * 将 {num[3], den[3]}（den[0] 为 a0）归一化为 CMSIS DF1 系数，去掉逐样本的除法。
 * Normalizes {num[3], den[3]} (den[0] is a0) into CMSIS DF1 coefficients, removing the per-sample division.
 */
static void PackNormalizedBiquad(float *coeffs, const float *num, const float *den)
{
    float inv_a0 = 1.0f / den[0];

    coeffs[0] = num[0] * inv_a0;
    coeffs[1] = num[1] * inv_a0;
    coeffs[2] = num[2] * inv_a0;
    coeffs[3] = -den[1] * inv_a0;
    coeffs[4] = -den[2] * inv_a0;
}

static void calcLowCutFilterCoeff(struct CabinetIRState *cab) 
{
  float fc = cab->knobLowCutOld;
  float numHP[3], denHP[3];
  highpass(fc, 0.707f, numHP, denHP);
  PackNormalizedBiquad(cab->hpCoeffs, numHP, denHP);
}

static void calcHiCutFilterCoeff(struct CabinetIRState *cab) 
{
  float fc = cab->knobHiCutOld;
  float numLP[3], denLP[3];
  lowpass(fc, 0.707f, numLP, denLP);
  PackNormalizedBiquad(cab->lpCoeffs, numLP, denLP);
}

/*
 * 话筒类型 1..12 的系数表；类型 0 或超出范围时不做话筒滤波。
 * Coefficient tables for microphone types 1..12; type 0 or an out-of-range type applies no filter.
 */
typedef struct
{
    const float (*num)[3];
    const float (*den)[2];
} MicPhoneCoeffs_t;

static const MicPhoneCoeffs_t micPhoneCoeffTable[] = {
    {NULL, NULL},
    {numMicro_DynDy57, denMicro_DynDy57},
    {numMicro_DynDy58, denMicro_DynDy58},
    {numMicro_DynDy421, denMicro_DynDy421},
    {numMicro_DynRe16, denMicro_DynRe16},
    {numMicro_DynD112, denMicro_DynD112},
    {numMicro_DynE609, denMicro_DynE609},
    {numMicro_DynE609, denMicro_DynE609},
    {numMicro_Cond87A, denMicro_Cond87A},
    {numMicro_CondU87, denMicro_CondU87},
    {numMicro_RibR121, denMicro_RibR121},
    {numMicro_Cond67, denMicro_Cond67},
    {numMicro_Invert, denMicro_Invert},
};

#define CABINET_IR_MIC_TYPE_COUNT (sizeof(micPhoneCoeffTable) / sizeof(micPhoneCoeffTable[0]))

/* The Cabinet always filters one in-place 64-sample block. Match CMSIS
 * DF1's VMUL followed by non-fused VMLA in b1, b2, a1, a2 order. The
 * four-sample transfer keeps the per-sample feedback order unchanged. */
static void CabinetBiquad(const arm_biquad_casd_df1_inst_f32 *filter,float *data)
{
#if defined(__ARM_ARCH_7EM__) && defined(__thumb2__) && defined(__ARM_FEATURE_FMA) && defined(__ARM_FP) && (__ARM_FP & 4) && defined(__GNUC__) && !defined(AMPERO_CAB_PORTABLE_BIQUAD)
    _Static_assert(CABINET_IR_FRAME_SAMPLES % 4 == 0,"cabinet biquad block size");
    const float *coeff=filter->pCoeffs;
    float *state=filter->pState;
    for(unsigned stage=0;stage<filter->numStages;++stage,coeff+=5,state+=4) {
        float *src=data,*dst=data;
        unsigned batches=CABINET_IR_FRAME_SAMPLES/4;
        __asm__ volatile (
            "vldmia %[c], {s0-s4}\n\t"
            "vldmia %[s], {s5-s8}\n\t"
            "1:\n\t"
            "vldmia %[x]!, {s9-s12}\n\t"
            "vmul.f32 s13,s0,s9\n\t"
            "vmla.f32 s13,s1,s5\n\t"
            "vmla.f32 s13,s2,s6\n\t"
            "vmla.f32 s13,s3,s7\n\t"
            "vmla.f32 s13,s4,s8\n\t"
            "vmul.f32 s14,s0,s10\n\t"
            "vmla.f32 s14,s1,s9\n\t"
            "vmla.f32 s14,s2,s5\n\t"
            "vmla.f32 s14,s3,s13\n\t"
            "vmla.f32 s14,s4,s7\n\t"
            "vmul.f32 s15,s0,s11\n\t"
            "vmla.f32 s15,s1,s10\n\t"
            "vmla.f32 s15,s2,s9\n\t"
            "vmla.f32 s15,s3,s14\n\t"
            "vmla.f32 s15,s4,s13\n\t"
            "vmul.f32 s7,s0,s12\n\t"
            "vmla.f32 s7,s1,s11\n\t"
            "vmla.f32 s7,s2,s10\n\t"
            "vmla.f32 s7,s3,s15\n\t"
            "vmla.f32 s7,s4,s14\n\t"
            "vmov.f32 s5,s12\n\t" "vmov.f32 s6,s11\n\t" "vmov.f32 s8,s15\n\t"
            "vstmia %[d]!, {s13-s15}\n\t"
            "vstmia %[d]!, {s7}\n\t"
            "subs %[b],%[b],#1\n\t" "bne 1b\n\t"
            "vstmia %[s], {s5-s8}"
            : [x] "+&r"(src), [d] "+&r"(dst), [b] "+&r"(batches)
            : [c] "r"(coeff), [s] "r"(state)
            : "cc", "memory","s0","s1","s2","s3","s4","s5","s6","s7",
                             "s8","s9","s10","s11","s12","s13","s14","s15");
    }
#else
    arm_biquad_cascade_df1_f32(filter,data,data,CABINET_IR_FRAME_SAMPLES);
#endif
}

/* Build an overlap-save frame from the previous and current left samples.
 * The caller (legacy cabinet routing or Free Chain) still selects which
 * physical channel is fed here. All arrays and the stride are word-aligned. */
static void FillTimeFrame(struct CabinetIRState *cab,const float *data)
{
#if defined(__ARM_ARCH_7EM__) && defined(__thumb2__) && defined(__ARM_FP) && (__ARM_FP & 4) && defined(__GNUC__) && !defined(AMPERO_CAB_PORTABLE_ROUTING)
    _Static_assert(CABINET_IR_FRAME_SAMPLES % 4 == 0,"cabinet input block size");
    const float *src=data;
    float *old=cab->ref_old,*prev=cab->time_frame,*curr=prev+CABINET_IR_FRAME_SAMPLES;
    unsigned groups=CABINET_IR_FRAME_SAMPLES/4;
    __asm__ volatile (
        "1:\n\t"
        "vldmia %[o], {s0-s3}\n\t"
        "vstmia %[p]!, {s0-s3}\n\t"
        "vldr s0,[%[s],#0]\n\t" "vldr s1,[%[s],#8]\n\t"
        "vldr s2,[%[s],#16]\n\t" "vldr s3,[%[s],#24]\n\t"
        "add %[s],%[s],#32\n\t"
        "vstmia %[c]!, {s0-s3}\n\t"
        "vstmia %[o]!, {s0-s3}\n\t"
        "subs %[n],%[n],#1\n\t" "bne 1b"
        : [s] "+&r"(src),[p] "+&r"(prev),[c] "+&r"(curr),[o] "+&r"(old),[n] "+&r"(groups)
        : : "cc","memory","s0","s1","s2","s3");
#else
    for(unsigned i=0;i<CABINET_IR_FRAME_SAMPLES;++i) {
        float x=data[2*i];
        cab->time_frame[i]=cab->ref_old[i];
        cab->time_frame[i+CABINET_IR_FRAME_SAMPLES]=x;
        cab->ref_old[i]=x;
    }
#endif
}

static void MicPhoneTypeSelect(struct CabinetIRState *cab, float *inOutData, __IO uint16_t *knob)
{
    uint16_t type = knob[0];
    const float (*num)[3];
    const float (*den)[2];

    if (type >= CABINET_IR_MIC_TYPE_COUNT || micPhoneCoeffTable[type].num == NULL)
    {
        return;
    }
    num = micPhoneCoeffTable[type].num;
    den = micPhoneCoeffTable[type].den;

    if (type != cab->micCoeffType)
    {
        /* 话筒系数已归一化（a0 = 1）。 / The microphone coefficients are already normalized (a0 = 1). */
        for (int stage = 0; stage < CABINET_IR_MIC_FILTER_STAGES; stage++)
        {
            float *c = &cab->micCoeffs[stage * CABINET_IR_BIQUAD_COEFFS];
            c[0] = num[stage][0];
            c[1] = num[stage][1];
            c[2] = num[stage][2];
            c[3] = -den[stage][0];
            c[4] = -den[stage][1];
        }
        cab->micCoeffType = type;
    }

    CabinetBiquad(&cab->micBiquad,inOutData);
}

static void AllFiterInit(struct CabinetIRState *cab, __IO uint16_t *knob, int flag)
{



    float gainBass = (float)12.f * knob[2] / 255.f;
    if ((gainBass != cab->gainBassOld) || flag)
    {
        float numBass[3], denBass[3];
        calcPeakFilterCoeff(gainBass, 80.f, numBass, denBass);
        PackNormalizedBiquad(&cab->eqCoeffs[0 * CABINET_IR_BIQUAD_COEFFS], numBass, denBass);

        cab->gainBassOld = gainBass;
    }

    float gainMiddle = (float)(-8.f * knob[4] / 255.f);
    if (gainMiddle != cab->gainMiddleOld || flag)
    {
        float numMiddle[3], denMiddle[3];
        calcPeakFilterCoeff(gainMiddle, 500.f, numMiddle, denMiddle);
        PackNormalizedBiquad(&cab->eqCoeffs[1 * CABINET_IR_BIQUAD_COEFFS], numMiddle, denMiddle);

        cab->gainMiddleOld = gainMiddle;
    }

    float gainTreble = (float)12.f * knob[3] / 255.f;
    if (gainTreble != cab->gainTrebleOld || flag)
    {
        float numTreble[3], denTreble[3];
        calcPeakFilterCoeff(gainTreble, 2000.f, numTreble, denTreble);
        PackNormalizedBiquad(&cab->eqCoeffs[2 * CABINET_IR_BIQUAD_COEFFS], numTreble, denTreble);

        cab->gainTrebleOld = gainTreble;
    }

    /*
     * 低切/高切系数只依赖 cab->knobLowCutOld/cab->knobHiCutOld，旋钮变化时已在处理函数中重算，
     * 因此仅在完整初始化时计算，避免每帧重复的三角函数运算。
     * The low/high cut coefficients depend only on cab->knobLowCutOld/cab->knobHiCutOld and are
     * recalculated in the process function when those knobs change, so compute them here
     * only on full initialization to avoid repeating trigonometry every frame.
     */
    if (flag)
    {
        calcLowCutFilterCoeff(cab);
        calcHiCutFilterCoeff(cab);
    }
}

static void XYZ_Filter(struct CabinetIRState *cab, float *inOutData, __IO uint16_t *knob)
{
    if (knob[0] != 0)
    {
        const float trebleOutputGain = 1.f - (knob[4] / 2550.f);

        CabinetBiquad(&cab->eqBiquad,inOutData);
        for (uint16_t cnt = 0; cnt < CABINET_IR_FRAME_SAMPLES; cnt++)
        {
            inOutData[cnt] *= trebleOutputGain;
        }
    }
}

static float Limit(float x, float Line)
{
    if (x < -Line)
    {
        x = -Line;
    }
    else if (x > Line)
    {
        x = Line;
    }
    return x;
}

static void EnsureRealFftReady(struct CabinetIRState *cab)
{
    if (!cab->real_fft_ready)
    {
        arm_rfft_fast_init_f32(&cab->real_fft, CABINET_IR_FFT_POINTS);
        cab->real_fft_ready = 1;
    }
}

/*
 * acc += x * h，x 与 h 均为 CMSIS 打包半谱；DC 与 Nyquist 为实数。
 * acc += x * h for CMSIS packed half spectra; the DC and Nyquist bins are real.
 */
#if defined(__ARM_ARCH_7EM__) && defined(__thumb2__) && defined(__ARM_FEATURE_FMA) && defined(__ARM_FP) && (__ARM_FP & 4) && defined(__GNUC__) && !defined(AMPERO_IR_PORTABLE_MAC)
/* Keep the rare control/format path separate; the compiler need not
 * duplicate the hot partition kernel while inlining the cabinet body. */
static __attribute__((noinline,optimize("Os"))) void PackedSpectrumMultiplyAccumulate2(float *acc,const float *x0,const float *x1,
                                               const float *h0,const float *h1)
{
    acc[0]+=x0[0]*h0[0]; acc[1]+=x0[1]*h0[1];
    acc[0]+=x1[0]*h1[0]; acc[1]+=x1[1]*h1[1];
    acc+=2;x0+=2;x1+=2;h0+=2;h1+=2;
    unsigned groups=(CABINET_IR_FFT_POINTS-2u)/6u;
    _Static_assert(CABINET_IR_FFT_POINTS==128,"paired spectrum tile count");
    __asm__ volatile (
        "1:\n\t"
        "vldmia %[a], {s18-s23}\n\t"

        "vldmia %[x0]!, {s0-s5}\n\t"
        "vldmia %[h0]!, {s6-s11}\n\t"
        "vnmul.f32 s12,s7,s1\n\t" "vmul.f32 s13,s6,s1\n\t"
        "vnmul.f32 s14,s9,s3\n\t" "vmul.f32 s15,s8,s3\n\t"
        "vnmul.f32 s16,s11,s5\n\t" "vmul.f32 s17,s10,s5\n\t"
        "vfma.f32 s12,s6,s0\n\t" "vfma.f32 s13,s7,s0\n\t"
        "vfma.f32 s14,s8,s2\n\t" "vfma.f32 s15,s9,s2\n\t"
        "vfma.f32 s16,s10,s4\n\t" "vfma.f32 s17,s11,s4\n\t"
        "vadd.f32 s18,s18,s12\n\t" "vadd.f32 s19,s19,s13\n\t"
        "vadd.f32 s20,s20,s14\n\t" "vadd.f32 s21,s21,s15\n\t"
        "vadd.f32 s22,s22,s16\n\t" "vadd.f32 s23,s23,s17\n\t"

        "vldmia %[x1]!, {s0-s5}\n\t"
        "vldmia %[h1]!, {s6-s11}\n\t"
        "vnmul.f32 s12,s7,s1\n\t" "vmul.f32 s13,s6,s1\n\t"
        "vnmul.f32 s14,s9,s3\n\t" "vmul.f32 s15,s8,s3\n\t"
        "vnmul.f32 s16,s11,s5\n\t" "vmul.f32 s17,s10,s5\n\t"
        "vfma.f32 s12,s6,s0\n\t" "vfma.f32 s13,s7,s0\n\t"
        "vfma.f32 s14,s8,s2\n\t" "vfma.f32 s15,s9,s2\n\t"
        "vfma.f32 s16,s10,s4\n\t" "vfma.f32 s17,s11,s4\n\t"
        "vadd.f32 s18,s18,s12\n\t" "vadd.f32 s19,s19,s13\n\t"
        "vadd.f32 s20,s20,s14\n\t" "vadd.f32 s21,s21,s15\n\t"
        "vadd.f32 s22,s22,s16\n\t" "vadd.f32 s23,s23,s17\n\t"

        "vstmia %[a]!, {s18-s23}\n\t"
        "subs %[n],%[n],#1\n\t" "bne 1b"
        : [a] "+&r"(acc), [x0] "+&r"(x0), [x1] "+&r"(x1),
          [h0] "+&r"(h0), [h1] "+&r"(h1), [n] "+&r"(groups)
        :
        : "cc","memory","s0","s1","s2","s3","s4","s5","s6","s7",
          "s8","s9","s10","s11","s12","s13","s14","s15",
          "s16","s17","s18","s19","s20","s21","s22","s23");
}
#else
static void PackedSpectrumMultiplyAccumulate(float *acc, const float *x, const float *h)
{
    acc[0] += x[0] * h[0];
    acc[1] += x[1] * h[1];
    for (int bin = 2; bin < CABINET_IR_FFT_POINTS; bin += 2)
    {
        float xr = x[bin], xi = x[bin + 1];
        float hr = h[bin], hi = h[bin + 1];

        acc[bin]     += xr * hr - xi * hi;
        acc[bin + 1] += xr * hi + xi * hr;
    }
}

#endif

static void setup(struct CabinetIRState *cab)
{
    memset(cab, 0, sizeof *cab);
    cab->micCoeffType = CABINET_IR_MIC_TYPE_NONE;
    cab->micBiquad = (arm_biquad_casd_df1_inst_f32){4, cab->micState, cab->micCoeffs};
    cab->eqBiquad = (arm_biquad_casd_df1_inst_f32){3, cab->eqState, cab->eqCoeffs};
    cab->lpBiquad = (arm_biquad_casd_df1_inst_f32){1, cab->lpState, cab->lpCoeffs};
    cab->hpBiquad = (arm_biquad_casd_df1_inst_f32){1, cab->hpState, cab->hpCoeffs};
}

static void load_ir(struct CabinetIRState *cab, __IO uint16_t *knob, const int32_t *ir)
{
    cab->knobLowCutOld = knob[5];
    cab->knobHiCutOld = knob[6];

    cab->knobGainOld = knob[1]*d255;

    memset(cab->micState, 0, sizeof(cab->micState));
    memset(cab->eqState, 0, sizeof(cab->eqState));
    memset(cab->input_spectrum_ring, 0, sizeof(cab->input_spectrum_ring));
    memset(cab->ref_old, 0, sizeof(cab->ref_old));
    cab->ring_head = 0;

    EnsureRealFftReady(cab);
    for (int i = 0; i < CABINET_IR_PARTITION_COUNT; i++)
    {
        memset(cab->time_frame, 0, sizeof(cab->time_frame));
        for (int j = 0; j < CABINET_IR_FRAME_SAMPLES; j++)
        {
            cab->time_frame[j] = ir[i * CABINET_IR_FRAME_SAMPLES + j] * CABINET_IR_Q23_SCALE;
        }
        /* arm_rfft_fast_f32 会改写输入缓冲区。 / arm_rfft_fast_f32 overwrites its input buffer. */
        arm_rfft_fast_f32(&cab->real_fft, cab->time_frame, cab->ir_spectrum[i], 0);
    }

  AllFiterInit(cab, knob, 1);
}

void CabinetIRInit(struct CabinetIRState *cab, __IO uint16_t *knob, const int32_t *ir)
{
    setup(cab);
    load_ir(cab, knob, ir);
}

void IR_CAB_IR_init(__IO uint16_t *knob, uint16_t *tapTempo)
{
    (void)tapTempo;
    if (!legacy_cab.real_fft_ready)
        setup(&legacy_cab);
    load_ir(&legacy_cab, knob, IR_wav_data);
}

void CabinetIRProcess(struct CabinetIRState *cab, float *data, uint16_t frameSize,
                      __IO uint16_t *knob, uint8_t enabled)
{
    if (frameSize != 2 * CABINET_IR_FRAME_SAMPLES)
        return;
    float knobGain = knob[1]*d255;
	float gain_smoothing_factor = 2.2676e-04;
    float gain_delta = (knobGain - cab->knobGainOld) * gain_smoothing_factor;
    cab->knobGainOld += gain_delta;
    cab->knobGainOld = knobRotateDelta(cab->knobGainOld, knobGain, 0.002f);

    if (enabled)
    {
        float knobLowCut = knob[5];
        float knobHiCut = knob[6];

        FillTimeFrame(cab,data);

        EnsureRealFftReady(cab);
        cab->ring_head = (cab->ring_head + 1U) % CABINET_IR_PARTITION_COUNT;
        arm_rfft_fast_f32(&cab->real_fft, cab->time_frame, cab->input_spectrum_ring[cab->ring_head], 0);

        memset(cab->spectrum_accumulator, 0, sizeof(cab->spectrum_accumulator));
        {
            uint32_t slot = cab->ring_head;
#if defined(__ARM_ARCH_7EM__) && defined(__thumb2__) && defined(__ARM_FEATURE_FMA) && defined(__ARM_FP) && (__ARM_FP & 4) && defined(__GNUC__) && !defined(AMPERO_IR_PORTABLE_MAC)
            _Static_assert(CABINET_IR_PARTITION_COUNT%2==0,"CAB partition pair count");
            for (unsigned k=0;k<CABINET_IR_PARTITION_COUNT;k+=2) {
                const unsigned prev=(slot+CABINET_IR_PARTITION_COUNT-1u)%CABINET_IR_PARTITION_COUNT;
                PackedSpectrumMultiplyAccumulate2(cab->spectrum_accumulator,
                    cab->input_spectrum_ring[slot],cab->input_spectrum_ring[prev],
                    cab->ir_spectrum[k],cab->ir_spectrum[k+1]);
                slot=(prev+CABINET_IR_PARTITION_COUNT-1u)%CABINET_IR_PARTITION_COUNT;
            }
#else
            for (int k = 0; k < CABINET_IR_PARTITION_COUNT; k++)
            {
                PackedSpectrumMultiplyAccumulate(cab->spectrum_accumulator, cab->input_spectrum_ring[slot], cab->ir_spectrum[k]);
                slot = (slot == 0U) ? (CABINET_IR_PARTITION_COUNT - 1U) : (slot - 1U);
            }
#endif
        }

        arm_rfft_fast_f32(&cab->real_fft, cab->spectrum_accumulator, cab->time_output, 1);

        /* Process only the valid overlap-save half in place. */
        float *output = cab->time_output + CABINET_IR_FRAME_SAMPLES;

        MicPhoneTypeSelect(cab, output, knob);

        AllFiterInit(cab, knob, 0);

        XYZ_Filter(cab, output, knob);

        if (cab->knobLowCutOld != knobLowCut)
        {
            cab->knobLowCutOld = knobLowCut;
            calcLowCutFilterCoeff(cab);
        }
        if (cab->knobHiCutOld != knobHiCut)
        {
            cab->knobHiCutOld = knobHiCut;
            calcHiCutFilterCoeff(cab);
        }

        for (size_t i = 0; i < CABINET_IR_FRAME_SAMPLES; i++)
        {
            output[i] = Limit(output[i]*cab->knobGainOld*0.27f, 2.7549f);
        }

        /* 高切 > 20 kHz、低切 < 20 Hz 时旁路，且不更新其状态。 / Bypassed above 20 kHz / below 20 Hz without updating their state. */
        if (!(cab->knobHiCutOld > 20000))
        {
            CabinetBiquad(&cab->lpBiquad,output);
        }
        if (!(cab->knobLowCutOld < 20))
        {
            CabinetBiquad(&cab->hpBiquad,output);
        }

        for (size_t i = 0; i < CABINET_IR_FRAME_SAMPLES; i++)
        {
            data[2*i + 1] = data[2*i] = output[i];
        }
    }
}

void IR_CAB_IR_process(float *data, uint16_t frameSize, __IO uint16_t *knob,
                       uint8_t *bypassType, uint8_t *moduleSwitch,
                       uint16_t *tapTempo, uint16_t *extParam)
{
    (void)bypassType;
    (void)tapTempo;
    (void)extParam;
    CabinetIRProcess(&legacy_cab, data, frameSize, knob, *moduleSwitch);
}
