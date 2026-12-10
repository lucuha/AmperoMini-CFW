"""Host smoke and independent delayed-convolution test for the C prototype."""
import ctypes as c
import os
from pathlib import Path
import random
import subprocess
import tempfile
import unittest

from import_model import KERNELS, DILATIONS, COUNT, load, pack_for_device

def reference(signal, weights):
    # Direct sequence convolution, without any ring state.
    v = [[x*w for w in weights[:3]] for x in signal]
    accum = [[0.]*3 for _ in signal]
    pos = 3
    for k, d in zip(KERNELS,DILATIONS):
        offset=pos+9*k
        bias,mix=weights[offset:offset+3],weights[offset+3:offset+6]
        prev=v
        v=[]
        for n,x in enumerate(signal):
            a=[bias[o]+mix[o]*x for o in range(3)]
            for j in range(k):
                t=n-(k-1-j)*d
                if t>=0:
                    for o in range(3):
                        a[o]+=sum(weights[pos+(o*3+i)*k+j]*prev[t][i] for i in range(3))
            a=[x if x>=0 else .01*x for x in a]
            for o in range(3):
                accum[n][o]+=a[o]
            v.append([prev[n][o]+weights[offset+15+o]+
                      sum(weights[offset+6+o*3+i]*a[i] for i in range(3))
                      for o in range(3)])
        pos=offset+18
    return [(weights[pos+48]+sum(weights[pos+i*16+k]*accum[n+k-15][i]
            for i in range(3) for k in range(16) if n+k>=15))*weights[pos+49]
            for n in range(len(signal))]

class Test(unittest.TestCase):
    def test_import_and_dsp(self):
        rng=random.Random(156)
        layer=dict(input_size=1,condition_size=1,channels=3,bottleneck=3,kernel_sizes=KERNELS,
                   dilations=DILATIONS, activation=[dict(type="LeakyReLU",negative_slope=.01)]*23,
                   layer1x1=dict(active=True,groups=1),
                   head=dict(out_channels=1,kernel_size=16,bias=True))
        model=dict(version="0.7.0",sample_rate=48000,architecture="WaveNet",
                   config=dict(layers=[layer],head_scale=0.01), weights=[rng.uniform(-.14,.14) for _ in range(COUNT)])
        w=load(model)
        with self.assertRaisesRegex(ValueError, "head_scale"):
            load(dict(model, config=dict(model["config"], head_scale=True)))
        container = dict(model, architecture="SlimmableContainer",
                         config=dict(submodels=[dict(max_value=.5, model=model),
                                                dict(max_value=1., model=model)]))
        self.assertEqual(load(container), w)
        with self.assertRaisesRegex(ValueError, "nested"):
            load(dict(container, config=dict(submodels=[dict(max_value=.5, model=container),
                                                        dict(max_value=1., model=model)])))
        with self.assertRaises(ValueError):
            load(dict(model,sample_rate=44100))
        with self.assertRaises(ValueError):
            load(dict(model,weights=[float("nan")]+list(w[1:])))
        with tempfile.TemporaryDirectory() as tmp:
            base=Path(__file__).resolve().parent
            lib=Path(tmp)/"libnam.so"
            subprocess.run([os.getenv("CC","cc"),"-std=c99","-O2","-shared","-fPIC","-Wall","-Werror",
                            str(base/"nam_a2.c"),"-o",str(lib)],check=True)
            dll=c.CDLL(str(lib))
            p=c.POINTER(c.c_float)
            dll.nam_a2_init.argtypes=[c.c_void_p,p,c.c_size_t]
            dll.nam_a2_process.argtypes=[c.c_void_p,p,p,c.c_size_t]
            dll.nam_a2_process.restype=None
            class State(c.Structure):
                _fields_=[("weights",p),("pos",c.c_uint16*23),("head_pos",c.c_uint16),
                          ("history",c.c_float*((5*409*3+14*14+23+16)*3)),("packed",c.c_float*COUNT)]
            state=State()
            coeff=(c.c_float*COUNT)(*w)
            self.assertEqual(dll.nam_a2_init(c.byref(state),coeff,COUNT),1)
            samples=[rng.uniform(-1,1) for _ in range(1500)]
            output=[]
            for offset in range(0,len(samples),37):
                block=samples[offset:offset+37]
                arr=(c.c_float*len(block))(*block)
                dll.nam_a2_process(c.byref(state),arr,arr,len(block))
                output.extend(arr)
            self.assertLess(max(abs(a-b) for a,b in zip(output,reference(samples,w))),1e-6)
            dll.nam_a2_init_packed.argtypes=dll.nam_a2_init.argtypes
            packed=(c.c_float*COUNT)(*pack_for_device(w))
            self.assertEqual(dll.nam_a2_init_packed(c.byref(state),packed,COUNT),1)
            arr=(c.c_float*len(samples))(*samples)
            dll.nam_a2_process(c.byref(state),arr,arr,len(samples))
            self.assertEqual(list(arr),output)

    def test_batched_head_wrap_and_reinit(self):
        # Exercise both state layouts through the longest receptive field and
        # partial batches. Use the unchanged scalar path as the reference.
        rng = random.Random(417)
        frames = 8192
        samples = [rng.uniform(-.82, .82) for _ in range(frames)]
        samples[0] = 1.0
        coeff = (c.c_float * COUNT)(*[
            *[rng.uniform(-.23, .23) for _ in range(COUNT - 1)], .75
        ])
        base = Path(__file__).resolve().parent
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            harness = root / "harness.c"
            harness.write_text(
                '#include "nam_a2.h"\n'
                'static NamA2Lite state;\n'
                'int reset(const float*w){return nam_a2_init_packed(&state,w,NAM_A2_WEIGHTS);}'
                'void render(float*x,size_t n){nam_a2_process(&state,x,x,n);}'
            )

            def render(name, flags):
                lib = root / (name + ".so")
                subprocess.run([os.getenv("CC", "cc"), "-std=c11", "-O3", "-shared", "-fPIC",
                                "-Wall", "-Werror", *flags, "-DAMPERO_FLEX_NAM", "-I", str(base),
                                str(base / "nam_a2.c"), str(harness), "-o", str(lib)], check=True)
                dll = c.CDLL(str(lib))
                dll.reset.argtypes = [c.POINTER(c.c_float)]
                dll.render.argtypes = [c.POINTER(c.c_float), c.c_size_t]
                dll.render.restype = None

                def take(block_sizes):
                    self.assertEqual(dll.reset(coeff), 1)
                    out = []
                    while len(out) < frames:
                        for n in block_sizes:
                            x = samples[len(out):len(out)+n]
                            if not x:
                                break
                            buf = (c.c_float * len(x))(*x)
                            dll.render(buf, len(x))
                            out.extend(buf)
                    return out

                result = take((1, 3, 15, 16, 17, 67))
                self.assertEqual(result, take((frames,)))
                return result

            expected = render("scalar", [])
            for mode in ([], ["-DAMPERO_NAM_FAST_DATA"]):
                with self.subTest(mode=mode):
                    actual = render("batch_fast" if mode else "batch", ["-DAMPERO_NAM_BATCH", *mode])
                    self.assertLess(max(abs(a-b) for a,b in zip(actual, expected, strict=True)), 1e-5)


if __name__=="__main__":
    unittest.main()
