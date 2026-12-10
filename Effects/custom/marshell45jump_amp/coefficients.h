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
    {0x373e6be1u, 0x3f8000dbu},
    {0x380ed0e9u, 0x3f800292u},
    {0x38a69e66u, 0x3f8005ffu},
    {0x3914c449u, 0x3f800ab5u},
    {0x396e06dau, 0x3f801122u},
    {0x39a99814u, 0x3f80186au},
    {0x39e8137bu, 0x3f80216au},
    {0x3a17bdf7u, 0x3f802bb4u},
    {0x3a3fe8bau, 0x3f803748u},
    {0x3a6c8a02u, 0x3f804427u},
    {0x3a8ed0e9u, 0x3f805251u},
    {0x3aaa5681u, 0x3f806234u},
    {0x3ac758efu, 0x3f8072f4u},
    {0x3ae7550eu, 0x3f808570u},
    {0x3b04c639u, 0x3f809938u},
    {0x3b16ff8cu, 0x3f80ae4eu},
    {0x3b2ab5b6u, 0x3f80c521u},
    {0x3b3f2a4eu, 0x3f80dcd4u},
    {0x3b551bbbu, 0x3f80f645u},
    {0x3b6c2acbu, 0x3f811107u},
    {0x3b822bbfu, 0x3f812d1bu},
    {0x3b8ed0e9u, 0x3f814a80u},
    {0x3b9c347eu, 0x3f8169a8u},
    {0x3ba9f74au, 0x3f8189b5u},
    {0x3bb87882u, 0x3f81ab86u},
    {0x3bc7888bu, 0x3f81ceaeu},
    {0x3bd72765u, 0x3f81f32du},
    {0x3be7550eu, 0x3f821904u},
    {0x3bf84125u, 0x3f8240a4u},
    {0x3c04de06u, 0x3f8269a0u},
    {0x3c0dcb15u, 0x3f829388u},
    {0x3c171759u, 0x3f82bf3eu},
    {0x3c20c2d3u, 0x3f82ecc2u},
    {0x3c2a9de9u, 0x3f831b37u},
    {0x3c34c067u, 0x3f834b0eu},
    {0x3c3f421bu, 0x3f837cb9u},
    {0x3c4a0b37u, 0x3f83afc8u},
    {0x3c551bbbu, 0x3f83e43fu},
    {0x3c6073aau, 0x3f841a1du},
    {0x3c6c2acbu, 0x3f8451d7u},
    {0x3c78118au, 0x3f848a8cu},
    {0x3c822bbfu, 0x3f84c51fu},
    {0x3c88726du, 0x3f850122u},
    {0x3c8edcd0u, 0x3f853e97u},
    {0x3c956ae7u, 0x3f857d7fu},
    {0x3c9c2898u, 0x3f85be4eu},
    {0x3ca2fe17u, 0x3f860023u},
    {0x3caa0332u, 0x3f8643e4u},
    {0x3cb12bffu, 0x3f868921u},
    {0x3cb87882u, 0x3f86cfdcu},
    {0x3cbff4a0u, 0x3f87188au},
    {0x3cc7888bu, 0x3f876248u},
    {0x3ccf4c12u, 0x3f87adffu},
    {0x3cd72765u, 0x3f87fac9u},
    {0x3cdf3e3au, 0x3f884a07u},
    {0x3ce76cddu, 0x3f889a5cu},
    {0x3cefbf33u, 0x3f88ec40u},
    {0x3cf84125u, 0x3f89402cu},
    {0x3d006d72u, 0x3f899537u},
    {0x3d04d21fu, 0x3f89ec4eu},
    {0x3d0948a6u, 0x3f8a4501u},
    {0x3d0dd108u, 0x3f8a9f50u},
    {0x3d127137u, 0x3f8afbb6u},
    {0x3d171d4cu, 0x3f8b5949u},
    {0x3d1be130u, 0x3f8bb8f9u},
    {0x3d20b6eeu, 0x3f8c1a53u},
    {0x3d259e84u, 0x3f8c7d5au},
    {0x3d2a9de9u, 0x3f8ce289u},
    {0x3d2fa935u, 0x3f8d48f3u},
    {0x3d34cc4eu, 0x3f8db18du},
    {0x3d39fb4du, 0x3f8e1b68u},
    {0x3d3f421bu, 0x3f8e877au},
    {0x3d44a0b6u, 0x3f8ef5c8u},
    {0x3d4a0b37u, 0x3f8f6561u},
    {0x3d4f8793u, 0x3f8fd6c3u},
    {0x3d551bbbu, 0x3f904a6cu},
    {0x3d5ac1beu, 0x3f90bfe6u},
    {0x3d60799du, 0x3f913735u},
    {0x3d664353u, 0x3f91b05du},
    {0x3d6c24d8u, 0x3f922bdeu},
    {0x3d721245u, 0x3f92a8c4u},
    {0x3d78177du, 0x3f93280cu},
    {0x3d7e2e92u, 0x3f93a93eu},
    {0x3d822bbfu, 0x3f942c5eu},
    {0x3d854923u, 0x3f94b170u},
    {0x3d886f73u, 0x3f953879u},
    {0x3d8ba1abu, 0x3f95c1feu},
    {0x3d8edcd0u, 0x3f964d84u},
    {0x3d9220e1u, 0x3f96db10u},
    {0x3d956de1u, 0x3f976aa5u},
    {0x3d98c3ccu, 0x3f97fc4au},
    {0x3d9c259eu, 0x3f989085u},
    {0x3d9f8d65u, 0x3f992658u},
    {0x3da30111u, 0x3f99beccu},
    {0x3da67dabu, 0x3f9a5964u},
    {0x3daa0332u, 0x3f9af626u},
    {0x3dad949fu, 0x3f9b959cu},
    {0x3db12bffu, 0x3f9c36c2u},
    {0x3db4cf47u, 0x3f9cdaa8u},
    {0x3db87b7cu, 0x3f9d80cfu},
    {0x3dbc309eu, 0x3f9e293bu},
    {0x3dbfeeadu, 0x3f9ed3f4u},
    {0x3dc3b5a9u, 0x3f9f8100u},
    {0x3dc7888bu, 0x3fa030ecu},
    {0x3dcb645au, 0x3fa0e337u},
    {0x3dcf4918u, 0x3fa197e9u},
    {0x3dd336c2u, 0x3fa24f06u},
    {0x3dd72d58u, 0x3fa30895u},
    {0x3ddb2cddu, 0x3fa3c49eu},
    {0x3ddf3846u, 0x3fa483b2u},
    {0x3de34c9eu, 0x3fa5454fu},
    {0x3de769e3u, 0x3fa60979u},
    {0x3deb9015u, 0x3fa6d03au},
    {0x3defbf33u, 0x3fa79996u},
    {0x3df3fa3au, 0x3fa86627u},
    {0x3df83b32u, 0x3fa934d3u},
    {0x3dfc8812u, 0x3faa06c3u},
    {0x3e006eefu, 0x3faadb6eu},
    {0x3e029e4cu, 0x3fabb2ddu},
    {0x3e04d39cu, 0x3fac8daau},
    {0x3e070be6u, 0x3fad6ab7u},
    {0x3e094a23u, 0x3fae4b34u},
    {0x3e0b8cd8u, 0x3faf2e96u},
    {0x3e0dd402u, 0x3fb014e5u},
    {0x3e101fa2u, 0x3fb0fe29u},
    {0x3e127137u, 0x3fb1eb04u},
    {0x3e14c5c5u, 0x3fb2da4fu},
    {0x3e172046u, 0x3fb3cd42u},
    {0x3e197f3eu, 0x3fb4c351u},
    {0x3e1be2acu, 0x3fb5bc83u},
    {0x3e1e4a92u, 0x3fb6b8e2u},
    {0x3e20b86au, 0x3fb7b914u},
    {0x3e23293cu, 0x3fb8bbebu},
    {0x3e25a002u, 0x3fb9c2aau},
    {0x3e281b3du, 0x3fbaccbfu},
    {0x3e2a9aefu, 0x3fbbda33u},
    {0x3e2d2095u, 0x3fbcebb4u},
    {0x3e2fa935u, 0x3fbe0008u},
    {0x3e3237c7u, 0x3fbf187eu},
    {0x3e34cad1u, 0x3fc03481u},
    {0x3e376251u, 0x3fc1541bu},
    {0x3e39fe48u, 0x3fc27756u},
    {0x3e3c9eb5u, 0x3fc39e3fu},
    {0x3e3f4515u, 0x3fc4c989u},
    {0x3e41ee6eu, 0x3fc5f7efu},
    {0x3e449dbcu, 0x3fc72ad1u},
    {0x3e475180u, 0x3fc86191u},
    {0x3e4a0b37u, 0x3fc99ce9u},
    {0x3e4cc7e8u, 0x3fcadb8cu},
    {0x3e4f8a8du, 0x3fcc1ee3u},
    {0x3e52502au, 0x3fcd659cu},
    {0x3e551bbbu, 0x3fceb124u},
    {0x3e57ed40u, 0x3fd0018cu},
    {0x3e5ac1beu, 0x3fd1557eu},
    {0x3e5d9ab3u, 0x3fd2adb8u},
    {0x3e60799du, 0x3fd40b00u},
    {0x3e635cfbu, 0x3fd56cafu},
    {0x3e6644d2u, 0x3fd6d2d4u},
    {0x3e69311bu, 0x3fd83d7bu},
    {0x3e6c21deu, 0x3fd9acb8u},
    {0x3e6f1895u, 0x3fdb2153u},
    {0x3e721245u, 0x3fdc99e5u},
    {0x3e7511e6u, 0x3fde17f7u},
    {0x3e781602u, 0x3fdf9adeu},
    {0x3e7b200du, 0x3fe12369u},
    {0x3e7e2d13u, 0x3fe2b02au},
    {0x3e80a007u, 0x3fe442b4u},
    {0x3e822b01u, 0x3fe5d993u},
    {0x3e83b8f4u, 0x3fe7765fu},
    {0x3e854923u, 0x3fe91868u},
    {0x3e86dc4bu, 0x3feac087u},
    {0x3e8870f0u, 0x3fec6d40u},
    {0x3e8a088fu, 0x3fee2037u},
    {0x3e8ba1abu, 0x3fefd7e9u},
    {0x3e8d3dc1u, 0x3ff19603u},
    {0x3e8edc12u, 0x3ff359ccu},
    {0x3e907d5cu, 0x3ff52429u},
    {0x3e922023u, 0x3ff6f38cu},
    {0x3e93c5e5u, 0x3ff8c9b0u},
    {0x3e956de1u, 0x3ffaa5d6u},
    {0x3e971817u, 0x3ffc8813u},
    {0x3e98c48au, 0x3ffe7080u},
    {0x3e9a7339u, 0x40002f98u},
    {0x3e9c24e0u, 0x40012a8bu},
    {0x3e9dd8c3u, 0x400228b7u},
    {0x3e9f8e23u, 0x400329b9u},
    {0x3ea1467du, 0x40042e7bu},
    {0x3ea301cfu, 0x4005370bu},
    {0x3ea4bea0u, 0x40064293u},
    {0x3ea67e6au, 0x40075204u},
    {0x3ea83fb0u, 0x40086483u},
    {0x3eaa03efu, 0x40097b05u},
    {0x3eabca6bu, 0x400a9525u},
    {0x3ead93e1u, 0x400bb366u},
    {0x3eaf5ed2u, 0x400cd4e7u},
    {0x3eb12cbeu, 0x400dfaa7u},
    {0x3eb2fce6u, 0x400f243cu},
    {0x3eb4cf47u, 0x401051b2u},
    {0x3eb6a3e4u, 0x40118319u},
    {0x3eb87abeu, 0x4012b881u},
    {0x3eba5490u, 0x4013f274u},
    {0x3ebc2fdeu, 0x40153005u},
    {0x3ebe0e28u, 0x40167246u},
    {0x3ebfeeadu, 0x4017b8c4u},
    {0x3ec1d16cu, 0x4019038eu},
    {0x3ec3b725u, 0x401a533bu},
    {0x3ec59e5bu, 0x401ba6d3u},
    {0x3ec7888bu, 0x401cff70u},
    {0x3ec974f6u, 0x401e5c9fu},
    {0x3ecb639cu, 0x401fbe71u},
    {0x3ecd547du, 0x402124f7u},
    {0x3ecf4858u, 0x402290ceu},
    {0x3ed13db2u, 0x402400f6u},
    {0x3ed33603u, 0x40257694u},
    {0x3ed53090u, 0x4026f133u},
    {0x3ed72d58u, 0x402870e5u},
    {0x3ed92c5bu, 0x4029f5bdu},
    {0x3edb2e58u, 0x402b8062u},
    {0x3edd31d2u, 0x402d0fc5u},
    {0x3edf3846u, 0x402ea51fu},
    {0x3ee140f5u, 0x40303ff4u},
    {0x3ee34be0u, 0x4031e059u},
    {0x3ee559c3u, 0x403386fbu},
    {0x3ee76925u, 0x403532c2u},
    {0x3ee97b7eu, 0x4036e4f4u},
    {0x3eeb9015u, 0x40389d13u},
    {0x3eeda6e6u, 0x403a5b32u},
    {0x3eefbff2u, 0x403c1f6bu},
    {0x3ef1db3au, 0x403de9d6u},
    {0x3ef3f97bu, 0x403fbb2eu},
    {0x3ef619f6u, 0x404192ebu},
    {0x3ef83caeu, 0x40437128u},
    {0x3efa61a2u, 0x404555feu},
    {0x3efc88d0u, 0x40474185u},
    {0x3efeb23au, 0x404933dau},
    {0x3f006f4eu, 0x404b2dc5u},
    {0x3f01869eu, 0x404d2eb8u},
    {0x3f029f0au, 0x404f36cdu},
    {0x3f03b895u, 0x40514623u},
    {0x3f04d33du, 0x40535cd6u},
    {0x3f05ef62u, 0x40557bbau},
    {0x3f070c46u, 0x4057a183u},
    {0x3f082aa6u, 0x4059cfbcu},
    {0x3f094a23u, 0x405c05cfu},
    {0x3f0a6abfu, 0x405e43deu},
    {0x3f0b8cd8u, 0x40608ac9u},
    {0x3f0cafaeu, 0x4062d92eu},
    {0x3f0dd402u, 0x406530b7u},
    {0x3f0ef973u, 0x406790c2u},
    {0x3f102002u, 0x4069f973u},
    {0x3f1147aeu, 0x406c6aeeu},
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
