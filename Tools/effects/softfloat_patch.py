"""把效果二进制里的软件双精度运算改为 Cortex-M7 的硬件双精度指令。
Replace software double-precision routines in effect binaries with the
Cortex-M7's hardware double-precision FPU.

The stock effects were compiled for a Cortex-M4F, whose FPU has no double
precision, so every double operation calls a library routine of 50-150
integer instructions. The i.MX RT1052's Cortex-M7 has a double-precision FPU.
This tool finds those routines in a binary by running each called function in
the emulator against test vectors (bit-exact match against IEEE-754 results),
then overwrites the start of each one it identified with a short hardware
sequence. Callers are untouched: arguments and results stay in r0-r3, as the
library's soft-float calling convention has them.

A routine is left alone unless every test vector matches bit for bit, and
unless nothing in the binary branches or refers into the bytes being replaced.

usage:
  python Tools/effects/softfloat_patch.py report [--group G] [--write]
        what would change and the estimated speed-up; --write stores the patch
        list in Effects/stock/softfloat_patches.json for build_effects.py
  python Tools/effects/softfloat_patch.py verify GROUP SLOT        compare patched and stock audio output
"""
import argparse
import json
import math
import random
import re
import struct
import sys
from pathlib import Path

import unicorn as uc
from unicorn import arm_const as A

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_effects as be  # noqa: E402
import emulate as em  # noqa: E402
from softfloat_stubs import ALIASES, STUBS, apply_patches, stub_size  # noqa: E402,F401

PATCH_TABLE = be.STOCK / "softfloat_patches.json"

D = struct.Struct("<d")
F = struct.Struct("<f")


def d2w(x):
    return struct.unpack("<II", D.pack(x))


def w2d(lo, hi):
    return D.unpack(struct.pack("<II", lo, hi))[0]


def same(a, b):
    return D.pack(a) == D.pack(b) or (math.isnan(a) and math.isnan(b))


def test_doubles(rng, n):
    special = [0.0, -0.0, 1.0, -1.0, 0.5, 2.0, 1e-300, -1e-300, 1e300, 3.141592653589793,
               1 / 3, 44100.0, 1e-5, 123456.789, -2.5, 7.0]
    values = list(special)
    while len(values) < n:
        values.append(rng.choice((-1, 1)) * (10 ** rng.uniform(-8, 8)) * rng.random())
    return values


def reference_ops(rng):
    """(name, kind, cases): kind tells how arguments and results are passed."""
    xs = test_doubles(rng, 60)
    ys = test_doubles(random.Random(7), 60)[::-1]
    pairs = [(a, b) for a, b in zip(xs, ys)] + [(a, a) for a in xs[:6]]
    nonzero = [(a, b) for a, b in pairs if b != 0 and a != 0]
    ints = [0, 1, -1, 7, -123456, 2 ** 31 - 1, -2 ** 31, 44100]
    uints = [0, 1, 7, 2 ** 32 - 1, 2 ** 31, 44100]
    floats = [F.unpack(F.pack(v))[0] for v in xs if abs(v) < 1e30]
    in_range = [v for v in xs if abs(v) < 2 ** 31 - 1]
    positive = [v for v in xs if 0 <= v < 2 ** 32 - 1]
    return [
        ("dadd", "dd>d", [((a, b), a + b) for a, b in pairs]),
        ("dsub", "dd>d", [((a, b), a - b) for a, b in pairs]),
        ("drsub", "dd>d", [((a, b), b - a) for a, b in pairs]),
        ("dmul", "dd>d", [((a, b), a * b) for a, b in pairs]),
        ("ddiv", "dd>d", [((a, b), a / b) for a, b in nonzero]),
        ("drdiv", "dd>d", [((a, b), b / a) for a, b in nonzero]),
        ("dsqrt", "d>d", [((abs(a),), math.sqrt(abs(a))) for a in xs]),
        ("f2d", "f>d", [((v,), v) for v in floats]),
        ("d2f", "d>f", [((v,), F.unpack(F.pack(v))[0]) for v in xs if abs(v) < 3e38]),
        ("i2d", "i>d", [((v,), float(v)) for v in ints]),
        ("ui2d", "u>d", [((v,), float(v)) for v in uints]),
        ("d2iz", "d>i", [((v,), int(v)) for v in in_range]),
        ("d2uiz", "d>u", [((v,), int(v)) for v in positive]),
        ("cdcmple", "dd>flags", [((a, b), (a == b, not a < b)) for a, b in pairs]),
        ("cdrcmple", "dd>flags", [((a, b), (a == b, not b < a)) for a, b in pairs]),
    ]


