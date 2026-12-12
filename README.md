# AmperoMini-CFW

Unofficial, non-commercial custom firmware for the Hotone Ampero Mini. This project is not produced, tested, endorsed or supported by Hotone. For the original firmware source, visit [Hotone's repository](https://github.com/hotonelabs/AmperoMini).

Free Chain makes the nine effect slots independently assignable. This build adds touch editing and Home shortcuts, a native tuner, a USB bank for 25 user IRs and 10 NAM A2 Lite models, and a selection of Chlorine-derived effects. Noise Red can retain its learned profile across power cycles. Global → About shows DSP and Free Chain memory usage without detailed timing logs. No model weights, ready-to-flash firmware, or USB updater package are included.

![Ampero Mini V2.2 vs. AmperoMini-CFW (Japanese)](vanilla-comparison-ja.png)

## Build

Install Python 3.12, Arm GNU Toolchain **14.3.Rel1** (with newlib) and LLVM **19.1.7** (clang, lld and llvm-objcopy). Put the executables on your PATH.

1. Download and extract the [official source snapshot](https://github.com/hotonelabs/AmperoMini/archive/91f5bf41f339546ab7d4e5cbfa44ff04d2040564.zip) in a separate directory. The import command copies only the required files after verifying SHA-256. Check any applicable terms on those files before using them.
2. From the root of this repository, run the following (use `py -3` instead of `python` if necessary on Windows).

```sh
python Tools/import_official_inputs.py "/path/to/extracted/official/source"
python Tools/build_firmware.py --tuned-build --chlorine-preview --nam-bank --build-dir build/cfw
```

The result is `build/cfw/Ampero_Mini_USB.bin`. The build never writes to your pedal. Back up presets and IRs and verify that you have a recovery method first. Do not assume preset compatibility between this build and any other custom build. The tuned build uses the DSP cycle counter (independent of optional `--audio-profile` developer diagnostics) to let audio finish before it runs small CHR Denoise Learn tasks. Re-Learn keeps the existing profile active until the new one is ready; if it cannot finish in time, it keeps the previous profile. The Denoise Learn scheduler was tested on an Ampero Mini in a separate development build. The Nimbus and Pitch Shift optimizations retain their original controls and latency; their peak instruction counts improved in software checks, but on-device performance has not yet been measured.

## Controls and PC tools

- On the device, open Free Chain. Tap a slot and choose a category/model, tap a parameter to edit, and use **Apply** to audition the chain. **Save patch** saves a user preset. Factory patches are read-only.
- **Home → CTRL/EXP** assigns CTRL 1–3 to a Free Chain slot for **On / Off** or **Start LEARN** on CHR Denoise / CHR Noise Red. Hold the left footswitch to swap between the previous-preset shortcut and CTRL 1 (default switch setup). A short press runs the selected action.
- The same screen assigns Home 1–3 and an expression pedal (volume or one parameter, heel/toe range, and curve). **Save patch** retains the assignments in a user patch. Back up before saving if you may return to earlier firmware: older builds cannot reliably read the latest saved group after this format upgrade.
- To see supported files and upload options for [NAM A2 Lite](Effects/nam_a2/README.md) and user IRs, run `python Effects/nam_a2/nam_usb.py --help` or `python Tools/ir_usb.py --help`. The upload tools require a local MIDI backend.
- [Response Lab](Tools/response_lab/README.md) measures individual effects using the build's ELF files on your PC. No pedal or firmware update is needed to use it.

## Terms

The Hotone code is subject to the [official non-commercial Source Available license](LICENSE) and [official disclaimer](DISCLAIMER_EN.md). See [third-party notices](THIRD_PARTY_NOTICES.md). No trademark endorsement or broader rights are implied.
