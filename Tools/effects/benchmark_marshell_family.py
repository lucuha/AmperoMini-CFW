"""Compile the Marshell 45/50 family ports and compare emulator estimates with stock.

Run: python Tools/effects/benchmark_marshell_family.py [--blocks 20]
This never edits selection.json or generated firmware sources.
"""
import argparse
import json
from pathlib import Path
import tempfile

import build_effects as be
import emulate as em

FOLDER = {
    14: 'Marshell45',
    15: 'Marshell45Plus',
    16: 'Marshell45Jump',
    17: 'Marshell50',
    18: 'Marshell50Plus',
}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--blocks', type=int, default=20)
    args = parser.parse_args()
    if args.blocks <= 0:
        parser.error('--blocks must be positive')
    defaults = em.default_knobs()['AMP']
    report = {}
    with tempfile.TemporaryDirectory() as tmp:
        memory = be.memory_map()['AMP']
        for slot, name in FOLDER.items():
            custom = be.compile_custom(be.load_custom(f'{name.lower()}_amp'), 'AMP', memory, Path(tmp))
            stock = (be.STOCK / 'AMP' / f'{slot}_{name}.bin').read_bytes()
            knobs = defaults[slot]
            results = {}
            for label, blob in [('stock', stock), ('ring_buffer', custom)]:
                ins, cycles, _, _ = em.measure(blob, 'AMP', knobs, args.blocks)
                results[label] = {'instructions_per_block': ins,
                                  'estimated_cycles_per_block': cycles,
                                  'estimated_cpu_percent': 100 * cycles / em.BLOCK_BUDGET,
                                  'blob_bytes': len(blob)}
            reduction = 1 - results['ring_buffer']['estimated_cycles_per_block'] / \
                results['stock']['estimated_cycles_per_block']
            report[f'{slot}_{name}'] = {'knobs': knobs, 'results': results,
                                        'estimated_reduction_percent': reduction * 100}
    print(json.dumps({'blocks': args.blocks, 'warmup_blocks': 4, 'models': report,
                      'note': 'Instruction-cost estimate; not hardware timing.'}, indent=2))


if __name__ == '__main__':
    main()