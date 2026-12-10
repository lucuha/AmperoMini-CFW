"""在 Unicorn 模拟器中运行效果二进制，用于比较输出和估算 CPU 负载。
Run effect binaries in the Unicorn emulator to compare outputs and estimate CPU load.

The emulator runs the real stock (or custom) machine code at its slot address,
with its state RAM, as the DSP would. It is not cycle accurate: cycle figures
are an estimate from a per-instruction cost table for the Cortex-M7, good for
ranking effects and comparing versions of one effect, not for absolute load.

usage:
  python Tools/effects/emulate.py rank [--blocks N] [--group G]   cost of every stock effect
  python Tools/effects/emulate.py profile GROUP SLOT               hottest code of one effect
needs: pip install unicorn
"""
import argparse
import bisect
import json
import math
import re
import struct
import subprocess
import sys
import tempfile
from collections import Counter
from pathlib import Path

import unicorn as uc
from unicorn import arm_const as A

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_effects as be  # noqa: E402

DEFAULTS_C = be.ROOT / "MainMCU/Audio/effect_parameter_defaults.c"
DEFAULT_TABLE_ORDER = ["FX1", "FX2_DRV", "AMP", "NR", "IR_CAB", "EQ", "FX3_MOD", "DLY", "REVB"]

FRAMES = 64                      # stereo frames per block (AUDIO_FRAME_LEN / 2)
BLOCK_FLOATS = FRAMES * 2
CPU_HZ = 600_000_000
BLOCK_BUDGET = CPU_HZ * FRAMES / 44100   # cycles available per block

# Scratch memory the firmware would own: stack, audio buffer, knob and tap-tempo cells.
STACK_TOP = 0x20001000           # MainDSP/Project/Memory/memory_layout.h
STACK_SIZE = 0x0800             # The 2 KiB below STACK_RAM are heap, not stack.
IO_BASE = 0x20200000             # OCRAM
DATA_ADDR = IO_BASE
KNOB_ADDR = IO_BASE + 0x1000
EXT_ADDR = IO_BASE + 0x1100
TAP_ADDR = IO_BASE + 0x1200
BYPASS_ADDR = IO_BASE + 0x1210
SWITCH_ADDR = IO_BASE + 0x1214
PARAM_BYTES = 2 * 15            # ALGOR_PARA_NUM uint16_t values per argument
AUDIO_CAPACITY = KNOB_ADDR - DATA_ADDR
RETURN_ADDR = IO_BASE + 0x2000   # a `b .` the effect returns to

# Rough Cortex-M7 issue costs in cycles. The M7 dual-issues some pairs; this
# ignores that, so totals run high but stay comparable between effects.
COST = {"vdiv": 14, "vsqrt": 14, "sdiv": 6, "udiv": 6, "bl": 2, "blx": 2, "bx": 2,
        "pop": 2, "push": 2, "vpush": 2, "vpop": 2, "ldm": 2, "stm": 2, "vldm": 2, "vstm": 2}


def default_knobs():
    """{group: [[values for each slot]]} from effect_parameter_defaults.c."""
    text = DEFAULTS_C.read_text(encoding="utf-8", errors="replace")

    def knob_value(field):
        # Delay defaults are expressed as displayed milliseconds minus the UI offset.
        value, _, offset = field.partition("-")
        return int(value.strip(), 0) - int(offset.strip() or "0", 0)

    arrays = {m[1]: [knob_value(field) for field in m[2].split(",") if field.strip()]
              for m in re.finditer(r"const uint16_t (\w+)\[\]\s*=\s*\{([^}]*)\}", text)}
    tables = {}
    for m in re.finditer(r"const uint16_t\s*\*\s*const\s+(\w+)\[\]\s*=\s*\{([^}]*)\}", text):
        tables[m[1]] = [arrays.get(n.strip(), []) for n in m[2].split(",") if n.strip()]
    outer = re.search(r"ParaDefaultValue\[MAX_ALGOR_NUM\]\s*=\s*\{([^}]*)\}", text)[1]
    names = [n.strip() for n in outer.split(",") if n.strip()]
    return {group: tables.get(name, []) for group, name in zip(DEFAULT_TABLE_ORDER, names)}


