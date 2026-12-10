"""Offline A/B measurement of two Nimbus C sources using the real callback ABI.

Host analysis requires NumPy and SciPy. Use --arm for linked Cortex-M7
overlay instruction estimates (LLVM and the project's pinned Unicorn).
"""
import argparse
import ctypes as C
from functools import lru_cache
import hashlib
import json
import math
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

import numpy as np
from scipy import signal
from scipy.io import wavfile

ROOT = Path(os.environ.get("AMPERO_REPO", Path(__file__).resolve().parents[2])).resolve()
SDK = ROOT / "Effects/sdk"
RATE = 44100
FRAMES = 64
DEFAULTS = [50, 70, 50, 0, 30, 30, 60, 70]
BANDS = ((88, 177), (177, 354), (354, 707), (707, 1414),
         (1414, 2828), (2828, 5657), (5657, 11314))
GAUSSIAN_DENSITY = math.erfc(1 / math.sqrt(2))


def frames(s):
    return round(s * RATE)


def db(x):
    return 10 * math.log10(max(1e-30, float(x)))


def energy(x):
    return float(np.mean(np.square(x, dtype=np.float64)))


def knob(**kwargs):
    names = ("mix", "decay", "tone", "ens", "pre", "mod", "vol", "shimmer")
    return [kwargs.get(name, val) for name, val in zip(names, DEFAULTS)]


