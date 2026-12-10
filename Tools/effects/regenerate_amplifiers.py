"""Emit standalone Cortex-M7 C from the reachable Thumb instructions in stock amps."""

import argparse
import hashlib
import json
import re
import struct
import subprocess
import tempfile
from dataclasses import dataclass
from pathlib import Path

import build_effects as be

CODE = 0x30000
RAM = 0x2001B400

CONDITIONS = {
    "eq": "z", "ne": "!z", "ge": "n == v", "lt": "n != v",
    "gt": "!z && n == v", "le": "z || n != v", "hs": "c", "cs": "c",
    "lo": "!c", "cc": "!c", "hi": "c && !z", "ls": "!c || z",
    "mi": "n", "pl": "!n", "vs": "v", "vc": "!v",
}
MEMORY = {
    "ldr": "uint32_t", "ldrh": "uint16_t", "ldrb": "uint8_t", "str": "uint32_t",
    "strh": "uint16_t", "strb": "uint8_t", "vldr": "float", "vstr": "float",
}
OPS = {
    "push", "pop", "vpush", "vpop", "nop", "bx", "cbz", "cbnz", "b", "bl",
    "vmov", "vmrs", "vcmp", "vcmpe", "vcvt", "vstmia", "vldmia", "ldrd", "strd",
    "vmla", "vmls", "vnmla", "vnmls", "vmul", "vnmul", "vadd", "vsub", "vdiv", "vneg", "vabs",
    "cmp", "cmn", "mov", "movs", "add", "adds", "addw", "sub", "subs", "subw",
    "mvn", "lsrs", "lsls", "asrs", "tst", "and", "orr", "bic",
} | MEMORY.keys()
ROW = re.compile(r"\s*([0-9a-f]+):\s+((?:[0-9a-f]{4} ?)+)\s+\t(\S+)\s*(.*)")
ADDRESS = re.compile(r"\[(\w+)(?:, #(-?(?:0x[0-9a-f]+|\d+)))?\]")
REGISTERS = re.compile(r"\b(?:r\d+|s\d+|lr|sp|n|z|c|v|fn|fz|fc|fv)\b")


@dataclass(frozen=True)
class Model:
    digest: str
    process_end: int
    tone_start: int
    tone_end: int
    state_words: int
    scratch_words: int
    tone_scratch_words: int
    on_load: int
    data_load: int
    table_start: int
    table_end: int
    labels: tuple
    defaults: tuple
    exp_address: int = 0
    clear_address: int = 0x3012C
    tangent_address: int = 0
    tangent_reduction: bool = False
    presence_start: int = 0
    presence_end: int = 0
    smooth_presence: bool = False
    extra_tone: tuple = ()


GAIN_TONE = ("Gain", "Presence", "Master", "Bass", "Middle", "Treble")

