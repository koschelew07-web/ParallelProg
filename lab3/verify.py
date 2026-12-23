import argparse
from pathlib import Path
import numpy as np

parser = argparse.ArgumentParser()
parser.add_argument("--data", default="data")
parser.add_argument("--out", default="result")
parser.add_argument("--sizes", type=int, nargs="*", default=[200, 400, 800, 1200, 1600, 2000])
args = parser.parse_args()

data, out = Path(args.data), Path(args.out)
failed = False
for n in args.sizes:
    try:
        a = np.loadtxt(data / f"m{n}_1.txt", dtype=np.float64, skiprows=1).reshape(n, n)
        b = np.loadtxt(data / f"m{n}_2.txt", dtype=np.float64, skiprows=1).reshape(n, n)
        c = np.loadtxt(out / f"result{n}.txt", dtype=np.float64, comments="#").reshape(n, n)
        ok = np.allclose(a @ b, c, atol=1e-6)
        failed |= not ok
        print(f"[{n}x{n}] {'OK' if ok else 'FAIL'}")
    except FileNotFoundError as e:
        print(f"[{n}x{n}] skip ({e})")

raise SystemExit(1 if failed else 0)