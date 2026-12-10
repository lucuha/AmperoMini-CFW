"""ADSP_Algor.c から各効果アルゴリズムを取り出し、逆アセンブルする。
Extract each effect algorithm from ADSP_Algor.c and disassemble it.

usage: python3 Tools/disasm/extract_algor.py [--out DIR] [--no-disasm]
needs: llvm-objcopy, llvm-objdump (LLVM 15+)
"""
import argparse
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "Tools"))
from convert_algor import (  # noqa: E402
    LEGACY_SLOTS, TAG, TARGET_GROUP_ORDER, read_bin2c)

W = struct.Struct("<I")
POOL_REF = re.compile(r"@ 0x([0-9a-f]+) <_binary_\w+_start(?:\+0x[0-9a-f]+)?>")
OUT_REF = re.compile(r"<_binary_\w+_end[^>]*>")
BIN_REF = re.compile(r"<_binary_\w+_start(?:\+0x([0-9a-f]+))?>")


def cstr(blob, off):
    if not 0 <= off < len(blob):
        return None
    end = blob.find(b"\0", off, off + 64)
    if end <= off:
        return None
    s = blob[off:end]
    return s.decode("ascii") if all(32 <= c < 127 for c in s) else None


def parse(data):
    cur = 4
    for _ in TARGET_GROUP_ORDER:  # the index grows when effects are appended
        cur += 4 + W.unpack_from(data, cur)[0] * 8
    if data[cur:cur + 4] != TAG:
        raise SystemExit("ADSP_Algor.c is not in the Ampero Mini layout")
    cur = 4
    for group in TARGET_GROUP_ORDER:
        count = W.unpack_from(data, cur)[0]
        cur += 4
        base = LEGACY_SLOTS[group][1]
        for idx in range(count):
            off, size = struct.unpack_from("<II", data, cur)
            cur += 8
            blob = data[4 + off:4 + off + size]
            name_p, init, proc, _crc, _next = struct.unpack_from("<5I", blob)
            yield group, idx, base, blob, cstr(blob, name_p - base), init, proc


def disasm(bin_path, base, init, proc):
    blob = bin_path.read_bytes()
    elf = bin_path.with_suffix(".elf")
    subprocess.run(["llvm-objcopy", "-I", "binary", "-O", "elf32-littlearm",
                    "--rename-section", ".data=.text,alloc,load,code,readonly",
                    str(bin_path), str(elf)], check=True)
    out = subprocess.run(["llvm-objdump", "-d", "--triple=thumbv7em-none-eabi",
                          "--mattr=+vfp4d16sp,+dsp", f"--adjust-vma=0x{base:X}",
                          str(elf)], capture_output=True, text=True)
    elf.unlink()
    labels = {f"{base:x}:": "<descriptor>",
              f"{base + 0x14:x}:": "<code>",
              f"{init & ~1:x}:": "<algorithm_init>",
              f"{proc & ~1:x}:": "<algorithm_process>"}
    def literal(m):
        off = int(m[1], 16)
        if off + 4 > len(blob):
            return f"@ 0x{base + off:X}"
        word = W.unpack_from(blob, off)[0]
        as_float = struct.unpack("<f", blob[off:off + 4])[0]
        note = f"@ [0x{base + off:X}] = 0x{word:08X}"
        if base <= word < base + len(blob):
            note += " (ptr)"
        elif 1e-9 < abs(as_float) < 1e9:
            note += f" ({as_float:.7g}f)"
        return note

    lines = []
    for line in (out.stdout or out.stderr).splitlines():
        if line.startswith("Disassembly") or ": \tfile format" in line \
                or line.endswith("_start>:"):
            continue
        line = POOL_REF.sub(literal, line)
        line = BIN_REF.sub(lambda m: f"<0x{base + int(m[1] or '0', 16):X}>", line)
        line = OUT_REF.sub("<outside>", line)
        key = line.split(None, 1)[0] if line.strip() else ""
        if key in labels:
            lines.append(f"\n{labels[key]}:")
        lines.append(line)
    return "\n".join(lines) + "\n"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", type=Path, default=ROOT / "Tools/disasm/out")
    ap.add_argument("--no-disasm", action="store_true")
    a = ap.parse_args()
    data = read_bin2c(ROOT / "Components/Effects/ADSP_Algor.c")
    a.out.mkdir(parents=True, exist_ok=True)
    rows = ["group\tidx\tname\tbase\tsize\tinit\tprocess\tfile"]
    for group, idx, base, blob, name, init, proc in parse(data):
        name = name or f"#{idx}"
        safe = "".join(c if c.isalnum() or c in "-_" else "_" for c in name)
        stem = f"{group}_{idx:02d}_{safe}"
        bin_path = a.out / f"{stem}.bin"
        bin_path.write_bytes(blob)
        rows.append(f"{group}\t{idx}\t{name}\t0x{base:05X}\t{len(blob)}"
                    f"\t0x{init & ~1:05X}\t0x{proc & ~1:05X}\t{stem}")
        if not a.no_disasm:
            hdr = (f"; {group}[{idx}] {name}\n; load base 0x{base:05X}, size {len(blob)} bytes\n"
                   f"; init    = 0x{init & ~1:05X}\n; process = 0x{proc & ~1:05X}\n"
                   "; 0x00..0x13 = descriptor (name ptr, init, process, crc, next)\n"
                   "; note: literal pools / float tables are also shown as instructions\n\n")
            (a.out / f"{stem}.s").write_text(hdr + disasm(bin_path, base, init, proc))
    (a.out / "index.tsv").write_text("\n".join(rows) + "\n")
    print(f"{len(rows) - 1} algorithms -> {a.out}")


if __name__ == "__main__":
    main()