MODELS = {
    "05_EmperorClean": Model(
        "e6e42aece31b95c55639586b26a2e08549608448dcd07ce4803d3436fa45fd3e",
        0x30DEC, 0x30E00, 0x30F5A, 0x1B0 // 4, 21, 0,
        0x3056C, 0x306CA, 0x31018, 0x3258C,
        GAIN_TONE, (50, 60, 50, 50, 60, 37),
    ),
    "08_TweedPrince": Model(
        "920ff848aec8663a4001535043c4cdc69ae9ec8f92fc887ff52a900f641be8f3",
        0x30FA8, 0x30FE0, 0x31084, 0x254 // 4, 0, 0,
        0x30852, 0x30A24, 0x310EC, 0x31190,
        ("Volume", "Tone", "Output"), (35, 50, 50), 0x302C8,
    ),
    "09_BlackPrince": Model(
        "58f6bd03146c2092d23117fe72944936a3e6d9dbd5d57d3bd5e862879b86f1da",
        0x315AE, 0x315BC, 0x316B0, 0x350 // 4, 0, 0,
        0x30B26, 0x30CBE, 0x3173C, 0x31FE0,
        ("Volume", "Output", "Bass", "Treble"), (45, 50, 50, 50), 0x302C8,
    ),
    "12_EmperorDrive": Model(
        "f650c3f5476f13e9e37e8b32ab017743829534fbe836aa3e952a8311303d7d01",
        0x30E14, 0x30E28, 0x30F82, 0x1B0 // 4, 21, 0,
        0x30588, 0x306EA, 0x31040, 0x325B4,
        GAIN_TONE, (50, 50, 50, 37, 64, 33),
    ),
    "20_HotKittyDrive": Model(
        "312632dff1bbc2ec5724131a32a41a5ccabb6a85fd38aa0ac72caa9f449a19ea",
        0x31800, 0x31800, 0x31B72, 0x270 // 4, 5, 0,
        0x30B62, 0x30CD4, 0x31D0C, 0x32A00,
        ("Gain", "Presence", "Master", "Bass", "Edge", "Treble"), (50, 60, 50, 70, 45, 70), tangent_address=0x302C8,
    ),
    "21_MesseIICPlus1": Model(
        "0589048551e078541498862fc1170c567fabe0f8c013c4b6b23caabc0a0dda47",
        0x31CC2, 0x31CC8, 0x31F86, 0x2CC // 4, 15, 1,
        0x313A8, 0x31596, 0x321C8, 0x32E6C,
        GAIN_TONE, (50, 50, 50, 50, 50, 50), presence_start=0x32058, presence_end=0x32170,
    ),
    "22_MesseIICPlus2": Model(
        "c294eeef77ee3327a45cced19328a600a60c4b9a5bb1dd1cf755f661a1e1ea40",
        0x31CE6, 0x31CEC, 0x31FAA, 0x2CC // 4, 9, 1,
        0x313A8, 0x315DC, 0x321EC, 0x32E90,
        GAIN_TONE, (50, 50, 50, 40, 50, 50), presence_start=0x3207C, presence_end=0x32194,
    ),
    "23_MesseIICPlus3": Model(
        "b97d1eae9998e8a63e4e2860131f4090925e7f67e87546d6fed495e75e6da38d",
        0x31D0A, 0x31D10, 0x31FCE, 0x2CC // 4, 9, 1,
        0x313A8, 0x315E0, 0x32210, 0x32EB4,
        GAIN_TONE, (50, 50, 50, 63, 33, 35), presence_start=0x320A0, presence_end=0x321B8, smooth_presence=True,
    ),
    "24_Soloist100Crunch": Model(
        "253ff04216bd86958cf074d69e8d57d42b34cd548e01744bd7d508e7b6e5d672",
        0x3183A, 0x31850, 0x31BF8, 0x1AC // 4, 15, 0,
        0x311CA, 0x31360, 0x31EB4, 0x32B58,
        GAIN_TONE, (50, 50, 50, 50, 50, 50),
        presence_start=0x31D38, presence_end=0x31E54, smooth_presence=True,
    ),
    "25_Marshell800": Model(
        "9c805b9046fbc93629491d8a2a5e789a2b099df2cd78e8157478f2fa14688275",
        0x317F4, 0x31814, 0x31CFC, 0x1C8 // 4, 17, 0,
        0x30FDC, 0x3118C, 0x31EF8, 0x3239C,
        GAIN_TONE, (77, 50, 50, 50, 50, 50),
        presence_start=0x31E04, presence_end=0x31EA0, smooth_presence=True,
        extra_tone=(0x31CFC, 0x31E04),
    ),
    "26_FrymanB1": Model(
        "3fca057791b7c08b52c47696ad1105b5490418c717dba9e815f5e7b019f271e7",
        0x31D5C, 0x31D5C, 0x322A4, 0x2C4 // 4, 9, 0,
        0x312D8, 0x314D0, 0x323BC, 0x33060,
        GAIN_TONE, (50, 60, 50, 50, 64, 37),
        presence_start=0x322A4, presence_end=0x32358, smooth_presence=True,
    ),
    "27_FrymanB2": Model(
        "ff318f3d8e22ed01a01dae9a5d327e7da22c4572a4c9e4adc75536dfb3e6752a",
        0x31D50, 0x31D50, 0x32298, 0x2C4 // 4, 9, 0,
        0x312CC, 0x314C4, 0x323B0, 0x33054,
        GAIN_TONE, (50, 60, 50, 60, 66, 35),
        presence_start=0x32298, presence_end=0x3234C, smooth_presence=True,
    ),
    "29_Marshell900": Model(
        "55eb57f3add01dea42bb4a7868a23c0e4a82fc9b7208010e42edfd190daa419a",
        0x30C92, 0x30C9C, 0x30FAA, 0x1C0 // 4, 23, 0,
        0x304C4, 0x306DC, 0x3112C, 0x31E80,
        GAIN_TONE, (75, 50, 50, 50, 33, 50),
    ),
    "32_EngleSaga1": Model(
        "265a9a156bd430232e6dbe818cfc2be10840e3db163405262b53f3e8e2a79acd",
        0x31B66, 0x31B8C, 0x31F34, 0x290 // 4, 15, 0,
        0x312B2, 0x31470, 0x3232C, 0x327D0,
        GAIN_TONE, (60, 60, 50, 50, 35, 40),
        presence_start=0x321B0, presence_end=0x322CC, smooth_presence=True,
        extra_tone=(0x32074, 0x32154),
    ),
    "33_EngleSaga2": Model(
        "a376483d9ad63ee7ae482aebbb223e635bba7931bb306cbb18f1ca170b018655",
        0x31BAA, 0x31BAC, 0x31F54, 0x290 // 4, 15, 0,
        0x312AA, 0x31476, 0x3234C, 0x327F0,
        GAIN_TONE, (60, 65, 50, 50, 28, 40),
        presence_start=0x321D0, presence_end=0x322EC, smooth_presence=True,
        extra_tone=(0x32094, 0x32174),
    ),
    "34_FrymanHB": Model(
        "5ce940574e923cd539f37d451a26edf10e17e4b3898604113be2bbdcb2eb6200",
        0x31D64, 0x31D64, 0x322AC, 0x2C4 // 4, 15, 0,
        0x312D8, 0x314D0, 0x323C4, 0x33068,
        GAIN_TONE, (50, 50, 50, 50, 43, 50),
        presence_start=0x322AC, presence_end=0x32360, smooth_presence=True,
    ),
    "35_FrymanHBPlus": Model(
        "7cbd5b44993a987dbbf179edd211e90324d1bb0cc8ebd58c9844b9d8fc2dcceb",
        0x31D58, 0x31D58, 0x322A0, 0x2C4 // 4, 15, 0,
        0x312CC, 0x314C4, 0x323B8, 0x3305C,
        GAIN_TONE, (60, 50, 50, 50, 28, 40),
        presence_start=0x322A0, presence_end=0x32354, smooth_presence=True,
    ),
    "36_Eddie51": Model(
        "af677dd10c7b2293c893fddccd327ebdc8c9ef2577280078de37ceb85208a207",
        0x31CA8, 0x31CAC, 0x322E8, 0x23C // 4, 9, 0,
        0x313C0, 0x31582, 0x3247C, 0x32D20,
        GAIN_TONE, (50, 60, 50, 40, 33, 60),
        presence_start=0x32308, presence_end=0x32424, smooth_presence=True,
    ),
    "37_Soloist100Lead": Model(
        "4c398f20ae631994e389300dcffcf1dcb8708ba9100fcba5a0d3435a78ca3a89",
        0x31CE4, 0x31CE8, 0x31EA4, 0x270 // 4, 9, 0,
        0x3134E, 0x3150E, 0x321B8, 0x32E5C,
        GAIN_TONE, (50, 75, 50, 50, 50, 30),
        presence_start=0x3203C, presence_end=0x32158, smooth_presence=True,
        extra_tone=(0x31F34, 0x31FF8),
    ),
    "38_MesseIVLead1": Model(
        "5045549a387f8e80eb15b70ab053946b93c012148fb302f3e2b3ce7e671057f7",
        0x31DC2, 0x31DC4, 0x32082, 0x29C // 4, 15, 1,
        0x31434, 0x3161C, 0x322B4, 0x32B58,
        GAIN_TONE, (65, 50, 50, 35, 40, 50),
        presence_start=0x32154, presence_end=0x3225A, smooth_presence=True,
    ),
    "39_MesseIVLead2": Model(
        "44b42e93f6c030d37a592bd648dc4f47cefc8eb24eef7ec79da215aa3cb43284",
        0x31D94, 0x31D94, 0x32052, 0x29C // 4, 15, 1,
        0x3145C, 0x315C4, 0x32284, 0x32B28,
        GAIN_TONE, (50, 50, 50, 50, 50, 50),
        presence_start=0x32124, presence_end=0x3222A, smooth_presence=True,
    ),
    "40_MesseIVLead3": Model(
        "78a9a0bd938d5276f40bf2698f0c449aafd8cb136c18de76dbc778a8cbeb5044",
        0x31DBC, 0x31DBC, 0x3207A, 0x29C // 4, 15, 1,
        0x31484, 0x315EC, 0x322AC, 0x32B50,
        GAIN_TONE, (50, 50, 50, 50, 50, 50),
        presence_start=0x3214C, presence_end=0x32252, smooth_presence=True,
    ),
    "41_TangerineR100": Model(
        "fb1b334853c1cb02b98f510fd935fa7006a34a3bc1de6c9c2c06b4422974629b",
        0x30BCC, 0x30BD8, 0x30D82, 0x300 // 4, 4, 0,
        0x30434, 0x30578, 0x30E58, 0x317B8,
        ("Gain", "Master", "Bass", "Middle", "Treble"), (50, 30, 50, 25, 50),
    ),
    "42_RectorDualV": Model(
        "0580347702582e06d0e2e43458dfd1ac210d81572705f22f1973cf25ea1cbfa7",
        0x31E0E, 0x31E30, 0x31FEA, 0x364 // 4, 9, 0,
        0x31314, 0x314C6, 0x32314, 0x32BB8,
        GAIN_TONE, (50, 50, 50, 50, 30, 50),
        presence_start=0x321B8, presence_end=0x322BA, smooth_presence=True,
        extra_tone=(0x3207C, 0x3215C),
    ),
    "43_RectorDualM": Model(
        "517de7f61a69f738d3bf64284337c5e649e7da853ff77ab68055a03910141b74",
        0x31DC4, 0x31DDC, 0x31F96, 0x364 // 4, 15, 0,
        0x3130A, 0x314B8, 0x322C0, 0x32B64,
        GAIN_TONE, (50, 50, 50, 50, 50, 50),
        presence_start=0x32164, presence_end=0x32266, smooth_presence=True,
        extra_tone=(0x32028, 0x32108),
    ),
    "46_BogerXTRedM": Model(
        "d59caac51ee3bcf0abcd6e057f3751b95153cf59709313cb62e8bfd29f2decad",
        0x3202E, 0x32034, 0x322D6, 0x37C // 4, 15, 0,
        0x31532, 0x31724, 0x3251C, 0x32DC0,
        GAIN_TONE, (50, 50, 50, 50, 50, 50),
        presence_start=0x323A8, presence_end=0x324C0, smooth_presence=True,
    ),
    "49_AmpageFilp": Model(
        "32498bac7fc73da1341bb628c8b934006062ce5a53a3abba87f48b1a69fcc76a", 0x30B5A, 0x30B68, 0x310C8, 0x170 // 4, 9, 2,
        0x30690, 0x307B8, 0x3110C, 0x311B0,
        ("Volume", "Bass", "Treble"), (50, 50, 50), 0x302C8,
    ),
    "51_MesseBass400": Model(
        "7c5df10e64bf97990ab945d652e96a07da2867258e76a8e0f7ffac73941daf15",
        0x310B2, 0x310D8, 0x3120A, 0x294 // 4, 0, 0,
        0x308E4, 0x30A48, 0x312A4, 0x31B48,
        ("Volume", "Master", "Bass", "Middle", "Treble"), (50, 50, 60, 50, 50), 0x302C8,
    ),
    "54_Match30Clean": Model(
        "5d23292663e451d16b2d8348b60ed8e4944eeb7121e973400e73f4080db32b7e",
        0x31E4C, 0x31EA4, 0x320F2, 0x51C // 4, 0, 3,
        0x311A2, 0, 0x3220C, 0x326B0,
        ("Volume", "Tone Cut", "Master", "Bass", "Treble"), (20, 50, 50, 50, 50),
        exp_address=0x302C8, tangent_address=0x304B0, tangent_reduction=True,
    ),
}


