"""Transcribe the BlackTwin and SuperStar amplifiers."""

from regenerate_fuzz import generate


COMMON_CALLS = {
    0x300B2: "memmove((void *)r0, (const void *)r1, r2);",
    0x3012C: "memset((void *)r0, 0, r1);",
    0x30650: "s0 = stock_drive_exp(s0);",
}


def main():
    generate(
        "BlackTwin", 2, None, 0x3251C, 0x318E4,
        "833a2c9aa6012a3d0f3b42f2141f13ac2916cd3f859f62713c7309447466e858",
        group="AMP", filename="amp.c", state_words=0x250 // 4,
        lut_words=(0x32DC0 - 0x3251C) // 4,
        params=[("Gain", 100, 35), ("Master", 100, 50), ("Bass", 100, 60),
                ("Middle", 100, 33), ("Treble", 100, 70), ("Bright", 1, 0)],
        header="../stock_drive_exp.h", calls=COMMON_CALLS,
        helpers={0x318E4: ("update_tone", 0x31A16)},
        stack_args={"r9, [sp, #0x70]": "r9 = (uintptr_t)on;",
                    "r1, [sp, #0x38]": "r1 = (uintptr_t)data;"},
        # The double-precision exp(-log(9)/441) is independent of the knobs.
        init_replacements={0x3101E: (0x3104A, "r0 = 0x3f7eba4au;")},
    )
    generate(
        "SuperStarClean", 6, None, 0x326A0, 0x31990,
        "1ea9bade5412fd2a75dc49edf0809660d9fca33ed823fff8d46d65f72dfee29f",
        group="AMP", filename="amp.c", state_words=0x254 // 4,
        lut_words=(0x33344 - 0x326A0) // 4,
        params=[("Gain", 100, 37), ("Presence", 100, 66), ("Master", 100, 50),
                ("Bass", 100, 50), ("Middle", 100, 40), ("Treble", 100, 67)],
        header="../stock_drive_exp.h", calls=COMMON_CALLS,
        helpers={0x31990: ("update_tone", 0x31AC2),
                 0x31B18: ("update_presence", 0x31BC6)},
        stack_args={"r10, [sp, #0x68]": "r10 = (uintptr_t)on;"},
        # The stock initializer computes the fixed pole once in double precision.
        init_replacements={0x30FFE: (0x3102A, "r0 = 0x3f7fbebau;")},
    )
    generate(
        "SuperStarDrive", 13, None, 0x32574, 0x31864,
        "4c2fc8153a6c9c64ccf5f81efa9d6cbaa209bdac197b3c75ec4a939657401b74",
        group="AMP", filename="amp.c", state_words=0x1E8 // 4,
        lut_words=(0x33A18 - 0x32574) // 4,
        params=[("Gain", 100, 40), ("Drive", 100, 50), ("Master", 100, 50),
                ("Bass", 100, 50), ("Middle", 100, 30), ("Treble", 100, 50)],
        header="../stock_drive_exp.h",
        calls={0x300B2: COMMON_CALLS[0x300B2], 0x30608: COMMON_CALLS[0x30650]},
        helpers={0x31864: ("update_tone", 0x31996),
                 0x319EC: ("update_drive", 0x31A9A)},
        stack_args={"r10, [sp, #0x60]": "r10 = (uintptr_t)on;"},
        init_replacements={0x30F1C: (0x30F48, "r0 = 0x3f7fbebau;")},
    )


if __name__ == "__main__":
    main()