class Prober:
    """Calls functions inside one effect binary with chosen register arguments."""

    def __init__(self, emu):
        self.emu = emu

    def machine(self):
        m = uc.Uc(uc.UC_ARCH_ARM, uc.UC_MODE_THUMB)
        m.ctl_set_cpu_model(A.UC_CPU_ARM_MAX)
        m.reg_write(A.UC_ARM_REG_C1_C0_2, m.reg_read(A.UC_ARM_REG_C1_C0_2) | (0xF << 20))
        m.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
        m.mem_map(0x00000000, 0x80000)
        m.mem_map(0x20000000, 0x80000)
        m.mem_map(0x20200000, 0x80000)
        m.mem_map(0x80000000, 32 * 1024 * 1024)
        m.mem_write(self.emu.base, self.emu.blob)
        m.mem_write(em.RETURN_ADDR, b"\xfe\xe7")
        return m

    def call(self, m, fn, regs):
        for reg, val in zip((A.UC_ARM_REG_R0, A.UC_ARM_REG_R1, A.UC_ARM_REG_R2, A.UC_ARM_REG_R3), regs):
            m.reg_write(reg, val & 0xFFFFFFFF)
        m.reg_write(A.UC_ARM_REG_SP, em.STACK_TOP - 0x40)
        m.reg_write(A.UC_ARM_REG_LR, em.RETURN_ADDR | 1)
        m.emu_start(fn | 1, em.RETURN_ADDR, timeout=200_000, count=20_000)
        if m.reg_read(A.UC_ARM_REG_PC) & ~1 != em.RETURN_ADDR:
            raise uc.UcError(uc.UC_ERR_EXCEPTION)
        return [m.reg_read(r) for r in (A.UC_ARM_REG_R0, A.UC_ARM_REG_R1, A.UC_ARM_REG_R2,
                                        A.UC_ARM_REG_R3, A.UC_ARM_REG_CPSR)]

    def matches(self, m, fn, kind, cases):
        args_kind, result_kind = kind.split(">")
        for args, expected in cases:
            regs = []
            for k, v in zip(args_kind, args):
                if k == "d":
                    regs += d2w(v)
                elif k == "f":
                    regs.append(struct.unpack("<I", F.pack(v))[0])
                else:
                    regs.append(v & 0xFFFFFFFF)
            regs += [0x5A5A5A5A] * (4 - len(regs))
            r0, r1, r2, r3, cpsr = self.call(m, fn, regs)
            if result_kind == "d":
                ok = same(w2d(r0, r1), expected)
            elif result_kind == "f":
                got = F.unpack(struct.pack("<I", r0))[0]
                ok = F.pack(got) == F.pack(expected) or (math.isnan(got) and math.isnan(expected))
            elif result_kind == "i":
                ok = struct.unpack("<i", struct.pack("<I", r0))[0] == expected
            elif result_kind == "u":
                ok = r0 == expected
            else:  # flags: Z and C, and r0-r3 preserved
                z, c = bool(cpsr & (1 << 30)), bool(cpsr & (1 << 29))
                ok = (z, c) == expected and [r0, r1, r2, r3] == regs
            if not ok:
                return False
        return True

    def identify(self, fn, ops):
        found = []
        for name, kind, cases in ops:
            try:
                if self.matches(self.machine(), fn, kind, cases):
                    found.append(name)
            except uc.UcError:
                continue
        # dsub and cdcmple tests are a superset-free set, but a routine can still
        # pass two tests (e.g. cdcmple/cdrcmple on equal-only inputs); only accept one.
        return found[0] if len(found) == 1 else None


