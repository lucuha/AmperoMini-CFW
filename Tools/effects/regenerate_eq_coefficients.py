"""Extract each stock EQ band's static coefficients for supported gain values."""

from hashlib import sha256
import json
import struct

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_S0

from emulate import EffectEmulator
import build_effects as be


def c_float(value):
    return value.hex() + 'f'


# At each pair of addresses, the stock initializer is about to calculate
# 1 + alpha*A and 1 + alpha/A. C can recover both signs from these terms.
VEQ_TERMS = ((0x3D04A, 0x3D07E, 21), (0x3CD66, 0x3CD9A, 21),
             (0x3CF76, 0x3CFAA, 20), (0x3CCA6, 0x3CCDA, 20),
             (0x3CE5E, 0x3CE92, 20))


def binary32(value):
    return struct.unpack('<f', struct.pack('<f', value))[0]


def register_float(machine, index):
    return struct.unpack('<f', struct.pack('<I', machine.reg_read(UC_ARM_REG_S0 + index)))[0]


def extract(filename, expected_digest, count, gain_max, first_band, term_addresses):

    image = (be.STOCK / 'EQ' / filename).read_bytes()
    if sha256(image).hexdigest() != expected_digest:
        raise ValueError(f'{filename} changed. Recheck the coefficient offsets before regenerating.')
    effect = EffectEmulator(image, 'EQ')
    state = effect.region['ram'][0]
    terms = [[0.0, 0.0] for _ in range(count)]

    def capture(machine, address, size, band):
        numerator, _, denominator_register = term_addresses[band]
        if address == numerator:
            terms[band][0] = binary32(register_float(machine, 18) * register_float(machine, 17))
        else:
            terms[band][1] = register_float(machine, denominator_register)

    for band, (numerator, denominator, _) in enumerate(term_addresses):
        for address in (numerator, denominator):
            effect.m.hook_add(UC_HOOK_CODE, capture, band, begin=address, end=address)
    table = [[] for _ in range(count)]
    for gain in range(gain_max + 1):
        knobs = [gain] * count
        effect.init(knobs)
        for band, row in enumerate(table):
            offset = first_band + band * 0x30
            raw = bytes(effect.m.mem_read(state + offset, 24))
            row.append(raw)

        initial_terms = [tuple(pair) for pair in terms]

        # Check the live update path before using a single table for both paths.
        effect.init([(gain + 1) % (gain_max + 1)] * count)
        effect.set_knobs(knobs)
        effect.process([0.0] * 128)
        for band, row in enumerate(table):
            offset = first_band + band * 0x30
            if row[-1] != effect.m.mem_read(state + offset, 24):
                raise ValueError(f'{filename}, band {band}, gain {gain}: live coefficients differ')
        if term_addresses:
            for band, row in enumerate(table):
                raw = row[-1]
                _, center, _, _, feedback, _ = struct.unpack('<6f', raw)
                numerator, denominator = initial_terms[band]
                expanded = struct.pack('<6f', 1.0 + numerator, center, 1.0 - numerator,
                                       1.0 + denominator, center, 1.0 - denominator)
                if center != feedback or raw != expanded:
                    raise ValueError(f'{filename}, band {band}, gain {gain}: terms differ')
                row[-1] = struct.pack('<3f', numerator, denominator, center)
    return image, table


def generate(effect_id, filename, source, digest, bands, gain_max, default, first_band,
             volume_scale=None, term_addresses=(), ui_gain_max=None):
    image, table = extract(filename, digest, len(bands), gain_max, first_band, term_addresses)
    out = be.CUSTOM / effect_id
    rows = [f'/* Stock binary32 coefficients from {filename}. */',
            f'#define EQ_BANDS {len(bands)}u', f'#define EQ_GAIN_MAX {gain_max}u', '']
    if volume_scale is not None:
        gain, = struct.unpack_from('<f', image, volume_scale)
        rows.append(f'static const float stock_volume_scale = {c_float(gain)};')
    coeff_type = 'EqCoefficientTerms' if term_addresses else 'EqCoefficients'
    rows.append(f'static const {coeff_type} stock_coefficients[EQ_BANDS][EQ_GAIN_MAX + 1] = {{')
    for band in table:
        rows.append('    {')
        for coeff in band:
            values = ', '.join(c_float(v) for v in struct.unpack('<3f' if term_addresses else '<6f', coeff))
            rows.append(f'        {{{values}}},')
        rows.append('    },')
    rows.extend(['};', ''])
    (out / 'stock_coefficients.h').write_text('\n'.join(rows), encoding='utf-8')

    params = [{'name': label, 'max': ui_gain_max or gain_max, 'default': default} for label in bands]
    if volume_scale is not None:
        params.append({'name': 'Volume', 'max': 100, 'default': 50})
    meta = {'name': filename[3:-4], 'groups': ['EQ'], 'rewrite_of': f'EQ/{filename}',
            'sources': [source], 'params': params}
    (out / 'effect.json').write_text(json.dumps(meta, indent=2) + '\n', encoding='utf-8')


