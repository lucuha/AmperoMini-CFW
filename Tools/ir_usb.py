"""Convert WAV cabinet impulse responses and manage the 25-slot Ampero Mini USB IR bank."""

import argparse
import math
from pathlib import Path
import secrets
import struct
import time
import unicodedata
import zlib

# mido includes the surrounding F0 / F7 bytes. Do not reuse the NAM prefix:
# this is a separate device storage area and protocol namespace.
PREFIX = (0x7D, 0x41, 0x49, 0x52, 0x01)
BEGIN, DATA, COMMIT, INFO = range(1, 5)
OK, BAD, IO, EMPTY = range(4)
SLOTS = 25
NAME_BYTES = 24
CHUNK_BYTES = 48
RATE = 44_100
FRAMES = 1024
DATA_BYTES = FRAMES * 4
Q23 = 1 << 23
FILTER_LOBES = 64


class Refused(ValueError):
    def __init__(self, command, slot, status):
        self.status = status
        super().__init__(f"slot {slot}: device refused command {command} (status {status})")


def radius_for(rate):
    return math.ceil(FILTER_LOBES / min(1, RATE / rate)) if rate != RATE else 0


def read_wave(path):
    """Return mono floating-point samples, reading only the needed IR prefix."""
    with path.open("rb") as source:
        source.seek(0, 2)
        file_size = source.tell()
        source.seek(0)
        riff = source.read(12)
        if len(riff) != 12 or riff[:4] != b"RIFF" or riff[8:] != b"WAVE":
            raise ValueError(f"{path}: expected a little-endian RIFF/WAVE file")
        end = 8 + struct.unpack_from("<I", riff, 4)[0]
        if not 12 <= end <= file_size:
            raise ValueError(f"{path}: truncated WAV")
        format_bytes = audio = None
        for _ in range(4096):
            if source.tell() == end:
                break
            if source.tell() + 8 > end:
                raise ValueError(f"{path}: truncated WAV chunk header")
            kind, size = struct.unpack("<4sI", source.read(8))
            start = source.tell()
            tail = start + size
            if tail > end:
                raise ValueError(f"{path}: truncated {kind!r} WAV chunk")
            if kind == b"fmt " and format_bytes is None:
                format_bytes = source.read(min(size, 40))
            elif kind == b"data" and audio is None:
                audio = start, size
            # Some encoders omit the pad byte after an odd final chunk.
            source.seek(tail if tail == end else tail + (size & 1))
        else:
            raise ValueError(f"{path}: too many WAV chunks")
        if audio is None or format_bytes is None or len(format_bytes) < 16:
            raise ValueError(f"{path}: WAV is missing format or audio data")
        form, channels, rate, _byte_rate, align, bits = struct.unpack_from("<HHIIHH", format_bytes)
        if form == 0xFFFE:
            if (len(format_bytes) < 40 or struct.unpack_from("<H", format_bytes, 16)[0] < 22
                    or format_bytes[28:40] != bytes.fromhex("00001000800000aa00389b71")):
                raise ValueError(f"{path}: unsupported WAVE_FORMAT_EXTENSIBLE subtype")
            valid_bits = struct.unpack_from("<H", format_bytes, 18)[0]
            if not 1 <= valid_bits <= bits:
                raise ValueError(f"{path}: invalid WAV valid-bit count")
            form = struct.unpack_from("<I", format_bytes, 24)[0]
        if not 1 <= rate <= 384_000 or channels not in (1, 2):
            raise ValueError(f"{path}: use mono/stereo WAV at 1–384000 Hz")
        width = bits // 8
        if (form, bits) not in ((1, 8), (1, 16), (1, 24), (1, 32), (3, 32), (3, 64)):
            raise ValueError(f"{path}: unsupported WAV encoding (use integer PCM or IEEE float)")
        if align != channels * width or audio[1] % align:
            raise ValueError(f"{path}: incomplete WAV frame or invalid block alignment")
        frames = audio[1] // align
        if not frames:
            raise ValueError(f"{path}: empty WAV")
        # For the final retained output frame the filter may read slightly
        # past the truncation time. Keep that support, but don't load a long file.
        required = math.ceil((FRAMES - 1) * rate / RATE) + radius_for(rate) + 1
        source.seek(audio[0])
        count = min(frames, required) * align
        raw = source.read(count)
        if len(raw) != count:
            raise ValueError(f"{path}: truncated WAV sample data")
    if form == 3:
        unpacker = struct.Struct("<f" if bits == 32 else "<d")
        values = (value for (value,) in unpacker.iter_unpack(raw))
    elif bits == 8:
        values = ((byte - 128) / 128 for byte in raw)
    else:
        scale = 1 << (bits - 1)
        values = (int.from_bytes(raw[i:i + width], "little", signed=True) / scale
                  for i in range(0, len(raw), width))

    result = []
    for value in values:
        if not math.isfinite(value):
            raise ValueError(f"{path}: non-finite WAV sample in the used IR region")
        if channels == 1:
            result.append(value)
        else:
            right = next(values)
            if not math.isfinite(right):
                raise ValueError(f"{path}: non-finite WAV sample in the used IR region")
            result.append(0.5 * value + 0.5 * right)
    return rate, result