def decode(elf, start, end):
    command = [
        be.tool("llvm-objdump"), "-D", "--triple=thumbv7em-none-eabi", "--mattr=+fp-armv8",
        "--adjust-vma=0x30000", f"--start-address={start - CODE}", f"--stop-address={end - CODE}", str(elf),
    ]
    output = subprocess.check_output(command, text=True)
    for line in output.splitlines():
        if match := ROW.match(line):
            address, encoding, operation, operands = match.groups()
            yield int(address, 16), len(encoding.split()) * 2, operation, operands.split("@")[0].strip()


def operation_parts(operation):
    mnemonic, *_ = operation.split(".")
    suffix = mnemonic[-2:]
    if mnemonic not in OPS and mnemonic[:-2] in OPS and suffix in CONDITIONS:
        return mnemonic[:-2], CONDITIONS[suffix]
    return mnemonic, None


def branch_target(operands):
    return int(operands.split()[-1 if "<" not in operands else -2], 16) if "," in operands else int(operands.split()[0], 16)


def reachable(elf, start, end, tail_calls):
    pending = [start]
    seen = {}
    while pending:
        leader = pending.pop()
        if leader in seen:
            continue
        if not start <= leader < end:
            raise ValueError(f"Unexpected branch target {leader:#x} in {start:#x}–{end:#x}")
        for address, size, operation, operands in decode(elf, leader, end):
            if address in seen:
                break
            seen[address] = (address, size, operation, operands)
            instruction, condition = operation_parts(operation)
            if instruction in ("b", "cbz", "cbnz"):
                target = branch_target(operands)
                if target not in tail_calls:
                    pending.append(target)
                if instruction == "b" and not condition:
                    break
            if not condition and (
                (instruction == "bx" and operands == "lr")
                or (instruction == "pop" and operands.endswith("pc}"))
            ):
                break
        else:
            raise ValueError(f"Missing return for function at {start:#x}")
    return [seen[address] for address in sorted(seen)]


