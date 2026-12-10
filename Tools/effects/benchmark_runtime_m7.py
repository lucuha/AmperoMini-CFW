"""Compare the common C runtime before/after, by model on Thumb emulator.

Supply the baseline effect_runtime.c from the previous revision. The timing
metric is dynamic instruction count, not device CPU cycles. Counts are
separate for initialization and audio, and sampled outputs must be identical.
"""
import argparse
from concurrent.futures import ProcessPoolExecutor
import json
from pathlib import Path
import struct
import tempfile

import build_effects as be
from check_unicorn_thumb import check
import emulate as em


def measure(entry):
    group, slot, meta, region, knobs, baseline, blocks = entry
    if not knobs and meta["params"]:
        raise ValueError(f"{group}:{slot}: missing defaults")
    traces = []
    counts = []
    sizes = []
    for runtime in (baseline, None):
        with tempfile.TemporaryDirectory() as directory:
            blob = be.compile_custom(meta, group, region, Path(directory), runtime=runtime)
        sizes.append(len(blob))
        effect = em.EffectEmulator(blob, group, {group: region})
        runs = [0]
        effect.m.hook_add(em.uc.UC_HOOK_CODE,
                          lambda *_args: runs.__setitem__(0, runs[0] + 1))
        effect.init(knobs)
        start = runs[0]
        frame = struct.Struct(f"<{em.BLOCK_FLOATS}f")
        output = [frame.pack(*effect.process(samples)) for samples in em.test_signal(blocks)]
        counts.append((start, runs[0] - start))
        traces.append(output)
    if traces[0] != traces[1]:
        raise ValueError(f"{group}:{slot}: non-identical output")
    return dict(group=group, slot=slot, model=meta["name"], old_code=sizes[0], code=sizes[1],
                old_init=counts[0][0], init=counts[1][0],
                old_audio=counts[0][1], audio=counts[1][1])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--baseline-runtime", type=Path, required=True)
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--report", type=Path, required=True)
    parser.add_argument("--blocks", type=int, default=4)
    args = parser.parse_args()
    if args.jobs < 1 or args.blocks < 1 or not args.baseline_runtime.is_file():
        parser.error("valid runtime file and positive jobs/blocks required")
    check()
    metas = {}
    plan = be.plan_slots(metas, prefer_c=True)
    regions = be.memory_map()
    defaults = em.default_knobs()
    tasks = [(group, i, metas[ref], regions[group],
              defaults[group][i] if kind == "rewrite" else [p["default"] for p in metas[ref]["params"]],
              args.baseline_runtime.resolve(), args.blocks)
             for group, slots in plan.items()
             for i, (kind, ref) in enumerate(slots) if kind != "stock"]
    with ProcessPoolExecutor(args.jobs) as executor:
        results = list(executor.map(measure, tasks))
    args.report.write_text(json.dumps(results, indent=2) + "\n", encoding="utf-8")
    for key in ("code", "init", "audio"):
        before = sum(row["old_" + key] for row in results)
        after = sum(row[key] for row in results)
        print(f"{key}: {before:,} -> {after:,}; "
              f"{sum(row[key] < row['old_' + key] for row in results)} smaller/faster, "
              f"{sum(row[key] > row['old_' + key] for row in results)} larger/slower")
    print(f"{len(results)} models, {args.blocks} bit-identical blocks per model")


if __name__ == "__main__":
    main()
