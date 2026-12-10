"""Transcribe the normal and top boost inputs of the Voxy30HW amplifier."""

from regenerate_fuzz import generate


CALLS = {
    0x300B2: "memmove((void *)r0, (const void *)r1, r2);",
    0x3012C: "memset((void *)r0, 0, r1);",
    0x302F8: "s0 = stock_lfo(s0, true);",
    0x307A0: "s0 = stock_drive_exp(s0);",
    0x30D4C: "s0 = stock_gain_pow10(s1);",
    0x313B0: "s0 = stock_lfo(s0, false);",
    0x31540: "s0 = stock_lfo_tan(s0);",
}


def main():
    generate(
        "Voxy30HWNorm", 3, None, 0x33310, 0x3268C,
        "73fa453a6ff7bbdd23a2574217416511d60d24fd2d41a51235fa35edc80e6f7f",
        group="AMP", filename="amp.c", state_words=0x28C // 4,
        lut_words=(0x33BB4 - 0x33310) // 4,
        params=[("Volume", 100, 25), ("Tone Cut", 100, 50), ("Master", 100, 80),
                ("Bright", 1, 1)],
        header="../baseman_math.h", calls=CALLS,
        helpers={0x3268C: ("update_tone_cut", 0x32796),
                 0x327B0: ("initialize_filter", 0x3284C)},
        stack_args={"r9, [sp, #0x78]": "r9 = (uintptr_t)on;",
                    "r0, [sp, #0x40]": "r0 = (uintptr_t)data;"},
        # The stock init synthesizes the fixed pole as (float)exp(-log(9)/441).
        init_replacements={0x31CB4: (0x31CE0, "r0 = 0x3f7eba4au;")},
    )
    generate(
        "Voxy30HWTB", 11, None, 0x338F4, 0x32A9C,
        "ee231a99405d1cad245dd8e43b55a40af35fdfba6e9cd6f15d1a391238dddbf9",
        group="AMP", filename="amp.c", state_words=0x314 // 4,
        lut_words=(0x34198 - 0x338F4) // 4,
        params=[("Volume", 100, 50), ("Tone Cut", 100, 50), ("Master", 100, 50),
                ("Bass", 100, 50), ("Treble", 100, 50), ("Char", 1, 0)],
        header="../baseman_math.h", calls=CALLS,
        helpers={0x32A9C: ("update_tone_cut", 0x32BA6),
                 0x32BC0: ("initialize_tone", 0x32D16),
                 0x32D94: ("initialize_filter", 0x32E30)},
        stack_args={"r9, [sp, #0x78]": "r9 = (uintptr_t)on;",
                    "r1, [sp, #0x40]": "r1 = (uintptr_t)data;"},
        init_replacements={0x31D58: (0x31D84, "r0 = 0x3f7eba4au;")},
    )


if __name__ == "__main__":
    main()