def value(operand):
    if operand.startswith("#"):
        return operand[1:]
    if ", lsl #" in operand:
        register, shift = operand.split(", lsl #")
        return f"({register} << {shift})"
    return operand


def memory_location(operands):
    match = ADDRESS.fullmatch(operands)
    if not match:
        raise ValueError(f"Unsupported memory address {operands}")
    base, offset = match.groups()
    return base, int(offset or "0", 0)


def fword(binary, address):
    constant, = struct.unpack_from("<f", binary, address - CODE)
    return constant.hex() + "f"


def code_word(binary, model, address):
    word, = struct.unpack_from("<I", binary, address - CODE)
    if RAM <= word < RAM + model.state_words * 4:
        return f"(uintptr_t)((uint8_t *)state + {word - RAM})"
    if model.table_start <= word < model.table_end:
        return f"(uintptr_t)((const uint8_t *)stock_constants + {word - model.table_start})"
    if CODE <= word < CODE + len(binary):
        raise ValueError(f"Unmapped code pointer {word:#x}")
    if RAM <= word < RAM + 0x1800:
        raise ValueError(f"Unmapped state address {word:#x}")
    return f"{word:#010x}u"


def instruction(binary, model, address, operation, operands, calls):
    if operation.startswith("it"):
        return ""
    op, condition = operation_parts(operation)
    items = re.split(r",\s*(?![^\[\{]*[\]\}])", operands)
    dst = items[0]
    if address in (model.on_load, model.data_load):
        target = "on" if address == model.on_load else "data"
        line = f"{dst} = (uintptr_t){target};"
    elif op in ("push", "vpush", "vpop", "nop"):
        return ""
    elif op == "pop":
        line = "return;" if operands.endswith("pc}") else ""
    elif op == "bx" and operands == "lr":
        line = "return;"
    elif op in ("add", "sub", "addw", "subw") and dst == "sp":
        return ""
    elif op in MEMORY:
        base, offset = memory_location(items[1])
        if base == "pc":
            literal = ((address + 4) & ~3) + offset
            rhs = fword(binary, literal) if op == "vldr" else code_word(binary, model, literal)
            line = f"{dst} = {rhs};"
        else:
            pointer_type = "ScalarWord" if MEMORY[op] == "uint32_t" else MEMORY[op]
            lhs = f"*({pointer_type} *)({base} + ({offset}))"
            line = f"{lhs} = {dst};" if op.startswith(("str", "vstr")) else f"{dst} = {lhs};"
            if len(items) == 3:
                line += f" {base} += {value(items[2])};"
    elif op in ("ldrd", "strd"):
        register, pointer = items[1:]
        base, offset = memory_location(pointer)
        lhs = f"(ScalarWord *)({base} + ({offset}))"
        line = (f"{{ ScalarWord *pair = {lhs}; {dst} = pair[0]; {register} = pair[1]; }}"
                if op == "ldrd" else f"{{ ScalarWord *pair = {lhs}; pair[0] = {dst}; pair[1] = {register}; }}")
    elif op == "vmov":
        rhs = items[1]
        if rhs.startswith("#"):
            rhs = rhs[1:] + "f" if "." in rhs else rhs[1:] + ".0f"
        elif dst.startswith("s") and (rhs.startswith("r") or rhs == "lr"):
            rhs = f"from_bits({rhs})"
        elif rhs.startswith("s") and (dst.startswith("r") or dst == "lr"):
            rhs = f"to_bits({rhs})"
        line = f"{dst} = {rhs};"
    elif op in ("vmul", "vnmul", "vadd", "vsub", "vdiv"):
        operator = {"vmul": "*", "vnmul": "*", "vadd": "+", "vsub": "-", "vdiv": "/"}[op]
        sign = "-" if op == "vnmul" else ""
        line = f"{dst} = {sign}({items[1]} {operator} {items[2]});"
    elif op in ("vmla", "vmls", "vnmla", "vnmls"):
        operator = "+" if op in ("vmla", "vnmls") else "-"
        accumulator = f"-{dst}" if op.startswith("vn") else dst
        line = f"{dst} = {accumulator} {operator} ({items[1]} * {items[2]});"
    elif op == "vneg":
        line = f"{dst} = -{items[1]};"
    elif op == "vabs":
        line = f"{dst} = __builtin_fabsf({items[1]});"
    elif op.startswith("vsel"):
        selector = CONDITIONS[op[-2:]]
        line = f"{dst} = ({selector}) ? {items[1]} : {items[2]};"
    elif op == "vcvt":
        rhs = {
            "vcvt.f32.u32": f"(float)to_bits({items[1]})",
            "vcvt.f32.s32": f"(float)(int32_t)to_bits({items[1]})",
            "vcvt.s32.f32": f"from_bits((uint32_t)(int32_t){items[1]})",
        }[operation]
        line = f"{dst} = {rhs};"
    elif op in ("vcmp", "vcmpe"):
        rhs = items[1] if items[1] != "#0" else "0.0f"
        line = (f"fn = {dst} < {rhs}; fz = {dst} == {rhs}; "
                f"fv = ({dst} != {dst}) || ({rhs} != {rhs}); fc = {dst} >= {rhs} || fv;")
    elif op == "vmrs":
        line = "n = fn; z = fz; c = fc; v = fv;"
    elif op in ("mov", "movs", "mvn"):
        complement = "~(uint32_t)" if op == "mvn" else ""
        line = f"{dst} = {complement}{value(items[1])};"
        if op == "movs":
            line += f" z = {dst} == 0; n = (int32_t){dst} < 0;"
    elif op in ("add", "adds", "addw", "sub", "subs", "subw"):
        kind = op[:3]
        lhs = items[1] if len(items) > 2 else dst
        rhs = value(", ".join(items[2:]) if len(items) > 2 else items[1])
        operator = "+" if kind == "add" else "-"
        line = f"{dst} = {lhs} {operator} ({rhs});"
        if op.endswith("s"):
            line = f"flags_{kind}({lhs}, {rhs}, &n, &z, &c, &v); " + line
    elif op in ("cmp", "cmn"):
        kind = "sub" if op == "cmp" else "add"
        line = f"flags_{kind}({dst}, {value(', '.join(items[1:]))}, &n, &z, &c, &v);"
    elif op in ("b", "cbz", "cbnz"):
        if op in ("cbz", "cbnz"):
            condition = f"{dst} {'!=' if op == 'cbnz' else '=='} 0"
        target = branch_target(operands)
        line = calls[target] + " return;" if target in calls else f"goto L{target:x};"
    elif op == "bl":
        line = calls[branch_target(operands)]
    elif op in ("vldmia", "vstmia") and len(items) == 2:
        base = dst.removesuffix("!")
        registers = [reg.strip() for reg in items[1].strip("{}").split(",")]
        transfers = []
        for index, register in enumerate(registers):
            sample = f"((float *){base})[{index}]"
            transfers.append(f"{register} = {sample};" if op == "vldmia" else f"{sample} = {register};")
        if dst.endswith("!"):
            transfers.append(f"{base} += {len(registers)} * sizeof(float);")
        line = " ".join(transfers)
    else:
        raise ValueError(f"Unsupported instruction {address:#x}: {operation} {operands}")
    return f"if ({condition}) {{ {line} }}" if condition and line else line