LINE = re.compile(r"\s+([0-9a-f]+):\s+((?:[0-9a-f]{4} ?)+)\s+\t(\S+)\t?(.*)")


class Code(dict):
    """{address: (size, mnemonic, operands)}, decoded again from any address the
    linear disassembly skipped over (data between functions shifts its alignment)."""

    def __init__(self, emu):
        super().__init__()
        self.emu = emu
        self._add(em_disassembly(emu))

    def _add(self, text, only_from=None):
        for line in text.splitlines():
            m = LINE.match(line)
            if m:
                addr = int(m[1], 16)
                if only_from is None or addr >= only_from:
                    self.setdefault(addr, (2 * len(m[2].split()), m[3], m[4]))

    def norm(self, value):
        return value + self.emu.base if value < self.emu.base else value

    def at(self, addr):
        if addr not in self:
            end = self.emu.base + len(self.emu.blob)
            if not self.emu.base <= addr < end:
                return None
            text = em_disassembly(self.emu, start=addr, stop=min(addr + 64, end))
            fresh = {}
            for line in text.splitlines():
                m = LINE.match(line)
                if m:
                    fresh[int(m[1], 16)] = (2 * len(m[2].split()), m[3], m[4])
            for a, v in fresh.items():
                self[a] = v  # this run starts on a real instruction: trust it over the linear sweep
        return self.get(addr)


def decode(emu):
    return Code(emu)


class Unresolvable(Exception):
    pass


def reachable(code, roots, stubs):
    """Addresses of every instruction that can run from roots once stubs (entry -> size) are in place.

    Raises Unresolvable when control flow cannot be followed (jump tables, indirect branches),
    so callers can refuse to patch rather than guess."""
    seen, work = set(), list(roots)
    while work:
        addr = work.pop()
        if addr in seen or addr in stubs:
            continue  # a stub runs instead and returns to its caller
        insn = code.at(addr)
        if insn is None or insn[1] == "<unknown>":
            raise Unresolvable(f"no instruction at 0x{addr:X}")
        seen.add(addr)
        size, mn, ops = insn
        base_mn = re.sub(r"\.(w|n)$", "", mn)
        target = re.match(r"0x([0-9a-f]+)", ops)
        target = code.norm(int(target[1], 16)) if target else None
        if base_mn in ("tbb", "tbh") or (base_mn.startswith(("bx", "blx", "mov")) and "pc" in ops.split(",")[0]):
            raise Unresolvable(f"indirect jump at 0x{addr:X}")
        if base_mn.startswith(("bx", "blx")) and "lr" not in ops:
            raise Unresolvable(f"indirect branch at 0x{addr:X}")
        if base_mn == "bl":
            work += [target, addr + size]
            continue
        if base_mn in ("b",) and target is not None:
            work.append(target)  # unconditional
            continue
        if re.fullmatch(r"b(eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le)|cbn?z", base_mn) and target is not None:
            work += [target, addr + size]
            continue
        returns = (base_mn == "bx" and "lr" in ops) or (
            base_mn in ("pop", "ldm", "ldmia") and "pc" in ops) or (base_mn == "ldr" and ops.startswith("pc"))
        if returns:
            continue
        if base_mn.startswith(("ldr", "ldm", "pop")) and ops.startswith("pc") or "pc}" in ops and not base_mn.startswith(("push", "stm")):
            work.append(addr + size)  # conditional return inside an IT block
            continue
        work.append(addr + size)
    return seen


def references(code, addrs):
    """Branch targets and pc-relative data addresses used by the given instructions."""
    refs = set()
    for a in addrs:
        _, mn, ops = code.at(a)
        for t in re.findall(r"(?:^|[\s@\[])0x([0-9a-f]+)", ops):
            refs.add(code.norm(int(t, 16)))
    return refs


