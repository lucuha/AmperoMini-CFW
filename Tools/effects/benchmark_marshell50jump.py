"""Compile the experimental C effect and compare emulator estimates with stock.

Run: python Tools/effects/benchmark_marshell50jump.py [--blocks 20]
This never edits selection.json or generated firmware sources.
"""
import argparse
import json
from pathlib import Path
import tempfile

import build_effects as be
import emulate as em


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--blocks', type=int, default=20)
    args = parser.parse_args()
    if args.blocks <= 0:
        parser.error('--blocks must be positive')
    with tempfile.TemporaryDirectory() as tmp:
        custom = be.compile_custom(be.load_custom('marshell50jump'), 'AMP',
                                   be.memory_map()['AMP'], Path(tmp))
        stock = (be.STOCK / 'AMP/19_Marshell50Jump.bin').read_bytes()
        knobs = em.default_knobs()['AMP'][19]
        results = {}
        for name, blob in [('stock', stock), ('c_transcription', custom)]:
            ins, cycles, _, _ = em.measure(blob, 'AMP', knobs, args.blocks)
            results[name] = {'instructions_per_block': ins,
                             'estimated_cycles_per_block': cycles,
                             'estimated_cpu_percent': 100 * cycles / em.BLOCK_BUDGET,
                             'blob_bytes': len(blob)}
        reduction = 1 - (results['c_transcription']['estimated_cycles_per_block'] /
                         results['stock']['estimated_cycles_per_block'])
        print(json.dumps({'blocks': args.blocks, 'warmup_blocks': 4, 'knobs': knobs,
                          'results': results, 'estimated_reduction_percent': reduction * 100,
                          'meets_30_percent_gate': reduction >= .30,
                          'note': 'Instruction-cost estimate; not hardware timing.'}, indent=2))


if __name__ == '__main__':
    main()