def emit_function(binary, elf, model, start, end, signature, inputs, calls, scratch=0):
    rows = reachable(elf, start, end, calls)
    statements = [(addr, instruction(binary, model, addr, op, args, calls), f"{op} {args}")
                  for addr, _, op, args in rows]
    targets = {target for _, line, _ in statements for target in re.findall(r"goto L([0-9a-f]+)", line)}
    variables = sorted(set(REGISTERS.findall(" ".join(line for _, line, _ in statements))))
    result = [f"static void {signature}", "{"]
    for ctype, pattern in (("uintptr_t", r"r\d+|lr|sp"), ("float", r"s\d+"), ("int", r"[nzcv]|f[nzcv]")):
        decls = [f"{var} = {inputs.get(var, '0')}" for var in variables if re.fullmatch(pattern, var)]
        if decls:
            result.append(f"    {ctype} " + ", ".join(decls) + ";")
    if scratch:
        result.extend((f"    _Alignas(8) float scratch[{scratch}];", "    sp = (uintptr_t)scratch;"))
    for address, line, original in statements:
        if f"{address:x}" in targets:
            result.append(f"L{address:x}:")
        if line:
            result.append(f"    {line} /* {address:#x}: {original} */")
    result.extend(("}", ""))
    return "\n".join(result)


