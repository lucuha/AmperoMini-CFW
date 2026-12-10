"""Structural tests for the GNU firmware ELF-to-bootloader conversion."""

import struct
import tempfile
import unittest
from pathlib import Path

from export_segments import ELF_HEADER, PROGRAM_HEADER, SECTION_HEADER, TARGETS, VECTOR_TABLE, read_segments

VECTOR_TABLE_BYTES = VECTOR_TABLE.size


def elf_fixture(target, *, split_itcm=False, handler=None):
    # Exercise non-identity VMA/PMA and a padding gap in the SDRAM staging
    # image without requiring the Arm compiler or proprietary SDK archives.
    phoff = ELF_HEADER.size
    count = 3 + int(split_itcm)
    shoff = phoff + count * PROGRAM_HEADER.size
    rom_offset = shoff + (count + 1) * SECTION_HEADER.size
    handler = handler if handler is not None else (0x501 if split_itcm else 0x401)
    vectors = [TARGETS[target][0]] + [handler] * 254 + [0xFFFFFFFF]
    for i in (7, 8, 9, 10, 13):
        vectors[i] = 0
    rom = struct.pack("<256I", *vectors) + b"\x00\xbf" * 2
    ro_offset = rom_offset + len(rom)
    rw_offset = ro_offset + 4
    ident = b"\x7fELF\x01\x01\x01" + bytes(9)
    elf = ELF_HEADER.pack(ident, 2, 40, 1, handler, phoff, shoff, 0, ELF_HEADER.size,
                          PROGRAM_HEADER.size, count, SECTION_HEADER.size, count + 1, 0)
    rom_parts = ([(rom_offset, 0, 0, VECTOR_TABLE_BYTES, 5),
                  (rom_offset + VECTOR_TABLE_BYTES, 0x500, 0x500, len(rom) - VECTOR_TABLE_BYTES, 5)]
                 if split_itcm else [(rom_offset, 0, 0, len(rom), 5)])
    for offset, vma, pma, length, flags in (
        *rom_parts,
        (ro_offset, 0x80000000, 0x80000000, 4, 4),
        (rw_offset, 0x20005000, 0x80000008, 4, 6),
    ):
        elf += PROGRAM_HEADER.pack(1, offset, vma, pma, length, length, flags, 4)
    elf += bytes(SECTION_HEADER.size)
    for addr, offset, length, flags in (
        *((vma, offset, length, 6) for offset, vma, _, length, _ in rom_parts),
        (0x80000000, ro_offset, 4, 2),
        (0x20005000, rw_offset, 4, 3),
    ):
        elf += SECTION_HEADER.pack(0, 1, flags, addr, offset, length, 0, 0, 4, 0)
    return bytearray(elf + rom + b"DATA" + b"INIT"), rom_offset, shoff


class TestExportSegments(unittest.TestCase):
    def export(self, elf, target="MainDSP"):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "fixture.elf"
            path.write_bytes(elf)
            return read_segments(path, target)

    def test_both_targets(self):
        for target in TARGETS:
            elf, _, _ = elf_fixture(target)
            rom, sdram = self.export(elf, target)
            self.assertEqual(sdram, b"DATA\x00\x00\x00\x00INIT")
            self.assertEqual(len(rom), 1028)

    def test_wrong_stack_is_rejected(self):
        elf, _, _ = elf_fixture("MainMCU")
        with self.assertRaisesRegex(ValueError, "boot vector stack"):
            self.export(elf)

    def test_wrong_thumb_address_is_rejected(self):
        elf, rom_offset, _ = elf_fixture("MainDSP")
        struct.pack_into("<I", elf, rom_offset + 4 * 3, 0x400)
        with self.assertRaisesRegex(ValueError, "Thumb code pointer"):
            self.export(elf)

    def test_vector_requires_file_backed_instruction_not_itcm_padding(self):
        elf, _, _ = elf_fixture("MainDSP", split_itcm=True, handler=0x401)
        with self.assertRaisesRegex(ValueError, "Thumb code pointer into file-backed ITCM"):
            self.export(elf)
        elf, _, _ = elf_fixture("MainDSP", split_itcm=True)
        rom, _ = self.export(elf)
        self.assertEqual(rom[0x400:0x500], bytes(0x100))
        self.assertEqual(rom[0x500:], b"\x00\xbf" * 2)

    def test_vector_to_incomplete_thumb2_is_rejected(self):
        elf, rom_offset, _ = elf_fixture("MainDSP", handler=0x403)
        struct.pack_into("<H", elf, rom_offset + VECTOR_TABLE_BYTES + 2, 0xF000)
        with self.assertRaisesRegex(ValueError, "truncated Thumb instruction"):
            self.export(elf)

    def test_unmapped_allocated_section_is_rejected(self):
        elf, _, shoff = elf_fixture("MainDSP")
        struct.pack_into("<I", elf, shoff + SECTION_HEADER.size * 3 + 12, 0x20005004)
        with self.assertRaisesRegex(ValueError, "not mapped"):
            self.export(elf)

    def test_lma_outside_loader_windows_is_rejected(self):
        elf, _, _ = elf_fixture("MainDSP")
        struct.pack_into("<I", elf, ELF_HEADER.size + PROGRAM_HEADER.size * 2 + 12, 0x20005000)
        with self.assertRaisesRegex(ValueError, "outside bootloader RAM windows"):
            self.export(elf)

    def test_copy_cannot_overwrite_stack(self):
        elf, _, _ = elf_fixture("MainDSP")
        struct.pack_into("<I", elf, ELF_HEADER.size + PROGRAM_HEADER.size * 2 + 8, 0x20000000)
        with self.assertRaisesRegex(ValueError, "startup copy destination"):
            self.export(elf)

    def test_truncated_segment_is_rejected(self):
        elf, _, _ = elf_fixture("MainDSP")
        with self.assertRaisesRegex(ValueError, "file-backed load segment"):
            self.export(elf[:-1])


if __name__ == "__main__":
    unittest.main()
