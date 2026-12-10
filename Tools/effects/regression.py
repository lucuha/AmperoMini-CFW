"""Compare every C overlay to stock through a reproducible common smoke scenario.

This reports findings rather than claiming general parity. Model-specific tests
under Tools/tests exercise longer paths and exact behavior in more depth.
"""
import argparse
import concurrent.futures
import json
import math
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

import build_effects as be
from check_unicorn_thumb import check as check_thumb_hooks
import emulate as em
import unicorn


SCENARIO = "stereo-smoke-v1"


def compare_case(case):
    group, slot, entry, model, blocks, strict = case
    result = {"group": group, "slot": slot, "name": entry["name"], "rewrite": model,
              "compared_blocks": 0, "different_blocks": 0, "first_difference": None,
              "max_abs_delta": 0.0, "errors": [], "instrumentation_differences": []}
    def record_error(side, stage, error):
        result["errors"].append({"side": side, "stage": stage, "message": str(error)})

    with tempfile.TemporaryDirectory() as work:
        try:
            regions = be.memory_map()
            meta = be.load_custom(model)
            if meta["rewrite_of"] != entry["file"]:
                raise ValueError("rewrite does not match the stock fixture")
            rewrite = be.compile_custom(meta, group, regions[group], Path(work))
            stock = (be.STOCK / entry["file"]).read_bytes()
            settings = em.default_knobs()[group][slot]
        except (OSError, ValueError, IndexError, be.BuildError) as error:
            record_error("fixture", "prepare", error)
            return result

    metadata_upper = [p["max"] for p in meta["params"]]
    if not settings and metadata_upper:
        record_error("fixture", "prepare", "no stock parameter defaults")
        return result

    def exercise(side, blob, *, guarded=False):
        stage = "init"
        try:
            effect = em.EffectEmulator(blob, group, regions, strict_memory=guarded, collect_stats=False)
            effect.init(settings)
            for n, samples in enumerate(sequence):
                phase = "steady"
                if n == blocks:
                    phase = "live zero controls"
                    effect.set_knobs([0] * len(metadata_upper))
                elif n == blocks + 1:
                    phase = "live metadata upper controls"
                    effect.set_knobs(metadata_upper)
                elif n == blocks + 2 and entry["file"] == "DLY/13_LofiEko.bin":
                    # Stock Trail=1 reads unspecified caller registers. The
                    # corrected contract has a separate hardware-ABI regression
                    # in test_lofi_eko_port.py; compare ordinary bypass here.
                    controls = metadata_upper.copy()
                    controls[next(i for i, knob in enumerate(meta["params"]) if knob["name"] == "Trail")] = 0
                    effect.set_knobs(controls)
                elif n == blocks + 4:
                    phase = "warm reinit"
                    stage = phase
                    for _ in range(2):
                        effect.init(settings, clear_state=False)
                elif n == blocks + 6:
                    phase = "cold reinit"
                    stage = phase
                    effect.init(settings)
                enabled = n != blocks + 2
                stage = f"block {n} ({'bypass' if not enabled else phase})"
                output = effect.process(samples, on=enabled)
                if len(output) != em.BLOCK_FLOATS or not all(math.isfinite(x) for x in output):
                    raise ValueError("invalid length or non-finite audio")
                yield stage, output
        except (ValueError, RuntimeError, unicorn.UcError) as error:
            record_error(f"{side} (guarded)" if guarded else side, stage, error)

    sequence = em.test_signal(blocks + 8, seed=8009)
    sequence[0] = [0.75, -0.25] + [0.0] * (em.BLOCK_FLOATS - 2)
    sequence[1] = [0.03125, -0.03125] * em.FRAMES
    sequence[2] = [1e-8, -1e-8] * em.FRAMES
    sequence[blocks + 3] = [0.999, -0.999] * em.FRAMES
    fmt = struct.Struct(f"<{em.BLOCK_FLOATS}f")
    stock_trace = list(exercise("stock", stock))
    rewrite_trace = list(exercise("rewrite", rewrite))
    if strict:
        # Unicorn memory hooks can themselves affect stock VFP instruction
        # execution. Attribute a guarded/unhooked difference to instrumentation
        # rather than reporting it as a difference between effect implementations.
        for side, blob, plain in (("stock", stock, stock_trace), ("rewrite", rewrite, rewrite_trace)):
            guarded = list(exercise(side, blob, guarded=True))
            first = next((stage for (stage, x), (_, y) in zip(plain, guarded)
                          if fmt.pack(*x) != fmt.pack(*y)), None)
            if first is not None:
                result["instrumentation_differences"].append({"side": side, "first_stage": first})
    for n, ((stage, reference), (_, actual)) in enumerate(zip(stock_trace, rewrite_trace)):
        expected_bytes, actual_bytes = fmt.pack(*reference), fmt.pack(*actual)
        result["compared_blocks"] += 1
        if expected_bytes != actual_bytes:
            result["different_blocks"] += 1
            result["max_abs_delta"] = max(result["max_abs_delta"],
                                          max(abs(a - b) for a, b in zip(reference, actual)))
            if result["first_difference"] is None:
                sample = next(i for i in range(len(reference))
                              if expected_bytes[4 * i:4 * i + 4] != actual_bytes[4 * i:4 * i + 4])
                result["first_difference"] = {"block": n, "stage": stage, "sample": sample,
                                              "stock": reference[sample], "rewrite": actual[sample]}
    return result


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--group", choices=tuple(g for g in be.GROUP_NUM if g != "IR_CAB"))
    p.add_argument("--blocks", type=int, default=24, help="steady-state blocks per model (minimum: 3)")
    p.add_argument("--jobs", type=int, default=2, help="parallel model comparisons")
    p.add_argument("--strict-memory", action="store_true", help="check both stock and C memory accesses")
    p.add_argument("--report", type=Path, required=True, help="write complete JSON results here")
    args = p.parse_args()
    if args.jobs < 1 or args.blocks < 3:
        p.error("--jobs must be positive and --blocks must be at least 3")
    versions = {"python": sys.version.split()[0], "unicorn": unicorn.__version__}
    try:
        if args.strict_memory:
            check_thumb_hooks()
        for name in ("clang", "ld.lld", "llvm-objcopy"):
            lines = subprocess.check_output([be.tool(name), "--version"], text=True).splitlines()
            versions[name] = "\n".join(lines[:2])
        rewrites = be.c_rewrites()
        cases = [(group, slot, entry, rewrites[entry["file"]], args.blocks, args.strict_memory)
                 for group, slot, entry in em.stock_effects(args.group)]
    except (be.BuildError, KeyError, OSError, subprocess.CalledProcessError, RuntimeError, unicorn.UcError) as error:
        p.exit(1, f"regression setup failed: {error}\n")
    def passed(row):
        return not (row["errors"] or row["different_blocks"] or row["instrumentation_differences"])

    results = []
    with concurrent.futures.ProcessPoolExecutor(args.jobs) as pool:
        for row in pool.map(compare_case, cases):
            results.append(row)
            ok = passed(row)
            flags = "; ".join(f"{e['side']}: {e['stage']}: {e['message']}" for e in row["errors"])
            if row["instrumentation_differences"]:
                trace_issues = "; ".join(f"{e['side']}: guarded audio changed from "
                                         f"{e['first_stage']}" for e in row["instrumentation_differences"])
                flags = "; ".join(filter(None, (flags, trace_issues)))
            count = f"{row['different_blocks']}/{row['compared_blocks']} divergent blocks"
            print(f"{row['group']}/{row['slot']:02d} {row['name']}: "
                  + ("bit-identical" if ok else count + (f"; {flags}" if flags else "")), flush=True)
    exact = sum(passed(row) for row in results)
    summary = {"models": len(results), "passed": exact,
               "bit_identical_plain": sum(not row["different_blocks"] and row["compared_blocks"] == args.blocks + 8
                                          for row in results),
               "different": sum(bool(row["different_blocks"]) for row in results),
               "errors": sum(bool(row["errors"]) for row in results),
               "instrumentation_differences": sum(bool(row["instrumentation_differences"]) for row in results)}
    args.report.parent.mkdir(parents=True, exist_ok=True)
    args.report.write_text(json.dumps({"scenario": SCENARIO, "tool_versions": versions,
                                      "strict_memory": args.strict_memory, "steady_blocks": args.blocks,
                                      "summary": summary, "results": results},
                                     indent=2, allow_nan=False) + "\n", encoding="utf-8")
    print(f"{exact}/{len(results)} passed; report: {args.report}")
    return 0 if exact == len(results) else 1


if __name__ == "__main__":
    sys.exit(main())
