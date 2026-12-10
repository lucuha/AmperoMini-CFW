"""Regenerate the Ekoverb DSP callbacks and decay table from the stock DLY image."""
from regenerate_fuzz import generate


def regenerate():
    generate(
        'Ekoverb', 15, None, 0x47a38, 0x46d30,
        'e2d268de02491238fa92dc2005dc633826dbf8025b96ae9c8eaf4cd7a33fe8e2',
        group='DLY', filename='ekoverb.c', header='delay_reverb.h',
        lut_words=0, state_words=160,
        extra_tables=[('decay_curve', 0x47a38, 256), ('knob_scale', 0x47e38, 1)],
        calls={
            0x454b2: 'memset((void *)r0, 0, r1);',
            0x46d30: 'update_high_cut();',
            0x46e1c: 's0 = reverb_line(r0, s0, s1);',
            0x46f1c: 's0 = stock_delay_frames(r1, r0 == 1, r2, 176400.0f);',
        },
        init_args={'r6, r1': 'r6 = (uintptr_t)tap;'},
        stack_args={'r9, r1, [sp, #104]': 'r9 = (uintptr_t)on; r1 = (uintptr_t)tap;'},
        process_replacements={0x4638e: (0x4641e, 'update_high_cut();')},
        params=[
            ('Dly Mix', 100, 35), ('Feedback', 100, 50), ('Time', 3980, 430),
            ('Rvb Mix', 100, 70), ('Hi Cut', 100, 50), ('Decay', 100, 70),
            ('Sync', 1, 0), ('Trail', 1, 0),
        ],
    )


if __name__ == '__main__':
    regenerate()
