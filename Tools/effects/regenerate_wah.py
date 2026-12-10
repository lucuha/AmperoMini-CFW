"""Extract the stock wah control curves and write the slot metadata."""

from hashlib import sha256
from pathlib import Path
import json
import struct
from control_curves import crier_header


EFFECTS = Path(__file__).resolve().parents[2] / 'Effects'
CRIER_BINS = {
    'FX1': (9, '22162570b2a41b7bf0aec78f0a21a57f1b9f49a6b9538521af6c826aa83fa96a'),
    'FX2_DRV': (25, 'c089607cf479a30ce6cb99013dc15ea803ddb8843b7774f2788f9730f3fe0583'),
    'FX3_MOD': (20, '16e6bfbd07265be887c828a8ffaa39b026dc57b492ed9b6e0ad51d615d14f84f'),
}

TOUCHER_BINS = {
    'FX1': (8, '5a2ff86d6eac8e2f79788f7f78e96d2f5b6f02c10f116b3db68441a8f80c6cc6'),
    'FX2_DRV': (24, '2c8e06e98ad3a3fdc8084894ba6efd3321da0368e67eb5edce8e9df24360a230'),
    'FX3_MOD': (19, 'dc5b18f7087632afcb37c43dbf9154118a408cca0356811aa80f4533bade43f5'),
}


PEDAL_WAH_BINS = {
    'VoxyWah': {
        'FX1': (10, '38f2d6cac2ad7fbe45cecd8c7dbb2bb6455e93780ed65029218453e1d1e47e29'),
        'FX2_DRV': (26, '6324f9f2d18bcd19b3d11feb7844fd19d073ebf82065d8a67167ae4c9b134208'),
    },
    'CryWah': {
        'FX1': (11, '645ba47a95c465fbaf4a4ebf2afb2aca7792f6399d1ae622cbbe228b5a3e8153'),
        'FX2_DRV': (27, '3331089e54fcb96b9fcad4cb9eef91f01cd874cf4c672d1f1faeea16aa35adfb'),
    },
    'BassPress': {
        'FX1': (12, '59daf39a843bea1c559c6c29d36b6b909379a949aac711e7e8c4893044828118'),
        'FX2_DRV': (28, 'db09e10aa65a5f0f8f7c37490f84c1776d02418f84839a40d2786b298281f20e'),
    },
}


def write_metadata(name, bins, controls):
    source = f'{name.lower()}_fx1'
    filename = f'{name.lower()}.c'
    images = {}
    for group, (slot, digest) in bins.items():
        relative = f'{group}/{slot:02d}_{name}.bin'
        binary = (EFFECTS / 'stock' / relative).read_bytes()
        if sha256(binary).hexdigest() != digest:
            raise ValueError(f'Unexpected stock image for {relative}')
        directory = EFFECTS / 'custom' / f'{name.lower()}_{group.lower()}'
        directory.mkdir(parents=True, exist_ok=True)
        meta = {
            'name': name, 'groups': [group],
            'sources': [filename if directory.name == source else f'../{source}/{filename}'],
            'rewrite_of': relative,
            'params': [dict(name=label, max=maximum, default=default)
                       for label, maximum, default in controls],
        }
        (directory / 'effect.json').write_text(json.dumps(meta, indent=2) + '\n')
        images[relative] = binary
    return images


def regenerate():
    controls = [
        ('Depth', 100, 50), ('Rate', 100, 30), ('Volume', 100, 50), ('Low', 100, 25),
        ('Q', 100, 70), ('High', 100, 60), ('Sync', 1, 0),
    ]
    rate_curve = None
    for relative, binary in write_metadata('Crier', CRIER_BINS, controls).items():
        curve = struct.unpack_from('<256f', binary, 0x100c)
        if rate_curve is None:
            rate_curve = curve
        elif curve != rate_curve:
            raise ValueError(f'Rate curve differs in {relative}')

    (EFFECTS / 'custom' / 'crier_fx1' / 'rate_curve.h').write_text(
        crier_header(rate_curve), encoding='utf-8')

    controls = [
        ('Sens', 100, 50), ('Range', 100, 80), ('Q', 100, 50), ('Mix', 100, 100), ('Mode', 1, 0),
    ]
    write_metadata('Toucher', TOUCHER_BINS, controls)

    controls = [('Range', 100, 50), ('Q', 100, 50), ('Volume', 100, 50)]
    for name, bins in PEDAL_WAH_BINS.items():
        write_metadata(name, bins, controls)


if __name__ == '__main__':
    regenerate()