def instruction_costs(blob, base):
    """{address: (size, cycles)} for every instruction llvm-objdump decodes in the blob."""
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / "blob.bin"
        path.write_bytes(blob)
        elf = Path(tmp) / "blob.elf"
        subprocess.run([be.tool("llvm-objcopy"), "-I", "binary", "-O", "elf32-littlearm",
                        "--rename-section", ".data=.text,alloc,load,code,readonly", str(path), str(elf)],
                       check=True)
        # Decode the double-precision instructions emitted for the RT1052 as well as stock FPv4-SP.
        text = subprocess.run([be.tool("llvm-objdump"), "-d", "--triple=thumbv7em-none-eabi",
                               "--mattr=+fp-armv8,+dsp", f"--adjust-vma=0x{base:X}", str(elf)],
                              capture_output=True, text=True).stdout
    table, targets = {}, set()
    for line in text.splitlines():
        m = re.match(r"\s+([0-9a-f]+):\s+((?:[0-9a-f]{4} ?)+)\s+\t(\S+)\t?(.*)", line)
        if m:
            size = 2 * len(m[2].split())
            op = re.sub(r"(\.w|\.n)$", "", m[3]).split(".")[0]
            op = re.sub(r"(eq|ne|cs|cc|mi|pl|vs|vc|hi|ls|ge|lt|gt|le)$", "", op) if op not in COST else op
            cycles = COST.get(op, 1)
            if m[3].endswith(".f64"):  # M7 double precision: divide/sqrt ~30 cycles, the rest ~2
                cycles = 30 if op in ("vdiv", "vsqrt") else 2
            table[int(m[1], 16)] = (size, cycles, m[3])
            if m[3] in ("bl", "b.w", "b") and (t := re.match(r"0x([0-9a-f]+)", m[4])):
                targets.add(int(t[1], 16))
    return table, targets


# Integer instructions that make up software floating point: 64-bit carries,
# exponent tests and normalisation. A function full of these and free of VFP
# instructions is a soft-float (mostly double precision) library routine.
SOFT_FLOAT_OPS = re.compile(r"^(teq|adcs|sbcs|sbc|adc|umull|umlal|clz|orrs|lsls|lsrs)")


