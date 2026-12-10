"""将 Ampero Mini 的 MCU、DSP 应用和出厂资源打包为 USB 升级固件。
Pack the Ampero Mini MCU and DSP applications and factory resources into a USB firmware image.
"""

import argparse
from contextlib import contextmanager
from datetime import date
import hashlib
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
from tempfile import TemporaryDirectory, mkdtemp


PROJECT_ROOT = Path(__file__).resolve().parents[1]
BIN_DIR = PROJECT_ROOT / "Tools" / "Bin"
OUTPUT_DIR = PROJECT_ROOT / "Tools" / "Output"
FACTORY_IR = BIN_DIR / "SysWavIR.bin"
FACTORY_BANK = BIN_DIR / "SysBank.bin"
APP_HEADER = struct.Struct("<7I")
APP_FLASH_START = 0x80000
USB_HEADER = struct.Struct("<4sIHBBHH16s16s")
SEGMENT_TABLE = struct.Struct("<8I")
MCU_APP_CAPACITY = (384 + 512 + 5 * 1024) * 1024
DSP_APP_CAPACITY = 5 * 1024 * 1024
DSP_SECTOR_SIZE = 4096
UPDATE_FRAME_DATA_SIZE = 90
DSP_COMPATIBLE_TAIL_SIZE = 4068
IR_CAPACITY_BEFORE_DISPLAY_FLAGS = (384 - 8) * 1024
BANK_CAPACITY = 480 * 1024


def check_effects():
    """Refuse to pack when the effect sources no longer match Effects/selection.json."""
    script = PROJECT_ROOT / "Tools" / "effects" / "build_effects.py"
    result = subprocess.run([sys.executable, str(script), "--check"], capture_output=True, text=True)
    if result.returncode:
        message = (result.stderr or result.stdout).strip()
        raise ValueError(f"{message}\nRun Tools/build_effects.cmd, rebuild both Keil projects, then pack again "
                         "(or pass --skip-effects-check)")


def project_version():
    config = PROJECT_ROOT / "MainMCU" / "Config" / "config.h"
    match = re.search(rb'^\s*#\s*define[ \t]+VERSIONS[ \t]+"([^"\r\n]+)"', config.read_bytes(), re.MULTILINE)
    if not match:
        raise ValueError(f"cannot read VERSIONS from {config}; use --version to specify it")
    return match.group(1).decode("ascii")


def parse_version(version):
    match = re.fullmatch(r"([VB])([0-9]+)\.([0-9]+)(?:\.([0-9]+))?", version.upper())
    if not match:
        raise ValueError("expected a version such as V2.2 or B2.2.1")
    prefix, major, minor, patch = match.groups()
    numbers = (int(major), int(minor), int(patch or 0))
    if max(numbers) > 255:
        raise ValueError("each version component must be between 0 and 255")
    release_type = 3 if prefix == "V" else 1
    return release_type, *numbers


def read_segment(path, limit, output):
    if path.resolve() == output:
        raise ValueError(f"output would overwrite input file {path}")
    with path.open("rb") as source:
        data = source.read(limit + 1)
    if not data:
        raise ValueError(f"empty input file: {path}")
    if len(data) > limit:
        raise ValueError(f"input exceeds available flash space ({limit} bytes): {path}")
    return data


def build_application(name, capacity, output):
    directory = PROJECT_ROOT / name / "Project" / "Build" / "Objects" / (name + ".bin")
    available = capacity - APP_HEADER.size
    rom = read_segment(directory / "VECTOR_ROM_MP_0x00000000", available, output)
    sdram = read_segment(directory / "VOIDEO_MEMORY_SDRAM_Name_0x800000000", available - len(rom), output)
    return application_image(rom, sdram, capacity)


def application_image(rom, sdram, capacity):
    if not rom or not sdram or APP_HEADER.size + len(rom) + len(sdram) > capacity:
        raise ValueError("invalid application segments or capacity exceeded")
    rom_start = APP_FLASH_START + APP_HEADER.size
    header = APP_HEADER.pack(
        rom_start, len(rom), rom_start + len(rom), len(sdram),
        0x55555555, 0xAAAAAAAA, 0xA5A5A5A5,
    )
    return header + rom + sdram


