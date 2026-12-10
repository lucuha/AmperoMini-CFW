"""Regenerate the C transcriptions of the stock modulation effects."""

from regenerate_fuzz import generate

SINE = 's0 = stock_lfo(s0, false);'
COSINE = 's0 = stock_lfo(s0, true);'
ARCSINE = 's0 = stock_lfo_asin(s0);'
CLEAR = 'memset((void*)r0, 0, r1);'
HEADER = '../stock_lfo.h'


def stack_controls(on_register, tap_register, offset):
    return {
        f'{on_register}, {tap_register}, [sp, #{offset}]':
            f'{on_register} = (uintptr_t)on; {tap_register} = (uintptr_t)tap;',
    }


def rate_curve(address):
    return [('rate_curve', address, 256)]


def regenerate():
    generate('PathFilter', 17, 33, 0x2475C, 0x242CC,
             'd7542321bfccad2e3c3106b32e6f506b829162045f3375df9b3fa4efc738a54c',
             lut_words=1, state_words=64, fx3_slot=25, filename='path_filter.c',
             stack_args=stack_controls('r11', 'r3', 96), calls={0x2399C: COSINE, 0x23AEC: SINE},
             extra_tables=rate_curve(0x2435C), header=HEADER,
             params=[('Step 1', 100, 8), ('Step 2', 100, 27), ('Step 3', 100, 40),
                     ('Step 4', 100, 77), ('Rate', 100, 10), ('Sync', 1, 0)])
    generate('BitKrusher', 18, None, 0x25478, 0x24B28,
             '808fc57f86c45963c6a356ed6548b50e68c6157f843479307835261d371a44fb',
             lut_words=1, state_words=64, fx3_slot=26, filename='bit_krusher.c',
             stack_args={'r9, [sp, #0x68]': 'r9 = (uintptr_t)on;',
                         'd11, [pc, #844]': ';', 'r2, r3, d11': ';'},
             calls={0x2399C: COSINE, 0x24150: SINE,
                    0x24F8C: 'r0 = round_positive(from_bits(r0));',
                    0x24B60: ';', 0x24CB0: ';',
                    0x23AEC: 's0 = quantization_levels(s1);'},
             extra_tables=[('crush_curve', 0x25078, 256)], header='quantize.h',
             params=[('Mix', 100, 70), ('Krush', 100, 50), ('Bit', 100, 20),
                     ('Hi Cut', 100, 33), ('Lo Cut', 100, 63)])
    generate('BitKrusher', 34, None, 0x2B850, 0x2AF00,
             'a3fb745698087560c5bc094bf7de4ac27e05d447ed9675249df0874abf5d271b',
             group='FX2_DRV', lut_words=1, state_words=64, filename='bit_krusher.c',
             stack_args={'r9, [sp, #0x68]': 'r9 = (uintptr_t)on;',
                         'd11, [pc, #840]': ';', 'r2, r3, d11': ';'},
             calls={0x29D9C: COSINE, 0x2A550: SINE,
                    0x2B364: 'r0 = round_positive(from_bits(r0));',
                    0x2AF38: ';', 0x2B088: ';',
                    0x29EEC: 's0 = quantization_levels(s1);'},
             extra_tables=[('crush_curve', 0x2B450, 256)], header='../bitkrusher_fx1/quantize.h',
             params=[('Mix', 100, 70), ('Krush', 100, 50), ('Bit', 100, 20),
                     ('Hi Cut', 100, 33), ('Lo Cut', 100, 63)])
    generate('RingMod', 19, 35, 0x23F74, 0x23E80,
             'a4805b32b1ebfc799a61f50b35955443c0879a94ea4604c5364cee4625b587c4',
             lut_words=256, state_words=64, fx3_slot=27, filename='ring_mod.c',
             stack_args={'r11, [sp, #0x60]': 'r11 = (uintptr_t)on;'},
             calls={0x23974: COSINE}, extra_tables=[('tone_curve', 0x2437C, 256)],
             header=HEADER,
             params=[('Mix', 100, 75), ('Freq', 100, 85), ('Fine', 100, 0), ('Tone', 100, 75)])

    for name, slot, fx3, table, stop, sync, digest in (
        ('Jetter', 42, 5, 0x24668, 0x24148, 0x24268,
         '8a21d02732b75aa0c311ecfd8a9e5fa28e4d3277612660db32031df16dc949b3'),
        ('JetterB', 43, 6, 0x24704, 0x242B6, 0x24304,
         '25554dfda1b993c66db9d88a762bde85aec0de6330e64229805a1586d75e5ae8'),
    ):
        args = stack_controls('r11', 'r3', 120)
        args['r0, [sp, #0x40]'] = 'r0 = (uintptr_t)data;'
        generate(name, slot, slot, table, stop, digest,
                 lut_words=1, state_words=544, fx3_slot=fx3, filename=f'{name.lower()}.c',
                 stack_args=args, calls={0x238B2: CLEAR, 0x239EC: SINE},
                 extra_tables=rate_curve(sync), header=HEADER,
                 params=[('Depth', 100, 60), ('Rate', 100, 20), ('Pre Delay', 100, 27),
                         ('Feedback', 100, 30), ('Sync', 1, 0)])

    # JetterN changes two channel-history references in the FX3_MOD process.
    args = stack_controls('r11', 'r3', 120)
    args['r0, [sp, #0x40]'] = 'r0 = (uintptr_t)data;'
    generate('JetterN', 7, None, 0x41268, 0x40D48,
             'd68944b99fff5be6870fc31e366e4fc031f9c856d892e60f18aa599e482e4560',
             group='FX3_MOD', lut_words=1, state_words=544, filename='jettern.c',
             stack_args=args, calls={0x404B2: CLEAR, 0x405EC: SINE},
             extra_tables=rate_curve(0x40E68), header=HEADER,
             params=[('Depth', 100, 60), ('Rate', 100, 20), ('Pre Delay', 100, 50),
                     ('Feedback', 100, 30), ('Sync', 1, 0)])

    generate('Pulser', 44, 44, 0x24AC0, 0x2466C,
             '2b43c08a95a57c4a2d2e937de9b29d2c3a7250a160a817d29489b49e94733e61',
             lut_words=1, state_words=272, fx3_slot=9, filename='pulser.c',
             stack_args=stack_controls('r10', 'r3', 88), calls={0x238B2: CLEAR, 0x239EC: SINE},
             extra_tables=rate_curve(0x246C0), header=HEADER,
             params=[('Depth', 100, 65), ('Rate', 100, 20), ('Sync', 1, 0)])
    generate('Phaser90', 46, 46, 0, 0x240EA,
             '82cf2c063aa61574c185b693f7ac1005e867a877c81b8999e52f6e5284553b35',
             lut_words=0, state_words=64, fx3_slot=12, filename='phaser90.c',
             stack_args=stack_controls('r10', 'r0', 80), calls={0x2399C: SINE},
             extra_tables=rate_curve(0x24170), header=HEADER,
             params=[('Rate', 100, 30), ('Sync', 1, 0)])
    generate('GreenPhaser', 47, 47, 0x24768, 0x242E2,
             '455518bd9dfd55b63439651903c0a06142bf6c8bd70ae1fdf707fc82b860ef62',
             lut_words=1, state_words=128, fx3_slot=13, filename='green_phaser.c',
             stack_args=stack_controls('r10', 'r3', 88), calls={0x2399C: ARCSINE, 0x23AC8: SINE},
             extra_tables=rate_curve(0x24368), header=HEADER,
             params=[('Depth', 100, 80), ('Rate', 100, 40), ('Sync', 1, 0)])
    args = stack_controls('r8', 'r3', 160)
    args['r0, [sp, #0x6c]'] = 'r0 = (uintptr_t)data;'
    generate('Revolver', 48, 48, 0x2490C, 0x244AC,
             '164ecca56f0584f7028bf88b7702534443326c2166d872366c933d10a1b92dc4',
             lut_words=1, state_words=128, fx3_slot=14, filename='revolver.c', stack_words=11,
             stack_args=args, calls={0x23994: COSINE},
             extra_tables=rate_curve(0x2450C), header=HEADER,
             params=[('Depth', 100, 70), ('Rate', 100, 20), ('Volume', 100, 80),
                     ('Mode', 1, 0), ('Sync', 1, 0)])
    generate('CustomTrem', 50, 50, 0x24C44, 0x247C2,
             '6e07119fcc299292c8a365618034cfff9a322933e08731b1afadc08079c1fdb7',
             lut_words=1, state_words=96, fx3_slot=16, filename='custom_trem.c',
             stack_args=stack_controls('r9', 'r3', 104),
             calls={0x238B2: CLEAR, 0x23C78: SINE, 0x239EC: ARCSINE,
                    0x23E08: 's0 = stock_lfo_tan(s0);',
                    0x23B18: 's0 = stock_lfo_atan(s0);'},
             extra_tables=rate_curve(0x24844), header=HEADER,
             params=[('Depth', 100, 70), ('Rate', 100, 20), ('Volume', 100, 80),
                     ('Color', 100, 50), ('Shape', 3, 0), ('Bias', 100, 50), ('Sync', 1, 0)])
    generate('PitchShift', 53, 53, 0x23DBC, 0x23D48,
             'fc2fbd04b7a83c11d12b5386c40cb49c1343399843c3bdc0e2ce2ca46a8d4fcb',
             lut_words=1, state_words=32, filename='pitch_shift.c',
             stack_words=1, stack_type='uintptr_t',
             calls={0x238B2: CLEAR},
             init_args={'r1, r1, r4': 'r1 = (uint32_t)((int32_t)r1 / (int32_t)r4);'},
             stack_args={'r12, [sp, #0x10]': 'r12 = count;',
                         'r0, [sp, #0x40]': 'r0 = (uintptr_t)on;',
                         'r0, [sp, #0xc]': 'r0 = (uintptr_t)data;',
                         'r0, [sp, #0x10]': 'r0 = count;'},
             extra_tables=[('pitch_curve', 0x245D0, 49)],
             word_tables=[('crossfade_curve', 0x23DCC, 513)],
             params=[('Pitch', 48, 36), ('Volume', 100, 50), ('Position', 100, 0), ('Dry', 100, 0)])
    generate('Helicopter', 49, 49, 0x2451C, 0x24032,
             '746be158a1d40b98b59459d6b064b4e1fb9c72350dc21d6003ee2307f7cce651',
             lut_words=1, state_words=32, fx3_slot=15, filename='helicopter.c',
             stack_args=stack_controls('r7', 'r5', 64), calls={0x2399C: ARCSINE, 0x23AC8: SINE},
             extra_tables=rate_curve(0x2411C), header=HEADER,
             params=[('Depth', 100, 60), ('Rate', 100, 20), ('Sync', 1, 0)])


if __name__ == '__main__':
    regenerate()