def soft_float_functions(costs, entries):
    """Start addresses of functions that look like software floating point."""
    starts = sorted(entries)
    found = set()
    addrs = sorted(costs)
    for i, start in enumerate(starts):
        end = starts[i + 1] if i + 1 < len(starts) else addrs[-1] + 1
        lo = bisect.bisect_left(addrs, start)
        hi = bisect.bisect_left(addrs, end)
        ops = [costs[a][2] for a in addrs[lo:hi]]
        if not ops or any(op.startswith("v") for op in ops):
            continue
        if sum(bool(SOFT_FLOAT_OPS.match(op)) for op in ops) >= max(4, len(ops) // 6) and \
                any(op.startswith(("teq", "adc", "sbc")) for op in ops):
            found.add(start)
    return found


class EffectEmulator:
    @staticmethod
    def create_cpu():
        # Unicorn's Cortex-M7 model lacks double-precision VFP. Use an
        # AArch32 core with the FPU switched on; this is not a timing model.
        cpu = uc.Uc(uc.UC_ARCH_ARM, uc.UC_MODE_THUMB)
        cpu.ctl_set_cpu_model(A.UC_CPU_ARM_MAX)
        cpu.reg_write(A.UC_ARM_REG_C1_C0_2, cpu.reg_read(A.UC_ARM_REG_C1_C0_2) | (0xF << 20))
        cpu.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
        for base, size in ((0, 0x80000), (0x20000000, 0x80000),
                           (0x20200000, 0x80000), (0x80000000, 32 * 1024 * 1024)):
            cpu.mem_map(base, size)
        cpu.mem_write(RETURN_ADDR, b"\xfe\xe7")   # b .
        return cpu

    def __init__(self, blob, group, regions=None, *, strict_memory=False,
                 collect_stats=False, cpu=None):
        regions = regions or be.memory_map()
        self.group = group
        self.region = regions[group]
        self.base = self.region["rom"][0]
        self.blob = blob
        _name, self.init_fn, self.process_fn, _magic, _next = struct.unpack_from("<5I", blob)
        # A shared CPU makes two effects use the same physical memory map.
        # Calls are serialized; callers sharing a CPU must set control cells
        # as needed between calls. Code and effect state must not overlap.
        self.m = m = cpu if cpu is not None else self.create_cpu()
        m.mem_write(self.base, blob)
        self._audio_bytes = 0
        self._memory_violation = None
        self._active = False
        if strict_memory:
            self._mapped = tuple((start, end + 1) for start, end, _ in m.mem_regions())
            ranges = (self.region["ram"], (STACK_TOP - STACK_SIZE, STACK_SIZE),
                      (KNOB_ADDR, PARAM_BYTES), (EXT_ADDR, PARAM_BYTES),
                      (TAP_ADDR, 2), (BYPASS_ADDR, 1), (SWITCH_ADDR, 1))
            self._read_ranges = self._bounds((*ranges, (self.base, len(blob))))
            self._write_ranges = self._bounds(ranges)
            m.hook_add(uc.UC_HOOK_MEM_READ | uc.UC_HOOK_MEM_WRITE, self._check_memory)
            m.hook_add(uc.UC_HOOK_MEM_INVALID, self._check_invalid_memory)
            # A Thumb instruction may straddle the last two bytes.
            if self.base:
                m.hook_add(uc.UC_HOOK_CODE, self._check_code, begin=0, end=self.base - 1)
            m.hook_add(uc.UC_HOOK_CODE, self._check_code,
                       begin=self.base + len(blob) - 2, end=0xffffffff)
        self.block_hits = Counter()
        self.costs = None
        if collect_stats:
            self.costs, targets = instruction_costs(blob, self.base)
            self.functions = sorted(targets | {self.init_fn & ~1, self.process_fn & ~1})
            self.soft_float = soft_float_functions(self.costs, self.functions)
            m.hook_add(uc.UC_HOOK_BLOCK, self._count_block)

    def _count_block(self, _cpu, address, size, _data):
        if self._active:
            self.block_hits[address, size] += 1

    def _bounds(self, ranges):
        if self.region.get("sdram"):
            ranges = (*ranges, self.region["sdram"])
        return tuple((start, start + size) for start, size in ranges)

    def _report(self, m, description):
        if self._memory_violation is None:
            self._memory_violation = f"{self.group}: {description}, PC=0x{m.reg_read(A.UC_ARM_REG_PC):08x}"
        m.emu_stop()

    def _check_memory(self, m, access, address, size, _value, _user_data):
        """Optional slot-level guard; host-side setup writes are not hooked."""
        if not self._active:
            return
        writing = access == uc.UC_MEM_WRITE
        end = address + size
        if DATA_ADDR <= address and end <= DATA_ADDR + self._audio_bytes:
            return
        # Treat control cells as shared mutable I/O, as used by stock effects.
        for start, limit in self._write_ranges if writing else self._read_ranges:
            if start <= address and end <= limit:
                return
        # Unicorn may report READ before READ_UNMAPPED. Let the invalid
        # access hook classify it instead of hiding the better diagnostic.
        if not any(start <= address and end <= limit for start, limit in self._mapped):
            return
        self._report(m, f"{'write' if writing else 'read'} outside slot "
                        f"at 0x{address:08x} ({size} bytes)")

    def _check_invalid_memory(self, m, access, address, size, _value, _user_data):
        if not self._active:
            return False
        operation = {
            uc.UC_MEM_READ_UNMAPPED: "read", uc.UC_MEM_READ_PROT: "read",
            uc.UC_MEM_WRITE_UNMAPPED: "write", uc.UC_MEM_WRITE_PROT: "write",
            uc.UC_MEM_FETCH_UNMAPPED: "fetch", uc.UC_MEM_FETCH_PROT: "fetch",
        }[access]
        kind = "unmapped" if access in (uc.UC_MEM_READ_UNMAPPED, uc.UC_MEM_WRITE_UNMAPPED,
                                       uc.UC_MEM_FETCH_UNMAPPED) else "protected"
        self._report(m, f"{operation} from {kind} memory at 0x{address:08x} ({size} bytes)")
        return False

    def _check_code(self, m, address, size, _user_data):
        if self._active and (address < self.base or address + size > self.base + len(self.blob)):
            self._report(m, f"execution outside slot at 0x{address:08x}")

    def _call(self, fn, args, stack_args=(), *, timeout_us=20_000_000):
        m = self.m
        sp = STACK_TOP - 0x40
        m.mem_write(sp, b"".join(struct.pack("<I", a) for a in stack_args))
        for reg, val in zip((A.UC_ARM_REG_R0, A.UC_ARM_REG_R1, A.UC_ARM_REG_R2, A.UC_ARM_REG_R3), args):
            m.reg_write(reg, val)
        m.reg_write(A.UC_ARM_REG_SP, sp)
        m.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR | 1)
        self._memory_violation = None
        self._active = True
        try:
            m.emu_start(fn | 1, RETURN_ADDR, timeout=timeout_us)
        except uc.UcError as exc:
            if self._memory_violation:
                raise RuntimeError(self._memory_violation) from exc
            raise
        finally:
            self._active = False
        if self._memory_violation:
            raise RuntimeError(self._memory_violation)
        if (m.reg_read(A.UC_ARM_REG_PC) & ~1) != RETURN_ADDR:
            raise RuntimeError(f"{self.group}: effect did not return (timeout or unexpected stop)")

    def init(self, knobs, tap_ms=500, *, clear_state=True):
        m = self.m
        ram, ram_size = self.region["ram"]
        if clear_state:
            m.mem_write(ram, bytes(ram_size))   # AlgorBinCopy clears the state RAM
        self._audio_bytes = 0
        self.set_knobs(knobs)
        m.mem_write(TAP_ADDR, struct.pack("<H", tap_ms))
        m.mem_write(EXT_ADDR, bytes(PARAM_BYTES))
        m.mem_write(BYPASS_ADDR, b"\0")
        m.mem_write(SWITCH_ADDR, b"\1")
        self._call(self.init_fn, (KNOB_ADDR, TAP_ADDR))

    def set_knobs(self, knobs):
        values = list(knobs)[:be_param_count()] + [0] * (be_param_count() - len(knobs))
        self.m.mem_write(KNOB_ADDR, struct.pack(f"<{len(values)}H", *values))

    def process(self, samples, on=True, *, allow_empty=False):
        """Process interleaved L/R floats and return a new list.

        Firmware passes a nonempty stereo block. Boundary tests may opt into
        executing the real effect entry with length zero, not a Python no-op.
        The strict guard then permits no audio-buffer reads or writes.
        """
        n = len(samples)
        if n % 2 or n * 4 > AUDIO_CAPACITY or (not n and not allow_empty):
            raise ValueError("audio block must contain an even, nonzero number of floats within the scratch buffer")
        m = self.m
        m.mem_write(SWITCH_ADDR, b"\1" if on else b"\0")
        fmt = f"<{n}f"
        if n:
            m.mem_write(DATA_ADDR, struct.pack(fmt, *samples))
        self._audio_bytes = 4 * n
        try:
            self._call(self.process_fn, (DATA_ADDR, n, KNOB_ADDR, BYPASS_ADDR),
                       (SWITCH_ADDR, TAP_ADDR, EXT_ADDR))
            return list(struct.unpack(fmt, m.mem_read(DATA_ADDR, 4 * n))) if n else []
        finally:
            self._audio_bytes = 0

    def reset_counters(self):
        self.block_hits.clear()

    def function_of(self, addr):
        i = bisect.bisect_right(self.functions, addr) - 1
        return self.functions[i] if i >= 0 else None

    def soft_float_share(self, per_addr):
        total = sum(per_addr.values()) or 1
        return sum(c for a, c in per_addr.items() if self.function_of(a) in self.soft_float) / total

    def cost(self):
        """(instructions, estimated cycles, {address: cycles}) since the last reset."""
        if self.costs is None:
            raise RuntimeError("instruction statistics are disabled")
        instructions = cycles = 0
        per_addr = Counter()
        for (addr, size), hits in self.block_hits.items():
            a = addr
            while a < addr + size:
                isize, cyc, _ = self.costs.get(a, (2, 1, "?"))
                instructions += hits
                cycles += hits * cyc
                per_addr[a] += hits * cyc
                a += isize
        return instructions, cycles, per_addr


