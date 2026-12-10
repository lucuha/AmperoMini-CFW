"""Regenerate the PreciseAttack callbacks from the stock FX1 image."""

from regenerate_drive import RUNTIME
from regenerate_fuzz import be, generate


def regenerate():
    generate('PreciseAttack', 54, 54, 0, 0x260e0,
             '21459f919dce371115d08d755ce1a661e0da4e80a80f3051b07d4c010202a6d5',
             filename='precise_attack.c', header='precise_attack_math.h',
             state_words=0x430 // 4, lut_words=0,
             stack_args={'r10, [sp, #0x60]': 'r10 = (uintptr_t)on;'},
             init_replacements={0x25258: (0x25274, 'r0 = to_bits(gate_level(s1));')},
             process_replacements={0x2566a: (0x25686, 'r0 = to_bits(gate_level(s0));')},
             calls={**RUNTIME, 0x23af8: 's0 = stock_drive_exp(s0);'},
             helpers={0x260e0: ('update_attack_filters', 0x26400)},
             extra_tables=[('gain_curve', 0x2733c, 256),
                           ('tone_curve', 0x2773c, 256),
                           ('control_scale', 0x27b3c, 1),
                           ('fir_coefficients', 0x27b40, 40)],
             params=[('Gain', 100, 30), ('Tone', 100, 60), ('Volume', 100, 50),
                     ('Attack', 5, 1), ('Gate', 100, 10)])


if __name__ == '__main__':
    regenerate()