PREAMBLE = """#include "ampero_effect.h"

#pragma clang fp contract(off)

typedef uint32_t ScalarWord __attribute__((may_alias));

static inline uint32_t to_bits(float value)
{
    union { float f; uint32_t u; } bits = {.f = value};
    return bits.u;
}

static inline float from_bits(uint32_t value)
{
    union { float f; uint32_t u; } bits = {.u = value};
    return bits.f;
}

static inline void flags_sub(uint32_t a, uint32_t b, int *n, int *z, int *c, int *v)
{
    uint32_t result = a - b;
    *n = (int32_t)result < 0;
    *z = result == 0;
    *c = a >= b;
    *v = ((a ^ b) & (a ^ result)) >> 31;
}

static inline void flags_add(uint32_t a, uint32_t b, int *n, int *z, int *c, int *v)
{
    uint32_t result = a + b;
    *n = (int32_t)result < 0;
    *z = result == 0;
    *c = result < a;
    *v = (~(a ^ b) & (a ^ result)) >> 31;
}
"""


def emit_exponential(binary, address):
    # Common normal range used by the waveshapers, which call with -15 <= x <= 0.
    # Locate the table operands using the Thumb PC at the three ADD instructions.
    def table(pc_ldr_pool, add_address):
        offset, = struct.unpack_from("<I", binary, pc_ldr_pool - CODE)
        return ", ".join(fword(binary, offset + add_address + 4 + 4 * i) for i in range(4))

    lookup = (table(address + 0x1D4, address + 0x96),
              table(address + 0x1CC, address + 0x7A),
              table(address + 0x1D0, address + 0x86))
    constants = [fword(binary, address + offset) for offset in (0x1B0, 0x1B4, 0x1B8, 0x1BC, 0x1C0, 0x1C4, 0x1C8, 0x1DC)]
    # The helper is shared byte-for-byte up to its PC-relative table addresses.
    return f"""
static float stock_exp(float x)
{{
    static const float correction[4] = {{{lookup[0]}}};
    static const float base[4] = {{{lookup[1]}}};
    static const float slope[4] = {{{lookup[2]}}};
    const uint32_t bits = to_bits(x);
    if ((bits << 1) < 0x67000000u)
        return 1.0f;
    float y = x * {constants[0]};
    y = (bits & 0x80000000u ? -0.5f : 0.5f) + y;
    const int n = (int)y;
    const float multiple = (float)n;
    x = x - multiple * {constants[1]};
    x = x - multiple * {constants[2]};
    float p = {constants[4]} + x * {constants[3]};
    p = {constants[5]} + x * p;
    p = {constants[6]} + x * p;
    p = p * x;
    unsigned index = (unsigned)n & 3u;
    float q = base[index] + slope[index] * p;
    q = q + correction[index];
    const float scale = from_bits((uint32_t)({constants[7]} + (float)(n >> 2) * 8388608.0f));
    return scale * q;
}}
"""


