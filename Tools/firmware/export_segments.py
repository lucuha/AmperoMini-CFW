"""Extract and validate the two payloads consumed by the Ampero bootloader."""

from __future__ import annotations

import struct
from pathlib import Path


ELF_HEADER = struct.Struct("<16sHHIIIIIHHHHHH")
PROGRAM_HEADER = struct.Struct("<IIIIIIII")
SECTION_HEADER = struct.Struct("<IIIIIIIIII")
VECTOR_TABLE = struct.Struct("<256I")
ITCM_ORIGIN = 0x00000000
ITCM_SIZE = 320 * 1024
SDRAM_ORIGIN = 0x80000000
# Boot configuration in the two projects reserves different stack sizes
# and different SDRAM extents for staging read-only and initialized data.
TARGETS = {
    "MainMCU": (0x20004C00, 28 * 1024 * 1024),
    "MainDSP": (0x20001000, (5 * 1024 - 9 * 128 - 64) * 1024),
}
# Runtime copy-table destinations, excluding the reserved heap/stack.
COPY_DESTINATIONS = {
    "MainMCU": ((0x20004C00, 0x20020000), (0x20200000, 0x20210000),
                (0x81D00000, 0x82000000)),
    "MainDSP": ((0x20001000, 0x20028000), (0x20200000, 0x20208000)),
}


def contiguous_image(parts, origin):
    if not parts or min(addr for addr, _ in parts) != origin:
        raise ValueError(f"missing payload at 0x{origin:08x}")
    image = bytearray()
    for addr, chunk in sorted(parts):
        offset = addr - origin
        if offset < len(image):
            raise ValueError(f"overlapping payload at 0x{addr:08x}")
        image.extend(bytes(offset - len(image)))
        image.extend(chunk)
    return bytes(image)


def read_segments(elf_path: Path, target: str) -> tuple[bytes, bytes]:
    """Read an ARM ELF32 executable and return validated (ITCM, SDRAM) bytes."""
    stack_top, sdram_size = TARGETS[target]
    elf = elf_path.read_bytes()
    if len(elf) < ELF_HEADER.size:
        raise ValueError("truncated ELF header")
    (ident, kind, machine, version, entry, phoff, shoff, _flags, ehsize,
     phsize, phcount, shsize, shcount, _shstr) = ELF_HEADER.unpack_from(elf)
    if (ident[:7] != b"\x7fELF\x01\x01\x01" or (kind, machine, version) != (2, 40, 1)
            or ehsize != ELF_HEADER.size or phsize != PROGRAM_HEADER.size
            or shsize != SECTION_HEADER.size or not phcount or not shcount
            or phoff < ehsize or phoff + phsize * phcount > len(elf)
            or shoff < ehsize or shoff + shsize * shcount > len(elf)):
        raise ValueError("expected a complete little-endian ARM ELF32 executable")

    itcm = []
    sdram = []
    file_loads = []
    for i in range(phcount):
        ptype, offset, vaddr, paddr, filesz, memsz, permissions, _align = (
            PROGRAM_HEADER.unpack_from(elf, phoff + i * phsize)
        )
        if ptype != 1 or not filesz:  # PT_LOAD
            continue
        if offset < ehsize or offset + filesz > len(elf) or filesz != memsz:
            raise ValueError("truncated or unexpected file-backed load segment")
        end = paddr + filesz
        chunk = elf[offset:offset + filesz]
        if ITCM_ORIGIN <= paddr < end <= ITCM_ORIGIN + ITCM_SIZE:
            if permissions != 5 or vaddr != paddr:
                raise ValueError("expected a directly boot-loaded ITCM code segment")
            itcm.append((paddr, chunk))
        elif SDRAM_ORIGIN <= paddr < end <= SDRAM_ORIGIN + sdram_size:
            if permissions not in (4, 6) or (permissions == 4 and vaddr != paddr):
                raise ValueError("unexpected SDRAM load segment")
            if permissions == 6 and not any(
                start <= vaddr and vaddr + filesz <= limit
                for start, limit in COPY_DESTINATIONS[target]
            ):
                raise ValueError(f"unexpected startup copy destination at 0x{vaddr:08x}")
            sdram.append((paddr, chunk))
        else:
            raise ValueError(f"load segment outside bootloader RAM windows at 0x{paddr:08x}")
        file_loads.append((offset, offset + filesz, vaddr))

    # A linker orphan must not disappear from the firmware merely because
    # the PHDRS script omitted it. Ignore NOBITS, which reset_c initializes.
    for i in range(shcount):
        (_name, kind, flags, vaddr, offset, size, *_unused) = (
            SECTION_HEADER.unpack_from(elf, shoff + i * shsize)
        )
        if not size or not flags & 2 or kind == 8:  # SHF_ALLOC, SHT_NOBITS
            continue
        if not any(start <= offset and offset + size <= end and addr + offset - start == vaddr
                   for start, end, addr in file_loads):
            raise ValueError(f"allocated ELF section {i} is not mapped into a bootloader payload")

    rom = contiguous_image(itcm, ITCM_ORIGIN)
    data = contiguous_image(sdram, SDRAM_ORIGIN)
    if len(rom) <= VECTOR_TABLE.size:
        raise ValueError("missing ITCM vector table or firmware code")
    itcm_ranges = sorted((start, start + len(chunk)) for start, chunk in itcm)

    def is_file_backed(start, length):
        limit = start + length
        for lo, hi in itcm_ranges:
            if lo > start:
                break
            if hi > start:
                start = hi
                if start >= limit:
                    return True
        return False

    if not is_file_backed(ITCM_ORIGIN, VECTOR_TABLE.size):
        raise ValueError("ITCM vector table overlaps a load gap")
    vectors = VECTOR_TABLE.unpack_from(rom)
    if vectors[0] != stack_top or vectors[1] != entry or vectors[-1] != 0xFFFFFFFF:
        raise ValueError("invalid Ampero boot vector stack, reset address, or trim word")
    for i, addr in enumerate(vectors[1:-1], 1):
        if i in (7, 8, 9, 10, 13):
            if addr != 0:
                raise ValueError(f"reserved ARM boot vector {i} must remain zero")
        else:
            address = addr & ~1
            if not addr & 1 or address < VECTOR_TABLE.size or not is_file_backed(address, 2):
                raise ValueError(f"boot vector {i} is not a Thumb code pointer into file-backed ITCM")
            halfword = int.from_bytes(rom[address:address + 2], "little")
            # A Thumb-2 prefix in the first halfword needs a second halfword
            # from the executable, not from padding or the end of the image.
            if halfword >= 0xE800 and not is_file_backed(address, 4):
                raise ValueError(f"boot vector {i} points to a truncated Thumb instruction")
    return rom, data
