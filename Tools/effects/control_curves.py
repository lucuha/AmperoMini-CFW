"""Generate compact stock control curves, rejecting any loss of binary32 precision."""
import struct


def quantize(values, scale):
    result = []
    for v in values:
        integer = round(v * scale)
        if not 0 <= integer <= scale or struct.pack("<f", integer / scale) != struct.pack("<f", v):
            raise ValueError("control curve is not exactly representable on the selected grid")
        result.append(integer)
    return result


def crier_header(values):
    fixed = quantize(values, 100000)
    split = next((i for i, v in enumerate(fixed) if v >= 65536), len(fixed))
    if fixed != sorted(fixed) or len(fixed) != 256:
        raise ValueError("expected an increasing 256-entry curve")
    lines = ["/* Generated from stock Crier by Tools/effects/regenerate_wah.py. */",
             "static const uint16_t crier_rate_fixed[256] = {"]
    for offset in range(0, 256, 12):
        lines.append("    " + ", ".join(str(n & 65535) for n in fixed[offset:offset + 12]) + ",")
    lines += ["};", "", "static inline float crier_rate_curve(unsigned rate)",
              "{", "    /* Exactly rounded binary32 division; multiplication by 1e-5f is not equivalent. */",
              "    const unsigned n = rate > 255u ? 255u : rate;",
              f"    const unsigned raw = crier_rate_fixed[n] + (n >= {split}u ? 65536u : 0u);",
              "    return (float)raw / 100000.0f;", "}", ""]
    return "\n".join(lines)


def jazz_header(volume, tone):
    lines = ["/* Generated from stock JazzClean by Tools/effects/regenerate_jazz_curves.py. */"]
    for name, values in (("volume_and_bass_curve", volume), ("middle_and_treble_curve", tone)):
        fixed = quantize(values, 1000000)
        if len(fixed) != 256:
            raise ValueError("expected a 256-entry curve")
        lines += [f"static const uint8_t {name}[256][3] = {{"]
        for offset in range(0, 256, 4):
            lines.append("    " + ", ".join("{%d,%d,%d}" % (n & 255, n >> 8 & 255, n >> 16)
                                             for n in fixed[offset:offset + 4]) + ",")
        lines += ["};", ""]
    lines += ["static inline float jazz_curve(const uint8_t curve[256][3], unsigned index)",
              "{", "    /* All 20 bits are exact in float before the correctly rounded division. */",
              "    const uint8_t *p = curve[index > 255u ? 255u : index];",
              "    const unsigned raw = (unsigned)p[0] | (unsigned)p[1] << 8 | (unsigned)p[2] << 16;",
              "    return (float)raw / 1000000.0f;", "}", ""]
    return "\n".join(lines)
