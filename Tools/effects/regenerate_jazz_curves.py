"""Extract the two stock JazzClean control curves and write their compact header."""
from pathlib import Path
import struct
from control_curves import jazz_header


ROOT = Path(__file__).resolve().parents[2]


def generate():
    data = (ROOT / "Effects/stock/AMP/04_JazzClean.bin").read_bytes()
    return jazz_header(*(struct.unpack_from("<256f", data, start) for start in (0x14d4, 0x18d4)))


if __name__ == "__main__":
    (ROOT / "Effects/custom/jazzclean_amp/knob_curves.h").write_text(generate(), encoding="utf-8")
