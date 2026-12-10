"""Import build inputs from the pinned official Ampero Mini source archive."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("upstream", type=Path, help="Extracted official hotonelabs/AmperoMini archive")
    args = p.parse_args()
    checks = json.loads((ROOT/"Tools/official-inputs.json").read_text(encoding="utf-8"))
    # Verify the complete set before modifying the user's checkout.
    for name, expected in checks.items():
        source = args.upstream/name
        if not source.is_file() or sha256(source.read_bytes()).hexdigest()!=expected:
            p.error(f"Missing or incorrect official file: {name}")
        target = ROOT/name
        if target.exists() and sha256(target.read_bytes()).hexdigest()!=expected:
            p.error(f"Refusing to overwrite a different file: {name}")
    for name in checks:
        target=ROOT/name
        if not target.exists():
            target.parent.mkdir(parents=True,exist_ok=True)
            shutil.copyfile(args.upstream/name,target)
    subprocess.run([sys.executable, str(ROOT/"Tools/effects/build_effects.py"), "extract-stock"],check=True)


if __name__=="__main__":
    main()
