"""Transcribe Marshell 45 and 50 variants using their stock floating-point order."""

import argparse
import hashlib
from pathlib import Path
import struct
import subprocess
import tempfile

import build_effects as be
from emulate import EffectEmulator, default_knobs
from marshell_fir_audit import COEFF_INDEX, STEP, TAPS, audit, require
from regenerate_fuzz import float_rows, generate
from unicorn import UC_HOOK_CODE
from unicorn.arm_const import (
    UC_ARM_REG_LR, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_S0, UC_ARM_REG_S1,
)

# Stock process boundaries, filter helpers, table range, and real local stack.
MODELS = (
    ('Marshell45', 0x31DDE, 0x31DEC, 0x32038, 0, 0x32130, 0x329D4, 0x5C,
     '12690df5cc7680146fc6fdd8716ec640dab0eb0e821c7c123b578ad33cd04c9e'),
    ('Marshell45Plus', 0x31F0C, 0x32020, 0x3226C, 0x31F18, 0x32364, 0x32C08, 0x44,
     '7ec703b49e10204a822c7f3c38e9054b2b20579ce2ab8880f8d055ed2f3e8cf8'),
    ('Marshell45Jump', 0x320F4, 0x32218, 0x32464, 0x32110, 0x3255C, 0x32E00, 0x5C,
     '09519df2c8c5196609300d3693fd3f021a76f895748a87c2dd32ce982b243b3f'),
    ('Marshell50', 0x31ED0, 0x31EE8, 0x32134, 0, 0x3222C, 0x32AD0, 0x5C,
     '89a6a5f8413a62b3403f58219b1f3d88e95fa7b054643a3b49267fd2c1b3fd22'),
    ('Marshell50Plus', 0x31FBA, 0x31FD0, 0x3221C, 0, 0x32314, 0x32BB8, 0x44,
     '309fa548aa0732d999e56fe8d2a4075fd97287bff1e07d479d91a3746fdc6acd'),
)
ROM = 0x30000
STATE_WORDS = 384


def extract_presence_values(blob, expected_histories):
    """Capture the exact stock powf outputs for all firmware Presence positions."""
    stock = EffectEmulator(blob, 'AMP')
    exponent = 0
    results = {}
    comparing_live_knobs = False

    def on_start(uc, address, size, data):
        nonlocal exponent
        exponent = uc.reg_read(UC_ARM_REG_S1)
        require(uc.reg_read(UC_ARM_REG_S0) == 0x41200000, 'unexpected stock Presence powf base')
        resume = uc.reg_read(UC_ARM_REG_LR) & ~1
        if resume not in return_hooks:
            return_hooks[resume] = uc.hook_add(UC_HOOK_CODE, on_end, begin=resume, end=resume)

    def on_end(uc, address, size, data):
        result = uc.reg_read(UC_ARM_REG_S0)
        expected = results.get(exponent) if comparing_live_knobs else results.setdefault(exponent, result)
        require(expected == result, f'inconsistent stock Presence powf result for {exponent:#x}')

    return_hooks = {}
    stock.m.hook_add(UC_HOOK_CODE, on_start, begin=0x30600, end=0x30600)
    histories = {}

    def on_reset(uc, address, size, data):
        require(uc.reg_read(UC_ARM_REG_R1) == TAPS * 4, f'incorrect FIR reset size at {address:#x}')
        histories[address] = uc.reg_read(UC_ARM_REG_R0)

    reset_hooks = [stock.m.hook_add(UC_HOOK_CODE, on_reset, begin=address, end=address)
                   for address in expected_histories]
    stock.init([50] * 6)
    require(histories == expected_histories, f'FIR reset addresses do not match the stock histories: {histories}')
    for hook in reset_hooks:
        stock.m.hook_del(hook)
    for value in range(256):
        stock.init([50, value, 50, 50, 50, 50])
    comparing_live_knobs = True
    for value in range(256):
        stock.set_knobs([50, value, 50, 50, 50, 50])
        stock.process([0.0, 0.0])
    # The 256 integer input positions produce 252 distinct binary32 exponents
    # in each pinned image. Catch missing or partially translated hook traces.
    require(len(results) == 252, f'expected 252 stock Presence exponents, captured {len(results)}')
    return results


