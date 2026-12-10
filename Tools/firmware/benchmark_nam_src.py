"""Count ARM instructions for two NAM rate wrappers with identity inference.

Pass a baseline directory with device_rate.c/.h. The test compiles each
wrapper for Cortex-M7 and checks all emitted samples as raw float bytes.
"""
import argparse
import math
from pathlib import Path
import struct
import subprocess
import sys
from tempfile import TemporaryDirectory

import unicorn as uc
from unicorn import arm_const as a

ROOT = Path(__file__).resolve().parents[2]
NAM = ROOT / "Effects/nam_a2"
BASE, STOP, STATE = 0x10000, 0x1f000, 0x20000000


def run(folder, out, signals):
    source = out / "identity.c"
    source.write_text(
        '#include "device_rate.h"\n'
        'int nam_a2_init(NamA2Lite*s,const float*w,size_t n){'
        '(void)w;(void)n;s->weights=(const float *)s;return 1;}\n'
        'void nam_a2_process(NamA2Lite*s,const float*i,float*o,size_t n)'
        '{(void)s;while(n--) *o++=*i++;}\n')
    elf = out / "src.elf"
    subprocess.run(["arm-none-eabi-gcc", "-mcpu=cortex-m7", "-mthumb",
                    "-mfpu=fpv5-d16", "-mfloat-abi=hard", "-O2", "-ffreestanding",
                    "-nostartfiles", "--specs=nosys.specs",
                    "-Wl,-Ttext=0x10000,-e,nam_a2_device_tick",
                    "-I", str(folder), "-I", str(NAM), "-I", str(out.parent),
                    str(source), str(folder / "device_rate.c"), "-o", str(elf)], check=True)
    symbols = {}
    for row in subprocess.check_output(["arm-none-eabi-nm", str(elf)], text=True).splitlines():
        fields = row.split()
        if len(fields) == 3:
            symbols[fields[-1]] = int(fields[0], 16)
    blob = out / "src.bin"
    subprocess.run(["arm-none-eabi-objcopy", "-O", "binary", str(elf), str(blob)], check=True)

    cpu = uc.Uc(uc.UC_ARCH_ARM, uc.UC_MODE_THUMB | uc.UC_MODE_MCLASS)
    cpu.ctl_set_cpu_model(a.UC_CPU_ARM_CORTEX_M7)
    cpu.mem_map(BASE, STOP - BASE + 4096)
    cpu.mem_map(STATE, 0x40000)
    cpu.mem_write(BASE, blob.read_bytes())
    cpu.reg_write(a.UC_ARM_REG_C1_C0_2, 0x00f00000)

    def call(name, *args):
        for reg, value in zip((a.UC_ARM_REG_R0, a.UC_ARM_REG_R1, a.UC_ARM_REG_R2), args):
            cpu.reg_write(reg, value)
        cpu.reg_write(a.UC_ARM_REG_SP, STATE + 0x3f000)
        cpu.reg_write(a.UC_ARM_REG_LR, STOP | 1)
        cpu.emu_start(symbols[name] | 1, STOP, count=1_000_000)
        if cpu.reg_read(a.UC_ARM_REG_PC) != STOP:
            raise RuntimeError(f"{name} failed to return")

    counts = [0]
    cpu.hook_add(uc.UC_HOOK_CODE, lambda *_: counts.__setitem__(0, counts[0] + 1))
    results = []
    for data in signals:
        call("nam_a2_device_init", STATE, 0, 0)
        if cpu.reg_read(a.UC_ARM_REG_R0) != 1:
            raise RuntimeError("initialization failed")
        counts[0] = 0
        trace = []
        for sample in data:
            cpu.reg_write(a.UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", sample))[0])
            call("nam_a2_device_tick", STATE)
            trace.append(cpu.reg_read(a.UC_ARM_REG_S0))
        results.append((trace, counts[0]))
    return results


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("baseline", type=Path)
    args = p.parse_args()
    count = 4096
    signals = [([1.] + [0.] * (count - 1)),
               [0.5 * math.sin(0.37*n) + 0.2 * math.cos(2.94*n) for n in range(count)]]
    with TemporaryDirectory() as folder:
        root = Path(folder)
        subprocess.run([sys.executable, str(NAM / "gen_src.py"), str(root / "nam_a2_src_tables.h")], check=True)
        before, after = root / "before", root / "after"
        before.mkdir()
        after.mkdir()
        outputs = run(args.baseline.resolve(), before, signals), run(NAM, after, signals)
    for label, (old, a), (new, b) in zip(("impulse", "two-tone"), *outputs):
        if old != new:
            raise ValueError(f"{label}: output changed")
        print(f"{label}: {count} samples bit-identical, instructions {a:,} -> {b:,}")


if __name__ == "__main__":
    main()
