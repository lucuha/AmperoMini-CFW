"""Regenerate the C callbacks and filter calculations for stock AMP slot 48."""

from pathlib import Path
import re
import struct
import subprocess
import tempfile

from marshell_thumb import split_args
from regenerate_fuzz import be, c_function_body, generate, reachable_code

BASE = 0x30000
RAM = 0x2001b400
STATE_SIZE = 352
DIGEST = 'd4634942792400652a1b1269301a9a132089e4aa45fb2834da8632615f1c3546'
FILTERS = {
    0x307e8: ('update_bass_treble', 0x315d8),
    0x315d8: ('update_middle', 0x32128),
    0x32128: ('update_treble_filter', 0x323e0),
}
DOUBLE_REGISTER = re.compile(r'\bd(\d+)\b')
SINGLE_REGISTER = re.compile(r'\bs(\d+)\b')
DOUBLE_LOAD = re.compile(r'\[(pc|sp)(?:, #(-?\d+))?\]')


def double_operation(binary, address, op, operands):
    parts = split_args(operands)
    if op == 'vmov' and len(parts) == 3:
        if DOUBLE_REGISTER.fullmatch(parts[0]):
            result, low, high = parts
            return f'{result} = from_words({low}, {high});'
        low, high, number = parts
        return f'to_words({number}, &{low}, &{high});'
    dest, source = parts
    location = DOUBLE_LOAD.fullmatch(source)
    if location is None:
        raise ValueError(f'Unexpected double memory operand at {address:#x}: {operands}')
    base, offset = location.groups()
    offset = int(offset or 0)
    if base == 'pc':
        value, = struct.unpack_from('<d', binary, ((address + 4) & ~3) + offset - BASE)
        return f'{dest} = {value.hex()};'
    slot = f'scratch[{offset // 8}]'
    return f'{dest} = {slot};' if op == 'vldr' else f'{slot} = {dest};'


def emit_filter(binary, elf, start, end, name):
    def literal(pool):
        value, = struct.unpack_from('<I', binary, pool - BASE)
        if not RAM <= value < RAM + STATE_SIZE:
            raise ValueError(f'Unexpected filter state address {value:#x}')
        return f'(uintptr_t)((uint8_t *)state + {value - RAM})'

    def fword(pool):
        value, = struct.unpack_from('<f', binary, pool - BASE)
        return value.hex() + 'f'

    calls = {
        0x32994: 'to_words(stock_promote_sample(from_bits(r0)), &r0, &r1);',
        0x325ac: 'to_words(from_words(r0, r1) * from_words(r2, r3), &r0, &r1);',
        0x327c0: 'to_words(from_words(r0, r1) - from_words(r2, r3), &r0, &r1);',
        0x3245c: 'to_words(from_words(r0, r1) + from_words(r2, r3), &r0, &r1);',
        0x327a8: 'to_words(from_words(r2, r3) - from_words(r0, r1), &r0, &r1);',
        0x323e0: 'r1 ^= 0x80000000u;',
        0x323f8: 'r0 = to_bits(stock_demote_sample(from_words(r0, r1)));',
    }
    rows = reachable_code(elf, start, end, {}, BASE)
    for index, (address, (op, operands)) in enumerate(rows):
        if op in ('vmov', 'vldr', 'vstr') and DOUBLE_REGISTER.search(operands):
            rows[index] = address, ('replacement', double_operation(binary, address, op, operands))
    declarations, code = c_function_body(rows, calls, literal, fword)
    # Thumb singles and doubles refer to the same register bank.
    declarations = '\n'.join(line for line in declarations.splitlines() if not line.startswith('    float '))
    code = '\n'.join(line.split(' /* ', 1)[0] for line in code.splitlines())
    code = SINGLE_REGISTER.sub(lambda match: 'reg[{}].single[{}]'.format(*divmod(int(match[1]), 2)), code)
    code = DOUBLE_REGISTER.sub(lambda match: f'reg[{match[1]}].wide', code)
    scratch = '\n    double scratch[3];' if 'scratch[' in code else ''
    return (f'\nstatic void {name}(void)\n{{\n{declarations}\n'
            f'    union {{ double wide; float single[2]; }} reg[16] = {{0}};{scratch}\n{code}\n}}\n')


def regenerate():
    generate('AmpageClassic', 48, None, 0, 0x307e8, DIGEST, group='AMP', filename='amp.c',
             header='filters.h', lut_words=0, state_words=STATE_SIZE // 4, stack_words=42,
             stack_args={'r8, [sp, #0x130]': 'r8 = (uintptr_t)on;'},
             calls={address: f'{name}();' for address, (name, _) in FILTERS.items()},
             tail_calls={0x315d8: 'update_middle();'},
             extra_tables=[('gain_and_tone_curve', 0x32a8c, 256),
                           ('treble_curve', 0x32e9c, 256), ('middle_curve', 0x3329c, 256)],
             params=[('Gain', 100, 40), ('Bass', 100, 50), ('Middle', 100, 27),
                     ('Midrange', 4, 1), ('Treble', 100, 50), ('Master', 100, 50)])

    path = be.STOCK / 'AMP/48_AmpageClassic.bin'
    binary = path.read_bytes()
    with tempfile.TemporaryDirectory() as temporary:
        elf = Path(temporary) / 'stock.elf'
        subprocess.run([be.tool('llvm-objcopy'), '-I', 'binary', '-O', 'elf32-littlearm',
                        '--rename-section', '.data=.text,alloc,load,code,readonly', str(path), str(elf)], check=True)
        code = ''.join(emit_filter(binary, elf, address, end, name)
                       for address, (name, end) in FILTERS.items())
    (be.CUSTOM / 'ampageclassic_amp/filters.h').write_text(PREAMBLE + code, encoding='utf-8')


PREAMBLE = '''/* The three stock tone-filter updates evaluate their coefficients in binary64. */
#include "../stock_soft_double.h"

static inline double from_words(uint32_t low, uint32_t high)
{
    const union { uint64_t bits; double number; } value = {
        .bits = ((uint64_t)high << 32) | low,
    };
    return value.number;
}

static inline void to_words(double number, uintptr_t *low, uintptr_t *high)
{
    const union { uint64_t bits; double number; } value = {.number = number};
    *low = (uint32_t)value.bits;
    *high = (uint32_t)(value.bits >> 32);
}
'''


if __name__ == '__main__':
    regenerate()