def emit_tangent(binary, entry):
    # The presence control supplies 850–8850 Hz at 44.1 kHz, so the
    # argument stays in the first reduction interval of the stock tangent.
    coefficients = [fword(binary, entry + offset) for offset in range(0x148, 0x160, 4)]
    start, linear, *rest = coefficients
    lines = [f"    float p = {linear} + x2 * {start};"]
    lines.extend(f"    p = {coefficient} + x2 * p;" for coefficient in rest)
    body = "\n".join(lines)
    return f"""
static float stock_tan(float x)
{{
    const float x2 = x * x;
{body}
    p = p * x2;
    return x + x * p;
}}
"""


def emit_presence(binary, model):
    # This helper consumes only the stock presence control. Capture the six
    # binary32 state words it sets for each raw value from the MCU.
    import emulate as em
    from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_WRITE
    from unicorn.arm_const import UC_ARM_REG_PC

    emulator = em.EffectEmulator(binary, "AMP")
    rows = []
    writes = {}
    inputs = {}

    def capture_input(machine, _address, _size, _data):
        inputs[20], = struct.unpack("<I", machine.mem_read(RAM + 20, 4))

    def capture_store(machine, _access, address, size, value, _data):
        if model.presence_start <= machine.reg_read(UC_ARM_REG_PC) < model.presence_end:
            if size != 4 or address & 3 or address >= RAM + model.state_words * 4:
                raise ValueError(f"Unexpected presence store at {address:#x}")
            writes[address - RAM] = value

    emulator.m.hook_add(UC_HOOK_CODE, capture_input, begin=model.presence_start, end=model.presence_start)
    emulator.m.hook_add(UC_HOOK_MEM_WRITE, capture_store, begin=RAM, end=RAM + model.state_words * 4 - 1)
    knobs = list(model.defaults)
    offsets = None
    for index in range(256):
        writes.clear()
        inputs.clear()
        knobs[1] = index
        emulator.init(knobs)
        row = inputs | writes
        if len(row) != 6 or offsets is not None and set(row) != set(offsets):
            raise ValueError(f"Unexpected presence state for raw knob {index}: {sorted(row)}")
        offsets = sorted(row)
        rows.append("    {" + ", ".join(f"{row[offset]:#010x}u" for offset in offsets) + "},")

    table = "\n".join(rows)
    stores = "\n".join(f"    state[{offset // 4}] = from_bits(presence_coefficients[knob][{i}]);"
                       for i, offset in enumerate(offsets))
    return f"""
/* Presence coefficients calculated by the stock updater at every raw setting. */
static const uint32_t presence_coefficients[256][6] = {{
{table}
}};

static void update_presence(uint16_t knob)
{{
{stores}
}}
"""


