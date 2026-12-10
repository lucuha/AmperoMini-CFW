"""Compare the bounded streaming SRC against absolute-time convolution."""
from pathlib import Path
import ctypes as C
import math
import shutil
import subprocess
import tempfile
import unittest

import gen_src

HERE = Path(__file__).resolve().parent


@unittest.skipUnless(shutil.which("cc"), "C compiler required")
class DeviceRate(unittest.TestCase):
    def test_streaming_matches_independent_phase_and_history_reference(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            gen_src.generate(root / "nam_a2_src_tables.h")
            # Use identity NAM core to isolate the two SRCs.
            mock = root / "identity.c"
            mock.write_text(
                '#include "device_rate.h"\n'
                'int nam_a2_init(NamA2Lite*s,const float*w,size_t n){s->weights=(const float *)s; return 1;}\n'
                'void nam_a2_process(NamA2Lite*s,const float*i,float*o,size_t n)'
                '{while(n--) *o++=*i++;}\n'
                'size_t state_bytes(void){return sizeof(NamA2Device);}\n')
            lib = root / "rate.so"
            subprocess.run(["cc", "-fPIC", "-shared", "-I", str(root), "-I", str(HERE),
                            str(mock), str(HERE / "device_rate.c"), "-o", str(lib)], check=True)
            dll = C.CDLL(str(lib))
            dll.nam_a2_device_tick.argtypes = [C.c_void_p, C.c_float]
            dll.nam_a2_device_init.argtypes = [C.c_void_p, C.c_void_p, C.c_size_t]
            dll.nam_a2_device_tick.restype = C.c_float
            state = C.create_string_buffer(dll.state_bytes())
            self.assertEqual(dll.nam_a2_device_tick(state, .5), .5)
            self.assertEqual(dll.nam_a2_device_init(state, None, 0), 1)

            def coeffs(phases, cutoff):
                return [[float.fromhex(x.rstrip("f")) for x in row.strip("{} ").split(", ")]
                        for row in gen_src.table(phases, cutoff)]

            up, down = coeffs(160, .93), coeffs(147, .93 * 147/160)
            data = [math.sin(.32*n) + .2*math.sin(2.5*n) for n in range(1500)]

            def fir(seq, n, c):
                return sum(seq[n-i]*h for i, h in enumerate(c) if n >= i)

            pcm = []
            for n, sample in enumerate(data):
                model_n, frac = divmod(n*160,147)
                while len(pcm) <= model_n:
                    base, phase = divmod(len(pcm)*147,160)
                    pcm.append(fir(data, base, up[phase]))
                self.assertAlmostEqual(dll.nam_a2_device_tick(state, sample),
                                       fir(pcm, model_n, down[frac]), places=5)


if __name__ == "__main__":
    unittest.main()
