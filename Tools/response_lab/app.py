"""Local web UI for the Free Chain DSP response lab."""
import argparse
import base64
from collections import OrderedDict
from hashlib import sha256
import hmac
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
import math
import os
from pathlib import Path
import sys
import threading
from uuid import uuid4
import webbrowser

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
sys.path[:0] = [str(HERE), str(HERE.parent), str(ROOT/"Effects/nam_a2")]
from engine import Controls, Dsp, Image, load_asset, measure


class Lab:
    def __init__(self, images, workers):
        self.mcu = Image(images/"MainMCU.elf")
        self.dsp = Image(images/"MainDSP.elf")
        controls = Controls(self.mcu)
        self.effects = {e["id"]: e for e in controls.catalog()}
        self.lock = threading.Lock()
        self.job = None
        self.workers = workers
        self.cache = OrderedDict()

    def params(self, payload):
        spec = self.effects.get(payload.get("effect"))
        if not spec:
            raise ValueError("エフェクトを選択してください。")
        g, m = map(int, spec["id"].split(":"))
        return g, m, *Controls(self.mcu).prepare(g,m,payload.get("values"),payload.get("edit"))

    def start(self, payload):
        mode = payload.get("mode")
        if mode not in ("tone","impulse"):
            raise ValueError("Unknown measurement mode")
        def bounded(key, lo, hi):
            val = payload.get(key)
            if type(val) not in (int,float) or not math.isfinite(val) or not lo <= val <= hi:
                raise ValueError(f"{key}: expected {lo}–{hi}")
            return val
        level = bounded("level",-72,-1)
        duration = bounded("seconds",.2, 3 if mode=="tone" else 12)
        points = bounded("points",12,64)
        bpm = bounded("bpm",40,280)
        spec = self.effects.get(payload.get("effect"))
        if not spec:
            raise ValueError("エフェクトを選択してください。")
        asset = payload.get("asset")
        if spec["asset"] and (not isinstance(asset,str) or not asset):
            raise ValueError("このエフェクトには WAV または NAM ファイルが必要です。")
        job = dict(id=uuid4().hex, status="running", done=0, total=1)
        with self.lock:
            if self.job and self.job["status"] == "running":
                raise ValueError("測定中です。終了してから再度お試しください。")
            self.job = job
        def run():
            try:
                g,m,p,k,ext = self.params(payload)
                raw = base64.b64decode(asset,validate=True) if spec["asset"] else None
                data = load_asset(g,raw) if raw else None
                asset_id = sha256(data).digest() if data else None
                cache_key = (g,m,k,ext,asset_id,mode,level,duration,int(points),bpm)
                with self.lock:
                    result = self.cache.get(cache_key)
                    if result is not None:
                        self.cache.move_to_end(cache_key)
                def progress(done,total):
                    with self.lock:
                        job.update(done=done,total=total)
                hit = result is not None
                if not hit:
                    dsp = Dsp(self.dsp,g,m,k,ext,data,bpm)
                    result = measure(dsp,mode,level,duration,int(points),progress,
                                     lambda:job.get("cancel",False),workers=self.workers)
                with self.lock:
                    if job.get("cancel"):
                        job.update(status="cancelled")
                        return
                    if not hit:
                        self.cache[cache_key] = result
                        while len(self.cache)>16:
                            self.cache.popitem(last=False)
                    job.update(status="ok", result=result, params=p, label=spec["name"], cached=hit,
                               mode=mode, level=level, seconds=duration, bpm=bpm)
            except InterruptedError:
                with self.lock:
                    job.update(status="cancelled")
            except Exception as exc:
                with self.lock:
                    job.update(status="error",error=str(exc))
        threading.Thread(target=run,daemon=True).start()
        return {"id":job["id"]}