def resample(samples, rate):
    """Zero-extended, delay-compensated Blackman-windowed sinc, up to 1024 samples."""
    if rate == RATE:
        return samples[:FRAMES]
    radius = radius_for(rate)
    # Leave a transition band below the lower Nyquist frequency. Do not
    # renormalize the truncated source at a boundary: outside it is silence.
    cutoff = 0.94 * min(1, RATE / rate)
    out = []
    size = min(FRAMES, (len(samples) * RATE + rate - 1) // rate)
    for i in range(size):
        center, fraction = divmod(i * rate, RATE)
        f = fraction / RATE
        value = weight = 0.0
        for j in range(-radius + 1, radius + 1):
            x = j - f
            phase = math.pi * x / radius
            window = 0.42 + 0.5 * math.cos(phase) + 0.08 * math.cos(2 * phase)
            angle = math.pi * x * cutoff
            coeff = cutoff * window * (math.sin(angle) / angle if angle else 1.0)
            weight += coeff
            k = center + j
            if 0 <= k < len(samples):
                value += samples[k] * coeff
        out.append(value / weight)
    return out


def pack_q23(samples):
    """Pack int32 little-endian, saturated 24-bit signed with 23 fraction bits."""
    words = []
    for value in samples[:FRAMES]:
        if not math.isfinite(value):
            raise ValueError("WAV conversion produced a non-finite sample")
        # Clamp the input first to avoid overflow for out-of-range float WAVs.
        level = max(-1.0, min(1.0, value))
        words.append(max(-Q23, min(Q23 - 1, round(level * Q23))))
    words.extend([0] * (FRAMES - len(words)))
    return struct.pack(f"<{FRAMES}i", *words)


def convert(path):
    rate, samples = read_wave(path)
    return pack_q23(resample(samples, rate))


def pack_name(name):
    ascii_name = unicodedata.normalize("NFKD", name).encode("ascii", errors="ignore")
    ascii_name = bytes(c if 32 <= c <= 126 else 32 for c in ascii_name)
    label = ascii_name[:NAME_BYTES - 1].strip() or b"IR"
    return label.ljust(NAME_BYTES, b"\0")


def encode(payload):
    return tuple(nibble for byte in payload for nibble in (byte & 15, byte >> 4))


def transfer(exchange, slot, name, payload):
    """Write one prevalidated IR and require the device's saved CRC/name."""
    if not 1 <= slot <= SLOTS or len(payload) != DATA_BYTES:
        raise ValueError("IR slot or payload size out of range")
    label = pack_name(name)
    tag = secrets.randbelow(128)
    exchange(BEGIN, slot, tag, 0, label)
    for offset in range(0, DATA_BYTES, CHUNK_BYTES):
        exchange(DATA, slot, tag, offset, encode(payload[offset:offset + CHUNK_BYTES]))
    checksum = zlib.crc32(payload)
    try:
        exchange(COMMIT, slot, tag, 0, encode(struct.pack("<I", checksum)))
    except TimeoutError:
        # A lost reply doesn't prove that the write failed. Do not retry COMMIT.
        pass
    expected = checksum, label.rstrip(b"\0").decode("ascii")
    if exchange(INFO, slot, (tag + 1) & 127) != expected:
        raise ValueError(f"slot {slot}: saved IR did not match the expected CRC and name")
    return expected[1]


def exchange_midi(mido, port_in, port_out, timeout):
    def exchange(command, slot, tag, offset=0, payload=()):
        header = (command, slot, tag, offset & 127, offset >> 7)
        expected = PREFIX + (command | 0x40,) + header[1:]
        port_out.send(mido.Message("sysex", data=PREFIX + header + tuple(payload)))
        end = time.monotonic() + timeout
        while time.monotonic() < end:
            message = port_in.poll()
            if message is None:
                time.sleep(0.002)
                continue
            if message.type != "sysex":
                continue
            data = tuple(message.data)
            if len(data) < 11 or data[:10] != expected:
                continue
            code = data[10]
            if code != OK:
                if len(data) != 11:
                    continue
                if command == INFO and code == EMPTY:
                    return None
                raise Refused(command, slot, code)
            if command != INFO:
                if len(data) == 11:
                    return None
                continue
            name = data[19:]
            # The original ten slots can contain a full 24-byte legacy
            # name or a known occupied but unnamed record. Both have a CRC.
            if (len(data) < 19 or len(name) > NAME_BYTES or any(n > 15 for n in data[11:19])
                    or any(c < 32 or c > 126 for c in name)):
                continue
            fingerprint = sum(n << (4 * i) for i, n in enumerate(data[11:19]))
            return fingerprint, bytes(name).decode("ascii")
        raise TimeoutError(f"slot {slot}: no IR acknowledgement for command {command} at offset {offset}")
    return exchange


def default_port(names):
    matches = [name for name in names if "ampero" in name.casefold()]
    if len(matches) != 1:
        raise ValueError("select the Ampero Mini ports with --input and --output")
    return matches[0]


def browse(exchange, slots):
    """Inspect all target slots before any write. Random tags separate transactions."""
    return [exchange(INFO, slot, secrets.randbelow(128)) for slot in slots]


def upload_many(exchange, uploads, replace=False):
    """Preflight all target slots, then upload and verify each one in order."""
    uploads = list(uploads)
    slots = [slot for slot, _, _ in uploads]
    if (not slots or len(set(slots)) != len(slots) or any(not 1 <= slot <= SLOTS for slot in slots)
            or any(len(data) != DATA_BYTES for _, _, data in uploads)):
        raise ValueError("invalid IR upload slots or payload size")
    existing = browse(exchange, slots)
    occupied = [slot for slot, item in zip(slots, existing) if item is not None]
    if occupied and not replace:
        raise ValueError(f"occupied IR slots {occupied}; use --replace to overwrite")
    for slot, label, data in uploads:
        yield slot, transfer(exchange, slot, label, data)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--input", help="MIDI input from the Ampero Mini")
    parser.add_argument("--output", help="MIDI output to the Ampero Mini")
    parser.add_argument("--timeout", type=float, default=10, help="acknowledgement timeout in seconds")
    sub = parser.add_subparsers(dest="command", required=True)
    sub.add_parser("ports", help="print MIDI port names")
    sub.add_parser("list", help="print all 25 IR slots with their CRCs")
    offline = sub.add_parser("convert", help="write a 4096-byte Q23 payload without accessing MIDI")
    offline.add_argument("wav", type=Path)
    offline.add_argument("file", type=Path)
    upload = sub.add_parser("upload", help="upload consecutive WAV files to custom slots 1–25")
    upload.add_argument("first_slot", type=int)
    upload.add_argument("files", nargs="+", type=Path)
    upload.add_argument("--replace", action="store_true", help="allow replacing occupied slots")
    upload.add_argument("--name", help="override the slot name when uploading one file")
    args = parser.parse_args(argv)
    try:
        if args.command == "convert":
            data = convert(args.wav)
            with args.file.open("xb") as output:
                output.write(data)
            print(f"{args.file} ({len(data)} bytes, CRC32 {zlib.crc32(data):08x})")
            return 0
        if not 0 < args.timeout <= 60:
            raise ValueError("--timeout must be greater than zero and at most 60 seconds")
        uploads = []
        if args.command == "upload":
            if not 1 <= args.first_slot <= args.first_slot + len(args.files) - 1 <= SLOTS:
                raise ValueError("the files do not fit in IR slots 1–25")
            if args.name is not None and len(args.files) != 1:
                raise ValueError("--name can only be used when uploading one WAV")
            # Validate/convert every WAV before opening MIDI or modifying any slot.
            uploads = [(args.first_slot + i, args.name or path.stem, convert(path))
                       for i, path in enumerate(args.files)]
        try:
            import mido
        except ImportError as error:
            raise ValueError("USB commands require mido and a MIDI backend (pip install mido python-rtmidi)") from error
        if args.command == "ports":
            print("Inputs:", *mido.get_input_names(), sep="\n  ")
            print("Outputs:", *mido.get_output_names(), sep="\n  ")
            return 0
        with mido.open_input(args.input or default_port(mido.get_input_names())) as inp:
            with mido.open_output(args.output or default_port(mido.get_output_names())) as out:
                send = exchange_midi(mido, inp, out, args.timeout)
                if args.command == "list":
                    for slot, item in enumerate(browse(send, range(1, SLOTS + 1)), 1):
                        if item is None:
                            print(f"{slot}: (empty)")
                        else:
                            fingerprint, label = item
                            print(f"{slot}: {label or '(unnamed)'} ({fingerprint:08x})")
                else:
                    for slot, name in upload_many(send, uploads, replace=args.replace):
                        print(f"{slot}: {name}", flush=True)
        return 0
    except (ImportError, RuntimeError, EOFError, ValueError, TypeError, struct.error, OverflowError, OSError) as error:
        parser.exit(1, f"IR USB: {error}\n")


if __name__ == "__main__":
    raise SystemExit(main())

