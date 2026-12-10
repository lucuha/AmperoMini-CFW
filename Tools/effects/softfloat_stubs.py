"""软件双精度例程的硬件替换代码，以及把它们写入效果二进制的函数。
Hardware replacements for software double-precision routines, and the function
that writes them into an effect binary. No emulator needed: build_effects.py
uses this with the patch list stored in Effects/stock/softfloat_patches.json,
which Tools/effects/softfloat_patch.py produces.
"""
import hashlib
import struct

# Thumb-2 replacements, assembled from (for "dadd"):
#   vpush {d0, d1}; vmov d0, r0, r1; vmov d1, r2, r3; vadd.f64 d0, d0, d1
#   vmov r0, r1, d0; vpop {d0, d1}; bx lr
# d0/d1 are saved because the original routines never touch the FPU. Comparisons
# end with vmrs APSR_nzcv, fpscr, giving the AEABI __aeabi_cdcmp* flags.
STUBS = {
    "dadd": "2ded040b41ec100b43ec112b30ee010b51ec100bbdec040b7047",
    "dsub": "2ded040b41ec100b43ec112b30ee410b51ec100bbdec040b7047",
    "drsub": "2ded040b41ec100b43ec112b31ee400b51ec100bbdec040b7047",
    "dmul": "2ded040b41ec100b43ec112b20ee010b51ec100bbdec040b7047",
    "ddiv": "2ded040b41ec100b43ec112b80ee010b51ec100bbdec040b7047",
    "drdiv": "2ded040b41ec100b43ec112b81ee000b51ec100bbdec040b7047",
    "f2d": "2ded040b00ee100ab7eec00a51ec100bbdec040b7047",
    "d2f": "2ded040b41ec100bb7eec00b10ee100abdec040b7047",
    "i2d": "2ded040b00ee100ab8eec00b51ec100bbdec040b7047",
    "ui2d": "2ded040b00ee100ab8ee400b51ec100bbdec040b7047",
    "d2iz": "2ded040b41ec100bbdeec00b10ee100abdec040b7047",
    "d2uiz": "2ded040b41ec100bbceec00b10ee100abdec040b7047",
    "dsqrt": "2ded040b41ec100bb1eec00b51ec100bbdec040b7047",
    "cdcmple": "2ded040b41ec100b43ec112bb4ee410bf1ee10fabdec040b7047",
    "cdrcmple": "2ded040b41ec100b43ec112bb4ee401bf1ee10fabdec040b7047",
}
STUBS = {k: bytes.fromhex(v) for k, v in STUBS.items()}

# Short forms for subtraction entries that sit in front of other code and leave no room
# for a full stub: flip the sign of one operand, then branch to the patched dadd,
# exactly as the original entries do (eor.w r3/r1, r3/r1, #0x80000000; b.w dadd).
ALIASES = {"dsub": ("dadd", bytes.fromhex("83f00043")), "drsub": ("dadd", bytes.fromhex("81f00041"))}
ALIAS_SIZE = 8


def branch_w(source, target):
    """Thumb-2 b.w at source to target (encoding T4)."""
    offset = target - (source + 4)
    if offset & 1 or not -(1 << 24) <= offset < (1 << 24):
        raise ValueError("branch out of range")
    s = (offset >> 24) & 1
    i1, i2 = (offset >> 23) & 1, (offset >> 22) & 1
    j1, j2 = (1 - i1) ^ s, (1 - i2) ^ s
    hi = 0xF000 | (s << 10) | ((offset >> 12) & 0x3FF)
    lo = 0x9000 | (j1 << 13) | (j2 << 11) | ((offset >> 1) & 0x7FF)
    return struct.pack("<HH", hi, lo)


def stub_size(name):
    return ALIAS_SIZE if name.endswith("@") else len(STUBS[name])


def stub_bytes(addr, name, patches):
    """Bytes for one patch; an alias ("dsub@") branches to the dadd patch in patches."""
    if not name.endswith("@"):
        return STUBS[name]
    target_name, flip = ALIASES[name[:-1]]
    target = next(a for a, n in patches if n == target_name)
    return flip + branch_w(addr + 4, target)

def apply_patches(blob, base, patches):
    out = bytearray(blob)
    for addr, name in patches:
        off = addr - base
        stub = stub_bytes(addr, name, patches)
        out[off:off + len(stub)] = stub
    return bytes(out)




def patch_stock(blob, base, entry):
    """Apply one softfloat_patches.json entry {"sha256", "patches"} to a stock blob."""
    if hashlib.sha256(blob).hexdigest() != entry["sha256"]:
        raise ValueError("softfloat_patches.json was made for a different binary")
    return apply_patches(blob, base, [(int(a, 16), n) for a, n in entry["patches"]])