def serve(lab, port, open_browser):
    key = uuid4().hex
    html = (HERE/"index.html").read_text(encoding="utf-8").replace("__SESSION_KEY__",key).encode()
    class Handler(BaseHTTPRequestHandler):
        def send(self, status, value, mime="application/json; charset=utf-8"):
            if not isinstance(value,bytes):
                value=json.dumps(value,ensure_ascii=False,allow_nan=False).encode()
            self.send_response(status)
            self.send_header("Content-Type",mime)
            self.send_header("Content-Length",str(len(value)))
            self.send_header("Cache-Control","no-store")
            self.send_header("X-Content-Type-Options","nosniff")
            self.send_header("Content-Security-Policy","default-src 'none'; script-src 'unsafe-inline'; style-src 'unsafe-inline'; connect-src 'self'; img-src blob:; frame-ancestors 'none'")
            self.end_headers()
            try:
                self.wfile.write(value)
            except (BrokenPipeError,ConnectionResetError):
                pass

        def allowed(self):
            if self.headers.get("Host") != f"127.0.0.1:{server.server_port}":
                self.send(403,{"error":"Use the local 127.0.0.1 URL."})
                return False
            if self.path.startswith("/api/") and not hmac.compare_digest(
                    self.headers.get("X-Lab-Key","").encode(),key.encode()):
                self.send(403,{"error":"Open the local tool directly."})
                return False
            return True

        def do_GET(self):
            if not self.allowed(): return
            if self.path == "/":
                self.send(200,html,"text/html; charset=utf-8")
            elif self.path == "/api/effects":
                self.send(200,list(lab.effects.values()))
            elif self.path.startswith("/api/job/"):
                with lab.lock:
                    job = dict(lab.job) if lab.job and self.path[9:] == lab.job["id"] else None
                self.send(200 if job else 404,job or {"error":"Measurement not found."})
            else:
                self.send(404,{"error":"Not found"})

        def do_POST(self):
            if not self.allowed(): return
            try:
                size=int(self.headers.get("Content-Length","-1"))
                if not 0 <= size <= 16*1024*1024:
                    raise ValueError("File is too large (limit: 10 MiB).")
                payload=json.loads(self.rfile.read(size))
                if not isinstance(payload,dict):
                    raise ValueError("Invalid request")
                if self.path == "/api/params":
                    self.send(200,lab.params(payload)[2])
                elif self.path == "/api/measure":
                    self.send(202,lab.start(payload))
                elif self.path == "/api/cancel":
                    with lab.lock:
                        if not lab.job or lab.job["id"] != payload.get("id"):
                            raise ValueError("Measurement not found.")
                        lab.job["cancel"]=True
                    self.send(200,{"ok":True})
                else:
                    self.send(404,{"error":"Not found"})
            except Exception as exc:
                self.send(400,{"error":str(exc)})

        def log_message(self, *_):
            pass

    with ThreadingHTTPServer(("127.0.0.1",port),Handler) as server:
        url=f"http://127.0.0.1:{server.server_port}/"
        print(f"Ampero Response Lab: {url}\nStop with Ctrl+C.",flush=True)
        if open_browser:
            webbrowser.open(url)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--images",type=Path,default=None, help="directory containing matching Free Chain ELF files")
    p.add_argument("--port",type=int,default=0)
    p.add_argument("--no-browser",action="store_true")
    cores = getattr(os,"process_cpu_count",os.cpu_count)() or 1
    p.add_argument("--workers",type=int,choices=range(1,9),default=min(4,cores),
                   help="concurrent stepped-sine frequencies (1 to disable)")
    a=p.parse_args()
    images = a.images
    if images is None:
        bundled = HERE/"images"
        images = bundled if bundled.is_dir() else ROOT/"build/response-lab"
    try:
        serve(Lab(images,a.workers),a.port,not a.no_browser)
    except (OSError, KeyError, ValueError) as exc:
        p.exit(1, f"Response Lab: {exc}\nUse matching GNU Free Chain MainMCU.elf and MainDSP.elf. See README.md.\n")


if __name__=="__main__":
    main()
