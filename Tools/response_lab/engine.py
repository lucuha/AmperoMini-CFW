"""Run the shipped Free Chain firmware on the host, without booting peripherals."""
from concurrent.futures import ThreadPoolExecutor, as_completed
import json
import math
from pathlib import Path
import struct
from threading import Event, local
from tempfile import TemporaryDirectory

import numpy as np
import unicorn as uc
from unicorn import arm_const as a

RATE, BLOCK = 44100, 64
STOP, PACKET, STATUS, AUDIO, CHAIN = (0x20270000, 0x20271000, 0x20272000,
                                     0x20273000, 0x20274000)
# Emulator-only OCRAM, beyond the linked firmware's OCRAM extent.
BATCH_CODE, BATCH_AUDIO, BATCH_BLOCKS = 0x20250000, 0x20251000, 32
# Thumb stub assembled from render_batch.S; no toolchain needed at runtime.
BATCH_STUB = bytes.fromhex("70b504460d46164620468021b047012803d104f50074013df6d170bd")
NAMES = ("FX1", "Drive", "Amp", "Noise Gate", "CAB / IR", "EQ",
         "Modulation", "Delay", "Reverb", "NAM")
ELF = struct.Struct("<16sHHIIIIIHHHHHH")
PROGRAM = struct.Struct("<8I")
SECTION = struct.Struct("<10I")
SYMBOL = struct.Struct("<IIIBBH")


def cstring(data, start):
    return data[start:data.index(0, start)].decode("ascii", errors="replace")


class Image:
    def __init__(self, path):
        blob = path.read_bytes()
        h = ELF.unpack_from(blob)
        if h[0][:7] != b"\x7fELF\x01\x01\x01" or h[1:3] != (2, 40):
            raise ValueError(f"Expected linked ARM ELF32: {path}")
        self.segments = []
        for i in range(h[10]):
            kind, off, addr, _, size, *_ = PROGRAM.unpack_from(blob, h[5]+i*h[9])
            if kind == 1 and size:
                self.segments.append((addr, blob[off:off+size]))
        sections = [SECTION.unpack_from(blob, h[6]+i*h[11]) for i in range(h[12])]
        self.symbols = {}
        for _, kind, _, _, off, size, link, *_ in sections:
            if kind != 2:
                continue
            str_off, str_size = sections[link][4:6]
            strings = blob[str_off:str_off+str_size]
            for pos in range(off, off+size, SYMBOL.size):
                name, address, _, _, _, index = SYMBOL.unpack_from(blob, pos)
                if name and index:
                    self.symbols[cstring(strings, name)] = address
        if "__stack_top" not in self.symbols:
            raise ValueError(f"Unstripped firmware required: {path}")


class Cpu:
    def __init__(self, image, mcu=False):
        self.symbols = image.symbols
        self.cpu = m = uc.Uc(uc.UC_ARCH_ARM, uc.UC_MODE_THUMB | (uc.UC_MODE_MCLASS if mcu else 0))
        m.ctl_set_cpu_model(a.UC_CPU_ARM_CORTEX_M7 if mcu else a.UC_CPU_ARM_MAX)
        m.reg_write(a.UC_ARM_REG_C1_C0_2, 0xf00000)
        if not mcu:
            m.reg_write(a.UC_ARM_REG_FPEXC, 0x40000000)
        for address, size in ((0, 0x80000), (0x20000000, 0x80000), (0x20200000, 0x80000),
                              (0x80000000, 0x2000000), (0xe000e000, 0x2000)):
            m.mem_map(address, size)
        for address, data in image.segments:
            m.mem_write(address, data)
        m.mem_write(STOP, b"\xfe\xe7")

    def call(self, name, *args):
        return self.call_at(self.symbols[name], name, *args)

    def call_at(self, address, name, *args, limit=20_000_000):
        m = self.cpu
        for reg, val in zip((a.UC_ARM_REG_R0, a.UC_ARM_REG_R1, a.UC_ARM_REG_R2,
                             a.UC_ARM_REG_R3), (*args, 0, 0, 0, 0)):
            m.reg_write(reg, val & 0xffffffff)
        m.reg_write(a.UC_ARM_REG_SP, self.symbols["__stack_top"])
        m.reg_write(a.UC_ARM_REG_LR, STOP | 1)
        m.emu_start(address | 1, STOP, count=limit)
        if m.reg_read(a.UC_ARM_REG_PC) != STOP:
            raise ValueError(f"{name}: firmware routine did not return")
        return m.reg_read(a.UC_ARM_REG_R0)


