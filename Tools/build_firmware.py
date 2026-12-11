"""Build both Ampero Mini applications from source and package them without Keil."""
import argparse
import concurrent.futures
import hashlib
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import xml.etree.ElementTree as ET

import pack_usb
from firmware.archives import normalize_cmsis
from firmware.export_segments import read_segments

ROOT = Path(__file__).resolve().parents[1]
PORT = ROOT / "Tools" / "firmware"
TARGETS = ("MainMCU", "MainDSP")
ABI = ("-mcpu=cortex-m7", "-mthumb", "-mfpu=fpv5-d16", "-mfloat-abi=hard")


def project_inputs(name):
    """Reuse the checked-in project *as a manifest*. No Keil tools are invoked."""
    directory = ROOT / name / "Project"
    target = ET.parse(directory / (name + ".uvprojx")).find("./Targets/Target[TargetName='Firmware']")
    if target is None:
        raise ValueError(f"{name}: missing Firmware target")

    def path(value):
        return (directory / value.replace("\\", "/")).resolve()

    controls = target.find("./TargetOption/TargetArmAds/Cads/VariousControls")
    defines = ["-D" + re.sub(r"\s*=\s*", "=", d.strip())
               for d in controls.findtext("Define").split(",") if d.strip()]
    includes = ["-I" + str(path(i)) for i in controls.findtext("IncludePath").split(";") if i]
    sources, libraries, startups = [], [], []
    for group in target.findall("./Groups/Group"):
        if group.findtext("GroupOption/CommonProperty/IncludeInBuild") == "0":
            continue
        for f in group.findall("./Files/File"):
            if f.findtext("FileOption/CommonProperty/IncludeInBuild") == "0":
                continue
            file = path(f.findtext("FilePath"))
            if file.suffix.lower() in (".s", ".asm"):
                startups.append(file)
            elif file.suffix.lower() == ".lib":
                libraries.append(file)
            elif file.suffix.lower() == ".c":
                # A static data array textually included by memory_layout.c; in
                # the new build that TU includes the freshly generated C array.
                if file != ROOT / "Components/Effects/ADSP_Algor.c":
                    sources.append(file)
            elif f.findtext("FileType") in ("1", "2", "4", "8"):
                raise ValueError(f"{name}: unsupported project input {file}")
    if len(startups) != 1 or startups[0].name != "startup_MIMXRT1052.s":
        raise ValueError(f"{name}: unexpected startup sources: {startups}")
    # emWin is listed under the MCU linker's miscellaneous controls, not Files.
    for line in (target.findtext("./TargetOption/TargetArmAds/LDads/Misc") or "").splitlines():
        line = line.strip()
        if line.lower().endswith(".lib"):
            libraries.append(path(line))
        elif line and line != "--remove":
            raise ValueError(f"{name}: unsupported linker setting {line}")
    sources.extend((PORT / "startup.c", PORT / "runtime.c"))
    for file in sources + libraries:
        if not file.is_file():
            raise ValueError(f"{name}: missing project input {file}")
    return sources, libraries, defines + includes


def run(command, *, env=None):
    subprocess.run([str(arg) for arg in command], check=True, env=env)


