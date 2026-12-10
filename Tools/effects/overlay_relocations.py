"""Extract a checked relocation table for a C overlay; legacy blobs are unsupported.

The linker emits ARM ELF32 REL records. For ABS32, the already-linked word
contains S+A (and the Thumb bit), so the loader only needs that word's offset
and the address space containing S. Relative branches remain valid as all code
and its constant pools move together.
"""
import struct

from build_effects import BuildError


ELF_HEADER = struct.Struct("<16sHHIIIIIHHHHHH")
SECTION = struct.Struct("<10I")
REL = struct.Struct("<II")
SYMBOL = struct.Struct("<IIIBBH")
WORD = struct.Struct("<I")
ABS32 = 2
CODE_RELATIVE = {3, 10, 30, 42, 51, 102, 103}  # REL32, Thumb calls/jumps, PREL31


def state_footprint(elf, origin, capacity):
    """Actual ELF .bss span; reject extra writable NOBITS sections."""
    if len(elf) < ELF_HEADER.size:
        raise BuildError("flexible overlay: short ELF header")
    _, _, _, _, _, _, shoff, _, _, _, _, entsize, count, shstridx = ELF_HEADER.unpack_from(elf)
    if (entsize != SECTION.size or shstridx >= count or shoff > len(elf)
            or count > (len(elf) - shoff) // entsize):
        raise BuildError("flexible overlay: invalid section table")
    sections = [SECTION.unpack_from(elf, shoff + i * entsize) for i in range(count)]
    offset, size = sections[shstridx][4:6]
    if offset > len(elf) or size > len(elf) - offset:
        raise BuildError("flexible overlay: section names outside ELF")
    strings = elf[offset:offset + size]
    end = 0
    for section in sections:
        name_index, kind, flags, address, _, length, _, _, alignment, _ = section
        if not length or kind != 8 or flags & 3 != 3:
            continue
        name = strings[name_index:].split(b"\0", 1)[0]
        if (name != b".bss" or alignment > 32 or address < origin or
                address - origin + length > capacity):
            raise BuildError("flexible overlay: unsupported state section")
        end = max(end, address - origin + length)
    return end


def extract(elf, blob, region):
    """Return sorted (word offset, area) fixups, or reject the ELF."""
    def require(condition, message):
        if not condition:
            raise BuildError(f"flexible overlay: {message}")

    require(len(elf) >= ELF_HEADER.size, "short ELF header")
    ident, etype, machine, _, _, _, shoff, _, _, _, _, entsize, count, shstridx = (
        ELF_HEADER.unpack_from(elf))
    require(ident[:7] == b"\x7fELF\x01\x01\x01" and etype == 2 and machine == 40,
            "expected little-endian ARM ELF32 executable")
    require(entsize == SECTION.size and count > shstridx and shoff <= len(elf)
            and count <= (len(elf) - shoff) // entsize, "invalid section table")
    sections = [SECTION.unpack_from(elf, shoff + i * entsize) for i in range(count)]

    def contents(section):
        offset, size = section[4:6]
        require(offset <= len(elf) and size <= len(elf) - offset, "section outside ELF")
        return elf[offset:offset + size]

    strings = contents(sections[shstridx])
    names = [strings[s[0]:].split(b"\0", 1)[0] for s in sections]
    require(names.count(b".text") == 1, "missing or ambiguous .text")
    text_index = names.index(b".text")
    require(contents(sections[text_index]) == blob and sections[text_index][3] == region["rom"][0],
            "wrong code address or blob does not match ELF")
    rom = (region["rom"][0], len(blob))
    ranges = (rom, region["ram"], region["sdram"] or (0, 0))

    def in_range(value, n):
        start, size = ranges[n]
        return size > 0 and start <= value <= start + size

    fixups = {}
    for sec in sections:
        if sec[1] not in (4, 9) or sec[7] != text_index:
            continue
        require(sec[1] == 9 and sec[9] == REL.size and sec[6] < count,
                "expected an ARM REL table")
        symtab = sections[sec[6]]
        require(symtab[1] == 2 and symtab[9] == SYMBOL.size, "invalid symbol table")
        require(symtab[6] < count and sections[symtab[6]][1] == 3, "invalid symbol names")
        symnames = contents(sections[symtab[6]])
        symbols = contents(symtab)
        relocations = contents(sec)
        require(len(relocations) % REL.size == 0, "truncated relocation")
        for address, info in REL.iter_unpack(relocations):
            offset, kind = address - rom[0], info & 0xff
            symoff = (info >> 8) * SYMBOL.size
            require(symoff + SYMBOL.size <= len(symbols), "invalid relocation symbol")
            name_offset, value, _, _, _, ndx = SYMBOL.unpack_from(symbols, symoff)
            name = symnames[name_offset:].split(b"\0", 1)[0]
            require(0 <= offset < len(blob), "relocation beyond code")
            if kind in CODE_RELATIVE:
                require(ndx == text_index, "PC-relative reference outside code")
                continue
            require(kind == ABS32, f"unsupported relocation {kind} at +0x{offset:x}")
            require(offset % 4 == 0 and offset <= len(blob) - 4 and offset not in fixups,
                    f"unaligned, repeated or truncated ABS32 at +0x{offset:x}")
            linked = WORD.unpack_from(blob, offset)[0]
            if ndx == text_index:
                area = 0
            elif ndx < count and names[ndx] == b".bss":
                area = 1
            elif ndx == 0xfff1 and name == b"ampero_sdram_start" and value == ranges[2][0]:
                if not ranges[2][1] and linked == 0:
                    continue
                area = 2
            elif ndx == 0xfff1 and name == b"ampero_sdram_size" and linked == value == ranges[2][1]:
                # The numeric ampero_sdram_size symbol is invariant.
                continue
            else:
                raise BuildError(f"flexible overlay: unsupported absolute symbol at +0x{offset:x}")
            require(in_range(linked, area),
                    f"absolute target 0x{linked:x} outside section at +0x{offset:x}")
            fixups[offset] = area
    require(all(fixups.get(off) == 0 for off in (0, 4, 8)), "missing descriptor relocations")
    return sorted(fixups.items())
