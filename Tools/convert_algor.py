"""将旧版 DSP 效果算法包转换为 Ampero Mini 的索引布局。
Convert legacy DSP effect packages to the Ampero Mini index layout.
"""

import argparse
import re
import struct
from pathlib import Path
from tempfile import TemporaryDirectory


LEGACY_SLOTS = {
    "FX1": (60, 0x23800, 25 * 1024),
    "FX2_DRV": (60, 0x29C00, 25 * 1024),
    "AMP": (60, 0x30000, 32 * 1024),
    "NR": (2, 0x38000, 13 * 1024),
    "IR_CAB": (1, 0x3B400, 1 * 1024),
    "EQ": (7, 0x3B800, 19 * 1024),
    "FX3_MOD": (30, 0x40400, 20 * 1024),
    "DLY": (17, 0x45400, 15 * 1024),
    "REVB": (11, 0x49000, 25 * 1024),
}
TARGET_GROUP_ORDER = ("NR", "FX1", "FX2_DRV", "AMP", "IR_CAB", "EQ", "FX3_MOD", "DLY", "REVB")
WORD = struct.Struct("<I")
ENTRY = struct.Struct("<II")
DESCRIPTOR_SIZE = 5 * WORD.size
TAG_OFFSET = WORD.size + sum(WORD.size + count * ENTRY.size for count, _, _ in LEGACY_SLOTS.values())
PAYLOAD_START = TAG_OFFSET + WORD.size
TAG = WORD.pack(0x3035504D)

ARRAY_DECL = re.compile(
    rb"\b(?:unsigned\s+char|uint8_t)\s+([A-Za-z_]\w*)\s*"
    rb"\[\s*(\d+)[uUlL]*\s*\+\s*1[uUlL]*\s*\]\s*=\s*\{"
)
C_HEADER = """/*
 * 存放由 DSP 链接到 SDRAM 的效果算法二进制数据。
 * Contains the binary effect algorithm data linked into DSP SDRAM.
 *
 */
"""


def read_bin2c(path):
    source = re.sub(rb"/\*.*?\*/|//[^\r\n]*", b" ", path.read_bytes(), flags=re.DOTALL)
    arrays = list(ARRAY_DECL.finditer(source))
    if len(arrays) != 1:
        raise ValueError("expected one Bin2C byte array declared with [payload_length + 1]")
    match = arrays[0]
    end = source.find(b"}", match.end())
    if end == -1 or not source[end + 1:].lstrip().startswith(b";"):
        raise ValueError("unterminated Bin2C initializer")
    initializer = source[match.end():end].strip()
    if initializer.endswith(b","):
        initializer = initializer[:-1]
    tokens = initializer.split(b",")
    try:
        data = bytes(int(token.strip(), 0) for token in tokens)
    except ValueError as error:
        raise ValueError("expected literal byte values in the Bin2C initializer") from error
    length = int(match[2])
    if len(data) == length:
        return data
    if len(data) == length + 1 and data[-1] == 0:
        return data[:-1]
    raise ValueError("Bin2C length or trailing zero does not match the declaration")


def convert(data):
    if len(data) < PAYLOAD_START:
        raise ValueError("truncated algorithm index")
    tag = data[TAG_OFFSET:PAYLOAD_START]
    if tag == TAG:
        raise ValueError("input already uses the Ampero Mini layout")
    if tag != bytes(4):
        raise ValueError("unknown algorithm package format")
    if WORD.unpack_from(data)[0] != (sum(memoryview(data)[4:]) & 0xFFFFFFFF):
        raise ValueError("invalid algorithm package checksum")

    groups = {}
    cursor = WORD.size
    for name, (count, base, capacity) in LEGACY_SLOTS.items():
        start = cursor
        if WORD.unpack_from(data, cursor)[0] != count:
            raise ValueError(f"{name}: expected {count} entries in legacy index")
        cursor += WORD.size
        for index in range(count):
            offset, size = ENTRY.unpack_from(data, cursor)
            cursor += ENTRY.size
            address = WORD.size + offset
            if address < PAYLOAD_START or address + size > len(data):
                raise ValueError(f"{name}[{index}]: block outside algorithm payload")
            if not DESCRIPTOR_SIZE <= size <= capacity:
                raise ValueError(f"{name}[{index}]: invalid size for Ampero Mini code slot")
            init, process = ENTRY.unpack_from(data, address + WORD.size)
            for entry in (init, process):
                if not (entry & 1 and base <= (entry & ~1) < base + size):
                    raise ValueError(f"{name}[{index}]: incompatible Ampero Mini function address 0x{entry:08X}")
        groups[name] = data[start:cursor]

    result = bytearray(data)
    result[4:TAG_OFFSET] = b"".join(groups[name] for name in TARGET_GROUP_ORDER)
    result[TAG_OFFSET:PAYLOAD_START] = TAG
    WORD.pack_into(result, 0, sum(memoryview(result)[4:]) & 0xFFFFFFFF)
    return result


def write_bin2c(path, data, align_words=False):
    literals = [f"0x{value:02X}" for value in range(256)]
    with path.open("w", encoding="utf-8", newline="\r\n") as output:
        alignment = "_Alignas(4) " if align_words else ""
        output.write(f"{C_HEADER}\n{alignment}static const unsigned char _acADSP_Algor[{len(data)}UL + 1] = {{\n")
        array = data + b"\x00"
        for start in range(0, len(array), 40):
            row = array[start:start + 40]
            output.write("  " + ", ".join(literals[value] for value in row))
            output.write(",\n" if start + len(row) < len(array) else "\n")
        output.write("};\n")


def main():
    parser = argparse.ArgumentParser(description="Convert a legacy DSP effect package to Ampero Mini format.")
    parser.add_argument("input", type=Path, help="legacy .bin package or Bin2C .c array")
    parser.add_argument("--output", required=True, type=Path, help="destination .bin or .c file")
    args = parser.parse_args()
    try:
        source = args.input
        output = args.output
        if any(path.suffix.lower() not in (".bin", ".c") for path in (source, output)):
            raise ValueError("input and output must use .bin or .c extensions")
        if output.exists() and source.samefile(output):
            raise ValueError("use a separate output file to preserve the legacy input")
        data = read_bin2c(source) if source.suffix.lower() == ".c" else source.read_bytes()
        result = convert(data)
        with TemporaryDirectory(dir=output.parent) as temp:
            staged = Path(temp) / output.name
            if output.suffix.lower() == ".c":
                write_bin2c(staged, result)
            else:
                staged.write_bytes(result)
            staged.replace(output)
    except (OSError, ValueError) as error:
        parser.exit(1, f"{parser.prog}: {error}\n")
    print(f"{output} ({len(result):,} package bytes, checksum 0x{WORD.unpack_from(result)[0]:08X})")


if __name__ == "__main__":
    main()