def build_target(name, gcc, work, generated, jobs, flex=False, nam_bank=False, chlorine_preview=False, audio_profile=False, flex_primary=False, tuned=False, runtime=None):
    runtime = os.environ if runtime is None else runtime
    dest = work / name
    dest.mkdir()
    sources, libraries, options = project_inputs(name)
    # Keep the stock archive in the manifest for reference, not in GNU firmware.
    libraries = [lib for lib in libraries if lib.name != "tunerlib3.lib"]
    flags = [gcc, *ABI, "-std=gnu11", ("-O3" if tuned else "-O2") if name == "MainDSP" else "-Os",
             f"-ffile-prefix-map={ROOT}{os.sep}=", "-ffunction-sections", "-fdata-sections",
             "-fshort-enums", "-fno-strict-aliasing", "-fno-common",
             "-DAMPERO_GENERATED_EFFECTS=1", "-I" + str(generated), *options,
             # The audio CMSIS subset uses the common compiler intrinsics.
             "-I" + str(ROOT / "SDK/CMSIS/Include")]

    if flex_primary:
        flags += ["-DAMPERO_FLEX_PRIMARY=1"]
        if name == "MainMCU":
            sources += [ROOT / "MainMCU/Audio" / item for item in
                        ("legacy_flex_migration.c",)]
    if flex:
        flags += ["-DAMPERO_FLEX_CHAIN=1", "-I" + str(ROOT / "Components/Effects")]
        if name == "MainDSP":
            audio = ROOT / "MainDSP/Audio"
            sources += [audio / "flexible_overlay.c", audio / "flexible_runtime.c",
                        audio / "noise_profile_store.c",
                        generated / "flexible_catalog.c"]
            flags += ["-I" + str(audio), "-I" + str(ROOT / "Effects/sdk")]
        else:
            flags += ["-DAMPERO_IR_USB=1"]
            sources += [ROOT / "MainMCU/Audio/ir_usb_bank.c",
                        ROOT / "MainMCU/Audio/flexible_preset.c",
                        ROOT / "MainMCU/Audio/flexible_primary_store.c",
                        ROOT / "MainMCU/GUI/Screens/flexible_preset_screen.c"]

    if audio_profile:
        flags += ["-DAMPERO_AUDIO_PROFILE=1"]  # opt-in diagnostics, DSP and About
    if name == "MainDSP":
        flags += ["-DAMPERO_FLEX_DSP=1"]
        if flex_primary and chlorine_preview and runtime.get("AMPERO_DENOISE_ITCM") == "1":
            flags += ["-DAMPERO_DENOISE_ITCM=1"]
        if flex_primary and chlorine_preview and runtime.get("AMPERO_NR_BACKGROUND") == "1":
            flags += ["-DAMPERO_NR_BACKGROUND=1"]
    if chlorine_preview:
        flags += ["-DAMPERO_CHLORINE_PREVIEW=1"]
    if nam_bank:
        flags += ["-DAMPERO_FLEX_NAM=1", "-DAMPERO_NAM_BANK=1", "-I" + str(ROOT / "Effects/nam_a2")]
        if name == "MainDSP":
            flags += ["-DAMPERO_NAM_SRC_ITCM=1", "-DAMPERO_NAM_BATCH=1"]
            if tuned and runtime.get("AMPERO_NAM_RESIDUAL_FMA") == "1":
                flags += ["-DAMPERO_NAM_RESIDUAL_FMA=1", "-DAMPERO_NAM_FPV5_ACTIVATION=1"]
            if flex_primary:
                flags += ["-DAMPERO_NAM_FAST_DATA=1"]
            sources += [ROOT / "Effects/nam_a2" / f for f in ("nam_a2.c", "device_rate.c")]

        else:
            sources += [ROOT / "MainMCU/Audio/nam_bank.c"]

    def compile_one(source):
        obj = (dest / "obj" / source.relative_to(ROOT)).with_suffix(".o")
        obj.parent.mkdir(parents=True, exist_ok=True)
        run([*flags, "-c", source, "-o", obj])
        return obj

    print(f"{name}: compiling {len(sources)} C files", flush=True)
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        objects = list(pool.map(compile_one, sources))
    script = dest / "application.ld"
    run([gcc, "-E", "-P", "-x", "c", f"-DAMPERO_MCU={int(name == 'MainMCU')}",
         "-I" + str(ROOT / name / "Project/Memory"), PORT / "application.ld.S", "-o", script])
    libraries = [normalize_cmsis(lib, dest, gcc) if lib.name == "arm_cortexM7lfsp_math.lib"
                 else lib for lib in libraries]
    elf = dest / (name + ".elf")
    # A response file keeps Windows builds below the command-line length limit;
    # use forward slashes and quotes for GNU response file parsing.
    response = dest / "objects.rsp"
    response.write_text("\n".join('"' + p.as_posix().replace('"', '\\"') + '"'
                                  for p in objects), encoding="utf-8")
    run([gcc, *ABI, "-nostartfiles", "--specs=nosys.specs", "-Wl,--gc-sections", "-T", script,
         "-Xlinker", "-Map", "-Xlinker", dest / (name + ".map"), "-o", elf, "@" + str(response),
         "-Wl,--start-group", *libraries, "-lm", "-lc", "-lgcc", "-Wl,--end-group"])
    return read_segments(elf, name)


