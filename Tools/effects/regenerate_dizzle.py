"""Regenerate C ports for the stock Dizzle amplifier family."""

import argparse

from regenerate_amplifiers import GAIN_TONE, Model, regenerate


MODELS = {
    "30_DizzleVHB": Model(
        "163eb1f62813bf099f8cce511405bd84d69ee923fe98c21f3243707826979290",
        0x31D98, 0x31DA4, 0x3214A, 0x370 // 4, 9, 0,
        0x3138E, 0x314EC, 0x32400, 0x32CA4,
        GAIN_TONE, (50, 50, 50, 40, 33, 65),
        presence_start=0x3228C, presence_end=0x323A8, smooth_presence=True,
    ),
    "31_DizzleVHS": Model(
        "1efa84efe924d2d4d7ce7595a3aa1a81c48c83645f220766e5a5bff043ef9400",
        0x31CC4, 0x31CC4, 0x3206A, 0x2F4 // 4, 9, 0,
        0x313D2, 0x315C0, 0x32320, 0x32BC4,
        GAIN_TONE, (50, 65, 50, 50, 27, 50),
        presence_start=0x321AC, presence_end=0x322C8, smooth_presence=True,
    ),
    "44_DizzleVHBPlus": Model(
        "661acc3e45dffaf4a81fa4cbc3503331a9dc513b38785a81132d590f43279fd9",
        0x31D90, 0x31D9C, 0x32142, 0x370 // 4, 9, 0,
        0x3138C, 0x314EC, 0x323F8, 0x32C9C,
        GAIN_TONE, (50, 50, 50, 50, 20, 65),
        presence_start=0x32284, presence_end=0x323A0, smooth_presence=True,
    ),
    "45_DizzleVHSPlus": Model(
        "fb2d09c2cb34fffa95332af4371f686a1924130033b7a7e9a62c99f5f99deae1",
        0x31CDC, 0x31CDC, 0x32082, 0x2F4 // 4, 9, 0,
        0x313D2, 0x315BC, 0x32338, 0x32BDC,
        GAIN_TONE, (50, 50, 50, 50, 20, 75),
        presence_start=0x321C4, presence_end=0x322E0, smooth_presence=True,
    ),
}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("models", choices=list(MODELS), nargs="*")
    args = parser.parse_args()
    for stem in args.models or MODELS:
        regenerate(stem, MODELS[stem])


if __name__ == "__main__":
    main()