def safe_patch_set(code, roots, candidates):
    """Largest subset of {entry: name} whose stubs no live code reaches into."""
    chosen = dict(candidates)
    while chosen:
        names = set(chosen.values())
        for a, n in list(chosen.items()):  # aliases need their target patched too
            if n.endswith("@") and ALIASES[n[:-1]][0] not in names:
                del chosen[a]
        if not chosen:
            break
        stubs = {a: stub_size(n) for a, n in chosen.items()}
        try:
            live = reachable(code, roots, stubs)
        except Unresolvable:
            return {}
        refs = references(code, live) | live
        bad = [a for a, size in stubs.items() if any(x in refs for x in range(a + 1, a + size))]
        if not bad:
            return chosen
        for a in bad:
            del chosen[a]
    return chosen


def em_disassembly(emu, start=None, stop=None):
    import subprocess
    import tempfile
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / "blob.bin"
        path.write_bytes(emu.blob)
        elf = Path(tmp) / "blob.elf"
        subprocess.run([be.tool("llvm-objcopy"), "-I", "binary", "-O", "elf32-littlearm",
                        "--rename-section", ".data=.text,alloc,load,code,readonly", str(path), str(elf)],
                       check=True)
        window = [] if start is None else [f"--start-address=0x{start - emu.base:X}", f"--stop-address=0x{stop - emu.base:X}"]  # pre-adjust addresses
        return subprocess.run([be.tool("llvm-objdump"), "-d", "--triple=thumbv7em-none-eabi",
                               "--mattr=+vfp4d16sp,+dsp", f"--adjust-vma=0x{emu.base:X}", *window, str(elf)],
                              capture_output=True, text=True).stdout


def plan_patches(blob, group, regions=None):
    """[(address, op name)] that are safe to replace, for one effect binary."""
    emu = em.EffectEmulator(blob, group, regions, collect_stats=True)
    candidates = sorted(set(emu.functions) - {emu.init_fn & ~1, emu.process_fn & ~1})
    # Only functions free of FPU instructions can be software floating point.
    addrs = sorted(emu.costs)
    probe = []
    for i, start in enumerate(candidates):
        end = candidates[i + 1] if i + 1 < len(candidates) else start + 0x400
        body = [emu.costs[a][2] for a in addrs if start <= a < end]
        if body and not any(op.startswith("v") for op in body):
            probe.append(start)
    prober = Prober(emu)
    ops = reference_ops(random.Random(1))
    identified = {}
    for fn in probe:
        name = prober.identify(fn, ops)
        if name:
            identified[fn] = name
    if "dadd" in identified.values():
        identified = {a: n + "@" if n in ALIASES else n for a, n in identified.items()}
    code = decode(emu)
    chosen = safe_patch_set(code, [emu.init_fn & ~1, emu.process_fn & ~1], identified)
    patches = sorted(chosen.items())
    return patches


def optimize(blob, group, regions=None):
    """The blob with every safe software double routine replaced, and the patch list."""
    patches = plan_patches(blob, group, regions)
    return apply_patches(blob, be.LEGACY_SLOTS[group][1], patches), patches


def compare_audio(original, patched, group, knobs, blocks=40, regions=None):
    """(max abs difference, bit-identical?) between two binaries on the test signal."""
    a = em.EffectEmulator(original, group, regions)
    b = em.EffectEmulator(patched, group, regions)
    a.init(knobs)
    b.init(knobs)
    worst, identical = 0.0, True
    for block in em.test_signal(blocks):
        x, y = a.process(block), b.process(block)
        for p, q in zip(x, y):
            if struct.pack("<f", p) != struct.pack("<f", q):
                identical = False
                worst = max(worst, abs(p - q)) if not (math.isnan(p) or math.isnan(q)) else math.inf
    return worst, identical


def _report_one(job):
    group, slot, entry, blocks = job
    regions = be.memory_map()
    defaults = em.default_knobs()
    blob = (be.STOCK / entry["file"]).read_bytes()
    knobs = defaults[group][slot] if slot < len(defaults[group]) else []
    try:
        patched, patches = optimize(blob, group, regions)
    except Exception as error:  # an effect the emulator cannot run is left alone
        print(f"  {group}[{slot}] skipped: {error}", file=sys.stderr)
        return None
    if not patches:
        return None
    _, before, _, _ = em.measure(blob, group, knobs, blocks, regions=regions)
    _, after, _, _ = em.measure(patched, group, knobs, blocks, regions=regions)
    worst, identical = compare_audio(blob, patched, group, knobs, regions=regions)
    print(f"  {group}[{slot}] {entry['name']}", file=sys.stderr)
    return (before - after, group, slot, entry["name"], before, after, patches, identical, worst)