def gen_math(blob, expected_histories):
    offsets = [0x304B2 + struct.unpack_from('<I', blob, 0x5EC)[0],
               0x30496 + struct.unpack_from('<I', blob, 0x5E4)[0],
               0x304A2 + struct.unpack_from('<I', blob, 0x5E8)[0]]
    coeffs = tuple(
        x for addr in offsets for x in struct.unpack_from('<4f', blob, addr - ROM)
    )
    pairs = extract_presence_values(blob, expected_histories)
    lookup = '\n'.join(f'    {{{key:#010x}u, {result:#010x}u}},' for key, result in sorted(pairs.items()))
    return f'''/* Coefficients and control values extracted from the stock amplifier. */
#include "../stock_lfo.h"

{float_rows("exp_coefficients", coeffs)}
#include "../stock_marshell_math.h"

static const struct {{ uint32_t exponent, result; }} presence_values[] = {{
{lookup}
}};

static float presence_power(float exponent)
{{
    const uint32_t key = to_bits(exponent);
    unsigned first = 0;
    unsigned last = sizeof presence_values / sizeof presence_values[0];
    while (first + 1 < last) {{
        const unsigned middle = (first + last) / 2;
        if (presence_values[middle].exponent <= key)
            first = middle;
        else
            last = middle;
    }}
    return from_bits(presence_values[first].result);
}}

#define FIR_TAPS {TAPS}
#define FIR_STEP {STEP}

_Static_assert(FIR_TAPS > 0, "FIR history must not be empty");
_Static_assert(FIR_STEP > 0, "FIR step must be positive");
_Static_assert(FIR_STEP <= FIR_TAPS, "FIR step exceeds history");
_Static_assert(FIR_TAPS % FIR_STEP == 0, "FIR step must divide history");

/* Mirror the history so all 40 taps are contiguous across the wrap. The
 * extra stores happen once per input, and the tap loop needs no wrap checks. */
typedef struct {{
    float samples[2 * FIR_TAPS];
    unsigned next;
}} FirHistory;

static FirHistory fir_input;
static FirHistory fir_output;

static void fir_reset(FirHistory *history)
{{
    memset(history->samples, 0, sizeof history->samples);
    history->next = 0;
}}

static float fir_push(FirHistory *history, const float input[FIR_STEP],
                      const float *coefficients, float sum)
{{
    const unsigned next = history->next;
    for (unsigned i = 0; i < FIR_STEP; ++i) {{
        history->samples[next + i] = input[i];
        history->samples[next + FIR_TAPS + i] = input[i];
    }}
    history->next = next + FIR_STEP == FIR_TAPS ? 0 : next + FIR_STEP;

    const float *oldest = history->samples + next + FIR_STEP;
    /* Oldest to newest with a separate round after each multiplication.
     * Unroll for fixed offsets on TCM loads and no per-tap branch on M7. */
    #pragma clang loop unroll(full)
    for (unsigned i = 0; i < FIR_TAPS; ++i)
        sum += coefficients[FIR_TAPS - 1 - i] * oldest[i];
    return sum;
}}
'''


