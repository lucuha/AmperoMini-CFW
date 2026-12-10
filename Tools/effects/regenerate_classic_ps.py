"""Regenerate the Classic PS pitch tracker and callbacks from the FX1 image."""
import re
import struct
import subprocess
import tempfile
from pathlib import Path

import build_effects as be
from regenerate_drive import RUNTIME
from regenerate_fuzz import c_function_body, generate, reachable_code

DIGEST = 'e3ea91848fec9a525914181e2769bb4ebcc9c880c19c8d5de4125b764290d69a'
BASE = 0x23800
RAM = 0x20016c00
SDRAM = 0x80780000


def tracker():
    image = (be.STOCK / 'FX1/20_ClassicPS.bin').read_bytes()

    def literal(address):
        value, = struct.unpack_from('<I', image, address - BASE)
        if RAM <= value < RAM + 1024:
            return f'(uintptr_t)((uint8_t *)state + {value - RAM})'
        if SDRAM <= value < SDRAM + 16000:
            return f'((uintptr_t)AMPERO_SDRAM + {value - SDRAM})'
        return f'{value:#010x}u'

    def fword(address):
        value, = struct.unpack_from('<f', image, address - BASE)
        return value.hex() + 'f'

    replacements = {
        0x25330: (0x25338, 'r3 = (int32_t)r3 / 3;'),
        0x2539e: (0x253a6, 'r0 = (int32_t)r9 / 3;'),
        0x25518: (0x25520, ';'),
        0x25528: (0x2552c, ';'),
        0x25566: (0x25588, 'c = (double)*(float *)(r4 + 112) * 4.5 >= (double)s17;'),
        0x2559a: (0x255bc, 'c = (double)s17 * 2.5 >= (double)*(float *)(r4 + 112);'),
        0x256e0: (0x256f8, 's16 = stock_demote_sample(stock_promote_sample(s16) * 0.8);'),
    }
    with tempfile.TemporaryDirectory() as work:
        elf = Path(work) / 'stock.elf'
        subprocess.run([be.tool('llvm-objcopy'), '-I', 'binary', '-O', 'elf32-littlearm',
                        '--rename-section', '.data=.text,alloc,load,code,readonly',
                        str(be.STOCK / 'FX1/20_ClassicPS.bin'), str(elf)], check=True)
        rows = reachable_code(elf, 0x25230, 0x25778, replacements, BASE)
        decl, body = c_function_body(rows, RUNTIME, literal, fword)
    return ('#include "../stock_soft_double.h"\n#include "../stock_exp2.h"\n'
            '#include "../stock_lfo.h"\n\nstatic float track_period(float sample, float ratio)\n{\n'
            + decl + '\n    s0 = sample;\n    s1 = ratio;\n' + body.replace('return;', 'return s0;') + '\n}\n')


def regenerate():
    generate('ClassicPS', 20, 36, 0x25e80, 0x251f8, DIGEST,
             fx3_slot=29, filename='classic_ps.c', state_words=256, lut_words=1,
             stack_args={'r9, [sp, #0x70]': 'r9 = (uintptr_t)on;',
                         'r0, [sp, #0x38]': 'r0 = (uintptr_t)data;'},
             calls={**RUNTIME, 0x2427c: 's0 = stock_lfo(s0, false);',
                    0x23ac8: 's0 = stock_lfo(s0, true);',
                    0x23c18: 's0 = stock_exp2_sixteenths(s1 * 16.0f, 0.0f);',
                    0x25230: 's0 = track_period(s0, s1);'},
             header='tracker.h',
             params=[('Range', 5, 2), ('Position', 100, 0), ('Mix', 100, 100), ('Level', 100, 100)])
    folder = be.CUSTOM / 'classicps_fx1'
    source = folder / 'classic_ps.c'
    source.write_text(portable_words(source.read_text()), encoding='utf-8')
    (folder / 'tracker.h').write_text(
        'typedef uint32_t ClassicWord __attribute__((__may_alias__));\n' + portable_words(tracker()),
        encoding='utf-8')


def portable_words(code):
    # All state words in Classic PS are numeric. Addresses stay in registers.
    code = code.replace('AliasWord', 'ClassicWord')
    # Delay indices can be negative relative to the start of a read window.
    return re.sub(r'\(\(uint32_t\)(r\d+|lr) << (\d+)\)',
                  r'((intptr_t)(int32_t)((uint32_t)\1 << \2))', code)


if __name__ == '__main__':
    regenerate()
