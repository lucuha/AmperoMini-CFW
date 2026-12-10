"""Transcribe the two stock Glacian amplifier models."""

from regenerate_fuzz import generate


MODELS = ("07_GlacianClean", "28_GlacianDrive")
CALLS = {
    0x300B2: "memmove((void *)r0, (const void *)r1, r2);",
    0x3012C: "memset((void *)r0, 0, r1);",
    0x302F8: "s0 = stock_lfo(s0, true);",
    0x307A0: "s0 = stock_drive_exp(s0);",
    0x30D4C: "s0 = stock_gain_pow10(s1);",
    0x313B0: "s0 = stock_lfo(s0, false);",
}


def main():
    generate(
        "GlacianClean", 7, None, 0x3343C, 0x327BC,
        "00fa09b5a7c61fe3c311cea4d7821f3e082615e09e1749656b20922e05329b11",
        group="AMP", filename="amp.c", state_words=0x304 // 4,
        lut_words=(0x33CE0 - 0x3343C) // 4,
        params=[("Gain", 100, 31), ("Presence", 100, 50), ("Master", 100, 50),
                ("Bass", 100, 50), ("Treble", 100, 50), ("Bright", 1, 0)],
        header="../baseman_math.h", calls=CALLS,
        helpers={0x327C0: ("update_tone", 0x32892),
                 0x328DC: ("initialize_presence", 0x32978)},
        stack_args={"r8, [sp, #0x78]": "r8 = (uintptr_t)on;",
                    "r0, [sp, #0x40]": "r0 = (uintptr_t)data;"},
        # The stock initializer evaluates this fixed pole in double precision.
        init_replacements={0x31BD0: (0x31BFC, "r0 = 0x3f7fbebau;")},
    )
    generate(
        "GlacianDrive", 28, None, 0x3371C, 0x32736,
        "2244380ea2a1c8b5b51b1e804532786861b97d82203c683d349af77f28760b95",
        group="AMP", filename="amp.c", state_words=0x2F0 // 4,
        lut_words=(0x343C0 - 0x3371C) // 4,
        params=[("Gain", 100, 50), ("Presence", 100, 50), ("Master", 100, 50),
                ("Bass", 100, 50), ("Middle", 100, 40), ("Treble", 100, 50)],
        header="../baseman_math.h", calls=CALLS,
        helpers={0x3273C: ("update_tone", 0x329DE),
                 0x32AAC: ("initialize_filters", 0x32B74),
                 0x32BBC: ("initialize_presence", 0x32C58)},
        stack_args={"r9, [sp, #0x78]": "r9 = (uintptr_t)on;",
                    "r0, [sp, #0x40]": "r0 = (uintptr_t)data;"},
        init_replacements={0x31BA4: (0x31BD0, "r0 = 0x3f7fbebau;")},
    )


if __name__ == "__main__":
    main()
