"""Exercise the PC uploader against the real C SysEx handler with simulated flash."""
import ctypes as c
import pathlib
import subprocess
import tempfile
import unittest

from import_model import COUNT
from nam_usb import BEGIN, COMMIT, DATA, INFO, PREFIX, Refused, capacity, encode, transfer

ROOT = pathlib.Path(__file__).resolve().parents[2]


class UsbBank(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.tmp.cleanup)
        tmp = pathlib.Path(cls.tmp.name)
        (tmp / "flexible_preset.h").write_text(
            "#define FLEX_LEGACY_MEMORY_COUNT 8\n#define USER_BANK_NUM_MIN 0\n"
            "#define USER_BANK_NUM_MAX 98\ntypedef char PresetPara_t[600];\n")
        (tmp / "FlashSpaceConfig.h").write_text(
            "#define FLASH_RSER_BANK_DATA_START_ADDER 0\n#define FLASH_RSER_BANK_DATA_SIZE (480*1024)\n")
        (tmp / "w25q64_flexspi.h").write_text(
            "#include <stdint.h>\nuint8_t PageRead(uint32_t,uint32_t,uint8_t*);\n"
            "uint8_t FlashAnyWrite(const uint8_t*,uint32_t,uint32_t);\n")
        (tmp / "MIDIOrder_Proc.h").write_text(
            "#include <stdint.h>\ntypedef struct {uint16_t MidiCmdLen;uint8_t *MidiCmdData_p;} MidiCmd_t;\n"
            "uint8_t MIDI_DrivesToHost(MidiCmd_t);\n")
        (tmp / "mock.c").write_text(r"""
#include "w25q64_flexspi.h"
#include "MIDIOrder_Proc.h"
#include <string.h>
#include <assert.h>
static uint8_t flash[480*1024];
unsigned writes, torn, last_address;
unsigned response_len;
uint8_t response[64];
void reset(void){ memset(flash,255,sizeof flash); writes=0; torn=0; }
void foreign(void){ flash[sizeof flash-65536-65536+8184]=7; }
uint8_t PageRead(uint32_t a,uint32_t n,uint8_t *out)
{
    assert(a%4==0 && n%4==0 && a+n<=sizeof flash);
    memcpy(out,flash+a,n); return 0;
}
uint8_t FlashAnyWrite(const uint8_t *in,uint32_t a,uint32_t n)
{
    assert(a%4096==0 && a>=sizeof flash-65536-10*16384 && a+n<=sizeof flash-65536);
    last_address=a; memset(flash+a,255,8192);
    ++writes; memcpy(flash+a,in,torn?4096:n); return !!torn;
}
uint8_t MIDI_DrivesToHost(MidiCmd_t m)
{
    response_len=m.MidiCmdLen;
    memcpy(response,m.MidiCmdData_p,response_len);return 1;
}
""")
        # The local flexible_preset.h includes the real audio header. Copy the
        # TU into this temporary directory to use the minimal mocked headers.
        src = tmp / "nam_bank.c"
        src.write_bytes((ROOT / "MainMCU/Audio/nam_bank.c").read_bytes())
        so = tmp / "bank.so"
        subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-shared", "-fPIC",
                        "-I", str(tmp), "-I", str(ROOT / "MainMCU/Audio"), "-I",
                        str(ROOT / "Components/Effects"), str(src), str(tmp / "mock.c"),
                        "-o", str(so)], check=True)
        cls.bank = c.CDLL(str(so))
        cls.bank.NamBankRead.restype = c.POINTER(c.c_uint32)

    def frame(self, cmd, slot, tag=0, offset=0, payload=()):
        header = [cmd, slot, tag, offset & 127, offset >> 7]
        frame = bytes([0xf0] + PREFIX + header + list(payload) + [0xf7])
        self.assertEqual(self.bank.NamBankSysEx(frame, len(frame)), 1)
        size = c.c_uint.in_dll(self.bank, "response_len").value
        result = bytes((c.c_ubyte * 64).in_dll(self.bank, "response")[:size])
        header[0] |= 0x40
        self.assertEqual(result[:11], bytes([0xf0] + PREFIX + header))
        self.assertEqual(result[-1], 0xf7)
        return result[11], result[20:-1] if cmd == INFO and result[11] == 0 else result[12:-1]

    def test_capacity_and_expanded_addresses(self):
        self.bank.reset()
        def exchange(*args):
            status, data = self.frame(*args)
            if status not in (0, 3):
                raise Refused(args[0], args[1], status)
            return data
        self.assertEqual(capacity(exchange), 10)
        def old_firmware(cmd, slot, tag):
            raise Refused(cmd, slot, 1)
        self.assertEqual(capacity(old_firmware), 4)
        with self.assertRaises(TimeoutError):
            capacity(lambda *_: (_ for _ in ()).throw(TimeoutError()))
        addresses = {1: 360448, 4: 409600, 5: 344064, 10: 262144}
        for slot, addr in addresses.items():
            transfer(exchange, slot, f"Slot {slot}", [0.125] * COUNT)
            self.assertEqual(c.c_uint.in_dll(self.bank, "last_address").value, addr)
        for slot in addresses:
            self.assertEqual(self.frame(INFO, slot), (0, f"Slot {slot}".encode()))
        self.assertEqual(self.frame(INFO, 0), (1, b""))
        self.assertEqual(self.frame(INFO, 11), (1, b""))

    def test_upload_and_interruption(self):
        self.bank.reset()
        self.bank.foreign()
        self.assertEqual(self.frame(INFO, 1), (3, b""))
        def exchange(*args):
            value = self.frame(*args)
            self.assertEqual(value[0], 0, value)
        transfer(exchange, 1, "Clean", [0.125] * COUNT)
        transfer(exchange, 4, "Dirty", [0.25] * COUNT)
        self.assertEqual(self.frame(INFO, 1), (0, b"Clean"))
        self.assertEqual(self.frame(INFO, 4), (0, b"Dirty"))
        self.assertEqual(self.bank.NamBankRead(1)[0], 0x3e000000)
        self.assertEqual(self.bank.NamBankRead(4)[0], 0x3e800000)

        def bad_crc(cmd, slot, tag, offset, payload):
            result = self.frame(cmd, slot, tag, offset, encode(b"\0"*4) if cmd == COMMIT else payload)
            self.assertEqual(result[0], 1 if cmd == COMMIT else 0)
        transfer(bad_crc, 4, "Bad CRC", [0.75] * COUNT)
        self.assertEqual(self.frame(INFO, 4), (0, b"Dirty"))
        c.c_uint.in_dll(self.bank, "torn").value = 1
        def interrupted(cmd, slot, tag, offset, payload):
            result = self.frame(cmd, slot, tag, offset, payload)
            self.assertEqual(result[0], 2 if cmd == COMMIT else 0)
        transfer(interrupted, 4, "Torn", [0.75] * COUNT)
        self.assertEqual(self.frame(INFO, 4), (0, b"Dirty"))
        self.assertEqual(self.bank.NamBankRead(4)[0], 0x3e800000)
        c.c_uint.in_dll(self.bank, "torn").value = 0
        transfer(exchange, 4, "New", [0.5] * COUNT)
        self.assertEqual(self.frame(INFO, 4), (0, b"New"))
        transfer(exchange, 4, "Newest", [0.75] * COUNT)
        self.assertEqual(self.frame(INFO, 4), (0, b"Newest"))
        self.assertEqual(self.bank.NamBankRead(4)[0], 0x3f400000)
        # First slot's foreign copy was never erased. Reject replacement rather
        # than stealing it when there is no remaining safe journal destination.
        transfer(interrupted, 1, "Blocked", [0.75] * COUNT)
        self.assertEqual(self.frame(INFO, 1), (0, b"Clean"))
        self.assertEqual(c.c_uint.in_dll(self.bank, "writes").value, 5)
        self.assertEqual(self.frame(BEGIN, 2, 6, payload=list(b"Partial".ljust(24,b"\0")))[0], 0)
        self.assertEqual(self.frame(DATA, 2, 6, offset=4, payload=encode(b"\0"*4))[0], 1)
        self.assertEqual(self.frame(COMMIT, 2, 6, payload=encode(b"\0"*4))[0], 1)
        self.assertEqual(self.frame(INFO, 2)[0], 3)


if __name__ == "__main__":
    unittest.main()
