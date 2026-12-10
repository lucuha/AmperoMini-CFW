"""Regenerate the BlackTail callbacks and filter tables from the stock FX1 image."""
from regenerate_drive import RUNTIME
from regenerate_fuzz import generate


def regenerate():
    generate('BlackTail', 28, 7, 0x24e78, 0x24568,
             '52bf426d0ce454735db18a21fe35b3364569572bdf08d69073424856b4a2329f',
             filename='black_tail.c', header='drive_filter.h', lut_words=768,
             state_words=192, stack_words=39, calls={**RUNTIME, 0x24568: 'update_drive_filter(state[8]);'},
             extra_tables=[('fir_coefficients', 0x24db8, 40),
                           ('output_filter_coefficients', 0x24e58, 5)],
             stack_args={'r11, [sp, #0x100]': 'r11 = (uintptr_t)on;'},
             process_replacements={0x23d40: (0x23e6a, 'state[8] = s22; update_drive_filter(s22);')},
             params=[('Gain', 100, 50), ('Filter', 100, 50), ('Volume', 100, 50)])


if __name__ == '__main__':
    regenerate()