def be_param_count():
    return 15  # ALGOR_PARA_NUM


def test_signal(blocks, seed=1):
    """Guitar-like test input: decaying plucked partials plus a little noise, -12 dBFS peak."""
    out, state = [], seed
    for n in range(blocks * FRAMES):
        t = n / 44100.0
        env = math.exp(-3.0 * (t % 0.5))
        x = sum(math.sin(2 * math.pi * f * t) / k for k, f in enumerate((110, 220, 330, 440, 660), 1))
        state = (state * 1103515245 + 12345) & 0x7FFFFFFF
        x = 0.12 * env * x + 0.002 * (state / 0x7FFFFFFF - 0.5)
        out += [x, x * 0.98]
    return [out[i:i + BLOCK_FLOATS] for i in range(0, len(out), BLOCK_FLOATS)]


def measure(blob, group, knobs, blocks, warmup=4, regions=None):
    emu = EffectEmulator(blob, group, regions, collect_stats=True)
    emu.init(knobs)
    signal = test_signal(blocks + warmup)
    for block in signal[:warmup]:
        emu.process(block)
    emu.reset_counters()
    for block in signal[warmup:]:
        emu.process(block)
    instructions, cycles, per_addr = emu.cost()
    return instructions / blocks, cycles / blocks, per_addr, emu