def regenerate(stem, model):
    path = be.STOCK / "AMP" / f"{stem}.bin"
    binary = path.read_bytes()
    digest = hashlib.sha256(binary).hexdigest()
    if digest != model.digest:
        raise ValueError(f"Stock image {path.name} has an unexpected SHA-256 ({digest})")
    _, init, process, _, _ = struct.unpack_from("<5I", binary)
    name = stem.split("_", 1)[1]
    calls = {0x300B2: "memmove((void *)r0, (const void *)r1, r2);",
             model.clear_address: "memset((void *)r0, 0, r1);",
             model.tone_start: "update_tone();",
             model.exp_address: "s0 = stock_exp(s0);"}
    if model.tangent_address:
        calls[model.tangent_address] = ("s0 = stock_lfo_tan(s0);" if model.tangent_reduction
                                         else "s0 = stock_tan(s0);")
    if model.presence_start:
        calls[model.presence_start] = "update_presence(knob[1]);"
        calls[0x302C8] = "s0 = stock_lfo(s0, true);"
        calls[0x30A7C] = "s0 = stock_lfo(s0, false);"
    if model.smooth_presence:
        calls[model.presence_start] = "update_presence();"
        calls[0x30418] = "s0 = stock_gain_pow10(s1);"
        calls[0x30C0C] = "s0 = stock_lfo_tan(s0);"
    if model.extra_tone:
        calls[model.extra_tone[0]] = "update_fixed_tone();"
    words = [fword(binary, address) for address in range(model.table_start, model.table_end, 4)]
    table = "\n".join("    " + ", ".join(words[i:i+4]) + "," for i in range(0, len(words), 4))
    output = [f"/* C transcription of AMP/{path.name}. SHA-256: {digest}. */", PREAMBLE,
              f"static float state[{model.state_words}];\n",
              f"static const float stock_constants[] = {{\n{table}\n}};\n"]
    if model.presence_start or model.tangent_reduction:
        output.append('#include "../stock_lfo.h"')
    if model.presence_start:
        if model.smooth_presence:
            output.append('#include "../gatedboost_fx1/gated_boost_math.h"')
        else:
            output.append(emit_presence(binary, model))
    if model.exp_address:
        output.append(emit_exponential(binary, model.exp_address))
    if model.tangent_address and not model.tangent_reduction:
        output.append(emit_tangent(binary, model.tangent_address))
    with tempfile.TemporaryDirectory() as temporary:
        elf = Path(temporary) / "amp.elf"
        subprocess.run([be.tool("llvm-objcopy"), "-I", "binary", "-O", "elf32-littlearm",
                        "--rename-section", ".data=.text,alloc,load,code,readonly", str(path), str(elf)], check=True)
        if model.smooth_presence:
            output.append(emit_function(binary, elf, model, model.presence_start, model.presence_end,
                                        "update_presence(void)", {}, calls))
        output.append(emit_function(binary, elf, model, model.tone_start, model.tone_end, "update_tone(void)",
                                    {}, calls, model.tone_scratch_words))
        if model.extra_tone:
            entry, end = model.extra_tone
            output.append(emit_function(binary, elf, model, entry, end, "update_fixed_tone(void)", {}, calls))
        output.append(emit_function(binary, elf, model, init & ~1, process & ~1,
                                    "init(uint16_t *knob, uint16_t *tap)", {"r0": "(uintptr_t)knob"}, calls))
        output.append(emit_function(binary, elf, model, process & ~1, model.process_end,
                                    "process(float *data, uint16_t count, volatile uint16_t *knob,\n"
                                    "                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)",
                                    {"r0": "(uintptr_t)data", "r1": "count", "r2": "(uintptr_t)knob"},
                                    calls, model.scratch_words))
    output.append("AMPERO_EFFECT(init, process);\n")
    directory = be.CUSTOM / f"{name.lower()}_amp"
    directory.mkdir(exist_ok=True)
    (directory / "amp.c").write_text("\n".join(output), encoding="utf-8")
    metadata = {
        "name": name, "groups": ["AMP"], "sources": ["amp.c"], "rewrite_of": f"AMP/{path.name}",
        "params": [{"name": label, "max": 100, "default": default}
                   for label, default in zip(model.labels, model.defaults)],
    }
    (directory / "effect.json").write_text(json.dumps(metadata, indent=2) + "\n", encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("models", choices=list(MODELS), nargs="*")
    for stem in parser.parse_args().models or MODELS:
        regenerate(stem, MODELS[stem])


if __name__ == "__main__":
    main()
