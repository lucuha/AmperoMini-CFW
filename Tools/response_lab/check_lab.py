"""Exercise packaged files, HTTP API, and real DSP; pass the path to app.py."""
import base64
import io
import json
from pathlib import Path
import re
import subprocess
import sys
import time
from urllib.error import HTTPError
from urllib.request import Request, urlopen
import wave

def main(app):
    args = [sys.executable, str(app), "--no-browser"]
    if len(sys.argv)>2:
        args += ["--images",sys.argv[2]]
    proc = subprocess.Popen(args, stdout=subprocess.PIPE, text=True)
    try:
        url = proc.stdout.readline().strip().split()[-1]
        def call(path="", body=None, key=None):
            headers = {} if key is None else {"X-Lab-Key":key}
            with urlopen(Request(url+path, data=None if body is None else json.dumps(body).encode(),
                                 headers=headers),timeout=5) as r:
                return r.read()
        html = call().decode()
        key = re.search('key="([a-f0-9]{32})"',html)[1]
        try:
            call("api/effects")
            raise AssertionError("unauthenticated API call succeeded")
        except HTTPError as e:
            assert e.code==403
        def api(path, body=None):
            return json.loads(call("api/"+path,body,key))
        catalog = api("effects")
        by_id = {e["id"]:e for e in catalog}
        assert len(catalog)==346 and "Nimbus" in by_id["8:14"]["name"]
        assert len(api("params",{"effect":"8:16"}))==19
        settings = dict(mode="impulse",level=-18,seconds=.2,bpm=120,points=12)
        def measure(effect, *, asset=None, values=None, **extra):
            job = api("measure",{**settings,"effect":effect,"asset":asset,"values":values,**extra})
            end = time.monotonic()+40
            while time.monotonic()<end:
                j = api("job/"+job["id"])
                if j["status"]=="ok":
                    return j
                if j["status"]!="running":
                    raise AssertionError(j)
                time.sleep(.05)
            raise AssertionError("Measurement timed out")
        eq = api("params",{"effect":"5:0"})
        values = [p["value"] for p in eq]
        updated = api("params",{"effect":"5:0","values":values,"edit":[0,100]})
        changed = [p["value"] for p in updated]
        first = measure("5:0",values=values)
        repeat = measure("5:0",values=values)
        assert not first["cached"] and repeat["cached"] and first["result"]==repeat["result"]
        response = first["result"]
        boosted = measure("5:0",values=changed)["result"]
        near125 = min(range(len(response["hz"])),key=lambda i:abs(response["hz"][i]-125))
        print("EQ 125 Hz:", response["impulse"][near125], boosted["impulse"][near125], flush=True)
        assert boosted["impulse"][near125][0] > response["impulse"][near125][0]+5
        tone = measure("2:0",mode="tone",seconds=.3,level=-10)["result"]
        assert len(tone["hz"])>=10
        assert any(t[0]>f[0]+.1 for t,f in zip(tone["total"],tone["fundamental"]))
        nimbus = measure("8:14",seconds=.5)["result"]
        assert any(abs(l-r)>.1 for l,r in nimbus["impulse"])
        mem = io.BytesIO()
        with wave.open(mem,"wb") as wav:
            wav.setparams((1,2,44100,256,"NONE","not compressed"))
            wav.writeframes(b"\0\x40"+bytes(510))
        assert len(measure("4:60",asset=base64.b64encode(mem.getvalue()).decode())["result"]["impulse"])==256
        from import_model import COUNT, DILATIONS, KERNELS
        layer = dict(input_size=1,condition_size=1,channels=3,bottleneck=3,
                     kernel_sizes=KERNELS,dilations=DILATIONS,
                     activation=[dict(type="LeakyReLU",negative_slope=.01)]*23,
                     layer1x1=dict(active=True,groups=1),head=dict(out_channels=1,kernel_size=16,bias=True))
        sample = dict(version="0.7.0",sample_rate=48000,architecture="WaveNet",
                      config=dict(layers=[layer],head_scale=.01),weights=[0]*COUNT)
        result = measure("9:1",asset=base64.b64encode(json.dumps(sample).encode()).decode())["result"]
        assert all(row==[-120,-120] for row in result["impulse"])
        long = api("measure",{**settings,"effect":"8:14","mode":"tone","seconds":3,"points":64})
        api("cancel",long)
        for _ in range(100):
            state = api("job/"+long["id"])["status"]
            if state=="cancelled": break
            time.sleep(.05)
        assert state=="cancelled"
        print("PASS: API access, effect catalog, EQ edits, amp tones, Nimbus stereo, WAV, NAM, cache, and cancellation")
    finally:
        proc.terminate()
        proc.wait()

if __name__=="__main__":
    app = Path(sys.argv[1]).resolve()
    sys.path[:0] = [str(app.parent/"adapters"),str(Path(__file__).resolve().parents[2]/"Effects/nam_a2")]
    main(app)
