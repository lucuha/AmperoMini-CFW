"""Regenerate C transcriptions of stock envelope effects."""

from struct import unpack

import build_effects as be
from emulate import EffectEmulator
from regenerate_fuzz import float_rows, generate


THRESHOLDS = 's0 = gate_threshold(state[12]);'
MODEL_PARAMS = {
    'SmartGate': [('Threshold', 255, 20)],
    'FastGate': [('Threshold', 255, 20), ('Mode', 1, 0)],
}


def regenerate_gate_thresholds():
    blob = (be.STOCK / 'FX1/05_SmartGate.bin').read_bytes()
    stock = EffectEmulator(blob, 'FX1')
    ram = be.memory_map()['FX1']['ram'][0]
    values = []
    for knob in range(256):
        stock.init([knob])
        values.append(unpack('<f', stock.m.mem_read(ram, 4))[0])

    source = """/* Exact stock threshold conversion for the 0..255 control range. */
#ifndef AMPERO_STOCK_GATE_THRESHOLD_H
#define AMPERO_STOCK_GATE_THRESHOLD_H

{table}
static inline float gate_threshold(float scaled)
{{
    /* The state stores knob * (1 / 255). Recover the latched knob index. */
    const float rounded = scaled * 255.0f + 0.5f;
    return gate_thresholds[rounded >= 255.0f ? 255u : (unsigned)rounded];
}}

#endif
"""
    (be.CUSTOM / 'stock_gate_threshold.h').write_text(
        source.format(table=float_rows('gate_thresholds', values)), encoding='utf-8')


def regenerate_gates():
    # The auxiliary filter calls in NR's initializer always receive the same
    # constant angle. The exact sine and cosine values were read after the calls.
    nr_calls = {0x382EC: THRESHOLDS, 0x38950: 's0 = from_bits(0x3b3abee6u);',
                0x3819C: 's0 = from_bits(0x3f7fffbcu);'}
    for model, fx1, fx2, nr, nr_stack, nr_table, nr_stop, nr_digest, fx_stack, table, stop, digest in (
        ('SmartGate', 5, 21, 0, 0x48, 0x38FD8, 0x38F70,
         '8ff41ea5774308e8c9d3d188ba82175786e604b524cea93e577414d516840ed0',
         0x38, 0x24318, 0x24230, 'e08828f040b08d73dd54688abad477321cf946a2c8a9b72052dd3d0417aa6265'),
        ('FastGate', 6, 22, 1, 0x58, 0x39060, 0x38FEE,
         '1f5ba919ab95ebb9826bb489f30cf7df90c3ec24c3bf53d030e914a14351ffa9',
         0x48, 0x243D4, 0x242B2, '91bda7778346a9604ecf0f28be577ce83e555cd71e60eaa69810050189dcab12'),
    ):
        common = dict(lut_words=1, filename='gate.c', params=MODEL_PARAMS[model],
                      header='../stock_gate_threshold.h')
        generate(model, fx1, fx2, table, stop, digest, state_words=16,
                 stack_args={f'r9, [sp, #{fx_stack:#x}]': 'r9 = (uintptr_t)on;'},
                 calls={0x2399C: THRESHOLDS}, **common)
        generate(model, nr, None, nr_table, nr_stop, nr_digest, state_words=28, group='NR',
                 stack_args={f'r11, [sp, #{nr_stack:#x}]': 'r11 = (uintptr_t)on;'},
                 calls=nr_calls, **common)


def main():
    regenerate_gate_thresholds()
    regenerate_gates()
    generate('Sweller', 51, 51, 0, 0x23C7E,
             '68d2f62b8d187b2ed3cc9f7ccdd7a79b99250671f18d16e742fcc4e7faffbe82',
             lut_words=0, state_words=20, fx3_slot=28, filename='sweller.c',
             stack_args={'r11, [sp, #0x40]': 'r11 = (uintptr_t)on;'},
             calls={0x238B2: 'memset((void *)r0, 0, r1);', 0x239C4: 's0 = __builtin_sqrtf(s0);'},
             params=[('Attack', 3920, 920), ('Curve', 2, 0)])


if __name__ == '__main__':
    main()
