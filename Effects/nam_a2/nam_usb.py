"""List and upload models to the experimental Ampero Mini NAM bank over USB MIDI."""
import argparse
import json
from pathlib import Path
import secrets
import struct
import sys
import time
import zlib

from import_model import COUNT, load, pack_for_device

PREFIX = [0x7d, ord("A"), ord("M"), ord("N"), 1]
BEGIN, DATA, COMMIT, INFO = range(1, 5)
NAME = 24
CHUNK = 48
SLOTS = 10


class Refused(ValueError):
    def __init__(self, cmd, slot, status):
        self.status = status
        super().__init__(f"slot {slot}: device refused command {cmd} (status {status})")


def capacity(exchange):
    try:
        exchange(INFO, SLOTS, secrets.randbelow(128))
    except Refused as err:
        if err.status == 1:
            return 4  # Previous USB bank firmware rejects INFO for slot 10.
        raise
    return SLOTS


def encode(data):
    return [n for byte in data for n in (byte & 15, byte >> 4)]


def transfer(exchange, slot, name, weights, verify=False):
    model = struct.pack(f"<{COUNT}f", *pack_for_device(weights))
    label = name.encode("ascii", errors="replace")[:NAME - 1]
    label = bytes(c if 32 <= c <= 126 else 63 for c in label).strip() or b"NAM"
    tag = secrets.randbelow(128)
    exchange(BEGIN, slot, tag, 0, list(label.ljust(NAME, b"\0")))
    for offset in range(0, len(model), CHUNK):
        exchange(DATA, slot, tag, offset, encode(model[offset:offset+CHUNK]))
    crc = zlib.crc32(model)
    try:
        exchange(COMMIT, slot, tag, 0, encode(struct.pack("<I", crc)))
    except TimeoutError:
        if not verify:
            raise
        # The write may already be durable if its reply was dropped.
    if verify:
        expected = (crc, label.decode("ascii"))
        if exchange(INFO, slot, tag) != expected:
            raise ValueError(f"slot {slot}: unable to verify the saved model after commit")
        return expected[1]



def exchange_midi(mido, port_in, port_out, timeout):
    def exchange(cmd, slot, tag=0, offset=0, payload=()):
        header = [cmd, slot, tag, offset & 127, offset >> 7]
        port_out.send(mido.Message("sysex", data=PREFIX + header + list(payload)))
        expected = tuple(PREFIX + [cmd | 0x40] + header[1:])
        end = time.monotonic() + timeout
        while time.monotonic() < end:
            msg = port_in.poll()
            if msg is None:
                time.sleep(0.002)
                continue
            if msg.type != "sysex" or len(msg.data) < 11 or msg.data[:10] != expected:
                continue
            status = msg.data[10]
            if status == 0:
                if cmd != INFO:
                    if len(msg.data) == 11:
                        return None
                    continue
                if len(msg.data) < 20 or any(x > 15 for x in msg.data[11:19]):
                    continue
                crc = sum(x << (4*i) for i, x in enumerate(msg.data[11:19]))
                return crc, bytes(msg.data[19:]).decode("ascii")
            if status == 3 and cmd == INFO:
                return None
            raise Refused(cmd, slot, status)
        raise TimeoutError(f"slot {slot}: no acknowledgement for command {cmd} at offset {offset}")
    return exchange


def default_port(names):
    matches = [n for n in names if "ampero" in n.casefold()]
    if len(matches) != 1:
        raise ValueError("select the Ampero Mini MIDI ports explicitly with --input and --output")
    return matches[0]


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--input", help="MIDI input from the pedal")
    p.add_argument("--output", help="MIDI output to the pedal")
    p.add_argument("--timeout", type=float, default=10)
    sub = p.add_subparsers(dest="command", required=True)
    sub.add_parser("ports")
    sub.add_parser("list")
    upload = sub.add_parser("upload")
    upload.add_argument("first_slot", type=int, choices=range(1, SLOTS + 1))
    upload.add_argument("files", nargs="+", type=Path)
    upload.add_argument("--replace", action="store_true", help="allow replacing occupied slots")
    args = p.parse_args()
    try:
        import mido
        if not 0 < args.timeout <= 60:
            raise ValueError("--timeout must be greater than zero and at most 60 seconds")
        models = []
        if args.command == "upload":
            if args.first_slot + len(args.files) - 1 > SLOTS:
                raise ValueError("the files do not fit in slots 1–10")
            # Validate every file before opening a MIDI connection or changing a slot.
            models = [(f.stem, load(json.loads(f.read_text(encoding="utf-8")))) for f in args.files]
        if args.command == "ports":
            print("Inputs:", *mido.get_input_names(), sep="\n  ")
            print("Outputs:", *mido.get_output_names(), sep="\n  ")
            return
        with mido.open_input(args.input or default_port(mido.get_input_names())) as inp:
            with mido.open_output(args.output or default_port(mido.get_output_names())) as out:
                send = exchange_midi(mido, inp, out, args.timeout)
                size = capacity(send)
                if args.command == "list":
                    for slot in range(1, size + 1):
                        item = send(INFO, slot)
                        print(f"{slot}: {item[1] if item else '(empty)'}")
                    return
                slots = range(args.first_slot, args.first_slot + len(models))
                if slots[-1] > size:
                    raise ValueError(f"connected firmware only supports NAM slots 1–{size}")
                if not args.replace:
                    occupied = [slot for slot in slots if send(INFO, slot) is not None]
                    if occupied:
                        raise ValueError(f"occupied slots {occupied}; use --replace to overwrite")
                for slot, (name, weights) in zip(slots, models):
                    name = transfer(send, slot, name, weights, verify=True)
                    print(f"{slot}: {name}", flush=True)
    except (ImportError, RuntimeError, EOFError, ValueError, TypeError, struct.error,
            KeyError, AttributeError, OverflowError, OSError) as exc:
        p.exit(1, f"NAM USB: {exc}\n")


if __name__ == "__main__":
    main()