class Driver:
    def __init__(self, source, tempfile_path, name):
        path = tempfile_path / f"{name}.c"
        lib = tempfile_path / f"{name}.so"
        path.write_text(f"""
#include "ampero_effect.h"
#define AMPERO_EFFECT_NAME "Nimbus A/B"
#include "{source.as_posix()}"
_Alignas(32) uint8_t ampero_sdram_start[CHR_NIMBUS_HISTORY+64];
size_t nimbus_history(void) {{ return CHR_NIMBUS_HISTORY; }}
unsigned render(float *data,unsigned n,uint16_t *knob,unsigned bypass_at) {{
    memset(ampero_sdram_start,0xa7,sizeof ampero_sdram_start);
    uint16_t t=500, ext[15]={{0}};
    uint8_t bypass=0,on=1;
    ampero_descriptor.init(knob,&t);
    for(unsigned j=0;j<n;j+={2 * FRAMES}) {{
        if(j>=bypass_at)on=0;
        ampero_descriptor.process(data+j,n-j>{2 * FRAMES}?{2 * FRAMES}:n-j,
                                  knob,&bypass,&on,&t,ext);
    }}
    for(unsigned i=CHR_NIMBUS_HISTORY;i<sizeof ampero_sdram_start;++i)
        if(ampero_sdram_start[i]!=0xa7)return 0;
    return 1;
}}
""")
        compiler = os.environ.get("CC", "cc")
        subprocess.run([compiler, "-std=c11", "-O2", "-fPIC", "-shared",
                        "-ffp-contract=off", "-Wall", "-Wextra", "-Werror",
                        "-I", str(SDK), str(path), "-lm", "-o", str(lib)], check=True)
        self.lib = C.CDLL(str(lib))
        self.lib.nimbus_history.argtypes = []
        self.lib.nimbus_history.restype = C.c_size_t
        self.history = self.lib.nimbus_history()
        self.lib.render.argtypes = [C.POINTER(C.c_float), C.c_uint, C.POINTER(C.c_uint16), C.c_uint]
        self.lib.render.restype = C.c_uint

    def render(self, dry, config, bypass_at=None):
        out = np.asarray(dry, dtype=np.float32, order="C").copy()
        controls = (C.c_uint16 * 15)(*config)
        bypass_frames = ((bypass_at // FRAMES) * FRAMES if bypass_at is not None
                         else len(out) + FRAMES)
        if not self.lib.render(out.ctypes.data_as(C.POINTER(C.c_float)), out.size, controls, 2 * bypass_frames):
            raise RuntimeError("Nimbus wrote beyond its audited SDRAM footprint")
        if not np.isfinite(out).all():
            raise ValueError("Nimbus returned non-finite audio")
        return out


def pluck(dst, start, hz, gain, life, pan=None, muted=False):
    n = min(len(dst) - frames(start), frames(life))
    if n <= 0:
        return
    t = np.arange(n, dtype=np.float64) / RATE
    stable = (1 - np.exp(-t * 1050)) * np.minimum(1, (n - np.arange(n)) / frames(.025))
    color = np.arange(1, 13)
    h = np.sin(2*np.pi*hz*t[:, None]*color + .41*np.log(color)) / color**1.23
    h *= np.exp(-t[:, None]*(22 + 2.5*color if muted else 2.1 + .48*color))
    src = gain * stable * h.sum(axis=1)
    section = dst[frames(start):frames(start)+n]
    if pan is None:
        section += src[:, None]
    else:
        section[:, 0] += src * pan[0]
        section[:, 1] += src * pan[1]


def make_cases():
    def empty(seconds): return np.zeros((frames(seconds), 2), dtype=np.float32)
    ir = empty(16.)
    ir[0] = .65
    ir_r = ir.copy()
    ir_r[:, 0] = 0
    muted = empty(4.)
    for s, f in ((.10, 82.407), (.30, 110), (.52, 146.832), (.71, 196)):
        pluck(muted, s, f, .24, .11, muted=True)
    score = empty(7.5)
    for j, f in enumerate((82.407, 123.471, 164.814, 207.652, 246.942, 329.628)):
        pluck(score, .1+.016*j, f, .075, 1.27-.016*j)
    for j, f in enumerate((110., 164.814, 220., 261.626, 329.628)):
        pluck(score, 2+.02*j, f, .08, .91-.02*j, pan=(.92, 1))
    anti = score.copy()
    anti[:, 1] = -anti[:, 0]
    release = empty(10.)
    for j, f in enumerate((110., 130.813, 164.814, 220., 261.626)):
        pluck(release, .2+.008*j, f, .07, 1.0-.008*j)
    byp = release.copy()
    for j, f in enumerate((146.832, 220., 293.665)):
        pluck(byp, 2.25+.015*j, f, .075, .18, muted=True)
    def probe_tone(hz):
        audio = empty(2.5)
        t=np.arange(frames(1.5))/RATE
        p=.23*np.sin(2*np.pi*hz*t)*np.minimum(1,t/.04)*np.minimum(1,(1.5-t)/.04)
        audio[frames(.10):frames(.10)+len(t)] = p[:,None]
        return audio
    alias=probe_tone(21000.)
    real=probe_tone(1050.)
    side_a=probe_tone(330.)
    side_a[:,0]*=.22579439
    side_a[:,1]*=-1
    side_b=side_a[:,::-1].copy()
    side_cfg=knob(mix=100,decay=48,tone=100,ens=2,pre=0,mod=0)
    return {
        "impulse-room": (ir[:frames(7)], knob(mix=100, decay=36, pre=0), 0, 0, None),
        "impulse-short-zero-bright": (ir[:frames(7)], knob(mix=100,decay=22,tone=100,pre=0,mod=0),0,0,None),
        "impulse-default": (ir, knob(mix=100, pre=0), 0, 0, None),
        "impulse-dark": (ir, knob(mix=100, tone=15, pre=0), 0, 0, None),
        "impulse-bright": (ir, knob(mix=100, tone=100, pre=0), 0, 0, None),
        "impulse-right": (ir_r, knob(mix=100, pre=0), 0, 0, None),
        "muted-room": (muted, knob(mix=100, decay=32, tone=55, pre=15), .10, .82, None),
        "triad-off": (score, knob(mix=100, decay=70, ens=0), .10, 2.91, None),
        "triad-mp": (score, knob(mix=100, decay=70, ens=1), .10, 2.91, None),
        "triad-forte": (score, knob(mix=100, decay=70, ens=2), .10, 2.91, None),
        "anti-forte": (anti, knob(mix=100, decay=70, ens=2), .10, 2.91, None),
        "release": (release, knob(mix=100, decay=70, ens=2), .2, 1.2, None),
        "release-bypass": (byp, knob(mix=100, decay=70, ens=2), .2, 1.2, frames(1.2)),
        "forte-pre200": (release, knob(mix=100, decay=65, ens=2, pre=200), .2, 1.2, None),
        "alias-off": (alias, knob(mix=100, decay=48, tone=100, ens=0, pre=0, mod=0), .1, 1.6, None),
        "alias-forte": (alias, knob(mix=100, decay=48, tone=100, ens=2, pre=0, mod=0), .1, 1.6, None),
        "alias-real-tone-forte": (real, knob(mix=100, decay=48, tone=100, ens=2, pre=0, mod=0), .1, 1.6, None),
        "side-asym": (side_a,side_cfg,.1,1.6,None),
        "side-asym-swap": (side_b,side_cfg,.1,1.6,None),
        "side-asym-off": (side_a,knob(mix=100,decay=48,tone=100,ens=0,pre=0,mod=0),.1,1.6,None),
    }


def rho(x, y):
    if len(x)<2 or len(y)<2: return None
    x = x - x.mean()
    y = y - y.mean()
    denom = np.linalg.norm(x)*np.linalg.norm(y)
    return float(np.dot(x, y)/denom) if denom > 1e-18 else None


def density(x, window=.02):
    size = frames(window)
    ratios = []
    for start in range(0, len(x)-size+1, size):
        block = x[start:start+size] - x[start:start+size].mean(axis=0)
        std = np.std(block, axis=0)
        for c in range(2):
            if std[c]>1e-11:
                ratios.append(np.mean(np.abs(block[:, c])>std[c])/GAUSSIAN_DENSITY)
    return float(np.median(ratios)) if ratios else None


def stereo(x):
    x = np.asarray(x, dtype=np.float64)
    # IACC of the normalized correlation function over +/-1 ms.
    length = frames(.001)
    values = [rho(x[:, 0], x[:, 1])]
    for lag in range(1, length+1):
        values.append(rho(x[:-lag, 0], x[lag:, 1]))
        values.append(rho(x[lag:, 0], x[:-lag, 1]))
    iacc = max((abs(v) for v in values if v is not None), default=None)
    side = energy(.5*(x[:, 0]-x[:, 1]))
    mid = energy(.5*(x[:, 0]+x[:, 1]))
    return {"rho0": values[0], "iacc_1ms": iacc, "ned": density(x),
            "rms_dbfs": db(energy(x)), "side_fraction": side/(mid+side) if mid+side>1e-25 else None}


@lru_cache(None)
def bandpass(lo, hi):
    return signal.butter(4, [lo,hi], fs=RATE, btype="bandpass", output="sos")


def rt60_from(edb, lo=-5, hi=-25):
    valid = np.flatnonzero((edb <= lo) & (edb >= hi))
    if len(valid)<max(64,frames(.025)) or edb[-1]>hi:
        return {"rt60_s": None, "r2": None}
    stride = max(1, len(valid)//3000)
    valid = valid[::stride]
    t = valid / RATE
    y = edb[valid]
    slope, offset = np.polyfit(t,y,1)
    estimate = slope*t + offset
    fit = 1 - np.sum((y-estimate)**2) / max(1e-10, np.sum((y-y.mean())**2))
    return {"rt60_s": float(-60/slope) if slope<0 else None, "r2": float(fit)}


def decay_bands(audio, since):
    out = {}
    start = frames(since)
    for lo, hi in BANDS:
        filtered = signal.sosfilt(bandpass(lo, hi), audio, axis=0)
        env = np.square(filtered[start:], dtype=np.float64).mean(axis=1)
        integrated = np.cumsum(env[::-1])[::-1]
        if integrated[0]<1e-20:
            out[f"{lo}-{hi}"] = {"rt60_s": None, "r2": None}
            continue
        edb = 10*np.log10(np.maximum(1e-30, integrated/integrated[0]))
        out[f"{lo}-{hi}"] = {
            **rt60_from(edb),
            "release_rms_dbfs_0_250ms": db(np.mean(env[:frames(.25)])),
            "late_floor_db_rel": db(np.mean(env[-frames(.5):])/max(1e-30, np.mean(env[:frames(.25)]))),
        }
    return out


def metrics(y, origin, release, name):
    p = np.max(np.abs(y), axis=1)
    threshold = max(1e-8, float(p.max())*10**(-65/20))
    onset = np.flatnonzero(p>threshold)
    if not len(onset):
        return {"silent": True}
    onset = int(onset[0])
    windows = {}
    for label,a,b in (("onset_0_20ms",0,.02), ("early_20_80ms",.02,.08),
                      ("early_80_160ms",.08,.16), ("tail_200_600ms",.20,.60)):
        windows[label] = stereo(y[onset+frames(a):onset+frames(b)])
    d = {"peak_dbfs": 20*math.log10(p.max()), "rms_dbfs": db(energy(y)),
         "wet_onset_ms_from_source": 1000*(onset/RATE-origin), "stereo": windows}
    if name.startswith("impulse") or name=="release":
        d["decay_bands"] = decay_bands(y, max(release,onset/RATE))
    if name.startswith(("alias","side")):
        part=y[frames(.65):frames(1.55)]
        freqs,ps=signal.periodogram(part,fs=RATE,window="hann",axis=0,scaling="spectrum")
        base=1050 if name.startswith("alias") else 330
        d["narrow_band_dbfs"]={str(hz):db(ps[(freqs>hz-16)&(freqs<hz+16)].sum(axis=0).mean())
                                for hz in (base,2*base,3*base)}
    if name=="forte-pre200":
        d["pre200_max_abs_before_200ms"]=float(np.abs(y[frames(origin):frames(origin+.20)]).max())
    return d


def arm_metrics(source, history, quick=False):
    sys.path.insert(0, str(ROOT / "Tools/effects"))
    import build_effects as be
    from check_unicorn_thumb import check
    from emulate import EffectEmulator
    from overlay_relocations import extract, state_footprint

    check()
    region = be.memory_map()["REVB"]
    meta = be.load_custom("chr_nimbus")
    meta["sources"] = [source]
    with tempfile.TemporaryDirectory() as t:
        work = Path(t)
        blob = be.compile_custom(meta,"REVB",region,work,relocatable=True)
        elf = (work/"chr_nimbus_REVB/effect.elf").read_bytes()
    ram = state_footprint(elf,*region["ram"])
    fit = dict(region, ram=(region["ram"][0],ram), sdram=(region["sdram"][0],history))
    fx = extract(elf,blob,fit)
    model = EffectEmulator(blob,"REVB",{"REVB":fit},collect_stats=True)

    @lru_cache(None)
    def block_size(addr,size):
        a,stop,ops,cycles=addr,addr+size,0,0
        while a<stop:
            sz,cy,_=model.costs.get(a,(2,1,"unknown"))
            a+=sz;ops+=1;cycles+=cy
        return ops,cycles

    def benchmark(config, varied=False, duration=192):
        model.init(config)
        estimates = []
        for block in range(duration):
            if varied and block in (12,44,570,622):
                targets = {
                    12: knob(mix=100,decay=0,tone=0,ens=2,pre=200,mod=100,vol=72,shimmer=100),
                    44: knob(mix=100,decay=100,tone=100,ens=0,pre=0,mod=0,vol=60,shimmer=100),
                    570: knob(mix=100,decay=30,tone=55,ens=2,pre=132,mod=70,vol=60,shimmer=100),
                    622: config,
                }
                model.set_knobs(targets[block])
            p=block*FRAMES
            audio=[v for j in range(FRAMES) for v in
                   (.14*math.sin(.023*(p+j))+.05*math.sin(.049*(p+j)),.09*math.sin(.027*(p+j)))]
            model.reset_counters()
            result=model.process(audio,on=not (varied and 340<=block<490))
            if not all(math.isfinite(v) for v in result):
                raise ValueError("non-finite audio in Cortex-M7 cost fixture")
            sizes=[(block_size(*key),hits) for key,hits in model.block_hits.items()]
            estimates.append(tuple(sum(pair[i]*hits for pair,hits in sizes) for i in range(2)))
        arr=np.asarray(estimates)
        return {"blocks": duration, "max_instructions": int(arr[:,0].max()),
                "peak_block": int(arr[:,0].argmax()),"p99_instructions": float(np.quantile(arr[:,0],.99)),
                "mean_instructions": float(arr[:,0].mean()), "max_estimated_cycles": int(arr[:,1].max())}

    high=knob(mix=100,decay=100,tone=100,ens=2,pre=200,mod=100,vol=72,shimmer=100)
    n=24 if quick else 192
    results={"code_bytes":len(blob),"state_bytes":ram,"history_bytes":history,"fixups":len(fx),
             "default":benchmark(DEFAULTS.copy(),duration=n),
             "zero_mod":benchmark(knob(mod=0),duration=n),
             "zero_mod_short_room":benchmark(knob(decay=22,tone=100,mod=0),duration=n),
             "max_forte":benchmark(high,duration=n)}
    if not quick:
        results["automation"]=benchmark(high,True,656)
    return results


def parse():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--baseline", type=Path, required=True)
    p.add_argument("--candidate", type=Path)
    p.add_argument("--out",type=Path, required=True)
    p.add_argument("--wav", action="store_true", help="write unnormalized stereo IEEE float WAVs")
    p.add_argument("--arm", action="store_true", help="compile and benchmark ARM overlays as well")
    p.add_argument("--quick-arm", action="store_true", help="24-block ARM preset spot check; omit automation")
    return p.parse_args()


def main():
    args=parse()
    args.out.mkdir(parents=True,exist_ok=True)
    paths={"baseline": args.baseline.resolve()}
    if args.candidate:paths["candidate"]=args.candidate.resolve()
    report={"rate_hz": RATE, "hardware_callback_frames": FRAMES,"models": {}}
    cases=make_cases()
    if args.wav:
        for name,(x,*_) in cases.items():wavfile.write(args.out/f"{name}-input.wav",RATE,x)
    with tempfile.TemporaryDirectory() as t:
        for model,path in paths.items():
            e=Driver(path,Path(t),model)
            row={"source_sha256":hashlib.sha256(path.read_bytes()).hexdigest(),
                 "history_bytes":e.history,"audio":{}}
            for name,(x,k,start,release,bypass) in cases.items():
                y=e.render(x,k,bypass)
                row["audio"][name]=metrics(y,start,release,name)
                if args.wav:wavfile.write(args.out/f"{name}-{model}.wav",RATE,y)
            if args.arm or args.quick_arm:row["arm"]=arm_metrics(path,e.history,quick=args.quick_arm and not args.arm)
            report["models"][model]=row
            print(model,"complete",flush=True)
    (args.out/"metrics.json").write_text(json.dumps(report,indent=2)+"\n")
    print(args.out/"metrics.json")


if __name__=="__main__":
    main()
