/* Coefficients and control values extracted from the stock amplifier. */
#include "../stock_lfo.h"

static const float exp_coefficients[] = {
    0x1.0000000000000p+0f, 0x1.3060000000000p+0f, 0x1.6a00000000000p+0f, 0x1.ae80000000000p+0f,
    0x0.0p+0f, 0x1.fc14640000000p-13f, 0x1.3cccfe0000000p-13f, 0x1.3f32b60000000p-13f,
    0x1.0000000000000p+0f, 0x1.306fe00000000p+0f, 0x1.6a09e60000000p+0f, 0x1.ae89fa0000000p+0f,
};

#include "../stock_marshell_math.h"

static const struct { uint32_t exponent, result; } presence_values[] = {
    {0x00000000u, 0x3f800000u},
    {0x36530eb0u, 0x3f80003du},
    {0x371e4b04u, 0x3f8000b6u},
    {0x37b8acdau, 0x3f8001a9u},
    {0x3824e37au, 0x3f8002f7u},
    {0x3883e92eu, 0x3f8004bfu},
    {0x38bbf914u, 0x3f8006c3u},
    {0x39009cf3u, 0x3f800941u},
    {0x39282fb4u, 0x3f800c1bu},
    {0x3954b4ceu, 0x3f800f4fu},
    {0x3983161fu, 0x3f8012dfu},
    {0x399e4b04u, 0x3f8016cau},
    {0x39bccc23u, 0x3f801b2eu},
    {0x39dcf360u, 0x3f801fd0u},
    {0x3a00336cu, 0x3f8024ecu},
    {0x3a1329beu, 0x3f802a62u},
    {0x3a275ca6u, 0x3f803035u},
    {0x3a3d35abu, 0x3f803681u},
    {0x3a53e1beu, 0x3f803d0bu},
    {0x3a6c33f0u, 0x3f80440eu},
    {0x3a82e15cu, 0x3f804b6du},
    {0x3a90470au, 0x3f805328u},
    {0x3a9e4b04u, 0x3f805b3fu},
    {0x3aad220cu, 0x3f8063d1u},
    {0x3abc629cu, 0x3f806c9fu},
    {0x3acc763bu, 0x3f8075e9u},
    {0x3add2825u, 0x3f807f8eu},
    {0x3aee7858u, 0x3f808990u},
    {0x3b00336cu, 0x3f8093eeu},
    {0x3b099433u, 0x3f809ec7u},
    {0x3b134420u, 0x3f80a9fcu},
    {0x3b1d28d0u, 0x3f80b570u},
    {0x3b277707u, 0x3f80c15fu},
    {0x3b322ec6u, 0x3f80cdc9u},
    {0x3b3d1b49u, 0x3f80da71u},
    {0x3b4856f2u, 0x3f80e777u},
    {0x3b53fc22u, 0x3f80f4f8u},
    {0x3b5ff076u, 0x3f8102d6u},
    {0x3b6c33f0u, 0x3f811112u},
    {0x3b78c690u, 0x3f811fabu},
    {0x3b82e15cu, 0x3f812ec1u},
    {0x3b8979d2u, 0x3f813e15u},
    {0x3b90470au, 0x3f814de7u},
    {0x3b973bd6u, 0x3f815e16u},
    {0x3b9e5835u, 0x3f816ea3u},
    {0x3ba59c27u, 0x3f817f8fu},
    {0x3bad14dcu, 0x3f8190f8u},
    {0x3bb4a7f2u, 0x3f81a2a1u},
    {0x3bbc6fceu, 0x3f81b4c7u},
    {0x3bc45f3au, 0x3f81c74cu},
    {0x3bcc763bu, 0x3f81da30u},
    {0x3bd4c1feu, 0x3f81ed93u},
    {0x3bdd2825u, 0x3f820136u},
    {0x3be5c30du, 0x3f821557u},
    {0x3bee7858u, 0x3f8229b9u},
    {0x3bf76f9au, 0x3f823eb9u},
    {0x3c00409du, 0x3f8253fbu},
    {0x3c04dd37u, 0x3f82699cu},
    {0x3c099433u, 0x3f827fbdu},
    {0x3c0e5860u, 0x3f829620u},
    {0x3c1336eeu, 0x3f82ad03u},
    {0x3c182947u, 0x3f82c446u},
    {0x3c1d2f68u, 0x3f82dbebu},
    {0x3c224fecu, 0x3f82f411u},
    {0x3c277d9fu, 0x3f830c79u},
    {0x3c2cc5b6u, 0x3f832562u},
    {0x3c322196u, 0x3f833eaeu},
    {0x3c37913eu, 0x3f83585cu},
    {0x3c3d1b49u, 0x3f83728bu},
    {0x3c42b285u, 0x3f838cfeu},
    {0x3c486422u, 0x3f83a7f4u},
    {0x3c4e22f0u, 0x3f83c32eu},
    {0x3c53fc22u, 0x3f83deeau},
    {0x3c59efb3u, 0x3f83fb29u},
    {0x3c5ff076u, 0x3f8417aeu},
    {0x3c660502u, 0x3f843496u},
    {0x3c6c33f0u, 0x3f845203u},
    {0x3c7276a8u, 0x3f846fd4u},
    {0x3c78cd28u, 0x3f848e0au},
    {0x3c7f3773u, 0x3f84aca6u},
    {0x3c82de0fu, 0x3f84cbc7u},
    {0x3c8626feu, 0x3f84eb2eu},
    {0x3c897d1eu, 0x3f850b1bu},
    {0x3c8cdd22u, 0x3f852b6eu},
    {0x3c90470au, 0x3f854c28u},
    {0x3c93bad8u, 0x3f856d49u},
    {0x3c97388au, 0x3f858ed2u},
    {0x3c9ac36eu, 0x3f85b0e2u},
    {0x3c9e5835u, 0x3f85d359u},
    {0x3ca1f6e1u, 0x3f85f639u},
    {0x3ca59f73u, 0x3f861982u},
    {0x3ca951e9u, 0x3f863d33u},
    {0x3cad118fu, 0x3f86616eu},
    {0x3cb0d7cfu, 0x3f8685f2u},
    {0x3cb4ab3eu, 0x3f86aaffu},
    {0x3cb88894u, 0x3f86d077u},
    {0x3cbc6fceu, 0x3f86f65au},
    {0x3cc06438u, 0x3f871cc7u},
    {0x3cc45f3au, 0x3f874380u},
    {0x3cc8676eu, 0x3f876ac4u},
    {0x3ccc7987u, 0x3f879274u},
    {0x3cd09583u, 0x3f87ba90u},
    {0x3cd4bb66u, 0x3f87e319u},
    {0x3cd8eb2du, 0x3f880c0fu},
    {0x3cdd2825u, 0x3f883592u},
    {0x3ce16f00u, 0x3f885f84u},
    {0x3ce5bfc2u, 0x3f8889e3u},
    {0x3cea1a66u, 0x3f88b4b1u},
    {0x3cee7ef2u, 0x3f88dfedu},
    {0x3cf2ed60u, 0x3f890b99u},
    {0x3cf76900u, 0x3f8937d5u},
    {0x3cfbee85u, 0x3f896482u},
    {0x3d003ef7u, 0x3f89919eu},
    {0x3d028b9eu, 0x3f89bf2cu},
    {0x3d04dd37u, 0x3f89ed2bu},
    {0x3d073569u, 0x3f8a1bbcu},
    {0x3d0990e6u, 0x3f8a4a9eu},
    {0x3d0bf2feu, 0x3f8a7a14u},
    {0x3d0e5a06u, 0x3f8aa9fdu},
    {0x3d10c601u, 0x3f8ada5au},
    {0x3d133895u, 0x3f8b0b4bu},
    {0x3d15ae75u, 0x3f8b3c8fu},
    {0x3d182aedu, 0x3f8b6e6au},
    {0x3d1aac58u, 0x3f8ba0b9u},
    {0x3d1d32b5u, 0x3f8bd37fu},
    {0x3d1fbe04u, 0x3f8c06bau},
    {0x3d224fecu, 0x3f8c3a8du},
    {0x3d24e51fu, 0x3f8c6eb6u},
    {0x3d2780edu, 0x3f8ca379u},
    {0x3d2a21abu, 0x3f8cd8b3u},
    {0x3d2cc75cu, 0x3f8d0e65u},
    {0x3d2f7200u, 0x3f8d4491u},
    {0x3d32233bu, 0x3f8d7b58u},
    {0x3d34d7c4u, 0x3f8db277u},
    {0x3d3792e5u, 0x3f8dea33u},
    {0x3d3a52f7u, 0x3f8e2269u},
    {0x3d3d17fdu, 0x3f8e5b1bu},
    {0x3d3fe39au, 0x3f8e946bu},
    {0x3d42b285u, 0x3f8ece16u},
    {0x3d458807u, 0x3f8f0860u},
    {0x3d48627cu, 0x3f8f4328u},
    {0x3d4b41e3u, 0x3f8f7e6eu},
    {0x3d4e263du, 0x3f8fba33u},
    {0x3d510f8au, 0x3f8ff678u},
    {0x3d53ff6du, 0x3f90335eu},
    {0x3d56f29du, 0x3f9070a3u},
    {0x3d59ec66u, 0x3f90ae8bu},
    {0x3d5ceb22u, 0x3f90ecf5u},
    {0x3d5ff076u, 0x3f912c04u},
    {0x3d62f915u, 0x3f916b73u},
    {0x3d66084eu, 0x3f91ab88u},
    {0x3d691ad2u, 0x3f91ebfeu},
    {0x3d6c33f0u, 0x3f922d1cu},
    {0x3d6f53a5u, 0x3f926ee2u},
    {0x3d7276a8u, 0x3f92b10bu},
    {0x3d759e9bu, 0x3f92f3bau},
    {0x3d78cd28u, 0x3f933714u},
    {0x3d7c00a8u, 0x3f937af5u},
    {0x3d7f391au, 0x3f93bf5fu},
    {0x3d813b3eu, 0x3f940452u},
    {0x3d82dc6au, 0x3f9449cfu},
    {0x3d8480e1u, 0x3f948ffau},
    {0x3d8626feu, 0x3f94d68cu},
    {0x3d87d068u, 0x3f951dcdu},
    {0x3d897c4au, 0x3f95659bu},
    {0x3d8b2b7au, 0x3f95ae19u},
    {0x3d8cdc4eu, 0x3f95f702u},
    {0x3d8e9070u, 0x3f96409du},
    {0x3d904637u, 0x3f968aa3u},
    {0x3d91ff4bu, 0x3f96d55du},
    {0x3d93bad8u, 0x3f9720a8u},
    {0x3d9579b1u, 0x3f976ca8u},
    {0x3d973a30u, 0x3f97b917u},
    {0x3d98fdfbu, 0x3f98063cu},
    {0x3d9ac36eu, 0x3f9853d1u},
    {0x3d9c8c2au, 0x3f98a21du},
    {0x3d9e5762u, 0x3f98f100u},
    {0x3da025e6u, 0x3f99409du},
    {0x3da1f60fu, 0x3f9990abu},
    {0x3da3c985u, 0x3f99e176u},
    {0x3da59f73u, 0x3f9a32d9u},
    {0x3da777dau, 0x3f9a84d5u},
    {0x3da952bcu, 0x3f9ad76bu},
    {0x3dab3016u, 0x3f9b2a9bu},
    {0x3dad10bcu, 0x3f9b7e8cu},
    {0x3daef3ddu, 0x3f9bd319u},
    {0x3db0d8a2u, 0x3f9c281eu},
    {0x3db2c0b4u, 0x3f9c7de7u},
    {0x3db4ac12u, 0x3f9cd473u},
    {0x3db69916u, 0x3f9d2b79u},
    {0x3db88967u, 0x3f9d8345u},
    {0x3dba7b5eu, 0x3f9ddb8eu},
    {0x3dbc70a0u, 0x3f9e349eu},
    {0x3dbe685cu, 0x3f9e8e51u},
    {0x3dc06365u, 0x3f9ee8ceu},
    {0x3dc26012u, 0x3f9f43c9u},
    {0x3dc4600eu, 0x3f9f9f91u},
    {0x3dc66282u, 0x3f9ffbffu},
    {0x3dc8676eu, 0x3fa05915u},
    {0x3dca6ed4u, 0x3fa0b6d4u},
    {0x3dcc78b3u, 0x3fa1153cu},
    {0x3dce85e0u, 0x3fa17475u},
    {0x3dd094b0u, 0x3fa1d432u},
    {0x3dd2a6ceu, 0x3fa234c3u},
    {0x3dd4bb66u, 0x3fa29601u},
    {0x3dd6d276u, 0x3fa2f7edu},
    {0x3dd8ecd3u, 0x3fa35ab0u},
    {0x3ddb08d5u, 0x3fa3bdfcu},
    {0x3ddd2825u, 0x3fa42220u},
    {0x3ddf49edu, 0x3fa486f6u},
    {0x3de16e2du, 0x3fa4ec80u},
    {0x3de394e8u, 0x3fa552beu},
    {0x3de5beeeu, 0x3fa5b9d9u},
    {0x3de7ea9bu, 0x3fa62183u},
    {0x3dea1993u, 0x3fa68a0bu},
    {0x3dec4b06u, 0x3fa6f34du},
    {0x3dee7ef2u, 0x3fa75d48u},
    {0x3df0b556u, 0x3fa7c7feu},
    {0x3df2ef06u, 0x3fa83397u},
    {0x3df52a5du, 0x3fa89fc6u},
    {0x3df76900u, 0x3fa90cdau},
    {0x3df9aa1du, 0x3fa97aaeu},
    {0x3dfbedb2u, 0x3fa9e942u},
    {0x3dfe3493u, 0x3faa58c0u},
    {0x3e003e8eu, 0x3faac8d9u},
    {0x3e016477u, 0x3fab39ddu},
    {0x3e028b9eu, 0x3fababa6u},
    {0x3e03b401u, 0x3fac1e36u},
    {0x3e04dda1u, 0x3fac918du},
    {0x3e06087du, 0x3fad05acu},
    {0x3e0734ffu, 0x3fad7abeu},
    {0x3e0862beu, 0x3fadf09bu},
    {0x3e0991bau, 0x3fae6745u},
    {0x3e0ac1f2u, 0x3faedebcu},
    {0x3e0bf367u, 0x3faf5701u},
    {0x3e0d2618u, 0x3fafd017u},
    {0x3e0e5a70u, 0x3fb04a27u},
    {0x3e0f9004u, 0x3fb0c50au},
    {0x3e10c6d4u, 0x3fb140c0u},
    {0x3e11fee2u, 0x3fb1bd4du},
    {0x3e13382bu, 0x3fb23aafu},
    {0x3e14731bu, 0x3fb2b913u},
    {0x3e15aedeu, 0x3fb33826u},
    {0x3e16ec47u, 0x3fb3b83eu},
    {0x3e182aedu, 0x3fb43932u},
    {0x3e196acfu, 0x3fb4bb03u},
    {0x3e1aac58u, 0x3fb53ddeu},
    {0x3e1beeb3u, 0x3fb5c16du},
    {0x3e1d32b5u, 0x3fb64609u},
    {0x3e1e77f3u, 0x3fb6cb88u},
    {0x3e1fbe6eu, 0x3fb751ebu},
    {0x3e210625u, 0x3fb7d934u},
};

