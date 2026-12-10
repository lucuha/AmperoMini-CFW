"""Regenerate the standalone C port of stock AMP slot 00."""

import hashlib
import json
from pathlib import Path
import struct
import subprocess
import tempfile

import build_effects as be
from emulate import EffectEmulator
from regenerate_amplifiers import PREAMBLE, RAM, Model, emit_function, fword


STEM = "00_TweedLux"
MODEL = Model(
    "9e2616351739b79346812a1b197900f8c290373782d97e09a40de4426e1937a0",
    0x3211E, 0x3213C, 0x32222, 0x1CC // 4, 0, 0,
    0x31AAC, 0, 0x32D20, 0x331C4,
    ("Volume", "Tone", "Output"), (33, 60, 50),
)


def initialized_coefficients(binary):
    """Read the fixed filters after the stock init computes their coefficients."""
    amp = EffectEmulator(binary, "AMP")
    coefficients = None
    for knob in range(256):
        amp.init([255 - knob, knob, knob])
        state = struct.unpack(f"<{MODEL.state_words}I", amp.m.mem_read(RAM, 4 * MODEL.state_words))
        # Control states precede the filters. The live tone coefficients are
        # computed by the separate tone updater, which is translated to C.
        fixed = {index: bits for index, bits in enumerate(state) if bits
                 and index >= 0x20 // 4 and not 0x90 // 4 <= index < 0xA8 // 4}
        if coefficients is None:
            coefficients = fixed
        elif fixed != coefficients:
            raise ValueError(f"Fixed filters depend on control setting {knob}")
    return coefficients


def emit_init(binary):
    coefficients = initialized_coefficients(binary)
    stores = "\n".join(f"    state[{index}] = from_bits({bits:#010x}u);" for index, bits in coefficients.items())
    return f"""
static void init(uint16_t *knob, uint16_t *tap)
{{
    (void)tap;
    state[0] = 0.0f;
    state[1] = 0.0f;
    state[3] = stock_constants[ampero_bound_knob8(knob[0])];
    state[5] = stock_constants[ampero_bound_knob8(knob[1])];
    state[7] = (float)ampero_bound_knob8(knob[2]) * stock_constants[256];

    /* Initialize fixed filter coefficients and clear the filter histories. */
    memset(&state[8], 0, sizeof state - 8 * sizeof(float));
{stores}
    update_tone();
}}
"""


def main():
    stock_path = be.STOCK / "AMP" / f"{STEM}.bin"
    binary = stock_path.read_bytes()
    digest = hashlib.sha256(binary).hexdigest()
    if digest != MODEL.digest:
        raise ValueError(f"Stock image {stock_path.name} has an unexpected SHA-256 ({digest})")
    process = struct.unpack_from("<I", binary, 8)[0] & ~1
    const_words = [fword(binary, addr) for addr in range(MODEL.table_start, MODEL.table_end, 4)]
    table = "\n".join("    " + ", ".join(const_words[i:i + 4]) + "," for i in range(0, len(const_words), 4))
    calls = {
        0x300B2: "memmove((void *)r0, (const void *)r1, r2);",
        0x30650: "s0 = stock_drive_exp(s0);",
    }
    with tempfile.TemporaryDirectory() as temporary:
        elf = Path(temporary) / "amp.elf"
        subprocess.run([be.tool("llvm-objcopy"), "-I", "binary", "-O", "elf32-littlearm",
                        "--rename-section", ".data=.text,alloc,load,code,readonly", stock_path.name, str(elf)],
                       cwd=stock_path.parent, check=True)
        tone_code = emit_function(binary, elf, MODEL, MODEL.tone_start, MODEL.tone_end,
                                  "update_tone(void)", {}, {})
        process_code = emit_function(binary, elf, MODEL, process, MODEL.process_end,
                                     "process(float *data, uint16_t count, volatile uint16_t *knob,\n"
                                     "                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)",
                                     {"r0": "(uintptr_t)data", "r1": "count"}, calls)
        # The stock AMP MCU sends these three 0..100 UI values on the
        # DSP wire as 0..255. Bound their original reads, including the two
        # values used as table indices, rather than moving the reads.
        for index, (address, reg) in enumerate(((0x31AA0, "r1"), (0x31ABC, "r1"),
                                                (0x31ACC, "r0"))):
            original = f"{reg} = *(uint16_t *)(r2 + ({index * 2})); /* {address:#x}: ldrh"
            replacement = f"{reg} = ampero_bound_knob8(knob[{index}]); /* {address:#x}: ldrh"
            if process_code.count(original) != 1:
                raise ValueError(f"Expected one knob load at {address:#x}")
            process_code = process_code.replace(original, replacement)

    name = STEM.split("_", 1)[1]
    directory = be.CUSTOM / f"{name.lower()}_amp"
    directory.mkdir(exist_ok=True)
    output = [f"/* C transcription of AMP/{stock_path.name}. SHA-256: {digest}. */", PREAMBLE,
              '#include "../stock_drive_exp.h"', f"\nstatic float state[{MODEL.state_words}];\n",
              f"static const float stock_constants[] = {{\n{table}\n}};\n", tone_code,
              emit_init(binary), process_code, "AMPERO_EFFECT(init, process);\n"]
    (directory / "amp.c").write_text("\n".join(output), encoding="utf-8")
    metadata = {
        "name": name, "groups": ["AMP"], "sources": ["amp.c"], "rewrite_of": f"AMP/{stock_path.name}",
        "params": [{"name": label, "max": 100, "default": default}
                   for label, default in zip(MODEL.labels, MODEL.defaults)],
    }
    (directory / "effect.json").write_text(json.dumps(metadata, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
