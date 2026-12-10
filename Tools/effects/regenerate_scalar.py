"""Regenerate the AcSim, LiquidC, equalizer, drive and bass amp C ports."""

import build_effects as be
from regenerate_fuzz import generate

CLEAR = 'memset((void*)r0, 0, r1);'


def regenerate():
    generate('Comprosso', 0, 16, 0x247EC, 0x24784,
             '83b826f4774d88978f38245946750ce86eefa115252a25c3e22c75e12a2bc3f5',
             lut_words=257, state_words=32, filename='comprosso.c',
             stack_args={'r11, [sp, #0x50]': 'r11 = (uintptr_t)on;'},
             calls={0x2399C: 's0 = stock_drive_exp(s0);',
                    0x23B84: 's0 = compressor_log10(s0);',
                    0x23D04: 's0 = stock_gain_pow10(s1);'},
             header='log10.h', params=[('Sustain', 100, 25), ('Output', 100, 50)])

    attack = 'r0 = to_bits((float)((double)from_bits(r0) * 0x1.999999999999ap-4 + 0x1.89374bc6a7efap-9));'
    release = 'r0 = to_bits((float)((double)from_bits(r0) + 0x1.47ae147ae147bp-7));'
    generate('Squeezer', 1, 17, 0x25848, 0x2492C,
             '9b044169a9f67a0ee7435ea5a535b2386a97c0fb0657e698f70a6e2ddaea0b1e',
             lut_words=1, state_words=32, filename='squeezer.c',
             init_args={'d1, [pc, #232]': ';', 'd1, [pc, #228]': attack,
                        'd1, [pc, #188]': release, 'r2, r3, d1': ';'},
             stack_args={'r8, [sp, #0x60]': 'r8 = (uintptr_t)on;',
                         'd11, [pc, #628]': ';', 'd12, [pc, #632]': ';', 'd13, [pc, #636]': ';',
                         'r2, r3, d11': ';', 'r2, r3, d12': attack, 'r2, r3, d13': release},
             calls={0x24F50: ';', 0x24B80: ';', 0x24A30: ';', 0x249CC: ';',
                    0x2399C: 's0 = stock_drive_exp(s0);', 0x23B84: 's0 = compressor_log10(s0);',
                    0x23D04: 's0 = stock_gain_pow10(s1);'},
             extra_tables=[('attack_curve', 0x25448, 256), ('release_curve', 0x25048, 256)],
             header='../comprosso_fx1/log10.h',
             params=[(label, 100, 50) for label in
                     ('Threshold', 'Ratio', 'Output', 'Attack', 'Release', 'Tone', 'Blend')])

    # The original widens each coefficient to double, adds the constant, then narrows it.
    high = 'r0 = to_bits((float)((double)from_bits(r0) + 0x1.7c13b33b2b4f4p-1));'
    low = 'r0 = to_bits((float)((double)from_bits(r0) + 0x1.a897e7a769720p-13));'
    generate('Enhancer', 4, 20, 0x246F4, 0x24040,
             '3caeda4d4a176e4502c5fe736f34dc08ef894390a24c97d36eee3ca3add35d0c',
             lut_words=256, state_words=76, filename='enhancer.c', stack_words=9,
             init_args={'d1, [pc, #272]': high, 'd1, [pc, #252]': low, 'r2, r3, d1': ';'},
             stack_args={'d1, [pc, #848]': high, 'd1, [pc, #828]': low, 'r2, r3, d1': ';',
                         'r10, [sp, #0x88]': 'r10 = (uintptr_t)on;',
                         'r0!, {s14}': 's14 = *(float *)r0; r0 += sizeof(float);'},
             calls={0x2392C: CLEAR, 0x2455C: ';', 0x24190: ';', 0x2412C: ';',
                    0x238B2: 'memmove((void *)r0, (const void *)r1, r2);'},
             extra_tables=[('fir_coefficients', 0x24654, 40)],
             params=[('+3dB', 1, 1), ('Bright', 1, 1), ('Volume', 100, 30)])
    generate('AcSim', 7, 23, 0x24858, 0x24810,
             'dc1dff9a8b24db0215bc68df692a017e17a5b4ef0290e8fa52b7d5b617f7f8be',
             lut_words=768, state_words=160, fx3_slot=18, filename='acsim.c', stack_words=1,
             stack_args={'r6, [sp, #0x68]': 'r6 = (uintptr_t)on;'},
             params=[('Body', 100, 50), ('Top', 100, 50), ('Volume', 100, 50), ('Mode', 3, 2)])
    generate('VoxyBass', 50, None, 0x3094C, 0x30740,
             '3f23ea75f28df70372ebe38897e60edad461adc87ec5a36f28fbc6bff84302bc',
             lut_words=515, state_words=128, group='AMP', filename='voxy_bass.c', stack_words=9,
             init_end=0x3088A, stack_args={'r10, [sp, #0x88]': 'r10 = (uintptr_t)on;'},
             params=[('Volume', 100, 30), ('Bass', 100, 45), ('Treble', 100, 60)])

    for group, slot, digest, default in (
        ('FX1', 39, '4f26fe729cf5fe6483e81c63c69e62fffe001b26c0bd03cba6cd5901588c691a', 1),
        ('FX2_DRV', 39, '749b5c9969f2219e3169e65f29f1f567e3803acc0967128aaea467f70e04b601', 0),
        ('FX3_MOD', 2, 'ef4b309f8671745c9541646639227987833ab5c5b09ced4d0f4b3d0034cc7c4f', 0),
    ):
        delta = be.LEGACY_SLOTS[group][1] - 0x23800
        generate('LiquidC', slot, None, 0, 0x243AA + delta, digest, group=group,
                 lut_words=0, state_words=1024, filename='liquid_c.c',
                 calls={0x238B2 + delta: CLEAR},
                 stack_args={'r9, [sp, #0x5c]': 'r9 = (uintptr_t)on;'},
                 params=[('Mode', 3, default)])

    for slot, name, digest, bands in (
        (0, 'GuitarEQ1', '818a4a4e41578c5e0810ed50f07cdcd75ee332691f6c4a8cd40aa8e5002cff62',
         '125Hz 400Hz 800Hz 1.6kHz 4kHz'),
        (1, 'GuitarEQ2', '8464ad4e65c76c7a8b370797c979f1a79cdbb1213cb5eb16efec357742a6f1a4',
         '100Hz 500Hz 1kHz 3kHz 6kHz'),
        (2, 'BassEQ1', 'bb9f6dccd2d382351956a04ea906e7f14fc910884d5ca18d10f35c1378e83f4f',
         '33Hz 150Hz 600Hz 2kHz 8kHz'),
        (3, 'BassEQ2', '3e54e975435b48008c3e5da1791ef037655e3eb57b25683706f74c69c8072136',
         '50Hz 120Hz 400Hz 800Hz 4.5kHz'),
    ):
        guitar = slot < 2
        args = ({'r0, [sp, #0x44]': 'r0 = (uintptr_t)on;', 'r0, [sp, #0x10]': 'r0 = (uintptr_t)data;'}
                if guitar else {'r9, [sp, #0x34]': 'r9 = (uintptr_t)on;', 'r4, [sp]': 'r4 = (uintptr_t)data;'})
        generate(name, slot, None, 0x3C014 if guitar else 0x3BF08,
                 0x3BFA0 if guitar else 0x3BE92, digest,
                 lut_words=1589 if guitar else 1588, state_words=128,
                 group='EQ', filename='eq.c', stack_words=4 if guitar else 0,
                 stack_type='uintptr_t', stack_args=args, calls={0x3B8B2: CLEAR},
                 params=[(label, 100, 50) for label in (*bands.split(), 'Volume')])

    generate('AlchemyPre', 47, None, 0x30A6C, 0x30898,
             '6cf708b6cdbbe27e892474ac3832b7908a01f11e4c3aedbad0d617a9ae82176a',
             lut_words=515, state_words=128, group='AMP', filename='alchemy_pre.c',
             stack_args={'r8, [sp, #0x40]': 'r8 = (uintptr_t)on;',
                         'r0, [sp, #0x8]': 'r0 = (uintptr_t)data;'},
             helpers={0x308A0: ('update_tone_coefficients', 0x309D2)},
             params=[('Volume', 100, 50), ('Bright', 1, 1), ('Bass', 100, 50),
                     ('Middle', 100, 30), ('Treble', 100, 60)])

    drive_calls = {0x2392C: CLEAR, 0x238B2: 'memmove((void*)r0, (const void*)r1, r2);'}
    gain_tone_volume = [('Gain', 100, 50), ('Tone', 100, 50), ('Volume', 100, 50)]
    generate('BigPie', 25, 4, 0x2473C, 0x246E2,
             '039ce73d2cf55fcc3c5aabc90dc6d9d83be82a385526f043b03da922cdb7efdc',
             lut_words=(0x24BF4 - 0x2473C) // 4, state_words=136, filename='big_pie.c', stack_words=13,
             stack_args={'r10, [sp, #0xa8]': 'r10 = (uintptr_t)on;',
                         'r0, [sp, #0x74]': 'r0 = (uintptr_t)data;'},
             calls=drive_calls, params=[('Sustain', 100, 50), ('Tone', 100, 50), ('Volume', 100, 40)])
    generate('SmoothDist', 29, 8, 0x2468C, 0x24648,
             'b3a859ef37051a9c94a51d4bcdfac7db31b8b8c418a00d5c4455e6c3bb463ca1',
             lut_words=(0x24730 - 0x2468C) // 4, state_words=184, filename='smooth_dist.c',
             stack_words=45, stack_args={'r10, [sp, #0x128]': 'r10 = (uintptr_t)on;',
                                        'r0, [sp, #0xf4]': 'r0 = (uintptr_t)data;'},
             calls=drive_calls, params=gain_tone_volume)
    generate('Crunchist', 31, 10, 0x24500, 0x244A8,
             'd3b86c88a359ab58dd419c2eddb3b27ebd48f8339e87ec3540dd68f6d742650e',
             lut_words=(0x249A4 - 0x24500) // 4, state_words=128, filename='crunchist.c',
             stack_words=19, stack_args={'r10, [sp, #0xb0]': 'r10 = (uintptr_t)on;'},
             calls=drive_calls, params=gain_tone_volume)
    generate('SolidSteel', 33, 12, 0x24828, 0x247DC,
             '4543618ad237f6cbe25b210cf7149d41276c5cb1f9bda5c650ed52feff62f7a3',
             lut_words=(0x250CC - 0x24828) // 4, state_words=128, filename='solid_steel.c',
             stack_words=33, stack_args={'r11, [sp, #0xe8]': 'r11 = (uintptr_t)on;'},
             calls=drive_calls, params=gain_tone_volume + [('Mode', 2, 1), ('Blend', 100, 50)])
    generate('DrBlues', 36, 15, 0x245E4, 0x24588,
             '228365dfe674e00914c02c524a9ebf5e5fa94503ed644755d88d0d4333543ca9',
             lut_words=(0x24E84 - 0x245E4) // 4, state_words=160, filename='dr_blues.c',
             stack_words=49, stack_args={'r11, [sp, #0x138]': 'r11 = (uintptr_t)on;',
                                        'r0, [sp, #0x104]': 'r0 = (uintptr_t)data;'},
             calls=drive_calls, params=[('Gain', 100, 40), ('Tone', 100, 60), ('Volume', 100, 50)])


if __name__ == '__main__':
    regenerate()