def build(gcc, directory, jobs, prefer_c=True, flex=False, nam_bank=False, chlorine_preview=False, audio_profile=False, flex_primary=False, tuned=False):
    if directory.resolve() == pack_usb.BIN_DIR.resolve():
        raise ValueError("build directory must not be Tools/Bin (contains release inputs)")
    # The tuned Free Chain build uses the linked profiling clock for the
    # audio-priority Denoise worker. Select both sides of the overlay ABI.
    runtime = {
        "AMPERO_NR_BACKGROUND": "1" if tuned and flex_primary and chlorine_preview else "0",
        "AMPERO_DENOISE_ITCM": "1" if tuned and flex_primary and chlorine_preview else "0",
        "AMPERO_NAM_RESIDUAL_FMA": "1" if tuned and nam_bank else "0",
    }
    directory.mkdir(parents=True, exist_ok=True)
    with pack_usb.packaging_lock(directory), tempfile.TemporaryDirectory(dir=directory) as tmp:
        work = Path(tmp)
        generated = work / "effects"
        selection_env = dict(os.environ, **runtime, AMPERO_CHLORINE_PREVIEW="1" if chlorine_preview else "0",
                             AMPERO_TUNED_BUILD="1" if tuned else "0")
        run([sys.executable, ROOT / "Tools/effects/build_effects.py",
             *(["--prefer-c"] if prefer_c else []), "--output-dir", generated, "--jobs", jobs], env=selection_env)
        if flex:
            run([sys.executable, ROOT / "Tools/effects/build_flexible_catalog.py",
                 "--jobs", jobs, generated / "flexible_catalog.c"], env=selection_env)
        folder = ROOT / "Effects/nam_a2"
        if nam_bank:
            run([sys.executable, folder / "gen_src.py", generated / "nam_a2_src_tables.h"])
        apps = []
        for name, capacity in zip(TARGETS, (pack_usb.MCU_APP_CAPACITY, pack_usb.DSP_APP_CAPACITY)):
            rom, sdram = build_target(name, gcc, work, generated, jobs, flex, nam_bank, chlorine_preview, audio_profile, flex_primary, tuned, runtime=runtime)
            app = pack_usb.application_image(rom, sdram, capacity)
            (work / name / (name + ".bin")).write_bytes(app)
            print(f"{name}: ITCM {len(rom):,}, SDRAM {len(sdram):,} bytes", flush=True)
            apps.append(app)
        out = directory / "Ampero_Mini_USB.bin"
        ir = pack_usb.read_segment(pack_usb.FACTORY_IR, pack_usb.IR_CAPACITY_BEFORE_DISPLAY_FLAGS, out)
        bank = pack_usb.read_segment(pack_usb.FACTORY_BANK, pack_usb.BANK_CAPACITY, out)
        data = pack_usb.build_package(pack_usb.parse_version(pack_usb.project_version()), (*apps, ir, bank))
        (work / out.name).write_bytes(data)
        artifacts = [(work / name / (name + ext), directory / (name + ext))
                     for name in TARGETS for ext in (".elf", ".map", ".bin")]
        pack_usb.publish_artifacts([*artifacts, (work / out.name, out)])
        print(f"{out} ({len(data):,} bytes); SHA-256 {hashlib.sha256(data).hexdigest()}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--gcc", default=os.environ.get("ARM_GCC", "arm-none-eabi-gcc"),
                        help="Arm GNU Toolchain GCC executable (or set ARM_GCC)")
    parser.add_argument("--build-dir", type=Path, default=ROOT / "build/gnu")
    parser.add_argument("-j", "--jobs", type=int, default=min(8, os.cpu_count() or 1))
    parser.add_argument("--use-selection", action="store_true",
                        help="use Effects/selection.json as-is instead of preferring the C ports")
    parser.add_argument("--flex-chain", action="store_true",
                        help="experimental on-device flexible chain and separate presets")
    parser.add_argument("--chlorine-preview", action="store_true",
                        help="append experimental Chlorine Multi ports (requires --flex-chain)")
    parser.add_argument("--nam-bank", action="store_true", help="enable experimental USB NAM bank")
    parser.add_argument("--tuned-build", action="store_true",
                        help="opt in to measured Cortex-M7 optimization for MainDSP and selected overlays")
    parser.add_argument("--audio-profile", action="store_true", help="opt in to detailed DSP timing/miss logs and their About readout")
    parser.add_argument("--legacy-layout", action="store_true",
                        help="retain the fixed placement as the default (recovery/comparison build)")
    args = parser.parse_args()
    primary = not (args.legacy_layout or args.use_selection)
    if primary:
        args.flex_chain = True
    if args.nam_bank and not args.flex_chain:
        parser.error("--nam-bank requires --flex-chain")
    if args.chlorine_preview and not args.flex_chain:
        parser.error("--chlorine-preview requires --flex-chain")
    if args.flex_chain and args.use_selection:
        parser.error("--flex-chain requires the C effects build")
    if args.jobs < 1:
        parser.error("--jobs must be positive")
    gcc = shutil.which(args.gcc)
    if not gcc:
        parser.error(f"compiler not found: {args.gcc}")
    try:
        build(gcc, args.build_dir.resolve(), args.jobs, prefer_c=not args.use_selection, flex=args.flex_chain, nam_bank=args.nam_bank, chlorine_preview=args.chlorine_preview, audio_profile=args.audio_profile, flex_primary=primary, tuned=args.tuned_build)
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        parser.exit(1, f"{parser.prog}: {error}\nNo new USB package was published.\n")


if __name__ == "__main__":
    main()
