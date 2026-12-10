"""Regenerate additional stock modulation, pitch and acoustic effects."""

from regenerate_fuzz import generate
from regenerate_modulation import ARCSINE, CLEAR, HEADER, SINE, rate_curve, stack_controls


def regenerate():
    generate('TremJet', 8, None, 0x41A24, 0x40F6E,
             '24593a1a2c7b6a9f964f7a4a7e906776fe0a15cf04c4d1a57f9ddbc4a0275c3e',
             group='FX3_MOD', filename='trem_jet.c', lut_words=1, state_words=440,
             calls={0x404B2: CLEAR, 0x405EC: SINE}, header='mix.h',
             stack_args={**stack_controls('r11', 'r0', 120),
                         'r0, [sp, #0x40]': 'r0 = (uintptr_t)data;'},
             process_replacements={
                 0x40B2C: (0x40B30, ';'),
                 0x40D50: (0x40DA8,
                           's17 *= 0x1.99999ap-1f;\n    '
                           's29 = mix_trem_jet(s17, s0);\n    '
                           'r0 = to_bits(mix_trem_jet(s17, s28));'),
             },
             extra_tables=rate_curve(0x41624),
             params=[('Flg Depth', 100, 50), ('Flg Rate', 100, 20), ('Feedback', 100, 30),
                     ('Trm Depth', 100, 70), ('Trm Rate', 100, 30), ('Flg Sync', 1, 0), ('Trm Sync', 1, 0)])
    generate('ShiverT', 11, None, 0x411D4, 0x40CD6,
             '71e670a29b49d52a21ec567b8d373a25c0d316b29cf951a3a1fbf983879b872b',
             group='FX3_MOD', filename='shiver_t.c', lut_words=1, state_words=512,
             calls={0x405EC: SINE}, tail_calls={0x404B2: CLEAR}, header=HEADER,
             stack_args={**stack_controls('r11', 'r1', 112),
                         'r0, [sp, #0x38]': 'r0 = (uintptr_t)data;'},
             extra_tables=rate_curve(0x40DD4),
             params=[('Sens', 100, 50), ('Rate', 100, 10), ('Output', 100, 50), ('Sync', 1, 0)])
    generate('AcousticRefiner', 17, None, 0x40C00, 0x40B9A,
             '86935b735e653541a28b6d5fb4e6cdfef52b06f8452c4da4aa5a3897dccca063',
             group='FX3_MOD', filename='acoustic_refiner.c', lut_words=2146, state_words=66,
             stack_words=6, stack_type='uintptr_t', calls={0x40496: CLEAR}, tail_calls={0x40496: CLEAR},
             stack_args={'r0, [sp, #0x4c]': 'r0 = (uintptr_t)on;',
                         'r0, [sp, #0x18]': 'r0 = (uintptr_t)data;'},
             params=[('Shape', 100, 50)])

    chorus_calls = {0x238B2: CLEAR, 0x23B18: SINE, 0x239EC: ARCSINE}
    generate('AozoraChorus', 37, 37, 0x24E3C, 0x2499C,
             '8cefc0d766889f75cbf84aa55f567ebea8185b7af07ca059ad9840f44dd1d937',
             filename='aozora_chorus.c', fx3_slot=0, lut_words=1, state_words=704,
             calls=chorus_calls, header=HEADER, stack_args=stack_controls('r10', 'r3', 104),
             extra_tables=rate_curve(0x24A3C),
             params=[('Depth', 100, 70), ('Rate', 100, 20), ('Tone', 100, 50), ('Sync', 1, 0)])
    generate('GrandChoruium', 38, 38, 0x2538C, 0x24868,
             '23916a6da7d695b49d866c60f62cdb3c608b84e5ca54a307651bade819ba48d3',
             filename='grand_choruium.c', fx3_slot=1, lut_words=1, state_words=704,
             stack_words=1, calls=chorus_calls, header='mix.h',
             stack_args={**stack_controls('r10', 'r12', 120),
                         'r0, [sp, #0x44]': 'r0 = (uintptr_t)data;'},
             process_replacements={
                 0x2476A: (0x2484E,
                           'const float dry_scale = 0x1.11105ep-4f;\n    '
                           'const float dry_level = *(float *)r11 * dry_scale;\n    '
                           'const float wet_level = *(float *)(r5 + 36);\n    '
                           '*(float *)r8 = mix_chorus(s18, s16, wet_level, dry_level);\n    '
                           '*(float *)(r8 + 4) = mix_chorus(s17, s0, wet_level, dry_level);'),
             },
             extra_tables=rate_curve(0x24F8C),
             params=[('Depth', 100, 70), ('Rate', 100, 10), ('E. Level', 100, 60), ('Sync', 1, 0)])
    generate('GrandVibrato', 45, 45, 0x251B8, 0x246DE,
             '156fce2e0931096fb2e024f59a09baa53dc2ad528847af1c9f3700eb5ec2b03b',
             filename='grand_vibrato.c', fx3_slot=10, lut_words=1, state_words=704,
             calls={0x238B2: CLEAR, 0x239EC: SINE}, header='delay.h',
             stack_args={**stack_controls('r10', 'r3', 120),
                         'r0, [sp, #0x40]': 'r0 = (uintptr_t)data;'},
             process_replacements={
                 0x24362: (0x24396, 's16 = vibrato_delay(s0);\n    s0 = s30 * s22;'),
                 0x2439A: (0x2442C, 's0 = vibrato_delay(s0);'),
             },
             extra_tables=rate_curve(0x24DB8),
             params=[('Depth', 100, 70), ('Rate', 100, 20), ('Volume', 100, 80), ('Sync', 1, 0)])
    generate('ChoruiumB', 40, 40, 0x2494C, 0x244BC,
             '88d43b5ae38dad78b0090f9cea862c21724c04eea561a7b111e71578e220de13',
             filename='choruium_b.c', fx3_slot=3, lut_words=1, state_words=704,
             calls=chorus_calls, header=HEADER,
             stack_args={**stack_controls('r10', 'r3', 104),
                         'r0, [sp, #0x30]': 'r0 = (uintptr_t)data;'},
             extra_tables=rate_curve(0x2454C),
             params=[('Depth', 100, 60), ('Rate', 100, 30), ('E.Level', 100, 80), ('Sync', 1, 0)])
    generate('CleanOcta', 13, 29, 0x23E34, 0x23DA8,
             'e27dfbf4b3c04ec75429eb8a95bab20dfff74128b264762d363fb8a92af27059',
             filename='clean_octa.c', fx3_slot=21, lut_words=1, state_words=40,
             calls={0x238B2: CLEAR}, word_tables=[('pitch_window', 0x23E44, 258)],
             stack_args={'r0, [sp, #0x3c]': 'r0 = (uintptr_t)on;',
                         'r0, [sp, #0x8]': 'r0 = (uintptr_t)data;',
                         'r12, [sp, #0xc]': 'r12 = count;',
                         'r0, [sp, #0xc]': 'r0 = count;'},
             params=[('Low Oct', 100, 50), ('High Oct', 100, 50), ('Dry', 100, 50)])


if __name__ == '__main__':
    regenerate()