def dsp_usb_segment(image):
    if not image:
        raise ValueError("empty DSP application")
    size = len(image)
    while size <= DSP_APP_CAPACITY:
        frame_count = (size + UPDATE_FRAME_DATA_SIZE - 1) // UPDATE_FRAME_DATA_SIZE
        bytes_before_last_frame = (frame_count - 1) * UPDATE_FRAME_DATA_SIZE
        sectors_already_sent = max(0, (bytes_before_last_frame - 1) // DSP_SECTOR_SIZE)
        final_bytes = size - sectors_already_sent * DSP_SECTOR_SIZE
        announced_sectors = size // DSP_SECTOR_SIZE + int(frame_count % DSP_SECTOR_SIZE != 0)
        if 0 < final_bytes <= DSP_SECTOR_SIZE and sectors_already_sent + 1 == announced_sectors:
            return image + b"\xff" * (size - len(image))

        padding = (DSP_COMPATIBLE_TAIL_SIZE - size) % DSP_SECTOR_SIZE
        size += padding or DSP_SECTOR_SIZE
    raise ValueError("DSP image and USB transfer padding exceed the 5 MiB DSP slot")


def build_package(version_fields, segments):
    release_type, major, minor, patch = version_fields
    mcu, dsp, ir, bank = segments
    segments = (mcu, dsp_usb_segment(dsp), ir, bank)
    offset = SEGMENT_TABLE.size
    entries = []
    for segment in segments:
        entries.extend((offset, len(segment)))
        offset += len(segment)
    payload = SEGMENT_TABLE.pack(*entries) + b"".join(segments)
    header = USB_HEADER.pack(
        b"FRMW", len(payload), release_type, minor, major, 0, sum(payload) & 0xFF,
        b"Ampero Mini", bytes((1, patch)),
    )
    return header + payload


@contextmanager
def packaging_lock(directory=None):
    directory = directory or OUTPUT_DIR
    directory.mkdir(parents=True, exist_ok=True)
    with (directory / ".pack_usb.lock").open("a+b") as lock:
        try:
            if os.name == "nt":
                import msvcrt
                lock.seek(0)
                msvcrt.locking(lock.fileno(), msvcrt.LK_NBLCK, 1)
            else:
                import fcntl
                fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except (BlockingIOError, PermissionError) as error:
            raise ValueError("another USB packaging run is in progress") from error
        yield


def publish_artifacts(staged):
    """Replace prepared files together, restoring prior outputs on failure.

    Each staged file must be on the same filesystem as its destination.
    Keep the old on-disk package untouched until the new application files
    are published. If the final package rename fails, roll those back too.
    This is error recovery, not power-loss atomicity or a reader lock.
    """
    staged = list(staged)
    previous = {}
    backup_dirs = {}
    installed = []
    preserve_backups = False
    try:
        for _, destination in staged:
            if destination.is_symlink() or destination.is_file():
                parent = destination.parent
                if parent not in backup_dirs:
                    backup_dirs[parent] = Path(mkdtemp(prefix=".pack-previous-", dir=parent))
                backup = backup_dirs[parent] / destination.name
                shutil.copy2(destination, backup, follow_symlinks=False)
                previous[destination] = backup
            elif destination.exists():
                raise ValueError(f"output is not a regular file: {destination}")
        for source, destination in staged:
            source.replace(destination)
            installed.append(destination)
    except BaseException as error:
        rollback_errors = []
        for destination in reversed(installed):
            try:
                if destination in previous:
                    previous[destination].replace(destination)
                else:
                    destination.unlink()
            except OSError as failure:
                rollback_errors.append(str(failure))
        if rollback_errors:
            preserve_backups = True
            locations = ", ".join(str(p) for p in backup_dirs.values())
            raise OSError(f"publishing failed ({error}); rollback failed ({'; '.join(rollback_errors)}); "
                          f"remaining backups: {locations or 'none'}") from error
        raise
    finally:
        if not preserve_backups:
            for directory in backup_dirs.values():
                shutil.rmtree(directory, ignore_errors=True)


def pack_firmware(version, ir_path, bank_path, output):
    version_fields = parse_version(version)
    mcu_bin = BIN_DIR / "MainMCU.bin"
    dsp_bin = BIN_DIR / "MainDSP.bin"
    if output.suffix.lower() != ".bin":
        raise ValueError("output filename must end in .bin")
    if output in (mcu_bin.resolve(), dsp_bin.resolve(), FACTORY_IR.resolve(), FACTORY_BANK.resolve()):
        raise ValueError(f"output would overwrite a packaging input: {output}")
    if {ir_path.resolve(), bank_path.resolve()} & {mcu_bin.resolve(), dsp_bin.resolve()}:
        raise ValueError("factory resources must be separate from the generated application files")
    ir = read_segment(ir_path, IR_CAPACITY_BEFORE_DISPLAY_FLAGS, output)
    bank = read_segment(bank_path, BANK_CAPACITY, output)
    with packaging_lock():
        mcu = build_application("MainMCU", MCU_APP_CAPACITY, output)
        dsp = build_application("MainDSP", DSP_APP_CAPACITY, output)
        firmware = build_package(version_fields, (mcu, dsp, ir, bank))
        output.parent.mkdir(parents=True, exist_ok=True)
        BIN_DIR.mkdir(parents=True, exist_ok=True)
        with TemporaryDirectory(dir=output.parent) as usb_stage, TemporaryDirectory(dir=BIN_DIR) as app_stage:
            package = Path(usb_stage) / "firmware.bin"
            staged_mcu = Path(app_stage) / mcu_bin.name
            staged_dsp = Path(app_stage) / dsp_bin.name
            package.write_bytes(firmware)
            staged_mcu.write_bytes(mcu)
            staged_dsp.write_bytes(dsp)
            publish_artifacts(((staged_mcu, mcu_bin), (staged_dsp, dsp_bin), (package, output)))
    return firmware


def main():
    parser = argparse.ArgumentParser(description="Build an Ampero Mini USB firmware package.")
    parser.add_argument("--version", help="override the firmware version from MainMCU/Config/config.h")
    parser.add_argument("--ir", default=FACTORY_IR, type=Path, help="override the bundled factory IR")
    parser.add_argument("--bank", default=FACTORY_BANK, type=Path, help="override the bundled factory preset bank")
    parser.add_argument("--output", type=Path, help="output .bin path (default: Tools/Output/)")
    parser.add_argument("--skip-effects-check", action="store_true",
                        help="pack even if the effect sources do not match Effects/selection.json")
    args = parser.parse_args()

    try:
        if not args.skip_effects_check:
            check_effects()
        version = args.version or project_version()
        filename = f"Ampero_Mini_firmware_{version.upper()}_{date.today():%Y%m%d}.bin"
        output = args.output or OUTPUT_DIR / filename
        firmware = pack_firmware(version, args.ir, args.bank, output.resolve())
    except (OSError, ValueError) as error:
        parser.exit(1, f"{parser.prog}: {error}\n")
    print(f"{output} ({len(firmware):,} bytes)")
    print(f"SHA-256 {hashlib.sha256(firmware).hexdigest()}")


if __name__ == "__main__":
    main()
