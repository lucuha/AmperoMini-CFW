"""Compare the compiled C overlay loader against the existing fixed-address C effects."""
import argparse
import concurrent.futures
import ctypes as c
from pathlib import Path
import shutil
import struct
import sys
import subprocess
import tempfile

import build_effects as be
from build_flexible_catalog import compile_entry
from check_unicorn_thumb import check
import emulate as em


DSP = be.ROOT / "MainDSP" / "Audio"
POINTER = c.POINTER(c.c_uint8)
REGION_COUNT = 3
WordArray = c.c_uint32 * REGION_COUNT
DESTINATIONS = (0x81000000, 0x81010000, 0x81100000)


class Fixup(c.Structure):
    _fields_ = [("offset", c.c_uint16), ("region", c.c_uint8)]


class Overlay(c.Structure):
    _fields_ = [("code", POINTER), ("fixups", c.POINTER(Fixup)),
                ("size", WordArray), ("origin", WordArray), ("count", c.c_uint16)]


class Region(c.Structure):
    _fields_ = [("bytes", POINTER), ("address", c.c_uint32), ("capacity", c.c_size_t)]


def compare(task):
    group, slot, meta, region, knobs, blocks, loader = task
    try:
        _, _, footprint, blob, fixups = compile_entry((group, slot, meta, region))
        old_regions = footprint["rom"], footprint["ram"], footprint["sdram"] or (0, 0)
        sizes = WordArray(len(blob), old_regions[1][1], old_regions[2][1])
        origins = WordArray(*(start for start, _ in old_regions))
        code = (c.c_uint8 * len(blob)).from_buffer_copy(blob)
        table = (Fixup * len(fixups))(*(Fixup(*fixup) for fixup in fixups))
        descriptor = Overlay(code, table, sizes, origins, len(fixups))
        buffers = [(c.c_uint8 * n)() for n in sizes]
        dest = (Region * REGION_COUNT)(*(Region(buf, addr, n)
                                         for buf, addr, n in zip(buffers, DESTINATIONS, sizes)))
        lib = c.CDLL(str(loader))
        lib.flex_overlay_load.argtypes = [c.POINTER(Overlay), c.POINTER(Region)]
        if not lib.flex_overlay_load(c.byref(descriptor), dest):
            raise RuntimeError("C loader rejected the generated overlay")
        new_region = dict(zip(("rom", "ram", "sdram"), zip(DESTINATIONS, sizes)))
        if not sizes[2]:
            new_region["sdram"] = None
        moved = em.EffectEmulator(bytes(buffers[0]), group, {group: new_region}, strict_memory=True)
        with tempfile.TemporaryDirectory() as directory:
            original = be.compile_custom(meta, group, region, Path(directory))
        reference = em.EffectEmulator(original, group, {group: region}, strict_memory=True)
        moved.init(knobs)
        reference.init(knobs)
        pack = struct.Struct(f"<{em.BLOCK_FLOATS}f").pack
        for number, block in enumerate(em.test_signal(blocks)):
            if pack(*moved.process(block)) != pack(*reference.process(block)):
                raise ValueError(f"audio mismatch at block {number}")
    except (be.BuildError, OSError, ValueError, RuntimeError, em.uc.UcError) as error:
        return f"{group}:{slot} {meta['name']}: {error}"
    return None


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--group", choices=list(be.GROUP_NUM))
    parser.add_argument("--jobs", type=int, default=2)
    parser.add_argument("--blocks", type=int, default=16)
    args = parser.parse_args()
    if args.jobs < 1 or args.blocks < 3:
        parser.error("expected positive --jobs and at least 3 blocks")
    if not sys.platform.startswith("linux") or not shutil.which("cc"):
        parser.error("requires a Linux C compiler")
    check()
    metadata = {}
    catalog = be.plan_slots(metadata, prefer_c=True)
    regions = be.memory_map()
    knobs = em.default_knobs()
    with tempfile.TemporaryDirectory() as directory:
        loader = Path(directory) / "loader.so"
        subprocess.run(["cc", "-shared", "-fPIC", "-std=c11", "-Wall", "-Wextra", "-Werror",
                        str(DSP / "flexible_overlay.c"), "-o", str(loader)], check=True)
        tasks = [(g, i, metadata[ref], regions[g],
                  knobs[g][i] if kind == "rewrite" else [x["default"] for x in metadata[ref]["params"]],
                  args.blocks, loader)
                 for g, slots in catalog.items() if not args.group or g == args.group
                 for i, (kind, ref) in enumerate(slots) if kind != "stock"]
        if not tasks:
            parser.error("no supported C models selected")
        with concurrent.futures.ProcessPoolExecutor(max_workers=args.jobs) as pool:
            failures = [msg for msg in pool.map(compare, tasks) if msg]
    for msg in failures:
        print(msg)
    print(f"{len(tasks) - len(failures)}/{len(tasks)} models matched at {args.blocks} blocks per model")
    return bool(failures)


if __name__ == "__main__":
    raise SystemExit(main())
