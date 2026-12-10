"""Generate causal Blackman-windowed sinc coefficients for the device wrapper."""
import math
from pathlib import Path
import sys

TAPS = 32


def table(phases, cutoff):
    for phase in range(phases):
        values = []
        for k in range(TAPS):
            x = k - 15 + phase / phases
            sinc = math.sin(math.pi * x * cutoff) / (math.pi * x) if x else cutoff
            window = 0.42 - 0.5 * math.cos(2 * math.pi * k / (TAPS - 1))
            window += 0.08 * math.cos(4 * math.pi * k / (TAPS - 1))
            values.append(sinc * window)
        total = sum(values)
        yield "{ " + ", ".join((v / total).hex() + "f" for v in values) + " }"


def generate(path):
    with path.open("w", encoding="utf-8") as out:
        out.write("#ifndef NAM_SRC_TABLE_STORAGE\n#define NAM_SRC_TABLE_STORAGE\n#endif\n")
        for name, phases, cutoff in (("up", 160, 0.93), ("down", 147, 0.93 * 147/160)):
            out.write(f"static const float nam_src_{name}[{phases}][{TAPS}] NAM_SRC_TABLE_STORAGE = {{\n")
            for row in table(phases, cutoff):
                out.write("    " + row + ",\n")
            out.write("};\n")


if __name__ == "__main__":
    generate(Path(sys.argv[1]))