def stock_effects(group_filter=None):
    manifest = json.loads((be.STOCK / "manifest.json").read_text(encoding="utf-8"))
    for group in be.GROUP_NUM:
        if group == "IR_CAB" or (group_filter and group != group_filter):
            continue
        for slot, entry in enumerate(manifest[group]):
            if group in be.CLONE_GROUPS and slot >= len(manifest[group]) - be.CLONE_SLOTS:
                continue  # SoundClone slots need a loaded capture
            yield group, slot, entry


def rank(args):
    regions = be.memory_map()
    defaults = default_knobs()
    rows = []
    for group, slot, entry in stock_effects(args.group):
        blob = (be.STOCK / entry["file"]).read_bytes()
        knobs = defaults[group][slot] if slot < len(defaults[group]) else []
        try:
            ins, cyc, per_addr, emu = measure(blob, group, knobs, args.blocks, regions=regions)
            rows.append((cyc, ins, group, slot, entry["name"], f"{100 * emu.soft_float_share(per_addr):.0f}%"))
        except uc.UcError as error:
            rows.append((0, 0, group, slot, entry["name"], f"emulation failed: {error}"))
        print(f"  {group}[{slot}] {entry['name']}", file=sys.stderr, end="\r")
    rows.sort(reverse=True)
    print(f"{'group':8} {'slot':>4}  {'effect':18} {'instr/block':>11} {'~cycles/block':>13} "
          f"{'~% of 600MHz':>12}  soft-float share")
    for cyc, ins, group, slot, name, note in rows:
        print(f"{group:8} {slot:>4}  {name:18} {ins:>11,.0f} {cyc:>13,.0f} {100 * cyc / BLOCK_BUDGET:>11.1f}% {note}")
    if args.json:
        Path(args.json).write_text(json.dumps([
            {"group": g, "slot": s, "name": n, "instructions": i, "cycles": c, "soft_float": note}
            for c, i, g, s, n, note in rows], indent=1))


def profile(args):
    manifest = json.loads((be.STOCK / "manifest.json").read_text(encoding="utf-8"))
    entry = manifest[args.group][args.slot]
    blob = (be.STOCK / entry["file"]).read_bytes()
    knobs = default_knobs()[args.group][args.slot]
    ins, cyc, per_addr, emu = measure(blob, args.group, knobs, args.blocks)
    print(f"{args.group}[{args.slot}] {entry['name']}: {ins:,.0f} instructions, ~{cyc:,.0f} cycles per block "
          f"(~{100 * cyc / BLOCK_BUDGET:.1f}% of the CPU); "
          f"{100 * emu.soft_float_share(per_addr):.0f}% of it in software floating point")
    by_fn = Counter()
    for addr, c in per_addr.items():
        by_fn[emu.function_of(addr)] += c
    print("\nheaviest functions:")
    for fn, c in by_fn.most_common(10):
        kind = "soft-float" if fn in emu.soft_float else ""
        print(f"  0x{fn or 0:05X} {100 * c / sum(per_addr.values()):5.1f}%  {kind}")
    by_op = Counter()
    for addr, c in per_addr.items():
        op = emu.costs.get(addr, (2, 1, "?"))[2]
        by_op[op] += c
    print("\nheaviest instruction kinds (share of estimated cycles):")
    for op, c in by_op.most_common(12):
        print(f"  {op:14} {100 * c / sum(per_addr.values()):5.1f}%")
    print("\nhottest addresses:")
    for addr, c in per_addr.most_common(args.top):
        print(f"  0x{addr:05X} {emu.costs.get(addr, (2, 1, '?'))[2]:12} {c / args.blocks:8,.0f} cycles/block")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="command", required=True)
    r = sub.add_parser("rank")
    r.add_argument("--blocks", type=int, default=20)
    r.add_argument("--group", choices=sorted(be.GROUP_NUM))
    r.add_argument("--json", help="also write the ranking to this file")
    p = sub.add_parser("profile")
    p.add_argument("group", choices=sorted(be.GROUP_NUM))
    p.add_argument("slot", type=int)
    p.add_argument("--blocks", type=int, default=20)
    p.add_argument("--top", type=int, default=25)
    args = parser.parse_args()
    {"rank": rank, "profile": profile}[args.command](args)


if __name__ == "__main__":
    main()