def regenerate(output_root):
    defaults = default_knobs()['AMP']
    state = be.memory_map()['AMP']['ram'][0], STATE_WORDS * 4
    # Ring-buffer FIR wiring per model: the two init memset call sites (each
    # resume address follows its bl), then for each of the two FIR blocks the
    # replacement key, resume target, accumulator register and input base on the
    # scratch stack. The 40 coefficients sit at knob_curve float 513.
    fir = {
        14: ((0x3110A, 0x3110E), (0x31112, 0x31116),
             0x31924, 0x31984, 's29', 40, 0x31B38, 0x31B94, 's30', 8),
        15: ((0x3113C, 0x31140), (0x31144, 0x31148),
             0x31A80, 0x31AE0, 's26', 0, 0x31C5A, 0x31CB8, 's29', 32),
        16: ((0x31166, 0x3116A), (0x3116E, 0x31172),
             0x31C3C, 0x31C9C, 's26', 56, 0x31E80, 0x31EDC, 's17', 32),
        17: ((0x31124, 0x31128), (0x3112C, 0x31130),
             0x31958, 0x319B8, 's18', 56, 0x31B66, 0x31BC4, 's29', 32),
        18: ((0x3114E, 0x31152), (0x31156, 0x3115A),
             0x31A74, 0x31AD4, 's29', 0, 0x31C48, 0x31CA4, 's30', 32),
    }
    for slot, (name, end, tone, presence, filter_helper, table, table_end, stack, digest) in enumerate(MODELS, 14):
        helpers = {
            tone: ('update_tone', presence),
            presence: ('update_presence', table),
        }
        if filter_helper:
            helpers[filter_helper] = ('update_fixed_filters', tone)
        stack_args = {
            f'r{8 if slot <= 16 else 11}, [sp, #{stack + 0x74:#x}]': 'r8 = (uintptr_t)on;' if slot <= 16 else 'r11 = (uintptr_t)on;',
            f'r0, [sp, #{stack + 0x40:#x}]': 'r0 = (uintptr_t)data;',
        }
        labels = ('Gain' if slot == 16 else 'Volume', 'Presence', 'Output', 'Bass', 'Middle', 'Treble')
        (m1, m1_next), (m2, m2_next), f1_key, f1_target, f1_acc, f1_sp, f2_key, f2_target, f2_acc, f2_sp = fir[slot]
        init_replacements = {
            m1: (m1_next, 'fir_reset(&fir_input);'),
            m2: (m2_next, 'fir_reset(&fir_output);'),
        }
        process_replacements = {
            f1_key: (f1_target, f'{f1_acc} = fir_push(&fir_input, (const float *)(sp + {f1_sp}), knob_curve + {COEFF_INDEX}, s16);'),
            f2_key: (f2_target, f'{f2_acc} = fir_push(&fir_output, (const float *)(sp + {f2_sp}), knob_curve + {COEFF_INDEX}, s16);'),
        }
        calls = {0x300B2: 'memmove((void *)r0, (const void *)r1, r2);',
                 0x3012C: 'memset((void *)r0, 0, r1);',
                 0x302C8: 's0 = stock_lfo(s0, true);',
                 0x30418: 's0 = marshell_exp(s0);',
                 0x30600: 's0 = presence_power(s1);',
                 0x30C64: 's0 = stock_lfo(s0, false);'}
        blob = (be.STOCK / 'AMP' / f'{slot}_{name}.bin').read_bytes()
        require(hashlib.sha256(blob).hexdigest() == digest,
                f'{name}: stock image changed. Review the address map before regenerating.')
        try:
            histories, init_knobs, process_knobs = audit(
                blob, ROM, end, stack, table, table_end, state, {m1: (m1_next,), m2: (m2_next,)},
                {f1_key: (f1_target, f1_acc, f1_sp), f2_key: (f2_target, f2_acc, f2_sp)},
                {**calls, **{entry: f'{fn}();' for entry, (fn, _) in helpers.items()}},
            )
            math = gen_math(blob, histories)
        except ValueError as exc:
            raise ValueError(f'{name}: {exc}') from exc
        generate(name, slot, None, table, end, digest, group='AMP', filename='amp.c',
                 params=[(label, 100, initial) for label, initial in zip(labels, defaults[slot])],
                 state_words=STATE_WORDS, stack_words=stack // 4, stack_args={**stack_args, **process_knobs},
                 init_args=init_knobs, lut_words=(table_end - table) // 4, helpers=helpers,
                 header='coefficients.h', init_replacements=init_replacements,
                 process_replacements=process_replacements, calls=calls, output_root=output_root)
        (output_root / f'{name.lower()}_amp' / 'coefficients.h').write_text(math, encoding='utf-8', newline='\n')


def file_differences(staging, target):
    paths = sorted(path.relative_to(staging) for path in staging.glob('*/*'))
    require(len(paths) == 3 * len(MODELS), 'incomplete generated Marshell files')
    # Compare canonical LF so --check works on a CRLF Git checkout, but still
    # compare every other byte and fail on a missing file.
    for path in paths:
        generated = (staging / path).read_bytes().replace(b'\r\n', b'\n')
        existing = target / path
        if not existing.is_file() or generated != existing.read_bytes().replace(b'\r\n', b'\n'):
            yield path, generated


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check', action='store_true', help='Verify generated files without writing to the checkout.')
    parser.add_argument('--output-dir', type=Path, default=be.CUSTOM, help='Destination to write or verify.')
    args = parser.parse_args(argv)
    for tool in ('llvm-objdump', 'llvm-objcopy'):
        lines = subprocess.check_output([be.tool(tool), '--version'], text=True).splitlines()
        print(f'{tool}: {next((line for line in lines if "LLVM version" in line), lines[0])}')
    with tempfile.TemporaryDirectory(prefix='marshell-family-') as work:
        staging = Path(work)
        regenerate(staging)
        changed = list(file_differences(staging, args.output_dir))
        if args.check and changed:
            parser.exit(1, 'Regeneration differs: ' + ', '.join(str(path) for path, _ in changed) + '\n')
        for path, contents in changed:
            destination = args.output_dir / path
            destination.parent.mkdir(parents=True, exist_ok=True)
            destination.write_bytes(contents)
    print(f'Verified {len(MODELS) * 4} stock FIR patch windows; {len(changed)} generated file(s) differ.')


if __name__ == '__main__':
    main()