def report(args):
    import multiprocessing
    jobs = [(g, s, e, args.blocks) for g, s, e in em.stock_effects(args.group)]
    with multiprocessing.Pool(args.jobs or None) as pool:
        rows = [r for r in pool.imap_unordered(_report_one, jobs) if r]
    total_before = sum(r[4] for r in rows)
    total_after = sum(r[5] for r in rows)
    rows.sort(reverse=True)
    print(f"{'group':8} {'slot':>4}  {'effect':18} {'~cycles before':>14} {'after':>9} {'saved':>7}  audio      patched")
    for saved, group, slot, name, before, after, patches, identical, worst in rows:
        ops = ",".join(sorted({n for _, n in patches}))
        audio = "identical" if identical else f"diff {worst:.1e}"
        print(f"{group:8} {slot:>4}  {name:18} {before:>14,.0f} {after:>9,.0f} {100 * saved / before:>6.0f}%  "
              f"{audio:10} {len(patches)} ({ops})")
    if args.write:
        write_patch_table(rows)
    if args.json:
        Path(args.json).write_text(json.dumps([
            {"group": g, "slot": s, "name": n, "before": b, "after": a, "identical": i, "max_diff": w,
             "patches": [[hex(x), y] for x, y in p]} for _, g, s, n, b, a, p, i, w in rows], indent=1))


def write_patch_table(rows):
    """Store the patches whose audio stayed bit-identical, for build_effects.py."""
    import hashlib
    manifest = json.loads((be.STOCK / "manifest.json").read_text(encoding="utf-8"))
    table = {}
    for _, group, slot, name, before, after, patches, identical, _ in sorted(rows, key=lambda r: (r[1], r[2])):
        if not identical:
            continue
        entry = manifest[group][slot]
        blob = (be.STOCK / entry["file"]).read_bytes()
        table[entry["file"]] = {"name": name, "sha256": hashlib.sha256(blob).hexdigest(),
                                "estimated_saving": round(1 - after / before, 3),
                                "patches": [[f"0x{a:05X}", n] for a, n in patches]}
    text = json.dumps(table, indent=1)
    text = re.sub(r'\[\s*("0x[0-9A-F]+"),\s*("[a-z0-9@]+")\s*\]', r"[\1, \2]", text)  # one patch per line
    PATCH_TABLE.write_text(text + "\n", encoding="utf-8")
    print(f"wrote {PATCH_TABLE.relative_to(be.ROOT)}: {len(table)} effects")


def verify(args):
    manifest = json.loads((be.STOCK / "manifest.json").read_text(encoding="utf-8"))
    entry = manifest[args.group][args.slot]
    blob = (be.STOCK / entry["file"]).read_bytes()
    knobs = em.default_knobs()[args.group][args.slot]
    patched, patches = optimize(blob, args.group)
    for addr, name in patches:
        print(f"  0x{addr:05X} -> {name}")
    worst, identical = compare_audio(blob, patched, args.group, knobs, blocks=args.blocks)
    print("audio: " + ("bit-identical" if identical else f"differs, max {worst:.3g}"))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="command", required=True)
    r = sub.add_parser("report")
    r.add_argument("--group", choices=sorted(be.GROUP_NUM))
    r.add_argument("--blocks", type=int, default=12)
    r.add_argument("--json")
    r.add_argument("--jobs", type=int)
    r.add_argument("--write", action="store_true", help=f"store the bit-identical patches in {PATCH_TABLE.name}")
    v = sub.add_parser("verify")
    v.add_argument("group", choices=sorted(be.GROUP_NUM))
    v.add_argument("slot", type=int)
    v.add_argument("--blocks", type=int, default=200)
    args = parser.parse_args()
    {"report": report, "verify": verify}[args.command](args)


if __name__ == "__main__":
    main()
