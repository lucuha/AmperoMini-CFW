"""Exercise up to nine independently linked C effects in one emulated DSP.

This is a host-only prototype. Its SDRAM addresses are deliberately not a
firmware allocation; the running firmware uses part of this space for looper
audio. Do not link or flash the scratch overlays into a firmware image.
"""
import argparse
import math
from pathlib import Path
import tempfile

import build_effects as be
from check_unicorn_thumb import check as check_thumb_hooks
import emulate as em


SLOT_COUNT = 9
ARENA_START = 0x80000000
ARENA_LIMIT = 0x82000000
ALIGNMENT = 32
CONTROL_CELLS = (
    (em.KNOB_ADDR, em.PARAM_BYTES), (em.EXT_ADDR, em.PARAM_BYTES),
    (em.TAP_ADDR, 2), (em.BYPASS_ADDR, 1), (em.SWITCH_ADDR, 1),
)


def layout(groups, legacy):
    """Allocate disjoint code, state and history for the supplied slot groups."""
    if not 1 <= len(groups) <= SLOT_COUNT:
        raise ValueError("a chain must have 1 to 9 slots")
    unknown = set(groups) - legacy.keys()
    if unknown:
        raise ValueError(f"unknown effect categories: {sorted(unknown)}")
    cursor = ARENA_START

    def allocate(size):
        nonlocal cursor
        start = (cursor + ALIGNMENT - 1) & -ALIGNMENT
        cursor = start + size
        if cursor > ARENA_LIMIT:
            raise ValueError("chain exceeds the emulator's SDRAM budget")
        return start, size

    result = []
    for group in groups:
        original = legacy[group]
        result.append({
            "rom": allocate(original["rom"][1]),
            "ram": allocate(original["ram"][1]),
            "sdram": allocate(original["sdram"][1]) if original["sdram"] else None,
        })
    return result


def build_chain(models, work, legacy=None):
    """Resolve GROUP:index selectors and build only C models (no legacy overlays)."""
    models = tuple(models)
    if not 1 <= len(models) <= SLOT_COUNT:
        raise ValueError("a chain must have 1 to 9 slots")
    metadata = {}
    catalog = be.plan_slots(metadata, prefer_c=True)
    defaults = em.default_knobs()
    resolved = []
    for selector in models:
        group, sep, index = selector.partition(":")
        if not sep or group not in catalog or not index.isascii() or not index.isdecimal():
            raise ValueError(f"{selector!r}: expected GROUP:index (for example, DLY:7)")
        slot = int(index)
        if slot >= len(catalog[group]):
            raise ValueError(f"{selector!r}: model index out of range")
        kind, ref = catalog[group][slot]
        if kind == "stock":
            raise ValueError(f"{selector!r}: this prototype supports C effects only, not CAB or SoundClone")
        meta = metadata[ref]
        if group not in meta["groups"]:
            raise ValueError(f"{selector!r}: no C implementation for {group}")
        knobs = defaults[group][slot] if kind == "rewrite" else [p["default"] for p in meta["params"]]
        resolved.append((group, meta, knobs))

    regions = layout([r[0] for r in resolved], legacy or be.memory_map())
    compiled = []
    for slot, (region, (group, meta, knobs)) in enumerate(zip(regions, resolved)):
        directory = work / str(slot)
        directory.mkdir()
        blob = be.compile_custom(meta, group, region, directory)
        compiled.append((group, region, blob, knobs))
    return compiled


class Chain:
    """Run independently compiled overlays with private state and controls."""

    def __init__(self, compiled):
        self.cpu = em.EffectEmulator.create_cpu()
        self.effects = []
        self.controls = []
        self.enabled = []
        for group, region, blob, knobs in compiled:
            effect = em.EffectEmulator(blob, group, {group: region},
                                       cpu=self.cpu, strict_memory=True)
            self.effects.append(effect)
            self.controls.append(None)
            self.enabled.append(True)
            self.reset(len(self.effects) - 1, knobs)

    def _restore(self, index):
        for (address, _), value in zip(CONTROL_CELLS, self.controls[index]):
            self.cpu.mem_write(address, value)

    def _save(self, index):
        self.controls[index] = [bytes(self.cpu.mem_read(a, n)) for a, n in CONTROL_CELLS]

    def reset(self, index, knobs):
        effect = self.effects[index]
        history = effect.region["sdram"]
        if history:
            self.cpu.mem_write(history[0], bytes(history[1]))
        effect.init(knobs)
        self._save(index)

    def update_knobs(self, index, knobs):
        self._restore(index)
        self.effects[index].set_knobs(knobs)
        self._save(index)

    def process(self, samples):
        for index, effect in enumerate(self.effects):
            self._restore(index)
            samples = effect.process(samples, on=self.enabled[index])
            self._save(index)
        return samples


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("models", nargs="+", help="ordered selectors, such as DLY:7 EQ:0 DLY:7")
    parser.add_argument("--blocks", type=int, default=64)
    args = parser.parse_args()
    if args.blocks < 1:
        parser.error("--blocks must be positive")
    try:
        check_thumb_hooks()
        with tempfile.TemporaryDirectory() as directory:
            compiled = build_chain(args.models, Path(directory))
        chain = Chain(compiled)
        for samples in em.test_signal(args.blocks):
            if not all(math.isfinite(x) for x in chain.process(samples)):
                raise ValueError("chain produced non-finite audio")
    except (be.BuildError, OSError, RuntimeError, ValueError, em.uc.UcError) as error:
        parser.exit(1, f"flexible chain: {error}\n")
    for index, (model, (_, region, blob, _)) in enumerate(zip(args.models, compiled), start=1):
        history = region["sdram"]
        state, length = region["ram"]
        print(f"{index}: {model} code=0x{region['rom'][0]:08x}/{len(blob)} "
              f"state=0x{state:08x}/{length} "
              + (f"history=0x{history[0]:08x}/{history[1]}" if history else "history=none"))
    print(f"{len(compiled)} slots × {args.blocks} blocks checked with memory guards")


if __name__ == "__main__":
    main()