def generate_parametric():
    filename = '04_ParaEQ.bin'
    image = (be.STOCK / 'EQ' / filename).read_bytes()
    digest = '6cc5fb67fd9b6f51c4cdc56d8d37554705c1203664cabb95be0a6450a86f9da2'
    if sha256(image).hexdigest() != digest:
        raise ValueError(f'{filename} changed. Recheck the coefficient offsets before regenerating.')

    effect = EffectEmulator(image, 'EQ')
    state = effect.region['ram'][0]
    volume, = struct.unpack_from('<f', image, 0x1D1C)
    peaks = []
    shelves = [[], []]

    def capture_peak_gain(machine, address, size, _):
        peaks.append(register_float(machine, 0))

    # Return from the first band's stock powf(10, (gain - 12) / 40).
    effect.m.hook_add(UC_HOOK_CODE, capture_peak_gain, begin=0x3D182, end=0x3D182)
    for gain in range(25):
        controls = [200, 10, gain, 500, 10, 12, 2000, 10, 12, 8100, 10, 12,
                    gain, gain, 127]
        effect.init(controls)
        for index, shelf in enumerate(shelves):
            raw = effect.m.mem_read(state + 0x138 + index * 0x30, 24)
            shelf.append(struct.unpack('<6f', raw))

    lines = [f'/* Stock binary32 coefficients from {filename}. */', '#define EQ_GAIN_MAX 24u',
             f'static const float stock_volume_scale = {c_float(volume)};',
             'static const float stock_peak_amplitude[EQ_GAIN_MAX + 1] = {']
    lines.extend(f'    {c_float(gain)},' for gain in peaks)
    lines.extend(['};', 'static const EqCoefficients stock_shelves[2][EQ_GAIN_MAX + 1] = {'])
    for shelf in shelves:
        lines.append('    {')
        for coeff in shelf:
            lines.append('        {' + ', '.join(c_float(v) for v in coeff) + '},')
        lines.append('    },')
    lines.extend(['};', ''])

    out = be.CUSTOM / 'paraeq_eq'
    (out / 'stock_coefficients.h').write_text('\n'.join(lines), encoding='utf-8')
    params = []
    for index, (freq_max, freq_default) in enumerate(zip((35, 90, 90, 110), (15, 30, 10, 31)), 1):
        params.extend([{'name': f'Band {index}', 'max': freq_max, 'default': freq_default},
                       {'name': f'Q {index}', 'max': 99, 'default': 9},
                       {'name': f'Gain {index}', 'max': 24, 'default': 12}])
    params.extend([{'name': 'Lo Shelf', 'max': 24, 'default': 12},
                   {'name': 'Hi Shelf', 'max': 24, 'default': 12},
                   {'name': 'Volume', 'max': 100, 'default': 50}])
    meta = {'name': 'ParaEQ', 'groups': ['EQ'], 'rewrite_of': f'EQ/{filename}',
            'sources': ['para_eq.c'], 'params': params}
    (out / 'effect.json').write_text(json.dumps(meta, indent=2) + '\n', encoding='utf-8')


if __name__ == '__main__':
    generate('graphiceq_eq', '05_GraphicEQ.bin', 'graphic_eq.c',
             'bc30a603d074380688bd8f98de2579772c9557115c11137c623c24f903816e7c',
             ['31Hz', '63Hz', '125Hz', '250Hz', '500Hz', '1kHz', '2kHz', '4kHz', '8kHz', '16kHz'],
             24, 12, 0x58, volume_scale=0x2100)
    generate('veq_eq', '06_VEQ.bin', 'v_eq.c',
             'ab8495395a9cb663ea8c7f2dffdd7b3ba753e47903f790a748158740f2f417f9',
             ['80Hz', '240Hz', '750Hz', '2.2kHz', '6.6kHz'], 255, 50, 0x28, term_addresses=VEQ_TERMS, ui_gain_max=100)
    generate_parametric()