class Controls(Cpu):
    def __init__(self, image):
        super().__init__(image, mcu=True)
        self.encoded = None
        addr = self.symbols["ADSP_FlexApply"] & ~1
        self.cpu.hook_add(uc.UC_HOOK_CODE, self.capture, begin=addr, end=addr)

    def capture(self, m, *_):
        self.encoded = struct.unpack("<20H", m.mem_read(m.reg_read(a.UC_ARM_REG_R0)+4, 40))
        m.reg_write(a.UC_ARM_REG_R0, 1)
        m.reg_write(a.UC_ARM_REG_PC, m.reg_read(a.UC_ARM_REG_LR))

    def slot(self, group, model):
        self.call("FlexPresetInit", CHAIN, 0)
        if self.call("FlexPresetSetModel", CHAIN, group, model) != 1:
            raise ValueError("This effect is not available in this firmware")
        return self.call("FlexPresetKnobCount", CHAIN)

    def name(self, address):
        if not address:
            return ""
        return cstring(self.cpu.mem_read(address, 96), 0)

    def catalog(self):
        results = []
        for g in range(9):
            for model in range(self.call("FlexPresetModelCount", g)):
                if not self.call("FlexPresetModelAvailable", g, model):
                    continue
                name = ("User IR %02d" % (model-59) if g == 4 and model >= 60 else
                        "Factory CAB %02d" % (model+1) if g == 4 else
                        self.name(self.call("GetAlgorName", g, model)).strip())
                results.append(dict(id=f"{g}:{model}", group=NAMES[g], name=name or str(model),
                                    asset="wav" if g == 4 else None))
        results.append(dict(id="9:1", group="NAM", name="NAM A2 Lite", asset="nam"))
        return results

    def prepare(self, group, model, values=None, edit=None):
        if group == 9:
            if values not in (None, []):
                raise ValueError("NAM has no onboard effect knobs")
            return [], (0,)*20, False
        n = self.slot(group, model)
        # Recover the firmware values, not the DSP's packed units.
        if values is not None:
            if not isinstance(values, list) or len(values) != n or any(
                    type(v) is not int or not 0 <= v <= 65535 for v in values):
                raise ValueError("Invalid parameter list")
            self.cpu.mem_write(CHAIN+4, struct.pack(f"<{n}H", *values))
        if edit is not None:
            if not isinstance(edit, list) or len(edit) != 2 or any(type(v) is not int for v in edit):
                raise ValueError("Invalid parameter edit")
            if not 0 <= edit[0] < n or not 0 <= edit[1] <= 65535:
                raise ValueError("Parameter edit out of bounds")
            self.call("FlexPresetChangeValue", CHAIN, *edit)
        params = []
        for i in range(n):
            lo = self.call("FlexPresetKnobMin", CHAIN, i)
            hi = min(65535, self.call("FlexPresetParamMax", CHAIN, i))
            if not lo <= hi:
                raise ValueError("Invalid firmware parameter bounds")
            value = struct.unpack("<H", self.cpu.mem_read(CHAIN+4+2*i, 2))[0]
            if not lo <= value <= hi:
                raise ValueError(f"Parameter {i+1} is outside its current firmware limits ({lo}–{hi})")
            name = self.name(self.call("FlexPresetKnobName", CHAIN, i))
            params.append(dict(label=name.strip() or f"Parameter {i+1}", low=lo, high=hi, value=value))
        self.encoded = None
        if self.call("FlexPresetApply", CHAIN) != 1 or self.encoded is None:
            raise ValueError("Firmware rejected these parameter values")
        return params, self.encoded, bool(self.call("FlexControlsFind", group, model))