static float presence_power(float exponent)
{
    const uint32_t key = to_bits(exponent);
    unsigned first = 0;
    unsigned last = sizeof presence_values / sizeof presence_values[0];
    while (first + 1 < last) {
        const unsigned middle = (first + last) / 2;
        if (presence_values[middle].exponent <= key)
            first = middle;
        else
            last = middle;
    }
    return from_bits(presence_values[first].result);
}

#define FIR_TAPS 40
#define FIR_STEP 4

_Static_assert(FIR_TAPS > 0, "FIR history must not be empty");
_Static_assert(FIR_STEP > 0, "FIR step must be positive");
_Static_assert(FIR_STEP <= FIR_TAPS, "FIR step exceeds history");
_Static_assert(FIR_TAPS % FIR_STEP == 0, "FIR step must divide history");

/* Mirror the history so all 40 taps are contiguous across the wrap. The
 * extra stores happen once per input, and the tap loop needs no wrap checks. */
typedef struct {
    float samples[2 * FIR_TAPS];
    unsigned next;
} FirHistory;

static FirHistory fir_input;
static FirHistory fir_output;

static void fir_reset(FirHistory *history)
{
    memset(history->samples, 0, sizeof history->samples);
    history->next = 0;
}

static float fir_push(FirHistory *history, const float input[FIR_STEP],
                      const float *coefficients, float sum)
{
    const unsigned next = history->next;
    for (unsigned i = 0; i < FIR_STEP; ++i) {
        history->samples[next + i] = input[i];
        history->samples[next + FIR_TAPS + i] = input[i];
    }
    history->next = next + FIR_STEP == FIR_TAPS ? 0 : next + FIR_STEP;

    const float *oldest = history->samples + next + FIR_STEP;
    /* Oldest to newest with a separate round after each multiplication.
     * Unroll for fixed offsets on TCM loads and no per-tap branch on M7. */
    #pragma clang loop unroll(full)
    for (unsigned i = 0; i < FIR_TAPS; ++i)
        sum += coefficients[FIR_TAPS - 1 - i] * oldest[i];
    return sum;
}
