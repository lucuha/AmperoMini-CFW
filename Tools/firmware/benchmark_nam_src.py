"""Count ARM instructions for two NAM rate wrappers, optionally including full inference.

Pass a baseline directory with device_rate.c/.h. The test compiles each
wrapper for Cortex-M7 and checks all emitted samples bit-for-bit by default.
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


def run(folder, out, signals, weights=None, stereo=False, batch=False, fast_data=False):
    source = out / "identity.c"
    source.write_text(
        '#include "device_rate.h"\n'
        'int nam_a2_init(NamA2Lite*s,const float*w,size_t n){'
        '(void)w;(void)n;s->weights=(const float *)s;return 1;}\n'
        'void nam_a2_process(NamA2Lite*s,const float*i,float*o,size_t n)'
        '{(void)s;while(n--) *o++=*i++;}\n')
    flags = ["-O2"]
    if weights is not None:
        source = folder / "nam_a2.c"
        flags = ["-O3", "-DAMPERO_FLEX_NAM"]
    extras = []
    if stereo:
        wrapper = out / "wrapper.c"
        wrapper.write_text(
            '#include "device_rate.h"\n#include <math.h>\n'
            'void block(NamA2Device *s, float *data) {\n'
            '#ifdef AMPERO_NAM_BATCH\n'
            'nam_a2_device_stereo(s, data, 64);\n'
            '#else\n'
            'for (unsigned i = 0; i < 128; i += 2) {\n'
            'float y = nam_a2_device_tick(s, .5f * (data[i] + data[i+1]));\n'
            'data[i] = data[i+1] = fmaxf(-2.f, fminf(2.f, y));\n'
            '}\n#endif\n}\n')
        extras = [str(wrapper), "-lm"]
        if batch:
            flags.append("-DAMPERO_NAM_BATCH")
    if fast_data:
        flags.append("-DAMPERO_NAM_FAST_DATA")
    elf = out / "src.elf"
    subprocess.run(["arm-none-eabi-gcc", "-mcpu=cortex-m7", "-mthumb",
                    "-mfpu=fpv5-d16", "-mfloat-abi=hard", *flags, "-ffreestanding",
                    "-nostartfiles", "--specs=nosys.specs",
                    "-Wl,-Ttext=0x10000,-e,nam_a2_device_tick",
                    "-I", str(folder), "-I", str(NAM), "-I", str(out.parent),
                    str(source), str(folder / "device_rate.c"), *extras, "-o", str(elf)], check=True)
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
    weight_addr = STATE + 0x30000
    if weights is not None:
        cpu.mem_write(weight_addr, struct.pack(f"<{len(weights)}f", *weights))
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
        call("nam_a2_device_init", STATE, weight_addr if weights else 0, len(weights or ()))
        if cpu.reg_read(a.UC_ARM_REG_R0) != 1:
            raise RuntimeError("initialization failed")
        counts[0] = 0
        trace, blocks = [], []
        if stereo:
            audio = STATE + 0x20000
            for offset in range(0, len(data), 64):
                frames = data[offset:offset+64]
                left = frames
                right = [x * .75 for x in frames]
                cpu.mem_write(audio, struct.pack("<128f", *(v for lr in zip(left, right) for v in lr)))
                call("block", STATE, audio)
                trace.append(bytes(cpu.mem_read(audio, 512)))
                blocks.append(counts[0])
                counts[0] = 0
        else:
            for sample in data:
                cpu.reg_write(a.UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", sample))[0])
                call("nam_a2_device_tick", STATE)
                trace.append(cpu.reg_read(a.UC_ARM_REG_S0))
                if len(trace) % 64 == 0:
                    blocks.append(counts[0])
                    counts[0] = 0
        results.append((trace, sum(blocks) + counts[0], max(blocks, default=0)))
    return results


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("baseline", type=Path)
    p.add_argument("--full-model", action="store_true",
                   help="run three synthetic packed A2-Lite models; baseline also needs nam_a2.c")
    p.add_argument("--stereo-block", action="store_true",
                   help="compare the old streaming entry and the new 64-frame stereo entry")
    p.add_argument("--baseline-batched", action="store_true",
                   help="compare two batched entries with firmware fast workspace enabled")
    p.add_argument("--max-error", type=float, default=0.0,
                   help="allowed absolute sample error for a full-model stereo comparison")
    p.add_argument("--frames", type=int, help="override the input length (multiple of 64)")
    args = p.parse_args()
    if args.frames is not None and (args.frames <= 0 or args.frames % 64):
        p.error("--frames must be a positive multiple of 64")
    if not math.isfinite(args.max_error) or args.max_error < 0 or (
            args.max_error and not (args.stereo_block and args.full_model)):
        p.error("--max-error must be finite, nonnegative, and used with full-model stereo")
    if args.baseline_batched and not args.stereo_block:
        p.error("--baseline-batched requires --stereo-block")
    if args.stereo_block and not args.full_model:
        p.error("--stereo-block requires --full-model")
    count = args.frames or (1280 if args.stereo_block else 704 if args.full_model else 4096)
    signals = [([1.] + [0.] * (count - 1)),
               [0.5 * math.sin(0.37*n) + 0.2 * math.cos(2.94*n) for n in range(count)]]
    with TemporaryDirectory() as folder:
        root = Path(folder)
        subprocess.run([sys.executable, str(NAM / "gen_src.py"), str(root / "nam_a2_src_tables.h")], check=True)
        import random
        rng = random.Random(450)
        for variant in range(3 if args.full_model else 1):
            before, after = root / f"before-{variant}", root / f"after-{variant}"
            before.mkdir()
            after.mkdir()
            weights = None
            if args.full_model:
                weights = [rng.uniform(-.21, .21) for _ in range(1871)]
                weights[-1] = .75
            outputs = (run(args.baseline.resolve(), before, signals, weights, stereo=args.stereo_block,
                           batch=args.baseline_batched, fast_data=args.baseline_batched),
                       run(NAM, after, signals, weights, stereo=args.stereo_block,
                           batch=args.stereo_block, fast_data=args.baseline_batched))
            for label, (old, total_a, peak_a), (new, total_b, peak_b) in zip(("impulse", "two-tone"), *outputs):
                audio = "bit-identical"
                if old != new:
                    if not args.max_error:
                        raise ValueError(f"{variant} {label}: output changed")
                    a = [x for b in old for x in struct.unpack("<128f", b)]
                    b = [x for b in new for x in struct.unpack("<128f", b)]
                    if not all(map(math.isfinite, a + b)):
                        raise ValueError(f"{variant} {label}: non-finite output")
                    delta = [x - y for x, y in zip(a, b, strict=True)]
                    peak = max(map(abs, delta))
                    rms = math.sqrt(sum(d*d for d in delta) / len(delta))
                    if peak > args.max_error:
                        raise ValueError(f"{variant} {label}: peak error {peak:g} > {args.max_error:g}")
                    audio = f"max error {peak:.3g}, RMS error {rms:.3g}"
                print(f"{variant} {label}: {count} frames, {audio}, "
                      f"instructions {total_a:,} -> {total_b:,}, 64-frame peak {peak_a:,} -> {peak_b:,}")


if __name__ == "__main__":
    main()
