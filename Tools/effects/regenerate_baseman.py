"""Transcribe the normal and bright input versions of the Baseman amplifier."""

from regenerate_fuzz import generate

MODELS = {
    "01_BasemanNorm": ("c2fbbccd58fe903428d1120550fb3194ffa9461de043df2eba3c3b013dbb5496",
                       0, (28, 50, 50, 35, 50, 60)),
    "10_BasemanBright": ("d2a822c5dafee8dd5979f7fc6a71d41cf0556e345ae468002b1ab8f327e725f3",
                         8, (50, 60, 35, 40, 65, 40)),
}


def main():
    for stem, (digest, offset, defaults) in MODELS.items():
        slot, name = stem.split("_")
        tone = 0x323CC - offset
        presence = 0x32618 - offset
        tables = 0x3317C - offset
        labels = ("Volume", "Presence", "Output", "Bass", "Middle", "Treble")
        generate(
            name, int(slot), None, tables, tone, digest, group="AMP", filename="amp.c",
            params=list(zip(labels, [100] * len(labels), defaults)),
            lut_words=(0x33E20 - 0x3317C) // 4, state_words=0x220 // 4,
            header="../baseman_math.h",
            helpers={tone: ("update_tone", presence), presence: ("update_presence", 0x326B4 - offset)},
            stack_args={"r8, [sp, #0x78]": "r8 = (uintptr_t)on;",
                        "r0, [sp, #0x40]": "r0 = (uintptr_t)data;"},
            # The pole is synthesized entirely from constants: (float)exp(-log(9)/441).
            init_replacements={0x31AAE: (0x31ADA, "r0 = 0x3f7eba4au;")},
            calls={
                0x300B2: "memmove((void *)r0, (const void *)r1, r2);",
                0x3012C: "memset((void *)r0, 0, r1);",
                0x302F8: "s0 = stock_lfo(s0, true);",
                0x307A0: "s0 = stock_drive_exp(s0);",
                0x30D4C: "s0 = stock_gain_pow10(s1);",
                0x313B0: "s0 = stock_lfo(s0, false);",
            },
        )


if __name__ == "__main__":
    main()
