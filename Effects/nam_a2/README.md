# NAM A2 Lite on Ampero Mini (experimental)

Free chain can run one enabled native NAM A2 Lite block in any of its nine
positions. A C engine runs the 48 kHz model and resamples between the pedal's
44.1 kHz and the model's 48 kHz. It does not convert the capture to SoundClone.
Use the experimental ten-slot USB bank below.

## 1. Choose a model

Use a `.nam` file you are allowed to use. The importer accepts the supported
v0.7.0, 48 kHz, 3-channel Lite WaveNet shape, either standalone or as the Lite
submodel of the standard A2 Lite/Full container. It does not run Full. A1,
LSTM, other sample rates or different network shapes are not supported, even
if the filename ends in `.nam`. No captures are bundled.

## Upload models over USB

1. Build and install the experimental firmware with the usual recovery and
   backup precautions. The bank does not require embedding a model.

   ```powershell
   py -3 Tools/build_firmware.py --tuned-build --chlorine-preview --nam-bank --build-dir build/cfw
   py -3 -m pip install mido python-rtmidi
   ```

2. Close Ampero Editor or any other application using the pedal MIDI ports.
   Connect the pedal directly over USB. List the slots and upload one or more
   compatible files in order starting at the selected slot:

   ```powershell
   py -3 Effects/nam_a2/nam_usb.py list
   py -3 Effects/nam_a2/nam_usb.py upload 1 "C:\Models\Clean.nam" "C:\Models\Drive.nam"
   ```

   Use `ports` if automatic selection fails, then set `--input` and
   `--output` before `list` or `upload`. Use `--replace` only to replace occupied
   slots. Each successful model commits independently; if a later file fails,
   earlier confirmed slots stay updated. The PC validates each .nam file and
   sends packed coefficients rather than the original JSON.

3. In the pedal's **Free chain**, change a block's category to **NAM**, use the
   model arrows to select a file name, then tap **Apply** to hear it. Use
   **Presets** to save the draft. A preset remembers the **slot number**;
   replacing a model changes what all presets using that slot will load.
   An already active chain keeps its old weights until Apply or recall.
   The firmware no longer embeds a model at build time. Old presets
   referencing the embedded model (ID 0) report that the preset is
   unsupported and are not remapped. Recreate those presets using a USB slot.
   Existing USB models in slots 1–4 keep their original flash addresses.
   The current uploader detects earlier four-slot USB-bank firmware.

This is an experimental feature, not support in the stock editor. Models
are stored separately from stock presets, factory/legacy user IRs and
SoundClone. Factory reset clears the bank along with other user data.
Keep the original .nam files: preservation during stock rollback/reflashing
and real USB and power-loss behavior still require physical-device testing.
The flash journal, host uploader and DSP switch are tested in simulation.
If power fails while writing the very first page, a partially programmed
header may not be identifiable as a NAM record. The firmware refuses to
erase unidentified data. Use another slot rather than retrying on a
blocked slot; clearing the user bank with a factory reset also clears stock
user presets and other user data, so back them up before considering it.
Uploads and moving between two NAM presets take time; apply when not
performing until switching latency has been measured on the pedal.

## Cortex-M7 performance

The upload tool packs model weights for the inference loop. The tuned
Cortex-M7 firmware groups loads and stores in the convolution, activation,
output FIR, and history-copy paths. The polyphase converter still uses
the same coefficients, latency, and 44.1/48 kHz rates. The model format,
upload procedure, and saved NAM slots are unchanged.

The optimization was checked against the previous implementation with
synthetic model/stream tests. The Cortex-M7 hot paths retain their
per-accumulator operation order. Compare actual pedal DSP usage with
the same NAM model and chain; emulated instruction counts do not
measure real-time margin on the device.

## Verification for developers

```sh
python3 Effects/nam_a2/import_model.py model.nam model_weights.h
python3 Effects/nam_a2/test_nam_a2.py
python3 Effects/nam_a2/test_device_rate.py
```

The importer preserves upstream weight order as float32 C literals. Scalar
inference and sample-rate conversion have host reference tests, and the linked
DSP is exercised in emulation. This does not establish official-runtime
numerical parity or physical-device real-time performance. The current preview starts
NAM with zero-filled history on Apply; it does not prewarm the network as
some desktop NAM runtimes do. Allow a brief settling period when comparing
preset recall.

Reference: the [NAM Core implementation](https://github.com/sdatkinson/NeuralAmpModelerCore/blob/2563c0fd4cb1f9ce457d89a761738ea15097e1f3/NAM/wavenet/a2_fast.cpp).