def nibbles(value, length=4):
    return bytes(value >> (4*i) & 15 for i in range(length))


class Dsp(Cpu):
    def __init__(self, image, group, model, knobs, extended, asset, bpm):
        super().__init__(image)
        self.cpu.mem_write(BATCH_CODE, BATCH_STUB)
        self.token = 0
        self.image = image
        self.setup = group, model, knobs, extended, asset, bpm

    def clone(self):
        return Dsp(self.image, *self.setup)

    def send(self, address, payload):
        self.cpu.mem_write(PACKET, payload)
        self.call("flex_dsp_message", address, PACKET, len(payload))

    def status(self, prefix, expected):
        self.call("flex_dsp_reply", STATUS)
        status = bytes(self.cpu.mem_read(STATUS, 5))
        if status != bytes([expected])+prefix:
            raise ValueError(f"DSP declined the selected effect or controls (status {status[0]})")

    def reset(self):
        group, model, knobs, extended, asset, bpm = self.setup
        self.token += 1
        prefix = nibbles(self.token)
        # Deactivate first so the preview's control-only optimization cannot
        # keep earlier feedback, modulation or noise-gate state.
        if self.token > 1:
            self.send(0x30040002, prefix+b"\0")
            self.call("flex_dsp_load_pending")
            self.status(prefix, 1)
        self.cpu.mem_write(PACKET, nibbles(round(60000/bpm),8))
        self.call("WriteMsg", 0x3001000f, PACKET, 8)
        self.call("msg_process_task")
        for i in range(9):
            fields = bytes((i, group, model & 15, model >> 4, 1)) if i == 0 else bytes((i,255,0,0,0))
            base = b"".join(nibbles(x) for x in knobs[:15]) if i == 0 else bytes(60)
            self.send(0x30040001, prefix+fields+base)
        if extended:
            self.send(0x30040006, prefix+b"\0"+b"".join(nibbles(x) for x in knobs[15:]))
        if asset:
            addr = 0x30040004 if group == 4 else 0x30040005
            slot = 0 if group == 4 else model
            for off in range(0,len(asset),32):
                payload = b"".join(nibbles(int.from_bytes(asset[j:j+4],"little"),8)
                                   for j in range(off,min(len(asset),off+32),4)).ljust(64,b"\0")
                self.send(addr, prefix+bytes([slot])+nibbles(off//32,2)+payload)
        self.send(0x30040002, prefix+bytes([2 if extended else 1]))
        self.status(prefix, 4)
        self.call("flex_dsp_load_pending")
        self.status(prefix, 1)

    def render(self, mono, cancelled=lambda:False):
        if len(mono) % BLOCK:
            raise ValueError("Expected complete audio blocks")
        audio = np.repeat(np.asarray(mono,dtype="<f4")[:,None],2,axis=1)
        chunk = BLOCK*BATCH_BLOCKS
        for i in range(0,len(mono),chunk):
            if cancelled():
                raise InterruptedError()
            segment = audio[i:i+chunk]
            self.cpu.mem_write(BATCH_AUDIO, segment.tobytes())
            if self.call_at(BATCH_CODE, "render_batch", BATCH_AUDIO, len(segment)//BLOCK,
                            self.symbols["flex_dsp_process"] | 1, limit=20_000_000*BATCH_BLOCKS) != 1:
                raise ValueError("DSP is not active")
            segment[:] = np.frombuffer(self.cpu.mem_read(BATCH_AUDIO,segment.nbytes),
                                       dtype="<f4").reshape(-1,2)
        if not np.isfinite(audio).all():
            raise ValueError("Effect produced non-finite samples at this setting")
        return audio


def load_asset(group, data):
    if group == 4:
        from ir_usb import convert
        with TemporaryDirectory() as tmp:
            path = Path(tmp)/"input.wav"
            path.write_bytes(data)
            return convert(path)
    if group == 9:
        from import_model import COUNT, load, pack_for_device
        return struct.pack(f"<{COUNT}f", *pack_for_device(load(json.loads(data))))
    return None


def gain(power, reference):
    return 10*np.log10(np.maximum(power/reference, 1e-12))


def measure(dsp, mode, peak_db, duration, points, progress=lambda *_: None, cancelled=lambda:False, workers=1):
    peak = 10**(peak_db/20)
    frames = round(duration*RATE/BLOCK)*BLOCK
    t = np.arange(frames)/RATE
    if mode == "tone":
        # Coherent tones (integer cycles in the last half) make the
        # fundamental projection and broadband RMS directly comparable.
        size = frames//2
        bins = np.unique(np.rint(np.geomspace(30,20000,points)*size/RATE).astype(int))
        freqs = bins*RATE/size
        freqs = freqs[freqs<=20000]
        def one(i, hz, machine):
            if cancelled():
                raise InterruptedError()
            machine.reset()
            angle = 2*np.pi*hz*t
            x = peak*np.sin(angle)
            x[:BLOCK] *= np.linspace(0,1,BLOCK)
            out = machine.render(x,cancelled)[-size:].astype(np.float64)
            out -= out.mean(axis=0)
            total = np.mean(out*out,axis=0)
            fundamental = (2/size**2)*((np.sin(angle[-size:])@out)**2+
                                       (np.cos(angle[-size:])@out)**2)
            return i,gain(np.array([fundamental,total]),peak**2/2)

        result = np.empty((len(freqs),2,2))
        workers = min(workers,len(freqs))
        if workers <= 1:
            for i,hz in enumerate(freqs):
                progress(i,len(freqs))
                _,result[i] = one(i,hz,dsp)
        else:
            # Each worker owns its Unicorn instance; no shared state.
            # Every frequency still enters via a complete firmware reset.
            abort = Event()
            cancel_request = cancelled
            cancelled = lambda: abort.is_set() or cancel_request()
            tls = local()
            def task(i, hz):
                if not hasattr(tls, "machine"):
                    tls.machine = dsp.clone()
                return one(i,hz,tls.machine)

            with ThreadPoolExecutor(max_workers=workers) as pool:
                tasks = [pool.submit(task,i,hz) for i,hz in enumerate(freqs)]
                try:
                    for done,future in enumerate(as_completed(tasks),1):
                        i,result[i] = future.result()
                        progress(done,len(freqs))
                finally:
                    abort.set()
                    for future in tasks:
                        future.cancel()
        return dict(hz=freqs.tolist(), fundamental=result[:,0,:].tolist(), total=result[:,1,:].tolist())
    if mode == "impulse":
        progress(0,1)
        dsp.reset()
        x = np.zeros(frames)
        x[0] = peak
        out = dsp.render(x,cancelled).astype(np.float64)
        # Taper only the end, not the impulse or direct/predelay component.
        tail = max(1,frames//10)
        out[-tail:] *= np.cos(np.linspace(0,np.pi/2,tail))[:,None]**2
        spec = abs(np.fft.rfft(out,axis=0))**2
        bins = np.fft.rfftfreq(frames,1/RATE)
        freqs = np.geomspace(20,20000,256)
        result = np.column_stack([np.interp(freqs,bins,gain(spec[:,c],peak**2)) for c in range(2)])
        return dict(hz=freqs.tolist(), impulse=result.tolist())
    raise ValueError("Unknown measurement mode")
